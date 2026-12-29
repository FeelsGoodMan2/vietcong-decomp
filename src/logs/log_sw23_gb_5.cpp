// logs.dll: GameSpy SDK, query & reporting (gqueryreporting.c).
#include <winsock.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void (*qr_querycallback_t)(char *outbuf, int maxlen, void *userdata);

struct qr_implementation_s {
    SOCKET querysock;           // +0x00
    SOCKET hbsock;              // +0x04
    char gamename[64];          // +0x08
    char secret_key[128];       // +0x48
    qr_querycallback_t qr_basic_callback; // +0xc8
    qr_querycallback_t qr_info_callback; // +0xcc
    qr_querycallback_t qr_rules_callback; // +0xd0
    qr_querycallback_t qr_players_callback; // +0xd4
    unsigned long lastheartbeat; // +0xd8
    int queryid;                // +0xdc
    int packetnumber;           // +0xe0
    int qport;                  // +0xe4
    char no_query;              // +0xe8
    sockaddr_in hbaddr;         // +0xec
    void (*cdkeyprocess)(char *buf, int len, sockaddr *sender); // +0xfc
    unsigned long m_100;        // +0x100
    unsigned long m_104;            // +0x104
    void *udata;                // +0x108
};

unsigned long current_time(); // 0x10130d40
void SocketStartUp(); // 0x1014bc60
void SocketShutDown(); // 0x1014bc80
void swap_byte(unsigned char *a, unsigned char *b); // 0x1014c6e0
void qr_init_rec(qr_implementation_s **qrec, int qport, SOCKET hbsock, SOCKET querysock, char *gamename, char *secret_key,
                 qr_querycallback_t basic, qr_querycallback_t info, qr_querycallback_t rules, qr_querycallback_t players, void *udata); // 0x10149190
void send_heartbeat(qr_implementation_s *qrec, int statechanged); // 0x1014a0a0
void qr_check_send_heartbeat(qr_implementation_s *qrec); // 0x10149340
void qr_check_queries(qr_implementation_s *qrec); // 0x101492a0
void qr_parse_query(qr_implementation_s *qrec, char *query, int len, sockaddr *sender); // 0x10149780
int set_hbaddr(SOCKET s, char *host, int port, sockaddr_in *saddr); // 0x10149470
int get_sockaddrin(char *host, int port, sockaddr_in *saddr, hostent **savehent); // 0x10149490
unsigned char encode_ct(unsigned char c); // 0x101495e0
void gs_encode(unsigned char *ins, int size, unsigned char *result); // 0x10149530
void gs_encrypt(unsigned char *key, int key_len, unsigned char *buffer, int buffer_len); // 0x10149610
void buffer_send(qr_implementation_s *qrec, sockaddr *sender, char *outbuf, char *newdata); // 0x10149bf0
void packet_send(qr_implementation_s *qrec, sockaddr *sender, char *buffer); // 0x10149d30

extern qr_implementation_s g_10188e88;  // static_rec
extern qr_implementation_s *g_10188f94; // current_rec
extern char g_110d0018[256];
char *value_for_key(char *s, char *key); // 0x10149a80
void send_basic(qr_implementation_s *qrec, sockaddr *sender, char *outbuf); // 0x10149b80
void send_info(qr_implementation_s *qrec, sockaddr *sender, char *outbuf); // 0x10149dd0
void send_rules(qr_implementation_s *qrec, sockaddr *sender, char *outbuf); // 0x10149e40
void send_players(qr_implementation_s *qrec, sockaddr *sender, char *outbuf); // 0x10149eb0
void send_echo(qr_implementation_s *qrec, sockaddr *sender, char *outbuf, char *echostr); // 0x10149f20
void send_final(qr_implementation_s *qrec, sockaddr *sender, char *outbuf, char *validation); // 0x10149f80

extern char *g_10188e6c[7]; // query names
extern char g_10189028[];
extern char g_102411a0[];
extern int g_110d0118;
extern char g_110d011c[2][256];

// FUNCTION: LOGS 0x10149040
int qr_init(qr_implementation_s **qrec, char *ip, int baseport, char *gamename, char *secret_key,
            qr_querycallback_t basic, qr_querycallback_t info, qr_querycallback_t rules, qr_querycallback_t players, void *udata)
{
    sockaddr_in saddr;
    int saddrlen;
    SOCKET querysock;
    int lasterror;
    int maxport;
    if (qrec)
        *qrec = 0;
    SocketStartUp();
    querysock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (querysock != INVALID_SOCKET) {
    maxport = baseport + 100;
    while (baseport < maxport) {
        get_sockaddrin(ip, baseport, &saddr, 0);
        if (saddr.sin_addr.s_addr == htonl(0x7f000001))
            saddr.sin_addr.s_addr = 0;
        lasterror = bind(querysock, (sockaddr *)&saddr, sizeof(saddr));
        if (lasterror == 0)
            break;
        baseport++;
    }
    if (lasterror != 0)
        return 2;
    if (baseport == 0) {
        saddrlen = sizeof(saddr);
        lasterror = getsockname(querysock, (sockaddr *)&saddr, &saddrlen);
        if (lasterror)
            return 2;
        baseport = ntohs(saddr.sin_port);
    }
    qr_init_rec(qrec, baseport, querysock, querysock, gamename, secret_key, basic, info, rules, players, udata);
    if (!qrec)
        qrec = &g_10188f94;
    return set_hbaddr(querysock, "master.gamespy.com", 27900, &(*qrec)->hbaddr);
    }
    return 1;
}

// FUNCTION: LOGS 0x10149190
void qr_init_rec(qr_implementation_s **qrec, int qport, SOCKET hbsock, SOCKET querysock, char *gamename, char *secret_key,
                 qr_querycallback_t basic, qr_querycallback_t info, qr_querycallback_t rules, qr_querycallback_t players, void *udata)
{
    qr_implementation_s *cr;
    if (qrec == NULL) {
        cr = &g_10188e88;
    } else {
        *qrec = (qr_implementation_s *)malloc(sizeof(qr_implementation_s));
        cr = *qrec;
    }
    strcpy(cr->gamename, gamename);
    strcpy(cr->secret_key, secret_key);
    cr->qport = qport;
    cr->lastheartbeat = 0;
    cr->hbsock = hbsock;
    cr->querysock = querysock;
    cr->queryid = 1;
    cr->packetnumber = 0;
    cr->no_query = 1;
    cr->cdkeyprocess = NULL;
    cr->m_104 = 0;
    cr->udata = udata;
    cr->qr_basic_callback = basic;
    cr->qr_info_callback = info;
    cr->qr_players_callback = players;
    cr->qr_rules_callback = rules;
}

// FUNCTION: LOGS 0x10149280
void qr_process_queries(qr_implementation_s *qrec)
{
    if (qrec == NULL)
        qrec = g_10188f94;
    qr_check_send_heartbeat(qrec);
    qr_check_queries(qrec);
}

// FUNCTION: LOGS 0x101492a0
void qr_check_queries(qr_implementation_s *qrec)
{
    fd_set set;
    sockaddr saddr;
    int saddrlen = sizeof(saddr);
    timeval timeout = {0, 0};
    int error;
    if (!qrec->qport)
        return;
    FD_ZERO(&set);
    FD_SET(qrec->querysock, &set);
    while (1) {
        error = select(FD_SETSIZE, &set, NULL, NULL, &timeout);
        if (error == SOCKET_ERROR || error == 0)
            return;
        error = recvfrom(qrec->querysock, g_110d0018, 255, 0, &saddr, &saddrlen);
        if (error != SOCKET_ERROR) {
            g_110d0018[error] = 0;
            qr_parse_query(qrec, g_110d0018, error, &saddr);
        }
    }
}

// FUNCTION: LOGS 0x10149340
void qr_check_send_heartbeat(qr_implementation_s *qrec)
{
    unsigned long tc = current_time();
    if (qrec->hbsock == INVALID_SOCKET)
        return;
    if (tc - qrec->lastheartbeat > 300000 || qrec->lastheartbeat == 0 || tc < qrec->lastheartbeat) {
        send_heartbeat(qrec, 0);
    } else if (qrec->no_query > 0 && tc - qrec->lastheartbeat > 30000) {
        send_heartbeat(qrec, 0);
        qrec->no_query++;
        if (qrec->no_query > 10)
            qrec->no_query = 0;
    }
}

// FUNCTION: LOGS 0x101493c0
void qr_send_statechanged(qr_implementation_s *qrec)
{
    if (qrec == NULL)
        qrec = g_10188f94;
    send_heartbeat(qrec, 1);
}

// FUNCTION: LOGS 0x101493e0
void qr_send_exiting(qr_implementation_s *qrec)
{
    if (qrec == NULL)
        qrec = g_10188f94;
    send_heartbeat(qrec, 2);
}

// FUNCTION: LOGS 0x10149400
void qr_shutdown(qr_implementation_s *qrec)
{
    if (qrec == NULL)
        qrec = g_10188f94;
    if (qrec->querysock != INVALID_SOCKET && qrec->qport)
        closesocket(qrec->querysock);
    if (qrec->hbsock != INVALID_SOCKET && qrec->hbsock != qrec->querysock)
        closesocket(qrec->hbsock);
    qrec->hbsock = INVALID_SOCKET;
    qrec->querysock = INVALID_SOCKET;
    qrec->lastheartbeat = 0;
    if (qrec != &g_10188e88)
        free(qrec);
    SocketShutDown();
}

// FUNCTION: LOGS 0x10149470
int set_hbaddr(SOCKET s, char *host, int port, sockaddr_in *saddr)
{
    get_sockaddrin(host, port, saddr, NULL);
    return 0;
}

// FUNCTION: LOGS 0x10149490
int get_sockaddrin(char *host, int port, sockaddr_in *saddr, hostent **savehent)
{
    hostent *hent;
    saddr->sin_family = AF_INET;
    saddr->sin_port = htons((unsigned short)port);
    if (host == NULL)
        saddr->sin_addr.s_addr = INADDR_ANY;
    else
        saddr->sin_addr.s_addr = inet_addr(host);
    if (saddr->sin_addr.s_addr == INADDR_NONE && strcmp(host, "255.255.255.255") != 0) {
        hent = gethostbyname(host);
        if (!hent)
            return 0;
        saddr->sin_addr.s_addr = *(unsigned long *)hent->h_addr_list[0];
    }
    if (savehent != NULL)
        *savehent = hent;
    return 1;
}

// FUNCTION: LOGS 0x10149530
void gs_encode(unsigned char *ins, int size, unsigned char *result)
{
    int i, pos;
    unsigned char trip[3];
    unsigned char kwart[4];
    i = 0;
    while (i < size) {
        for (pos = 0; pos <= 2; pos++, i++) {
            if (i < size)
                trip[pos] = *ins++;
            else
                trip[pos] = '\0';
        }
        kwart[0] = trip[0] >> 2;
        kwart[1] = ((trip[0] & 3) << 4) + (trip[1] >> 4);
        kwart[2] = ((trip[1] & 15) << 2) + (trip[2] >> 6);
        kwart[3] = trip[2] & 63;
        for (pos = 0; pos <= 3; pos++)
            *result++ = encode_ct(kwart[pos]);
    }
    *result = '\0';
}

// FUNCTION: LOGS 0x101495e0
unsigned char encode_ct(unsigned char c)
{
    if (c < 26)
        return ('A' + c);
    if (c < 52)
        return ('a' + c - 26);
    if (c < 62)
        return ('0' + c - 52);
    if (c == 62)
        return ('+');
    if (c == 63)
        return ('/');
    return 0;
}

// FUNCTION: LOGS 0x10149610
void gs_encrypt(unsigned char *key, int key_len, unsigned char *buffer_ptr, int buffer_len)
{
    short counter;
    unsigned char x, y, xorIndex;
    unsigned char state[256];
    for (counter = 0; counter < 256; counter++)
        state[counter] = (unsigned char)counter;
    x = 0;
    y = 0;
    for (counter = 0; counter < 256; counter++) {
        y = (key[x] + state[counter] + y) % 256;
        x = (x + 1) % key_len;
        swap_byte(&state[counter], &state[y]);
    }
    x = 0;
    y = 0;
    for (counter = 0; counter < buffer_len; counter++) {
        x = (x + buffer_ptr[counter] + 1) % 256;
        y = (state[x] + y) % 256;
        swap_byte(&state[x], &state[y]);
        xorIndex = (state[x] + state[y]) % 256;
        buffer_ptr[counter] ^= state[xorIndex];
    }
}

// STUB: LOGS 0x10149780 order of two reloads after the inlined strcpy
void qr_parse_query(qr_implementation_s *qrec, char *query, int len, sockaddr *sender)
{
    char buffer[1400] = "";
    char validation[256] = "";
    int found = 0;
    int i;
    char *value;
    unsigned long tc, credit;
    if (qrec == NULL)
        qrec = g_10188f94;
    if (query[0] == ';') {
        if (qrec->cdkeyprocess != NULL)
            qrec->cdkeyprocess(query, len, sender);
        return;
    }
    qrec->queryid++;
    qrec->packetnumber = 0;
    if (qrec->no_query > 0)
        qrec->no_query = 0;
    tc = current_time();
    credit = ((tc - qrec->m_100) * 150 + 500) / 1000;
    if (credit > qrec->m_104)
        qrec->m_104 = 0;
    else
        qrec->m_104 -= credit;
    if (qrec->m_104 > 2500) {
        sendto(qrec->querysock, g_10189028, 3, 0, sender, sizeof(sockaddr_in));
        return;
    }
    qrec->m_104 += 10;
    qrec->m_100 = tc;
    if (value_for_key(query, "queryid"))
        return;
    char **q;
    for (i = 0, q = g_10188e6c; i + 1 <= 7 && found < 4; q++, i++) {
        value = value_for_key(query, *q);
        if (value) {
            found++;
            switch (i) {
            case 0:
                send_basic(qrec, sender, buffer);
                break;
            case 1:
                send_info(qrec, sender, buffer);
                break;
            case 2:
                send_rules(qrec, sender, buffer);
                break;
            case 3:
                send_players(qrec, sender, buffer);
                break;
            case 4:
                send_basic(qrec, sender, buffer);
                send_info(qrec, sender, buffer);
                send_rules(qrec, sender, buffer);
                send_players(qrec, sender, buffer);
                found = 4;
                break;
            case 5:
                send_echo(qrec, sender, buffer, value);
                break;
            case 6:
                strcpy(validation, value);
                break;
            }
        }
    }
    send_final(qrec, sender, buffer, validation);
}

// FUNCTION: LOGS 0x10149a80
char *value_for_key(char *s, char *key)
{
    char *pos, *pos2;
    char keyspec[256] = "\\";
    g_110d0118 ^= 1;
    strcat(keyspec, key);
    strcat(keyspec, "\\");
    pos = strstr(s, keyspec);
    if (!pos)
        return NULL;
    pos += strlen(keyspec);
    pos2 = g_110d011c[g_110d0118];
    while (*pos && *pos != '\\')
        *pos2++ = *pos++;
    *pos2 = '\0';
    return g_110d011c[g_110d0118];
}

// FUNCTION: LOGS 0x10149b80
void send_basic(qr_implementation_s *qrec, sockaddr *sender, char *outbuf)
{
    char keyvals[1400] = {g_102411a0[0]};
    qrec->qr_basic_callback(keyvals, sizeof(keyvals), qrec->udata);
    buffer_send(qrec, sender, outbuf, keyvals);
}

// FUNCTION: LOGS 0x10149bf0
void buffer_send(qr_implementation_s *qrec, sockaddr *sender, char *outbuf, char *newdata)
{
    char *pos, *lastkey;
    int bcount = 0;
    if (strlen(outbuf) + strlen(newdata) < 1350) {
        strcat(outbuf, newdata);
    } else {
        if (strlen(newdata) > 1350) {
            lastkey = pos = newdata;
            while (pos - newdata < 1350) {
                if (*pos == '\\') {
                    if (bcount % 2 == 0)
                        lastkey = pos;
                    bcount++;
                }
                pos++;
            }
            if (lastkey == newdata)
                return;
            *lastkey = 0;
            buffer_send(qrec, sender, outbuf, newdata);
            *lastkey = '\\';
            buffer_send(qrec, sender, outbuf, lastkey);
        } else {
            packet_send(qrec, sender, outbuf);
            strcpy(outbuf, newdata);
        }
    }
}

// FUNCTION: LOGS 0x10149d30
void packet_send(qr_implementation_s *qrec, sockaddr *sender, char *buffer)
{
    char keyval[80];
    if (strlen(buffer) == 0)
        return;
    qrec->packetnumber++;
    sprintf(keyval, "\\queryid\\%d.%d", qrec->queryid, qrec->packetnumber);
    strcat(buffer, keyval);
    sendto(qrec->querysock, buffer, strlen(buffer), 0, sender, sizeof(sockaddr_in));
    buffer[0] = 0;
}

// FUNCTION: LOGS 0x10149dd0
void send_info(qr_implementation_s *qrec, sockaddr *sender, char *outbuf)
{
    char keyvals[1400] = {g_102411a0[0]};
    qrec->qr_info_callback(keyvals, sizeof(keyvals), qrec->udata);
    buffer_send(qrec, sender, outbuf, keyvals);
}

// FUNCTION: LOGS 0x10149e40
void send_rules(qr_implementation_s *qrec, sockaddr *sender, char *outbuf)
{
    char keyvals[1400] = {g_102411a0[0]};
    qrec->qr_rules_callback(keyvals, sizeof(keyvals), qrec->udata);
    buffer_send(qrec, sender, outbuf, keyvals);
}

// FUNCTION: LOGS 0x10149eb0
void send_players(qr_implementation_s *qrec, sockaddr *sender, char *outbuf)
{
    char keyvals[1400] = {g_102411a0[0]};
    qrec->qr_players_callback(keyvals, sizeof(keyvals), qrec->udata);
    buffer_send(qrec, sender, outbuf, keyvals);
}

// FUNCTION: LOGS 0x10149f20
void send_echo(qr_implementation_s *qrec, sockaddr *sender, char *outbuf, char *echostr)
{
    char keyvals[1400];
    if (strlen(echostr) > 50)
        return;
    sprintf(keyvals, "\\echoresponse\\%s", echostr);
    buffer_send(qrec, sender, outbuf, keyvals);
}

// FUNCTION: LOGS 0x10149f80
void send_final(qr_implementation_s *qrec, sockaddr *sender, char *outbuf, char *validation)
{
    char keyvals[256];
    char encrypted_val[128];
    char encoded_val[200];
    int keylen;
    if (validation[0]) {
        keylen = strlen(validation);
        if (keylen > 128)
            return;
        strcpy(encrypted_val, validation);
        gs_encrypt((unsigned char *)qrec->secret_key, strlen(qrec->secret_key), (unsigned char *)encrypted_val, keylen);
        gs_encode((unsigned char *)encrypted_val, keylen, (unsigned char *)encoded_val);
        // matches only as a call without variadic arguments (the original is C, probably without a prototype)
        ((int (__cdecl *)(char *, const char *, char *, unsigned long))sprintf)(keyvals, "\\validate\\%s\\weight\\%d", encoded_val, qrec->m_104);
        buffer_send(qrec, sender, outbuf, keyvals);
    }
    sprintf(keyvals, "\\final\\");
    buffer_send(qrec, sender, outbuf, keyvals);
    packet_send(qrec, sender, outbuf);
}

// FUNCTION: LOGS 0x1014a0a0
void send_heartbeat(qr_implementation_s *qrec, int statechanged)
{
    char buf[256];
    sprintf(buf, "\\heartbeat\\%d\\gamename\\%s", qrec->qport, qrec->gamename);
    if (statechanged)
        sprintf(buf + strlen(buf), "\\statechanged\\%d", statechanged);
    sendto(qrec->hbsock, buf, strlen(buf), 0, (sockaddr *)&qrec->hbaddr, sizeof(sockaddr_in));
    qrec->lastheartbeat = current_time();
}

// logs.dll: GameSpy SDK, server list engine (list state machine, master server and LAN queries).
#include <winsock.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void (*ArrayElementFreeFn)(void *elem);
typedef int (*ArrayCompareFn)(const void *a, const void *b);
typedef int (*TableHashFn)(const void *elem, int numbuckets);
typedef struct DArrayImplementation *DArray;
typedef struct HashImplementation *HashTable;

struct GServer {
    unsigned long ip;           // +0x00
    unsigned short port;        // +0x04
    short ping;                 // +0x06
    int querytype;              // +0x08
    HashTable keyvals;          // +0x0c
    HashTable keylist;          // +0x10
};

struct UpdateInfo {
    SOCKET s;                   // +0x00
    GServer *currentserver;     // +0x04
    unsigned long starttime;    // +0x08
    sockaddr_in addr;           // +0x0c
};

struct crypt_key {
    unsigned int F[256];        // +0x000
    unsigned int x_stack[16];   // +0x400
    unsigned int y_stack[16];   // +0x440
    unsigned int z_stack[16];   // +0x480
    int index;                  // +0x4c0
    unsigned int x, y, z;       // +0x4c4
    unsigned int tree_num;      // +0x4d0
    unsigned int keystream[16]; // +0x4d4
    unsigned char *keyptr;      // +0x514
};

struct GServerList {
    int state;                  // +0x00
    DArray servers;             // +0x04
    UpdateInfo *updatelist;     // +0x08
    char gamename[32];          // +0x0c
    char seckey[32];            // +0x2c
    char enginename[32];        // +0x4c
    int maxupdates;             // +0x6c
    int nextupdate;             // +0x70
    int abortupdate;            // +0x74
    void (*callback)(GServerList *list, int msg, void *instance, void *param1, void *param2); // +0x78
    void *instance;             // +0x7c
    char *sortkey;              // +0x80
    int sortascending;          // +0x84
    SOCKET slsocket;            // +0x88
    unsigned long lanstarttime; // +0x8c
    int querytype;              // +0x90
    HashTable keylist;          // +0x94
    int oldcount;               // +0x98
    crypt_key cryptkey;         // +0x9c
    int groupstate;             // +0x5b4
};

DArray ArrayNew(int elemSize, int numElemsToAllocate, ArrayElementFreeFn elemFreeFn); // 0x1014c150
void ArrayFree(DArray array); // 0x1014c1b0
int ArrayLength(DArray array); // 0x1014b1c0
void *ArrayNth(DArray array, int n); // 0x1014c210
void ArrayAppend(DArray array, const void *newElem); // 0x1014c230
HashTable HashNew(int elemSize, int nBuckets, int nChains, TableHashFn hashFn, ArrayCompareFn compFn, ArrayElementFreeFn freeFn); // 0x1014bff0
void HashFree(HashTable table); // 0x1014c060
void HashEnter(HashTable table, const void *newElem); // 0x1014c0a0
void SocketStartUp(); // 0x1014bc60
void SocketShutDown(); // 0x1014bc80
void msleep(unsigned long msec); // 0x1014bc50
unsigned long current_time(); // 0x10130d40
char *goastrdup(const char *src); // 0x1014bc90
void gs_encode2(unsigned char *ins, int size, unsigned char *result); // 0x1014c4c0
void gs_encrypt2(unsigned char *key, int key_len, unsigned char *buffer_ptr, int buffer_len); // 0x1014c570
void crypt_init(unsigned char *data, unsigned int len, crypt_key *key); // 0x1014c9b0
void crypt_docrypt(crypt_key *key, unsigned char *data, int len); // 0x1014ca70

GServer *ServerNew(unsigned long ip, unsigned short port, int querytype, HashTable keylist); // 0x1014b470
GServer *ServerNewData(char **fields, int nfields, char *buf, int querytype, HashTable keylist); // 0x1014b210
void ServerParseKeyVals(GServer *server, char *keyvals); // 0x1014b510
char *ServerGetAddress(GServer *server); // 0x1014b630
int ServerGetQueryPort(GServer *server); // 0x1014b640
unsigned long ServerGetIP(GServer *server); // 0x1014b1c0
int KeyValHashKeyHash(const void *elem, int numbuckets); // 0x1014b7a0
int KeyValHashKeyCompare(const void *a, const void *b); // 0x1014b820
void KeyValHashFree(void *elem); // 0x1014b850

int InitUpdateList(GServerList *list); // 0x1014a350
int CreateServerListSocket(GServerList *list); // 0x1014a3c0
int SendListRequest(GServerList *list, char *filter); // 0x1014a470
void ServerListModeChange(GServerList *list, int newstate); // 0x1014a620
void DoSyncLoop(GServerList *list); // 0x1014a640
GServer *ServerListAddServer(GServerList *list, unsigned long ip, unsigned short port, int querytype); // 0x1014a670
int ServerListFindServer(GServerList *list, unsigned long ip, int port); // 0x1014a6c0
int ServerListFindServerMax(GServerList *list, unsigned long ip, int port, int count); // 0x1014a6f0
int ServerListThink(GServerList *list); // 0x1014a750
int ServerListLANList(GServerList *list); // 0x1014a7a0
int ServerListReadList(GServerList *list); // 0x1014a8d0
int ParseGroupServer(GServerList *list, char *buf, int len); // 0x1014abe0
GServer *ServerListAddGroup(GServerList *list, char **fields, int nfields, char *buf, int querytype); // 0x1014adb0
int SkipFields(char *buf, int len, int count); // 0x1014adf0
int ServerListQueryLoop(GServerList *list); // 0x1014ae30
int FreeUpdateList(GServerList *list); // 0x1014b160
int ServerListHalt(GServerList *list); // 0x1014b1a0
int ServerListCount(GServerList *list); // 0x1014b1d0
void ServerFree(void *elem); // 0x1014b1f0
int ServerListUpdate2(GServerList *list, int async, char *filter, int querytype); // 0x1014a2c0

// The SDK is C and called sprintf without a prototype here, so the compiler did not see it as variadic.
#define sprintf_5 ((int (__cdecl *)(char *, const char *, char *, int, char *))sprintf)

extern int g_101890a0;          // game version sent to the master server
extern char g_101890a4[];       // "master.gamespy.com"
extern char *g_101890e4[];      // query strings
extern int g_101610b0[];        // their lengths
extern int g_110d0b1c;          // number of group fields
extern char *g_110d0b20[20];    // group field names
extern int g_110d0b70;          // bytes left in the list buffer
extern char g_102411a0[];        // ""
extern char g_110d031c[2048];   // list buffer

// FUNCTION: LOGS 0x1014a140
GServerList *ServerListNew(char *gamename, char *enginename, char *seckey, int maxconcupdates, void *callback, int calltype, void *instance)
{
    GServerList *list;
    list = (GServerList *)malloc(sizeof(GServerList));
    list->state = 0;
    list->servers = ArrayNew(sizeof(GServer *), 64, ServerFree);
    list->keylist = HashNew(sizeof(char *), 500, 4, KeyValHashKeyHash, KeyValHashKeyCompare, KeyValHashFree);
    list->maxupdates = maxconcupdates;
    list->updatelist = (UpdateInfo *)malloc(maxconcupdates * sizeof(UpdateInfo));
    memset(list->updatelist, 0, maxconcupdates * sizeof(UpdateInfo));
    strcpy(list->gamename, gamename);
    strcpy(list->seckey, seckey);
    strcpy(list->enginename, enginename);
    list->callback = (void (*)(GServerList *, int, void *, void *, void *))callback;
    list->instance = instance;
    list->sortkey = g_102411a0;
    list->oldcount = 0;
    SocketStartUp();
    return list;
}

// FUNCTION: LOGS 0x1014a260
void ServerListFree(GServerList *list)
{
    ArrayFree(list->servers);
    HashFree(list->keylist);
    free(list->updatelist);
    free(list);
    SocketShutDown();
}

// FUNCTION: LOGS 0x1014a2a0
int ServerListUpdate(GServerList *list, int async)
{
    return ServerListUpdate2(list, async, NULL, 5);
}

// FUNCTION: LOGS 0x1014a2c0
int ServerListUpdate2(GServerList *list, int async, char *filter, int querytype)
{
    int error;
    if (list->state != 0)
        return 4;
    list->querytype = querytype;
    error = CreateServerListSocket(list);
    if (error)
        return error;
    error = SendListRequest(list, filter);
    if (error)
        return error;
    if (querytype != 6 && querytype != 7) {
        error = InitUpdateList(list);
        if (error)
            return error;
    }
    list->nextupdate = 0;
    list->abortupdate = 0;
    list->oldcount = ServerListCount(list);
    list->cryptkey.index = -1;
    if (!async)
        DoSyncLoop(list);
    return 0;
}

// FUNCTION: LOGS 0x1014a350
int InitUpdateList(GServerList *list)
{
    int i;
    for (i = 0; i < list->maxupdates; i++) {
        list->updatelist[i].s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (list->updatelist[i].s == INVALID_SOCKET) {
            if (i == 0)
                return 1;
            list->maxupdates = i;
            break;
        }
        list->updatelist[i].currentserver = NULL;
        list->updatelist[i].starttime = 0;
    }
    return 0;
}

// FUNCTION: LOGS 0x1014a3c0
int CreateServerListSocket(GServerList *list)
{
    sockaddr_in saddr;
    hostent *hent;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(28900);
    saddr.sin_addr.s_addr = inet_addr(g_101890a4);
    if (saddr.sin_addr.s_addr == INADDR_NONE) {
        hent = gethostbyname(g_101890a4);
        if (!hent)
            return 2;
        saddr.sin_addr.s_addr = *(unsigned long *)hent->h_addr_list[0];
    }
    list->slsocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (list->slsocket == INVALID_SOCKET)
        return 1;
    if (connect(list->slsocket, (sockaddr *)&saddr, sizeof(saddr)) != 0) {
        closesocket(list->slsocket);
        return 3;
    }
    return 0;
}

// STUB: LOGS 0x1014a470 base/index order in tmp[i] ^= seckey[i]
int SendListRequest(GServerList *list, char *filter)
{
    char data[256];
    char result[64];
    char *tmp, *cmp;
    int len, i;
    len = recv(list->slsocket, data, sizeof(data) - 1, 0);
    if (len == SOCKET_ERROR)
        return 3;
    data[len] = 0;
    tmp = strstr(data, "\\secure\\");
    if (!tmp)
        return 5;
    tmp += 8;
    gs_encrypt2((unsigned char *)list->seckey, 6, (unsigned char *)tmp, 6);
    for (i = 0; i < 6; i++)
        ((unsigned char *)tmp)[i] ^= ((unsigned char *)list->seckey)[i];
    gs_encode2((unsigned char *)tmp, 6, (unsigned char *)result);
    sprintf_5(data, "\\gamename\\%s\\gamever\\%d\\location\\0\\validate\\%s\\enctype\\2\\final\\\\queryid\\1.1\\",
            list->enginename, g_101890a0, result);
    len = send(list->slsocket, data, strlen(data), 0);
    if (len == SOCKET_ERROR || len == 0)
        return 3;
    if (list->querytype == 6) {
        cmp = "groups";
        list->groupstate = 0;
    } else if (list->querytype == 7) {
        cmp = "info2";
        list->groupstate = 0;
    } else {
        cmp = "cmp";
    }
    if (filter)
        sprintf(data, "\\list\\%s\\gamename\\%s\\where\\%s\\final\\", cmp, list->gamename, filter);
    else
        sprintf(data, "\\list\\%s\\gamename\\%s\\final\\", cmp, list->gamename);
    len = send(list->slsocket, data, strlen(data), 0);
    if (len == SOCKET_ERROR || len == 0)
        return 3;
    ServerListModeChange(list, 1);
    return 0;
}

// FUNCTION: LOGS 0x1014a620
void ServerListModeChange(GServerList *list, int newstate)
{
    list->state = newstate;
    list->callback(list, 1, list->instance, NULL, NULL);
}

// FUNCTION: LOGS 0x1014a640
void DoSyncLoop(GServerList *list)
{
    while (list->state != 0) {
        ServerListThink(list);
        msleep(10);
    }
}

// FUNCTION: LOGS 0x1014a670
GServer *ServerListAddServer(GServerList *list, unsigned long ip, unsigned short port, int querytype)
{
    GServer *server;
    if (!list)
        return NULL;
    server = ServerNew(ip, port, querytype, list->keylist);
    ArrayAppend(list->servers, &server);
    return server;
}

// FUNCTION: LOGS 0x1014a6c0
int ServerListFindServer(GServerList *list, unsigned long ip, int port)
{
    return ServerListFindServerMax(list, ip, port, ArrayLength(list->servers));
}

// FUNCTION: LOGS 0x1014a6f0
int ServerListFindServerMax(GServerList *list, unsigned long ip, int port, int count)
{
    int i;
    GServer *server;
    for (i = 0; i < count; i++) {
        server = *(GServer **)ArrayNth(list->servers, i);
        if (port == ServerGetQueryPort(server) && ServerGetIP(server) == ip)
            return i;
    }
    return -1;
}

// FUNCTION: LOGS 0x1014a750
int ServerListThink(GServerList *list)
{
    if (!list)
        return 5;
    switch (list->state) {
    case 0:
        return 0;
    case 1:
        return ServerListReadList(list);
    case 2:
        return ServerListLANList(list);
    case 3:
        return ServerListQueryLoop(list);
    }
    return 0;
}

// FUNCTION: LOGS 0x1014a7a0
int ServerListLANList(GServerList *list)
{
    timeval timeout = {0, 0};
    int saddrlen = sizeof(sockaddr_in);
    char indata[1500];
    sockaddr_in saddr;
    fd_set set;
    int error;
    while (1) {
        FD_ZERO(&set);
        FD_SET(list->slsocket, &set);
        error = select(FD_SETSIZE, &set, NULL, NULL, &timeout);
        if (error == SOCKET_ERROR || error == 0)
            break;
        error = recvfrom(list->slsocket, indata, sizeof(indata) - 1, 0, (sockaddr *)&saddr, &saddrlen);
        if (error == SOCKET_ERROR)
            continue;
        indata[sizeof(indata) - 1] = 0;
        if (!strstr(indata, "\\final\\"))
            continue;
        if (ServerListFindServer(list, saddr.sin_addr.s_addr, ntohs(saddr.sin_port)) == -1)
            ServerListAddServer(list, saddr.sin_addr.s_addr, ntohs(saddr.sin_port), 5);
    }
    if (current_time() - list->lanstarttime > 3000) {
        closesocket(list->slsocket);
        list->slsocket = INVALID_SOCKET;
        ServerListModeChange(list, 3);
    }
    return 0;
}

// FUNCTION: LOGS 0x1014a8d0
int ServerListReadList(GServerList *list)
{
    fd_set set;
    timeval timeout = {0, 0};
    int len, i;
    char *p;
    unsigned long ip;
    unsigned short port;
    FD_ZERO(&set);
    FD_SET(list->slsocket, &set);
    if (select(FD_SETSIZE, &set, NULL, NULL, &timeout) <= 0)
        return 0;
    len = recv(list->slsocket, g_110d031c + g_110d0b70, 2047 - g_110d0b70, 0);
    if (len == SOCKET_ERROR || len == 0) {
        closesocket(list->slsocket);
        list->slsocket = INVALID_SOCKET;
        g_110d0b70 = 0;
        ServerListHalt(list);
        ServerListModeChange(list, 3);
        return 3;
    }
    if (list->cryptkey.index != -1)
        crypt_docrypt(&list->cryptkey, (unsigned char *)g_110d031c + g_110d0b70, len);
    g_110d0b70 += len;
    p = g_110d031c;
    if (list->cryptkey.index == -1) {
        if (g_110d0b70 > (g_110d031c[0] ^ 0xec)) {
            g_110d031c[0] ^= 0xec;
            len = strlen(list->seckey);
            for (i = 0; i < len; i++)
                g_110d031c[i + 1] ^= list->seckey[i];
            crypt_init((unsigned char *)g_110d031c + 1, g_110d031c[0], &list->cryptkey);
            p = g_110d031c + g_110d031c[0] + 1;
            crypt_docrypt(&list->cryptkey, (unsigned char *)p, g_110d0b70 - (p - g_110d031c));
        }
    }
    if (list->cryptkey.index != -1) {
        while (p - g_110d031c <= g_110d0b70 - 6) {
            if (strncmp(p, "\\final\\", 7) == 0 || list->abortupdate) {
                closesocket(list->slsocket);
                list->slsocket = INVALID_SOCKET;
                g_110d0b70 = 0;
                if (list->querytype != 6 && list->querytype != 7)
                    ServerListModeChange(list, 3);
                else
                    ServerListModeChange(list, 0);
                return 0;
            }
            if (g_110d0b70 < 6)
                break;
            if (list->querytype != 6 && list->querytype != 7) {
                memcpy(&ip, p, 4);
                p += 4;
                memcpy(&port, p, 2);
                p += 2;
                if (ServerListFindServerMax(list, ip, ntohs(port), list->oldcount) == -1)
                    ServerListAddServer(list, ip, ntohs(port), list->querytype);
            } else {
                len = ParseGroupServer(list, p, g_110d0b70 - (p - g_110d031c));
                if (len < 0)
                    list->abortupdate = 1;
                else if (len == 0)
                    break;
                else
                    p += len;
            }
        }
    }
    g_110d0b70 -= p - g_110d031c;
    memmove(g_110d031c, p, g_110d0b70);
    return 0;
}

// FUNCTION: LOGS 0x1014abe0
int ParseGroupServer(GServerList *list, char *buf, int len)
{
    char tmp[64];
    int i, n;
    switch (list->groupstate) {
    case 2: {
        GServer *server;
        n = SkipFields(buf, len, g_110d0b1c + 1);
        if (n == -1)
            return 0;
        server = ServerListAddGroup(list, g_110d0b20, g_110d0b1c, buf, list->querytype);
        buf[n - 1] = '\\';
        list->callback(list, 2, list->instance, server, NULL);
        return n - 1;
    }
    case 1: {
        char *key;
        n = SkipFields(buf, len, 2);
        if (n == -1)
            return 0;
        strncpy(tmp, buf + 1, n - 2);
        tmp[n - 2] = 0;
        key = goastrdup(tmp);
        HashEnter(list->keylist, &key);
        for (i = 0; i < g_110d0b1c; i++) {
            if (g_110d0b20[i] == NULL) {
                g_110d0b20[i] = key;
                if (i == g_110d0b1c - 1)
                    list->groupstate = 2;
                return n - 1;
            }
        }
        break;
    }
    case 0:
        n = SkipFields(buf, len, 3);
        if (n == -1)
            return 0;
        if (n < 12)
            return -1;
        strncpy(tmp, buf + 12, n - 12);
        tmp[n - 13] = 0;
        g_110d0b1c = atoi(tmp);
        if (g_110d0b1c > 20)
            break;
        list->groupstate = 1;
        for (i = 0; i < g_110d0b1c; i++)
            g_110d0b20[i] = NULL;
        return n - 1;
    }
    return -1;
}

// FUNCTION: LOGS 0x1014adb0
GServer *ServerListAddGroup(GServerList *list, char **fields, int nfields, char *buf, int querytype)
{
    GServer *server;
    server = ServerNewData(fields, nfields, buf, querytype, list->keylist);
    ArrayAppend(list->servers, &server);
    return server;
}

// FUNCTION: LOGS 0x1014adf0
int SkipFields(char *buf, int len, int count)
{
    char *p = buf;
    while (count && p != buf + len) {
        if (*p == '\\')
            count--;
        p++;
    }
    if (!count)
        return p - buf;
    return -1;
}

// FUNCTION: LOGS 0x1014ae30
int ServerListQueryLoop(GServerList *list)
{
    int i, scount = 0, error, final;
    fd_set set;
    timeval timeout = {0, 0};
    char indata[1500];
    sockaddr_in saddr;
    int saddrlen = sizeof(saddr);
    GServer *server;
    FD_ZERO(&set);
    for (i = 0; i < list->maxupdates; i++) {
        if (list->updatelist[i].currentserver != NULL) {
            scount++;
            FD_SET(list->updatelist[i].s, &set);
        }
    }
    if (scount > 0) {
        error = select(FD_SETSIZE, &set, NULL, NULL, &timeout);
        if (error != SOCKET_ERROR && error != 0) {
            for (i = 0; i < list->maxupdates; i++) {
                if (list->updatelist[i].currentserver != NULL && FD_ISSET(list->updatelist[i].s, &set)) {
                    saddrlen = sizeof(saddr);
                    error = recvfrom(list->updatelist[i].s, indata, sizeof(indata) - 1, 0, (sockaddr *)&saddr, &saddrlen);
                    if (error != SOCKET_ERROR) {
                        if (saddr.sin_addr.s_addr != list->updatelist[i].addr.sin_addr.s_addr ||
                            saddr.sin_port != list->updatelist[i].addr.sin_port)
                            continue;
                        indata[error] = 0;
                        final = strstr(indata, "\\final\\") != NULL;
                        server = list->updatelist[i].currentserver;
                        if (server->ping == 9999)
                            server->ping = (short)(current_time() - list->updatelist[i].starttime);
                        ServerParseKeyVals(server, indata);
                        if (final) {
                            list->callback(list, 2, list->instance, server,
                                           (void *)(list->nextupdate * 100 / ArrayLength(list->servers)));
                            list->updatelist[i].currentserver = NULL;
                        }
                    } else {
                        WSAGetLastError();
                        list->updatelist[i].currentserver = NULL;
                    }
                }
            }
        }
    }
    for (i = 0; i < list->maxupdates; i++) {
        if (list->updatelist[i].currentserver != NULL && current_time() - list->updatelist[i].starttime > 3000)
            list->updatelist[i].currentserver = NULL;
    }
    if (list->abortupdate || (list->nextupdate >= ArrayLength(list->servers) && scount == 0)) {
        FreeUpdateList(list);
        ServerListModeChange(list, 0);
        return 0;
    }
    for (i = 0; i < list->maxupdates && list->nextupdate < ArrayLength(list->servers); i++) {
        if (list->updatelist[i].currentserver == NULL) {
            server = *(GServer **)ArrayNth(list->servers, list->nextupdate);
            list->nextupdate++;
            list->updatelist[i].currentserver = server;
            list->updatelist[i].addr.sin_family = AF_INET;
            list->updatelist[i].addr.sin_addr.s_addr = inet_addr(ServerGetAddress(server));
            list->updatelist[i].addr.sin_port = htons((unsigned short)ServerGetQueryPort(server));
            sendto(list->updatelist[i].s, g_101890e4[server->querytype], g_101610b0[server->querytype], 0,
                   (sockaddr *)&list->updatelist[i].addr, sizeof(sockaddr_in));
            list->updatelist[i].starttime = current_time();
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1014b160
int FreeUpdateList(GServerList *list)
{
    int i;
    for (i = 0; i < list->maxupdates; i++)
        closesocket(list->updatelist[i].s);
    return 0;
}

// FUNCTION: LOGS 0x1014b1a0
int ServerListHalt(GServerList *list)
{
    if (list->state != 0)
        list->abortupdate = 1;
    return 0;
}

// FUNCTION: LOGS 0x1014b1d0
int ServerListCount(GServerList *list)
{
    return ArrayLength(list->servers);
}

// FUNCTION: LOGS 0x1014b1f0
void ServerFree(void *elem)
{
    GServer *server = *(GServer **)elem;
    HashFree(server->keyvals);
    free(server);
}

// Swarm 104, part 2: server side of "startadmin" and of the join request, version file parser.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_NetAddress {
    int m_len;
    int m_4;
    char *m_text;
    int m_max;
};
__declspec(dllimport) unsigned int NET_GetClientAddress(void *h, void *id, s_NetAddress *a);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void CNS_AddTxtSysTime(char *s);
__declspec(dllimport) void COM_AddToLogFile(char *file, char *text);

extern void *g_1020da80;
extern char g_10777dcd;                             // admin password

#pragma pack(push, 1)
struct s_GAM_msg10b {
    unsigned char m_0, m_1;
    int m_2;
    int m_6;
};
struct s_GAM_msg5a {
    unsigned char m_0;
    int m_1;
    int m_5;
};
#pragma pack(pop)
extern s_GAM_msg10b g_107ad7e0;
extern s_GAM_msg10b g_107aedc0;
extern s_GAM_msg5a g_107c0c10;

class c_GAM_netPl {
public:
    int m_id;
    char _04[0x24];
    char m_name[4];                                 // +0x28
};
extern c_GAM_netPl *g_107ae9c8[64];

struct s_GAM_kickRec {
    int m_serial;
    int m_from;
    int _08;
    int m_ok;
    unsigned int m_tries;
    int _14;
    int m_18, m_1c, m_20;
    int _24;
    int m_28, m_2c, m_30, m_34, m_38;
    int _3c;
};
class c_GAM_kicks {
public:
    unsigned int m_num;
    int _04;
    s_GAM_kickRec m_recs[64];
};
extern c_GAM_kicks g_107bf210;

int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800
int GNET_CLN_ComAnswer(char *msg, int force, int quiet);    // 0x101665c0

inline c_GAM_netPl *GNET_SRV_SearchPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

inline int GNET_GetClientIP(int id, char *ip, int max)
{
    s_NetAddress a;
    memset(&a, 0, sizeof(a));
    a.m_len = sizeof(a);
    a.m_text = ip;
    a.m_max = max;
    unsigned int r = NET_GetClientAddress(g_1020da80, (void *)id, &a);
    return r == 0 || r == 0x10b || r == 0xa;
}

// STUB: GAME 0x10166140 stack slots in the __try block
int GAM_10166140(int from, unsigned char *m)
{
    __try {
        char msg[0x400];
        char ip[0x100];
        unsigned char ok = 0;
        if (g_10777dcd && COM_TXT_strings_same(&g_10777dcd, (char *)m + 1))
            ok = 1;
        int left = 0;
        for (unsigned int i = 0; i < g_107bf210.m_num; i++) {
            if (g_107bf210.m_recs[i].m_from == from) {
                if (g_107bf210.m_recs[i].m_tries >= 3) {
                    g_107bf210.m_recs[i].m_ok = 0;
                    ok = 2;
                } else if (ok) {
                    g_107bf210.m_recs[i].m_ok = 1;
                    g_107bf210.m_recs[i].m_tries = 0;
                } else {
                    g_107bf210.m_recs[i].m_ok = 0;
                    left = 3 - ++g_107bf210.m_recs[i].m_tries;
                }
                break;
            }
        }
        if (ok != 2) {
            c_GAM_netPl *p = GNET_SRV_SearchPl(from);
            char *name = p ? p->m_name : "unknown";
            sprintf(msg, "%s [%d] : startadmin [%s] succ: %d tries left: %d", name, from, m + 1, ok, left);
            CNS_AddTxtSysTime(msg);
            if (!GNET_GetClientIP(from, ip, 0xff))
                strcpy(ip, "unknown");
            sprintf(msg, "plname: %s id: %d ip: %s password: %s succ: %d tries_left: %d", name, from, ip, m + 1, ok,
                    left);
            COM_AddToLogFile("dev\\startadmin.txt", msg);
        }
        g_107ad7e0.m_0 = 0x57;
        g_107ad7e0.m_1 = 1;
        g_107ad7e0.m_2 = ok;
        g_107ad7e0.m_6 = left;
        GAM_1014b800(from, &g_107ad7e0, 0xa, 1, 0);
        if (ok == 1) {
            g_107aedc0.m_0 = 0x57;
            g_107aedc0.m_1 = 0xf;
            g_107aedc0.m_2 = from;
            GAM_1014b800(2, &g_107aedc0, 6, 1, 0);
            GNET_CLN_ComAnswer((char *)&g_107aedc0, 1, 0);
        }
    } __except (1) {
    }
    return strlen((char *)m + 1) + 2;
}

class c_GAM_banList {
public:
    int Has(int *v);                                // 0x10141d20
    int HasName(char *s);                           // 0x10141d70
    int _00[4];
};
extern c_GAM_banList g_107793a0;

struct s_GAM_evt5 {
    int m_type;
    int m_from;
    int m_a;
    int m_b;
    int m_c;
    int _14[6];
};
class c_GAM_evq {
public:
    void Push(s_GAM_evt5 *e);                       // 0x10112070
    int m_0;
};
extern c_GAM_evq g_1071d050;
extern unsigned int g_107bddec;
extern unsigned int g_107bddf0;
extern unsigned int g_1079e0e8;
extern int g_107c0218;
int GAM_SrvUpdate(int a, int b, int c, int d, int e); // 0x101602b0

// STUB: GAME 0x101643a0 stack slots of the event and the key
int GAM_101643a0(int from, unsigned char *m)
{
    g_107c0c10.m_0 = 0x4c;
    unsigned int max = g_107bddec < g_107bddf0 ? g_107bddec : g_107bddf0;
    s_GAM_evt5 ev;
    ev.m_type = 0x66;
    ev.m_from = from;
    ev.m_b = *(int *)(m + 5);
    ev.m_c = *(int *)(m + 1);
    ev._14[0] = *(int *)(m + 9);
    ev._14[1] = *(int *)(m + 0xd);
    int key[3];
    key[0] = *(int *)(m + 9);
    key[1] = *(int *)(m + 0xd);
    key[2] = *(int *)(m + 1);
    char ip[0x100];
    if (GNET_GetClientIP(from, ip, 0xff) && g_107793a0.HasName(ip)) {
        ev.m_a = 0;
        g_107c0c10.m_1 = 1;
    } else if (g_107793a0.Has(key)) {
        ev.m_a = 1;
        g_107c0c10.m_1 = 1;
    } else if (g_107bf210.m_num >= max) {
        ev.m_a = 2;
        g_107c0c10.m_1 = 0;
    } else {
        g_107bf210.m_recs[g_107bf210.m_num].m_serial = ++g_107c0218;
        g_107c0c10.m_1 = g_107c0218;
        g_107bf210.m_recs[g_107bf210.m_num].m_from = from;
        g_107c0c10.m_5 = g_1071d050.m_0;
        g_107bf210.m_recs[g_107bf210.m_num].m_18 = *(int *)(m + 9);
        g_107bf210.m_recs[g_107bf210.m_num].m_1c = *(int *)(m + 0xd);
        g_107bf210.m_recs[g_107bf210.m_num].m_20 = *(int *)(m + 1);
        g_107bf210.m_recs[g_107bf210.m_num].m_28 = 0;
        g_107bf210.m_recs[g_107bf210.m_num].m_2c = 0;
        g_107bf210.m_recs[g_107bf210.m_num].m_30 = 0;
        g_107bf210.m_recs[g_107bf210.m_num].m_ok = 0;
        g_107bf210.m_recs[g_107bf210.m_num].m_34 = *(int *)(m + 5);
        g_107bf210.m_recs[g_107bf210.m_num].m_38 = 0;
        g_107bf210.m_num++;
        ev.m_a = 3;
        unsigned int lim = g_1079e0e8 < g_107bddf0 ? g_1079e0e8 : g_107bddf0;
        unsigned int n = lim < g_107bf210.m_num ? lim : g_107bf210.m_num;
        GAM_SrvUpdate(0, 0, 0, 0, n != 1 && n != lim);
    }
    g_1071d050.Push(&ev);
    GAM_1014b800(from, &g_107c0c10, 9, 1, 0);
    return 0x11;
}

HANDLE GAM_OpenFile(const char *name, unsigned char mode); // 0x10022fc0
BOOL GAM_CloseHandle(HANDLE h);                     // 0x10023000
int GAM_ReadFile(HANDLE h, void *buf, DWORD n);     // 0x10023040
int GAM_FileSize(HANDLE h, DWORD *size);            // 0x100230c0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_AToI(int *out, char *s);                    // 0x100233d0
int GAM_Split(char *dst, char *src, char *sep);     // 0x10023540
int GAM_StrUpr(char *s);                            // 0x10023580
extern HANDLE g_1077774c;
struct s_GAM_verTxt { void *m_0; unsigned int m_4; };

inline char *VER_Trim(char *s)
{
    char *b = 0;
    char *e = 0;
    int ws = 1;
    for (; *s; s++) {
        if (*s != ' ' && *s != '\t') {
            if (ws && !b)
                b = s;
            ws = 0;
        } else {
            if (!ws)
                e = s;
            ws = 1;
        }
    }
    if (!b)
        b = e;
    if (ws && e)
        *e = 0;
    return b;
}

// STUB: GAME 0x100ebbb0 register allocation
int GAM_ParseVersion(char *name, s_GAM_verTxt *v)
{
    s_GAM_verTxt res;
    DWORD size;
    int num;
    GAM_ZeroMem(&res, sizeof(res));
    HANDLE h = GAM_OpenFile(name, 1);
    if (!h)
        return 0xe;
    int err = GAM_FileSize(h, &size);
    if (err) {
        GAM_CloseHandle(h);
        return err;
    }
    char *buf = (char *)HeapAlloc(g_1077774c, 0, size + 1);
    err = GAM_ReadFile(h, buf, size);
    GAM_CloseHandle(h);
    if (err) {
        if (buf)
            HeapFree(g_1077774c, 0, buf);
        return err;
    }
    res.m_0 = buf;
    buf[size] = 0;
    for (unsigned int k = 0; k < size; k++) {
        if (buf[k] == '\r')
            buf[k] = 0;
        if (buf[k] == '\n')
            buf[k] = 0;
    }
    unsigned int i = 0;
    while (i < size) {
        char *line = buf + i;
        int len = GAM_StrLen(line);
        if (len && (unsigned int)GAM_Split(line, line, "=") > 1) {
            char *val = line + GAM_StrUpr(line) + 1;
            if (!GAM_StrCmpI(VER_Trim(line), "VERSION")) {
                val = VER_Trim(val);
                if (GAM_Split(val, val, ".") != 2)
                    goto bad;
                if (GAM_AToI(&num, val))
                    goto bad;
                res.m_4 = num * 100;
                char *tail = val + GAM_StrLen(val) + 1;
                if (GAM_AToI(&num, tail))
                    goto bad;
                res.m_4 = res.m_4 + num;
            }
        }
        i = i + (unsigned int)len + 1;
    }
    v->m_0 = res.m_0;
    v->m_4 = res.m_4;
    return 0;
bad:
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    return 0xff;
}

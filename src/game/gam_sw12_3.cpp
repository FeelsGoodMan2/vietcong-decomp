// Multiplayer key bindings, server side "client finished loading".
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct _parsed_buffer_t { int m[0x86]; };
__declspec(dllimport) int BF_FileExist(char *n);
__declspec(dllimport) void CNS_AddTxtSysTime(char *t);
__declspec(dllimport) int COM_CopyFile(char *a, char *b, unsigned long n);
__declspec(dllimport) int COM_IFB_Init(_parsed_buffer_t *b, char *n);
__declspec(dllimport) int COM_IFB_GetError(_parsed_buffer_t *b, int *line, int *col, char *t, int n);
__declspec(dllimport) int COM_IFB_GroupExists(_parsed_buffer_t *b, const char *g);
__declspec(dllimport) int COM_IFB_GetGroupNumKeys(_parsed_buffer_t *b, const char *g);
__declspec(dllimport) int COM_IFB_GetGroupNthKey(_parsed_buffer_t *b, const char *g, int i, char *t, int n);
__declspec(dllimport) int COM_IFB_GetGroupKeyNumParams(_parsed_buffer_t *b, const char *g, const char *k);
__declspec(dllimport) int COM_IFB_GetGroupKeyNthParam(_parsed_buffer_t *b, const char *g, const char *k, int i, char *t, int n);
__declspec(dllimport) void COM_IFB_Release(_parsed_buffer_t *b);

class c_GAM_bind12 {
public:
    int Parse(char *s);                             // 0x1014aa40
    int m_key;
    char *m_team;
    char *m_say;
    unsigned int m_snd1;
    unsigned int m_snd2;
    unsigned int m_cho1;
    unsigned int m_cho2;
};
class c_GAM_binds12 {
public:
    int Load();                                     // 0x1014a540
    unsigned int m_num;
    c_GAM_bind12 m_rec[256];
    int m_1c04;
};
struct s_GAM_keyName { int m_id; char *m_name; };
extern s_GAM_keyName g_1020bea0[];

// FUNCTION: GAME 0x1014a540
int c_GAM_binds12::Load()
{
    _parsed_buffer_t pb;
    char msg[512];
    char err[256];
    char key[128];
    char param[128];
    unsigned int i, n;
    m_1c04 = 0;
    if (!BF_FileExist("user\\mp_bindkeys.txt")) {
        if (!COM_CopyFile("ini\\mp_bind_default.txt", "user\\mp_bindkeys.txt", 100000)) {
            sprintf(msg, "Cannot create default MpBindKeys : %s", "user\\mp_bindkeys.txt");
            CNS_AddTxtSysTime(msg);
            return 0;
        }
        sprintf(msg, "Default MpBindKeys file created: %s", "user\\mp_bindkeys.txt");
        CNS_AddTxtSysTime(msg);
    }
    if (!COM_IFB_Init(&pb, "user\\mp_bindkeys.txt")) {
        int line, col;
        if (COM_IFB_GetError(&pb, &line, &col, err, 256)) {
            sprintf(msg, "Error reading '%s' Line: %d  Column: %d > %s", "user\\mp_bindkeys.txt", line, col, err);
        } else
            sprintf(msg, "Error reading '%s'\nUndefined error", "user\\mp_bindkeys.txt");
        CNS_AddTxtSysTime(msg);
        return 0;
    }
    if (COM_IFB_GroupExists(&pb, "Keys")) {
        n = COM_IFB_GetGroupNumKeys(&pb, "Keys");
        for (i = 0; i < n; i++) {
            if (COM_IFB_GetGroupNthKey(&pb, "Keys", i, key, 128) && m_num < 256) {
                unsigned int j;
                for (j = 0; g_1020bea0[j].m_name; j++)
                    if (!_stricmp(key, g_1020bea0[j].m_name))
                        break;
                if (g_1020bea0[j].m_name) {
                    int id = g_1020bea0[j].m_id;
                    unsigned int np = COM_IFB_GetGroupKeyNumParams(&pb, "Keys", key);
                    c_GAM_bind12 *r = &m_rec[m_num];
                    int ok;
                    memset(r, 0, sizeof(*r));
                    r->m_key = id;
                    ok = 0;
                    for (unsigned int k = 0; k < np; k++) {
                        if (COM_IFB_GetGroupKeyNthParam(&pb, "Keys", key, k, param, 128) && r->Parse(param))
                            ok = 1;
                    }
                    if (ok)
                        m_num++;
                }
            }
        }
    }
    COM_IFB_Release(&pb);
    return 1;
}

#define IS_WS(c) ((c) == ' ' || (c) == '\n' || (c) == '\b' || (c) == '\r')
inline int GAM_SkipWs(char *s, int i)
{
    while (s[i] && IS_WS(s[i]))
        i++;
    return i;
}
#define SKIP_WS(s, i) while (s[i] && IS_WS(s[i])) i++
#define SKIP_WORD(s, i) while (s[i] && !IS_WS(s[i])) i++
struct s_GAM_menuCmd { int m_0; int _04[4]; };
extern s_GAM_menuCmd g_107969e0[];
extern HANDLE g_1077774c;

// FUNCTION: GAME 0x1014aa40
int c_GAM_bind12::Parse(char *s)
{
    char word[256];
    int i, j, n;
    unsigned int a, b;
    n = 0;
    SKIP_WS(s, n);
    SKIP_WORD(s, n);
    memcpy(word, s, n);
    word[n] = 0;
    i = GAM_SkipWs(s, n);
    if (!_stricmp(word, "say_team")) {
        s += i;
        if (*s) {
            n = strlen(s) + 1;
            m_team = (char *)HeapAlloc(g_1077774c, 0, n);
            memcpy(m_team, s, n);
            return 1;
        }
    } else if (!_stricmp(word, "say")) {
        s += i;
        if (*s) {
            n = strlen(s) + 1;
            m_say = (char *)HeapAlloc(g_1077774c, 0, n);
            memcpy(m_say, s, n);
            return 1;
        }
    } else if (!_stricmp(word, "menusound")) {
        if (s[i]) {
            a = atoi(s + i);
            SKIP_WS(s, i);
            SKIP_WORD(s, i);
            j = GAM_SkipWs(s, i);
            s += j;
            if (*s) {
                b = atoi(s);
                if (a < 8 && b < 8 && g_107969e0[a * 7 + b - 8].m_0) {
                    m_snd1 = a;
                    m_snd2 = b;
                    return 1;
                }
            }
        }
    } else if (!_stricmp(word, "menuchoose")) {
        if (s[i]) {
            a = atoi(s + i);
            SKIP_WS(s, i);
            SKIP_WORD(s, i);
            j = GAM_SkipWs(s, i);
            s += j;
            if (*s) {
                b = atoi(s);
                if (a < 8 && b < 8 && g_107969e0[a * 7 + b - 8].m_0) {
                    m_cho1 = a;
                    m_cho2 = b;
                    return 1;
                }
            }
        }
    }
    return 0;
}

__declspec(dllimport) void COM_message(char *fmt, ...);
int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800
unsigned int GAM_PackBits(void *dst, unsigned int *pos, void *src, unsigned int bits); // 0x1014b160
int GAM_StrLen(const char *s);                      // 0x10023340
void GAM_1014ea80(int id, int a);                   // 0x1014ea80
void GAM_10160c50(char *buf, unsigned int *num, unsigned int *size, int a); // 0x10160c50
void GAM_SaveStatics(char *buf, unsigned int *num, unsigned int *size); // 0x100cf700
void GAM_101d1400(int to);                          // 0x101d1400
void GAM_SendSyncEnts(int to);                      // 0x101d4490
class c_GAM_np12 {
public:
    void SendState(int to);                         // 0x101597a0
    int m_id;
};
int GNET_CLN_LoadMap(void *m, int silent);          // 0x1014fa30
class c_GAM_797de0 {
public:
    void Func_1013ef90(int a);                      // 0x1013ef90
};
class c_GAM_joinMenu {
public:
    void Open(int force);                           // 0x1013cd20
};
#pragma pack(push, 1)
struct s_GAM_msg05 {
    char m_type;
    char m_map[0x20];
    char m_mode[0x20];
};
struct s_GAM_msgN {
    char m_type;
    int m_num;
    char m_data[1];
};
struct s_GAM_msg5a {
    char m_type;
    int m_id;
    int m_val;
};
#pragma pack(pop)
struct s_GAM_kick12 {
    int _00;
    int m_id;
    int _08[12];
    int m_38;
    int _3c;
};
struct s_GAM_kicks12 {
    unsigned int m_num;
    int _04;
    s_GAM_kick12 m_recs[1];
    s_GAM_kick12 *Find(int id)
    {
        for (unsigned int i = 0; i < m_num; i++)
            if (m_recs[i].m_id == id)
                return &m_recs[i];
        return 0;
    }
};
struct s_GAM_cln12 {
    int m_id;
    int _04[18];
    float m_4c;
};
extern c_GAM_797de0 g_10797de0;
extern c_GAM_joinMenu g_107965d8;
extern char g_107bdd0c[];
extern char g_107bdd2c[];
extern s_GAM_msg05 g_107c1008;
extern s_GAM_msgN g_107c104c;
extern s_GAM_msg5a g_107c0c10;
extern c_GAM_np12 *g_107ae9c8[64];
extern int g_1080d5e0[0x1000];
extern char g_108115e0[];
extern char g_107ae99c;
extern s_GAM_kicks12 g_107bf210;
extern char g_107c0226[];
extern unsigned int g_107bddf8;
extern s_GAM_cln12 g_107bde00[];
extern int g_107c0f58;
extern int g_107aecc0;
extern int g_10777f6c;
extern int g_10777f70;
extern int g_107bddf4;

inline void GAM_PackStr(void *dst, unsigned int *pos, char *s, unsigned int n, unsigned int bits)
{
    for (unsigned int i = 0; i < n + 1; i++)
        GAM_PackBits(dst, pos, &s[i], bits);
}

inline s_GAM_cln12 *GNET_FindClient(int id)
{
    for (unsigned int i = 0; i < g_107bddf8; i++)
        if (g_107bde00[i].m_id == id)
            return &g_107bde00[i];
    COM_message("GNET_FindClient(%d) failed", id);
    return 0;
}

// FUNCTION: GAME 0x1014ec40
int GNET_CLN_LoadDone(int id, int rejoin)
{
    GAM_1014ea80(id, 0);
    if (id) {
        g_10797de0.Func_1013ef90(id);
        g_107c1008.m_type = 5;
        strcpy(g_107c1008.m_map, g_107bdd0c);
        strcpy(g_107c1008.m_mode, g_107bdd2c);
        GAM_1014b800(id, &g_107c1008, 0x41, 1, 0);
        if (!rejoin) {
            unsigned int num, size, i;
            GAM_10160c50(g_107c104c.m_data, &num, &size, 0);
            if (num) {
                g_107c104c.m_type = 0x2a;
                g_107c104c.m_num = num;
                GAM_1014b800(id, &g_107c104c, size + 5, 1, 0);
            }
            GAM_SaveStatics(g_107c104c.m_data, &num, &size);
            if (num) {
                g_107c104c.m_type = 0x3a;
                g_107c104c.m_num = num;
                GAM_1014b800(id, &g_107c104c, size + 5, 1, 0);
            }
            GAM_101d1400(id);
            GAM_SendSyncEnts(id);
            for (i = 0; i < 64; i++)
                if (g_107ae9c8[i] && g_107ae9c8[i]->m_id)
                    g_107ae9c8[i]->SendState(id);
            for (i = 0; i < 0x1000; i++) {
                if (g_108115e0[i]) {
                    g_107c0c10.m_type = 0x5a;
                    g_107c0c10.m_id = i;
                    g_107c0c10.m_val = g_1080d5e0[i];
                    GAM_1014b800(id, &g_107c0c10, 9, 1, 0);
                }
            }
        }
        g_107ae99c = 6;
        GAM_1014b800(id, &g_107ae99c, 1, 1, 0);
        if (id != 2) {
            s_GAM_kick12 *k = g_107bf210.Find(id);
            if (k && !k->m_38) {
                k->m_38 = 1;
                if (g_107c0226[0]) {
                    unsigned int pos, v, flag;
                    g_107c104c.m_type = 0x23;
                    pos = 8;
                    v = 2;
                    flag = 0;
                    GAM_PackBits(&g_107c104c, &pos, &v, 13);
                    GAM_PackBits(&g_107c104c, &pos, &flag, 1);
                    GAM_PackStr(&g_107c104c, &pos, g_107c0226, GAM_StrLen(g_107c0226), 7);
                    GAM_1014b800(id, &g_107c104c, (pos & 7) ? (pos >> 3) + 1 : pos >> 3, 2, 0);
                }
            }
            s_GAM_cln12 *c = GNET_FindClient(id);
            if (c)
                c->m_4c = -30.0f;
        }
    } else {
        g_107c1008.m_type = 5;
        strcpy(g_107c1008.m_map, g_107bdd0c);
        strcpy(g_107c1008.m_mode, g_107bdd2c);
        GNET_CLN_LoadMap(&g_107c1008, 0);
        if (g_107c0f58 != 3) {
            if (g_107aecc0 == 2) {
                g_10777f6c = 0;
                g_10777f70 = 0;
                g_107c0f58 = 8;
                return 1;
            }
            if (g_107c0f58 != 4) {
                COM_message("GNET_CLN_LoadDone failed 001");
                return 1;
            }
            g_10777f6c = 0;
            g_10777f70 = 0;
            if (!g_107bddf4) {
                g_107c0f58 = 5;
                g_107965d8.Open(1);
                return 1;
            }
            g_107c0f58 = 11;
        }
    }
    return 1;
}

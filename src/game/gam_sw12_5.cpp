// Map download, server map change, authorisation reply.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) void *BF_FileOpen(char *n, unsigned long a, int b);
__declspec(dllimport) unsigned long BF_GetFileSourceBF(void *f, char *n, unsigned long *len);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *n, char *dir);
__declspec(dllimport) int COM_TXT_strings_same_len(char *a, char *b, unsigned long n);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *n);
__declspec(dllimport) void COM_AddToLogFile(char *f, char *t);
__declspec(dllimport) int CRPT_Init();
__declspec(dllimport) void COM_LDR_Download_Init();
int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800
int GAM_1014b640(int to, void *buf, int len, int b, int c); // 0x1014b640

extern char g_107ad6e0[];
extern char g_107cfc5c[];
inline void GAM_ConLog(char *text)
{
    SYSTEMTIME t;
    char buf[32];
    if (strlen(g_107cfc5c) > 0x30958)
        return;
    GetLocalTime(&t);
    sprintf(buf, "%02d:%02d:%02d.%03d: ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    strcat(g_107cfc5c, buf);
    strcat(g_107cfc5c, text);
    strcat(g_107cfc5c, "\n");
}

struct s_GAM_msg2 { char m_type; char m_1; };
struct s_GAM_mapRec12 {
    int _00;
    char *m_4;
    int _08[6];
    char *m_20;
    char *m_24;
};
struct s_GAM_dlFiles {
    char *m_a;
    char *m_b;
    int m_c;
};
struct s_GAM_dlReq {
    int m_to;
    int m_txt;
    int m_num;
    int _0c[4];
    s_GAM_dlFiles *m_1c;
    s_GAM_dlFiles *m_20;
    void *m_cb;
};
class c_GAM_dlList {
public:
    int Add(s_GAM_dlReq *r);                        // 0x1016d4b0
};
int GAM_FindMap(char *name, s_GAM_mapRec12 **out, char *mod); // 0x101023a0
void GAM_1016d6f0();                                // 0x1016d6f0
extern int g_10777f3c;
extern char g_107c0f60[];
extern char g_107c0f80[];
extern char g_107bdd4c[];
extern char g_102535dc[];
extern s_GAM_msg2 g_107c104c;
extern c_GAM_dlList g_107ad4c0;

inline char *GAM_CurMod() { return g_107c0f80[0] ? g_107c0f80 : 0; }
inline void GAM_SendNoDownload(int to)
{
    g_107c104c.m_type = (char)0x88;
    g_107c104c.m_1 = 0;
    GAM_1014b800(to, &g_107c104c, 2, 1, 0);
}

// FUNCTION: GAME 0x1016d790
void GNET_SRV_StartDownload(int to)
{
    s_GAM_mapRec12 *rec;
    s_GAM_dlFiles f;
    s_GAM_dlReq r;
    char path[2][260];
    char *mod;
    if (!g_10777f3c) {
        GAM_SendNoDownload(to);
        return;
    }
    mod = GAM_CurMod();
    if (GAM_FindMap(g_107c0f60, &rec, mod)) {
        GAM_SendNoDownload(to);
        return;
    }
    memset(&r, 0, sizeof(r));
    f.m_a = 0;
    if (!mod) {
        char src[1024];
        void *h;
        strcpy(src, rec->m_4);
        COM_TXT_ConvertToSmallCaseString(src);
        if (strstr(src, "beta")) {
            GAM_SendNoDownload(to);
            return;
        }
        h = BF_FileOpen(rec->m_20, 0, 0);
        if (h) {
            unsigned long len = sizeof(src);
            unsigned long e = BF_GetFileSourceBF(h, src, &len);
            BF_FileClose(h);
            if (!e) {
                COM_TXT_ReleativeToDir(src, g_102535dc);
                COM_TXT_ConvertToSmallCaseString(src);
                if (COM_TXT_strings_same_len(src, "maps\\", 5)) {
                    f.m_a = src;
                    f.m_b = 0;
                    strcpy(g_107bdd4c, src);
                    r.m_txt = 0x468;
                }
            }
        }
    } else {
        sprintf(path[0], "maps\\%s", rec->m_24);
        strcpy(path[1], path[0]);
        COM_TXT_CutFilenameExtension(path[1]);
        strcat(path[1], ".cbf");
        f.m_a = path[0];
        f.m_b = path[1];
        f.m_c = 0;
        strcpy(g_107bdd4c, path[1]);
        r.m_txt = 0x467;
    }
    if (!f.m_a) {
        GAM_SendNoDownload(to);
        return;
    }
    r.m_num = 0;
    r.m_1c = &f;
    r.m_20 = &f;
    r.m_to = to;
    r.m_cb = GAM_1016d6f0;
    if (!g_107ad4c0.Add(&r))
        GAM_SendNoDownload(to);
}

class c_GAM_mapCur12 {
public:
    unsigned int Get04();                           // 0x10102d30
    int Next();                                     // 0x10102630
    void Clear0c();                                 // 0x100d2dd0
    unsigned int Get0c();                           // 0x10102d40
    int GetCur(void **a, int *b, int *c);           // 0x10102650
};
struct s_GAM_kick12 {
    int _00;
    int m_id;
    int _08[8];
    int m_28;
    int m_2c;
    int m_30;
    int _34[3];
};
struct s_GAM_kicks12 {
    unsigned int m_num;
    int _04;
    s_GAM_kick12 m_recs[64];
};
struct s_GAM_kq12 { int m_id; float m_time; char m_flag; };
struct s_GAM_kickQ12 {
    unsigned int m_num;
    s_GAM_kq12 m_recs[64];
    void Add(int id, char flag)
    {
        if (m_num < 64) {
            unsigned int i;
            for (i = 0; i < m_num; i++)
                if (m_recs[i].m_id == id)
                    break;
            if (i == m_num) {
                m_recs[m_num].m_id = id;
                m_recs[m_num].m_time = 15.0f;
                m_recs[m_num].m_flag = flag;
                m_num++;
            }
        }
    }
};
struct s_GAM_cln12 {
    int m_id;
    int m_4;
    int _08[18];
};
void GNET_SRV_FillMissionName();                    // 0x1014c090
void GAM_SrvUpdate(int a, char *b, char *c, int d, int e); // 0x101602b0
void GAM_1014ff40(int a, int b, int c);             // 0x1014ff40
int GNET_CLN_LoadDone(int id, int rejoin);          // 0x1014ec40
extern c_GAM_mapCur12 *g_10777f80;
extern int g_10777f84;
extern int g_10777f88;
extern float g_107cfc44;
extern char g_107bdd6c[];
extern char g_107bddac[];
extern unsigned int g_107bddf0;
extern unsigned int g_107bddf8;
extern int g_107bddf4;
extern s_GAM_cln12 g_107bde00[];
extern s_GAM_kicks12 g_107bf210;
extern s_GAM_kickQ12 g_107c03b0;
extern s_GAM_msg2 g_107ad07e;

// FUNCTION: GAME 0x10163dc0
void GNET_SRV_LoadNextMap(int next, unsigned int idx)
{
    void *cur;
    int ids[64];
    unsigned int i, j, n;
    sprintf(g_107ad6e0, "\nGNET_SRV_LoadNextMap()\n");
    GAM_ConLog(g_107ad6e0);
    if (idx < 0xff) {
        if (idx < g_10777f80->Get04()) {
            do {
                if (g_10777f80->Next() == 0xd)
                    g_10777f80->Clear0c();
            } while (g_10777f80->Get0c() != idx);
        }
    } else if (next) {
        if (g_10777f80->Next() == 0xd)
            g_10777f80->Clear0c();
    }
    if (g_10777f80->GetCur(&cur, &g_10777f84, &g_10777f88)) {
        COM_message("GetCurrentMission failed 2");
        return;
    }
    GNET_SRV_FillMissionName();
    g_107cfc44 = 4.0f;
    GAM_SrvUpdate(0, g_107bdd6c, g_107bddac, 1, 0);
    GAM_1014ff40(0, 0, 0);
    for (i = g_107bddf0; i < g_107bf210.m_num; i++) {
        g_107ad07e.m_type = 0x4d;
        g_107ad07e.m_1 = 1;
        GAM_1014b800(g_107bf210.m_recs[i].m_id, &g_107ad07e, 2, 1, 0);
        g_107c03b0.Add(g_107bf210.m_recs[i].m_id, 1);
    }
    n = 0;
    for (i = 0; i < g_107bddf8; i++) {
        for (j = 0; j < n; j++)
            if (ids[j] == g_107bde00[i].m_4)
                break;
        if (j == n) {
            ids[j] = g_107bde00[i].m_4;
            n++;
            GNET_CLN_LoadDone(g_107bde00[i].m_id, 1);
        }
    }
    for (i = 0; i < g_107bf210.m_num; i++) {
        g_107bf210.m_recs[i].m_28 = 0;
        g_107bf210.m_recs[i].m_2c = 0;
        g_107bf210.m_recs[i].m_30 = 0;
    }
    if (g_107bddf4)
        GNET_CLN_LoadDone(0, 1);
}

class c_GAM_loader12b {
public:
    void SetErr(char *a, unsigned short *b);        // 0x10135ce0
};
class c_GAM_evq12 {
public:
    int CheckKey(int key);                          // 0x101118a0
};
extern c_GAM_loader12b g_10777d28;
extern c_GAM_evq12 g_1071d050;
extern int g_107c0f40;
extern int g_107c0f58;
extern int g_1020da78;
extern char g_1077809c[];
extern char g_108009a4[];

// FUNCTION: GAME 0x101647a0
int GNET_CLN_AuthReply(int from, unsigned char *m)
{
    int r = *(int *)(m + 1);
    int key = *(int *)(m + 5);
    g_107c0f40 = r;
    switch (r) {
    default:
        sprintf(g_107ad6e0, "=== Joining server : %s ===", g_1077809c);
        COM_AddToLogFile("dev\\chatlog.txt", g_107ad6e0);
        if (!key || g_1020da78) {
            g_107c0f58 = 1;
            return 9;
        }
        if (!CRPT_Init()) {
            g_107c0f40 = 0;
            g_107c0f58 = 0x63;
            g_10777d28.SetErr(g_108009a4, L"Cannot initialize CryptEngine");
            g_107c0f58 = 0x63;
            return 9;
        }
        switch (g_1071d050.CheckKey(key)) {
        case 2:
            g_107c0f58 = 1;
            return 9;
        case 1:
            g_107ad07e.m_type = (char)0x81;
            g_107ad07e.m_1 = 4;
            GAM_1014b640(from, &g_107ad07e, 2, 1, 0);
            return 9;
        case 0:
            g_10777d28.SetErr(" ", WTXT_Get(0x48c));
            g_107c0f58 = 0x63;
            return 9;
        }
        break;
    case 1:
        g_107c0f40 = 0;
        g_10777d28.SetErr(" ", WTXT_Get(0x4a3));
        g_107c0f58 = 0x63;
        sprintf(g_107ad6e0, "authorize failed - ban");
        GAM_ConLog(g_107ad6e0);
        break;
    case 0:
        g_10777d28.SetErr(" ", WTXT_Get(0x4ae));
        g_107c0f58 = 0x63;
        sprintf(g_107ad6e0, "authorize failed");
        GAM_ConLog(g_107ad6e0);
        break;
    }
    return 9;
}

struct s_GAM_dlState { int m[10]; };
class c_GAM_download12 {
public:
    int Read(int a, unsigned char *m, int c);       // 0x1016c2d0
    void Func_1016c730();                           // 0x1016c730
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    unsigned short *m_14;
    int m_18;
    unsigned int m_1c;
    int m_20[4];
    char **m_30;
    char **m_34;
    int *m_38;
    int m_3c;
    unsigned int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int _50;
    int m_54;
    float m_58;
    s_GAM_dlState m_5c;
};
extern HANDLE g_1077774c;

// FUNCTION: GAME 0x1016c2d0
int c_GAM_download12::Read(int a, unsigned char *m, int c)
{
    unsigned short buf[260];
    int pos;
    unsigned int i, len;
    COM_LDR_Download_Init();
    m_8 = c;
    m_58 = 0.0f;
    m_0 = 0;
    m_c = a;
    m_10 = 1;
    m_18 = *(int *)(m + 3);
    m_1c = *(int *)(m + 7);
    pos = 11;
    if (m_1c) {
        pos = m_1c * 4;
        memcpy(m_20, m + 11, pos);
        pos += 11;
    }
    switch (m_1c) {
    case 1:
        swprintf(buf, WTXT_Get(m_18), m_20[0]);
        break;
    case 2:
        swprintf(buf, WTXT_Get(m_18), m_20[0], m_20[1]);
        break;
    case 3:
        swprintf(buf, WTXT_Get(m_18), m_20[0], m_20[1], m_20[2]);
        break;
    case 4:
        swprintf(buf, WTXT_Get(m_18), m_20[0], m_20[1], m_20[2], m_20[3]);
        break;
    default:
        swprintf(buf, WTXT_Get(m_18));
        break;
    }
    m_14 = (unsigned short *)HeapAlloc(g_1077774c, 0, wcslen(buf) * 2 + 2);
    wcscpy(m_14, buf);
    m_40 = *(int *)(m + pos);
    pos += 4;
    m_30 = (char **)HeapAlloc(g_1077774c, 0, m_40 * 4);
    m_34 = (char **)HeapAlloc(g_1077774c, 0, m_40 * 4);
    m_38 = (int *)HeapAlloc(g_1077774c, 0, m_40 * 4);
    for (i = 0; i < m_40; i++) {
        m_38[i] = *(int *)(m + pos);
        pos += 4;
        len = m[pos];
        pos++;
        m_30[i] = (char *)HeapAlloc(g_1077774c, 0, len + 1);
        memcpy(m_30[i], m + pos, len);
        pos += len;
        m_30[i][len] = 0;
        len = m[pos];
        pos++;
        m_34[i] = (char *)HeapAlloc(g_1077774c, 0, len + 1);
        memcpy(m_34[i], m + pos, len);
        pos += len;
        m_34[i][len] = 0;
    }
    Func_1016c730();
    m_44 = 0;
    m_48 = 0;
    m_54 = 0;
    m_4c = 0;
    m_3c = 0;
    m_4 = 0;
    memset(&m_5c, 0, sizeof(m_5c));
    for (i = 0; i < m_40; i++)
        m_5c.m[2] += m_38[i];
    m_5c.m[5] = (int)m_14;
    return pos;
}

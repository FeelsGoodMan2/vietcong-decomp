// Swarm 55: multiplayer join of the selected server.
#include <windows.h>

struct t_NetGameInit {
    unsigned long m_0;
    unsigned long m_4;
    char *m_8;
    int *m_0c;
    char *m_10;
    int _14[3];
};

__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long b, void *c, unsigned long d, unsigned long e, unsigned long f, unsigned long g, unsigned long h);
__declspec(dllimport) int SNDS_Player_RenderFrame(unsigned long h);
__declspec(dllimport) unsigned int NET_JoinGameByAddress(void *a, t_NetGameInit *init, char *addr, unsigned long b);
__declspec(dllimport) unsigned int NET_JoinGame(void *a, void *b, t_NetGameInit *init);
__declspec(dllimport) unsigned long VER_PackTime(unsigned long y, unsigned long m, unsigned long d);
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_100233d0(int a, int b);                     // 0x100233d0
int GAM_10023540(int a, int b, int c);              // 0x10023540
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_WcsToStr(char *dst, const unsigned short *src);  // 0x100239f0
int GAM_10023a30();                                 // 0x10023a30

extern HANDLE g_1077774c;
extern unsigned long g_1071bb64;
extern char *g_1071cba0;
extern int g_1071c228;
extern int g_1071bbf0, g_1071bbf4, g_1071bbf8, g_1071bbfc;
extern int g_1071cbb4;
extern char g_1071cbb8[];
extern int g_1071cbc8;
extern float g_1071cbd4;

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    ~c_GAM_flag01();                                // 0x10102610

    unsigned short *m_00;
    int m_04;
};

struct s_GAM_intArr {
    s_GAM_intArr()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_intArr() { operator delete(m_00); }

    int *m_00;
    unsigned int m_04;
    unsigned int m_08;
};

struct s_GAM_cell {
    int m_00, m_04;
    c_GAM_flag01 m_08;
    int m_10;
    s_GAM_intArr m_14;
};

struct s_GAM_srv {
    void *m_0;
    char m_4[0x10];
    unsigned long m_14;             // +0x14
    int _18[8];
    unsigned char m_38;             // +0x38
    char _39[0xb];
    unsigned short *m_44;           // +0x44
};

struct s_GAM_pass {
    int m_0;
    char m_4[0x10];
    int m_14;                       // +0x14
    int m_18;
    unsigned long m_1c;             // +0x1c
    int m_20;
    char *m_24;                     // +0x24
};

struct s_GAM_join {
    void *m_0;
    int m_4;
    int *m_8;
    char *m_0c;
    int m_10;
    int m_14;
};

struct s_GAM_modInfo {
    int m_0;
    char m_4[0x10];
    int m_14;
};

class c_GAM_textNode {
public:
    int GetText(char *buf, unsigned int n);         // 0x1000c450

    int _00[0x41];
    unsigned int m_104;             // +0x104
};

class c_GAM_joinDlg {
public:
    int Join(s_GAM_srv *srv, s_GAM_pass *pw);
    int SendQ(int msg, int a, int b);               // 0x100027c0

    int _00[0x9d];
    c_GAM_textNode *m_274;          // +0x274
    int _278[0xab];
    int m_524;                      // +0x524
    int _528[10];
    int m_550;                      // +0x550
    int m_554;                      // +0x554
    s_GAM_join *m_558;              // +0x558
    void *m_55c;                    // +0x55c
    int _560;
    s_GAM_modInfo *m_564;           // +0x564
    int _568[2];
    int m_570;                      // +0x570
};

// STUB: GAME 0x100f6850 stack slots
int c_GAM_joinDlg::Join(s_GAM_srv *srv, s_GAM_pass *pw)
{
    s_GAM_cell cell;
    if (!(srv->m_38 & 1)) {
        if (g_1071cba0) {
            HeapFree(g_1077774c, 0, g_1071cba0);
            g_1071cba0 = 0;
        }
    } else {
        if (g_1071cba0) {
            HeapFree(g_1077774c, 0, g_1071cba0);
            g_1071cba0 = 0;
        }
        unsigned int n = m_274->m_104;
        if (n > 0x14)
            n = 0x14;
        g_1071cba0 = (char *)HeapAlloc(g_1077774c, 0, n + 1);
        m_274->GetText(g_1071cba0, n + 1);
    }
    SNDS_PlaySound(g_1071bb64, 0x2a7, 0, 0, 0, 0, 0, 0);
    SNDS_Player_RenderFrame(g_1071bb64);
    SNDS_Player_RenderFrame(g_1071bb64);
    unsigned int res;
    if (m_570) {
        char name[512];
        GAM_WcsToStr(name, srv->m_44);
        t_NetGameInit init;
        GAM_ZeroMem(&init, sizeof init);
        init.m_0 = sizeof init;
        init.m_8 = name;
        init.m_0c = &g_1071c228;
        init.m_10 = pw ? pw->m_24 : g_1071cba0;
        res = NET_JoinGameByAddress(m_55c, &init, srv->m_4, srv->m_14);
    } else {
        t_NetGameInit init2;
        GAM_ZeroMem(&init2, sizeof init2);
        init2.m_0 = sizeof init2;
        init2.m_0c = &g_1071c228;
        init2.m_4 = srv->m_14;
        init2.m_10 = pw ? pw->m_24 : g_1071cba0;
        res = NET_JoinGame(m_55c, srv->m_0, &init2);
    }
    if (res && res != 0x10b && res != 0xa) {
        SNDS_PlaySound(g_1071bb64, 0x1f6, 0, 0, 0, 0, 0, 0);
        SNDS_Player_RenderFrame(g_1071bb64);
        LG(3, "!c_MM_ServerList::AppMessageProc: Can't join selected game!");
        return 0;
    }
    SNDS_PlaySound(g_1071bb64, 0x3a7, 0, 0, 0, 0, 0, 0);
    SNDS_Player_RenderFrame(g_1071bb64);
    s_GAM_join *j = (s_GAM_join *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_join));
    GAM_ZeroMem(j, sizeof(s_GAM_join));
    j->m_0 = m_55c;
    j->m_4 = cell.m_04;                             // never set, also in the original
    j->m_8 = &g_1071c228;
    j->m_10 = m_550;
    j->m_0c = (char *)HeapAlloc(g_1077774c, 0, GAM_wcslen(srv->m_44) + 1);
    GAM_WcsToStr(j->m_0c, srv->m_44);
    SendQ(0x6601, (int)j, 0);
    if (m_558) {
        HeapFree(g_1077774c, 0, m_558);
        m_558 = 0;
    }
    m_558 = j;
    m_554 = 0;
    if (pw) {
        SYSTEMTIME st;
        GetSystemTime(&st);
        pw->m_1c = VER_PackTime(st.wYear, st.wMonth, st.wDay);
        int t = pw->m_14;
        g_1071bbf8 = g_1071bbfc = GAM_10023a30();
        char key[64];
        g_1071bbf0 = 0;
        GAM_10023540((int)key, (int)pw->m_4, (int)".");
        char *p = key;
        for (int k = 4; k; k--) {
            int len = GAM_StrLen(p);
            int v;
            GAM_100233d0((int)&v, (int)p);
            g_1071bbf0 = (g_1071bbf0 << 8) | v;
            p += len + 1;
        }
        g_1071bbf0 += 0x132e2aa;
        g_1071bbf4 = t + 0x132e2aa;
        g_1071cbd4 = 0.1f;
        g_1071cbb4 = m_524;
        GAM_StrCpy(g_1071cbb8, m_564->m_4);
        g_1071cbc8 = m_564->m_14;
    }
    return 1;
}

// Swarm 49: destructors of the window classes and the tree view object.
#include <windows.h>
#include <string.h>

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    ~c_GAM_flag01();                                // 0x10102610

    unsigned short *m_00;
    int m_04;
};

struct s_GAM_vecI {
    s_GAM_vecI()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_vecI() { delete m_00; }

    int *m_00;
    int m_04, m_08;
};

struct s_GAM_cell {
    int m_00;                       // +0x00
    int m_04;                       // +0x04
    c_GAM_flag01 m_08;              // +0x08
    int m_10;                       // +0x10
    s_GAM_vecI m_14;                // +0x14
};

class c_GAM_grid {
public:
    int GetCell(unsigned int row, unsigned int col, s_GAM_cell *out); // 0x10017ad0
    int Get118();                                   // 0x10017ed0
};

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_wnd {
public:
    virtual ~c_GAM_wnd();                           // 0x10001660
    unsigned long GetFlags();                       // 0x100019b0
    class c_GAM_refObj *GetOwnerRef();              // 0x10002710

    int _04[59];
};

class c_GAM_refObj {
public:
    void Release();                                 // 0x100018a0
};

class c_GAM_nodeEx {
public:
    unsigned long GetFlags();                       // 0x100019b0
    unsigned int GetMode();                         // 0x1000a740
};

class c_GAM_listO {
public:
    void *Get(int i);                               // 0x1000b400
    unsigned int Count();                           // 0x1000b420
};

extern HANDLE g_1077774c;

class c_GAM_w891c : public c_GAM_wnd {
public:
    virtual ~c_GAM_w891c();

    int _f0[3];
    c_GAM_grid *m_fc;               // +0xfc
};

// FUNCTION: GAME 0x100fda00
c_GAM_w891c::~c_GAM_w891c()
{
    for (unsigned int i = 0; i < m_fc->Get118(); i++) {
        void *p;
        {
            s_GAM_cell cell;
            m_fc->GetCell(i, 0, &cell);
            m_fc->GetCell(i, 1, &cell);
            m_fc->GetCell(i, 2, &cell);
            m_fc->GetCell(i, 3, &cell);
            p = (void *)cell.m_04;
        }
        if (p)
            HeapFree(g_1077774c, 0, p);
    }
}

class c_GAM_w8774 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w8774();

    int _f0[60];
    void *m_1e0;                    // +0x1e0
    int _1e4[2];
    void *m_1ec;
    int _1f0;
    void *m_1f4;
    int _1f8;
    void *m_1fc;
    int _200;
    void *m_204;
    int _208;
    void *m_20c;
    int _210;
    void *m_214;
    int _218;
    c_GAM_ref8 *m_21c;
    c_GAM_ref8 *m_220;
    c_GAM_ref8 *m_224;
    c_GAM_ref8 *m_228;
    c_GAM_ref8 *m_22c;
};

// FUNCTION: GAME 0x100e1f30
c_GAM_w8774::~c_GAM_w8774()
{
    if (m_1e0) {
        HeapFree(g_1077774c, 0, m_1e0);
        m_1e0 = 0;
    }
    if (m_1ec) {
        HeapFree(g_1077774c, 0, m_1ec);
        m_1ec = 0;
    }
    if (m_1f4) {
        HeapFree(g_1077774c, 0, m_1f4);
        m_1f4 = 0;
    }
    if (m_214) {
        HeapFree(g_1077774c, 0, m_214);
        m_214 = 0;
    }
    if (m_1fc) {
        HeapFree(g_1077774c, 0, m_1fc);
        m_1fc = 0;
    }
    if (m_204) {
        HeapFree(g_1077774c, 0, m_204);
        m_204 = 0;
    }
    if (m_20c) {
        HeapFree(g_1077774c, 0, m_20c);
        m_20c = 0;
    }
    m_21c->Release();
    m_220->Release();
    m_228->Release();
    m_22c->Release();
    m_224->Release();
}

struct s_GAM_genDef { char *m_0; int m_4; unsigned int m_8; int m_c; unsigned int m_10; int m_14; };
extern s_GAM_genDef g_10208aa0[11];
struct s_GAM_genOpt { int m_0[11]; };
extern s_GAM_genOpt g_1071cc20;
extern char g_1071cc4c[];
extern int *g_1071bbb4;
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
int GAM_RegSetDword(HKEY k, const char *name, DWORD v); // 0x10023820
LONG GAM_RegClose(HKEY h);                          // 0x10023940

class c_GAM_w8e74 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w8e74();

    unsigned int m_f0;              // +0xf0
    int *m_f4;                      // +0xf4
    int _f8[7];
    void *m_114;                    // +0x114
    void *m_118;                    // +0x118
};

// FUNCTION: GAME 0x1010f670
c_GAM_w8e74::~c_GAM_w8e74()
{
    int changed = 0;
    s_GAM_genOpt o;
    for (unsigned int n = 0; n < m_f0; n++)
        *(int *)((char *)&o + g_10208aa0[n].m_14) = m_f4[n];
    for (unsigned int i = 0; i < sizeof(o); i++)
        if (((char *)&o)[i] != ((char *)&g_1071cc20)[i])
            changed = 1;
    if (changed) {
        GAM_GetRegistryPath(g_1071cc4c, "General settings");
        HKEY k = GAM_RegCreate(g_1071cc4c);
        if (k) {
            for (unsigned int j = 0; j < 11; j++)
                GAM_RegSetDword(k, g_10208aa0[j].m_0, *(int *)((char *)&o + g_10208aa0[j].m_14));
            GAM_RegClose(k);
        }
        g_1071cc20 = o;
        if (*g_1071bbb4 == 1)
            *g_1071bbb4 = 0x22;
    }
    if (m_f4) {
        HeapFree(g_1077774c, 0, m_f4);
        m_f4 = 0;
    }
    if (m_114) {
        HeapFree(g_1077774c, 0, m_114);
        m_114 = 0;
    }
    if (m_118) {
        HeapFree(g_1077774c, 0, m_118);
        m_118 = 0;
    }
}

struct s_GAM_gfxCfg { int m_0[5]; };
extern s_GAM_gfxCfg g_1071cdc8;
extern char g_1071cf04[];

class c_GAM_w8ea0 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w8ea0();

    s_GAM_gfxCfg m_f0;              // +0xf0
    int _104[6];
    void *m_11c;                    // +0x11c
};

// STUB: GAME 0x101103b0 order of lea/xor before the compare loop
c_GAM_w8ea0::~c_GAM_w8ea0()
{
    s_GAM_gfxCfg *c = &m_f0;
    int changed = 0;
    char *a = (char *)c;
    for (int i = 0; i < 20; i++, a++)
        if (*a != ((char *)&g_1071cdc8)[i])
            changed = 1;
    if (changed) {
        GAM_GetRegistryPath(g_1071cf04, "Graphics settings");
        HKEY k = GAM_RegCreate(g_1071cf04);
        if (k) {
            GAM_RegSetDword(k, "Player details", c->m_0[1]);
            GAM_RegSetDword(k, "Effect details", c->m_0[0]);
            GAM_RegSetDword(k, "Graphics details", c->m_0[2]);
            GAM_RegSetDword(k, "Grass grow", c->m_0[3]);
            GAM_RegSetDword(k, "Gamma correction", c->m_0[4]);
            GAM_RegClose(k);
        }
        g_1071cdc8 = *c;
        if (*g_1071bbb4 == 1)
            *g_1071bbb4 = 0x23;
    }
    if (m_11c) {
        HeapFree(g_1077774c, 0, m_11c);
        m_11c = 0;
    }
}

__declspec(dllimport) int SNDS_StopCapture();
__declspec(dllimport) int SNDS_ReleaseCaptureBuffer();
__declspec(dllimport) int SNDS_Player_Destroy(unsigned long p);
__declspec(dllimport) int SNDS_SetEnvironment(unsigned long a, unsigned long b, float c);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_SaveAudioCfg();                             // 0x1010b2a0
int GAM_MsgBox(c_GAM_refObj *w, unsigned short *text, unsigned short *cap, int a, int b); // 0x10012c70
extern int g_1071cbe0[];
extern int g_1071d018;
extern int g_1071cbf4;
extern int g_1071cc1c;
extern int g_10208994;

class c_GAM_w8e44 : public c_GAM_wnd {
public:
    virtual ~c_GAM_w8e44();

    int _f0;
    unsigned long m_f4;             // +0xf4
    unsigned long m_f8;             // +0xf8
    int m_fc;                       // +0xfc
    int _100[3];
    unsigned long m_10c;            // +0x10c
    unsigned long m_110;            // +0x110
    float m_114;                    // +0x114
    int _118;
    int m_11c;                      // +0x11c
    int m_120;                      // +0x120
    int m_124;                      // +0x124
    c_GAM_ref8 *m_128[3];           // +0x128
    c_GAM_ref8 *m_134;              // +0x134
    int _138;
    int m_13c;                      // +0x13c
    int _140[30];
    c_GAM_nodeEx *m_1b8;            // +0x1b8
};

// FUNCTION: GAME 0x1010ccd0
c_GAM_w8e44::~c_GAM_w8e44()
{
    if (m_fc) {
        SNDS_StopCapture();
        SNDS_ReleaseCaptureBuffer();
        m_fc = 0;
        m_13c = 0;
        GAM_ZeroMem(g_1071cbe0, 8);
    }
    GAM_SaveAudioCfg();
    SNDS_Player_Destroy(m_f4);
    SNDS_Player_Destroy(m_f8);
    g_1071d018 = 0;
    SNDS_SetEnvironment(m_10c, m_110, m_114);
    if ((m_11c != g_1071cbf4 || m_120 != g_1071cc1c || m_124 != ((m_1b8->GetFlags() & 0x40) ? 1 : m_1b8->GetMode() == 1))
        && g_10208994) {
        c_GAM_refObj *o = GetOwnerRef();
        GAM_MsgBox(o, WTXT_Get(0x1c30), WTXT_Get(0x1c31), 1, 0);
        o->Release();
    }
    m_134->Release();
    for (int i = 0; i < 3; i++)
        m_128[i]->Release();
}

__declspec(dllimport) unsigned int NET_EnumGamesStop(void *c);
__declspec(dllimport) unsigned int NET_CloseConnection(void *c);
void GAM_MMLog(char *fmt, ...);                     // 0x100eb910
int GAM_10023cb0(int a, int b, int c);              // 0x10023cb0
extern int g_1071cbcc;
extern int g_1071cbd0;

struct s_GAM_88 {
    int _00[3];
    void *m_0c;
};

class c_GAM_w886c : public c_GAM_wnd {
public:
    virtual ~c_GAM_w886c();
    void SaveFilters();                             // 0x100f4cf0
    void SaveFavourites();                          // 0x100f5260

    c_GAM_ref8 *m_f0;               // +0xf0
    int _f4[102];
    c_GAM_listO *m_28c;             // +0x28c
    int _290[131];
    void *m_49c;                    // +0x49c
    int _4a0[18];
    void *m_4e8;                    // +0x4e8
    int _4ec[9];
    void *m_510;                    // +0x510
    int _514[7];
    c_GAM_ref8 *m_530;              // +0x530
    c_GAM_ref8 *m_534;
    c_GAM_ref8 *m_538;
    c_GAM_ref8 *m_53c;
    c_GAM_ref8 *m_540;
    c_GAM_ref8 *m_544;              // +0x544
    int _548[2];
    int m_550;                      // +0x550
    int m_554;                      // +0x554
    s_GAM_88 *m_558;                // +0x558
    void *m_55c;                    // +0x55c
    int m_560;                      // +0x560
    int _564[2];
    int m_56c;                      // +0x56c
    int _570[3];
    int m_57c;                      // +0x57c
};

// FUNCTION: GAME 0x100efc40
c_GAM_w886c::~c_GAM_w886c()
{
    GAM_MMLog("c_MM_ServerList2::~c_MM_ServerList2()");
    if (m_510) {
        HeapFree(g_1077774c, 0, m_510);
        m_510 = 0;
    }
    if (m_4e8) {
        HeapFree(g_1077774c, 0, m_4e8);
        m_4e8 = 0;
    }
    if (m_554) {
        NET_EnumGamesStop(m_55c);
        NET_CloseConnection(m_55c);
    } else
        NET_EnumGamesStop(m_55c);
    SaveFilters();
    SaveFavourites();
    GAM_10023cb0(m_57c, 1, 0);
    if (m_550 == 4) {
        g_1071cbcc = m_56c;
        g_1071cbd0 = m_560;
    } else
        GAM_10023cb0(m_56c, 1, 0);
    for (unsigned int i = 0; i < m_28c->Count(); i++) {
        void *p = m_28c->Get(i);
        if (p)
            HeapFree(g_1077774c, 0, p);
    }
    if (m_49c) {
        HeapFree(g_1077774c, 0, m_49c);
        m_49c = 0;
    }
    if (m_558) {
        if (m_558->m_0c) {
            HeapFree(g_1077774c, 0, m_558->m_0c);
            m_558->m_0c = 0;
        }
        if (m_558) {
            HeapFree(g_1077774c, 0, m_558);
            m_558 = 0;
        }
    }
    if (m_f0)
        m_f0->Release();
    if (m_530)
        m_530->Release();
    if (m_534)
        m_534->Release();
    if (m_544)
        m_544->Release();
    if (m_538)
        m_538->Release();
    if (m_53c)
        m_53c->Release();
    if (m_540)
        m_540->Release();
    GAM_MMLog("c_MM_ServerList2::~c_MM_ServerList2() ##");
}

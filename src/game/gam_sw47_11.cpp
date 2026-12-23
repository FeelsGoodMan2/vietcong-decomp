// Swarm 47: factories and loaders that create objects.
#include <windows.h>

struct s_NOD;
__declspec(dllimport) void COM_EXCP_SetTxtProc(unsigned long a, char *s);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long a, void *b);
class c_POS;
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *a, s_NOD *b, c_POS *c, unsigned long d);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
struct s_NetParams {
    int m_00;
};
__declspec(dllimport) unsigned int NET_SetTrafficParams(void *a, void *b, s_NetParams *p);

class c_MANM_Animation {
public:
    c_MANM_Animation(char *name);                   // 0x10033530
    float GetDur(unsigned int i);                   // 0x10033940

    int _00[3];
};

// FUNCTION: GAME 0x101be800
c_MANM_Animation *SC_MANM_Create(char *name)
{
    COM_EXCP_SetTxtProc(2, name);
    return new c_MANM_Animation(name);
}

struct s_GAM_pgRect;

class c_GAM_uniPage {
public:
    c_GAM_uniPage(s_GAM_pgRect *r, int type);       // 0x10019a30

    int _00[64];
};

// FUNCTION: GAME 0x1001d2c0
c_GAM_uniPage *GAM_UniPage_Create(s_GAM_pgRect *r, int type)
{
    return new c_GAM_uniPage(r, type);
}

class c_GAM_geff {
public:
    void Load(char *a, char *b, float f);

    c_MANM_Animation *m_00;         // +0x00
    s_NOD *m_04;                    // +0x04
    float m_08;                     // +0x08
    float m_0c;                     // +0x0c
};

// FUNCTION: GAME 0x100dc8d0
void c_GAM_geff::Load(char *a, char *b, float f)
{
    if (!BF_FileExist(a)) {
        COM_message("c_GAM_Geff::Init() failed '%s' not found", a);
        return;
    }
    if (!BF_FileExist(b)) {
        COM_message("c_GAM_Geff::Init() failed '%s' not found", b);
        return;
    }
    m_08 = f;
    s_NOD *n = BES_Load(a, 0, 0);
    m_04 = BES_NOD_Duplicate(n, 0, 0, 0);
    BES_ReleaseNOD(n);
    m_00 = new c_MANM_Animation(b);
    m_0c = m_00->GetDur(0);
}

struct s_GAM_netSet {
    void *m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
};

class c_GAM_netConn {
public:
    c_GAM_netConn(s_GAM_netSet *s);                 // 0x1016dbf0
    ~c_GAM_netConn() { Destroy(); }
    void Destroy();                                 // 0x1016de20
    void Func_1016e190();                           // 0x1016e190

    int _00[297];
};

extern c_GAM_netConn *g_107c0f54;
extern int g_107c0f4c;
extern void *g_1020da84;
extern int g_1020da78;
extern int g_1020da7c;

// FUNCTION: GAME 0x10164b40
void GAM_10164b40()
{
    if (g_107c0f54) {
        g_107c0f54->Func_1016e190();
        if (g_107c0f54) {
            delete g_107c0f54;
            g_107c0f54 = 0;
        }
    }
    s_GAM_netSet s;
    s.m_00 = g_1020da84;
    s.m_04 = g_107c0f4c;
    s.m_08 = 0;
    s.m_10 = 0x5dc;
    s.m_14 = 0x12c;
    s.m_0c = g_1020da78 == 0;
    g_107c0f54 = new c_GAM_netConn(&s);
}

struct s_GAM_linkSet {
    void *m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
};

class c_GAM_link {
public:
    void Init(void *net, int id, int a);

    c_GAM_netConn *m_00;            // +0x00
    void *m_04;                     // +0x04
    int m_08;                       // +0x08
    int m_0c, m_10, m_14, m_18, m_1c; // +0x0c
    int m_20, m_24, m_28, m_2c, m_30; // +0x20
};

// FUNCTION: GAME 0x10164c20
void c_GAM_link::Init(void *net, int id, int a)
{
    m_04 = net;
    m_08 = id;
    if (g_1020da7c != 2) {
        s_GAM_netSet s;
        s.m_00 = net;
        s.m_04 = id;
        s.m_08 = a;
        s.m_0c = 1;
        s.m_10 = 0x5dc;
        s.m_14 = 0x12c;
        m_00 = new c_GAM_netConn(&s);
    } else {
        m_00 = 0;
    }
    m_1c = 0;
    m_18 = 0;
    m_0c = 0;
    m_10 = 0;
    m_14 = 0;
    m_20 = 0;
    m_24 = 0;
    m_28 = 0;
    m_2c = 0;
    m_30 = 0;
    s_NetParams p;
    p.m_00 = 1000;
    NET_SetTrafficParams(net, (void *)id, &p);
}

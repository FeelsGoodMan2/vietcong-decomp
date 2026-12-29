// Slice 52: W_Init/W_Exit, GAM_CAM_*, GAM_CustomGames*, GAM_ED_SelectCameraSector,
// and small editor/GUI helpers.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// ---- W_Init / W_Exit -------------------------------------------------------
struct s_W_Init {
    int m_00;
    int m_04;
    int m_08;
};

extern s_W_Init g_10224310;
extern int g_1022431c;

// FUNCTION: GAME 0x10023db0
unsigned long W_Init(s_W_Init *init, char *cmd) {
    s_W_Init local = *init;
    local.m_04 = (int)cmd;
    if (g_1022431c) {
        g_1022431c++;
        return 0;
    }
    g_10224310 = local;
    g_1022431c = 1;
    srand(GetTickCount());
    return 0;
}

// FUNCTION: GAME 0x10023e10
unsigned long W_Init(s_W_Init *init) {
    if (g_1022431c) {
        g_1022431c++;
        return 0;
    }
    g_10224310 = *init;
    g_1022431c = 1;
    srand(GetTickCount());
    return 0;
}

// FUNCTION: GAME 0x10023e60
void W_Exit() {
    if (g_1022431c)
        g_1022431c--;
}

// ---- GAM_CAM_Init / Release / CAM_GetHwnd ----------------------------------
class c_GAM_drv7_s52 {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual HWND GetHwnd();
    virtual HINSTANCE GetHInst();
    virtual void v68();
    virtual void v6c();
    virtual void *GetCamPos();
};

extern c_GAM_drv7_s52 *g_1077748c;
extern int g_10779290;
extern HWND g_10224320;
extern int g_10224324;
extern int g_10224328;
extern HWND g_1022432c;
extern int g_10224330;
extern int g_10224334;
extern int g_10224338;
extern int g_1022433c;
extern int g_10224340;
extern int g_10224344;
extern int g_10224348;
extern int g_1022434c;
extern int g_10224350;
extern int g_10224358;
extern float g_1022435c;
extern float g_10224360;
extern char g_10224364[260];
extern char g_10224468[260];

__declspec(dllimport) int InitTrackBarControl(HINSTANCE hInst);
BOOL CALLBACK GAM_CamDlgProc(HWND h, UINT m, WPARAM w, LPARAM l); // 0x1002f090

// FUNCTION: GAME 0x10030f50
void GAM_CAM_Init() {
    struct Cam {
        HWND h20;
        int i24;
        int i28;
        HWND h2c;
        int i30;
        int i34;
        int i38;
        int i3c;
        int i40;
        int i44;
        int i48;
        int i4c;
        int i50;
        int i54;
        int i58;
        float f5c;
        float f60;
        char a64[260];
        char b68[260];
    };
    Cam *c = (Cam *)&g_10224320;
    c->i34 = g_10779290;
    c->i38 = 1;
    c->i3c = 1;
    c->i40 = 1;
    c->i48 = 1;
    c->h20 = 0;
    c->i44 = 0;
    c->f5c = 100.0f;
    c->f60 = 0.0f;
    c->i58 = 0;
    c->i4c = 0;
    c->i50 = 0;
    c->i30 = 0;
    memset(c->a64, 0, 260);
    memset(c->b68, 0, 260);
    memset(&g_10224324, 0, 12);
    InitTrackBarControl(g_1077748c->GetHInst());
    g_10224320 = CreateDialogParamA(
        g_1077748c->GetHInst(),
        MAKEINTRESOURCEA(0xa6),
        g_1077748c->GetHwnd(),
        GAM_CamDlgProc,
        0);
}

// FUNCTION: GAME 0x10031020
void GAM_CAM_Release() {
    DestroyWindow(g_10224320);
    g_10224320 = 0;
}

// FUNCTION: GAME 0x100316d0
HWND CAM_GetHwnd() {
    if (IsWindow(g_10224320))
        return GetParent(GetFocus());
    return 0;
}

// ---- GAM_CustomGamesInit / Set ---------------------------------------------
class c_GAM_addons {
public:
    void Scan(); // 0x100367f0
};

extern c_GAM_addons g_10225408;
extern char g_10225414[260];

// FUNCTION: GAME 0x10036ec0
int GAM_CustomGamesInit(int a) {
    g_10225408.Scan();
    return 1;
}

// FUNCTION: GAME 0x10036ed0
void GAM_CustomGamesSet(char *s) {
    if (s)
        strcpy(g_10225414, s);
    else
        g_10225414[0] = 0;
}

// ---- GAM_ED_SelectCameraSector ---------------------------------------------
struct s_ED_sel_s52 {
    int m_00;
    int m_04;
};

struct s_NOD_s52 {
    void *m_00;
    char pad_04[0x54];
    unsigned char m_58;
    char pad_59[0x3f];
    int m_98;
};

class c_ED_entListS_s52 {
public:
    void Add(s_ED_sel_s52 *s);    // 0x1004ac10
    void Remove(s_ED_sel_s52 *s); // 0x1004aea0
};

extern c_ED_entListS_s52 g_1022fc70;
extern s_ED_sel_s52 *g_1022fc9c;
extern unsigned int g_1022fca0;
extern int g_101fc400;

int GAM_Tree58Find(void *p); // 0x1004a260
__declspec(dllimport) void *COM_SPO_FindSectorFromPoint(void *p);
__declspec(dllimport) s_NOD_s52 *COM_SPO_GetSPOSectorNOD(void *s);

static inline int GetNodeSelId_s52(s_NOD_s52 *n) {
    if (n->m_58 & 8)
        return n->m_98;
    if (n->m_00)
        return GAM_Tree58Find(n->m_00);
    return -1;
}

// FUNCTION: GAME 0x10038a90
void GAM_ED_SelectCameraSector() {
    while (g_1022fca0 > 0) {
        s_ED_sel_s52 s = *g_1022fc9c;
        g_1022fc70.Remove(&s);
    }
    g_101fc400 = 1;
    s_ED_sel_s52 s2;
    s_NOD_s52 *n = COM_SPO_GetSPOSectorNOD(COM_SPO_FindSectorFromPoint(g_1077748c->GetCamPos()));
    s2.m_04 = (int)n;
    s2.m_00 = GetNodeSelId_s52(n);
    g_1022fc70.Add(&s2);
}

// ---- c_ED_tracks -----------------------------------------------------------
struct s_GAM_mtl30_s52;
struct s_GAM_key5_s52;

class c_ED_tracks_s52 {
public:
    char pad_00[0x19c];
    float m_19c;
    int m_1a0;
    int m_1a4;
    char pad_1a8[0x10];
    unsigned int m_1b8;
    char pad_1bc[0x08];
    unsigned int m_1c4;

    unsigned int Count(int type);
    int SampleKey(int t, s_GAM_mtl30_s52 *out, s_GAM_key5_s52 *k); // 0x10026b40
    int SampleKeyF(float t, s_GAM_mtl30_s52 *out, s_GAM_key5_s52 *k);
};

// FUNCTION: GAME 0x10025d20
unsigned int c_ED_tracks_s52::Count(int type) {
    switch (type) {
    case 1:
        return m_1b8;
    case 2:
        if (m_1a4 == 2)
            return m_1c4;
        break;
    }
    return 0;
}

// STUB: GAME 0x10026a10 fld/sub esp order around floor(m_19c * t)
int c_ED_tracks_s52::SampleKeyF(float t, s_GAM_mtl30_s52 *out, s_GAM_key5_s52 *k) {
    float r = m_19c * t;
    return SampleKey((int)floor(r), out, k);
}

// ---- c_REC_fileV::EndRaw ---------------------------------------------------
struct s_REC_raw_s52 {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
};

class c_REC_fileV_s52 {
public:
    char pad_00[0x14];
    int m_14;
    char pad_18[0x08];
    unsigned int m_20;
    s_REC_raw_s52 *m_24;
    int m_28;

    int EndRaw();
};

// FUNCTION: GAME 0x10009a00
int c_REC_fileV_s52::EndRaw() {
    s_REC_raw_s52 *r = m_24;
    if (!r)
        return 9;
    if (m_20 & 0x10000000)
        r->m_10 = m_14 - r->m_0c - r->m_10;
    m_24 = 0;
    if (!m_28)
        m_20 &= ~0x10000000;
    return 0;
}

// ---- c_GAM_listInner::Func_1000e250 ----------------------------------------
class c_GUI_styleR_s52 {
public:
    int GetMetric(unsigned int id, void *out); // 0x10003320
};

class c_GAM_listInner_s52 {
public:
    char pad_00[0x20];
    c_GUI_styleR_s52 *m_20;

    int Func_1000e250();
};

// FUNCTION: GAME 0x1000e250
int c_GAM_listInner_s52::Func_1000e250() {
    int v;
    m_20->GetMetric(0x16, &v);
    return v - 1;
}

// ---- c_GAM_rangeCtl::GetCfg ------------------------------------------------
struct s_GAM_rangeCfg_s52 {
    int m_00[6];
};

class c_GAM_rangeCtl_s52 {
public:
    char pad_00[0x100];
    s_GAM_rangeCfg_s52 m_100;

    void GetCfg(s_GAM_rangeCfg_s52 *p);
};

// FUNCTION: GAME 0x10015100
void c_GAM_rangeCtl_s52::GetCfg(s_GAM_rangeCfg_s52 *p) {
    *p = m_100;
}

// ---- GAM_10015980 ----------------------------------------------------------
class c_GAM_heapBuf_s52 {
public:
    void Free(); // 0x10102610
};

extern HANDLE g_1077774c;

// FUNCTION: GAME 0x10015980
int GAM_10015980(int a, c_GAM_heapBuf_s52 **p) {
    c_GAM_heapBuf_s52 *b = *p;
    if (b) {
        b->Free();
        delete b;
    }
    if (p)
        HeapFree(g_1077774c, 0, p);
    return 1;
}

// ---- c_GAM_1b020::Func_1001b020 --------------------------------------------
class c_GAM_node_s52 {
public:
    void MarkDirty(); // 0x10003170
};

class c_GAM_1b020 {
public:
    char pad_00[0x14];
    int m_14;
    int m_18;
    char pad_1c[0xdc];
    c_GAM_node_s52 *m_f8;

    int Invalidate(const RECT *r); // 0x10001a20
    void Func_1001b020();
};

// FUNCTION: GAME 0x1001b020
void c_GAM_1b020::Func_1001b020() {
    RECT r;
    r.left = 0;
    r.top = 0;
    r.right = m_14;
    r.bottom = m_18;
    Invalidate(&r);
    m_f8->MarkDirty();
}

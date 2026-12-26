// logs.dll: light map generator, start of a computation: window, geometry, lights and octree.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

struct s_BES_LM_calc;
struct s_LM_scene;
struct s_LM_files;

class c_Vector3 {
public:
    float x, y, z;
};

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct s_LM_mesh {
    int m_0;                    // +0x00
    int _04;
    int m_8[2];                 // +0x08
    int _10[8];
    unsigned int m_n;           // +0x30 triangles
    c_Vector3 *m_v;             // +0x34
};

struct s_LM_camera {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_dir;            // +0x0c
    c_Vector3 m_up;             // +0x18
};

struct s_LM_lampData {
    int _00[23];
    c_Vector3 *m_pos;           // +0x5c
};

struct s_LM_obj3 {
    c_Vector3 m_color;          // +0x00
    float m_r;                  // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    float m_18;                 // +0x18
    float m_1c;                 // +0x1c
    unsigned long m_20;         // +0x20
    s_LM_lampData *m_24;        // +0x24
    int _28[3];
    c_Vector3 m_dir;            // +0x34
};

struct s_LMcalc {
    char m_dir[64];             // +0x00
    float m_40;                 // +0x40
    float m_44;                 // +0x44
    unsigned int m_n;           // +0x48
    s_LM_mesh **m_blocks;       // +0x4c
    s_LM_camera *m_cam;         // +0x50
    unsigned int m_nLights;     // +0x54
    unsigned char *m_lightFlags; // +0x58
    s_LM_obj3 **m_lights;       // +0x5c
    unsigned int m_n2;          // +0x60
    s_LM_mesh **m_blocks2;      // +0x64
};

struct s_obsBlock {
    int m_0;
    int _04;
    int m_8[2];
};

struct s_LM_arr {
    void **m_p;                 // +0x00
    unsigned int m_n;           // +0x04
    void Clear(); // 0x10071ba0
};

struct s_LM_arr2 {
    void **m_p;                 // +0x00
    unsigned int m_n;           // +0x04
    void Clear(); // 0x10072950
};

struct s_LM_face {
    int _00[84];
    s_LM_arr m_150;             // +0x150
    int m_page;                 // +0x158
    s_LM_arr2 m_15c;            // +0x15c
    int _164;

    void Release(); // 0x10072980
};

class c_LM_70 {
public:
    unsigned int m_n;           // +0x00
    s_LM_face *m_f;             // +0x04

    void M_10072180(unsigned int i, s_LM_mesh *mesh, unsigned int fi, unsigned long flags, int a5); // 0x10072180
};

struct s_LM_faces {
    unsigned int m_n;           // +0x00
    s_LM_face *m_f;             // +0x04

    s_LM_faces()
    {
        memset(this, 0, sizeof(*this));
    }
    ~s_LM_faces()
    {
        if (m_f) {
            for (unsigned int i = 0; i < m_n; i++)
                m_f[i].Release();
            BES_FREE(m_f);
            m_n = 0;
        }
    }
    __forceinline void SetSize(unsigned int n)
    {
        if (m_f) {
            for (unsigned int i = 0; i < m_n; i++) {
                s_LM_face *e = &m_f[i];
                e->m_15c.Clear();
                e->m_150.Clear();
            }
            BES_FREE(m_f);
            m_n = 0;
        }
        if (n) {
            unsigned int size = n * sizeof(s_LM_face);
            m_f = (s_LM_face *)HeapAlloc(g_110cb9f0, 0, size);
            memset(m_f, 0, size);
            m_n = n;
        }
    }
};

class c_LM_1f40 {
public:
    int _00[3];
    int m_n;                    // +0x0c
    void *m_p;                  // +0x10

    void Release(); // 0x10071f40
};

struct s_LM_light : public c_LM_1f40 {
    float m_r;                  // +0x14
    float m_rr;                 // +0x18
    float m_1c;                 // +0x1c
    float m_20;                 // +0x20
    float m_24;                 // +0x24
    float m_28;                 // +0x28
    c_Vector3 m_min;            // +0x2c
    c_Vector3 m_max;            // +0x38
    c_Vector3 m_color;          // +0x44
    c_Vector3 m_pos;            // +0x50
    c_Vector3 m_dir;            // +0x5c
    c_Vector3 m_ndir;           // +0x68

    void Free()
    {
        BES_FREE(m_p);
        m_p = 0;
        m_n = 0;
    }
};

struct s_LM_cell {
    int _00[13];
    s_LM_cell *m_next;          // +0x34

    void Delete(); // 0x1006f9c0
};

struct s_LM_list {
    s_LM_cell *m_first;         // +0x00
    s_LM_cell *m_last;          // +0x04
    int m_n;                    // +0x08

    ~s_LM_list()
    {
        while (m_first) {
            s_LM_cell *n = m_first->m_next;
            m_first->Delete();
            m_first = n;
        }
        m_n = 0;
        m_last = 0;
    }
};

struct s_LM_pg {
    int m_0;                    // +0x00
    int m_refs;                 // +0x04
    int _08[3];
    void *m_arr;                // +0x14
    s_LM_pg *m_prev;            // +0x18
    s_LM_pg *m_next;            // +0x1c

    ~s_LM_pg();
};

struct s_LM_tx {
    s_LM_tx *m_prev;            // +0x00
    s_LM_tx *m_next;            // +0x04
    int _08[4];
    void *m_data;               // +0x18

    ~s_LM_tx();
};

struct s_LMG_app {
    HWND m_0;                   // +0x00
    int m_4;                    // +0x04
    s_LM_pg *m_page;            // +0x08
    s_LM_pg *m_pageLast;        // +0x0c
    s_LM_tx *m_tex;             // +0x10
    s_LM_tx *m_texLast;         // +0x14
    float m_18;                 // +0x18
    float m_1c;                 // +0x1c
    float m_20;                 // +0x20
    float m_24;                 // +0x24
    float m_28;                 // +0x28
    float m_2c;                 // +0x2c
    int _30[7];
    unsigned long m_flags;      // +0x4c
    int _50;
    int m_54;                   // +0x54
    int _58[3];
    unsigned int m_nObj;        // +0x64
    s_LM_light *m_obj;          // +0x68
    s_LM_faces *m_6c;           // +0x6c
    s_LM_faces *m_70;           // +0x70
    int _74[2];
    float m_prog1;              // +0x7c
    float m_prog2;              // +0x80
    int m_pos1;                 // +0x84
    int m_pos2;                 // +0x88
    int m_8c;                   // +0x8c
    int _90;
    c_Vector3 m_94;             // +0x94
    c_Vector3 m_a0;             // +0xa0
    c_Vector3 m_ac;             // +0xac
    float m_b8;                 // +0xb8
    int _bc;
    s_LM_mesh **m_c0;           // +0xc0
    int m_c4;                   // +0xc4
    int m_c8;                   // +0xc8
    unsigned long m_start;      // +0xcc
    int _d0[6];
    c_Vector3 m_min;            // +0xe8
    c_Vector3 m_max;            // +0xf4
    HWND m_dlg;                 // +0x100
    int m_cy;                   // +0x104
    int m_cySmall;              // +0x108
    int m_10c;                  // +0x10c
    int m_cx;                   // +0x110
    HANDLE m_thread;            // +0x114
    DWORD m_threadId;           // +0x118
    int _11c[4];
    char *m_dir;                // +0x12c
    char m_text[0x1000];        // +0x130
    s_LM_list *m_1130;          // +0x1130
    int _1134;
    int m_1138;                 // +0x1138
    float m_113c;               // +0x113c
    int _1140[3];

    s_LMG_app()
    {
        memset(this, 0, sizeof(*this));
    }
    void Release(); // 0x10071bd0
    __forceinline void Free()
    {
        while (m_page) {
            s_LM_pg *p = m_page;
            if (--p->m_refs == 0)
                delete p;
        }
        while (m_tex)
            delete m_tex;
        if (m_1130)
            delete m_1130;
        if (m_dlg)
            DestroyWindow(m_dlg);
        if (m_obj) {
            for (unsigned int i = 0; i < m_nObj; i++)
                m_obj[i].Free();
            BES_FREE(m_obj);
        }
        m_nObj = 0;
        m_obj = 0;
        delete m_6c;
        delete m_70;
    }
    __forceinline void SetLights(unsigned int n)
    {
        if (m_obj) {
            for (unsigned int i = 0; i < m_nObj; i++)
                m_obj[i].Release();
            BES_FREE(m_obj);
        }
        m_nObj = 0;
        m_obj = 0;
        unsigned int size = n * sizeof(s_LM_light);
        m_obj = (s_LM_light *)HeapAlloc(g_110cb9f0, 0, size);
        m_nObj = n;
        memset(m_obj, 0, size);
    }
};

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual HWND GetWnd();      // +0x60
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121();
    virtual int Is1e8();        // +0x1e8
};

extern s_LMG_app *g_10372924;
extern c_RenDev *g_1036f8a0;
extern HINSTANCE g_110cb8ec;
extern float g_10372904;
extern float g_10372908;
extern float g_10372914;
extern float g_1037291c;
extern float g_10372920;

inline s_LM_pg::~s_LM_pg()
{
    BES_FREE(m_arr);
    if (m_next)
        m_next->m_prev = m_prev;
    else
        g_10372924->m_pageLast = m_prev;
    if (m_prev)
        m_prev->m_next = m_next;
    else
        g_10372924->m_page = m_next;
}

inline s_LM_tx::~s_LM_tx()
{
    if (m_next)
        m_next->m_prev = m_prev;
    else
        g_10372924->m_texLast = m_prev;
    if (m_prev)
        m_prev->m_next = m_next;
    else
        g_10372924->m_tex = m_next;
    BES_FREE(m_data);
}

void LOG_1006f590(); // 0x1006f590
int LOG_10071370(); // 0x10071370
void LOG_10071f70(c_Vector3 *v); // 0x10071f70
void LOG_100734d0(s_LM_faces *faces, int byObj); // 0x100734d0
int LOG_1007c1c0(int flags); // 0x1007c1c0
BOOL CALLBACK LOG_1007c7b0(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp); // 0x1007c7b0
BOOL CALLBACK LOG_1007cde0(HWND dlg, UINT msg, WPARAM wp, LPARAM lp); // 0x1007cde0
DWORD WINAPI LOG_1007cef0(void *arg); // 0x1007cef0
BOOL CALLBACK LOG_1007d800(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp); // 0x1007d800
s_obsBlock *LOG_1007e280(s_BES_LM_calc *c, unsigned int *num); // 0x1007e280
void LOG_1007f900(float cx, float cy, float cz); // 0x1007f900
int LOG_1007fe70(s_LM_scene *s); // 0x1007fe70
int LOG_100808c0(s_LM_files *l); // 0x100808c0
void LOG_1008c170(); // 0x1008c170
void LOG_1008c440(); // 0x1008c440

static __forceinline void LOG_Range1(float v)
{
    if (g_10372924->m_dlg) {
        g_10372924->m_prog1 = v;
        HWND w = GetDlgItem(g_10372924->m_dlg, 0x477);
        SendMessageA(w, 0x401, 0, 0x7d000000);
    }
}

static __forceinline void LOG_Range2(float v)
{
    if (g_10372924->m_dlg) {
        g_10372924->m_prog2 = v;
        HWND w = GetDlgItem(g_10372924->m_dlg, 0x478);
        SendMessageA(w, 0x401, 0, 0x7d000000);
    }
}

static __forceinline void LOG_Zero1()
{
    if (g_10372924->m_dlg) {
        g_10372924->m_pos1 = 0;
        HWND w = GetDlgItem(g_10372924->m_dlg, 0x477);
        SendMessageA(w, 0x402, 0, 0);
    }
}

static __forceinline void LOG_Zero2()
{
    if (g_10372924->m_dlg) {
        g_10372924->m_pos2 = 0;
        HWND w = GetDlgItem(g_10372924->m_dlg, 0x478);
        SendMessageA(w, 0x402, 0, 0);
    }
}

static __forceinline void LOG_Full1()
{
    if (g_10372924->m_dlg) {
        g_10372924->m_pos1 = 1;
        s_LMG_app *a = g_10372924;
        HWND w = GetDlgItem(a->m_dlg, 0x477);
        SendMessageA(w, 0x402, (int)a->m_prog1, 0);
    }
}

static __forceinline void LOG_Full2()
{
    if (g_10372924->m_dlg) {
        g_10372924->m_pos2 = 1;
        s_LMG_app *a = g_10372924;
        HWND w = GetDlgItem(a->m_dlg, 0x478);
        SendMessageA(w, 0x402, (int)a->m_prog2, 0);
    }
}

static __forceinline void LOG_SetText(const char *s)
{
    HWND w = g_10372924->m_dlg;
    if (w) {
        if (s)
            SetDlgItemTextA(w, 0x479, s);
        else
            SetDlgItemTextA(w, 0x479, "");
    }
}

static __forceinline void LOG_AddLine(const char *s)
{
    SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_ADDSTRING, 0, (LPARAM)s);
    int cnt = SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_GETCOUNT, 0, (LPARAM)s);
    if (cnt != -1 && cnt > 0)
        SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_SETCURSEL, cnt - 1, 0);
    LOG_1006f590();
}

static __forceinline void LOG_ShowMore()
{
    SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "show less");
    SetWindowPos(g_10372924->m_dlg, HWND_TOPMOST, 0, 0, g_10372924->m_cx, g_10372924->m_cy, SWP_NOMOVE);
    g_10372924->m_10c |= 1;
}

static __forceinline void Normalize(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f) {
        float s = 1.0f / l;
        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
}

static __forceinline int SameBlock(const s_obsBlock *o, const s_LM_mesh *b)
{
    return o->m_0 == b->m_0 && o->m_8[0] == b->m_8[0] && o->m_8[1] == b->m_8[1];
}

static __forceinline unsigned int CountFaces(s_LM_mesh **b, unsigned int n)
{
    unsigned int k = 0;
    for (unsigned int i = 0; i < n; i++)
        k += b[i]->m_n;
    return k;
}

// Returns 0 when nothing is to be computed (error, cancelled or only the shadow file was wanted), 1 when the
// computation can start and 10 when a resumed one is already complete.
// STUB: LOGS 0x100809c0 register and stack slot allocation
int LOG_100809c0(s_BES_LM_calc *calc, int a, int b, int d)
{
    s_LMcalc *c = (s_LMcalc *)calc;
    unsigned int i, k;
    int err;
    if (g_1036f8a0->Is1e8()) {
        MessageBoxA(g_1036f8a0->GetWnd(), "Restart engine with textures storage set to system memory, please.", "Error", 0);
        return 0;
    }
    if (g_10372924 && (g_10372924->m_flags & 0x40000000) && d)
        goto resume;
    if (a)
        b = 1;
    if (g_10372924)
        return 0;
    g_10372920 = 1000.0f;
    g_1037291c = 1000.0f;
    g_10372904 = -1000.0f;
    g_10372908 = -1000.0f;
    g_10372924 = new s_LMG_app;
    memset(g_10372924, 0, sizeof(s_LMG_app));
    g_10372924->m_8c = a;
    g_10372924->m_0 = g_1036f8a0->GetWnd();
    g_10372924->m_start = GetTickCount();
    g_10372924->m_b8 = 100.0f;
    g_10372924->m_1138 = 0;
    g_10372924->m_dir = c->m_dir;
    CreateDirectoryA(g_10372924->m_dir, 0);
    if (!a && !LOG_100808c0((s_LM_files *)c)) {
        s_LMG_app *app = g_10372924;
        if (app) {
            app->Release();
            operator delete(app);
        }
        return 0;
    }
    g_10372924->m_flags |= 1;
    g_10372924->m_dlg = CreateDialogParamA(g_110cb8ec, MAKEINTRESOURCE(0x7c), 0, (DLGPROC)LOG_1007cde0, 0);
    if (g_10372924->m_dlg) {
        RECT r, r2;
        GetWindowRect(g_10372924->m_dlg, &r);
        GetWindowRect(GetDlgItem(g_10372924->m_dlg, 0x40c), &r2);
        g_10372924->m_cx = r.right - r.left + 1;
        g_10372924->m_cy = r.bottom - r.top + 1;
        g_10372924->m_cySmall = r2.bottom - r.top + 4;
        SetWindowPos(g_10372924->m_dlg, HWND_TOPMOST, 0, 0, g_10372924->m_cx, g_10372924->m_cy, SWP_NOMOVE);
        SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "show less");
        g_10372924->m_10c |= 1;
        g_10372924->m_10c |= 2;
        LOG_Range1(32000.0f / 255.0f);
        LOG_Range2(32000.0f / 255.0f);
        LOG_Zero1();
        LOG_Zero2();
        SECURITY_ATTRIBUTES sa;
        sa.nLength = sizeof(sa);
        sa.lpSecurityDescriptor = 0;
        sa.bInheritHandle = 0;
        g_10372924->m_thread = CreateThread(&sa, 0x10000, LOG_1007cef0, 0, 0, &g_10372924->m_threadId);
        LOG_SetText("Please wait, initializing...");
        HANDLE h = CreateFileA("C:\\lmgpos.edt", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
        if (h != INVALID_HANDLE_VALUE) {
            int y = 0;
            int x = 0;
            unsigned long rd = 0;
            ReadFile(h, &x, 4, &rd, 0);
            rd = 0;
            ReadFile(h, &y, 4, &rd, 0);
            SetWindowPos(g_10372924->m_dlg, HWND_TOPMOST, x, y, 0, 0, SWP_NOSIZE);
            rd = 0;
            ReadFile(h, &y, 4, &rd, 0);
            if (y)
                CheckDlgButton(g_10372924->m_dlg, 0x419, 1);
            else
                CheckDlgButton(g_10372924->m_dlg, 0x419, 0);
            CloseHandle(h);
        }
        ShowWindow(g_10372924->m_dlg, SW_SHOW);
    }
    g_10372924->m_113c = 1.0f;
    LOG_SetText("Checking data");
    err = LOG_1007fe70((s_LM_scene *)c);
    if (err) {
        LOG_ShowMore();
        if ((err & 0x80000000) || MessageBoxA(g_10372924->m_0,
                "Scene has errors, which can be skipped, but there may still be errors on computed light maps (range <<1,1> <2,2>>) . Press YES to skip errors and compute other lightmaps. Press NO to cancel computing now.",
                "Error", MB_YESNO) == IDNO) {
            SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "- CLOSE -");
            g_10372924->m_10c |= 4;
            goto finish;
        }
    }
    LOG_AddLine("Preparing Data");
    g_10372924->m_a0.x = c->m_cam->m_pos.x;
    g_10372924->m_a0.y = c->m_cam->m_pos.y;
    g_10372924->m_a0.z = c->m_cam->m_pos.z;
    g_10372924->m_ac.x = c->m_cam->m_up.x;
    g_10372924->m_ac.y = c->m_cam->m_up.y;
    g_10372924->m_ac.z = c->m_cam->m_up.z;
    g_10372924->m_94.x = c->m_cam->m_dir.x;
    g_10372924->m_94.y = c->m_cam->m_dir.y;
    g_10372924->m_94.z = c->m_cam->m_dir.z;
    Normalize(&g_10372924->m_94);
    g_10372924->m_6c = new s_LM_faces;
    g_10372924->m_70 = new s_LM_faces;
    {
        g_10372914 = c->m_40;
        unsigned int nObs = 0;
        g_10372924->m_24 = 0.000125f;
        g_10372924->m_28 = 0.000125f;
        g_10372924->m_2c = 10.0f;
        s_obsBlock *obs = 0;
        unsigned int nBlk;
        unsigned int nRecv;
        if (!a && b) {
            switch (DialogBoxParamA(g_110cb8ec, MAKEINTRESOURCE(0xa0), g_1036f8a0->GetWnd(), (DLGPROC)LOG_1007d800, 0)) {
            case 2:
                goto cancel;
            case 0x40c:
                obs = LOG_1007e280(calc, &nObs);
                if (!obs)
                    goto cancel;
                nRecv = 0;
                for (i = 0; i < c->m_n2; i++) {
                    s_obsBlock *o = obs;
                    for (k = 0; k < nObs; k++, o++) {
                        s_LM_mesh *m = c->m_blocks2[i];
                        if (SameBlock(o, m)) {
                            nRecv += m->m_n;
                            break;
                        }
                    }
                }
                goto counted;
            }
        }
        nRecv = CountFaces(c->m_blocks2, c->m_n2);
        if (a) {
            g_10372924->m_max.z = -3.402823466e+38f;
            g_10372924->m_max.y = -3.402823466e+38f;
            g_10372924->m_max.x = -3.402823466e+38f;
            g_10372924->m_min.z = 3.402823466e+38f;
            g_10372924->m_min.y = 3.402823466e+38f;
            g_10372924->m_min.x = 3.402823466e+38f;
            for (i = 0; i < c->m_n; i++) {
                c_Vector3 *v = c->m_blocks[i]->m_v;
                for (k = 0; k < c->m_blocks[i]->m_n; k++, v++) {
                    if (v->x < g_10372924->m_min.x)
                        g_10372924->m_min.x = v->x;
                    if (v->y < g_10372924->m_min.y)
                        g_10372924->m_min.y = v->y;
                    if (v->z < g_10372924->m_min.z)
                        g_10372924->m_min.z = v->z;
                    if (v->x > g_10372924->m_max.x)
                        g_10372924->m_max.x = v->x;
                    if (v->y > g_10372924->m_max.y)
                        g_10372924->m_max.y = v->y;
                    if (v->z > g_10372924->m_max.z)
                        g_10372924->m_max.z = v->z;
                }
            }
            nBlk = 0;
        } else {
counted:
            nBlk = CountFaces(c->m_blocks, c->m_n);
        }
        g_10372924->m_6c->SetSize(nBlk);
        g_10372924->m_70->SetSize(nRecv);
        g_10372924->m_flags |= 4;
        unsigned int idx;
        if (!a) {
            idx = 0;
            for (i = 0; i < c->m_n; i++)
                for (k = 0; k < c->m_blocks[i]->m_n; k++) {
                    ((c_LM_70 *)g_10372924->m_6c)->M_10072180(idx, c->m_blocks[i], k, 4, -1);
                    idx++;
                }
        } else {
            for (i = 0; i < c->m_n; i++)
                for (k = 0; k < c->m_blocks[i]->m_n; k++) {
                    LOG_10071f70(&c->m_blocks[i]->m_v[k]);
                    LOG_10071f70(&c->m_blocks[i]->m_v[k + 1]);
                    LOG_10071f70(&c->m_blocks[i]->m_v[k + 2]);
                }
        }
        idx = 0;
        for (i = 0; i < c->m_n2; i++) {
            if (obs) {
                s_obsBlock *o = obs;
                for (k = 0; k < nObs; k++, o++)
                    if (SameBlock(o, c->m_blocks2[i]))
                        break;
                if (k >= nObs)
                    continue;
            }
            for (k = 0; k < c->m_blocks2[i]->m_n; k++) {
                ((c_LM_70 *)g_10372924->m_70)->M_10072180(idx, c->m_blocks2[i], k, 2, -1);
                idx++;
            }
        }
        BES_FREE(obs);
    }
    sprintf(g_10372924->m_text, "%d obstacle faces", g_10372924->m_70->m_n);
    LOG_AddLine(g_10372924->m_text);
    sprintf(g_10372924->m_text, "%d receiving faces", g_10372924->m_6c->m_n);
    LOG_AddLine(g_10372924->m_text);
    if (c->m_nLights) {
        unsigned int num = 0;
        for (i = 0; i < c->m_nLights; i++)
            if (c->m_lights[i]->m_20 & 0x10)
                num++;
        g_10372924->SetLights(num);
        num = 0;
        for (i = 0; i < c->m_nLights; i++) {
            if (!(c->m_lights[i]->m_20 & 0x10))
                continue;
            s_LM_light *l = &g_10372924->m_obj[num++];
            l->m_pos = *c->m_lights[i]->m_24->m_pos;
            const c_Vector3 *dir = &c->m_lights[i]->m_dir;
            l->m_dir = *dir;
            l->m_ndir = *dir;
            Normalize(&l->m_ndir);
            float r = c->m_lights[i]->m_r;
            l->m_r = r;
            l->m_rr = r * r;
            r = c->m_lights[i]->m_r;
            float q = c->m_lights[i]->m_1c;
            float p = c->m_lights[i]->m_18;
            if (r <= 0.0f)
                r = 0.001f;
            if (p + q == 0.0f)
                l->m_20 = 255.0f;
            else
                l->m_20 = 1.0f / (p + q);
            float t;
            if (p == 0.0f)
                t = l->m_20 - 5.0f;
            else
                t = l->m_20 - 1.0f / p;
            l->m_1c = -(1.0f / r * t);
            l->m_color.x = c->m_lights[i]->m_color.x;
            l->m_color.y = c->m_lights[i]->m_color.y;
            l->m_color.z = c->m_lights[i]->m_color.z;
            *(s_LM_obj3 **)&l->_00[0] = c->m_lights[i];
            *(unsigned char *)&l->_00[2] = c->m_lightFlags[i];
            l->m_24 = (*(s_LM_obj3 **)&l->_00[0])->m_14;
            l->m_28 = (*(s_LM_obj3 **)&l->_00[0])->m_10;
            l->m_min.x = l->m_pos.x - l->m_r;
            l->m_min.y = l->m_pos.y - l->m_r;
            l->m_min.z = l->m_pos.z - l->m_r;
            l->m_max.x = l->m_pos.x + l->m_r;
            l->m_max.y = l->m_pos.y + l->m_r;
            l->m_max.z = l->m_pos.z + l->m_r;
        }
    }
    if (a) {
        g_10372924->m_20 = c->m_44;
        g_10372924->m_1c = g_10372924->m_20;
        g_10372924->m_18 = g_10372924->m_1c;
        if (DialogBoxParamA(g_110cb8ec, MAKEINTRESOURCE(0xa2), g_10372924->m_0, (DLGPROC)LOG_1007c7b0, 0) != 1)
            goto cancel;
    }
    c->m_44 = g_10372924->m_18;
    c->m_40 = g_10372914;
    LOG_AddLine("Creating Octan Tree Structure");
    g_10372924->m_54 = 8;
    LOG_10071370();
    if (g_10372924->m_flags & 2)
        goto cancel;
    if (a) {
        LOG_1007f900(g_10372924->m_18, g_10372924->m_1c, g_10372924->m_20);
        LOG_Range2(32000.0f);
        LOG_Full2();
        LOG_Range1(32000.0f);
        LOG_Full1();
        LOG_SetText("");
        LOG_ShowMore();
        SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "- CLOSE -");
        if (!IsDlgButtonChecked(g_10372924->m_dlg, 0x419))
            g_10372924->m_10c |= 4;
        else {
cancel:
            g_10372924->m_10c &= ~4;
            g_10372924->m_flags &= ~1;
        }
        LOG_1007c1c0(2);
finish:
        if (g_10372924->m_4) {
            g_10372924->m_10c &= ~4;
            g_10372924->m_flags &= ~1;
            if (g_10372924->m_4 & 1)
                MessageBoxA(g_1036f8a0->GetWnd(), "Zero density in some objects - see list box results", "Data Error", 0);
        }
        if (g_10372924->m_thread && (g_10372924->m_10c & 2)) {
            do
                LOG_1006f590();
            while (g_10372924->m_10c & 2);
        }
        HANDLE h = CreateFileA("C:\\lmgpos.edt", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        if (h != INVALID_HANDLE_VALUE) {
            RECT r;
            GetWindowRect(g_10372924->m_dlg, &r);
            unsigned long wr = 0;
            WriteFile(h, &r.left, 4, &wr, 0);
            wr = 0;
            WriteFile(h, &r.top, 4, &wr, 0);
            int chk = IsDlgButtonChecked(g_10372924->m_dlg, 0x419);
            wr = 0;
            WriteFile(h, &chk, 4, &wr, 0);
            CloseHandle(h);
        }
        LOG_SetText("Releaseing structures...");
        LOG_1006f590();
        s_LMG_app *app = g_10372924;
        if (app) {
            app->Free();
            operator delete(app);
        }
        g_10372924 = 0;
        return 0;
    }
    sprintf(g_10372924->m_text, "%d octans created", g_10372924->m_1130->m_n);
    LOG_AddLine(g_10372924->m_text);
    {
        unsigned long dt = GetTickCount() - g_10372924->m_start;
        unsigned int sec = dt / 1000;
        int ms = (int)(((float)(unsigned __int64)dt * 0.001f - (float)(unsigned __int64)sec) * 1000.0f);
        unsigned int hours = 0;
        unsigned int min = 0;
        while (sec >= 3600) {
            sec -= 3600;
            hours++;
        }
        while (sec >= 60) {
            sec -= 60;
            min++;
        }
        sprintf(g_10372924->m_text, "%s (ET: %d:%02d:%02d.%03d)", "Octree created", hours, min, sec, ms);
    }
    LOG_AddLine(g_10372924->m_text);
    LOG_AddLine("Creating Light Lists");
    LOG_100734d0(g_10372924->m_70, 1);
    LOG_100734d0(g_10372924->m_6c, 0);
    if (g_10372924->m_flags & 0x40000000) {
        LOG_1008c170();
resume:
        LOG_1008c440();
        if (g_10372924->m_flags & 0x20)
            return 10;
    }
    g_10372924->m_c0 = c->m_blocks;
    g_10372924->m_c4 = 0;
    g_10372924->m_c8 = 0;
    return 1;
}

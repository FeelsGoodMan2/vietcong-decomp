// Group 3 (TODO_1): c_ED_tracks::Frame (10029b90) and GAM_ED_SnapManager (100a3ae0).
#include <windows.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
    void Add(float a, float b, float c);            // 0x100264c0
    c_Vector3 operator-(const c_Vector3 &b) const
    {
        c_Vector3 r;
        r.x = x - b.x;
        r.y = y - b.y;
        r.z = z - b.z;
        return r;
    }
};

struct s_sphere {
    c_Vector3 pos;
    float rad;
};

struct s_ED_vtx16 {
    c_Vector3 pos;
    unsigned int col;
};

class c_Matrix;
struct INP_Mouse {
    int _00[16];
    int m_40;
    int _44[29];
    int m_b8;
};

__declspec(dllimport) void COM_RenderSphere(s_sphere *sp, int segs, c_Matrix *m, unsigned long col, int flag);
__declspec(dllimport) INP_Mouse *INP_GetMouseState();
__declspec(dllimport) int INP_GetKey(unsigned long k);
__declspec(dllimport) void INP_Clear(int a);

struct s_CAM_info {
    c_Vector3 pos;
    int _0c;
    float m_10;
    int _14[4];
    c_Vector3 m_24;
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv7 {
public:
    virtual void A0(); virtual void A1(); virtual void A2(); virtual void A3();
    virtual void A4(); virtual void A5(); virtual void A6();
    virtual void BeginLines();                      // +0x1c
    virtual void EndLines();                        // +0x20
    virtual void A9();
    V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
    virtual void C6(); virtual void C7();
    virtual s_CAM_info *GetCam();                   // +0x70
    virtual void C9();
    V10(D) V10(E)
    virtual void DrawLines(void *vb, unsigned int n, int fvf, int prim, int a, int b, int c, int d); // +0xc8
};

extern c_GAM_drv7 *g_1077748c;

// ---- 10029b90 c_ED_tracks::Frame -------------------------------------------
extern HWND g_10224320;

struct s_NOD;
struct s_GAM_objSlot {
    s_NOD *m_0;
    int m_4;
};
extern s_GAM_objSlot *g_1022456c;

struct s_ED_in109 {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int _1c[5];
    int m_30;
};

struct s_ED_key {
    int m_0;
    c_Vector3 pos;
    c_Vector3 dir;
    c_Vector3 up;
    float fov;
    float m_2c;
};

struct s_ED_ang {
    int m_0;
    c_Vector3 pos;
    float m_10;
};

struct s_ED_keyArr {
    s_ED_key **m_0;
    unsigned int m_4;
    unsigned int m_8;
};

struct s_ED_angArr {
    s_ED_ang **m_0;
    unsigned int m_4;
    unsigned int m_8;
};

struct c_GAM_self {
    c_GAM_self();                                   // 0x100256e0
    int _00[4];
};

int ED_KeyAdd(s_ED_key *a, s_ED_key *b, s_ED_key *out); // 0x1002a650
void GAM_DrawCamGizmo(float size, s_ED_key *cam, unsigned long color); // 0x100317f0

class c_ED_tracks {
public:
    int Mix(s_ED_key *a, s_ED_key *b, int t, s_ED_key *out, c_Vector3 *vel); // 0x10026f40
    int Interp(s_ED_ang *a, s_ED_ang *b, int t, s_ED_ang *out, c_Vector3 *dir); // 0x10027280
    int Func_10027500(s_ED_in109 *in);              // 0x10027500
    int Func_100280c0(s_ED_in109 *in);              // 0x100280c0
    int Func_10028ce0(s_ED_in109 *in);              // 0x10028ce0
    int Rotate(s_ED_in109 *in);                     // 0x10029500
    int Frame(s_ED_in109 *in, unsigned int idx);

    void GetCur(s_ED_key *out)
    {
        if (out)
            *out = m_130;
    }
    void GetBase(s_ED_key *out)
    {
        if (out)
            *out = m_100;
    }
    void GetBaseAng(s_ED_ang *out)
    {
        if (out)
            *out = m_160;
    }
    void GetCurAng(s_ED_ang *out)
    {
        if (out)
            *out = m_174;
    }
    unsigned int Count2()
    {
        return m_1a4 == 2 ? m_1bc.m_8 : 0;
    }
    void GetKey(unsigned int i, s_ED_key *out)
    {
        c_GAM_self dummy;
        if (out && i < m_1b0.m_8) {
            *out = *m_1b0.m_0[i];
            s_ED_key base;
            GetBase(&base);
            ED_KeyAdd(out, &base, out);
        }
    }

    unsigned char _000[0x100];
    s_ED_key m_100;
    s_ED_key m_130;
    s_ED_ang m_160;
    s_ED_ang m_174;
    int m_188;
    int m_18c;
    int _190[5];
    int m_1a4;
    int m_1a8;
    int _1ac;
    s_ED_keyArr m_1b0;
    s_ED_angArr m_1bc;
};

// STUB: GAME 0x10029b90 frame size and register/slot layout
int c_ED_tracks::Frame(s_ED_in109 *in, unsigned int idx)
{
    unsigned int nTicks = 0;
    int hasTicks = 0;
    int *ticks = 0;
    if (!in)
        return -7;
    g_1077748c->BeginLines();
    s_ED_key cur;
    GetCur(&cur);
    switch (in->m_30) {
    case 1:
        if (in->m_18) {
            switch (m_1a8) {
            case 1:
                Func_10027500(in);
                break;
            case 2:
                Func_100280c0(in);
                break;
            }
        }
        break;
    case 2:
        Func_10028ce0(in);
        break;
    case 4:
        Rotate(in);
        break;
    }
    int sel1 = (in->m_0c && m_1a8 == 1) ? 1 : 0;
    int sel2 = (in->m_0c && m_1a8 == 2) ? 1 : 0;
    if (in->m_04 || in->m_08) {
        s_ED_vtx16 *vb = (s_ED_vtx16 *)GlobalAlloc(GPTR, (m_18c - m_188 + 2) * sizeof(s_ED_vtx16));
        unsigned int nVtx = 0;
        unsigned int tickIdx = 0;
        if (sel1) {
            nTicks = SendDlgItemMessageA(g_10224320, 0x495, 0x800c, 0, 0);
            if (nTicks) {
                ticks = new int[nTicks];
                nTicks = SendDlgItemMessageA(g_10224320, 0x495, 0x800c, (WPARAM)ticks, nTicks);
                hasTicks = 1;
            }
            tickIdx = 0;
        }
        unsigned int k;
        for (k = 0; k < m_1b0.m_8; k++) {
            s_ED_key k0;
            GetKey(k, &k0);
            if (in->m_08 && k0.m_0 >= m_188 && k0.m_0 <= m_18c) {
                s_sphere sp;
                sp.pos = k0.pos;
                sp.rad = 0.1f;
                COM_RenderSphere(&sp, 4, 0, sel1 ? 0x88ffffff : 0x88aaaaaa, 0);
            }
            if (in->m_04 && k + 1 < m_1b0.m_8) {
                int hitTick = 0;
                s_ED_key k1;
                GetKey(k + 1, &k1);
                for (int f = k0.m_0; f < k1.m_0; f++) {
                    if (f >= m_188 && f <= m_18c) {
                        s_ED_key tmp;
                        Mix(&k0, &k1, f, &tmp, 0);
                        vb[nVtx].pos = tmp.pos;
                        vb[nVtx].col = sel1 ? 0xeeee3333 : 0xee3333ee;
                        if (hasTicks && k0.m_0 == ticks[tickIdx]) {
                            s_sphere sp;
                            sp.pos = tmp.pos;
                            sp.rad = 0.04f;
                            hitTick = 1;
                            COM_RenderSphere(&sp, 4, 0, sel1 ? 0x88ffffff : 0x88aaaaaa, 0);
                        }
                        nVtx++;
                    }
                }
                if (hitTick && tickIdx + 1 < nTicks)
                    tickIdx++;
                if (k + 2 == m_1b0.m_8) {
                    vb[nVtx].pos = k1.pos;
                    vb[nVtx].col = sel1 ? 0xeeee3333 : 0xee3333ee;
                }
            }
        }
        if (in->m_04 && nVtx)
            g_1077748c->DrawLines(vb, nVtx, 0x42, 3, 0, 6, 1, 1);

        nVtx = 0;
        for (k = 0; k < Count2(); k++) {
            s_ED_ang a0;
            if (k < m_1bc.m_8) {
                a0 = *m_1bc.m_0[k];
                s_ED_ang base;
                GetBaseAng(&base);
                a0.pos.Add(base.pos.x, base.pos.y, base.pos.z);
            }
            if (in->m_08 && a0.m_0 >= m_188 && a0.m_0 <= m_18c) {
                s_sphere sp;
                sp.pos = a0.pos;
                sp.rad = 0.1f;
                COM_RenderSphere(&sp, 4, 0, sel2 ? 0x88ffffff : 0x88aaaaaa, 0);
            }
            if (in->m_04 && k + 1 < Count2()) {
                s_ED_ang a1;
                if (k + 1 < m_1bc.m_8) {
                    a1 = *m_1bc.m_0[k + 1];
                    s_ED_ang base;
                    GetBaseAng(&base);
                    a1.pos.x += base.pos.x;
                    a1.pos.y += base.pos.y;
                    a1.pos.z += base.pos.z;
                }
                for (int f = a0.m_0; f < a1.m_0; f++) {
                    if (f >= m_188 && f <= m_18c) {
                        s_ED_ang tmp;
                        Interp(&a0, &a1, f, &tmp, 0);
                        vb[nVtx].pos = tmp.pos;
                        vb[nVtx].col = sel2 ? 0xeeee3333 : 0xee3333ee;
                        nVtx++;
                    }
                }
                if (k + 2 == Count2()) {
                    vb[nVtx].pos = a1.pos;
                    vb[nVtx].col = sel2 ? 0xeeee3333 : 0xee3333ee;
                }
            }
        }
        if (in->m_04 && nVtx)
            g_1077748c->DrawLines(vb, nVtx, 0x42, 3, 0, 6, 1, 1);
        GlobalFree(vb);
        if (nTicks)
            operator delete(ticks);
    }
    if (m_1a4 == 2) {
        s_ED_ang tgt;
        GetCurAng(&tgt);
        s_sphere sp;
        sp.pos = tgt.pos;
        sp.rad = 0.1f;
        COM_RenderSphere(&sp, 8, 0, sel2 ? 0x88ff8888 : 0x888888ee, 0);
        s_ED_vtx16 line[2];
        line[0].pos = cur.pos;
        line[0].col = 0xddffffff;
        line[1].pos = tgt.pos;
        line[1].col = 0xddffffff;
        g_1077748c->DrawLines(line, 1, 0x42, 2, 0, 6, 1, 1);
    }
    if (in->m_14) {
        if (g_1022456c[idx].m_4 || !g_1022456c[idx].m_0)
            GAM_DrawCamGizmo(1.0f, &cur, sel1 ? 0x88ff8888 : 0x888888ee);
    }
    g_1077748c->EndLines();
    return 0;
}

// ---- 100a3ae0 GAM_ED_SnapManager -------------------------------------------
struct s_POS_trs {
    c_Vector3 pos;
};

struct c_POS {
    int _00[23];
    s_POS_trs *m_5c;
    int _60;
    unsigned int m_64;
};

struct s_NOD {
    s_NOD *m_0;
    c_POS *m_4;
};

struct s_ED_slot {
    int _00[2];
    s_NOD *m_8;
};

struct s_ED_sel {
    unsigned int m_0;
    s_NOD *m_4;
};

struct s_ED_hit {
    unsigned int m_0;
    s_NOD *m_4;
};

class c_ED_ent_list {
public:
    void Pick(unsigned int x, unsigned int y, s_ED_hit *out, void *a, void *b); // 0x10048230
    int PickPos(unsigned int x, unsigned int y, c_Vector3 *pos, c_Vector3 *nrm, int flags); // 0x10048770
};

class c_ED_grid {
public:
    int Pick(float eps, c_Vector3 *out, int *snapped); // 0x100a1b40
    int PickHeight(float eps, c_Vector3 *from, c_Vector3 *out, int *snapped); // 0x100a1ec0
};

struct s_ED_snapState {
    int toGrid;             // 0x00 (1054ef08)
    int lockAxis;           // 0x04 (1054ef0c)
    int toVert;             // 0x08 (1054ef10)
    int toEdge;             // 0x0c (1054ef14)
    int toFace;             // 0x10 (1054ef18)
    float eps;              // 0x14 (1054ef1c)
    int hasStart;           // 0x18 (1054ef20)
    c_Vector3 startPos;     // 0x1c (1054ef24)
    int hasEnd;             // 0x28 (1054ef30)
    c_Vector3 endPos;       // 0x2c (1054ef34)
    int _38[3];             // 0x38 (1054ef40..48)
    HWND hwnd;              // 0x44 (1054ef4c)
    int prevMode;           // 0x48 (1054ef50)
    unsigned int colGrid;   // 0x4c (1054ef54)
    unsigned int colVert;   // 0x50 (1054ef58)
    unsigned int colEdge;   // 0x54 (1054ef5c)
    unsigned int colFace;   // 0x58 (1054ef60)
    c_Vector3 lastPos;      // 0x5c (1054ef64)
};

extern unsigned char g_1022ce40;
extern s_ED_snapState g_1054ef08;
extern c_ED_grid g_1022ceb8;
extern c_ED_ent_list g_1022fc70;
extern s_ED_slot **g_1022fc94;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern unsigned int g_106ab768;

void GAM_1005bb20();                                // 0x1005bb20
void ED_DrawMark(c_Vector3 *p, unsigned int col, float size); // 0x100a2330
int ED_SnapVertex(s_NOD *n, c_Vector3 *pos, c_Vector3 *eye, float eps, c_Vector3 *out); // 0x100a24a0
int ED_SnapEdge(s_NOD *n, c_Vector3 *pos, c_Vector3 *eye, float dist, c_Vector3 *dir, float eps, c_Vector3 *out); // 0x100a2b10
BOOL CALLBACK ED_SnapDlgProc(HWND w, UINT msg, WPARAM wp, LPARAM lp); // 0x100a3670
void ED_ResetView();                                // 0x100a47d0

// STUB: GAME 0x100a3ae0 frame 8 bytes smaller (0x30 vs 0x38), logic complete
int GAM_ED_SnapManager(unsigned long cmd, void *data)
{
    if (!(g_1022ce40 & 1)) {
        g_1022ce40 |= 1;
        g_1054ef08.toGrid = 1;
        g_1054ef08.lockAxis = 0;
        g_1054ef08.toVert = 0;
        g_1054ef08.toEdge = 0;
        g_1054ef08.toFace = 0;
        g_1054ef08.eps = 10.0f;
        g_1054ef08.hasStart = 0;
        g_1054ef08.hasEnd = 0;
        g_1054ef08.colGrid = 0xff44aaff;
        g_1054ef08.colVert = 0xffffaa44;
        g_1054ef08.colEdge = 0xff44ffaa;
        g_1054ef08.colFace = 0xfffa00e6;
        g_1054ef08.hwnd = 0;
        g_1054ef08.prevMode = -1;
        g_1054ef08.lastPos.x = 0.0f;
        g_1054ef08.lastPos.y = 0.0f;
        g_1054ef08.lastPos.z = 0.0f;
        atexit(ED_ResetView);
    }
    switch (cmd) {
    case 1:
        if (!g_1054ef08.hwnd) {
            g_1054ef08.prevMode = g_106ab768;
            g_1054ef08.hwnd = CreateDialogParamA(
                g_1077748c->GetInst(),
                MAKEINTRESOURCEA(0xe5),
                g_1077748c->GetWnd(),
                ED_SnapDlgProc,
                (LPARAM)&g_1054ef08);
            if (!g_1054ef08.hwnd)
                return -1;
            ShowWindow(g_1054ef08.hwnd, SW_SHOW);
            UpdateWindow(g_1054ef08.hwnd);
        }
        return 0;
    case 2:
        if (g_1054ef08.hwnd) {
            DestroyWindow(g_1054ef08.hwnd);
            INP_Clear(1);
            g_1054ef08.prevMode = -1;
            g_1054ef08.hasStart = 0;
            g_1054ef08.hasEnd = 0;
            g_1054ef08.hwnd = 0;
            g_1054ef08.lastPos.x = 0.0f;
            g_1054ef08.lastPos.y = 0.0f;
            g_1054ef08.lastPos.z = 0.0f;
        }
        return 0;
    case 4: {
        if (g_106ab768 != 0xb)
            return 0;
        GAM_1005bb20();
        if (g_1022fca0 < 1)
            return 0;
        INP_Mouse *ms = INP_GetMouseState();
        int snapped = 0;
        unsigned int col;
        if (ms->m_b8) {
            g_1054ef08.hasStart = 0;
            if (g_1022ceb8.Pick(0.0f, &g_1054ef08.startPos, &snapped) == 1) {
                col = g_1054ef08.colGrid;
                g_1054ef08.hasStart = 1;
                g_1054ef08.lastPos = g_1054ef08.startPos;
            } else {
                g_1054ef08.lastPos.x = 0.0f;
                g_1054ef08.lastPos.y = 0.0f;
                g_1054ef08.lastPos.z = 0.0f;
            }
            if (g_1054ef08.toVert == 1 || g_1054ef08.toEdge == 1 || g_1054ef08.toFace == 1) {
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(g_1077748c->GetWnd(), &pt);
                s_ED_hit hit;
                g_1022fc70.Pick(pt.x, pt.y, &hit, 0, 0);
                if (hit.m_0) {
                    c_Vector3 pos, nrm;
                    g_1022fc70.PickPos(pt.x, pt.y, &pos, &nrm, 0);
                    if (g_1054ef08.toFace == 1) {
                        col = g_1054ef08.colFace;
                        g_1054ef08.startPos = pos;
                        g_1054ef08.hasStart = 1;
                        snapped = 1;
                    }
                    if (g_1054ef08.toEdge == 1) {
                        if (hit.m_4) {
                            if (ED_SnapEdge(hit.m_4, &pos, &g_1077748c->GetCam()->pos, g_1077748c->GetCam()->m_10, &g_1077748c->GetCam()->m_24, g_1054ef08.eps, &g_1054ef08.startPos) == 1) {
                                col = g_1054ef08.colEdge;
                                g_1054ef08.hasStart = 1;
                                snapped = 1;
                            }
                        } else if (g_1022fc94[hit.m_0] && g_1022fc94[hit.m_0]->m_8 && g_1022fc94[hit.m_0]->m_8->m_4) {
                            if (ED_SnapEdge(g_1022fc94[hit.m_0]->m_8, &pos, &g_1077748c->GetCam()->pos, g_1077748c->GetCam()->m_10, &g_1077748c->GetCam()->m_24, g_1054ef08.eps, &g_1054ef08.startPos) == 1) {
                                col = g_1054ef08.colEdge;
                                g_1054ef08.hasStart = 1;
                                snapped = 1;
                            }
                        }
                    }
                    if (g_1054ef08.toVert == 1) {
                        if (hit.m_4) {
                            if (ED_SnapVertex(hit.m_4, &pos, &g_1077748c->GetCam()->pos, g_1054ef08.eps, &g_1054ef08.startPos) == 1) {
                                col = g_1054ef08.colVert;
                                g_1054ef08.hasStart = 1;
                                snapped = 1;
                            }
                        } else if (g_1022fc94[hit.m_0] && g_1022fc94[hit.m_0]->m_8 && g_1022fc94[hit.m_0]->m_8->m_4) {
                            if (ED_SnapVertex(g_1022fc94[hit.m_0]->m_8, &pos, &g_1077748c->GetCam()->pos, g_1054ef08.eps, &g_1054ef08.startPos) == 1) {
                                col = g_1054ef08.colVert;
                                g_1054ef08.hasStart = 1;
                                snapped = 1;
                            }
                        }
                    }
                }
            }
        } else if (g_1054ef08.hasStart == 1 && ms->m_40) {
            g_1054ef08.hasEnd = 0;
            if (g_1054ef08.lockAxis == 1) {
                int ctrl = (INP_GetKey(0x1d) || INP_GetKey(0x9d)) ? 1 : 0;
                int shift = (INP_GetKey(0x2a) || INP_GetKey(0x36)) ? 1 : 0;
                if (ctrl == 1 && shift == 1) {
                    if (g_1022ceb8.PickHeight(g_1054ef08.toGrid == 1 ? g_1054ef08.eps : 0.0f, &g_1054ef08.startPos, &g_1054ef08.endPos, &snapped) == 1) {
                        col = g_1054ef08.colGrid;
                        g_1054ef08.hasEnd = 1;
                    }
                } else {
                    if (g_1022ceb8.Pick(g_1054ef08.toGrid == 1 ? g_1054ef08.eps : 0.0f, &g_1054ef08.endPos, &snapped) == 1) {
                        col = g_1054ef08.colGrid;
                        g_1054ef08.hasEnd = 1;
                    }
                }
            } else {
                if (g_1022ceb8.Pick(g_1054ef08.toGrid == 1 ? g_1054ef08.eps : 0.0f, &g_1054ef08.endPos, &snapped) == 1) {
                    col = g_1054ef08.colGrid;
                    g_1054ef08.hasEnd = 1;
                }
            }
            if (g_1054ef08.toVert == 1 || g_1054ef08.toEdge == 1 || g_1054ef08.toFace == 1) {
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(g_1077748c->GetWnd(), &pt);
                s_ED_hit hit;
                g_1022fc70.Pick(pt.x, pt.y, &hit, 0, (void *)1);
                if (hit.m_0) {
                    c_Vector3 pos, nrm;
                    g_1022fc70.PickPos(pt.x, pt.y, &pos, &nrm, 0);
                    if (g_1054ef08.toFace == 1) {
                        col = g_1054ef08.colFace;
                        g_1054ef08.endPos = pos;
                        g_1054ef08.hasEnd = 1;
                        snapped = 1;
                    }
                    if (g_1054ef08.toEdge == 1) {
                        if (hit.m_4) {
                            if (ED_SnapEdge(hit.m_4, &pos, &g_1077748c->GetCam()->pos, g_1077748c->GetCam()->m_10, &g_1077748c->GetCam()->m_24, g_1054ef08.eps, &g_1054ef08.endPos) == 1) {
                                col = g_1054ef08.colEdge;
                                g_1054ef08.hasEnd = 1;
                                snapped = 1;
                            }
                        } else if (g_1022fc94[hit.m_0] && g_1022fc94[hit.m_0]->m_8 && g_1022fc94[hit.m_0]->m_8->m_4) {
                            if (ED_SnapEdge(g_1022fc94[hit.m_0]->m_8, &pos, &g_1077748c->GetCam()->pos, g_1077748c->GetCam()->m_10, &g_1077748c->GetCam()->m_24, g_1054ef08.eps, &g_1054ef08.endPos) == 1) {
                                col = g_1054ef08.colEdge;
                                g_1054ef08.hasEnd = 1;
                                snapped = 1;
                            }
                        }
                    }
                    if (g_1054ef08.toVert == 1) {
                        if (hit.m_4) {
                            if (ED_SnapVertex(hit.m_4, &pos, &g_1077748c->GetCam()->pos, g_1054ef08.eps, &g_1054ef08.endPos) == 1) {
                                col = g_1054ef08.colVert;
                                g_1054ef08.hasEnd = 1;
                                snapped = 1;
                            }
                        } else if (g_1022fc94[hit.m_0] && g_1022fc94[hit.m_0]->m_8 && g_1022fc94[hit.m_0]->m_8->m_4) {
                            if (ED_SnapVertex(g_1022fc94[hit.m_0]->m_8, &pos, &g_1077748c->GetCam()->pos, g_1054ef08.eps, &g_1054ef08.endPos) == 1) {
                                col = g_1054ef08.colVert;
                                g_1054ef08.hasEnd = 1;
                                snapped = 1;
                            }
                        }
                    }
                }
            }
        } else {
            g_1054ef08.hasStart = 0;
            g_1054ef08.hasEnd = 0;
            if (g_1022ceb8.Pick(g_1054ef08.toGrid == 1 ? g_1054ef08.eps : 0.0f, &g_1054ef08.startPos, &snapped) == 1)
                col = g_1054ef08.colGrid;
            if (g_1054ef08.toVert == 1 || g_1054ef08.toEdge == 1 || g_1054ef08.toFace == 1) {
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(g_1077748c->GetWnd(), &pt);
                s_ED_hit hit;
                g_1022fc70.Pick(pt.x, pt.y, &hit, 0, 0);
                if (hit.m_0) {
                    c_Vector3 pos, nrm;
                    g_1022fc70.PickPos(pt.x, pt.y, &pos, &nrm, 0);
                    if (g_1054ef08.toFace == 1) {
                        col = g_1054ef08.colFace;
                        g_1054ef08.startPos = pos;
                        snapped = 1;
                    }
                    if (g_1054ef08.toEdge == 1) {
                        if (hit.m_4) {
                            if (ED_SnapEdge(hit.m_4, &pos, &g_1077748c->GetCam()->pos, g_1077748c->GetCam()->m_10, &g_1077748c->GetCam()->m_24, g_1054ef08.eps, &g_1054ef08.startPos) == 1) {
                                col = g_1054ef08.colEdge;
                                snapped = 1;
                            }
                        } else if (g_1022fc94[hit.m_0] && g_1022fc94[hit.m_0]->m_8 && g_1022fc94[hit.m_0]->m_8->m_4) {
                            if (ED_SnapEdge(g_1022fc94[hit.m_0]->m_8, &pos, &g_1077748c->GetCam()->pos, g_1077748c->GetCam()->m_10, &g_1077748c->GetCam()->m_24, g_1054ef08.eps, &g_1054ef08.startPos) == 1) {
                                col = g_1054ef08.colEdge;
                                snapped = 1;
                            }
                        }
                    }
                    if (g_1054ef08.toVert == 1 && hit.m_0) {
                        if (hit.m_4) {
                            if (ED_SnapVertex(hit.m_4, &pos, &g_1077748c->GetCam()->pos, g_1054ef08.eps, &g_1054ef08.startPos) == 1) {
                                col = g_1054ef08.colVert;
                                snapped = 1;
                            }
                        } else if (g_1022fc94[hit.m_0] && g_1022fc94[hit.m_0]->m_8 && g_1022fc94[hit.m_0]->m_8->m_4) {
                            if (ED_SnapVertex(g_1022fc94[hit.m_0]->m_8, &pos, &g_1077748c->GetCam()->pos, g_1054ef08.eps, &g_1054ef08.startPos) == 1) {
                                col = g_1054ef08.colVert;
                                snapped = 1;
                            }
                        }
                    }
                }
            }
            if (snapped == 1)
                ED_DrawMark(&g_1054ef08.startPos, col, g_1054ef08.eps);
        }
        if (g_1054ef08.hasStart && g_1054ef08.hasEnd) {
            if (snapped == 1)
                ED_DrawMark(&g_1054ef08.endPos, col, g_1054ef08.eps);
            c_Vector3 delta;
            if (snapped == 1)
                delta = g_1054ef08.endPos - g_1054ef08.startPos;
            else
                delta = g_1054ef08.endPos - g_1054ef08.lastPos;
            if (g_1054ef08.lockAxis == 1) {
                int ctrl = (INP_GetKey(0x1d) || INP_GetKey(0x9d)) ? 1 : 0;
                int shift = (INP_GetKey(0x2a) || INP_GetKey(0x36)) ? 1 : 0;
                if (ctrl == 1 && shift == 1) {
                    delta.x = 0.0f;
                    delta.y = 0.0f;
                } else if (ctrl == 1) {
                    delta.x = 0.0f;
                    delta.z = 0.0f;
                } else if (shift == 1) {
                    delta.y = 0.0f;
                    delta.z = 0.0f;
                } else {
                    delta.z = 0.0f;
                }
            }
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_NOD *nod;
                if (g_1022fc9c[i].m_4)
                    nod = g_1022fc9c[i].m_4;
                else if (g_1022fc9c[i].m_0 && g_1022fc94[g_1022fc9c[i].m_0] && g_1022fc94[g_1022fc9c[i].m_0]->m_8)
                    nod = g_1022fc94[g_1022fc9c[i].m_0]->m_8;
                if (nod->m_4) {
                    c_Vector3 p = nod->m_4->m_5c->pos;
                    p.x += delta.x;
                    p.y += delta.y;
                    p.z += delta.z;
                    nod->m_4->m_5c->pos = p;
                    nod->m_4->m_64 |= 4;
                }
            }
            g_1054ef08.startPos.x += delta.x;
            g_1054ef08.startPos.y += delta.y;
            g_1054ef08.startPos.z += delta.z;
            g_1054ef08.lastPos = g_1054ef08.endPos;
        }
        return 0;
    }
    }
    return 0;
}

// Swarm 78: track editor, picking a camera or target key with the mouse.
#include <windows.h>
#include <math.h>
#include <string.h>
#include <float.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
    c_Vector3 Cross(c_Vector3 v) const;             // 0x10024fc0
};
struct s_sphere { c_Vector3 m_pos; float m_r; };

__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) unsigned long CALC_InterLineSphere(c_Vector3 &a, c_Vector3 &b, s_sphere *s, float *t);

class c_GAM_mat44 {
public:
    float m[16];
};
c_GAM_mat44 *GAM_MatFromAxes(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, c_GAM_mat44 *m); // 0x10028c80

struct s_GAM_edCam {
    c_Vector3 m_0;
    float m_c;                  // field of view
    int _10[5];
    c_Vector3 m_24;
    c_Vector3 m_30;
};

class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1();
    virtual int V2();
    virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual HWND GetWnd();          // +0x60
    virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_edCam *GetCam();  // +0x70
};
extern c_GAM_drv7 *g_1077748c;
extern float g_10777484;
extern float g_10777488;

struct s_ED_key {
    int m_0;
    c_Vector3 m_4;
    float m_10[6];
    float m_28;
    float m_2c;
};
struct s_ED_ang {
    int m_0;
    c_Vector3 m_4;
    float m_10;
};

class c_ED_tracks {
public:
    char m_000[0x130];
    s_ED_key m_130;             // current camera key
    int _160[5];
    s_ED_ang m_174;             // current target key
    int _188[7];
    int m_1a4;                  // +0x1a4
    int m_1a8;                  // +0x1a8

    s_ED_key *GetCur(s_ED_key *k) { if (k) *k = m_130; return k; }
    s_ED_ang *GetTarget(s_ED_ang *a) { if (a) *a = m_174; return a; }
};

int ED_FillTimeline(HWND h, int type);              // 0x1002b970

static inline unsigned int ED_Count(HWND h)
{
    int n = SendDlgItemMessageA(h, 0x493, 0x18b, 0, 0);
    return n == -1 ? 0 : n;
}

static inline c_ED_tracks *ED_Item(HWND h, unsigned int i)
{
    if (i >= ED_Count(h))
        return 0;
    int r = SendDlgItemMessageA(h, 0x493, 0x199, i, 0);
    return (c_ED_tracks *)(r == -1 ? 0 : r);
}

static inline c_Vector3 ED_Transform(const c_GAM_mat44 &m, c_Vector3 v)
{
    float w = 1.0f / (m.m[11] * v.z + m.m[3] * v.x + m.m[15] + m.m[7] * v.y);
    c_Vector3 r;
    r.x = (m.m[8] * v.z + m.m[0] * v.x + m.m[12] + m.m[4] * v.y) * w;
    r.y = (m.m[9] * v.z + m.m[1] * v.x + m.m[13] + m.m[5] * v.y) * w;
    r.z = (m.m[10] * v.z + m.m[2] * v.x + m.m[14] + m.m[6] * v.y) * w;
    return r;
}

// STUB: GAME 0x1002c990 frame 4 bytes short and x87 order, logic complete
int ED_PickKey(HWND hDlg)
{
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(g_1077748c->GetWnd(), &pt);
    pt.y -= g_1077748c->V2();
    float sx = (float)pt.x - g_10777488 * 0.5f;
    float sy = (float)pt.y - g_10777484 * 0.5f;
    c_Vector3 v;
    v.y = 1.0f;
    float tx = (float)tan(g_1077748c->GetCam()->m_c * 0.5f);
    v.x = -(sx / (g_10777488 * 0.5f) * tx);
    float tz = (float)tan(g_1077748c->GetCam()->m_c * 0.5f);
    v.z = -(sy / (g_10777488 * 0.5f) * tz);
    v.x = -v.x;

    c_Vector3 *az = &g_1077748c->GetCam()->m_30;
    c_Vector3 *ay = &g_1077748c->GetCam()->m_24;
    c_Vector3 ax;
    ax = ay->Cross(*az);
    c_GAM_mat44 m;
    c_Vector3 d;
    if (!GAM_MatFromAxes(&ax, ay, az, &m))
        d = v;
    else
        d = ED_Transform(m, v);

    c_Vector3 dir;
    c_Vector3 pos = g_1077748c->GetCam()->m_0;
    dir.x = d.x * 1000.0f;
    dir.y = d.y * 1000.0f;
    dir.z = d.z * 1000.0f;
    int best = -1;
    int best2 = -1;
    float dist = FLT_MAX;
    float dist2 = FLT_MAX;

    unsigned int n = ED_Count(hDlg);
    for (unsigned int i = 0; i < n; i++) {
        c_ED_tracks *t = ED_Item(hDlg, i);
        s_ED_key k;
        t->GetCur(&k);
        s_sphere s;
        s.m_pos = k.m_4;
        s.m_r = 1.0f;
        float tt;
        if (CALC_InterLineSphere(pos, dir, &s, &tt)) {
            if (best == -1) {
                best = i;
                dist = tt;
            } else if (dist > tt) {
                dist = tt;
                best = i;
            }
        }
        if (t->m_1a4 == 2) {
            s_ED_ang a;
            t->GetTarget(&a);
            s_sphere s2;
            s2.m_pos = a.m_4;
            s2.m_r = 0.1f;
            float tt2;
            if (CALC_InterLineSphere(pos, dir, &s2, &tt2)) {
                if (best2 == -1) {
                    best2 = i;
                    dist2 = tt2;
                } else if (dist2 > tt2) {
                    dist2 = tt2;
                    best2 = i;
                }
            }
        }
    }

    if (best != -1 || best2 != best) {
        if (dist < dist2) {
            OSI_Set("Camera: %s", ED_Item(hDlg, best));
            if ((unsigned int)best < ED_Count(hDlg)) {
                if (SendDlgItemMessageA(hDlg, 0x493, 0x19f, 0, 0) != best
                    || ((c_ED_tracks *)SendDlgItemMessageA(hDlg, 0x493, 0x199, best, 0))->m_1a8 != 1) {
                    if (SendDlgItemMessageA(hDlg, 0x493, 0x19e, best, 0) != -1)
                        ED_FillTimeline(hDlg, 1);
                }
            }
        } else {
            OSI_Set("Target: %s", ED_Item(hDlg, best2));
            if ((unsigned int)best2 < ED_Count(hDlg)) {
                if (SendDlgItemMessageA(hDlg, 0x493, 0x19f, 0, 0) != best2
                    || ((c_ED_tracks *)SendDlgItemMessageA(hDlg, 0x493, 0x199, best2, 0))->m_1a8 != 2) {
                    if (SendDlgItemMessageA(hDlg, 0x493, 0x19e, best2, 0) != -1)
                        ED_FillTimeline(hDlg, 2);
                }
            }
        }
    }
    return 1;
}

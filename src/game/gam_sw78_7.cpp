// Swarm 78: drawing the bullet trails (two crossed quads per trail).
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline c_Vector3 V_Add(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int type, int tex, int a, int b, int c); // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual void V59(); virtual void V60(); virtual void V61(); virtual void V62();
    virtual void V63(); virtual void V64(); virtual void V65(); virtual void V66();
    virtual void V67(); virtual void V68();
    virtual void Set114(int v);     // +0x114
    virtual void Set118(int v);     // +0x118
    virtual void Set11c(int v);     // +0x11c
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void Set130(int v);     // +0x130
    virtual void V77();
    virtual void Set138(int v);     // +0x138
};
extern c_GAM_drv7 *g_1077748c;
extern float g_106aa314;
extern unsigned int g_1071ba8c;
extern int g_1075cd90;

struct s_GAM_trailDef {
    int _00[0x95];
    int m_254;                  // colour
    float m_258;                // opacity
};
struct s_GAM_trail {
    int m_0;
    s_GAM_trailDef *m_4;
    void *m_8;                  // owner
    int _0c[9];
    c_Vector3 m_30;
    c_Vector3 m_3c;
    c_Vector3 m_48;
    c_Vector3 m_54;
    unsigned int m_60;
    unsigned int m_64;
    int _68[4];
};
extern s_GAM_trail g_10718b78[];

struct s_GAM_vtx {
    c_Vector3 m_pos;
    int m_col;
    float m_u;
    float m_v;
};

static inline void GAM_TrailQuad(s_GAM_vtx *v, const c_Vector3 &from, const c_Vector3 &to, const c_Vector3 &side,
                                 int col0, int col1, float len)
{
    v[0].m_pos = V_Sub(from, side);
    v[0].m_col = col0;
    v[0].m_u = 0.0f;
    v[0].m_v = 0.917968f;
    v[1].m_pos = V_Add(side, from);
    v[1].m_col = col0;
    v[1].m_u = 0.0f;
    v[1].m_v = 0.952941f;
    v[2].m_pos = V_Sub(to, side);
    v[2].m_col = col1;
    v[2].m_u = len;
    v[2].m_v = 0.917968f;
    v[5].m_pos = V_Add(side, to);
    v[5].m_col = col1;
    v[5].m_u = len;
    v[5].m_v = 0.952941f;
    v[3] = v[2];
    v[4] = v[1];
}

// STUB: GAME 0x100d44a0 vector temporaries and induction pointers, logic complete
void GAM_100d44a0(void *p)
{
    s_GAM_vtx v[1000];
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_1071ba8c; i++) {
        s_GAM_trail *e = &g_10718b78[i];
        if (!e->m_8 || e->m_8 != p) {
            s_GAM_trailDef *d = e->m_4;
            int col0 = ((int)((float)e->m_60 * g_106aa314 * d->m_258) << 24) + d->m_254;
            int col1 = ((int)((float)e->m_64 * g_106aa314 * d->m_258) << 24) + d->m_254;
            c_Vector3 r = V_Sub(e->m_48, e->m_54);
            float len = (float)sqrt(r.z * r.z + r.y * r.y + r.x * r.x) * 0.2f;
            GAM_TrailQuad(&v[n], e->m_48, e->m_54, e->m_3c, col0, col1, len);
            GAM_TrailQuad(&v[n + 6], e->m_48, e->m_54, e->m_30, col0, col1, len);
            n += 12;
        }
        if (n > 0x3b6)
            break;
    }
    if (n > 0) {
        g_1077748c->Set130(0);
        g_1077748c->Set11c(1);
        g_1077748c->Set114(1);
        g_1077748c->Set138(3);
        g_1077748c->Set118(1);
        g_1077748c->Draw(v, n / 3, 0x142, 4, g_1075cd90, 6, 1, 1);
        g_1077748c->Set11c(3);
    }
}

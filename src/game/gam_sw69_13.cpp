// Swarm 69, part 13: editor picking of an entity under the mouse.
#include <windows.h>
#include <math.h>

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);

class c_Vector3 {
public:
    float x, y, z;
};
struct s_ED_mat { float m[4][4]; };
s_ED_mat *GAM_MatFromAxes(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, s_ED_mat *m); // 0x10028c80

static __forceinline c_Vector3 TransformI(c_Vector3 *p, s_ED_mat *m)
{
    if (!m) {
        return *p;
    }
    c_Vector3 r;
    c_Vector3 *q = p;
    float w = 1.0f / (q->x * m->m[0][3] + q->z * m->m[2][3] + q->y * m->m[1][3] + m->m[3][3]);
    float v = (q->x * m->m[0][0] + q->z * m->m[2][0] + q->y * m->m[1][0] + m->m[3][0]) * w;
    r.x = v;
    r.y = (q->x * m->m[0][1] + q->z * m->m[2][1] + q->y * m->m[1][1] + m->m[3][1]) * w;
    r.z = (q->x * m->m[0][2] + q->z * m->m[2][2] + q->y * m->m[1][2] + m->m[3][2]) * w;
    return r;
}

inline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

struct s_ED_camP {
    c_Vector3 m_0;                  // position
    float m_c;                      // field of view
    int _10[5];
    c_Vector3 m_24, m_30;           // axes
};
class c_GAM_drvK {
public:
    virtual void F0(); virtual void F1(); virtual void F2(); virtual void F3();
    virtual void F4(); virtual void F5(); virtual void F6(); virtual void F7();
    virtual void F8(); virtual void F9(); virtual void F10(); virtual void F11();
    virtual void F12(); virtual void F13(); virtual void F14(); virtual void F15();
    virtual void F16(); virtual void F17(); virtual void F18(); virtual void F19();
    virtual void F20(); virtual void F21(); virtual void F22(); virtual void F23();
    virtual void F24(); virtual void F25(); virtual void F26(); virtual void F27();
    virtual s_ED_camP *GetCam();    // +0x70
};
extern c_GAM_drvK *g_1077748c;
extern float g_10777484, g_10777488;
extern int g_106a2bf8[4];
extern int g_106a2c20;
extern int g_106ab774;

struct s_NOD {
    int _00[22];
    unsigned int m_58;              // +0x58
    int _5c[8];
    unsigned int m_7c;              // +0x7c
};
struct s_ED_pick {
    c_Vector3 m_0, m_c;
    float m_18;
    s_NOD *m_1c;
    int _20[3];
    void *m_2c;
    void *m_30;
};
struct s_ED_slot {
    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
    int _00[2];
    s_NOD *m_8;
};
struct s_ED_hit { unsigned int m_0; s_NOD *m_4; };

static __forceinline unsigned int ED_GetNodeTypeRights(unsigned int t)
{
    switch (t) {
    case 6:
        return 0xb;
    case 8:
        return 5;
    case 0xa:
        return 4;
    case 0:
    case 1:
    case 7:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x11:
    case 0x102:
        return 1;
    case 9:
    case 0x13:
    case 0x101:
    case 0x103:
    case 0x104:
    case 0x105:
    case 0x106:
        return 0xa;
    case 0x10:
        return 8;
    default:
        LG(1, "ED_GetNodeTypeRights() - unknown node type: %d", t);
        return 0;
    }
}

class c_ED_ent_list {
public:
    void Pick(unsigned int x, unsigned int y, s_ED_hit *out, void *a, void *b); // 0x10048230
    int _00[9];
    s_ED_slot **m_24;               // +0x24
    unsigned int m_28;              // +0x28
};

// STUB: GAME 0x10048230 frame layout of the temporaries, logic complete
void c_ED_ent_list::Pick(unsigned int x, unsigned int y, s_ED_hit *out, void *a, void *b)
{
    out->m_0 = 0;
    float mx = x - g_10777488 * 0.5f;
    float my = y - g_10777484 * 0.5f;
    s_ED_camP *cam = g_1077748c->GetCam();
    float t = (float)tan(cam->m_c * 0.5f);
    float hw = g_10777488 * 0.5f;
    c_Vector3 v;
    v.y = 1.0f;
    v.x = -(mx / hw * t);
    v.z = -(my / hw * t);
    v.x = -v.x;
    c_Vector3 ax = cam->m_30;
    c_Vector3 side = V_Cross(cam->m_24, ax);
    s_ED_mat mat;
    GAM_MatFromAxes(&side, &cam->m_24, &cam->m_30, &mat);
    c_Vector3 dir = TransformI(&v, &mat);
    s_ED_pick p;
    p.m_0 = cam->m_0;
    p.m_c.x = dir.x * 1000.0f;
    p.m_c.y = dir.y * 1000.0f;
    p.m_c.z = dir.z * 1000.0f;
    p.m_2c = a;
    p.m_30 = b;
    s_NOD *node = 0;
    unsigned int found = 0;
    float best = 3.402823466e+38f;
    for (unsigned int i = 1; i < m_28; i++) {
        s_ED_slot *sl = m_24[i];
        if (sl) {
            unsigned int r = ED_GetNodeTypeRights(sl->m_8->m_7c);
            if (g_106a2c20 == 1 || (r & 1) && g_106a2bf8[0] || (r & 2) && g_106a2bf8[1]
                || (r & 4) && g_106a2bf8[2] || (r & 8) && g_106a2bf8[3]) {
                p.m_18 = 3.402823466e+38f;
                m_24[i]->Prop(0x65, 0, &p);
                if (p.m_18 < best) {
                    best = p.m_18;
                    node = p.m_1c;
                    found = i;
                }
            }
        }
    }
    if (!g_106ab774) {
        out->m_0 = found;
        out->m_4 = 0;
    } else if (node && (node->m_58 & 8)) {
        out->m_0 = found;
        out->m_4 = 0;
    } else {
        out->m_0 = found;
        out->m_4 = node;
    }
}

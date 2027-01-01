// Bounding box of the listed objects.
#include <float.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
struct s_GAM_mat44 { float m[16]; };
class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();                         // 0x10032ee0
    int _00[3];
    float m_c[16];                  // +0xc, world matrix
};
struct s_GAM_hnode { int m_0; c_GAM_wnode *m_4; };
struct s_GAM_hobj {
    int m_0;
    float *m_4;                     // box: x0, x1, y0, y1, z0, z1
    s_GAM_hnode *m_8;
};
struct s_GAM_box114 { float x0, x1, y0, y1, z0, z1; };
extern s_GAM_hobj **g_1022fc94;
extern unsigned int g_1022fc98;

inline c_Vector3 GAM_MulPoint114(const c_Vector3 &v, const float *m)
{
    c_Vector3 r;
    if (m) {
        float w = 1.0f / (m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15]);
        r.x = (m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12]) * w;
        r.y = (m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13]) * w;
        r.z = (m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]) * w;
    } else
        r = v;
    return r;
}

static __forceinline c_Vector3 GAM_Project114(const c_Vector3 &v, const float *m)
{
    if (!m)
        return v;
    c_Vector3 r;
    float w = 1.0f / (m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15]);
    r.x = (m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12]) * w;
    r.y = (m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13]) * w;
    r.z = (m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]) * w;
    return r;
}

static __forceinline c_Vector3 GAM_ToWorld114(c_GAM_wnode *n, const c_Vector3 &v)
{
    n->GetWorld();
    return GAM_Project114(v, n->m_c);
}

// FUNCTION: GAME 0x10089ae0
void GAM_10089ae0(void *p)
{
    s_GAM_box114 *b = (s_GAM_box114 *)p;
    b->x0 = b->y0 = b->z0 = FLT_MAX;
    b->x1 = b->y1 = b->z1 = -FLT_MAX;
    for (unsigned int i = 0; i < g_1022fc98; i++) {
        s_GAM_hobj *o = g_1022fc94[i];
        if (!o || !o->m_0 || !o->m_4)
            continue;
        c_Vector3 lo, hi;
        lo.x = o->m_4[0];
        lo.y = o->m_4[2];
        lo.z = o->m_4[4];
        hi.x = o->m_4[1];
        hi.y = o->m_4[3];
        hi.z = o->m_4[5];
        lo = GAM_ToWorld114(o->m_8->m_4, lo);
        hi = GAM_ToWorld114(g_1022fc94[i]->m_8->m_4, hi);
        if (lo.x > -100000.0f && lo.y > -100000.0f && lo.z > -100000.0f &&
            hi.x < 100000.0f && hi.y < 100000.0f && hi.z < 100000.0f) {
            if (b->x0 > lo.x)
                b->x0 = lo.x;
            if (b->x1 < hi.x)
                b->x1 = hi.x;
            if (b->y0 > lo.y)
                b->y0 = lo.y;
            if (b->y1 < hi.y)
                b->y1 = hi.y;
            if (b->z0 > lo.z)
                b->z0 = lo.z;
            if (b->z1 < hi.z)
                b->z1 = hi.z;
        }
    }
}

// Effects: draw and release.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_GAM_skePose {
    c_Vector3 m_0;
    float m_c[3];
    float m_18;
    unsigned int m_1c;
    struct { int m_idx; float m_a, m_b; } m_20[5];
};
class c_GAM_skeScene {
public:
    void Draw(s_GAM_skePose *p);                    // 0x100b1170
};
struct s_GAM_matW { float m[4][4]; };
void GAM_MatDecompose(s_GAM_matW *m, float *a, float *b, float *c, float *d, float *e, float *f, float *g, float *h, float *i); // 0x10041eb0
extern float g_102032e4[];

struct s_GAM_eff {
    c_Vector3 m_0;
    c_Vector3 m_c;
    c_Vector3 m_18;
    int _24[0x39];
    c_Vector3 m_108;
    c_Vector3 m_114;
    c_Vector3 m_120;            // direction
    c_Vector3 m_12c;            // up
    c_GAM_skeScene *m_138;
    float m_13c;
    int _140;
    int m_144, m_148, m_14c;
    float m_150;
    int m_154;
    int m_158;                  // type
};

__forceinline c_Vector3 V_Cross(const c_Vector3 &u, const c_Vector3 &d)
{
    c_Vector3 r;
    r.x = d.z * u.y - d.y * u.z;
    r.y = d.x * u.z - d.z * u.x;
    r.z = d.y * u.x - d.x * u.y;
    return r;
}
struct s_GAM_row { c_Vector3 v; float w; };
// rows: up x dir, dir, up
__forceinline void GAM_Basis(s_GAM_matW &m, const c_Vector3 &u, c_Vector3 d)
{
    s_GAM_row *r = (s_GAM_row *)&m;
    c_Vector3 c = V_Cross(u, d);
    r[0].w = 0;
    r[1].w = 0;
    r[2].w = 0;
    r[3].v.x = 0;
    r[3].v.y = 0;
    r[3].v.z = 0;
    r[3].w = 1.0f;
    r[0].v = c;
    r[1].v = u;
    r[2].v = d;
}

__inline void V_Normalize(c_Vector3 &v)
{
    float l = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (l > 0.0f) {
        float i = 1.0f / l;
        v.x *= i;
        v.y *= i;
        v.z *= i;
    }
}

// STUB: GAME 0x100bd240 x87 scheduling in basis setup
int GAM_EffDraw(s_GAM_eff *e)
{
    s_GAM_skePose pose;
    s_GAM_matW m;
    float rx, ry, rz, kx, ky, kz, tx, ty, tz;

    if (!e->m_154)
        return 1;
    pose.m_0 = e->m_0;
    pose.m_18 = g_102032e4[e->m_158];
    GAM_Basis(m, e->m_120, e->m_12c);
    GAM_MatDecompose(&m, &rx, &ry, &rz, &kx, &ky, &kz, &tx, &ty, &tz);
    pose.m_c[0] = rx;
    pose.m_c[1] = ry;
    pose.m_c[2] = rz;
    pose.m_1c = 1;
    pose.m_20[0].m_idx = 0;
    pose.m_20[0].m_b = 1.0f;
    pose.m_20[0].m_a = e->m_150 + e->m_13c;
    e->m_138->Draw(&pose);
    return 0;
}

static __forceinline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 V_Cross2(const c_Vector3 &u, c_Vector3 d)
{
    c_Vector3 r;
    r.x = d.z * u.y - d.y * u.z;
    r.y = d.x * u.z - d.z * u.x;
    r.z = d.y * u.x - d.x * u.y;
    return r;
}

static __forceinline float V_Len(float x, float y, float z)
{
    return (float)sqrt(x * x + y * y + z * z);
}

static __forceinline float V_LenUp(float x, float y, float z)
{
    return (float)sqrt(x * x + (y * y + z * z));
}

static __forceinline void V_Norm(c_Vector3 &v)
{
    float l = V_Len(v.x, v.y, v.z);
    if (l > 0.0f) {
        float i = 1.0f / l;
        v.x *= i;
        v.y *= i;
        v.z *= i;
    }
}

static __forceinline void V_NormUp(c_Vector3 &v)
{
    float l = V_LenUp(v.x, v.y, v.z);
    if (l > 0.0f) {
        float i = 1.0f / l;
        v.x *= i;
        v.y *= i;
        v.z *= i;
    }
}

// FUNCTION: GAME 0x100bd430
int GAM_EffRelease(s_GAM_eff *e)
{
    e->m_0 = e->m_c;
    e->m_108 = e->m_c;
    e->m_114 = e->m_c;
    e->m_13c = 0;
    e->m_120 = V_Sub(e->m_18, e->m_c);
    V_Norm(e->m_120);
    e->m_12c.y = e->m_120.x;
    e->m_12c.x = -e->m_120.y;
    e->m_12c.z = 0;
    e->m_12c = V_Cross2(e->m_120, e->m_12c);
    V_NormUp(e->m_12c);
    e->m_144 = 0;
    e->m_148 = 0;
    e->m_14c = 0;
    e->m_158 = 0;
    e->m_154 = 1;
    return 0;
}

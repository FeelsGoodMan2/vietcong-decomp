// Fx "C" and "D" animals: draw.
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

struct s_GAM_colShape { int _00[3]; float m_c; };
struct s_COL_obj { int _00[2]; s_GAM_colShape *m_8; c_Vector3 m_c; };

struct s_GAM_fxC {
    s_COL_obj *m_0;
    c_GAM_skeScene *m_4;
    int _08[3];
    c_Vector3 m_14;                 // direction
    c_Vector3 m_20;                 // up
    int _2c[9];
    float m_50;                     // animation time
    int _54;
    float m_58;                     // animation speed
    int _5c[6];
    int m_74;                       // state
};
struct s_GAM_fxD : public s_GAM_fxC {};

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

static __forceinline void Set3(float *v, float a, float b, float c)
{
    v[0] = a;
    v[1] = b;
    v[2] = c;
}

static __forceinline c_Vector3 GAM_CrossUD(const c_Vector3 &u, c_Vector3 d)
{
    c_Vector3 r;
    r.x = d.z * u.y - d.y * u.z;
    r.y = d.x * u.z - d.z * u.x;
    r.z = d.y * u.x - d.x * u.y;
    return r;
}

static __forceinline void GAM_BasisUD(s_GAM_matW &m, const c_Vector3 &u, const c_Vector3 &d)
{
    c_Vector3 c = GAM_CrossUD(u, d);
    m.m[0][3] = 0;
    m.m[1][3] = 0;
    m.m[2][3] = 0;
    m.m[3][0] = 0;
    m.m[3][1] = 0;
    m.m[3][2] = 0;
    m.m[3][3] = 1.0f;
    m.m[0][0] = c.x;
    m.m[0][1] = c.y;
    m.m[0][2] = c.z;
    m.m[1][0] = u.x;
    m.m[1][1] = u.y;
    m.m[1][2] = u.z;
    m.m[2][0] = d.x;
    m.m[2][1] = d.y;
    m.m[2][2] = d.z;
}

// FUNCTION: GAME 0x100b8c80
int GAM_FxDrawC(s_GAM_fxC *o)
{
    s_GAM_skePose pose;
    s_GAM_matW m;
    float rx, ry, rz, kx, ky, kz, tx, ty, tz;
    s_COL_obj *b = o->m_0;

    pose.m_0.x = b->m_c.x;
    pose.m_0.y = b->m_c.y;
    pose.m_0.z = b->m_c.z - b->m_8->m_c;
    pose.m_18 = b->m_8->m_c;
    GAM_BasisUD(m, o->m_14, o->m_20);
    GAM_MatDecompose(&m, &rx, &ry, &rz, &kx, &ky, &kz, &tx, &ty, &tz);
    Set3(pose.m_c, rx, ry, rz);
    pose.m_1c = 1;
    switch (o->m_74) {
    case 0:
    case 2:
        pose.m_20[0].m_idx = 2;
        break;
    case 1:
        pose.m_20[0].m_idx = 1;
        break;
    case 3:
    case 4:
        pose.m_20[0].m_idx = 0;
        break;
    case 5:
        pose.m_20[0].m_idx = 3;
        break;
    case 6:
        pose.m_20[0].m_idx = 4;
        break;
    case 7:
        pose.m_20[0].m_idx = 5;
        break;
    }
    pose.m_20[0].m_b = 1.0f;
    pose.m_20[0].m_a = o->m_58 * o->m_50;
    o->m_4->Draw(&pose);
    return 0;
}

// FUNCTION: GAME 0x100bb920
int GAM_FxDrawD(s_GAM_fxD *o)
{
    s_GAM_skePose pose;
    s_GAM_matW m;
    float rx, ry, rz, kx, ky, kz, tx, ty, tz;
    s_COL_obj *b = o->m_0;

    pose.m_0.x = b->m_c.x;
    pose.m_0.y = b->m_c.y;
    pose.m_0.z = b->m_c.z - b->m_8->m_c;
    pose.m_18 = b->m_8->m_c;
    GAM_BasisUD(m, o->m_14, o->m_20);
    GAM_MatDecompose(&m, &rx, &ry, &rz, &kx, &ky, &kz, &tx, &ty, &tz);
    Set3(pose.m_c, rx, ry, rz);
    pose.m_1c = 1;
    switch (o->m_74) {
    case 0:
    case 1:
        pose.m_20[0].m_idx = 0;
        break;
    case 2:
        pose.m_20[0].m_idx = 1;
        break;
    case 3:
        pose.m_20[0].m_idx = 2;
        break;
    case 4:
        pose.m_20[0].m_idx = 3;
        break;
    case 5:
        pose.m_20[0].m_idx = 4;
        break;
    case 6:
        pose.m_20[0].m_idx = 5;
        break;
    case 7:
        pose.m_20[0].m_idx = 6;
        break;
    }
    pose.m_20[0].m_b = 1.0f;
    pose.m_20[0].m_a = o->m_58 * o->m_50;
    o->m_4->Draw(&pose);
    return 0;
}


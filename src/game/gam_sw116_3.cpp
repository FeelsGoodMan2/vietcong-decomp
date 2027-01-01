// Fx "B" animals: draw, hit by a ray.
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
extern float g_106ac564;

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

__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);

struct s_GAM_colShape { int _00[3]; float m_c; };
struct s_COL_obj { int _00[2]; s_GAM_colShape *m_8; c_Vector3 m_c; };
struct s_GAM_seq { int _00[2]; float m_8; unsigned int m_c; };
struct s_GAM_str {
    s_GAM_seq *m_0;
    __forceinline float Len() { return (float)m_0->m_c / m_0->m_8; }
};
struct s_GAM_fxAnims { int _00[2]; s_GAM_str *m_8[5]; };

struct s_GAM_fxB {
    s_COL_obj *m_0;
    s_GAM_fxAnims *m_4;
    c_Vector3 m_8;
    c_Vector3 m_14;                 // direction
    c_Vector3 m_20;                 // up
    int _2c[9];
    float m_50;                     // animation time
    float m_54;                     // animation length
    float m_58;                     // animation speed
    int _5c[6];
    int m_74;                       // state
    int _78[2];
    c_Vector3 m_80;                 // dead: speed
    c_Vector3 m_8c;                 // dead: turning
};

static __forceinline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
static __forceinline float V_DotL(c_Vector3 a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static __forceinline c_Vector3 V_CrossV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}
static __forceinline void V_AddTo(c_Vector3 &a, c_Vector3 b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}
static __forceinline void V_AddToR(c_Vector3 &a, const c_Vector3 &b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}
static __forceinline void V_Scale(c_Vector3 &v, float f)
{
    v.x *= f;
    v.y *= f;
    v.z *= f;
}

static __forceinline void GAM_FxSound(s_COL_obj *o, unsigned long id)
{
    SNDS_PlaySound(0, id, COM_SndCtrl_Create(&o->m_c, 1, 0), 1, 0, 0x80000000, 0, 0);
}

// FUNCTION: GAME 0x100b4440
int GAM_FxRayB(s_GAM_fxB *o, c_Vector3 *p, c_Vector3 *d)
{
    if (o->m_74 != 5) {
        o->m_74 = 5;
        o->m_50 = 0;
        o->m_58 = 1.0f;
        o->m_54 = o->m_4->m_8[4]->Len();
        o->m_80.x = 0;
        o->m_80.y = 0;
        o->m_80.z = 0;
        o->m_8c.x = 0;
        o->m_8c.y = 0;
        o->m_8c.z = 0;
        GAM_FxSound(o->m_0, 0x2b61);
    }
    V_AddTo(o->m_80, *d);
    V_AddToR(o->m_8c, V_CrossV(V_Sub(*p, o->m_0->m_c), *d));
    float l = V_DotL(o->m_8c, o->m_8c);
    if (l > g_106ac564 * g_106ac564)
        V_Scale(o->m_8c, g_106ac564 / (float)sqrt(l));
    return 0;
}

static __forceinline void Set3(float *v, float a, float b, float c)
{
    v[0] = a;
    v[1] = b;
    v[2] = c;
}

static __forceinline void GAM_BasisB(s_GAM_matW &m, const c_Vector3 &u, c_Vector3 d)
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
    r[0].v.x = c.x;
    r[0].v.y = c.y;
    r[0].v.z = c.z;
    r[1].v = u;
    r[2].v = d;
}

// FUNCTION: GAME 0x100b5f10
int GAM_FxDrawB(s_GAM_fxB *o)
{
    s_GAM_skePose pose;
    s_GAM_matW m;
    float rx, ry, rz, kx, ky, kz, tx, ty, tz;
    s_COL_obj *b = o->m_0;

    pose.m_0.x = b->m_c.x - b->m_8->m_c * o->m_14.x;
    pose.m_0.y = b->m_c.y - b->m_8->m_c * o->m_14.y;
    pose.m_0.z = b->m_c.z - b->m_8->m_c;
    pose.m_18 = b->m_8->m_c;
    GAM_BasisB(m, o->m_14, o->m_20);
    GAM_MatDecompose(&m, &rx, &ry, &rz, &kx, &ky, &kz, &tx, &ty, &tz);
    Set3(pose.m_c, rx, ry, rz);
    pose.m_1c = 1;
    switch (o->m_74) {
    case 0:
    case 3:
        pose.m_20[0].m_idx = 3;
        break;
    case 1:
        pose.m_20[0].m_idx = 0;
        break;
    case 2:
        pose.m_20[0].m_idx = 1;
        break;
    case 4:
        pose.m_20[0].m_idx = 2;
        break;
    case 5:
        pose.m_20[0].m_idx = 4;
        break;
    }
    pose.m_20[0].m_a = o->m_58 * o->m_50;
    pose.m_20[0].m_b = 1.0f;
    ((c_GAM_skeScene *)o->m_4)->Draw(&pose);
    return 0;
}

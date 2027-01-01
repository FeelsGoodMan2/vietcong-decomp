// Swarm 101, part 2: small animals, drawing and picking.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_sphere { c_Vector3 m_0; float m_c; };
struct s_COL_obj { int _00[2]; s_sphere *m_8; c_Vector3 m_c; };

struct s_GAM_skePose {
    c_Vector3 m_0;
    float m_c[3];
    float m_18;
    unsigned int m_1c;
    struct { int m_idx; float m_a, m_b; } m_20[5];
};
class c_GAM_skeScene {
public:
    int Hit(s_GAM_skePose *p, c_Vector3 *a, c_Vector3 *b, float *t); // 0x100b0ff0
    void Draw(s_GAM_skePose *p);                    // 0x100b1170
};
struct s_GAM_matW { float m[4][4]; };
void GAM_MatDecompose(s_GAM_matW *m, float *a, float *b, float *c, float *d, float *e, float *f, float *g, float *h, float *i); // 0x10041eb0
extern float g_102030b0;

// rows: up x dir, dir, up
__forceinline c_Vector3 V_Cross(const c_Vector3 &u, const c_Vector3 &d)
{
    c_Vector3 r;
    r.x = d.z * u.y - d.y * u.z;
    r.y = d.x * u.z - d.z * u.x;
    r.z = d.y * u.x - d.x * u.y;
    return r;
}
struct s_GAM_row { c_Vector3 v; float w; };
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
__forceinline void GAM_Angles(s_GAM_skePose &pose, const c_Vector3 &u, const c_Vector3 &d)
{
    s_GAM_matW m;
    float rx, ry, rz, px, py, pz, sx, sy, sz;
    GAM_Basis(m, u, d);
    GAM_MatDecompose(&m, &rx, &ry, &rz, &px, &py, &pz, &sx, &sy, &sz);
    pose.m_c[0] = rx;
    pose.m_c[1] = ry;
    pose.m_c[2] = rz;
}

// States: 0 stands, 1 walks, 2 dead
struct s_GAM_fxA {
    s_COL_obj *m_0;
    int _04[0x37];
    s_COL_obj *m_e0;                // body
    c_GAM_skeScene *m_e4;
    float m_e8;                     // animation time
    int _ec[7];
    unsigned int m_108;             // state
    int _10c[4];
    c_Vector3 m_11c;                // direction
    c_Vector3 m_128;                // up
};

static __forceinline void GAM_Set3(float *d, float x, float y, float z)
{
    d[0] = x;
    d[1] = y;
    d[2] = z;
}

static __forceinline c_Vector3 GAM_CrossA(const c_Vector3 &u, c_Vector3 d)
{
    c_Vector3 r;
    r.x = d.z * u.y - d.y * u.z;
    r.y = d.x * u.z - d.z * u.x;
    r.z = d.y * u.x - d.x * u.y;
    return r;
}

static __forceinline void GAM_BasisA(s_GAM_matW &m, const c_Vector3 &u, const c_Vector3 &d)
{
    c_Vector3 c = GAM_CrossA(u, d);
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

// FUNCTION: GAME 0x100b3220
int GAM_FxDrawA(s_GAM_fxA *o)
{
    s_GAM_skePose pose;
    switch (o->m_108) {
    case 2: {
        pose.m_0.x = o->m_e0->m_c.x - o->m_e0->m_8->m_c * o->m_11c.x;
        pose.m_0.y = o->m_e0->m_c.y - o->m_e0->m_8->m_c * o->m_11c.y;
        pose.m_0.z = o->m_e0->m_c.z - o->m_e0->m_8->m_c;
        pose.m_18 = o->m_e0->m_8->m_c;
        s_GAM_matW m;
        float rx, ry, rz, px, py, pz, sx, sy, sz;
        GAM_BasisA(m, o->m_11c, o->m_128);
        GAM_MatDecompose(&m, &rx, &ry, &rz, &px, &py, &pz, &sx, &sy, &sz);
        GAM_Set3(pose.m_c, rx, ry, rz);
        pose.m_1c = 1;
        pose.m_20[0].m_idx = 1;
        pose.m_20[0].m_a = 0;
        pose.m_20[0].m_b = 1.0f;
        break;
    }
    case 0:
    case 1:
        pose.m_0.x = o->m_0->m_c.x;
        pose.m_0.y = o->m_0->m_c.y;
        pose.m_0.z = o->m_0->m_c.z - o->m_0->m_8->m_c;
        pose.m_18 = o->m_0->m_8->m_c;
        pose.m_c[2] = (float)atan2(o->m_11c.x, o->m_11c.y);
        pose.m_c[0] = 0;
        pose.m_c[1] = 0;
        pose.m_1c = 1;
        pose.m_20[0].m_idx = 0;
        pose.m_20[0].m_a = g_102030b0 * o->m_e8;
        pose.m_20[0].m_b = 1.0f;
        break;
    }
    o->m_e4->Draw(&pose);
    return 0;
}

struct s_GAM_fxE {
    s_COL_obj *m_0;
    c_GAM_skeScene *m_4;
    int _08[3];
    c_Vector3 m_14;                 // direction
    c_Vector3 m_20;                 // up
    int _2c[10];
    float m_54;                     // animation time
    float m_58;                     // animation length
    float m_5c;                     // animation speed
    int _60[9];
    int m_84;                       // state
};

#define GAM_POSE_E \
    pose.m_0.x = o->m_0->m_c.x; \
    pose.m_0.y = o->m_0->m_c.y; \
    pose.m_0.z = o->m_0->m_c.z - o->m_0->m_8->m_c; \
    pose.m_18 = o->m_0->m_8->m_c; \
    GAM_Angles(pose, o->m_14, o->m_20); \
    pose.m_1c = 1; \
    switch (o->m_84) { \
    case 0: pose.m_20[0].m_idx = 0; break; \
    case 1: pose.m_20[0].m_idx = 1; break; \
    case 2: pose.m_20[0].m_idx = 2; break; \
    case 3: pose.m_20[0].m_idx = 3; break; \
    case 4: pose.m_20[0].m_idx = 4; break; \
    case 5: pose.m_20[0].m_idx = 5; break; \
    case 6: pose.m_20[0].m_idx = 6; break; \
    case 7: pose.m_20[0].m_idx = 7; break; \
    case 8: pose.m_20[0].m_idx = 8; break; \
    case 9: pose.m_20[0].m_idx = 9; break; \
    case 10: pose.m_20[0].m_idx = 10; break; \
    case 11: pose.m_20[0].m_idx = 11; break; \
    case 12: pose.m_20[0].m_idx = 12; break; \
    }

// STUB: GAME 0x100c21d0 stack slots of the pose and matrix
int GAM_FxDistE(s_GAM_fxE *o, c_Vector3 *a, c_Vector3 *b, float *t)
{
    s_GAM_skePose pose;
    GAM_POSE_E
    pose.m_20[0].m_a = o->m_5c * o->m_54;
    c_Vector3 p = *a;
    pose.m_20[0].m_b = 1.0f;
    c_Vector3 d;
    d.x = b->x - p.x;
    d.y = b->y - p.y;
    d.z = b->z - p.z;
    c_Vector3 e = d;
    return o->m_4->Hit(&pose, a, &e, t) == 1;
}

// FUNCTION: GAME 0x100c2500
int GAM_FxDrawE(s_GAM_fxE *o)
{
    s_GAM_skePose pose;
    s_GAM_matW m;
    float rx, ry, rz, px, py, pz, sx, sy, sz;
    s_COL_obj *b = o->m_0;

    pose.m_0.x = b->m_c.x;
    pose.m_0.y = b->m_c.y;
    pose.m_0.z = b->m_c.z - b->m_8->m_c;
    pose.m_18 = b->m_8->m_c;
    GAM_BasisA(m, o->m_14, o->m_20);
    GAM_MatDecompose(&m, &rx, &ry, &rz, &px, &py, &pz, &sx, &sy, &sz);
    GAM_Set3(pose.m_c, rx, ry, rz + 3.1415927f);
    pose.m_1c = 1;
    switch (o->m_84) {
    case 0: pose.m_20[0].m_idx = 0; break;
    case 1: pose.m_20[0].m_idx = 1; break;
    case 2: pose.m_20[0].m_idx = 2; break;
    case 3: pose.m_20[0].m_idx = 3; break;
    case 4: pose.m_20[0].m_idx = 4; break;
    case 5: pose.m_20[0].m_idx = 5; break;
    case 6: pose.m_20[0].m_idx = 6; break;
    case 7: pose.m_20[0].m_idx = 7; break;
    case 8: pose.m_20[0].m_idx = 8; break;
    case 9: pose.m_20[0].m_idx = 9; break;
    case 10: pose.m_20[0].m_idx = 10; break;
    case 11: pose.m_20[0].m_idx = 11; break;
    case 12: pose.m_20[0].m_idx = 12; break;
    }
    pose.m_20[0].m_b = 1.0f;
    pose.m_20[0].m_a = o->m_5c * o->m_54;
    o->m_4->Draw(&pose);
    return 0;
}

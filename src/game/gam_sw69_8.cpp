// Swarm 69, part 8: points of a player used by AI line of sight tests.
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_ED_mat { float m[4][4]; };
struct s_GAM_mat4 { float m[16]; };
struct s_GAM_mat16 { float m[16]; };
s_GAM_mat4 GAM_Identity();                          // 0x101313b0
s_GAM_mat4 GAM_RotZ(float a);                       // 0x100d6f60
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);

static __forceinline s_GAM_mat4 RotZi(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    s_GAM_mat4 m;
    m = GAM_Identity();
    m.m[0] = c;
    m.m[5] = c;
    m.m[1] = -s;
    m.m[4] = s;
    return m;
}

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

extern float g_106adef0[10][10];
extern c_Vector3 g_stanceSize[3];

class c_GAM_player {
public:
    c_Vector3 *GetStanceSize(int stance);           // 0x101876e0
};

static __forceinline c_Vector3 *StanceI(int stance)
{
    switch (stance) {
    case 0:
        g_stanceSize[0].x = 1.62f;
        g_stanceSize[0].z = 1.62f;
        g_stanceSize[0].y = 1.59f;
        break;
    case 1:
        g_stanceSize[1].x = 0.7f;
        g_stanceSize[1].y = 1.15f;
        g_stanceSize[1].z = 1.0f;
        break;
    case 2:
        g_stanceSize[2].x = 0.16f;
        g_stanceSize[2].z = 0.16f;
        g_stanceSize[2].y = 0.36f;
        break;
    }
    return &g_stanceSize[stance];
}

class c_GAM_ply9 {
public:
    void GetHide(float r, c_Vector3 *a, unsigned long *n, c_Vector3 *l); // 0x1018d7d0
    int _00[2];
    int m_8;
    int _0c[0x3e];
    float m_104;                    // +0x104
};
extern c_GAM_ply9 *g_1080d458;

inline void V_Put(c_Vector3 &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

// STUB: GAME 0x1018d7d0 placement of the shared near block and constant folding, logic complete
void c_GAM_ply9::GetHide(float r, c_Vector3 *a, unsigned long *n, c_Vector3 *l)
{
    if (*n < 6) {
        LG(1, "c_GAM_player::GetPhaseVisPnts");
        *n = 0;
        return;
    }
    if (g_1080d458 && !(g_106adef0[g_1080d458->m_8][m_8] < 0.0f)) {
        if (r < 1.0f) {
            l[0].x = 0;
            l[0].y = 0;
            StanceI(0);
            l[0].z = a ? 1.69f : 1.72f;
            StanceI(1);
            V_Put(l[1], 0.35f, 0, 0.7f);
            V_Put(l[2], -0.35f, 0, 0.7f);
            V_Put(l[3], 0, -0.35f, 0.7f);
            V_Put(l[4], 0, 0.35f, 0.7f);
            *n = 5;
            return;
        }
        if (r < 2.0f) {
            l[0].x = 0;
            l[0].y = 0;
            l[0].z = a ? 1.25f : 0.8f;
            StanceI(1);
            V_Put(l[1], 0.35f, 0, 0.5f);
            V_Put(l[2], -0.35f, 0, 0.5f);
            V_Put(l[3], 0, -0.35f, 0.5f);
            V_Put(l[4], 0, 0.35f, 0.5f);
            *n = 5;
            return;
        }
        l[0].x = 0.15f;
        l[0].y = 0.8f;
        StanceI(2);
        l[0].z = 0.16f + 0.1f;
        l[1].x = -0.15f;
        l[1].y = 0.8f;
        l[1].z = 0.16f + 0.1f;
        V_Put(l[2], 0.35f, 0, 0.25f);
        V_Put(l[3], -0.35f, 0, 0.25f);
        V_Put(l[4], 0.35f, -0.7f, 0.2f);
        V_Put(l[5], -0.35f, -0.7f, 0.2f);
        s_GAM_mat4 m = RotZi(m_104);
        for (unsigned int i = 0; i < 6; i++)
            l[i] = TransformI(&l[i], (s_ED_mat *)&m);
        *n = 6;
    } else {
        if (r < 1.0f) {
            l[0].x = 0;
            l[0].y = 0;
            StanceI(0);
            l[0].z = a ? 1.69f : 1.72f;
            StanceI(1);
            V_Put(l[1], 0.35f, 0, 0.7f);
            V_Put(l[2], -0.35f, 0, 0.7f);
            V_Put(l[3], 0, -0.35f, 0.7f);
            V_Put(l[4], 0, 0.35f, 0.7f);
            *n = 5;
            return;
        }
        if (r < 2.0f) {
            l[0].x = 0;
            l[0].y = 0;
            l[0].z = a ? 1.25f : 0.8f;
            StanceI(1);
            V_Put(l[1], 0.35f, 0, 0.7f - 0.1f);
            V_Put(l[2], -0.35f, 0, 0.7f - 0.1f);
            l[3].x = 0;
            l[3].y = -0.35f;
            l[3].z = ((c_GAM_player *)this)->GetStanceSize(1)->x - 0.1f;
            l[4].x = 0;
            l[4].y = 0.35f;
            l[4].z = ((c_GAM_player *)this)->GetStanceSize(1)->x - 0.1f;
            *n = 5;
            return;
        }
        l[0].x = 0.15f;
        l[0].y = 0.8f;
        l[0].z = ((c_GAM_player *)this)->GetStanceSize(2)->x + 0.1f;
        l[1].x = -0.15f;
        l[1].y = 0.8f;
        l[1].z = ((c_GAM_player *)this)->GetStanceSize(2)->x + 0.1f;
        V_Put(l[2], 0.35f, 0, 0.25f);
        V_Put(l[3], -0.35f, 0, 0.25f);
        V_Put(l[4], 0.35f, -0.7f, 0.2f);
        V_Put(l[5], -0.35f, -0.7f, 0.2f);
        s_GAM_mat4 m = GAM_RotZ(m_104);
        for (unsigned int i = 0; i < 6; i++)
            l[i] = ED_TransformPoint(&l[i], (s_ED_mat *)&m);
        *n = 6;
    }
}

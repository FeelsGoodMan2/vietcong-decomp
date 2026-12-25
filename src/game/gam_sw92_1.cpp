// Grenade-like object bursts: simulates the flight path of a fragment chain and creates the chains, plays the sound.
#include <stdlib.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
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

class c_Matrix {
public:
    void Identity();                                // 0x10029b70
    c_Matrix &operator*=(const c_Matrix &b);        // 0x10031e70
    void Ident()
    {
        memset(this, 0, sizeof(*this));
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
    }
    void SetTranslate(float x, float y, float z)
    {
        Identity();
        m[3][0] = x;
        m[3][1] = y;
        m[3][2] = z;
    }
    void SetRotZ(float a)
    {
        float c = (float)cos(a);
        float s = (float)sin(a);
        Identity();
        m[0][0] = c;
        m[0][1] = -s;
        m[1][0] = s;
        m[1][1] = c;
    }
    float m[4][4];
};
inline void MAT_Mul(c_Matrix *out, const c_Matrix &a, const c_Matrix &b)
{
    c_Matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += b.m[k][j] * a.m[i][k];
    *out = r;
}
inline c_Vector3 V_Project(const c_Vector3 &v, const c_Matrix &m)
{
    c_Vector3 r;
    float w = 1.0f / (v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + m.m[3][3]);
    r.x = (v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0]) * w;
    r.y = (v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1]) * w;
    r.z = (v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2]) * w;
    return r;
}
inline float GAM_Rnd(float lo, float hi) { return (hi - lo) * ((rand() % 1001) * 0.001f) + lo; }

struct s_GAM_an;
struct s_GAM_chain { char _00[0x160]; s_GAM_chain *m_next; };
struct s_GAM_noiO {
    c_Vector3 m_pos;
    float m_spread;                 // +0x0c
    float m_hear;
    int _14[3];
    int m_20;
    int m_done;                     // +0x24
    unsigned int m_count;           // +0x28
    int m_flags;                    // +0x2c
    int m_kind;                     // +0x30
    s_GAM_chain *m_chains;          // +0x34
    s_GAM_an *m_anim;               // +0x38
};
int GAM_ChainInit(s_GAM_chain *o, c_Vector3 *p, int kind, s_GAM_an *anim);    // 0x100bc780

extern float g_10203318[];
extern float g_10203320[];
extern float g_10203328[];
extern float g_10203330[];
extern float g_10203338[];
extern unsigned int g_1020334c[];
extern unsigned long g_10203354[];

__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);

// STUB: GAME 0x100bd760 complete (emutest OK), stack slots and copy order differ
int GAM_NoiseHit(s_GAM_noiO *o, c_Vector3 *p)
{
    if (!o->m_done && o->m_count > 0) {
        c_Vector3 path[20];
        path[0] = o->m_pos;
        o->m_done = 1;
        c_Vector3 dir;
        dir.x = o->m_pos.x - p->x;
        dir.y = o->m_pos.y - p->y;
        dir.z = o->m_pos.z - p->z;
        float l = (float)sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        if (l > 0.0f) {
            l = 1.0f / l;
            dir.x *= l;
            dir.y *= l;
            dir.z *= l;
        }
        float l2 = dir.x * dir.x + dir.y * dir.y;
        if (l2 != 0.0f)
            l2 = 1.0f / (float)sqrt(l2);
        c_Vector3 h;
        h.x = dir.x * l2 * g_10203338[o->m_kind] * 3.0f;
        h.y = dir.y * l2 * g_10203338[o->m_kind] * 3.0f;
        h.z = ((g_10203320[o->m_kind] - g_10203318[o->m_kind]) * (1.0f - (float)fabs(dir.z)) + g_10203318[o->m_kind])
              * g_10203338[o->m_kind] * 3.0f;
        path[1].x = GAM_Rnd(-o->m_spread, o->m_spread) + h.x + path[0].x;
        path[1].y = GAM_Rnd(-o->m_spread, o->m_spread) + h.y + path[0].y;
        path[1].z = GAM_Rnd(-o->m_spread, o->m_spread) + h.z + path[0].z;

        int n = 0;
        c_Matrix mat;
        c_Vector3 d;
        for (int i = 0; i < 18; i++) {
            if (n == 0) {
                n = (int)(((float)g_1020334c[o->m_kind] - 1.0f) * ((rand() % 1001) * 0.001f) + 1.0f + 0.5f);
                c_Matrix rot;
                rot.Ident();
                float a = GAM_Rnd(-g_10203328[o->m_kind], g_10203328[o->m_kind]);
                c_Matrix rz;
                rz.Identity();
                rz.SetRotZ(a);
                rot *= rz;
                float dz = path[i + 1].z - path[i].z;
                c_Matrix mv;
                mv.Ident();
                if ((float)fabs(dz) < g_10203338[o->m_kind] * 0.2f) {
                    if (dz > 0.0f) {
                        float f = -(((rand() % 1001) * 0.001f * 0.75f + 0.25f) * g_10203330[o->m_kind]);
                        c_Matrix t;
                        t.Identity();
                        t.SetTranslate(0.0f, 0.0f, f);
                        mv *= t;
                    } else {
                        float f = -(((rand() % 1001) * 0.001f * 0.75f + 0.25f) * g_10203330[o->m_kind]);
                        c_Matrix t;
                        t.Identity();
                        t.SetTranslate(0.0f, 0.0f, f);
                        mv *= t;
                    }
                } else {
                    if (dz > 0.0f) {
                        float f = ((rand() % 1001) * 0.001f + 1.0f) * 0.5f;
                        c_Matrix t;
                        t.Identity();
                        t.SetTranslate(0.0f, 0.0f, -(dz / (float)(unsigned int)n) * f);
                        mv *= t;
                    } else {
                        int r = rand();
                        c_Matrix t;
                        t.Ident();
                        float f = ((r % 1001) * 0.001f + 1.0f) * 0.5f;
                        t.SetTranslate(0.0f, 0.0f, dz / (float)(unsigned int)n * f);
                        mv *= t;
                    }
                }
                MAT_Mul(&mat, rot, mv);
                d = V_Sub(path[i + 1], path[i]);
            }
            d = V_Project(d, mat);
            path[i + 2].x = d.x + path[i + 1].x;
            path[i + 2].y = d.y + path[i + 1].y;
            path[i + 2].z = d.z + path[i + 1].z;
            if (path[i + 2].z < path[1].z) {
                if (d.z < 0.0f)
                    d.z = -d.z;
                path[i + 2].z = d.z + path[i + 1].z;
            }
            n--;
        }

        for (unsigned int k = 0; k < o->m_count; k++) {
            s_GAM_chain *c = (s_GAM_chain *)malloc(0x164);
            if (!c)
                return -1;
            c_Vector3 pts[20];
            pts[0].x = GAM_Rnd(-o->m_spread, o->m_spread) + path[0].x;
            pts[0].y = GAM_Rnd(-o->m_spread, o->m_spread) + path[0].y;
            pts[0].z = GAM_Rnd(-o->m_spread, o->m_spread) + path[0].z;
            for (int j = 1; j < 20; j++)
                pts[j] = path[j];
            if (GAM_ChainInit(c, pts, o->m_kind, o->m_anim)) {
                free(c);
                return -2;
            }
            c->m_next = o->m_chains;
            o->m_chains = c;
        }
        o->m_flags |= 1;
        o->m_20 = 0;
        SNDS_PlaySound(0, g_10203354[o->m_kind], COM_SndCtrl_Create(o, 1, 0), 1, 0, 0x80000000, 0, 0);
    }
    return 0;
}

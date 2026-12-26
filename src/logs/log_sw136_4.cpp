// logs.dll: one tick of the sneaking body: walking, falling, turning and its look direction.
#include <math.h>
#include <string.h>

typedef unsigned long ulong;

class c_COM_ColMat;

class c_Vector3 {
public:
    float x, y, z;
    __forceinline c_Vector3() {}
    __forceinline c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    void Normalize(); // 0x10012990
    float Dot(c_Vector3 b); // 0x10029920
    __forceinline c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    __forceinline c_Vector3 operator+(const c_Vector3 &b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    __forceinline c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
    __forceinline c_Vector3 operator/(float f) const { c_Vector3 r; r.x = x / f; r.y = y / f; r.z = z / f; return r; }
    __forceinline void operator+=(c_Vector3 b) { x += b.x; y += b.y; z += b.z; }
    __forceinline void Neg() { c_Vector3 r; r.x = -x; r.y = -y; r.z = -z; *this = r; }
    __forceinline float Length() const { return (float)sqrt(x * x + y * y + z * z); }
    __forceinline float LengthSq() const { return x * x + y * y + z * z; }
    __forceinline void Scale(float k) { x *= k; y *= k; z *= k; }
    __forceinline void NormalizeI() { float l = Length(); if (l > 0.0f) Scale(1.0f / l); }
    __forceinline void ScaleR(float &k) { x *= k; y *= k; z *= k; }
    __forceinline void NormalizeR() { float l = Length(); if (l > 0.0f) { l = 1.0f / l; ScaleR(l); } }
};

struct c_Matrix {
    float m[16];
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_colFace {              // 0x4c bytes
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    int _30[2];
    c_COM_ColMat *m_mat;        // +0x38
    int _3c[4];
};

struct s_colObj {
    int _00[13];
    int m_nSph;                 // +0x34
    s_sphere *m_sph;            // +0x38
};

static __forceinline float V_Dot(const c_Vector3 &a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static __forceinline float V_DotR(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static __forceinline c_Vector3 V_Mul(float k, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = k * a.x;
    r.y = k * a.y;
    r.z = k * a.z;
    return r;
}

static __forceinline c_Vector3 V_Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

struct c_cface;

class c_PHS_do {
public:
    int _00[4];
    int m_10;                   // +0x10  flags, 0x40 = touched by the sneaking body
};

class c_COM_ColMat {
public:
    int _00[0x84];
    ulong m_flags;              // +0x210
};
struct s_COM_COL_sphdo;

struct s_NOD {
    int _00[35];
    c_PHS_do *m_do;             // +0x8c
};

struct s_COL_past_info {
    ulong m_n;                  // +0x00
    s_colFace *m_face[32];      // +0x04
    c_Vector3 m_pos[32];        // +0x84
    int m_dyn;                  // +0x204
};

class c_COM_sneak {
public:
    char m_0;                   // +0x00  valid
    s_sphere m_sph[3];          // +0x04
    float m_lim[3][2];          // +0x34
    void *m_4c;                 // +0x4c
    int m_50;                   // +0x50
    char m_54;                  // +0x54
    c_Vector3 m_58;             // +0x58
    c_Vector3 m_64;             // +0x64
    c_Vector3 m_70;             // +0x70
    char m_7c;                  // +0x7c
    c_Vector3 m_80;             // +0x80
    c_Vector3 m_8c;             // +0x8c

    void M_1010ca00(c_Vector3 *old); // 0x1010ca00
    void M_1010ec90(float a, float b); // 0x1010ec90
    void M_1010d390(c_Vector3 *speed, float turn, float dt, s_COL_past_info *past);

    __forceinline void TakeNormal();
};

extern int g_10ff7d38;
extern int g_10ff7d3c;
extern c_Vector3 g_10ff7d40;
extern int g_10ff7d4c;
extern int g_10ff7d54;
extern int g_10ff7d58;
extern int g_10ff7d6c;
extern int g_10ff7d70;
extern void *g_10ff7d78;
extern void *g_10ff7d7c;
extern void *g_10ff7d80;
extern void *g_10ff7d84;
extern void *g_10ff7d88;
extern void *g_10ff7d8c;
extern void *g_10ff7d90;
extern s_colFace *g_10ff7d94;
extern float g_10ff7d98;
extern int g_10ff7d9c;

void COL_OCT_GetFaces_Low(c_Vector3 *pos, float r, c_cface **out, ulong *n);            // 0x10032f40
void COM_COL_SphDO_Get(s_sphere *s, s_COM_COL_sphdo *skip, s_COM_COL_sphdo **out, ulong *n); // 0x100351b0
void PHS_GetObjects(s_sphere *s, s_NOD **out, ulong *n, ulong f);                       // 0x100a3770
ulong PHS_GetObjectFacesCollidingSphere(c_PHS_do *p, s_sphere *s, c_cface *f, ulong n); // 0x100a3a50
int PHS_GetObjectColSphere(c_PHS_do *p, s_sphere *s);                                   // 0x100a3be0
ulong PHS_GetObjectFlags(c_PHS_do *p);                                                  // 0x100a40e0
int LOG_1010bdb0(s_sphere *s, c_Vector3 *v, int n);                                     // 0x1010bdb0
int LOG_1010c460(s_sphere *s, c_Vector3 *c, c_Vector3 *axis, float ang, int n);         // 0x1010c460

#define G_DFACE ((s_colFace *)g_10ff7d80)
#define G_DFACENOD ((s_NOD **)g_10ff7d84)
#define G_DSPH ((s_sphere *)g_10ff7d88)
#define G_DSPHNOD ((s_NOD **)g_10ff7d8c)
#define G_NOD ((s_NOD **)g_10ff7d90)

struct s_SNpos {
    c_Vector3 v;
    ~s_SNpos() {}
};

static __forceinline float V_AbsF(float a)
{
    return (float)fabs(a);
}

// marks the physical object that was hit last
static __forceinline void SN_Mark()
{
    if (g_10ff7d38 >= 0)
        G_DFACENOD[g_10ff7d38]->m_do->m_10 |= 0x40;
    if (g_10ff7d6c >= 0)
        G_DSPHNOD[g_10ff7d6c]->m_do->m_10 |= 0x40;
}

static __forceinline void SN_AddPast(s_COL_past_info *past)
{
    if (past->m_n < 32) {
        past->m_face[past->m_n] = g_10ff7d94;
        past->m_pos[past->m_n] = g_10ff7d40;
        past->m_n++;
    }
}

// the flattest normal counts as the ground under the body
__forceinline void c_COM_sneak::TakeNormal()
{
    if (g_10ff7d94) {
        SN_Mark();
        if (V_AbsF(m_64.z) < V_AbsF(g_10ff7d94->m_n.z))
            m_64 = g_10ff7d94->m_n;
    }
}

static __forceinline float SN_Acos(float c)
{
    if (c <= -1.0f)
        return 3.14159274f;
    if (c >= 1.0f)
        return 0.0f;
    return (float)acos(c);
}

// STUB: LOGS 0x1010d390 stack slots, frame 12 bytes smaller
void c_COM_sneak::M_1010d390(c_Vector3 *speed, float ang, float dt, s_COL_past_info *past)
{
    past->m_n = 0;
    if (!m_0)
        return;
    c_Vector3 move = V_Mul(dt, *speed);
    int moves = 1;
    if (move.x * move.x + move.y * move.y <= 0.0f)
        moves = 0;
    int turns = 1;
    if ((float)fabs(ang) <= 0.01f)
        turns = 0;

    s_sphere area;
    area.m_pos = m_sph[0].m_pos;
    area.m_r = m_58.Length() * dt + move.Length() + m_sph[0].m_r * 3.0f;
    g_10ff7d58 = 3000;
    COL_OCT_GetFaces_Low(&area.m_pos, area.m_r, (c_cface **)g_10ff7d78, (ulong *)&g_10ff7d58);
    g_10ff7d70 = 100;
    COM_COL_SphDO_Get(&area, (s_COM_COL_sphdo *)m_4c, (s_COM_COL_sphdo **)g_10ff7d7c, (ulong *)&g_10ff7d70);
    g_10ff7d54 = 1000;
    PHS_GetObjects(&area, G_NOD, (ulong *)&g_10ff7d54, 0);
    int i, k;
    k = 0;
    for (i = 0; i < g_10ff7d54; i++) {
        if (!(PHS_GetObjectFlags(G_NOD[i]->m_do) & 1))
            G_NOD[k++] = G_NOD[i];
    }
    g_10ff7d54 = k;
    g_10ff7d3c = 0;
    g_10ff7d4c = 0;
    for (i = 0; i < g_10ff7d54; i++) {
        k = g_10ff7d3c;
        g_10ff7d3c += PHS_GetObjectFacesCollidingSphere(G_NOD[i]->m_do, &area, (c_cface *)&G_DFACE[g_10ff7d3c], 3000 - g_10ff7d3c);
        for (; k < g_10ff7d3c; k++)
            G_DFACENOD[k] = G_NOD[i];
        k = g_10ff7d4c;
        if (PHS_GetObjectColSphere(G_NOD[i]->m_do, &G_DSPH[g_10ff7d4c]))
            g_10ff7d4c++;
        for (; k < g_10ff7d4c; k++)
            G_DSPHNOD[k] = G_NOD[i];
    }
    for (i = 0; i < g_10ff7d3c; i++)
        G_DFACE[i].m_n.NormalizeI();

    c_Vector3 old[3];
    if (!moves && !turns && !m_54) {
        M_1010ec90(0.628318548f, dt);
        old[0] = m_sph[0].m_pos;
        old[1] = m_sph[1].m_pos;
        old[2] = m_sph[2].m_pos;
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = dt * -10.0f;
        LOG_1010bdb0(&m_sph[2], &move, 1);
        M_1010ca00(old);
        return;
    }

    {
        c_Vector3 d = m_sph[1].m_pos - m_sph[0].m_pos;
        c_Vector3 side;
        side.x = -d.y;
        side.y = d.x;
        side.z = 0.0f;
        m_64 = V_Cross(d, side);
        m_64.NormalizeI();
    }
    old[0] = m_sph[0].m_pos;
    old[1] = m_sph[1].m_pos;
    old[2] = m_sph[2].m_pos;
    if (moves) {
        move.z = 0.0f;
        g_10ff7d94 = 0;
        LOG_1010bdb0(&m_sph[0], &move, 5);
        if (g_10ff7d94) {
            SN_Mark();
            SN_AddPast(past);
            c_Vector3 n = g_10ff7d94->m_n;
            n.NormalizeI();
            if (n.z >= 0.64f && !(g_10ff7d94->m_mat->m_flags & 2)) {
                m_54 = 0;
                m_58.x = 0.0f;
                m_58.y = 0.0f;
                m_58.z = 0.0f;
            } else {
                m_54 = 1;
            }
        } else {
            m_54 = 1;
        }
        LOG_1010bdb0(&m_sph[1], &move, 5);
        TakeNormal();
        LOG_1010bdb0(&m_sph[2], &move, 5);
        M_1010ca00(old);
    }

    if (m_54 == 1) {
        c_Vector3 g(0.0f, 0.0f, -5.0f);
        move = V_Mul(dt, m_58) + g * dt * dt;
        old[0] = m_sph[0].m_pos;
        old[1] = m_sph[1].m_pos;
        old[2] = m_sph[2].m_pos;
        m_58.z = m_58.z - dt * 10.0f;
        g_10ff7d94 = 0;
        LOG_1010bdb0(&m_sph[0], &move, 1);

        // stuck for a tenth of a second: start falling anew
        static s_SNpos last; // 0x10ff7d60
        g_10ff7d98 += dt;
        if (g_10ff7d98 >= 0.1f) {
            if (g_10ff7d9c == 1) {
                if ((m_sph[0].m_pos - last.v).LengthSq() <= 9.99999975e-05f) {
                    m_58.x = 0.0f;
                    m_58.y = 0.0f;
                    m_58.z = dt * -10.0f;
                }
            }
            g_10ff7d9c = 1;
            last.v = old[0];
            g_10ff7d98 = 0.0f;
        }
        if (g_10ff7d94) {
            SN_Mark();
            SN_AddPast(past);
            c_Vector3 n = g_10ff7d94->m_n;
            n.NormalizeI();
            if (n.z >= 0.64f && !(g_10ff7d94->m_mat->m_flags & 2)) {
                m_54 = 0;
                m_58.x = 0.0f;
                m_58.y = 0.0f;
                m_58.z = 0.0f;
            } else {
                LOG_1010bdb0(&m_sph[1], &move, 1);
                TakeNormal();
                LOG_1010bdb0(&m_sph[2], &move, 1);
                m_54 = 1;
                c_Vector3 off = n * 0.001f;
                c_Vector3 slide = move - V_Mul(V_DotR(move, n), n);
                move = slide + off;
                LOG_1010bdb0(&m_sph[0], &move, 2);
                LOG_1010bdb0(&m_sph[1], &move, 2);
                LOG_1010bdb0(&m_sph[2], &move, 2);
            }
        } else {
            m_54 = 1;
        }
    }
    if (m_54 == 1) {
        c_Vector3 g(0.0f, 0.0f, -5.0f);
        move = V_Mul(dt, m_58) + g * dt * dt;
    } else {
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = dt * -10.0f;
    }
    LOG_1010bdb0(&m_sph[1], &move, 1);
    TakeNormal();
    LOG_1010bdb0(&m_sph[2], &move, 1);
    M_1010ca00(old);

    if (turns) {
        c_Vector3 axis, c;
        old[0] = m_sph[0].m_pos;
        old[1] = m_sph[1].m_pos;
        old[2] = m_sph[2].m_pos;
        c = m_sph[0].m_pos;
        axis.x = axis.y = 0.0f;
        float f;
        if (ang < 0.0f) {
            axis.z = -1.0f;
            f = -(ang * dt);
        } else {
            axis.z = 1.0f;
            f = ang * dt;
        }
        LOG_1010c460(&m_sph[1], &c, &axis, f, 5);
        TakeNormal();

        // the third sphere follows until it lies opposite to the second
        c_Vector3 a0 = m_sph[2].m_pos - m_sph[0].m_pos;
        c_Vector3 a = a0 - V_Mul(V_DotR(a0, axis), axis);
        f = a.Length();
        if (f > 0.001f) {
            a = a / f;
            c_Vector3 b = m_sph[0].m_pos - m_sph[1].m_pos;
            b = b - V_Mul(V_DotR(b, axis), axis);
            f = b.Length();
            if (f > 0.001f) {
                b = b / f;
                f = (float)fabs(V_DotR(b, a));
                if (f < 0.999000013f) {
                    axis = V_Cross(a, b);
                    axis.Neg();
                    float l = axis.Length();
                    if (l > 0.001f) {
                        axis = axis / l;
                        f = SN_Acos(f);
                        float lim = dt * 2.3561945f;
                        if (f > lim)
                            f = lim;
                        LOG_1010c460(&m_sph[2], &c, &axis, f, 5);
                    }
                }
            }
        }
        M_1010ca00(old);
    }

    c_Vector3 d = m_sph[1].m_pos - m_sph[0].m_pos;
    m_70 = V_Cross(V_Cross(m_64, d), m_64);
    if (V_DotR(d, m_70) < 0.0f) {
        m_70.x = -m_70.x;
        m_70.y = -m_70.y;
        m_70.z = -m_70.z;
    }
    M_1010ec90(0.314159274f, dt);
}

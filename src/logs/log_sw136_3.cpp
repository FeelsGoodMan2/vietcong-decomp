// logs.dll: sneak body: placing it in the world and keeping its joints inside their limits.
#include <math.h>
#include <string.h>

typedef unsigned long ulong;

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
    int _30[7];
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
class c_PHS_do;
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

static __forceinline void M_AxisRot(c_Matrix *out, const c_Vector3 *axis, float angle)
{
    float co = (float)cos(angle);
    memset(out, 0, sizeof(c_Matrix));
    float si = (float)sin(angle);
    float t = 1.0f - co;
    float x = axis->x;
    float y = axis->y;
    float z = axis->z;
    out->m[0] = x * x * t + co;
    out->m[1] = y * x * t + z * si;
    out->m[2] = z * x * t - y * si;
    out->m[4] = y * x * t - z * si;
    out->m[5] = y * y * t + co;
    out->m[6] = z * y * t + x * si;
    out->m[8] = z * x * t + y * si;
    out->m[9] = z * y * t - x * si;
    out->m[10] = z * z * t + co;
    out->m[15] = 1.0f;
}

struct c_Matrix4 {
    float m[4][4];
};

static __forceinline c_Matrix4 M_Mul(const c_Matrix4 &a, const c_Matrix4 &b)
{
    c_Matrix4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
            {
                float t = b.m[k][j];
                r.m[i][j] += t * a.m[i][k];
            }
    return r;
}

static __forceinline c_Vector3 V_Neg(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}

static __forceinline c_Vector3 XFormP(const c_Vector3 &v, const c_Matrix &mt)
{
    const float *m = mt.m;
    float w = 1.0f / (m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12]) * w;
    r.y = (m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13]) * w;
    r.z = (m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]) * w;
    return r;
}
static __forceinline c_Vector3 XForm(const c_Vector3 &v, const c_Matrix &mt)
{
    const float *m = mt.m;
    float w = 1.0f / (m[11] * v.z + m[7] * v.y + m[3] * v.x + m[15]);
    c_Vector3 r;
    r.x = (m[8] * v.z + m[4] * v.y + m[0] * v.x + m[12]) * w;
    r.y = (m[9] * v.z + m[5] * v.y + m[1] * v.x + m[13]) * w;
    r.z = (m[10] * v.z + m[6] * v.y + m[2] * v.x + m[14]) * w;
    return r;
}

// inline copy of 0x1010a600
static __forceinline void M_RotAround(c_Matrix *out, const c_Vector3 *c, const c_Vector3 *axis, float angle)
{
    c_Matrix4 t1, rot, t2, m;
    memset(&t1, 0, sizeof(t1));
    t1.m[0][0] = t1.m[1][1] = t1.m[2][2] = t1.m[3][3] = 1.0f;
    float x = -c->x, y = -c->y, z = -c->z;
    t1.m[3][0] = x;
    t1.m[3][1] = y;
    t1.m[3][2] = z;
    M_AxisRot((c_Matrix *)&rot, axis, -angle);
    memset(&t2, 0, sizeof(t2));
    t2.m[0][0] = t2.m[1][1] = t2.m[2][2] = t2.m[3][3] = 1.0f;
    x = c->x;
    y = c->y;
    z = c->z;
    t2.m[3][0] = x;
    t2.m[3][1] = y;
    t2.m[3][2] = z;
    m = M_Mul(t1, rot);
    *(c_Matrix4 *)out = M_Mul(m, t2);
}

extern void *g_10ff7d78;
extern void *g_10ff7d7c;
extern void *g_10ff7d80;
extern void *g_10ff7d88;
extern void *g_10ff7d90;
extern s_colFace *g_10ff7d94;

void COL_OCT_GetFaces_Low(c_Vector3 *pos, float r, c_cface **out, ulong *n);            // 0x10032f40
void COM_COL_SphDO_Get(s_sphere *s, s_COM_COL_sphdo *skip, s_COM_COL_sphdo **out, ulong *n); // 0x100351b0
void PHS_GetObjects(s_sphere *s, s_NOD **out, ulong *n, ulong f);                       // 0x100a3770
ulong PHS_GetObjectFacesCollidingSphere(c_PHS_do *p, s_sphere *s, c_cface *f, ulong n); // 0x100a3a50
int PHS_GetObjectColSphere(c_PHS_do *p, s_sphere *s);                                   // 0x100a3be0
ulong PHS_GetObjectFlags(c_PHS_do *p);                                                  // 0x100a40e0
void COM_EXCP_SetProc(ulong i, ulong v);                                                // 0x1013c280
float LOG_100db2f0(c_Vector3 *pos, float r, c_Vector3 *c, c_Vector3 *axis, float len, s_colFace *f, c_Vector3 *n, c_Vector3 *hit, c_Vector3 *hitN); // 0x100db2f0
float LOG_100dbe40(c_Vector3 *pos, float r, c_Vector3 *c, c_Vector3 *axis, float len, s_sphere *s, float r2, c_Vector3 *hit, c_Vector3 *hitN); // 0x100dbe40
void LOG_1010a500(c_Matrix *out, const c_Vector3 *axis, float angle);                   // 0x1010a500
c_Vector3 LOG_10012a70(const c_Vector3 &v, const c_Matrix &m);                          // 0x10012a70
float LOG_1010aa30(s_sphere *s, c_Vector3 *c, c_Vector3 *axis, float len, int steps, int n1, void *l1, int n3, void *l3, int n2, void *a2,
                   int n4, void *a4); // 0x1010aa30
int LOG_1010bdb0(s_sphere *s, c_Vector3 *v, int n);                                     // 0x1010bdb0
int LOG_1010c6f0(s_sphere *s, s_sphere *o, c_Vector3 *n, int cnt, c_Vector3 *out, int steps); // 0x1010c6f0
int LOG_1010c940(s_sphere *s, s_sphere *o, c_Vector3 *n, int cnt);                      // 0x1010c940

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

    void M_1010ae10(s_sphere *sph, float *a, c_Vector3 *pos, float ang, s_COL_past_info *past);
    void M_1010ca00(c_Vector3 *old);
    float M_1010e740(int i); // 0x1010e740
    float M_1010e9f0(int i); // 0x1010e9f0
};

#define G_FACE ((s_colFace **)g_10ff7d78)
#define G_SPHDO ((s_colObj **)g_10ff7d7c)
#define G_DFACE ((s_colFace *)g_10ff7d80)
#define G_DSPH ((s_sphere *)g_10ff7d88)
#define G_NOD ((s_NOD **)g_10ff7d90)

// body of three spheres at pos, turned towards ang and lifted off everything it touches; m_0 = there is room for it
// STUB: LOGS 0x1010ae10 stack slot order, x87 order of the inlined rotation
void c_COM_sneak::M_1010ae10(s_sphere *sph, float *a, c_Vector3 *pos, float ang, s_COL_past_info *past)
{
    if (past)
        past->m_n = 0;
    m_0 = 0;
    m_sph[0] = sph[0];
    m_sph[0].m_pos += *pos;
    m_sph[1] = sph[1];
    m_sph[1].m_pos += *pos;
    m_sph[2] = sph[2];
    m_sph[2].m_pos += *pos;
    m_lim[0][0] = 1.41371679f;
    m_lim[0][1] = 1.41371679f;
    m_lim[1][0] = 1.41371679f;
    m_lim[1][1] = 1.41371679f;
    m_lim[2][0] = 1.41371679f;
    m_lim[2][1] = 1.41371679f;
    int nFace = 3000;
    COL_OCT_GetFaces_Low(&m_sph[0].m_pos, m_sph[0].m_r * 3.0f, (c_cface **)g_10ff7d78, (ulong *)&nFace);
    s_sphere area;
    area.m_pos = m_sph[0].m_pos;
    area.m_r = m_sph[0].m_r * 3.0f;
    int nSphDO = 100;
    COM_COL_SphDO_Get(&area, (s_COM_COL_sphdo *)m_4c, (s_COM_COL_sphdo **)g_10ff7d7c, (ulong *)&nSphDO);
    int nObj = 1000;
    PHS_GetObjects(&area, G_NOD, (ulong *)&nObj, 0);
    int i, j, k;
    k = 0;
    for (i = 0; i < nObj; i++) {
        if (!(PHS_GetObjectFlags(G_NOD[i]->m_do) & 1))
            G_NOD[k++] = G_NOD[i];
    }
    nObj = k;
    int nDFace = 0;
    int nDSph = 0;
    for (i = 0; i < nObj; i++) {
        nDFace += PHS_GetObjectFacesCollidingSphere(G_NOD[i]->m_do, &area, (c_cface *)&G_DFACE[nDFace], 3000 - nDFace);
        if (PHS_GetObjectColSphere(G_NOD[i]->m_do, &G_DSPH[nDSph]))
            nDSph++;
    }
    for (i = 0; i < nDFace; i++)
        G_DFACE[i].m_n.NormalizeI();

    c_Vector3 v;
    v.z = 0.0f;
    v.x = (float)cos(ang);
    v.y = (float)sin(ang);
    m_80 = v;
    float best = M_1010e740(1);
    {
        c_Vector3 ax = v;
    COM_EXCP_SetProc(0, 0x1d984);
    if (LOG_1010aa30(&m_sph[1], &m_sph[0].m_pos, &ax, best, 20, nFace, g_10ff7d78, nSphDO, g_10ff7d7c, nDFace, g_10ff7d80, nDSph, g_10ff7d88) > best)
        return;
    }
    best = M_1010e740(2);
    {
    c_Vector3 ax = V_Neg(v);
    COM_EXCP_SetProc(0, 0x1d985);
    if (LOG_1010aa30(&m_sph[2], &m_sph[0].m_pos, &ax, best, 20, nFace, g_10ff7d78, nSphDO, g_10ff7d7c, nDFace, g_10ff7d80, nDSph, g_10ff7d88) > best)
        return;
    }
    for (i = 1; i < 3; i++) {
        if (i == 2)
            v.Neg();
        float len = M_1010e740(i);
        best = len;
        for (j = 0; j < nFace; j++) {
            c_Vector3 hit;
            COM_EXCP_SetProc(0, 0x1d986);
            float t = LOG_100db2f0(&m_sph[i].m_pos, m_sph[i].m_r, &m_sph[0].m_pos, &v, len, G_FACE[j], &G_FACE[j]->m_n, &hit, 0);
            if (t < best) {
                best = t;
                if (past && past->m_n < 32) {
                    past->m_face[past->m_n] = G_FACE[j];
                    past->m_pos[past->m_n] = hit;
                    past->m_n++;
                }
            }
        }
        for (j = 0; j < nSphDO; j++) {
            for (k = 0; k < G_SPHDO[j]->m_nSph; k++) {
                COM_EXCP_SetProc(0, 0x1d987);
                float t = LOG_100dbe40(&m_sph[i].m_pos, m_sph[i].m_r, &m_sph[0].m_pos, &v, len, &G_SPHDO[j]->m_sph[k], G_SPHDO[j]->m_sph[k].m_r, 0, 0);
                if (t < best)
                    best = t;
            }
        }
        for (j = 0; j < nDFace; j++) {
            COM_EXCP_SetProc(0, 0x1d988);
            float t = LOG_100db2f0(&m_sph[i].m_pos, m_sph[i].m_r, &m_sph[0].m_pos, &v, len, &G_DFACE[j], &G_DFACE[j].m_n, 0, 0);
            if (t < best)
                best = t;
        }
        for (j = 0; j < nDSph; j++) {
            COM_EXCP_SetProc(0, 0x1d989);
            float t = LOG_100dbe40(&m_sph[i].m_pos, m_sph[i].m_r, &m_sph[0].m_pos, &v, len, &G_DSPH[j], G_DSPH[j].m_r, 0, 0);
            if (t < best)
                best = t;
        }
        if (best > 0.0f) {
            c_Matrix m;
            M_RotAround(&m, &m_sph[0].m_pos, &v, best);
            m_sph[i].m_pos = XFormP(m_sph[i].m_pos, m);
        }
    }
    if (M_1010e9f0(0) > 0.0f)
        m_0 = 1;
    m_54 = m_0;
    m_58.x = 0.0f;
    m_58.y = 0.0f;
    m_58.z = 0.0f;
    m_7c = 0;
}

static __forceinline float V_AbsF(float a)
{
    return (float)fabs(a);
}

// normal of a joint limit: v turned about axis, made a unit vector
static __forceinline c_Vector3 SN_Plane(const c_Vector3 &v, const c_Vector3 *axis, float ang)
{
    c_Matrix m;
    LOG_1010a500(&m, axis, ang);
    return XForm(v, m);
}

// inline copy of 0x1010c940
static __forceinline int SN_Free(s_sphere *s, s_sphere *o, c_Vector3 *n, int cnt)
{
    int i = 0;
    c_Vector3 v;
    if (LOG_1010c6f0(s, o, n, cnt, &v, 5))
        return 1;
    while (1) {
        LOG_1010bdb0(s, &v, 5);
        if (LOG_1010c6f0(s, o, n, cnt, &v, 5))
            return 1;
        if (i > 4)
            break;
        i++;
    }
    if (v.LengthSq() > 0.0004f)
        return 1;
    return 0;
}

// moves the outer spheres back inside the limits of the joints; old = positions to return to when it fails
// FUNCTION: LOGS 0x1010ca00
void c_COM_sneak::M_1010ca00(c_Vector3 *old)
{
    int step = 0;
    do {
        c_Matrix m;
        c_Vector3 n[4];
        c_Vector3 ax;
        int ok = 1;
        ax.x = m_sph[1].m_pos.y - m_sph[0].m_pos.y;
        ax.y = -(m_sph[1].m_pos.x - m_sph[0].m_pos.x);
        ax.z = 0.0f;
        ax.NormalizeI();

        LOG_1010a500(&m, &ax, 1.57079637f - m_lim[1][0]);
        n[0].x = -(m_sph[1].m_pos.x - m_sph[0].m_pos.x);
        n[0].y = -(m_sph[1].m_pos.y - m_sph[0].m_pos.y);
        n[0].z = 0.0f;
        n[0] = XForm(n[0], m);
        n[0].NormalizeR();

        ax.Neg();
        LOG_1010a500(&m, &ax, 1.57079637f - m_lim[1][1]);
        n[1].x = -(m_sph[1].m_pos.x - m_sph[0].m_pos.x);
        n[1].y = -(m_sph[1].m_pos.y - m_sph[0].m_pos.y);
        n[1].z = 0.0f;
        n[1] = XForm(n[1], m);
        n[1].NormalizeR();

        ax.x = 0.0f;
        ax.y = 0.0f;
        ax.z = 1.0f;
        LOG_1010a500(&m, &ax, 1.57079637f - m_lim[2][0]);
        n[2].x = -(m_sph[1].m_pos.x - m_sph[0].m_pos.x);
        n[2].y = -(m_sph[1].m_pos.y - m_sph[0].m_pos.y);
        n[2].z = 0.0f;
        n[2] = XForm(n[2], m);
        n[2].NormalizeR();

        ax.Neg();
        LOG_1010a500(&m, &ax, 1.57079637f - m_lim[2][1]);
        n[3].x = -(m_sph[1].m_pos.x - m_sph[0].m_pos.x);
        n[3].y = -(m_sph[1].m_pos.y - m_sph[0].m_pos.y);
        n[3].z = 0.0f;
        n[3] = XForm(n[3], m);
        n[3].NormalizeR();

        if (SN_Free(&m_sph[2], &m_sph[0], n, 4))
            ok = 0;

        ax.x = -(m_sph[1].m_pos.y - m_sph[0].m_pos.y);
        ax.y = m_sph[1].m_pos.x - m_sph[0].m_pos.x;
        ax.z = 0.0f;
        ax.NormalizeI();

        LOG_1010a500(&m, &ax, 1.57079637f - m_lim[0][0]);
        n[0].x = m_sph[1].m_pos.x - m_sph[0].m_pos.x;
        n[0].y = m_sph[1].m_pos.y - m_sph[0].m_pos.y;
        n[0].z = 0.0f;
        n[0] = XForm(n[0], m);
        n[0].NormalizeR();

        ax.Neg();
        LOG_1010a500(&m, &ax, 1.57079637f - m_lim[0][1]);
        n[1].x = m_sph[1].m_pos.x - m_sph[0].m_pos.x;
        n[1].y = m_sph[1].m_pos.y - m_sph[0].m_pos.y;
        n[1].z = 0.0f;
        n[1] = LOG_10012a70(n[1], m);
        n[1].Normalize();

        if (LOG_1010c940(&m_sph[1], &m_sph[0], n, 2) == 1) {
            if (g_10ff7d94 && fabs(m_64.z) < fabs(g_10ff7d94->m_n.z))
                m_64 = g_10ff7d94->m_n;
        } else if (ok) {
            return;
        }
        step++;
    } while (step < 3);
    m_sph[0].m_pos = old[0];
    m_sph[1].m_pos = old[1];
    m_sph[2].m_pos = old[2];
}

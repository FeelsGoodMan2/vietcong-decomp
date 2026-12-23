// logs.dll: physics engine, turning by the force points, moving sphere against an object, grid query.
#include <math.h>
#include "log_phs.h"

struct s_PHS_cface {
    c_Vector3 m_v[3];
    c_Vector3 m_n;
    float m_d;
    void CalcPlane(); // 0x1000c550
};

class c_LogMat4 : public c_Matrix {
public:
    c_LogMat4() {}
    c_LogMat4(const c_Matrix &a) { memcpy(this, &a, sizeof(*this)); }
    c_LogMat4 Mult(const c_Matrix &b); // 0x100129e0
    void Translate(float x, float y, float z); // 0x1004da30
};


float LOG_100d8260(c_Vector3 *pos, float r, c_Vector3 *dir, s_PHS_tri3 *f, c_Vector3 *n, c_Vector3 *hit, c_Vector3 *hitN); // 0x100d8260
int LOG_1013e170(s_Grid *g, s_LogBox *b, void *cb); // 0x1013e170
int LOG_10028710(s_PHS_face *f, s_sphere *s); // 0x10028710
void LOG_100a33f0(c_PHS_do *d, c_Matrix *m); // 0x100a33f0

extern int g_10f239d8;
extern int g_10f30e30[];

inline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline float F(float a) { return a; }
inline float Sqr(float a) { return a * a; }
inline float Dot(c_Vector3 a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// rotation around a unit axis
inline void MatRotAxis(c_Matrix *m, const c_Vector3 &a, float ang)
{
    float c = (float)cos(ang);
    float s = (float)sin(ang);
    float t = 1.0f - c;
    memset(m, 0, sizeof(*m));
    m->m[15] = 1.0f;
    m->m[0] = a.x * a.x * t + c;
    m->m[1] = a.y * a.x * t + a.z * s;
    m->m[2] = a.z * a.x * t - a.y * s;
    m->m[4] = a.y * a.x * t - a.z * s;
    m->m[5] = a.y * a.y * t + c;
    m->m[6] = a.x * s + a.z * a.y * t;
    m->m[8] = a.y * s + a.z * a.x * t;
    m->m[9] = a.z * a.y * t - a.x * s;
    m->m[10] = a.z * a.z * t + c;
}

// Turns the object around its centre by all force points; always returns 1.
// The unused locals a*, b* generate no code; they only fix the order of the fld in the point * matrix sums.
// FUNCTION: LOGS 0x100b9500
float fs_world::ApplyForces(c_PHS_obj *o, float dt)
{
    c_Matrix m = o->m_do->m_nod->GetMatC();
    c_Vector3 c = PHS_MulCoord(o->m_centerAll, m);
    c_LogMat4 rot;
    memset(&rot, 0, sizeof(rot));
    rot.m[0] = rot.m[5] = rot.m[10] = rot.m[15] = 1.0f;
    bool turned = false;
    for (int i = 0; i < o->m_nForce; i++) {
        int a0 = o->m_nVert;
        int a0b = a0;
        int a1 = o->m_nVert;
        int a1b = a1;
        c_Vector3 d = Sub(PHS_MulCoord(o->m_force[i], m), c);
        d = LOG_10012a70(d, rot);
        d.Normalize();
        float a = o->m_forceVal[i] * dt;
        if (a > 0.0f) {
            c_LogMat4 r;
            MatRotAxis(&r, d, -a);
            rot = rot.Mult(r);
            turned = true;
        }
    }
    if (turned) {
        int b0 = o->m_nVert;
        int b0b = b0;
        int b1 = o->m_nVert;
        int b1b = b1;
        int b2 = o->m_nVert;
        int b2b = b2;
        c_LogMat4 t0, t1;
        t0.Translate(-c.x, -c.y, -c.z);
        t1.Translate(c.x, c.y, c.z);
        c_LogMat4 r;
        r = t0.Mult(rot).Mult(t1);
        LOG_100a33f0(o->m_do, &r);
    }
    return 1.0f;
}

// Sphere moved by v against all faces of o; returns the free part of the way, 1 = no hit.
// STUB: LOGS 0x100bc0e0 fld order in the point * matrix sum
float fs_world::MoveSphere(s_sphere *s, c_Vector3 *v, c_PHS_obj *o, c_Vector3 *hit, c_Vector3 *n)
{
    int i;
    {
        const c_Matrix &m = o->m_do->m_nod->GetMatC();
        for (i = 0; i < o->m_nVert; i++)
            o->m_vertW[i] = PHS_MulCoord(o->m_vert[i], m);
    }
    float best = 1.0f;
    c_Vector3 bp, bn;
    for (i = 0; i < o->m_nFace; i++) {
        s_PHS_tri3 f[1];           // an array: its corners are constructed by a loop
        (c_Vector3 &)f[0].m_v[0] = o->m_vertW[o->m_tri[i].m_v[0]];
        (c_Vector3 &)f[0].m_v[1] = o->m_vertW[o->m_tri[i].m_v[1]];
        (c_Vector3 &)f[0].m_v[2] = o->m_vertW[o->m_tri[i].m_v[2]];
        c_Vector3 fn, p, pn;
        fn = f[0].m_v[2].Sub(f[0].m_v[0]).Cross(f[0].m_v[1].Sub(f[0].m_v[0]));
        fn.Normalize();
        float t = LOG_100d8260(&s->m_pos, s->m_r, v, f, &fn, &p, &pn);
        if (t < best) {
            best = t;
            bp = p;
            bn = pn;
            if (t == 0.0f)
                break;
        }
    }
    if (best < 1.0f) {
        if (hit)
            *hit = bp;
        if (n)
            *n = bn;
    }
    return best;
}

// grid callback: collects every face number once
// FUNCTION: LOGS 0x100bcb00
int LOG_100bcb00(int n)
{
    for (int i = 0; i < g_10f239d8; i++)
        if (g_10f30e30[i] == n)
            return 0;
    g_10f30e30[g_10f239d8++] = n;
    return 0;
}

// Faces of o (from its grid) that touch the sphere s->m_pos, r.
// FUNCTION: LOGS 0x100bc520
int fs_world::GridFaces(c_PHS_obj *o, s_sphere *s, float r, s_PHS_face *out, int max)
{
    if (max <= 0 || o->m_nFace <= 0)
        return 0;
    c_LogNode *nod = o->m_do->m_nod;
    c_Matrix m = nod->GetMatC();
    c_Vector3 c = PHS_MulCoordP(o->m_centerAll, m);
    if (!(Dot(Sub(c, s->m_pos), Sub(c, s->m_pos)) <= Sqr(r + o->m_radiusAll)))
        return 0;
    const c_Matrix &inv = PHS_Inverse(nod->m_mat);
    c_Vector3 p = PHS_MulCoordP(s->m_pos, inv);
    s_LogBox b;
    b.x0 = p.x - F(o->m_do->m_nod->m_trs->m_scale.x) * r;
    b.y0 = p.y - F(o->m_do->m_nod->m_trs->m_scale.y) * r;
    b.z0 = p.z - F(o->m_do->m_nod->m_trs->m_scale.z) * r;
    b.x1 = p.x + F(o->m_do->m_nod->m_trs->m_scale.x) * r;
    b.y1 = p.y + F(o->m_do->m_nod->m_trs->m_scale.y) * r;
    b.z1 = p.z + F(o->m_do->m_nod->m_trs->m_scale.z) * r;
    g_10f239d8 = 0;
    LOG_1013e170(o->m_grid, &b, LOG_100bcb00);
    s_sphere sp;
    sp.m_pos = s->m_pos;
    sp.m_r = r;
    int i, n;
    for (i = 0, n = 0; i < g_10f239d8; i++) {
        out[n].m_v[0] = o->m_vertW[o->m_tri[g_10f30e30[i]].m_v[0]];
        out[n].m_v[1] = o->m_vertW[o->m_tri[g_10f30e30[i]].m_v[1]];
        out[n].m_v[2] = o->m_vertW[o->m_tri[g_10f30e30[i]].m_v[2]];
        ((s_PHS_cface *)&out[n])->CalcPlane();
        if (LOG_10028710(&out[n], &sp) == 1) {
            if (o->m_faceMat)
                out[n].m_mat = o->m_faceMat[g_10f30e30[i]];
            else
                out[n].m_mat = o->m_mat;
            out[n].m_34 = 1;
            out[n].m_obj = (c_PHS_obj *)o->m_do;
            n++;
            if (n == max)
                break;
        }
    }
    return n;
}

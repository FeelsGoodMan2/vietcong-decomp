// logs.dll: physics engine, helpers of the object movement: box of the way, faces in that box, water surface.
#include <math.h>
#include "log_phs.h"

class c_COM_ColMat {
public:
    int _000[0x394];
    unsigned long m_num;        // +0xe50  number of the material
};

// water triangle near an object with the liquids on both sides ([0] in front of it, [1] behind it)
struct s_PHS_water {
    s_PHS_face *m_face;         // +0x00  really a c_cface
    c_Vector3 m_flow[2];        // +0x04
    float m_dens[2];            // +0x1c  0 and 1000
};

void LOG_100a7210(float *a, float *b, float *c, s_LogBox *r); // 0x100a7210
c_Vector3 LOG_1002e470(float k, const c_Vector3 &a); // 0x1002e470
void LOG_100d1cf0(c_Vector3 *pos, float r, s_PHS_water **out, unsigned long *n); // 0x100d1cf0
int LOG_100d74a0(c_Vector3 *a, c_Vector3 *b, c_Vector3 *v, c_Vector3 *n, c_Vector3 *hit, float *t); // 0x100d74a0

extern s_PHS_water *g_10f24a70[100];

// Box of o in its object space, stretched by the way d (world space). inv: world to object space.
static __forceinline void V_Put(c_Vector3 *a, const c_Vector3 &b)
{
    c_Vector3 t;
    t.x = b.x;
    t.y = b.y;
    t.z = b.z;
    *a = t;
}

// FUNCTION: LOGS 0x100d14d0
void fs_world::M_100d14d0(c_PHS_obj *o, c_Vector3 *d, c_Matrix *inv, c_Vector3 *hi, c_Vector3 *lo)
{
    c_LogNode *n = o->m_do->m_nod;
    n->M_100087b0();
    c_Vector3 v = V_Point(V_Add(V_MatPos(&n->m_mat), *d), *inv);
    V_Put(hi, o->m_max);
    V_Put(lo, o->m_min);
    if (v.x < 0.0f)
        lo->x += v.x;
    else
        hi->x += v.x;
    if (v.y < 0.0f)
        lo->y += v.y;
    else
        hi->y += v.y;
    if (v.z < 0.0f)
        lo->z += v.z;
    else
        hi->z += v.z;
}

// STUB: LOGS 0x100d1220 complete; registers, stack layout and scheduling
int fs_world::M_100d1220(s_PHS_face **f, int n, c_Matrix *inv, c_Vector3 *hi, c_Vector3 *lo)
{
    for (int i = 0; i < n; i++) {
        c_Vector3 a = V_Point(f[i]->m_v[0], *inv);
        c_Vector3 b = V_PointC(f[i]->m_v[1], *inv);
        c_Vector3 c = V_Point(f[i]->m_v[2], *inv);
        s_LogBox box;
        LOG_100a7210(&a.x, &b.x, &c.x, &box);
        if (box.x0 > hi->x || box.y0 > hi->y || box.z0 > hi->z || box.x1 < lo->x || box.y1 < lo->y || box.z1 < lo->z) {
            if (i < n - 1)
                f[i] = f[n - 1];
            n--;
            i--;
        }
    }
    return n;
}

inline void Ident(c_Matrix *m)
{
    memset(m, 0, sizeof(c_Matrix));
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

// turning by a around the unit vector v, into an identity matrix
__forceinline void RotAxis(c_Matrix *m, c_Vector3 v, float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    float ic = 1.0f - c;
    m->m[0] = v.x * v.x * ic + c;
    m->m[1] = v.y * v.x * ic + v.z * s;
    m->m[2] = v.z * v.x * ic - v.y * s;
    m->m[4] = v.y * v.x * ic - v.z * s;
    m->m[5] = v.y * v.y * ic + c;
    m->m[6] = v.z * v.y * ic + v.x * s;
    m->m[8] = v.z * v.x * ic + v.y * s;
    m->m[9] = v.z * v.y * ic - v.x * s;
    m->m[10] = v.z * v.z * ic + c;
    m->m[15] = 1.0f;
}

__forceinline c_Matrix MatMul(const c_Matrix &a, const c_Matrix &b)
{
    c_Matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i * 4 + j] += a.m[i * 4 + k] * b.m[k * 4 + j];
    return r;
}

// Box of o in its object space, stretched by the turning of all force points during t seconds.
// STUB: LOGS 0x100d1690 complete; registers, stack layout and scheduling
void fs_world::M_100d1690(c_PHS_obj *o, float t, c_Vector3 *hi, c_Vector3 *lo)
{
    c_Vector3 p[8];
    int i;

    V_Put(&p[0], o->m_min.x, o->m_min.y, o->m_min.z);
    V_Put(&p[1], o->m_max.x, o->m_min.y, o->m_min.z);
    V_Put(&p[2], o->m_max.x, o->m_max.y, o->m_min.z);
    V_Put(&p[3], o->m_min.x, o->m_max.y, o->m_min.z);
    V_Put(&p[4], o->m_min.x, o->m_min.y, o->m_max.z);
    V_Put(&p[5], o->m_max.x, o->m_min.y, o->m_max.z);
    V_Put(&p[6], o->m_max.x, o->m_max.y, o->m_max.z);
    V_Put(&p[7], o->m_min.x, o->m_max.y, o->m_max.z);
    c_Matrix m;
    Ident(&m);
    for (i = 0; i < o->m_nForce; i++) {
        c_Matrix r;
        Ident(&r);
        c_Vector3 ax = o->m_force[i];
        V_Norm(&ax);
        ax = V_PointM(ax, m);
        V_Norm(&ax);
        float a = t * o->m_forceVal[i];
        if (a > 1.5707964f) {
            // more than a quarter turn: the whole sphere
            lo->x = lo->y = lo->z = -o->m_radiusAll;
            hi->x = hi->y = hi->z = o->m_radiusAll;
            return;
        }
        RotAxis(&r, ax, -a);
        m = MatMul(m, r);
    }
    V_SetV(hi, o->m_max);
    V_SetV(lo, o->m_min);
    for (i = 0; i < 8; i++) {
        p[i] = V_Point(p[i], m);
        if (p[i].x < lo->x)
            lo->x = p[i].x;
        else if (p[i].x > hi->x)
            hi->x = p[i].x;
        if (p[i].y < lo->y)
            lo->y = p[i].y;
        else if (p[i].y > hi->y)
            hi->y = p[i].y;
        if (p[i].z < lo->z)
            lo->z = p[i].z;
        else if (p[i].z > hi->z)
            hi->z = p[i].z;
    }
}

// part of v along n
inline c_Vector3 Along(c_Vector3 *v, const c_Vector3 &n)
{
    float l = n.x * n.x + n.y * n.y + n.z * n.z;
    if (l > 0.000001f)
        return LOG_1002e470(V_DotP(v, &n) / l, n);
    return LOG_1002e470(v->Dot(n), n);
}

// Before o moves by d: finds the water surface below or above the end of the way, stores liquid and depth, and makes the splash.
// STUB: LOGS 0x100d1dd0 complete; registers, stack layout and scheduling
void fs_world::M_100d1dd0(c_PHS_obj *o, c_Vector3 *d)
{
    c_Matrix mat = o->m_do->m_nod->RefMatC();
    unsigned long num = 100;
    c_Vector3 c = V_PointM(o->m_centerAll, mat);
    c_Vector3 mid = V_AddR(c, V_Mul(*d, 0.5f));
    float r = V_LenR(*d) * 0.5f + o->m_398 + 1.0f;
    LOG_100d1cf0(&mid, r, g_10f24a70, &num);
    if ((int)num > 0) {
        c_Vector3 a = V_AddV(c, *d);
        float best = 1e20f;
        c_Vector3 b = V_Add(a, *(c_Vector3 *)&m_30);
        int k = -1;
        c_Vector3 h, hit, n;
        float t;
        for (int i = 0; i < (int)num; i++) {
            if (LOG_100d74a0(&a, &b, g_10f24a70[i]->m_face->m_v, &g_10f24a70[i]->m_face->m_n, &h, &t) && (float)fabs(t) < (float)fabs(best)) {
                best = t;
                hit = h;
                n = g_10f24a70[i]->m_face->m_n;
                k = i;
            }
        }
        if (k >= 0) {
            V_NormK(&n);
            s_PHS_water *w = g_10f24a70[k];
            c_Vector3 flow = w->m_flow[0];
            float dens = w->m_dens[0];
            c_Vector3 flow2 = w->m_flow[1];
            float dens2 = w->m_dens[1];
            c_COM_ColMat *mat2 = w->m_face->m_mat;
            float h = V_Dot(n, V_Sub(V_Add(c, *d), hit));
            if (h > o->m_398) {
                o->m_3a8 = flow;
                *(float *)&o->m_39c = dens;
                o->m_3a0 = o->m_398 + o->m_398;
            } else {
                o->m_3a8 = flow2;
                *(float *)&o->m_39c = dens2;
                if (h < -o->m_398) {
                    o->m_3a0 = o->m_398 + o->m_398;
                } else {
                    o->m_3a0 = o->m_398 - h;
                    c_Vector3 v = Along(&o->m_90, n);
                    if (o->m_3b4 == 1)
                        v = LOG_1002e470(0.01f, v);
                    else
                        v = LOG_1002e470(0.3f, v);
                    M_100cf8d0(o, &c, &v, o->m_mat->m_num, mat2->m_num);
                }
            }
            o->m_3b8 = n;
            return;
        }
    }
    o->m_3a0 = o->m_398 + o->m_398;
}

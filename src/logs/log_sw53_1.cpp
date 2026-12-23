// logs.dll: physics engine, movement of an object along a line up to the first hit.
#include <math.h>
#include "log_phs.h"

// spheres of a level object (com_col.cpp)
struct s_COM_COL_sphdo {
    int _00[9];
    s_sphere m_bound;           // +0x24
    int m_n;                    // +0x34
    s_sphere *m_sph;            // +0x38
};

// the array sits in a struct with an empty destructor (0x100b6980), which is registered with atexit
struct s_SphereArr {
    s_sphere v[1000];
    ~s_SphereArr() {}
};

void LOG_100a2ca0(c_PHS_do *d, c_Vector3 *v); // 0x100a2ca0
unsigned long LOG_100a3a80(s_sphere *s, unsigned long n, s_COM_COL_sphdo **out, s_COM_COL_sphdo *d); // 0x100a3a80
// way of a moving shape along dir until it touches the other one, 1 = no hit
float LOG_100d96c0(s_PHS_face *f, c_Vector3 *n, c_Vector3 *dir, s_PHS_face *g, c_Vector3 *gn, c_Vector3 *hit, c_Vector3 *hitN); // 0x100d96c0
float LOG_100dc7c0(s_PHS_face *f, c_Vector3 *n, c_Vector3 *dir, s_sphere *s, c_Vector3 *hit, c_Vector3 *hitN); // 0x100dc7c0
float LOG_100d8e30(s_PHS_face *f, c_Vector3 *n, c_Vector3 *dir, c_Vector3 *pos, float r, c_Vector3 *hit, c_Vector3 *hitN); // 0x100d8e30
float LOG_100dc6f0(c_Vector3 *pos, c_Vector3 *dir, s_PHS_face *f, c_Vector3 *n, c_Vector3 *hit, c_Vector3 *hitN); // 0x100dc6f0
float LOG_100d8260(c_Vector3 *pos, float r, c_Vector3 *dir, s_PHS_face *f, c_Vector3 *n, c_Vector3 *hit, c_Vector3 *hitN); // 0x100d8260
float LOG_100dc890(c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *pos2, float r2, c_Vector3 *hit, c_Vector3 *hitN); // 0x100dc890
float LOG_100dca20(c_Vector3 *pos, float r, c_Vector3 *dir, s_sphere *s, c_Vector3 *hit, c_Vector3 *hitN); // 0x100dca20
float LOG_100d8ea0(c_Vector3 *pos, float r, c_Vector3 *dir, c_Vector3 *pos2, float r2, c_Vector3 *hit, c_Vector3 *hitN); // 0x100d8ea0

extern unsigned char g_10f4c484;        // 1 = the hit is on the tread of a wheel
extern s_PHS_face *g_10f23ad0[1000];    // faces near the object
extern s_PHS_face *g_10f22944[1000];    // faces of the object
extern c_PHS_obj *g_10f11b8c[1000];     // owners of the spheres near the object

inline c_Vector3 SubR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline c_Vector3 AddR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline c_Vector3 Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

inline float DotL(c_Vector3 a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float DotR(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Len3(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float Len(c_Vector3 v) { return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

inline void Scale(c_Vector3 *v, float f)
{
    v->x *= f;
    v->y *= f;
    v->z *= f;
}

inline void Normalize(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f)
        Scale(v, 1.0f / l);
}

inline c_Vector3 MulV(c_Vector3 a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

inline float Dot(const c_Vector3 &a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// hit on a wheel (a sphere whose middle part from p1 to p2 along ax is the tread): not on the flat sides
__forceinline bool OnTread(const c_Vector3 &h, const c_Vector3 &n, const c_Vector3 &ax, const c_Vector3 &p1, const c_Vector3 &p2)
{
    return Dot(n, n) > 0.000001f
        && ((float)fabs(DotL(n, ax)) / Len3(n.x, n.y, n.z) < 0.866f || (DotR(SubR(h, p1), ax) >= 0.0f && DotR(SubR(h, p2), ax) <= 0.0f));
}

// Moves o by d until the first hit. Returns the part of the way that was free (1 = no hit) and, if there was a hit, its place, normal,
// the level object (other, really s_COM_COL_sphdo) or physics object (other2) that was hit and the materials of both sides.
// STUB: LOGS 0x100b48e0 complete; x87 order and some registers in the wheel loops
float fs_world::MoveObj(c_PHS_obj *o, c_Vector3 d, c_Vector3 *hit, c_Vector3 *n, c_PHS_obj **other, c_PHS_obj **other2, c_COM_ColMat **mats)
{
    int i, j, k;

    g_10f4c484 = 0;
    if (o->m_4 == 1)
        return 1.0f;
    if (o->m_5 == 1) {
        LOG_100a2ca0(o->m_do, &d);
        Relist(o);
        return 1.0f;
    }
    c_Matrix mat = o->m_do->m_nod->RefMat();
    // sphere around the whole way
    c_Vector3 pos = AddR(PHS_MulCoordP(o->m_centerAll, mat), Mul(d, 0.5f));
    float r = Len(d) * 0.5f + o->m_radiusAll;
    for (i = 0; i < o->m_nWheel; i++) {
        c_Vector3 a = PHS_MulCoordP(o->m_23c[i], mat);
        c_Vector3 v = SubR(PHS_MulCoordP(Add(o->m_23c[i], o->m_240[i]), mat), a);
        Normalize(&v);
        c_Vector3 p = AddR(MulV(v, o->m_254[i]), a);
        float l = Len(SubR(p, pos)) + o->m_270[i];
        if (l > r)
            r = l;
    }
    int nFace = GetCollFaces(o, &pos, r, g_10f23ad0);
    // of these only the faces that touch the box of the way
    c_Matrix inv = PHS_Inverse(o->m_do->m_nod->RefMat());
    c_Vector3 lo, hi;
    M_100d14d0(o, &d, &inv, &hi, &lo);
    lo.z -= 10.0f;
    nFace = M_100d1220(g_10f23ad0, nFace, &inv, &hi, &lo);
    static s_SphereArr sph; // 0x10f2c140
    int nSph = GetSpheresNear(o, &pos, r, sph.v, g_10f11b8c);
    s_sphere s;
    s.m_pos = pos;
    s.m_r = r;
    s_COM_COL_sphdo *col[100];
    int nCol;
    if (o->m_flags & 0x400)
        nCol = LOG_100a3a80(&s, 100, col, (s_COM_COL_sphdo *)o->m_428);
    else
        nCol = 0;
    if (!nCol && !nFace && !nSph) {
        M_100d1dd0(o, &d);
        LOG_100a2ca0(o->m_do, &d);
        Relist(o);
        return 1.0f;
    }
    int nOwn = GetFaces(o, g_10f22944, 1);
    float t = 1.0f;
    float u;
    c_Vector3 h, hn, h1, n1;
    c_COM_ColMat *mat0, *mat1;
    c_PHS_obj *obj = other2 ? *other2 : 0;
    s_COM_COL_sphdo *cobj = other ? *(s_COM_COL_sphdo **)other : 0;
    if (nOwn) {
        for (i = 0; i < nFace; i++) {
            for (j = 0; j < nOwn; j++) {
                u = LOG_100d96c0(g_10f22944[j], &g_10f22944[j]->m_n, &d, g_10f23ad0[i], &g_10f23ad0[i]->m_n, &h1, &n1);
                if (u < t) {
                    t = u;
                    h = h1;
                    hn = n1;
                    obj = g_10f23ad0[i]->m_34 == -1 ? g_10f23ad0[i]->m_obj : 0;
                    cobj = 0;
                    mat0 = g_10f22944[j]->m_mat;
                    mat1 = g_10f23ad0[i]->m_mat;
                    g_10f4c484 = 0;
                }
            }
        }
        for (i = 0; i < nSph; i++) {
            for (j = 0; j < nOwn; j++) {
                if (g_10f11b8c[i]->m_flags & 0x100)
                    u = LOG_100dc7c0(g_10f22944[j], &g_10f22944[j]->m_n, &d, &sph.v[i], &h1, &n1);
                else
                    u = LOG_100d8e30(g_10f22944[j], &g_10f22944[j]->m_n, &d, &sph.v[i].m_pos, sph.v[i].m_r, &h1, &n1);
                if (u < t) {
                    t = u;
                    h = h1;
                    hn = n1;
                    obj = g_10f11b8c[i];
                    cobj = 0;
                    mat0 = g_10f22944[j]->m_mat;
                    mat1 = obj->m_mat;
                    g_10f4c484 = 0;
                }
            }
        }
        for (i = 0; i < nCol; i++) {
            for (k = 0; k < col[i]->m_n; k++) {
                for (j = 0; j < nOwn; j++) {
                    u = LOG_100d8e30(g_10f22944[j], &g_10f22944[j]->m_n, &d, &col[i]->m_sph[k].m_pos, col[i]->m_sph[k].m_r, &h1, &n1);
                    if (u < t) {
                        t = u;
                        h = h1;
                        hn = n1;
                        cobj = col[i];
                        obj = 0;
                        mat0 = g_10f22944[j]->m_mat;
                        mat1 = o->m_mat;
                        g_10f4c484 = 0;
                    }
                }
            }
        }
    } else {
        // the object is a sphere
        c_Vector3 c = PHS_MulCoordP(o->m_centerAll, mat);
        float rad = o->m_radiusAll;
        for (i = 0; i < nFace; i++) {
            if (o->m_flags & 0x100)
                u = LOG_100dc6f0(&c, &d, g_10f23ad0[i], &g_10f23ad0[i]->m_n, &h1, &n1);
            else
                u = LOG_100d8260(&c, rad, &d, g_10f23ad0[i], &g_10f23ad0[i]->m_n, &h1, &n1);
            if (u < t) {
                t = u;
                h = h1;
                hn = n1;
                obj = g_10f23ad0[i]->m_34 == -1 ? g_10f23ad0[i]->m_obj : 0;
                cobj = 0;
                mat0 = o->m_mat;
                mat1 = g_10f23ad0[i]->m_mat;
                g_10f4c484 = 0;
            }
        }
        for (i = 0; i < nSph; i++) {
            if ((o->m_flags & 0x100) && (g_10f11b8c[i]->m_flags & 0x100))
                continue;
            if (o->m_flags & 0x100)
                u = LOG_100dc890(&c, &d, &sph.v[i].m_pos, sph.v[i].m_r, &h1, &n1);
            else
                u = LOG_100dca20(&c, rad, &d, &sph.v[i], &h1, &n1);
            if (u < t) {
                t = u;
                h = h1;
                hn = n1;
                obj = g_10f11b8c[i];
                cobj = 0;
                mat0 = o->m_mat;
                mat1 = obj->m_mat;
                g_10f4c484 = 0;
            }
        }
        for (i = 0; i < nCol; i++) {
            for (k = 0; k < col[i]->m_n; k++) {
                if (o->m_flags & 0x100)
                    u = LOG_100dc890(&c, &d, &col[i]->m_sph[k].m_pos, col[i]->m_sph[k].m_r, &h1, &n1);
                else
                    u = LOG_100d8ea0(&c, rad, &d, &col[i]->m_sph[k].m_pos, col[i]->m_sph[k].m_r, &h1, &n1);
                if (u < t) {
                    t = u;
                    h = h1;
                    hn = n1;
                    cobj = col[i];
                    obj = 0;
                    mat0 = o->m_mat;
                    mat1 = mat0;
                    g_10f4c484 = 0;
                }
            }
        }
    }
    // the wheels: spheres at the end of the free suspension
    for (k = 0; k < o->m_nWheel; k++) {
        c_Vector3 a = PHS_MulCoordP(o->m_23c[k], mat);
        c_Vector3 v = SubR(PHS_MulCoordP(Add(o->m_23c[k], o->m_240[k]), mat), a);
        Normalize(&v);
        c_Vector3 c = AddR(PHS_MulCoordP(o->m_23c[k], mat), Mul(v, o->m_254[k]));
        float rad = o->m_270[k];
        c_Vector3 m = PHS_MulCoord(o->m_23c[k], mat);
        c_Vector3 ax = SubR(PHS_MulCoordP(Add(o->m_23c[k], o->m_248[k]), mat), m);
        Normalize(&ax);
        c_Vector3 p1 = SubR(m, Mul(ax, o->m_270[k] * 0.25f));
        c_Vector3 p2 = AddR(m, Mul(ax, o->m_270[k] * 0.25f));
        for (i = 0; i < nFace; i++) {
            u = LOG_100d8260(&c, rad, &d, g_10f23ad0[i], &g_10f23ad0[i]->m_n, &h1, &n1);
            if (u < t && OnTread(h1, n1, ax, p1, p2)) {
                t = u;
                h = h1;
                hn = n1;
                obj = g_10f23ad0[i]->m_34 == -1 ? g_10f23ad0[i]->m_obj : 0;
                cobj = 0;
                mat0 = o->m_mat;
                mat1 = g_10f23ad0[i]->m_mat;
                g_10f4c484 = 1;
            }
        }
        for (i = 0; i < nSph; i++) {
            u = LOG_100d8ea0(&c, rad, &d, &sph.v[i].m_pos, sph.v[i].m_r, &h1, &n1);
            if (u < t && OnTread(h1, n1, ax, p1, p2)) {
                t = u;
                h = h1;
                hn = n1;
                obj = g_10f11b8c[i];
                cobj = 0;
                mat0 = o->m_mat;
                mat1 = obj->m_mat;
                g_10f4c484 = 1;
            }
        }
        for (i = 0; i < nCol; i++) {
            for (j = 0; j < col[i]->m_n; j++) {
                u = LOG_100d8ea0(&c, rad, &d, &col[i]->m_sph[j].m_pos, col[i]->m_sph[j].m_r, &h1, &n1);
                if (u < t && OnTread(h1, n1, ax, p1, p2)) {
                    t = u;
                    h = h1;
                    hn = n1;
                    cobj = col[i];
                    obj = 0;
                    mat0 = o->m_mat;
                    mat1 = mat0;
                    g_10f4c484 = 1;
                }
            }
        }
    }
    if (t > 0.0f) {
        c_Vector3 m = Mul(d, t);
        M_100d1dd0(o, &m);
        LOG_100a2ca0(o->m_do, &m);
        Relist(o);
    }
    if (t < 1.0f) {
        if (hit)
            *hit = h;
        if (n)
            *n = hn;
        if (other2)
            *other2 = obj;
        if (other)
            *(s_COM_COL_sphdo **)other = cobj;
        if (mats) {
            mats[0] = mat0;
            mats[1] = mat1;
        }
    }
    return t;
}

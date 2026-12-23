// logs.dll: physics engine, turning of an object around its centre until something is hit.
#include <math.h>
#include "log_phs.h"

// spheres of a level object (com_col.cpp)
struct s_COM_COL_sphdo {
    int _00[9];
    s_sphere m_bound;           // +0x24
    int m_n;                    // +0x34
    s_sphere *m_sph;            // +0x38
};

// the array sits in a struct with an empty destructor (0x100b94f0), which is registered with atexit
struct s_SphereArr {
    s_sphere v[1000];
    ~s_SphereArr() {}
};

class c_LogMat4 : public c_Matrix {
public:
    c_LogMat4() {}
    void Identity(); // 0x1002e4c0
    c_LogMat4 Mult(const c_Matrix &b); // 0x100129e0
};

unsigned long LOG_100a3a80(s_sphere *s, unsigned long n, s_COM_COL_sphdo **out, s_COM_COL_sphdo *d); // 0x100a3a80
void LOG_100a33f0(c_PHS_do *d, c_Matrix *m); // 0x100a33f0
// overlap tests, hit = place, hitN = normal
int LOG_100da690(s_PHS_face *f, c_Vector3 *n, c_Vector3 *pos, float r, c_Vector3 *hit, c_Vector3 *hitN); // 0x100da690
int LOG_100db1a0(c_Vector3 *pos, float r, c_Vector3 *pos2, float r2, c_Vector3 *hit, c_Vector3 *hitN); // 0x100db1a0
int LOG_100d76a0(s_PHS_face *f, c_Vector3 *n, s_PHS_face *g, c_Vector3 *gn, c_Vector3 *hit, c_Vector3 *hitN); // 0x100d76a0

extern s_PHS_face *g_10f161e0[1000];    // faces near the object
extern s_PHS_face *g_10f4b410[1000];    // faces of the object
extern c_PHS_obj *g_10f13ad0[1000];     // owners of the spheres near the object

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

inline float DotR(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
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

inline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline float Dot(const c_Vector3 &a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

inline c_Vector3 MulCoordM(const c_Vector3 &vv, const c_Matrix &mm)
{
    const c_Matrix *m = &mm;
    const c_Vector3 *v = &vv;
    float w = 1.0f / (m->m[3] * v->x + m->m[7] * v->y + m->m[11] * v->z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v->x + m->m[4] * v->y + m->m[8] * v->z + m->m[12]) * w;
    r.y = (m->m[1] * v->x + m->m[5] * v->y + m->m[9] * v->z + m->m[13]) * w;
    r.z = (m->m[2] * v->x + m->m[6] * v->y + m->m[10] * v->z + m->m[14]) * w;
    return r;
}

inline void Ident(c_Matrix *m)
{
    memset(m, 0, sizeof(c_Matrix));
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

inline void Translation(c_Matrix *m, float x, float y, float z)
{
    Ident(m);
    m->m[12] = x;
    m->m[13] = y;
    m->m[14] = z;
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

// hit on a wheel (a sphere whose middle part from p1 to p2 along ax is the tread): not on the flat sides
#define ON_TREAD(h, hn) \
    (hn.Dot(hn) > 0.000001f && ((float)fabs(ax.Dot(hn)) / hn.Length() < 0.866f || (ax.Dot(h.Sub(p1)) >= 0.0f && ax.Dot(h.Sub(p2)) <= 0.0f)))

#define PI8 0.39269909f
#define PI2 6.2831855f

// Turns o around its centre for t seconds, one force point after the other: axis = centre to point, speed = its force value.
// The angle is cut into steps of at most 22.5 degrees; after a hit the last step is halved until it is free (at most 10 times).
// a..d: hit, normal, level object (really s_COM_COL_sphdo) and physics object that was hit; e (materials) is not used.
// Returns 0 if something was hit, else 1.
// STUB: LOGS 0x100b6990 complete; x87 order of some sums, registers around the sphere queries
float fs_world::TurnObj(c_PHS_obj *o, float t, int a, int b, int c, int d, int e)
{
    int i, j, k, w;

    if (o->m_4 == 1)
        return 1.0f;
    if (o->m_nForce == 0)
        return 1.0f;
    if (o->m_nFace == 0 || o->m_5 == 1)
        return ApplyForces(o, t);
    c_Matrix mat = o->m_do->m_nod->RefMat();
    c_Vector3 pos = PHS_MulCoordP(o->m_centerAll, mat);
    float r = o->m_radiusAll;
    for (i = 0; i < o->m_nWheel; i++) {
        c_Vector3 q = PHS_MulCoordP(o->m_23c[i], mat);
        c_Vector3 v = SubR(PHS_MulCoordP(Add(o->m_23c[i], o->m_240[i]), mat), q);
        Normalize(&v);
        c_Vector3 p = AddR(Mul(v, o->m_254[i]), q);
        float l = Len(SubR(p, pos)) + o->m_270[i];
        if (l > r)
            r = l;
    }
    int nFace = GetCollFaces(o, &pos, r, g_10f161e0);
    c_Matrix inv = PHS_Inverse(o->m_do->m_nod->RefMat());
    c_Vector3 lo, hi;
    M_100d1690(o, t, &hi, &lo);
    lo.z -= 10.0f;
    nFace = M_100d1220(g_10f161e0, nFace, &inv, &hi, &lo);
    static s_SphereArr sph; // 0x10f31dd0
    int nSph = GetSpheresNear(o, &pos, r, sph.v, g_10f13ad0);
    s_sphere s;
    s.m_pos = pos;
    s.m_r = r;
    s_COM_COL_sphdo *col[100];
    int nCol;
    if (o->m_flags & 1)
        nCol = 0;
    else
        nCol = LOG_100a3a80(&s, 100, col, (s_COM_COL_sphdo *)o->m_428);
    if (!nCol && !nFace && !nSph)
        return ApplyForces(o, t);
    int nOwn = GetFaces(o, g_10f4b410, 1);
    c_LogMat4 toC, fromC;       // moves the centre to the origin and back
    Translation(&toC, -pos.x, -pos.y, -pos.z);
    Translation(&fromC, pos.x, pos.y, pos.z);
    float time = t;
    c_Vector3 h, hn, hitP, hitN;
    for (i = 0; i < o->m_nForce; i++) {
        if (o->m_nWheel > 0 && t > 0.03333f && i == 0)
            t = 0.03333f;
        else
            t = time;
        c_PHS_obj *obj = d ? *(c_PHS_obj **)d : 0;
        s_COM_COL_sphdo *cobj = c ? *(s_COM_COL_sphdo **)c : 0;
        mat = o->m_do->m_nod->RefMat();
        c_Vector3 axis = SubR(PHS_MulCoord(o->m_force[i], mat), pos);
        Normalize(&axis);
        float ang = o->m_forceVal[i];
        while (ang > PI2)
            ang -= PI2;
        ang *= t;
        float free = 0;         // angle that is known to be free
        float cur = 0;          // angle the faces of the object have now
        bool blocked = false;
        bool any = false;
        int n = 1;
        float step = ang;
        if (ang > PI8) {
            step = PI8;
            n = (int)(ang * 2.546479f);
        }
        int tries = 0;
        for (k = 0; k < n; k++) {
            if (tries >= 10)
                break;
            float da;
            if (blocked)
                da = (free - ang) * 0.5f;
            else {
                tries = 0;
                da = ang - free;
                if (da > step)
                    da = step;
            }
            cur += da;
            c_Matrix rot;
            Ident(&rot);
            RotAxis(&rot, axis, -da);
            c_Matrix move = MatMul(MatMul(toC, rot), fromC);
            for (j = 0; j < nOwn; j++) {
                g_10f4b410[j]->m_v[0] = PHS_MulCoordP(g_10f4b410[j]->m_v[0], move);
                g_10f4b410[j]->m_v[1] = PHS_MulCoordP(g_10f4b410[j]->m_v[1], move);
                g_10f4b410[j]->m_v[2] = PHS_MulCoordP(g_10f4b410[j]->m_v[2], move);
                g_10f4b410[j]->m_n = Cross(Sub(g_10f4b410[j]->m_v[2], g_10f4b410[j]->m_v[0]), Sub(g_10f4b410[j]->m_v[1], g_10f4b410[j]->m_v[0]));
                Normalize(&g_10f4b410[j]->m_n);
            }
            blocked = false;
            // the wheels are not tested in practice: nobody has that many
            if (o->m_nWheel > 10000) {
                for (w = 0; w < o->m_nWheel; w++) {
                    c_Vector3 q = PHS_MulCoordP(o->m_23c[w], mat);
                    c_Vector3 v = SubR(PHS_MulCoordP(Add(o->m_23c[w], o->m_240[w]), mat), q);
                    Normalize(&v);
                    c_Vector3 wc = AddR(PHS_MulCoordP(o->m_23c[w], mat), Mul(v, o->m_254[w]));
                    float rad = o->m_270[w];
                    c_Vector3 m = MulCoordM(o->m_23c[w], mat);
                    c_Vector3 ax = SubR(PHS_MulCoordP(Add(o->m_23c[w], o->m_248[w]), mat), m);
                    Normalize(&ax);
                    c_Vector3 p1 = SubR(m, Mul(ax, o->m_270[w] * 0.25f));
                    c_Vector3 p2 = AddR(m, Mul(ax, o->m_270[w] * 0.25f));
                    for (j = 0; j < nFace; j++) {
                        if (LOG_100da690(g_10f161e0[j], &g_10f161e0[j]->m_n, &wc, rad, &h, &hn)
                            && DotR(Cross(SubR(h, PHS_MulCoordP(o->m_centerAll, mat)), axis), g_10f161e0[j]->m_n) < 0.0f && ON_TREAD(h, hn)) {
                            tries++;
                            k--;
                            blocked = true;
                            obj = g_10f161e0[j]->m_34 == -1 ? g_10f161e0[j]->m_obj : 0;
                            cobj = 0;
                            any = true;
                            break;
                        }
                    }
                    if (blocked)
                        break;
                    for (j = 0; j < nSph; j++) {
                        if (LOG_100db1a0(&wc, rad, &sph.v[j].m_pos, sph.v[j].m_r, &h, &hn)
                            && h.Sub(sph.v[j].m_pos).Dot(hn.Cross(axis)) < 0.0f && ON_TREAD(h, hn)) {
                            tries++;
                            k--;
                            blocked = true;
                            obj = g_10f13ad0[j];
                            cobj = 0;
                            any = true;
                            break;
                        }
                    }
                    if (blocked)
                        break;
                    for (j = 0; j < nCol; j++) {
                        for (int l = 0; l < col[j]->m_n; l++) {
                            if (LOG_100db1a0(&wc, rad, &col[j]->m_sph[l].m_pos, col[j]->m_sph[l].m_r, &h, &hn)
                                && h.Sub(col[j]->m_sph[l].m_pos).Dot(hn.Cross(axis)) < 0.0f && ON_TREAD(h, hn)) {
                                tries++;
                                k--;
                                blocked = true;
                                obj = 0;
                                cobj = col[j];
                                any = true;
                                break;
                            }
                        }
                    }
                }
            }
            if (!blocked) {
                for (w = 0; w < nFace; w++) {
                    for (j = 0; j < nOwn; j++) {
                        if (LOG_100d76a0(g_10f4b410[j], &g_10f4b410[j]->m_n, g_10f161e0[w], &g_10f161e0[w]->m_n, &h, 0)
                            && g_10f161e0[w]->m_n.Dot(h.Sub(pos).Cross(axis)) < 0.0f) {
                            tries++;
                            k--;
                            blocked = true;
                            hitP = h;
                            hitN = g_10f161e0[w]->m_n;
                            if (g_10f161e0[w]->m_34 == -1)
                                obj = g_10f161e0[w]->m_obj;
                            any = true;
                            break;
                        }
                    }
                    if (blocked)
                        break;
                }
            }
            if (!blocked) {
                for (w = 0; w < nSph; w++) {
                    for (j = 0; j < nOwn; j++) {
                        if (LOG_100da690(g_10f4b410[j], &g_10f4b410[j]->m_n, &sph.v[w].m_pos, sph.v[w].m_r, &h, &hn)
                            && hn.Dot(h.Sub(pos).Cross(axis)) < 0.0f) {
                            tries++;
                            k--;
                            blocked = true;
                            hitP = h;
                            hitN = hn;
                            obj = g_10f13ad0[w];
                            any = true;
                            break;
                        }
                    }
                    if (blocked)
                        break;
                }
            }
            if (!blocked) {
                for (w = 0; w < nCol; w++) {
                    for (int l = 0; l < col[w]->m_n; l++) {
                        for (j = 0; j < nOwn; j++) {
                            if (LOG_100da690(g_10f4b410[j], &g_10f4b410[j]->m_n, &col[w]->m_sph[l].m_pos, col[w]->m_sph[l].m_r, &h, &hn)
                                && hn.Dot(h.Sub(pos).Cross(axis)) < 0.0f) {
                                tries++;
                                k--;
                                blocked = true;
                                hitP = h;
                                hitN = hn;
                                cobj = col[w];
                                any = true;
                                break;
                            }
                        }
                        if (blocked)
                            break;
                    }
                    if (blocked)
                        break;
                }
            }
            if (blocked)
                ang = cur;
            else
                free = cur;
        }
        if (blocked)
            cur = free - ang + cur;
        if (cur > 0.0f) {
            c_LogMat4 rot;
            rot.Identity();
            RotAxis(&rot, axis, -cur);
            c_Matrix move = toC.Mult(rot).Mult(fromC);
            LOG_100a33f0(o->m_do, &move);
        } else
            VertsToFaces(o, true);
        if (any) {
            if (a)
                *(c_Vector3 *)a = hitP;
            if (b)
                *(c_Vector3 *)b = hitN;
            if (d)
                *(c_PHS_obj **)d = obj;
            if (c)
                *(s_COM_COL_sphdo **)c = cobj;
            if (!o->m_nWheel || i >= o->m_nForce)
                return 0.0f;
        }
    }
    return 1.0f;
}

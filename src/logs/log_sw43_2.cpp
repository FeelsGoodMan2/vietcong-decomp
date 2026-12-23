// logs.dll: physics engine, time step.
#include <math.h>
#include "log_phs.h"

class c_SPO;
struct s_NOD;

class c_SPO_Walker {
public:
    int _00[2];
    c_Vector3 m_pos;            // +0x08
    int _14[3];

    c_SPO_Walker(c_SPO *s); // 0x100fe170
    void M_100fe270(c_Vector3 *p, float r); // 0x100fe270
    void M_100fe2d0(c_Vector3 *d); // 0x100fe2d0
};

// vector class of the static array: its empty constructor and destructor are called
class c_PHS_vec : public c_Vector3 {
public:
    c_PHS_vec() {} // 0x1002e430
    ~c_PHS_vec() {} // 0x100b3060
};

c_SPO *LOG_100ff8e0(); // 0x100ff8e0
void SPO_UpdateNodSPOWalker(s_NOD *n, c_SPO_Walker *w); // 0x100ffc00
void COM_EXCP_SetProc(unsigned long i, unsigned long v); // 0x1013c280
c_Matrix LOG_10025690(const c_Matrix &m); // 0x10025690
c_Vector3 operator*(const c_Vector3 &a, float k); // 0x10029940
c_Vector3 operator*(float k, const c_Vector3 &a); // 0x1002e470

extern int g_10f4c4ac, g_10f4c4b0;
extern float g_10f4c480;                // length of the current step
extern unsigned char g_10f4c484;        // set by MoveObj
extern c_LogNode *g_10f36bf0[1000];

inline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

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

inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline float Dot(const c_Vector3 &a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float DotR(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Len3(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float Len(const c_Vector3 &v) { return Len3(v.x, v.y, v.z); }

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

inline void Inc(c_Vector3 *v, const c_Vector3 &a)
{
    v->x += a.x;
    v->y += a.y;
    v->z += a.z;
}

inline float F(float a) { return a; }

inline c_Vector3 MulCoordZ(const c_Vector3 &v, const c_Matrix &m)
{
    c_Vector3 r;
    float w = 1.0f / (m.m[11] * v.z + m.m[7] * v.y + m.m[3] * v.x + m.m[15]);
    r.x = (m.m[8] * v.z + m.m[4] * v.y + m.m[0] * v.x + m.m[12]) * w;
    r.y = (m.m[9] * v.z + m.m[5] * v.y + m.m[1] * v.x + m.m[13]) * w;
    r.z = (m.m[10] * v.z + m.m[6] * v.y + m.m[2] * v.x + m.m[14]) * w;
    return r;
}

inline c_PHS_obj *Obj(c_LogNode *n) { return n->m_phs->m_obj; }

// Moves all awake objects by t seconds.
// STUB: LOGS 0x100b08c0 needs /GX (frame for the new c_SPO_Walker); fld order in the point * matrix sums, a few registers
int fs_world::Step(float t)
{
    if (t > 0.0f) {
        g_10f4c4ac = 0;
        g_10f4c4b0 = 0;
        float step = g_10f4c480 = F(t);
        c_PHS_obj *o;
        c_PHS_obj *next = m_all;
        while (1) {
            if (!(o = next))
                break;
            next = o->m_allNext;
            if (o->m_flags & 0x80) {
                SetSleep(o, true);
                continue;
            }
            // an object that did not move for 3 seconds goes to sleep
            if (o->m_1f4 <= 0.0f) {
                c_Vector3 p = PHS_MulCoordP(o->m_centerAll, c_Matrix(o->m_do->m_nod->RefMat()));
                c_Vector3 q = Sub(p, o->m_1f8);
                if (DotR(q, q) < 0.0025f) {
                    SetSleep(o, true);
                    continue;
                }
                o->m_1f8 = p;
                o->m_1f4 = 3.0f;
            } else
                o->m_1f4 -= t;
            o->m_58 = MulCoordZ(o->m_centerAll, c_Matrix(o->m_do->m_nod->RefMatC()));
            // fell out of the world
            if (m_box.z0 - 100.0f > o->m_58.z) {
                SetSleep(o, true);
                o->m_flags |= 0x40;
                continue;
            }
            o->m_38c += t;
            if (o->m_38c < o->m_390)
                continue;
            o->m_38c = 0;
            if (o->m_390 > 0.0f)
                t = step = o->m_390;
            if (o->m_mass < 0.00001f)
                continue;
            if (o->m_4)
                continue;
            if (o->m_parent)
                continue;
            for (int iter = 0; iter < 1; iter++) {
                c_Vector3 d, hit, n;
                c_PHS_obj *other = 0;
                c_PHS_obj *other2 = 0;
                c_COM_ColMat *mats[2];
                unsigned int num, k, m, i;
                int j;
                c_Vector3 &grav = *(c_Vector3 *)&m_30;

                o->m_1f0 -= step;
                {
                    c_Vector3 acc = Add(grav, Accel(o));
                    d = AddR(Mul(o->m_90, t), Mul(acc, t * t * 0.5f));
                }
                M_100c93e0(o, t, &d);
                if (o->m_nWheel > 0 && o->m_4)
                    break;
                s_sphere s;
                s.m_pos = PHS_MulCoordP(o->m_centerAll, c_Matrix(o->m_do->m_nod->RefMatC()));
                s.m_r = o->m_radiusAll;
                num = ObjectsInSphere(&s, g_10f36bf0, 1000, 0);
                float f = MoveObj(o, d, &hit, &n, &other, &other2, mats);
                if (f < 0.0f)
                    f = 0.0f;
                if (f < 1.0f) {
                    o->m_do->m_flags |= 0x40;
                    Normalize(&n);
                    if (f > 0.0f) {
                        // time until the hit: way = v * t + g / 2 * t * t along the gravity
                        float g = Len(grav);
                        float v = Dot(o->m_90, grav) / g;
                        float w = Dot(Mul(d, f), grav) / g;
                        float q = v * v + w * g * 2.0f;
                        if (q < 0.0f)
                            q = -q;
                        q = (float)sqrt(q);
                        float t1 = (q - v) / g;
                        float t2 = (-v - q) / g;
                        if (t1 < 0.0f)
                            t1 = step;
                        if (t2 < 0.0f)
                            t2 = step;
                        float tt;
                        if (t1 < t2)
                            tt = t1;
                        else
                            tt = t2;
                        Inc(&o->m_90, Mul(Add(grav, Accel(o)), tt));
                        M_100d3090(o);
                        t -= tt;
                    }
                    unsigned char turn = g_10f4c484;
                    if (turn && !other2 && !other) {
                        c_Vector3 c = PHS_MulCoordP(o->m_centerAll, c_Matrix(o->m_do->m_nod->RefMatC()));
                        c_Vector3 r = SubR(PHS_MulCoordP(o->m_force[0], c_Matrix(o->m_do->m_nod->RefMatC())), c);
                        // take out the part of the lever that would press a wheel in
                        for (j = 0; j < o->m_nWheel; j++) {
                            if (o->m_25c[j] > o->m_254[j])
                                continue;
                            c_Vector3 p = PHS_MulCoordP(o->m_23c[j], c_Matrix(o->m_do->m_nod->RefMatC()));
                            c_Vector3 sus = SubR(PHS_MulCoordP(Add(o->m_23c[j], o->m_240[j]), c_Matrix(o->m_do->m_nod->RefMatC())), p);
                            if (DotR(Cross(SubR(p, c), r), sus) > 0.0f) {
                                c_Vector3 cr;
                                cr = Cross(SubR(p, c), sus);
                                float k = DotR(r, cr) / DotR(cr, cr);
                                r = SubR(r, Mul(cr, k));
                            }
                        }
                        if ((float)sqrt(r.x * r.x + r.y * r.y + r.z * r.z) < 0.00001f)
                            o->m_forceVal[0] = 0;
                        else {
                            float val = o->m_forceVal[0];
                            if (o->m_nForce > 0) {
                                c_Matrix mat = o->m_do->m_nod->M_100087b0();
                                c_Matrix inv = LOG_10025690(mat);
                                c_Vector3 p = LOG_10012a70(LOG_10012a70(o->m_centerAll, mat).Add(r), inv);
                                LOG_10012a70(p, mat).Sub(LOG_10012a70(o->m_centerAll, mat)); // result not used
                                o->m_force[0] = p;
                                o->m_forceVal[0] = val;
                            }
                        }
                        o->m_90 = o->m_90.Sub((DotR(n, o->m_90) / DotR(n, n) * 1.1f) * n);
                        if (o->m_nForce > 1) {
                            c_Vector3 l = LOG_10012a70(o->m_force[1], o->m_do->m_nod->M_100087b0()).Sub(c);
                            if (l.Dot(n) > 0.0f)
                                o->SetForceW(n, o->m_forceVal[1], 1);
                            else
                                o->SetForceW(n.Neg(), o->m_forceVal[1], 1);
                        }
                    } else {
                        M_100be010(o, &hit, &n, 0, 0, 0, other, other2, mats);
                        M_100c1b60(o, hit, n, t, mats, other2);
                    }
                    MoveObj(o, 0.001f * n, 0, 0, 0, 0, 0);
                    if (o->m_234 > 1 && o->m_nForce > 0 && !turn) {
                        // turn around the edge between the last two contacts
                        c_Vector3 e = o->m_204[o->m_234 - 1].Sub(o->m_204[o->m_234 - 2]);
                        c_Vector3 l = hit.Sub(LOG_10012a70(o->m_centerAll, o->m_do->m_nod->M_100087b0()));
                        c_Vector3 cr = l.Cross(e);
                        if (cr.Dot(n) < 0.0f)
                            e = e.Neg();
                        o->SetForceW(e, o->m_forceVal[0], 0);
                    }
                    TurnObj(o, step, 0, 0, 0, 0, 0);
                    if (o->m_nForce > 0 && !turn) {
                        // once more with only the part of the turning that goes around the contact point
                        static c_PHS_vec force[20]; // 0x10f238e8
                        static float forceVal[20]; // 0x10f30de0
                        int nForce = o->m_nForce;
                        for (j = 0; j < nForce; j++) {
                            (c_Vector3 &)force[j] = o->m_force[j];
                            forceVal[j] = o->m_forceVal[j];
                        }
                        c_Vector3 c = LOG_10012a70(o->m_centerAll, o->m_do->m_nod->M_100087b0());
                        c_Vector3 l = hit.Sub(c);
                        c_Vector3 ax = n.Cross(l);
                        if (ax.Dot(ax) > 0.000001f && l.Dot(l) > 0.000001f) {
                            c_Vector3 sum(0, 0, 0);
                            c_Vector3 p = LOG_10012a70(o->m_force[0], o->m_do->m_nod->M_100087b0()).Sub(c);
                            p.Normalize();
                            sum = sum.Add(o->m_forceVal[0] * l.Cross(p));
                            sum = (sum.Dot(ax) / ax.Dot(ax)) * ax;
                            c_Vector3 dir;
                            if (sum.Dot(l.Cross(n)) < 0.0f)
                                dir = n.Neg();
                            else
                                dir = n;
                            float val = sum.Len() / l.Len();
                            if (val > 0.01f) {
                                o->m_nForce = 0;
                                o->AddForceW(dir, val);
                                TurnObj(o, step, 0, 0, 0, 0, 0);
                            }
                        }
                        for (j = 0; j < nForce; j++) {
                            o->m_force[j] = (c_Vector3 &)force[j];
                            o->m_forceVal[j] = forceVal[j];
                        }
                        o->m_nForce = nForce;
                    }
                    // slide along what was hit
                    d = o->m_90 * t;
                    for (j = 0; j < 3; j++) {
                        while (n.Dot(d) < 0.0f)
                            d = d.Sub(d.Dot(n) * n).Add(0.001f * n);
                        if (MoveObj(o, d, 0, &n, 0, 0, 0) == 1.0f)
                            break;
                        if (j < 2)
                            n.Normalize();
                    }
                    g_10f4c484 = turn;
                } else {
                    for (j = 0; j < o->m_nWheel; j++)
                        if (M_100c6cd0(o, j) == true)
                            break;
                    if (o->m_nWheel == 0 || j == o->m_nWheel) {
                        o->m_90.AddTo(t * grav.Add(Accel(o)));
                        M_100d3090(o);
                    }
                    TurnObj(o, step, 0, 0, 0, 0, 0);
                }
                // wake up sleeping objects that o touched before and does not touch now
                k = 0;
                for (i = 0; i < num; i++) {
                    c_PHS_obj *p = Obj(g_10f36bf0[i]);
                    if (NotRelated(o, p, 0) == true && p->m_4 == 1 && (!(o->m_flags & 1) || !(p->m_flags & 1)))
                        g_10f36bf0[k++] = g_10f36bf0[i];
                }
                if (k > 0) {
                    s_sphere s2;
                    s2.m_pos = LOG_10012a70(o->m_centerAll, o->m_do->m_nod->M_100087b0());
                    s2.m_r = o->m_radiusAll;
                    num = ObjectsInSphere(&s2, &g_10f36bf0[k], 1000 - k, 0) + k;
                    m = k;
                    for (i = k; i < num; i++) {
                        c_PHS_obj *p = Obj(g_10f36bf0[i]);
                        if (NotRelated(o, p, 0) == true && p->m_4 == 1 && (!(o->m_flags & 1) || !(p->m_flags & 1)))
                            g_10f36bf0[m++] = g_10f36bf0[i];
                    }
                    for (i = 0; i < k; i++) {
                        unsigned int q;
                        for (q = k; q < m; q++)
                            if (g_10f36bf0[i] == g_10f36bf0[q])
                                break;
                        if (q >= m) {
                            c_PHS_obj *p = Obj(g_10f36bf0[i]);
                            p->m_4 = 0;
                            p->m_allPrev = 0;
                            p->m_allNext = m_all;
                            if (m_all)
                                m_all->m_allPrev = p;
                            m_all = p;
                        }
                    }
                }
            }
            if (!o->m_4 && o->m_nWheel > 0)
                M_100ca5b0(o);
            t = step;
            c_Vector3 c;
            if (o->m_434) {
                c = LOG_10012a70(o->m_center, o->m_do->m_nod->M_100087b0()).Sub(o->m_434->m_pos);
                o->m_434->M_100fe2d0(&c);
            } else {
                o->m_434 = new c_SPO_Walker(LOG_100ff8e0());
                c = LOG_10012a70(o->m_center, o->m_do->m_nod->M_100087b0());
                o->m_434->M_100fe270(&c, o->m_radius);
            }
            if (o->m_do)
                SPO_UpdateNodSPOWalker((s_NOD *)o->m_do->m_4, o->m_434);
        }
        COM_EXCP_SetProc(0, 0x156d2b1e);
    }
    return 0;
}

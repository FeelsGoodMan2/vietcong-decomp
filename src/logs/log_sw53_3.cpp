// logs.dll: physics engine, what happens to an object that hit something.
#include <math.h>
#include <stdlib.h>
#include "log_phs.h"

class c_COM_ColMat {
public:
    int _000[0x394];
    unsigned long m_num;        // +0xe50  number of the material
};

// level object made of spheres (com_col.cpp), here one that can be pushed
struct s_COM_COL_sphdo {
    int m_0;
    c_Vector3 m_vel;            // +0x04  speed
    float m_mass;               // +0x10
    c_Vector3 m_imp;            // +0x14  sum of the pushes
    float m_hitSpeed;           // +0x20  speed of the object that hit it
    s_sphere m_bound;           // +0x24
    int m_n;                    // +0x34
    s_sphere *m_sph;            // +0x38
};

float COL_ColMat_GetPhsLooser(unsigned long m); // 0x10040120
c_Matrix LOG_10025690(const c_Matrix &m); // 0x10025690
c_Vector3 LOG_1002e470(float k, const c_Vector3 &a); // 0x1002e470

extern float g_10f4c480;                // length of the current step
extern unsigned char g_10f4c484;        // 1 = the last hit of MoveObj is on the tread of a wheel
extern unsigned long g_10f4c490, g_10f4c494; // materials of the last hit
extern float g_1017cacc;                // bounce of the last hit

__forceinline c_Vector3 SubR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

__forceinline c_Vector3 Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

__forceinline c_Vector3 AddR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

__forceinline c_Vector3 Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

__forceinline float DotL(c_Vector3 a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
__forceinline float Dot(const c_Vector3 &a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
__forceinline float DotR(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
__forceinline float Len3(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
__forceinline float Len(c_Vector3 v) { return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

__forceinline void Scale(c_Vector3 *v, float f)
{
    v->x *= f;
    v->y *= f;
    v->z *= f;
}

__forceinline void Normalize(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f)
        Scale(v, 1.0f / l);
}

__forceinline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

__forceinline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

__forceinline void Inc(c_Vector3 *v, const c_Vector3 &a)
{
    v->x += a.x;
    v->y += a.y;
    v->z += a.z;
}

__forceinline c_Vector3 Neg(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}

__forceinline c_Vector3 Div(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x / f;
    r.y = a.y / f;
    r.z = a.z / f;
    return r;
}

__forceinline void Set(c_Vector3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

__forceinline float LenX(const c_Vector3 &v) { return Len3(v.x, v.y, v.z); }
__forceinline c_Vector3 MulF(float f, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = f * a.x;
    r.y = f * a.y;
    r.z = f * a.z;
    return r;
}

// force point i to the world space direction p from the centre (inline copy of c_PHS_obj::SetForceW)
__forceinline void SetForceI(c_PHS_obj *o, const c_Vector3 &p, float val, int i)
{
    if (i < o->m_nForce) {
        c_Matrix mat = o->m_do->m_nod->M_100087b0();
        c_Matrix inv = LOG_10025690(mat);
        c_Vector3 q = LOG_10012a70(LOG_10012a70(o->m_centerAll, mat).Add(p), inv);
        LOG_10012a70(q, mat).Sub(LOG_10012a70(o->m_centerAll, mat)); // result not used
        o->m_force[i] = q;
        o->m_forceVal[i] = val;
    }
}

// turns the speed v (length sp) a bit in a random direction
__forceinline void Scatter(c_Vector3 *v, const c_Vector3 &nn, float sp, float res)
{
    c_Vector3 side = Cross(*v, nn);
    Normalize(&side);
    float amp = sp;
    if (sp > 2.0f)
        amp = 1.0f / sp + 2.0f;
    float a = (rand() % 100) * 0.01f;
    a = (rand() % 2 * 2 - 1) * a * amp;
    float b = (rand() % 100) * 0.01f * (res - 1.0f) * amp;
    Inc(v, AddR(Mul(nn, b), Mul(side, a)));
    Normalize(v);
    Scale(v, sp);
}

// Changes the speed and turning of o after a hit at the place hit with the normal n. The other side is a level object
// (other, really s_COM_COL_sphdo), a physics object (other2), something with the mass d and the speed c * e (d > 0), or fixed.
// mats: materials of both sides, missing ones are filled in. Without a place or normal only c * e is added to the speed.
// STUB: LOGS 0x100be010 complete; x87 order in the inlined first half, a few registers and slots
void fs_world::M_100be010(c_PHS_obj *o, c_Vector3 *hit, c_Vector3 *n, c_Vector3 *c, float d, float e, c_PHS_obj *other, c_PHS_obj *other2, c_COM_ColMat **mats)
{
    s_COM_COL_sphdo *col = (s_COM_COL_sphdo *)other;
    int i;

    o->m_do->m_flags |= 0x40;
    if (!hit || !n) {
        Inc(&o->m_90, Mul(*c, e));
        return;
    }
    float res = 1.5f;           // bounce: 1 = none, 2 = full
    if (mats) {
        if (!mats[0] || !mats[0]->m_num)
            mats[0] = o->m_mat;
        if (!mats[1] && other2)
            mats[1] = other2->m_mat;
        res = 2.0f - (COL_ColMat_GetPhsLooser((unsigned long)mats[1]) + COL_ColMat_GetPhsLooser((unsigned long)mats[0])) * 0.5f;
        if (res < 1.0f)
            res = 1.0f;
        else if (res > 2.0f)
            res = 2.0f;
    }
    if (o->m_tri && res < 1.25f)
        res = 1.25f;
    g_1017cacc = res;
    if ((o->m_mass < 0.000001f || o->m_massAll < 0.000001f || o->m_radiusAll < 0.000001f) && mats && mats[0] && mats[1]) {
        c_Vector3 v = o->m_90;
        g_10f4c490 = mats[0]->m_num;
        g_10f4c494 = mats[1]->m_num;
        if (mats[0]->m_num && mats[1]->m_num)
            M_100cf8d0(o, hit, &v, mats[0]->m_num, mats[1]->m_num);
    }
    if (d <= 0.0f && !other && (!other2 || other2->m_mass < 0.00001f)) {
        // against something fixed
        c_Vector3 pos = PHS_MulCoordP(o->m_centerAll, c_Matrix(o->m_do->m_nod->RefMatC()));
        c_Vector3 p = *hit;
        c_Vector3 nn = *n;
        if (Dot(nn, *n) < 0.000001f)
            Set(&nn, 0, 0, 1.0f);
        else
            Normalize(&nn);
        c_Vector3 rr = SubR(p, pos); // lever
        if (DotR(rr, rr) < 0.000001f) {
            if (o->m_radiusAll < 0.01f)
                rr = Mul(nn, -0.01f);
            else
                rr = Mul(nn, -o->m_radiusAll);
        }
        c_Vector3 vel = o->m_90;
        c_Vector3 acc;          // speed of the place from the turning
        Set(&acc, 0, 0, 0);
        if (o->m_nForce > 0) {
            c_Vector3 a = SubR(PHS_MulCoordP(o->m_force[0], c_Matrix(o->m_do->m_nod->RefMatC())), pos);
            Normalize(&a);
            acc = Mul(Cross(rr, a), o->m_forceVal[0]);
        }
        c_Vector3 old = o->m_58;
        c_Vector3 imp = Mul(nn, -DotR(AddR(vel, acc), nn) * res);
        c_Vector3 way = SubR(pos, old);
        c_Vector3 dv = Div(imp, o->m_mass);
        if (!g_10f4c484 && Len3(way.x, way.y, way.z) / g_10f4c480 > 0.05f) {
            g_10f4c490 = mats[0]->m_num;
            g_10f4c494 = mats[1]->m_num;
            if (mats[0]->m_num && mats[1]->m_num)
                M_100cf8d0(o, hit, &dv, mats[0]->m_num, mats[1]->m_num);
        }
        if (o->m_nFace == 0) {
            Inc(&vel, Mul(nn, -DotR(nn, o->m_90) * res));
            if ((o->m_flags & 0x100) && !o->m_4) {
                if (o->m_flags & 8)
                    Scatter(&vel, nn, Len(vel), res);
                c_Vector3 ax = Cross(nn, vel);
                SetForceTree(o, &vel, &ax, Len(ax), 0, 0, 0);
                return;
            }
            if ((o->m_flags & 8) && !o->m_4) {
                float q = DotL(vel, vel);
                if (q > 0.000001f)
                    Scatter(&vel, nn, (float)sqrt(q), res);
            }
            c_Vector3 t = Sub(vel, Mul(rr, DotR(vel, rr) / DotL(rr, rr)));
            c_Vector3 ax = Cross(Neg(t), rr);
            if (DotR(Cross(rr, ax), t) > 0.0f)
                ax = Neg(ax);
            SetForceTree(o, &vel, &ax, Len(t) / Len3(rr.x, rr.y, rr.z), 0, 0, 0);
            return;
        } else if (g_10f4c484) {
            // on a wheel: only the speed along the normal
            o->m_do->m_nod->UpdateC();
            o->m_90 = SubR(o->m_90, Mul(nn, DotR(nn, o->m_90) / DotR(nn, nn) * 1.1f));
            if (o->m_nForce > 1) {
                if (DotR(SubR(PHS_MulCoordP(o->m_force[1], c_Matrix(o->m_do->m_nod->RefMatC())), pos), nn) > 0.0f)
                    SetForceI(o, nn, o->m_forceVal[1], 1);
                else
                    SetForceI(o, Neg(nn), o->m_forceVal[1], 1);
            }
        } else {
            float rq = DotR(rr, rr);
            if (rq > 0.000001f) {
                c_Vector3 q = Mul(rr, DotR(imp, rr) / rq);
                c_Vector3 t = SubR(imp, q);
                c_Vector3 cr = Cross(nn, rr);
                c_Vector3 qn = Mul(nn, DotR(q, nn));
                c_Vector3 qt = SubR(q, qn);
                Inc(&vel, AddR(Mul(qt, 1.0f - LenX(cr) / o->m_radiusAll), qn));
                c_Vector3 w = AddR(t, acc);
                c_Vector3 ax = Cross(w, rr);
                SetForceTree(o, &vel, &ax, Len3(w.x, w.y, w.z) / Len3(rr.x, rr.y, rr.z), 0, 0, 0);
                o->m_2a0 = true;
            }
        }
    } else {
        // against something that can move
        float k = (2.0f - res) * 0.5f;
        res = k * k + res;
        if (res > 2.0f)
            res = 2.0f;
        c_Vector3 pos = PHS_MulCoordP(o->m_centerAll, c_Matrix(o->m_do->m_nod->RefMatC()));
        c_Vector3 p = *hit;
        c_Vector3 nn = *n;
        if (Dot(nn, *n) < 0.000001f)
            Set(&nn, 0, 0, 1.0f);
        else
            Normalize(&nn);
        if (DotR(Sub(pos, *hit), nn) < 0.0f)
            nn = Neg(nn);
        c_Vector3 rr = SubR(p, pos);
        if (DotR(rr, rr) < 0.000001f) {
            if (o->m_radiusAll < 0.01f)
                rr = Mul(nn, -0.01f);
            else
                rr = Mul(nn, -o->m_radiusAll);
        }
        c_Vector3 v1 = o->m_90;
        c_Vector3 acc;
        Set(&acc, 0, 0, 0);
        if (o->m_nForce > 0) {
            c_Vector3 sum;
            Set(&sum, 0, 0, 0);
            for (i = 0; i < o->m_nForce; i++) {
                c_Vector3 a = LOG_10012a70(o->m_force[i], o->m_do->m_nod->M_100087b0()).Sub(pos);
                a.Normalize();
                sum = sum.Add(MulF(o->m_forceVal[i], rr.Cross(a)));
            }
            acc = acc.Add(sum);
        }
        c_Vector3 u1 = v1.Add(acc); // speed of the place on o
        c_Vector3 u2;           // same of the other side
        c_Vector3 rr2, acc2;
        if (col)
            u2 = col->m_vel;
        else if (other2) {
            c_Vector3 pos2;
            rr2 = hit->Sub(pos2 = LOG_10012a70(other2->m_centerAll, other2->m_do->m_nod->M_100087b0()));
            if (rr2.Dot(rr2) < 0.000001f) {
                float r = other2->m_radiusAll;
                if (r < 0.01f)
                    rr2 = LOG_1002e470(0.01f, nn);
                else
                    rr2 = LOG_1002e470(r, nn);
            }
            Set(&acc2, 0, 0, 0);
            if (other2->m_nForce > 0) {
                c_Vector3 sum(0, 0, 0);
                for (i = 0; i < other2->m_nForce; i++) {
                    c_Vector3 a = LOG_10012a70(other2->m_force[i], other2->m_do->m_nod->M_100087b0()).Sub(pos2);
                    a.Normalize();
                    sum = sum.Add(LOG_1002e470(other2->m_forceVal[i], rr2.Cross(a)));
                }
                acc2 = acc2.Add(sum);
            }
            u2 = other2->m_90.Add(acc2);
        } else
            u2 = LOG_1002e470(e, *c);
        float d1 = u1.Dot(nn);
        float rel = u2.Dot(nn) - d1;
        c_Vector3 jv;           // change of speed
        if (col)
            jv = LOG_1002e470(col->m_mass / (o->m_massAll + col->m_mass) * rel * res, nn);
        else if (other2)
            jv = LOG_1002e470(other2->m_massAll / (o->m_massAll + other2->m_massAll) * rel * res, nn);
        else
            jv = LOG_1002e470(d / (d + o->m_massAll) * rel * res, nn);
        if (other2) {
            c_Vector3 way = pos.Sub(o->m_58);
            c_Vector3 dv = jv.Div(o->m_mass);
            if (!g_10f4c484 && way.Length() / g_10f4c480 > 0.05f) {
                g_10f4c490 = mats[0]->m_num;
                g_10f4c494 = mats[1]->m_num;
                M_100cf8d0(o, hit, &dv, mats[0]->m_num, mats[1]->m_num);
            }
        }
        bool closer = u1.Sub(u2).Dot(nn) < 0.0f;
        if ((other2 && other2->m_4 == 1) || closer) {
            if (col) {
                c_Vector3 im = LOG_1002e470(-(o->m_massAll / (col->m_mass + o->m_massAll) * rel * res), nn);
                if (nn.Dot(im) > 0.0f)
                    im = im.Neg();
                col->m_imp.Inc(im);
                col->m_hitSpeed = o->m_90.Length();
            }
            if (o->m_nFace == 0) {
                float vn = o->m_90.Dot(nn);
                if (col) {
                    float f = col->m_vel.Dot(nn);
                    if (f - vn < 0.1f)
                        f = vn + 0.1f;
                    jv = LOG_1002e470(col->m_mass / (o->m_massAll + col->m_mass) * (f - vn) * res, nn);
                } else if (other2) {
                    float f = other2->m_90.Dot(nn);
                    jv = LOG_1002e470(other2->m_massAll / (o->m_massAll + other2->m_massAll) * (f - vn) * res, nn);
                } else {
                    float f = LOG_1002e470(e, *c).Dot(nn);
                    jv = LOG_1002e470(d / (d + o->m_massAll) * (f - vn) * res, nn);
                }
                v1.Inc(jv);
                if ((o->m_flags & 8) && !o->m_4) {
                    // a bit in a random direction, same length
                    float sp = v1.Length();
                    c_Vector3 side = v1.Cross(nn);
                    side.Normalize();
                    float amp = sp;
                    if (sp > 2.0f)
                        amp = (sp - 2.0f) * 0.3f + 2.0f;
                    float a = (rand() % 100) * 0.01f;
                    a = (rand() % 2 * 2 - 1) * a * amp;
                    float b = (rand() % 100) * 0.01f * (res - 1.0f) * amp;
                    v1.Inc(LOG_1002e470(b, nn).Add(LOG_1002e470(a, side)));
                    v1.Normalize();
                    v1.Scale(sp);
                }
                c_Vector3 t = v1.Sub(LOG_1002e470(v1.Dot(rr) / rr.Dot(rr), rr));
                c_Vector3 ax = t.Neg().Cross(rr);
                c_Vector3 back = rr.Cross(ax);
                if (back.Dot(t) > 0.0f)
                    ax = ax.Neg();
                SetForceTree(o, &v1, &ax, t.Length() / rr.Length(), 0, 0, 0);
            } else {
                c_Vector3 q = LOG_1002e470(jv.Dot(rr) / rr.Dot(rr), rr);
                c_Vector3 t = jv.Sub(q);
                v1 = v1.Add(q);
                acc = acc.Add(t);
                c_Vector3 ax = acc.Cross(rr);
                float f = acc.Length() / rr.Length();
                if (ax.Dot(ax) > 0.000001 && f > 0.01f)
                    SetForceTree(o, &v1, &ax, f, 0, 0, 0);
                else
                    SetForceTree(o, &v1, 0, 0, 0, 0, 0);
            }
            if (o->m_forceVal[0] > 6.2831855f)
                o->m_forceVal[0] = 6.2831855f;
            if (col) {
                o->m_90.z = 0;
                o->m_forceVal[0] *= 0.1f;
            }
            if (other2 && !(o->m_flags & 1)) {
                jv = LOG_1002e470(-(o->m_massAll / (other2->m_massAll + o->m_massAll) * rel * res), nn);
                if (o->m_nFace == 0) {
                    c_Vector3 v2 = other2->m_90.Add(jv);
                    c_Vector3 t = v2.Sub(LOG_1002e470(v2.Dot(rr2) / rr2.Dot(rr2), rr2));
                    c_Vector3 ax = t.Neg().Cross(rr2);
                    SetForceTree(other2, &v2, &ax, t.Length() / rr2.Length(), 0, 0, 0);
                } else {
                    c_Vector3 q = LOG_1002e470(jv.Dot(rr2) / rr2.Dot(rr2), rr2);
                    c_Vector3 t = jv.Sub(q);
                    c_Vector3 v2 = other2->m_90.Add(q);
                    acc2 = acc2.Add(t);
                    c_Vector3 ax = acc2.Cross(rr2);
                    float f = acc2.Length() / rr2.Length();
                    SetForceTree(other2, &v2, &ax, f, 0, 0, 0);
                }
            }
        }
        if (col)
            o->m_1e0 = 1.0f;
    }
    // wake up what is asleep
    while (o->m_parent)
        o = o->m_parent;
    if (o->m_4 && o->m_mass > 0.001f) {
        Wake(o);
        if (!other2) {
            s_sphere s;
            s.m_pos = LOG_10012a70(o->m_centerAll, o->m_do->m_nod->M_100087b0());
            s.m_r = o->m_radiusAll;
            c_LogNode **list = (c_LogNode **)malloc(1000 * sizeof(c_LogNode *));
            unsigned int num = ObjectsInSphere(&s, list, 1000, 0);
            for (unsigned int k = 0; k < num; k++) {
                if (NotRelated(o, list[k]->m_phs->m_obj, 0) == true) {
                    c_PHS_obj *q = list[k]->m_phs->m_obj;
                    while (q->m_parent)
                        q = q->m_parent;
                    if (q->m_4 && q->m_mass > 0.001f) {
                        q->m_4 = 0;
                        q->m_allPrev = 0;
                        q->m_allNext = m_all;
                        if (m_all)
                            m_all->m_allPrev = q;
                        m_all = q;
                    }
                }
            }
            free(list);
            return;
        }
    }
    if (other2) {
        c_PHS_obj *q = other2;
        while (q->m_parent)
            q = q->m_parent;
        if (q->m_4 == 1) {
            q->m_4 = 0;
            q->m_allPrev = 0;
            q->m_allNext = m_all;
            if (m_all)
                m_all->m_allPrev = q;
            m_all = q;
            q->m_1f4 = 3.0f;
            q->m_1f8.x = -1e20f;
            q->m_1f8.y = -1e20f;
            q->m_1f8.z = -1e20f;
        }
    }
}

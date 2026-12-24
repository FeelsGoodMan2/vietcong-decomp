// logs.dll: physics engine, wheels: springs, grip, motor and brakes; access to the wheel data.
#include <windows.h>
#include "log_phs.h"

class c_COM_ColMat {
public:
    int _000[132];
    unsigned int m_210;         // +0x210  2 = no grip for wheels
};

extern float g_10f4c480;        // length of the time step

c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470

#define GRAVITY (*(c_Vector3 *)&m_30)
#define WHEELMAT(o, i) ((c_COM_ColMat *)(o)->m_29c[i])

// Acceleration of the object by the spring of one wheel.
// STUB: LOGS 0x100c69e0 complete; registers, stack layout and scheduling
c_Vector3 fs_world::M_100c69e0(c_PHS_obj *o, int wheel)
{
    c_Matrix m = o->m_do->m_nod->GetMat();
    c_Vector3 a = V_PointV(o->m_23c[wheel], m);
    c_Vector3 dir = V_Sub(LOG_10012a70(V_Add(o->m_240[wheel], o->m_23c[wheel]), m), a);
    dir.Normalize();
    return LOG_1002e470(-((o->m_258[wheel] - o->m_25c[wheel]) * o->m_26c[wheel] / o->m_mass), dir);
}

// Is the wheel on the ground? The rest of the work is left over in the original too.
// STUB: LOGS 0x100c6cd0 complete; registers, stack layout and scheduling
bool fs_world::M_100c6cd0(c_PHS_obj *o, int wheel)
{
    c_Matrix m = o->m_do->m_nod->GetMat();
    c_Vector3 p = LOG_10012a70(V_Add(o->m_240[wheel], o->m_23c[wheel]), m);
    c_Vector3 vel = o->m_90.Add(LOG_1002e470(g_10f4c480, GRAVITY));
    if (o->m_258[wheel] > o->m_25c[wheel])
        return true;
    return false;
}

// Acceleration of the object by all wheels: springs along the normal of the ground, and grip.
// STUB: LOGS 0x100c6f20 complete; registers, stack layout and scheduling
c_Vector3 fs_world::M_100c6f20(c_PHS_obj *o)
{
    c_Vector3 sum;
    V_Put(&sum, 0, 0, 0);
    for (int i = 0; i < o->m_nWheel; i++) {
        c_Vector3 f;
        V_Put(&f, 0, 0, 0);
        c_Matrix m = o->m_do->m_nod->M_100087b0();
        c_Vector3 b = V_AddV(o->m_240[i], o->m_23c[i]);
        c_Vector3 dir = LOG_10012a70(b, m).Sub(LOG_10012a70(o->m_23c[i], m));
        c_Vector3 vel = o->m_90.Add(LOG_1002e470(g_10f4c480, GRAVITY));
        if (o->m_258[i] > o->m_25c[i]) {
            f = M_100c69e0(o, i);
            float d = V_Dot(o->m_250[i], o->m_250[i]);
            if (d > 0.000001f)
                f = V_Mul(o->m_250[i], V_Dot(f, o->m_250[i]) / d);
        }
        V_Inc(&sum, f);
        V_Inc(&sum, M_100cde90(o, i));
    }
    return sum;
}

// Is the wheel on the ground? Works out more than it needs, as M_100c6cd0.
__forceinline bool fs_world::OnGround(c_PHS_obj *o, int wheel)
{
    c_Matrix m = o->m_do->m_nod->M_100087b0();
    c_Vector3 dir = LOG_10012a70(o->m_23c[wheel].Add(o->m_240[wheel]), m).Sub(LOG_10012a70(o->m_23c[wheel], m));
    c_Vector3 vel = o->m_90.Add(LOG_1002e470(g_10f4c480, GRAVITY));
    return o->m_258[wheel] > o->m_25c[wheel];
}

// Turning speed the wheel would have without slipping, with the sign of the direction; in the air the present one.
// STUB: LOGS 0x100cd890 complete; registers, stack layout and scheduling
float fs_world::M_100cd890(c_PHS_obj *o, int wheel)
{
    if (!OnGround(o, wheel))
        return o->m_274[wheel];
    c_Matrix mat = o->m_do->m_nod->GetMatC();
    c_Vector3 ax = LOG_10012a70(V_Add(o->m_248[wheel], o->m_23c[wheel]), mat).Sub(V_PointV(o->m_23c[wheel], mat));
    c_Vector3 v = o->m_90.Sub(LOG_1002e470(o->m_90.Dot(ax) / ax.Dot(ax), ax));
    if (o->m_250[wheel].Dot(o->m_250[wheel]) > 0.000001f)
        v = v.Sub(LOG_1002e470(v.Dot(o->m_250[wheel]) / o->m_250[wheel].Dot(o->m_250[wheel]), o->m_250[wheel]));
    else
        v = v.Sub(LOG_1002e470(v.Dot(o->m_250[wheel]), o->m_250[wheel]));
    if (v.Dot(o->m_250[wheel].Neg().Cross(ax)) < 0)
        return -(v.Length() / o->m_270[wheel]);
    return v.Length() / o->m_270[wheel];
}

// Grip of a wheel that turns too slow or too fast by slip; the sign is that of slip.
__forceinline float Grip(c_PHS_obj *o, int wheel, float slip)
{
    float a = (float)fabs(slip);
    if (a > o->m_288[wheel])
        return slip < 0 ? -o->m_284[wheel] : o->m_284[wheel];
    float f;
    if (o->m_288[wheel] >= -0.000001f && o->m_288[wheel] <= 0.000001f)
        f = a * (o->m_284[wheel] - (o->m_294[wheel] + o->m_280[wheel])) + (o->m_294[wheel] + o->m_280[wheel]);
    else
        f = a * ((o->m_284[wheel] - (o->m_294[wheel] + o->m_280[wheel])) / o->m_288[wheel]) + (o->m_294[wheel] + o->m_280[wheel]);
    return slip < 0 ? -f : f;
}

// Acceleration of the object by one wheel: motor or brakes, changes the turning speed of the wheel;
// the part of the speed across the wheel is taken from the speed of the object.
// STUB: LOGS 0x100cde90 complete; registers, stack layout and scheduling
c_Vector3 fs_world::M_100cde90(c_PHS_obj *o, int wheel)
{
    c_Vector3 res;
    V_Put(&res, 0, 0, 0);
    if (WHEELMAT(o, wheel) && !(WHEELMAT(o, wheel)->m_210 & 2)) {
        if (!o->m_2a4[wheel]) {
            // rolls freely or brakes
            o->m_274[wheel] = M_100cd890(o, wheel);
            if (!OnGround(o, wheel)) {
                if (o->m_274[wheel] < 0) {
                    o->m_274[wheel] += g_10f4c480 * o->m_28c[wheel];
                    if (o->m_274[wheel] > 0)
                        o->m_274[wheel] = 0;
                } else {
                    o->m_274[wheel] -= g_10f4c480 * o->m_28c[wheel];
                    if (o->m_274[wheel] < 0)
                        o->m_274[wheel] = 0;
                }
            } else {
                c_Matrix m = o->m_do->m_nod->GetMatT();
                c_Vector3 p = V_PointM(o->m_23c[wheel], m);
                c_Vector3 ax = V_Sub(V_PointV(V_AddV(o->m_248[wheel], o->m_23c[wheel]), m), p);
                res = V_Cross(V_Make(-o->m_250[wheel].x, -o->m_250[wheel].y, -o->m_250[wheel].z), ax);
                V_NormK(&res);
                float s = V_Dot(res, o->m_90);
                c_Vector3 along = V_Mul(res, s);
                float lim = o->m_290[wheel];
                if ((float)fabs(s) < lim) {
                    V_Dec(&o->m_90, along);
                    o->m_274[wheel] = 0;
                } else if (lim * s > 0) {
                    V_Inc(&o->m_90, V_MulM(res, -lim * g_10f4c480));
                } else {
                    V_Inc(&o->m_90, V_MulV(res, g_10f4c480 * lim));
                }
            }
        } else {
            // driven by the motor
            if (!OnGround(o, wheel)) {
                o->m_274[wheel] = o->m_27c[wheel];
            } else {
                c_Matrix m = o->m_do->m_nod->GetMatC();
                c_Vector3 p = V_Point(o->m_23c[wheel], m);
                c_Vector3 ax = V_SubM(V_Point(V_AddV(o->m_248[wheel], o->m_23c[wheel]), m), p);
                res = V_Cross(V_Make(-o->m_250[wheel].x, -o->m_250[wheel].y, -o->m_250[wheel].z), ax);
                res.Normalize();
                float s = V_Dot(res, o->m_90);
                c_Vector3 along = LOG_1002e470(s, res);
                float grip = Grip(o, wheel, (float)fabs(M_100cd890(o, wheel)) - (float)fabs(o->m_274[wheel]));
                float acc = (float)fabs(o->m_278[wheel]) / (o->m_mass * o->m_270[wheel]);
                float turn;
                if (o->m_27c[wheel] - o->m_274[wheel] < 0)
                    acc = -acc;
                if ((float)fabs(acc) > (float)fabs(grip / o->m_270[wheel])) {
                    turn = o->m_27c[wheel];
                    acc = acc / (float)fabs(acc) * (float)fabs(grip / o->m_270[wheel]) * o->m_270[wheel];
                } else {
                    turn = M_100cd890(o, wheel);
                    acc = acc * o->m_270[wheel];
                }
                if (o->m_27c[wheel] == 0) {
                    if ((float)fabs(acc * g_10f4c480) > (float)fabs(s)) {
                        acc = s > 0 ? -(s / g_10f4c480) : s / g_10f4c480;
                        o->m_90.Inc(LOG_10029940(LOG_1002e470(acc, res), g_10f4c480));
                        acc = 0;
                        turn = 0;
                    } else if (acc * s > 0) {
                        acc = -acc;
                    }
                }
                res.Scale(acc);
                o->m_274[wheel] = turn;
            }
        }
        // sideways
        c_Matrix m = o->m_do->m_nod->M_100087b0();
        c_Vector3 side = M_100cc570(o, &c_Vector3(0, 0, 0));
        if (side.Length() < 0.001f)
            side = LOG_10012a70(o->m_23c[wheel].Add(o->m_248[wheel]), m).Sub(LOG_10012a70(o->m_23c[wheel], m));
        side.Normalize();
        float s = side.Dot(o->m_90);
        float lim = (o->m_294[wheel] + o->m_284[wheel]) / o->m_nWheel * g_10f4c480;
        if ((float)fabs(s) < lim)
            o->m_90.Dec(LOG_1002e470(s, side));
        else
            o->m_90.Inc(LOG_1002e470(s > 0 ? -lim : lim, side));
    }
    return res;
}

// Changes the data of the wheel with this id, null = no change; arguments as of AddWheel.
// FUNCTION: LOGS 0x100cef10
bool fs_world::SetWheel(c_PHS_obj *o, int id, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float *d, float *e, float *f, float *g, float *h,
                        float *i, float *j, float *k, float *l, float *m, float *n, float *p, float *q, unsigned char *r, float *s, float *t,
                        float *u, float *v)
{
    for (int w = 0; w < o->m_nWheel; w++)
        if (o->m_wheelId[w] == id)
            break;
    if (w == o->m_nWheel)
        return false;
    if (a)
        o->m_23c[w] = *a;
    if (b)
        o->m_240[w] = *b;
    if (c)
        o->m_248[w] = *c;
    if (d)
        o->m_254[w] = *d;
    if (e)
        o->m_258[w] = *e;
    if (f)
        o->m_25c[w] = *f;
    if (g)
        o->m_264[w] = *g;
    if (h)
        o->m_268[w] = *h;
    if (i)
        o->m_26c[w] = *i;
    if (j)
        o->m_270[w] = *j;
    if (k)
        o->m_280[w] = *k;
    if (l)
        o->m_284[w] = *l;
    if (m)
        o->m_288[w] = *m;
    if (n)
        o->m_278[w] = *n;
    if (p)
        o->m_27c[w] = *p;
    if (q)
        o->m_274[w] = -*q;
    if (r)
        o->m_2a4[w] = *r;
    if (s)
        o->m_28c[w] = *s;
    if (t)
        o->m_290[w] = *t;
    if (u)
        o->m_298[w].m_18 = *u;
    if (v)
        o->m_298[w].m_1c = *v;
    return true;
}

// Reads the data of the wheel with this id, null = not wanted. m_27c comes back with the other sign, as in the original.
// FUNCTION: LOGS 0x100cf120
bool fs_world::GetWheel(c_PHS_obj *o, int id, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float *d, float *e, float *f, float *g, float *h,
                        float *i, float *j, float *k, float *l, float *m, float *n, float *p, float *q, unsigned char *r, float *s, float *t,
                        float *u, float *v)
{
    for (int w = 0; w < o->m_nWheel; w++)
        if (o->m_wheelId[w] == id)
            break;
    if (w == o->m_nWheel)
        return false;
    if (a)
        *a = o->m_23c[w];
    if (b)
        *b = o->m_240[w];
    if (c)
        *c = o->m_248[w];
    if (d)
        *d = o->m_254[w];
    if (e)
        *e = o->m_258[w];
    if (f)
        *f = o->m_25c[w];
    if (g)
        *g = o->m_264[w];
    if (h)
        *h = o->m_268[w];
    if (i)
        *i = o->m_26c[w];
    if (j)
        *j = o->m_270[w];
    if (k)
        *k = o->m_280[w];
    if (l)
        *l = o->m_284[w];
    if (m)
        *m = o->m_288[w];
    if (n)
        *n = o->m_278[w];
    if (p)
        *p = -o->m_27c[w];
    if (q)
        *q = -o->m_274[w];
    if (r)
        *r = o->m_2a4[w];
    if (s)
        *s = o->m_28c[w];
    if (t)
        *t = o->m_290[w];
    if (u)
        *u = o->m_298[w].m_18;
    if (v)
        *v = o->m_298[w].m_1c;
    return true;
}

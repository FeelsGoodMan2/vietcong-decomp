// logs.dll: physics engine, angle a sphere can turn around an axis before it hits a triangle.
#include <math.h>
#include "log_phs.h"

int LOG_100da690(c_Vector3 *v, c_Vector3 *n, c_Vector3 *pos, float r, c_Vector3 *hit, c_Vector3 *dir); // 0x100da690

// res = a * b
static __forceinline void MatMul(c_Matrix *res, const c_Matrix *a, const c_Matrix *b)
{
    memset(res, 0, sizeof(*res));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                res->m[i * 4 + j] += a->m[i * 4 + k] * b->m[k * 4 + j];
}

static __forceinline void MatMove(c_Matrix *m, float x, float y, float z)
{
    memset(m, 0, sizeof(*m));
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
    m->m[12] = x;
    m->m[13] = y;
    m->m[14] = z;
}

// rotation by angle around the unit vector a
static __forceinline void MatRot(c_Matrix *m, const c_Vector3 *a, float angle)
{
    memset(m, 0, sizeof(*m));
    float z = a->z;
    float c = (float)cos(angle);
    float s = (float)sin(angle);
    float k = 1.0f - c;
    float x = a->x;
    float y = a->y;
    m->m[0] = x * x * k + c;
    float xy = y * x * k;
    float zs = z * s;
    m->m[1] = zs + xy;
    float xz = z * x * k;
    float ys = y * s;
    m->m[2] = xz - ys;
    m->m[4] = xy - zs;
    m->m[5] = y * y * k + c;
    float yz = z * y * k;
    float xs = x * s;
    m->m[6] = xs + yz;
    m->m[8] = ys + xz;
    m->m[9] = yz - xs;
    m->m[10] = z * z * k + c;
    m->m[15] = 1.0f;
}

// from the axis to the point p, at right angles
static __forceinline c_Vector3 Arm(const c_Vector3 &p, const c_Vector3 &c, const c_Vector3 &axis)
{
    float t = V_DotR(V_SubR(c, p), axis);
    return V_SubR(p, V_SubR(c, V_Mul(axis, t)));
}

// r: radius of the sphere at pos; c, axis: what it turns around; len: angle to turn; f, n: corners and normal of the triangle.
// hit, hitN: point on the triangle and the way there from the sphere. Steps of 1/16 PI, then halving within the step.
// STUB: LOGS 0x100db2f0 complete; registers, stack layout and scheduling
float LOG_100db2f0(c_Vector3 *pos, float r, c_Vector3 *c, c_Vector3 *axis, float len, c_Vector3 *f, c_Vector3 *n, c_Vector3 *hit, c_Vector3 *hitN)
{
    c_Vector3 cur = *pos;
    int steps = 1;
    int halves = 1;
    float done = 0;
    if (len > 0.196349546f)
        steps = (int)(len * 5.09295797f + 0.5f);
    float step = len / steps;

    c_Matrix from, to, rot, tmp, m;
    MatMove(&from, -c->x, -c->y, -c->z);
    MatRot(&rot, axis, -step);
    MatMove(&to, c->x, c->y, c->z);
    MatMul(&tmp, &from, &rot);
    MatMul(&m, &tmp, &to);

    c_Vector3 old, h, d, bestH, bestD;
    int i;
    for (i = 0; i < steps; i++) {
        old = cur;
        cur = V_PointC(cur, m);
        if (LOG_100da690(f, n, &cur, r, &h, &d)) {
            if (V_DotR(d, V_Cross(Arm(h, *c, *axis), *axis)) > 0.0f) {
                bestH = h;
                bestD = d;
                cur = old;
                break;
            }
        }
        done += step;
    }
    if (i == steps)
        return len;

    if (step > 0.0174532924f)
        halves = (int)(step * 57.2957802f + 0.5f);
    float lo = 0;
    float hi = step;
    float mid = 0;
    bool touch = false;
    for (i = 0; i < halves; i++) {
        old = cur;
        mid = (hi + lo) * 0.5f;
        MatRot(&rot, axis, -mid);
        MatMul(&tmp, &from, &rot);
        MatMul(&m, &tmp, &to);
        touch = false;
        cur = V_PointC(cur, m);
        if (LOG_100da690(f, n, &cur, r, &h, &d)) {
            if (V_DotR(d, Arm(h, *c, *axis).Cross(*axis)) > 0.0f) {
                bestH = h;
                bestD = d;
                hi = mid;
                touch = true;
            } else {
                lo = mid;
            }
        } else {
            lo = mid;
        }
        cur = old;
    }
    float res = (touch ? lo : mid) + done;
    if (hit)
        *hit = bestH;
    if (hitN)
        *hitN = bestD;
    return res;
}

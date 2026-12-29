// logs.dll: PHS_* helpers for thrown objects (ballistic power and trajectory).
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
};

c_Vector3 LOG_10029940(const c_Vector3 &v, float f); // 0x10029940
c_Vector3 LOG_1002e470(float f, const c_Vector3 &v); // 0x1002e470

static inline c_Vector3 VScale(const c_Vector3 &a, float f) { return c_Vector3(a.x * f, a.y * f, a.z * f); }
static inline c_Vector3 VSum(const c_Vector3 &a, const c_Vector3 &b) { return c_Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline c_Vector3 VDiff(const c_Vector3 &a, const c_Vector3 &b) { return c_Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline float VLen(const c_Vector3 &a) { return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }
static inline c_Vector3 Grav(float k) { return c_Vector3(0.0f, 0.0f, k * -10.0f); }

// STUB: LOGS 0x100a4160 float temporaries of the vector expressions differ
int PHS_CountThrowingPower(c_Vector3 *from, float angle, c_Vector3 *to, c_Vector3 *power, float *t, int *n, c_Vector3 *path, float step)
{
    c_Vector3 p = *from;
    c_Vector3 g(0.0f, 0.0f, -10.0f);
    c_Vector3 d = VDiff(*to, p);
    float dot = d.z * -10.0f;
    float k = (float)(d.z * -10.0f) * 0.01f;
    c_Vector3 h(d.x - 0.0f, d.y - 0.0f, d.z - k * -10.0f);
    c_Vector3 vert = Grav(k);
    float c = (float)cos(angle);
    float s = (float)sin(angle);
    float x = VLen(h);
    float y = VLen(vert);
    if (dot > 0.0f)
        y = -y;
    float den = y * c * c - x * s * c;
    if (den == 0.0f)
        return 0;
    float v2 = x * x * -5.0f / den;
    if (v2 < 0.0f)
        return 0;
    float v = (float)sqrt(v2);
    c_Vector3 dir = VSum(VScale(h, c / x), Grav(s * -0.1f));
    *power = VScale(dir, v);
    if (t)
        *t = x / (v * c);
    if (n) {
        if (*n > 2 && path && !((*n - 1) * step < x)) {
            path[0] = *from;
            int i;
            for (i = 1; i < *n - 1; i++) {
                float dist = i * step;
                if (dist > x)
                    break;
                float tau = dist / (v * c);
                path[i] = from->Add(LOG_1002e470(tau * tau * 0.5f, g)).Add(LOG_10029940(*power, tau));
            }
            path[i] = *to;
            i++;
            *n = i;
            return 1;
        }
        *n = 0;
    }
    return 1;
}

static __forceinline c_Vector3 VMulL(float f, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = f * a.x;
    r.y = f * a.y;
    r.z = f * a.z;
    return r;
}

static __forceinline c_Vector3 VSumR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// FUNCTION: LOGS 0x100a44f0
void PHS_CountTrajectory(c_Vector3 *p, c_Vector3 *v, float t, int *n, c_Vector3 *out, float e)
{
    c_Vector3 g(0.0f, 0.0f, -10.0f);
    int num = *n;
    if (num >= 3 && !(t <= 0.0f)) {
        // the vertical part stays in the FPU: the difference cancels to the rounding error of 0.01f
        float k = (float)(v->z * -10.0f) * 0.01f;
        c_Vector3 h = VDiff(*v, VMulL(k, g));
        float len = VLen(h);
        float step;
        if (len > 0.0f)
            step = e / len;
        else
            step = t / (num - 2);
        if (!(num * step < t)) {
            out[0] = *p;
            int i = 1;
            for (float tau = step; tau < t; tau += step) {
                out[i] = VSumR(VSum(*p, VScale(*v, tau)), VMulL(tau * tau * 0.5f, g));
                i++;
                if (i == *n - 1)
                    break;
            }
            out[i] = VSumR(*p, VScale(*v, t)).Add(VMulL(t * t * 0.5f, g));
            i++;
            *n = i;
            return;
        }
    }
    *n = 0;
}

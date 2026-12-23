// Object hanging on a string (spring, damping, swing and twist).
#include <math.h>

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3(float a, float b, float c);           // 0x100209f0
    c_Vector3 Cross(c_Vector3 v) const;             // 0x10024fc0
    void Normalize();                               // 0x10025020
    void Add(c_Vector3 v);                          // 0x100264c0
    float Dot(c_Vector3 v) const;                   // 0x10041d20
    float Len() const { return (float)sqrt(x * x + y * y + z * z); }
    float LenR() const { return (float)sqrt(z * z + y * y + x * x); }
    float LenSqR() const { return z * z + y * y + x * x; }
    float DotR(c_Vector3 b) const { return z * b.z + y * b.y + x * b.x; }
    void operator+=(const c_Vector3 &b) { x += b.x; y += b.y; z += b.z; }
    void operator-=(c_Vector3 b) { x -= b.x; y -= b.y; z -= b.z; }
    void operator*=(float s) { x *= s; y *= s; z *= s; }
    float x, y, z;
};
__forceinline c_Vector3 operator*(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
__forceinline c_Vector3 operator*(float s, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = s * a.x;
    r.y = s * a.y;
    r.z = s * a.z;
    return r;
}
__forceinline float GAM_LenSq(const c_Vector3 &a) { return a.DotR(a); }
__forceinline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
__forceinline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline c_Vector3 V_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline c_Vector3 operator-(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}
inline c_Vector3 V_Project(const c_Vector3 &v, const float *m)
{
    c_Vector3 r;
    float w = 1.0f / (v.x * m[3] + v.y * m[7] + v.z * m[11] + m[15]);
    r.x = (v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12]) * w;
    r.y = (v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13]) * w;
    r.z = (v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]) * w;
    return r;
}

__forceinline float V_LenR(const c_Vector3 &a) { return (float)sqrt(a.z * a.z + a.y * a.y + a.x * a.x); }
__forceinline float V_DotV(const c_Vector3 &a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

c_Vector3 GUI_Project(const c_Vector3 &v, const float *m); // 0x10025340
int GAM_MatFromDirUp(const c_Vector3 *a, const c_Vector3 *b, float *f); // 0x1012db90
int GAM_MatFromDirUpT(const c_Vector3 *a, const c_Vector3 *b, float *f); // 0x1012ce30
void GAM_AxisRotMat(c_Vector3 *v, float a, float *m); // 0x1012dc40

extern float g_1020a1fc;
extern float g_1020a200;
extern float g_1020a204;

struct s_GAM_hang {
    c_Vector3 m_pos;
    c_Vector3 m_vel;
    c_Vector3 m_dir;                // +0x18
    c_Vector3 m_up;                 // +0x24
    int _30[9];
    float m_54;                     // longest distance from the rest position
    float m_58;                     // spring
    float m_5c;                     // friction
    float m_60;                     // longest distance of the end point
    float m_64, m_68, m_6c;         // swing: spring, damping, speed
    float m_70, m_74, m_78, m_7c;   // twist: angle, speed, spring, damping
    c_Vector3 m_last;               // +0x80
};

// STUB: GAME 0x1012cee0 float load order and temporaries
int GAM_HangTick(s_GAM_hang *h, int unused, c_Vector3 *dir, c_Vector3 *up, c_Vector3 *move, c_Vector3 *end, float dt)
{
    float m[16];
    float l;

    GAM_MatFromDirUp(dir, up, m);
    h->m_dir = V_Project(h->m_dir, m);
    h->m_up = V_Project(h->m_up, m);
    while (dt > 0.0f) {
        float step = dt;
        if (dt > 0.02f)
            step = 0.02f;
        dt -= step;
        h->m_pos += step * h->m_vel;
        if (GAM_LenSq(h->m_pos) > h->m_54 * h->m_54)
            h->m_pos = h->m_pos * (h->m_54 / h->m_pos.Len());

        c_Vector3 f = -h->m_pos;
        if (f.LenSqR() >= 1.00000011e-06f) {
            l = f.LenR();
            if (l > 0.0f)
                f *= 1.0f / l;
            l = h->m_pos.LenR();
            if (l >= h->m_54)
                f *= h->m_58 * h->m_54 * step;
            else
                f *= l * h->m_58 * step;
        } else {
            f.x = 0.0f;
            f.y = 0.0f;
            f.z = 0.0f;
        }

        c_Vector3 a = -V_SubV(*move, h->m_last);
        l = V_DotV(*move, *move);
        if (l > 0.0f) {
            c_Vector3 p = *move * (a.DotR(*move) / l);
            a = (a - p) * g_1020a1fc + p;
        }
        h->m_vel += a + f;
        l = h->m_vel.Len();
        float fr = l * step * h->m_5c;
        if (l > fr)
            h->m_vel += h->m_vel * -(fr / l);
        else
            h->m_vel -= h->m_vel;

        c_Vector3 t = *end;
        l = V_LenR(t);
        if (l > 0.0f && l < 100.0f) {
            c_Vector3 d = V_SubV(*end, *dir);
            float q = d.LenSqR();
            if (q > h->m_60 * h->m_60) {
                t = (h->m_60 / (float)sqrt(q)) * d + *dir;
                l = t.LenR();
            } else
                t = *end;
            t *= 1.0f / l;
        } else
            t = *dir;

        c_Vector3 d = V_SubV(t, h->m_dir);
        l = d.LenR();
        if (l > 0.0f) {
            h->m_dir.Add(d * (h->m_6c / l));
            h->m_dir.Normalize();
            h->m_up.x = -h->m_dir.y;
            h->m_up.y = h->m_dir.x;
            h->m_up.z = 0.0f;
            h->m_up = h->m_dir.Cross(h->m_up);
            h->m_up.Normalize();
            h->m_6c += l * h->m_64 * step;
            float s = h->m_6c * h->m_68 * step;
            if (s > h->m_6c)
                s = h->m_6c;
            h->m_6c -= s;
        }

        float q = h->m_last.Dot(h->m_last) / g_1020a204;
        if (q >= 1.0f)
            q = 1.0f;
        c_Vector3 z(0.0f, 0.0f, 1.0f);
        c_Vector3 c;
        c = dir->Cross(*up);
        float ang;
        if (c.z <= -1.0f)
            ang = 3.14159274f;
        else if (c.z >= 1.0f)
            ang = 0.0f;
        else
            ang = (float)acos(c.z);
        dir->Cross(z);
        ang = (ang - 1.57079637f) * q * g_1020a200;
        h->m_70 += step * h->m_74;
        h->m_74 += (ang - h->m_70) * h->m_78 * step;
        if (h->m_74 != 0.0f)
            h->m_74 -= h->m_74 * h->m_7c * step;
        GAM_AxisRotMat(&h->m_dir, h->m_70, m);
        h->m_up = GUI_Project(h->m_up, m);
        h->m_up.Normalize();
    }
    GAM_MatFromDirUpT(dir, up, m);
    h->m_dir = GUI_Project(h->m_dir, m);
    h->m_up = GUI_Project(h->m_up, m);
    h->m_last = *move;
    return 0;
}

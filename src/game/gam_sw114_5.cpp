// Camera track: in-between key.
#include <math.h>

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
    c_Vector3 Cross(c_Vector3 v) const;             // 0x10024fc0
    void Normalize();                               // 0x10025020
};
class c_SPL_curveS {
public:
    int Eval(float t, c_Vector3 *out, int norm);    // 0x10020700
    int Accel(float t, c_Vector3 *out);             // 0x10020bf0
};
struct s_GUI_k30 {
    int m_t;
    c_Vector3 m_4;                  // position
    c_Vector3 m_10;                 // direction
    c_Vector3 m_1c;                 // up
    float m_28;
    float m_2c;
};
struct s_GUI_keyRef { int m_0; };

class c_GUI_track {
public:
    unsigned int Count(int type);                   // 0x10025d20
    unsigned int Find(int t)
    {
        for (unsigned int i = 0; i < Count(1); i++)
            if (m_1b0[i]->m_0 == t)
                return i;
        return 0x80000001;
    }
    int Mix(s_GUI_k30 *a, s_GUI_k30 *b, int t, s_GUI_k30 *out, c_Vector3 *vel);

    int _00[0x41];
    c_Vector3 m_104;                // +0x104
    int _110[0x28];
    s_GUI_keyRef **m_1b0;           // +0x1b0
    int _1b4[5];
    c_SPL_curveS m_1c8;             // +0x1c8
};

static __forceinline void V_Set(c_Vector3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __forceinline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 V_Scale(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

static __forceinline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static __forceinline float V_Len(float x, float y, float z)
{
    return (float)sqrt(x * x + y * y + z * z);
}

static __forceinline void V_Normalize(c_Vector3 *v)
{
    float len = V_Len(v->x, v->y, v->z);
    if (len > 0.0f) {
        float k = 1.0f / len;
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

// FUNCTION: GAME 0x10026f40
int c_GUI_track::Mix(s_GUI_k30 *a, s_GUI_k30 *b, int t, s_GUI_k30 *out, c_Vector3 *vel)
{
    if (b->m_t == a->m_t) {
        *out = *a;
        return 1;
    }
    float f = (float)(t - a->m_t) / (float)(b->m_t - a->m_t);
    float ft = (float)Find(a->m_t);
    ft += f;
    c_SPL_curveS *curve = &m_1c8;
    c_Vector3 v;
    V_Set(&v, 0.0f, 0.0f, 0.0f);
    curve->Eval(ft, &v, 1);
    out->m_4 = V_Add(v, m_104);
    if (vel)
        curve->Accel(ft, vel);
    c_Vector3 d = V_Add(a->m_10, V_Scale(V_Sub(b->m_10, a->m_10), f));
    out->m_10 = d;
    c_Vector3 u = V_Add(a->m_1c, V_Scale(V_Sub(b->m_1c, a->m_1c), f));
    out->m_1c = u;
    c_Vector3 c;
    c = V_Cross(out->m_10, u);
    out->m_1c = c.Cross(d);
    V_Normalize(&out->m_10);
    out->m_1c.Normalize();
    out->m_28 = a->m_28 + (b->m_28 - a->m_28) * f;
    out->m_2c = 1.0f;
    out->m_t = t;
    return 1;
}

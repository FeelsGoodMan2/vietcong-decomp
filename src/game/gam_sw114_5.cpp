// Camera track: in-between key.
#include <math.h>

struct c_Vector3 {
    float x, y, z;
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

// STUB: GAME 0x10026f40 x87 and stack layout of the vector expressions, logic complete
int c_GUI_track::Mix(s_GUI_k30 *a, s_GUI_k30 *b, int t, s_GUI_k30 *out, c_Vector3 *vel)
{
    if (b->m_t == a->m_t) {
        *out = *a;
        return 1;
    }
    float f = (float)(t - a->m_t) / (float)(b->m_t - a->m_t);
    float ft = (float)Find(a->m_t) + f;
    c_Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    m_1c8.Eval(ft, &v, 1);
    c_Vector3 p;
    p.x = v.x + m_104.x;
    p.y = v.y + m_104.y;
    p.z = v.z + m_104.z;
    out->m_4 = p;
    if (vel)
        m_1c8.Accel(ft, vel);
    c_Vector3 d;
    d.x = a->m_10.x + (b->m_10.x - a->m_10.x) * f;
    d.y = a->m_10.y + (b->m_10.y - a->m_10.y) * f;
    d.z = a->m_10.z + (b->m_10.z - a->m_10.z) * f;
    out->m_10 = d;
    c_Vector3 u;
    u.x = a->m_1c.x + (b->m_1c.x - a->m_1c.x) * f;
    u.y = a->m_1c.y + (b->m_1c.y - a->m_1c.y) * f;
    u.z = a->m_1c.z + (b->m_1c.z - a->m_1c.z) * f;
    out->m_1c = u;
    c_Vector3 c;
    c.x = out->m_10.y * out->m_1c.z - out->m_10.z * out->m_1c.y;
    c.y = out->m_10.z * out->m_1c.x - out->m_10.x * out->m_1c.z;
    c.z = out->m_10.x * out->m_1c.y - out->m_10.y * out->m_1c.x;
    out->m_1c = c.Cross(out->m_10);
    float len = (float)sqrt(out->m_10.x * out->m_10.x + out->m_10.y * out->m_10.y +
                            out->m_10.z * out->m_10.z);
    if (len > 0.0f) {
        float k = 1.0f / len;
        out->m_10.x *= k;
        out->m_10.y *= k;
        out->m_10.z *= k;
    }
    out->m_1c.Normalize();
    out->m_28 = a->m_28 + (b->m_28 - a->m_28) * f;
    out->m_2c = 1.0f;
    out->m_t = t;
    return 1;
}

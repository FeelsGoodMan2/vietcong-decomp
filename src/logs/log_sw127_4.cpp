// logs.dll: lightmapper, UV unwrap: scaled copy of one face patch and its area.
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
    c_Vector3 Sub(c_Vector3 b); // 0x10010ec0
    void Dec(c_Vector3 b); // 0x10078ed0
    float Length(); // 0x1002e440
    void operator/=(float k); // 0x100549d0
};

c_Vector3 LOG_10029940(const c_Vector3 &a, float k); // 0x10029940
void LOG_100e8a60(char *fmt, ...); // 0x100e8a60

struct s_UWpatch {
    ulong m_flags;              // +0x00
    int _04[13];
    c_Vector3 m_v;              // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[33];
    int m_e0;                   // +0xe0
    int m_e4;                   // +0xe4
    int m_e8;                   // +0xe8
    int m_ec;                   // +0xec
    c_Vector3 m_f0;             // +0xf0
    int _fc[16];
    float m_13c;                // +0x13c
    float m_140;                // +0x140
    float m_144;                // +0x144
    int _148[8];
};

static inline float Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

// STUB: LOGS 0x10078610 register and stack slot allocation
float LOG_10078610(s_UWpatch *src, s_UWpatch *dst, float k, int flag)
{
    *dst = *src;
    c_Vector3 p0 = src->m_v;
    c_Vector3 p1, p2;
    c_Vector3 d0, d1, d2;
    float r;
    if (flag) {
        c_Vector3 *n = &src->m_f0;
        p1.x = k * src->m_e1.x + src->m_v.x;
        p1.y = k * src->m_e1.y + src->m_v.y;
        p1.z = k * src->m_e1.z + src->m_v.z;
        p2.x = k * src->m_e2.x + src->m_v.x;
        p2.y = k * src->m_e2.y + src->m_v.y;
        p2.z = k * src->m_e2.z + src->m_v.z;
        p0 = p0.Sub(LOG_10029940(*n, Dot(p0, *n)));
        p1 = p1.Sub(LOG_10029940(*n, Dot(p1, *n)));
        p2 = p2.Sub(LOG_10029940(*n, Dot(p2, *n)));
        d0.x = p2.x - p1.x;
        d0.y = p2.y - p1.y;
        d0.z = p2.z - p1.z;
        d1.x = p0.x - p2.x;
        d1.y = p0.y - p2.y;
        d1.z = p0.z - p2.z;
        d2.x = p1.x - p0.x;
        d2.y = p1.y - p0.y;
        d2.z = p1.z - p0.z;
        c_Vector3 c;
        c.x = p1.x + p0.x + p2.x;
        c.y = p2.y + (p1.y + p0.y);
        c.z = p2.z + (p1.z + p0.z);
        float cx = c.x * (1.0f / 3.0f) - p0.x;
        float cy = c.y * (1.0f / 3.0f) - p0.y;
        float cz = c.z * (1.0f / 3.0f) - p0.z;
        r = (float)sqrt(cx * cx + cz * cz + cy * cy) * 4.0f;
        p1.x = src->m_e1.x + src->m_v.x;
        p1.y = src->m_e1.y + src->m_v.y;
        p1.z = src->m_e1.z + src->m_v.z;
        p2.x = src->m_e2.x + src->m_v.x;
        p2.y = src->m_e2.y + src->m_v.y;
        p2.z = src->m_e2.z + src->m_v.z;
        p0 = p0.Sub(LOG_10029940(*n, Dot(p0, *n)));
        p1 = p1.Sub(LOG_10029940(*n, Dot(p1, *n)));
        p2 = p2.Sub(LOG_10029940(*n, Dot(p2, *n)));
    } else {
        p1 = src->m_v.Add(LOG_10029940(src->m_e1, k));
        p2 = src->m_v.Add(LOG_10029940(src->m_e2, k));
        LOG_100e8a60((char *)&p0, &p1, &p2);
        LOG_100e8a60((char *)&p1, &p2, &p0);
        LOG_100e8a60((char *)&p2, &p0, &p1);
        d0 = p2.Sub(p1);
        d1 = p0.Sub(p2);
        d2 = p1.Sub(p0);
        c_Vector3 c = p0.Add(p1).Add(p2);
        c /= 3.0f;
        c.Dec(p0);
        r = c.Length() * 4.0f;
    }
    dst->m_13c = d0.Length();
    dst->m_140 = d1.Length();
    dst->m_144 = d2.Length();
    dst->m_v = p0;
    dst->m_e1 = p1.Sub(p0);
    dst->m_e2 = p2.Sub(p0);
    if (!flag) {
        dst->m_e1 /= k;
        dst->m_e2 /= k;
    }
    dst->m_e0 = src->m_e0;
    dst->m_e4 = src->m_e4;
    dst->m_e8 = src->m_e8;
    return dst->m_140 * dst->m_144 * dst->m_13c / r;
}

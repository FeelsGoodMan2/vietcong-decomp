// logs.dll: angle a sphere can turn around an axis before it hits a sphere.
#include <math.h>

class c_Vec3 {
public:
    float x, y, z;
    c_Vec3() {}
    c_Vec3 operator-(c_Vec3 b); // 0x10010ec0
    c_Vec3 Cross(c_Vec3 b); // 0x10012930
    float Dot(c_Vec3 b); // 0x10029920
};

struct s_sphere {
    c_Vec3 m_pos;               // +0x00
    float m_r;                  // +0x0c
};

// x projected onto the plane through p with normal n
static __forceinline c_Vec3 Project(const c_Vec3 &x, c_Vec3 p, c_Vec3 n)
{
    float dx = x.x - p.x;
    float dy = x.y - p.y;
    float dz = x.z - p.z;
    float t = (dx * n.x + dz * n.z + dy * n.y) / (n.x * n.x + n.z * n.z + n.y * n.y);
    c_Vec3 r;
    r.x = x.x - n.x * t;
    r.y = x.y - n.y * t;
    r.z = x.z - n.z * t;
    return r;
}

static __forceinline c_Vec3 Sub(const c_Vec3 &a, const c_Vec3 &b)
{
    c_Vec3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// STUB: LOGS 0x100dbe40 complete logic; stack slot reuse and vector temporaries differ
float LOG_100dbe40(c_Vec3 *pos, float a, c_Vec3 *b, c_Vec3 *axis, float len, s_sphere *s, float r,
                   c_Vec3 *p, c_Vec3 *pn)
{
    c_Vec3 h = Project(*b, *pos, *axis);
    c_Vec3 g = Project(s->m_pos, *pos, *axis);
    c_Vec3 d = Sub(g, s->m_pos);
    c_Vec3 e = Sub(*pos, h);
    float rr = a + r;
    float k = rr * rr - (d.z * d.z + d.y * d.y + d.x * d.x);
    if (k < 0.0f)
        return len;
    c_Vec3 m = Sub(*pos, g);
    if (m.z * m.z + m.y * m.y + m.x * m.x <= k) {
        c_Vec3 v = g - h;
        e = e.Cross(*axis);
        if (v.Dot(e) < 0.0f)
            return len;
        return 0.0f;
    }
    c_Vec3 v = g - h;
    if (v.Dot(e.Cross(*axis)) < 0.0f)
        return len;
    float ee = e.Dot(e);
    float vv = v.Dot(v);
    float q = (float)sqrt(vv * ee);
    float ca = (vv + ee - k) / (q + q);
    float cb = v.Dot(e) / q;
    float aa;
    if (ca > -1.0f && ca < 1.0f)
        aa = (float)acos(ca);
    else
        aa = 0.0f;
    float ab = (cb > -1.0f && cb < 1.0f) ? (float)acos(cb) : 0.0f;
    if (ab - len < aa)
        return ab - aa;
    return len;
}

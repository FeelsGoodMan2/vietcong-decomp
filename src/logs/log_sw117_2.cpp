// logs.dll: moving sphere against a face.
#include <windows.h>
#include <string.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    __forceinline c_Vector3() {}
    __forceinline c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    __forceinline c_Vector3 operator+(c_Vector3 b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    __forceinline c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
    __forceinline float Length() const { return (float)sqrt(x * x + y * y + z * z); }
    __forceinline float LengthSq() const { return x * x + y * y + z * z; }
    __forceinline void NormalizeI() { float k = 1.0f / (float)sqrt(x * x + y * y + z * z); x *= k; y *= k; z *= k; }
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
    c_Vector3 Sub(c_Vector3 b); // 0x10010ec0
    c_Vector3 operator-() const; // 0x100298e0
    void Normalize(); // 0x10012990
    void Inc(c_Vector3 b); // 0x100298c0
    float Dot(c_Vector3 b); // 0x10029920
};

typedef unsigned long ulong;

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_plane {
    c_Vector3 m_n;              // +0x00
    float m_d;                  // +0x0c
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    s_plane m_pl;               // +0x24
    int _34[3];
    unsigned short m_x0, m_x1;  // +0x40
    unsigned short m_y0, m_y1;  // +0x44
    unsigned short m_z0, m_z1;  // +0x48
};

int CALC_PointInsideFace(c_Vector3 *p, c_Vector3 *v, c_Vector3 *n); // 0x10028000
void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out); // 0x10028430
unsigned long CALC_InterLineSphere(c_Vector3 &o, c_Vector3 &d, s_sphere *s, float *t); // 0x10027aa0

__forceinline c_Vector3 V_Mul(float k, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = k * a.x;
    r.y = k * a.y;
    r.z = k * a.z;
    return r;
}

// b by value
__forceinline c_Vector3 V_Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

__forceinline c_Vector3 V_CrossR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

__forceinline float V_Dot(const c_Vector3 &a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

__forceinline float V_DotM(const c_Vector3 &a, const c_Vector3 &b)
{
    return b.x * a.x + b.y * a.y + b.z * a.z;
}

__forceinline float V_DotR(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

__forceinline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

int CALC_MovSphereInterLineSeg(c_Vector3 &o, c_Vector3 &d, c_Vector3 &c, c_Vector3 &m, float r, c_Vector3 *pos, float *t, int *end); // 0x10029990
c_Vector3 LOG_10029940(const c_Vector3 &a, float k); // 0x10029940

// the sphere is outside the edge v + u * e of a face with normal n and does not come back
__forceinline int I_OutsideEdge(c_Vector3 *a, c_Vector3 *b, float r, const c_Vector3 &v, const c_Vector3 &e, const c_Vector3 &n)
{
    c_Vector3 w = *a - v;
    c_Vector3 p = w - e * (V_DotR(w, e) / V_DotR(e, e));
    if (V_DotR(V_CrossR(n, e), p) >= 0.0f && V_Dot(p, *b) >= 0.0f && p.LengthSq() >= r * r)
        return 1;
    return 0;
}

__forceinline int I_HitPlane(c_Vector3 *a, c_Vector3 *b, const s_plane &pl, float &t)
{
    float k = V_Dot(*b, pl.m_n);
    if (k == 0.0f)
        return 0;
    t = (pl.m_d - pl.m_n.x * a->x - pl.m_n.y * a->y - pl.m_n.z * a->z) / k;
    return 1;
}

// a: centre, b: movement, r: radius; *t: time, *v: contact point, *k: 1 = inside of the face, 0 = edge or vertex
// STUB: LOGS 0x10028d30 stack slots, plane dot product order, block order after the side loop
int CALC_InterSphereMovCface(c_Vector3 *a, c_Vector3 *b, float r, c_cface *f, float *t, c_Vector3 *v, int *k)
{
    c_Vector3 *n;
    if (V_Dot(f->m_pl.m_n, *b) >= 0.0f)
        goto none;
    n = &f->m_pl.m_n;
    if (I_OutsideEdge(a, b, r, f->m_v[0], f->m_v[1] - f->m_v[0], *n))
        goto none;
    if (I_OutsideEdge(a, b, r, f->m_v[1], f->m_v[2] - f->m_v[1], *n))
        goto none;
    if (I_OutsideEdge(a, b, r, f->m_v[2], f->m_v[0] - f->m_v[2], *n))
        goto none;
    {
    int side[2];
    float tt[2];
    c_Vector3 pt[2];
    s_plane pl;
    float x;
    pl = f->m_pl;
    pl.m_d += r;
    side[0] = 0;
    side[1] = 0;
    float min = -(r / b->Length());
    if (I_HitPlane(a, b, pl, x) && x > min && x <= 1.0f) {
        side[0] = 1;
        pt[0] = *a + V_Mul(x, *b);
        tt[0] = x;
    }
    pl = f->m_pl;
    pl.m_d -= r;
    if (I_HitPlane(a, b, pl, x) && x > min && x <= 1.0f) {
        side[1] = -1;
        pt[1] = *a + V_Mul(x, *b);
        tt[1] = x;
    }

    c_Vector3 dir, nn, pos;
    ulong i;
    float best;
    int end, bestEnd;
    dir = *b;
    dir.NormalizeI();
    // the plane that the movement meets from the front
    for (i = 0; i < 2; i++) {
        int s = side[i];
        if (s) {
            nn = *n;
            if (s == 1)
                nn = -nn;
            c_Vector3 d1, d2;
            d2 = nn;
            d1 = dir;
            d1.Normalize();
            d2.Normalize();
            x = d1.Dot(d2);
            if (x >= 0.0f) {
                if (i != (ulong)-1) {
                    pos = pt[i];
                    pos.Inc(LOG_10029940(nn, r));
                    if (CALC_PointInsideFace(&pos, f->m_v, n)) {
                        *t = tt[i];
                        *v = pos;
                        *k = 1;
                        return 1;
                    }
                }
                break;
            }
        }
    }

    best = 3.40282347e+38f;
    if (CALC_MovSphereInterLineSeg(f->m_v[0], f->m_v[1].Sub(f->m_v[0]), *a, *b, r, &pos, &x, &end) && x < 3.40282347e+38f) {
        *v = pos;
        best = x;
        bestEnd = end;
    }
    if (CALC_MovSphereInterLineSeg(f->m_v[0], f->m_v[2].Sub(f->m_v[0]), *a, *b, r, &pos, &x, &end) && x < best) {
        *v = pos;
        best = x;
        bestEnd = end;
    }
    if (CALC_MovSphereInterLineSeg(f->m_v[2], f->m_v[1].Sub(f->m_v[2]), *a, *b, r, &pos, &x, &end) && x < best) {
        *v = pos;
        best = x;
        bestEnd = end;
    }
    if (!(best < 1.0f))
        goto none;
    if (bestEnd) {
        s_sphere s;
        s.m_pos = *a;
        s.m_r = r;
        switch (CALC_InterLineSphere(*v, -*b, &s, tt)) {
        case 2:
            if (tt[1] < tt[0])
                tt[0] = tt[1];
        case 1:
            best = tt[0];
            break;
        default:
            goto none;
        }
    }
    *t = best;
    *k = 0;
    return 1;
    }
none:
    return 0;
}

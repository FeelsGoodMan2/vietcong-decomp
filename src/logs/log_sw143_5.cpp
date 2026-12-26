// logs.dll: do two triangles of a lightmap page overlap?
#include <math.h>

struct s_LogV3 {
    float x, y, z;
    s_LogV3() {}
};

class c_Vector3 {
public:
    float x, y, z;
};

class c_Vec3 {
public:
    float x, y, z;
    c_Vec3 operator-(c_Vec3 b); // 0x10010ec0
    c_Vec3 Cross(c_Vec3 b); // 0x10012930
};

class c_LogUvPage {
public:
    int Overlap(s_LogV3 *a, s_LogV3 *b, s_LogV3 *c, s_LogV3 *d, s_LogV3 *e, s_LogV3 *f, float eps); // 0x1004cce0
};

int LOG_100d9290(c_Vector3 *in, int n, c_Vector3 *point, c_Vector3 *normal, c_Vector3 *out, int *nOut); // 0x100d9290
int LOG_100da690(c_Vector3 *v, c_Vector3 *n, c_Vector3 *pos, float r, c_Vector3 *hit, c_Vector3 *dir); // 0x100da690

static __forceinline s_LogV3 Sub(const s_LogV3 &a, s_LogV3 b)
{
    s_LogV3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline s_LogV3 Add(const s_LogV3 &a, const s_LogV3 &b)
{
    s_LogV3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline s_LogV3 AddV(s_LogV3 a, const s_LogV3 &b)
{
    s_LogV3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline s_LogV3 Mul(const s_LogV3 &a, float f)
{
    s_LogV3 r;
    r.x = f * a.x;
    r.y = f * a.y;
    r.z = f * a.z;
    return r;
}

static __forceinline s_LogV3 Neg(const s_LogV3 &a)
{
    s_LogV3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}

static __forceinline s_LogV3 Neg2(const s_LogV3 &a)
{
    s_LogV3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = 0.0f;
    return r;
}

static __forceinline float Dot(const s_LogV3 &a, const s_LogV3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static __forceinline float Dot2(const s_LogV3 &a, const s_LogV3 &b) { return a.x * b.x + a.y * b.y; }

// normal of the edge a-b in the plane, eps long, away from c
static __forceinline s_LogV3 EdgeOut(const s_LogV3 &a, const s_LogV3 &b, const s_LogV3 &c, const s_LogV3 &o, float eps)
{
    s_LogV3 n;
    n.x = -(a.y - b.y);
    n.y = a.x - b.x;
    n.z = 0.0f;
    if (Dot2(Sub(c, o), n) > 0.0f)
        n = Neg2(n);
    return Mul(n, eps / (float)sqrt(Dot(n, n)));
}

// a, b, c widened by eps to a hexagon, then d, e, f clipped with it
// STUB: LOGS 0x1004cce0 vector temporaries
int c_LogUvPage::Overlap(s_LogV3 *a, s_LogV3 *b, s_LogV3 *c, s_LogV3 *d, s_LogV3 *e, s_LogV3 *f, float eps)
{
    s_LogV3 v;
    s_LogV3 pt[6];
    s_LogV3 nrm[6];
    s_LogV3 p1[20];
    s_LogV3 p2[20];
    int n1, n2;
    v = EdgeOut(*a, *c, *b, *c, eps);
    pt[0] = Add(v, *a);
    pt[5] = Add(v, *c);
    v = EdgeOut(*b, *a, *c, *a, eps);
    pt[1] = Add(v, *a);
    pt[2] = Add(v, *b);
    v = EdgeOut(*c, *b, *a, *b, eps);
    pt[3] = Add(v, *b);
    pt[4] = Add(v, *c);
    s_LogV3 mid = Mul(AddV(*c, AddV(*b, *a)), 0.33333334f);
    int j = 5;
    for (int i = 0; i < 6; i++) {
        nrm[j].x = -(pt[i].y - pt[j].y);
        nrm[j].y = pt[i].x - pt[j].x;
        nrm[j].z = 0.0f;
        if (Dot(Sub(mid, pt[j]), nrm[j]) > 0.0f)
            nrm[j] = Neg(nrm[j]);
        j = i;
    }
    p1[0] = *d;
    p1[1] = *e;
    p1[2] = *f;
    n1 = 3;
#define CLIP(in, n, k, out, m) LOG_100d9290((c_Vector3 *)in, n, (c_Vector3 *)&pt[k], (c_Vector3 *)&nrm[k], (c_Vector3 *)out, &m)
    CLIP(p1, n1, 0, p2, n2);
    if (n2 > 2) {
        CLIP(p2, n2, 1, p1, n1);
        if (n1 > 2) {
            CLIP(p1, n1, 2, p2, n2);
            if (n2 > 2) {
                CLIP(p2, n2, 3, p1, n1);
                if (n1 > 2) {
                    CLIP(p1, n1, 4, p2, n2);
                    if (n2 > 2) {
                        CLIP(p2, n2, 5, p1, n1);
                        if (n1 > 2)
                            return 1;
                    }
                }
            }
        }
    }
    p1[0] = *d;
    p1[1] = *e;
    p1[2] = *f;
    s_LogV3 e1 = Sub(p1[1], *d);
    c_Vec3 n = (*(c_Vec3 *)&p1[2] - *(c_Vec3 *)d).Cross(*(c_Vec3 *)&e1);
    if (LOG_100da690((c_Vector3 *)p1, (c_Vector3 *)&n, (c_Vector3 *)a, eps, 0, 0))
        return 1;
    if (LOG_100da690((c_Vector3 *)p1, (c_Vector3 *)&n, (c_Vector3 *)b, eps, 0, 0))
        return 1;
    return LOG_100da690((c_Vector3 *)p1, (c_Vector3 *)&n, (c_Vector3 *)c, eps, 0, 0) != 0;
}

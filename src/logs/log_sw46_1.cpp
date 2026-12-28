// logs.dll: vector helpers, small geometry tests and vertex cache reset.
#include <math.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;

    c_Vector3() {}
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
    c_Vector3 operator-() const;
    void Normalize(); // 0x10012990
};

struct c_cface;
struct s_plane;

float LOG_100d8260(c_Vector3 *pos, float r, c_Vector3 *dir, c_cface *f, s_plane *pl, int a, int b); // 0x100d8260
void COL_OCT_GetFaces_Low(c_Vector3 *pos, float r, c_cface **out, unsigned long *n);

struct s_LogLink {
    int m_value;                // +0x00
    s_LogLink *m_next;          // +0x04
};

struct s_GridLevel {
    int _00[13];
    int m_nFree;                // +0x34
    int _38;
    s_LogLink *m_freeLink;      // +0x3c
};

extern struct s_LogLinkPool *g_1018c968;
#define g_1018c968 (*(s_GridLevel **)&g_1018c968)

int LOG_10002310(s_GridLevel *t); // 0x10002310

// FUNCTION: LOGS 0x10001260
int LOG_10001260(s_GridLevel *t)
{
    g_1018c968 = t;
    int r = LOG_10002310(t);
    while (t->m_freeLink) {
        s_LogLink *l = t->m_freeLink;
        t->m_freeLink = l->m_next;
        free(l);
    }
    t->m_nFree = 0;
    return r;
}

// FUNCTION: LOGS 0x10012990
void c_Vector3::Normalize()
{
    float l = (float)sqrt(x * x + y * y + z * z);
    if (l > 0.0f) {
        float k = 1.0f / l;
        x *= k;
        y *= k;
        z *= k;
    }
}

__forceinline c_Vector3 NegV(const c_Vector3 &v)
{
    c_Vector3 r;
    r.x = -v.x;
    r.y = -v.y;
    r.z = -v.z;
    return r;
}

// FUNCTION: LOGS 0x100298e0
c_Vector3 c_Vector3::operator-() const
{
    c_Vector3 r;
    r.x = -x;
    r.y = -y;
    r.z = -z;
    return r;
}

// FUNCTION: LOGS 0x10029940
c_Vector3 LOG_10029940(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = k * a.x;
    r.y = k * a.y;
    r.z = k * a.z;
    return r;
}

// FUNCTION: LOGS 0x10029dc0
c_Vector3 c_Vector3::Add(c_Vector3 b)
{
    c_Vector3 r;
    r.x = b.x + x;
    r.y = b.y + y;
    r.z = b.z + z;
    return r;
}

// FUNCTION: LOGS 0x10074880
int LOG_10074880(c_Vector3 *a, c_Vector3 *b, float r)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    if (x * x + y * y + z * z <= r)
        return 1;
    return 0;
}

static __forceinline bool Near(c_Vector3 *a, c_Vector3 *b, const float &eps)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return x * x + y * y + z * z < eps;
}

#pragma optimize("y", off)
// STUB: LOGS 0x100794c0 original keeps the epsilon in a stack slot, ours is folded
int LOG_100794c0(c_Vector3 *a, c_Vector3 *b)
{
    const float eps = 0.000125f * 0.000125f;
    if (!Near(a, b, eps))
        return 0;
    return 1;
}
#pragma optimize("", on)

// FUNCTION: LOGS 0x100a33c0
int LOG_100a33c0(c_Vector3 *pos, float r, unsigned int max, c_cface **out)
{
    unsigned long n = max;
    COL_OCT_GetFaces_Low(pos, r, out, &n);
    return n;
}

// FUNCTION: LOGS 0x100d8e30
float LOG_100d8e30(c_cface *f, s_plane *pl, c_Vector3 *dir, c_Vector3 *pos, float r, int a, int b)
{
    c_Vector3 v = NegV(*dir);
    return LOG_100d8260(pos, r, &v, f, pl, a, b);
}

// FUNCTION: LOGS 0x100dcae0
bool LOG_100dcae0(c_Vector3 *min1, c_Vector3 *max1, c_Vector3 *min2, c_Vector3 *max2)
{
    if (min1->x <= max2->x && max1->x >= min2->x && min1->y <= max2->y && max1->y >= min2->y && min1->z <= max2->z
        && max1->z >= min2->z)
        return true;
    return false;
}

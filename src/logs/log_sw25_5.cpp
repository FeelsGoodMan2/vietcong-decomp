// logs.dll: uniform grid over a bounding box (cells of LOG_100e....), small 3D arrays.
#include <windows.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

static inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline c_Vector3 operator*(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

static inline c_Vector3 Mid(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = (a.x + b.x) * 0.5f;
    r.y = (a.y + b.y) * 0.5f;
    r.z = (a.z + b.z) * 0.5f;
    return r;
}

static inline void Mul(c_Vector3 &a, float k)
{
    a.x *= k;
    a.y *= k;
    a.z *= k;
}
static inline c_Vector3 AddV(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = b.x + a.x;
    r.y = b.y + a.y;
    r.z = b.z + a.z;
    return r;
}
static inline float Len(const c_Vector3 &a)
{
    return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

struct s_GridBox {
    c_Vector3 m_min;            // +0x00
    c_Vector3 m_max;            // +0x0c
    float m_dist;               // +0x18
};

struct s_Grid {
    float m_size;               // +0x00
    float m_inv;                // +0x04
    float m_half;               // +0x08
    float m_near;               // +0x0c
    float m_far;                // +0x10
    s_GridBox m_box;            // +0x14
    int _30;
    void *m_cells;              // +0x34
    int m_38;                   // +0x38
};

struct s_Array3D {
    int m_x;                    // +0x00
    int m_y;                    // +0x04
    int m_z;                    // +0x08
    int m_xz;                   // +0x0c
    int m_size;                 // +0x10
    char *m_data;               // +0x14
};

extern HANDLE g_110cb9f0;

void *LOG_100e10e0(); // 0x100e10e0
void LOG_100e2040(void *c, int *lo, int *hi, void *data); // 0x100e2040
int LOG_100e2c60(void *c, int *lo, int *hi, int a, int b); // 0x100e2c60
void LOG_100e3840(void *c, int *lo, int *hi, int a); // 0x100e3840
void LOG_100e3b40(void *c); // 0x100e3b40
int LOG_101218b0(s_Grid *g, s_GridBox *b, int *lo, int *hi); // 0x101218b0

// STUB: LOGS 0x10120a80 scale kept on the fpu stack, operand order of the last sum
int LOG_10120a80(c_Vector3 *v, c_Vector3 *a, c_Vector3 *b, float l, float l1, float l2, float lim)
{
    c_Vector3 mid = Mid(*a, *b);
    c_Vector3 d = *v - mid;
    float len = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (l / len < lim) {
        d.x /= len;
        d.y /= len;
        d.z /= len;
        l = l / lim;
        d.x *= l;
        d.y *= l;
        d.z *= l;
        *v = d + mid;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x101218b0
int LOG_101218b0(s_Grid *g, s_GridBox *b, int *lo, int *hi)
{
    if (b->m_min.x < g->m_box.m_max.x && b->m_max.x >= g->m_box.m_min.x &&
        b->m_min.y < g->m_box.m_max.y && b->m_max.y >= g->m_box.m_min.y &&
        b->m_min.z < g->m_box.m_max.z && b->m_max.z >= g->m_box.m_min.z) {
        float x0 = b->m_min.x < g->m_box.m_min.x ? g->m_box.m_min.x : b->m_min.x;
        float x1 = b->m_max.x >= g->m_box.m_max.x ? g->m_box.m_max.x - g->m_half : b->m_max.x;
        float y0 = b->m_min.y < g->m_box.m_min.y ? g->m_box.m_min.y : b->m_min.y;
        float y1 = b->m_max.y >= g->m_box.m_max.y ? g->m_box.m_max.y - g->m_half : b->m_max.y;
        float z0 = b->m_min.z < g->m_box.m_min.z ? g->m_box.m_min.z : b->m_min.z;
        float z1 = b->m_max.z >= g->m_box.m_max.z ? g->m_box.m_max.z - g->m_half : b->m_max.z;
        lo[0] = (int)((x0 - g->m_box.m_min.x) * g->m_inv);
        lo[1] = (int)((y0 - g->m_box.m_min.y) * g->m_inv);
        lo[2] = (int)((z0 - g->m_box.m_min.z) * g->m_inv);
        hi[0] = (int)((x1 - g->m_box.m_min.x) * g->m_inv);
        hi[1] = (int)((y1 - g->m_box.m_min.y) * g->m_inv);
        hi[2] = (int)((z1 - g->m_box.m_min.z) * g->m_inv);
        return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x10121a20
s_Grid *LOG_10121a20(s_GridBox *b, float size, float n, float f)
{
    s_Grid *g = (s_Grid *)malloc(sizeof(s_Grid));
    if (g) {
        if (!(g->m_cells = LOG_100e10e0())) {
            free(g);
            return 0;
        }
        g->m_size = size;
        g->m_inv = 1.0f / size;
        g->m_half = size * 0.5f;
        g->m_near = n;
        g->m_far = f;
        g->m_box = *b;
        g->m_38 = 0;
    }
    return g;
}

// FUNCTION: LOGS 0x10121aa0
int LOG_10121aa0(s_Grid *g, s_GridBox *b, void *data)
{
    int lo[3], hi[3];
    if (b->m_dist - g->m_near < 0.0f || b->m_dist - g->m_far >= 0.0f)
        return 1;
    if (!LOG_101218b0(g, b, lo, hi))
        LOG_100e2040(g->m_cells, lo, hi, data);
    return 0;
}

// FUNCTION: LOGS 0x10121b20
int LOG_10121b20(s_Grid *g, s_GridBox *b, int a, int c)
{
    int lo[3], hi[3];
    if (!LOG_101218b0(g, b, lo, hi))
        return LOG_100e2c60(g->m_cells, lo, hi, a, c);
    return 0;
}

// FUNCTION: LOGS 0x10121b70
int LOG_10121b70(s_Grid *g, s_GridBox *b, int a)
{
    int lo[3], hi[3];
    if (!LOG_101218b0(g, b, lo, hi))
        LOG_100e3840(g->m_cells, lo, hi, a);
    return 0;
}

// FUNCTION: LOGS 0x10121bc0
int LOG_10121bc0(s_Grid *g)
{
    if (g) {
        LOG_100e3b40(g->m_cells);
        free(g);
    }
    return 0;
}

// FUNCTION: LOGS 0x10121be0
s_Array3D *LOG_10121be0(int x, int y, int z)
{
    int n = x * y * z;
    s_Array3D *a = (s_Array3D *)HeapAlloc(g_110cb9f0, 0, n + sizeof(s_Array3D));
    a->m_x = x;
    a->m_y = y;
    a->m_z = z;
    a->m_xz = x * z;
    a->m_size = n;
    a->m_data = (char *)(a + 1);
    return a;
}

// logs.dll: shadow polygon lighting and height map edge rasteriser.
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct c_cface;
struct s_sphere;

struct s_Vert_xyzdif {
    float x, y, z;
    unsigned int dif;
};

struct s_SDWlights {
    int m_n;                    // +0x00
    c_Vector3 m_pos[20];        // +0x04
    float m_r[20];              // +0xf4
    float m_k[20];              // +0x144
    ~s_SDWlights() {}
};

struct s_point {
    int x, y;
};

class c_Matrix {
public:
    float m[16];
};

int LOG_100f7810(c_Vector3 *p, int max, s_SDWlights *o); // 0x100f7810
int LOG_100f85c0(c_cface *f, int n, s_sphere *s, c_Vector3 *p, float r, float k, float a, float b, float c, s_Vert_xyzdif *out, int max); // 0x100f85c0
void LOG_10077760(s_point *a, s_point *b, int base, int *buf, int maxSide); // 0x10077760

// FUNCTION: LOGS 0x100f95f0
int LOG_100f95f0(c_cface *f, int n, s_sphere *s, float a, float b, float c, int k, s_Vert_xyzdif *out, int max)
{
    static s_SDWlights lights;
    int total = 0;
    if (k < 20)
        LOG_100f7810((c_Vector3 *)s, k, &lights);
    else
        LOG_100f7810((c_Vector3 *)s, 20, &lights);
    if (lights.m_n > 0) {
        for (int i = 0; i < lights.m_n; i++) {
            total += LOG_100f85c0(f, n, s, &lights.m_pos[i], lights.m_r[i], lights.m_k[i], a, b, c, &out[total], max - total);
            if (total >= max)
                break;
        }
    }
    lights.m_n = 0;
    return total;
}

static inline void LOG_EdgeStore(int *p, int x, int maxSide)
{
    if (maxSide) {
        if (x > *p)
            *p = x;
    } else {
        if (x < *p || *p < 0)
            *p = x;
    }
}

// STUB: LOGS 0x10077840 load order of the two points
void LOG_10077840(s_point *a, s_point *b, int base, int *buf, int maxSide)
{
    int ax = a->x, ay = a->y, bx = b->x, by = b->y;
    if (abs(ax - bx) > abs(ay - by)) {
        LOG_10077760(a, b, base, buf, maxSide);
        return;
    }
    int x, y, x1, y1;
    if (ay < by) {
        x = ax;
        y = ay;
        x1 = bx;
        y1 = by;
    } else {
        x = bx;
        y = by;
        x1 = ax;
        y1 = ay;
    }
    int dx = x1 - x;
    int dy = y1 - y;
    int sx;
    if (dx < 0) {
        sx = -1;
        dx = -dx;
    } else {
        sx = 1;
    }
    int *p = &buf[y - base];
    int d = 2 * dx - dy;
    for (int n = dy + 1; n; n--) {
        LOG_EdgeStore(p, x, maxSide);
        while (d >= 0) {
            LOG_EdgeStore(p, x, maxSide);
            x += sx;
            d -= 2 * dy;
            if (!(2 * dy))
                break;
        }
        d += 2 * dx;
        p++;
    }
}

// STUB: LOGS 0x1010a500 fpu stack scheduling of the rotation matrix
void LOG_1010a500(c_Matrix *out, const c_Vector3 *axis, float angle)
{
    float co = (float)cos(-angle);
    memset(out, 0, sizeof(c_Matrix));
    out->m[0] = out->m[5] = out->m[10] = out->m[15] = 1.0f;
    float si = (float)sin(-angle);
    float t = 1.0f - co;
    float x = axis->x;
    float y = axis->y;
    float z = axis->z;
    out->m[15] = 1.0f;
    out->m[0] = x * x * t + co;
    out->m[1] = y * x * t + z * si;
    out->m[2] = z * x * t - y * si;
    out->m[4] = y * x * t - z * si;
    out->m[5] = y * y * t + co;
    out->m[6] = z * y * t + x * si;
    out->m[8] = z * x * t + y * si;
    out->m[9] = z * y * t - x * si;
    out->m[10] = z * z * t + co;
}

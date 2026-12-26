// logs.dll: height map of the collision octree: bilinear height and segment walk.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_ZCell;
struct s_Zmap {
    float m_x0, m_x1, m_y0, m_y1; // +0x00
    float m_10, m_14;           // +0x10
    float m_cell;               // +0x18
    float m_step;               // +0x1c
    int m_w;                    // +0x20
    int m_h;                    // +0x24
    int m_n;                    // +0x28
    s_ZCell **m_cells;          // +0x2c
};

class c_COM_FaceOctTree {
public:
    s_Zmap *GetZ(); // 0x1003c760
};
extern c_COM_FaceOctTree *g_10338c8c;

int LOG_10033990(s_Zmap *z, int cx, int cy, int x, int y, float *out); // 0x10033990
float LOG_10033e70(s_Zmap *z, float x, float y, c_Vector3 *a, c_Vector3 *b); // 0x10033e70
int LOG_10033780(s_Zmap *z, float x, float y, float *out);

static inline int ZMAP_Floor(float f)
{
    return (int)(f < 0.0f ? f - 1.0f : f);
}

static inline int ZMAP_Ground(float x, float y, float *out)
{
    if (g_10338c8c && g_10338c8c->GetZ())
        return LOG_10033780(g_10338c8c->GetZ(), x, y, out);
    return 0;
}

// STUB: LOGS 0x10033780 register choice (ix/cy swapped) and one stack slot
int LOG_10033780(s_Zmap *z, float x, float y, float *out)
{
    if (out && x >= z->m_x0 && x < z->m_x1 && y >= z->m_y0 && y < z->m_y1) {
        x -= z->m_x0;
        y -= z->m_y0;
        int ix = ZMAP_Floor(x / z->m_cell);
        int iy = ZMAP_Floor(y / z->m_cell);
        x -= ix * z->m_cell;
        y -= iy * z->m_cell;
        int cx = ZMAP_Floor(x / z->m_step);
        int cy = ZMAP_Floor(y / z->m_step);
        float fx = (x - cx * z->m_step) / z->m_step;
        float fy = (y - cy * z->m_step) / z->m_step;
        float h00, h10, h11, h01;
        if (LOG_10033990(z, ix, iy, cx, cy, &h00) && LOG_10033990(z, ix, iy, cx + 1, cy, &h10)
            && LOG_10033990(z, ix, iy, cx + 1, cy + 1, &h11) && LOG_10033990(z, ix, iy, cx, cy + 1, &h01)) {
            *out = (1.0f - fx - fy + fx * fy) * h00 + (fy - fx * fy) * h01 + (fx - fx * fy) * h10 + fx * fy * h11;
            return 1;
        }
    }
    return 0;
}

// STUB: LOGS 0x100342c0 complete; x87 stack use and slot order of the step set-up
float LOG_100342c0(s_Zmap *z, c_Vector3 *a, c_Vector3 *b)
{
    float h;
    if (!ZMAP_Ground(a->x, a->y, &h))
        return 0.0f;

    c_Vector3 va = *a;
    c_Vector3 vb = *b;
    va.x -= z->m_x0;
    va.y -= z->m_y0;
    vb.x -= z->m_x0;
    vb.y -= z->m_y0;
    va.x /= z->m_step;
    va.y /= z->m_step;
    vb.x /= z->m_step;
    vb.y /= z->m_step;

    int ix = ZMAP_Floor(va.x);
    int iy = ZMAP_Floor(va.y);
    int jx = ZMAP_Floor(vb.x);
    int jy = ZMAP_Floor(vb.y);
    float dx = vb.x - va.x;
    float dy = vb.y - va.y;
    float tdx = (dx == 0.0f) ? 1e20f : 1.0f / (dx < 0.0f ? -dx : dx);
    float tdy = (dy == 0.0f) ? 1e20f : 1.0f / (dy < 0.0f ? -dy : dy);
    int sx = (dx < 0.0f) ? -1 : 1;
    int sy = (dy < 0.0f) ? -1 : 1;
    float tx = (dx == 0.0f) ? 1e20f : ((sx > 0 ? ix + 1 : ix) - va.x) / dx;
    float ty = (dy == 0.0f) ? 1e20f : ((sy > 0 ? iy + 1 : iy) - va.y) / dy;

    for (;;) {
        if (ix == jx && iy == jy)
            return 1.0f;
        h = LOG_10033e70(z, (float)ix, (float)iy, &va, &vb);
        if (h < 1.0f)
            return h;
        if (tx < ty) {
            ty -= tx;
            ix += sx;
            tx = tdx;
        } else {
            tx -= ty;
            iy += sy;
            ty = tdy;
        }
    }
}

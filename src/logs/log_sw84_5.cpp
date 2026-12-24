// logs.dll: height map walk, can one go straight from a to b without a step higher than r.
#include <math.h>

struct c_Vector2 {
    float x, y;
};

struct s_Zmap {
    float m_x0, m_x1, m_y0, m_y1; // +0x00
    float m_10, m_14;           // +0x10
    float m_cell;               // +0x18
    float m_step;               // +0x1c
    int m_w;                    // +0x20
    int m_h;                    // +0x24
    int m_n;                    // +0x28
};

class c_COM_FaceOctTree {
public:
    s_Zmap *GetZ(); // 0x1003c760
};
extern c_COM_FaceOctTree *g_10338c8c;

int LOG_10033780(s_Zmap *z, float x, float y, float *out); // 0x10033780
int LOG_10033990(s_Zmap *z, int cx, int cy, int x, int y, float *out); // 0x10033990

static inline int GetHeight(c_Vector2 p, float *out)
{
    if (!g_10338c8c || !g_10338c8c->GetZ())
        return 0;
    return LOG_10033780(g_10338c8c->GetZ(), p.x, p.y, out);
}

static inline int Floor(float f)
{
    if (f < 0.0f)
        f -= 1.0f;
    return (int)f;
}

// STUB: LOGS 0x10033a30 complete logic (emutest OK 55/56); register and slot allocation
int LOG_10033a30(s_Zmap *z, c_Vector2 *a, c_Vector2 *b, float r)
{
    float h0, h1;
    if (!GetHeight(*a, &h0))
        return 0;
    if (!GetHeight(*b, &h1))
        return 0;
    float ex = a->x - b->x;
    float ey = a->y - b->y;
    float h = h0;
    if (ey * ey + ex * ex < 0.09f)
        return 1;
    c_Vector2 pa = *a;
    c_Vector2 pb = *b;
    pa.x -= z->m_x0;
    pa.y -= z->m_y0;
    pb.x -= z->m_x0;
    pb.y -= z->m_y0;
    float ax = pa.x / z->m_step;
    float ay = pa.y / z->m_step;
    float bx = pb.x / z->m_step;
    float by = pb.y / z->m_step;
    int ix = Floor(ax);
    int iy = Floor(ay);
    int ixe = Floor(bx);
    int iye = Floor(by);
    float dx = bx - ax;
    float dy = by - ay;
    float tdx = dx == 0.0f ? 1e20f : 1.0f / (dx < 0.0f ? -dx : dx);
    float tdy = dy == 0.0f ? 1e20f : 1.0f / (dy < 0.0f ? -dy : dy);
    int sx = dx < 0.0f ? -1 : 1;
    int sy = dy < 0.0f ? -1 : 1;
    float tx = dx == 0.0f ? 1e20f : ((float)(sx > 0 ? ix + 1 : ix) - ax) / dx;
    float ty = dy == 0.0f ? 1e20f : ((float)(sy > 0 ? iy + 1 : iy) - ay) / dy;
    int first = 1;
    while (ix != ixe || iy != iye) {
        if (!first) {
            int n = z->m_n;
            if (!LOG_10033990(z, ix / n, iy / n, ix % n, iy % n, &h))
                return 0;
            if (r < (float)fabs(h - h0))
                return 0;
            h0 = h;
        } else {
            first = 0;
        }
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
    if (r < (float)fabs(h - h1))
        return 0;
    return 1;
}

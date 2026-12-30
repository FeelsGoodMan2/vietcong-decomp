// logs.dll: clips a segment in texture space against the unit square.
#include <math.h>

struct c_Vector2 {
    float x, y;
};

struct s_ClipPoint {
    float x, y, t;
};

struct s_Clip01 {
    c_Vector2 *m_0;             // +0x00
    c_Vector2 *m_4;             // +0x04
    int m_n;                    // +0x08
    s_ClipPoint m_pt[2];        // +0x0c

    inline void Add(float x, float y, float t)
    {
        m_pt[m_n].x = x;
        m_pt[m_n].y = y;
        m_pt[m_n].t = t;
        m_n++;
    }
};

// FUNCTION: LOGS 0x1002a030
void LOG_1002a030(s_Clip01 *c)
{
    c->m_n = 0;
    float px = c->m_0->x;
    float py = c->m_0->y;
    float dx = c->m_4->x - px;
    float dy = c->m_4->y - py;
    float t, n;
    if ((float)fabs(dx) < 0.00001f) {
        if (px > 0.0f && px < 1.0f) {
            n = -py;
            t = n / dy;
            if (t >= 0.0f && t <= 1.0f)
                c->Add(px, 0.0f, t);
            t = (1.0f - py) / dy;
            if (t >= 0.0f && t <= 1.0f)
                c->Add(px, 1.0f, t);
        }
    } else if ((float)fabs(dy) < 0.00001f) {
        if (py > 0.0f && py < 1.0f) {
            n = -px;
            t = n / dx;
            if (t >= 0.0f && t <= 1.0f)
                c->Add(0.0f, py, t);
            t = (1.0f - px) / dx;
            if (t >= 0.0f && t <= 1.0f)
                c->Add(1.0f, py, t);
        }
    } else {
        n = -px;
        float y0 = n * dy / dx + py;
        if (y0 >= 0.0f && y0 <= 1.0f) {
            t = (y0 - py) / dy;
            if (t > 0.0f && t < 1.0f)
                c->Add(t * dx + px, t * dy + py, t);
        }
        float y1 = (1.0f - px) * dy / dx + py;
        if (y1 >= 0.0f && y1 <= 1.0f) {
            t = (y1 - py) / dy;
            if (t > 0.0f && t < 1.0f)
                c->Add(t * dx + px, t * dy + py, t);
        }
        n = -py;
        float x0 = n * dx / dy + px;
        if (x0 >= 0.0f && x0 <= 1.0f) {
            t = (x0 - px) / dx;
            if (t > 0.0f && t < 1.0f)
                c->Add(t * dx + px, t * dy + py, t);
        }
        float x1 = (1.0f - py) * dx / dy + px;
        if (x1 >= 0.0f && x1 <= 1.0f) {
            t = (x1 - px) / dx;
            if (t > 0.0f && t < 1.0f)
                c->Add(t * dx + px, t * dy + py, t);
        }
        if (c->m_n == 2 && c->m_pt[0].t > c->m_pt[1].t) {
            s_ClipPoint tmp = c->m_pt[0];
            c->m_pt[0] = c->m_pt[1];
            c->m_pt[1] = tmp;
        }
    }
}

// logs.dll: loose grid of sized cells (one B-tree per cell size) used to look objects up by bounding box.
#include <windows.h>
#include <stdlib.h>

struct s_Bound {
    float m_x0, m_x1;
    float m_y0, m_y1;
    float m_z0, m_z1;
};

struct s_GridLevel {
    int m_tree[16];             // +0x00
    float m_size;               // +0x40
    float m_inv;                // +0x44
};

struct s_Grid {
    int m_n;                    // +0x00
    float *m_limits;            // +0x04
    s_GridLevel *m_levels;      // +0x08
};

typedef int (*BCMP)(void *a, void *b);

int LOG_10001000(s_GridLevel *t, int order, int keySize, BCMP cmp, int maxFree); // 0x10001000
int LOG_10001220(s_GridLevel *t, void *key, void *v); // 0x10001220
int LOG_10001240(s_GridLevel *t, void *key, void *v); // 0x10001240
int LOG_10001260(s_GridLevel *t); // 0x10001260
int LOG_1013e220(s_GridLevel *l, float size); // 0x1013e220
int LOG_1013e270(int *a, int *b); // 0x1013e270
int LOG_1013e570(s_GridLevel *l); // 0x1013e570
int LOG_1013e2c0(s_GridLevel *l, s_Bound *b, void *v); // 0x1013e2c0
int LOG_1013e410(s_GridLevel *l, s_Bound *b, void *v); // 0x1013e410

// FUNCTION: LOGS 0x1013dfc0
int LOG_1013dfc0(s_Grid *g, int n, float *sizes, float *limits)
{
    if (n < 1)
        return -1;
    g->m_n = n;
    g->m_limits = (float *)malloc(n * sizeof(float));
    if (!g->m_limits)
        return -2;
    g->m_levels = (s_GridLevel *)malloc(g->m_n * sizeof(s_GridLevel));
    if (!g->m_levels) {
        free(g->m_limits);
        g->m_limits = 0;
        return -2;
    }
    while (n > 0) {
        n--;
        g->m_limits[n] = limits[n];
        if (LOG_1013e220(&g->m_levels[n], sizes[n])) {
            free(g->m_limits);
            g->m_limits = 0;
            n++;
            while (g->m_n > n) {
                g->m_n--;
                LOG_1013e570(&g->m_levels[g->m_n]);
            }
            free(g->m_levels);
            g->m_levels = 0;
            return -3;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1013e0d0
int LOG_1013e0d0(s_Grid *g, s_Bound *b, void *v)
{
    float dx = b->m_x1 - b->m_x0;
    float dy = b->m_y1 - b->m_y0;
    float d = b->m_z1 - b->m_z0;
    if (dx > dy) {
        if (dx > d)
            d = dx;
    } else {
        if (dy > d)
            d = dy;
    }
    int i;
    for (i = 0; i < g->m_n; i++) {
        if (!(d > g->m_limits[i]))
            break;
    }
    if (i == g->m_n)
        i--;
    return LOG_1013e2c0(&g->m_levels[i], b, v);
}

// FUNCTION: LOGS 0x1013e170
int LOG_1013e170(s_Grid *g, s_Bound *b, void *v)
{
    for (int i = 0; i < g->m_n; i++) {
        if (LOG_1013e410(&g->m_levels[i], b, v))
            return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1013e1c0
int LOG_1013e1c0(s_Grid *g)
{
    if (g->m_limits) {
        free(g->m_limits);
        g->m_limits = 0;
    }
    if (g->m_levels) {
        while (g->m_n > 0) {
            g->m_n--;
            LOG_1013e570(&g->m_levels[g->m_n]);
        }
        free(g->m_levels);
        g->m_levels = 0;
    }
    return 0;
}

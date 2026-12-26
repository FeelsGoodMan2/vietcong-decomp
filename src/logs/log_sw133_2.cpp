// logs.dll: depth buffer test, a triangle cut into clipped horizontal spans.
#include <string.h>

typedef unsigned int uint;

struct s_ChkVert {
    int x, y, z;
};

struct s_ChkTri {
    s_ChkVert m_v[3];
};

struct s_ChkSpan {
    int x0, x1;                 // +0x00
    int y;                      // +0x08
    int r;                      // +0x0c
    int z0, z1;                 // +0x10
    int cl, cr;                 // +0x18
};

extern s_ChkSpan *g_10ff8a80[128];
extern int g_10ff8c80;          // last column
extern int g_10ff8c84;          // last row
extern uint g_10ff8c88;         // spans used
extern s_ChkSpan g_10ff8ca8[];

// inline assembly in the original
static inline void Swap(s_ChkVert *&a, s_ChkVert *&b)
{
    s_ChkVert *t = a;
    a = b;
    b = t;
}

#pragma optimize("y", off)
// STUB: LOGS 0x10121c30 vertex swaps are inline assembly in the original, so the vertex pointers have memory homes and the span count is reloaded
int LOG_10121c30(s_ChkTri *p)
{
    s_ChkTri v;
    s_ChkVert *a, *b, *c;
    s_ChkSpan *s;
    g_10ff8c88 = 0;
    v = *p;
    a = &v.m_v[0];
    b = &v.m_v[1];
    c = &v.m_v[2];
    if (a->y > c->y) {
        Swap(a, c);
    }
    if (a->y > b->y) {
        Swap(a, b);
    }
    if (b->y > c->y) {
        Swap(b, c);
    }
    if (a->y > g_10ff8c84 || c->y < 0)
        return 0;
    if (a->x < 0 && c->x < 0 && b->x < 0)
        return 0;
    if (a->x > g_10ff8c80 && c->x > g_10ff8c80 && b->x > g_10ff8c80)
        return 0;

    int dyac = a->y - c->y;
    int dyab = a->y - b->y;
    int dybc = b->y - c->y;
    int dzac = a->z - c->z;
    int dxac = a->x - c->x;

    // the three corners
    if (dyac == 0) {
        g_10ff8ca8[g_10ff8c88].x0 = a->x;
        g_10ff8ca8[g_10ff8c88].x1 = c->x;
        g_10ff8ca8[g_10ff8c88].z0 = a->z;
        g_10ff8ca8[g_10ff8c88].z1 = c->z;
    } else {
        g_10ff8ca8[g_10ff8c88].x0 = a->x;
        g_10ff8ca8[g_10ff8c88].x1 = a->x;
        g_10ff8ca8[g_10ff8c88].z0 = a->z;
        g_10ff8ca8[g_10ff8c88].z1 = a->z;
    }
    g_10ff8ca8[g_10ff8c88].y = a->y;
    g_10ff8c88++;
    if ((b->x >= 0 && b->x <= g_10ff8c80) || a->y == b->y) {
        g_10ff8ca8[g_10ff8c88].x0 = b->x;
        g_10ff8ca8[g_10ff8c88].z0 = b->z;
        if (a->y == c->y) {
            g_10ff8ca8[g_10ff8c88].x1 = c->x;
            g_10ff8ca8[g_10ff8c88].z1 = c->z;
        } else {
            g_10ff8ca8[g_10ff8c88].x1 = a->x - dxac * dyab / dyac;
            g_10ff8ca8[g_10ff8c88].z1 = (int)((float)a->z - (float)dyab * (float)dzac / (float)dyac);
        }
        g_10ff8ca8[g_10ff8c88].y = b->y;
        g_10ff8c88++;
    }
    if (b->y == c->y) {
        g_10ff8ca8[g_10ff8c88].x0 = b->x;
        g_10ff8ca8[g_10ff8c88].x1 = c->x;
        g_10ff8ca8[g_10ff8c88].z0 = b->z;
        g_10ff8ca8[g_10ff8c88].z1 = c->z;
    } else {
        g_10ff8ca8[g_10ff8c88].x0 = c->x;
        g_10ff8ca8[g_10ff8c88].x1 = c->x;
        g_10ff8ca8[g_10ff8c88].z0 = c->z;
        g_10ff8ca8[g_10ff8c88].z1 = c->z;
    }
    g_10ff8ca8[g_10ff8c88].y = c->y;
    g_10ff8c88++;

    // first row
    if (a->y < 0) {
        int x0, z0;
        int x1 = (c->x - a->x) * a->y / dyac + a->x;
        int z1 = (int)((float)a->z - (float)dzac * (float)a->y / (float)dyac);
        if (b->y < 0) {
            x0 = (c->x - b->x) * b->y / dybc + b->x;
            z0 = (int)((float)(c->z - b->z) * (float)b->y / (float)dybc + (float)b->z);
        } else {
            x0 = (b->x - a->x) * a->y / dyab + a->x;
            z0 = (int)((float)(b->z - a->z) * (float)a->y / (float)dyab + (float)a->z);
        }
        g_10ff8ca8[g_10ff8c88].x0 = x0;
        g_10ff8ca8[g_10ff8c88].x1 = x1;
        g_10ff8ca8[g_10ff8c88].z0 = z0;
        g_10ff8ca8[g_10ff8c88].z1 = z1;
        g_10ff8ca8[g_10ff8c88].y = 0;
        g_10ff8c88++;
    }

    // edges crossing the first column
    if ((a->x < 0 && b->x >= 0) || (a->x >= 0 && b->x < 0)) {
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = 0;
        if (b->y == a->y) {
            s->z0 = (b->z - a->z) * a->x / (a->x - b->x) + a->z;
            s->x1 = b->x;
            s->z1 = b->z;
            s->y = a->y;
        } else {
            int y = (b->y - a->y) * a->x / (a->x - b->x) + a->y;
            s->z0 = (b->z - a->z) * a->x / (a->x - b->x) + a->z;
            s->x1 = a->x - (a->y - y) * dxac / dyac;
            s->z1 = a->z - (a->y - y) * dzac / dyac;
            s->y = y;
        }
        g_10ff8c88++;
    }
    if (a->y != c->y && ((a->x < 0 && c->x >= 0) || (a->x >= 0 && c->x < 0))) {
        int y = (c->y - a->y) * a->x / dxac + a->y;
        int z = (c->z - a->z) * a->x / dxac + a->z;
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = 0;
        s->z0 = z;
        s->y = y;
        if (y <= b->y) {
            if (a->y == b->y) {
                s->x1 = b->x;
                s->z1 = b->z;
            } else {
                s->x1 = a->x - (a->y - y) * (a->x - b->x) / dyab;
                s->z1 = a->z - (a->z - b->z) * (a->y - y) / dyab;
            }
        } else {
            s->x1 = b->x - (b->x - c->x) * (b->y - y) / dybc;
            s->z1 = b->z - (b->z - c->z) * (b->y - y) / dybc;
        }
        g_10ff8c88++;
    }
    if (b->y != c->y && ((b->x < 0 && c->x >= 0) || (b->x >= 0 && c->x < 0))) {
        int y = (c->y - b->y) * b->x / (b->x - c->x) + b->y;
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = 0;
        s->z0 = (c->z - b->z) * b->x / (b->x - c->x) + b->z;
        s->y = y;
        s->x1 = a->x - (a->y - y) * dxac / dyac;
        s->z1 = a->z - (a->y - y) * dzac / dyac;
        g_10ff8c88++;
    }

    // edges crossing the last column
    if (a->y != b->y && ((a->x > g_10ff8c80 && b->x <= g_10ff8c80) || (a->x <= g_10ff8c80 && b->x > g_10ff8c80))) {
        int y = (a->x - g_10ff8c80) * (b->y - a->y) / (a->x - b->x) + a->y;
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = g_10ff8c80;
        s->z0 = (b->z - a->z) * (a->x - g_10ff8c80) / (a->x - b->x) + a->z;
        s->y = y;
        s->x1 = a->x - (a->y - y) * dxac / dyac;
        s->z1 = a->z - (a->y - y) * dzac / dyac;
        g_10ff8c88++;
    }
    if (c->y != b->y && ((b->x > g_10ff8c80 && c->x <= g_10ff8c80) || (b->x <= g_10ff8c80 && c->x > g_10ff8c80))) {
        int y = (b->x - g_10ff8c80) * (c->y - b->y) / (b->x - c->x) + b->y;
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = g_10ff8c80;
        s->z0 = (b->x - g_10ff8c80) * (c->z - b->z) / (b->x - c->x) + b->z;
        s->y = y;
        s->x1 = a->x - (a->y - y) * dxac / dyac;
        s->z1 = a->z - (a->y - y) * dzac / dyac;
        g_10ff8c88++;
    }
    if (a->y != c->y && ((a->x > g_10ff8c80 && c->x <= g_10ff8c80) || (a->x <= g_10ff8c80 && c->x > g_10ff8c80))) {
        int y = (a->x - g_10ff8c80) * (c->y - a->y) / dxac + a->y;
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = g_10ff8c80;
        s->z0 = (a->x - g_10ff8c80) * (c->z - a->z) / dxac + a->z;
        s->y = y;
        if (y <= b->y) {
            if (a->y == b->y) {
                s->x1 = b->x;
                s->z1 = b->z;
            } else {
                s->x1 = a->x - (a->y - y) * (a->x - b->x) / dyab;
                s->z1 = a->z - (a->z - b->z) * (a->y - y) / dyab;
            }
        } else {
            s->x1 = b->x - (b->x - c->x) * (b->y - y) / dybc;
            s->z1 = b->z - (b->z - c->z) * (b->y - y) / dybc;
        }
        g_10ff8c88++;
    }

    // last row
    if (c->y > g_10ff8c84) {
        int x0, z0;
        int d = a->y - g_10ff8c84;
        int x1 = (c->x - a->x) * d / dyac + a->x;
        int z1 = (c->z - a->z) * d / dyac + a->z;
        if (b->y > g_10ff8c84) {
            x0 = a->x - (a->x - b->x) * d / dyab;
            z0 = (int)((float)a->z - (float)(a->z - b->z) * (float)d / (float)dyab);
        } else {
            d = b->y - g_10ff8c84;
            x0 = (c->x - b->x) * d / dybc + b->x;
            z0 = (int)((float)(c->z - b->z) * (float)d / (float)dybc + (float)b->z);
        }
        g_10ff8ca8[g_10ff8c88].x0 = x0;
        g_10ff8ca8[g_10ff8c88].z0 = z0;
        g_10ff8ca8[g_10ff8c88].x1 = x1;
        g_10ff8ca8[g_10ff8c88].z1 = z1;
        g_10ff8ca8[g_10ff8c88].y = g_10ff8c84;
        g_10ff8c88++;
    }

    uint n = g_10ff8c88;
    uint last = n - 1;
    uint i;
    if (n <= 1)
        return 0;
    for (i = 0; i < g_10ff8c88; i++)
        g_10ff8a80[i] = &g_10ff8ca8[i];

    // sort by row, clip the columns
    for (i = 0; i <= last; i++) {
        if (i < last) {
            for (uint j = i + 1; j < g_10ff8c88; j++) {
                if (g_10ff8a80[i]->y > g_10ff8a80[j]->y) {
                    s = g_10ff8a80[i];
                    g_10ff8a80[i] = g_10ff8a80[j];
                    g_10ff8a80[j] = s;
                }
            }
        }
        if (g_10ff8a80[i]->y >= 0 && g_10ff8a80[i]->y <= g_10ff8c84) {
            if (g_10ff8a80[i]->x1 < g_10ff8a80[i]->x0) {
                int k = g_10ff8a80[i]->x0;
                g_10ff8a80[i]->x0 = g_10ff8a80[i]->x1;
                g_10ff8a80[i]->x1 = k;
                k = g_10ff8a80[i]->z0;
                g_10ff8a80[i]->z0 = g_10ff8a80[i]->z1;
                g_10ff8a80[i]->z1 = k;
            }
            if (g_10ff8a80[i]->x1 >= 0 && g_10ff8a80[i]->x0 <= g_10ff8c80) {
                if (g_10ff8a80[i]->x0 < 0) {
                    g_10ff8a80[i]->z0 = g_10ff8a80[i]->z0 - (g_10ff8a80[i]->z1 - g_10ff8a80[i]->z0) * g_10ff8a80[i]->x0 / (g_10ff8a80[i]->x1 - g_10ff8a80[i]->x0);
                    g_10ff8a80[i]->x0 = 0;
                }
                if (g_10ff8a80[i]->x1 > g_10ff8c80) {
                    g_10ff8a80[i]->z1 = g_10ff8a80[i]->z1 - (g_10ff8a80[i]->z1 - g_10ff8a80[i]->z0) * (g_10ff8a80[i]->x1 - g_10ff8c80) / (g_10ff8a80[i]->x1 - g_10ff8a80[i]->x0);
                    g_10ff8a80[i]->x1 = g_10ff8c80;
                }
            } else
                g_10ff8a80[i] = 0;
        } else
            g_10ff8a80[i] = 0;
    }

    // drop the empty ones
    i = 0;
    while (i < n) {
        if (g_10ff8a80[i] == 0) {
            memcpy(&g_10ff8a80[i], &g_10ff8a80[i + 1], (g_10ff8c88 - i) * 4);
            n--;
        } else
            i++;
    }
    if (n < 2)
        return 0;

    // one span per row, no span in the middle of a straight part
    i = 0;
    while (i < n - 1) {
        if (g_10ff8a80[i]->y == g_10ff8a80[i + 1]->y) {
            if (g_10ff8a80[i]->x1 - g_10ff8a80[i]->x0 < g_10ff8a80[i + 1]->x1 - g_10ff8a80[i + 1]->x0) {
                memcpy(&g_10ff8a80[i], &g_10ff8a80[i + 1], (g_10ff8c88 - i) * 4);
            } else {
                if (i < n - 2)
                    memcpy(&g_10ff8a80[i + 1], &g_10ff8a80[i + 2], (g_10ff8c88 - i) * 4);
            }
            n--;
        } else if (&g_10ff8a80[i] > g_10ff8a80) {
            if (g_10ff8a80[i]->x0 == g_10ff8a80[i - 1]->x0 && g_10ff8a80[i]->x0 == g_10ff8a80[i + 1]->x0 && g_10ff8a80[i]->x1 == g_10ff8a80[i - 1]->x1
                && g_10ff8a80[i]->x1 == g_10ff8a80[i + 1]->x1) {
                memcpy(&g_10ff8a80[i], &g_10ff8a80[i + 1], (g_10ff8c88 - i) * 4);
                n--;
            } else
                i++;
        } else
            i++;
    }
    return n - 1;
}

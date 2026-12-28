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

// STUB: LOGS 0x10121c30 asm vertex swaps written; stack slots differ
int LOG_10121c30(s_ChkTri *p)
{
    s_ChkTri v;
    s_ChkVert *va, *vb, *vc;
    s_ChkSpan *s;
    g_10ff8c88 = 0;
    v = *p;
    va = &v.m_v[0];
    vb = &v.m_v[1];
    vc = &v.m_v[2];
    if (va->y > vc->y) {
        __asm {
            mov eax, va
            mov ebx, vc
            mov vc, eax
            mov va, ebx
        }
    }
    if (va->y > vb->y) {
        __asm {
            mov eax, va
            mov ebx, vb
            mov vb, eax
            mov va, ebx
        }
    }
    if (vb->y > vc->y) {
        __asm {
            mov eax, vb
            mov ebx, vc
            mov vc, eax
            mov vb, ebx
        }
    }
    if (va->y > g_10ff8c84 || vc->y < 0)
        return 0;
    if (va->x < 0 && vc->x < 0 && vb->x < 0)
        return 0;
    if (va->x > g_10ff8c80 && vc->x > g_10ff8c80 && vb->x > g_10ff8c80)
        return 0;

    int dyac = va->y - vc->y;
    int dyab = va->y - vb->y;
    int dybc = vb->y - vc->y;
    int dzac = va->z - vc->z;
    int dxac = va->x - vc->x;

    // the three corners
    if (dyac == 0) {
        g_10ff8ca8[g_10ff8c88].x0 = va->x;
        g_10ff8ca8[g_10ff8c88].x1 = vc->x;
        g_10ff8ca8[g_10ff8c88].z0 = va->z;
        g_10ff8ca8[g_10ff8c88].z1 = vc->z;
    } else {
        g_10ff8ca8[g_10ff8c88].x0 = va->x;
        g_10ff8ca8[g_10ff8c88].x1 = va->x;
        g_10ff8ca8[g_10ff8c88].z0 = va->z;
        g_10ff8ca8[g_10ff8c88].z1 = va->z;
    }
    g_10ff8ca8[g_10ff8c88].y = va->y;
    g_10ff8c88++;
    if ((vb->x >= 0 && vb->x <= g_10ff8c80) || va->y == vb->y) {
        g_10ff8ca8[g_10ff8c88].x0 = vb->x;
        g_10ff8ca8[g_10ff8c88].z0 = vb->z;
        if (va->y == vc->y) {
            g_10ff8ca8[g_10ff8c88].x1 = vc->x;
            g_10ff8ca8[g_10ff8c88].z1 = vc->z;
        } else {
            g_10ff8ca8[g_10ff8c88].x1 = va->x - dxac * dyab / dyac;
            g_10ff8ca8[g_10ff8c88].z1 = (int)((float)va->z - (float)dyab * (float)dzac / (float)dyac);
        }
        g_10ff8ca8[g_10ff8c88].y = vb->y;
        g_10ff8c88++;
    }
    if (vb->y == vc->y) {
        g_10ff8ca8[g_10ff8c88].x0 = vb->x;
        g_10ff8ca8[g_10ff8c88].x1 = vc->x;
        g_10ff8ca8[g_10ff8c88].z0 = vb->z;
        g_10ff8ca8[g_10ff8c88].z1 = vc->z;
    } else {
        g_10ff8ca8[g_10ff8c88].x0 = vc->x;
        g_10ff8ca8[g_10ff8c88].x1 = vc->x;
        g_10ff8ca8[g_10ff8c88].z0 = vc->z;
        g_10ff8ca8[g_10ff8c88].z1 = vc->z;
    }
    g_10ff8ca8[g_10ff8c88].y = vc->y;
    g_10ff8c88++;

    // first row
    if (va->y < 0) {
        int x0, z0;
        int x1 = (vc->x - va->x) * va->y / dyac + va->x;
        int z1 = (int)((float)va->z - (float)dzac * (float)va->y / (float)dyac);
        if (vb->y < 0) {
            x0 = (vc->x - vb->x) * vb->y / dybc + vb->x;
            z0 = (int)((float)(vc->z - vb->z) * (float)vb->y / (float)dybc + (float)vb->z);
        } else {
            x0 = (vb->x - va->x) * va->y / dyab + va->x;
            z0 = (int)((float)(vb->z - va->z) * (float)va->y / (float)dyab + (float)va->z);
        }
        g_10ff8ca8[g_10ff8c88].x0 = x0;
        g_10ff8ca8[g_10ff8c88].x1 = x1;
        g_10ff8ca8[g_10ff8c88].z0 = z0;
        g_10ff8ca8[g_10ff8c88].z1 = z1;
        g_10ff8ca8[g_10ff8c88].y = 0;
        g_10ff8c88++;
    }

    // edges crossing the first column
    if ((va->x < 0 && vb->x >= 0) || (va->x >= 0 && vb->x < 0)) {
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = 0;
        if (vb->y == va->y) {
            s->z0 = (vb->z - va->z) * va->x / (va->x - vb->x) + va->z;
            s->x1 = vb->x;
            s->z1 = vb->z;
            s->y = va->y;
        } else {
            int y = (vb->y - va->y) * va->x / (va->x - vb->x) + va->y;
            s->z0 = (vb->z - va->z) * va->x / (va->x - vb->x) + va->z;
            s->x1 = va->x - (va->y - y) * dxac / dyac;
            s->z1 = va->z - (va->y - y) * dzac / dyac;
            s->y = y;
        }
        g_10ff8c88++;
    }
    if (va->y != vc->y && ((va->x < 0 && vc->x >= 0) || (va->x >= 0 && vc->x < 0))) {
        int y = (vc->y - va->y) * va->x / dxac + va->y;
        int z = (vc->z - va->z) * va->x / dxac + va->z;
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = 0;
        s->z0 = z;
        s->y = y;
        if (y <= vb->y) {
            if (va->y == vb->y) {
                s->x1 = vb->x;
                s->z1 = vb->z;
            } else {
                s->x1 = va->x - (va->y - y) * (va->x - vb->x) / dyab;
                s->z1 = va->z - (va->z - vb->z) * (va->y - y) / dyab;
            }
        } else {
            s->x1 = vb->x - (vb->x - vc->x) * (vb->y - y) / dybc;
            s->z1 = vb->z - (vb->z - vc->z) * (vb->y - y) / dybc;
        }
        g_10ff8c88++;
    }
    if (vb->y != vc->y && ((vb->x < 0 && vc->x >= 0) || (vb->x >= 0 && vc->x < 0))) {
        int y = (vc->y - vb->y) * vb->x / (vb->x - vc->x) + vb->y;
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = 0;
        s->z0 = (vc->z - vb->z) * vb->x / (vb->x - vc->x) + vb->z;
        s->y = y;
        s->x1 = va->x - (va->y - y) * dxac / dyac;
        s->z1 = va->z - (va->y - y) * dzac / dyac;
        g_10ff8c88++;
    }

    // edges crossing the last column
    if (va->y != vb->y && ((va->x > g_10ff8c80 && vb->x <= g_10ff8c80) || (va->x <= g_10ff8c80 && vb->x > g_10ff8c80))) {
        int y = (va->x - g_10ff8c80) * (vb->y - va->y) / (va->x - vb->x) + va->y;
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = g_10ff8c80;
        s->z0 = (vb->z - va->z) * (va->x - g_10ff8c80) / (va->x - vb->x) + va->z;
        s->y = y;
        s->x1 = va->x - (va->y - y) * dxac / dyac;
        s->z1 = va->z - (va->y - y) * dzac / dyac;
        g_10ff8c88++;
    }
    if (vc->y != vb->y && ((vb->x > g_10ff8c80 && vc->x <= g_10ff8c80) || (vb->x <= g_10ff8c80 && vc->x > g_10ff8c80))) {
        int y = (vb->x - g_10ff8c80) * (vc->y - vb->y) / (vb->x - vc->x) + vb->y;
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = g_10ff8c80;
        s->z0 = (vb->x - g_10ff8c80) * (vc->z - vb->z) / (vb->x - vc->x) + vb->z;
        s->y = y;
        s->x1 = va->x - (va->y - y) * dxac / dyac;
        s->z1 = va->z - (va->y - y) * dzac / dyac;
        g_10ff8c88++;
    }
    if (va->y != vc->y && ((va->x > g_10ff8c80 && vc->x <= g_10ff8c80) || (va->x <= g_10ff8c80 && vc->x > g_10ff8c80))) {
        int y = (va->x - g_10ff8c80) * (vc->y - va->y) / dxac + va->y;
        s = &g_10ff8ca8[g_10ff8c88];
        s->x0 = g_10ff8c80;
        s->z0 = (va->x - g_10ff8c80) * (vc->z - va->z) / dxac + va->z;
        s->y = y;
        if (y <= vb->y) {
            if (va->y == vb->y) {
                s->x1 = vb->x;
                s->z1 = vb->z;
            } else {
                s->x1 = va->x - (va->y - y) * (va->x - vb->x) / dyab;
                s->z1 = va->z - (va->z - vb->z) * (va->y - y) / dyab;
            }
        } else {
            s->x1 = vb->x - (vb->x - vc->x) * (vb->y - y) / dybc;
            s->z1 = vb->z - (vb->z - vc->z) * (vb->y - y) / dybc;
        }
        g_10ff8c88++;
    }

    // last row
    if (vc->y > g_10ff8c84) {
        int x0, z0;
        int d = va->y - g_10ff8c84;
        int x1 = (vc->x - va->x) * d / dyac + va->x;
        int z1 = (vc->z - va->z) * d / dyac + va->z;
        if (vb->y > g_10ff8c84) {
            x0 = va->x - (va->x - vb->x) * d / dyab;
            z0 = (int)((float)va->z - (float)(va->z - vb->z) * (float)d / (float)dyab);
        } else {
            d = vb->y - g_10ff8c84;
            x0 = (vc->x - vb->x) * d / dybc + vb->x;
            z0 = (int)((float)(vc->z - vb->z) * (float)d / (float)dybc + (float)vb->z);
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

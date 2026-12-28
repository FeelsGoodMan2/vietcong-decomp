// logs.dll: light map viewer, cutting a triangle into trapezoid rows clipped to the face buffer.
#include <windows.h>
#include <string.h>

struct c_Vector3 {
    float x, y, z;
};

struct s_UWpatch {
    int _00[47];
    c_Vector3 m_v[3];           // +0xbc  screen place of the corners
};

struct s_LMpoint {
    int x, y, z;
};

// one row end of a triangle side
struct s_LMedge {
    int m_x;                    // +0x00  left
    int m_z;                    // +0x04
    int m_x2;                   // +0x08  right
    int m_z2;                   // +0x0c
    int m_y;                    // +0x10
    int _14[4];
};

extern s_LMedge *g_10372a34[];
extern s_LMedge g_10372b38[];
extern unsigned int g_10373844;
extern int g_1037383c;          // last column of the face buffer
extern int g_10373840;          // last row

#define SWAP(a, b)          \
    {                       \
        __asm mov eax, a    \
        __asm mov ebx, b    \
        __asm mov b, eax    \
        __asm mov a, ebx    \
    }

// STUB: LOGS 0x10087590 pointer swaps are hand written asm; stack slot order and registers
int LOG_10087590(s_UWpatch *f)
{
    s_LMpoint v0, v1, v2;
    v0.x = (int)f->m_v[0].x;
    v0.y = (int)f->m_v[0].y;
    v0.z = (int)f->m_v[0].z;
    v1.x = (int)f->m_v[1].x;
    v1.y = (int)f->m_v[1].y;
    v1.z = (int)f->m_v[1].z;
    v2.x = (int)f->m_v[2].x;
    v2.y = (int)f->m_v[2].y;
    v2.z = (int)f->m_v[2].z;
    s_LMpoint *a = &v0, *b = &v1, *c = &v2;
    g_10373844 = 0;
    if (v0.y > v2.y)
        SWAP(a, c)
    if (a->y > v1.y)
        SWAP(a, b)
    if (b->y > c->y)
        SWAP(b, c)

    if (a->y > g_10373840 || c->y < 0)
        return 0;
    if (a->x < 0 && c->x < 0 && b->x < 0)
        return 0;
    if (a->x > g_1037383c && c->x > g_1037383c && b->x > g_1037383c)
        return 0;

    int h = a->y - c->y;
    int da = a->y - b->y;
    int db = b->y - c->y;
    int dz = a->z - c->z;
    int dx = a->x - c->x;
    s_LMedge *e = &g_10372b38[g_10373844];
    if (h == 0) {
        e->m_x = a->x;
        e->m_x2 = c->x;
        e->m_z = a->z;
        e->m_z2 = c->z;
    }
    else {
        e->m_x = a->x;
        e->m_x2 = a->x;
        e->m_z = a->z;
        e->m_z2 = a->z;
    }
    e->m_y = a->y;
    g_10373844++;

    if ((b->x >= 0 && b->x <= g_1037383c) || a->y == b->y) {
        e = &g_10372b38[g_10373844];
        e->m_x = b->x;
        e->m_z = b->z;
        if (a->y == c->y) {
            e->m_x2 = c->x;
            e->m_z2 = c->z;
        }
        else {
            e->m_x2 = a->x - dx * da / h;
            e->m_z2 = a->z - dz * da / h;
        }
        e->m_y = b->y;
        g_10373844++;
    }

    e = &g_10372b38[g_10373844];
    if (b->y == c->y) {
        e->m_x = b->x;
        e->m_x2 = c->x;
        e->m_z = b->z;
    }
    else {
        e->m_x = c->x;
        e->m_x2 = c->x;
        e->m_z = c->z;
    }
    e->m_z2 = c->z;
    e->m_y = c->y;
    g_10373844++;

    if (a->y < 0) {
        int x2 = (c->x - a->x) * a->y / h + a->x;
        int z2 = a->z - a->y * dz / h;
        int x, z;
        if (b->y < 0) {
            x = (c->x - b->x) * b->y / db + b->x;
            z = (c->z - b->z) * b->y / db + b->z;
        }
        else {
            x = (b->x - a->x) * a->y / da + a->x;
            z = (b->z - a->z) * a->y / da + a->z;
        }
        e = &g_10372b38[g_10373844];
        e->m_x = x;
        e->m_x2 = x2;
        e->m_z = z;
        e->m_z2 = z2;
        e->m_y = 0;
        g_10373844++;
    }

    // crossing of the left border
    if ((a->x < 0) != (b->x < 0)) {
        e = &g_10372b38[g_10373844];
        e->m_x = 0;
        if (b->y == a->y) {
            e->m_z = (b->z - a->z) * a->x / (a->x - b->x) + a->z;
            e->m_x2 = b->x;
            e->m_z2 = b->z;
            e->m_y = a->y;
        }
        else {
            int y = (b->y - a->y) * a->x / (a->x - b->x) + a->y;
            e->m_z = (b->z - a->z) * a->x / (a->x - b->x) + a->z;
            e->m_x2 = a->x - (a->y - y) * dx / h;
            e->m_z2 = a->z - (a->y - y) * dz / h;
            e->m_y = y;
        }
        g_10373844++;
    }
    if (a->y != c->y && (a->x < 0) != (c->x < 0)) {
        int y = (c->y - a->y) * a->x / dx + a->y;
        int z = (c->z - a->z) * a->x / dx + a->z;
        e = &g_10372b38[g_10373844];
        e->m_x = 0;
        e->m_z = z;
        e->m_y = y;
        if (y <= b->y) {
            if (a->y == b->y) {
                e->m_x2 = b->x;
                e->m_z2 = b->z;
            }
            else {
                e->m_x2 = a->x - (a->x - b->x) * (a->y - y) / da;
                e->m_z2 = a->z - (a->z - b->z) * (a->y - y) / da;
            }
        }
        else {
            e->m_x2 = b->x - (b->x - c->x) * (b->y - y) / db;
            e->m_z2 = b->z - (b->z - c->z) * (b->y - y) / db;
        }
        g_10373844++;
    }
    if (b->y != c->y && (b->x < 0) != (c->x < 0)) {
        int y = (c->y - b->y) * b->x / (b->x - c->x) + b->y;
        e = &g_10372b38[g_10373844];
        e->m_x = 0;
        e->m_z = (c->z - b->z) * b->x / (b->x - c->x) + b->z;
        e->m_y = y;
        e->m_x2 = a->x - (a->y - y) * dx / h;
        e->m_z2 = a->z - (a->y - y) * dz / h;
        g_10373844++;
    }

    // crossing of the right border
    if (a->y != b->y && (a->x > g_1037383c) != (b->x > g_1037383c)) {
        int y = (b->y - a->y) * (a->x - g_1037383c) / (a->x - b->x) + a->y;
        e = &g_10372b38[g_10373844];
        e->m_x = g_1037383c;
        e->m_z = (b->z - a->z) * (a->x - g_1037383c) / (a->x - b->x) + a->z;
        e->m_y = y;
        e->m_x2 = a->x - (a->y - y) * dx / h;
        e->m_z2 = a->z - (a->y - y) * dz / h;
        g_10373844++;
    }
    if (c->y != b->y && (b->x > g_1037383c) != (c->x > g_1037383c)) {
        int y = (c->y - b->y) * (b->x - g_1037383c) / (b->x - c->x) + b->y;
        e = &g_10372b38[g_10373844];
        e->m_x = g_1037383c;
        e->m_z = (c->z - b->z) * (b->x - g_1037383c) / (b->x - c->x) + b->z;
        e->m_y = y;
        e->m_x2 = a->x - (a->y - y) * dx / h;
        e->m_z2 = a->z - (a->y - y) * dz / h;
        g_10373844++;
    }
    if (a->y != c->y && (a->x > g_1037383c) != (c->x > g_1037383c)) {
        int y = (c->y - a->y) * (a->x - g_1037383c) / dx + a->y;
        e = &g_10372b38[g_10373844];
        e->m_x = g_1037383c;
        e->m_z = (c->z - a->z) * (a->x - g_1037383c) / dx + a->z;
        e->m_y = y;
        if (y <= b->y) {
            if (a->y == b->y) {
                e->m_x2 = b->x;
                e->m_z2 = b->z;
            }
            else {
                e->m_x2 = a->x - (a->x - b->x) * (a->y - y) / da;
                e->m_z2 = a->z - (a->z - b->z) * (a->y - y) / da;
            }
        }
        else {
            e->m_x2 = b->x - (b->x - c->x) * (b->y - y) / db;
            e->m_z2 = b->z - (b->z - c->z) * (b->y - y) / db;
        }
        g_10373844++;
    }

    if (c->y > g_10373840) {
        int over = a->y - g_10373840;
        int x2 = (c->x - a->x) * over / h + a->x;
        int z2 = (c->z - a->z) * over / h + a->z;
        int x, z;
        if (b->y > g_10373840) {
            x = a->x - (a->x - b->x) * over / da;
            z = a->z - (a->z - b->z) * over / da;
        }
        else {
            int ob = b->y - g_10373840;
            x = (c->x - b->x) * ob / db + b->x;
            z = (c->z - b->z) * ob / db + b->z;
        }
        e = &g_10372b38[g_10373844];
        e->m_x = x;
        e->m_z = z;
        e->m_x2 = x2;
        e->m_z2 = z2;
        e->m_y = g_10373840;
        g_10373844++;
    }

    unsigned int num = g_10373844;
    unsigned int last = num - 1;
    if (num <= 1)
        return 0;
    unsigned int i;
    for (i = 0; i < num; i++)
        g_10372a34[i] = &g_10372b38[i];

    // sort by row, drop what is outside and clip the rest
    for (i = 0; i <= last; i++) {
        s_LMedge **p = &g_10372a34[i];
        if (i < last) {
            for (unsigned int j = i + 1; j < g_10373844; j++) {
                s_LMedge *x = *p;
                s_LMedge *y = g_10372a34[j];
                if (x->m_y > y->m_y) {
                    *p = y;
                    g_10372a34[j] = x;
                }
            }
        }
        e = *p;
        if (e->m_y < 0 || e->m_y > g_10373840) {
            *p = 0;
            continue;
        }
        if (e->m_x2 < e->m_x) {
            int t = e->m_x;
            e->m_x = e->m_x2;
            (*p)->m_x2 = t;
            e = *p;
            t = e->m_z;
            e->m_z = e->m_z2;
            (*p)->m_z2 = t;
        }
        e = *p;
        if (e->m_x2 < 0 || e->m_x > g_1037383c) {
            *p = 0;
            continue;
        }
        if (e->m_x < 0) {
            e->m_z = e->m_z - (e->m_z2 - e->m_z) * e->m_x / (e->m_x2 - e->m_x);
            (*p)->m_x = 0;
        }
        e = *p;
        if (e->m_x2 > g_1037383c) {
            e->m_z2 = e->m_z2 - (e->m_z2 - e->m_z) * (e->m_x2 - g_1037383c) / (e->m_x2 - e->m_x);
            (*p)->m_x2 = g_1037383c;
        }
    }

    // squeeze out the dropped rows
    unsigned int n = 0;
    if (num > 0) {
        unsigned int size = g_10373844 * 4;
        s_LMedge **p = g_10372a34;
        do {
            if (!*p) {
                memcpy(p, p + 1, size);
                num--;
            }
            else {
                n++;
                size -= 4;
                p++;
            }
        } while (n < num);
    }
    if (num < 2)
        return 0;

    // one entry per row
    unsigned int k = 0;
    unsigned int n1 = num - 1;
    if (n1 > 0) {
        unsigned int size = g_10373844 * 4;
        s_LMedge **p = g_10372a34;
        s_LMedge **q = g_10372a34 + 1;
        s_LMedge **r = g_10372a34 + 2;
        do {
            s_LMedge *x = *p;
            s_LMedge *y = *q;
            if (x->m_y == y->m_y) {
                if (x->m_x2 - x->m_x < y->m_x2 - y->m_x)
                    memcpy(p, q, size);
                else if (k < num - 2)
                    memcpy(q, r, size);
                num = n1;
            }
            else if (p > g_10372a34 && x->m_x == p[-1]->m_x && x->m_x == y->m_x && x->m_x2 == p[-1]->m_x2 &&
                     x->m_x2 == y->m_x2) {
                memcpy(p, q, size);
                num = n1;
            }
            else {
                k++;
                size -= 4;
                r++;
                q++;
                p++;
            }
            n1 = num - 1;
        } while (k < n1);
    }
    return num - 1;
}

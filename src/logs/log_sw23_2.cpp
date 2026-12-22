// logs.dll: one level of the sized-cell grid.
#include <windows.h>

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

typedef int (*BCMP)(int *a, int *b);

int LOG_10001000(s_GridLevel *t, int order, int keySize, BCMP cmp, int maxFree); // 0x10001000
int LOG_10001220(s_GridLevel *t, void *key, void *v); // 0x10001220
int LOG_10001240(s_GridLevel *t, void *key, void *v); // 0x10001240
int LOG_10001260(s_GridLevel *t); // 0x10001260
int LOG_1013e270(int *a, int *b); // 0x1013e270

static inline float Cell(float f)
{
    if (f < 0.0f)
        f -= 1.0f;
    return f;
}

// FUNCTION: LOGS 0x1013e220
int LOG_1013e220(s_GridLevel *l, float size)
{
    if (size <= 0.0f)
        return -100;
    l->m_size = size;
    l->m_inv = 1.0f / size;
    return LOG_10001000(l, 5, 12, LOG_1013e270, 100);
}

// FUNCTION: LOGS 0x1013e270
int LOG_1013e270(int *a, int *b)
{
    if (a[0] == b[0]) {
        if (a[1] == b[1]) {
            if (a[2] == b[2])
                return 0;
            return a[2] < b[2] ? 1 : -1;
        }
        return a[1] < b[1] ? 1 : -1;
    }
    return a[0] < b[0] ? 1 : -1;
}

// STUB: LOGS 0x1013e2c0 register allocation of the level pointer
int LOG_1013e2c0(s_GridLevel *l, s_Bound *b, void *v)
{
    int k[3], r[2][3];
    r[1][0] = (int)Cell(b->m_x0 * l->m_inv);
    r[1][1] = (int)Cell(b->m_y0 * l->m_inv);
    r[1][2] = (int)Cell(b->m_z0 * l->m_inv);
    r[0][0] = (int)Cell(b->m_x1 * l->m_inv);
    r[0][1] = (int)Cell(b->m_y1 * l->m_inv);
    r[0][2] = (int)Cell(b->m_z1 * l->m_inv);
    for (k[2] = r[1][2]; k[2] <= r[0][2]; k[2]++) {
        for (k[1] = r[1][1]; k[1] <= r[0][1]; k[1]++) {
            for (k[0] = r[1][0]; k[0] <= r[0][0]; k[0]++)
                LOG_10001220(l, k, v);
        }
    }
    return 0;
}

// STUB: LOGS 0x1013e410 register allocation of the level pointer
int LOG_1013e410(s_GridLevel *l, s_Bound *b, void *v)
{
    int k[3], r[2][3];
    r[1][0] = (int)Cell(b->m_x0 * l->m_inv);
    r[1][1] = (int)Cell(b->m_y0 * l->m_inv);
    r[1][2] = (int)Cell(b->m_z0 * l->m_inv);
    r[0][0] = (int)Cell(b->m_x1 * l->m_inv);
    r[0][1] = (int)Cell(b->m_y1 * l->m_inv);
    r[0][2] = (int)Cell(b->m_z1 * l->m_inv);
    for (k[2] = r[1][2]; k[2] <= r[0][2]; k[2]++) {
        for (k[1] = r[1][1]; k[1] <= r[0][1]; k[1]++) {
            for (k[0] = r[1][0]; k[0] <= r[0][0]; k[0]++) {
                if (LOG_10001240(l, k, v))
                    return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1013e570
int LOG_1013e570(s_GridLevel *l)
{
    return LOG_10001260(l);
}

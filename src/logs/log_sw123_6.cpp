// logs.dll: grass, the parameter maps made from the 16 numbers of grass.dat with random curve points (0x10052bc0).
#include <windows.h>
#include <stdlib.h>

struct s_NOD;

struct s_CurveDesc {
    float m_min;                // +0x00
    float m_max;                // +0x04
    int m_n;                    // +0x08
    float *m_v;                 // +0x0c
};

struct s_Curve2Desc {
    s_CurveDesc m_x, m_y;
};

struct s_GrassTypeDesc {
    int m_mod;                  // +0x00
    s_Curve2Desc m_c;           // +0x04
    int m_nIds;                 // +0x24
    unsigned int *m_ids;        // +0x28
    s_NOD *m_nod;               // +0x2c
};

struct s_GrassMapDesc {
    int m_n;                    // +0x00
    s_GrassTypeDesc *m_t;       // +0x04
    s_Curve2Desc m_8;           // +0x08
    s_Curve2Desc m_28;          // +0x28
    s_Curve2Desc m_48;          // +0x48
    s_Curve2Desc m_68;          // +0x68
    s_Curve2Desc m_88;          // +0x88
};

class c_Grass {
public:
    char _00[0xd0];
    unsigned int m_nNod;        // +0xd0
    s_NOD **m_nod;              // +0xd4
    s_NOD **m_list;             // +0xd8
    int m_tex;                  // +0xdc
    float m_x0, m_x1;           // +0xe0
    float m_y0, m_y1;           // +0xe8
    float m_z0, m_z1;           // +0xf0
    float m_step;               // +0xf8

    int M_10052bc0(char *name, s_GrassMapDesc *d); // 0x10052bc0
};

extern HANDLE g_110cb9f0;
extern float g_1036f828[16];

int LOG_10052ab0(char *name); // 0x10052ab0

#define GRASS_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

#define CURVE_RANGE(c, a, b, k) \
    (c).m_min = a / m_step; \
    (c).m_max = b / m_step; \
    (c).m_n = (int)g_1036f828[k]; \
    if ((c).m_n < 10) \
        (c).m_n = 10; \
    (c).m_v = (float *)HeapAlloc(g_110cb9f0, 0, (c).m_n * sizeof(float));

#define CURVE_RAND(c, m) \
    for (i = 0; i < (c).m_n; i++) \
        (c).m_v[i] = rand() % m * 0.01f;

#define CURVE_RAND5(c, m) \
    for (i = 0; i < (c).m_n; i++) \
        (c).m_v[i] = rand() % m * 0.01f + 0.5f;

#define FREE_TYPES() \
    for (i = 0; i < d->m_n; i++) { \
        GRASS_FREE(d->m_t[i].m_c.m_x.m_v); \
        GRASS_FREE(d->m_t[i].m_c.m_y.m_v); \
    } \
    GRASS_FREE(d->m_t); \
    GRASS_FREE(d->m_8.m_y.m_v); \
    GRASS_FREE(d->m_8.m_x.m_v);

// STUB: LOGS 0x10052bc0 4 bytes: base/index order in one of the free loops
int c_Grass::M_10052bc0(char *name, s_GrassMapDesc *d)
{
    int i, j;
    if (LOG_10052ab0(name))
        return -1;
    m_step = g_1036f828[0];

    CURVE_RANGE(d->m_8.m_x, m_x0, m_x1, 1)
    if (!d->m_8.m_x.m_v)
        return -1;
    CURVE_RAND(d->m_8.m_x, 100)
    CURVE_RANGE(d->m_8.m_y, m_y0, m_y1, 2)
    if (!d->m_8.m_y.m_v) {
        GRASS_FREE(d->m_8.m_x.m_v);
        return -2;
    }
    CURVE_RAND(d->m_8.m_y, 100)

    d->m_n = m_nNod;
    d->m_t = (s_GrassTypeDesc *)HeapAlloc(g_110cb9f0, 0, d->m_n * sizeof(s_GrassTypeDesc));
    if (!d->m_t) {
        GRASS_FREE(d->m_8.m_y.m_v);
        GRASS_FREE(d->m_8.m_x.m_v);
        return -3;
    }
    for (i = 0; i < d->m_n; i++) {
        d->m_t[i].m_nIds = -1;
        d->m_t[i].m_ids = 0;
        d->m_t[i].m_mod = 1;
        d->m_t[i].m_nod = m_nod[i];
        CURVE_RANGE(d->m_t[i].m_c.m_x, m_x0, m_x1, 3)
        if (!d->m_t[i].m_c.m_x.m_v) {
            for (i--; i >= 0; i--) {
                GRASS_FREE(d->m_t[i].m_c.m_x.m_v);
                GRASS_FREE(d->m_t[i].m_c.m_y.m_v);
            }
            GRASS_FREE(d->m_t);
            GRASS_FREE(d->m_8.m_y.m_v);
            GRASS_FREE(d->m_8.m_x.m_v);
            return -3;
        }
        for (j = 0; j < d->m_t[i].m_c.m_x.m_n; j++)
            d->m_t[i].m_c.m_x.m_v[j] = rand() % 100 * 0.01f;
        CURVE_RANGE(d->m_t[i].m_c.m_y, m_y0, m_y1, 4)
        if (!d->m_t[i].m_c.m_y.m_v) {
            GRASS_FREE(d->m_t[i].m_c.m_x.m_v);
            for (i--; i >= 0; i--) {
                GRASS_FREE(d->m_t[i].m_c.m_x.m_v);
                GRASS_FREE(d->m_t[i].m_c.m_y.m_v);
            }
            GRASS_FREE(d->m_t);
            GRASS_FREE(d->m_8.m_y.m_v);
            GRASS_FREE(d->m_8.m_x.m_v);
            return -4;
        }
        for (j = 0; j < d->m_t[i].m_c.m_y.m_n; j++)
            d->m_t[i].m_c.m_y.m_v[j] = rand() % 100 * 0.01f;
    }

    CURVE_RANGE(d->m_28.m_x, m_x0, m_x1, 5)
    if (!d->m_28.m_x.m_v) {
        FREE_TYPES()
        return -5;
    }
    CURVE_RAND(d->m_28.m_x, 101)
    CURVE_RANGE(d->m_28.m_y, m_y0, m_y1, 6)
    if (!d->m_28.m_y.m_v) {
        FREE_TYPES()
        GRASS_FREE(d->m_28.m_x.m_v);
        return -6;
    }
    CURVE_RAND(d->m_28.m_y, 80)

    CURVE_RANGE(d->m_48.m_x, m_x0, m_x1, 7)
    if (!d->m_48.m_x.m_v) {
        FREE_TYPES()
        GRASS_FREE(d->m_28.m_y.m_v);
        GRASS_FREE(d->m_28.m_x.m_v);
        return -7;
    }
    CURVE_RAND(d->m_48.m_x, 101)
    CURVE_RANGE(d->m_48.m_y, m_y0, m_y1, 8)
    if (!d->m_48.m_y.m_v) {
        FREE_TYPES()
        GRASS_FREE(d->m_28.m_y.m_v);
        GRASS_FREE(d->m_28.m_x.m_v);
        GRASS_FREE(d->m_48.m_x.m_v);
        return -8;
    }
    CURVE_RAND(d->m_48.m_y, 101)

    CURVE_RANGE(d->m_68.m_x, m_x0, m_x1, 9)
    if (!d->m_68.m_x.m_v) {
        FREE_TYPES()
        GRASS_FREE(d->m_28.m_y.m_v);
        GRASS_FREE(d->m_28.m_x.m_v);
        GRASS_FREE(d->m_48.m_y.m_v);
        GRASS_FREE(d->m_48.m_x.m_v);
        return -9;
    }
    CURVE_RAND(d->m_68.m_x, 101)
    CURVE_RANGE(d->m_68.m_y, m_y0, m_y1, 10)
    if (!d->m_68.m_y.m_v) {
        FREE_TYPES()
        GRASS_FREE(d->m_28.m_y.m_v);
        GRASS_FREE(d->m_28.m_x.m_v);
        GRASS_FREE(d->m_48.m_y.m_v);
        GRASS_FREE(d->m_48.m_x.m_v);
        GRASS_FREE(d->m_68.m_x.m_v);
        return -8;
    }
    CURVE_RAND(d->m_68.m_y, 101)

    CURVE_RANGE(d->m_88.m_x, m_x0, m_x1, 11)
    if (!d->m_88.m_x.m_v) {
        FREE_TYPES()
        GRASS_FREE(d->m_28.m_y.m_v);
        GRASS_FREE(d->m_28.m_x.m_v);
        GRASS_FREE(d->m_48.m_y.m_v);
        GRASS_FREE(d->m_48.m_x.m_v);
        GRASS_FREE(d->m_68.m_x.m_v);
        GRASS_FREE(d->m_68.m_y.m_v);
        return -9;
    }
    CURVE_RAND5(d->m_88.m_x, 151)
    CURVE_RANGE(d->m_88.m_y, m_y0, m_y1, 12)
    if (!d->m_88.m_y.m_v) {
        FREE_TYPES()
        GRASS_FREE(d->m_28.m_y.m_v);
        GRASS_FREE(d->m_28.m_x.m_v);
        GRASS_FREE(d->m_48.m_y.m_v);
        GRASS_FREE(d->m_48.m_x.m_v);
        GRASS_FREE(d->m_68.m_x.m_v);
        GRASS_FREE(d->m_68.m_y.m_v);
        GRASS_FREE(d->m_88.m_y.m_v);
        return -10;
    }
    CURVE_RAND5(d->m_88.m_y, 151)
    return 0;
}

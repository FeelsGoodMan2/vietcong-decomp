// logs.dll: parameter maps of the grass, smooth curves over x and y (0x10051f10-0x10053eb0).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

struct s_CurveDesc {
    float m_min;                // +0x00
    float m_max;                // +0x04
    int m_n;                    // +0x08
    float *m_v;                 // +0x0c
};

struct s_Curve {
    float m_min;                // +0x00
    float m_max;                // +0x04
    int m_n;                    // +0x08
    float *m_v;                 // +0x0c
    float m_step;               // +0x10
};

struct s_Curve2Desc {
    s_CurveDesc m_x, m_y;
};

struct s_Curve2 {
    s_Curve m_x, m_y;
};

struct s_GrassTypeDesc {
    int m_mod;                  // +0x00
    s_Curve2Desc m_c;           // +0x04
    int m_nIds;                 // +0x24
    unsigned int *m_ids;        // +0x28
    int m_type;                 // +0x2c
};

struct s_GrassType {
    int m_mod;                  // +0x00
    s_Curve2 m_c;               // +0x04
    int m_nIds;                 // +0x2c
    unsigned int *m_ids;        // +0x30
    int m_type;                 // +0x34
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

struct s_GrassMap {
    int m_n;                    // +0x00
    s_GrassType *m_t;           // +0x04
    s_Curve2 m_8;               // +0x08
    s_Curve2 m_30;              // +0x30
    s_Curve2 m_58;              // +0x58
    s_Curve2 m_80;              // +0x80
    s_Curve2 m_a8;              // +0xa8
};

struct s_GrassQuery {
    int m_x, m_y;               // +0x00
    float m_r;                  // +0x08
    unsigned int m_id;          // +0x0c
    int m_type;                 // +0x10
    float m_14, m_18, m_1c, m_20;
};

extern HANDLE g_110cb9f0;
extern float g_1036f828[16];

int LOG_10051f10(s_Curve *c, s_CurveDesc *d);
float LOG_10051fa0(s_Curve *c, float x);
int LOG_10052030(s_GrassType *t, s_GrassTypeDesc *d);
float LOG_10052110(s_GrassType *t, int x, int y, unsigned int id);

static inline int Curve2_Create(s_Curve2 *c, s_Curve2Desc *d)
{
    if (LOG_10051f10(&c->m_x, &d->m_x))
        return -1;
    if (LOG_10051f10(&c->m_y, &d->m_y)) {
        free(c->m_x.m_v);
        return -1;
    }
    return 0;
}

static __forceinline void Curve2_Free(s_Curve2 *c)
{
    free(c->m_x.m_v);
    free(c->m_y.m_v);
}

static __forceinline void GrassType_Free(s_GrassType *t)
{
    free(t->m_c.m_x.m_v);
    free(t->m_c.m_y.m_v);
    if (t->m_ids)
        free(t->m_ids);
}

static __forceinline void GrassMap_FreeTypes(s_GrassMap *m)
{
    for (int i = 0; i < m->m_n; i++)
        GrassType_Free(&m->m_t[i]);
    free(m->m_t);
}

static inline float Curve_Get(s_Curve *c, float x)
{
    if (x <= c->m_min)
        return c->m_v[0];
    if (x >= c->m_max)
        return c->m_v[c->m_n - 1];
    x = (x - c->m_min) / c->m_step;
    int i = (int)x;
    x -= i;
    float t2 = x * x;
    float t3 = t2 * x;
    t2 *= 3.0f;
    t3 *= 2.0f;
    float a = (t2 - t3) * c->m_v[i + 1];
    return (t3 - t2 + 1.0f) * c->m_v[i] + a;
}

static inline float Curve2_Get(s_Curve2 *c, int x, int y)
{
    return (Curve_Get(&c->m_x, (float)x) + Curve_Get(&c->m_y, (float)y)) * 0.5f;
}

static inline float Curve2_GetF(s_Curve2 *c, float x, float y)
{
    float a = LOG_10051fa0(&c->m_x, x);
    return (LOG_10051fa0(&c->m_y, y) + a) * 0.5f;
}

// FUNCTION: LOGS 0x10051f10
int LOG_10051f10(s_Curve *c, s_CurveDesc *d)
{
    if (d->m_min >= d->m_max)
        return -1;
    if (d->m_n < 2)
        return -2;
    c->m_min = d->m_min;
    c->m_max = d->m_max;
    c->m_n = d->m_n;
    c->m_v = (float *)malloc(c->m_n * sizeof(float));
    if (!c->m_v)
        return -3;
    for (int i = 0; i < c->m_n; i++)
        c->m_v[i] = d->m_v[i];
    c->m_step = (c->m_max - c->m_min) / (c->m_n - 1);
    return 0;
}

// FUNCTION: LOGS 0x10051fa0
float LOG_10051fa0(s_Curve *c, float x)
{
    return Curve_Get(c, x);
}

// FUNCTION: LOGS 0x10052030
int LOG_10052030(s_GrassType *t, s_GrassTypeDesc *d)
{
    if (d->m_mod < 1)
        return -1;
    t->m_mod = d->m_mod;
    if (Curve2_Create(&t->m_c, &d->m_c))
        return -2;
    t->m_nIds = d->m_nIds;
    if (d->m_ids) {
        t->m_ids = (unsigned int *)malloc(t->m_nIds * sizeof(int));
        if (!t->m_ids) {
            Curve2_Free(&t->m_c);
            return -3;
        }
        for (int i = 0; i < t->m_nIds; i++)
            t->m_ids[i] = d->m_ids[i];
    } else
        t->m_ids = 0;
    t->m_type = d->m_type;
    return 0;
}

// STUB: LOGS 0x10052110 fld order in the inlined curve evaluations
float LOG_10052110(s_GrassType *t, int x, int y, unsigned int id)
{
    if (x % t->m_mod == 0 && y % t->m_mod == 0) {
        if (!t->m_ids) {
            if (t->m_nIds)
                return Curve2_Get(&t->m_c, x, y);
        } else {
            int lo = 0;
            int hi = t->m_nIds - 1;
            while (lo <= hi) {
                int k = (hi + lo) / 2;
                if (id == t->m_ids[k])
                    return Curve2_Get(&t->m_c, x, y);
                if (id < t->m_ids[k])
                    hi = k - 1;
                else
                    lo = k + 1;
            }
        }
    }
    return 0.0f;
}

// FUNCTION: LOGS 0x100523d0
int LOG_100523d0(s_GrassMap *m, s_GrassMapDesc *d)
{
    int i;
    if (d->m_n < 1)
        return -1;
    m->m_n = d->m_n;
    m->m_t = (s_GrassType *)malloc(m->m_n * sizeof(s_GrassType));
    if (!m->m_t)
        return -2;
    for (i = 0; i < m->m_n; i++) {
        if (LOG_10052030(&m->m_t[i], &d->m_t[i])) {
            for (i--; i >= 0; i--)
                GrassType_Free(&m->m_t[i]);
            free(m->m_t);
            return -3;
        }
    }
    if (Curve2_Create(&m->m_30, &d->m_28)) {
        GrassMap_FreeTypes(m);
        return -4;
    }
    if (Curve2_Create(&m->m_58, &d->m_48)) {
        GrassMap_FreeTypes(m);
        Curve2_Free(&m->m_30);
        return -4;
    }
    if (Curve2_Create(&m->m_80, &d->m_68)) {
        GrassMap_FreeTypes(m);
        Curve2_Free(&m->m_30);
        Curve2_Free(&m->m_58);
        return -4;
    }
    if (Curve2_Create(&m->m_a8, &d->m_88)) {
        GrassMap_FreeTypes(m);
        Curve2_Free(&m->m_30);
        Curve2_Free(&m->m_58);
        Curve2_Free(&m->m_80);
        return -5;
    }
    if (Curve2_Create(&m->m_8, &d->m_8)) {
        GrassMap_FreeTypes(m);
        Curve2_Free(&m->m_30);
        Curve2_Free(&m->m_58);
        Curve2_Free(&m->m_80);
        Curve2_Free(&m->m_a8);
        return -6;
    }
    return 0;
}

static __forceinline float Curve2_Eval(s_Curve2 *c, float x, float y)
{
    float a = LOG_10051fa0(&c->m_x, x);
    float b = LOG_10051fa0(&c->m_y, y);
    return (float)((b + a) * 0.5f);
}

// FUNCTION: LOGS 0x100528a0
int LOG_100528a0(s_GrassMap *m, s_GrassQuery *q)
{
    q->m_type = 0;
    float best = Curve2_Eval(&m->m_8, (float)q->m_x, (float)q->m_y);
    for (int i = 0; i < m->m_n; i++) {
        float v = LOG_10052110(&m->m_t[i], q->m_x, q->m_y, q->m_id);
        if (v >= best) {
            best = v;
            q->m_type = m->m_t[i].m_type;
        }
    }
    if (q->m_type) {
        q->m_14 = Curve2_Eval(&m->m_30, (float)q->m_x, (float)q->m_y) * 6.283f;
        q->m_18 = Curve2_Eval(&m->m_58, (float)q->m_x, (float)q->m_y) * 2.0f - 1.0f;
        q->m_1c = Curve2_Eval(&m->m_80, (float)q->m_x, (float)q->m_y) * 2.0f - 1.0f;
        float k = Curve2_Eval(&m->m_a8, (float)q->m_x, (float)q->m_y);
        q->m_20 = k;
        float r = q->m_r * 3.0f;
        q->m_18 = (float)fmod(q->m_18 * 10.0f, r);
        q->m_1c = (float)fmod(q->m_1c * 10.0f, r);
        q->m_14 = (float)fmod(k * 10.0f, k);
    }
    return 0;
}

// reads 16 numbers, one per line
// FUNCTION: LOGS 0x10052ab0
int LOG_10052ab0(char *name)
{
    char buf[50];
    int i, k, c;
    FILE *f = fopen(name, "rt");
    if (!f)
        return -1;
    c = fgetc(f);
    for (i = 0; i < 16; i++) {
        while (c == ' ' || c == '\t')
            c = fgetc(f);
        if (c == EOF)
            break;
        k = 0;
        while (isdigit(c) || c == '.') {
            buf[k++] = (char)c;
            c = fgetc(f);
            if (k == 49)
                break;
        }
        if (!k)
            break;
        buf[k] = 0;
        g_1036f828[i] = (float)atof(buf);
        while (1) {
            if (c == EOF)
                break;
            if (c != '\n' && c != '\r') {
                c = fgetc(f);
                continue;
            }
            do
                c = fgetc(f);
            while (c == '\n' || c == '\r');
            break;
        }
    }
    fclose(f);
    return i == 16 ? 0 : -2;
}

#define GRASS_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_Grass {
public:
    int M_10053d30(s_GrassMapDesc *d);
};

// FUNCTION: LOGS 0x10053d30
int c_Grass::M_10053d30(s_GrassMapDesc *d)
{
    for (int i = 0; i < d->m_n; i++) {
        GRASS_FREE(d->m_t[i].m_ids);
        GRASS_FREE(d->m_t[i].m_c.m_x.m_v);
        GRASS_FREE(d->m_t[i].m_c.m_y.m_v);
    }
    GRASS_FREE(d->m_t);
    GRASS_FREE(d->m_8.m_y.m_v);
    GRASS_FREE(d->m_8.m_x.m_v);
    GRASS_FREE(d->m_28.m_y.m_v);
    GRASS_FREE(d->m_28.m_x.m_v);
    GRASS_FREE(d->m_48.m_y.m_v);
    GRASS_FREE(d->m_48.m_x.m_v);
    GRASS_FREE(d->m_68.m_y.m_v);
    GRASS_FREE(d->m_68.m_x.m_v);
    GRASS_FREE(d->m_88.m_y.m_v);
    GRASS_FREE(d->m_88.m_x.m_v);
    return 0;
}

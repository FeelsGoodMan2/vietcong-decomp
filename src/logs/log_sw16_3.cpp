// logs.dll: B-tree used by the vertex cache, small matrix and plane helpers.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

struct s_LogLink {
    int m_value;                // +0x00
    s_LogLink *m_next;          // +0x04
};

struct s_BPage {
    s_BPage *m_next;            // +0x00
    int m_n;                    // +0x04
    char *m_keys;               // +0x08
    s_BPage **m_child;          // +0x0c
    void **m_data;              // +0x10
};

typedef int (*BCMP)(void *a, void *b);
typedef void *(*BADD)(void *list, void *v);
typedef void *(*BFREE)(void *list);

struct s_BTree {
    int m_order;                // +0x00
    int m_max;                  // +0x04
    s_BPage *m_root;            // +0x08
    int m_nFreePage;            // +0x0c
    int m_10;                   // +0x10
    s_BPage *m_freePage;        // +0x14
    int m_keySize;              // +0x18
    void *m_tmp;                // +0x1c
    BCMP m_cmp;                 // +0x20
    BADD m_add;                 // +0x24
    BADD m_find;                // +0x28
    BADD m_remove;              // +0x2c
    BFREE m_free;               // +0x30
    int m_nFree;                // +0x34
    int m_maxFree;              // +0x38
    s_LogLink *m_freeLink;      // +0x3c
};

extern struct s_LogLinkPool *g_1018c968;
#define g_1018c968 (*(s_BTree **)&g_1018c968)

int LOG_100012a0(s_BTree *t, int order, int keySize, BCMP cmp, BADD add, BADD find, BADD remove, BFREE fr);
void *LOG_10001060(void *list, void *v); // 0x10001060
int LOG_10001370(s_BTree *t, void *key, void *v); // 0x10001370

inline void LinkFree(s_LogLink *l)
{
    if (g_1018c968->m_nFree < g_1018c968->m_maxFree) {
        l->m_next = g_1018c968->m_freeLink;
        g_1018c968->m_freeLink = l;
        g_1018c968->m_nFree++;
    } else
        free(l);
}

// FUNCTION: LOGS 0x10001100
int LOG_10001100(s_LogLink *l, int (*fn)(int v))
{
    for (; l; l = l->m_next)
        if (fn(l->m_value))
            return 1;
    return 0;
}

// FUNCTION: LOGS 0x10001130
s_LogLink *LOG_10001130(s_LogLink *list, int v)
{
    s_LogLink *p = list;
    if (!list)
        return list;
    if (v == list->m_value) {
        p = list->m_next;
        LinkFree(list);
        return p;
    }
    for (s_LogLink *l = list->m_next; l; p = l, l = l->m_next) {
        if (v == l->m_value) {
            p->m_next = l->m_next;
            LinkFree(l);
            return p;
        }
    }
    return list;
}

// FUNCTION: LOGS 0x100011d0
s_LogLink *LOG_100011d0(s_LogLink *l)
{
    while (l) {
        s_LogLink *t = l;
        l = l->m_next;
        LinkFree(t);
    }
    return 0;
}

// FUNCTION: LOGS 0x10001000
int LOG_10001000(s_BTree *t, int order, int keySize, BCMP cmp, int maxFree)
{
    t->m_nFree = 0;
    t->m_freeLink = 0;
    t->m_maxFree = maxFree < 0 ? 0 : maxFree;
    g_1018c968 = t;
    return LOG_100012a0(t, order, keySize, cmp, LOG_10001060, (BADD)LOG_10001100, (BADD)LOG_10001130, (BFREE)LOG_100011d0);
}

// FUNCTION: LOGS 0x10001220
int LOG_10001220(s_BTree *t, void *key, void *v)
{
    g_1018c968 = t;
    return LOG_10001370(t, key, v);
}

// FUNCTION: LOGS 0x100012a0
int LOG_100012a0(s_BTree *t, int order, int keySize, BCMP cmp, BADD add, BADD find, BADD remove, BFREE fr)
{
    if (order < 1)
        return -1;
    if (keySize < 1)
        return -2;
    if (!cmp)
        return -3;
    if (!add)
        return -5;
    if (!find)
        return -7;
    if (!remove)
        return -6;
    t->m_order = order;
    t->m_max = order * 2;
    t->m_root = 0;
    t->m_nFreePage = 0;
    t->m_10 = 100;
    t->m_freePage = 0;
    t->m_keySize = keySize;
    t->m_cmp = cmp;
    t->m_tmp = malloc(keySize);
    if (!t->m_tmp)
        return -4;
    t->m_add = add;
    t->m_find = find;
    t->m_remove = remove;
    t->m_free = fr;
    return 0;
}

// FUNCTION: LOGS 0x100018f0
s_BPage *LOG_100018f0(s_BTree *t)
{
    s_BPage *p = t->m_freePage;
    if (p) {
        t->m_freePage = p->m_next;
        t->m_nFreePage--;
    } else {
        p = (s_BPage *)malloc(sizeof(s_BPage));
        if (!p)
            return 0;
        p->m_keys = (char *)malloc(t->m_keySize * t->m_max);
        if (!p->m_keys) {
            free(p);
            return 0;
        }
        p->m_child = (s_BPage **)malloc((t->m_max + 1) * 4);
        if (!p->m_keys) {
            free(p->m_keys);
            free(p);
            return 0;
        }
        p->m_data = (void **)malloc(t->m_max * 4);
        if (!p->m_keys) {
            free(p->m_child);
            free(p->m_keys);
            free(p);
            return 0;
        }
    }
    return p;
}

// FUNCTION: LOGS 0x100019c0
void *LOG_100019c0(s_BTree *t, void *key, void *arg)
{
    s_BPage *p = t->m_root;
    if (p) {
        int i = 0;
        while (1) {
            int c = t->m_cmp(key, p->m_keys + t->m_keySize * i);
            if (c == 0)
                return t->m_find(p->m_data[i], arg);
            if (c > 0) {
                p = p->m_child[i];
                if (!p)
                    break;
                i = 0;
            } else {
                ++i;
                if (i != p->m_n)
                    continue;
                p = p->m_child[i];
                if (!p)
                    break;
                i = 0;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10001a30
void *LOG_10001a30(s_BTree *t, void *key, void *v)
{
    s_BPage *p = t->m_root;
    int i;

    if (!p)
        return 0;
    i = 0;
    while (1) {
        int c = t->m_cmp(key, p->m_keys + t->m_keySize * i);
        if (c == 0) {
            void *old = p->m_data[i];
            p->m_data[i] = v;
            return old;
        }
        if (c > 0) {
            p = p->m_child[i];
            if (!p)
                return 0;
            i = 0;
            continue;
        }
        ++i;
        if (i != p->m_n)
            continue;
        p = p->m_child[i];
        if (!p)
            return 0;
        i = 0;
    }

    return 0;
}

void LOG_10002400(s_BPage *p, BFREE fr);

inline void FreePageIn(s_BPage *p, BFREE fr)
{
    int i;
    for (i = 0; i < p->m_n + 1; i++)
        if (p->m_child[i])
            LOG_10002400(p->m_child[i], fr);
    for (i = 0; i < p->m_n; i++)
        if (p->m_data[i])
            fr(p->m_data[i]);
    free(p->m_keys);
    free(p->m_data);
    free(p->m_child);
    free(p);
}

// FUNCTION: LOGS 0x10002310
int LOG_10002310(s_BTree *t)
{
    if (t->m_root) {
        FreePageIn(t->m_root, t->m_free);
        t->m_root = 0;
    }
    s_BPage *p = t->m_freePage;
    while (p) {
        t->m_freePage = p->m_next;
        free(p->m_keys);
        free(p->m_data);
        free(p->m_child);
        free(p);
        t->m_nFreePage--;
        p = t->m_freePage;
    }
    if (t->m_tmp) {
        free(t->m_tmp);
        t->m_tmp = 0;
    }
    return 0;
}

// FUNCTION: LOGS 0x10002400
void LOG_10002400(s_BPage *p, BFREE fr)
{
    int i;
    for (i = 0; i < p->m_n + 1; i++)
        if (p->m_child[i])
            LOG_10002400(p->m_child[i], fr);
    for (i = 0; i < p->m_n; i++)
        if (p->m_data[i])
            fr(p->m_data[i]);
    free(p->m_keys);
    free(p->m_data);
    free(p->m_child);
    free(p);
}

class c_Matrix {
public:
    float m[4][4];
    float &operator()(int i, int j) { return m[i][j]; }
};

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az);
};

// FUNCTION: LOGS 0x10003280
c_Vector3::c_Vector3(float ax, float ay, float az)
{
    x = ax;
    y = ay;
    z = az;
}

// FUNCTION: LOGS 0x10005920
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b)
{
    c_Matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r(i, j) += a(k, j) * b(i, k);
    return r;
}

// FUNCTION: LOGS 0x10005de0
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m)
{
    if (!m)
        return *v;
    float w = 1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v->x + m[4] * v->y + m[8] * v->z + m[12]) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13]) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14]) * w;
    return r;
}

inline float VLen(float x, float y, float z)
{
    return (float)sqrt(x * x + y * y + z * z);
}

inline void VCross(c_Vector3 *o, float ax, float ay, float az, float bx, float by, float bz)
{
    o->x = bz * ay - by * az;
    o->y = bx * az - bz * ax;
    o->z = by * ax - bx * ay;
}

inline void VNorm(c_Vector3 *v)
{
    float l = VLen(v->x, v->y, v->z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

inline float VDot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

struct s_CfacePlane {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    float m_d;                  // +0x30
    void CalcPlane(); // 0x1000c550
};

// STUB: LOGS 0x1000c550 fmul operand order in the plane distance
void s_CfacePlane::CalcPlane()
{
    float ax = m_v[1].x - m_v[0].x;
    float ay = m_v[1].y - m_v[0].y;
    float az = m_v[1].z - m_v[0].z;
    float bx = m_v[0].x - m_v[2].x;
    float by = m_v[0].y - m_v[2].y;
    float bz = m_v[0].z - m_v[2].z;
    VCross(&m_n, ax, ay, az, bx, by, bz);
    VNorm(&m_n);
    m_d = VDot(m_v[0], m_n);
}

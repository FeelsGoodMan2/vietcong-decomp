// logs.dll: octree with integer boxes (free lists of nodes and items).
#include <stdlib.h>

typedef unsigned int uint;

struct s_OctItem {
    void *m_data;               // +0x00
    s_OctItem *m_next;          // +0x04
};

struct s_OctNode {
    unsigned char m_n;          // +0x00
    union {
        s_OctNode *m_child[8];  // +0x04
        s_OctItem *m_item[8];
        s_OctNode *m_next;
    };
};

struct s_Octree {
    uint m_depth;               // +0x00
    uint m_size;                // +0x04
    s_OctNode *m_root;          // +0x08
};

extern int g_10fa6290;
extern void *g_10fa6294;
extern int g_10fa6298;
extern s_Octree *g_10fa629c;
extern uint *g_10fa62a0;
extern uint *g_10fa62a4;
extern void *g_10fa62a8;
extern s_OctNode *g_10fa62ac;
extern s_OctItem *g_10fa62b0;
extern int g_10fa62b4;
extern uint g_10fa62b8;
extern uint g_10fa62bc;
extern uint g_10fa62c0;
extern uint g_10fa62c4;
extern float g_10ff3488;

void LOG_100e21b0(s_OctNode *n, uint depth, uint *lo, uint *hi); // 0x100e21b0
void LOG_100e2de0(s_OctNode *n, uint depth, uint *lo, uint *hi); // 0x100e2de0

inline void OCT_FreeItem(s_OctItem *p)
{
    if (p) {
        if (g_10fa62c4 < g_10fa62bc) {
            p->m_next = g_10fa62b0;
            g_10fa62b0 = p;
            g_10fa62c4++;
        } else {
            free(p);
        }
    }
}

inline void OCT_FreeNode(s_OctNode *p)
{
    if (p) {
        if (g_10fa62c0 < g_10fa62b8) {
            p->m_next = g_10fa62ac;
            g_10fa62ac = p;
            g_10fa62c0++;
        } else {
            free(p);
        }
    }
}

// FUNCTION: LOGS 0x100e2c60
int LOG_100e2c60(s_Octree *t, uint *lo, uint *hi, void *a, int b)
{
    if (!t->m_root)
        return 0;
    if (lo[0] > t->m_size || lo[1] > t->m_size || lo[2] > t->m_size)
        return 0;
    uint max[3];
    uint nlo[3];
    uint nhi[3];
    max[0] = hi[0] > t->m_size ? t->m_size : hi[0];
    max[1] = hi[1] > t->m_size ? t->m_size : hi[1];
    max[2] = hi[2] > t->m_size ? t->m_size : hi[2];
    g_10fa629c = t;
    g_10fa62a4 = lo;
    g_10fa62a0 = max;
    g_10fa62a8 = a;
    g_10fa6290 = b;
    g_10fa6298 = 0;
    nlo[2] = nlo[1] = nlo[0] = 0;
    nhi[2] = nhi[1] = nhi[0] = t->m_size;
    LOG_100e21b0(t->m_root, t->m_depth, nlo, nhi);
    return g_10fa6298;
}

// STUB: LOGS 0x100e2d40 reload of the same pointer through ecx instead of eax
void LOG_100e2d40(s_OctNode *n, int i)
{
    s_OctItem *p = n->m_item[i];
    if (p->m_data == g_10fa6294) {
        n->m_item[i] = p->m_next;
        if (!n->m_item[i])
            n->m_n--;
        OCT_FreeItem(p);
    } else {
        s_OctItem *prev = p;
        p = prev->m_next;
        while (p) {
            if (p->m_data == g_10fa6294) {
                prev->m_next = p->m_next;
                OCT_FreeItem(p);
                return;
            }
            prev = p;
            p = p->m_next;
        }
    }
}

// FUNCTION: LOGS 0x100e3840
int LOG_100e3840(s_Octree *t, uint *lo, uint *hi, void *data)
{
    if (!t->m_root)
        return 0;
    if (lo[0] > t->m_size || lo[1] > t->m_size || lo[2] > t->m_size)
        return 0;
    uint max[3];
    uint nlo[3];
    uint nhi[3];
    max[0] = hi[0] > t->m_size ? t->m_size : hi[0];
    max[1] = hi[1] > t->m_size ? t->m_size : hi[1];
    max[2] = hi[2] > t->m_size ? t->m_size : hi[2];
    g_10fa629c = t;
    g_10fa62a4 = lo;
    g_10fa62a0 = max;
    g_10fa6294 = data;
    nlo[2] = nlo[1] = nlo[0] = 0;
    nhi[2] = nhi[1] = nhi[0] = t->m_size;
    LOG_100e2de0(t->m_root, t->m_depth, nlo, nhi);
    if (t->m_root->m_n == 0) {
        OCT_FreeNode(t->m_root);
        t->m_root = 0;
        t->m_depth = 0;
        t->m_size = 1;
        return 0;
    }
    while (t->m_root->m_n == 1 && t->m_root->m_child[0] && t->m_depth > 0) {
        s_OctNode *p = t->m_root;
        t->m_root = p->m_child[0];
        OCT_FreeNode(p);
        t->m_depth--;
        t->m_size = (t->m_size - 1) >> 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x100e39d0
s_OctNode *LOG_100e39d0(s_OctNode *n, int depth)
{
    if (depth == 0) {
        for (int i = 0; i < 8; i++) {
            while (n->m_item[i]) {
                s_OctItem *p = n->m_item[i];
                n->m_item[i] = p->m_next;
                OCT_FreeItem(p);
            }
        }
    } else {
        if (n->m_child[0])
            n->m_child[0] = LOG_100e39d0(n->m_child[0], depth - 1);
        if (n->m_child[1])
            n->m_child[1] = LOG_100e39d0(n->m_child[1], depth - 1);
        if (n->m_child[2])
            n->m_child[2] = LOG_100e39d0(n->m_child[2], depth - 1);
        if (n->m_child[3])
            n->m_child[3] = LOG_100e39d0(n->m_child[3], depth - 1);
        if (n->m_child[4])
            n->m_child[4] = LOG_100e39d0(n->m_child[4], depth - 1);
        if (n->m_child[5])
            n->m_child[5] = LOG_100e39d0(n->m_child[5], depth - 1);
        if (n->m_child[6])
            n->m_child[6] = LOG_100e39d0(n->m_child[6], depth - 1);
        if (n->m_child[7])
            n->m_child[7] = LOG_100e39d0(n->m_child[7], depth - 1);
    }
    OCT_FreeNode(n);
    return 0;
}

// FUNCTION: LOGS 0x100e3b40
s_Octree *LOG_100e3b40(s_Octree *t)
{
    if (t) {
        if (t->m_root)
            t->m_root = LOG_100e39d0(t->m_root, t->m_depth);
        free(t);
        g_10fa62b4--;
        g_10fa62b8 -= 50;
        g_10fa62bc -= 100;
        while (g_10fa62c0 > g_10fa62b8) {
            s_OctNode *n = g_10fa62ac;
            g_10fa62ac = n->m_next;
            free(n);
            g_10fa62c0--;
        }
        while (g_10fa62c4 > g_10fa62bc) {
            s_OctItem *p = g_10fa62b0;
            g_10fa62b0 = p->m_next;
            free(p);
            g_10fa62c4--;
        }
    }
    return 0;
}

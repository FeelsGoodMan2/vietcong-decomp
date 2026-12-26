// logs.dll: octree with integer boxes: insert, collect and remove by box (see log_sw22_3.cpp).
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
extern uint g_10fa62b8;
extern uint g_10fa62c0;
extern uint g_10fa62c4;

void LOG_100e2d40(s_OctNode *n, int i); // 0x100e2d40

inline s_OctItem *OCT_AllocItem()
{
    s_OctItem *p;
    if (g_10fa62c4 == 0) {
        p = (s_OctItem *)malloc(sizeof(s_OctItem));
    } else {
        p = g_10fa62b0;
        g_10fa62b0 = p->m_next;
        g_10fa62c4--;
    }
    p->m_next = 0;
    return p;
}

inline s_OctNode *OCT_AllocNode()
{
    s_OctNode *p;
    if (g_10fa62c0 == 0) {
        p = (s_OctNode *)malloc(sizeof(s_OctNode));
    } else {
        p = g_10fa62ac;
        g_10fa62ac = p->m_next;
        g_10fa62c0--;
    }
    p->m_child[0] = 0;
    p->m_child[1] = 0;
    p->m_child[2] = 0;
    p->m_child[3] = 0;
    p->m_child[4] = 0;
    p->m_child[5] = 0;
    p->m_child[6] = 0;
    p->m_child[7] = 0;
    p->m_n = 0;
    return p;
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

#define SET3(v, a, b, c) v[0] = a; v[1] = b; v[2] = c

// the corner nlo lies in the searched box
#define OCT_POINT_IN \
    (g_10fa62a4[0] <= nlo[0] && g_10fa62a0[0] >= nlo[0] && g_10fa62a4[1] <= nlo[1] && g_10fa62a0[1] >= nlo[1] && \
     g_10fa62a4[2] <= nlo[2] && g_10fa62a0[2] >= nlo[2])

// the box nlo-nhi touches the searched box
#define OCT_BOX_IN \
    (g_10fa62a4[0] <= nhi[0] && g_10fa62a0[0] >= nlo[0] && g_10fa62a4[1] <= nhi[1] && g_10fa62a0[1] >= nlo[1] && \
     g_10fa62a4[2] <= nhi[2] && g_10fa62a0[2] >= nlo[2])

inline int OCT_Find(s_OctItem *p)
{
    while (p) {
        if (p->m_data == g_10fa6294)
            return 1;
        p = p->m_next;
    }
    return 0;
}

#define OCT_INSERT_ITEM(i) \
    if (OCT_POINT_IN) { \
        s_OctItem *p = n->m_item[i]; \
        if (!p) { \
            p = OCT_AllocItem(); \
            n->m_item[i] = p; \
            p->m_data = g_10fa6294; \
            n->m_n++; \
        } else { \
            if (!OCT_Find(p)) { \
                p = OCT_AllocItem(); \
                p->m_data = g_10fa6294; \
                p->m_next = n->m_item[i]; \
                n->m_item[i] = p; \
            } \
        } \
    }

inline int OCT_Box(uint *nlo, uint *nhi)
{
    return OCT_BOX_IN;
}

#define OCT_INSERT_CHILD(i) \
    if (OCT_Box(nlo, nhi)) { \
        if (!n->m_child[i]) { \
            n->m_child[i] = OCT_AllocNode(); \
            n->m_n++; \
        } \
        LOG_100e1130(n->m_child[i], depth - 1, nlo, nhi); \
    }

// STUB: LOGS 0x100e1130 common nlo stores hoisted above the depth test, registers of the midpoints
void LOG_100e1130(s_OctNode *n, uint depth, uint *lo, uint *hi)
{
    uint nlo[3];
    uint nhi[3];
    uint mx = ((hi[0] - lo[0]) >> 1) + lo[0];
    uint my = ((hi[1] - lo[1]) >> 1) + lo[1];
    uint mz = ((hi[2] - lo[2]) >> 1) + lo[2];
    if (depth == 0) {
        SET3(nlo, lo[0], lo[1], lo[2]);
        OCT_INSERT_ITEM(0)
        SET3(nlo, hi[0], lo[1], lo[2]);
        OCT_INSERT_ITEM(1)
        SET3(nlo, hi[0], hi[1], lo[2]);
        OCT_INSERT_ITEM(2)
        SET3(nlo, lo[0], hi[1], lo[2]);
        OCT_INSERT_ITEM(3)
        SET3(nlo, lo[0], lo[1], hi[2]);
        OCT_INSERT_ITEM(4)
        SET3(nlo, hi[0], lo[1], hi[2]);
        OCT_INSERT_ITEM(5)
        SET3(nlo, hi[0], hi[1], hi[2]);
        OCT_INSERT_ITEM(6)
        SET3(nlo, lo[0], hi[1], hi[2]);
        OCT_INSERT_ITEM(7)
    } else {
        SET3(nlo, lo[0], lo[1], lo[2]);
        SET3(nhi, mx, my, mz);
        OCT_INSERT_CHILD(0)
        SET3(nlo, mx + 1, lo[1], lo[2]);
        SET3(nhi, hi[0], my, mz);
        OCT_INSERT_CHILD(1)
        SET3(nlo, mx + 1, my + 1, lo[2]);
        SET3(nhi, hi[0], hi[1], mz);
        OCT_INSERT_CHILD(2)
        SET3(nlo, lo[0], my + 1, lo[2]);
        SET3(nhi, mx, hi[1], mz);
        OCT_INSERT_CHILD(3)
        SET3(nlo, lo[0], lo[1], mz + 1);
        SET3(nhi, mx, my, hi[2]);
        OCT_INSERT_CHILD(4)
        SET3(nlo, mx + 1, lo[1], mz + 1);
        SET3(nhi, hi[0], my, hi[2]);
        OCT_INSERT_CHILD(5)
        SET3(nlo, mx + 1, my + 1, mz + 1);
        SET3(nhi, hi[0], hi[1], hi[2]);
        OCT_INSERT_CHILD(6)
        SET3(nlo, lo[0], my + 1, mz + 1);
        SET3(nhi, mx, hi[1], hi[2]);
        OCT_INSERT_CHILD(7)
    }
}

#define OCT_MAX(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: LOGS 0x100e2040
int LOG_100e2040(s_Octree *t, uint *lo, uint *hi, void *data)
{
    uint nlo[3];
    uint nhi[3];
    uint max = hi[0] > hi[1] ? OCT_MAX(hi[0], hi[2]) : OCT_MAX(hi[1], hi[2]);
    if (!t->m_root) {
        t->m_root = OCT_AllocNode();
        while (max > t->m_size) {
            t->m_depth++;
            t->m_size = t->m_size * 2 + 1;
        }
    } else {
        while (max > t->m_size) {
            s_OctNode *p = OCT_AllocNode();
            p->m_child[0] = t->m_root;
            p->m_n = 1;
            t->m_root = p;
            t->m_depth++;
            t->m_size = t->m_size * 2 + 1;
        }
    }
    g_10fa629c = t;
    g_10fa62a4 = lo;
    g_10fa62a0 = hi;
    g_10fa6294 = data;
    nlo[2] = nlo[1] = nlo[0] = 0;
    nhi[2] = nhi[1] = nhi[0] = t->m_size;
    LOG_100e1130(t->m_root, t->m_depth, nlo, nhi);
    return 0;
}

#define OCT_COLLECT_ITEM(i) \
    if (OCT_POINT_IN) { \
        for (s_OctItem *p = n->m_item[i]; p; p = p->m_next) { \
            if ((uint)g_10fa6298 >= (uint)g_10fa6290) \
                return; \
            uint k; \
            for (k = 0; k < (uint)g_10fa6298; k++) \
                if (((void **)g_10fa62a8)[k] == p->m_data) \
                    break; \
            if (k == (uint)g_10fa6298) \
                ((void **)g_10fa62a8)[g_10fa6298++] = p->m_data; \
        } \
    }

#define OCT_COLLECT_CHILD(i) \
    if (OCT_BOX_IN) \
        LOG_100e21b0(n->m_child[i], depth - 1, nlo, nhi);

#define OCT_FULL \
    if ((uint)g_10fa6298 >= (uint)g_10fa6290) \
        return;

// FUNCTION: LOGS 0x100e21b0
void LOG_100e21b0(s_OctNode *n, uint depth, uint *lo, uint *hi)
{
    uint nlo[3];
    uint nhi[3];
    uint mx = ((hi[0] - lo[0]) >> 1) + lo[0];
    uint my = ((hi[1] - lo[1]) >> 1) + lo[1];
    uint mz = ((hi[2] - lo[2]) >> 1) + lo[2];
    if (depth == 0) {
        if (n->m_item[0]) {
            SET3(nlo, lo[0], lo[1], lo[2]);
            OCT_COLLECT_ITEM(0)
            OCT_FULL
        }
        if (n->m_item[1]) {
            SET3(nlo, hi[0], lo[1], lo[2]);
            OCT_COLLECT_ITEM(1)
            OCT_FULL
        }
        if (n->m_item[2]) {
            SET3(nlo, hi[0], hi[1], lo[2]);
            OCT_COLLECT_ITEM(2)
            OCT_FULL
        }
        if (n->m_item[3]) {
            SET3(nlo, lo[0], hi[1], lo[2]);
            OCT_COLLECT_ITEM(3)
            OCT_FULL
        }
        if (n->m_item[4]) {
            SET3(nlo, lo[0], lo[1], hi[2]);
            OCT_COLLECT_ITEM(4)
            OCT_FULL
        }
        if (n->m_item[5]) {
            SET3(nlo, hi[0], lo[1], hi[2]);
            OCT_COLLECT_ITEM(5)
            OCT_FULL
        }
        if (n->m_item[6]) {
            SET3(nlo, hi[0], hi[1], hi[2]);
            OCT_COLLECT_ITEM(6)
            OCT_FULL
        }
        if (n->m_item[7]) {
            SET3(nlo, lo[0], hi[1], hi[2]);
            OCT_COLLECT_ITEM(7)
        }
    } else {
        if (n->m_child[0]) {
            SET3(nlo, lo[0], lo[1], lo[2]);
            SET3(nhi, mx, my, mz);
            OCT_COLLECT_CHILD(0)
            OCT_FULL
        }
        if (n->m_child[1]) {
            SET3(nlo, mx + 1, lo[1], lo[2]);
            SET3(nhi, hi[0], my, mz);
            OCT_COLLECT_CHILD(1)
            OCT_FULL
        }
        if (n->m_child[2]) {
            SET3(nlo, mx + 1, my + 1, lo[2]);
            SET3(nhi, hi[0], hi[1], mz);
            OCT_COLLECT_CHILD(2)
            OCT_FULL
        }
        if (n->m_child[3]) {
            SET3(nlo, lo[0], my + 1, lo[2]);
            SET3(nhi, mx, hi[1], mz);
            OCT_COLLECT_CHILD(3)
            OCT_FULL
        }
        if (n->m_child[4]) {
            SET3(nlo, lo[0], lo[1], mz + 1);
            SET3(nhi, mx, my, hi[2]);
            OCT_COLLECT_CHILD(4)
            OCT_FULL
        }
        if (n->m_child[5]) {
            SET3(nlo, mx + 1, lo[1], mz + 1);
            SET3(nhi, hi[0], my, hi[2]);
            OCT_COLLECT_CHILD(5)
            OCT_FULL
        }
        if (n->m_child[6]) {
            SET3(nlo, mx + 1, my + 1, mz + 1);
            SET3(nhi, hi[0], hi[1], hi[2]);
            OCT_COLLECT_CHILD(6)
            OCT_FULL
        }
        if (n->m_child[7]) {
            SET3(nlo, lo[0], my + 1, mz + 1);
            SET3(nhi, mx, hi[1], hi[2]);
            OCT_COLLECT_CHILD(7)
        }
    }
}

#define OCT_REMOVE_CHILD(i) \
    if (OCT_BOX_IN) { \
        LOG_100e2de0(n->m_child[i], depth - 1, nlo, nhi); \
        if (n->m_child[i]->m_n == 0) { \
            OCT_FreeNode(n->m_child[i]); \
            n->m_child[i] = 0; \
            n->m_n--; \
        } \
    }

// FUNCTION: LOGS 0x100e2de0
void LOG_100e2de0(s_OctNode *n, uint depth, uint *lo, uint *hi)
{
    uint nlo[3];
    uint nhi[3];
    uint mid[3];
    mid[0] = ((hi[0] - lo[0]) >> 1) + lo[0];
    mid[1] = ((hi[1] - lo[1]) >> 1) + lo[1];
    mid[2] = ((hi[2] - lo[2]) >> 1) + lo[2];
    if (depth == 0) {
        if (n->m_item[0]) {
            SET3(nlo, lo[0], lo[1], lo[2]);
            if (OCT_POINT_IN)
                LOG_100e2d40(n, 0);
        }
        if (n->m_item[1]) {
            SET3(nlo, hi[0], lo[1], lo[2]);
            if (OCT_POINT_IN)
                LOG_100e2d40(n, 1);
        }
        if (n->m_item[2]) {
            SET3(nlo, hi[0], hi[1], lo[2]);
            if (OCT_POINT_IN)
                LOG_100e2d40(n, 2);
        }
        if (n->m_item[3]) {
            SET3(nlo, lo[0], hi[1], lo[2]);
            if (OCT_POINT_IN)
                LOG_100e2d40(n, 3);
        }
        if (n->m_item[4]) {
            SET3(nlo, lo[0], lo[1], hi[2]);
            if (OCT_POINT_IN)
                LOG_100e2d40(n, 4);
        }
        if (n->m_item[5]) {
            SET3(nlo, hi[0], lo[1], hi[2]);
            if (OCT_POINT_IN)
                LOG_100e2d40(n, 5);
        }
        if (n->m_item[6]) {
            SET3(nlo, hi[0], hi[1], hi[2]);
            if (OCT_POINT_IN)
                LOG_100e2d40(n, 6);
        }
        if (n->m_item[7]) {
            SET3(nlo, lo[0], hi[1], hi[2]);
            if (OCT_POINT_IN)
                LOG_100e2d40(n, 7);
        }
    } else {
        if (n->m_child[0]) {
            SET3(nlo, lo[0], lo[1], lo[2]);
            SET3(nhi, mid[0], mid[1], mid[2]);
            OCT_REMOVE_CHILD(0)
        }
        if (n->m_child[1]) {
            SET3(nlo, mid[0] + 1, lo[1], lo[2]);
            SET3(nhi, hi[0], mid[1], mid[2]);
            OCT_REMOVE_CHILD(1)
        }
        if (n->m_child[2]) {
            SET3(nlo, mid[0] + 1, mid[1] + 1, lo[2]);
            SET3(nhi, hi[0], hi[1], mid[2]);
            OCT_REMOVE_CHILD(2)
        }
        if (n->m_child[3]) {
            SET3(nlo, lo[0], mid[1] + 1, lo[2]);
            SET3(nhi, mid[0], hi[1], mid[2]);
            OCT_REMOVE_CHILD(3)
        }
        if (n->m_child[4]) {
            SET3(nlo, lo[0], lo[1], mid[2] + 1);
            SET3(nhi, mid[0], mid[1], hi[2]);
            OCT_REMOVE_CHILD(4)
        }
        if (n->m_child[5]) {
            SET3(nlo, mid[0] + 1, lo[1], mid[2] + 1);
            SET3(nhi, hi[0], mid[1], hi[2]);
            OCT_REMOVE_CHILD(5)
        }
        if (n->m_child[6]) {
            SET3(nlo, mid[0] + 1, mid[1] + 1, mid[2] + 1);
            SET3(nhi, hi[0], hi[1], hi[2]);
            OCT_REMOVE_CHILD(6)
        }
        if (n->m_child[7]) {
            SET3(nlo, lo[0], mid[1] + 1, mid[2] + 1);
            SET3(nhi, mid[0], hi[1], hi[2]);
            OCT_REMOVE_CHILD(7)
        }
    }
}

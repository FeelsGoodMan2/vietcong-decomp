// logs.dll: loose octree of the sector library (0x100ffe60-0x10103720).
#include <stdlib.h>

struct s_OCT_vec {
    float x, y, z;
};

struct s_OCT_node {
    s_OCT_node *m_child[8];     // +0x00
    s_OCT_node *m_parent;       // +0x20
    struct s_OCT_ref *m_objs;   // +0x24
};

struct s_OCT_obj {
    s_OCT_node *m_root;         // +0x00
    int m_mark;                 // +0x04
    struct s_OCT_link *m_links; // +0x08
};

// object in a node
struct s_OCT_ref {
    s_OCT_obj *m_obj;           // +0x00
    s_OCT_ref *m_next;          // +0x04
};

// node of an object
struct s_OCT_link {
    s_OCT_node *m_node;         // +0x00
    s_OCT_link *m_next;         // +0x04
};

struct s_OCT_tree {
    s_OCT_vec m_pos;            // +0x00
    float m_size;               // +0x0c
    unsigned char m_depth;      // +0x10
    s_OCT_node *m_root;         // +0x14
};

extern void *g_10ff77b8;        // callback
extern s_OCT_obj *g_10ff77bc;
extern float g_10ff77c0;
extern s_OCT_vec g_10ff77c4;    // max
extern s_OCT_vec g_10ff77d0;    // min
extern int g_10ff77dc;          // query mark
extern int g_10ff77e0;          // trees
extern s_OCT_node *g_10ff77e4;  // free nodes
extern int g_10ff77e8;
extern int g_10ff77ec;
extern s_OCT_ref *g_10ff77f0;   // free refs
extern int g_10ff77f4;
extern int g_10ff77f8;
extern s_OCT_link *g_10ff77fc;  // free links
extern int g_10ff7800;
extern int g_10ff7804;
extern int g_10ff7848;

int LOG_10100020(s_OCT_node *n, float x, float y, float z, float size, unsigned char depth); // 0x10100020
int LOG_10102770(s_OCT_node *n, float x, float y, float z, float size); // 0x10102770
void LOG_1004f500(); // 0x1004f500
void LOG_1004f510(); // 0x1004f510
void LOG_100500c0(); // 0x100500c0
void LOG_100500d0(); // 0x100500d0

static inline void NODE_FREE(s_OCT_node *n)
{
    n->m_parent = g_10ff77e4;
    g_10ff77e4 = n;
    g_10ff77ec++;
}

static inline void REF_FREE(s_OCT_ref *n)
{
    n->m_next = g_10ff77f0;
    g_10ff77f0 = n;
    g_10ff77f8++;
}

static inline void LINK_FREE(s_OCT_link *n)
{
    n->m_next = g_10ff77fc;
    g_10ff77fc = n;
    g_10ff7804++;
}

// FUNCTION: LOGS 0x100ffe60
int LOG_100ffe60(s_OCT_tree *t, s_OCT_vec *pos, float size, unsigned char depth)
{
    t->m_pos = *pos;
    t->m_size = size;
    t->m_depth = depth;
    t->m_root = 0;
    g_10ff77e0++;
    return 0;
}

static inline s_OCT_node *OCT_NewNode()
{
    s_OCT_node *n;
    if (!g_10ff77e4) {
        n = (s_OCT_node *)malloc(sizeof(s_OCT_node));
        g_10ff77e8++;
    } else {
        n = g_10ff77e4;
        g_10ff77e4 = n->m_parent;
        g_10ff77ec--;
    }
    n->m_objs = 0;
    n->m_parent = 0;
    n->m_child[0] = 0;
    n->m_child[1] = 0;
    n->m_child[2] = 0;
    n->m_child[3] = 0;
    n->m_child[4] = 0;
    n->m_child[5] = 0;
    n->m_child[6] = 0;
    n->m_child[7] = 0;
    return n;
}

// FUNCTION: LOGS 0x100ffea0
int LOG_100ffea0(s_OCT_tree *t, s_OCT_obj *o, s_OCT_vec *p, float r)
{
    g_10ff77d0.x = p->x - r;
    g_10ff77d0.y = p->y - r;
    g_10ff77d0.z = p->z - r;
    g_10ff77c4.x = p->x + r;
    g_10ff77c4.y = p->y + r;
    g_10ff77c4.z = p->z + r;
    if (g_10ff77c4.x < t->m_pos.x - t->m_size || g_10ff77c4.y < t->m_pos.y - t->m_size ||
        g_10ff77c4.z < t->m_pos.z - t->m_size || t->m_pos.x + t->m_size < g_10ff77d0.x ||
        t->m_pos.y + t->m_size < g_10ff77d0.y || t->m_pos.z + t->m_size < g_10ff77d0.z)
        return -1;
    if (!t->m_root)
        t->m_root = OCT_NewNode();
    g_10ff77bc = o;
    g_10ff77c0 = r + r;
    o->m_mark = 0;
    o->m_links = 0;
    return LOG_10100020(t->m_root, t->m_pos.x, t->m_pos.x, t->m_pos.z, t->m_size, t->m_depth);
}

int LOG_101026d0(s_OCT_node *n);

// FUNCTION: LOGS 0x101025b0
int LOG_101025b0(s_OCT_tree *t, s_OCT_vec *p, float r, void *cb)
{
    if (t->m_root) {
        g_10ff77d0.x = p->x - r;
        g_10ff77d0.y = p->y - r;
        g_10ff77d0.z = p->z - r;
        g_10ff77c4.x = p->x + r;
        g_10ff77c4.y = p->y + r;
        g_10ff77c4.z = p->z + r;
        if (!(g_10ff77c4.x < t->m_pos.x - t->m_size || g_10ff77c4.y < t->m_pos.y - t->m_size ||
            g_10ff77c4.z < t->m_pos.z - t->m_size || t->m_pos.x + t->m_size < g_10ff77d0.x ||
            t->m_pos.y + t->m_size < g_10ff77d0.y || t->m_pos.z + t->m_size < g_10ff77d0.z)) {
            g_10ff77b8 = cb;
            if (++g_10ff77dc == 0)
                LOG_101026d0(t->m_root);
            return LOG_10102770(t->m_root, t->m_pos.x, t->m_pos.y, t->m_pos.z, t->m_size);
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x101026d0
int LOG_101026d0(s_OCT_node *n)
{
    for (s_OCT_ref *r = n->m_objs; r; r = r->m_next)
        r->m_obj->m_mark = 0;
    if (n->m_child[0])
        LOG_101026d0(n->m_child[0]);
    if (n->m_child[1])
        LOG_101026d0(n->m_child[1]);
    if (n->m_child[2])
        LOG_101026d0(n->m_child[2]);
    if (n->m_child[3])
        LOG_101026d0(n->m_child[3]);
    if (n->m_child[4])
        LOG_101026d0(n->m_child[4]);
    if (n->m_child[5])
        LOG_101026d0(n->m_child[5]);
    if (n->m_child[6])
        LOG_101026d0(n->m_child[6]);
    if (n->m_child[7])
        LOG_101026d0(n->m_child[7]);
    return 0;
}

// STUB: LOGS 0x101032e0 logic complete; ebx/edi swapped between object and link
int LOG_101032e0(s_OCT_tree *t, s_OCT_obj *o)
{
    s_OCT_node *n, *p;
    s_OCT_ref *r, *d;
    s_OCT_link *l;
    while (o->m_links) {
        l = o->m_links;
        o->m_links = l->m_next;
        n = l->m_node;
        r = n->m_objs;
        if (r->m_obj == o) {
            n->m_objs = r->m_next;
            REF_FREE(r);
        } else {
            while (r->m_next->m_obj != o)
                r = r->m_next;
            d = r->m_next;
            r->m_next = d->m_next;
            REF_FREE(d);
        }
        while (!n->m_objs && !n->m_child[0] && !n->m_child[1] && !n->m_child[2] && !n->m_child[3] &&
            !n->m_child[4] && !n->m_child[5] && !n->m_child[6] && !n->m_child[7]) {
            p = n->m_parent;
            if (!p) {
                NODE_FREE(t->m_root);
                t->m_root = 0;
                break;
            }
            if (p->m_child[0] == n) {
                NODE_FREE(p->m_child[0]);
                p->m_child[0] = 0;
            } else if (p->m_child[1] == n) {
                NODE_FREE(p->m_child[1]);
                p->m_child[1] = 0;
            } else if (p->m_child[2] == n) {
                NODE_FREE(p->m_child[2]);
                p->m_child[2] = 0;
            } else if (p->m_child[3] == n) {
                NODE_FREE(p->m_child[3]);
                p->m_child[3] = 0;
            } else if (p->m_child[4] == n) {
                NODE_FREE(p->m_child[4]);
                p->m_child[4] = 0;
            } else if (p->m_child[5] == n) {
                NODE_FREE(p->m_child[5]);
                p->m_child[5] = 0;
            } else if (p->m_child[6] == n) {
                NODE_FREE(p->m_child[6]);
                p->m_child[6] = 0;
            } else {
                NODE_FREE(p->m_child[7]);
                p->m_child[7] = 0;
            }
            n = p;
        }
        LINK_FREE(l);
    }
    return 0;
}

int LOG_10103660(s_OCT_node *n);

// FUNCTION: LOGS 0x10103550
int LOG_10103550(s_OCT_tree *t)
{
    if (t->m_root) {
        LOG_10103660(t->m_root);
        NODE_FREE(t->m_root);
        t->m_root = 0;
    }
    if (--g_10ff77e0 == 0) {
        while (g_10ff77e4) {
            s_OCT_node *n = g_10ff77e4;
            g_10ff77e4 = n->m_parent;
            free(n);
            g_10ff77e8--;
            g_10ff77ec--;
        }
        while (g_10ff77f0) {
            s_OCT_ref *n = g_10ff77f0;
            g_10ff77f0 = n->m_next;
            free(n);
            g_10ff77f4--;
            g_10ff77f8--;
        }
        while (g_10ff77fc) {
            s_OCT_link *n = g_10ff77fc;
            g_10ff77fc = n->m_next;
            free(n);
            g_10ff7800--;
            g_10ff7804--;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10103660
int LOG_10103660(s_OCT_node *n)
{
    for (int i = 0; i < 8; i++) {
        if (n->m_child[i]) {
            LOG_10103660(n->m_child[i]);
            NODE_FREE(n->m_child[i]);
        }
    }
    s_OCT_ref *r;
    while ((r = n->m_objs) != 0) {
        n->m_objs = r->m_next;
        s_OCT_obj *o = r->m_obj;
        s_OCT_link *l = o->m_links;
        if (l) {
            if (l->m_node == n) {
                o->m_links = l->m_next;
                LINK_FREE(l);
            } else {
                s_OCT_link *q = o->m_links;
                while (q->m_next) {
                    if (q->m_next->m_node == n) {
                        s_OCT_link *d = q->m_next;
                        q->m_next = d->m_next;
                        LINK_FREE(d);
                        break;
                    }
                    q = q->m_next;
                }
            }
        }
        REF_FREE(r);
    }
    return 0;
}

// FUNCTION: LOGS 0x10103720
int LOG_10103720()
{
    LOG_1004f500();
    LOG_100500c0();
    g_10ff7848++;
    return 0;
}

// FUNCTION: LOGS 0x10103740
int LOG_10103740()
{
    LOG_1004f510();
    LOG_100500d0();
    g_10ff7848--;
    return 0;
}

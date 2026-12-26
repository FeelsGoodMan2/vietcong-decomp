// logs.dll: loose octree of the sector library, insertion (0x10100020). See log_sw24_2.cpp.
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

// node of an object
struct s_OCT_link {
    s_OCT_node *m_node;         // +0x00
    s_OCT_link *m_next;         // +0x04
};

// object in a node
struct s_OCT_ref {
    s_OCT_obj *m_obj;           // +0x00
    s_OCT_ref *m_next;          // +0x04
};

extern s_OCT_obj *g_10ff77bc;   // object to insert
extern float g_10ff77c0;        // its diameter
extern s_OCT_vec g_10ff77c4;    // max
extern s_OCT_vec g_10ff77d0;    // min
extern s_OCT_node *g_10ff77e4;  // free nodes
extern int g_10ff77e8;
extern int g_10ff77ec;
extern s_OCT_ref *g_10ff77f0;   // free refs
extern int g_10ff77f4;
extern int g_10ff77f8;
extern s_OCT_link *g_10ff77fc;  // free links
extern int g_10ff7800;
extern int g_10ff7804;

static __forceinline s_OCT_node *OCT_NewNode(s_OCT_node *parent)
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
    n->m_parent = parent;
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

static __forceinline s_OCT_link *OCT_NewLink()
{
    s_OCT_link *l;
    if (!g_10ff77fc) {
        l = (s_OCT_link *)malloc(sizeof(s_OCT_link));
        g_10ff7800++;
    } else {
        l = g_10ff77fc;
        g_10ff77fc = l->m_next;
        g_10ff7804--;
    }
    return l;
}

static __forceinline s_OCT_ref *OCT_NewRef()
{
    s_OCT_ref *r;
    if (!g_10ff77f0) {
        r = (s_OCT_ref *)malloc(sizeof(s_OCT_ref));
        g_10ff77f4++;
    } else {
        r = g_10ff77f0;
        g_10ff77f0 = r->m_next;
        g_10ff77f8--;
    }
    return r;
}

#define NEED(i) \
    if (!n->m_child[i]) \
        n->m_child[i] = OCT_NewNode(n)

#define INSERT(i, sx, sy, sz) \
    LOG_10100020(n->m_child[i], (float)(x sx size), (float)(y sy size), (float)(z sz size), size, depth - 1)

#define INSERT0 INSERT(0, -, -, -)
#define INSERT1 INSERT(1, +, -, -)
#define INSERT2 INSERT(2, +, +, -)
#define INSERT3 INSERT(3, -, +, -)
#define INSERT4 INSERT(4, -, -, +)
#define INSERT5 INSERT(5, +, -, +)
#define INSERT6 INSERT(6, +, +, +)
#define INSERT7 INSERT(7, -, +, +)

// enters g_10ff77bc into every node of the wanted size that its box (g_10ff77d0 to g_10ff77c4) touches
// FUNCTION: LOGS 0x10100020
int LOG_10100020(s_OCT_node *n, float x, float y, float z, float size, unsigned char depth)
{
    if (g_10ff77c0 < size && depth > 0) {
        size *= 0.5f;
        if (g_10ff77c4.x < x) {
            if (g_10ff77c4.y < y) {
                if (g_10ff77c4.z < z) {
                    NEED(0);
                    INSERT0;
                } else if (g_10ff77d0.z > z) {
                    NEED(4);
                    INSERT4;
                } else {
                    NEED(0);
                    NEED(4);
                    INSERT0;
                    INSERT4;
                }
            } else if (g_10ff77d0.y > y) {
                if (g_10ff77c4.z < z) {
                    NEED(3);
                    INSERT3;
                } else if (g_10ff77d0.z > z) {
                    NEED(7);
                    INSERT7;
                } else {
                    NEED(3);
                    NEED(7);
                    INSERT3;
                    INSERT7;
                }
            } else {
                if (g_10ff77c4.z < z) {
                    NEED(0);
                    NEED(3);
                    INSERT0;
                    INSERT3;
                } else if (g_10ff77d0.z > z) {
                    NEED(4);
                    NEED(7);
                    INSERT4;
                    INSERT7;
                } else {
                    NEED(0);
                    NEED(3);
                    NEED(4);
                    NEED(7);
                    INSERT0;
                    INSERT3;
                    INSERT4;
                    INSERT7;
                }
            }
        } else if (g_10ff77d0.x > x) {
            if (g_10ff77c4.y < y) {
                if (g_10ff77c4.z < z) {
                    NEED(1);
                    INSERT1;
                } else if (g_10ff77d0.z > z) {
                    NEED(5);
                    INSERT5;
                } else {
                    NEED(1);
                    NEED(5);
                    INSERT1;
                    INSERT5;
                }
            } else if (g_10ff77d0.y > y) {
                if (g_10ff77c4.z < z) {
                    NEED(2);
                    INSERT2;
                } else if (g_10ff77d0.z > z) {
                    NEED(6);
                    INSERT6;
                } else {
                    NEED(2);
                    NEED(6);
                    INSERT2;
                    INSERT6;
                }
            } else {
                if (g_10ff77c4.z < z) {
                    NEED(1);
                    NEED(2);
                    INSERT1;
                    INSERT2;
                } else if (g_10ff77d0.z > z) {
                    NEED(5);
                    NEED(6);
                    INSERT5;
                    INSERT6;
                } else {
                    NEED(1);
                    NEED(2);
                    NEED(5);
                    NEED(6);
                    INSERT1;
                    INSERT2;
                    INSERT5;
                    INSERT6;
                }
            }
        } else {
            if (g_10ff77c4.y < y) {
                if (g_10ff77c4.z < z) {
                    NEED(0);
                    NEED(1);
                    INSERT0;
                    INSERT1;
                } else if (g_10ff77d0.z > z) {
                    NEED(4);
                    NEED(5);
                    INSERT4;
                    INSERT5;
                } else {
                    NEED(0);
                    NEED(1);
                    NEED(4);
                    NEED(5);
                    INSERT0;
                    INSERT1;
                    INSERT4;
                    INSERT5;
                }
            } else if (g_10ff77d0.y > y) {
                if (g_10ff77c4.z < z) {
                    NEED(2);
                    NEED(3);
                    INSERT2;
                    INSERT3;
                } else if (g_10ff77d0.z > z) {
                    NEED(6);
                    NEED(7);
                    INSERT6;
                    INSERT7;
                } else {
                    NEED(2);
                    NEED(3);
                    NEED(6);
                    NEED(7);
                    INSERT2;
                    INSERT3;
                    INSERT6;
                    INSERT7;
                }
            } else {
                if (g_10ff77c4.z < z) {
                    NEED(0);
                    NEED(1);
                    NEED(2);
                    NEED(3);
                    INSERT0;
                    INSERT1;
                    INSERT2;
                    INSERT3;
                } else if (g_10ff77d0.z > z) {
                    NEED(4);
                    NEED(5);
                    NEED(6);
                    NEED(7);
                    INSERT4;
                    INSERT5;
                    INSERT6;
                    INSERT7;
                } else {
                    NEED(0);
                    NEED(1);
                    NEED(2);
                    NEED(3);
                    NEED(4);
                    NEED(5);
                    NEED(6);
                    NEED(7);
                    INSERT0;
                    INSERT1;
                    INSERT2;
                    INSERT3;
                    INSERT4;
                    INSERT5;
                    INSERT6;
                    INSERT7;
                }
            }
        }
    } else {
        s_OCT_link *l;
        for (l = g_10ff77bc->m_links; l; l = l->m_next) {
            if (l->m_node == n)
                return 0;
        }
        l = OCT_NewLink();
        l->m_node = n;
        l->m_next = g_10ff77bc->m_links;
        g_10ff77bc->m_links = l;
        s_OCT_ref *r = OCT_NewRef();
        r->m_obj = g_10ff77bc;
        r->m_next = n->m_objs;
        n->m_objs = r;
    }
    return 0;
}

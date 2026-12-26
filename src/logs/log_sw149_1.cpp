// logs.dll: loose octree of the sector library, query (0x10102770). See log_sw24_2.cpp.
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

extern void *g_10ff77b8;        // callback
extern s_OCT_vec g_10ff77c4;    // max
extern s_OCT_vec g_10ff77d0;    // min
extern int g_10ff77dc;          // query mark

#define CHILD(i, sx, sy, sz) \
    if (n->m_child[i]) \
        LOG_10102770(n->m_child[i], (float)(x sx size), (float)(y sy size), (float)(z sz size), size)

#define CHILD0 CHILD(0, -, -, -)
#define CHILD1 CHILD(1, +, -, -)
#define CHILD2 CHILD(2, +, +, -)
#define CHILD3 CHILD(3, -, +, -)
#define CHILD4 CHILD(4, -, -, +)
#define CHILD5 CHILD(5, +, -, +)
#define CHILD6 CHILD(6, +, +, +)
#define CHILD7 CHILD(7, -, +, +)

// calls the callback once for every object in the nodes that the query box touches
// STUB: LOGS 0x10102770 logic complete; the original keeps four copies of a tail that ours merges
int LOG_10102770(s_OCT_node *n, float x, float y, float z, float size)
{
    for (s_OCT_ref *r = n->m_objs; r; r = r->m_next) {
        if (r->m_obj->m_mark != g_10ff77dc) {
            r->m_obj->m_mark = g_10ff77dc;
            ((void (*)(s_OCT_obj *))g_10ff77b8)(r->m_obj);
        }
    }
    size *= 0.5f;
    if (g_10ff77c4.x < x) {
        if (g_10ff77c4.y < y) {
            if (g_10ff77c4.z < z) {
                CHILD0;
            } else if (g_10ff77d0.z > z) {
                CHILD4;
            } else {
                CHILD0;
                CHILD4;
            }
        } else if (g_10ff77d0.y > y) {
            if (g_10ff77c4.z < z) {
                CHILD3;
            } else if (g_10ff77d0.z > z) {
                CHILD7;
            } else {
                CHILD3;
                CHILD7;
            }
        } else {
            if (g_10ff77c4.z < z) {
                CHILD0;
                CHILD3;
            } else if (g_10ff77d0.z > z) {
                CHILD4;
                CHILD7;
            } else {
                CHILD0;
                CHILD3;
                CHILD4;
                CHILD7;
            }
        }
    } else if (g_10ff77d0.x > x) {
        if (g_10ff77c4.y < y) {
            if (g_10ff77c4.z < z) {
                CHILD1;
            } else if (g_10ff77d0.z > z) {
                CHILD5;
            } else {
                CHILD1;
                CHILD5;
            }
        } else if (g_10ff77d0.y > y) {
            if (g_10ff77c4.z < z) {
                CHILD2;
            } else if (g_10ff77d0.z > z) {
                CHILD6;
            } else {
                CHILD2;
                CHILD6;
            }
        } else {
            if (g_10ff77c4.z < z) {
                CHILD1;
                CHILD2;
            } else if (g_10ff77d0.z > z) {
                CHILD5;
                CHILD6;
            } else {
                CHILD1;
                CHILD2;
                CHILD5;
                CHILD6;
            }
        }
    } else {
        if (g_10ff77c4.y < y) {
            if (g_10ff77c4.z < z) {
                CHILD0;
                CHILD1;
            } else if (g_10ff77d0.z > z) {
                CHILD4;
                CHILD5;
            } else {
                CHILD0;
                CHILD1;
                CHILD4;
                CHILD5;
            }
        } else if (g_10ff77d0.y > y) {
            if (g_10ff77c4.z < z) {
                CHILD2;
                CHILD3;
            } else if (g_10ff77d0.z > z) {
                CHILD6;
                CHILD7;
            } else {
                CHILD2;
                CHILD3;
                CHILD6;
                CHILD7;
            }
        } else {
            if (g_10ff77c4.z < z) {
                CHILD0;
                CHILD1;
                CHILD2;
                CHILD3;
            } else if (g_10ff77d0.z > z) {
                CHILD4;
                CHILD5;
                CHILD6;
                CHILD7;
            } else {
                CHILD0;
                CHILD1;
                CHILD2;
                CHILD3;
                CHILD4;
                CHILD5;
                CHILD6;
                CHILD7;
            }
        }
    }
    return 0;
}

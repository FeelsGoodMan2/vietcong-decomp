// logs.dll: lightmap unwrap of a whole model (groups of faces into UV meshes and pages).
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

inline c_Vector3 operator+(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

extern int g_1036f7b4;

struct s_LMG_app {
    int _00[19];
    unsigned char m_4c;         // +0x4c
};
extern s_LMG_app *g_10372924;

struct s_LogEdge;

class c_LogUvMesh {
public:
    int m_vertN;                // +0x00
    c_Vector3 *m_verts;         // +0x04
    int m_triN;                 // +0x08
    int *m_tris;                // +0x0c
    int *m_triIds;              // +0x10
    int m_nrmN;                 // +0x14
    int *m_nrms;                // +0x18
    int m_edgeN;                // +0x1c
    s_LogEdge *m_edges;         // +0x20
    int _24[7];
    c_LogUvMesh *m_next;        // +0x40
    c_LogUvMesh *m_prev;        // +0x44

    c_LogUvMesh()
    {
        m_vertN = 0;
        m_verts = 0;
        m_triN = 0;
        m_tris = 0;
        m_triIds = 0;
        m_nrmN = 0;
        m_nrms = 0;
        m_edges = 0;
        m_edgeN = 0;
        m_next = 0;
        m_prev = 0;
    }
    ~c_LogUvMesh() { Release(); }
    void Release(); // 0x1004b390
    void M_1004a4d0(); // 0x1004a4d0
};

class c_LogUvMeshList {
public:
    c_LogUvMesh *m_first;       // +0x00
    c_LogUvMeshList() : m_first(0) {}
    void Init() { memset(this, 0, sizeof(*this)); }
    ~c_LogUvMeshList()
    {
        while (m_first) {
            c_LogUvMesh *p = m_first;
            m_first = p->m_next;
            delete p;
        }
    }
    void Add(c_LogUvMesh *p)
    {
        p->m_next = m_first;
        p->m_prev = 0;
        if (m_first)
            m_first->m_prev = p;
        m_first = p;
    }
};

struct s_UvRect {
    int m_0;                    // +0x00  vertex index
    float m_4;                  // +0x04
    float m_8;                  // +0x08
    int _0c;
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    int _18;
    float m_1c;                 // +0x1c
    float m_20;                 // +0x20
    int _24;
    s_UvRect *m_28;             // +0x28
};

struct s_UvNode {
    int _00[9];
    s_UvNode *m_24;             // +0x24
};

class c_LogUvPage {
public:
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    s_UvRect *m_c;              // +0x0c
    s_UvNode *m_10;             // +0x10
    int _14[6];
    float m_2c;                 // +0x2c
    c_LogUvPage *m_30;          // +0x30
    int m_34;                   // +0x34

    ~c_LogUvPage()
    {
        m_0 = 0;
        m_4 = 0;
        m_8 = 0;
        while (m_c) {
            s_UvRect *p = m_c;
            m_c = p->m_28;
            delete p;
        }
        while (m_10) {
            s_UvNode *q = m_10;
            m_10 = q->m_24;
            delete q;
        }
        m_2c = -999.0f;
        m_30 = 0;
        m_34 = 0;
    }
};

class c_LogUvPageList {
public:
    int m_0;                    // +0x00
    c_LogUvPage *m_4;           // +0x04
    c_LogUvPageList()
    {
        m_0 = 0;
        m_4 = 0;
    }
    void Init() { memset(this, 0, sizeof(*this)); }
    ~c_LogUvPageList() { Clear(); }
    void Clear()
    {
        while (m_4) {
            c_LogUvPage *p = m_4;
            m_4 = p->m_30;
            delete p;
        }
        m_0 = 0;
    }
    int M_1004db80(c_LogUvMeshList *l, int a, int b, int c, int d, int e); // 0x1004db80
};

struct s_Item {
    int _00[0x38 / 4];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[(0x100 - 0x5c) / 4];
    int m_100;                  // +0x100
    int _104[6];
    float m_11c;                // +0x11c
    float m_120;                // +0x120
    float m_124;                // +0x124
    float m_128;                // +0x128
    float m_12c;                // +0x12c
    float m_130;                // +0x130
    int _134[(0x168 - 0x134) / 4];
};

struct s_FaceRef {
    int m_0;
    int _04[3];
};

struct s_FaceGroup {
    int m_n;
    s_FaceRef *m_p;
};

class c_LogUnwrap {
public:
    int m_0;                    // +0x00
    void M_1004e9e0(int n, s_Item *items, s_FaceGroup *g, c_LogUvMesh *m); // 0x1004e9e0
    int M_1004eeb0(int n, s_Item *items, s_FaceGroup *groups, int nGroups, int a5, int a6, int a7, int a8, int a9);
};

// FUNCTION: LOGS 0x1004eeb0
int c_LogUnwrap::M_1004eeb0(int n, s_Item *items, s_FaceGroup *groups, int nGroups, int a5, int a6, int a7, int a8, int a9)
{
    c_LogUvMeshList meshes;
    c_LogUvPageList pages;
    pages.Init();
    meshes.Init();
    char *used = new char[n];
    if (n > 0)
        memset(used, 0, n);
    int j;
    for (j = 0; j < nGroups; j++) {
        c_LogUvMesh *m = new c_LogUvMesh;
        M_1004e9e0(n, items, &groups[j], m);
        meshes.Add(m);
        m->M_1004a4d0();
        for (int i = 0; i < groups[j].m_n; i++)
            used[groups[j].m_p[i].m_0] = 1;
    }
    for (j = 0; j < n; j++) {
        if (!used[j]) {
            c_LogUvMesh *m = new c_LogUvMesh;
            m->m_vertN = 3;
            m->m_verts = new c_Vector3[3];
            m->m_verts[0] = items[j].m_pos;
            m->m_verts[1] = items[j].m_e1 + items[j].m_pos;
            m->m_verts[2] = items[j].m_e2 + items[j].m_pos;
            m->m_triN = 1;
            m->m_tris = new int[3];
            m->m_tris[0] = 0;
            m->m_tris[1] = 1;
            m->m_tris[2] = 2;
            m->m_triIds = new int[1];
            m->m_triIds[0] = j;
            m->m_nrmN = 3;
            m->m_nrms = new int[9];
            m->m_nrms[0] = 0;
            m->m_nrms[1] = 1;
            m->m_nrms[2] = 2;
            m->m_nrms[3] = 1;
            m->m_nrms[4] = 2;
            m->m_nrms[5] = 0;
            m->m_nrms[6] = 2;
            m->m_nrms[7] = 0;
            m->m_nrms[8] = 1;
            meshes.Add(m);
            m->M_1004a4d0();
            used[j] = 1;
        }
    }
    delete used;
    int saved = g_1036f7b4;
    g_1036f7b4 = m_0;
    pages.M_1004db80(&meshes, a5, a6, a7, a8, a9);
    g_1036f7b4 = saved;
    if (!(g_10372924->m_4c & 2)) {
        for (c_LogUvPage *p = pages.m_4; p; p = p->m_30) {
            for (s_UvRect *r = p->m_c; r; r = r->m_28) {
                items[r->m_0].m_11c = r->m_4;
                items[r->m_0].m_120 = r->m_8;
                items[r->m_0].m_124 = r->m_10 - r->m_4;
                items[r->m_0].m_128 = r->m_14 - r->m_8;
                items[r->m_0].m_12c = r->m_1c - r->m_4;
                items[r->m_0].m_130 = r->m_20 - r->m_8;
                items[r->m_0].m_100 = p->m_0;
            }
        }
    }
    pages.Clear();
    return 0;
}

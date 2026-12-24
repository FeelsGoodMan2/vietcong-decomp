// logs.dll: splitting a node of the collision octree into its eight children.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    int _24[10];
};

struct s_OctNode {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
    unsigned int m_nChild;      // +0x10
    s_OctNode **m_child;        // +0x14
    unsigned int m_nFace;       // +0x18
    c_cface **m_face;           // +0x1c
};

class c_COM_FaceOctTree {
public:
    s_OctNode *m_root;          // +0x00
    c_cface *m_face;            // +0x04
    unsigned int m_n;           // +0x08
    unsigned int m_max;         // +0x0c
    s_OctNode *m_10;            // +0x10
    int m_14;                   // +0x14
    s_OctNode **m_18;           // +0x18
    unsigned int m_1c;          // +0x1c
    c_cface **m_20;             // +0x20
    unsigned int m_24;          // +0x24
    c_Vector3 m_cell;           // +0x28
    c_Vector3 m_min;            // +0x34
    c_Vector3 m_maxv;           // +0x40

    void Build(); // 0x1003cb50
    void QuantizeBounds(); // 0x1003d0e0
    void BuildNode(s_OctNode *n, c_Vector3 c, float size, s_OctNode **list); // 0x1003d240
    void PackFaces(s_OctNode *n); // 0x1003d6e0

    __forceinline void PackFacesI(s_OctNode *n)
    {
        n->m_face = m_20 + m_24;
        m_24 += n->m_nFace;
        n->m_nFace = 0;
        for (unsigned int i = 0; i < n->m_nChild; i++)
            PackFaces(n->m_child[i]);
    }
};

extern HANDLE g_110cb9f0;

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)
struct s_OctFace {              // 0x0c bytes
    unsigned int m_i;           // +0x00
    int m_oct;                  // +0x04
    float m_d;                  // +0x08
};

extern float g_10175584[8][3];

static __forceinline float Dist2(const c_Vector3 &p, c_Vector3 v)
{
    float x = p.x - v.x;
    float y = p.y - v.y;
    float z = p.z - v.z;
    return x * x + y * y + z * z;
}

static __forceinline c_Vector3 Corner(const c_Vector3 &c, int o, float size)
{
    c_Vector3 p = c;
    p.x += size * g_10175584[o][0];
    p.y += size * g_10175584[o][1];
    p.z += size * g_10175584[o][2];
    return p;
}

// STUB: LOGS 0x1003d240 frame 0x84 vs 0x78, register choice; emutest OK
void c_COM_FaceOctTree::BuildNode(s_OctNode *n, c_Vector3 c, float size, s_OctNode **list)
{
    unsigned int nc = 0;
    size = (float)(size * 0.5);
    if (n->m_r == 0.0f) {
    }
    unsigned int cnt = 0;
    unsigned int i;
    for (i = 0; i < m_n; i++)
        if (list[i] == n)
            cnt++;
    s_OctFace *f = (s_OctFace *)NEW(cnt * sizeof(s_OctFace));
    unsigned int k = 0;
    for (i = 0; i < m_n; i++) {
        if (list[i] == n) {
            f[k].m_i = i;
            f[k].m_oct = -1;
            f[k].m_d = 3.4028235e38f;
            k++;
        }
    }
    float r = size * 2.5f;
    int o;
    for (o = 0; o < 8; o++) {
        c_Vector3 p = Corner(c, o, size);
        for (unsigned int j = 0; j < k; j++) {
            c_cface *face = &m_face[f[j].m_i];
            int v;
            for (v = 0; v < 3; v++)
                if (!(Dist2(p, face->m_v[v]) <= r * r))
                    break;
            if (v < 3)
                continue;
            float m = 0.0f;
            for (v = 0; v < 3; v++) {
                float d = Dist2(p, face->m_v[v]);
                if (d > m)
                    m = d;
            }
            if (m < f[j].m_d) {
                f[j].m_d = m;
                f[j].m_oct = o;
            }
        }
    }
    int count[8];
    memset(count, 0, sizeof(count));
    for (unsigned int j = 0; j < k; j++)
        if (f[j].m_oct != -1)
            count[f[j].m_oct]++;
    s_OctNode *child[8];
    for (o = 0; o < 8; o++) {
        if (count[o]) {
            c_Vector3 p = Corner(c, o, size);
            s_OctNode *q = &m_10[m_14++];
            q->m_pos = p;
            q->m_r = r;
            q->m_nChild = 0;
            q->m_face = 0;
            q->m_child = 0;
            q->m_nFace = 0;
            for (unsigned int j = 0; j < k; j++)
                if (f[j].m_oct == o)
                    list[f[j].m_i] = q;
            child[nc++] = q;
        }
    }
    if (f)
        HeapFree(g_110cb9f0, 0, f);
    s_OctNode **pc = child;
    for (o = 0; o < 8; o++)
        if (count[o])
            BuildNode(*pc++, Corner(c, o, size), size, list);
    n->m_nChild = nc;
    if (nc) {
        n->m_child = m_18 + m_1c;
        m_1c += nc;
        memcpy(n->m_child, child, nc * 4);
    }
}

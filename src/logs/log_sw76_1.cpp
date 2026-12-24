// logs.dll: building the collision octree.
#include <windows.h>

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
#define MAXF(a, b) ((a) > (b) ? (a) : (b))

void COM_INFW_SetText(char *fmt, ...); // 0x10138850

// FUNCTION: LOGS 0x1003cb50
void c_COM_FaceOctTree::Build()
{
    COM_INFW_SetText("c_COM_FaceOctTree::BuildOCT_cfaces(): Generating Collisions, phase 1");
    float minX, minY, minZ, maxX, maxY, maxZ;
    minX = minY = minZ = 3.4028235e38f;
    maxX = maxY = maxZ = -3.4028235e38f;
    c_cface *f = m_face;
    for (unsigned int i = 0; i < m_n; f++, i++) {
        for (int j = 0; j < 3; j++) {
            if (f->m_v[j].x < minX)
                minX = f->m_v[j].x;
            if (f->m_v[j].x > maxX)
                maxX = f->m_v[j].x;
            if (f->m_v[j].y < minY)
                minY = f->m_v[j].y;
            if (f->m_v[j].y > maxY)
                maxY = f->m_v[j].y;
            if (f->m_v[j].z < minZ)
                minZ = f->m_v[j].z;
            if (f->m_v[j].z > maxZ)
                maxZ = f->m_v[j].z;
        }
    }
    m_cell.x = (maxX - minX) * 1.52592547e-05f;
    if (m_cell.x < 1e-6f)
        m_cell.x = 1e-6f;
    m_cell.y = (maxY - minY) * 1.52592547e-05f;
    if (m_cell.y < 1e-6f)
        m_cell.y = 1e-6f;
    m_cell.z = (maxZ - minZ) * 1.52592547e-05f;
    if (m_cell.z < 1e-6f)
        m_cell.z = 1e-6f;
    m_min.x = minX;
    m_min.y = minY;
    m_min.z = minZ;
    m_maxv.x = maxX;
    m_maxv.y = maxY;
    m_maxv.z = maxZ;
    QuantizeBounds();

    s_OctNode **list = (s_OctNode **)NEW(m_n * 4);
    c_Vector3 c;
    c.x = (maxX + minX) * 0.5f;
    c.y = (maxY + minY) * 0.5f;
    c.z = (maxZ + minZ) * 0.5f;
    float size = MAXF(MAXF(maxX - c.x, maxY - c.y), maxZ - c.z);

    FREE(m_10);
    s_OctNode *o = (s_OctNode *)NEW(0x30d400);
    m_10 = o;
    m_14 = 1;
    o->m_r = size * 1.41999996f;
    o->m_pos = c;
    o->m_nChild = 0;
    o->m_face = 0;
    o->m_child = 0;
    o->m_nFace = 0;
    m_root = o;
    for (unsigned int k = 0; k < m_n; k++)
        list[k] = m_root;
    FREE(m_18);
    m_18 = (s_OctNode **)NEW(0x61a80);
    m_1c = 0;
    COM_INFW_SetText("c_COM_FaceOctTree::BuildOCT_cfaces(): Generating Collisions, phase 2");
    BuildNode(m_root, c, size, list);
    COM_INFW_SetText("c_COM_FaceOctTree::BuildOCT_cfaces(): Generating Collisions, phase 3");
    for (unsigned int a = 0; a < m_n; a++)
        list[a]->m_nFace++;
    COM_INFW_SetText("c_COM_FaceOctTree::BuildOCT_cfaces(): Generating Collisions, phase 4");
    unsigned int n = m_n;
    FREE(m_20);
    m_20 = (c_cface **)NEW(n * 4);
    m_24 = 0;
    COM_INFW_SetText("c_COM_FaceOctTree::BuildOCT_cfaces(): Generating Collisions, phase 5");
    PackFacesI(m_root);
    COM_INFW_SetText("c_COM_FaceOctTree::BuildOCT_cfaces(): Organising Collisions");
    for (unsigned int b = 0; b < m_n; b++) {
        list[b]->m_face[list[b]->m_nFace] = &m_face[b];
        list[b]->m_nFace++;
    }
    if (list)
        HeapFree(g_110cb9f0, 0, list);
    COM_INFW_SetText("c_COM_FaceOctTree::BuildOCT_cfaces(): Generating Collisions, done");
}

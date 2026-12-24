// logs.dll: lightmap unwrap of one face group into a UV mesh.
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

struct s_Item;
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

    void M_1004b380(); // 0x1004b380
};

struct s_FaceRef {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
};

struct s_FaceGroup {
    int m_n;
    s_FaceRef *m_p;
};

struct s_UnwrapTri {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
};

class c_LogUnwrap {
public:
    int m_0;                    // +0x00
    c_Vector3 *m_verts;         // +0x04
    s_UnwrapTri *m_tris;        // +0x08
    int *m_ids;                 // +0x0c
    int m_vertN;                // +0x10
    int m_triN;                 // +0x14
    s_FaceGroup *m_group;       // +0x18
    int m_itemN;                // +0x1c
    s_Item *m_items;            // +0x20

    void M_1004e9e0(int n, s_Item *items, s_FaceGroup *g, c_LogUvMesh *m); // 0x1004e9e0
    void M_1004e7f0(int i); // 0x1004e7f0
};

// STUB: LOGS 0x1004e9e0 99.7%, four SIB operand orders; emutest OK
void c_LogUnwrap::M_1004e9e0(int n, s_Item *items, s_FaceGroup *g, c_LogUvMesh *m)
{
    m_verts = new c_Vector3[g->m_n * 3];
    m_tris = (s_UnwrapTri *)operator new(g->m_n * sizeof(s_UnwrapTri));
    m_ids = (int *)operator new(g->m_n * sizeof(int));
    memset(m_verts, 0, g->m_n * 3 * sizeof(c_Vector3));
    memset(m_tris, 0, g->m_n * sizeof(s_UnwrapTri));
    int i;
    for (i = 0; i < g->m_n; i++)
        m_ids[i] = g->m_p[i].m_0;
    for (i = 0; i < g->m_n; i++) {
        g->m_p[i].m_0 = i;
        int j;
        for (j = 0; j < g->m_n; j++) {
            int &r = g->m_p[i].m_4;
            if (r == m_ids[j]) {
                r = j;
                break;
            }
        }
        for (j = 0; j < g->m_n; j++) {
            int &r = g->m_p[i].m_8;
            if (r == m_ids[j]) {
                r = j;
                break;
            }
        }
        for (j = 0; j < g->m_n; j++) {
            int &r = g->m_p[i].m_c;
            if (r == m_ids[j]) {
                r = j;
                break;
            }
        }
    }
    m_itemN = n;
    m_vertN = 0;
    m_triN = 0;
    m_group = g;
    m_items = items;
    M_1004e7f0(0);

    m->m_vertN = m_vertN;
    m->m_verts = new c_Vector3[m_vertN];
    for (i = 0; i < m_vertN; i++)
        m->m_verts[i] = m_verts[i];
    m->m_triN = m_triN;
    m->m_tris = (int *)operator new(m_triN * 3 * sizeof(int));
    m->m_triIds = (int *)operator new(m_triN * sizeof(int));
    s_UnwrapTri *&t = m_tris;
    for (i = 0; i < m_triN; i++) {
        m->m_tris[i * 3] = t[i].m_0;
        m->m_tris[i * 3 + 1] = t[i].m_4;
        m->m_tris[i * 3 + 2] = t[i].m_8;
        m->m_triIds[i] = m_ids[g->m_p[i].m_0];
    }
    m->m_nrmN = 0;
    for (i = 0; i < g->m_n; i++) {
        if (g->m_p[i].m_4 < 0)
            m->m_nrmN++;
        if (g->m_p[i].m_8 < 0)
            m->m_nrmN++;
        if (g->m_p[i].m_c < 0)
            m->m_nrmN++;
    }
    m->m_nrms = (int *)operator new(m->m_nrmN * 3 * sizeof(int));
    int k = 0;
    for (i = 0; i < g->m_n; i++) {
        if (g->m_p[i].m_4 < 0) {
            m->m_nrms[k++] = m_tris[g->m_p[i].m_0].m_0;
            m->m_nrms[k++] = m_tris[g->m_p[i].m_0].m_4;
            m->m_nrms[k++] = m_tris[g->m_p[i].m_0].m_8;
        }
        if (g->m_p[i].m_8 < 0) {
            m->m_nrms[k++] = m_tris[g->m_p[i].m_0].m_4;
            m->m_nrms[k++] = m_tris[g->m_p[i].m_0].m_8;
            m->m_nrms[k++] = m_tris[g->m_p[i].m_0].m_0;
        }
        if (g->m_p[i].m_c < 0) {
            m->m_nrms[k++] = m_tris[g->m_p[i].m_0].m_8;
            m->m_nrms[k++] = m_tris[g->m_p[i].m_0].m_0;
            m->m_nrms[k++] = m_tris[g->m_p[i].m_0].m_4;
        }
    }
    for (i = 0; i < g->m_n; i++) {
        g->m_p[i].m_0 = m_ids[g->m_p[i].m_0];
        if (g->m_p[i].m_4 >= 0)
            g->m_p[i].m_4 = m_ids[g->m_p[i].m_4];
        if (g->m_p[i].m_8 >= 0)
            g->m_p[i].m_8 = m_ids[g->m_p[i].m_8];
        if (g->m_p[i].m_c >= 0)
            g->m_p[i].m_c = m_ids[g->m_p[i].m_c];
    }
    operator delete(m_tris);
    operator delete(m_verts);
    operator delete(m_ids);
    m->M_1004b380();
}

// logs.dll: moving a chart of the lightmap unwrap onto a page.
#include <windows.h>

struct s_LogV3 {
    float x, y, z;
    s_LogV3() {}
};

struct s_LogTri {
    int v[3];
};

class c_LogUvMesh {
public:
    int m_vertN;                // +0x00
    s_LogV3 *m_verts;           // +0x04
    int m_triN;                 // +0x08
    s_LogTri *m_tris;           // +0x0c
    int *m_triIds;              // +0x10
    int m_nrmN;                 // +0x14
    s_LogTri *m_nrms;           // +0x18  (index triples)
    int _1c[2];
    s_LogV3 m_min;              // +0x24
    s_LogV3 m_max;              // +0x30
    float m_area;               // +0x3c
    c_LogUvMesh *m_next;        // +0x40
    c_LogUvMesh *m_prev;        // +0x44

    ~c_LogUvMesh() { Release(); }
    void Release(); // 0x1004b390
};

class c_LogUvMeshList {
public:
    c_LogUvMesh *m_first;       // +0x00
};

struct s_LogFace {              // 0x30 bytes
    int m_id;                   // +0x00
    s_LogV3 m_v[3];             // +0x04
    s_LogFace *m_next;          // +0x28
    s_LogFace *m_prev;          // +0x2c
};

struct s_LogHole {              // 0x2c bytes
    s_LogV3 m_v[3];             // +0x00
    s_LogHole *m_next;          // +0x24
    s_LogHole *m_prev;          // +0x28
};

struct s_LMG_app {
    int _00[19];
    unsigned char m_4c;         // +0x4c
};

extern int g_1036f7b4;
#define g_1036f7b4 (*(void (**)(int id))&g_1036f7b4)
extern s_LMG_app *g_10372924;

class c_LogUvPacker {
public:
    int _00[3];
    s_LogFace *m_faces;         // +0x0c
    s_LogHole *m_holes;         // +0x10
    s_LogV3 m_min;              // +0x14
    s_LogV3 m_max;              // +0x20
    float m_area;               // +0x2c

    void M_1004bf50(c_LogUvMesh *m, int a, int b, void *margin, int c); // 0x1004bf50
    int M_1004ba60(c_LogUvMeshList *l, c_LogUvMesh *m, int a, int b, void *out, int flags);
};

static __inline float LOG_Min(const float &a, const float &b) { return a < b ? a : b; }
static __inline float LOG_Max(const float &a, const float &b) { return a > b ? a : b; }

// FUNCTION: LOGS 0x1004ba60
int c_LogUvPacker::M_1004ba60(c_LogUvMeshList *l, c_LogUvMesh *m, int a, int b, void *out, int flags)
{
    if (b) {
        M_1004bf50(m, a, b, out, flags);
        for (s_LogHole *h = m_holes; h; h = h->m_next) {
            if (h == (s_LogHole *)b) {
                if (h->m_next)
                    h->m_next->m_prev = h->m_prev;
                if (h->m_prev)
                    h->m_prev->m_next = h->m_next;
                else
                    m_holes = h->m_next;
                delete h;
                break;
            }
        }
    }
    int i;
    for (i = 0; i < m->m_triN; i++) {
        s_LogFace *f = new s_LogFace;
        f->m_v[0] = m->m_verts[m->m_tris[i].v[0]];
        f->m_v[1] = m->m_verts[m->m_tris[i].v[1]];
        f->m_v[2] = m->m_verts[m->m_tris[i].v[2]];
        f->m_id = m->m_triIds[i];
        f->m_next = m_faces;
        f->m_prev = 0;
        if (m_faces)
            m_faces->m_prev = f;
        m_faces = f;
        if (g_1036f7b4) {
            g_1036f7b4(f->m_id);
            if (g_10372924->m_4c & 2)
                break;
        }
    }
    if (!(g_10372924->m_4c & 2)) {
        for (i = 0; i < m->m_nrmN; i++) {
            if (i != a) {
                s_LogHole *h = new s_LogHole;
                h->m_v[0] = m->m_verts[m->m_nrms[i].v[0]];
                h->m_v[1] = m->m_verts[m->m_nrms[i].v[1]];
                h->m_v[2] = m->m_verts[m->m_nrms[i].v[2]];
                h->m_next = m_holes;
                h->m_prev = 0;
                if (m_holes)
                    m_holes->m_prev = h;
                m_holes = h;
            }
        }
        if (m->m_next)
            m->m_next->m_prev = m->m_prev;
        if (m->m_prev)
            m->m_prev->m_next = m->m_next;
        else
            l->m_first = m->m_next;
        if (*(unsigned int *)&m_area == 0xc479c000) {
            m_min = m->m_min;
            m_max = m->m_max;
            m_area = m->m_area;
        } else {
            m_min.x = LOG_Min(m_min.x, m->m_min.x);
            m_min.y = LOG_Min(m_min.y, m->m_min.y);
            m_min.z = 0;
            m_max.x = LOG_Max(m_max.x, m->m_max.x);
            m_max.y = LOG_Max(m_max.y, m->m_max.y);
            m_max.z = 0;
            m_area += m->m_area;
        }
        delete m;
    }
    return 0;
}

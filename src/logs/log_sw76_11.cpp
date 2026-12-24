// logs.dll: lightmap unwrap, filling one page with meshes.

struct s_LogV3 {
    float x, y, z;
    s_LogV3() {}
};

class c_LogUvMesh {
public:
    int _00[5];
    int m_nrmN;                 // +0x14
    int _18[10];
    c_LogUvMesh *m_next;        // +0x40
    int m_44;                   // +0x44
};

class c_LogUvMeshList {
public:
    c_LogUvMesh *m_first;       // +0x00
};

struct s_LogUvTri {             // 0x2c bytes
    int m_0;                    // +0x00
    s_LogV3 m_v[3];             // +0x04
    s_LogUvTri *m_next;         // +0x28
};

struct s_LogUvEdge {            // 0x2c bytes
    s_LogV3 m_v[3];             // +0x00
    s_LogUvEdge *m_next;        // +0x24
    s_LogUvEdge *m_prev;        // +0x28
};

struct s_LMG_app {
    int _00[19];
    unsigned long m_flags;      // +0x4c
};

extern s_LMG_app *g_10372924;

class c_LogUvPacker {
public:
    int m_0;                    // +0x00
    float m_w;                  // +0x04
    float m_h;                  // +0x08
    s_LogUvTri *m_tris;         // +0x0c
    s_LogUvEdge *m_edges;       // +0x10
    s_LogV3 m_min;              // +0x14
    s_LogV3 m_max;              // +0x20

    int M_1004b440(c_LogUvMeshList *l, float margin, float maxW, float maxH, int tries);
    int M_1004ba60(c_LogUvMeshList *l, c_LogUvMesh *m, int a, int b, float margin, int flags); // 0x1004ba60
    int M_1004b8d0(c_LogUvMeshList *l, float margin); // 0x1004b8d0
    float M_1004bd70(c_LogUvMesh &src, int a, int b, float margin, int c, float maxW, float maxH, float best); // 0x1004bd70

    __forceinline s_LogUvEdge *AddEdge(float x0, float y0, float x1, float y1, float x2, float y2)
    {
        s_LogUvEdge *e = (s_LogUvEdge *)operator new(sizeof(s_LogUvEdge));
        e->m_v[0].x = x0;
        e->m_v[0].y = y0;
        e->m_v[0].z = 0;
        e->m_v[1].x = x1;
        e->m_v[1].y = y1;
        e->m_v[1].z = 0;
        e->m_v[2].x = x2;
        e->m_v[2].y = y2;
        e->m_v[2].z = 0;
        e->m_next = m_edges;
        e->m_prev = 0;
        if (m_edges)
            m_edges->m_prev = e;
        m_edges = e;
        return e;
    }
};

// STUB: LOGS 0x1004b440 store order of the zero z and ed[] slot timing in the four node inits
int c_LogUvPacker::M_1004b440(c_LogUvMeshList *l, float margin, float maxW, float maxH, int tries)
{
    M_1004b8d0(l, margin);
    do {
        s_LogV3 a = m_min;
        a.x -= margin;
        a.y -= margin;
        s_LogV3 b = m_max;
        b.x += margin;
        b.y += margin;
        float best = 0;
        s_LogUvEdge *ed[4];
        ed[0] = AddEdge(a.x, a.y, b.x, a.y, a.x, b.y);
        ed[1] = AddEdge(b.x, a.y, b.x, b.y, a.x, a.y);
        ed[2] = AddEdge(b.x, b.y, a.x, b.y, b.x, a.y);
        ed[3] = AddEdge(a.x, b.y, a.x, a.y, b.x, b.y);
        int count = 0;
        c_LogUvMesh *bestM;
        s_LogUvEdge *bestE;
        int bestI;
        char type;
        c_LogUvMesh *m = l->m_first;
        if (!m)
            break;
        for (; m; m = m->m_next) {
            for (s_LogUvEdge *e = m_edges; e; e = e->m_next) {
                for (int i = 0; i < m->m_nrmN; i++) {
                    float s = M_1004bd70(*m, i, (int)e, margin, 'A', maxW, maxH, best);
                    if (s > best) {
                        best = s;
                        bestE = e;
                        bestM = m;
                        bestI = i;
                        type = 'A';
                    }
                    if (++count >= tries)
                        goto done;
                    s = M_1004bd70(*m, i, (int)e, margin, 'B', maxW, maxH, best);
                    if (s > best) {
                        best = s;
                        bestE = e;
                        bestM = m;
                        bestI = i;
                        type = 'B';
                    }
                    if (++count >= tries)
                        goto done;
                    s = M_1004bd70(*m, i, (int)e, margin, 'X', maxW, maxH, best);
                    if (s > best) {
                        best = s;
                        bestE = e;
                        bestM = m;
                        bestI = i;
                        type = 'X';
                    }
                    if (++count >= tries)
                        goto done;
                }
            }
        }
    done:
        if (best == 0.0f)
            break;
        for (int k = 0; k < 4; k++) {
            s_LogUvEdge *d = ed[k];
            if (bestE != d) {
                if (d->m_next)
                    d->m_next->m_prev = d->m_prev;
                if (d->m_prev)
                    d->m_prev->m_next = d->m_next;
                else
                    m_edges = d->m_next;
                operator delete(d);
            }
        }
        M_1004ba60(l, bestM, bestI, (int)bestE, margin, type);
    } while (!(g_10372924->m_flags & 2));
    if (!(g_10372924->m_flags & 2)) {
        s_LogV3 a = m_min;
        a.x -= margin;
        a.y -= margin;
        s_LogV3 b = m_max;
        b.x += margin;
        b.y += margin;
        for (s_LogUvTri *t = m_tris; t; t = t->m_next) {
            t->m_v[0].x -= a.x;
            t->m_v[0].y -= a.y;
            t->m_v[0].z -= a.z;
            t->m_v[1].x -= a.x;
            t->m_v[1].y -= a.y;
            t->m_v[1].z -= a.z;
            t->m_v[2].x -= a.x;
            t->m_v[2].y -= a.y;
            t->m_v[2].z -= a.z;
        }
        m_w = b.x - a.x;
        m_h = b.y - a.y;
    }
    return 0;
}

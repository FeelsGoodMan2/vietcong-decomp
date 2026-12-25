// logs.dll: lightmap unwrap, fit every UV mesh into a page and pack the meshes into new pages.
#include <math.h>
#include <string.h>

struct s_LogV3 {
    float x, y, z;
    s_LogV3() {}
};

struct s_LogEdge {
    int v[2];
};

class c_LogUvMesh {
public:
    int m_vertN;                // +0x00
    s_LogV3 *m_verts;           // +0x04
    int m_triN;                 // +0x08
    int *m_tris;                // +0x0c
    int *m_triIds;              // +0x10
    int m_nrmN;                 // +0x14
    int *m_nrms;                // +0x18
    int m_edgeN;                // +0x1c
    s_LogEdge *m_edges;         // +0x20
    s_LogV3 m_min;              // +0x24
    s_LogV3 m_max;              // +0x30
    float m_area;               // +0x3c
    c_LogUvMesh *m_next;        // +0x40
    c_LogUvMesh *m_prev;        // +0x44
    int Bounds(); // 0x1004aec0
    int Area(); // 0x1004af60
    void FitScale(float max, float unused); // 0x1004b070
    int FitRotate(float max); // 0x1004b1c0
    float ShortestEdge(int *idx); // 0x1004d5e0
    int M_1004d690(float margin, float maxW, float maxH); // 0x1004d690
};

class c_Poly {
public:
    void M_1004da70(int e); // 0x1004da70
};

class c_LogUvMeshList {
public:
    c_LogUvMesh *m_first;       // +0x00
};

struct s_LMG_app {
    int _00[19];
    unsigned char m_4c;         // +0x4c
};
extern s_LMG_app *g_10372924;

struct s_Mat {
    float m[4][4];
    void Unit()
    {
        memset(this, 0, sizeof(*this));
        m[0][0] = 1.0f;
        m[1][1] = 1.0f;
        m[2][2] = 1.0f;
        m[3][3] = 1.0f;
    }
};

class c_LogMat4 {
public:
    float m[4][4];
    c_LogMat4() { Identity(); }
    void Identity(); // 0x1002e4c0
    c_LogMat4 &Mul(float *b); // 0x1004c980
};

static inline s_Mat LOG_MatMul(const s_Mat &a, const s_Mat &b)
{
    s_Mat r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += a.m[i][k] * b.m[k][j];
    return r;
}

static inline void LOG_Transform(s_LogV3 &v, const s_Mat &t)
{
    float w = 1.0f / (t.m[0][3] * v.x + t.m[1][3] * v.y + t.m[2][3] * v.z + t.m[3][3]);
    float x = (t.m[0][0] * v.x + t.m[1][0] * v.y + t.m[2][0] * v.z + t.m[3][0]) * w;
    float y = (t.m[0][1] * v.x + t.m[1][1] * v.y + t.m[2][1] * v.z + t.m[3][1]) * w;
    float z = (t.m[0][2] * v.x + t.m[1][2] * v.y + t.m[2][2] * v.z + t.m[3][2]) * w;
    v.x = x;
    v.y = y;
    v.z = z;
}

class c_LogUvPacker {
public:
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
    int m_10;                   // +0x10
    int _14[6];
    float m_2c;                 // +0x2c
    c_LogUvPacker *m_30;        // +0x30
    c_LogUvPacker *m_34;        // +0x34

    c_LogUvPacker(int &count)
    {
        m_0 = count++;
        m_4 = 0;
        m_8 = 0;
        m_c = 0;
        m_10 = 0;
        m_2c = -999.0f;
        m_30 = 0;
        m_34 = 0;
    }
    int M_1004b440(c_LogUvMeshList *l, float margin, float maxW, float maxH, int tries); // 0x1004b440
};

class c_LogUvPageList {
public:
    int m_0;                    // +0x00
    c_LogUvPacker *m_4;         // +0x04
    // margin, width, height and the minimum edge are floats passed through int parameters
    int M_1004db80(c_LogUvMeshList *l, int a, int b, int c, int d, int e);
};

// STUB: LOGS 0x1004db80 matrix temporaries and register allocation
int c_LogUvPageList::M_1004db80(c_LogUvMeshList *l, int a, int b, int c, int d, int e)
{
    float margin = *(float *)&a;
    float maxW = *(float *)&b;
    float maxH = *(float *)&c;
    float minEdge = *(float *)&d;

    for (c_LogUvMesh *m = l->m_first; m; m = m->m_next) {
        if (m->m_edges) {
            m->Area();
            float area = m->m_area;
            unsigned int tries = 0;
            float len;
            int idx;
            int i;
            while ((len = m->ShortestEdge(&idx)) < minEdge) {
                ((c_Poly *)m)->M_1004da70(idx);
                len = minEdge / len;
                for (i = 0; i < m->m_vertN; i++)
                    m->m_verts[i].x *= len;
            }
            if (m->M_1004d690(margin, maxW, maxH)) {
                do {
                    if (tries > 20)
                        break;
                    m->Area();
                    if (fabs(area - m->m_area) < 1.0f && tries > 2)
                        break;
                    area = m->m_area;
                    tries++;
                    int idx2;
                    len = m->ShortestEdge(&idx2);
                    if (!(len < minEdge))
                        break;
                    ((c_Poly *)m)->M_1004da70(idx2);
                    len = minEdge / len;
                    for (i = 0; i < m->m_vertN; i++)
                        m->m_verts[i].x *= len;
                } while (m->M_1004d690(margin, maxW, maxH));
            }
        } else {
            for (;;) {
                int five = 5;
                m->FitScale(minEdge, *(float *)&five);
                m->Bounds();
                s_LogV3 min = m->m_min;
                s_LogV3 max = m->m_max;
                min.x -= margin;
                min.y -= margin;
                max.x += margin;
                max.y += margin;
                float w = max.x - min.x;
                if (fabs(w - maxW) < 0.00009 && fabs(max.y - min.y - maxH) < 0.00009)
                    break;
                if (!(w > maxW) && !(max.y - min.y > maxH))
                    break;
                float sx = maxW / w;
                if (!(sx < 1.0f))
                    sx = 1.0f;
                float sy = maxH / (max.y - min.y);
                if (!(sy < 1.0f))
                    sy = 1.0f;

                s_Mat t;
                t.Unit();
                c_LogMat4 back;
                back.Identity();
                back.m[3][0] = -min.x;
                back.m[3][1] = -min.y;
                back.m[3][2] = -min.z;
                ((c_LogMat4 &)t).Mul(&back.m[0][0]);

                s_Mat scale;
                scale.Unit();
                scale.m[0][0] = sx;
                scale.m[1][1] = sy;
                s_Mat t2;
                t2.Unit();
                c_LogMat4 fwd;
                fwd.Identity();
                fwd.m[3][0] = sx * min.x;
                fwd.m[3][1] = sy * min.y;
                fwd.m[3][2] = min.z;
                ((c_LogMat4 &)t2).Mul(&fwd.m[0][0]);

                s_Mat res = LOG_MatMul(LOG_MatMul(t, scale), t2);
                for (int i = 0; i < m->m_vertN; i++)
                    LOG_Transform(m->m_verts[i], res);
                if (!m->FitRotate(minEdge))
                    break;
            }
        }
        m->Bounds();
        m->Area();
    }

    if (l->m_first) {
        do {
            c_LogUvPacker *p = new c_LogUvPacker(m_0);
            p->m_30 = m_4;
            p->m_34 = 0;
            if (m_4)
                m_4->m_34 = p;
            m_4 = p;
            p->M_1004b440(l, margin, maxW, maxH, e);
            if (g_10372924->m_4c & 2)
                break;
        } while (l->m_first);
    }
    return m_0;
}

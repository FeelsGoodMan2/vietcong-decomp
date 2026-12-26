// logs.dll: collision faces of dummy nodes.
#include <windows.h>
#include <math.h>
#include <float.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_cfacePair {
    short m_a;
    short m_b;
};

struct s_cfaceDum {             // 0x4c bytes
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    float m_d;                  // +0x30
    int _34[3];
    s_cfacePair m_adj[3];       // +0x40
};

struct s_cfaceBox {
    float m_minX, m_maxX;
    float m_minY, m_maxY;
    float m_minZ, m_maxZ;
};

struct s_cfaceSet {             // 0x10 bytes
    int m_n;                    // +0x00
    s_cfaceDum *m_face;         // +0x04
    int m_8;                    // +0x08
    s_cfaceBox *m_box;          // +0x0c
};

struct s_NOD {
    int _00[18];
    s_cfaceSet *m_faces;        // +0x48
};

extern HANDLE g_110cb9f0;
extern int g_101733d4[4][3];    // tetrahedron faces

// STUB: LOGS 0x10002490 register use and normalize
void BES_NOD_DUM_Fill_nod_cface(s_NOD *n, float size)
{
    n->m_faces = (s_cfaceSet *)HeapAlloc(g_110cb9f0, 0, sizeof(s_cfaceSet));
    n->m_faces->m_8 = 1;
    float minX = FLT_MAX, maxX = -FLT_MAX;
    float minY = FLT_MAX, maxY = -FLT_MAX;
    float minZ = FLT_MAX, maxZ = -FLT_MAX;
    c_Vector3 v[4];
    int i;
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            v[i].x = -1.0f;
            v[i].y = -0.577350259f;
            v[i].z = -0.54429996f;
            break;
        case 1:
            v[i].x = 1.0f;
            v[i].y = -0.577350259f;
            v[i].z = -0.54429996f;
            break;
        case 2:
            v[i].x = 0;
            v[i].y = 1.15470052f;
            v[i].z = -0.54429996f;
            break;
        case 3:
            v[i].x = 0;
            v[i].y = 0;
            v[i].z = 1.08859992f;
            break;
        }
        v[i].x = size * v[i].x;
        v[i].y = size * v[i].y;
        v[i].z = size * v[i].z;
        if (minX > v[i].x)
            minX = v[i].x;
        if (maxX < v[i].x)
            maxX = v[i].x;
        if (minY > v[i].y)
            minY = v[i].y;
        if (maxY < v[i].y)
            maxY = v[i].y;
        if (minZ > v[i].z)
            minZ = v[i].z;
        if (maxZ < v[i].z)
            maxZ = v[i].z;
    }
    n->m_faces->m_box = (s_cfaceBox *)HeapAlloc(g_110cb9f0, 0, sizeof(s_cfaceBox));
    n->m_faces->m_box->m_minX = minX;
    n->m_faces->m_box->m_maxX = maxX;
    n->m_faces->m_box->m_minY = minY;
    n->m_faces->m_box->m_maxY = maxY;
    n->m_faces->m_box->m_minZ = minZ;
    n->m_faces->m_box->m_maxZ = maxZ;
    n->m_faces->m_n = 4;
    n->m_faces->m_face = (s_cfaceDum *)HeapAlloc(g_110cb9f0, 0, n->m_faces->m_n * sizeof(s_cfaceDum));
    for (i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++)
            n->m_faces->m_face[i].m_v[j] = v[g_101733d4[i][j]];
        s_cfaceDum *f = &n->m_faces->m_face[i];
        float ax = f->m_v[1].x - f->m_v[0].x;
        float ay = f->m_v[1].y - f->m_v[0].y;
        float az = f->m_v[1].z - f->m_v[0].z;
        float bx = f->m_v[0].x - f->m_v[2].x;
        float by = f->m_v[0].y - f->m_v[2].y;
        float bz = f->m_v[0].z - f->m_v[2].z;
        f->m_n.x = ay * bz - az * by;
        f->m_n.y = az * bx - ax * bz;
        f->m_n.z = ax * by - ay * bx;
        float len = (float)sqrt(f->m_n.x * f->m_n.x + f->m_n.y * f->m_n.y + f->m_n.z * f->m_n.z);
        if (len > 0) {
            float k = 1.0f / len;
            f->m_n.x = k * f->m_n.x;
            f->m_n.y = k * f->m_n.y;
            f->m_n.z = k * f->m_n.z;
        }
        f->m_d = f->m_n.y * f->m_v[0].y + f->m_n.x * f->m_v[0].x + f->m_v[0].z * f->m_n.z;
        f = &n->m_faces->m_face[i];
        f->m_adj[2].m_b = -1;
        f->m_adj[1].m_b = -1;
        f->m_adj[0].m_b = -1;
        f->m_adj[2].m_a = 0;
        f->m_adj[1].m_a = 0;
        f->m_adj[0].m_a = 0;
    }
}

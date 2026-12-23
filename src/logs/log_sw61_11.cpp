// logs.dll: the eight triangles of the octahedron that marks a light node.
#include <windows.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    float Length() const { return (float)sqrt(x * x + y * y + z * z); }
};

struct c_cface {                // 0x4c bytes
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    float m_d;                  // +0x30
    int _34[3];
    unsigned short m_bb[6];              // +0x40
};

struct s_bound {
    float m_minX, m_maxX;       // +0x00
    float m_minY, m_maxY;       // +0x08
    float m_minZ, m_maxZ;       // +0x10
};

struct s_NODfaces {
    unsigned int m_n;           // +0x00
    c_cface *m_face;            // +0x04
    int m_8;                    // +0x08
    s_bound *m_bound;           // +0x0c
};

struct s_NOD {
    int _00[18];
    s_NODfaces *m_cf;           // +0x48
};

extern HANDLE g_110cb9f0;
extern int g_10173404[8][3];

void LOG_1000f250(c_Vector3 *v); // 0x1000f250

#define FMIN(a, b) ((a) > (b) ? (b) : (a))
#define FMAX(a, b) ((a) < (b) ? (b) : (a))

// STUB: LOGS 0x1000f2b0 register choice and stack layout
void BES_NOD_LIG_Fill_nod_cface(s_NOD *n)
{
    n->m_cf = (s_NODfaces *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NODfaces));
    n->m_cf->m_8 = 1;
    s_bound b;
    b.m_minX = 3.402823466e+38f;
    b.m_minY = 3.402823466e+38f;
    b.m_minZ = 3.402823466e+38f;
    b.m_maxX = -3.402823466e+38f;
    b.m_maxY = -3.402823466e+38f;
    b.m_maxZ = -3.402823466e+38f;
    c_Vector3 p[6];
    LOG_1000f250(p);
    for (int i = 0; i < 6; i++) {
        if (b.m_minX > p[i].x)
            b.m_minX = p[i].x;
        if (b.m_maxX < p[i].x)
            b.m_maxX = p[i].x;
        if (b.m_minY > p[i].y)
            b.m_minY = p[i].y;
        if (b.m_maxY < p[i].y)
            b.m_maxY = p[i].y;
        if (b.m_minZ > p[i].z)
            b.m_minZ = p[i].z;
        if (b.m_maxZ < p[i].z)
            b.m_maxZ = p[i].z;
    }
    n->m_cf->m_bound = (s_bound *)HeapAlloc(g_110cb9f0, 0, sizeof(s_bound));
    n->m_cf->m_bound->m_minX = b.m_minX;
    n->m_cf->m_bound->m_maxX = b.m_maxX;
    n->m_cf->m_bound->m_minY = b.m_minY;
    n->m_cf->m_bound->m_maxY = b.m_maxY;
    n->m_cf->m_bound->m_minZ = b.m_minZ;
    n->m_cf->m_bound->m_maxZ = b.m_maxZ;
    n->m_cf->m_n = 8;
    n->m_cf->m_face = (c_cface *)HeapAlloc(g_110cb9f0, 0, n->m_cf->m_n * sizeof(c_cface));
    for (int f = 0; f < 8; f++) {
        for (unsigned int j = 0; j < 3; j++)
            n->m_cf->m_face[f].m_v[j] = p[g_10173404[f][j]];
        c_cface *c = &n->m_cf->m_face[f];
        float ax = c->m_v[1].x - c->m_v[0].x;
        float ay = c->m_v[1].y - c->m_v[0].y;
        float az = c->m_v[1].z - c->m_v[0].z;
        float bx = c->m_v[0].x - c->m_v[2].x;
        float by = c->m_v[0].y - c->m_v[2].y;
        float bz = c->m_v[0].z - c->m_v[2].z;
        c->m_n.x = bz * ay - by * az;
        c->m_n.y = bx * az - bz * ax;
        c->m_n.z = by * ax - bx * ay;
        float l = c->m_n.Length();
        if (l > 0.0f) {
            float s = 1.0f / l;
            c->m_n.x = c->m_n.x * s;
            c->m_n.y = c->m_n.y * s;
            c->m_n.z = c->m_n.z * s;
        }
        c->m_d = c->m_n.y * c->m_v[0].y + c->m_v[0].z * c->m_n.z + c->m_n.x * c->m_v[0].x;
        c = &n->m_cf->m_face[f];
        c->m_bb[1] = c->m_bb[3] = c->m_bb[5] = 0xffff;
        c->m_bb[0] = c->m_bb[2] = c->m_bb[4] = 0;
    }
}

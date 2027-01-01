// logs.dll: the eight triangles of the octahedron that marks a light node.
#include <windows.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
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

static __forceinline float Len3(float x, float y, float z)
{
    return (float)sqrt(x * x + y * y + z * z);
}

static __forceinline void Norm(c_Vector3 &v)
{
    float l = Len3(v.x, v.y, v.z);
    if (l > 0.0f) {
        float s = 1.0f / l;
        v.x *= s;
        v.y *= s;
        v.z *= s;
    }
}

// FUNCTION: LOGS 0x1000f2b0
void BES_NOD_LIG_Fill_nod_cface(s_NOD *n)
{
    n->m_cf = (s_NODfaces *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NODfaces));
    n->m_cf->m_8 = 1;
    float minX, maxX, minY, maxY, minZ, maxZ;
    minX = minY = minZ = 3.402823466e+38f;
    maxX = maxY = maxZ = -3.402823466e+38f;
    c_Vector3 p[6];
    LOG_1000f250(p);
    for (int i = 0; i < 6; i++) {
        if (minX > p[i].x)
            minX = p[i].x;
        if (maxX < p[i].x)
            maxX = p[i].x;
        if (minY > p[i].y)
            minY = p[i].y;
        if (maxY < p[i].y)
            maxY = p[i].y;
        if (minZ > p[i].z)
            minZ = p[i].z;
        if (maxZ < p[i].z)
            maxZ = p[i].z;
    }
    n->m_cf->m_bound = (s_bound *)HeapAlloc(g_110cb9f0, 0, sizeof(s_bound));
    n->m_cf->m_bound->m_minX = minX;
    n->m_cf->m_bound->m_maxX = maxX;
    n->m_cf->m_bound->m_minY = minY;
    n->m_cf->m_bound->m_maxY = maxY;
    n->m_cf->m_bound->m_minZ = minZ;
    n->m_cf->m_bound->m_maxZ = maxZ;
    n->m_cf->m_n = 8;
    n->m_cf->m_face = (c_cface *)HeapAlloc(g_110cb9f0, 0, n->m_cf->m_n * sizeof(c_cface));
    for (unsigned int f = 0; f < 8; f++) {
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
        Norm(c->m_n);
        float d = c->m_n.y * c->m_v[0].y + c->m_v[0].z * c->m_n.z;
        d += c->m_n.x * c->m_v[0].x;
        c->m_d = d;
        c = &n->m_cf->m_face[f];
        c->m_bb[1] = c->m_bb[3] = c->m_bb[5] = 0xffff;
        c->m_bb[0] = c->m_bb[2] = c->m_bb[4] = 0;
    }
}

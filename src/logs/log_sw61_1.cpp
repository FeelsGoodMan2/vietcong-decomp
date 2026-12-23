// logs.dll: collision faces of a placed mesh added to the octrees.
#include <windows.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    void *m_link;               // +0x08
    float m_mat[16];            // +0x0c

    c_Matrix GetMatrix(); // 0x100087b0
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    float m_d;                  // +0x30
    ulong m_mat;                // +0x34
    int _38[5];
};

class c_COM_ColMat {
public:
    unsigned char _00[0xe54];
    int m_water;                // +0xe54
};

class c_COM_FaceOctTree {
public:
    void AddFace(c_cface *f); // 0x1003be90
};

extern c_COM_FaceOctTree g_10269e58;
extern c_COM_FaceOctTree g_10269948;

c_COM_ColMat *COM_COLMAT_GetFromName(ulong name, int any); // 0x10034810

static inline c_Vector3 ToWorld(const c_Vector3 &v, const float *m)
{
    if (!m)
        return v;
    const c_Vector3 *p = &v;
    float w = 1.0f / (m[3] * p->x + m[7] * p->y + m[11] * p->z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * p->x + m[4] * p->y + m[8] * p->z + m[12]) * w;
    r.y = (m[1] * p->x + m[5] * p->y + m[9] * p->z + m[13]) * w;
    r.z = (m[2] * p->x + m[6] * p->y + m[10] * p->z + m[14]) * w;
    return r;
}

class c_LOG_10034aa0 {
public:
    int m_0;                    // +0x00
    unsigned int m_nFace;       // +0x04
    ulong *m_mat;               // +0x08
    c_Vector3 *m_vert;          // +0x0c

    int M_10034aa0(c_POS *pos);
};

// STUB: LOGS 0x10034aa0 two add instructions swapped and fmul operand order in normalize
int c_LOG_10034aa0::M_10034aa0(c_POS *pos)
{
    c_cface f;
    pos->GetMatrix();
    float *m = pos->m_mat;
    c_Vector3 *v = m_vert;
    for (unsigned int i = 0; i < m_nFace; i++) {
        for (int k = 0; k < 3; v++, k++)
            f.m_v[k] = ToWorld(*v, m);
        float ax = f.m_v[1].x - f.m_v[0].x;
        float ay = f.m_v[1].y - f.m_v[0].y;
        float az = f.m_v[1].z - f.m_v[0].z;
        float bx = f.m_v[0].x - f.m_v[2].x;
        float by = f.m_v[0].y - f.m_v[2].y;
        float bz = f.m_v[0].z - f.m_v[2].z;
        f.m_n.x = bz * ay - by * az;
        f.m_n.y = bx * az - bz * ax;
        f.m_n.z = by * ax - bx * ay;
        float l = (float)sqrt(f.m_n.z * f.m_n.z + f.m_n.y * f.m_n.y + f.m_n.x * f.m_n.x);
        if (l > 0.0f) {
            float s = 1.0f / l;
            f.m_n.x = f.m_n.x * s;
            f.m_n.y = f.m_n.y * s;
            f.m_n.z = f.m_n.z * s;
        }
        f.m_d = f.m_n.z * f.m_v[0].z + f.m_n.y * f.m_v[0].y + f.m_n.x * f.m_v[0].x;
        ulong *mat = &m_mat[i];
        f.m_mat = *mat;
        c_COM_ColMat *col = COM_COLMAT_GetFromName(*mat, 0);
        if (col->m_water)
            g_10269948.AddFace(&f);
        else
            g_10269e58.AddFace(&f);
    }
    return 1;
}

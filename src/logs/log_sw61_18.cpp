// logs.dll: bounding box and bounding sphere of the vertices of an object being made.
#include <windows.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    float LengthSq() const { return x * x + y * y + z * z; }
};

struct s_Corners {
    c_Vector3 v[8];
};

class c_Bbox {
public:
    s_Corners m_c;              // +0x00
    int _60[25];
    ulong m_flags;              // +0xc4
};

struct s_CreateGroup {          // 0x1c bytes
    int _00;
    unsigned int m_nVtx;        // +0x04
    int _08;
    unsigned int m_stride;      // +0x0c  bytes
    int _10;
    float *m_vtx;               // +0x14
    int _18;
};

struct I3D_CreateObjectProp {
    unsigned int m_n;           // +0x00
    int _04[2];
    s_CreateGroup *m_group;     // +0x0c
};

// STUB: LOGS 0x10007450 register choice and stack layout
void BES_CalculateBSphere(I3D_CreateObjectProp *p, ulong idx, c_Vector3 *centre,
                          float *radius, c_Bbox *box)
{
    c_Vector3 mn, mx;
    mn.x = 1e10f;
    mn.y = 1e10f;
    mn.z = 1e10f;
    mx.x = -1e10f;
    mx.y = -1e10f;
    mx.z = -1e10f;
    unsigned int i;
    for (i = 0; i < p->m_n; i++) {
        if (i == idx || idx == 0xffffffff) {
            s_CreateGroup *g = &p->m_group[i];
            unsigned int step = g->m_stride >> 2;
            float *v = g->m_vtx;
            for (unsigned int k = 0; k < g->m_nVtx; k++) {
                if (mn.x > v[0])
                    mn.x = v[0];
                if (mx.x < v[0])
                    mx.x = v[0];
                if (mn.y > v[1])
                    mn.y = v[1];
                if (mx.y < v[1])
                    mx.y = v[1];
                if (mn.z > v[2])
                    mn.z = v[2];
                if (mx.z < v[2])
                    mx.z = v[2];
                v += step;
            }
        }
    }
    if (box) {
        s_Corners c;
        c.v[0].Set(mn.x, mn.y, mn.z);
        c.v[1].Set(mx.x, mn.y, mn.z);
        c.v[2].Set(mx.x, mx.y, mn.z);
        c.v[3].Set(mn.x, mx.y, mn.z);
        c.v[4].Set(mn.x, mn.y, mx.z);
        c.v[5].Set(mx.x, mn.y, mx.z);
        c.v[6].Set(mx.x, mx.y, mx.z);
        c.v[7].Set(mn.x, mx.y, mx.z);
        box->m_c = c;
        box->m_flags |= 4;
    }
    c_Vector3 mid;
    mid.x = (mx.x + mn.x) * 0.5f;
    mid.y = (mx.y + mn.y) * 0.5f;
    mid.z = (mx.z + mn.z) * 0.5f;
    float r2 = 0.0f;
    for (i = 0; i < p->m_n; i++) {
        if (i == idx || idx == 0xffffffff) {
            s_CreateGroup *g = &p->m_group[i];
            unsigned int step = g->m_stride >> 2;
            float *v = g->m_vtx;
            for (unsigned int k = 0; k < g->m_nVtx; k++) {
                float d = (mid - *(c_Vector3 *)v).LengthSq();
                if (d > r2)
                    r2 = d;
                v += step;
            }
        }
    }
    *centre = mid;
    *radius = (float)sqrt(r2);
}

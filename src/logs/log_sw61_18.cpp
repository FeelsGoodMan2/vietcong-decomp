// logs.dll: bounding box and bounding sphere of the vertices of an object being made.
#include <windows.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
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

// FUNCTION: LOGS 0x10007450
void BES_CalculateBSphere(I3D_CreateObjectProp *p, ulong idx, c_Vector3 *centre,
                          float *radius, c_Bbox *box)
{
    float mnx, mny, mnz, mxx, mxy, mxz;
    mnx = mny = mnz = 1e10f;
    mxx = mxy = mxz = -1e10f;
    unsigned int i;
    for (i = 0; i < p->m_n; i++) {
        if (i == idx || idx == 0xffffffff) {
            unsigned int step = p->m_group[i].m_stride >> 2;
            s_CreateGroup *g = &p->m_group[i];
            float *v = g->m_vtx;
            for (unsigned int k = 0; k < g->m_nVtx; k++) {
                float x = v[0];
                if (mnx > x)
                    mnx = x;
                if (mxx < x)
                    mxx = x;
                float y = v[1];
                if (mny > y)
                    mny = y;
                if (mxy < y)
                    mxy = y;
                float z = v[2];
                if (mnz > z)
                    mnz = z;
                if (mxz < z)
                    mxz = z;
                v += step;
            }
        }
    }
    if (box) {
        s_Corners c;
        c.v[0].Set(mnx, mny, mnz);
        c.v[1].Set(mxx, mny, mnz);
        c.v[2].Set(mxx, mxy, mnz);
        c.v[3].Set(mnx, mxy, mnz);
        c.v[4].Set(mnx, mny, mxz);
        c.v[5].Set(mxx, mny, mxz);
        c.v[6].Set(mxx, mxy, mxz);
        c.v[7].Set(mnx, mxy, mxz);
        box->m_c = c;
        box->m_flags |= 4;
    }
    float cx = (mxx + mnx) * 0.5f;
    float cy = (mxy + mny) * 0.5f;
    float cz = (mxz + mnz) * 0.5f;
    float r2 = 0.0f;
    for (i = 0; i < p->m_n; i++) {
        if (i == idx || idx == 0xffffffff) {
            unsigned int step = p->m_group[i].m_stride >> 2;
            s_CreateGroup *g = &p->m_group[i];
            float *v = g->m_vtx;
            for (unsigned int k = 0; k < g->m_nVtx; k++) {
                float dx = cx - v[0];
                float dy = cy - v[1];
                float dz = cz - v[2];
                float d = dz * dz + dy * dy + dx * dx;
                if (d > r2)
                    r2 = d;
                v += step;
            }
        }
    }
    centre->x = cx;
    centre->y = cy;
    centre->z = cz;
    *radius = (float)sqrt(r2);
}

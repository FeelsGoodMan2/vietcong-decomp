// logs.dll: c_ISKE_COL line collision through all clusters.
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};

inline float Dot(c_Vector3 a, c_Vector3 b) { return a.z * b.z + a.y * b.y + a.x * b.x; }
inline c_Vector3 operator*(const c_Vector3 &a, float k) { c_Vector3 r; r.x = a.x * k; r.y = a.y * k; r.z = a.z * k; return r; }

class c_Matrix {
public:
    float m[16];
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

class c_ske_bone {
public:
    void GetSphereMat(c_Matrix *out); // 0x10105970
};

struct s_COL_ray {
    c_Vector3 *m_from;          // +0x00
    c_Vector3 *m_dir;           // +0x04
    c_Vector3 *m_ndir;          // +0x08
    float m_len;                // +0x0c
    float *m_dist;              // +0x10
    char m_part;                // +0x14
};

class c_ISKE_COL_cluster {
public:
    unsigned int m_n;           // +0x00
    s_sphere *m_sph;            // +0x04
    int *m_part;                // +0x08
    c_ske_bone *m_bone;         // +0x0c
    s_sphere *m_bound;          // +0x10

    int Collide(s_COL_ray *r); // 0x1006c020
};

struct s_ISKE_COL_hit {
    char m_part;                // +0x00
    float m_dist;               // +0x04
};

struct s_ISKE_COL_info {
    c_Vector3 *m_from;          // +0x00
    c_Vector3 *m_dir;           // +0x04
    unsigned int m_n;           // +0x08
    s_ISKE_COL_hit m_hit[8];    // +0x0c
};

class c_ISKE_COL {
public:
    unsigned int m_max;         // +0x00
    unsigned int m_n;           // +0x04
    c_ISKE_COL_cluster *m_cl;   // +0x08
    s_sphere *m_bound;          // +0x0c
    c_ske_bone *m_bone;         // +0x10

    int LineCollideThru(s_ISKE_COL_info *info); // 0x1006bd50
};

void LG(ulong level, char *fmt, ...); // 0x10138220
int CALC_InterLineGlobeOpt(c_Vector3 &o, c_Vector3 &d, float len, s_sphere *s, float *t); // 0x10027c00

static inline c_Vector3 MulCoord(const c_Vector3 *v, const float *m)
{
    if (!m)
        return *v;
    float w = 1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v->x + m[4] * v->y + m[8] * v->z + m[12]) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13]) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14]) * w;
    return r;
}

// STUB: LOGS 0x1006bd50 x87 order, sort loop registers
int c_ISKE_COL::LineCollideThru(s_ISKE_COL_info *info)
{
    info->m_n = 0;
    c_Vector3 *dir = info->m_dir;
    float len = (float)sqrt(Dot(*dir, *dir));
    c_Vector3 ndir = *dir * (1.0f / len);
    float dist;
    s_COL_ray r;
    r.m_from = info->m_from;
    r.m_dir = dir;
    r.m_ndir = &ndir;
    r.m_len = len;
    r.m_dist = &dist;
    if (m_bound) {
        c_Matrix m;
        m_bone->GetSphereMat(&m);
        s_sphere s;
        s.m_pos = MulCoord(&m_bound->m_pos, (float *)&m);
        s.m_r = m_bound->m_r;
        if (!CALC_InterLineGlobeOpt(*r.m_from, *r.m_ndir, r.m_len, &s, 0))
            return 0;
    }
    for (unsigned int i = 0; i < m_max; i++) {
        if (m_cl[i].Collide(&r)) {
            unsigned int j;
            for (j = 0; j < info->m_n; j++)
                if (info->m_hit[j].m_part == r.m_part)
                    break;
            if (j < info->m_n) {
                if (info->m_hit[j].m_dist > dist)
                    info->m_hit[j].m_dist = dist;
            } else {
                info->m_n = j + 1;
                info->m_hit[j].m_dist = dist;
                info->m_hit[j].m_part = r.m_part;
            }
            if (info->m_n == 8) {
                LG(3, "c_ISKE_COL::LineCollideThru() failed 001");
                break;
            }
        }
    }
    if (info->m_n > 1) {
        for (unsigned int a = 0; a < info->m_n - 1; a++) {
            for (unsigned int b = 0; b < info->m_n - 1; b++) {
                if (info->m_hit[b].m_dist > info->m_hit[b + 1].m_dist) {
                    s_ISKE_COL_hit t = info->m_hit[b];
                    info->m_hit[b] = info->m_hit[b + 1];
                    info->m_hit[b + 1] = t;
                }
            }
        }
    }
    return info->m_n > 0;
}

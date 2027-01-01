// logs.dll: SKE_* pose update of a bone and its children from one animation frame.
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    inline void operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
    }
};

struct s_quat {
    float w, x, y, z;
};

class c_Matrix {
public:
    float m[4][4];
};

class c_ske_bone;

struct s_ske_children {
    ulong m_n;
    c_ske_bone *m_b[1];
};

class c_ske_skelet {
public:
    ulong m_0;                  // +0x00
    c_ske_bone *m_root;         // +0x04
    int _08[3];
    float m_14;                 // +0x14

    void ScaleBone(c_ske_bone *b, float s); // 0x10105e10
};

class c_ske_bdata {
public:
    ulong m_refs;               // +0x00
    signed char *m_types;       // +0x04
    char *m_name;               // +0x08
    ulong m_idx;                // +0x0c
};

struct s_SKE_frame {
    char *m_data;               // +0x00
    float m_scale;              // +0x04
    c_Vector3 *m_pos;           // +0x08
    s_quat *m_quat;             // +0x0c
    int _10;
    c_Vector3 *m_rot;           // +0x14
};

class c_ske_bone {
public:
    ulong m_flags;              // +0x00
    c_ske_bdata *m_data;        // +0x04
    unsigned char m_nChan;      // +0x08
    unsigned short m_ofs;       // +0x0a
    s_quat m_q;                 // +0x0c
    c_Matrix m_mat;             // +0x1c
    c_Vector3 *m_5c;            // +0x5c
    c_Vector3 m_axis;           // +0x60
    float m_angle;              // +0x6c
    c_Vector3 m_pos;            // +0x70
    c_Vector3 m_end;            // +0x7c
    c_ske_bone *m_parent;       // +0x88
    s_ske_children *m_child;    // +0x8c
    s_quat m_90;                // +0x90
    int _a0;
    c_ske_skelet *m_ske;        // +0xa4

    void M_10105ea0(s_SKE_frame *f); // 0x10105ea0
};

extern struct s_SKE_metrics g_10ef8c40;
#define g_10ef8c4c (*(float *)((char *)&g_10ef8c40 + 0xc))
extern int g_10efcdf4;
extern ulong g_10ff7a3c;

void LOG_1008cfd0(s_quat *q, float *m); // 0x1008cfd0
void LOG_1008d0f0(s_quat *q); // 0x1008d0f0
void LOG_1008d150(s_quat *a, s_quat *b, s_quat *r); // 0x1008d150
void LOG_1008d1e0(c_Vector3 *v, s_quat *q); // 0x1008d1e0
void LOG_1008d3f0(c_Vector3 *v, s_quat *q, c_Vector3 *r); // 0x1008d3f0

// STUB: LOGS 0x10105ea0 complete logic; original has an ebp frame and other slots; emutest OK
void c_ske_bone::M_10105ea0(s_SKE_frame *f)
{
    float *p = (float *)(f->m_data + m_ofs);
    float *pq = p;
    float scale = f->m_scale;

    if (!m_parent) {
        if ((m_ske->m_0 & 1) && g_10ff7a3c > 40000) {
            if (!(m_ske->m_0 & 2)) {
                g_10efcdf4 = 1;
                m_ske->m_0 |= 2;
                m_ske->m_14 = g_10ef8c4c * m_ske->m_14 * 0.1909585f;
                c_ske_skelet *sk = m_ske;
                float s = g_10ef8c4c * 0.1909585f;
                c_ske_bone *root = sk->m_root;
                root->m_end *= s;
                root->m_pos *= s;
                if (root->m_child) {
                    for (ulong i = 0; i < root->m_child->m_n; i++)
                        sk->ScaleBone(root->m_child->m_b[i], s);
                }
            }
            g_10ff7a3c = 40000;
        }
        m_q = *f->m_quat;
    } else {
        m_q = m_parent->m_q;
    }
    s_quat *q = &m_q;
    c_Vector3 v = m_pos;
    s_quat rot;

    if (m_nChan && p) {
        for (int i = 0; i < m_nChan; i++) {
            switch (m_data->m_types[i]) {
            case 0:
                v.x += *p++ * scale;
                pq++;
                break;
            case 1:
                v.z += *p++ * scale;
                pq++;
                break;
            case 2:
                v.y -= *p++ * scale;
                pq++;
                break;
            case 6:
                LOG_1008d3f0(&v, q, &m_end);
                LOG_1008d150((s_quat *)pq, q, &rot);
                m_90 = *(s_quat *)pq;
                pq += 4;
                break;
            }
        }
        if (!f->m_rot || (f->m_rot[m_data->m_idx].x == 0.0f && f->m_rot[m_data->m_idx].y == 0.0f
                          && f->m_rot[m_data->m_idx].z == 0.0f)) {
            m_q = rot;
        } else {
            s_quat e;
            LOG_1008d1e0(&f->m_rot[m_data->m_idx], &e);
            LOG_1008d150(&e, &rot, q);
        }
    } else {
        LOG_1008d3f0(&v, q, &m_end);
        if (f->m_rot && !(f->m_rot[m_data->m_idx].x == 0.0f && f->m_rot[m_data->m_idx].y == 0.0f
                          && f->m_rot[m_data->m_idx].z == 0.0f)) {
            s_quat e;
            LOG_1008d1e0(&f->m_rot[m_data->m_idx], &e);
            LOG_1008d150(q, &e, q);
        }
    }

    if (m_flags & 1) {
        s_quat c;
        c.w = q->w;
        c.x = -q->x;
        c.y = -q->y;
        c.z = -q->z;
        c_Vector3 ax;
        LOG_1008d3f0(&m_axis, &c, &ax);
        float half = m_angle * 0.5f;
        float inv = 1.0f / (float)sqrt(ax.x * ax.x + ax.y * ax.y + ax.z * ax.z);
        float sn = (float)sin(half) * inv;
        s_quat a;
        a.x = sn * ax.x;
        a.y = sn * ax.y;
        a.z = sn * ax.z;
        a.w = (float)cos(half);
        LOG_1008d150(&a, q, &rot);
        m_q = rot;
        m_flags &= ~1;
    }
    LOG_1008d0f0(q);
    LOG_1008cfd0(q, &m_mat.m[0][0]);
    m_end.x += m_5c->x;
    m_end.y += m_5c->y;
    m_end.z += m_5c->z;
    m_mat.m[3][0] = f->m_pos->x + m_end.x;
    m_mat.m[3][1] = f->m_pos->y + m_end.y;
    m_mat.m[3][2] = f->m_pos->z + m_end.z;
    if (m_child) {
        for (ulong i = 0; i < m_child->m_n; i++)
            m_child->m_b[i]->M_10105ea0(f);
    }
}

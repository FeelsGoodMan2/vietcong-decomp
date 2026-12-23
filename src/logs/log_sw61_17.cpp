// logs.dll: moving sphere against the collision meshes of the bones of a skeleton.
#include <windows.h>

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];
};

struct c_cface;

struct s_IKHit {
    int m_n;                    // +0x00
    c_cface **m_f;              // +0x04
    c_Vector3 m_dir;            // +0x08
    float m_t;                  // +0x14
    c_Vector3 m_pos;            // +0x18
    c_Vector3 m_normal;         // +0x24
};

struct s_ColSphere;

struct s_ColBone;

struct s_ColQuery {
    int m_n;                    // +0x00
    c_cface **m_f;              // +0x04
    c_Vector3 m_dir;            // +0x08
    float m_t;                  // +0x14
    c_Vector3 m_pos;            // +0x18
    c_Vector3 m_normal;         // +0x24
    s_ColBone *m_bone;          // +0x30
    s_ColSphere *m_sph;         // +0x34
    c_Vector3 m_centre;         // +0x38
};

struct s_ColBone {
    int _00[34];
    int m_hit;                  // +0x88
    int m_part;                 // +0x8c
    int m_sphere;               // +0x90
    float m_t;                  // +0x94
    c_Vector3 m_pos;            // +0x98
    c_Vector3 m_normal;         // +0xa4
};

class c_ske_bone {
public:
    int _00[40];
    s_ColBone *m_a0;            // +0xa0

    void GetSphereMat(c_Matrix *out); // 0x10105970
};

struct s_ColSphere {            // 0x10 bytes
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_ColPart {              // 0x14 bytes
    unsigned int m_n;           // +0x00
    s_ColSphere *m_sph;         // +0x04
    int _08;
    c_ske_bone *m_bone;         // +0x0c
    int _10;
};

struct s_ColSkelet {
    unsigned int m_n;           // +0x00
    int _04;
    s_ColPart *m_part;          // +0x08
};

struct s_ColModel {
    int _00[16];
    s_ColSkelet *m_40;          // +0x40
};

extern s_ColSphere *g_103728b0;

int LOG_100579c0(c_Vector3 *a, float r, s_IKHit *h); // 0x100579c0

static inline c_Vector3 ToWorld(const c_Vector3 &v, const c_Matrix *m)
{
    if (!m)
        return v;
    const c_Vector3 *p = &v;
    float w = 1.0f / (m->m[3] * p->x + m->m[7] * p->y + m->m[11] * p->z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * p->x + m->m[4] * p->y + m->m[8] * p->z + m->m[12]) * w;
    r.y = (m->m[1] * p->x + m->m[5] * p->y + m->m[9] * p->z + m->m[13]) * w;
    r.z = (m->m[2] * p->x + m->m[6] * p->y + m->m[10] * p->z + m->m[14]) * w;
    return r;
}

class c_LOG_10057a70 {
public:
    int _00[2];
    s_ColModel *m_08;           // +0x08

    void M_10057a70(s_ColQuery *q);
};

// STUB: LOGS 0x10057a70 register choice
void c_LOG_10057a70::M_10057a70(s_ColQuery *q)
{
    s_ColPart *part = m_08->m_40->m_part;
    s_IKHit h;
    h.m_f = q->m_f;
    h.m_n = q->m_n;
    h.m_dir = q->m_dir;
    h.m_t = 1.0f;
    for (unsigned int i = 0; i < m_08->m_40->m_n; i++, part++) {
        if (part->m_bone) {
            c_Matrix m;
            part->m_bone->GetSphereMat(&m);
            s_ColSphere *s = part->m_sph;
            for (unsigned int j = 0; j < part->m_n; j++, s++) {
                c_Vector3 c = ToWorld(s->m_pos, &m);
                if (LOG_100579c0(&c, s->m_r, &h)) {
                    part->m_bone->m_a0->m_hit = 1;
                    part->m_bone->m_a0->m_part = i;
                    part->m_bone->m_a0->m_sphere = j;
                    part->m_bone->m_a0->m_t = h.m_t;
                    part->m_bone->m_a0->m_pos = h.m_pos;
                    part->m_bone->m_a0->m_normal = h.m_normal;
                    if (part->m_bone->m_a0->m_t < q->m_t) {
                        q->m_normal = h.m_normal;
                        q->m_pos = h.m_pos;
                        q->m_t = part->m_bone->m_a0->m_t;
                        q->m_bone = part->m_bone->m_a0;
                        q->m_sph = s;
                        q->m_centre = c;
                        g_103728b0 = s;
                    }
                }
            }
        }
    }
}

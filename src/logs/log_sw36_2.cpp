// logs.dll: transformation matrix of a node (c_POS).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../c_vector3.h"

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }

    // rotation (Euler angles, radians), scale and translation
    __forceinline void Euler(float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
    {
        float cx = (float)cos(rx);
        float cy = (float)cos(ry);
        float cz = (float)cos(rz);
        float nx = (float)sin(rx);
        float ny = (float)sin(ry);
        float nz = (float)sin(rz);
        m[0] = cz * cy * sx;
        m[1] = -nz * cy * sx;
        m[2] = ny * sx;
        m[3] = 0;
        m[4] = (ny * nx * cz + nz * cx) * sy;
        float t = nz * ny;
        m[5] = cz * cx * sy - nx * sy * t;
        m[6] = -nx * cy * sy;
        m[7] = 0;
        m[8] = nz * nx * sz - ny * cz * cx * sz;
        m[9] = (cx * t + nx * cz) * sz;
        m[10] = cy * cx * sz;
        m[11] = 0;
        m[12] = px;
        m[13] = py;
        m[14] = pz;
        m[15] = 1.0f;
    }
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
c_Matrix LOG_10025690(const c_Matrix &m); // 0x10025690

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    c_Matrix *m_68;             // +0x68

    void Release(unsigned long *link); // 0x10008250
    int IsFlag4(); // 0x10008790
    c_Matrix GetMatrix(); // 0x100087b0

    void SetPos(float x, float y, float z) { m_move->m_pos.x = x; m_move->m_pos.y = y; m_move->m_pos.z = z; m_flags |= 4; }
    void SetRot(float x, float y, float z) { m_move->m_rot.x = x; m_move->m_rot.y = y; m_move->m_rot.z = z; m_flags |= 4; }
    void SetScale(float x, float y, float z) { m_move->m_scale.x = x; m_move->m_scale.y = y; m_move->m_scale.z = z; m_flags |= 0xc; }

    void AddRef(unsigned long *link)
    {
        if (link) {
            unsigned int n = m_nLink++;
            unsigned long **p = (unsigned long **)BES_Alloc(m_nLink * 4);
            if (m_link) {
                memcpy(p, m_link, n * 4);
                BES_FREE(m_link);
            }
            m_link = p;
            p[n] = link;
        }
        m_refs++;
    }

    void Init(c_POS *parent, int flags)
    {
        if (parent)
            parent->AddRef(&m_flags);
        memset(this, 0, sizeof(c_POS));
        m_parent = parent;
        m_refs = 1;
        m_nLink = 0;
        m_link = 0;
        m_68 = 0;
        m_move = 0;
        m_flags = flags;
        if (flags & 1) {
            m_move = 0;
            m_68 = (c_Matrix *)BES_Alloc(sizeof(c_Matrix));
            memset(m_68, 0, sizeof(c_Matrix));
            m_68->m[15] = 1.0f;
            m_68->m[10] = 1.0f;
            m_68->m[5] = 1.0f;
            m_68->m[0] = 1.0f;
        } else {
            m_68 = 0;
            m_move = (s_POS_move *)BES_Alloc(sizeof(s_POS_move));
            memset(m_move, 0, sizeof(s_POS_move));
            m_move->m_scale.z = 1.0f;
            m_move->m_scale.y = 1.0f;
            m_move->m_scale.x = 1.0f;
        }
        memset(&m_mat, 0, 64);
        m_mat.m[0] = 1.0f;
        m_mat.m[5] = 1.0f;
        m_mat.m[10] = 1.0f;
        m_mat.m[15] = 1.0f;
        m_flags |= 0xc;
    }

    void ReleaseIn(unsigned long *link)
    {
        if (link) {
            unsigned int i;
            for (i = 0; i < m_nLink; i++)
                if (m_link[i] == link)
                    break;
            m_link[i] = m_link[--m_nLink];
        }
        if (--m_refs == 0) {
            if (m_parent)
                m_parent->Release(&m_flags);
            BES_FREE(m_link);
            BES_FREE(m_68);
            BES_FREE(m_move);
            c_POS *t = this;
            if (t)
                HeapFree(g_110cb9f0, 0, t);
        }
    }

    // inlined copy of GetMatrix (0x100087b0)
    c_Matrix *Update()
    {
        if (!(m_flags & 2) && ((m_flags & 4) || (m_parent && m_parent->IsFlag4()))) {
            for (unsigned int i = 0; i < m_nLink; i++)
                *m_link[i] |= 4;
            m_flags &= ~4;
            if (m_parent) {
                if (m_move) {
                    c_Matrix t;
                    t.Euler(m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
                    m_mat = LOG_10005920(m_parent->GetMatrix(), t);
                } else
                    m_mat = LOG_10005920(m_parent->GetMatrix(), *m_68);
            } else if (m_move)
                m_mat.Euler(m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
            else
                m_mat = *m_68;
        }
        return &m_mat;
    }

    void Detach()
    {
        c_Matrix m = *Update();
        if (m_parent)
            m_parent->ReleaseIn(&m_flags);
        m_parent = 0;
        *m_68 = m;
    }
};


// FUNCTION: LOGS 0x10006b60
void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
{
    float cx = (float)cos(rx);
    m->m[3] = 0;
    m->m[7] = 0;
    m->m[11] = 0;
    m->m[12] = px;
    m->m[13] = py;
    m->m[14] = pz;
    m->m[15] = 1.0f;
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m->m[0] = cz * cy * sx;
    m->m[1] = -nz * cy * sx;
    m->m[2] = ny * sx;
    m->m[4] = (ny * nx * cz + nz * cx) * sy;
    float t = nz * ny;
    m->m[5] = cz * cx * sy - nx * sy * t;
    m->m[6] = -nx * cy * sy;
    m->m[8] = nz * nx * sz - ny * cz * cx * sz;
    t = cx * t;
    m->m[9] = (t + nx * cz) * sz;
    m->m[10] = cy * cx * sz;
}

static __forceinline void PosEuler(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
{
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m->m[0] = cz * cy * sx;
    m->m[1] = -nz * cy * sx;
    m->m[2] = ny * sx;
    m->m[3] = 0;
    m->m[4] = ny * nx * cz * sy + nz * cx * sy;
    m->m[5] = cz * cx * sy - nz * ny * nx * sy;
    m->m[6] = -nx * cy * sy;
    m->m[7] = 0;
    m->m[8] = nz * nx * sz - ny * cz * cx * sz;
    m->m[9] = nz * ny * cx * sz + nx * cz * sz;
    m->m[10] = cy * cx * sz;
    m->m[11] = 0;
    m->m[12] = px;
    m->m[13] = py;
    m->m[14] = pz;
    m->m[15] = 1.0f;
}

static __forceinline void PosLocal(c_Matrix *m, s_POS_move *mv)
{
    PosEuler(m, mv->m_rot.x, mv->m_rot.y, mv->m_rot.z, mv->m_scale.x, mv->m_scale.y, mv->m_scale.z,
        mv->m_pos.x, mv->m_pos.y, mv->m_pos.z);
}

static __forceinline int PosDirty(c_POS *p)
{
    return (p->m_flags & 2) ? 0 : (p->m_flags & 4) ? 1 : p->m_parent ? p->m_parent->IsFlag4() : 0;
}

// FUNCTION: LOGS 0x100087b0
c_Matrix c_POS::GetMatrix()
{
    if (PosDirty(this)) {
        for (unsigned int i = 0; i < m_nLink; i++)
            *m_link[i] |= 4;
        m_flags &= ~4;
        s_POS_move *mv;
        if (m_parent) {
            mv = m_move;
            if (mv) {
                c_Matrix t;
                PosLocal(&t, mv);
                m_mat = LOG_10005920(m_parent->GetMatrix(), t);
            } else
                m_mat = LOG_10005920(m_parent->GetMatrix(), *m_68);
        } else {
            mv = m_move;
            if (mv)
                PosLocal(&m_mat, mv);
            else
                m_mat = *m_68;
        }
    }
    return m_mat;
}

// logs.dll: sphere of a burning object: release and world position.
#include <windows.h>

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

class c_Matrix {
public:
    float m[16];
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    void *m_move;               // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
    int IsFlag4(); // 0x10008790
    c_Matrix GetMatrix(); // 0x100087b0
};

class c_BurnSph {
public:
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_r;                  // +0x18
    c_POS *m_node;              // +0x1c
    unsigned long m_flags;      // +0x20

    void Release(); // 0x10026cf0
    c_Vector3 GetWorld(); // 0x10027060
};

static inline void LOG_PosRelease(c_POS *p, unsigned long *link)
{
    if (link) {
        unsigned int i;
        for (i = 0; i < p->m_nLink; i++)
            if (p->m_link[i] == link)
                break;
        p->m_link[i] = p->m_link[--p->m_nLink];
    }
    if (--p->m_refs == 0) {
        if (p->m_parent)
            p->m_parent->Release(&p->m_flags);
        BES_FREE(p->m_link);
        BES_FREE(p->m_68);
        BES_FREE(p->m_move);
        if (p)
            HeapFree(g_110cb9f0, 0, p);
    }
}

// FUNCTION: LOGS 0x10026cf0
void c_BurnSph::Release()
{
    LOG_PosRelease(m_node, &m_flags);
    if (this)
        HeapFree(g_110cb9f0, 0, this);
}

static __forceinline c_Vector3 XForm(const c_Vector3 *v, const float *m)
{
    if (!m)
        return *v;
    c_Vector3 r;
    float w = 1.0f / (m[11] * v->z + m[3] * v->x + m[7] * v->y + m[15]);
    r.x = (m[8] * v->z + m[4] * v->y + v->x * m[0] + m[12]) * w;
    r.y = (m[9] * v->z + m[1] * v->x + m[5] * v->y + m[13]) * w;
    r.z = (m[10] * v->z + m[2] * v->x + m[6] * v->y + m[14]) * w;
    return r;
}

static __forceinline int ParentIsFlag4(c_POS *node)
{
    c_POS *parent = node->m_parent;
    if (parent)
        return parent->IsFlag4();
    return 0;
}

// FUNCTION: LOGS 0x10027060
c_Vector3 c_BurnSph::GetWorld()
{
    if ((m_flags & 4) || (m_node->m_flags & 4) || ParentIsFlag4(m_node)) {
        m_flags &= ~4;
        c_POS *node = m_node;
        node->GetMatrix();
        m_world = XForm(&m_pos, node->m_mat.m);
    }
    return m_world;
}

// logs.dll: debug drawing of a node hierarchy (lines from the nodes to their parents).
#include <windows.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};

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
    float m_mat[16];            // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64

    void GetScale(c_Vector3 *out); // 0x10008670
    int IsFlag8(); // 0x10008770

    inline float MaxScale()
    {
        if ((m_flags & 8) || (m_parent && m_parent->IsFlag8())) {
            for (unsigned int i = 0; i < m_nLink; i++)
                *m_link[i] |= 8;
            m_flags &= ~8;
            if (m_parent) {
                m_parent->GetScale(&m_scale);
                if (m_move) {
                    m_scale.x *= m_move->m_scale.x;
                    m_scale.y *= m_move->m_scale.y;
                    m_scale.z *= m_move->m_scale.z;
                }
            } else if (m_move) {
                m_scale.x = m_move->m_scale.x;
                m_scale.y = m_move->m_scale.y;
                m_scale.z = m_move->m_scale.z;
            } else
                m_scale.x = m_scale.y = m_scale.z = 1.0f;
            m_maxScale = max(m_scale.x, max(m_scale.y, m_scale.z));
        }
        return m_maxScale;
    }
};

struct s_NODobj {
    int _00[6];
    float m_radius;             // +0x18
    c_POS *m_pos;               // +0x1c
};

struct s_NODmodel {
    int _00[3];
    s_NODobj *m_obj;            // +0x0c
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    void *m_pos;                // +0x04
    int _08[24];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    int _70[3];
    int m_type;                 // +0x7c
    s_NODmodel *m_model;        // +0x80
};

void LOG_1000d650(void *a, void *b, float size); // 0x1000d650

static inline float NodSize(s_NOD *n)
{
    float size;
    if (n->m_type == 1) {
        s_NODobj *o = n->m_model->m_obj;
        size = o->m_pos->MaxScale() * o->m_radius * 0.01f;
    } else
        size = 0.1f;
    return size;
}

// STUB: LOGS 0x1000df50 register choice
void BES_RenderNOD_HIE(s_NOD *nod, s_NOD *root)
{
    if (nod->m_parent && nod->m_parent != root)
        LOG_1000d650(nod->m_pos, nod->m_parent->m_pos, NodSize(nod));
    for (unsigned int i = 0; i < nod->m_nChild; i++) {
        if (nod->m_child[i]->m_model)
            LOG_1000d650(nod->m_child[i]->m_pos, nod->m_pos, NodSize(nod->m_child[i]));
        else
            LOG_1000d650(nod->m_child[i]->m_pos, nod->m_pos, 0.1f);
    }
}

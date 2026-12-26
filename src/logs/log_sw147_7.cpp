// logs.dll: dropping head equipment of a skeleton, releasing animation data.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

extern HANDLE g_110cb9f0;

class c_Vector3 {
public:
    float x, y, z;
};
class c_Matrix {
public:
    float m[16];
};

class c_ske_skelet;
struct s_EQP;

struct s_PosExt {
    float _00[6];
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    void *m_04;                 // +0x04
    void *m_08;                 // +0x08
    c_Matrix m_mat;             // +0x0c
    int _4c[4];
    s_PosExt *m_ext;            // +0x5c
    int m_60;                   // +0x60
    int m_flags;                // +0x64
    int m_68;                   // +0x68
};

struct s_FlyEquip {
    float m_00;                 // +0x00
    float m_04;                 // +0x04
    c_POS *m_pos;               // +0x08
    c_Vector3 m_vel;            // +0x0c
    c_Vector3 m_rot;            // +0x18
};

int SKE_EQP_IsOnHead(void *p); // 0x10108430
int LOG_10108450(c_ske_skelet *s, s_EQP *e, c_Matrix *out); // 0x10108450
void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m); // 0x10012b80

class c_ISKE {
public:
    c_ske_skelet *m_skel;       // +0x00
    int _04[45];
    int m_nEquip;               // +0xb8
    int _bc[10];
    s_EQP *m_equip[20];         // +0xe4
    s_FlyEquip *m_fly[20];      // +0x134
    void M_1006cb10();
};

static inline float RAND_1()
{
    return (float)rand() * (2.0f / 32767.0f) - 1.0f;
}

// STUB: LOGS 0x1006cb10 push of the second HeapAlloc size scheduled before two stores
void c_ISKE::M_1006cb10()
{
    for (unsigned int i = 0; i < (unsigned int)m_nEquip; i++) {
        c_Matrix m;
        if (SKE_EQP_IsOnHead(m_equip[i]) && !m_fly[i] && LOG_10108450(m_skel, m_equip[i], &m)) {
            m_fly[i] = (s_FlyEquip *)HeapAlloc(g_110cb9f0, 0, sizeof(s_FlyEquip));
            memset(m_fly[i], 0, sizeof(s_FlyEquip));
            m_fly[i]->m_00 = 1.5f;
            m_fly[i]->m_04 = 1.5f;
            m_fly[i]->m_vel.x = RAND_1() * 3.0f;
            m_fly[i]->m_vel.y = RAND_1() * 3.0f;
            m_fly[i]->m_vel.z = 0.0f;
            m_fly[i]->m_rot.x = RAND_1() * 10.0f;
            m_fly[i]->m_rot.y = RAND_1() * 10.0f;
            m_fly[i]->m_rot.z = RAND_1() * 10.0f;
            m_fly[i]->m_pos = (c_POS *)HeapAlloc(g_110cb9f0, 0, sizeof(c_POS));
            c_POS *p = m_fly[i]->m_pos;
            memset(p, 0, sizeof(c_POS));
            p->m_parent = 0;
            p->m_60 = 1;
            p->m_04 = 0;
            p->m_08 = 0;
            p->m_ext = 0;
            p->m_flags = 0;
            p->m_68 = 0;
            p->m_ext = (s_PosExt *)HeapAlloc(g_110cb9f0, 0, sizeof(s_PosExt));
            memset(p->m_ext, 0, sizeof(s_PosExt));
            p->m_ext->m_scale.z = 1.0f;
            p->m_ext->m_scale.y = 1.0f;
            p->m_ext->m_scale.x = 1.0f;
            memset(&p->m_mat, 0, sizeof p->m_mat);
            p->m_mat.m[0] = 1.0f;
            p->m_mat.m[5] = 1.0f;
            p->m_mat.m[10] = 1.0f;
            p->m_mat.m[15] = 1.0f;
            p->m_flags |= 0xc;
            BES_POS_FillMoveFromMatrix(m_fly[i]->m_pos, &m);
        }
    }
}

struct s_SkeAnimData {
    int m_id;                   // +0x00
};

class c_ske_stream {
public:
    s_SkeAnimData *m_data;      // +0x00
    int m_refs;                 // +0x04
    ~c_ske_stream()
    {
        m_data->m_id = -1;
        if (m_data) {
            HeapFree(g_110cb9f0, 0, m_data);
            m_data = 0;
        }
    }
    void M_10107e40();
};

// FUNCTION: LOGS 0x10107e40
void c_ske_stream::M_10107e40()
{
    if (m_refs)
        m_refs--;
    if (!m_refs)
        delete this;
}

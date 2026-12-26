// logs.dll: one burning object, per frame.
#include <stdlib.h>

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

struct s_NOD {
    int _00;
    c_POS *m_pos;               // +0x04
};

struct s_EFF;
s_EFF *PTC_Create_Static(ulong k, c_Vector3 *v, float a, float b); // 0x100df290

struct s_BurnState {
    float m_time;               // +0x00
    float m_rnd;                // +0x04
    unsigned char m_flags;      // +0x08
};

struct s_BurnPoint {
    c_Vector3 m_pos;            // +0x00
    void *m_mat;                // +0x0c
};

struct s_BurnPart {             // 0x28 bytes
    int _00[3];
    float m_r;                  // +0x0c
    int _10[3];
    void *m_1c;                 // +0x1c
    unsigned int m_n;           // +0x20
    s_BurnPoint *m_p;           // +0x24
};

class c_BurnFx {
public:
    int m_refs;                 // +0x00
    unsigned int m_n;           // +0x04
    s_BurnPart *m_part;         // +0x08
};

struct s_BurnQueued {           // 0x18 bytes
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
    float m_b;                  // +0x10
    float m_time;               // +0x14
};

struct s_LogEventPtc {          // 0x30 bytes
    float m_time;
    int _04[11];
};

extern int g_10244f50;
extern int g_10244f54;
extern float g_10244f5c;
extern struct s_PtcDef g_10fa3ce0[];
#define g_10fa3cf4 ((s_LogEventPtc *)((char *)&g_10fa3ce0 + 0x14))

class c_COM_BURN_obj {
public:
    ulong m_flags;              // +0x00
    s_NOD *m_nod;               // +0x04
    c_BurnFx *m_fx;             // +0x08
    s_BurnState **m_state;      // +0x0c
    float m_timer;              // +0x10
    unsigned int m_nQueue;      // +0x14
    s_BurnQueued *m_queue;      // +0x18

    void DoTick(float t); // 0x10020cc0
    void M_10021150(); // 0x10021150
    void PutOut(s_BurnPoint *p); // 0x100228e0
};

static __forceinline c_Vector3 XForm(const c_Vector3 *v, const float *m)
{
    if (!m)
        return *v;
    float w = 1.0f / (m[11] * v->z + m[7] * v->y + m[3] * v->x + m[15]);
    c_Vector3 r;
    r.x = (m[8] * v->z + m[4] * v->y + m[0] * v->x + m[12]) * w;
    r.y = (m[9] * v->z + m[5] * v->y + m[1] * v->x + m[13]) * w;
    r.z = (m[10] * v->z + m[6] * v->y + m[2] * v->x + m[14]) * w;
    return r;
}

// STUB: LOGS 0x10020cc0 x87 term order in the inlined transform (compiler picks m7 before m3)
void c_COM_BURN_obj::DoTick(float t)
{
    if (m_flags & 1) {
        m_flags &= ~1;
        m_timer -= t;
        if (m_timer < 0.0f) {
            M_10021150();
            m_timer = ((float)rand() * 6.10370189e-05f - 1.0f) * 0.1f + 0.5f;
        }
        int any = 0;
        for (unsigned int i = 0; i < m_fx->m_n; i++) {
            for (unsigned int j = 0; j < m_fx->m_part[i].m_n; j++) {
                if (m_state[i][j].m_time > 0.0f) {
                    m_flags |= 1;
                    m_state[i][j].m_time -= t;
                    if (!(m_state[i][j].m_time > 0.0f))
                        PutOut(&m_fx->m_part[i].m_p[j]);
                    if (!(m_state[i][j].m_flags & 1)) {
                        g_10244f50++;
                        m_state[i][j].m_rnd -= t;
                        if (!(m_state[i][j].m_rnd > 0.0f)) {
                            c_POS *pos = m_nod->m_pos;
                            pos->GetMatrix();
                            c_Vector3 w;
                            w = XForm(&m_fx->m_part[i].m_p[j].m_pos, pos->m_mat);
                            ulong k = rand() % 3 + 1;
                            PTC_Create_Static(k, &w, m_fx->m_part[i].m_r * 2.8f, 1.0f);
                            m_state[i][j].m_rnd = (((float)rand() * 6.10370189e-05f - 1.0f) * 0.05f + 0.95f) * g_10fa3cf4[k].m_time * g_10244f5c;
                        }
                    }
                } else if (!any && m_state[i][j].m_time == 0.0f)
                    any = 1;
            }
        }
        if (!any)
            m_flags &= ~2;
        for (unsigned int q = 0; q < m_nQueue; q++) {
            g_10244f54++;
            m_queue[q].m_time -= t;
            if (!(m_queue[q].m_time > 0.0f)) {
                c_POS *pos = m_nod->m_pos;
                pos->GetMatrix();
                c_Vector3 w;
                w = XForm(&m_queue[q].m_pos, pos->m_mat);
                ulong k = rand() % 3 + 1;
                PTC_Create_Static(k, &w, m_queue[q].m_r * 2.8f, m_queue[q].m_b);
                m_queue[q].m_time = (((float)rand() * 6.10370189e-05f - 1.0f) * 0.05f + 0.95f) * g_10fa3cf4[k].m_time * g_10244f5c;
            }
        }
    }
}

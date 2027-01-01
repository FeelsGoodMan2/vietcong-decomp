// logs.dll: c_ISKE attached objects and burn areas.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    void operator+=(const c_Vector3 &d) { x += d.x; y += d.y; z += d.z; }
};

inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b) { return c_Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline c_Vector3 operator*(const c_Vector3 &a, float k) { return c_Vector3(a.x * k, a.y * k, a.z * k); }

class c_Matrix {
public:
    float m[16];
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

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
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
    void Init()
    {
        memset(this, 0, sizeof(c_POS));
        m_parent = 0;
        m_refs = 1;
        m_nLink = 0;
        m_link = 0;
        m_move = 0;
        m_flags = 0;
        m_68 = 0;
        m_move = (s_POS_move *)HeapAlloc(g_110cb9f0, 0, sizeof(s_POS_move));
        memset(m_move, 0, sizeof(s_POS_move));
        m_move->m_scale.z = 1.0f;
        m_move->m_scale.y = 1.0f;
        m_move->m_scale.x = 1.0f;
        memset(&m_mat, 0, sizeof(m_mat));
        m_mat.m[0] = 1.0f;
        m_mat.m[5] = 1.0f;
        m_mat.m[10] = 1.0f;
        m_mat.m[15] = 1.0f;
        m_flags |= 0xc;
    }
    void Drop()
    {
        if (--m_refs == 0) {
            if (m_parent)
                m_parent->Release(&m_flags);
            BES_FREE(m_link);
            BES_FREE(m_68);
            BES_FREE(m_move);
            if (this)
                HeapFree(g_110cb9f0, 0, this);
        }
    }
    void Translate(const c_Vector3 &d)
    {
        c_Vector3 v = m_move->m_pos;
        v += d;
        m_move->m_pos = v;
        m_flags |= 4;
    }
    void Rotate(const c_Vector3 &d)
    {
        c_Vector3 v = m_move->m_rot;
        v += d;
        m_move->m_rot = v;
        m_flags |= 4;
    }
    void SetPos(const c_Vector3 &v)
    {
        m_move->m_pos = v;
        m_flags |= 4;
    }
};

struct s_NOD;

struct s_AttFade {
    float m_t;                  // +0x00
    float m_total;              // +0x04
    c_POS *m_pos;               // +0x08
    c_Vector3 m_vel;            // +0x0c
    c_Vector3 m_rotVel;         // +0x18
    void Free() { if (this) HeapFree(g_110cb9f0, 0, this); }
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

class c_ske_bone {
public:
    void GetSphereMat(c_Matrix *out); // 0x10105970
};

class c_ISKE_COL_cluster {
public:
    unsigned int m_n;           // +0x00
    s_sphere *m_sph;            // +0x04
    ulong *m_part;              // +0x08
    c_ske_bone *m_bone;         // +0x0c
    s_sphere *m_bound;          // +0x10
};

class c_ISKE_COL {
public:
    unsigned int m_max;         // +0x00
    unsigned int m_n;           // +0x04
    c_ISKE_COL_cluster *m_cl;   // +0x08
};

struct s_BURN_item {
    unsigned int m_cl;          // +0x00
    unsigned int m_sph;         // +0x04
    float m_t;                  // +0x08
    c_POS *m_pos;               // +0x0c
};

struct s_BURN_area {
    ulong m_part;               // +0x00
    float m_t;                  // +0x04
    unsigned int m_n;           // +0x08
    s_BURN_item *m_item;        // +0x0c
};

class c_ISKE {
public:
    int _00[16];
    c_ISKE_COL *m_col;          // +0x40
    int _44[29];
    unsigned int m_nAtt;        // +0xb8
    s_NOD *m_att[10];           // +0xbc
    void *m_attEqp[10];         // +0xe4
    int m_attFlag[10];          // +0x10c
    s_AttFade *m_attPos[10];    // +0x134
    int _15c[36];
    s_BURN_area *m_burn[10];    // +0x1ec

    void ReleaseAttObjs(int a); // 0x1006a6e0
    void RemAttObj(s_NOD *n, void *e); // 0x1006ad70
    void BurnInitArea(unsigned long a, float b); // 0x1006b060
    void M_1006b350(float t, int b); // 0x1006b350
    void DoTick(float a, int b); // 0x1006cd30
};

void BES_ReleaseNOD(s_NOD *n); // 0x1000cb30
void EQP_Release(void *p); // 0x101082c0
void COM_EXCP_SetProc(unsigned long i, unsigned long v); // 0x1013c280
float PTC_GetRepeat(ulong k); // 0x100e0160
struct s_EFF;
s_EFF *PTC_Create(ulong k, c_POS *p, float a, float b); // 0x100df2c0

static inline void ATT_Delete(s_AttFade *d)
{
    COM_EXCP_SetProc(1, 0xca1);
    COM_EXCP_SetProc(2, (ulong)d);
    COM_EXCP_SetProc(3, (ulong)d->m_pos);
    c_POS *p = d->m_pos;
    if (p)
        p->Drop();
    COM_EXCP_SetProc(1, 0xca2);
    d->Free();
    COM_EXCP_SetProc(1, 0xca3);
}

static inline void BURN_Clear(c_ISKE *s, unsigned long k)
{
    if (s->m_burn[k]) {
        s_BURN_area *a = s->m_burn[k];
        for (unsigned int i = 0; i < a->m_n; i++) {
            if (a->m_item[i].m_pos) {
                a->m_item[i].m_pos->Drop();
                a->m_item[i].m_pos = 0;
            }
        }
        BES_FREE(a->m_item);
        if (a)
            HeapFree(g_110cb9f0, 0, a);
        s->m_burn[k] = 0;
    }
}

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

static __forceinline void POS_Free(c_POS *t)
{
    if (t)
        HeapFree(g_110cb9f0, 0, t);
}

static __forceinline void POS_Drop(c_POS *p)
{
    if (--p->m_refs == 0) {
        if (p->m_parent)
            p->m_parent->Release(&p->m_flags);
        BES_FREE(p->m_link);
        BES_FREE(p->m_68);
        BES_FREE(p->m_move);
        POS_Free(p);
    }
}

static __forceinline void FADE_Delete(s_AttFade *d)
{
    COM_EXCP_SetProc(1, 0xca1);
    COM_EXCP_SetProc(2, (ulong)d);
    COM_EXCP_SetProc(3, (ulong)d->m_pos);
    if (d->m_pos) {
        c_POS *p = d->m_pos;
        POS_Drop(p);
    }
    COM_EXCP_SetProc(1, 0xca2);
    if (d)
        HeapFree(g_110cb9f0, 0, d);
    COM_EXCP_SetProc(1, 0xca3);
}

// FUNCTION: LOGS 0x1006a6e0
void c_ISKE::ReleaseAttObjs(int a)
{
    unsigned int i;
    if (a) {
        for (i = 0; i < m_nAtt; i++) {
            if (m_att[i]) {
                BES_ReleaseNOD(m_att[i]);
                m_att[i] = 0;
            }
            if (m_attEqp[i]) {
                EQP_Release(m_attEqp[i]);
                m_attEqp[i] = 0;
            }
            if (m_attPos[i]) {
                FADE_Delete(m_attPos[i]);
                m_attPos[i] = 0;
            }
        }
        m_nAtt = 0;
    } else {
        for (i = 0; i < m_nAtt; i++) {
            if (m_attFlag[i])
                continue;
            s_NOD *n = m_att[i];
            void *e = m_attEqp[i];
            if (m_attPos[i]) {
                FADE_Delete(m_attPos[i]);
                m_attPos[i] = 0;
            }
            RemAttObj(m_att[i], m_attEqp[i]);
            i--;
            if (n)
                BES_ReleaseNOD(n);
            if (e)
                EQP_Release(e);
        }
    }
}

// FUNCTION: LOGS 0x1006b060
void c_ISKE::BurnInitArea(unsigned long a, float b)
{
    unsigned int n = 0;
    c_ISKE_COL *col = m_col;
    unsigned int i, j;
    for (i = 0; i < col->m_max; i++)
        for (j = 0; j < col->m_cl[i].m_n; j++)
            if (col->m_cl[i].m_part[j] == a)
                n++;
    if (!n)
        return;
    if (m_burn[a]) {
        s_BURN_area *old = m_burn[a];
        s_BURN_item *&it = old->m_item;
        for (unsigned int k = 0; k < old->m_n; k++) {
            if (it[k].m_pos) {
                it[k].m_pos->Drop();
                it[k].m_pos = 0;
            }
        }
        BES_FREE(old->m_item);
        if (old)
            HeapFree(g_110cb9f0, 0, old);
        m_burn[a] = 0;
    }
    s_BURN_area *area = (s_BURN_area *)HeapAlloc(g_110cb9f0, 0, sizeof(s_BURN_area));
    m_burn[a] = area;
    area->m_part = a;
    area->m_t = b;
    area->m_n = n;
    area->m_item = (s_BURN_item *)HeapAlloc(g_110cb9f0, 0, n * sizeof(s_BURN_item));
    s_BURN_item *&items = area->m_item;
    n = 0;
    for (i = 0; i < col->m_max; i++) {
        for (j = 0; j < col->m_cl[i].m_n; j++) {
            if (col->m_cl[i].m_part[j] == a) {
                items[n].m_cl = i;
                items[n].m_sph = j;
                items[n].m_t = 0.0f;
                items[n].m_pos = (c_POS *)HeapAlloc(g_110cb9f0, 0, sizeof(c_POS));
                items[n].m_pos->Init();
                n++;
            }
        }
    }
}

// FUNCTION: LOGS 0x1006b350
void c_ISKE::M_1006b350(float t, int b)
{
    s_BURN_item *it;
    for (long k = 0; k < 10; k++) {
        s_BURN_area *a = m_burn[k];
        if (!a) {
            int v = b;
            continue;
        }
        a->m_t -= t;
        for (int i = 0; i < a->m_n; i++) {
            it = &a->m_item[i];
            c_Matrix m;
            m_col->m_cl[it->m_cl].m_bone->GetSphereMat(&m);
            it->m_pos->SetPos((MulCoord(&m_col->m_cl[it->m_cl].m_sph[it->m_sph].m_pos, (float *)&m)));
            if (a->m_t > 0.0f && !b) {
                it->m_t -= t;
                float w = it->m_t;
                if (w <= 0.0f) {
                    float f = (float)rand() * 6.10370189e-05f - 1.0f;
                    it->m_t = PTC_GetRepeat(1) * (0.2f * f + 1.0f);
                    PTC_Create(1, it->m_pos, 0.5f, 1.0f);
                }
            }
        }
        if (a->m_t < -5.0f)
            BURN_Clear(this, k);
    }
}

// STUB: LOGS 0x1006cd30 x87 order of the fading vectors
void c_ISKE::DoTick(float t, int b)
{
    M_1006b350(t, b);
    for (unsigned int i = 0; i < m_nAtt; i++) {
        s_AttFade *d = m_attPos[i];
        if (!d)
            continue;
        d->m_t -= t;
        if (m_attPos[i]->m_t > 0.0f) {
            d = m_attPos[i];
            d->m_pos->Translate(d->m_vel * t);
            m_attPos[i]->m_vel.z -= t * 8.0f;
            d = m_attPos[i];
            d->m_pos->Rotate(d->m_rotVel * t);
        } else {
            if (m_att[i]) {
                BES_ReleaseNOD(m_att[i]);
                m_att[i] = 0;
            }
            if (m_attEqp[i]) {
                EQP_Release(m_attEqp[i]);
                m_attEqp[i] = 0;
            }
            d = m_attPos[i];
            if (d) {
                ATT_Delete(d);
                m_attPos[i] = 0;
            }
            m_nAtt--;
            m_att[i] = m_att[m_nAtt];
            m_attEqp[i] = m_attEqp[m_nAtt];
            m_attFlag[i] = m_attFlag[m_nAtt];
            m_attPos[i] = m_attPos[m_nAtt];
        }
    }
}

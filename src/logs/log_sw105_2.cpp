// logs.dll: skeleton cloth (SKE_DTH): one step (0x1005aed0), classes as in log_sw29_7.cpp.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};

static __forceinline c_Vector3 DTH_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 DTH_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 DTH_Mul(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0

// inline copy of LOG_10005de0
static __forceinline c_Vector3 DTH_Xform(c_Vector3 *v, float *m)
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

struct c_cface;
extern c_cface *g_103718b0[];

int LOG_100a33c0(c_Vector3 *pos, float r, unsigned int max, c_cface **out); // 0x100a33c0

struct s_DTHBone {
    int _00[7];
    float m_1c[12];             // +0x1c  matrix
    c_Vector3 m_4c;             // +0x4c
    int _58[12];
    s_DTHBone *m_88;            // +0x88  parent
};

struct s_DTHSkelet {
    int m_0;
    s_DTHBone *m_4;             // +0x04
    unsigned int m_8;           // +0x08
    int _0c[4];
    s_DTHBone **m_1c;           // +0x1c
};

class c_ISKE {
public:
    s_DTHSkelet *m_0;           // +0x00
};

struct s_DTHSph {
    int m_flags;                // +0x00
    c_Vector3 m_4;              // +0x04
    c_Vector3 m_10;             // +0x10
    c_Vector3 m_1c;             // +0x1c
    int _28[6];
    float m_40;                 // +0x40
    int m_44;                   // +0x44
    int m_48;                   // +0x48
    float m_4c;                 // +0x4c
    int _50[7];
    void Set(const c_Vector3 &v, int what)
    {
        switch (what) {
        case 0:
            m_1c = v;
            break;
        case 1:
            if (!(m_flags & 1))
                m_10 = v;
            break;
        }
    }
};

void LOG_100597c0(s_DTHSph *s, c_Vector3 *v, int what); // 0x100597c0

struct s_DTHPart {
    int m_flags;                // +0x00
    int _04[7];
    c_Vector3 m_20;             // +0x20
    c_Vector3 m_2c;             // +0x2c
    c_Vector3 m_38;             // +0x38
    int _44[6];
    unsigned int m_n;           // +0x5c
    s_DTHSph *m_sph;            // +0x60
    void Set(const c_Vector3 &v, int what)
    {
        switch (what) {
        case 0:
            m_38 = v;
            break;
        case 1:
            if (!(m_flags & 1))
                m_2c = v;
            break;
        }
    }
};

class c_SKE_DTH {
public:
    int m_flags;                // +0x00
    int _04[2];
    unsigned int m_n;           // +0x0c
    s_DTHPart **m_p;            // +0x10
    c_ISKE *m_ske;              // +0x14
    int m_18;                   // +0x18
    int m_1c;
    float m_20;                 // +0x20  movement of the step
    int m_24;
    c_Vector3 m_28;             // +0x28  root position now
    c_Vector3 m_34;             // +0x34  root position of the last step
    unsigned int m_40;
    unsigned int m_44;
    c_Vector3 *m_48;            // +0x48  joint stream, position first

    void M_10059420(int what);
    void M_10059cd0(int part, c_cface **faces, int n, int what); // 0x10059cd0
    void M_1005a0d0(s_DTHBone *b);
    void M_1005a230(int kind); // 0x1005a230
    void M_1005aed0(int a);
    void M_1005ba40(s_DTHBone *b);
};

// STUB: LOGS 0x1005aed0 complete; registers and stack slots
void c_SKE_DTH::M_1005aed0(int a)
{
    m_18 = a;
    unsigned int i;
    for (i = 0; i < m_n; i++) {
        s_DTHPart *p = m_p[i];
        s_DTHSph *s = p->m_sph;
        for (unsigned int j = 0; j < p->m_n; j++, s++)
            s->m_flags &= ~1;
        p->m_flags &= ~1;
    }
    m_20 = 0;

    c_Vector3 *root = &m_ske->m_0->m_4->m_4c;
    m_28.Set(root->x, root->y, root->z);
    c_Vector3 *last = &m_34;
    c_Vector3 h = DTH_Mul(DTH_Sub(m_28, *last), 0.5f);
    c_Vector3 mid = DTH_Add(h, *last);
    int n = LOG_100a33c0(&mid, (float)sqrt(h.x * h.x + h.y * h.y + h.z * h.z) + 1.0f, 0x400, g_103718b0);
    *m_48 = m_ske->m_0->m_4->m_4c;

    s_DTHPart *p = m_p[0];
    {
        float *m = m_ske->m_0->m_4->m_1c;
        s_DTHSph *s = p->m_sph;
        for (i = 0; i < p->m_n; i++, s++) {
            c_Vector3 v = DTH_Xform(&s->m_4, m);
            LOG_100597c0(s, &v, 0);
        }
        p->Set(LOG_10005de0(&p->m_20, m), 0);
    }
    M_10059cd0(0, g_103718b0, n, 0);
    // both branches are the same in the original as well
    if (p->m_flags & 1)
        M_1005a0d0(m_ske->m_0->m_4);
    else
        M_1005a0d0(m_ske->m_0->m_4);
    M_1005a230(0);
    M_1005ba40(m_ske->m_0->m_4);

    p = m_p[1];
    {
        float *m = m_ske->m_0->m_1c[22]->m_88->m_1c;
        s_DTHSph *s = p->m_sph;
        for (i = 0; i < p->m_n; i++, s++)
            s->Set(DTH_Xform(&s->m_4, m), 0);
        p->Set(LOG_10005de0(&p->m_20, m), 0);
    }
    M_10059cd0(1, g_103718b0, n, 0);
    if (p->m_flags & 1) {
        M_1005a230(1);
        M_1005ba40(m_ske->m_0->m_4);
    }

    p = m_p[3];
    {
        float *m = m_ske->m_0->m_1c[24]->m_88->m_1c;
        s_DTHSph *s = p->m_sph;
        for (i = 0; i < p->m_n; i++, s++) {
            c_Vector3 v = DTH_Xform(&s->m_4, m);
            LOG_100597c0(s, &v, 0);
        }
        p->Set(LOG_10005de0(&p->m_20, m), 0);
    }
    M_10059cd0(3, g_103718b0, n, 0);
    if (p->m_flags & 1) {
        M_1005a230(3);
        M_1005ba40(m_ske->m_0->m_4);
    }

    p = m_p[2];
    {
        float *a2 = m_ske->m_0->m_1c[2]->m_88->m_1c;
        float *b2 = m_ske->m_0->m_1c[7]->m_88->m_1c;
        s_DTHSph *s = p->m_sph;
        for (i = 0; i < p->m_n; i++, s++) {
            c_Vector3 v1 = LOG_10005de0(&s->m_4, a2);
            c_Vector3 v = DTH_Mul(DTH_Add(v1, LOG_10005de0(&s->m_4, b2)), 0.5f);
            LOG_100597c0(s, &v, 0);
        }
    }
    M_10059cd0(2, g_103718b0, n, 0);
    if (p->m_flags & 1) {
        M_1005a230(2);
        M_1005ba40(m_ske->m_0->m_4);
    }

    M_10059420(1);
    c_Vector3 *r = &m_ske->m_0->m_4->m_4c;
    last->Set(r->x, r->y, r->z);
}

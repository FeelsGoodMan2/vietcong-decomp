// logs.dll: skeleton cloth (SKE_DTH): collision of one part and one step with a time (0x10059cd0, 0x1005a740).
class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
    void operator+=(c_Vector3 b) { x = b.x + x; y = b.y + y; z = b.z + z; }
    void operator*=(float k) { x = k * x; y = k * y; z = k * z; }
};

inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline c_Vector3 DTH_Mul(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

static inline c_Vector3 DTH_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

c_Vector3 LOG_10029940(const c_Vector3 &a, float k); // 0x10029940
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

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
};

extern c_cface *g_103708b0[];
extern int g_10ff7a40;

int CALC_InterSphereMovCface(c_Vector3 *a, c_Vector3 *b, float r, c_cface *f, float *t, c_Vector3 *v, int *k); // 0x10028d30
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

struct s_DTHSph {               // 0x6c
    int m_flags;                // +0x00
    c_Vector3 m_4;              // +0x04
    c_Vector3 m_10;             // +0x10
    c_Vector3 m_1c;             // +0x1c
    c_Vector3 m_28;             // +0x28
    c_Vector3 m_34;             // +0x34
    float m_40;                 // +0x40
    int m_44;                   // +0x44
    int m_48;                   // +0x48
    float m_4c;                 // +0x4c
    float m_50;                 // +0x50
    c_Vector3 m_54;             // +0x54
    c_Vector3 m_60;             // +0x60
    void Set(c_Vector3 v, int what)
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
    float m_4;                  // +0x04
    c_Vector3 m_8;              // +0x08
    c_Vector3 m_14;             // +0x14
    c_Vector3 m_20;             // +0x20
    c_Vector3 m_2c;             // +0x2c
    c_Vector3 m_38;             // +0x38
    c_Vector3 m_44;             // +0x44
    float m_50;                 // +0x50
    float m_54;                 // +0x54
    unsigned int m_58;          // +0x58
    unsigned int m_n;           // +0x5c
    s_DTHSph *m_sph;            // +0x60
    void Set(c_Vector3 v, int what)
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
    int _04;
    unsigned int m_8;           // +0x08
    unsigned int m_n;           // +0x0c
    s_DTHPart **m_p;            // +0x10
    c_ISKE *m_ske;              // +0x14
    float m_18;                 // +0x18
    float m_1c;                 // +0x1c  time so far
    float m_20;                 // +0x20  movement of the step
    float m_24;                 // +0x24  movement of the last step
    c_Vector3 m_28;             // +0x28
    c_Vector3 m_34;             // +0x34
    unsigned int m_40;
    unsigned int m_44;
    c_Vector3 *m_48;            // +0x48  joint stream, position first

    void M_10059420(int what); // 0x10059420
    int M_10059870(int idx, c_cface **faces, unsigned int nFaces, int use); // 0x10059870
    int M_10059cd0(int part, c_cface **faces, unsigned int n, int what);
    void M_1005a0d0(s_DTHBone *b); // 0x1005a0d0
    void M_1005a230(int kind); // 0x1005a230
    int M_1005a740(float dt);
    void M_1005ba40(s_DTHBone *b); // 0x1005ba40
};

// FUNCTION: LOGS 0x10059cd0
int c_SKE_DTH::M_10059cd0(int part, c_cface **faces, unsigned int n, int what)
{
    s_DTHPart *p = m_p[part];
    s_DTHSph *s = p->m_sph;
    int hit = 0;
    p->m_4 = 1.0f;
    p->m_flags &= ~1;
    float t;
    c_Vector3 v, d;
    for (unsigned int i = 0; i < p->m_n; s++, i++) {
        s->m_flags &= ~1;
        if (what)
            d = s->m_34 - s->m_10;
        else
            d = s->m_1c - s->m_10;
        float best = 1.0f;
        unsigned int j;
        for (j = 0; j < n; j++) {
            int k;
            if (CALC_InterSphereMovCface(&s->m_10, &d, s->m_40, faces[j], &t, &v, &k)) {
                if (t < 0.0f && t > -0.0001)
                    t = 0.0f;
                else if (t >= 1.0f || t < 0.0f)
                    continue;
                if (t < best) {
                    s->m_50 = t;
                    s->m_54 = v;
                    s->m_60 = faces[j]->m_n;
                    s->m_flags |= 1;
                    best = t;
                    hit = 1;
                }
            }
        }
        if (best != 1.0f && best < p->m_4) {
            // t, v and faces[n] of the last test, as in the original
            p->m_flags |= 1;
            p->m_58 = i;
            p->m_8 = v;
            p->m_14 = faces[n]->m_n;
            p->m_4 = t;
        }
    }
    if (p->m_flags & 1) {
        float k = p->m_4 * 0.9f;
        s = p->m_sph;
        for (unsigned int i = 0; i < p->m_n; s++, i++) {
            d = s->m_1c - s->m_10;
            s->m_28 = DTH_Add(DTH_Mul(d, k), s->m_10);
            s->m_flags |= 1;
        }
        p->m_44 = p->m_38 - p->m_2c;
        p->m_44 *= k;
        p->m_44 += p->m_2c;
    }
    return hit;
}

// FUNCTION: LOGS 0x1005a740
int c_SKE_DTH::M_1005a740(float dt)
{
    if (dt == 0.0f)
        return 0;
    m_18 = dt;
    m_1c += dt;
    m_20 = 0;
    for (unsigned int i = 0; i < m_n; i++) {
        s_DTHPart *p = m_p[i];
        s_DTHSph *s = p->m_sph;
        for (unsigned int j = 0; j < p->m_n; s++, j++)
            s->m_flags &= ~1;
        p->m_flags &= ~1;
    }
    m_ske->m_0->m_4->m_4c.x = m_34.x;
    m_ske->m_0->m_4->m_4c.y = m_34.y;
    m_ske->m_0->m_4->m_4c.z = m_34.z;
    m_28.Set(m_ske->m_0->m_4->m_4c.x, m_ske->m_0->m_4->m_4c.y, m_ske->m_0->m_4->m_4c.z);
    c_Vector3 pos = m_28;
    int n = LOG_100a33c0(&pos, 1.0f, 0x400, g_103708b0);
    *m_48 = m_ske->m_0->m_4->m_4c;

    s_DTHPart *p;
    {
        p = m_p[0];
        float *m = m_ske->m_0->m_4->m_1c;
        s_DTHSph *s = p->m_sph;
        for (unsigned int i = 0; i < p->m_n; s++, i++)
            s->Set(DTH_Xform(&s->m_4, m), 0);
        p->Set(LOG_10005de0(&p->m_20, m), 0);
    }
    M_10059870(0, g_103708b0, n, 0);
    if (p->m_flags & 1) {
        M_1005a0d0(m_ske->m_0->m_4);
        M_1005a230(0);
        M_1005ba40(m_ske->m_0->m_4);
    } else {
        m_48->z += m_p[0]->m_50;
        M_1005a0d0(m_ske->m_0->m_4);
        M_1005a230(0);
        M_1005ba40(m_ske->m_0->m_4);
    }

    {
        p = m_p[1];
        float *m = m_ske->m_0->m_1c[22]->m_88->m_1c;
        s_DTHSph *s = p->m_sph;
        for (unsigned int i = 0; i < p->m_n; s++, i++)
            s->Set(DTH_Xform(&s->m_4, m), 0);
        p->Set(LOG_10005de0(&p->m_20, m), 0);
    }
    M_10059870(1, g_103708b0, n, 0);
    M_1005a230(1);
    M_1005ba40(m_ske->m_0->m_4);

    {
        p = m_p[3];
        float *m = m_ske->m_0->m_1c[24]->m_88->m_1c;
        s_DTHSph *s = p->m_sph;
        for (unsigned int i = 0; i < p->m_n; s++, i++)
            { c_Vector3 v; v = DTH_Xform(&s->m_4, m); s->Set(v, 0); }
        p->Set(LOG_10005de0(&p->m_20, m), 0);
    }
    M_10059870(3, g_103708b0, n, 0);
    M_1005a230(3);
    M_1005ba40(m_ske->m_0->m_4);

    {
        float *b = m_ske->m_0->m_1c[7]->m_88->m_1c;
        float *a = m_ske->m_0->m_1c[2]->m_88->m_1c;
        p = m_p[2];
        s_DTHSph *s = p->m_sph;
        for (unsigned int i = 0; i < p->m_n; s++, i++) {
            c_Vector3 v, v1;
            v1 = DTH_Xform(&s->m_4, a);
            v = LOG_10029940(v1.Add(LOG_10005de0(&s->m_4, b)), 0.5f);
            LOG_100597c0(s, &v, 0);
        }
    }
    M_10059870(2, g_103708b0, n, 0);
    M_1005a230(2);
    M_1005ba40(m_ske->m_0->m_4);
    M_10059420(1);
    m_34.Set(m_ske->m_0->m_4->m_4c.x, m_ske->m_0->m_4->m_4c.y, m_ske->m_0->m_4->m_4c.z);

    if (m_1c > 10.0f)
        goto end;
    if (m_20 == m_24) {
        if (m_8 > 50) {
        end:
            m_flags |= 1;
            g_10ff7a40++;
            return 1;
        }
        m_8++;
        return 1;
    }
    m_24 = m_20;
    return 1;
}

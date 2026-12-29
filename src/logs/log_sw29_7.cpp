// logs.dll: skeleton cloth (SKE_DTH): collision parts of the body with bound points (0x100549d0, 0x10059420-0x1005c180).
#include <windows.h>
#include <math.h>
#include <string.h>

extern HANDLE g_110cb9f0;

struct s_Quat {
    float w, x, y, z;
    s_Quat() {}
    void SetAxis(float angle, float ax, float ay, float az);
};

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    void operator/=(float k);
    c_Vector3 &operator+=(c_Vector3 b) { x += b.x; y += b.y; z += b.z; return *this; }
};

inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

c_Vector3 operator*(const c_Vector3 &a, float k); // 0x10029940

c_Vector3 LOG_10005de0(const c_Vector3 &v, float *m); // 0x10005de0
void LOG_1008cfd0(s_Quat *q, float *m); // 0x1008cfd0
void LOG_1008d0f0(s_Quat *q); // 0x1008d0f0
void LOG_1008d150(s_Quat *a, s_Quat *b, s_Quat *r); // 0x1008d150
void LOG_1008d3f0(c_Vector3 *v, s_Quat *q, c_Vector3 *r); // 0x1008d3f0

// FUNCTION: LOGS 0x100549d0
void c_Vector3::operator/=(float k)
{
    x /= k;
    y /= k;
    z /= k;
}

#define CMP3(r, op, a, b, c) \
    if (a op b) { \
        if (a op c) \
            r = a; \
        else \
            r = c; \
    } else if (b op c) \
        r = b; \
    else \
        r = c;

class c_LogTriBox {
public:
    int M_100549f0(c_Vector3 *v, float *box);
};

// FUNCTION: LOGS 0x100549f0
int c_LogTriBox::M_100549f0(c_Vector3 *v, float *box)
{
    CMP3(box[0], <, v[0].x, v[1].x, v[2].x)
    CMP3(box[1], >, v[0].x, v[1].x, v[2].x)
    CMP3(box[2], <, v[0].y, v[1].y, v[2].y)
    CMP3(box[3], >, v[0].y, v[1].y, v[2].y)
    return 0;
}

struct s_DTHBoneDef {
    int m_0;
    char *m_type;               // +0x04
};

struct s_DTHBone;

struct s_DTHChildren {
    unsigned int m_n;           // +0x00
    s_DTHBone *m_bone[1];       // +0x04
};

struct s_DTHBone {
    int m_0;
    s_DTHBoneDef *m_4;          // +0x04
    unsigned char m_8;          // +0x08
    unsigned char m_9;
    unsigned short m_a;         // +0x0a
    s_Quat m_c;                 // +0x0c
    float m_1c[12];             // +0x1c
    c_Vector3 m_4c;             // +0x4c
    int m_58;
    c_Vector3 *m_5c;            // +0x5c
    int _60[4];
    c_Vector3 m_70;             // +0x70
    c_Vector3 m_7c;             // +0x7c
    s_DTHBone *m_88;            // +0x88
    s_DTHChildren *m_8c;        // +0x8c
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
    int _04[39];
    void *m_a0;                 // +0xa0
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
    void Move(float *m, int what)
    {
        s_DTHSph *s = m_sph;
        for (unsigned int i = 0; i < m_n; i++, s++)
            s->Set(LOG_10005de0(s->m_4, m), what);
        Set(LOG_10005de0(m_20, m), what);
    }
};

class c_LogPtrArray {
public:
    int m_flags;                // +0x00
    int _04[2];
    unsigned int m_n;           // +0x0c
    s_DTHPart **m_p;            // +0x10
    void Free(); // 0x10059810
    void FreeI()
    {
        if (m_n) {
            for (unsigned int i = 0; i < m_n; i++)
                if (m_p[i])
                    HeapFree(g_110cb9f0, 0, m_p[i]);
            if (m_p) {
                HeapFree(g_110cb9f0, 0, m_p);
                m_p = 0;
            }
        }
    }
};

class c_SKE_DTH : public c_LogPtrArray {
public:
    c_ISKE *m_ske;              // +0x14
    int m_18;
    int m_1c;                   // +0x1c
    int m_20;
    int m_24;                   // +0x24
    int _28[3];
    c_Vector3 m_34;             // +0x34
    unsigned int m_40;          // +0x40
    unsigned int m_44;          // +0x44
    char *m_48;                 // +0x48

    c_SKE_DTH() { memset(this, 0, sizeof(*this)); }
    ~c_SKE_DTH()
    {
        if (m_48) {
            HeapFree(g_110cb9f0, 0, m_48);
            m_48 = 0;
        }
        FreeI();
    }
    __forceinline void SetMid(int i, c_Vector3 a, c_Vector3 b)
    {
        m_p[i]->m_sph[0].m_40 = 0.1f;
        c_Vector3 *o = &m_p[i]->m_sph[0].m_4;
        o->x = (a.x + b.x) * 0.5f;
        o->y = (a.y + b.y) * 0.5f;
        o->z = (a.z + b.z) * 0.5f;
    }
    void M_10059420(int what);
    void M_1005a0d0(s_DTHBone *b);
    int M_1005b5e0(s_DTHPart *p, int bone, int i, float x, float y, float z, float r);
    void M_1005b6f0();
    void M_1005ba40(s_DTHBone *b);
    unsigned int M_1005be50(char *p);
    int M_1005bff0(char *p);
};

// STUB: LOGS 0x10059420 register allocation, one more vector temporary in the last loop
void c_SKE_DTH::M_10059420(int what)
{
    m_p[1]->Move(m_ske->m_0->m_1c[22]->m_88->m_1c, what);
    m_p[0]->Move(m_ske->m_0->m_4->m_1c, what);
    m_p[3]->Move(m_ske->m_0->m_1c[23]->m_1c, what);
    float *a = m_ske->m_0->m_1c[2]->m_88->m_1c;
    float *b = m_ske->m_0->m_1c[7]->m_88->m_1c;
    s_DTHPart *p = m_p[2];
    s_DTHSph *s = p->m_sph;
    for (unsigned int i = 0; i < p->m_n; i++, s++) {
        c_Vector3 v = LOG_10005de0(s->m_4, a);
        v = (v + LOG_10005de0(s->m_4, b)) * 0.5f;
        LOG_100597c0(s, &v, what);
    }
}

#pragma optimize("y", off)
// STUB: LOGS 0x1005a0d0 ebp frame, this and the loop counter swap places
void c_SKE_DTH::M_1005a0d0(s_DTHBone *b)
{
    s_Quat q;
    unsigned int i, j;
    if (b->m_88) {
        s_Quat t = b->m_88->m_c;
        t.x = -t.x;
        t.y = -t.y;
        t.z = -t.z;
        LOG_1008d150(&b->m_c, &t, &q);
    } else
        q = b->m_c;
    for (i = 0; i < b->m_8; i++) {
        char *p = m_48 + b->m_a;
        for (j = 0; j < b->m_8; j++) {
            switch (b->m_4->m_type[j]) {
            case 0:
                p += 4;
                break;
            case 1:
                p += 4;
                break;
            case 2:
                p += 4;
                break;
            case 6:
                *(s_Quat *)p = q;
                p += sizeof(s_Quat);
                break;
            }
        }
    }
    if (b->m_8c)
        for (i = 0; i < b->m_8c->m_n; i++)
            M_1005a0d0(b->m_8c->m_bone[i]);
}
#pragma optimize("", on)

// STUB: LOGS 0x1005b5e0 fxch/fadd order in the parent loop
int c_SKE_DTH::M_1005b5e0(s_DTHPart *p, int bone, int i, float x, float y, float z, float r)
{
    c_Vector3 s, v;
    s.x = 0;
    s.y = 0;
    s.z = 0;
    for (s_DTHBone *b = m_ske->m_0->m_1c[bone]->m_88; b; b = b->m_88)
        s += b->m_70;
    v.x = x;
    v.y = y;
    v.z = z;
    p->m_sph[i].m_40 = r;
    p->m_sph[i].m_4 = v;
    s.x += x;
    s.y += y;
    s.z += z;
    p->m_sph[i].m_4c = (float)sqrt(s.z * s.z + s.y * s.y + s.x * s.x);
    return 1;
}

static __forceinline s_DTHPart *DTH_NewPart(int n)
{
    s_DTHPart *p = (s_DTHPart *)HeapAlloc(g_110cb9f0, 0, 0x64 + n * sizeof(s_DTHSph));
    memset(p, 0, 0x64 + n * sizeof(s_DTHSph));
    p->m_n = n;
    p->m_sph = (s_DTHSph *)((char *)p + 0x64);
    return p;
}

static __forceinline void DTH_SetMidPart(c_SKE_DTH *d, int i, c_Vector3 a, c_Vector3 b)
{
    d->m_p[i]->m_sph[0].m_40 = 0.1f;
    float x = (b.x + a.x) * 0.5f;
    c_Vector3 *o = &d->m_p[i]->m_sph[0].m_4;
    o->x = x;
    o->y = (b.y + a.y) * 0.5f;
    o->z = (b.z + a.z) * 0.5f;
}

// FUNCTION: LOGS 0x1005b6f0
void c_SKE_DTH::M_1005b6f0()
{
    s_DTHPart *p;
    int i;
    Free();
    m_n = 4;
    m_p = (s_DTHPart **)HeapAlloc(g_110cb9f0, 0, 4 * sizeof(s_DTHPart *));

    m_p[0] = DTH_NewPart(4);
    p = m_p[0];
    i = M_1005b5e0(p, 1, 0, 0.0733861998f, 0.0216163006f, -0.0133793f, 0.0876830965f);
    i += M_1005b5e0(p, 1, i, 0.0535064004f, -0.0654375032f, -0.0563367009f, 0.0812743977f);
    i += M_1005b5e0(p, 6, i, -0.0901980028f, 0.0216163006f, -0.0142221004f, 0.0853357017f);
    i += M_1005b5e0(p, 6, i, -0.0700474009f, -0.0662415028f, -0.0563367009f, 0.080848597f);
    p->m_20.Set(0, 0, 0);

    m_p[1] = DTH_NewPart(6);
    p = m_p[1];
    i = M_1005b5e0(p, 22, 0, -0.107698999f, -0.0583867989f, 0.257019013f, 0.0917939022f);
    i += M_1005b5e0(p, 22, i, -0.109673999f, -0.0163936f, 0.280728012f, 0.102217004f);
    i += M_1005b5e0(p, 22, i, 0.101450004f, -0.0574986003f, 0.254040986f, 0.0901745036f);
    i += M_1005b5e0(p, 22, i, 0.0987654999f, -0.0174071994f, 0.281922013f, 0.112313002f);
    i += M_1005b5e0(p, 13, i, 0.0701609999f, -0.00243727001f, 0.0134806996f, 0.0843568966f);
    i += M_1005b5e0(p, 18, i, -0.0631064996f, 0.00546331005f, 0.0124072004f, 0.0824415982f);
    p->m_20.Set(m_ske->m_0->m_1c[22]->m_70.x, m_ske->m_0->m_1c[22]->m_70.y, m_ske->m_0->m_1c[22]->m_70.z);

    m_p[3] = DTH_NewPart(1);
    p = m_p[3];
    M_1005b5e0(p, 24, 0, 0.0f, -0.0296580009f, 0.0825219005f, 0.084974803f);
    p->m_20.Set(m_ske->m_0->m_1c[24]->m_70.x, m_ske->m_0->m_1c[24]->m_70.y, m_ske->m_0->m_1c[24]->m_70.z);

    m_p[2] = DTH_NewPart(1);
    m_p[2]->m_20.Set(0, 0, 0);
    DTH_SetMidPart(this, 2, m_ske->m_0->m_1c[7]->m_70, m_ske->m_0->m_1c[2]->m_70);
    M_10059420(1);
}

#pragma optimize("y", off)
// STUB: LOGS 0x1005ba40 ebp frame, second copy of the stream pointer in the argument slot
void c_SKE_DTH::M_1005ba40(s_DTHBone *b)
{
    float *p = (float *)(m_48 + b->m_a);
    c_Vector3 v = b->m_70;
    s_Quat *q = &b->m_c;
    unsigned int i;
    if (!b->m_88) {
        q->w = 1.0f;
        q->x = 0;
        q->y = 0;
        q->z = 0;
    } else
        *q = b->m_88->m_c;
    if (b->m_8 && p) {
        s_Quat r;
        r.w = 1.0f;
        r.x = 0;
        r.y = 0;
        r.z = 0;
        for (i = 0; i < b->m_8; i++) {
            switch (b->m_4->m_type[i]) {
            case 0:
                v.x += *p++;
                break;
            case 1:
                v.y += *p++;
                break;
            case 2:
                v.z += *p++;
                break;
            case 6:
                LOG_1008d3f0(&v, q, &b->m_7c);
                LOG_1008d150((s_Quat *)p, q, &r);
                p += 4;
                break;
            }
        }
        *q = r;
    } else
        LOG_1008d3f0(&v, q, &b->m_7c);
    LOG_1008d0f0(q);
    LOG_1008cfd0(q, b->m_1c);
    b->m_7c.x += b->m_5c->x;
    b->m_7c.y += b->m_5c->y;
    b->m_7c.z += b->m_5c->z;
    b->m_4c.x = b->m_7c.x;
    b->m_4c.y = b->m_7c.y;
    b->m_4c.z = b->m_7c.z;
    if (b->m_8c)
        for (i = 0; i < b->m_8c->m_n; i++)
            M_1005ba40(b->m_8c->m_bone[i]);
}
#pragma optimize("", on)

// FUNCTION: LOGS 0x1005bc60
void *SKE_DTH_Init(c_ISKE *s)
{
    c_SKE_DTH *p = new c_SKE_DTH;
    p->m_ske = s;
    p->M_1005b6f0();
    p->m_40 = s->m_0->m_8;
    p->m_1c = 0;
    p->m_44 = p->m_40 * 16 + 12;
    p->m_48 = (char *)HeapAlloc(g_110cb9f0, 0, p->m_44);
    p->m_34.Set(s->m_0->m_4->m_4c.x, s->m_0->m_4->m_4c.y, s->m_0->m_4->m_4c.z);
    return p;
}

// FUNCTION: LOGS 0x1005bce0
void SKE_DTH_Release(void *p)
{
    delete (c_SKE_DTH *)p;
}

// FUNCTION: LOGS 0x1005bd60
int SKE_DTH_Save(unsigned char *buf, unsigned long *size, void *p)
{
    c_SKE_DTH *d = (c_SKE_DTH *)p;
    *size = d->M_1005be50(0);
    if (buf) {
        d->M_1005be50((char *)buf);
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1005bd90
void SKE_DTH_Load(void *buf, unsigned long size, c_ISKE *s)
{
    s->m_a0 = SKE_DTH_Init(s);
    if (!((c_SKE_DTH *)s->m_a0)->M_1005bff0((char *)buf)) {
        delete (c_SKE_DTH *)s->m_a0;
        s->m_a0 = 0;
    }
}

#define PUT(T, v) \
    if (p) { \
        *(T *)p = v; \
        p = (char *)((T *)p + 1); \
        size += sizeof(T); \
    } else \
        size += sizeof(T);

// FUNCTION: LOGS 0x1005be50
unsigned int c_SKE_DTH::M_1005be50(char *p)
{
    unsigned int size = 0;
    unsigned int i, j;
    PUT(int, 2)
    PUT(c_Vector3, m_34)
    PUT(int, m_flags)
    PUT(int, m_24)
    if (m_flags & 1) {
        if (p) {
            memcpy(p, m_48, m_44);
            p += m_44;
            size += m_44;
        } else
            size += m_44;
    }
    for (i = 0; i < m_n; i++) {
        s_DTHPart *e = m_p[i];
        PUT(int, e->m_flags)
        PUT(unsigned int, e->m_n)
        PUT(c_Vector3, e->m_2c)
        for (j = 0; j < e->m_n; j++) {
            s_DTHPart &q = *e;
            PUT(c_Vector3, q.m_sph[j].m_10)
            PUT(int, q.m_sph[j].m_flags)
            PUT(int, q.m_sph[j].m_44)
            PUT(int, q.m_sph[j].m_48)
        }
    }
    return size;
}

#define GET(T, v) \
    v = *(T *)p; \
    p += sizeof(T);

// FUNCTION: LOGS 0x1005bff0
int c_SKE_DTH::M_1005bff0(char *p)
{
    int ver;
    unsigned int i, j;
    GET(int, ver)
    if (ver == 2) {
    GET(c_Vector3, m_34)
    GET(int, m_flags)
    GET(int, m_24)
    if (m_flags & 1) {
        memcpy(m_48, p, m_44);
        p += m_44;
    }
    for (i = 0; i < m_n; i++) {
        s_DTHPart *e = m_p[i];
        GET(int, e->m_flags)
        GET(unsigned int, e->m_n)
        GET(c_Vector3, e->m_2c)
        for (j = 0; j < e->m_n; j++) {
            s_DTHSph *&q = e->m_sph;
            GET(c_Vector3, q[j].m_10)
            GET(int, q[j].m_flags)
            GET(int, q[j].m_44)
            GET(int, q[j].m_48)
        }
    }
    return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1005c120
void s_Quat::SetAxis(float angle, float ax, float ay, float az)
{
    float half = angle * 0.5f;
    float k = (float)sin(half) * (1.0f / (float)sqrt(ax * ax + ay * ay + az * az));
    x = k * ax;
    y = k * ay;
    z = k * az;
    w = (float)cos(half);
}

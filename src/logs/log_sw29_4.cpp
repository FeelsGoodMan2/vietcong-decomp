// logs.dll: I3D driver loading and the inverse kinematics object (0x10056cd0-0x10059870).
#include <windows.h>
#include <math.h>
#include <string.h>
#include <new.h>

class c_RenDev;

struct s_NetEvent;

extern HANDLE g_110cb9f0;
extern c_RenDev *(*g_1036f88c)();
extern void *g_1036f894;
extern float g_1036f898;
extern float g_1036f89c;
extern c_RenDev *g_1036f8a0;
extern HMODULE g_1036f8a4;

void LG(unsigned long level, char *fmt, ...); // 0x10138220
int LOG_10130a40(s_NetEvent *e, int a); // 0x10130a40
s_NetEvent *LOG_10130a80(int a); // 0x10130a80
void LOG_10130a90(s_NetEvent *e); // 0x10130a90
HMODULE LOG_10056ed0(char *name); // 0x10056ed0

class c_LogRefSrc {
public:
    virtual void AddRef();
    virtual void Release();
};

class c_LogDownload {
public:
    c_LogRefSrc *m_4;           // +0x04
    char m_buf[532];            // +0x08
    int m_refs;                 // +0x21c
    s_NetEvent *m_event;        // +0x220
    c_LogDownload(c_LogRefSrc *p);
    virtual void V0(); // 0x10056d30
    ~c_LogDownload() { m_4->Release(); LOG_10130a90(m_event); }
    int Wait();
    void Release();
};

// FUNCTION: LOGS 0x10056cd0
int c_LogDownload::Wait()
{
    return LOG_10130a40(m_event, 1);
}

// FUNCTION: LOGS 0x10056cf0
c_LogDownload::c_LogDownload(c_LogRefSrc *p)
{
    m_refs = 1;
    m_4 = p;
    m_4->AddRef();
    m_event = LOG_10130a80(0);
}

// FUNCTION: LOGS 0x10056d40
void c_LogDownload::Release()
{
    if (--m_refs == 0)
        delete this;
}

// FUNCTION: LOGS 0x10056e10
int COM_InitI3D(char *name, unsigned long w, unsigned long h)
{
    LG(13, "COM_InitI3D : %s", name);
    g_1036f89c = (float)w;
    g_1036f898 = (float)h;
    g_1036f8a4 = LOG_10056ed0(name);
    if (!g_1036f8a4)
        return 0;
    g_1036f8a0 = g_1036f88c();
    LG(13, "COM_InitI3D done");
    return 1;
}

// FUNCTION: LOGS 0x10056ea0
int COM_ReleaseI3D()
{
    if (g_1036f8a4)
        FreeLibrary(g_1036f8a4);
    g_1036f8a4 = 0;
    g_1036f8a0 = 0;
    return 1;
}

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    c_Vector3 &operator-=(c_Vector3 b) { x -= b.x; y -= b.y; z -= b.z; return *this; }
};

struct s_Quat {
    float w, x, y, z;
};

struct s_IKParent {
    int _00;
    char *m_4;                  // +0x04
    int _08;
    int m_type;                 // +0x0c
};

struct s_IKChildren {
    unsigned int m_n;           // +0x00
    struct s_IKBone *m_bone[1]; // +0x04
};

struct s_IKBone {
    int m_0;                    // +0x00
    s_IKParent *m_4;            // +0x04
    unsigned char m_8;          // +0x08
    char _09;
    unsigned short m_a;         // +0x0a
    s_Quat m_c;                 // +0x0c
    float m_1c[12];             // +0x1c
    c_Vector3 m_4c;             // +0x4c
    int _58;
    c_Vector3 *m_5c;            // +0x5c
    int _60[4];
    c_Vector3 m_70;             // +0x70
    c_Vector3 m_7c;             // +0x7c
    s_IKBone *m_88;             // +0x88
    s_IKChildren *m_child;      // +0x8c
    int _90[4];
    struct s_IKNode *m_node;    // +0xa0
};

struct s_IKNode {
    int m_flags;                // +0x00
    int _04[3];
    c_Vector3 m_pos;            // +0x10
    int _1c[16];
    c_Vector3 m_old;            // +0x5c
    int _68[3];
    float m_74, m_78, m_7c;     // +0x74
    unsigned int m_n;           // +0x80
    int m_84;                   // +0x84
    int _88[10];
    float m_len;                // +0xb0
    s_IKBone *m_bone;           // +0xb4
    s_IKNode *m_parent;         // +0xb8
    s_IKNode **m_child;         // +0xbc
};

struct s_IKSke {
    int m_0;
    s_IKBone *m_4;              // +0x04
};

class c_ISKE {
public:
    s_IKSke *m_0;               // +0x00
    int _04[3];
    c_Vector3 m_10;             // +0x10
};

struct s_IKDesc {
    c_Vector3 m_0;              // +0x00
    float m_c, m_10, m_14;      // +0x0c
    float m_18;                 // +0x18
    c_ISKE *m_1c;               // +0x1c
};

class c_IK {
public:
    int m_0;                    // +0x00
    float m_time;               // +0x04
    c_ISKE *m_iske;             // +0x08
    s_IKSke *m_ske;             // +0x0c
    s_IKNode *m_root;           // +0x10
    int m_nFix;                 // +0x14
    int m_size;                 // +0x18
    c_Vector3 *m_v;             // +0x1c
    int _20[3];
    c_Vector3 m_2c;             // +0x2c
    int _38[3];

    c_IK() { memset(this, 0, sizeof(*this)); }
    c_IK(c_ISKE *s);
    void M_10056fb0(s_IKNode *n);
    void M_100572f0(s_IKNode *n);
    void M_100574f0(s_IKNode *n);
    s_IKNode *M_100575e0(s_IKBone *b, s_IKNode *parent);
    void M_100576a0(s_IKNode *n);
    void M_100578b0(s_IKNode *n);
    void M_10057900(s_IKNode *n);
    void M_10058070(s_IKNode *n);
    void M_10057d50(s_IKBone *b, c_Vector3 *from, c_Vector3 *to); // 0x10057d50
    float M_100581b0(c_Vector3 *v, int a, int b); // 0x100581b0
    void Update(float t); // 0x10058e30
    void Init(c_ISKE *s); // 0x10058fa0
    void FreeRoot();
};

// FUNCTION: LOGS 0x10056fb0
void c_IK::M_10056fb0(s_IKNode *n)
{
    for (unsigned int i = 0; i < n->m_n; i++)
        M_10056fb0(n->m_child[i]);
    if (n)
        HeapFree(g_110cb9f0, 0, n);
}

// FUNCTION: LOGS 0x10057000
void LOG_10057000(c_Vector3 *a, s_Quat *q)
{
    float x = a->x * 0.5f;
    float y = a->y * 0.5f;
    float z = a->z * 0.5f;
    double cz = cos(z);
    double cy = cos(y);
    double cc = cz * cy;
    double sx = sin(x);
    double sz = sin(z);
    double sy = sin(y);
    double ss = sz * sy;
    double cx = cos(x);
    q->x = (float)(sx * cc - cx * ss);
    double sc = sy * cz;
    double cs = sz * cy;
    q->y = (float)(sc * cx + cs * sx);
    q->z = (float)(cs * cx + sc * sx);
    q->w = (float)(cx * cc - ss * sx);
}

// FUNCTION: LOGS 0x100570b0
void LOG_100570b0(s_Quat *q, float *m)
{
    float x2 = q->x + q->x;
    float y2 = q->y + q->y;
    float z2 = q->z + q->z;
    float xx = x2 * q->x;
    float xy = y2 * q->x;
    float xz = z2 * q->x;
    float yy = y2 * q->y;
    float yz = z2 * q->y;
    float zz = z2 * q->z;
    float wx = x2 * q->w;
    float wy = y2 * q->w;
    float wz = z2 * q->w;
    m[0] = 1.0f - (zz + yy);
    m[1] = xy - wz;
    m[2] = xz + wy;
    m[3] = 0.0f;
    m[4] = xy + wz;
    m[5] = 1.0f - (zz + xx);
    m[6] = yz - wx;
    m[7] = 0.0f;
    m[8] = xz - wy;
    m[9] = yz + wx;
    m[10] = 1.0f - (yy + xx);
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
}

// splits a matrix into scale, shear, rotation and position
// STUB: LOGS 0x100571b0 order of the cos/sin temporaries
void LOG_100571b0(float *m, float *shear, float *ry, float *rx,
                  float *sx, float *sy, float *sz,
                  float *px, float *py, float *pz)
{
    if (m[10] == 0.0f) {
        if (m[8] == 0.0f) {
            *shear = 1.5707964f;
            *sz = m[9];
        } else
            LG(0, "decomposition_matrix_szxyt");
    }

    float a = (float)atan2(-m[8], m[10]);
    *ry = a;
    float ca = (float)cos(a);
    float sa = (float)sin(a);
    float t = ca * m[9] / m[10];

    *shear = (float)atan(t);
    float cb = (float)cos(*shear);
    float sb = (float)sin(*shear);

    float c = (float)atan2(-((t * ca * m[5] + m[6]) * cb),
                           -(sa * m[5]));
    *rx = c;
    ca = (float)cos(c);
    float sc = (float)sin(c);

    *sx = -(m[1] / (sc * cb));
    *sy = m[5] / (ca * cb);
    *sz = m[9] / sb;
    *px = m[12];
    *py = m[13];
    *pz = m[14];

    if (*sx < 0.0f && *sy < 0.0f) {
        if (*rx < 0.0f)
            *rx += 3.1415927f;
        else
            *rx -= 3.1415927f;
    }
}

void LOG_1008cfd0(s_Quat *q, float *m); // 0x1008cfd0
void LOG_1008d0f0(s_Quat *q); // 0x1008d0f0
void LOG_1008d150(s_Quat *a, s_Quat *b, s_Quat *r); // 0x1008d150
void LOG_1008d3f0(c_Vector3 *v, s_Quat *q, c_Vector3 *r); // 0x1008d3f0

// STUB: LOGS 0x100572f0 scheduling of the three stores through p
void c_IK::M_100572f0(s_IKNode *n)
{
    s_IKBone *b = n->m_bone;
    s_Quat q;
    unsigned int i, j;
    if (n->m_parent) {
        s_Quat t = n->m_parent->m_bone->m_c;
        t.x = -t.x;
        t.y = -t.y;
        t.z = -t.z;
        LOG_1008d150(&b->m_c, &t, &q);
    } else
        q = b->m_c;
    if (b->m_a == 0)
        n->m_84 = 0;
    else
        n->m_84 = ((b->m_a - 12) / 16 + 1) * 12;
    for (i = 0; i < b->m_8; i++) {
        float *p = (float *)((char *)m_v + n->m_84);
        for (j = 0; j < b->m_8; j++) {
            switch (b->m_4->m_4[j]) {
            case 0:
                p++;
                break;
            case 1:
                p++;
                break;
            case 2:
                p++;
                break;
            case 6: {
                float m[16];
                float x, y, z, sx,
 sy, sz, px, py, pz;
                LOG_1008cfd0(&q, m);
                LOG_100570b0(&q, m);
                LOG_100571b0(m, (float *)&x, (float *)&y, (float *)&z, &sx, &sy, &sz, &px, &py, &pz);
                *p = x; p = p + 1;
                *p = y; p = p + 1;
                *p = z; p = p + 1;
                break;
            }
            }
        }
    }
    for (i = 0; i < n->m_n; i++)
        M_100572f0(n->m_child[i]);
}

static inline float V_Len(float z, float y, float x)
{
    return (float)sqrt(x * x + y * y + z * z);
}

// STUB: LOGS 0x100574f0 eax/edx swapped
void c_IK::M_100574f0(s_IKNode *n)
{
    n->m_pos = n->m_bone->m_7c;
    n->m_pos -= m_ske->m_4->m_7c;
    n->m_pos.x += m_ske->m_4->m_4c.x;
    n->m_pos.y += m_ske->m_4->m_4c.y;
    n->m_pos.z += m_ske->m_4->m_4c.z;
    if (n->m_bone->m_4->m_type == 2) {
        n->m_flags |= 1;
        n->m_74 = 1.0f;
        n->m_78 = 0;
        n->m_7c = 0;
    }
    n->m_len = V_Len(n->m_bone->m_70.z, n->m_bone->m_70.y, n->m_bone->m_70.x);
}

// FUNCTION: LOGS 0x100575e0
s_IKNode *c_IK::M_100575e0(s_IKBone *b, s_IKNode *parent)
{
    unsigned int n = b->m_child ? b->m_child->m_n : 0;
    s_IKNode *k = (s_IKNode *)HeapAlloc(g_110cb9f0, 0, n * sizeof(s_IKNode *) + sizeof(s_IKNode));
    memset(k, 0, sizeof(s_IKNode));
    k->m_n = n;
    if (b->m_8)
        m_nFix++;
    k->m_bone = b;
    b->m_node = k;
    k->m_child = (s_IKNode **)(k + 1);
    k->m_parent = parent;
    for (unsigned int i = 0; i < n; i++)
        k->m_child[i] = M_100575e0(b->m_child->m_bone[i], k);
    M_100574f0(k);
    return k;
}

// STUB: LOGS 0x100576a0 register choice at the start, reload of m_8 before the loop
void c_IK::M_100576a0(s_IKNode *n)
{
    s_IKBone *b = n->m_bone;
    float *p = (float *)((char *)m_v + n->m_84);
    c_Vector3 v = b->m_70;
    s_Quat *q = &b->m_c;
    unsigned int i;
    s_Quat r;

    if (!b->m_88) {
        q->w = 1.0f;
        q->x = 0;
        q->y = 0;
        q->z = 0;
    } else
        *q = b->m_88->m_c;

    if (b->m_8 && p) {
        r.w = 1.0f;
        r.x = 0;
        r.y = 0;
        r.z = 0;

        for (i = 0; i < b->m_8; i++) {
            switch (b->m_4->m_4[i]) {
            case 0:
                v.x += *p++;
                break;
            case 1:
                v.y += *p++;
                break;
            case 2:
                v.z += *p++;
                break;
            case 6: {
                s_Quat t;
                LOG_1008d3f0(&v, q, &b->m_7c);
                LOG_10057000((c_Vector3 *)p, &t);
                LOG_1008d150(&t, q, &r);
                p += 3;
                break;
            }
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

    for (i = 0; i < n->m_n; i++)
        M_100576a0(n->m_child[i]);
}

// FUNCTION: LOGS 0x100578b0
void c_IK::M_100578b0(s_IKNode *n)
{
    n->m_old = n->m_pos;
    for (unsigned int i = 0; i < n->m_n; i++)
        M_100578b0(n->m_child[i]);
}

// FUNCTION: LOGS 0x10057900
void c_IK::M_10057900(s_IKNode *n)
{
    n->m_pos = n->m_bone->m_7c;
    n->m_pos -= m_ske->m_4->m_7c;
    n->m_pos.x += m_ske->m_4->m_4c.x;
    n->m_pos.y += m_ske->m_4->m_4c.y;
    n->m_pos.z += m_ske->m_4->m_4c.z;
    for (unsigned int i = 0; i < n->m_n; i++)
        M_10057900(n->m_child[i]);
}

struct c_cface {
    int _00[9];
    c_Vector3 m_n;              // +0x24
};

int CALC_InterSphereMovCface(c_Vector3 *a, c_Vector3 *b, float r, c_cface *f, float *t, c_Vector3 *v, int *k); // 0x10028d30

struct s_IKHit {
    int m_n;                    // +0x00
    c_cface **m_f;              // +0x04
    c_Vector3 m_dir;            // +0x08
    float m_t;                  // +0x14
    c_Vector3 m_pos;            // +0x18
    c_Vector3 m_normal;         // +0x24
};

// FUNCTION: LOGS 0x100579c0
int LOG_100579c0(c_Vector3 *a, float r, s_IKHit *h)
{
    int hit = 0;
    for (int i = 0; i < h->m_n; i++) {
        float t;
        c_Vector3 v;
        int k;
        if (CALC_InterSphereMovCface(a, &h->m_dir, r, h->m_f[i], &t, &v, &k) && t < h->m_t) {
            h->m_t = t;
            h->m_pos = v;
            h->m_normal = h->m_f[i]->m_n;
            hit = 1;
        }
    }
    return hit;
}

// FUNCTION: LOGS 0x100597c0
void LOG_100597c0(s_IKNode *n, c_Vector3 *v, int what)
{
    switch (what) {
    case 0:
        *(c_Vector3 *)&n->_1c[0] = *v;
        break;
    case 1:
        if (!(n->m_flags & 1))
            n->m_pos = *v;
        break;
    }
}

struct c_LogPtrArray {
    int _00[3];
    unsigned int m_n;           // +0x0c
    void **m_p;                 // +0x10
    void Free();
};

// FUNCTION: LOGS 0x10059810
void c_LogPtrArray::Free()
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

// FUNCTION: LOGS 0x10059170
void IK_UpdateObject(void *p, float t)
{
    if (p)
        ((c_IK *)p)->Update(0.05f);
}

void *LOG_10059050(s_IKDesc *d); // 0x10059050

// FUNCTION: LOGS 0x100590a0
void *IK_InitObject(c_ISKE *s)
{
    s_IKDesc d;
    d.m_1c = s;
    d.m_18 = 10.0f;
    d.m_c = 1.0f;
    d.m_10 = 0;
    d.m_14 = 0;
    d.m_0 = s->m_10;
    return LOG_10059050(&d);
}

inline void c_IK::FreeRoot()
{
    if (m_root) {
        s_IKNode *n = m_root;
        for (unsigned int i = 0; i < n->m_n; i++)
            M_10056fb0(n->m_child[i]);
        if (n)
            HeapFree(g_110cb9f0, 0, n);
    }
    if (m_v) {
        HeapFree(g_110cb9f0, 0, m_v);
        m_v = 0;
    }
}

// FUNCTION: LOGS 0x100590f0
void IK_ReleaseObject(void *p)
{
    c_IK *k = (c_IK *)p;
    if (k) {
        k->FreeRoot();
        delete k;
    }
}

inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 operator*(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

// FUNCTION: LOGS 0x10058070
void c_IK::M_10058070(s_IKNode *n)
{
    c_Vector3 to = n->m_pos - (n->m_pos - n->m_old) * 0.05f;
    switch (n->m_bone->m_4->m_type) {
    case 2:
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 14:
    case 15:
    case 16:
    case 19:
    case 20:
    case 21: {
        c_Vector3 from = n->m_parent->m_pos;
        M_10057d50(n->m_bone, &from, &to);
        break;
    }
    }
    for (unsigned int i = 0; i < n->m_n; i++)
        M_10058070(n->m_child[i]);
}

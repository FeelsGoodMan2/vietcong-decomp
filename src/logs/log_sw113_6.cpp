// logs.dll: renderer helpers (animated object release, rotation about a centre, direction matrix).
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

void SKE_DTH_Release(void *p); // 0x1005bce0

class c_POS {
public:
    void Release(ulong *link); // 0x10008250
};

class c_ske_skelet {
public:
    void Release(); // 0x101068f0
};

struct s_ISKEdyn {
    int _00[3];
    void *m_0c;                 // +0x0c
};

struct s_ISKEentry {
    int _00[3];
    c_POS *m_pos;               // +0x0c
};

struct s_ISKEgroup {
    int _00[2];
    ulong m_n;                  // +0x08
    s_ISKEentry *m_entry;       // +0x0c
};

struct s_ISKEshared {
    int m_00;
    void *m_04;                 // +0x04
    int m_refs;                 // +0x08
};

struct s_ISKEkey {              // 0x14 bytes
    int m_00;
    void *m_04;
    void *m_08;
    int m_0c;
    void *m_10;
};

struct s_ISKEanim {
    ulong m_n;                  // +0x00
    int _04;
    s_ISKEkey *m_key;           // +0x08
    void *m_0c;                 // +0x0c
    int _10;
    int m_refs;                 // +0x14
};

class c_ISKE {
public:
    void ReleaseAttObjs(int a); // 0x1006a6e0
};

class c_LOG_1006aa20 {
public:
    c_ske_skelet *m_skel;       // +0x00
    int _04[2];
    void *m_0c;                 // +0x0c
    int _10[11];
    void *m_3c;                 // +0x3c
    s_ISKEanim *m_anim;         // +0x40
    s_ISKEshared *m_shared;     // +0x44
    int _48[20];
    s_ISKEdyn *m_dyn;           // +0x98
    int _9c;
    void *m_dth;                // +0xa0
    int _a4[82];
    s_ISKEgroup *m_group[10];   // +0x1ec
    void M_1006aa20(); // 0x1006aa20
};

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

static __forceinline void ISKE_FreeKey(s_ISKEkey *key)
{
    FREE(key->m_04)
    FREE(key->m_08)
    FREE(key->m_10)
}

static __forceinline void ISKE_FreeGroup(s_ISKEgroup *g)
{
    for (ulong i = 0; i < g->m_n; i++) {
        if (g->m_entry[i].m_pos) {
            g->m_entry[i].m_pos->Release(0);
            g->m_entry[i].m_pos = 0;
        }
    }
    FREE(g->m_entry)
    if (g)
        HeapFree(g_110cb9f0, 0, g);
}

static __forceinline void ISKE_FreeShared(s_ISKEshared *s)
{
    if (!--s->m_refs) {
        FREE(s->m_04)
        if (s)
            HeapFree(g_110cb9f0, 0, s);
    }
}

static __forceinline void ISKE_FreeAnim(s_ISKEanim *a)
{
    if (!--a->m_refs) {
        for (ulong i = 0; i < a->m_n; i++)
            ISKE_FreeKey(&a->m_key[i]);
        FREE(a->m_0c)
        FREE(a->m_key)
        if (a)
            HeapFree(g_110cb9f0, 0, a);
    }
}

// FUNCTION: LOGS 0x1006aa20
void c_LOG_1006aa20::M_1006aa20()
{
    if (m_dth) {
        SKE_DTH_Release(m_dth);
        m_dth = 0;
    }
    ((c_ISKE *)this)->ReleaseAttObjs(1);
    if (m_dyn) {
        FREE(m_dyn->m_0c)
        FREE(m_dyn)
    }
    for (int k = 0; k < 10; k++) {
        if (m_group[k]) {
            ISKE_FreeGroup(m_group[k]);
            m_group[k] = 0;
        }
    }
    if (m_shared) {
        ISKE_FreeShared(m_shared);
        m_shared = 0;
    }
    if (m_skel) {
        m_skel->Release();
        m_skel = 0;
    }
    FREE(m_3c)
    FREE(m_0c)
    if (m_anim) {
        ISKE_FreeAnim(m_anim);
        m_anim = 0;
    }
    if (this)
        HeapFree(g_110cb9f0, 0, this);
}

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[4][4];
};

class c_LogMat4 : public c_Matrix {
public:
    c_LogMat4() {}
    void Identity(); // 0x1002e4c0
    c_LogMat4 &Mul(float *b); // 0x1004c980
};

void LOG_100dcb50(c_Vector3 *ang, c_Matrix *m); // 0x100dcb50

// out += a * b
static __forceinline void MatMul(c_Matrix &out, const c_Matrix &a, const c_Matrix &b)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            float s = out.m[i][j];
            for (int k = 0; k < 4; k++)
                s += b.m[k][j] * a.m[i][k];
            out.m[i][j] = s;
        }
}

static __forceinline void MatOne(c_Matrix &a)
{
    memset(&a, 0, sizeof(a));
    a.m[0][0] = a.m[1][1] = a.m[2][2] = a.m[3][3] = 1.0f;
}

// rotate m (by ang) about the point center
static __forceinline void MatSetMove(c_LogMat4 &b, float x, float y, float z)
{
    b.Identity();
    b.m[3][0] = x;
    b.m[3][1] = y;
    b.m[3][2] = z;
}

static __forceinline void MatMoveCall(c_LogMat4 &a, c_LogMat4 &b, float x, float y, float z)
{
    b.Identity();
    MatSetMove(b, x, y, z);
    a.Mul(&b.m[0][0]);
}

static __forceinline void MatMoveOne(c_LogMat4 &a, c_LogMat4 &b, float x, float y, float z)
{
    MatOne(b);
    MatSetMove(b, x, y, z);
    a.Mul(&b.m[0][0]);
}

static __forceinline void MatMulTo(c_Matrix &out, const c_Matrix &a, const c_Matrix &b)
{
    memset(&out, 0, sizeof(out));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++) {
                float f = b.m[k][j];
                out.m[i][j] += f * a.m[i][k];
            }
}

// FUNCTION: LOGS 0x100dccb0
c_Matrix *LOG_100dccb0(c_Vector3 *center, c_Vector3 *ang, c_Matrix *m)
{
    c_LogMat4 a, b;
    MatOne(a);
    MatMoveCall(a, b, -center->x, -center->y, -center->z);
    LOG_100dcb50(ang, m);
    MatMulTo(b, a, *m);
    *m = b;
    MatOne(a);
    MatMoveOne(a, b, center->x, center->y, center->z);
    MatMulTo(b, *m, a);
    *m = b;
    return m;
}

// matrix with rows cross(dir, up), dir, up
static __forceinline c_Vector3 CrossV(c_Vector3 a, const c_Vector3 *b)
{
    c_Vector3 r;
    r.x = a.z * b->y - a.y * b->z;
    r.y = a.x * b->z - a.z * b->x;
    r.z = a.y * b->x - a.x * b->y;
    return r;
}

// FUNCTION: LOGS 0x100dcef0
void LOG_100dcef0(c_Vector3 *dir, c_Vector3 *up, c_Matrix *m)
{
    c_Vector3 r = CrossV(*up, dir);
    m->m[0][0] = r.x;
    m->m[0][1] = r.y;
    m->m[0][2] = r.z;
    m->m[0][3] = 0;
    m->m[1][0] = dir->x;
    m->m[1][1] = dir->y;
    m->m[1][2] = dir->z;
    m->m[1][3] = 0;
    m->m[2][0] = up->x;
    m->m[2][1] = up->y;
    m->m[2][2] = up->z;
    m->m[2][3] = 0;
    m->m[3][0] = 0;
    m->m[3][1] = 0;
    m->m[3][2] = 0;
    m->m[3][3] = 1.0f;
}

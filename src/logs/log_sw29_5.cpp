// logs.dll: inverse kinematics object, creation and update (0x10058e30-0x100590a0), and the I3D dll loader.
#include <windows.h>
#include <string.h>

extern HANDLE g_110cb9f0;
extern class c_RenDev * (__cdecl *g_1036f88c)(void);
#define g_1036f88c (*(FARPROC *)&g_1036f88c)
extern FARPROC g_1036f894;

void LG(unsigned long level, char *fmt, ...); // 0x10138220

// FUNCTION: LOGS 0x10056ed0
HMODULE LOG_10056ed0(char *name)
{
    HMODULE h;
    LG(13, "Loading DLL: %s", name);
    h = LoadLibraryA(name);
    if (!h) {
        LG(2, "%s load failed", name);
        return 0;
    }
    LG(13, "%s load ok", name);
    LG(13, "Getting functions addresses");
    g_1036f88c = GetProcAddress(h, "I3D_CreateDriver");
    if (!g_1036f88c) {
        LG(11, "GPA %s failed", "I3D_CreateDriver");
        return 0;
    }
    LG(13, "GPA %s: 0x%08X", "I3D_CreateDriver", g_1036f88c);
    g_1036f894 = GetProcAddress(h, "I3D_DeleteDriver");
    if (!g_1036f894) {
        LG(11, "GPA %s failed", "I3D_DeleteDriver");
        return 0;
    }
    LG(13, "GPA %s: 0x%08X", "I3D_DeleteDriver", g_1036f894);
    LG(13, "Getting addresses OK");
    return h;
}

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    c_Vector3 &operator+=(const c_Vector3 &b) { x += b.x; y += b.y; z += b.z; return *this; }
};

inline c_Vector3 operator*(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

inline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

struct s_IKNode {
    int _00[4];
    c_Vector3 m_pos;            // +0x10
    int _1c[16];
    c_Vector3 m_old;            // +0x5c
    int _68[6];
    unsigned int m_n;           // +0x80
    int _84[14];
    s_IKNode **m_child;         // +0xbc
};

struct s_IKBone;

struct s_IKSke {
    int m_0;
    s_IKBone *m_4;              // +0x04
};

class c_ISKE {
public:
    s_IKSke *m_0;               // +0x00
};

struct s_IKDesc {
    int _00[7];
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
    void M_100572f0(s_IKNode *n); // 0x100572f0
    s_IKNode *M_100575e0(s_IKBone *b, s_IKNode *parent); // 0x100575e0
    void M_100576a0(s_IKNode *n); // 0x100576a0
    void M_100578b0(s_IKNode *n); // 0x100578b0
    void M_10057900(s_IKNode *n); // 0x10057900
    void M_10058070(s_IKNode *n); // 0x10058070
    float M_100581b0(c_Vector3 *v, int a, int b); // 0x100581b0
    void Update(float t);
    void Init(c_ISKE *s);
};

static __forceinline void IK_SaveOld(c_IK *k, s_IKNode *n)
{
    n->m_old = n->m_pos;
    for (unsigned int i = 0; i < n->m_n; i++)
        k->M_100578b0(n->m_child[i]);
}

// FUNCTION: LOGS 0x10058e30
void c_IK::Update(float t)
{
    IK_SaveOld(this, m_root);
    c_Vector3 d = m_2c * t;
    c_Vector3 v = d;
    float k = M_100581b0(&v, 0, 0);
    c_Vector3 e = v - d;
    m_2c += e * t;
    v.x *= k;
    v.y *= k;
    v.z *= k;
    *m_v += v;
    M_100576a0(m_root);
    M_10057900(m_root);
    M_10058070(m_root);
    M_100576a0(m_root);
    m_time += t;
}

// FUNCTION: LOGS 0x10058fa0
void c_IK::Init(c_ISKE *s)
{
    m_ske = s->m_0;
    m_iske = s;
    m_root = M_100575e0(s->m_0->m_4, 0);
    m_size = (m_nFix + 1) * sizeof(c_Vector3);
    m_v = (c_Vector3 *)HeapAlloc(g_110cb9f0, 0, m_size);
    m_v->Set(m_root->m_pos.x, m_root->m_pos.y, m_root->m_pos.z);
    M_10057900(m_root);
    M_10057900(m_root);
    M_100572f0(m_root);
    m_v->z += 0.7272f;
    m_2c.Set(0.0f, -1.5f, 0.0f);
    M_100576a0(m_root);
}

// FUNCTION: LOGS 0x10059050
void *LOG_10059050(s_IKDesc *d)
{
    c_IK *k = new c_IK;
    k->Init(d->m_1c);
    return k;
}

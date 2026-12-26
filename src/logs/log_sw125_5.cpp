// logs.dll: small methods of engine classes.
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;
typedef unsigned short unit;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_LogNodeTrs {
    float x, y, z, rx, ry, rz;
};
class c_LogNode {
public:
    int _00[23];
    s_LogNodeTrs *m_trs;        // +0x5c
    int _60;
    uint m_flags;               // +0x64
    void SetPos(float x, float y, float z); // 0x10012b20
    void SetRot(float x, float y, float z); // 0x10012b50
};

struct c_cface;
class c_PHS_obj;
struct s_PHS_sub {
    int _00[4];
    ulong m_10;                 // +0x10
    int _14[10];
    c_cface *m_3c;              // +0x3c
};
class c_PHS_do {
public:
    int _00[2];
    s_PHS_sub *m_obj;           // +0x08
};
class c_PHS_obj {
public:
    void *m_do;                 // +0x000
    unsigned char m_4;
    bool m_5, m_6;
    int _08[31];
    float m_84;                 // +0x84
    int _88[134];
    c_Vector3 m_2a0;
    float m_2ac, m_2b0, m_2b4;  // +0x2ac
    int _2b8[44];
    ulong m_368;                // +0x368
    int _36c[9];
    float m_390;                // +0x390
    int _394[35];
    c_PHS_do **m_420;           // +0x420
    int AddWheel(c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float d, float e, float, float g, float h, float i, float j, float k, float l,
                 float m, float n, float o, float p, unsigned char q, float r, float s, float t, float u); // 0x100abe20
    bool M_100ac9c0(int i); // 0x100ac9c0
};

class c_PHS_engine {
public:
    int _00[1602];
    int m_1908;                 // +0x1908
    c_PHS_do *M_100c3200(c_PHS_obj *o); // 0x100c3200
    bool M_100c3c30(c_PHS_obj *o); // 0x100c3c30
    bool M_100c3d40(c_PHS_obj *o, bool b); // 0x100c3d40
    bool M_100c3d50(c_PHS_obj *o); // 0x100c3d50
    ulong M_100c3d60(c_PHS_obj *o); // 0x100c3d60
    void M_100c3d70(c_PHS_obj *o, ulong f); // 0x100c3d70
    bool M_100c4780(c_PHS_obj *o); // 0x100c4780
    int M_100cee90(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float i24, float i28, float i2c, float i30, float i34,
                   float i38, float i3c, float i40, float i54, float i58, float i44, float i48, float i4c, unsigned char i50,
                   float x, float y, float i5c, float i60); // 0x100cee90
    void M_100cf370(c_PHS_obj *o, float a, float b, float c); // 0x100cf370
    void M_100cf3a0(c_PHS_obj *o, float t); // 0x100cf3a0
    float M_100cf3c0(c_PHS_obj *o); // 0x100cf3c0
    void M_100d5d00(int b); // 0x100d5d00
    bool M_100d6600(c_PHS_obj *o); // 0x100d6600
    void M_100d6610(c_PHS_obj *o, int b); // 0x100d6610
};

class fs_world {
public:
    void LoadSounds(); // 0x100ad2d0
};
extern fs_world g_10f1f658;

class c_LogUvMesh {
public:
    int _00[7];
    int m_1c, m_20;             // +0x1c
    void M_1004b380(); // 0x1004b380
};

struct s_LogNodeF {
    int _00;
    uint m_n;                   // +0x04
    ulong **m_p;                // +0x08
    void M_100a33a0(); // 0x100a33a0
};

struct s_cnt21c {
    int _00[135];
    int m_21c;                  // +0x21c
    void M_10056d30(); // 0x10056d30
};

struct s_free10 {
    int _00[4];
    void *m_10;                 // +0x10
    void M_10124ba0(); // 0x10124ba0
};

class c_RecvQueue {
public:
    int _00[19];
    int m_4c;                   // +0x4c
    ~c_RecvQueue(); // 0x10126200
    void M_101262e0(); // 0x101262e0
    void Run(); // 0x10126890
};

struct s_KeySize1c {
    int _00[7];
    int m_1c;                   // +0x1c
    int M_100ee5b0(); // 0x100ee5b0
};
struct s_KeySize14 {
    int _00[5];
    int m_14;                   // +0x14
    int M_100ee5d0(); // 0x100ee5d0
};

class c_LogRng;
class c_InvRSA {
public:
    void SignRaw(unsigned char *in, uint len, unsigned char *out); // 0x100efd20
    void Sign(c_LogRng &rng, const unsigned char *in, uint len, unsigned char *out); // 0x100eee20
};
struct s_InvRSABase {
    void M_100eee40(c_LogRng &rng, const unsigned char *in, uint len, unsigned char *out); // 0x100eee40
};

struct s_SecBlock {
    uint m_size;                // +0x00
    unit *m_reg;                // +0x04
    s_SecBlock(uint n) : m_size(n), m_reg(new unit[n]) {}
};
class c_LogInteger {
public:
    s_SecBlock reg;
    c_LogInteger(); // 0x100eb630
    c_LogInteger &AssignCall(const c_LogInteger &o) throw(); // 0x100eebd0
};

struct s_GridLevel;
struct s_LogLinkPool;
struct s_BTree;
extern s_LogLinkPool *g_1018c968;
void *LOG_100019c0(s_BTree *t, void *key, void *arg); // 0x100019c0

struct s_NODm {
    void M_10034d00(void *p); // 0x10034d00
};
struct s_BurnObjRef;
class c_LOG_10016990 {
public:
    void M_10016990(s_BurnObjRef *o); // 0x10016990
};
struct s_NOD {
    int _00;
    void *m_4;                  // +0x04
    int _08[30];
    void *m_80;                 // +0x80
};

struct s_chain {
    s_chain *m_next;            // +0x00
    void *m_v;                  // +0x04
};

// FUNCTION: LOGS 0x10001240
int LOG_10001240(s_GridLevel *t, void *key, void *v)
{
    g_1018c968 = (s_LogLinkPool *)t;
    return (int)LOG_100019c0((s_BTree *)t, key, v);
}

// FUNCTION: LOGS 0x1000e200
void LOG_1000e200(s_NOD *n)
{
    ((s_NODm *)n->m_80)->M_10034d00(n->m_4);
}

// FUNCTION: LOGS 0x1000e220
void LOG_1000e220(s_NOD *n)
{
    ((c_LOG_10016990 *)n->m_80)->M_10016990((s_BurnObjRef *)n);
}

// FUNCTION: LOGS 0x10012b20
void c_LogNode::SetPos(float x, float y, float z)
{
    m_trs->x = x;
    m_trs->y = y;
    m_trs->z = z;
    m_flags |= 4;
}

// FUNCTION: LOGS 0x10012b50
void c_LogNode::SetRot(float x, float y, float z)
{
    m_trs->rx = x;
    m_trs->ry = y;
    m_trs->rz = z;
    m_flags |= 4;
}

// FUNCTION: LOGS 0x100150c0
void *LOG_100150c0(s_chain *p)
{
    while (!p->m_v) {
        p = p->m_next;
        if (!p)
            return 0;
    }
    return p->m_v;
}

// FUNCTION: LOGS 0x1004b380
void c_LogUvMesh::M_1004b380()
{
    m_20 = 0;
    m_1c = 0;
}

// FUNCTION: LOGS 0x10056d30
void s_cnt21c::M_10056d30()
{
    m_21c++;
}

// FUNCTION: LOGS 0x100a33a0
void s_LogNodeF::M_100a33a0()
{
    for (uint i = 0; i < m_n; i++)
        *m_p[i] |= 4;
}

// FUNCTION: LOGS 0x100a40b0
void PHS_ReloadSndTables()
{
    g_10f1f658.LoadSounds();
}

// FUNCTION: LOGS 0x100ac9c0
bool c_PHS_obj::M_100ac9c0(int)
{
    return true;
}

// FUNCTION: LOGS 0x100c3200
c_PHS_do *c_PHS_engine::M_100c3200(c_PHS_obj *o)
{
    if (o->m_420)
        return *o->m_420;
    return 0;
}

// FUNCTION: LOGS 0x100c3c30
bool c_PHS_engine::M_100c3c30(c_PHS_obj *o)
{
    if (o->m_4 == 1 || o->m_420)
        return true;
    return false;
}

// FUNCTION: LOGS 0x100c3d40
bool c_PHS_engine::M_100c3d40(c_PHS_obj *o, bool b)
{
    return o->m_5 = b;
}

// FUNCTION: LOGS 0x100c3d50
bool c_PHS_engine::M_100c3d50(c_PHS_obj *o)
{
    return o->m_5;
}

// FUNCTION: LOGS 0x100c3d60
ulong c_PHS_engine::M_100c3d60(c_PHS_obj *o)
{
    return o->m_368;
}

// FUNCTION: LOGS 0x100c3d70
void c_PHS_engine::M_100c3d70(c_PHS_obj *o, ulong f)
{
    o->m_368 = f;
}

// FUNCTION: LOGS 0x100c4780
bool c_PHS_engine::M_100c4780(c_PHS_obj *o)
{
    if (o->m_84 < 0.0001f)
        return true;
    return false;
}

// FUNCTION: LOGS 0x100cee90
int c_PHS_engine::M_100cee90(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float i24, float i28, float i2c, float i30,
                             float i34, float i38, float i3c, float i40, float i54, float i58, float i44, float i48, float i4c,
                             unsigned char i50, float x, float y, float i5c, float i60)
{
    return o->AddWheel(a, b, c, i24, i28, i2c, i30, i34, i38, i3c, i40, i54, i58, i44, i48, i4c, i50, x, y, i5c, i60);
}

// FUNCTION: LOGS 0x100cf370
void c_PHS_engine::M_100cf370(c_PHS_obj *o, float a, float b, float c)
{
    o->m_2ac = a;
    o->m_2b0 = b;
    o->m_2b4 = c;
}

// FUNCTION: LOGS 0x100cf3a0
void c_PHS_engine::M_100cf3a0(c_PHS_obj *o, float t)
{
    o->m_390 = t;
}

// FUNCTION: LOGS 0x100cf3c0
float c_PHS_engine::M_100cf3c0(c_PHS_obj *o)
{
    return o->m_390;
}

// FUNCTION: LOGS 0x100d5d00
void c_PHS_engine::M_100d5d00(int b)
{
    m_1908 = b;
}

// FUNCTION: LOGS 0x100d6600
bool c_PHS_engine::M_100d6600(c_PHS_obj *o)
{
    return o->m_6;
}

// FUNCTION: LOGS 0x100d6610
void c_PHS_engine::M_100d6610(c_PHS_obj *o, int b)
{
    o->m_6 = b != 0;
}

// FUNCTION: LOGS 0x100d6a00
c_cface *PHS_GetWorldFaces(c_PHS_do *d, ulong *n)
{
    *n = d->m_obj->m_10;
    return d->m_obj->m_3c;
}

// FUNCTION: LOGS 0x10124ba0
void s_free10::M_10124ba0()
{
    operator delete(m_10);
}

// FUNCTION: LOGS 0x101262e0
void c_RecvQueue::M_101262e0()
{
    if (--m_4c == 0)
        delete this;
}

// FUNCTION: LOGS 0x100ee5b0
int s_KeySize1c::M_100ee5b0()
{
    return m_1c - 11;
}

// FUNCTION: LOGS 0x100ee5d0
int s_KeySize14::M_100ee5d0()
{
    return m_14 - 11;
}

// FUNCTION: LOGS 0x100eee20
void c_InvRSA::Sign(c_LogRng &, const unsigned char *in, uint len, unsigned char *out)
{
    SignRaw((unsigned char *)in, len, out);
}

// FUNCTION: LOGS 0x100eee40
void s_InvRSABase::M_100eee40(c_LogRng &, const unsigned char *in, uint len, unsigned char *out)
{
    ((c_InvRSA *)((char *)this - 0x20))->SignRaw((unsigned char *)in, len, out);
}

// FUNCTION: LOGS 0x100eb630
c_LogInteger::c_LogInteger() : reg(0x80)
{
}

// FUNCTION: LOGS 0x100eebd0
c_LogInteger &c_LogInteger::AssignCall(const c_LogInteger &o) throw()
{
    memcpy(reg.m_reg, o.reg.m_reg, 0x80 * sizeof(unit));
    return *this;
}

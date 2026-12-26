// logs.dll: render buffer (faces, special faces, dynamic buffers) of the renderer.
#include <windows.h>
#include <math.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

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
    c_Matrix *m_68;             // +0x68

    void Init(c_POS *parent, int flags); // 0x100e0520
    void Release(unsigned long *link); // 0x10008250
    void GetMatrix(c_Matrix *out); // 0x100087b0

    void SetPos(c_Vector3 &v) { m_move->m_pos = v; m_flags |= 4; }
    void SetRotZ(float z) { m_move->m_rot.z = z; m_flags |= 4; }
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    int _48[4];
    unsigned long m_flags;      // +0x58
};

extern HANDLE g_110cb9f0;

inline void *BES_Alloc(unsigned int size)
{
    return HeapAlloc(g_110cb9f0, 0, size);
}

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct I3D_CameraProp {
    c_Vector3 m_pos;            // +0x00
    int _0c[13];
};

struct s_RenderBuffer_special {
    int _00;
    c_POS *m_pos;               // +0x04
    int _08[2];
    float m_dist;               // +0x10
    int _14;
    char m_18;                  // +0x18
    char m_sort;                // +0x19
    char _1a[2];
    int _1c[2];
};

struct s_RenItem {
    int m_type;                 // +0x00
    int m_4;                    // +0x04
    float m_dist;               // +0x08
    int m_index;                // +0x0c
};

struct s_RenPair { int m_a, m_b; };
struct s_Ren16 { int _00[4]; };

class c_RenBuffer {
public:
    uint m_max;                 // +0x00
    s_RenItem *m_items;         // +0x04
    s_RenItem *m_cur;           // +0x08
    int m_n;                    // +0x0c
    int m_10;                   // +0x10
    int m_14;                   // +0x14
    s_Ren16 *m_18;              // +0x18
    s_Ren16 *m_1c;              // +0x1c
    int m_20;                   // +0x20
    int m_24;                   // +0x24
    int m_28;                   // +0x28
    s_Ren16 *m_2c;              // +0x2c
    s_RenItem **m_30;           // +0x30
    int m_nPair;                // +0x34
    int m_maxPair;              // +0x38
    s_RenPair *m_pair;          // +0x3c
    int m_maxSpecial;           // +0x40
    int m_nSpecial;             // +0x44
    s_RenderBuffer_special *m_special;  // +0x48
    float m_4c;                 // +0x4c
    uint m_50;                  // +0x50
    uint m_54;                  // +0x54
    uint *m_58;                 // +0x58
    s_RenItem ***m_5c;               // +0x5c
    int m_60;                   // +0x60
    uint m_64;                  // +0x64
    s_RenItem *m_68;            // +0x68
    s_RenItem **m_6c;           // +0x6c
    int m_70;                   // +0x70
    uint m_74;                  // +0x74
    s_RenItem *m_78;            // +0x78
    int m_overflow;             // +0x7c

    void Init(uint max, float a, uint b, uint c, int pairs, int specials, int d, int e);
    void Release();
    void AddPair(int a, int b);
    void Clear();
    int Sort(); // 0x100e5270
    void Render(); // 0x100e5480
    void AddSpecial(s_RenderBuffer_special *s); // 0x100e5120
};

class c_RenDev {
public:
#define V8(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7();
    V8(0) V8(1) V8(2)
    virtual void w0(); virtual void w1(); virtual void w2();
    virtual void SetCamera(I3D_CameraProp *p);          // +0x6c
};

extern c_RenDev *g_1036f8a0;
extern I3D_CameraProp g_10ff0a10;
extern int g_10ff0a50;
extern int g_10fa62d4;
extern c_RenBuffer *g_10ff34a0;

void LG(unsigned long lvl, char *fmt, ...); // 0x10138220
void OSI_Set(char *fmt, ...); // 0x100a1c10
void LOG_100e3cb0(I3D_CameraProp *p); // 0x100e3cb0

// FUNCTION: LOGS 0x100e4560
unsigned long DEV_REN_GetAndClear_DEV_REN_sphere_visible_count()
{
    int n = g_10ff0a50;
    g_10ff0a50 = 0;
    return n;
}

// FUNCTION: LOGS 0x100e4750
void REN_SetCamera(I3D_CameraProp *p)
{
    if (!g_10fa62d4) {
        g_10ff0a10 = *p;
        LOG_100e3cb0(p);
    }
    g_1036f8a0->SetCamera(p);
}

// FUNCTION: LOGS 0x100e4790
void c_RenBuffer::Init(uint max, float a, uint b, uint c, int pairs, int specials, int d, int e)
{
    m_max = max;
    m_cur = m_items = (s_RenItem *)BES_Alloc(max * sizeof(s_RenItem));
    m_4c = a;
    m_50 = b;
    m_54 = c;
    m_14 = 256;
    m_1c = m_18 = (s_Ren16 *)BES_Alloc(256 * sizeof(s_Ren16));
    m_24 = 500;
    m_28 = 0;
    m_2c = (s_Ren16 *)BES_Alloc(500 * sizeof(s_Ren16));
    m_30 = (s_RenItem **)BES_Alloc(max * sizeof(void *));
    m_5c = (s_RenItem ***)BES_Alloc(b * sizeof(void *));
    m_58 = (uint *)BES_Alloc(b * sizeof(int));
    for (uint i = 0; i < b; i++) {
        m_5c[i] = (s_RenItem **)BES_Alloc(c * sizeof(void *));
        m_58[i] = 0;
    }
    m_60 = d;
    m_68 = (s_RenItem *)BES_Alloc(d * sizeof(s_Ren16));
    m_6c = (s_RenItem **)BES_Alloc(d * sizeof(void *));
    m_64 = 0;
    m_70 = e;
    m_78 = (s_RenItem *)BES_Alloc(e * sizeof(s_Ren16));
    m_74 = 0;
    m_nPair = 0;
    m_maxPair = pairs;
    m_pair = (s_RenPair *)BES_Alloc(pairs * sizeof(s_RenPair));
    m_nSpecial = 0;
    m_maxSpecial = specials;
    m_special = (s_RenderBuffer_special *)BES_Alloc(specials * sizeof(s_RenderBuffer_special));
}

// FUNCTION: LOGS 0x100e4910
void c_RenBuffer::Release()
{
    BES_FREE(m_special);
    BES_FREE(m_pair);
    BES_FREE(m_items);
    BES_FREE(m_30);
    BES_FREE(m_18);
    BES_FREE(m_2c);
    m_28 = 0;
    for (uint i = 0; i < m_50; i++)
        if (m_5c[i])
            HeapFree(g_110cb9f0, 0, m_5c[i]);
    BES_FREE(m_5c);
    BES_FREE(m_58);
    BES_FREE(m_6c);
    BES_FREE(m_68);
    BES_FREE(m_78);
    c_RenBuffer *t = this;
    if (t)
        HeapFree(g_110cb9f0, 0, t);
}

// FUNCTION: LOGS 0x100e4a40
void c_RenBuffer::AddPair(int a, int b)
{
    if (m_nPair == m_maxPair) {
        LG(1, "c_RenderBuffer::AddIske() : out of limits");
        return;
    }
    m_pair[m_nPair].m_a = a;
    m_pair[m_nPair].m_b = b;
    m_nPair++;
}

inline c_Vector3 MatPos(c_Matrix *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float k = 1.0f / m->m[15];
    v.x = m->m[12] * k;
    v.y = m->m[13] * k;
    v.z = m->m[14] * k;
    return v;
}

inline c_Vector3 PosWorld(c_POS *p)
{
    c_Matrix m;
    p->GetMatrix(&m);
    return MatPos(&p->m_mat);
}

inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

// FUNCTION: LOGS 0x100e5120
void c_RenBuffer::AddSpecial(s_RenderBuffer_special *s)
{
    if (m_nSpecial == m_maxSpecial)
        return;
    m_cur->m_type = 0;
    if (s->m_sort) {
        if (s->m_pos)
            m_cur->m_dist = V_Dist(PosWorld(s->m_pos), g_10ff0a10.m_pos);
        else
            m_cur->m_dist = s->m_dist;
    } else {
        m_cur->m_dist = 0;
    }
    m_cur->m_4 = 0;
    m_cur->m_index = m_nSpecial;
    m_cur++;
    m_n++;
    m_special[m_nSpecial] = *s;
    m_nSpecial++;
}

// FUNCTION: LOGS 0x100e5250
void COM_REN_AddSpecial(s_RenderBuffer_special *s)
{
    g_10ff34a0->AddSpecial(s);
}

// FUNCTION: LOGS 0x100e5270
int c_RenBuffer::Sort()
{
    s_RenItem **out = m_30;
    m_overflow = 0;
    m_10 = 0;
    for (s_RenItem *p = m_items; p != m_cur; p++) {
        if (p->m_dist == 0) {
            *out++ = p;
            m_10++;
        } else {
            uint b = (uint)(p->m_dist / m_4c);
            if (b >= m_50)
                b = m_50 - 1;
            if (m_58[b] < m_54) {
                m_5c[b][m_58[b]] = p;
                m_58[b]++;
            } else {
                m_overflow++;
                OSI_Set("render buf overflow");
            }
        }
    }
    uint i;
    for (i = 0; i < m_64; i++)
        m_6c[i] = &m_68[i];
    for (i = 0; i < m_64; i++) {
        for (uint j = 0; j < m_64 - 1; j++) {
            if (m_6c[j]->m_dist < m_6c[j + 1]->m_dist) {
                s_RenItem *t = m_6c[j];
                m_6c[j] = m_6c[j + 1];
                m_6c[j + 1] = t;
            }
        }
    }
    for (i = 0; i < m_64; i++)
        *out++ = m_6c[i];
    for (i = 0; i < m_74; i++)
        *out++ = &m_78[i];
    for (int b = m_50 - 1; b >= 0; b--) {
        uint n = m_58[b];
        if (n > 1) {
            for (i = 0; i < n; i++) {
                for (uint j = 0; j < n - 1; j++) {
                    if (m_5c[b][j]->m_dist < m_5c[b][j + 1]->m_dist) {
                        s_RenItem *t = m_5c[b][j];
                        m_5c[b][j] = m_5c[b][j + 1];
                        m_5c[b][j + 1] = t;
                    }
                }
            }
        }
        for (i = 0; i < n; i++)
            *out++ = m_5c[b][i];
        m_58[b] = 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x100e61d0
void BES_REN_Render()
{
    if (g_10ff34a0->Sort())
        g_10ff34a0->Render();
}

class c_REN_lights {
public:
    int _00[254];
    void Update(int a); // 0x100e9650
};

extern class c_LIG g_10fa6300;
#define g_10fa6300 (*(c_REN_lights *)&g_10fa6300)

inline void c_RenBuffer::Clear()
{
    m_cur = m_items;
    m_n = 0;
    m_1c = m_18;
    m_20 = 0;
    m_28 = 0;
    m_nPair = 0;
    m_nSpecial = 0;
    m_64 = 0;
    m_74 = 0;
}

// FUNCTION: LOGS 0x100e6190
void BES_REN_Clear()
{
    g_10ff34a0->Clear();
    g_10fa6300.Update(0);
}

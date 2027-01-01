// logs.dll: SKE_* skeleton bones, skeletons and pose blending (0x10105650-0x10106bc0).
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    inline void operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
    }
};

class c_Matrix {
public:
    float m[4][4];
    inline void Identity()
    {
        memset(this, 0, sizeof(*this));
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
    }
};

extern HANDLE g_110cb9f0;
extern int g_10ff7a44;          // skeletons

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void *BF_FileOpen(char *name, ulong mode, int f); // 0x1001a120
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
void BF_FileClose(void *f); // 0x1001a2c0
void LOG_1008cea0(float *a, float *b, float t, float *out); // 0x1008cea0

#define SKE_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

// collision mesh of a bone
struct s_ske_coll {
    ulong m_b0 : 1;             // +0x00
    ulong m_del : 1;
    ulong m_b2 : 14;
    ulong m_idx : 16;
    unsigned short *m_4;        // +0x04
    unsigned short *m_8;        // +0x08
    c_Vector3 *m_c;             // +0x0c
    ulong *m_10;                // +0x10
    c_Vector3 *m_14;            // +0x14
    char *m_mem;                // +0x18
    int m_1c;                   // +0x1c
    int _20[5];
    int m_34;                   // +0x34

    void Alloc(int n); // 0x10106780


    inline void Clear()
    {
        SKE_FREE(m_mem);
        m_c = 0;
        m_14 = 0;
        m_8 = 0;
        m_4 = 0;
        m_1c = 0;
        m_10 = 0;
        m_34 = 0;
    }
};

// bone data shared by the copies of a skeleton
class c_ske_bdata {
public:
    ulong m_refs;               // +0x00
    unsigned char *m_types;     // +0x04
    char *m_name;               // +0x08
    ulong m_idx;                // +0x0c
    ulong m_n;                  // +0x10
    s_ske_coll *m_coll;         // +0x14
    c_Matrix m_mat;             // +0x18

    c_ske_bdata(); // 0x101067e0
    void Release(); // 0x10106820
    inline void FreeIn()
    {
        SKE_FREE(m_types);
        SKE_FREE(m_name);
        if (m_coll) {
            for (ulong i = 0; i < m_n; i++)
                m_coll[i].Clear();
            SKE_FREE(m_coll);
        }
        if (this)
            ::operator delete(this);
    }
};

struct s_ske_children {
    ulong m_n;                  // +0x00
    class c_ske_bone *m_b[1];   // +0x04
};

class c_ske_bone {
public:
    ulong m_flags;              // +0x00
    c_ske_bdata *m_data;        // +0x04
    unsigned char m_nChan;      // +0x08
    unsigned short m_ofs;       // +0x0a
    int _0c[4];
    c_Matrix m_mat;             // +0x1c
    c_Vector3 *m_5c;            // +0x5c
    float m_60, m_64, m_68, m_6c; // +0x60
    c_Vector3 m_pos;            // +0x70
    c_Vector3 m_end;            // +0x7c
    c_ske_bone *m_parent;       // +0x88
    s_ske_children *m_child;    // +0x8c
    int _90[5];
    class c_ske_skelet *m_ske;  // +0xa4

    c_ske_bone();
    ~c_ske_bone()
    {
        if (m_child) {
            for (ulong i = 0; i < m_child->m_n; i++) {
                if (m_child->m_b[i]) {
                    delete m_child->m_b[i];
                    m_child->m_b[i] = 0;
                }
            }
            if (m_child)
                HeapFree(g_110cb9f0, 0, m_child);
        }
        m_data->Release();
    }
    inline void ClearColl()
    {
        for (ulong i = 0; i < m_data->m_n; i++)
            m_data->m_coll[i].Clear();
        m_data->m_n = 0;
        SKE_FREE(m_data->m_coll);
    }
    void SetIK(float a, float b, float c, float d); // 0x10105940
    void GetSphereMat(c_Matrix *out); // 0x10105970
    void RemoveColl(ulong n); // 0x101059a0
    void AddChild(c_ske_bone *b); // 0x10105b50
    void SetPos(c_Vector3 *p); // 0x10105bf0
    void SetName(char *s); // 0x10105c10
    void SetChannels(unsigned short ofs, unsigned char n, unsigned char *types); // 0x10105c90
    void SetCollCount(ulong n); // 0x10105d00
};

struct s_ske_ik {
    int m_a, m_b, m_c, m_d, m_e, m_f;
};

struct s_ske_iks {
    ulong m_n;                  // +0x00
    s_ske_ik m_ik[1];           // +0x04
};

class c_ske_skelet {
public:
    int m_0;                    // +0x00
    c_ske_bone *m_root;         // +0x04
    ulong m_n;                  // +0x08
    void *m_c;                  // +0x0c
    ulong m_size;               // +0x10
    float m_14;                 // +0x14
    ulong m_nBones;             // +0x18
    c_ske_bone **m_bones;       // +0x1c
    s_ske_iks *m_iks;           // +0x20

    c_ske_skelet(); // 0x10106b90
    ~c_ske_skelet(); // 0x10106a20
    void Release(); // 0x101068f0
    void AllocPose(); // 0x10106910
    ulong AllocIK(ulong n); // 0x10106950
    void SetIK(int i, int a, int b, int c, int d, int e, int f); // 0x101069d0
    void ScaleBone(c_ske_bone *b, float s); // 0x10105e10
};

struct s_ske_adata {
    ulong m_refs;               // +0x00
    ulong m_stride;             // +0x04
    float m_fps;                // +0x08
    ulong m_nFrames;            // +0x0c
    ulong m_nChan;              // +0x10
    ulong m_nBones;             // +0x14
    unsigned char *m_types;     // +0x18
    unsigned char *m_bones;     // +0x1c
    unsigned char *m_data;      // +0x20
};

class c_ske_stream {
public:
    s_ske_adata *m_a;           // +0x00
    int m_4;                    // +0x04

    int GetRootPos(ulong frame, c_Vector3 *out); // 0x10107860
    int LoadEx(char *name, void *f); // 0x101078d0
    void Load(char *name); // 0x10107ae0
};

class c_ske_play {
public:
    c_ske_stream *m_s;          // +0x00
    float m_time;               // +0x04

    void Pose(float *out, c_ske_skelet *sk); // 0x10105650
    void Blend(float *out, float k, c_ske_skelet *sk); // 0x101057b0
};

// STUB: LOGS 0x10105650 logic complete; original folds the unsigned conversion into fisub dword
void c_ske_play::Pose(float *out, c_ske_skelet *sk)
{
    s_ske_adata *a = m_s->m_a;
    ulong n = a->m_nFrames;
    unsigned char *bones = a->m_bones;
    if (!bones)
        return;
    float t = a->m_fps * m_time;
    ulong f = t;
    float fr = (float)((double)t - (double)f);
    float inv = 1.0f - fr;
    while (f >= n)
        f -= n;
    ulong f2 = f + 1;
    while (f2 >= n)
        f2 -= n;
    float *p0 = (float *)(a->m_data + a->m_stride * f);
    float *p1 = (float *)(a->m_data + a->m_stride * f2);
    unsigned char *types = a->m_types;
    ulong k = 0;
    for (ulong i = 0; i < a->m_nBones; i++) {
        float *d = (float *)((char *)out + sk->m_bones[bones[i]]->m_ofs);
        for (ulong j = 0; j < sk->m_bones[bones[i]]->m_nChan; j++) {
            switch (types[k]) {
            case 0:
            case 1:
            case 2:
                *d++ = *p1++ * fr + *p0++ * inv;
                break;
            case 6:
                LOG_1008cea0(p0, p1, fr, d);
                p0 += 4;
                p1 += 4;
                d += 4;
                break;
            }
            k++;
        }
    }
}

// STUB: LOGS 0x101057b0 logic complete; original folds the unsigned conversion into fisub dword
void c_ske_play::Blend(float *out, float w, c_ske_skelet *sk)
{
    s_ske_adata *a = m_s->m_a;
    unsigned char *bones = a->m_bones;
    ulong n = a->m_nFrames;
    if (!bones)
        return;

    float t = a->m_fps * m_time;
    ulong f = t;
    float fr = t - (float)f;
    float inv = 1.0f - fr;
    while (f >= n)
        f -= n;
    ulong f2 = f + 1;
    while (f2 >= n)
        f2 -= n;

    unsigned char *types = a->m_types;
    float winv = 1.0f - w;
    float *p0 = (float *)(a->m_data + a->m_stride * f);
    float *p1 = (float *)(a->m_data + a->m_stride * f2);
    ulong k = 0;
    for (ulong i = 0; i < a->m_nBones; i++) {
        float *d = (float *)((unsigned char *)out + sk->m_bones[bones[i]]->m_ofs);
        for (ulong j = 0; j < sk->m_bones[bones[i]]->m_nChan; j++) {
            float q[4];
            switch (types[k]) {
            case 0:
            case 1:
            case 2:
                *d = (*p1++ * fr + *p0++ * inv) * w + *d * winv;
                d++;
                break;
            case 6:
                LOG_1008cea0(p0, p1, fr, q);
                LOG_1008cea0(d, q, w, d);
                p0 += 4;
                p1 += 4;
                d += 4;
                break;
            }
            k++;
        }
    }
}

// FUNCTION: LOGS 0x10105940
void c_ske_bone::SetIK(float a, float b, float c, float d)
{
    m_flags |= 1;
    m_6c = a;
    m_60 = b;
    m_64 = c;
    m_68 = d;
}

// FUNCTION: LOGS 0x10105970
void c_ske_bone::GetSphereMat(c_Matrix *out)
{
    *out = m_parent ? m_parent->m_mat : m_mat;
}

// FUNCTION: LOGS 0x101059a0
void c_ske_bone::RemoveColl(ulong n)
{
    s_ske_coll *a;
    if (n) {
        if (n == m_data->m_n)
            ClearColl();
        else {
            ulong cnt = m_data->m_n - n;
            a = (s_ske_coll *)HeapAlloc(g_110cb9f0, 0, cnt * sizeof(s_ske_coll));
            s_ske_coll *p = a;
            for (ulong i = 0; i < m_data->m_n; i++) {
                if ((&m_data->m_coll[i])->m_del)
                    (&m_data->m_coll[i])->Clear();
                else {
                    *p = *(&m_data->m_coll[i]);
                    p->m_idx = i;
                    p++;
                }
            }
            m_data->m_n = cnt;
            SKE_FREE(m_data->m_coll);
            m_data->m_coll = a;
        }
    }
}

// FUNCTION: LOGS 0x10105b50
void c_ske_bone::AddChild(c_ske_bone *b)
{
    ulong n;
    s_ske_children *c;
    if (m_child) {
        n = m_child->m_n;
        c = (s_ske_children *)HeapAlloc(g_110cb9f0, 0, n * 4 + 8);
        memcpy(c->m_b, m_child->m_b, n * 4);
        if (m_child)
            HeapFree(g_110cb9f0, 0, m_child);
    } else {
        c = (s_ske_children *)HeapAlloc(g_110cb9f0, 0, 8);
        n = 0;
    }
    m_child = c;
    c->m_n = n + 1;
    m_child->m_b[n] = b;
    b->m_parent = this;
    b->m_5c = &m_end;
}

// FUNCTION: LOGS 0x10105bf0
void c_ske_bone::SetPos(c_Vector3 *p)
{
    m_pos = *p;
}

// FUNCTION: LOGS 0x10105c10
void c_ske_bone::SetName(char *s)
{
    SKE_FREE(m_data->m_name);
    if (s) {
        m_data->m_name = (char *)HeapAlloc(g_110cb9f0, 0, strlen(s) + 1);
        strcpy(m_data->m_name, s);
    }
}

// FUNCTION: LOGS 0x10105c90
void c_ske_bone::SetChannels(unsigned short ofs, unsigned char n, unsigned char *types)
{
    m_ofs = ofs;
    m_nChan = n;
    if (n)
        m_data->m_types = (unsigned char *)HeapAlloc(g_110cb9f0, 0, n);
    else
        m_data->m_types = 0;
    unsigned short c = n;
    for (unsigned short i = 0; i != c; i++)
        m_data->m_types[i] = types[i];
}

// FUNCTION: LOGS 0x10105d00
void c_ske_bone::SetCollCount(ulong n)
{
    if (m_data->m_coll)
        ClearColl();
    if (n) {
        m_data->m_n = n;
        m_data->m_coll = (s_ske_coll *)HeapAlloc(g_110cb9f0, 0, n * sizeof(s_ske_coll));
        memset(m_data->m_coll, 0, n * sizeof(s_ske_coll));
    }
}

// FUNCTION: LOGS 0x10105df0
c_ske_bone::c_ske_bone()
{
    memset(this, 0, sizeof(*this));
    m_5c = &m_pos;
}

// FUNCTION: LOGS 0x10105e10
void c_ske_skelet::ScaleBone(c_ske_bone *b, float s)
{
    b->m_end *= s;
    b->m_pos *= s;
    if (b->m_child)
        for (ulong i = 0; i < b->m_child->m_n; i++)
            ScaleBone(b->m_child->m_b[i], s);
}

// FUNCTION: LOGS 0x10106780
void s_ske_coll::Alloc(int n)
{
    int s4 = n * sizeof(unsigned short);
    int s8 = n * sizeof(unsigned short);
    int s10 = n * sizeof(ulong);
    int s14 = n * sizeof(c_Vector3);
    int sc = n * sizeof(c_Vector3);
    m_mem = (char *)HeapAlloc(g_110cb9f0, 0, sc + s14 + s10 + s8 + s4);
    char *p = m_mem;
    m_4 = (unsigned short *)p;
    p += s4;
    m_8 = (unsigned short *)p;
    p += s8;
    m_10 = (ulong *)p;
    p += s10;
    m_14 = (c_Vector3 *)p;
    p += s14;
    m_c = (c_Vector3 *)p;
}

// FUNCTION: LOGS 0x101067e0
c_ske_bdata::c_ske_bdata()
{
    m_types = 0;
    m_name = 0;
    m_coll = 0;
    m_idx = 0;
    m_n = 0;
    m_refs = 1;
    m_mat.Identity();
}

// FUNCTION: LOGS 0x10106820
void c_ske_bdata::Release()
{
    if (--m_refs == 0)
        FreeIn();
}

// FUNCTION: LOGS 0x101068f0
void c_ske_skelet::Release()
{
    delete this;
}

// FUNCTION: LOGS 0x10106910
void c_ske_skelet::AllocPose()
{
    m_n = (m_n - 3) / 3;
    m_size = m_n * 16 + 12;
    m_c = HeapAlloc(g_110cb9f0, 0, m_size);
}

// FUNCTION: LOGS 0x10106950
ulong c_ske_skelet::AllocIK(ulong n)
{
    SKE_FREE(m_iks);
    if (!n) {
        m_iks = 0;
        return 0;
    }
    ulong size = n * sizeof(s_ske_ik) + 4;
    m_iks = (s_ske_iks *)HeapAlloc(g_110cb9f0, 0, size);
    memset(m_iks, 0, size);
    m_iks->m_n = n;
    return size;
}

// FUNCTION: LOGS 0x101069d0
void c_ske_skelet::SetIK(int i, int a, int b, int c, int d, int e, int f)
{
    int *p = (int *)&m_iks->m_ik[i];
    *p++ = a;
    *p++ = b;
    *p++ = c;
    *p++ = d;
    *p++ = e;
    *p = f;
}

// STUB: LOGS 0x10106a20 one byte: index/base order of the child slot store
c_ske_skelet::~c_ske_skelet()
{
    SKE_FREE(m_iks);
    SKE_FREE(m_c);
    SKE_FREE(m_bones);
    m_bones = 0;
    if (m_root) {
        delete m_root;
        m_root = 0;
    }
    g_10ff7a44--;
}

// FUNCTION: LOGS 0x10106b90
c_ske_skelet::c_ske_skelet()
{
    m_iks = 0;
    m_bones = 0;
    m_nBones = 0;
    m_0 = 0;
    m_c = 0;
    m_size = 0;
    m_n = 0;
    m_root = 0;
    m_14 = 1.0f;
    g_10ff7a44++;
}

struct s_ske_quat {
    float x, y, z, w;
};

class c_ske_quats {
public:
    int m_0;                    // +0x00
    ulong m_n;                  // +0x04
    ulong m_8;                  // +0x08
    ulong m_nFrames;            // +0x0c
    ulong *m_ids;               // +0x10
    s_ske_quat *m_q;            // +0x14
    c_Vector3 *m_pos;           // +0x18
    float m_fps;                // +0x1c

    inline c_ske_quats()
    {
        memset(this, 0, sizeof(*this));
    }
};

// FUNCTION: LOGS 0x10106bc0
c_ske_quats *LOG_10106bc0(char *name)
{
    void *f = BF_FileOpen(name, 0x80000000, 0);
    if (!f)
        return 0;
    ulong v;
    BF_FileRead(f, &v, 4);
    if (v != 0x44545353) {
        BF_FileClose(f);
        return 0;
    }
    BF_FileRead(f, &v, 4);
    if (v != 1) {
        BF_FileClose(f);
        return 0;
    }
    c_ske_quats *s = new c_ske_quats;
    BF_FileRead(f, &s->m_n, 4);
    BF_FileRead(f, &s->m_8, 4);
    BF_FileRead(f, &s->m_nFrames, 4);
    BF_FileRead(f, &s->m_fps, 4);
    ulong n = s->m_n;
    ulong n8 = s->m_8;
    s->m_ids = (ulong *)HeapAlloc(g_110cb9f0, 0, n * 4);
    s->m_q = (s_ske_quat *)HeapAlloc(g_110cb9f0, 0, s->m_nFrames * n * sizeof(s_ske_quat));
    if (n8 / 3 - n)
        s->m_pos = (c_Vector3 *)HeapAlloc(g_110cb9f0, 0, s->m_nFrames * sizeof(c_Vector3));
    BF_FileRead(f, s->m_ids, s->m_n * 4);
    s_ske_quat *q = s->m_q;
    for (ulong i = 0; i < s->m_nFrames; i++) {
        if (s->m_pos)
            BF_FileRead(f, &s->m_pos[i], sizeof(c_Vector3));
        for (ulong j = 0; j < s->m_n; j++) {
            BF_FileRead(f, q, sizeof(s_ske_quat));
            q++;
        }
    }
    BF_FileClose(f);
    s->m_fps = 25.0f;
    return s;
}

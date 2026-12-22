// logs.dll: SKE_* streams, skeleton copies, EQP_* equipment (0x10107860-0x101085e0).
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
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
    ulong m_flags;              // +0x00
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

    inline c_ske_bone()
    {
        memset(this, 0, sizeof(*this));
        m_5c = &m_pos;
    }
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

    inline c_ske_skelet()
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
    inline ulong AllocIKIn(ulong n)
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
    inline void CopyIK(s_ske_iks *k)
    {
        if (!k) {
            m_iks = 0;
            return;
        }
        ulong size = AllocIKIn(k->m_n);
        if (size)
            memcpy(m_iks, k, size);
    }
    inline void AllocPoseIn(ulong n)
    {
        m_n = (n - 3) / 3;
        m_size = m_n * 16 + 12;
        m_c = HeapAlloc(g_110cb9f0, 0, m_size);
    }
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

    inline c_ske_stream()
    {
        m_a = 0;
        m_4 = 0;
    }
    int GetRootPos(ulong frame, c_Vector3 *out); // 0x10107860
    int LoadEx(char *name, void *f); // 0x101078d0
    void Load(char *name); // 0x10107ae0
};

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

    inline ~c_ske_quats()
    {
        SKE_FREE(m_ids);
        SKE_FREE(m_q);
        SKE_FREE(m_pos);
    }
    inline int Find(ulong id)
    {
        ulong *p = m_ids;
        for (ulong i = 0; i < m_n; i++) {
            if (*p == id)
                return i;
            p++;
        }
        return -1;
    }
    int Get(float t, ulong id, s_ske_quat *out); // 0x101084d0
};

struct s_EQP {
    int m_refs;                 // +0x00
    int m_4;                    // +0x04
    c_Matrix *m_mat;            // +0x08
    ulong *m_bone;              // +0x0c
    ulong *m_10;                // +0x10
};

extern c_ske_quats *g_10ff7a28[5];

void LOG_1008d2a0(float *euler, float *quat); // 0x1008d2a0
void LOG_1008e730(c_Matrix *a, c_Matrix *b, c_Matrix *out); // 0x1008e730
void LOG_1008ec80(c_Vector3 *v, c_Vector3 *out, c_Matrix *m); // 0x1008ec80

static inline void *EQP_Alloc(ulong n)
{
    return HeapAlloc(g_110cb9f0, 0, n);
}

// FUNCTION: LOGS 0x10107860
int c_ske_stream::GetRootPos(ulong frame, c_Vector3 *out)
{
    if (frame >= m_a->m_nFrames)
        return 0;
    c_Vector3 v = *(c_Vector3 *)(m_a->m_data + m_a->m_stride * frame);
    out->x = v.x * 0.009666570462286472f;
    out->y = v.z * -0.009666570462286472f;
    out->z = v.y * 0.009666570462286472f;
    return 1;
}

// FUNCTION: LOGS 0x101078d0
int c_ske_stream::LoadEx(char *name, void *f)
{
    ulong ver;
    BF_FileRead(f, &ver, 4);
    if (ver > 1) {
        LG(1, "Bad file version (Ex): %s", name);
        return 0;
    }
    ulong nFrames, nChan;
    float dt;
    BF_FileRead(f, &nFrames, 4);
    BF_FileRead(f, &nChan, 4);
    BF_FileRead(f, &dt, 4);
    ulong n = (nChan - 3) / 3;
    ulong size = nChan * nFrames * 4;
    float *buf = (float *)HeapAlloc(g_110cb9f0, 0, size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    ulong nTypes = n + 3;
    m_a = (s_ske_adata *)EQP_Alloc((n * 16 + 12) * nFrames + nTypes + n + sizeof(s_ske_adata));
    m_a->m_fps = 1.0f / dt;
    m_a->m_nFrames = nFrames;
    m_a->m_stride = (nTypes + n * 3) * 4;
    m_a->m_nChan = nTypes;
    m_a->m_refs = 1;
    m_a->m_types = (unsigned char *)(m_a + 1);
    m_a->m_bones = m_a->m_types + nTypes;
    m_a->m_data = m_a->m_bones + n;
    ulong i;
    for (i = 0; i < n; i++)
        m_a->m_bones[i] = (unsigned char)i;
    m_a->m_types[0] = 0;
    m_a->m_types[1] = 1;
    m_a->m_types[2] = 2;
    for (i = 3; i < nTypes; i++)
        m_a->m_types[i] = 6;
    float *d = (float *)m_a->m_data;
    float *s = buf;
    m_a->m_nBones = n;
    for (ulong k = 0; k < nFrames; k++) {
        *(c_Vector3 *)d = *(c_Vector3 *)s;
        d += 3;
        s += 3;
        for (ulong j = 3; j < nChan; j += 3) {
            LOG_1008d2a0(s, d);
            d += 4;
            s += 3;
        }
    }
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    m_4++;
    return 1;
}

// FUNCTION: LOGS 0x10107e90
c_ske_stream *SKE_LoadAnimData(char *name)
{
    c_ske_stream *s = new c_ske_stream;
    s->Load(name);
    return s;
}

static inline c_ske_bone *SKE_FindIn(c_ske_bdata *d, c_ske_bone *b);

// FUNCTION: LOGS 0x10107ec0
c_ske_bone *LOG_10107ec0(c_ske_bdata *d, c_ske_bone *b)
{
    if (d == b->m_data)
        return b;
    s_ske_children *c = b->m_child;
    if (c) {
        for (ulong i = 0; i < c->m_n; i++) {
            c_ske_bone *r = LOG_10107ec0(d, c->m_b[i]);
            if (r)
                return r;
        }
    }
    return 0;
}

static inline c_ske_bone *SKE_FindIn(c_ske_bdata *d, c_ske_bone *b)
{
    if (d == b->m_data)
        return b;
    s_ske_children *c = b->m_child;
    if (c) {
        for (ulong i = 0; i < c->m_n; i++) {
            c_ske_bone *r = LOG_10107ec0(d, c->m_b[i]);
            if (r)
                return r;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10107f10
c_ske_bone *LOG_10107f10(c_ske_bone *b, c_ske_skelet *s)
{
    return SKE_FindIn(b->m_data, s->m_root);
}

// FUNCTION: LOGS 0x10107f60
c_ske_bone *LOG_10107f60(c_ske_skelet *s, c_ske_bone *parent, c_ske_bone *src)
{
    c_ske_bone *b = new c_ske_bone;
    *b = *src;
    b->m_data->m_refs++;
    b->m_child = 0;
    b->m_parent = parent;
    s_ske_children *c = src->m_child;
    s->m_bones[b->m_data->m_idx] = b;
    b->m_ske = s;
    if (c)
        for (ulong i = 0; i < c->m_n; i++)
            b->AddChild(LOG_10107f60(s, b, c->m_b[i]));
    s->m_bones[b->m_data->m_idx] = b;
    return b;
}

// FUNCTION: LOGS 0x10108020
c_ske_skelet *SKE_DuplicateSkeleton(c_ske_skelet *src)
{
    c_ske_skelet *s = new c_ske_skelet;
    *s = *src;
    s->m_iks = 0;
    if (src->m_bones) {
        s->m_bones = (c_ske_bone **)HeapAlloc(g_110cb9f0, 0, src->m_nBones * 4);
        memset(s->m_bones, 0, src->m_nBones * 4);
    }
    s->m_root = 0;
    s->m_root = LOG_10107f60(s, 0, src->m_root);
    s->CopyIK(src->m_iks);
    s->AllocPoseIn(s->m_n * 3 + 3);
    return s;
}

// FUNCTION: LOGS 0x10108180
void SKE_CBONE_FillSphereMatrix(c_ske_bone *b, c_Matrix *out)
{
    *out = b->m_parent ? b->m_parent->m_mat : b->m_mat;
}

// FUNCTION: LOGS 0x101081b0
void SKE_Init()
{
    memset(g_10ff7a28, 0, sizeof(g_10ff7a28));
}

// FUNCTION: LOGS 0x101081d0
void SKE_Release()
{
    for (unsigned int i = 0; i < 5; i++) {
        if (g_10ff7a28[i]) {
            delete g_10ff7a28[i];
            g_10ff7a28[i] = 0;
        }
    }
}

// FUNCTION: LOGS 0x10108250
int SKE_GetBoneEndLoc(c_ske_skelet *s, ulong i, c_Vector3 *out)
{
    c_ske_bone *b = s->m_bones[i];
    if (!b) {
        memset(out, 0, sizeof(*out));
        return 0;
    }
    if (i >= s->m_nBones)
        return 0;
    if (b->m_parent)
        LOG_1008ec80(&b->m_pos, out, &b->m_parent->m_mat);
    else
        LOG_1008ec80(&b->m_pos, out, &b->m_mat);
    return 1;
}

// FUNCTION: LOGS 0x101082c0
void EQP_Release(void *p)
{
    s_EQP *e = (s_EQP *)p;
    if (--e->m_refs == 0)
        if (e)
            HeapFree(g_110cb9f0, 0, e);
}

// FUNCTION: LOGS 0x101082e0
void *EQP_LoadFile(char *name)
{
    void *f = BF_FileOpen(name, 0x80000000, 0);
    if (f) {
        ulong v;
        BF_FileRead(f, &v, 4);
        if (v == 0x53505145) {
            ulong ver;
            BF_FileRead(f, &ver, 4);
            if (ver == 1) {
                ulong n = 0;
                BF_FileRead(f, &n, 4);
                if (n && n <= 10) {
                    s_EQP *e = (s_EQP *)EQP_Alloc(n * 72 + sizeof(s_EQP));
                    memset(e, 0, sizeof(s_EQP));
                    e->m_bone = (ulong *)(e + 1);
                    e->m_10 = e->m_bone + n;
                    e->m_mat = (c_Matrix *)(e->m_10 + n);
                    for (ulong i = 0; i < n; i++) {
                        BF_FileRead(f, e->m_bone + i, 4);
                        BF_FileRead(f, e->m_10 + i, 4);
                        BF_FileRead(f, &e->m_mat[i], sizeof(c_Matrix));
                    }
                    BF_FileClose(f);
                    e->m_refs = 1;
                    return e;
                }
            }
        }
        BF_FileClose(f);
    }
    return 0;
}

// FUNCTION: LOGS 0x10108430
int SKE_EQP_IsOnHead(void *p)
{
    if (!p)
        return 0;
    return ((s_EQP *)p)->m_bone[0] == 0x18;
}

// FUNCTION: LOGS 0x10108450
int LOG_10108450(c_ske_skelet *s, s_EQP *e, c_Matrix *out)
{
    if (!e) {
        out->Identity();
        return 0;
    }
    c_ske_bone *b = s->m_bones[e->m_bone[0]];
    c_Matrix m = b->m_parent ? b->m_parent->m_mat : b->m_mat;
    LOG_1008e730(e->m_mat, &m, out);
    return 1;
}

// FUNCTION: LOGS 0x101084d0
int c_ske_quats::Get(float t, ulong id, s_ske_quat *out)
{
    if (t < 0.0f)
        return 0;
    ulong n = m_nFrames;
    if (n <= t)
        return 0;
    int i = Find(id);
    if (i == -1)
        return 0;
    ulong f = (ulong)t;
    ulong f2 = f + 1;
    if (f2 < n) {
        t = t - f;
    } else {
        t = 1.0f;
        f2 = f;
    }
    LOG_1008cea0(&m_q[m_n * f + i].x, &m_q[m_n * f2 + i].x, t, &out->x);
    return 1;
}

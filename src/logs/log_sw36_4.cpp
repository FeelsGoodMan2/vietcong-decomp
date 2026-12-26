// logs.dll: ladders and bar animations made from a .bes model.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;

    c_Vector3() {}
};

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x10006b60
c_Matrix LOG_10025690(const c_Matrix &m); // 0x10025690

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

    void Release(unsigned long *link); // 0x10008250
    void GetScale(c_Vector3 *out); // 0x10008670
    int IsFlag8(); // 0x10008770
    int IsFlag4(); // 0x10008790
    c_Matrix GetMatrix(); // 0x100087b0

    void SetPos(float x, float y, float z) { m_move->m_pos.x = x; m_move->m_pos.y = y; m_move->m_pos.z = z; m_flags |= 4; }
    void SetRot(float x, float y, float z) { m_move->m_rot.x = x; m_move->m_rot.y = y; m_move->m_rot.z = z; m_flags |= 4; }
    void SetScale(float x, float y, float z) { m_move->m_scale.x = x; m_move->m_scale.y = y; m_move->m_scale.z = z; m_flags |= 0xc; }

    void AddRef(unsigned long *link)
    {
        if (link) {
            unsigned int n = m_nLink++;
            unsigned long **p = (unsigned long **)BES_Alloc(m_nLink * 4);
            if (m_link) {
                memcpy(p, m_link, n * 4);
                BES_FREE(m_link);
            }
            m_link = p;
            p[n] = link;
        }
        m_refs++;
    }

    // inlined copy of GetMatrix (0x100087b0)
    __forceinline c_Matrix *Update()
    {
        if (!(m_flags & 2) && ((m_flags & 4) || (m_parent && m_parent->IsFlag4()))) {
            for (unsigned int i = 0; i < m_nLink; i++)
                *m_link[i] |= 4;
            m_flags &= ~4;
            if (m_parent) {
                if (m_move) {
                    c_Matrix t;
                    LOG_10006b60(&t, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
                    m_mat = LOG_10005920(m_parent->GetMatrix(), t);
                } else
                    m_mat = LOG_10005920(m_parent->GetMatrix(), *m_68);
            } else if (m_move)
                LOG_10006b60(&m_mat, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
            else
                m_mat = *m_68;
        }
        return &m_mat;
    }

    c_Matrix *Mat()
    {
        GetMatrix();
        return &m_mat;
    }

    float MaxScale()
    {
        if ((m_flags & 8) || (m_parent && m_parent->IsFlag8())) {
            for (unsigned int i = 0; i < m_nLink; i++)
                *m_link[i] |= 8;
            m_flags &= ~8;
            if (m_parent) {
                m_parent->GetScale(&m_scale);
                if (m_move) {
                    m_scale.x *= m_move->m_scale.x;
                    m_scale.y *= m_move->m_scale.y;
                    m_scale.z *= m_move->m_scale.z;
                }
            } else if (m_move) {
                m_scale.x = m_move->m_scale.x;
                m_scale.y = m_move->m_scale.y;
                m_scale.z = m_move->m_scale.z;
            } else
                m_scale.x = m_scale.y = m_scale.z = 1.0f;
            m_maxScale = max(m_scale.x, max(m_scale.y, m_scale.z));
        }
        return m_maxScale;
    }
};

// one material of a .bes file
struct s_MatPart {
    unsigned int m_flags;       // +0x00  bit 0 two sided, 2 PteroMat, 3 engine lightmap
    int m_transp;               // +0x04  0 opaque, 3/1/4/2/5 = transparency type #0..#4
    char m_name[32];            // +0x08  first texture
    char *m_tex2;               // +0x28
    char *m_env1;               // +0x2c
    char *m_env2;               // +0x30
    char *m_over;               // +0x34
    char *m_light;              // +0x38
    int _3c;
    int m_40, m_44, m_48;       // +0x40
    int m_4c;                   // +0x4c
    int m_50, m_54;             // +0x50
    float m_58;                 // +0x58
    unsigned int m_map1;        // +0x5c
    unsigned int m_mapOver;     // +0x60
    unsigned int m_map2;        // +0x64
    int m_col;                  // +0x68
    int m_6c;                   // +0x6c
    char m_70, m_71;            // +0x70
    int m_74;                   // +0x74
};

struct s_MatParts {
    unsigned int m_n;           // +0x00
    s_MatPart *m_part;          // +0x04
};

// one mesh (block 0x31) while a model is being read
struct s_MeshPart {
    s_MatPart *m_mat;           // +0x00
    unsigned int m_nVtx;        // +0x04
    unsigned int m_fvf;         // +0x08
    unsigned int m_stride;      // +0x0c
    unsigned int m_nTri;        // +0x10
    char *m_vtx;                // +0x14
    unsigned int *m_tri;        // +0x18
};

struct s_Mesh {
    unsigned int m_n;           // +0x00
    int m_36;                   // +0x04  value of block 0x36
    char *m_prop;               // +0x08  text of block 0x34
    s_MeshPart *m_part;         // +0x0c
    int m_hasTrs;               // +0x10
    c_Vector3 m_pos;            // +0x14
    c_Vector3 m_rot;            // +0x20
    c_Vector3 m_scale;          // +0x2c
    float m_clip2;              // +0x38  square of ClipDist
    c_Matrix m_mat;             // +0x3c
};

extern s_Mesh g_10240ea8;

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    void *m_faces;              // +0x48
    int _4c;
    unsigned __int64 m_hash;    // +0x50
    unsigned long m_flags;      // +0x58
    float m_clip2;              // +0x5c
    float m_60;                 // +0x60
    float m_radius;             // +0x64
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    s_NOD *m_entity;            // +0x70
    int _74;
    int m_script;               // +0x78
    unsigned long m_type;       // +0x7c
    void *m_data;               // +0x80
    void *m_84;                 // +0x84
    struct s_NodBox *m_88;      // +0x88
    int m_8c;                   // +0x8c
    int _90;
    s_sphere *m_bounds;         // +0x94
    int _98[2];

    void M_10005ac0(s_Mesh *m); // 0x10005ac0
};


void BES_ReleaseNOD(s_NOD *n); // 0x1000cb30
s_NOD *BES_FindNodNameBegin(s_NOD *n, char *name, unsigned long len, int one, int stop); // 0x100167f0
int LOG_10138670(char *a, char *b, unsigned long n); // 0x10138670
void LOG_100a3180(c_Matrix *m, int *idx, float *d); // 0x100a3180
void LOG_100250a0(c_Matrix *m, int *idx, float *b); // 0x100250a0
c_Vector3 LOG_10010810(c_Matrix *m); // 0x10010810
c_Vector3 LOG_10012a70(const c_Vector3 &v, const c_Matrix &m); // 0x10012a70
int COM_COL_SphereCollide(s_sphere *s); // 0x10034d30

extern char *g_10173464[4];

// inverse by LU decomposition
__forceinline c_Matrix Inverse(const c_Matrix &src)
{
    c_Matrix m = src;
    c_Matrix r;
    int idx[4];
    float col[4];
    float d;
    LOG_100a3180(&m, idx, &d);
    for (int i = 0; i < 4; i++) {
        memset(col, 0, sizeof(col));
        col[i] = 1.0f;
        LOG_100250a0(&m, idx, col);
        for (int j = 0; j < 4; j++)
            r.m[j * 4 + i] = col[j];
    }
    return r;
}

inline s_NOD *FindBegin(s_NOD *n, char *name, unsigned long len)
{
    if (LOG_10138670(n->m_name, name, len))
        return n;
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        if (!(n->m_child[i]->m_flags & 8)) {
            s_NOD *r = BES_FindNodNameBegin(n->m_child[i], name, len, 0, 0);
            if (r)
                return r;
        }
    }
    return 0;
}

inline void RemoveChild(s_NOD *p, s_NOD *n)
{
    for (unsigned int i = 0; i < p->m_nChild; i++) {
        if (p->m_child[i] == n) {
            p->m_nChild--;
            if (p->m_nChild)
                p->m_child[i] = p->m_child[p->m_nChild];
            break;
        }
    }
}

class c_BES_BarAnim {
public:
    s_NOD *m_nod;               // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    c_Vector3 m_p[4];           // +0x0c  the dots "d0".."d3"
    int _3c[18];

    int Init(s_NOD *n, int a, int b); // 0x10017800
};

// FUNCTION: LOGS 0x10017800
int c_BES_BarAnim::Init(s_NOD *n, int a, int b)
{
    char name[4];
    memset(this, 0, sizeof(c_BES_BarAnim));
    c_Matrix inv = Inverse(*n->m_pos->Update());
    for (unsigned int i = 0; i < 4; i++) {
        sprintf(name, "d%d", i);
        s_NOD *d = FindBegin(n, name, 2);
        if (!d) {
            LG(1, "c_BES_BarAnim::Init() failed: dot %d not found", i);
            return 0;
        }
        c_Vector3 v = LOG_10010810(d->m_pos->Mat());
        m_p[i] = LOG_10012a70(v, inv);
        RemoveChild(n, d);
        BES_ReleaseNOD(d);
    }
    m_nod = n;
    m_4 = a;
    m_8 = b;
    return 1;
}

struct s_LadEnd { c_Vector3 m_a, m_b; };

class c_BES_Ladder {
public:
    s_NOD *m_nod;               // +0x00
    c_Vector3 m_dummy[4];       // +0x04
    c_Vector3 m_v[4];           // +0x34
    c_Vector3 m_mid[2];         // +0x64
    float _7c[6];
    c_Vector3 m_entry[2];       // +0x94
    c_Vector3 m_normal;         // +0xac  plane of the ladder
    float m_dist;               // +0xb8
    float m_bc;                 // +0xbc
    float m_c0;                 // +0xc0
    float m_c4;                 // +0xc4

    int Init(s_NOD *n); // 0x10016df0
    void M_10017310(); // 0x10017310
};

// FUNCTION: LOGS 0x10016df0
int c_BES_Ladder::Init(s_NOD *n)
{
    memset(this, 0, sizeof(c_BES_Ladder));
    c_Matrix inv = Inverse(*n->m_pos->Update());
    for (unsigned int i = 0; i < 4; i++) {
        s_NOD *d = FindBegin(n, g_10173464[i], 2);
        if (!d) {
            LG(1, "c_BES_Ladder::Init() failed: dummy '%s' not found", g_10173464[i]);
            return 0;
        }
        c_Vector3 v = LOG_10010810(d->m_pos->Mat());
        m_dummy[i] = LOG_10012a70(v, inv);
        RemoveChild(n, d);
        BES_ReleaseNOD(d);
    }
    m_nod = n;
    return 1;
}

__forceinline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

__forceinline c_Vector3 operator+(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

__forceinline c_Vector3 operator*(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

__forceinline c_Vector3 Neg(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}

__forceinline float LenF(float x, float y, float z)
{
    return (float)sqrt(x * x + y * y + z * z);
}

__forceinline float Len(const c_Vector3 &v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

__forceinline c_Vector3 Normal(const c_Vector3 &v)
{
    c_Vector3 r = v;
    float l = Len(v);
    if (l > 0) {
        l = 1.0f / l;
        r.x = v.x * l;
        r.y = v.y * l;
        r.z = v.z * l;
    }
    return r;
}

__forceinline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

__forceinline void VCross(c_Vector3 *o, float ax, float ay, float az, float bx, float by, float bz)
{
    o->x = bz * ay - by * az;
    o->y = bx * az - bz * ax;
    o->z = by * ax - bx * ay;
}

__forceinline void VNorm(c_Vector3 *v)
{
    float l = LenF(v->x, v->y, v->z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

__forceinline float VDot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// STUB: LOGS 0x10017310 fld order in the dot product, one stack slot
void c_BES_Ladder::M_10017310()
{
    if (m_nod->m_flags & 8)
        COM_message("Ladder: ladder cannot be the entity");
    if (!(m_nod->m_parent->m_flags & 8))
        COM_message("Ladder: parent of ladder must be the entity");
    float ax = m_v[1].x - m_v[0].x;
    float ay = m_v[1].y - m_v[0].y;
    float az = m_v[1].z - m_v[0].z;
    float bx = m_v[0].x - m_v[2].x;
    float by = m_v[0].y - m_v[2].y;
    float bz = m_v[0].z - m_v[2].z;
    VCross(&m_normal, ax, ay, az, bx, by, bz);
    VNorm(&m_normal);
    m_dist = m_v[0].z * m_normal.z + (m_v[0].y * m_normal.y + m_normal.x * m_v[0].x);
    c_Vector3 d = m_v[2] - m_v[0];
    m_c4 = (float)atan2(sqrt(d.x * d.x + d.y * d.y), d.z);
    for (unsigned int i = 0; i < 2; i++) {
        c_Vector3 dir = Normal(m_v[i * 2 + 1] - m_v[i * 2]);
        c_Vector3 up;
        up.x = up.y = 0;
        up.z = 1.0f;
        c_Vector3 n = Cross(dir, up);
        if (i) {
            m_c0 = (float)atan2(n.x, n.y);
            n = Neg(n);
        }
        n.x *= 0.4f;
        n.y *= 0.4f;
        n.z *= 0.4f;
        c_Vector3 mid = (m_v[i * 2] + m_v[i * 2 + 1]) * 0.5f;
        m_mid[i] = mid;
        n.x = mid.x + n.x;
        n.y = mid.y + n.y;
        n.z = mid.z + n.z + 0.33f;
        s_sphere s;
        s.m_pos = n;
        float top;
        if (i == 0) {
            s.m_pos.z = n.z - 0.6f;
            top = n.z + 0.25f - 0.35f;
        } else {
            s.m_pos.z = n.z - 0.25f;
            top = n.z + 0.25f;
        }
        s.m_r = 0.33f;
        // lift the entry point until it is free
        while (COM_COL_SphereCollide(&s)) {
            s.m_pos.z += 0.05f;
            if (s.m_pos.z > top) {
                COM_message("c_BES_Ladder::_CalculateEntries() failed [%d] : %s ", i, m_nod->m_parent->m_name);
                s.m_pos = n;
                break;
            }
        }
        s.m_pos.z -= 0.33f;
        m_entry[i] = s.m_pos;
    }
    d = m_v[0] - m_v[2];
    float n = LenF(d.x, d.y, d.z) * (1.0f / 0.35f) + 0.5f;
    m_bc = n - (float)fmod(n, 1.0);
}

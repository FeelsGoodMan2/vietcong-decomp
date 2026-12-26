// logs.dll: loading of .bes models: the recursive block reader.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }


    // rotation (Euler angles, radians), scale and translation
    void Euler(float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
    {
        m[3] = 0;
        m[7] = 0;
        m[11] = 0;
        float cx = (float)cos(rx);
        float cy = (float)cos(ry);
        float cz = (float)cos(rz);
        float nx = (float)sin(rx);
        float ny = (float)sin(ry);
        float nz = (float)sin(rz);
        m[0] = cz * cy * sx;
        m[1] = -(nz * cy * sx);
        m[2] = ny * sx;
        m[4] = (ny * nx * cz + nz * cx) * sy;
        float t = nz * ny;
        m[5] = cz * cx * sy - nx * sy * t;
        m[6] = -(nx * cy * sy);
        m[8] = nz * nx * sz - ny * cz * cx * sz;
        m[9] = (cx * t + nx * cz) * sz;
        m[10] = cy * cx * sz;
        m[12] = px;
        m[13] = py;
        m[14] = pz;
        m[15] = 1.0f;
    }
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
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

    void Init(c_POS *parent, int flags)
    {
        if (parent)
            parent->AddRef(&m_flags);
        memset(this, 0, sizeof(c_POS));
        m_parent = parent;
        m_refs = 1;
        m_nLink = 0;
        m_link = 0;
        m_68 = 0;
        m_move = 0;
        m_flags = flags;
        if (flags & 1) {
            m_move = 0;
            m_68 = (c_Matrix *)BES_Alloc(sizeof(c_Matrix));
            memset(m_68, 0, sizeof(c_Matrix));
            m_68->m[15] = 1.0f;
            m_68->m[10] = 1.0f;
            m_68->m[5] = 1.0f;
            m_68->m[0] = 1.0f;
        } else {
            m_68 = 0;
            m_move = (s_POS_move *)BES_Alloc(sizeof(s_POS_move));
            memset(m_move, 0, sizeof(s_POS_move));
            m_move->m_scale.z = 1.0f;
            m_move->m_scale.y = 1.0f;
            m_move->m_scale.x = 1.0f;
        }
        memset(&m_mat, 0, 64);
        m_mat.m[0] = 1.0f;
        m_mat.m[5] = 1.0f;
        m_mat.m[10] = 1.0f;
        m_mat.m[15] = 1.0f;
        m_flags |= 0xc;
    }

    void ReleaseIn(unsigned long *link)
    {
        if (link) {
            unsigned int i;
            for (i = 0; i < m_nLink; i++)
                if (m_link[i] == link)
                    break;
            m_link[i] = m_link[--m_nLink];
        }
        if (--m_refs == 0) {
            if (m_parent)
                m_parent->Release(&m_flags);
            BES_FREE(m_link);
            BES_FREE(m_68);
            BES_FREE(m_move);
            c_POS *t = this;
            if (t)
                HeapFree(g_110cb9f0, 0, t);
        }
    }

    // inlined copy of GetMatrix (0x100087b0)
    c_Matrix *Update()
    {
        if (!(m_flags & 2) && ((m_flags & 4) || (m_parent && m_parent->IsFlag4()))) {
            for (unsigned int i = 0; i < m_nLink; i++)
                *m_link[i] |= 4;
            m_flags &= ~4;
            if (m_parent) {
                if (m_move) {
                    c_Matrix t;
                    t.Euler(m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
                    m_mat = LOG_10005920(m_parent->GetMatrix(), t);
                } else
                    m_mat = LOG_10005920(m_parent->GetMatrix(), *m_68);
            } else if (m_move)
                m_mat.Euler(m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
            else
                m_mat = *m_68;
        }
        return &m_mat;
    }

    void Detach()
    {
        c_Matrix m = *Update();
        if (m_parent)
            m_parent->ReleaseIn(&m_flags);
        m_parent = 0;
        *m_68 = m;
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
    int m_88, m_8c;             // +0x88
    int _90;
    void *m_bounds;             // +0x94
    int _98[2];

    void M_10005ac0(s_Mesh *m); // 0x10005ac0
};
void *INI_read(char *buf, unsigned long len, char *sect, char *fmt, unsigned long *n, int a); // 0x10068410
void INI_release(void *p); // 0x10068950
void COM_TXT_CutFilenameExtension(char *s); // 0x101384c0
void COM_TXT_ConvertToSmallCaseString(char *s); // 0x10138560
int LOG_10138670(char *a, char *b, unsigned long n); // 0x10138670
int COM_TXT_string_end_by(char *s, char *end); // 0x10138df0
void LOG_10008160(s_MatParts **p); // 0x10008160
int LOG_10008b20(s_MeshPart *p, char *src); // 0x10008b20
void *LOG_10008310(s_Mesh *m, s_NOD *n, int type); // 0x10008310
s_NOD *LOG_10008dc0(s_NOD *parent, char *buf, unsigned int *pos, unsigned int size); // 0x10008dc0
void *BES_CreateShadowObject(s_NOD *n, s_NOD *parent, s_Mesh *m); // 0x100181c0
void *LOG_10034d10(s_Mesh *m); // 0x10034d10
int LOG_10006c50(char *prop, c_Matrix *out); // 0x10006c50
void *LOG_100185a0(s_NOD *n, c_Matrix *info, s_Mesh *m); // 0x100185a0

struct s_LodDummy {
    s_NOD *m_owner;             // +0x00
    unsigned long m_n;          // +0x04
    float *m_dist;              // +0x08
    s_NOD **m_nod;              // +0x0c
    int m_blend;                // +0x10
    float m_alpha;              // +0x14
};

struct s_robjPart {
    unsigned int m_id;          // +0x00
    int _04[4];
    unsigned long *m_flags;     // +0x14
    int _18;
};

class c_Robj {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18();
    virtual unsigned int GetCount(int a, int b); // +0x1c
    virtual void GetPart(s_robjPart *p); // +0x20
    int _04[6];
    int m_1c;                   // +0x1c
};

c_Robj *LOG_10007950(s_Mesh *m, unsigned int *flags, s_NOD *n); // 0x10007950

class c_partNames {
public:
    char Find(char *name, int *num); // 0x1006c580
};

class c_ISKE_obj_list {
public:
    void AddObj(c_Robj *o, char *name, char area, int var); // 0x1006aca0
};

c_ISKE_obj_list *LOG_1006a080(); // 0x1006a080

class c_ISKE {
public:
    void *m_skelet;             // +0x00
    int _04[15];
    int m_40;                   // +0x40
    c_ISKE_obj_list *m_list;    // +0x44
};

c_ISKE *ISKE_Create(); // 0x1006a0b0

struct s_SkelLoad {
    void **m_out;               // +0x00
    s_NOD *m_nod;               // +0x04
    int m_8;                    // +0x08
    int m_c;                    // +0x0c, flags, written by 1008f8d0
};

int LOG_1008f8d0(s_SkelLoad *s, char *buf, unsigned int pos, unsigned int size, int a, int b); // 0x1008f8d0

class c_NodWobble {
public:
    int _00[33];
    int M_10017800(s_NOD *n, int a, int b); // 0x10017800
};

class c_NodGrow {
public:
    int _00[50];
    int M_10016df0(s_NOD *n); // 0x10016df0
};

struct s_LoadNod {
    s_NOD *m_nod;               // +0x00
    unsigned int m_max;         // +0x04
    unsigned int m_n;           // +0x08
};

struct s_PteroTex {
    unsigned int m_map;         // +0x00
    unsigned int m_len;         // +0x04
    char *m_name;               // +0x08
};

struct s_PteroMat {
    unsigned int m_sides;       // +0x00
    unsigned int m_type;        // +0x04
    int m_col;                  // +0x08
    union {
        int m_transp;           // +0x0c
        unsigned char m_tr[4];
    };
    char m_veg1;                // +0x10
    char m_veg2;                // +0x11
    unsigned int m_len;         // +0x14
    char *m_name;               // +0x18
    unsigned int m_nTex;        // +0x1c
    s_PteroTex *m_tex;          // +0x20
};

extern unsigned int g_1018c970;
extern int g_1018c974;
extern s_MatParts *g_1018c98c;
extern int g_1018c990;
extern int g_1018c994;
extern char g_1018c9bc[64];
extern s_MatPart *g_1018cee4;
extern c_ISKE *g_1018cee8;
extern s_LoadNod g_1018cef0[];
extern unsigned int g_1018f088;
extern int g_1018f08c;
extern c_partNames *g_1018f090;
extern unsigned long g_1022d620;
extern int g_101730e0[6];
extern unsigned int g_101730f8[12];

#define RD(x, T) x = *(T *)(buf + *pos); *pos += 4;
#define MAT g_1018c98c->m_part[g_1018f088]

inline unsigned __int64 HashIn(char *s)
{
    unsigned __int64 h = 0;
    for (int i = 0; s[i]; i++) {
        unsigned __int64 c = s[i];
        if (c >= 'a' && c <= 'z')
            c -= 0x20;
        if (c < 0x20)
            COM_message("COM_HashString wrong character: %c (%d)", s[i], c);
        if (c >= 0x60)
            COM_message("COM_HashString wrong character: %c (%d)", s[i], c);
        h = h * 16 + (h >> 60) + (c - 0x20);
    }
    return h;
}

inline float Sq(float x)
{
    return x * x;
}

inline int VerIndex(int v)
{
    int i;
    for (i = 0; i < 6; i++)
        if (g_101730e0[i] == v)
            break;
    return i;
}

inline c_Vector3 MatPos(c_Matrix *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m->m[15];
    v.x = m->m[12] * w;
    v.y = m->m[13] * w;
    v.z = m->m[14] * w;
    return v;
}

inline c_Vector3 PosWorld(c_POS *p)
{
    p->GetMatrix();
    return MatPos(&p->m_mat);
}

inline c_Vector3 MatVec(const c_Vector3 &v, c_Matrix *m)
{
    if (!m)
        return v;
    float w = 1.0f / (m->m[3] * v.x + m->m[7] * v.y + m->m[11] * v.z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v.x + m->m[4] * v.y + m->m[8] * v.z + m->m[12]) * w;
    r.y = (m->m[1] * v.x + m->m[5] * v.y + m->m[9] * v.z + m->m[13]) * w;
    r.z = (m->m[2] * v.x + m->m[6] * v.y + m->m[10] * v.z + m->m[14]) * w;
    return r;
}

inline c_Vector3 PosVec(c_POS *p, const c_Vector3 &v)
{
    p->GetMatrix();
    return MatVec(v, &p->m_mat);
}

inline float VDistSq(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

inline c_NodWobble *NewWobble(s_NOD *n, int a, int b)
{
    c_NodWobble *p = (c_NodWobble *)BES_Alloc(sizeof(c_NodWobble));
    return p->M_10017800(n, a, b) ? p : 0;
}

inline c_NodGrow *NewGrow(s_NOD *n)
{
    c_NodGrow *p = (c_NodGrow *)BES_Alloc(sizeof(c_NodGrow));
    return p->M_10016df0(n) ? p : 0;
}

inline char *NewStr(char *s)
{
    return (char *)BES_Alloc(strlen(s) + 1);
}

// animated textures (*.ifl) get a leading '*', the others lose their extension
#define FIX_NAME(s) \
    COM_TXT_ConvertToSmallCaseString(s); \
    if (COM_TXT_string_end_by(s, "ifl")) { \
        strcpy(tmp, s); \
        sprintf(s, "*%s", tmp); \
    } else \
        COM_TXT_CutFilenameExtension(s);

// a node with more than one "Lod" distance becomes a LOD dummy
inline void MakeLodDummy(s_NOD *n, unsigned int len)
{
    switch (n->m_type) {
    case 0:
    case 6:
        unsigned long cnt;
        float *lod = (float *)INI_read(g_10240ea8.m_prop, len, "Lod", "f", &cnt, 0);
        if (cnt > 1) {
            n->m_type = 0x12;
            n->m_flags |= 0x1000000;
            s_LodDummy *d = (s_LodDummy *)BES_Alloc(sizeof(s_LodDummy));
            d->m_owner = n;
            d->m_alpha = 1.0f;
            d->m_blend = 1;
            d->m_n = cnt;
            if (cnt > 0) {
                d->m_dist = (float *)BES_Alloc(cnt * 4);
                memcpy(d->m_dist, lod, d->m_n * 4);
                d->m_nod = (s_NOD **)BES_Alloc(d->m_n * 4);
                memset(d->m_nod, 0, d->m_n * 4);
            } else {
                d->m_dist = 0;
                d->m_nod = 0;
            }
            n->m_data = d;
            int *a = (int *)INI_read(g_10240ea8.m_prop, len, "LastLodAlpha", "i", &cnt, 0);
            if (cnt == 1)
                d->m_blend = *a != 0;
            INI_release(a);
        }
        INI_release(lod);
    }
}

// STUB: LOGS 0x10008dc0 complete logic; registers and stack slots of the material reads, frame size
s_NOD *LOG_10008dc0(s_NOD *parent, char *buf, unsigned int *pos, unsigned int size)
{
    s_NOD *node = 0;
    unsigned int label, len, end;
    char name2[200], tmp[128], name1[200], name3[200], name4[200], name5[200], tag[250], msg[256];
    RD(label, unsigned int);
    RD(len, unsigned int);
    end = *pos + len - 8;
    if (label == 0x70) {
        *pos = end;
        RD(label, unsigned int);
        RD(len, unsigned int);
        end = *pos + len - 8;
    }
    switch (label) {
    case 0x30: {
        RD(g_10240ea8.m_n, unsigned int);
        if (g_10240ea8.m_n > 0) {
            g_10240ea8.m_part = (s_MeshPart *)BES_Alloc(g_10240ea8.m_n * sizeof(s_MeshPart));
            memset(g_10240ea8.m_part, 0, g_10240ea8.m_n * sizeof(s_MeshPart));
        } else
            g_10240ea8.m_part = 0;
        g_1018f08c = -1;
        break;
    }
    case 0x34: {
        unsigned int n;
        RD(n, unsigned int);
        BES_FREE(g_10240ea8.m_prop);
        if (n > 0) {
            unsigned long cnt;
            g_10240ea8.m_prop = (char *)BES_Alloc(n);
            memcpy(g_10240ea8.m_prop, buf + *pos, n);
            *pos += n;
            float *p = (float *)INI_read(g_10240ea8.m_prop, n, "ClipDist", "f", &cnt, 0);
            if (cnt == 1) {
                if (parent)
                    parent->m_clip2 = Sq(*p);
                else
                    g_10240ea8.m_clip2 = Sq(*p);
            }
            INI_release(p);
            if (parent)
                MakeLodDummy(parent, n);
        }
        break;
    }
    case 0x35: {
        g_10240ea8.m_hasTrs = 1;
        RD(g_10240ea8.m_pos.x, float);
        RD(g_10240ea8.m_pos.y, float);
        RD(g_10240ea8.m_pos.z, float);
        RD(g_10240ea8.m_rot.x, float);
        RD(g_10240ea8.m_rot.y, float);
        RD(g_10240ea8.m_rot.z, float);
        RD(g_10240ea8.m_scale.x, float);
        RD(g_10240ea8.m_scale.y, float);
        RD(g_10240ea8.m_scale.z, float);
        memset(&g_10240ea8.m_mat, 0, sizeof(c_Matrix));
        float *f = (float *)(buf + *pos);
        g_10240ea8.m_mat.m[0] = f[0];
        g_10240ea8.m_mat.m[1] = f[1];
        g_10240ea8.m_mat.m[2] = f[2];
        g_10240ea8.m_mat.m[3] = f[3];
        g_10240ea8.m_mat.m[4] = f[4];
        g_10240ea8.m_mat.m[5] = f[5];
        g_10240ea8.m_mat.m[6] = f[6];
        g_10240ea8.m_mat.m[7] = f[7];
        g_10240ea8.m_mat.m[8] = f[8];
        g_10240ea8.m_mat.m[9] = f[9];
        g_10240ea8.m_mat.m[10] = f[10];
        g_10240ea8.m_mat.m[11] = f[11];
        g_10240ea8.m_mat.m[12] = f[12];
        g_10240ea8.m_mat.m[13] = f[13];
        g_10240ea8.m_mat.m[14] = f[14];
        g_10240ea8.m_mat.m[15] = f[15];
        *pos += 0x40;
        if (parent) {
            c_POS *p = (c_POS *)BES_Alloc(sizeof(c_POS));
            parent->m_pos = p;
            p->Init(parent->m_parent->m_pos, 1);
            if (parent->m_parent && parent->m_parent->m_pos)
                *parent->m_pos->m_68 = LOG_10005920(LOG_10025690(parent->m_parent->m_pos->GetMatrix()), g_10240ea8.m_mat);
            else
                *parent->m_pos->m_68 = g_10240ea8.m_mat;
        }
        break;
    }
    case 0x31: {
        g_1018f08c++;
        int id;
        RD(id, int);
        if (id == -1)
            g_10240ea8.m_part[g_1018f08c].m_mat = 0;
        else
            g_10240ea8.m_part[g_1018f08c].m_mat = &g_1018cee4[id];
        break;
    }
    case 0x32: {
        s_MeshPart *p = &g_10240ea8.m_part[g_1018f08c];
        RD(p->m_nVtx, unsigned int);
        RD(p->m_stride, unsigned int);
        RD(p->m_fvf, unsigned int);
        if (p->m_stride * p->m_nVtx > 0)
            *pos += LOG_10008b20(p, buf + *pos);
        else
            p->m_vtx = 0;
        break;
    }
    case 0x33: {
        s_MeshPart *p = &g_10240ea8.m_part[g_1018f08c];
        RD(p->m_nTri, unsigned int);
        if (p->m_nTri > 0) {
            p->m_tri = (unsigned int *)BES_Alloc(p->m_nTri * 12);
            memcpy(p->m_tri, buf + *pos, p->m_nTri * 12);
        } else
            p->m_tri = 0;
        *pos += p->m_nTri * 12;
        break;
    }
    case 0x36:
        RD(g_10240ea8.m_36, int);
        break;
    case 1:
    case 0x50: {
        unsigned int nChild, n;
        g_10240ea8.m_hasTrs = 0;
        g_10240ea8.m_36 = 0;
        g_10240ea8.m_clip2 = 0;
        RD(nChild, unsigned int);
        RD(n, unsigned int);
        memcpy(g_1018c9bc, buf + *pos, n);
        *pos += n;
        node = (s_NOD *)BES_Alloc(sizeof(s_NOD));
        memset(node, 0, sizeof(s_NOD));
        node->m_entity = node;
        g_1018c9bc[63] = 0;
        strcpy(node->m_name, g_1018c9bc);
        int i = 0;
        while (node->m_name[i] && (node->m_name[i] == ' ' || node->m_name[i] == '\t'))
            i++;
        if (node->m_name[i] == '>')
            node->m_flags |= 0x800000;
        node->m_hash = HashIn(g_1018c9bc);
        node->m_nChild = nChild;
        if (nChild > 0) {
            node->m_child = (s_NOD **)BES_Alloc(nChild * 4);
            memset(node->m_child, 0, nChild * 4);
        } else
            node->m_child = 0;
        node->m_data = 0;
        node->m_84 = 0;
        node->m_bounds = 0;
        node->m_88 = 0;
        node->m_8c = 0;
        if (label == 0x50) {
            node->m_type = 4;
            node->m_84 = ISKE_Create();
            if (g_1018cee8)
                LG(11, "BES_Load(): multiple BES_ID_SKELETON_OBJ found");
            g_1018cee8 = (c_ISKE *)node->m_84;
        } else
            node->m_type = 6;
        if (g_1018c970 > 0) {
            if (g_1018cef0[g_1018c970 - 1].m_n + 1 > g_1018cef0[g_1018c970 - 1].m_max)
                COM_message("BES_Load(), BES_ReadChunk error 001");
            else {
                g_1018cef0[g_1018c970 - 1].m_nod->m_child[g_1018cef0[g_1018c970 - 1].m_n] = node;
                g_1018cef0[g_1018c970 - 1].m_n++;
                node->m_parent = g_1018cef0[g_1018c970 - 1].m_nod;
                if (g_1018cef0[g_1018c970 - 1].m_n == g_1018cef0[g_1018c970 - 1].m_max)
                    g_1018c970--;
            }
        } else
            node->m_parent = 0;
        if (nChild > 0) {
            g_1018cef0[g_1018c970].m_nod = node;
            g_1018cef0[g_1018c970].m_max = nChild;
            g_1018cef0[g_1018c970].m_n = 0;
            g_1018c970++;
        }
        break;
    }
    case 0x40:
        *pos += 0x1c;
        break;
    case 0x38: {
        float r = *(float *)(buf + *pos);
        *pos += 12;
        if (parent) {
            parent->m_60 = r;
            c_Vector3 c = PosWorld(parent->m_pos);
            r *= 0.5f;
            c_Vector3 v;
            v.x = r;
            v.y = 0;
            v.z = 0;
            v = PosVec(parent->m_pos, v);
            parent->m_radius = VDistSq(v, c);
            v.x = 0;
            v.y = r;
            v.z = 0;
            v = PosVec(parent->m_pos, v);
            float d = VDistSq(v, c);
            if (d > parent->m_radius)
                parent->m_radius = d;
            v.z = r;
            v.y = 0;
            v.x = 0;
            v = PosVec(parent->m_pos, v);
            d = VDistSq(v, c);
            if (d > parent->m_radius)
                parent->m_radius = d;
            parent->m_radius = (float)sqrt(parent->m_radius);
        } else
            COM_message("BES_ID_GOBJ_BBOX: cannot set");
        break;
    }
    case 0x51: {
        s_SkelLoad s;
        void **data = &parent->m_data;
        s.m_out = data;
        s.m_nod = parent;
        s.m_8 = 0;
        ((c_ISKE *)parent->m_84)->m_40 = LOG_1008f8d0(&s, buf + *pos - 8, *pos, len, 0, 0);
        ((c_ISKE *)parent->m_84)->m_skelet = *data;
        *pos += len - 8;
        break;
    }
    default:
        LG(2, "Unsolved chunk: 0x%x", label);
        *pos += len - 8;
        break;
    case 0x1002: {
        s_PteroMat m;
        unsigned int i;
        RD(m.m_sides, unsigned int);
        RD(m.m_type, unsigned int);
        RD(m.m_col, int);
        RD(m.m_transp, int);
        m.m_veg1 = buf[*pos];
        *pos += 1;
        m.m_veg2 = buf[*pos];
        *pos += 1;
        *pos += 2;
        RD(m.m_len, unsigned int);
        m.m_name = (char *)BES_Alloc(m.m_len);
        memcpy(m.m_name, buf + *pos, m.m_len);
        *pos += m.m_len;
        if (m.m_type & 0x800000)
            m.m_type |= 0x40000;
        m.m_nTex = 0;
        if (m.m_type & 0x10000)
            m.m_nTex++;
        if (m.m_type & 0x20000)
            m.m_nTex++;
        if (m.m_type & 0x40000)
            m.m_nTex++;
        if (m.m_type & 0x100000)
            m.m_nTex++;
        if (m.m_type & 0x200000)
            m.m_nTex++;
        if (m.m_type & 0x80000)
            m.m_nTex++;
        if (m.m_type & 0x400000)
            m.m_nTex++;
        m.m_tex = (s_PteroTex *)BES_Alloc(m.m_nTex * sizeof(s_PteroTex));
        for (i = 0; i < m.m_nTex; i++) {
            RD(m.m_tex[i].m_map, unsigned int);
            RD(m.m_tex[i].m_len, unsigned int);
            m.m_tex[i].m_name = (char *)BES_Alloc(m.m_tex[i].m_len);
            memcpy(m.m_tex[i].m_name, buf + *pos, m.m_tex[i].m_len);
            *pos += m.m_tex[i].m_len;
            COM_TXT_ConvertToSmallCaseString(m.m_tex[i].m_name);
            if (COM_TXT_string_end_by(m.m_tex[i].m_name, "ifl") == 1) {
                char *s = (char *)BES_Alloc(m.m_tex[i].m_len + 1);
                sprintf(s, "*%s", m.m_tex[i].m_name);
                BES_FREE(m.m_tex[i].m_name);
                m.m_tex[i].m_name = s;
            } else
                COM_TXT_CutFilenameExtension(m.m_tex[i].m_name);
        }
        MAT.m_flags = m.m_sides | 4;
        MAT.m_col = m.m_col;
        MAT.m_6c = m.m_transp;
        MAT.m_70 = m.m_veg1;
        MAT.m_71 = m.m_veg2;
        switch (m.m_tr[1]) {
        case '0':
            MAT.m_transp = 3;
            break;
        case '1':
            MAT.m_transp = 1;
            break;
        case '2':
            MAT.m_transp = 4;
            break;
        case '3':
            MAT.m_transp = 2;
            break;
        case '4':
            MAT.m_transp = 5;
            break;
        default:
            MAT.m_transp = 0;
            break;
        }
        MAT.m_name[0] = 0;
        MAT.m_tex2 = 0;
        MAT.m_over = 0;
        MAT.m_env1 = 0;
        MAT.m_env2 = 0;
        MAT.m_light = 0;
        MAT.m_40 = -1;
        MAT.m_48 = -1;
        MAT.m_44 = -1;
        MAT.m_50 = -1;
        MAT.m_54 = -1;
        MAT.m_4c = 0;
        MAT.m_58 = 0;
        for (i = 0; i < m.m_nTex; i++) {
            if (m.m_tex[i].m_map & 0x10000) {
                strcpy(MAT.m_name, m.m_tex[i].m_name);
                MAT.m_map1 = m.m_tex[i].m_map;
            } else if (m.m_tex[i].m_map & 0x20000) {
                MAT.m_tex2 = (char *)BES_Alloc(m.m_tex[i].m_len);
                strcpy(MAT.m_tex2, m.m_tex[i].m_name);
                MAT.m_map2 = m.m_tex[i].m_map;
                MAT.m_58 = 100.0f;
            } else if (m.m_tex[i].m_map & 0x840000) {
                MAT.m_over = (char *)BES_Alloc(m.m_tex[i].m_len);
                strcpy(MAT.m_over, m.m_tex[i].m_name);
                MAT.m_mapOver = m.m_tex[i].m_map;
                if (m.m_tex[i].m_map & 0x800000)
                    MAT.m_mapOver |= 0x40000;
            } else if (m.m_tex[i].m_map & 0x100000) {
                MAT.m_env1 = (char *)BES_Alloc(m.m_tex[i].m_len);
                strcpy(MAT.m_env1, m.m_tex[i].m_name);
            } else if (m.m_tex[i].m_map & 0x200000) {
                MAT.m_env2 = (char *)BES_Alloc(m.m_tex[i].m_len);
                strcpy(MAT.m_env2, m.m_tex[i].m_name);
            } else if (m.m_tex[i].m_map & 0x80000) {
                MAT.m_light = (char *)BES_Alloc(m.m_tex[i].m_len);
                strcpy(MAT.m_light, m.m_tex[i].m_name);
            } else if (m.m_tex[i].m_map & 0x400000) {
                MAT.m_light = (char *)BES_Alloc(m.m_tex[i].m_len);
                strcpy(MAT.m_light, m.m_tex[i].m_name);
                MAT.m_flags |= 8;
            }
        }
        g_1018f088++;
        for (i = 0; i < m.m_nTex; i++)
            BES_FREE(m.m_tex[i].m_name);
        BES_FREE(m.m_tex);
        BES_FREE(m.m_name);
        break;
    }
    case 0x1001: {
        unsigned int sides, color, flags, len1, len2, map1, map2, map3;
        if (g_1018c974 != '4000') {
            RD(sides, unsigned int);
            RD(color, unsigned int);
            RD(flags, unsigned int);
            *(unsigned int *)tag = color;
            tag[4] = 0;
            name2[0] = 0;
            name1[0] = 0;
            name4[0] = 0;
            name5[0] = 0;
            name3[0] = 0;
            if (flags & 1) {
                flags &= ~1;
                RD(len1, unsigned int);
                RD(map1, unsigned int);
                memcpy(name1, buf + *pos, len1);
                *pos += len1;
                if (len1 > 30)
                    COM_message("Texture name too long: %s", name1);
                FIX_NAME(name1);
            }
            if (flags & 2) {
                flags &= ~2;
                RD(len2, unsigned int);
                RD(map2, unsigned int);
                memcpy(name2, buf + *pos, len2);
                *pos += len2;
                FIX_NAME(name2);
            }
            if (flags & 0x200) {
                flags &= ~0x200;
                RD(len2, unsigned int);
                RD(map3, unsigned int);
                memcpy(name3, buf + *pos, len2);
                *pos += len2;
                FIX_NAME(name3);
            }
            if (flags & 0x400) {
                flags &= ~0x400;
                RD(len2, unsigned int);
                *pos += 4;
                memcpy(name4, buf + *pos, len2);
                *pos += len2;
                FIX_NAME(name4);
            }
            if (flags & 0x800) {
                flags &= ~0x800;
                RD(len2, unsigned int);
                *pos += 4;
                memcpy(name5, buf + *pos, len2);
                *pos += len2;
                FIX_NAME(name5);
            }
            if (flags) {
                sprintf(msg, "BES_ID_MATERIAL: %s unsolved texture type(s): %x\n", tag, flags);
                if (flags & 4)
                    strcat(msg, "BES_TEX_BUMP\n");
                if (flags & 8)
                    strcat(msg, "BES_TEX_AMBIENT\n");
                if (flags & 0x10)
                    strcat(msg, "BES_TEX_SPECULAR\n");
                if (flags & 0x20)
                    strcat(msg, "BES_TEX_SHININESS\n");
                if (flags & 0x40)
                    strcat(msg, "BES_TEX_GLOSSINESS\n");
                if (flags & 0x80)
                    strcat(msg, "BES_TEX_SELFILUM\n");
                if (flags & 0x100)
                    strcat(msg, "BES_TEX_OPACITY\n");
                LG(2, msg);
            }
            for (unsigned int i = 0; i < 12; i++)
                if (flags & g_101730f8[i])
                    *pos += *(unsigned int *)(buf + *pos) + 8;
            MAT.m_flags = sides;
            strcpy(MAT.m_name, name1);
            MAT.m_40 = -1;
            MAT.m_map1 = map1;
            MAT.m_map2 = map2;
            MAT.m_mapOver = map3;
            MAT.m_transp = 0;
            if (tag[0] == '#') {
                switch (tag[1]) {
                case '0':
                    MAT.m_transp = 3;
                    break;
                case '1':
                    MAT.m_transp = 1;
                    break;
                case '2':
                    MAT.m_transp = 4;
                    break;
                case '3':
                    MAT.m_transp = 2;
                    break;
                case '4':
                    MAT.m_transp = 5;
                    break;
                }
            }
            if (name2[0]) {
                MAT.m_tex2 = NewStr(name2);
                strcpy(MAT.m_tex2, name2);
                MAT.m_58 = 100.0f;
            } else
                MAT.m_tex2 = 0;
            if (name3[0]) {
                MAT.m_over = NewStr(name3);
                strcpy(MAT.m_over, name3);
            } else
                MAT.m_over = 0;
            if (name4[0]) {
                MAT.m_env1 = NewStr(name4);
                strcpy(MAT.m_env1, name4);
            } else
                MAT.m_env1 = 0;
            if (name5[0]) {
                MAT.m_env2 = NewStr(name5);
                strcpy(MAT.m_env2, name5);
            } else
                MAT.m_env2 = 0;
            MAT.m_48 = -1;
            MAT.m_44 = -1;
            MAT.m_50 = -1;
            MAT.m_54 = -1;
            MAT.m_col = color & 0xffff;
            MAT.m_6c = color & 0xffff;
            MAT.m_70 = (char)(color >> 16);
            MAT.m_71 = (char)(color >> 24);
            MAT.m_light = 0;
            g_1018f088++;
        } else {
            float amount;
            RD(sides, unsigned int);
            RD(color, unsigned int);
            RD(flags, unsigned int);
            *(unsigned int *)tag = color;
            tag[4] = 0;
            name2[0] = 0;
            name1[0] = 0;
            if (flags & 1) {
                RD(len1, unsigned int);
                RD(map1, unsigned int);
            }
            if (flags & 2) {
                RD(len2, unsigned int);
                RD(map2, unsigned int);
                RD(amount, float);
            }
            if (flags & 1) {
                memcpy(name1, buf + *pos, len1);
                *pos += len1;
                if (len1 > 30)
                    COM_message("Texture name too long: %s", name1);
                COM_TXT_ConvertToSmallCaseString(name1);
                COM_TXT_CutFilenameExtension(name1);
                flags &= ~1;
            }
            if (flags & 2) {
                memcpy(name2, buf + *pos, len2);
                *pos += len2;
                COM_TXT_ConvertToSmallCaseString(name2);
                COM_TXT_CutFilenameExtension(name2);
                flags &= ~2;
            }
            MAT.m_flags = sides;
            strcpy(MAT.m_name, name1);
            MAT.m_40 = -1;
            MAT.m_map1 = map1;
            MAT.m_map2 = map2;
            MAT.m_transp = 0;
            if (tag[0] == '#') {
                switch (tag[1]) {
                case '0':
                    MAT.m_transp = 3;
                    break;
                case '1':
                    MAT.m_transp = 1;
                    break;
                case '2':
                    MAT.m_transp = 4;
                    break;
                case '3':
                    MAT.m_transp = 2;
                    break;
                case '4':
                    MAT.m_transp = 5;
                    break;
                }
            }
            if (name2[0]) {
                MAT.m_tex2 = NewStr(name2);
                strcpy(MAT.m_tex2, name2);
                MAT.m_58 = amount * 100.0f;
            } else
                MAT.m_tex2 = 0;
            MAT.m_48 = -1;
            MAT.m_44 = -1;
            MAT.m_col = color & 0xffff;
            MAT.m_6c = color & 0xffff;
            MAT.m_70 = (char)(color >> 16);
            MAT.m_71 = (char)(color >> 24);
            MAT.m_light = 0;
            g_1018f088++;
            if (g_1018f088 == g_1018c98c->m_n)
                LG(3, "Materials list end");
        }
        break;
    }
    case 0x1000: {
        unsigned int n;
        RD(n, unsigned int);
        if (g_1018c98c) {
            LOG_10008160(&g_1018c98c);
            g_1018c98c = 0;
        }
        g_1018c98c = (s_MatParts *)BES_Alloc(sizeof(s_MatParts));
        g_1018c98c->m_n = n;
        if (n > 0) {
            g_1018c98c->m_part = (s_MatPart *)BES_Alloc(n * sizeof(s_MatPart));
            memset(g_1018c98c->m_part, 0, n * sizeof(s_MatPart));
        } else
            g_1018c98c->m_part = 0;
        g_1018cee4 = g_1018c98c->m_part;
        g_1018f088 = 0;
        parent->m_type = 0;
        break;
    }
    }

    while (*pos < end)
        LOG_10008dc0(node, buf, pos, size);

    switch (label) {
    case 0x30: {
        unsigned int i, fl;
        if (parent->m_pos)
            parent->m_pos->ReleaseIn(0);
        c_POS *p = (c_POS *)BES_Alloc(sizeof(c_POS));
        parent->m_pos = p;
        fl = g_1018f090 ? 2 : 0;
        if (g_1022d620 & 1) {
            p->Init(0, fl);
            parent->m_pos->SetPos(0, 0, 0);
            parent->m_pos->SetRot(0, 0, 0);
            parent->m_pos->SetScale(1.0f, 1.0f, 1.0f);
        } else if (VerIndex(g_1018c974) < VerIndex('7000')) {
            c_Matrix mat;
            p->Init(parent->m_parent->m_pos, fl | 1);
            *parent->m_pos->m_68 = g_10240ea8.m_mat;
            mat = *parent->m_pos->Update();
            c_POS *q = parent->m_pos;
            if (q->m_parent)
                q->m_parent->ReleaseIn(&q->m_flags);
            q->m_parent = 0;
            *parent->m_pos->m_68 = mat;
        } else {
            p->Init(0, fl | 1);
            *parent->m_pos->m_68 = g_10240ea8.m_mat;
        }
        if (g_1018c9bc[0] == '$') {
            BES_CreateShadowObject(parent, parent->m_parent, &g_10240ea8);
        } else if (LOG_10138670(parent->m_name, "^K", 2)) {
            parent->m_type = 11;
            parent->m_data = LOG_10008310(&g_10240ea8, 0, 0);
            parent->m_parent->m_flags |= 0x2000000;
        } else if (LOG_10138670(parent->m_name, "^S", 2)) {
            parent->m_type = 12;
            parent->m_data = LOG_10008310(&g_10240ea8, 0, 1);
            parent->m_parent->m_flags |= 0x2000000;
        } else {
            if (g_1018c9bc[0] == '*')
                parent->m_flags |= 0x80;
            if (g_1018c9bc[0] == '!') {
                parent->m_data = LOG_10034d10(&g_10240ea8);
                parent->m_type = 3;
                parent->M_10005ac0(&g_10240ea8);
            } else {
                c_Matrix info;
                fl = 0;
                if (LOG_10006c50(g_10240ea8.m_prop, &info)) {
                    LOG_100185a0(parent, &info, &g_10240ea8);
                    goto done;
                }
                parent->M_10005ac0(&g_10240ea8);
                parent->m_data = LOG_10007950(&g_10240ea8, &fl, parent);
                if (fl & 0x8000)
                    parent->m_flags |= 0x4000;
                if (fl & 0x10000)
                    parent->m_flags |= 0x20000;
                parent->m_type = 1;
                for (i = 0; i < g_10240ea8.m_n; i++) {
                    s_MatPart *t = g_10240ea8.m_part[i].m_mat;
                    if (t && 0 != (t->m_flags & 4) && ((char)t->m_col != '-' || (char)((unsigned int)t->m_col >> 8) != ' '))
                        break;
                }
                if (i < g_10240ea8.m_n)
                    parent->m_flags |= 0x6000000;
            }
            if (g_1018f090) {
                int num;
                char area = g_1018f090->Find(g_1018c9bc, &num);
                c_Robj *o = (c_Robj *)parent->m_data;
                if (area == 15) {
                    if (o->m_1c) {
                        unsigned int n = o->GetCount(0, 0);
                        for (i = 0; i < n; i++) {
                            s_robjPart inf;
                            inf.m_id = i;
                            o->GetPart(&inf);
                            *inf.m_flags |= 2;
                        }
                    } else
                        COM_message("Object with no vertices: %s", g_1018c9bc);
                } else {
                    if (!g_1018cee8->m_list)
                        g_1018cee8->m_list = LOG_1006a080();
                    g_1018cee8->m_list->AddObj(o, g_1018c9bc, area, num);
                }
            }
        }
done:
        for (i = 0; i < g_10240ea8.m_n; i++) {
            BES_FREE(g_10240ea8.m_part[i].m_tri);
            BES_FREE(g_10240ea8.m_part[i].m_vtx);
        }
        BES_FREE(g_10240ea8.m_part);
        BES_FREE(g_10240ea8.m_prop);
        break;
    }
    case 1:
    case 0x50:
        if (g_10240ea8.m_clip2 != 0) {
            node->m_clip2 = g_10240ea8.m_clip2;
            g_10240ea8.m_clip2 = 0;
        }
        BES_FREE(g_10240ea8.m_prop);
        if (!node->m_data && LOG_10138670(node->m_name, "^K", 2)) {
            node->m_data = LOG_10008310(0, node, 0);
            node->m_type = 11;
            node->m_parent->m_flags |= 0x2000000;
        }
        if (LOG_10138670(node->m_name, "^SK", 3)) {
            node->m_data = LOG_10008310(0, node, 2);
            node->m_type = 12;
            node->m_parent->m_flags |= 0x2000000;
        }
        if (!node->m_data && LOG_10138670(node->m_name, "^S", 2)) {
            node->m_data = LOG_10008310(0, node, 1);
            node->m_type = 12;
            node->m_parent->m_flags |= 0x2000000;
        }
        break;
    }
    if (node) {
        if (node->m_flags & 0x4000)
            node->m_84 = NewWobble(node, g_1018c990, g_1018c994);
        if (node->m_flags & 0x20000)
            node->m_84 = NewGrow(node);
    }
    return node;
}

// logs.dll: loading of .bes models: file header, vertex conversion and the objects made from meshes.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../c_vector3.h"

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

class c_partNames;
struct s_NodBox { int _00[3]; float m_c; };

void NET_Trace(...); // 0x100e8a60
void COM_TXT_CutFilenameExtension(char *s); // 0x101384c0
void COM_INFW_SetText(char *fmt, ...); // 0x10138850
int BF_FileExist(char *name); // 0x1001c750
void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
void BF_FileClose(void *f); // 0x1001a2c0
int SCR_LoadScript(char *name); // 0x10129210
void LOG_10007010(s_NOD *n); // 0x10007010
void LOG_10007130(s_NOD *n); // 0x10007130
void LOG_100072c0(); // 0x100072c0
void LOG_10008160(s_MatParts **p); // 0x10008160
void LOG_100121b0(s_NOD *n); // 0x100121b0
s_NOD *LOG_10008dc0(s_NOD *parent, char *buf, unsigned int *pos, unsigned int size); // 0x10008dc0

extern unsigned int g_1018c970;
extern int g_1018c974;
extern s_MatParts *g_1018c98c;
extern class c_ISKE *g_1018cee8;
#define g_1018cee8 (*(void **)&g_1018cee8)
extern void *g_1018ceec;
#define g_1018ceec (*(s_sphere **)&g_1018ceec)
extern c_partNames *g_1018f090;
extern unsigned long g_1022d620;
extern int g_101730e0[6];
extern unsigned int g_1017ed3c[12][3];

inline int VerIndex(int v)
{
    int i;
    for (i = 0; i < 6; i++)
        if (v == g_101730e0[i])
            break;
    return i;
}

// FUNCTION: LOGS 0x1000c6c0
s_NOD *BES_Load(char *name, unsigned long flags, void *arg)
{
    char file[256];
    char scr[256];
    unsigned int i;
    g_1022d620 = flags;
    g_1018cee8 = 0;
    NET_Trace(name, 0);
    strcpy(file, name);
    if (flags & 0x400) {
        COM_TXT_CutFilenameExtension(file);
        strcat(file, "&.bes");
        if (!BF_FileExist(file))
            strcpy(file, name);
    }
    g_1018f090 = (flags & 0x10) ? (c_partNames *)arg : 0;
    LG(13, "Reading BES : %s", file);
    void *f = BF_FileOpen(file, 0);
    if (f) {
        int trace = flags & 4;
        if (trace)
            NET_Trace();
        COM_INFW_SetText("Loading : %s", file);
        unsigned int size, pos;
        int ver;
        int info = flags & 0x80;
        if (info) {
            pos = (unsigned int)BF_FileSize(f);
            size = pos >= 0x3010 ? 0x3010 : pos;
        } else
            size = (unsigned int)BF_FileSize(f);
        char *buf = (char *)BES_Alloc(size);
        BF_FileRead(f, buf, size);
        BF_FileClose(f);
        if (*(int *)buf != 0x534542) {
            LG(11, "Wrong BES format");
            BES_FREE(buf);
            goto fail;
        }
        ver = *(int *)(buf + 4);
        for (i = 0; i < 6; i++)
            if (ver == g_101730e0[i])
                break;
        if (i == 6) {
            if (!info) {
                LG(10, "Wrong version of BES format %0x", ver);
                COM_message("Wrong version of BES format");
            }
            BES_FREE(buf);
            goto fail;
        }
        g_1018c974 = ver;
        if (info) {
            if (VerIndex(g_1018c974) >= VerIndex('6000')) {
                memcpy(arg, buf + 0x10, 0x3000);
                BES_FREE(buf);
                if (trace)
                    NET_Trace();
                return (s_NOD *)1;
            }
            BES_FREE(buf);
fail:
            if (trace)
                NET_Trace();
            return 0;
        }
        if (VerIndex(g_1018c974) < VerIndex('8000'))
            LG(2, "Old no-optimized BES format: %s", file);
        for (i = 0; i < 6; i++) {
            if (g_101730e0[i] == '6000') {
                pos = 0x3010;
                break;
            }
            if (g_101730e0[i] == g_1018c974) {
                pos = 0x10;
                break;
            }
        }
        g_1018c970 = 0;
        s_NOD *n = LOG_10008dc0(0, buf, &pos, size);
        if (g_1018c98c) {
            LOG_10008160(&g_1018c98c);
            g_1018c98c = 0;
        }
        if (g_1018c970)
            COM_message("BES_Load(): BES_LoadNODs==%d", g_1018c970);
        if (g_1018f090)
            LOG_100121b0(n);
        LOG_100072c0();
        LOG_10007010(n);
        LOG_10007130(n);
        BES_FREE(buf);
        if (flags & 0x200) {
            strcpy(scr, file);
            COM_TXT_CutFilenameExtension(scr);
            strcat(scr, ".scr");
            if (BF_FileExist(scr))
                n->m_script = SCR_LoadScript(scr);
        }
        if (trace)
            NET_Trace();
        return n;
    }
    return 0;
}

class c_RenDev {
public:
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f) V4(g) V4(h) V4(i)
    virtual void v90();
    virtual unsigned int GetMaxMatrix(); // +0x94
};

extern c_RenDev *g_1036f8a0;

inline unsigned int FvfSize(unsigned int fvf)
{
    unsigned int n = 0;
    switch (fvf & 0xe) {
    case 2:
        n = 12;
        break;
    case 4:
        n = 16;
        break;
    case 6:
        n = 16;
        break;
    case 8:
        n = 20;
        break;
    case 10:
        n = 24;
        break;
    case 12:
        n = 28;
        break;
    case 14:
        n = 32;
        break;
    }
    if (fvf & 0x10)
        n += 12;
    if (fvf & 0x40)
        n += 4;
    if (fvf & 0x80)
        n += 4;
    return n + ((fvf >> 5) & 0x78);
}

// FUNCTION: LOGS 0x10008b20
int LOG_10008b20(s_MeshPart *p, char *src)
{
    int size = p->m_nVtx * p->m_stride;
    if ((p->m_fvf & 0x1000) && g_1036f8a0->GetMaxMatrix() < 0x40) {
        // no matrix palette on this card: drop the blending weights
        unsigned int tex = (p->m_fvf >> 5) & 0x78;
        unsigned int skip = 0;
        switch (p->m_fvf & 0xe) {
        case 6:
            skip = 4;
            break;
        case 8:
            skip = 8;
            break;
        case 10:
            skip = 12;
            break;
        case 12:
            skip = 16;
            break;
        case 14:
            skip = 20;
            break;
        }
        unsigned int fvf = (p->m_fvf & ~0x100c) | 2;
        unsigned int stride = FvfSize(fvf);
        char *dst = p->m_vtx = (char *)BES_Alloc(p->m_nVtx * stride);
        for (unsigned int i = 0; i < p->m_nVtx; i++) {
            *(c_Vector3 *)dst = *(c_Vector3 *)src;
            char *s = src + skip + 12;
            char *d = dst + 12;
            if (fvf & 0x10) {
                *(c_Vector3 *)d = *(c_Vector3 *)s;
                s += 12;
                d += 12;
            }
            if (fvf & 0x40) {
                *(int *)d = *(int *)s;
                s += 4;
                d += 4;
            }
            if (fvf & 0x80) {
                *(int *)d = *(int *)s;
                s += 4;
                d += 4;
            }
            if (tex)
                memcpy(d, s, tex);
            src += p->m_stride;
            dst += stride;
        }
        p->m_fvf = fvf;
        p->m_stride = stride;
        return size;
    }
    p->m_vtx = (char *)BES_Alloc(p->m_nVtx * p->m_stride);
    memcpy(p->m_vtx, src, p->m_nVtx * p->m_stride);
    return size;
}

inline c_Vector3 MatVec(c_Matrix *m, const c_Vector3 &v)
{
    float w = 1.0f / (m->m[3] * v.x + m->m[7] * v.y + m->m[11] * v.z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v.x + m->m[4] * v.y + m->m[8] * v.z + m->m[12]) * w;
    r.y = (m->m[1] * v.x + m->m[5] * v.y + m->m[9] * v.z + m->m[13]) * w;
    r.z = (m->m[2] * v.x + m->m[6] * v.y + m->m[10] * v.z + m->m[14]) * w;
    return r;
}

struct s_ShadowFace {
    c_Vector3 m_v[3];           // +0x00
    int _24[10];
};

class c_ShadowObj {
public:
    unsigned long m_flags;      // +0x00
    c_POS *m_pos;               // +0x04
    unsigned int m_n;           // +0x08
    s_ShadowFace *m_face;       // +0x0c
    s_ShadowFace *m_10;         // +0x10

    void M_10017ff0(); // 0x10017ff0
};

#define MESH_VTX(p, i) (*(c_Vector3 *)(v + (p)->m_tri[i] * (p)->m_stride))

// STUB: LOGS 0x100181c0 x87 load order in matrix * vector
void BES_CreateShadowObject(s_NOD *n, s_NOD *parent, s_Mesh *m)
{
    unsigned int i, j;
    n->m_type = 0;
    if (parent->m_84) {
        COM_message("BES_CreateShadowObject() failed - data2 already used");
        return;
    }
    c_ShadowObj *s = (c_ShadowObj *)BES_Alloc(sizeof(c_ShadowObj));
    parent->m_84 = s;
    memset(s, 0, sizeof(c_ShadowObj));
    parent->m_flags |= 0x40000;
    s->m_pos = parent->m_pos;
    s->m_pos->AddRef(&s->m_flags);
    for (i = 0; i < m->m_n; i++)
        s->m_n += m->m_part[i].m_nTri;
    s->m_face = (s_ShadowFace *)BES_Alloc(s->m_n * sizeof(s_ShadowFace));
    s->m_10 = (s_ShadowFace *)BES_Alloc(s->m_n * sizeof(s_ShadowFace));
    s->m_n = 0;
    for (i = 0; i < m->m_n; i++) {
        s_MeshPart *p = &m->m_part[i];
        char *v = p->m_vtx;
        for (j = 0; j < p->m_nTri; j++) {
            s->m_face[s->m_n].m_v[0] = MatVec(n->m_pos->m_68, MESH_VTX(p, j * 3));
            s->m_face[s->m_n].m_v[1] = MatVec(n->m_pos->m_68, MESH_VTX(p, j * 3 + 2));
            s->m_face[s->m_n].m_v[2] = MatVec(n->m_pos->m_68, MESH_VTX(p, j * 3 + 1));
            s->m_n++;
        }
    }
    s->M_10017ff0();
}

struct s_VtxCol {
    c_Vector3 m_v;              // +0x00
    unsigned long m_col;        // +0x0c
};

struct s_DoCol {
    int m_0;                    // +0x00
    int m_refs;                 // +0x04
    unsigned int m_n;           // +0x08
    c_Vector3 *m_v;             // +0x0c
    unsigned long *m_mat;       // +0x10
    float m_r;                  // +0x14
    s_VtxCol *m_dbg;            // +0x18
};

unsigned long COM_I3DMaterialGetColMatSflags(s_MatPart *m); // 0x1003be50

// STUB: LOGS 0x10008310 stack slot order
s_DoCol *LOG_10008310(s_Mesh *m, s_NOD *n, int type)
{
    unsigned int i, j, k;
    s_DoCol *d = (s_DoCol *)BES_Alloc(sizeof(s_DoCol));
    memset(d, 0, sizeof(s_DoCol));
    d->m_refs = 1;
    if (m) {
        for (i = 0; i < m->m_n; i++)
            d->m_n += m->m_part[i].m_nTri;
        d->m_v = (c_Vector3 *)BES_Alloc(d->m_n * 3 * sizeof(c_Vector3));
        d->m_mat = (unsigned long *)BES_Alloc(d->m_n * 4);
        unsigned int nv = 0, nt = 0, base = 0;
        for (i = 0; i < m->m_n; i++) {
            s_MeshPart *p = &m->m_part[i];
            char *v = p->m_vtx;
            unsigned long mat = COM_I3DMaterialGetColMatSflags(p->m_mat);
            for (j = 0; j < p->m_nTri; j++) {
                d->m_mat[base + j] = mat;
                nt++;
                for (k = 0; k < 3; k++)
                    d->m_v[nv++] = MESH_VTX(p, j * 3 + k);
            }
            base += p->m_nTri;
        }
        if (nv != d->m_n * 3)
            COM_message("Kurva draty!");
    } else if (n) {
        if (n->m_type == 6) {
            float r = n->m_60 * 0.5f;
            if (type == 1) {
                // box from the size of the node
                c_Vector3 p[8];
                p[0].x = -r;
                p[0].y = -r;
                p[1].x = r;
                p[1].y = -r;
                p[2].x = r;
                p[2].y = r;
                p[3].x = -r;
                p[3].y = r;
                for (i = 0; i < 4; i++) {
                    p[i + 4] = p[i];
                    p[i].z = -r;
                    p[i + 4].z = r;
                }
                d->m_n = 12;
                d->m_v = (c_Vector3 *)BES_Alloc(d->m_n * 3 * sizeof(c_Vector3));
                for (i = 0; i < 12; i++)
                    for (j = 0; j < 3; j++)
                        d->m_v[i * 3 + j] = p[g_1017ed3c[i][j]];
            } else
                d->m_r = r;
        } else
            COM_message("BES_CreateDoCol, error 1");
    }
    if (d->m_n) {
        d->m_dbg = (s_VtxCol *)BES_Alloc(d->m_n * 3 * sizeof(s_VtxCol));
        unsigned long col = type ? 0x7700ff44 : 0x77ff0044;
        for (i = 0; i < d->m_n * 3; i++) {
            d->m_dbg[i].m_v = d->m_v[i];
            d->m_dbg[i].m_col = col;
        }
    }
    return d;
}

struct _collision_design_template {
    int m_0;                    // +0x00
    unsigned short *m_idx;      // +0x04
    c_Vector3 *m_v;             // +0x08
    int m_refs;                 // +0x0c
};

_collision_design_template *COM_SPO_AllocCollisionDesignTemplate(unsigned short nIdx, unsigned short nVtx); // 0x100fe390

// what the text of a sector, portal or occluder object says
struct s_SecInfo {
    int m_type;                 // +0x00  1 sector, 2 portal, 3 other
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    float m_c;                  // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    char m_18, m_19, m_1a;      // +0x18
};

struct s_SecSpec {
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    _collision_design_template *m_tmpl; // +0x08
};

struct s_SecPortal {
    int m_0, m_4, m_8;          // +0x00
    float m_c;                  // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    char m_18, m_19, m_1a;      // +0x18
    int m_1c;                   // +0x1c
    _collision_design_template *m_tmpl; // +0x20
};

struct s_SecSector {
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    _collision_design_template *m_tmpl; // +0x0c
};

inline void MakeTemplate(_collision_design_template *&t, s_Mesh *m)
{
    unsigned int i, j;
    unsigned int nt = 0, nv = 0;
    for (i = 0; i < m->m_n; i++) {
        nt += (unsigned short)m->m_part[i].m_nTri;
        nv += (unsigned short)m->m_part[i].m_nVtx;
    }
    t = COM_SPO_AllocCollisionDesignTemplate((unsigned short)(nt * 3), (unsigned short)nv);
    t->m_refs++;
    unsigned short ii = 0, iv = 0;
    for (i = 0; i < m->m_n; i++) {
        for (j = 0; j < m->m_part[i].m_nTri * 3; j++)
            t->m_idx[ii++] = (unsigned short)m->m_part[i].m_tri[j];
        char *v = m->m_part[i].m_vtx;
        for (j = 0; j < m->m_part[i].m_nVtx; j++, v += m->m_part[i].m_stride) {
            t->m_v[iv] = *(c_Vector3 *)v;
            iv++;
        }
    }
}

// FUNCTION: LOGS 0x100185a0
void COM_BES_SectoredSceneObjectCreate(s_NOD *n, s_SecInfo *p, s_Mesh *m)
{
    unsigned int i, j, nt, nv;
    unsigned short ii, iv;
    char *v;

    n->m_data = 0;
    switch (p->m_type) {
    default:
        COM_message("COM_BES_SectoredSceneObjectCreate() - unknown BES type");
        LG(1, "COM_BES_SectoredSceneObjectCreate() - unknown BES type");
        break;
    case 3: {
        s_SecSpec *s = (s_SecSpec *)BES_Alloc(sizeof(s_SecSpec));
        s->m_4 = p->m_4;
        s->m_0 = 0;
        nt = 0;
        nv = 0;
        for (i = 0; i < m->m_n; i++) {
            nt += (unsigned short)m->m_part[i].m_nTri;
            nv += (unsigned short)m->m_part[i].m_nVtx;
        }
        s->m_tmpl = COM_SPO_AllocCollisionDesignTemplate((unsigned short)(nt * 3), (unsigned short)nv);
        s->m_tmpl->m_refs++;
        ii = 0;
        iv = 0;
        for (i = 0; i < m->m_n; i++) {
            for (j = 0; j < m->m_part[i].m_nTri * 3; j++)
                s->m_tmpl->m_idx[ii++] = (unsigned short)m->m_part[i].m_tri[j];
            v = m->m_part[i].m_vtx;
            for (j = 0; j < m->m_part[i].m_nVtx; j++, v += m->m_part[i].m_stride) {
                s->m_tmpl->m_v[iv] = *(c_Vector3 *)v;
                iv++;
            }
        }
        n->m_type = 15;
        n->m_data = s;
        n->M_10005ac0(m);
        break;
    }
    case 2: {
        s_SecPortal *s = (s_SecPortal *)BES_Alloc(sizeof(s_SecPortal));
        s->m_c = p->m_c;
        s->m_10 = p->m_10 < p->m_c ? p->m_10 : p->m_c;
        s->m_14 = p->m_14 < p->m_c ? p->m_14 : p->m_c;
        s->m_18 = p->m_18;
        s->m_19 = p->m_19;
        s->m_1a = p->m_1a;
        s->m_0 = 0;
        s->m_4 = 0;
        s->m_8 = 0;
        s->m_1c = 3;
        nt = 0;
        nv = 0;
        for (i = 0; i < m->m_n; i++) {
            nt += (unsigned short)m->m_part[i].m_nTri;
            nv += (unsigned short)m->m_part[i].m_nVtx;
        }
        s->m_tmpl = COM_SPO_AllocCollisionDesignTemplate((unsigned short)(nt * 3), (unsigned short)nv);
        s->m_tmpl->m_refs++;
        ii = 0;
        iv = 0;
        for (i = 0; i < m->m_n; i++) {
            for (j = 0; j < m->m_part[i].m_nTri * 3; j++)
                s->m_tmpl->m_idx[ii++] = (unsigned short)m->m_part[i].m_tri[j];
            v = m->m_part[i].m_vtx;
            for (j = 0; j < m->m_part[i].m_nVtx; j++, v += m->m_part[i].m_stride) {
                s->m_tmpl->m_v[iv] = *(c_Vector3 *)v;
                iv++;
            }
        }
        n->m_type = 14;
        n->m_data = s;
        n->M_10005ac0(m);
        break;
    }
    case 1: {
        s_SecSector *s = (s_SecSector *)BES_Alloc(sizeof(s_SecSector));
        s->m_4 = p->m_8;
        s->m_8 = p->m_4;
        s->m_0 = 0;
        nt = 0;
        nv = 0;
        for (i = 0; i < m->m_n; i++) {
            nt += (unsigned short)m->m_part[i].m_nTri;
            nv += (unsigned short)m->m_part[i].m_nVtx;
        }
        s->m_tmpl = COM_SPO_AllocCollisionDesignTemplate((unsigned short)(nt * 3), (unsigned short)nv);
        s->m_tmpl->m_refs++;
        ii = 0;
        iv = 0;
        for (i = 0; i < m->m_n; i++) {
            for (j = 0; j < m->m_part[i].m_nTri * 3; j++)
                s->m_tmpl->m_idx[ii++] = (unsigned short)m->m_part[i].m_tri[j];
            v = m->m_part[i].m_vtx;
            for (j = 0; j < m->m_part[i].m_nVtx; j++, v += m->m_part[i].m_stride) {
                s->m_tmpl->m_v[iv] = *(c_Vector3 *)v;
                iv++;
            }
        }
        n->m_type = 13;
        n->m_data = s;
        n->M_10005ac0(m);
        break;
    }
    }
}

// bounding sphere of a render object
struct s_ObjSphere {
    c_Vector3 m_v;              // +0x00  local centre
    c_Vector3 m_w;              // +0x0c  world centre
    float m_r;                  // +0x18
    c_POS *m_pos;               // +0x1c
    unsigned long m_flags;      // +0x20

    void Update()
    {
        if ((m_flags & 4) || (m_pos->m_flags & 4) || (m_pos->m_parent && m_pos->m_parent->IsFlag4())) {
            m_flags &= ~4;
            m_w = ToWorld(m_v, m_pos);
        }
    }

    static c_Vector3 ToWorld(const c_Vector3 &v, c_POS *p)
    {
        p->GetMatrix();
        c_Matrix *m = &p->m_mat;
        if (!m)
            return v;
        return MatVec(m, v);
    }
};

struct s_BoundObj {
    int _00;
    unsigned long m_flags;      // +0x04
    int _08;
    s_ObjSphere *m_sph;         // +0x0c
};

void Calculate_BSphere_spheres(s_sphere *s, unsigned long n, unsigned long iter, s_sphere *out); // 0x10027690

inline c_Vector3 &SphPos(s_ObjSphere *s) { s->Update(); return s->m_w; }
inline float SphR(s_ObjSphere *s) { return s->m_pos->MaxScale() * s->m_r; }

// STUB: LOGS 0x10016090 registers of the zero and one constants
int BES_NOD_CreateStaticBounds(s_NOD *n)
{
    unsigned int i, cnt;
    int ok = 1;
    if (n->m_type == 1 && n->m_data && (((s_BoundObj *)n->m_data)->m_flags & 8) && (!n->m_88 || n->m_88->m_c > 0))
        return 0;
    for (i = 0; i < n->m_nChild; i++)
        if (!BES_NOD_CreateStaticBounds(n->m_child[i]))
            ok = 0;
    if (ok && n->m_type == 1) {
        s_BoundObj *o = (s_BoundObj *)n->m_data;
        if (!o)
            ok = 0;
        else {
            ok = 1;
            if ((o->m_flags & 8) && (!n->m_88 || n->m_88->m_c > 0))
                ok = 0;
            else {
                g_1018ceec[0].m_pos = SphPos(o->m_sph);
                g_1018ceec[0].m_r = SphR(o->m_sph);
                cnt = 1;
            }
        }
    } else
        cnt = 0;
    BES_FREE(n->m_bounds);
    if (ok) {
        for (i = 0; i < n->m_nChild; i++) {
            if (n->m_child[i]->m_bounds) {
                g_1018ceec[cnt] = *n->m_child[i]->m_bounds;
                cnt++;
                if (cnt == 0x4000) {
                    LG(3, "BES_NOD_CreateStaticBounds() failed");
                    break;
                }
            }
        }
        if (cnt > 0) {
            n->m_bounds = (s_sphere *)BES_Alloc(sizeof(s_sphere));
            Calculate_BSphere_spheres(g_1018ceec, cnt, 10, n->m_bounds);
        }
    }
    return ok;
}

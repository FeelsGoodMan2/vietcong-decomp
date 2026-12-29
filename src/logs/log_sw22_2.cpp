// logs.dll: particle effects (PTC_*), effects attached to nodes (COM_PtcExt_*) and lens flares (COM_FLR_*).
#include <windows.h>
#include <stdio.h>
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

    void SetPos(c_Vector3 v) { m_move->m_pos = v; m_flags |= 4; }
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

inline void POS_Release(c_POS *t)
{
    if (--t->m_refs == 0) {
        if (t->m_parent)
            t->m_parent->Release(&t->m_flags);
        BES_FREE(t->m_link);
        BES_FREE(t->m_68);
        BES_FREE(t->m_move);
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
}

inline void POS_AddRef(c_POS *p, unsigned long *link)
{
    if (link) {
        unsigned int n = p->m_nLink++;
        unsigned long **a = (unsigned long **)HeapAlloc(g_110cb9f0, 0, p->m_nLink * 4);
        if (p->m_link) {
            memcpy(a, p->m_link, n * 4);
            BES_FREE(p->m_link);
        }
        p->m_link = a;
        a[n] = link;
    }
    p->m_refs++;
}

inline void POS_Init(c_POS *p)
{
    memset(p, 0, sizeof(c_POS));
    p->m_parent = 0;
    p->m_refs = 1;
    p->m_nLink = 0;
    p->m_link = 0;
    p->m_move = 0;
    p->m_flags = 0;
    p->m_68 = 0;
    p->m_move = (s_POS_move *)BES_Alloc(sizeof(s_POS_move));
    memset(p->m_move, 0, sizeof(s_POS_move));
    p->m_move->m_scale.z = 1.0f;
    p->m_move->m_scale.y = 1.0f;
    p->m_move->m_scale.x = 1.0f;
    memset(&p->m_mat, 0, 64);
    p->m_mat.m[0] = 1.0f;
    p->m_mat.m[5] = 1.0f;
    p->m_mat.m[10] = 1.0f;
    p->m_mat.m[15] = 1.0f;
    p->m_flags |= 0xc;
}

struct s_PtcSpr {
    int _00[3];
    float m_t0;                 // +0x0c
    float m_t1;                 // +0x10
    float m_rate;               // +0x14
    int _18;
    float m_life;               // +0x1c
    int _20[21];
    void *m_74;                 // +0x74
};

struct s_PtcDef {
    int _00[3];
    uint m_n;                   // +0x0c
    s_PtcSpr *m_spr;            // +0x10
    float m_repeat;             // +0x14
    int _18;
    float m_radius;             // +0x1c
    float m_maxDist;            // +0x20
    int m_noVis;                // +0x24
    ulong m_sound;              // +0x28
    float m_2c;                 // +0x2c
};

struct s_EFF {
    ulong m_type;               // +0x00
    c_POS *m_pos;               // +0x04
    c_Vector3 m_vec;            // +0x08
    float m_scale;              // +0x14
    float m_18;                 // +0x18
    int m_1c;                   // +0x1c
    void **m_part;              // +0x20
    int *m_nPart;               // +0x24
    int *m_28;                  // +0x28
    void *m_sector;             // +0x2c
};

struct s_PtcAnim {
    void *m_data;               // +0x00
    int _04[6];
};

struct s_PtcExt {
    s_NOD *m_nod;               // +0x00
    c_Vector3 m_vec;            // +0x04
    float m_time;               // +0x10
    float m_repeat;             // +0x14
    float m_a;                  // +0x18
    float m_b;                  // +0x1c
    float m_wait;               // +0x20
    ulong m_type;               // +0x24
    int m_attach;               // +0x28
};

struct s_FlareType {
    uint m_tex;                 // +0x00
    float m_04;                 // +0x04
    float m_08;                 // +0x08
    float m_0c;                 // +0x0c
    float m_10;                 // +0x10
    ulong m_color;              // +0x14
    float m_18;                 // +0x18
    float m_1c;                 // +0x1c
};

struct s_COM_Flare {
    c_POS *m_pos;               // +0x00
    c_Vector3 m_vec;            // +0x04
    s_FlareType *m_type;        // +0x10
    ulong m_color;              // +0x14
    float m_18;                 // +0x18
    float m_1c;                 // +0x1c
    float m_time;               // +0x20
};

class c_RenDev {
public:
#define V8(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7();
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11)
    virtual void w0(); virtual void w1(); virtual void w2(); virtual void w3(); virtual void w4();
    virtual void *TexLoad(char *name, int a, int b);    // +0x194
    virtual void *TexCreate(char *name, int a);         // +0x198
    virtual void TexRelease(void *t);                   // +0x19c
};

extern c_RenDev *g_1036f8a0;
extern s_PtcAnim g_10f9b790[200];
extern s_EFF g_10f9cd70[512];
extern s_PtcExt g_10fa2d70[64];
extern void *g_10fa3880[20];
extern int g_10fa3878;
extern uint g_10fa38d4;
extern s_FlareType g_10fa38d8[32];
extern s_PtcDef g_10fa3ce0[200];
extern void *g_10fa6260[8];
extern uint g_10fa6280;
extern s_COM_Flare *g_10f9b690[64];

void LG(unsigned long lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
int BF_FileExist(char *name); // 0x1001c750
int LOG_100dd760(char *name); // 0x100dd760
void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m); // 0x10012b80
void *INI_read_file(const char *file, char *sect, const char *fmt, ulong *n, int a); // 0x10068880
void INI_release(void *p); // 0x10068950
s_EFF *PTC_Create(ulong k, c_POS *p, float a, float b); // 0x100df2c0
s_EFF *PTC_Create_Static(ulong k, float x, float y, float z, float a, float b); // 0x100df020

// FUNCTION: LOGS 0x100debd0
void LOG_100debd0(s_EFF *e)
{
    s_PtcDef *d = &g_10fa3ce0[e->m_type];
    for (uint i = 0; i < d->m_n; i++)
        BES_FREE(e->m_part[i]);
    BES_FREE(e->m_part);
    BES_FREE(e->m_28);
    BES_FREE(e->m_nPart);
    if (e->m_pos)
        POS_Release(e->m_pos);
    e->m_type = 0;
}

inline int PTC_ReleaseIn(int all)
{
    for (uint i = 0; i < 512; i++)
        if (g_10f9cd70[i].m_type)
            LOG_100debd0(&g_10f9cd70[i]);
    if (all) {
        LG(3, "PTC_Release");
        for (uint t = 0; t < 20; t++)
            if (g_10fa3880[t])
                g_1036f8a0->TexRelease(g_10fa3880[t]);
        memset(g_10fa3880, 0, sizeof(void *) * 20);
        for (uint a = 0; a < 200; a++)
            BES_FREE(g_10f9b790[a].m_data);
        for (uint k = 0; k < 200; k++) {
            s_PtcDef *d = &g_10fa3ce0[k];
            if (d->m_n) {
                for (uint j = 0; j < d->m_n; j++)
                    BES_FREE(d->m_spr[j].m_74);
                BES_FREE(d->m_spr);
                d->m_n = 0;
                d->m_sound = 0;
            }
        }
        memset(g_10fa3ce0, 0, sizeof(s_PtcDef) * 200);
        LG(3, "PTC_Release end");
    }
    return 1;
}

// FUNCTION: LOGS 0x100decf0
int PTC_Release(int all)
{
    return PTC_ReleaseIn(all);
}

static __forceinline int PTC_ReleaseIn_1(int all)
{
    for (uint i = 0; i < 512; i++)
        if (g_10f9cd70[i].m_type)
            LOG_100debd0(&g_10f9cd70[i]);
    if (all) {
        LG(3, "PTC_Release");
        for (uint t = 0; t < 20; t++)
            if (g_10fa3880[t])
                g_1036f8a0->TexRelease(g_10fa3880[t]);
        memset(g_10fa3880, 0, sizeof(void *) * 20);
        for (uint a = 0; a < 200; a++)
            BES_FREE(g_10f9b790[a].m_data);
        for (uint k = 0; k < 200; k++) {
            s_PtcDef *d = &g_10fa3ce0[k];
            if (d->m_n) {
                s_PtcSpr *&spr = d->m_spr;
                for (uint j = 0; j < d->m_n; j++)
                    BES_FREE(spr[j].m_74);
                BES_FREE(d->m_spr);
                d->m_n = 0;
                d->m_sound = 0;
            }
        }
        memset(g_10fa3ce0, 0, sizeof(s_PtcDef) * 200);
        LG(3, "PTC_Release end");
    }
    return 1;
}

// FUNCTION: LOGS 0x100dee30
int PTC_Init()
{
    char name[252];
    PTC_ReleaseIn_1(1);
    LG(3, "PTC_Init");
    if (LOG_100dd760("ini\\ptc.txt"))
        COM_message("Compiling file 'ini\\ptc.txt' errors: %d", g_10fa3878);
    for (uint i = 0; i < 20; i++) {
        sprintf(name, "G\\Textures\\ptc\\ptc_%d.dds", i);
        if (!BF_FileExist(name))
            sprintf(name, "G\\Textures\\ptc\\ptc_%d.tga", i);
        if (BF_FileExist(name))
            g_10fa3880[i] = g_1036f8a0->TexLoad(name, 4, 0);
        else
            g_10fa3880[i] = 0;
    }
    LG(3, "PTC_Init end");
    return 1;
}

// FUNCTION: LOGS 0x100df290
s_EFF *PTC_Create_Static(ulong k, c_Vector3 *v, float a, float b)
{
    return PTC_Create_Static(k, v->x, v->y, v->z, a, b);
}

// FUNCTION: LOGS 0x100df570
s_EFF *PTC_Create_Static(ulong k, c_POS *pos, float a, float b)
{
    c_POS *p = (c_POS *)BES_Alloc(sizeof(c_POS));
    POS_Init(p);
    c_Matrix m;
    pos->GetMatrix(&m);
    BES_POS_FillMoveFromMatrix(p, &pos->m_mat);
    s_EFF *e = PTC_Create(k, p, a, b);
    POS_Release(p);
    return e;
}

// FUNCTION: LOGS 0x100df6b0
s_EFF *PTC_Create_RotatedZ(ulong k, c_Vector3 *v, float rz, float a, float b)
{
    c_POS *p = (c_POS *)BES_Alloc(sizeof(c_POS));
    POS_Init(p);
    p->SetPos(*v);
    p->SetRotZ(rz);
    s_EFF *e = PTC_Create(k, p, a, b);
    POS_Release(p);
    return e;
}

// FUNCTION: LOGS 0x100e0140
ulong PTC_GetSound(ulong k)
{
    return g_10fa3ce0[k].m_sound;
}

inline float PtcRepeat(ulong k)
{
    return g_10fa3ce0[k].m_repeat;
}

// FUNCTION: LOGS 0x100e0160
float PTC_GetRepeat(ulong k)
{
    return g_10fa3ce0[k].m_repeat;
}

// FUNCTION: LOGS 0x100e0180
void COM_Create_PtcExt(ulong k, s_NOD *nod, float time, float repeat, float a, float b, int attach, c_Vector3 *v)
{
    uint n = g_10fa38d4;
    if (n == 64) {
        LG(1, "COM_Create_PtcExt() failed");
        return;
    }
    g_10fa2d70[n].m_type = k;
    if (repeat > 0)
        g_10fa2d70[n].m_repeat = repeat;
    else
        g_10fa2d70[n].m_repeat = PtcRepeat(k);
    g_10fa2d70[n].m_nod = nod;
    if (v)
        g_10fa2d70[n].m_vec = *v;
    g_10fa2d70[n].m_time = time;
    g_10fa2d70[n].m_wait = 0;
    g_10fa2d70[n].m_a = a;
    g_10fa2d70[n].m_b = b;
    g_10fa2d70[n].m_attach = attach;
    if (g_10fa2d70[n].m_nod)
        g_10fa2d70[n].m_nod->m_flags |= 0x10000;
    g_10fa38d4++;
}

inline void PtcExt_Clear(s_PtcExt *e)
{
    s_NOD *n = e->m_nod;
    if (n) {
        n->m_flags &= ~0x10000;
        e->m_nod = 0;
    }
}

// FUNCTION: LOGS 0x100e0260
void LOG_100e0260(s_NOD *nod)
{
    int found = 0;
    for (uint i = 0; i < g_10fa38d4; i++) {
        if (g_10fa2d70[i].m_nod == nod) {
            PtcExt_Clear(&g_10fa2d70[i]);
            g_10fa2d70[i] = g_10fa2d70[--g_10fa38d4];
            i--;
            found = 1;
        }
    }
    nod->m_flags &= ~0x10000;
    if (!found)
        COM_message("COM_PtcExt_Remove() failed");
}

inline s_EFF *PTC_StaticIn(ulong k, c_Vector3 *v, float a, float b)
{
    return PTC_Create_Static(k, v->x, v->y, v->z, a, b);
}

inline s_EFF *PTC_StaticIn(ulong k, c_POS *pos, float a, float b)
{
    c_POS *p = (c_POS *)BES_Alloc(sizeof(c_POS));
    p->Init(0, 0);
    c_Matrix m;
    pos->GetMatrix(&m);
    BES_POS_FillMoveFromMatrix(p, &pos->m_mat);
    s_EFF *e = PTC_Create(k, p, a, b);
    POS_Release(p);
    return e;
}

inline void PtcExt_Unmark(s_NOD *n)
{
    for (uint j = 0; j < g_10fa38d4; j++)
        if (g_10fa2d70[j].m_nod == n)
            break;
    if (j == g_10fa38d4)
        n->m_flags &= ~0x10000;
}

static __forceinline void PtcExt_RemoveAt(uint &i)
{
    s_NOD *n = g_10fa2d70[i].m_nod;
    PtcExt_Clear(&g_10fa2d70[i]);
    g_10fa2d70[i] = g_10fa2d70[--g_10fa38d4];
    i--;
    if (n)
        PtcExt_Unmark(n);
}

// FUNCTION: LOGS 0x100e02f0
void COM_PtcExt_DoTick(float dt)
{
    for (uint i = 0; i < g_10fa38d4; i++) {
        s_PtcExt *e = &g_10fa2d70[i];
        e->m_wait -= dt;
        if (e->m_wait <= 0) {
            e->m_wait += e->m_repeat;
            if (e->m_nod) {
                if (e->m_attach)
                    PTC_Create(e->m_type, e->m_nod->m_pos, e->m_a, e->m_b);
                else
                    PTC_StaticIn(e->m_type, e->m_nod->m_pos, e->m_a, e->m_b);
            } else {
                PTC_StaticIn(e->m_type, &e->m_vec, e->m_a, e->m_b);
            }
        }
        e->m_time -= dt;
        if (e->m_time <= 0)
            PtcExt_RemoveAt(i);
    }
}

// FUNCTION: LOGS 0x100e0520
void c_POS::Init(c_POS *parent, int flags)
{
    if (parent)
        POS_AddRef(parent, &m_flags);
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

// FUNCTION: LOGS 0x100e0670
void COM_PtcExt_Release()
{
    for (uint i = 0; i < g_10fa38d4; i++)
        PtcExt_Clear(&g_10fa2d70[i]);
    g_10fa38d4 = 0;
}

// FUNCTION: LOGS 0x100e06c0
void COM_FLR_TypesInit()
{
    ulong n;
    char name[256];
    memset(g_10fa38d8, 0, sizeof(s_FlareType) * 32);
    memset(g_10fa6260, 0, sizeof(void *) * 8);
    int *p = (int *)INI_read_file("ini\\flares.txt", "FLR_flare", "iifffffiiiif", &n, 0);
    int *data = p;
    for (uint i = 0; i < n; i++) {
        int id = *p++;
        g_10fa38d8[id].m_tex = *p++;
        if (g_10fa38d8[id].m_tex >= 8) {
            COM_message("Flare %d, wrong tex_id: %d (max is %d)", id, g_10fa38d8[id].m_tex, 8);
            g_10fa38d8[id].m_tex = 0;
        }
        g_10fa38d8[id].m_04 = *(float *)p++;
        g_10fa38d8[id].m_08 = *(float *)p++;
        g_10fa38d8[id].m_0c = *(float *)p++;
        g_10fa38d8[id].m_10 = *(float *)p++;
        g_10fa38d8[id].m_18 = *(float *)p++;
        g_10fa38d8[id].m_color += *p++ << 24;
        g_10fa38d8[id].m_color += *p++ << 16;
        g_10fa38d8[id].m_color += *p++ << 8;
        g_10fa38d8[id].m_color += *p++;
        g_10fa38d8[id].m_1c = *(float *)p++;
    }
    INI_release(data);
    for (uint j = 0; j < 32; j++) {
        uint t = g_10fa38d8[j].m_tex;
        if (t && !g_10fa6260[t]) {
            sprintf(name, "g\\textures\\flare\\flare_%d", t);
            g_10fa6260[t] = g_1036f8a0->TexCreate(name, 5);
        }
    }
}

// FUNCTION: LOGS 0x100e0860
void COM_FLR_TypesRelease()
{
    for (uint i = 0; i < 8; i++) {
        if (g_10fa6260[i]) {
            g_1036f8a0->TexRelease(g_10fa6260[i]);
            g_10fa6260[i] = 0;
        }
    }
}

// FUNCTION: LOGS 0x100e0890
s_COM_Flare *COM_FLR_Create(ulong type, c_POS *pos, c_Vector3 *v, float time)
{
    if (g_10fa6280 == 64) {
        COM_message("COM_FLR_Create() failed");
        return 0;
    }
    s_COM_Flare *f = (s_COM_Flare *)BES_Alloc(sizeof(s_COM_Flare));
    g_10f9b690[g_10fa6280++] = f;
    f->m_pos = pos;
    if (pos)
        pos->m_refs++;
    if (v)
        f->m_vec = *v;
    f->m_type = &g_10fa38d8[type];
    f->m_color = f->m_type->m_color;
    f->m_18 = f->m_type->m_18;
    f->m_1c = f->m_type->m_1c;
    f->m_time = time;
    return f;
}

inline void FLR_ReleaseIn(s_COM_Flare *f)
{
    for (uint i = 0; i < g_10fa6280; i++) {
        if (g_10f9b690[i] == f) {
            if (f->m_pos)
                POS_Release(f->m_pos);
            if (f)
                HeapFree(g_110cb9f0, 0, f);
            g_10f9b690[i] = g_10f9b690[--g_10fa6280];
            return;
        }
    }
    COM_message("COM_FLR_Release() failed");
}

// FUNCTION: LOGS 0x100e0930
void COM_FLR_Release(s_COM_Flare *f)
{
    FLR_ReleaseIn(f);
}

// FUNCTION: LOGS 0x100e0a20
void COM_FLRs_DoTick(float dt)
{
    for (uint i = 0; i < g_10fa6280; i++) {
        if (g_10f9b690[i]->m_time > 0) {
            g_10f9b690[i]->m_time -= dt;
            if (g_10f9b690[i]->m_time <= 0) {
                FLR_ReleaseIn(g_10f9b690[i]);
                i--;
            }
        }
    }
}

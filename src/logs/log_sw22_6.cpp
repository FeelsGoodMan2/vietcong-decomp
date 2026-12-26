// logs.dll: loading screen (COM_LDR_*), scene lights and fog.
#include <windows.h>
#include <math.h>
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

    void SetPos(c_Vector3 &v) { m_move->m_pos = v; m_flags |= 4; }
    void SetRot(float x, float y, float z) { m_move->m_rot.x = x; m_move->m_rot.y = y; m_move->m_rot.z = z; m_flags |= 4; }
    void SetScale(float x, float y, float z) { m_move->m_scale.x = x; m_move->m_scale.y = y; m_move->m_scale.z = z; m_flags |= 0xc; }
    void SetRotZ(float z) { m_move->m_rot.z = z; m_flags |= 4; }
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    int _48[4];
    unsigned long m_flags;      // +0x58
    int _5c[3];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    int _70[3];
    int m_type;                 // +0x7c
    void *m_data;               // +0x80
    class c_Skel *m_skel;       // +0x84
};

extern HANDLE g_110cb9f0;

inline void *BES_Alloc(unsigned int size)
{
    return HeapAlloc(g_110cb9f0, 0, size);
}

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_lig_scene_lighting {
    c_Vector3 m_ambient;        // +0x00
    c_Vector3 m_dir;            // +0x0c
    c_Vector3 m_diffuse;        // +0x18
};

struct s_lig_light {
    int _00[3];
    float m_r;                  // +0x0c
    int _10[5];
    c_POS *m_pos;               // +0x24
};

struct s_COM_GAM_props {
    int m_0;                    // +0x00
};

struct s_COM_SceneLightFog {
    int m_on;                   // +0x00
    int _04;
    c_Vector3 m_col;            // +0x08
    int _14[4];
    float m_k;                  // +0x24
    int _28;
};

struct s_COM_LDR_DownloadInfo {
    ulong m_got;                // +0x00
    ulong m_start;              // +0x04
    ulong m_total;              // +0x08
    float m_time;               // +0x0c
    float m_timeTotal;          // +0x10
    char *m_text;               // +0x14
    int m_18;                   // +0x18
    ulong m_1c;                 // +0x1c
    ulong m_20;                 // +0x20
    ulong m_24;                 // +0x24
};

struct s_ScrVert {
    float x, y, z, w;
    ulong m_color;
};

struct s_SceneNod {
    int _00[0xe58 / 4];
    c_Vector3 m_fog;            // +0xe58
};

struct s_RenCamera {
    int _00[15];
    s_SceneNod *m_scene;        // +0x3c
};

class c_RenDev {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void FillRect(int x, int y, int w, int h, int a, int b, int c); // +0x28
    virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50();
    virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74(); virtual void v78();
    virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c(); virtual void va0();
    virtual void va4(); virtual void va8(); virtual void vac(); virtual void vb0(); virtual void vb4();
    virtual void vb8(); virtual void vbc(); virtual void vc0(); virtual void vc4();
    virtual void DrawPrim(void *v, int n, ulong fmt, int type, int a, int b, int c, int d); // +0xc8
    virtual void vcc(); virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec(); virtual void vf0();
    virtual void vf4(); virtual void vf8(); virtual void vfc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118();
    virtual void v11c(); virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c();
    virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13c();
    virtual void SetFog(int on); // +0x140
    virtual void SetFogColor(c_Vector3 *c); // +0x144
    virtual void v148(); virtual void v14c(); virtual void v150(); virtual void v154(); virtual void v158();
    virtual void v15c(); virtual void v160(); virtual void v164(); virtual void v168(); virtual void v16c();
    virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c(); virtual void v180();
    virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190();
    virtual void *TexLoad(char *name, int a, int b); // +0x194
    virtual void *TexCreate(char *name, int a); // +0x198
    virtual void TexRelease(void *t); // +0x19c
    virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac(); virtual void v1b0();
    virtual void v1b4(); virtual void v1b8(); virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual void v1c8(); virtual void v1cc(); virtual void v1d0(); virtual void v1d4(); virtual void v1d8();
    virtual void Present(); // +0x1dc
    virtual void v1e0(); virtual void v1e4();
    virtual int CanRender(); // +0x1e8
};

class c_REN_lights {
public:
    s_lig_light *m_light[254];  // +0x000
    int m_on;                   // +0x3f8
    s_lig_scene_lighting m_scene;   // +0x3fc

    inline uint GetAll(s_lig_light **list, unsigned char *id, uint max);
    int Find(s_sphere *s, unsigned char *out, uint max);
    int UpdateLighting(int a, int b, int c);
};

extern c_RenDev *g_1036f8a0;
extern class c_LIG g_10fa6300;
#define g_10fa6300 (*(c_REN_lights *)&g_10fa6300)
extern int g_10ff34a8;
extern s_lig_scene_lighting g_10fa6960;
extern int g_10fa62e0;
extern s_COM_SceneLightFog g_10fa6a18;
extern struct I3D_CameraProp g_10ff0a10;
#define g_10ff0a10 (*(s_RenCamera *)&g_10ff0a10)
extern ulong g_110ce7f8;
extern unsigned int g_10fa6a14;
#define g_10fa6a14 (*(ulong *)&g_10fa6a14)
extern void *g_10fa6934;
extern void *g_10fa6938;
extern void *g_10fa693c;
extern uint g_10fa6930;
extern ulong g_10fa6940;
extern unsigned long g_10fa6948;
#define g_10fa6948 (*(uint *)&g_10fa6948)
extern int g_10fa694c;
extern ulong g_10fa6950;
extern float g_10fa6954;
extern float g_10fa6958;
extern float g_10ff34a4;
extern float g_1036f898;
extern float g_1036f89c;

void COM_message(char *fmt, ...); // 0x101383a0
int BF_FileExist(char *name); // 0x1001c750
void COM_SndExt_ResetPlayers(); // 0x10109c10
void LOG_100ea280(int txt, float perc, uint alpha, int a, int b); // 0x100ea280
void COM_LDR_Init(ulong a, ulong b); // 0x100ea020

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

inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline float V_LenSq(const c_Vector3 &a)
{
    return a.x * a.x + a.y * a.y + a.z * a.z;
}

// FUNCTION: LOGS 0x100e9430
int c_REN_lights::Find(s_sphere *s, unsigned char *out, uint max)
{
    uint n = 0;
    for (uint i = 1; i < 254; i++) {
        s_lig_light *l = m_light[i];
        if (!l)
            continue;
        c_Vector3 d = V_Sub(PosWorld(l->m_pos), s->m_pos);
        float r = l->m_r * 2 + s->m_r;
        if (V_LenSq(d) < r * r) {
            out[n++] = (unsigned char)i;
            if (n == max)
                break;
        }
    }
    return n;
}

inline uint c_REN_lights::GetAll(s_lig_light **list, unsigned char *id, uint max)
{
    uint n = 0;
    for (uint i = 1; i < 254; i++) {
        if (m_light[i]) {
            if (list)
                list[n] = m_light[i];
            if (id)
                id[n] = (unsigned char)i;
            n++;
            if (n == max)
                break;
        }
    }
    return n;
}

// FUNCTION: LOGS 0x100e9530
ulong COM_REN_GetAllLights(s_lig_light **list, unsigned char *id, ulong max)
{
    return g_10fa6300.GetAll(list, id, max);
}

// FUNCTION: LOGS 0x100e9580
void COM_REN_SetHelpLight(int on)
{
    g_10ff34a8 = on;
    if (on) {
        g_10fa6960.m_ambient.x = 0.5f;
        g_10fa6960.m_ambient.y = 0.5f;
        g_10fa6960.m_ambient.z = 0.5f;
        g_10fa6960.m_diffuse.x = 1.0f;
        g_10fa6960.m_diffuse.y = 1.0f;
        g_10fa6960.m_diffuse.z = 1.0f;
        g_10fa6960.m_dir.x = 1.0f;
        g_10fa6960.m_dir.y = 1.0f;
        g_10fa6960.m_dir.z = -1.0f;
    }
}

// FUNCTION: LOGS 0x100e9600
s_lig_scene_lighting *COM_REN_GetSceneLighting()
{
    return !g_10ff34a8 ? &g_10fa6300.m_scene : &g_10fa6960;
}

// FUNCTION: LOGS 0x100e9630
void COM_REN_SetSceneLighting(s_lig_scene_lighting *l)
{
    g_10fa6300.m_scene = *l;
    g_10fa6300.m_on = 1;
}

// FUNCTION: LOGS 0x100e9980
int c_REN_lights::UpdateLighting(int a, int b, int c)
{
    COM_message("c_REN_lights::UpdateLighting()");
    return 0;
}

// FUNCTION: LOGS 0x100e9f50
void REN_Set_COM_GAM_props(s_COM_GAM_props *p)
{
    g_10fa62e0 = p->m_0;
}

// FUNCTION: LOGS 0x100e9f60
void COM_REN_SetSceneLightFog(s_COM_SceneLightFog *f)
{
    g_10fa6a18 = *f;
}

// FUNCTION: LOGS 0x100e9fe0
void COM_LDR_Reinit(ulong a, ulong b)
{
    COM_LDR_Init(a, b);
}

// FUNCTION: LOGS 0x100ea000
ulong *COM_LDR_Get(ulong k)
{
    return !k ? &g_110ce7f8 : &g_10fa6a14;
}

// FUNCTION: LOGS 0x100ea020
void COM_LDR_Init(ulong a, ulong b)
{
    char name[256];
    if (!g_1036f8a0)
        return;
    g_10fa6950 = b;
    int changed = 0;
    g_10fa6958 = 0;
    if (!g_10fa6934) {
        g_10fa6934 = g_1036f8a0->TexCreate("G\\TEXTURES\\loaders\\vietloader", 0x21);
        changed = 1;
    }
    if (a != g_10fa6940) {
        sprintf(name, "G\\TEXTURES\\loaders\\loader%02d.dds", a);
        if (!BF_FileExist(name))
            a = 0;
        if (a != g_10fa6940) {
            if (g_10fa6938) {
                g_1036f8a0->TexRelease(g_10fa6938);
                g_10fa6938 = 0;
            }
            if (a) {
                g_10fa6938 = g_1036f8a0->TexLoad(name, 0x20, 0);
                changed = 1;
            }
            g_10fa6940 = a;
        }
    }
    if (changed && g_1036f8a0->CanRender())
        g_1036f8a0->Present();
}

inline void LDR_DoRender(int a)
{
    if (g_10fa6930 || g_10fa694c) {
        g_10fa6958 = 2.0f;
        LOG_100ea280(0, g_10fa6954, g_10fa6948, a, 0);
    }
}

// FUNCTION: LOGS 0x100ea130
void COM_LDR_Start(ulong a, ulong b)
{
    COM_SndExt_ResetPlayers();
    COM_LDR_Init(a, b);
    g_10fa6958 = 2.0f;
    g_10fa6930++;
    g_10fa6948 = 0xff;
    g_10fa6954 = 0;
    LDR_DoRender(1);
    LDR_DoRender(1);
    LDR_DoRender(1);
    if (g_10fa6930)
        g_10fa6930--;
}

// FUNCTION: LOGS 0x100ea220
void COM_LDR_Release()
{
    if (!g_1036f8a0)
        return;
    g_10fa6958 = 0;
    if (g_10fa6934) {
        g_1036f8a0->TexRelease(g_10fa6934);
        g_10fa6934 = 0;
    }
    if (g_10fa6938) {
        g_1036f8a0->TexRelease(g_10fa6938);
        g_10fa6938 = 0;
    }
}

// FUNCTION: LOGS 0x100ea760
void COM_LDR_IncRefCount()
{
    g_10fa6958 = 2.0f;
    g_10fa6930++;
}

// FUNCTION: LOGS 0x100ea780
void COM_LDR_DecRefCount()
{
    if (g_10fa6930)
        g_10fa6930--;
}

// FUNCTION: LOGS 0x100ea790
void COM_LDR_ZeroRefCount()
{
    g_10fa6930 = 0;
    g_10fa6958 = 0;
}

// FUNCTION: LOGS 0x100ea7e0
void COM_LDR_DoRender(int a)
{
    LDR_DoRender(a);
}

// FUNCTION: LOGS 0x100ea820
int COM_LDR_Check(float dt)
{
    g_10fa6958 = g_10fa6930 ? 2.0f : g_10fa6958 - dt;
    g_10ff34a4 += dt;
    if (g_10fa6958 > 0) {
        if (g_10fa6930 > 0 && g_10fa6948 > 200)
            g_1036f8a0->FillRect(0, 0, (int)g_1036f89c, (int)g_1036f898, 1, 0, 0);
        if (g_10fa6948 > 0)
            LOG_100ea280(0, g_10fa6954, g_10fa6948, 0, 0);
    } else {
        COM_LDR_Init(0, 0);
    }
    return g_10fa6930 > 0;
}

// FUNCTION: LOGS 0x100eabb0
void COM_LDR_Download_Init()
{
    if (!g_10fa693c)
        g_10fa693c = g_1036f8a0->TexCreate("G\\TEXTURES\\loaders\\downloader", 0x21);
}

// FUNCTION: LOGS 0x100eabe0
void COM_LDR_Download_Release()
{
    if (g_10fa693c) {
        g_1036f8a0->TexRelease(g_10fa693c);
        g_10fa693c = 0;
    }
}

// FUNCTION: LOGS 0x100eac10
void COM_RenderFacesOverScreen(ulong col)
{
    s_ScrVert v[6];
    for (int i = 0; i < 6; i++) {
        v[i].m_color = col;
        v[i].w = 1.0f;
        v[i].z = 0;
    }
    v[0].x = 0;
    v[0].y = 0;
    v[1].x = g_1036f89c;
    v[1].y = 0;
    v[2].x = 0;
    v[2].y = g_1036f898;
    v[3] = v[2];
    v[4] = v[1];
    v[5].x = g_1036f89c;
    v[5].y = g_1036f898;
    g_1036f8a0->DrawPrim(v, 2, 0x44, 4, 0, 1, 1, 1);
}

// FUNCTION: LOGS 0x100eace0
void REN_setfog()
{
    c_Vector3 c;
    if (g_10ff0a10.m_scene) {
        g_1036f8a0->SetFog(1);
        c.x = g_10ff0a10.m_scene->m_fog.x;
        c.y = g_10ff0a10.m_scene->m_fog.y;
        c.z = g_10ff0a10.m_scene->m_fog.z;
        g_1036f8a0->SetFogColor(&c);
    } else if (g_10fa6a18.m_on) {
        g_1036f8a0->SetFog(1);
        c = g_10fa6a18.m_col;
        c.y *= g_10fa6a18.m_k;
        c.z *= g_10fa6a18.m_k;
        g_1036f8a0->SetFogColor(&c);
    } else {
        g_1036f8a0->SetFog(0);
    }
}

// Swarm 14, part 2: animal set-up, hit reactions, sound reactions.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3;
class c_Vec3R;
class c_Vector3 {
public:
    c_Vec3R Sub(c_Vector3 b) const;                 // 0x100249b0
    float x, y, z;
    c_Vector3() {}
};
class c_Vec3R : public c_Vector3 {};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

struct s_NOD;
class c_ISKE;
class c_ske_stream;
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long fl, void *p);
__declspec(dllimport) unsigned long XBES_Add_Scene(s_NOD *n);
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *n);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) c_ISKE *BES_GetFirst_ISKE(s_NOD *n);
__declspec(dllimport) void BES_NOD_SetI3DobjFlags(s_NOD *n, unsigned long f);
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *name);
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode, int a);
__declspec(dllimport) void *BF_FileCreate(char *name, int a);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) unsigned long BF_FileWrite(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }
void *GAM_101d5acf(unsigned int size);              // 0x101d5acf
void GAM_101d59e6(void *p);                         // 0x101d59e6
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
unsigned int GAM_StrLen(const char *s);             // 0x10023340
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_AToI(int *out, char *s);                    // 0x100233d0
int GAM_SPrintf(char *d, char *f, ...);             // 0x10023370
int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0

struct s_COL_obj;
struct s_COL_obj_init_info;
struct s_sphere;
__declspec(dllimport) s_COL_obj *COL_OBJ_Create(s_COL_obj_init_info *i);
__declspec(dllimport) int COM_MAI_Zscene_MoveSphere(s_sphere *s, c_Vector3 *d, float *t);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);

inline float GAM_Rnd(float lo, float hi) { return (hi - lo) * ((rand() % 1001) * 0.001f) + lo; }
inline float V_LenF(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float GAM_Max(float a, float b) { return a > b ? a : b; }

inline void V_Normalize(c_Vector3 &v)
{
    float l = V_LenF(v.x, v.y, v.z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v.x *= l;
        v.y *= l;
        v.z *= l;
    }
}
inline void V_AddTo(c_Vector3 &a, c_Vector3 b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}
inline void V_AddToR(c_Vector3 &a, const c_Vector3 &b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}
inline void V_ScaleF(c_Vector3 &v, const float &f)
{
    v.x *= f;
    float g = f;
    v.y *= g;
    v.z *= g;
}
inline void V_Scale(c_Vector3 &v, float f)
{
    v.x *= f;
    v.y *= f;
    v.z *= f;
}

// ---- animated scenes

struct s_GAM_iskeH { int _00[3]; void *m_c; };
class c_GAM_skeScene {
public:
    int Set(int i, char *name);                     // 0x100b0fc0
    void Release();                                 // 0x100b1110
    __forceinline void Clear()
    {
        for (int i = 0; i < 20; i++) {
            if (m_anims[i]) {
                ISKE_Release_c_AnimData(m_anims[i]);
                m_anims[i] = NULL;
            }
        }
        if (m_nod) {
            XBES_Remove_Scene(m_nod);
            BES_ReleaseNOD(m_nod);
            m_nod = NULL;
            m_4 = 0;
        }
    }
    __forceinline int Open(char *name)
    {
        memset(m_anims, 0, sizeof(m_anims));
        m_nod = NULL;
        if (BF_FileExist(name)) {
            m_nod = BES_Load(name, 8, 0);
            XBES_Add_Scene(m_nod);
            m_4 = (s_GAM_iskeH *)BES_GetFirst_ISKE(m_nod);
            m_4->m_c = HeapAlloc(g_1077774c, 0, 0x3c);
            BES_NOD_SetI3DobjFlags(m_nod, 0xc00);
            return 1;
        }
        return 0;
    }
    __forceinline int SetI(int i, char *name)
    {
        m_anims[i] = SKE_LoadAnimData(name);
        return m_anims[i] != 0;
    }
    __forceinline int Put(int i, c_ske_stream *s) { m_anims[i] = s; return m_anims[i] != 0; }
    s_NOD *m_nod;
    s_GAM_iskeH *m_4;
    c_ske_stream *m_anims[20];
};


struct s_GAM_animH { int _00[2]; float m_8; unsigned int m_c; };
struct s_GAM_animP { s_GAM_animH *m_0; };
inline float SKE_Rate(c_ske_stream *s)
{
    s_GAM_animH *h = ((s_GAM_animP *)s)->m_0;
    return h->m_c / h->m_8;
}
struct s_GAM_sph { c_Vector3 m_0; float m_c; void SetR(float r) { m_c = r; } };
struct s_GAM_sphI {
    s_GAM_sphI(const c_Vector3 &p, float r) : m_0(p), m_c(r) {}
    c_Vector3 m_0;
    float m_c;
};
struct s_GAM_colInit { int m_0; int m_4; s_GAM_sph *m_8; };
struct s_GAM_colO { int _00[3]; c_Vector3 m_c; c_Vector3 GetPos() const { return m_c; } };

// Bats, ducks and fowl share one layout.
struct s_GAM_anim {
    s_GAM_colO *m_0;
    c_GAM_skeScene *m_4;
    c_Vector3 m_8;
    c_Vector3 m_14;
    c_Vector3 m_20;
    c_Vector3 m_2c;
    c_Vector3 m_38;
    float m_44, m_48, m_4c, m_50, m_54, m_58;
    c_Vector3 m_5c;
    float m_68, m_6c, m_70;
    int m_74, m_78, m_7c;
    c_Vector3 m_80;
    c_Vector3 m_8c;
    s_GAM_anim *m_98;
};

#define ANIM_PLACE(CNT, RAD, Z) \
    s_GAM_colInit in; \
    in.m_4 = 1; \
    in.m_8 = (s_GAM_sph *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_sph)); \
    in.m_8->m_0.x = 0; \
    in.m_8->m_0.y = 0; \
    in.m_8->m_0.z = 0; \
    in.m_8->m_c = RAD; \
    in.m_0 = 1; \
    d->m_0 = (s_GAM_colO *)COL_OBJ_Create((s_COL_obj_init_info *)&in); \
    if (!d->m_0) \
        return -1; \
    int i; \
    for (i = 0; i < CNT; i++) { \
        float x = GAM_Rnd(-r, r); \
        d->m_0->m_c.x = x + p->x; \
        d->m_0->m_c.y = GAM_Rnd(-r, r) + p->y; \
        d->m_0->m_c.z = Z; \
        c_Vector3 v; \
        float t; \
        v.x = 0.0f; \
        v.y = 0.0f; \
        v.z = p->z - r - d->m_0->m_c.z; \
        s_GAM_sphI sp(d->m_0->m_c, RAD); \
        COM_MAI_Zscene_MoveSphere((s_sphere *)&sp, &v, &t); \
        if (t < 1.0f) { \
            d->m_0->m_c.z += t * v.z; \
            break; \
        } \
    } \
    if (i == CNT) { \
        d->m_0->m_c.x = p->x; \
        d->m_0->m_c.y = p->y; \
        d->m_0->m_c.z = GAM_Rnd(0.0f, r) + p->z; \
        c_Vector3 v; \
        float t; \
        v.x = 0.0f; \
        v.y = 0.0f; \
        v.z = p->z - r - d->m_0->m_c.z; \
        s_GAM_sphI sp(d->m_0->m_c, RAD); \
        COM_MAI_Zscene_MoveSphere((s_sphere *)&sp, &v, &t); \
        if (t < 1.0f) { \
            d->m_0->m_c.z += t * v.z; \
        } \
    } \
    d->m_4 = s; \
    d->m_8 = *p; \
    d->m_44 = r;

#define ANIM_DIR \
    d->m_14.x = GAM_Rnd(-1.0f, 1.0f); \
    d->m_14.y = GAM_Rnd(-1.0f, 1.0f); \
    d->m_14.z = 0; \
    V_Normalize(d->m_14);

extern int g_102030e0, g_1020315c, g_102031f8, g_10203370;
extern float g_102030f4, g_10203174, g_10203210, g_1020338c;
extern float g_102030fc, g_1020317c, g_10203218, g_10203394, g_102030ec, g_1020339c;

static __forceinline void AnimMove(s_GAM_colO *o, float rad, c_Vector3 *v, float *t)
{
    s_GAM_sphI sp(o->GetPos(), rad);
    COM_MAI_Zscene_MoveSphere((s_sphere *)&sp, v, t);
}

static __forceinline void AnimDrop(s_GAM_anim *d, float rad, c_Vector3 *v)
{
    float t;
    AnimMove(d->m_0, rad, v, &t);
    if (t < 1.0f)
        d->m_0->m_c.z += t * v->z;
}

// FUNCTION: GAME 0x100b4080
int GAM_BatInit(s_GAM_anim *d, c_Vector3 *p, float r, c_GAM_skeScene *s, float a, float b, float c)
{
    s_GAM_colInit in;
    in.m_4 = 1;
    in.m_8 = (s_GAM_sph *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_sph));
    in.m_8->m_0.x = 0;
    in.m_8->m_0.y = 0;
    in.m_8->m_0.z = 0;
    in.m_8->m_c = g_102030f4;
    in.m_0 = 1;
    d->m_0 = (s_GAM_colO *)COL_OBJ_Create((s_COL_obj_init_info *)&in);
    if (!d->m_0)
        return -1;
    int i;
    for (i = 0; i < g_102030e0; i++) {
        float x = GAM_Rnd(-r, r);
        d->m_0->m_c.x = x + p->x;
        d->m_0->m_c.y = GAM_Rnd(-r, r) + p->y;
        d->m_0->m_c.z = GAM_Rnd(0.0f, r) + p->z;
        c_Vector3 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p->z - r - d->m_0->m_c.z;
        float t;
        AnimMove(d->m_0, g_102030f4, &v, &t);
        if (t < 1.0f) {
            d->m_0->m_c.z += t * v.z;
            break;
        }
    }
    if (i == g_102030e0) {
        d->m_0->m_c.x = p->x;
        d->m_0->m_c.y = p->y;
        d->m_0->m_c.z = GAM_Rnd(0.0f, r) + p->z;
        c_Vector3 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p->z - r - d->m_0->m_c.z;
        AnimDrop(d, g_102030f4, &v);
    }
    d->m_4 = s;
    d->m_8 = *p;
    d->m_44 = r;
    d->m_48 = g_102030fc;
    d->m_4c = 0.001f;
    ANIM_DIR
    d->m_20.x = 0;
    d->m_20.y = 0;
    d->m_20.z = 1.0f;
    d->m_38.x = 0;
    d->m_38.y = 0;
    d->m_38.z = 0;
    d->m_50 = 0;
    d->m_54 = SKE_Rate(d->m_4->m_anims[3]);
    d->m_58 = g_102030ec;
    d->m_5c.x = 0;
    d->m_5c.y = 0;
    d->m_5c.z = 0;
    d->m_74 = 0;
    d->m_78 = 0;
    d->m_2c.x = 0;
    d->m_2c.y = 0;
    d->m_2c.z = 0;
    d->m_68 = b;
    d->m_6c = a;
    d->m_70 = c;
    d->m_7c = 0;
    return 0;
}

// FUNCTION: GAME 0x100b6c90
int GAM_DuckInit(s_GAM_anim *d, c_Vector3 *p, float r, c_GAM_skeScene *s, float a, float b, float c)
{
    s_GAM_colInit in;
    in.m_4 = 1;
    in.m_8 = (s_GAM_sph *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_sph));
    in.m_8->m_0.x = 0;
    in.m_8->m_0.y = 0;
    in.m_8->m_0.z = 0;
    in.m_8->m_c = g_10203174;
    in.m_0 = 1;
    d->m_0 = (s_GAM_colO *)COL_OBJ_Create((s_COL_obj_init_info *)&in);
    if (!d->m_0)
        return -1;
    int i;
    for (i = 0; i < g_1020315c; i++) {
        float x = GAM_Rnd(-r, r);
        d->m_0->m_c.x = x + p->x;
        d->m_0->m_c.y = GAM_Rnd(-r, r) + p->y;
        d->m_0->m_c.z = GAM_Rnd(0.0f, r) + p->z;
        c_Vector3 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p->z - r - d->m_0->m_c.z;
        float t;
        AnimMove(d->m_0, g_10203174, &v, &t);
        if (t < 1.0f) {
            d->m_0->m_c.z += t * v.z;
            break;
        }
    }
    if (i == g_1020315c) {
        d->m_0->m_c.x = p->x;
        d->m_0->m_c.y = p->y;
        d->m_0->m_c.z = GAM_Rnd(0.0f, r) + p->z;
        c_Vector3 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p->z - r - d->m_0->m_c.z;
        AnimDrop(d, g_10203174, &v);
    }
    d->m_4 = s;
    d->m_8 = *p;
    d->m_44 = r;
    d->m_48 = g_1020317c;
    d->m_4c = 0.001f;
    ANIM_DIR
    d->m_20.x = 0;
    d->m_20.y = 0;
    d->m_20.z = 1.0f;
    d->m_38.x = 0;
    d->m_38.y = 0;
    d->m_38.z = 0;
    d->m_50 = 0;
    d->m_54 = SKE_Rate(d->m_4->m_anims[2]);
    d->m_58 = 1.0f;
    d->m_5c.x = 0;
    d->m_5c.y = 0;
    d->m_5c.z = 0;
    d->m_74 = 0;
    d->m_78 = 0;
    d->m_2c.x = 0;
    d->m_2c.y = 0;
    d->m_2c.z = 0;
    d->m_68 = b;
    d->m_6c = a;
    d->m_70 = c;
    d->m_7c = 0;
    return 0;
}

// FUNCTION: GAME 0x100b9a00
int GAM_FowlInit(s_GAM_anim *d, c_Vector3 *p, float r, c_GAM_skeScene *s, float a, float b, float c)
{
    s_GAM_colInit in;
    in.m_4 = 1;
    in.m_8 = (s_GAM_sph *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_sph));
    in.m_8->m_0.x = 0;
    in.m_8->m_0.y = 0;
    in.m_8->m_0.z = 0;
    in.m_8->m_c = g_10203210;
    in.m_0 = 1;
    d->m_0 = (s_GAM_colO *)COL_OBJ_Create((s_COL_obj_init_info *)&in);
    if (!d->m_0)
        return -1;
    int i;
    for (i = 0; i < g_102031f8; i++) {
        float x = GAM_Rnd(-r, r);
        d->m_0->m_c.x = x + p->x;
        d->m_0->m_c.y = GAM_Rnd(-r, r) + p->y;
        d->m_0->m_c.z = GAM_Rnd(0.0f, r) + p->z;
        c_Vector3 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p->z - r - d->m_0->m_c.z;
        float t;
        AnimMove(d->m_0, g_10203210, &v, &t);
        if (t < 1.0f) {
            d->m_0->m_c.z += t * v.z;
            break;
        }
    }
    if (i == g_102031f8) {
        d->m_0->m_c.x = p->x;
        d->m_0->m_c.y = p->y;
        d->m_0->m_c.z = GAM_Rnd(0.0f, r) + p->z;
        c_Vector3 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p->z - r - d->m_0->m_c.z;
        AnimDrop(d, g_10203210, &v);
    }
    d->m_4 = s;
    d->m_8 = *p;
    d->m_44 = r;
    d->m_48 = g_10203218;
    d->m_4c = 0.001f;
    ANIM_DIR
    d->m_20.x = 0;
    d->m_20.y = 0;
    d->m_20.z = 1.0f;
    d->m_38.x = 0;
    d->m_38.y = 0;
    d->m_38.z = 0;
    d->m_50 = 0;
    d->m_54 = SKE_Rate(d->m_4->m_anims[0]);
    d->m_58 = 1.0f;
    d->m_5c.x = 0;
    d->m_5c.y = 0;
    d->m_5c.z = 0;
    d->m_74 = 0;
    d->m_78 = 0;
    d->m_2c.x = 0;
    d->m_2c.y = 0;
    d->m_2c.z = 0;
    d->m_68 = b;
    d->m_6c = a;
    d->m_70 = c;
    d->m_7c = 0;
    return 0;
}

struct s_GAM_pig {
    s_GAM_colO *m_0;
    c_GAM_skeScene *m_4;
    c_Vector3 m_8;
    c_Vector3 m_14;
    c_Vector3 m_20;
    c_Vector3 m_2c;
    c_Vector3 m_38;
    float m_44, m_48, m_4c, m_50, m_54, m_58, m_5c;
    c_Vector3 m_60;
    float m_6c, m_70, m_74, m_78;
    int m_7c, m_80, m_84, m_88, m_8c;
    int _90[6];
    s_GAM_pig *m_a8;
};

struct s_PigSph {
    c_Vector3 m_pos;
    float m_r;

    __forceinline s_PigSph(c_Vector3 p, float r) : m_pos(p), m_r(r) {}
};
struct s_PigCol {
    int m_0;
    int m_4;
    s_GAM_sph *m_8;
};
static __forceinline void PigMove(s_GAM_colO *o, c_Vector3 *v, float *t)
{
    s_PigSph sp(o->m_c, g_1020338c);
    COM_MAI_Zscene_MoveSphere((s_sphere *)&sp, v, t);
}
static __forceinline void PigDrop(s_GAM_pig *d, c_Vector3 *v)
{
    float t;
    PigMove(d->m_0, v, &t);
    if (t < 1.0f)
        d->m_0->m_c.z += t * v->z;
}

// FUNCTION: GAME 0x100bec70
int GAM_PigInit(s_GAM_pig *d, c_Vector3 *p, float r, c_GAM_skeScene *s, float a, float b, float c)
{
    s_PigCol in;
    in.m_4 = 1;
    in.m_8 = (s_GAM_sph *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_sph));
    in.m_8->m_0.x = 0;
    in.m_8->m_0.y = 0;
    in.m_8->m_0.z = 0;
    in.m_8->m_c = g_1020338c;
    in.m_0 = 1;
    d->m_0 = (s_GAM_colO *)COL_OBJ_Create((s_COL_obj_init_info *)&in);
    if (!d->m_0)
        return -1;
    int i;
    for (i = 0; i < g_10203370; i++) {
        float x = GAM_Rnd(-r, r);
        d->m_0->m_c.x = x + p->x;
        d->m_0->m_c.y = GAM_Rnd(-r, r) + p->y;
        d->m_0->m_c.z = r;
        c_Vector3 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p->z - r - d->m_0->m_c.z;
        float t;
        PigMove(d->m_0, &v, &t);
        if (t < 1.0f) {
            d->m_0->m_c.z += t * v.z;
            break;
        }
    }
    if (i == g_10203370) {
        d->m_0->m_c.x = p->x;
        d->m_0->m_c.y = p->y;
        d->m_0->m_c.z = GAM_Rnd(0.0f, r) + p->z;
        c_Vector3 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p->z - r - d->m_0->m_c.z;
        PigDrop(d, &v);
    }
    d->m_4 = s;
    d->m_8 = *p;
    d->m_44 = r;
    d->m_48 = g_10203394;
    d->m_4c = 0;
    d->m_50 = 0.001f;
    ANIM_DIR
    d->m_20.x = 0;
    d->m_20.y = 0;
    d->m_20.z = 1.0f;
    d->m_54 = 0;
    d->m_58 = SKE_Rate(d->m_4->m_anims[4]);
    d->m_5c = 1.0f;
    d->m_38 = d->m_14;
    d->m_60.x = 0;
    d->m_60.y = 0;
    d->m_60.z = 0;
    d->m_2c.x = 0;
    d->m_2c.y = 0;
    d->m_2c.z = 0;
    d->m_84 = 4;
    d->m_6c = b;
    d->m_70 = a;
    d->m_74 = c;
    d->m_78 = g_1020339c;
    d->m_88 = 0;
    d->m_8c = 0;
    d->m_80 = 0;
    return 0;
}

struct s_GAM_pigG { c_Vector3 m_0; float m_c; s_GAM_pig *m_10; s_GAM_pigG *m_14; };
struct s_GAM_pigL { s_GAM_pigG *m_0; c_GAM_skeScene m_4; int m_5c; };
extern char *g_10203408, *g_1020340c[13];
int GAM_PigInitX(s_GAM_pig *d, c_Vector3 *p, float r, c_GAM_skeScene *s, float a, float b, float c); // 0x100bec70

// FUNCTION: GAME 0x100c27a0
int GAM_PigAdd(s_GAM_pigL *l, c_Vector3 *p, float r, unsigned int n, float t)
{
    if (n > 0) {
        if (!l->m_5c) {
            if (!l->m_4.Open(g_10203408))
                return -1;
            if (!l->m_4.Put(0, SKE_LoadAnimData(g_1020340c[0]))) { l->m_4.Clear(); return -2; }
            if (!l->m_4.Put(1, SKE_LoadAnimData(g_1020340c[1]))) { l->m_4.Clear(); return -3; }
            if (!l->m_4.Put(2, SKE_LoadAnimData(g_1020340c[2]))) { l->m_4.Clear(); return -4; }
            if (!l->m_4.Put(3, SKE_LoadAnimData(g_1020340c[3]))) { l->m_4.Clear(); return -5; }
            if (!l->m_4.Put(4, SKE_LoadAnimData(g_1020340c[4]))) { l->m_4.Clear(); return -6; }
            if (!l->m_4.Put(5, SKE_LoadAnimData(g_1020340c[5]))) { l->m_4.Clear(); return -7; }
            if (!l->m_4.Put(6, SKE_LoadAnimData(g_1020340c[6]))) { l->m_4.Clear(); return -8; }
            if (!l->m_4.Put(7, SKE_LoadAnimData(g_1020340c[7]))) { l->m_4.Clear(); return -9; }
            if (!l->m_4.Set(8, g_1020340c[8])) { l->m_4.Release(); return -10; }
            if (!l->m_4.Set(9, g_1020340c[9])) { l->m_4.Release(); return -11; }
            if (!l->m_4.Set(10, g_1020340c[10])) { l->m_4.Release(); return -12; }
            if (!l->m_4.Set(11, g_1020340c[11])) { l->m_4.Release(); return -13; }
            if (!l->m_4.Set(12, g_1020340c[12])) { l->m_4.Release(); return -14; }
            l->m_5c = 1;
        }
        s_GAM_pigG *g = (s_GAM_pigG *)GAM_101d5acf(sizeof(s_GAM_pigG));
        if (!g) {
            l->m_4.Release();
            l->m_5c = 0;
            return -14;
        }
        g->m_0 = *p;
        g->m_c = t < 0.001f ? 100000.0f : t;
        g->m_10 = NULL;
        g->m_14 = l->m_0;
        l->m_0 = g;
        for (unsigned int i = 0; i < n; i++) {
            s_GAM_pig *d = (s_GAM_pig *)GAM_101d5acf(sizeof(s_GAM_pig));
            if (!d)
                return -15;
            if (GAM_PigInitX(d, p, r, &l->m_4, 3.0f, 15.0f, 10.0f)) {
                GAM_101d59e6(d);
                l->m_4.Release();
                l->m_5c = 0;
                return -16;
            }
            d->m_a8 = g->m_10;
            g->m_10 = d;
        }
    }
    return 0;
}

// ---- hits and touches

inline float V_Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float V_DotV(c_Vector3 a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float V_DotL(c_Vector3 a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float V_LenSq(const c_Vector3 &a) { return V_DotV(a, a); }
inline float V_Sq(float f) { return f * f; }
inline int V_Touch(const c_Vector3 &a, const c_Vector3 &b, float ra, float rb) { return V_LenSq(a.Sub(b)) <= V_Sq(ra + rb); }
inline c_Vector3 V_CrossV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}
inline float V_Dot2(const c_Vector3 &a, const c_Vector3 &b) { return a.y * b.y + a.z * b.z + a.x * b.x; }
extern float g_102031d4, g_106ac568;

// STUB: GAME 0x100b7050 x87 order of the cross/dot test and scratch-register rotation
int GAM_DuckHit(s_GAM_anim *o, c_Vector3 *p, c_Vector3 *dir)
{
    if (o->m_74 < 5 || o->m_74 > 7) {
        float k = (float)fabs(V_DotL(o->m_14, *dir));
        if (k > V_LenF(dir->x, dir->y, dir->z) * 0.7071f)
            o->m_74 = 6;
        else if (V_DotL(V_CrossV(o->m_14, o->m_20), *dir) < 0.0f) {
            o->m_74 = 7;
            V_ScaleF(*dir, g_102031d4);
        } else
            o->m_74 = 5;
        o->m_50 = 0;
        o->m_58 = 1.0f;
        switch (o->m_74) {
        case 7: o->m_54 = SKE_Rate(o->m_4->m_anims[5]); break;
        case 6: o->m_54 = SKE_Rate(o->m_4->m_anims[4]); break;
        case 5: o->m_54 = SKE_Rate(o->m_4->m_anims[3]); break;
        }
        o->m_80.x = 0;
        o->m_80.y = 0;
        o->m_80.z = 0;
        o->m_8c.x = 0;
        o->m_8c.y = 0;
        o->m_8c.z = 0;
        SNDS_PlaySound(0, 0x2b60, COM_SndCtrl_Create(&o->m_0->m_c, 1, 0), 1, 0, 0x80000000, 0, 0);
    }
    V_AddTo(o->m_80, *dir);
    V_AddToR(o->m_8c, V_CrossV(V_Sub(*p, o->m_0->m_c), *dir));
    float l = V_DotL(o->m_8c, o->m_8c);
    if (l > g_106ac568 * g_106ac568) {
        V_Scale(o->m_8c, g_106ac568 / (float)sqrt(l));
    }
    return 0;
}

struct s_GAM_fxA { s_GAM_colO *m_0; int _04[55]; int m_e0; int _e4[26]; s_GAM_fxA *m_next; };
struct s_GAM_fxSecA { c_Vector3 m_0; float m_c; s_GAM_fxA *m_10; s_GAM_fxSecA *m_14; };
extern float g_10203074, g_102030dc, g_10202f54;
int GAM_FxRayA(s_GAM_fxA *o, c_Vector3 *p, c_Vector3 *d); // 0x100b14b0

// STUB: GAME 0x100b37c0 vector temporaries of the inlined sphere test get other stack slots
int GAM_FxSecTouchA(s_GAM_fxSecA **l, c_Vector3 *pos, float r)
{
    if (*l)
        for (s_GAM_fxSecA *s = *l; s; s = s->m_14)
            for (s_GAM_fxA *o = s->m_10; o; o = o->m_next) {
                    c_Vector3 c = (o->m_e0 ? (s_GAM_colO *)o->m_e0 : o->m_0)->m_c;
                    if (V_Touch(*pos, c, g_10203074, r)) {
                        c_Vector3 d = V_Sub(*pos, c);
                        float len = d.z * d.z + d.y * d.y + d.x * d.x;
                        if (len > 0.0f) {
                            len = g_10203074 / (float)sqrt(len);
                            d.x *= len;
                            d.y *= len;
                            d.z *= len;
                        }
                        c_Vector3 p = V_Add(c, d);
                        d = V_Sub(c, *pos);
                        float rr = g_10203074 + r;
                        d.z += (rr - len) / rr * g_102030dc;
                        len = d.x * d.x + d.y * d.y + d.z * d.z;
                        if (len > 0.0f) {
                            len = (float)sqrt(len);
                            len = (rr - len) / rr * g_10202f54 / len;
                            d.x *= len;
                            d.y *= len;
                            d.z *= len;
                        }
                        c_Vector3 e = V_Mul(d, 0.05f);
                        e.z = GAM_Max((float)fabs(e.x), (float)fabs(e.y)) + e.z + 0.3f;
                        if (GAM_FxRayA(o, &p, &e))
                            return -1;
                    }
                }
    return 0;
}

struct s_GAM_noiO { c_Vector3 m_0; int _0c; float m_10; int _14[10]; s_GAM_noiO *m_3c; };
struct s_GAM_noiL {
    int _00[4];
    s_GAM_fxSecA *m_10; int _14[23];
    s_GAM_noiO *m_70; int _74[46];
    struct s_GAM_animG *m_12c; int _130[23];
    s_GAM_animG *m_18c; int _190[23];
    s_GAM_animG *m_1ec; int _1f0[23];
    s_GAM_pigG *m_24c;
};
struct s_GAM_animG { c_Vector3 m_0; float m_c; s_GAM_anim *m_10; s_GAM_animG *m_14; };
class c_GAM_vecD : public c_Vector3 {
public:
    float Dot(c_Vector3 b) const;                   // 0x10041d20
};
inline float V_LenSqD(c_Vector3 a) { return ((c_GAM_vecD &)a).Dot(a); }
inline int V_Hear(const c_Vector3 &a, const c_Vector3 &b, float r)
{
    c_Vector3 d;
    d = a.Sub(b);
    return ((c_GAM_vecD &)d).Dot(d) <= r * r;
}
int GAM_InSphere(const c_Vector3 *p, const c_Vector3 *c, float r); // 0x100a7bb0
int GAM_NoiseHit(s_GAM_noiO *o, c_Vector3 *p);      // 0x100bd760
int GAM_PigHear(s_GAM_pig *d, c_Vector3 *p);        // 0x100bf040
extern float g_10203120, g_10203124, g_102031b8, g_102031bc, g_10203254, g_10203258;

// FUNCTION: GAME 0x100c3de0
int GAM_AniNoise(s_GAM_noiL *l, c_Vector3 *p, unsigned int kinds)
{
    if (0 != (kinds & 0x10)) {
        for (s_GAM_fxSecA *s = l->m_10; s; s = s->m_14)
            for (s_GAM_fxA *o = s->m_10; o; o = o->m_next)
                ;
    }
    if (0 != (kinds & 0x60)) {
        for (s_GAM_noiO *o = l->m_70; o; o = o->m_3c)
            if (V_Hear(*p, o->m_0, o->m_10))
                if (GAM_NoiseHit(o, p))
                    return -2;
    }
    if (0 != (kinds & 0x80)) {
        for (s_GAM_animG *g = l->m_12c; g; g = g->m_14)
            for (s_GAM_anim *d = g->m_10; d; d = d->m_98)
                if (GAM_InSphere(p, &d->m_0->m_c, d->m_68)) {
                    d->m_5c.z = GAM_Rnd(g_10203120, g_10203124);
                    d->m_38 = *p;
                }
    }
    if (kinds & 0x100) {
        for (s_GAM_animG *g = l->m_18c; g; g = g->m_14)
            for (s_GAM_anim *d = g->m_10; d; d = d->m_98)
                if (V_Hear(*p, d->m_0->m_c, d->m_68)) {
                    d->m_5c.z = GAM_Rnd(g_102031b8, g_102031bc);
                    d->m_38 = *p;
                }
    }
    if (kinds & 0x200) {
        for (s_GAM_animG *g = l->m_1ec; g; g = g->m_14)
            for (s_GAM_anim *d = g->m_10; d; d = d->m_98)
                if (GAM_InSphere(p, &d->m_0->m_c, d->m_68)) {
                    d->m_5c.z = GAM_Rnd(g_10203254, g_10203258);
                    d->m_38 = *p;
                }
    }
    if (kinds & 0x400) {
        for (s_GAM_pigG *g = l->m_24c; g; g = g->m_14)
            for (s_GAM_pig *d = g->m_10; d; d = d->m_a8)
                if (GAM_PigHear(d, p))
                    return -6;
    }
    return 0;
}

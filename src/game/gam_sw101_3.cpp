// Swarm 101, part 3: small animal walking along its way points, animal scenes.
#include <windows.h>
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
struct s_sphere { c_Vector3 m_0; float m_c; };
struct s_COL_obj { int _00[2]; s_sphere *m_8; c_Vector3 m_c; c_Vector3 m_18; };
class c_cface;
struct s_COM_COL_sphdo;
struct s_GAM_mtl { int _00[0xb1]; unsigned long m_2c4; };
struct s_GAM_face { int _00[0xe]; s_GAM_mtl *m_38; };
struct s_COL_past_info { unsigned int m_0; s_GAM_face *m_4; int _08[0x80]; };
__declspec(dllimport) void COM_WP_GetPos(short i, c_Vector3 *p);
__declspec(dllimport) unsigned long COM_COL_GetSphereCollisionsMinZNormal(s_sphere *s, float z, c_cface **f);
__declspec(dllimport) void COL_OBJ_DoTick(s_COL_obj *o, float t, s_COL_past_info *p, float b, s_COM_COL_sphdo *s, char *name);
extern float g_1020306c;

struct s_GAM_fxA {
    s_COL_obj *m_0;
    float m_4;                      // speed
    float m_8;                      // falling speed
    unsigned long m_c;              // sound to play
    unsigned short m_10[100];       // way points
    int m_d8;                       // present one
    int m_dc;                       // last one
};

__forceinline void GAM_Feet(s_sphere &s, s_COL_obj *o, float k)
{
    float r = (1.0f - k) * o->m_8->m_c;
    s.m_0.x = o->m_c.x;
    s.m_0.y = o->m_c.y;
    s.m_0.z = o->m_c.z - (r + r);
    s.m_c = k * o->m_8->m_c;
}

static inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

// STUB: GAME 0x100b0d20 stack slots of the vector temporaries
int GAM_100b0d20(s_GAM_fxA *o, float dt, int fix)
{
    if (o->m_d8 != o->m_dc) {
        c_Vector3 p;
        COM_WP_GetPos(o->m_10[o->m_d8 + 1], &p);
        p.z = 0;
        s_sphere s;
        s.m_0.x = o->m_0->m_c.x;
        s.m_0.y = o->m_0->m_c.y;
        float r = (1.0f - g_1020306c) * o->m_0->m_8->m_c;
        s.m_0.z = o->m_0->m_c.z - (r + r);
        s.m_c = g_1020306c * o->m_0->m_8->m_c;
        c_Vector3 d;
        d.x = p.x - o->m_0->m_c.x;
        d.y = p.y - o->m_0->m_c.y;
        d.z = 0;
        float l = (float)sqrt(d.x * d.x + d.y * d.y);
        if (l > 0.0f) {
            l = 1.0f / l;
            d.x *= l;
            d.y *= l;
            d.z *= l;
        }
        float speed = o->m_4;
        d.x *= speed;
        d.y *= speed;
        d.z *= speed;
        if (COM_COL_GetSphereCollisionsMinZNormal(&s, 0.64f, 0) == 1) {
            d.z = 0;
            o->m_8 = 0;
        } else {
            float q = -10.0f * dt;
            d.z = o->m_8;
            d.z += q;
            o->m_8 += q;
        }
        if (fix & 1)
            d.x = 0;
        if (fix & 2)
            d.y = 0;
        if (fix & 4)
            d.z = 0;
        o->m_0->m_18 = V_Mul(d, dt);
        s_COL_past_info past;
        COL_OBJ_DoTick(o->m_0, 1.0f, &past, 0, 0, 0);
        if (past.m_0 > 0) {
            s_GAM_face *f = past.m_4;
            if (f && f->m_38)
                o->m_c = f->m_38->m_2c4;
        }
        COM_WP_GetPos(o->m_10[o->m_d8], &d);
        d.z = 0;
        p = V_Sub(p, d);
        d.x = o->m_0->m_c.x - d.x;
        d.y = o->m_0->m_c.y - d.y;
        d.z = 0;
        if (d.x * p.x + d.y * p.y + d.z * p.z >= p.x * p.x + p.y * p.y + p.z * p.z)
            o->m_d8++;
    }
    return 0;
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
extern HANDLE g_1077774c;
extern char *g_102030d0, *g_102030d4, *g_102030d8;
void *GAM_101d5acf(unsigned int size);              // 0x101d5acf
void GAM_101d59e6(void *p);                         // 0x101d59e6
struct s_GAM_iskeH { int _00[3]; void *m_c; };
class c_GAM_skeScene {
public:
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



struct s_GAM_fxAi { int _00[0x53]; s_GAM_fxAi *m_14c; };
struct s_GAM_fxAg { c_Vector3 m_0; float m_c; s_GAM_fxAi *m_10; s_GAM_fxAg *m_14; };
struct s_GAM_fxAl { s_GAM_fxAg *m_0; c_GAM_skeScene m_4; int m_5c; };
int GAM_100b12e0(s_GAM_fxAi *d, c_Vector3 *p, float r, c_GAM_skeScene *s, float a, float b); // 0x100b12e0

// STUB: GAME 0x100b3530 register and store order around the spawn loop
int GAM_AniAdd1(char *o, c_Vector3 *p, float r, unsigned int n, float t, float a, float c)
{
    s_GAM_fxAl *l = (s_GAM_fxAl *)o;
    if (n > 0) {
        if (!l->m_5c) {
            if (!l->m_4.Open(g_102030d0))
                return -1;
            if (!l->m_4.Put(0, SKE_LoadAnimData(g_102030d4))) {
                l->m_4.Clear();
                return -2;
            }
            if (!l->m_4.Put(1, SKE_LoadAnimData(g_102030d8))) {
                l->m_4.Clear();
                return -5;
            }
            l->m_5c = 1;
        }

        s_GAM_fxAg *g = (s_GAM_fxAg *)GAM_101d5acf(sizeof(s_GAM_fxAg));
        if (!g) {
            l->m_4.Clear();
            l->m_5c = 0;
            return -5;
        }

        g->m_0 = *p;
        if (t < 0.001f)
            g->m_c = 100000.0f;
        else
            g->m_c = t;
        g->m_10 = NULL;
        g->m_14 = l->m_0;
        l->m_0 = g;

        do {
            s_GAM_fxAi *d = (s_GAM_fxAi *)GAM_101d5acf(sizeof(s_GAM_fxAi));
            if (!d)
                return -3;
            if (GAM_100b12e0(d, p, r, &l->m_4, 3.0f, 10.0f)) {
                GAM_101d59e6(d);
                return -4;
            }
            d->m_14c = g->m_10;
            g->m_10 = d;
        } while (--n);
    }
    return 0;
}

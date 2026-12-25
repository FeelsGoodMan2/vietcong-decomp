// Swarm 101, part 1: small animals, hit reactions.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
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
inline float V_DotL(c_Vector3 a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline c_Vector3 V_CrossV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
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
inline void V_Scale(c_Vector3 &v, float f)
{
    v.x *= f;
    v.y *= f;
    v.z *= f;
}

struct s_sphere { c_Vector3 m_0; float m_c; };
struct s_COL_obj { int _00[2]; s_sphere *m_8; c_Vector3 m_c; };
struct s_COL_obj_init_info { int m_0; int m_4; s_sphere *m_8; };
__declspec(dllimport) s_COL_obj *COL_OBJ_Create(s_COL_obj_init_info *i);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);

extern HANDLE g_1077774c;
extern float g_10203074, g_1020307c, g_106ac568, g_106ad278, g_106ad284, g_106ad288;
extern unsigned long g_102030c8;

struct s_GAM_seq { int _00[2]; float m_8; unsigned int m_c; };
struct s_GAM_str {
    s_GAM_seq *m_0;
    __forceinline float Len() { return m_0->m_c / m_0->m_8; }
};
struct s_GAM_scene { int _00[2]; s_GAM_str *m_anims[20]; };

inline float GAM_Rnd01() { return (rand() % 1001) * 0.001f; }
inline float GAM_Rnd(float lo, float hi) { return GAM_Rnd01() * (hi - lo) + lo; }
__forceinline void GAM_FxSound(s_COL_obj *o, unsigned long id)
{
    SNDS_PlaySound(0, id, COM_SndCtrl_Create(&o->m_c, 1, 0), 1, 0, 0x80000000, 0, 0);
}
#define GAM_PUSH(SPEED, TURN, O, MAX) \
    V_AddTo(SPEED, *d); \
    V_AddToR(TURN, V_CrossV(V_Sub(*p, (O)->m_c), *d)); \
    float l = V_DotL(TURN, TURN); \
    if (l > MAX * MAX) \
        V_Scale(TURN, MAX / (float)sqrt(l));

// States: 0 stands, 1 walks, 2 dead
struct s_GAM_fxA {
    s_COL_obj *m_0;
    int _04[0x37];
    s_COL_obj *m_e0;                // body
    int _e4[3];
    float m_f0;                     // time in this state
    int _f4[5];
    int m_108;                      // state
    int _10c[4];
    c_Vector3 m_11c;                // direction
    c_Vector3 m_128;                // up
    c_Vector3 m_134;                // dead: speed
    c_Vector3 m_140;                // dead: turning
};

// STUB: GAME 0x100b14b0 stack slots of the vector temporaries
int GAM_FxRayA(s_GAM_fxA *o, c_Vector3 *p, c_Vector3 *d)
{
    switch (o->m_108) {
    case 2:
        break;
    default: {
        o->m_108 = 2;
        o->m_f0 = 0;
        s_COL_obj_init_info in;
        in.m_4 = 1;
        in.m_8 = (s_sphere *)HeapAlloc(g_1077774c, 0, sizeof(s_sphere));
        in.m_8->m_0.x = 0;
        in.m_8->m_0.y = 0;
        in.m_8->m_0.z = 0;
        in.m_8->m_c = g_1020307c + g_10203074;
        in.m_0 = 1;
        o->m_e0 = COL_OBJ_Create(&in);
        if (!o->m_e0)
            return -1;
        o->m_e0->m_c = o->m_0->m_c;
        o->m_11c.x = 1.0f;
        o->m_11c.y = 0;
        o->m_11c.z = 0;
        o->m_128.x = 0;
        o->m_128.y = 0;
        o->m_128.z = 1.0f;
        o->m_134.x = 0;
        o->m_134.y = 0;
        o->m_134.z = 0;
        o->m_140.x = 0;
        o->m_140.y = 0;
        o->m_140.z = 0;
        GAM_FxSound(o->m_e0, g_102030c8);
    }
    }
    GAM_PUSH(o->m_134, o->m_140, o->m_e0, g_106ad278)
    return 0;
}

struct s_GAM_fxD {
    s_COL_obj *m_0;
    s_GAM_scene *m_4;
    int _08[0x12];
    float m_50;                     // animation time
    float m_54;                     // animation length
    float m_58;                     // animation speed
    int _5c[6];
    int m_74;                       // state
    int _78[2];
    c_Vector3 m_80;                 // speed
    c_Vector3 m_8c;                 // turning
};

// FUNCTION: GAME 0x100b9dc0
int GAM_FxRayD(s_GAM_fxD *o, c_Vector3 *p, c_Vector3 *d)
{
    if (o->m_74 < 5 || o->m_74 > 7) {
        float r = GAM_Rnd01();
        o->m_74 = (int)(r * 3.0f + 5.0f);
        if (o->m_74 > 7)
            o->m_74 = 7;
        o->m_50 = 0;
        o->m_58 = 1.0f;
        switch (o->m_74) {
        case 7: o->m_54 = o->m_4->m_anims[6]->Len(); break;
        case 6: o->m_54 = o->m_4->m_anims[5]->Len(); break;
        case 5: o->m_54 = o->m_4->m_anims[4]->Len(); break;
        }
        o->m_80.x = 0;
        o->m_80.y = 0;
        o->m_80.z = 0;
        o->m_8c.x = 0;
        o->m_8c.y = 0;
        o->m_8c.z = 0;
        GAM_FxSound(o->m_0, 0x2b5f);
    }
    GAM_PUSH(o->m_80, o->m_8c, o->m_0, g_106ad288)
    return 0;
}

struct s_GAM_fxE {
    s_COL_obj *m_0;
    s_GAM_scene *m_4;
    int _08[0x13];
    float m_54;                     // animation time
    float m_58;                     // animation length
    float m_5c;                     // animation speed
    int _60[9];
    int m_84;                       // state
    int _88[2];
    c_Vector3 m_90;                 // speed
    c_Vector3 m_9c;                 // turning
};

// STUB: GAME 0x100bf100 prologue register pushes are shrink-wrapped
int GAM_FxRayE(s_GAM_fxE *o, c_Vector3 *p, c_Vector3 *d)
{
    if (o->m_84 != 8 && o->m_84 != 0xc) {
        float r = GAM_Rnd01();
        if (r * 2.0f > 1.0f) {
            o->m_84 = 8;
            o->m_54 = 0;
            o->m_5c = 1.0f;
            o->m_58 = o->m_4->m_anims[8]->Len();
        } else {
            o->m_84 = 0xc;
            o->m_54 = 0;
            o->m_5c = 1.0f;
            o->m_58 = o->m_4->m_anims[12]->Len();
        }
        o->m_90.x = 0;
        o->m_90.y = 0;
        o->m_90.z = 0;
        o->m_9c.x = 0;
        o->m_9c.y = 0;
        o->m_9c.z = 0;
        GAM_FxSound(o->m_0, 0x28e1);
        GAM_FxSound(o->m_0, 0x28e4);
    }
    GAM_PUSH(o->m_90, o->m_9c, o->m_0, g_106ad284)
    return 0;
}

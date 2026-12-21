// Computer players, part 8: enemy checks, settings copy, forced look, squad regroup.
#include <windows.h>
#include <math.h>
#include <float.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_ske_skelet;
struct I3D_CameraProp { int _00[5]; float m_14; int _18[9]; int m_3c; };
__declspec(dllimport) I3D_CameraProp *REN_Get_REN_camera();
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) int COM_MSHDEF_GetEyeWorldPos(c_ske_skelet *s, c_Vector3 *v);
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *v);
__declspec(dllimport) void COM_message(char *fmt, ...);

inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float V_DistSqR(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

inline float GAM_F(const float &f) { return f; }
class c_GAM_ai8;
struct s_GAM_plrDef { int _00[10]; char m_name[32]; };
class c_GAM_ply8b {
public:
    int GetEyePos(c_Vector3 *v) { return COM_MSHDEF_GetEyeWorldPos(*m_378, v); }
    c_Vector3 GetNeckPos()
    {
        c_Vector3 v;
        if (!SKE_GetBoneEndLoc(*m_378, 11, &v))
            COM_message("c_GAM_player::GetWorldNeckPos() failed");
        return v;
    }
    int m_0;
    int _04;
    int m_8;
    int m_c;
    int m_10;
    int _14[0x2d];
    unsigned int m_c8;
    unsigned char m_cc;
    char _cd[3];
    c_Vector3 m_d0;
    int _dc[12];
    s_GAM_plrDef *m_10c;
    int _110[0x9a];
    c_ske_skelet **m_378;
    int _37c[0xbf];
    c_GAM_ai8 *m_678;
    int _67c[0x42];
    float m_784;
    float m_788;
    int m_78c;
};
extern unsigned int g_1080c770;
extern c_GAM_ply8b *g_1080c774[];
extern c_GAM_ply8b *g_1080d458;

class c_GAM_group8 {
public:
    void Regroup();                                 // 0x100c7710
    int _00[5];
    int m_14;
    int _18[10];
    int m_40;
    int _44[0x1c2];
    int m_74c;
};
class c_GAM_groups8 {
public:
    c_GAM_group8 *GetPlayerGroup();                 // 0x100c5e00
    void Changed(int id);                           // 0x100c5d70
    float m_rel[10][10];
};
extern c_GAM_groups8 g_106adef0;

class c_GAM_drv8b {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual I3D_CameraProp *GetCam(); // +0x70
};
extern c_GAM_drv8b *g_1077748c;

class c_GAM_spots8 {
public:
    void Refresh();                                 // 0x101933f0
    int _00[4];
    int m_10;
};
struct s_GAM_aiSet {
    float m_0, m_4, m_8, m_c, m_10, m_14;
    int m_18;
    float m_1c, m_20, m_24, m_28, m_2c, m_30, m_34, m_38, m_3c, m_40, m_44, m_48;
    int m_4c;
    float m_50, m_54, m_58, m_5c, m_60, m_64, m_68, m_6c, m_70, m_74, m_78, m_7c;
};
class c_GAM_ai8 {
public:
    void GetSet(s_GAM_aiSet *s);                    // 0x101a4eb0
    int EnemyNear();                                // 0x101a53a0
    c_GAM_ply8b *FindMine(float best, float r, c_Vector3 *pos); // 0x101a7540
    void ForceLook(c_Vector3 *at, int mode, int pitch, int id); // 0x101a9fb0
    c_GAM_ply8b *m_0;
    int _04[0x76];
    int m_1dc;
    int _1e0[11];
    int m_20c;
    int _210[0x1b];
    int m_27c;
    int _280[0x26];
    c_GAM_spots8 m_318;
    int _32c[0x206];
    s_GAM_aiSet m_b44;
    int _bc4[0x40];
    int m_cc4;
    int _cc8[0x46];
    c_Vector3 m_de0;
    float m_dec;
};

// FUNCTION: GAME 0x101a4eb0
void c_GAM_ai8::GetSet(s_GAM_aiSet *s)
{
    s->m_0 = GAM_F(m_b44.m_0);
    s->m_8 = GAM_F(m_b44.m_8);
    s->m_4 = GAM_F(m_b44.m_4);
    s->m_c = GAM_F(m_b44.m_c);
    s->m_10 = GAM_F(m_b44.m_10);
    s->m_14 = GAM_F(m_b44.m_14);
    s->m_18 = m_b44.m_18;
    s->m_1c = GAM_F(m_b44.m_1c);
    s->m_20 = GAM_F(m_b44.m_20);
    s->m_24 = GAM_F(m_b44.m_24);
    s->m_28 = GAM_F(m_b44.m_28);
    s->m_2c = GAM_F(m_b44.m_2c);
    s->m_30 = GAM_F(m_b44.m_30);
    s->m_34 = GAM_F(m_b44.m_34);
    s->m_3c = GAM_F(m_b44.m_3c);
    s->m_38 = GAM_F(m_b44.m_38);
    s->m_40 = GAM_F(m_b44.m_40);
    s->m_44 = GAM_F(m_b44.m_44);
    s->m_48 = GAM_F(m_b44.m_48);
    s->m_4c = m_b44.m_4c;
    s->m_54 = GAM_F(m_b44.m_54);
    s->m_50 = GAM_F(m_b44.m_50);
    s->m_58 = GAM_F(m_b44.m_58);
    s->m_5c = GAM_F(m_b44.m_5c);
    s->m_60 = GAM_F(m_b44.m_60);
    s->m_64 = GAM_F(m_b44.m_64);
    s->m_68 = GAM_F(m_b44.m_68);
    s->m_6c = GAM_F(m_b44.m_6c);
    s->m_70 = GAM_F(m_b44.m_70);
    s->m_74 = GAM_F(m_b44.m_74);
    s->m_78 = GAM_F(m_b44.m_78);
    s->m_7c = GAM_F(m_b44.m_7c);
}

// STUB: GAME 0x101a53a0 position of one fstp
int c_GAM_ai8::EnemyNear()
{
    m_318.Refresh();
    if (m_318.m_10)
        return 1;
    float r = FLT_MAX;
    r = min(r, g_1077748c->GetCam()->m_14);
    r = min(r, m_b44.m_0);
    int side = m_0->m_8;
    c_Vector3 pos = m_0->m_d0;
    float r2 = r * r;
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_ply8b *q = g_1080c774[i];
        if (g_106adef0.m_rel[side][q->m_8] < 0.0f && (~q->m_c8 & 0x2000) && !(q->m_cc & 1)
            && V_DistSqR(q->m_d0, pos) < r2)
            return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x101a7540
c_GAM_ply8b *c_GAM_ai8::FindMine(float best, float r, c_Vector3 *pos)
{
    c_GAM_ply8b *res = 0;
    c_GAM_ply8b *me = m_0;
    int side = me->m_8;
    best = best * best;
    float r2 = r * r;
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_ply8b *q = g_1080c774[i];
        if (q->m_0 == 2 && !(q->m_c8 & 0x200000) && g_106adef0.m_rel[side][q->m_8] < 0.0f
            && V_DistSq(*pos, q->m_d0) < r2) {
            float d = V_DistSq(me->m_d0, q->m_d0);
            if (d < best) {
                best = d;
                res = q;
            }
        }
    }
    return res;
}

// STUB: GAME 0x101a9fb0 one register differs in the eye position call
void c_GAM_ai8::ForceLook(c_Vector3 *at, int mode, int pitch, int id)
{
    c_Vector3 eye;
    if (!m_0->GetEyePos(&eye))
        eye = m_0->GetNeckPos();
    float x = at->x - eye.x;
    float y = at->y - eye.y;
    float z = at->z - eye.z;
    m_0->m_784 = (float)atan2(x, y);
    if (pitch)
        m_0->m_788 = -(float)atan2(z, sqrt(x * x + y * y));
    else
        m_0->m_788 = FLT_MAX;
    m_0->m_78c = mode;
    if (at->x <= FLT_MAX && at->x >= -FLT_MAX) {
        m_de0 = *at;
        m_dec = 2.0f;
    } else {
        COM_message("Rekni Erikovi: 'ForceLookAtShould %d [%s] %d/%d' ", id, m_0->m_10c->m_name, m_0->m_c, m_0->m_10);
    }
}

float GAM_SpeechLeft(c_GAM_ply8b *p);               // 0x10118e30
void GAM_GetSquad(c_GAM_ply8b **l, unsigned int *n); // 0x100ce4c0
void GAM_AiSay(c_GAM_ply8b *p, int what, float a, float b, int c); // 0x101c1fa0
extern int g_1080366c;
extern int g_10803670;
extern float g_10803674;
extern float g_10803678;

// FUNCTION: GAME 0x101a2a20
void GAM_CallRegroup()
{
    c_GAM_group8 *g = g_106adef0.GetPlayerGroup();
    if (!g->m_40)
        return;
    if (GAM_SpeechLeft(g_1080d458) < 0.1f && !REN_Get_REN_camera()->m_3c) {
        c_GAM_ply8b *p = g_1080d458;
        unsigned long id = p->m_8 ? 0x28ec : 0x2a9d;
        SNDS_PlaySound(COM_SndExt_GetPlayer(1), id, COM_SndCtrl_Create(p, 6, 0), 6, (unsigned long)p, 0x80007000, 0, 0);
    }
    if (g->m_74c && !g_1080366c) {
        g_1080366c = 1;
        g_10803674 = 0.0f;
        g_10803678 = 0.2f;
        g_10803670 = 2;
    }
    c_GAM_ply8b *l[6];
    unsigned int n = 6;
    GAM_GetSquad(l, &n);
    for (unsigned int i = 0; i < n; i++) {
        c_GAM_ai8 *a = l[i]->m_678;
        if (a->m_27c == 1) {
            a->m_cc4 = 0;
            if (a->m_1dc == 4)
                a->m_1dc = 0;
            a->m_20c = 5;
            GAM_AiSay(a->m_0, 20, 4.0f, 1.5f, 0);
        }
    }
    g->Regroup();
    g_106adef0.Changed(g->m_14);
}

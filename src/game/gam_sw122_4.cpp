// swarm worker 122: player use actions, AI report, animation pool
#include <windows.h>
#include <stdlib.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
class c_ske_skelet;
class c_ske_stream;
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *out);
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long n);

struct s_GAM_animInfo122 { int _00[2]; float m_fps; unsigned int m_frames; };
struct s_GAM_animW122 { int m_0; s_GAM_animInfo122 **m_4; };
extern s_GAM_animW122 *g_10804014[];

class c_GAM_player;
class s_GAM_PL_678 {
public:
    void ForceLook(c_Vector3 *at, float time, int pitch, int id); // 0x101a9fb0
    void Func_101a38c0();                           // 0x101a38c0
    void Func_10197410();                           // 0x10197410
    void Func_1019e9e0(int a);                      // 0x1019e9e0

    c_GAM_player *m_0;
    int _004[0x8d];
    int m_238;
    float m_23c;
    int _240;
    int m_244;
    int _248[0xd];
    int m_27c;
    int _280[0x291];
    int m_cc4;
};

struct s_GAM_skel122 { c_ske_skelet *m_0; };

class c_GAM_6ad4b8 {
public:
    int SpeachDone(c_GAM_player *s, int a);         // 0x100c5550
};
extern c_GAM_6ad4b8 g_106ad4b8;

struct s_GAM_route122 { char _00[0x88]; };
struct s_GAM_ent920 { int _00[5]; int m_14; };
class c_GAM_group8 {
public:
    void Regroup();                                 // 0x100c7710
};
class c_GAM_teamTab {
public:
    void Func_100c5d70(int p);                      // 0x100c5d70
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
    int Func_100c6020(c_GAM_player *p, c_Vector3 *pos, int *mode, int *run, int *a, s_GAM_route122 *route); // 0x100c6020
};
extern float g_106adef0[10][10];
void GAM_GetCurGroupAI(c_GAM_player **out, unsigned int *count); // 0x100ce4c0
void GAM_101a2d80();                                // 0x101a2d80
void GAM_SubtitleAdd(unsigned short *text, unsigned short *name, c_GAM_player *pl, int a4, int a5, float *time, float len, int a8, int a9); // 0x10118ee0

void GAM_100d9da0(unsigned int id, char *name);     // 0x100d9da0
void GAM_10163d80(int *to, int *v);                 // 0x10163d80
void SC_P_Speech2(int *pl, unsigned long id, float *time); // 0x101ba6c0
class c_GAM_sndQ {
public:
    float Play(int a, int *b);                      // 0x101ac350
};
extern c_GAM_sndQ g_10803618;
extern int g_10777d28;
extern c_GAM_player *g_1080d458;
extern HANDLE g_1077774c;

class c_GAM_player {
public:
    void USE_GiveAmmo(c_GAM_player *who);           // 0x1017ab70
    void Func_1017ada0();                           // 0x1017ada0
    void Resupply(int full, int extra);             // 0x10187fe0

    inline c_Vector3 GetNeckPos()
    {
        c_Vector3 v;
        if (!SKE_GetBoneEndLoc(m_378->m_0, 0xb, &v))
            COM_message("c_GAM_player::GetWorldNeckPos() failed");
        return v;
    }

    int _000[2];
    int m_8;
    int _00c;
    int m_10;
    int _014[0x2d];
    unsigned int m_c8;
    int _0cc[0x10];
    int *m_10c;
    int _110[0x86];
    float m_328;
    int _32c[0x13];
    s_GAM_skel122 *m_378;
    int _37c[0xbf];
    s_GAM_PL_678 *m_678;
    int _67c[3];
    int m_688;
    float m_68c;
    int m_690;
    c_GAM_player *m_694;
    int _698[0x108];
    float m_ab8;
    int _abc[0x6a];
    float m_c64;
    float m_c68;
    char *m_c6c;
    int m_c70;
};

// STUB: GAME 0x1017ab70 register allocation, branch order
void c_GAM_player::USE_GiveAmmo(c_GAM_player *who)
{
    if (m_68c > 0.0f)
        return;
    m_688 = 3;
    m_694 = who;
    if (who->m_328 == 2.0f || !(who->m_328 < 1.0f))
        m_690 = 0x2d6;
    else
        m_690 = 0x2d5;
    s_GAM_animW122 *a = g_10804014[m_690];
    if (a) {
        s_GAM_animInfo122 *info = *a->m_4;
        m_68c = (float)(info->m_frames - 1) / info->m_fps;
        m_ab8 = m_68c + 0.5f;
        GAM_100d9da0(0x3e, "G\\WEAPONS\\VvH_Ammo\\VvH_Ammo_3pv.BES");
        if (m_690 == 0x2d5) {
            if (!m_c6c) {
                *(int *)&m_c64 = 0x3ee66666;
                *(int *)&m_c68 = 0x3f1eb853;
                m_c70 = 0x3e;
                m_c6c = "G\\WEAPONS\\VvH_Ammo\\Eqp\\vvh_ammo_letfhand.eqp";
            }
        } else {
            if (!m_c6c) {
                *(int *)&m_c64 = 0x3f051eb8;
                *(int *)&m_c68 = 0x3f2b8520;
                m_c70 = 0x3e;
                m_c6c = "G\\WEAPONS\\VvH_Ammo\\Eqp\\vvh_ammo_letfhand.eqp";
            }
        }
    } else
        m_68c = 1.0f;
    if (g_10777d28 == 1)
        GAM_10163d80(m_10c, who->m_10c);
    else
        who->Resupply(0, 0);
    if (m_678) {
        c_Vector3 at = who->GetNeckPos();
        m_678->ForceLook(&at, m_68c, 0, 1);
    }
    if (this == g_1080d458)
        g_10803618.Play(2, 0);
    if (!g_10777d28 && who == g_1080d458 && m_10 == 3 && !m_8)
        SC_P_Speech2(m_10c, rand() % 8 + 0x154a, 0);
}

inline void GAM_Say122(char *s, c_GAM_player *p)
{
    GAM_SubtitleAdd(UNI_AnsiToUniBuf(s, 9), (unsigned short *)((char *)p->m_10c + 0x48), p, 0, 0, 0, 4.0f, 0, 0);
}

static __forceinline void GAM_SetWait122(s_GAM_PL_678 *s, float t)
{
    s->m_244 = 0;
    s->m_23c = t;
}

// FUNCTION: GAME 0x1017ada0
void c_GAM_player::Func_1017ada0()
{
    int mode;
    if (m_678->m_238 == 2)
        mode = (m_c8 & 0x40) ? 2 : 1;
    else
        mode = 0;
    if (g_106ad4b8.SpeachDone(this, mode))
        return;
    switch (mode) {
    case 0: {
        s_GAM_ent920 *g = ((c_GAM_teamTab *)g_106adef0)->Func_100c5e00();
        unsigned int count = 6;
        c_GAM_player *list[6];
        GAM_GetCurGroupAI(list, &count);
        for (unsigned int i = 0; i < count; i++) {
            s_GAM_PL_678 *s = list[i]->m_678;
            if (s->m_27c == 1) {
                s->Func_101a38c0();
                s->Func_10197410();
                s->m_cc4 = 0;
                s->Func_1019e9e0(2);
                *(int *)((char *)s->m_0 + 0xc58) = 0;
            }
        }
        ((c_GAM_group8 *)g)->Regroup();
        ((c_GAM_teamTab *)g_106adef0)->Func_100c5d70(g->m_14);
        s_GAM_route122 route;
        c_Vector3 pos;
        int m, run, x;
        ((c_GAM_teamTab *)g_106adef0)->Func_100c6020(this, &pos, &m, &run, &x, &route);
        GAM_SetWait122(m_678, 0.5f);
        if (m_c8 & 0x40)
            GAM_Say122("Jeste nejsme po kupe, radsi na ne pockam.", this);
        else
            GAM_Say122("Uz valim.", this);
        break;
    }
    case 1:
        GAM_101a2d80();
        GAM_SetWait122(m_678, -1.0f);
        GAM_Say122("Ok, sem jak prkno.", this);
        break;
    case 2:
        GAM_Say122("Cekam na zbytek, sefe.", this);
        break;
    }
}

class s_GAM_selfFree {
public:
    void Free(int self);                            // 0x10085f80
};
struct s_GAM_poseSet122 {
    int m_0;
    c_ske_stream *m_4;
    s_GAM_selfFree *m_8;
    void Set(c_ske_stream *anim, s_GAM_selfFree *obj)
    {
        m_4 = anim;
        m_8 = obj;
    }
};
extern s_GAM_poseSet122 *g_10804fb4[5];

struct s_GAM_a18Item {
    void *m_mem;
    c_ske_stream *m_anim;
    int m_active;
    s_GAM_selfFree *m_obj;
};

struct s_GAM_a18Ply { int _000[0x18b]; int m_62c; };

class c_GAM_a18 {
public:
    void Tick(float dt, c_GAM_player *p);           // 0x1017ee00

    s_GAM_a18Item m_items[5];
    int m_50;
    float m_54;
};

inline int GAM_HasId122(c_GAM_player *p, int id)
{
    unsigned int num = *(unsigned int *)((char *)p + 0x500);
    for (unsigned int i = 0; i < num; i++)
        if (*(int *)((char *)p + 0x50c + i * 0x20) == id)
            return 1;
    return 0;
}

static __forceinline void SetPair(c_ske_stream **q, c_ske_stream *anim, s_GAM_selfFree *obj)
{
    q[0] = anim;
    q[1] = (c_ske_stream *)obj;
}

// FUNCTION: GAME 0x1017ee00
void c_GAM_a18::Tick(float dt, c_GAM_player *p)
{
    unsigned int i;
    for (i = 0; i < 5; i++) {
        int id = i + 0x3e8;
        if (m_items[i].m_active && *(int *)((char *)p + 0x62c) != id && !GAM_HasId122(p, id)) {
            if (m_items[i].m_mem) {
                HeapFree(g_1077774c, 0, m_items[i].m_mem);
                m_items[i].m_mem = 0;
            }
            if (m_items[i].m_anim) {
                ISKE_Release_c_AnimData(m_items[i].m_anim);
                m_items[i].m_anim = 0;
            }
            if (m_items[i].m_obj) {
                m_items[i].m_obj->Free(1);
                m_items[i].m_obj = 0;
            }
            m_items[i].m_active = 0;
        }
    }
    for (i = 0; i < 5; i++)
        if (m_items[i].m_anim)
            SetPair(&g_10804fb4[i]->m_4, m_items[i].m_anim, m_items[i].m_obj);
    int n = m_50;
    if (n == -1)
        return;
    if (!m_items[n].m_mem) {
        m_50 = -1;
        return;
    }
    s_GAM_animInfo122 *info = *(s_GAM_animInfo122 **)m_items[n].m_anim;
    float len = (float)(info->m_frames - 1) / info->m_fps;
    m_54 += dt;
    if (m_54 < len)
        return;
    switch (n) {
    case 1:
        break;
    default:
        if (len > 0.0f) {
            do
                m_54 -= len;
            while (m_54 >= len);
        } else
            m_54 = 0;
        return;
    }
    m_50 = -1;
    if (m_items[0].m_anim)
        m_items[0].m_active = 1;
    if (m_items[1].m_anim)
        m_items[1].m_active = 1;
    p->m_328 = 1.0f;
    *(int *)((char *)p + 0x30c) = 0;
    *(int *)((char *)p + 0x310) = 0;
    *(int *)((char *)p + 0x314) = 0;
    *(int *)((char *)p + 0x318) = 0;
    *((char *)p + 0x31c) = 0;
    *(int *)((char *)p + 0x320) = 0;
    *(int *)((char *)p + 0x324) = 0;
    if (!*(int *)((char *)p + 0x6e4))
        *(float *)((char *)p + 0x6e8) = *(float *)((char *)p + 0x6e8) > 4.0f ? *(float *)((char *)p + 0x6e8) : 4.0f;
    else {
        *(int *)((char *)p + 0x6e4) = 0;
        *(float *)((char *)p + 0x6e8) = 4.0f;
    }
    *(int *)((char *)p + 0x500) = 0;
}

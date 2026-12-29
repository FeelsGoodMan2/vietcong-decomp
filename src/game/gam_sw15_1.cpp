// Network traffic status, bot fire control, walk test, kick timers, inventory check, animation blend, wind sources, item create.
#include <windows.h>
#include <math.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector2 { public: float x, y; };
class c_Vector3 { public: float x, y, z; };
struct s_sphere { c_Vector3 m_pos; float m_r; };
inline float V_LenSq(float x, float y, float z) { return x * x + y * y + z * z; }
inline float V_Len3(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float V_LenSq(const c_Vector3 &v) { return V_LenSq(v.x, v.y, v.z); }
inline float V_LenP(const c_Vector3 *v)
{
    float r = V_Len3(v->x, v->y, v->z);
    return r;
}
inline float V_Len(const c_Vector3 &v)
{
    float z = v.z;
    float y = v.y;
    float x = v.x;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float V_DistR(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float V_DistSqR(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Scale(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline c_Vector3 V_Div(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x / f;
    r.y = a.y / f;
    r.z = a.z / f;
    return r;
}

struct s_COM_wp_blocker;
struct s_REN_VideoOpt { int _00[11]; int m_2c; };
class c_ske_stream;
__declspec(dllimport) int COM_MAI_Get(float x, float y, float *z);
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();
__declspec(dllimport) int REN_sphere_visible(s_sphere *s);
__declspec(dllimport) void CNS_AddTxt(char *txt);
__declspec(dllimport) int COM_WP_Blockers_CollideLine(c_Vector3 *a, c_Vector3 *b, unsigned long n, s_COM_wp_blocker *w);
__declspec(dllimport) int COM_MAI_CanWalk(c_Vector2 *a, c_Vector2 *b, float r);
__declspec(dllimport) unsigned long COM_HELI_GetMwos(s_sphere *s, float *f, unsigned long n);
__declspec(dllimport) char *SCR_GetExecError(int h);
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

#pragma pack(push, 1)
struct s_GAM_msg2 { char m_type; char m_1; };
struct s_GAM_msg9 { char m_type; int m_1; int m_5; };
struct s_GAM_msg17 { char m_type; int m_1; int m_5; int m_9; int m_d; };
struct s_GAM_msg14 { char m_type; char m_1; char m_2[18]; };
struct s_GAM_createMsg {
    char m_type;
    int m_1;
    int m_5;
    c_Vector3 m_pos;
    c_Vector3 m_v1;
    c_Vector3 m_v2;
    c_Vector3 m_v3;
    unsigned int m_len;
    unsigned int m_flags;
    unsigned char m_41;
    char m_data[1];
};
#pragma pack(pop)

struct s_GAM_state { int _00; int m_4; };
class c_GAM_srvInv {
public:
    int Check(int type);                            // 0x10168e30
    void Reload(int slot);                          // 0x10168670
    void DoReload(int slot, int b);                 // 0x10168190
    void Update(float dt);

    struct s_GAM_mpPl *m_0;
    struct { int m_id; int m_4; float m_8; float m_c; int m_10; } m_slots[20];
    int _194[16];
    float m_1d4;
    int m_1d8;
    float m_1dc;
    unsigned int m_1e0;
    struct s_hit { int m_id; float m_t; } m_1e4[8];
    unsigned int m_224;
    s_hit m_228[8];
};
struct s_GAM_mpPl {
    int m_id;
    int _04[9];
    char m_name[0xcc];              // +0x28
    s_GAM_state *m_f4;
    int _f8[0xba2];
    unsigned int m_2f80;
    int _2f84[44];
    c_GAM_srvInv m_3034;
};
struct s_GAM_cliRec {
    int _00[2];
    int m_id;
    int _0c[4];
    char m_1c[16];
    float m_2c;
    int _30;
    float m_34;
    int _38[2];
};
struct s_GAM_cliTab {
    unsigned int m_num;
    s_GAM_cliRec m_rec[64];
};
class c_GAM_banList {
public:
    void Add(char *name, char *ip, char *id, float secs, int kind); // 0x10141940
};
struct s_GAM_kick { int m_id; float m_time; char m_c; };
class c_GAM_kicks {
public:
    void Add(int id, char c)
    {
        if (m_count < 64) {
            unsigned int i;
            for (i = 0; i < m_count; i++)
                if (m_e[i].m_id == id)
                    break;
            if (i == m_count) {
                m_e[m_count].m_id = id;
                m_e[m_count].m_time = 15.0f;
                m_e[m_count].m_c = c;
                m_count++;
            }
        }
    }
    unsigned int m_count;
    s_GAM_kick m_e[64];
};
class c_GAM_netA { public: void Send(int to, void *msg, int len, int flags); }; // 0x10149c80
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800

extern HANDLE g_1077774c;
extern int g_10777d28;
extern unsigned int g_10777ef4;
extern unsigned int g_10777ef8;
extern unsigned int g_10777efc;
extern c_GAM_banList g_107793a0;
extern c_GAM_netA g_107793b0;
extern s_GAM_msg2 g_107ad07e;
extern s_GAM_mpPl *g_107ae9c8[64];
extern s_GAM_cliTab g_107bf210;
extern c_GAM_kicks g_107c03b0;
extern s_GAM_msg9 g_107c0c10;
extern s_GAM_msg17 g_107cfba0;
extern s_GAM_mpPl *g_107c0fa0;
extern unsigned int g_107c0fb4;
extern char g_1021e8fc[];

inline s_GAM_mpPl *GAM_FindPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}
inline char *GAM_PlName(int id)
{
    s_GAM_mpPl *p = GAM_FindPl(id);
    return p ? p->m_name : 0;
}
inline char *GAM_PlNameE(int id)
{
    s_GAM_mpPl *p = GAM_FindPl(id);
    return p ? p->m_name : g_1021e8fc;
}

// FUNCTION: GAME 0x1016b6c0
int GNET_CLN_TraficStatus(int from, unsigned char *m)
{
    char num[64];
    char buf[256];
    char txt[256];
    int k;
    switch (m[1]) {
    default:
        COM_message("GNET_CLN_TraficStatus() - unknown message");
        return 0;
    case 1:
        {
            int id;
            k = 2;
            CNS_AddTxt("Server full status");
            do {
                id = *(int *)(m + k);
                if (id) {
                    sprintf(buf, " %d - %d / %d [ %d / %d ] - %2.1f (%s)", id, *(int *)(m + k + 8), *(int *)(m + k + 12), *(int *)(m + k + 16), *(int *)(m + k + 20), *(float *)(m + k + 4), GAM_PlNameE(id));
                    CNS_AddTxt(buf);
                    k += 24;
                }
            } while (id);
            k += 4;
            strcpy(buf, "SrvFps: ");
            for (unsigned int i = 0; i < 10; i++) {
                sprintf(num, "%d", m[k]);
                strcat(buf, num);
                if (i < 9)
                    strcat(buf, " - ");
                k++;
            }
            CNS_AddTxt(buf);
            return k;
        }
    case 0:
        {
            unsigned int flow, drop, sent, lost;
            CNS_AddTxt("Server");
            drop = *(int *)(m + 18);
            flow = *(int *)(m + 14);
            lost = *(int *)(m + 10);
            sent = *(int *)(m + 6);
            sprintf(txt, " connection quality: %d%%", (int)((1.0f - (*(float *)(m + 2))) * 100.0f));
            CNS_AddTxt(txt);
            sprintf(txt, " sent: %d bytes", sent);
            CNS_AddTxt(txt);
            float v = (float)lost * 100.0f / (float)sent;
            sprintf(txt, " dropped: %d bytes (%1.2f%%)", lost, v);
            CNS_AddTxt(txt);
            sprintf(txt, " current flow/drop: %d/%d bytes/sec", flow, drop);
            CNS_AddTxt(txt);
            sprintf(buf, "  rp: %dms", timeGetTime() - g_107c0fb4);
            CNS_AddTxt(buf);
            return 22;
        }
    }
}

class c_GAM_spots { public: int GetBest(c_Vector3 *out); int _00[5]; }; // 0x10193600
struct s_GAM_itemA { int _00[48]; int m_c0; };
class c_GAM_botFire;
class c_GAM_player {
public:
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    int _00;
    int m_4;
    int _08[0xec];
    int m_3b8;
    int _3bc[0x23];
    s_GAM_itemA *m_448;
    int _44c[0x8b];
    c_GAM_botFire *m_678;
};
class c_GAM_botFire {
public:
    int Func_10198cb0(float *a);                    // 0x10198cb0
    void Update(float dt);

    c_GAM_player *m_0;
    int _04[0xc5];
    c_GAM_spots m_318;
    int m_32c;
    int _330[0x215];
    float m_b84;
    int _b88[0x1f];
    unsigned int m_c04;
    float m_c08;
    int m_c0c;
    c_Vector3 m_c10;
    int _c1c[5];
    int m_c30;
    float m_c34;
    float m_c38;
    int _c3c[12];
    int m_c6c;
};

// STUB: GAME 0x101993f0 ecx/edx rotation after GetBest
void c_GAM_botFire::Update(float dt)
{
    c_Vector3 v;
    c_GAM_player *p = m_0;
    if (p->m_3b8 != 0x3b && p->m_3b8 != 0x32) {
        if (m_c04 == 4)
            goto stop;
        return;
    }
    if (!m_32c && m_c04 < 2)
        return;
    switch (m_c04) {
    case 0: {
        int r;
        if (!m_c30)
            return;
        if (m_c38 > 0.0f) {
            m_c38 -= dt;
            return;
        }
        m_c08 -= dt;
        if (m_c08 > 0.0f)
            return;
        m_c08 = ((rand() * 6.103701889514923e-05f - 1.0f) * 0.2f + 1.0f) * m_b84;
        r = m_318.GetBest(&v);
        if (m_c0c && r && V_Dist(v, m_c10) < 4.0f) {
            m_c04 = 1;
            m_c10 = v;
            return;
        }
        m_c0c = r;
        if (r)
            m_c10 = v;
        return;
    }
    case 1:
        if (Func_10198cb0(0)) {
            m_c30 = m_c30 - 1;
            m_c38 = m_c34;
            return;
        }
        m_c0c = 0;
        return;
    case 3:
        m_c04 = 4;
        m_c08 = 1.0f;
        if (!p->m_448 && p->m_4 == 3 && p->m_678->m_c04 < 2) {
            p->SelectWeapon(2);
            if (!p->m_448) {
                p->SelectWeapon(1);
                if (!p->m_448)
                    p->SelectWeapon(0);
            }
        }
        p->m_448->m_c0 = 3;
        return;
    case 4:
    stop:
        m_c08 -= dt;
        if (m_c08 > 0.0f)
            return;
        p->SelectWeapon(m_c6c);
        m_c04 = 0;
        return;
    }
}

static __forceinline c_Vector3 V_AddVal(c_Vector3 a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// FUNCTION: GAME 0x101921a0
int GAM_CanWalkTo(c_Vector2 *a, c_Vector2 *b, unsigned long n, s_COM_wp_blocker *w)
{
    c_Vector3 p, q, d, v1, v2;
    float len, t, t2;
    p.x = a->x;
    p.y = a->y;
    q.x = b->x;
    q.y = b->y;
    if (!COM_MAI_CanWalk((c_Vector2 *)&p, (c_Vector2 *)&q, 0.5f))
        return 0;
    if (!COM_MAI_Get(p.x, p.y, &p.z))
        return 0;
    if (!COM_MAI_Get(q.x, q.y, &q.z))
        return 0;
    len = V_DistR(p, q);
    d = V_Div(V_Sub(q, p), len);
    for (t = 0.0f; t < len; t += 5.0f) {
        t2 = t + 5.0f;
        if (t2 > len)
            t2 = len;
        v1 = V_Add(p, V_Scale(d, t));
        v2 = V_AddVal(p, V_Scale(d, t2));
        if (!COM_MAI_Get(v1.x, v1.y, &v1.z))
            return 0;
        if (!COM_MAI_Get(v2.x, v2.y, &v2.z))
            return 0;
        v2.x -= v1.x;
        v2.y -= v1.y;
        v2.z -= v1.z;
        if (COM_WP_Blockers_CollideLine(&v1, &v2, n, w))
            return 0;
    }
    return 1;
}

inline void GAM_KickMsg(int id, char why)
{
    g_107ad07e.m_type = 0x4d;
    g_107ad07e.m_1 = why;
    GAM_NetSend(id, &g_107ad07e, 2, 1, 0);
}
inline void GAM_KickInfo(int id, int why)
{
    g_107c0c10.m_type = 0x55;
    g_107c0c10.m_1 = why;
    g_107c0c10.m_5 = id;
    GAM_NetSend(2, &g_107c0c10, 9, 1, 0);
}

// FUNCTION: GAME 0x10165e70
void GAM_UpdateAutoKick(float dt)
{
    for (unsigned int i = 0; i < g_107bf210.m_num; i++) {
        s_GAM_cliRec *r = &g_107bf210.m_rec[i];
        if (g_107c0fa0 && r->m_id == g_107c0fa0->m_id)
            continue;
        if (g_10777ef4 && r->m_2c + 0.01f >= g_10777ef4) {
            if (g_10777ef8 > 0)
                g_107793a0.Add(GAM_PlName(r->m_id), 0, r->m_1c, g_10777ef8 * 3600.0f, 5);
            GAM_KickMsg(r->m_id, 5);
            GAM_KickInfo(r->m_id, 5);
            g_107c03b0.Add(r->m_id, 5);
            r->m_2c = 0.0f;
        }
        if (g_10777efc > 0) {
            s_GAM_mpPl *p = GAM_FindPl(r->m_id);
            if (p && p->m_2f80 >= g_10777efc) {
                r->m_34 += dt;
                if (r->m_34 > 40.0f) {
                    r->m_34 = 0.0f;
                    GAM_KickMsg(r->m_id, 6);
                    GAM_KickInfo(r->m_id, 6);
                    g_107c03b0.Add(r->m_id, 6);
                }
            } else {
                r->m_34 -= dt;
                if (r->m_34 < 0.0f)
                    r->m_34 = 0.0f;
            }
        }
    }
}

struct s_GAM_wpAmmo { int _00; int m_id; int _08[39]; };
struct s_GAM_wpMode { int _00[45]; unsigned int m_num; s_GAM_wpAmmo *m_ammo; int _bc[2]; };
struct s_GAM_wpDef { int _00[68]; unsigned int m_110; s_GAM_wpMode *m_114; };
extern s_GAM_wpDef *g_10830024[0xa0];

inline int GAM_HasAmmo(c_GAM_srvInv *v, int id)
{
    for (unsigned int j = 0; j < 20; j++) {
        if (v->m_slots[j].m_id) {
            s_GAM_wpDef *w = g_10830024[v->m_slots[j].m_id];
            if (w)
                for (unsigned int k = 0; k < w->m_110; k++)
                    for (unsigned int l = 0; l < w->m_114[k].m_num; l++)
                        if (w->m_114[k].m_ammo[l].m_id == id)
                            return 1;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10167eb0
void c_GAM_srvInv::Update(float dt)
{
    unsigned int i;
    if (g_10777d28 != 1 || !m_0 || !m_0->m_f4 || m_0->m_f4->m_4 == 3)
        return;
    m_1dc += dt;
    for (i = 0; i < m_1e0; i++) {
        m_1e4[i].m_t += dt;
        if (m_1e4[i].m_t > 15.0f) {
            m_1e4[i] = m_1e4[--m_1e0];
            i--;
        }
    }
    for (unsigned int n = 0; n < m_224; n++) {
        int id = m_228[n].m_id;
        if (GAM_HasAmmo(this, id)) {
            m_228[n] = m_228[--m_224];
            n--;
        } else {
            m_228[n].m_t += dt;
            if (m_228[n].m_t > 15.0f) {
                s_GAM_msg14 b;
                b.m_type = 4;
                b.m_1 = (char)m_228[n].m_id;
                for (unsigned int j = 0; j < 10; j++)
                    b.m_2[j] = (char)m_slots[j].m_id;
                g_107793b0.Send(m_0->m_id, &b, 12, 0);
                m_224 = 0;
            }
        }
    }
    for (unsigned int s = 0; s < 20; s++) {
        if (m_slots[s].m_id) {
            m_slots[s].m_c += dt;
            if (m_slots[s].m_8 > 0.0f) {
                m_slots[s].m_8 -= dt;
                if (m_slots[s].m_8 <= 0.0f)
                    Reload(s);
            }
        }
    }
    if (m_1d4 > 0.0f) {
        m_1d4 -= dt;
        if (m_1d4 <= 0.0f)
            DoReload(m_1d8, 0);
    }
}

struct s_GAM_aeMsg { int m_00; int _04[2]; int m_0c; int m_10; float m_14; float m_18; };
struct s_GAM_aeScr { int m_disabled; int _04; int m_elapsed; int m_script; int _10[2]; int m_param3; };
extern unsigned int g_1080d454;
extern s_GAM_aeScr *g_10802e18[];
static inline void GAM_PlScript_DoAnimEnd(s_GAM_aeScr *s)
{
    if (!s->m_disabled) {
        s_GAM_aeMsg m;
        m.m_00 = 3;
        m.m_0c = s->m_param3;
        m.m_10 = s->m_elapsed;
        m.m_14 = 0;
        m.m_18 = 0;
        COM_EXCP_SetProc(0, 0x63d6e2);
        COM_EXCP_SetProc(7, 0x63d6e2);
        void *r = SCR_ExecScript(s->m_script, &m);
        COM_EXCP_SetProc(0, 0x63d6e3);
        COM_EXCP_SetProc(7, 0x63d6e3);
        if (!r)
            COM_message("c_GAM_PlScript::DoAnimEnd: %s", SCR_GetExecError(s->m_script));
    }
}
struct s_GAM_animInfo { int _00[2]; float m_fps; unsigned int m_frames; };
struct s_GAM_anim { s_GAM_animInfo *m_0; };
class c_GAM_animPl;
class c_GAM_animSnd {
public:
    void Play(c_GAM_animPl *p, float a, float b, float len, int once); // 0x10177250
    void Free(int f);                               // 0x10085f80
};
class c_GAM_animTrk {
public:
    void End(c_GAM_animPl *p);
    void Update(float dt, c_GAM_animPl *p);
    float Len() { return m_0->m_0->m_frames / m_0->m_0->m_fps; }
    float End1() { return (m_0->m_0->m_frames - 1) / m_0->m_0->m_fps; }
    void Release()
    {
        if (m_4) {
            if (m_0) {
                ISKE_Release_c_AnimData((c_ske_stream *)m_0);
                m_0 = 0;
            }
            if (m_4) {
                HeapFree(g_1077774c, 0, m_4);
                m_4 = 0;
            }
        } else
            m_0 = 0;
        if (m_1c) {
            m_1c->Free(1);
            m_1c = 0;
        }
    }
    s_GAM_anim *m_0;
    void *m_4;
    float m_t;
    int m_loop;
    float m_w;
    float m_14;
    int m_18;
    c_GAM_animSnd *m_1c;
};
class c_GAM_animPl {
public:
    void Update(float dt);
    int _00[0x43];
    int m_10c;
    int _110[0xec];
    c_GAM_animTrk m_4c0[2];
};
inline void c_GAM_animTrk::End(c_GAM_animPl *p)
{
    m_w = -m_w;
    if (m_w == -1.0f)
        m_w = -2.0f;
    if (p && m_18) {
        for (unsigned int i = 0; i < g_1080d454; i++) {
            if (g_10802e18[i]->m_param3 == p->m_10c) {
                GAM_PlScript_DoAnimEnd(g_10802e18[i]);
                return;
            }
        }
    }
}

inline void c_GAM_animTrk::Update(float dt, c_GAM_animPl *p)
{
    if (m_w >= 0.0f) {
        float end, len, t;
        m_w += dt * 8.0f;
        if (m_w > 1.0f)
            m_w = 1.0f;
        if (m_1c)
            m_1c->Play(p, m_t, m_t + dt, Len(), m_loop == 0);
        m_t += dt;
        t = m_t;
        end = End1();
        if (end <= t) {
            if (m_loop) {
                len = Len();
                if (len > 0.0f) {
                    while (m_t >= len)
                        m_t -= len;
                } else
                    m_t = 0.0f;
            } else {
                m_t = end;
                End(p);
            }
        }
    } else {
        m_w += dt * 8.0f;
        if (m_w >= 0.0f)
            Release();
    }
    if (m_0) {
        if (m_w < -1.0f)
            m_14 = 1.0f;
        else
            m_14 = (float)fabs(m_w);
    }
}

// STUB: GAME 0x10173400 animation length register rotation
void c_GAM_animPl::Update(float dt)
{
    for (int i = 0; i < 2; i++)
        if (m_4c0[i].m_0)
            m_4c0[i].Update(dt, this);
}

#define V4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define V16(p) V4(p##0) V4(p##1) V4(p##2) V4(p##3)
#define V64(p) V16(p##0) V16(p##1) V16(p##2) V16(p##3)
class c_GAM_drvW {
public:
    V16(a) V4(b) V4(c) V4(d)
    virtual c_Vector3 *GetCam();                    // +0x70
    virtual void e0(); virtual void e1(); virtual void e2();
    V64(f) V64(g) V16(h) V16(i) V4(j)
    virtual void l0(); virtual void l1(); virtual void l2();
        virtual void SetWind(s_sphere *s, float *f, unsigned int n); // +0x31c
};
struct s_GAM_plW { int _00[52]; c_Vector3 m_d0; c_Vector3 m_dc; };
extern c_GAM_drvW *g_1077748c;
extern float g_1080d484;
extern unsigned int g_1080c770;
extern s_GAM_plW *g_1080c774[];

// FUNCTION: GAME 0x101b6820
void GAM_UpdateGrassWind(float dt)
{
    if (!REN_GetVideoOpt()->m_2c) {
        g_1077748c->SetWind(0, 0, 0);
        return;
    }
    g_1080d484 -= dt;
    if (g_1080d484 > 0.0f)
        return;
    g_1080d484 = 0.1f;
    float dist[20];
    float str[20];
    s_sphere sph[20];
    s_sphere s;
    float d;
    unsigned int i, j, n;
    c_Vector3 cam = *g_1077748c->GetCam();
    for (i = 0; i < 20; i++)
        dist[i] = FLT_MAX;
    for (i = 0; i < g_1080c770; i++) {
        if (V_LenSq(g_1080c774[i]->m_dc) > 0.25f) {
            s.m_pos = g_1080c774[i]->m_d0;
            d = V_DistSqR(s.m_pos, cam);
            if (d < dist[9]) {
                s.m_r = 2.0f;
                if (REN_sphere_visible(&s)) {
                    for (j = 0; j < 10; j++) {
                        if (d < dist[j]) {
                            for (unsigned int k = 9; k > j; k--) {
                                dist[k] = dist[k - 1];
                                str[k] = str[k - 1];
                                sph[k] = sph[k - 1];
                            }
                            dist[j] = d;
                            sph[j].m_pos = s.m_pos;
                            sph[j].m_r = 0.3f;
                            { float l = V_LenP(&g_1080c774[i]->m_dc); str[j] = l; }
                        }
                    }
                }
            }
        }
    }
    for (n = 0; n < 10; n++)
        if (!(dist[n] < FLT_MAX))
            break;
    n += COM_HELI_GetMwos(&sph[n], &str[n], 20 - n);
    g_1077748c->SetWind(sph, str, n);
}

struct s_GAM_evt { int m_0; int m_4; int m_8; s_GAM_createMsg *m_c; int m_10; int m_14; };
class c_GAM_cb { public: void Push(s_GAM_evt *e); }; // 0x10112070
extern c_GAM_cb g_1071d050;
int GAM_NextId();                                   // 0x100cc9c0
void GAM_100cc2c0(int type, int id, c_Vector3 *pos, int len, char *data, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, int i, int j,
                  int k, int l, int m, int n); // 0x100cc2c0

// STUB: GAME 0x101614f0 load order of the second vector length
int GNET_SRV_CreateItem(int id, s_GAM_createMsg *m, int from, int *len)
{
    int nid, t;
    s_GAM_evt e;
    c_Vector3 *a, *b, *c;
    COM_EXCP_SetProc(0, 0xe3102);
    if (len)
        *len = m->m_len + 0x42;
    COM_EXCP_SetProc(0, 0xe3103);
    s_GAM_mpPl *p = GAM_FindPl(id);
    if (p && !p->m_3034.Check(m->m_1))
        return 0;
    if (m->m_1 == 0x94 && g_10777d28 == 1)
        return 0;
    nid = GAM_NextId();
    if (m->m_41) {
        g_107c0c10.m_type = 0x43;
        g_107c0c10.m_1 = m->m_41;
        g_107c0c10.m_5 = nid;
        GAM_NetSend(id, &g_107c0c10, 9, 1, 0);
    }
    e.m_0 = 0x12d;
    e.m_4 = id;
    e.m_8 = nid;
    e.m_c = m;
    e.m_10 = from;
    e.m_14 = 1;
    g_1071d050.Push(&e);
    if (!e.m_14)
        return 0;
    COM_EXCP_SetProc(0, 0xe3104);
    a = V_LenSq(m->m_v1) > 0.0f ? &m->m_v1 : 0;
    COM_EXCP_SetProc(0, 0xe3105);
    b = V_LenSq(m->m_v2) > 0.0f ? &m->m_v2 : 0;
    COM_EXCP_SetProc(0, 0xe3106);
    c = V_LenSq(m->m_v3) > 0.0f ? &m->m_v3 : 0;
    COM_EXCP_SetProc(0, 0xe3107);
    char *data = m->m_data;
    int who;
    COM_EXCP_SetProc(0, 0xe3108);
    who = m->m_41 ? id : 0;
    GAM_100cc2c0(m->m_1, nid, &m->m_pos, m->m_len, data, a, b, c, m->m_flags & 1, from, 0, 0, who, (unsigned char)m->m_flags);
    COM_EXCP_SetProc(0, 0xe3109);
    g_107cfba0.m_type = 0x33;
    if ((m->m_1 == 0x3b || m->m_1 == 0x32) && m->m_len > 0 && *(float *)data > 0.0f)
        t = m->m_1 == 0x3b ? -1 : -2;
    else
        t = m->m_1;
    COM_EXCP_SetProc(0, 0xe310a);
    g_107cfba0.m_1 = t;
    g_107cfba0.m_5 = nid;
    g_107cfba0.m_9 = m->m_5;
    g_107cfba0.m_d = id;
    COM_EXCP_SetProc(0, 0xe310b);
    GAM_NetSend(2, &g_107cfba0, 17, 1, 0);
    COM_EXCP_SetProc(0, 0xe310c);
    return nid;
}

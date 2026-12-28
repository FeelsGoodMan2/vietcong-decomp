// Swarm worker 99: order for a group, "should I attack" test, regrouping of a group.
#include <windows.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_GAM_vec3f {
public:
    c_GAM_vec3f Sub(float a, float b, float c) const; // 0x100249b0
    void Normalize();                               // 0x10025020
    float x, y, z;
};
struct I3D_CameraProp { int _0[0xf]; int m_3c; };

__declspec(dllimport) float CALC_DistPointPlane(c_Vector3 *p, c_Vector3 *a, c_Vector3 *n);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) I3D_CameraProp *REN_Get_REN_camera();
__declspec(dllimport) void *COM_SndCtrl_Create(void *p, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *c, unsigned long d, unsigned long e, unsigned long f, unsigned long g, unsigned long h);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);

class c_GAM_player;
class c_GAM_plScr {
public:
    unsigned long GotoPC();                         // 0x101aa910
    int _0[6];
    unsigned long m_18;
};
class s_GAM_PL_678 {
public:
    void Func_10197410();                           // 0x10197410
    void Func_101a2900(int mode, c_Vector3 *pos);   // 0x101a2900
    void Func_101a3780(c_GAM_player *p);            // 0x101a3780
    c_GAM_player *m_0;
    int _004[0x82];
    int m_20c;                                      // +0x20c
    int _210[2];
    c_GAM_player *m_218;                            // +0x218
    int _21c[7];
    int m_238;                                      // +0x238
    int _23c[4];
    int m_24c;                                      // +0x24c
    int _250[0xb];
    int m_27c;                                      // +0x27c
    int _280[0x2a];
    int m_328;                                      // +0x328
    int _32c[0x248];
    int m_c4c;                                      // +0xc4c
    float m_c50;
    int m_c54;
    int _c58[0x1b];
    int m_cc4;                                      // +0xcc4
    void Set_cc4(int v) { m_cc4 = v; }
};
class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int Is_2d0_Inside();                            // 0x1018cca0

    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int _14[0x3e];
    unsigned long m_10c;                            // +0x10c
    int _110[0x15a];
    s_GAM_PL_678 *m_678;                            // +0x678
};

void GAM_GetCurGroupAI(c_GAM_player **out, unsigned int *count); // 0x100ce4c0
void GAM_AiSay(c_GAM_player *p, int what, float a, float b, int c); // 0x101c1fa0
float GAM_SpeechMaxTimeId(int id);                  // 0x10118e30
void GAM_1011ed50(unsigned int i);                  // 0x1011ed50

struct s_GAM_e920sub {
    int _0[8];
    int m_20;
    int _24[0x1c2];
    int m_72c;
};
struct s_GAM_e920 {
    int _00[8];
    s_GAM_e920sub m_20;                             // +0x20
};
class c_GAM_e920Tab {
public:
    s_GAM_e920 *Get(int side, unsigned int i);      // 0x100c5dc0
};

extern float g_106adef0[10][10];
extern c_GAM_player *g_1080d458;
extern c_GAM_plScr *g_10802e18[];
extern unsigned int g_1080d454;
extern int g_10210e30[18];

static __forceinline unsigned long GAM_ScriptNext(c_GAM_player *p)
{
    for (unsigned int k = 0; k < g_1080d454; k++)
        if (g_10802e18[k]->m_18 == p->m_10c)
            return g_10802e18[k]->GotoPC();
    return 0;
}

// STUB: GAME 0x101a2650 register allocation
void GAM_101a2650(int n)
{
    c_GAM_player *list[6];
    unsigned int count = 6;
    GAM_GetCurGroupAI(list, &count);
    for (unsigned int i = 0; i < count; i++) {
        if (list[i]->m_10 == n && list[i]->m_678) {
            unsigned long r = GAM_ScriptNext(list[i]);
            if (list[i]->m_678->m_27c == 1) {
                if (r == 0) {
                    if (n == 1 && list[i]->m_678->m_328 == 0 && list[i]->m_678->m_238 == 2) {
                        for (unsigned int j = 0; j < count; j++) {
                            s_GAM_PL_678 *ai = list[j]->m_678;
                            ai->Set_cc4(0);
                            c_GAM_player *me = g_1080d458;
                            ai->Set_cc4(0);
                            ai->Func_10197410();
                            ai->m_218 = me;
                            ai->Func_101a2900(3, 0);
                            ai->Func_101a3780(g_1080d458);
                            GAM_AiSay(ai->m_0, 0x15, 4.0f, 1.5f, 0);
                        }
                    }
                    float t = (rand() * 6.10370189e-05f - 1.0f) * 0.3f + 1.2f;
                    s_GAM_PL_678 *ai = list[i]->m_678;
                    if (!(ai->m_c50 > 0.0f && t > ai->m_c50 && ai->m_c4c == 6)) {
                        ai->m_c4c = 6;
                        ai->m_c50 = t;
                        ai->m_c54 = 0;
                    }
                } else if (r >= 2) {
                    return;
                }
                GAM_1011ed50(n);
                s_GAM_e920sub *e = &((c_GAM_e920Tab *)g_106adef0)->Get(g_1080d458->m_8, g_1080d458->m_c)->m_20;
                int k = e->m_20 ? (e->m_72c != 0) + 1 : 0;
                int id = g_10210e30[n * 3 + k];
                if (GAM_SpeechMaxTimeId((int)g_1080d458) < 0.1f) {
                    if (!REN_Get_REN_camera()->m_3c)
                        SNDS_PlaySound(COM_SndExt_GetPlayer(1), id, COM_SndCtrl_Create(0, 0xe, 0), 0xe, (unsigned long)g_1080d458, 0xc0007000, 0, 0);
                }
                return;
            }
        }
    }
}

class c_GAM_hidPts {
public:
    void Func_100c8220();                           // 0x100c8220
    void Func_100c8350();                           // 0x100c8350
    int _0;
    int m_4;                                        // flags
    float m_8x, m_8y, m_8z;                         // +0x8
    c_GAM_vec3f m_14;                               // +0x14
    int m_20;
    c_GAM_vec3f *Get() { return (m_4 & 1) ? &m_14 : 0; }
};
class c_GAM_ent920sub {
public:
    void Func_100c8570(c_Vector3 *pos, int a);      // 0x100c8570
};
struct s_GAM_ent920 {
    int _00[3];
    unsigned int m_c;                               // number of members
    c_GAM_player **m_10;
    int _14[3];
    c_GAM_hidPts m_20;
    int _44[0x237];
};
typedef char sz_ent[sizeof(s_GAM_ent920) == 0x920 ? 1 : -1];
struct s_GAM_sideT {
    unsigned int m_num;
    s_GAM_ent920 *m_ent;
    int _8[5];
};

class c_GAM_teamTab86 {
public:
    int Func_100c6b50(c_GAM_player *p, int kind, c_Vector3 *out); // 0x100c6b50
    int _00[0x67];
    s_GAM_sideT m_19c[2];
};

// STUB: GAME 0x100c6b50 vector temporaries and register allocation
int c_GAM_teamTab86::Func_100c6b50(c_GAM_player *p, int kind, c_Vector3 *out)
{
    if (!(m_19c[p->m_8].m_num > (unsigned int)p->m_c))
        return 0;
    s_GAM_ent920 *e = &m_19c[p->m_8].m_ent[p->m_c];
    c_Vector3 v;
    c_Vector3 *base;
    if (kind == 4) {
        c_Vector3 pos = p->Get_d0();
        c_Vector3 d;
        d.x = out->x - pos.x;
        d.y = out->y - pos.y;
        d.z = out->z - pos.z;
        v = d;
        float len = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (len > 0.0f) {
            float k = 1.0f / len;
            v.x = d.x * k;
            v.y = d.y * k;
            v.z = d.z * k;
        }
        base = out;
    } else {
        c_GAM_hidPts *s = &e->m_20;
        if (!(s->m_4 & 1)) {
            s->Func_100c8220();
            if (!s->m_20)
                return 0;
            s->Func_100c8350();
        }
        c_GAM_vec3f t = s->m_14.Sub(s->m_8x, s->m_8y, s->m_8z);
        v = *(c_Vector3 *)&t;
        ((c_GAM_vec3f *)&v)->Normalize();
        base = (c_Vector3 *)s->Get();
        if (!base)
            return 0;
    }
    float mine = CALC_DistPointPlane(p->GetPos(), base, &v);
    int n = 0;
    for (unsigned int i = 0; i < e->m_c; i++) {
        c_GAM_player *q = e->m_10[i];
        if (q != p && q->m_0 == 1 && q->m_678 && q->m_678->m_20c == kind) {
            float f = CALC_DistPointPlane(q->GetPos(), base, &v);
            switch (kind) {
            case 2:
                if (f < mine) {
                    if (++n == 3)
                        return 0;
                }
                break;
            case 1:
            case 4:
            case 5:
                if (f > mine) {
                    if (++n == 3)
                        return 0;
                }
                break;
            default:
                COM_message("c_GAM_PLAY_info::Battle_Attack_I_should: unknown mode: %d", kind);
                break;
            }
        }
    }
    return 1;
}

struct s_GAM_way { c_Vector3 m_0; int m_c; };
class c_GAM_group8 {
public:
    void Regroup();                                 // 0x100c7710
    int _00[3];
    unsigned int m_c;                               // +0xc
    c_GAM_player **m_10;
    c_GAM_player *m_14;                             // +0x14 leader
    int _18[2];
    c_GAM_ent920sub m_20;                           // +0x20
    int _24[0xc9];
    s_GAM_way m_348[63];                            // +0x348
    int _738[3];
    unsigned int m_744, m_748;                      // +0x744
    int _74c[0x56];
    unsigned int m_8a4;                             // +0x8a4
    unsigned int m_8a8;
    int _8ac;
    int *m_8b0;                                     // +0x8b0 order
    int *m_8b4;                                     // +0x8b4 spare

    __forceinline c_GAM_player *Member(int id)
    {
        for (unsigned int i = 0; i < m_c; i++)
            if (m_10[i]->m_10 == id)
                return m_10[i];
        return 0;
    }
    __forceinline s_GAM_way *Way() { return m_748 < m_744 ? &m_348[m_748] : 0; }
};

// STUB: GAME 0x100c7710 register allocation
void c_GAM_group8::Regroup()
{
    int newLeader = 0;
    for (unsigned int i = 0; i < m_8a4; i++) {
        int id = m_8b0[i];
        c_GAM_player *c = Member(id);
        if (c && !c->Is_2d0_Inside())
            continue;
        if (i == 0) {
            newLeader = 1;
            for (unsigned int j = 0; j < m_8a8; j++) {
                c_GAM_player *c2 = Member(m_8b4[j]);
                if (c2 && !c2->Is_2d0_Inside()) {
                    m_8b0[0] = m_8b4[j];
                    for (unsigned int k = 1; k < m_8a4; k++)
                        if (m_8b0[k] == m_8b0[0]) {
                            m_8b0[k] = id;
                            break;
                        }
                    break;
                }
            }
        } else {
            m_8a4--;
            for (unsigned int k = i; k < m_8a4; k++)
                m_8b0[k] = m_8b0[k + 1];
            i--;
        }
    }

    if (!m_8a4)
        return;

    c_GAM_player *leader = Member(m_8b0[0]);
    m_14 = leader;
    if (newLeader) {
        m_20.Func_100c8570(leader->GetPos(), 0);
        return;
    }

    float d;
    if (leader->m_678->m_24c)
        d = 100.0f;
    else
        d = 4.0f;

    if (Way()) {
        s_GAM_way *w = Way();
        c_Vector3 pos;
        pos = leader->Get_d0();

        float dx = w->m_0.x - pos.x;
        float dy = w->m_0.y - pos.y;
        float dz = w->m_0.z - pos.z;
        if (dx * dx + dy * dy + dz * dz < d)
            m_748++;
    }
}

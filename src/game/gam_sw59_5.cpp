// Multiplayer server: shot message of a client (checks, damage to players, forwarding to the other clients).
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
__forceinline c_Vector3 V_Mul(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
__forceinline c_Vector3 V_AddV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
__forceinline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline float V_LenV(c_Vector3 a) { return (float)sqrt(a.y * a.y + a.z * a.z + a.x * a.x); }
__forceinline float V_Len(const c_Vector3 &a) { return (float)sqrt(a.z * a.z + a.y * a.y + a.x * a.x); }
__forceinline float V_DistV(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
__forceinline float V_Dist(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out);

#pragma pack(push, 1)
struct s_GAM_netHit {               // 14 bytes
    unsigned char m_type;
    unsigned char m_flags;          // 1 = goes on
    unsigned int m_item;
    int m_id;
    float m_t;
};
struct s_GAM_netShot {
    char m_msg;
    unsigned int m_missile;
    int _05;
    c_Vector3 m_from;               // +0x09
    c_Vector3 m_dir;                // +0x15
    int m_who;                      // +0x21
    unsigned int m_num;
    s_GAM_netHit m_hit[1];          // +0x29
};
struct s_GAM_msg2b { unsigned char m_type; unsigned char m_1; };
struct s_GAM_msgS { unsigned char m_type; unsigned short m_1; };
struct s_GAM_hpItem { int m_area; float m_hp; };
struct s_GAM_msgHp {
    unsigned char m_type;
    float m_hp;
    int m_who;
    unsigned int m_num;
    s_GAM_hpItem m_items[1];
};
#pragma pack(pop)

struct s_GAM_area { char m_0; float m_4; int _08[2]; float m_10; int _14[2]; };
class s_GAM_PL_stats {
public:
    int IsBelowLimit();                             // 0x10191f80
    int _00[2];
    float m_8;
    float m_c;
    float m_10;
    int _14;
    unsigned int m_18;
    s_GAM_area *m_1c;
};
class s_GAM_PL_678 {
public:
    int IsCurPlayer();                              // 0x101a52d0
    int _00[0x2e3];
    float m_b8c;
};
class c_GAM_player {
public:
    int GetWeaponClass();                           // 0x10179710
    void SetAreaHP(unsigned int area, float hp, int quick); // 0x101893a0
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
    int Is_2d0_Inside();                            // 0x1018cca0
    int FindWeaponDef(int id);                      // 0x101ae8f0
    int _00[0xb4];
    s_GAM_PL_stats *m_2d0;
    int _2d4[0xe9];
    s_GAM_PL_678 *m_678;
};
class c_GAM_srvInv {
public:
    int CheckShot(int id);                          // 0x10168700
    int m_0;
};
class c_GAM_mpPl {
public:
    void SRV_DoDamage(float dmg, int by, int how, int b, int kill); // 0x101631a0
    int m_id;
    int _04[2];
    int m_c;
    int m_10;
    int m_14;
    int _18[2];
    int m_20;
    int _24[0x34];
    c_GAM_player *m_ply;            // +0xf4
    int _f8[0xf];
    c_Vector3 m_134;
    int _140[0xb78];
    float m_2f20;
    float m_2f24;
    int _2f28[0x12];
    float m_2f70;
    int _2f74[0x1d];
    int m_2fe8;                     // watched player
    int _2fec[0xd];
    float m_3020;
    int _3024[4];
    c_GAM_srvInv m_3034;
};
extern c_GAM_mpPl *g_107ae9c8[64];

inline c_GAM_mpPl *GAM_FindPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

class c_GNET_SrvStats {
public:
    short *PlInvMsl(int pl, unsigned int k);        // 0x10149c30
};
extern c_GNET_SrvStats g_107793b0;

struct s_GAM_cliRec { int m_id; int _04; unsigned char m_8; };
class c_GAM_cliRecs {
public:
    int Get(int id, unsigned char *out)
    {
        for (unsigned int i = 0; i < m_num; i++)
            if (m_recs[i].m_id == id) {
                if (out)
                    *out = m_recs[i].m_8;
                return 1;
            }
        return 0;
    }
    unsigned int m_num;
    s_GAM_cliRec m_recs[1];
};
extern c_GAM_cliRecs g_107c06b4;

struct s_GAM_kick { int _00[2]; int m_id; int _0c[8]; float m_2c; int _30[4]; };
class c_GAM_kicks {
public:
    void Add(int id, float v)
    {
        for (unsigned int i = 0; i < m_num; i++)
            if (m_recs[i].m_id == id) {
                m_recs[i].m_2c += v;
                if (m_recs[i].m_2c < -1.0f)
                    m_recs[i].m_2c = -1.0f;
                return;
            }
    }
    unsigned int m_num;
    s_GAM_kick m_recs[1];
};
extern c_GAM_kicks g_107bf210;

struct s_GAM_evShot { int m_0; int m_4; int m_8; s_GAM_netShot *m_c; };
class c_GAM_cb {
public:
    void Call(void *e);                             // 0x10112070
};
extern c_GAM_cb g_1071d050;

struct s_WEAP_missile { float Calc(float dist); };  // 0x101cd420
struct s_GAM_hurt { int m_id; c_GAM_player *m_ply; unsigned int m_num; char m_areas[16]; };

extern s_GAM_netShot g_1079e5f4;
extern s_GAM_msg2b g_107ad07e;
extern s_GAM_msgS g_107aedbd;
extern s_GAM_msgHp g_107c104c;
extern s_GAM_hurt g_107adc20[];
extern s_WEAP_missile *g_1082cec4[0x20];
extern c_GAM_player *g_1080d458;
extern int g_1020da7c;
extern int g_10777d2c;
extern int g_10777d88;
extern int g_107967f4;
extern int *g_107c0fa0;
extern float g_10800a4c;

int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800
int GAM_DecodeMissile(unsigned char *m, s_GAM_netShot *out); // 0x101560f0
void GAM_MISS_NetCame(s_GAM_netShot *m);            // 0x101cb4c0
void GAM_StatHit(int wpn, float hp, int first);     // 0x101d3cd0
void GAM_StatKill(c_GAM_mpPl *victim, c_GAM_mpPl *killer, int wpn, int part, unsigned int bone); // 0x101d3d10

// How much a listener needs of a shot: 0 all, 1 unreliable, 2 only the sound, 3 nothing.
__forceinline int GAM_ShotLevel(c_Vector3 *p, s_GAM_netShot *s)
{
    c_Vector3 near_;
    float d0 = V_DistV(*p, s->m_from);
    c_Vector3 e = V_Sub(*p, V_AddV(s->m_from, s->m_dir));
    CALC_NearestPointLineSegment(p, &s->m_from, &s->m_dir, &near_);
    float d1 = V_Dist(*p, near_);
    if (g_10800a4c * 1.5f < d0)
        return 3;
    if (V_Len(e) > 15.0f && d1 > 10.0f)
        return 2;
    if (d0 >= 5.0f && d1 >= 2.0f)
        return 1;
    return 0;
}
__forceinline int GAM_ShotFor(c_GAM_mpPl *c, s_GAM_netShot *s)
{
    if (c->m_c & 0x20)
        return 1;
    switch (c->m_20) {
    case 6: {
        c_GAM_mpPl *w = GAM_FindPl(c->m_2fe8);
        if (!w || !w->m_ply)
            return 3;
        int r = GAM_ShotLevel(w->m_ply->GetPos(), s);
        if (r < 1)
            r = 1;
        return r;
    }
    case 5:
        return GAM_ShotLevel(c->m_ply->GetPos(), s);
    default:
        return 3;
    }
}

// STUB: GAME 0x10156680 register and stack slot assignment
int GNET_SRV_CameMissile(int from, unsigned char *m)
{
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int num;
    int first;
    int rel;
    float f;
    c_GAM_player *ply;              // the last player that was hit, not set without a hit (as in the original)

    int len = GAM_DecodeMissile(m, &g_1079e5f4);
    f = V_LenV(g_1079e5f4.m_dir);
    c_GAM_mpPl *pl = GAM_FindPl(g_1079e5f4.m_who);
    if (!pl) {
        unsigned char state;
        g_107793b0.PlInvMsl(g_1079e5f4.m_who, 0);
        if (!g_107c06b4.Get(g_1079e5f4.m_who, &state))
            state = 0;
        g_107ad07e.m_type = 0x4d;
        g_107ad07e.m_1 = state;
        GAM_1014b800(g_1079e5f4.m_who, &g_107ad07e, sizeof(g_107ad07e), 1, 0);
        return len;
    }
    if (pl->m_2f24 > 0.15f) {
        g_107793b0.PlInvMsl(g_1079e5f4.m_who, 1);
        return len;
    }
    if (pl->m_3020 > 0.0f) {
        g_107793b0.PlInvMsl(g_1079e5f4.m_who, 2);
        return len;
    }
    if (!pl->m_3034.CheckShot(g_1079e5f4.m_missile)) {
        LG(3, "Invalid missile: %d", g_1079e5f4.m_who);
        g_107793b0.PlInvMsl(g_1079e5f4.m_who, 3);
        return len;
    }
    if (pl->m_10 == 4 && V_DistV(pl->m_134, g_1079e5f4.m_from) > 10.0f) {
        g_107793b0.PlInvMsl(g_1079e5f4.m_who, 4);
        return len;
    }
    s_GAM_evShot ev;
    ev.m_0 = 8;
    ev.m_4 = from;
    ev.m_8 = 1;
    ev.m_c = &g_1079e5f4;
    g_1071d050.Call(&ev);
    if (!ev.m_8) {
        g_107793b0.PlInvMsl(g_1079e5f4.m_who, 6);
        return len;
    }
    num = 0;
    first = 1;
    for (i = 0; i < g_1079e5f4.m_num; i++) {
        switch (g_1079e5f4.m_hit[i].m_type) {
        case 1: {
            c_GAM_mpPl *v = GAM_FindPl(g_1079e5f4.m_hit[i].m_id);
            if (!v || v->m_2f20 > 0.0f)
                break;
            if (pl->m_14 == v->m_14 && g_107967f4 && !g_10777d88)
                break;
            ply = v->m_ply;
            if (g_1020da7c != 2 && ply && ply->m_2d0->IsBelowLimit())
                break;
            if (g_1079e5f4.m_hit[i].m_item >= ply->m_2d0->m_18) {
                LG(2, "Hit to wrong pl area");
                g_107793b0.PlInvMsl(g_1079e5f4.m_who, 5);
                break;
            }
            int hard = 0;
            float dmg = g_1082cec4[g_1079e5f4.m_missile]->Calc(V_Len(V_Mul(g_1079e5f4.m_dir, g_1079e5f4.m_hit[i].m_t)));
            if (pl->m_ply && pl->m_ply->m_678)
                dmg *= pl->m_ply->m_678->m_b8c;
            dmg *= v->m_2f70;
            switch (g_1020da7c) {
            default:
                if (g_107967f4 && !v->m_ply->Is_2d0_08_NotPositive()) {
                    f = dmg * ply->m_2d0->m_1c[g_1079e5f4.m_hit[i].m_item].m_4;
                    if (f > v->m_ply->m_2d0->m_8)
                        f = v->m_ply->m_2d0->m_8;
                    if (pl->m_14 != v->m_14)
                        f = -f;
                    f /= v->m_ply->m_2d0->m_10;
                    int id = pl->m_id;
                    if (!g_107c0fa0 || *g_107c0fa0 != id)
                        g_107bf210.Add(id, f);
                }
                break;
            case 2:
                if (g_1080d458 && !g_1080d458->Is_2d0_08_NotPositive() && ply->m_678 && ply->m_678->IsCurPlayer()
                    && pl->m_ply != g_1080d458) {
                    if (g_10777d2c != 7) {
                        if (ply->GetWeaponClass() == 2) {
                            hard = 1;
                            dmg *= 0.2f;
                        }
                        float r = ply->m_2d0->m_8 / ply->m_2d0->m_10;
                        if (r > 0.0f && r < 0.5f) {
                            if (r < 0.1f)
                                r = 0.1f;
                            dmg *= r;
                        }
                    } else {
                        float r = ply->m_2d0->m_8 / ply->m_2d0->m_10;
                        if (r > 0.0f && r < 0.4f)
                            dmg *= 0.4f;
                    }
                }
                break;
            }
            f = dmg + ply->m_2d0->m_1c[g_1079e5f4.m_hit[i].m_item].m_10;
            ply->SetAreaHP(g_1079e5f4.m_hit[i].m_item, f, dmg > 120.0f);
            dmg *= ply->m_2d0->m_1c[g_1079e5f4.m_hit[i].m_item].m_4;
            int was = v->m_ply->Is_2d0_Inside();
            float hp = v->m_ply->m_2d0->m_8;
            if (g_1079e5f4.m_missile >= 0x17 && g_1079e5f4.m_missile <= 0x19)
                v->SRV_DoDamage(dmg, g_1079e5f4.m_who, 0xfe, g_1079e5f4.m_hit[i].m_item == 6, hard);
            else
                v->SRV_DoDamage(dmg, g_1079e5f4.m_who, 0xff, g_1079e5f4.m_hit[i].m_item == 6, hard);
            if (g_10777d2c == 7) {
                if (!was && v->m_ply->Is_2d0_Inside())
                    GAM_StatKill(v, pl, pl->m_ply->FindWeaponDef(g_1079e5f4.m_missile),
                                 ply->m_2d0->m_1c[g_1079e5f4.m_hit[i].m_item].m_0, g_1079e5f4.m_missile);
                if (hp > 0.0f && pl->m_ply == g_1080d458) {
                    if (dmg < hp)
                        hp = dmg;
                    GAM_StatHit(g_1080d458->FindWeaponDef(g_1079e5f4.m_missile), hp, first);
                    first = 0;
                }
            }
            for (k = 0; k < num; k++)
                if (g_107adc20[k].m_id == g_1079e5f4.m_hit[i].m_id)
                    break;
            if (k == num) {
                g_107adc20[k].m_id = g_1079e5f4.m_hit[i].m_id;
                g_107adc20[k].m_ply = ply;
                num++;
                g_107adc20[k].m_num = 1;
                g_107adc20[k].m_areas[0] = (char)g_1079e5f4.m_hit[i].m_item;
            } else {
                for (j = 0; j < g_107adc20[k].m_num; j++)
                    if (g_107adc20[k].m_areas[j] == (char)g_1079e5f4.m_hit[i].m_item)
                        break;
                if (j == g_107adc20[k].m_num) {
                    g_107adc20[k].m_areas[j] = (char)g_1079e5f4.m_hit[i].m_item;
                    g_107adc20[k].m_num++;
                }
            }
            break;
        }
        }
    }
    for (i = 0; i < num; i++) {
        s_GAM_hurt *u = &g_107adc20[i];
        unsigned int cnt = u->m_num;
        g_107c104c.m_type = 0x11;
        g_107c104c.m_hp = u->m_ply->m_2d0->m_8;
        g_107c104c.m_who = g_1079e5f4.m_who;
        s_GAM_hpItem *it = g_107c104c.m_items;
        g_107c104c.m_num = cnt;
        for (j = 0; j < cnt; j++) {
            it->m_area = u->m_areas[j];
            it->m_hp = ply->m_2d0->m_1c[it->m_area].m_10;
            it++;
        }
        GAM_1014b800(u->m_id, &g_107c104c, cnt * sizeof(s_GAM_hpItem) + 13, 1, 0);
    }
    m[0] = 0x10;
    c_GAM_mpPl *src = GAM_FindPl(from);
    if (src) {
        int remote = src->m_10 == 4;
        int local = 0;
        for (i = 0; i < 64; i++) {
            if (!g_107ae9c8[i])
                continue;
            int kind = g_107ae9c8[i]->m_10;
            if (remote) {
                if (kind == 2)
                    continue;
            } else if (kind != 4)
                continue;
            if (g_107ae9c8[i]->m_id == from)
                continue;
            for (k = 0; k < num; k++)
                if (g_107adc20[k].m_id == g_107ae9c8[i]->m_id)
                    break;
            if (i < num)            // the original compares i, not k
                rel = 1;
            else {
                unsigned int lvl = GAM_ShotFor(g_107ae9c8[i], &g_1079e5f4);
                kind = g_107ae9c8[i]->m_10;
                if (kind == 1 && lvl > 1)
                    lvl = 1;
                switch (lvl) {
                case 0:
                    rel = 2;
                    break;
                case 1:
                    rel = 0;
                    break;
                case 2:
                    g_107aedbd.m_type = 0x31;
                    g_107aedbd.m_1 = (unsigned short)g_1079e5f4.m_who;
                    GAM_1014b800(g_107ae9c8[i]->m_id, &g_107aedbd, sizeof(g_107aedbd), 0, 0);
                    continue;
                case 3:
                    continue;
                }
            }
            if (kind == 1)
                local = 1;
            GAM_1014b800(g_107ae9c8[i]->m_id, m, len, rel, 0);
        }
        if (remote && !local) {
            GAM_DecodeMissile(m, &g_1079e5f4);
            GAM_MISS_NetCame(&g_1079e5f4);
        }
    }
    return len;
}

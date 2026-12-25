// Swarm 96, part 1: damage of an explosion to one player.
#include <windows.h>
#include <math.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};
__forceinline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline float V_LenSq(c_Vector3 v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
__forceinline float V_Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

class c_ske_skelet;
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *v);
__declspec(dllimport) void COM_message(char *fmt, ...);

struct s_GAM_expl96 { c_Vector3 m_0; float m_c; };  // place, radius
struct s_GAM_bone96 { int m_bone; unsigned int m_area; };
extern s_GAM_bone96 g_102110f0[6];

struct s_GAM_hit96 { int _00[7]; int m_1c; };
struct s_GAM_ray {
    unsigned int m_flags;
    c_Vector3 *m_from;
    c_Vector3 *m_dir;
    void *m_skip;
    int m_piercing;
    void *m_missile;
    int m_mode;
    unsigned int m_max;
    s_GAM_hit96 *m_hits;
    unsigned int m_num;
};
int GAM_RayTest(s_GAM_ray *r);                      // 0x101ccbb0

struct s_GAM_area96 {
    unsigned char m_0;
    float m_4;                                      // share of the damage
    int _08[2];
    float m_10;                                     // damage so far
    int _14[2];
};
struct s_GAM_hp96 {
    int _00[2];
    float m_8;
    int _0c;
    float m_10;
    int _14;
    unsigned int m_18;
    s_GAM_area96 *m_1c;
    __forceinline s_GAM_area96 *Find(int key)
    {
        for (unsigned int i = 0; i < m_18; i++)
            if (m_1c[i].m_0 == (unsigned char)key)
                return &m_1c[i];
        return 0;
    }
};
struct s_GAM_pl96 {                                 // player of the network game
    int m_0;
    int _04[3];
    int m_10;
    int m_14;                                       // side
    int _18[2];
    int m_20;
    int _24;
    char m_28[32];
};
struct s_GAM_def96 { int _00[0x1d]; int m_74; };
struct s_GAM_wpn96 { s_GAM_def96 *m_0; };
struct s_GAM_ske96 { c_ske_skelet *m_0; };
class c_GAM_player;
struct s_GAM_own96 { c_GAM_player *m_0; };

class c_GAM_player {
public:
    void Func_10188e70(float hp, int by, int a, float t, int b); // 0x10188e70
    void SetAreaHP(unsigned int area, float hp, int quick); // 0x101893a0
    void EXPL_DoDamage(s_GAM_expl96 *e, float dmg, int by, int how, c_Vector3 *dir, float maxV, float maxH);

    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int _14[0x3e];
    s_GAM_pl96 *m_10c;
    int _110[0x70];
    s_GAM_hp96 *m_2d0;
    int _2d4[0x15];
    float m_328;
    int _32c[0x13];
    s_GAM_ske96 *m_378;
    int _37c[0x1f];
    s_GAM_wpn96 *m_3f8[20];
    int _448[0x8c];
    s_GAM_own96 *m_678;
    int _67c[0x178];
    int m_c5c;                                      // killed by
};
class c_GAM_misEnd { public: void Die(c_GAM_player *p); }; // 0x101366e0

extern c_GAM_player *g_1080d458;
extern int g_1080d460, g_1020da7c, g_107967f4, g_10777d2c;
extern c_GAM_misEnd g_10777d28;
extern float g_106adef0[10][10];

#pragma pack(push, 1)
struct s_GAM_msgHp96 {
    unsigned char m_0;
    float m_1;
    int m_5;
    unsigned int m_9;
    struct { unsigned int m_area; float m_hp; } m_d[6];
};
#pragma pack(pop)
extern s_GAM_msgHp96 g_107c104c;

void GAM_SrvKill(int who, int by, int how);         // 0x10162460
s_GAM_pl96 *GAM_MP_FindPlayer(int id);              // 0x1014b590
void GAM_StatKill(s_GAM_pl96 *victim, s_GAM_pl96 *killer, int wpn, int part, unsigned int bone); // 0x101d3d10
void GAM_10165e10(int id, float d);                 // 0x10165e10
int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800

// STUB: GAME 0x101b09e0 register use and stack slots; emutest OK 121/132 branches over three input sets
void c_GAM_player::EXPL_DoDamage(s_GAM_expl96 *e, float dmg, int by, int how, c_Vector3 *dir, float maxV, float maxH)
{
    s_GAM_hit96 hits[32];
    unsigned int hit[6];
    c_Vector3 loc, d, a, b;
    unsigned int n = 0;
    int i, j;
    float sum;
    if (g_1080d460 && m_4 == 1 && g_1020da7c == 2)
        return;
    int wasDead = 1;
    float rr = e->m_c * e->m_c;
    if (-m_2d0->m_10 < m_2d0->m_8)
        wasDead = 0;
    sum = 0.0f;
    for (i = 0; i < 6; i++) {
        if (!SKE_GetBoneEndLoc(m_378->m_0, g_102110f0[i].m_bone, &loc))
            continue;
        float dist = V_LenSq(V_Sub(loc, e->m_0));
        if (!(dist < rr))
            continue;
        d = V_Sub(loc, e->m_0);
        if (dir) {
            // first the angle in the plane, then the one up or down
            float la, lb, l;
            a = *dir;
            b = d;
            b.z = 0;
            a.z = 0;
            la = (float)sqrt(a.x * a.x + a.y * a.y);
            l = 1.0f / la;
            a.x *= l;
            a.y *= l;
            lb = (float)sqrt(d.x * d.x + d.y * d.y);
            l = 1.0f / lb;
            b.x = d.x * l;
            b.y = d.y * l;
            if (fabs(acos(V_Dot(a, b))) > maxH)
                continue;
            a.z = dir->z;
            a.x = 0;
            a.y = la;
            l = (float)sqrt(la * la + a.z * a.z);
            if (l > 0.0f) {
                l = 1.0f / l;
                a.x = 0;
                a.y = la * l;
                a.z = a.z * l;
            }
            b.x = 0;
            b.y = lb;
            b.z = d.z;
            l = (float)sqrt(lb * lb + d.z * d.z);
            if (l > 0.0f) {
                l = 1.0f / l;
                b.x = 0;
                b.y = lb * l;
                b.z = d.z * l;
            }
            if (fabs(acos(V_Dot(a, b))) > maxV)
                continue;
        }
        s_GAM_ray ray;
        unsigned int k;
        ray.m_flags = 0xd;
        ray.m_from = &e->m_0;
        ray.m_dir = &d;
        ray.m_skip = 0;
        ray.m_piercing = 0x1e;
        ray.m_missile = 0;
        ray.m_mode = 0;
        ray.m_max = 32;
        ray.m_hits = hits;
        ray.m_num = 0;
        GAM_RayTest(&ray);
        for (k = 0; k < ray.m_num; k++)
            if (!hits[k].m_1c)
                goto next;
        {
            double distSq = dist;
            unsigned int area = g_102110f0[i].m_area;
            hit[n++] = area;
            dist = (float)sqrt(dist);
            float v = 1.0f - dist / e->m_c;
            if (v < 0.0f) {
                COM_message("c_GAM_player::EXPL_DoDamage error: %2.2f  dist2: %2.2f  rad:%2.2f\n(endloc_vec: %2.2f %2.2f %2.2f)\n(expl_pos: %2.2f %2.2f %2.2f\ni: %d\nPlayer: %s status: %d bone_id: %d",
                            v, distSq, e->m_c, loc.x, loc.y, loc.z, e->m_0.x, e->m_0.y, e->m_0.z, i, m_10c->m_28, m_0, g_102110f0[i].m_bone);
                v = 0.0f;
            }
            v *= dmg;
            if (dist > 2.0f && m_328 > 1.9f)
                v *= 0.5f;
            SetAreaHP(area, v + m_2d0->m_1c[area].m_10, 0);
            s_GAM_hp96 *hp = m_2d0;
            if (hp->m_8 > 0.0f) {
                float t = v * hp->m_1c[area].m_4;
                if (t > hp->m_8)
                    t = hp->m_8;
                sum += t;
            }
            float left = hp->m_8 - v * hp->m_1c[area].m_4;
            if (left < 0.0f && g_1080d458 && g_1020da7c == 2 && m_678
                && g_1080d458->m_8 == m_678->m_0->m_8 && g_1080d458->m_c == m_678->m_0->m_c && g_10777d2c != 7
                && (m_10 != 1 || g_1080d458->m_8 != m_678->m_0->m_8 || g_1080d458->m_c != m_678->m_0->m_c)) {
                for (k = 0; k < 20; k++) {
                    s_GAM_wpn96 *w = m_3f8[k];
                    if (!w)
                        continue;
                    if (w->m_0->m_74 == 2) {
                        float f = -hp->m_10 - 1.0f;
                        if (f < left)
                            left = f;
                        break;
                    }
                    if (w->m_0->m_74 == 3)
                        break;
                }
            }
            if (!(left > 0.0f) && hp->m_8 > 0.0f) {
                GAM_SrvKill(m_10c->m_0, by, how);
                if (g_10777d2c == 7)
                    GAM_StatKill(m_10c, GAM_MP_FindPlayer(by), how, -1, 0);
                float worst = 0.0f;
                int part = 0;
                s_GAM_hp96 *h = m_2d0;
                for (j = 2; (unsigned int)j < 6; j++) {
                    if (worst < h->Find(j)->m_10) {
                        worst = h->Find(j)->m_10;
                        part = j;
                    }
                }
                if (!part)
                    part = rand() % 4 + 2;
                SetAreaHP(part, 3333.0f, 0);
            }
            Func_10188e70(left, 0, (int)e, -1.0f, 0);
            if (!(-m_2d0->m_10 < m_2d0->m_8))
                m_c5c = by;
        }
    next:;
    }

    if (g_1020da7c != 2) {
        if (g_107967f4) {
            s_GAM_pl96 *p = GAM_MP_FindPlayer(by);
            if (p && p != m_10c) {
                if (p->m_14 != m_10c->m_14)
                    sum = -sum;
                if (how != 0x34 || sum < 0.0f)
                    GAM_10165e10(by, sum / m_2d0->m_10);
            }
        }
    } else if (g_1080d458 && g_1080d458->m_10c->m_0 == by && !wasDead && !(m_2d0->m_8 > 0.0f)
               && g_106adef0[m_8][g_1080d458->m_8] > 0.0f)
        g_10777d28.Die(this);
    if (m_10c->m_10 == 4) {
        if (!(m_2d0->m_8 > 0.0f))
            m_10c->m_20 = 6;
        if (n) {
            g_107c104c.m_0 = 0x11;
            g_107c104c.m_1 = m_2d0->m_8;
            g_107c104c.m_5 = 0;
            g_107c104c.m_9 = n;
            for (unsigned int k = 0; k < n; k++) {
                // always the first entry, in the original as well
                g_107c104c.m_d[0].m_area = hit[k];
                g_107c104c.m_d[0].m_hp = m_2d0->m_1c[hit[k]].m_10;
            }
            GAM_1014b800(m_10c->m_0, &g_107c104c, n * 8 + 0xd, 0, 0);
        }
    }
}

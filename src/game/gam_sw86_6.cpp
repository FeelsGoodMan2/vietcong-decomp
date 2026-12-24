// Swarm worker 86: AI battle move to a hiding place.
#include <windows.h>
#include <math.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};
__declspec(dllimport) int COM_WAY_SearchHideOut(c_Vector3 *a, c_Vector3 *b, unsigned long c, float d, c_Vector3 *e, c_Vector3 *f, unsigned long g, unsigned long h, unsigned short *i, unsigned long *j, int k, c_Vector3 *l, unsigned long m);
__declspec(dllimport) short COM_WAY_GetNearestVisible(c_Vector3 *p, int a);
__declspec(dllimport) void COM_WP_GetPos(short id, c_Vector3 *v);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);

class c_GAM_ply9 {
public:
    void GetHide(float r, c_Vector3 *a, unsigned long *n, c_Vector3 *l); // 0x1018d7d0
    int _00[2];
    int m_8;
    int _0c[0x31];
    c_Vector3 m_d0;
    int _dc[(0x85c - 0xdc) / 4];
    float m_85c;
};
struct s_GAM_eDirPl;
class c_GAM_PLAY_infoD {
public:
    int GetEnemyDir(s_GAM_eDirPl *pl, c_Vector3 *dir); // 0x100c5920
};
class c_GAM_teamTab86 {
public:
    int Func_100c6b50(c_GAM_ply9 *p, int kind, c_Vector3 *out); // 0x100c6b50
};
class c_GAM_occ9 {
public:
    unsigned int m_num;
    unsigned int m_max;
    unsigned short *m_data;
    int _0c[4];
};
class c_GAM_groups9 {
public:
    int _00[100];
    c_GAM_occ9 m_occ[1];
};
extern float g_106adef0[10][10];
#define GROUPS ((c_GAM_groups9 *)g_106adef0)
struct s_GAM_pos {
    float x, y, z;
    float Dist2(c_Vector3 v);                       // 0x10193cb0
};
struct s_GAM_seen { c_Vector3 m_pos; int m_0c; float m_10; int _14[3]; };

static __forceinline float SW86_Sq(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

class c_GAM_aiS {
public:
    void Func_101a8200();
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    __forceinline void GetEnemies(c_Vector3 *out, unsigned int *num)
    {
        unsigned int n = 0;
        for (unsigned int i = 0; i < m_324; i++)
            if (m_330[i].m_10 < 0.0f) {
                out[n] = m_330[i].m_pos;
                n++;
                if (n == *num)
                    break;
            }
        *num = n;
    }

    c_GAM_ply9 *m_0;
    int _004[(0x170 - 4) / 4];
    int m_170;
    c_Vector3 m_174;
    int _180[3];
    int m_18c;
    float m_190;
    int _194[(0x1cc - 0x194) / 4];
    float m_1cc;
    int _1d0[(0x20c - 0x1d0) / 4];
    int m_20c;                                      // +0x20c
    int _210[2];
    c_GAM_ply9 *m_218;                              // +0x218
    c_Vector3 m_21c;                                // +0x21c
    int m_228;
    float m_22c;
    float m_230;
    float m_234;
    int _238[(0x2e4 - 0x238) / 4];
    int m_2e4;
    int m_2e8;
    int m_2ec;
    int _2f0;
    int m_2f4;
    c_Vector3 m_2f8;
    int _304[8];
    unsigned int m_324;
    int _328[2];
    s_GAM_seen m_330[64];
    int _b30[(0xb9c - 0xb30) / 4];
    float m_b9c;                                    // +0xb9c
    int _ba0[2];
    float m_ba8;                                    // +0xba8
    int _bac[(0xc70 - 0xbac) / 4];
    int m_c70;                                      // +0xc70
};

#define RAND01() (rand() * 3.0518509447574615e-05f)

// STUB: GAME 0x101a8200 frame 4 bytes larger, registers differ (emutest OK)
void c_GAM_aiS::Func_101a8200()
{
    float d;
    if (m_c70)
        return;
    switch (m_20c) {
    case 3:
        if (m_218) {
            s_GAM_pos a = *(s_GAM_pos *)&m_0->m_d0;
            d = (float)sqrt(a.Dist2(m_218->m_d0));
            if (d < 10.0f)
                return;
        } else {
            m_20c = 1;
        }
        break;
    case 5:
        break;
    default:
        if (!((c_GAM_teamTab86 *)g_106adef0)->Func_100c6b50(m_0, m_20c, &m_21c))
            return;
        break;
    }
    unsigned long nhide = 6;
    c_Vector3 hide[6];
    m_0->GetHide(1.0f, 0, &nhide, hide);
    c_Vector3 foes[64];
    unsigned int nf = 64;
    GetEnemies(foes, &nf);
    c_Vector3 pos = m_0->m_d0;
    float f = RAND01() + 1.0f;
    float radius;
    c_Vector3 to;
    unsigned long wp;
    c_Vector3 dir;
    switch (m_20c) {
    case 1:
    case 5: {
        ((c_GAM_PLAY_infoD *)g_106adef0)->GetEnemyDir((s_GAM_eDirPl *)m_0, &dir);
        radius = f * 36.0f;
        float lim = m_ba8;
        float s = f * 12.0f;
        c_Vector3 t;
        t.x = dir.x * s;
        t.y = dir.y * s;
        t.z = dir.z * s;
        pos.x += t.x;
        pos.y += t.y;
        pos.z += t.z;
        if (RAND01() < lim) {
            to = pos;
            wp = 0xffffffff;
            goto move;
        }
        break;
    }
    case 2: {
        ((c_GAM_PLAY_infoD *)g_106adef0)->GetEnemyDir((s_GAM_eDirPl *)m_0, &dir);
        radius = f * 36.0f;
        float s = f * 12.0f;
        c_Vector3 t;
        t.x = s * dir.x;
        t.y = dir.y * s;
        t.z = dir.z * s;
        pos.x -= t.x;
        pos.y -= t.y;
        pos.z -= t.z;
        break;
    }
    case 3:
        if (m_218) {
            pos = m_218->m_d0;
            radius = d * 1.5f + 15.0f;
        } else {
            COM_message("c_GAM_player_AI::BATTLE_TryToMove() error");
            return;
        }
        break;
    case 4: {
        c_Vector3 v;
        v.x = m_21c.x - pos.x;
        v.y = m_21c.y - pos.y;
        v.z = m_21c.z - pos.z;
        dir = v;
        float l = v.x * v.x + v.y * v.y + v.z * v.z;
        if (l < 100.0f)
            return;
        l = (float)sqrt(l);
        if (l > 0.0f) {
            float k = 1.0f / l;
            dir.x = k * v.x;
            dir.y *= k;
            dir.z *= k;
        }
        float s = f * 12.0f;
        c_Vector3 t;
        t.x = s * dir.x;
        t.y = dir.y * s;
        t.z = dir.z * s;
        pos.x += t.x;
        pos.y += t.y;
        pos.z += t.z;
        radius = f * 24.0f;
        break;
    }
    }
    {
    int side = m_0->m_8;
    if (COM_WAY_SearchHideOut(&pos, foes, nf, radius, &to, hide, nhide, GROUPS->m_occ[side].m_num,
                              GROUPS->m_occ[side].m_data, &wp, 1, 0, 0)) {
        switch (m_20c) {
        case 3:
            if ((float)sqrt(((s_GAM_pos *)&to)->Dist2(pos)) > d)
                return;
            goto move;
        case 1:
        case 2:
        case 4:
        case 5: {
            c_Vector3 me = m_0->m_d0;
            if (SW86_Sq(pos, to) <= SW86_Sq(pos, me) * 1.5f)
                goto move;
            LG(3, "Battle move: disable back");
            break;
        }
        default:
            goto move;
        }
    }
    }
    if (m_20c != 5)
        return;
    {
        int sd = m_0->m_8;
        if (COM_WAY_SearchHideOut(&pos, 0, 0, radius, &to, hide, nhide, GROUPS->m_occ[sd].m_num,
                                  GROUPS->m_occ[sd].m_data, &wp, 1, 0, 0)) {
            c_Vector3 me = m_0->m_d0;
            if (SW86_Sq(pos, to) < SW86_Sq(pos, me))
                goto move;
        }
        short near_ = COM_WAY_GetNearestVisible(&pos, 1);
        if (!near_)
            return;
        COM_WP_GetPos(near_, &to);
        c_Vector3 me = m_0->m_d0;
        if (!(SW86_Sq(pos, to) < SW86_Sq(pos, me) * 1.5f))
            return;
        wp = 0xffffffff;
    }
move:
    if (m_170 == 1 && (float)fabs(m_174.x - to.x) < 0.01f && (float)fabs(m_174.y - to.y) < 0.01f
        && (float)fabs(m_174.z - to.z) < 0.01f)
        return;
    if (m_20c == 5)
        m_1cc = 12.0f;
    MoveTo(&to, wp, 0.0f);
    m_18c = 4;
    m_190 = 4.0f;
    if (m_228) {
        if (RAND01() < m_22c && m_0->m_85c < 0.7f)
            m_2e8 = 1;
        else
            m_2e8 = 0;
        if (RAND01() < m_230)
            m_2ec = 1;
        else
            m_2ec = 0;
        if (RAND01() < m_234)
            m_2e4 = 0;
        else
            m_2e4 = 2;
    } else {
        if (m_0->m_85c < 0.7f)
            m_2e8 = 1;
        else
            m_2e8 = 0;
        m_2ec = 0;
        m_2e4 = 0;
    }
    float chance = m_b9c;
    if (RAND01() < chance && nf) {
        m_2f4 = 1;
        m_2f8 = foes[rand() % nf];
    }
}

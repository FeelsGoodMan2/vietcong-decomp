// AI follow order when fake enemy volumes are around: face them, hide from them, stay near the player.
#include <windows.h>
#include <math.h>
#include <stdlib.h>

__declspec(dllimport) void COM_message(char *fmt, ...);

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 &operator+=(const c_Vector3 &b)
    {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
};
inline float V_DistSq(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float V_Dist(const c_Vector3 &a, const c_Vector3 &b) { return (float)sqrt(V_DistSq(a, b)); }
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline void V_Norm(c_Vector3 &v)
{
    float l = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (l > 0.0f) {
        float k = 1.0f / l;
        v.x *= k;
        v.y *= k;
        v.z *= k;
    }
}
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

__declspec(dllimport) int COM_WAY_SearchHideOut(c_Vector3 *a, c_Vector3 *b, unsigned long c, float d, c_Vector3 *e,
    c_Vector3 *f, unsigned long g, unsigned long h, unsigned short *i, unsigned long *j, int k, c_Vector3 *l,
    unsigned long m);
__declspec(dllimport) int COM_COL_IsVisible2Single(c_Vector3 *a, c_Vector3 *b);

struct s_GAM_matrix {
    float m[16];
};
c_Vector3 GAM_Dehomogenize(const s_GAM_matrix *m);  // 0x100499d0
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    int _00[3];
    s_GAM_matrix m_0c;
};
struct s_GAM_wpRef88 {
    int _00;
    c_GAM_wnode *m_4;
};
class c_COM_WP {
public:
    c_Vector3 m_0;
    unsigned int m_c;
    int _10;
    s_GAM_wpRef88 *m_14;
    c_Vector3 *Pos()
    {
        if (m_c & 4) {
            c_GAM_wnode *n = m_14->m_4;
            s_GAM_matrix w;
            n->GetWorld(&w);
            m_0 = GAM_Dehomogenize(&n->m_0c);
            m_c &= ~4;
        }
        return &m_0;
    }
};
__declspec(dllimport) c_COM_WP *COM_WP_Get(short id);

struct s_SW37_vol;
class c_GAM_player {
public:
    int _00[2];
    int m_8;
    int m_c;
    int _10[0x30];
    c_Vector3 m_d0;
    int _dc[0x93];
    float m_328;
    int _32c[0x118];
    float m_78c;
};
extern c_GAM_player *g_1080d458;

struct s_GAM_pos {
    c_Vector3 m_p;
    float Dist2(c_Vector3 v);                       // 0x10193cb0
};
class c_GAM_e920Tab {
public:
    int GetFollowPos(c_GAM_player *p, c_Vector3 *out); // 0x100c5e50
};
struct s_GAM_occ88 {
    unsigned int m_num;
    unsigned int m_max;
    unsigned short *m_data;
    int _0c[4];
};
struct s_GAM_groups88 {
    int _00[100];
    s_GAM_occ88 m_occ[1];
};
class s_GAM_plRef {
public:
    c_GAM_player *Get();                            // 0x100cdfa0
};
extern float g_106adef0[10][10];
#define GROUPS88 ((s_GAM_groups88 *)g_106adef0)
extern s_GAM_plRef g_106b4508;
extern int g_106b4514;
extern int g_106b4518;

class c_GAM_ai8 {
public:
    void ForceLook(c_Vector3 *at, int mode, int pitch, int id); // 0x101a9fb0
};

class c_GAM_ai7 {
public:
    void Func_101a69c0(float dt, unsigned int n, s_SW37_vol **vols); // 0x101a69c0
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960

    c_GAM_player *m_0;
    int _004[7];
    int m_20;
    int _024[0x64];
    int m_1b4;
    int _1b8[0x20];
    int m_238;
    int _23c;
    int m_240;
    int _244;
    float m_248;
    int _24c[0x26];
    int m_2e4;
    int m_2e8;
    int m_2ec;
    int _2f0[0xe];
    int m_328;
    int _32c[0x21a];
    float m_b94;
    float m_b98;
    int _b9c[0x35];
    int m_c70;
};

// STUB: GAME 0x101a69c0 full logic (emutest OK), frame 0x144 vs 0x15c
void c_GAM_ai7::Func_101a69c0(float dt, unsigned int n, s_SW37_vol **vols)
{
    if (m_20) {
        m_248 = GAM_Rnd1() + 5.0f;
        return;
    }
    if (!m_328 && !g_106b4518 && g_106b4514 && g_106b4508.Get() == m_0 && !m_c70 && g_1080d458) {
        ((s_GAM_pos *)&g_1080d458->m_d0)->Dist2(m_0->m_d0);
        m_248 = GAM_Rnd1() + 5.0f;
        return;
    }

    c_Vector3 out;
    c_Vector3 start;
    c_Vector3 to;
    unsigned long id;
    float d;

    if (vols[0]) {
        c_Vector3 pts[16];
        unsigned int i;
        for (i = 0; i < n; i++)
            pts[i] = *(c_Vector3 *)vols[i];
        if (!(m_0->m_78c > 0.0f)) {
            float t = (rand() * 6.103701889514923e-05f - 1.0f) * 2.0f + 7.0f;
            ((c_GAM_ai8 *)this)->ForceLook((c_Vector3 *)vols[(unsigned int)rand() % n], *(int *)&t, 0, 5);
        }
        switch (m_238) {
        case 2:
            if (!((c_GAM_e920Tab *)g_106adef0)->GetFollowPos(m_0, &to))
                return;
            start = to;
            break;
        case 1:
            start = g_1080d458->m_d0;
            to = start;
            break;
        case 0: {
            c_Vector3 eye;
            unsigned int k;
            for (k = 0; k < 2; k++) {
                c_Vector3 off;
                off.x = 0.0f;
                off.y = 0.0f;
                float fk = (float)k;
                if (fk == 2.0f)
                    off.z = 0.3f;
                else if (fk < 1.0f)
                    off.z = 1.7f;
                else
                    off.z = 0.95f;
                eye = m_0->m_d0;
                eye.z = off.z + eye.z;
                for (i = 0; i < n; i++) {
                    if (COM_COL_IsVisible2Single((c_Vector3 *)vols[i], &eye))
                        break;
                }
                if (i == n) {
                    m_240 = k;
                    m_248 = 0.0f;
                    return;
                }
            }
            eye.x = 0.0f;
            eye.y = 0.0f;
            eye.z = 0.95f;
            int side = m_0->m_8;
            if (!COM_WAY_SearchHideOut(&m_0->m_d0, pts, n, 30.0f, &out, &eye, 1, GROUPS88->m_occ[side].m_num,
                                       GROUPS88->m_occ[side].m_data, &id, 1, 0, 0))
                return;
            goto move;
        }
        default:
            return;
        }
        m_248 -= dt;
        if (m_248 > 0.0f) {
            m_240 = 1;
            return;
        }
        if (!(g_1080d458 && g_1080d458->m_8 == m_0->m_8 && g_1080d458->m_c == m_0->m_c)) {
            COM_message("c_GAM_player_AI::PEACE_TryToMove_FE(), GAM_PL_AI_PEACEMODE_FOLLOW error");
            return;
        }
        d = (float)sqrt(((s_GAM_pos *)&m_0->m_d0)->Dist2(to));
        if (d < 9.0f)
            return;
        if (d > 10.0f) {
            c_Vector3 v = V_Sub(to, m_0->m_d0);
            V_Norm(v);
            v.x *= 10.0f;
            v.y *= 10.0f;
            v.z *= 10.0f;
            to = m_0->m_d0;
            to += v;
        }
        {
            c_Vector3 off;
            off.x = 0.0f;
            off.y = 0.0f;
            off.z = 0.95f;
            int side = m_0->m_8;
            if (COM_WAY_SearchHideOut(&to, pts, n, 15.0f, &out, &off, 1, GROUPS88->m_occ[side].m_num,
                                      GROUPS88->m_occ[side].m_data, &id, 1, 0, 0)) {
                if (V_Dist(out, start) < d)
                    goto move;
            }
        }
        to = start;
        {
            int side = m_0->m_8;
            if (!COM_WAY_SearchHideOut(&to, pts, n, 15.0f, &out, 0, 0, GROUPS88->m_occ[side].m_num,
                                       GROUPS88->m_occ[side].m_data, &id, 1, 0, 0)) {
                id = 0xffffffff;
                out = start;
            }
        }
    } else {
        switch (m_238) {
        case 2:
            if (!((c_GAM_e920Tab *)g_106adef0)->GetFollowPos(m_0, &to))
                return;
            start = to;
            break;
        case 1:
            start = g_1080d458->m_d0;
            to = start;
            break;
        case 0: {
            to = m_0->m_d0;
            if (m_1b4 != -1) {
                c_Vector3 *p = COM_WP_Get((unsigned short)m_1b4)->Pos();
                if (V_DistSq(*p, to) < 1.0f)
                    return;
            }
            int side = m_0->m_8;
            if (!COM_WAY_SearchHideOut(&to, 0, 0, 15.0f, &out, 0, 0, GROUPS88->m_occ[side].m_num,
                                       GROUPS88->m_occ[side].m_data, &id, 1, 0, 0))
                return;
            goto move;
        }
        default:
            return;
        }
        m_248 -= dt;
        if (m_248 > 0.0f) {
            m_240 = 1;
            return;
        }
        if (!(g_1080d458 && g_1080d458->m_8 == m_0->m_8 && g_1080d458->m_c == m_0->m_c)) {
            COM_message("c_GAM_player_AI::PEACE_TryToMove_FE(), GAM_PL_AI_PEACEMODE_FOLLOW error");
            return;
        }
        d = V_Dist(m_0->m_d0, to);
        if (d < 9.0f)
            return;
        if (d > 10.0f) {
            c_Vector3 v = V_Sub(to, m_0->m_d0);
            V_Norm(v);
            v.x *= 10.0f;
            v.y *= 10.0f;
            v.z *= 10.0f;
            to = m_0->m_d0;
            to += v;
        }
        {
            int side = m_0->m_8;
            if (COM_WAY_SearchHideOut(&to, 0, 0, 15.0f, &out, 0, 0, GROUPS88->m_occ[side].m_num,
                                      GROUPS88->m_occ[side].m_data, &id, 1, 0, 0)) {
                if (V_Dist(out, start) < d)
                    goto move;
            }
        }
        to = start;
        {
            int side = m_0->m_8;
            if (!COM_WAY_SearchHideOut(&to, 0, 0, 15.0f, &out, 0, 0, GROUPS88->m_occ[side].m_num,
                                       GROUPS88->m_occ[side].m_data, &id, 1, 0, 0)) {
                out = start;
                id = 0xffffffff;
            }
        }
    }

move:
    MoveTo(&out, id, 0.0f);
    m_2ec = 0;
    m_2e4 = rand() * 3.0518509e-05f < m_b94 ? 0 : 2;
    m_2e8 = rand() * 3.0518509e-05f < m_b98 ? 1 : 0;
}

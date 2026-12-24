// Swarm worker 81: AI cover search.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline float SW81_DistSq(c_Vector3 a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float SW81_Dist(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

__declspec(dllimport) int COM_WAY_SearchHideOut(c_Vector3 *a, c_Vector3 *b, unsigned long c, float d, c_Vector3 *e, c_Vector3 *f, unsigned long g, unsigned long h, unsigned short *i, unsigned long *j, int k, c_Vector3 *l, unsigned long m);
__declspec(dllimport) void COM_SNEAK_Release(void *p);
__declspec(dllimport) void COM_message(char *fmt, ...);

class c_GAM_ply9 {
public:
    void GetHide(float r, c_Vector3 *a, unsigned long *n, c_Vector3 *l); // 0x1018d7d0
    void StartSneak(c_Vector3 *pos, float ang, int keep); // 0x1017d680
    __forceinline int TrySneak(float ang)
    {
        void *old = m_308;
        m_308 = 0;
        StartSneak(&m_d0, ang, 1);
        int r = m_308 != 0;
        if (m_308) {
            COM_SNEAK_Release(m_308);
            m_308 = 0;
        }
        m_308 = old;
        return r;
    }
    int _00[2];
    int m_8;
    int _0c[0x31];
    c_Vector3 m_d0;
    int _dc[0x8b];
    void *m_308;
    int _30c[0x154];
    float m_85c;
};
extern unsigned int g_1080c770;
extern c_GAM_ply9 *g_1080c774[];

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
extern c_GAM_groups9 g_106adef0;

struct s_GAM_stand { int m_0, m_4, m_8; float m_c; };
struct s_GAM_pos {
    float x, y, z;
    float Dist2(c_Vector3 v);                       // 0x10193cb0
};
struct s_GAM_seen { c_Vector3 m_pos; int m_0c; float m_10; int _14[3]; };

class c_GAM_ai9 {
public:
    int TestPos(float x, float y, float *z, int a, int b); // 0x101a8ea0
    int FindSpot(c_Vector3 *from, c_Vector3 *out, int c); // 0x10195fe0
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    void UpdateOcc();                               // 0x101a4040
    int Func_10196910(c_Vector3 *a, c_Vector3 *b);  // 0x10196910
    void Func_101a8b10(float d, c_Vector3 *p);      // 0x101a8b10
    void Func_101a9650();
    __forceinline int FindHide(s_GAM_stand *s, c_Vector3 *out)
    {
        c_Vector3 *p = &m_0->m_d0;
        if (!TestPos(p->x, p->y, &p->z, 0, 0))
            return 0;
        if (s) {
            s->m_0 = 0;
            s->m_8 = 0;
            s->m_4 = 1;
            s->m_c = 0.0f;
        }
        return FindSpot(p, out, 0) ? 2 : 1;
    }
    __forceinline void Stop()
    {
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        UpdateOcc();
    }
    __forceinline void FJ_Set(const c_Vector3 &v)
    {
        if (m_e1c == 2)
            COM_message("c_GAM_player_AI::FJ_Set() active");
        else {
            m_e20 = v;
            m_e1c = 1;
        }
    }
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
    int _004[7];
    int m_20;
    int _024[11];
    int m_50;
    int _054[3];
    int m_60;
    int _064[(0x170 - 0x64) / 4];
    int m_170;
    c_Vector3 m_174;
    int _180[3];
    int m_18c;
    float m_190;
    s_GAM_stand m_194;
    int _1a4[10];
    float m_1cc;
    float m_1d0;
    float m_1d4;
    int _1d8[(0x2f4 - 0x1d8) / 4];
    int m_2f4;
    c_Vector3 m_2f8;
    int _304[8];
    unsigned int m_324;
    unsigned int m_328;
    int _32c;
    s_GAM_seen m_330[64];
    int _b30[9];
    float m_b54;
    int _b58[(0xe1c - 0xb58) / 4];
    int m_e1c;
    c_Vector3 m_e20;
    int m_e2c;
};

// STUB: GAME 0x101a9650 stack layout (0x470 vs 0x464), block placement
void c_GAM_ai9::Func_101a9650()
{
    if (!m_328) {
        m_18c = 0;
        return;
    }
    if (!m_18c)
        m_1cc = 0.0f;
    if (m_1cc > 0.0f)
        return;
    if (m_e1c == 2 && m_e2c)
        return;
    m_194.m_4 = 1;
    m_194.m_8 = 0;
    m_194.m_0 = 0;
    switch ((unsigned int)m_18c) {
    case 4:
    case 5:
        if (m_1d4 <= 8.0f)
            return;
        break;
    case 6:
        return;
    }
    m_1d4 = 0.0f;
    s_GAM_stand s;
    switch (FindHide(&s, 0)) {
    case 1:
        if (!(m_1d0 <= 3.0f))
            break;
    case 2:
        goto cover;
    }
    {
        if (m_1d0 < 1.5f)
            return;
        m_1d0 = 0.0f;
        c_Vector3 dest;
        c_Vector3 look;
        if (Func_10196910(&dest, &look) != 2) {
        c_Vector3 hide[6];
        unsigned long num = 6;
        m_0->GetHide(1.0f, 0, &num, hide);
        c_Vector3 foes[64];
        unsigned int nf = 64;
        GetEnemies(foes, &nf);
        float best = 1000000.0f;
        int bi = -1;
        unsigned int i;
        for (i = 0; i < nf; i++) {
            float d = SW81_DistSq(foes[i], m_0->m_d0);
            if (d < best) {
                best = d;
                bi = i;
            }
        }
        if (bi == -1)
            return;
        best = (float)sqrt(best);
        c_Vector3 from = m_0->m_d0;
        c_Vector3 friends[16];
        unsigned long nfr = 0;
        for (i = 0; i < g_1080c770; i++) {
            c_GAM_ply9 *e = g_1080c774[i];
            if (e != m_0 && e->m_8 == m_0->m_8 && SW81_Dist(e->m_d0, from) < 30.0f) {
                friends[nfr] = e->m_d0;
                nfr++;
                if (nfr == 16)
                    break;
            }
        }
        unsigned long id;
        c_Vector3 out;
        c_GAM_occ9 *occ = &g_106adef0.m_occ[m_0->m_8];
        if (COM_WAY_SearchHideOut(&from, foes, nf, m_b54 * best, &out, hide, num, occ->m_num, occ->m_data, &id, 0, friends, nfr)) {
            if (!(m_170 == 1 && (float)fabs(m_174.x - out.x) < 0.01f && (float)fabs(m_174.y - out.y) < 0.01f &&
                  (float)fabs(m_174.z - out.z) < 0.01f)) {
                MoveTo(&out, id, 0.0f);
                FJ_Set(out);
            }
            m_18c = 3;
            m_190 = 5.0f;
            m_1cc = 2.8f;
            Func_101a8b10(SW81_Dist(out, m_0->m_d0), &foes[bi]);
            return;
        }
        if (m_18c != 1 && m_18c != 2) {
            m_18c = 1;
            m_190 = 0.1f;
        }
        m_194.m_8 = 1;
        m_1cc = 2.0f;
        c_Vector3 p = m_0->m_d0;
        float ang = (float)atan2(foes[bi].x - p.x, foes[bi].y - p.y);
        m_194.m_0 = 1;
        m_194.m_c = ang;
        if (best > 25.0f && m_0->m_85c < 0.1f && m_0->TrySneak(ang))
            m_194.m_4 = 2;
        else
            m_194.m_4 = 1;
        } else {
            MoveTo(&dest, -1, 0.03f);
            FJ_Set(dest);
            m_2f8 = look;
            m_2f4 = 1;
            m_1cc = 2.8f;
            m_18c = 3;
            Func_101a8b10((float)sqrt(((s_GAM_pos *)&dest)->Dist2(m_0->m_d0)), 0);
        }
        return;
    }
cover:
    m_1cc = 3.0f;
    Stop();
    if (m_18c != 10 && m_18c != 11) {
        m_18c = 10;
        m_190 = 1.5f;
    }
    m_194 = s;
}

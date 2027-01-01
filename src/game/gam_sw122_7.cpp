// swarm worker 122: AI seen list and position search
#include <windows.h>
#include <math.h>
#include <stdlib.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
__declspec(dllimport) int COM_MAI_Get(float x, float y, float *z);

class c_GAM_player;
struct s_GAM_ent920;
class c_GAM_plList {
public:
    void Shock(float k, int all);                   // 0x100c7510
};
struct s_GAM_ent920 { int _00[5]; c_GAM_player *m_14; };
class c_GAM_plGroup {
public:
    int AnyOther(c_GAM_player *excl, c_GAM_player *a, c_Vector3 *b); // 0x100c7d90
};
struct s_GAM_e920;
class c_GAM_e920Tab {
public:
    s_GAM_e920 *Get(int side, unsigned int i);      // 0x100c5dc0
};
class c_GAM_teamTab {
public:
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
};
struct s_GAM_eDirPl;
class c_GAM_PLAY_infoD {
public:
    int GetEnemyDir(s_GAM_eDirPl *pl, c_Vector3 *dir); // 0x100c5920
};
extern float g_106adef0[10][10];
extern c_GAM_player *g_1080d458;

struct s_GAM_678_122 {
    c_GAM_player *m_0;
    int _004[0x8d];
    int m_238;
    int _23c[0x253];
    float m_b88;
};

class c_GAM_player {
public:
    void SetMax(int id, float v)
    {
        if (m_6e4 == id)
            m_6e8 = m_6e8 > v ? m_6e8 : v;
        else {
            m_6e4 = id;
            m_6e8 = v;
        }
    }

    int _000[2];
    int m_8;
    int m_c;
    int _010[0x30];
    c_Vector3 m_d0;
    int _0dc[8];
    float m_fc;
    int _100[0x15e];
    s_GAM_678_122 *m_678;
    int _67c[0x1a];
    int m_6e4;
    float m_6e8;
};

struct s_GAM_seenEnt {
    c_Vector3 m_0;
    c_GAM_player *m_c;
    float m_10;
    int m_14;
    float m_18;
    float m_1c;
};

class c_GAM_spots8 {
public:
    void Refresh();                                 // 0x101933f0

    c_GAM_player *m_0;
    float m_4;
    int m_8;
    unsigned int m_c;
    unsigned int m_10;
    int m_14;
    s_GAM_seenEnt m_e[0x40];
    float m_818;
    c_GAM_player *m_81c;
};

static __forceinline void VecAdd_101933f0(c_Vector3 *a, c_Vector3 b)
{
    a->x += b.x;
    a->y += b.y;
    a->z += b.z;
}

static __forceinline float DistSq_101933f0(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return z * z + y * y + x * x;
}

static __forceinline void VecSub_101933f0(c_Vector3 *a, c_Vector3 b)
{
    a->x -= b.x;
    a->y -= b.y;
    a->z -= b.z;
}

static __forceinline void VecScale_101933f0(c_Vector3 *a, float k)
{
    a->x *= k;
    a->y *= k;
    a->z *= k;
}

static __forceinline float Yaw_101933f0(c_GAM_player *p)
{
    return p->m_fc;
}

// FUNCTION: GAME 0x101933f0
void c_GAM_spots8::Refresh()
{
    c_Vector3 sum;
    memset(&sum, 0, sizeof(sum));
    unsigned int prev = m_10;
    m_10 = 0;
    m_14 = 0;
    *(int *)&m_818 = 0x7f7fffff;
    m_81c = 0;
    float best = 3.402823466e+38f;
    for (unsigned int i = 0; i < m_c; i++) {
        if (m_e[i].m_10 < 0.0f) {
            m_10++;
            VecAdd_101933f0(&sum, m_e[i].m_0);
            float d = DistSq_101933f0(m_0->m_d0, m_e[i].m_0);
            if (m_e[i].m_c) {
                m_14++;
                if (best > d) {
                    best = d;
                    m_81c = m_e[i].m_c;
                }
            }
            if (d < m_818)
                m_818 = d;
        }
    }
    if (m_10) {
        m_818 = (float)sqrt(m_818);
        VecScale_101933f0(&sum, 1.0f / (float)m_10);
        VecSub_101933f0(&sum, m_0->m_d0);
        m_4 = (float)atan2(sum.x, sum.y);
        if (!prev) {
            s_GAM_678_122 *s = m_0->m_678;
            if (g_1080d458 && g_1080d458->m_8 == s->m_0->m_8 && g_1080d458->m_c == s->m_0->m_c && s->m_238 == 2) {
                s_GAM_ent920 *ent = ((c_GAM_teamTab *)g_106adef0)->Func_100c5e00();
                if (m_0 == ent->m_14)
                    ((c_GAM_plList *)ent)->Shock(7.0f, 0);
            }
        }
    } else {
        m_4 = Yaw_101933f0(m_0);
    }
}

class c_GAM_seen {
public:
    void Tick(float dt);                            // 0x10193760

    c_GAM_player *m_0;
    int _04[2];
    unsigned int m_c;
    int _10[2];
    s_GAM_seenEnt m_e[0x40];
    int _818[2];
    float m_820;
    float m_824;
    int m_828;
};

// STUB: GAME 0x10193760 register allocation in the entry loop
void c_GAM_seen::Tick(float dt)
{
    m_820 = (float)(pow(0.5, dt) * m_820);
    if (m_828) {
        m_824 -= dt;
        if (!(m_824 > 0.0f)) {
            m_828--;
            m_824 = ((float)rand() * (2.0f / 32767.0f) - 1.0f) * 3.0f + 8.0f;
        }
    }
    if (m_828 == 2) {
        unsigned int id = m_0->m_6e4;
        if (id > 0 && id < 0x64) {
            float r = ((float)rand() * (2.0f / 32767.0f) - 1.0f) * 4.0f + 8.0f;
            m_0->SetMax(0, r);
        }
    }
    float t = m_0->m_678->m_b88 * dt;
    for (unsigned int i = 0; i < m_c; i++) {
        s_GAM_seenEnt *e = &m_e[i];
        e->m_18 -= t;
        if (e->m_18 < 0.0f) {
            c_Vector3 v;
            if (e->m_c && ((c_GAM_plGroup *)((c_GAM_e920Tab *)g_106adef0)->Get(m_0->m_8, m_0->m_c))->AnyOther(m_0, e->m_c, &v)) {
                e->m_c = 0;
                e->m_0 = v;
                e->m_1c = 15.0f;
                e->m_18 = 15.0f;
            } else {
                m_c--;
                m_e[i] = m_e[m_c];
                i--;
            }
        }
    }
}

class c_GAM_ai7 {
public:
    int FindSpot(c_Vector3 *from, c_Vector3 *out, int c); // 0x10195fe0
};

class c_GAM_ai9 {
public:
    int Func_10196910(c_Vector3 *a, c_Vector3 *b);  // 0x10196910
    int TestPos(float x, float y, float *z, int a, int b); // 0x101a8ea0
    int FindFree(float *z);                         // 0x101a9070

    c_GAM_player *m_0;
};

// STUB: GAME 0x10196910 x87 temporaries
int c_GAM_ai9::Func_10196910(c_Vector3 *a, c_Vector3 *b)
{
    c_Vector3 dir, pos;
    if (!((c_GAM_PLAY_infoD *)g_106adef0)->GetEnemyDir((s_GAM_eDirPl *)m_0, &dir))
        return 0;
    if (!FindFree((float *)&pos))
        return 0;
    if (((c_GAM_ai7 *)this)->FindSpot(&pos, b, 1)) {
        *a = pos;
        return 2;
    }
    int k;
    float dx, dy;
    for (unsigned int side = 0; side < 2; side++) {
        if (!side)
            k = rand() % 2;
        else
            k = 1 - k;
        switch (k) {
        case 0:
            dx = -dir.y - dir.x * 0.4f;
            dy = dir.x - dir.y * 0.4f;
            break;
        case 1:
            dx = dir.y - dir.x * 0.4f;
            dy = -dir.x - dir.y * 0.4f;
            break;
        }
        float step = 1.0f;
        float mult = 1.0f;
        int n = 0x14;
        do {
            c_Vector3 p;
            p.x = pos.x + step * dx;
            p.y = pos.y + step * dy;
            p.z = pos.z + 0.0f;
            int r = 0;
            if (COM_MAI_Get(p.x, p.y, &p.z)) {
                r = TestPos(p.x, p.y, &p.z, 0, 0);
                if (r)
                    r = (((c_GAM_ai7 *)this)->FindSpot(&p, b, 1) != 0) + 1;
            }
            switch (r) {
            case 0:
                mult *= 0.5f;
                step -= mult;
                break;
            case 1:
                step += mult;
                break;
            case 2:
                *a = p;
                return 2;
            }
            if (step > 5.0f)
                break;
        } while ((unsigned int)--n > 10);
    }
    return 0;
}

// Computer players, part 7: follow and visit orders, cover choice, aim spread, burst timing.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3 &operator+=(c_Vector3 b)
    {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
};
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float V_DistSq2(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    return x * x + y * y;
}
inline float V_DistZ(const c_Vector3 &a, c_Vector3 b) { return (float)fabs(a.z - b.z); }
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

class c_GAM_ai7;
struct s_GAM_hp7 {
    int _00[2];
    float m_8;
    int _0c;
    float m_10;
    float Rel() { return m_8 / m_10; }
};
struct s_GAM_burst {
    int _00[2];
    float m_8;
    unsigned int m_c;
};
struct s_GAM_wdef7 {
    int m_0;
    int _04[30];
    unsigned char m_7c;
    char _7d[0x123];
    s_GAM_burst **m_1a0;
};
struct s_GAM_wpn7 {
    s_GAM_wdef7 *m_0;
};
// Same function as c_GAM_ply8::SelectSlot; a separate name keeps the call from
// being turned into a loop.
class c_GAM_slotOwner {
public:
    void SelectSlot(int slot, int silent, int force); // 0x1018e3b0
};
class c_GAM_ply8 {
public:
    c_Vector3 GetHeadPos();                         // 0x1018ba90
    c_Vector3 BonePos(float ph, int a);             // 0x1018be50
    void SetPain(float hp);                         // 0x1018d600
    void SelectSlot(int slot, int silent, int force); // 0x1018e3b0
    int _00[2];
    int m_8;
    int _0c[0x2f];
    unsigned int m_c8;
    int _cc;
    c_Vector3 m_d0;
    int _dc[0x7d];
    s_GAM_hp7 *m_2d0;
    int _2d4[0x15];
    float m_328;
    int _32c[0x1f];
    int m_3a8[20];
    s_GAM_wpn7 *m_3f8[20];
    s_GAM_wpn7 *m_448;
    int m_44c;
    int _450[0x7c];
    float m_640;
    float m_644;
    float m_648;
    float m_64c;
    float m_650;
    float m_654;
    float m_658;
    int _65c[7];
    c_GAM_ai7 *m_678;
    int _67c[0x13];
    int m_6c8;
    int m_6cc;
    float m_6d0;
    int _6d4[0xfd];
    int m_ac8;
};
extern c_GAM_ply8 *g_1080d458;

// FUNCTION: GAME 0x1018ba90
c_Vector3 c_GAM_ply8::GetHeadPos()
{
    COM_EXCP_SetProc(7, 0x1c8bf58);
    c_Vector3 v = m_d0;
    COM_EXCP_SetProc(7, 0x1c8bf59);
    COM_EXCP_SetProc(4, (unsigned long)m_2d0);
    COM_EXCP_SetProc(7, 0x1c8bf5a);
    if (m_2d0->m_8 > 0.0f) {
        COM_EXCP_SetProc(7, 0x1c8bf5d);
        float ph = m_328;
        v += BonePos(ph, 1);
        COM_EXCP_SetProc(7, 0x1c8bf5e);
    } else {
        v.z += 0.1f;
    }
    COM_EXCP_SetProc(7, 0x1c8bf5f);
    return v;
}

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual unsigned int GetW();    // +0x3c
    virtual unsigned int GetH();    // +0x40
};
extern c_GAM_drv7 *g_1077748c;

// FUNCTION: GAME 0x1018d600
void c_GAM_ply8::SetPain(float hp)
{
    float a = hp / m_2d0->m_10 * 0.6f + 0.2f;
    if (0.6f < a)
        a = 0.6f;
    m_644 = m_640 = a;
    a = hp / m_2d0->m_10 * 200.0f + 80.0f;
    if (128.0f < a)
        a = 128.0f;
    m_648 = a;
    float w = (float)g_1077748c->GetW();
    float h = (float)g_1077748c->GetH();
    m_64c = (GAM_Rnd1() * 0.25f + 0.5f) * w;
    m_650 = (GAM_Rnd1() * 0.25f + 0.5f) * h;
    m_654 = GAM_Rnd1() * 0.2f + 1.5f;
    m_658 = GAM_Rnd1() * 0.2f + 1.5f;
}

class c_GAM_sndQ {
public:
    float Play(int a, int b);                       // 0x101ac350
};
extern c_GAM_sndQ g_10803618;
extern int g_10777d28;

// STUB: GAME 0x1018e3b0 one register differs in the burst table load
void c_GAM_ply8::SelectSlot(int slot, int silent, int force)
{
    if (m_6c8)
        return;
    int id = m_3a8[slot];
    if (!id)
        return;
    if (!force && id == m_44c) {
        if (slot != 9)
            return;
        int want = m_ac8;
        if (want && (!m_448 || m_448->m_0->m_0 != want)) {
            unsigned int i;
            for (i = 0; i < 20; i++)
                if (m_3f8[i] && m_3f8[i]->m_0->m_0 == want)
                    break;
            if (i != 20) {
                ((c_GAM_slotOwner *)this)->SelectSlot(i, 0, 0);
                return;
            }
        }
        slot = -1;
    } else if (!silent && g_10777d28 == 1 && (m_3f8[slot]->m_0->m_7c & 0x10))
        return;
    m_6cc = slot;
    m_6c8 = 1;
    if (m_448) {
        s_GAM_wdef7 *w = m_448->m_0;
        s_GAM_burst *b = w->m_1a0[0];
        m_6d0 = (b->m_c - 1) / b->m_8;
        g_10803618.Play(6, 0);
    } else
        m_6d0 = 0.0f;
}

struct s_GAM_spot {
    c_Vector3 m_pos;
    int m_used;
    float m_w;
    int _14[3];
};
class c_GAM_spots {
public:
    int GetBest(c_Vector3 *out);                    // 0x10193600
    int _00[3];
    unsigned int m_num;
    int m_on;
    int _14;
    s_GAM_spot m_spot[1];
};

// FUNCTION: GAME 0x10193600
int c_GAM_spots::GetBest(c_Vector3 *out)
{
    if (m_on) {
        float best = 0.0f;
        for (unsigned int i = 0; i < m_num; i++) {
            if (m_spot[i].m_w < 0.0f && m_spot[i].m_used) {
                float sum = 1.0f;
                for (unsigned int j = 0; j < m_num; j++) {
                    if (m_spot[j].m_used) {
                        float d = 1.0f / (V_Dist(m_spot[j].m_pos, m_spot[i].m_pos) + 1.0f);
                        if (m_spot[j].m_w < 0.0f)
                            sum += d;
                        else {
                            if (d > 0.2)
                                return 0;
                            sum -= d * 5.0f;
                        }
                    }
                }
                if (sum > best) {
                    best = sum;
                    *out = m_spot[i].m_pos;
                }
            }
        }
        if (best != 0.0f)
            return 1;
    }
    return 0;
}

struct s_GAM_stand {
    int m_0;
    int m_4;
    int m_8;
    float m_c;
};
class c_GAM_ai7 {
public:
    int FindSpot(c_Vector3 *from, c_Vector3 *out, int c); // 0x10195fe0
    int TestSpot(s_GAM_stand *s, c_Vector3 *pos, c_Vector3 *from, int c); // 0x101a54e0
    void SetSpread(float amp, float dist, int none); // 0x10196800
    void WakeNear();                                // 0x101972c0
    void Disturb(c_GAM_ply8 *p, int a);             // 0x101a3b20
    void FollowPoint();                             // 0x101977d0
    int Follow(c_GAM_ply8 *p, int first);           // 0x10197ea0
    int FollowPlayer(int first);                    // 0x10197fb0
    int Visit(c_GAM_ply8 *p, int first);            // 0x101980d0
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    c_GAM_ply8 *m_0;
    int _04[0x5b];
    int m_170;
    int _174[3];
    c_Vector3 m_180;
    int m_18c;
    int _190[0x13];
    int m_1dc;
    c_GAM_ply8 *m_1e0;
    int m_1e4;
    int _1e8[0x14];
    int m_238;
    int _23c[0x24];
    c_Vector3 m_2cc;
    int _2d8[7];
    int m_2f4;
    int _2f8[11];
    unsigned int m_324;
    int m_328;
    int _32c;
    s_GAM_spot m_330[1];
    int _350[0x21a];
    float m_bb8;
    int _bbc;
    float m_bc0;
    int _bc4[0x2b];
    int m_c70;
    int _c74[0x7f];
    float m_e70;
};

// FUNCTION: GAME 0x10195fe0
int c_GAM_ai7::FindSpot(c_Vector3 *from, c_Vector3 *out, int c)
{
    for (unsigned int i = 0; i < m_324; i++) {
        if (m_330[i].m_w < 0.0f) {
            c_Vector3 v = m_330[i].m_pos;
            s_GAM_stand s;
            c_Vector3 f = *from;
            s.m_c = (float)atan2(v.x - f.x, v.y - f.y);
            s.m_0 = 1;
            s.m_8 = 1;
            s.m_4 = 0;
            if (!TestSpot(&s, &v, from, c)) {
                s.m_8 = 2;
                if (!TestSpot(&s, &v, from, c)) {
                    s.m_8 = 3;
                    if (!TestSpot(&s, &v, from, c))
                        continue;
                }
            }
            if (out)
                *out = v;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10196800
void c_GAM_ai7::SetSpread(float amp, float dist, int none)
{
    float f = m_bb8;
    f -= m_0->m_2d0->Rel();
    f /= m_bb8;
    if (f > 0.0f) {
        float add = m_bc0;
        add *= f;
        amp += add;
    }
    if (none) {
        memset(&m_2cc, 0, sizeof(m_2cc));
        return;
    }
    if (dist < 12.0f)
        amp = (12.0f - dist) * amp * 0.0833333358168602f;
    m_2cc.x = GAM_Rnd1() * amp * dist * 0.1f;
    m_2cc.y = GAM_Rnd1() * amp * dist * 0.1f;
    m_2cc.z = GAM_Rnd1() * amp * dist * 0.1f;
}

extern unsigned int g_1080c770;
extern c_GAM_ply8 *g_1080c774[];
extern float g_106adef0[10][10];

// FUNCTION: GAME 0x101972c0
void c_GAM_ai7::WakeNear()
{
    int side = m_0->m_8;
    c_Vector3 pos = m_0->m_d0;
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_ply8 *q = g_1080c774[i];
        if (q != m_0 && g_106adef0[side][q->m_8] >= 0.0f && (~q->m_c8 & 0x2000)
            && V_DistZ(pos, q->m_d0) < 1.8f && V_DistSq2(pos, q->m_d0) < 1.0f && q->m_678)
            q->m_678->Disturb(m_0, 1);
    }
}

class c_GAM_leadList {
public:
    c_GAM_ply8 *Get();                              // 0x100cdfa0
};
extern c_GAM_leadList g_106b4508;
extern int g_106b4514;
extern int g_106b4518;
extern float g_1077811c;

// FUNCTION: GAME 0x101977d0
void c_GAM_ai7::FollowPoint()
{
    if (m_328 || g_106b4518 || !g_106b4514)
        return;
    if (g_106b4508.Get() != m_0)
        return;
    m_238 = 1;
    if (m_c70 || !g_1080d458)
        return;
    c_Vector3 *pos = &g_1080d458->m_d0;
    float d = V_Dist(*pos, m_0->m_d0);
    if (d > 3.0f && (g_1077811c == 0.0f || d < g_1077811c)) {
        if (m_170 != 1 || V_DistSq(*pos, m_180) > 0.25f) {
            MoveTo(pos, -1, 2.0f);
            m_2f4 = 0;
        }
    }
}

// FUNCTION: GAME 0x10197ea0
int c_GAM_ai7::Follow(c_GAM_ply8 *p, int first)
{
    if (m_c70)
        return 0;
    if (m_238 == 3)
        m_238 = 1;
    if (first)
        m_1e4 = 3;
    else if (--m_1e4 == 0)
        return 0;
    if (m_170 != 1 || V_DistSq(p->m_d0, m_180) > 0.25f)
        MoveTo(&p->m_d0, -1, 0.8f);
    m_2f4 = 0;
    m_18c = 6;
    m_1dc = 1;
    m_1e0 = p;
    return 1;
}

// FUNCTION: GAME 0x10197fb0
int c_GAM_ai7::FollowPlayer(int first)
{
    if (m_c70)
        return 0;
    if (m_238 == 3)
        m_238 = 1;
    if (first)
        m_1e4 = 40;
    else if (--m_1e4 == 0)
        return 0;
    if (m_170 != 1 || V_DistSq(g_1080d458->m_d0, m_180) > 0.25f)
        MoveTo(&g_1080d458->m_d0, -1, 0.8f);
    m_2f4 = 0;
    m_18c = 6;
    m_1dc = 4;
    m_1e0 = g_1080d458;
    m_e70 = 3.0f;
    return 1;
}

// FUNCTION: GAME 0x101980d0
int c_GAM_ai7::Visit(c_GAM_ply8 *p, int first)
{
    if (m_c70)
        return 0;
    if (m_238 == 3)
        m_238 = 1;
    if (first)
        m_1e4 = 3;
    else if (--m_1e4 == 0)
        return 0;
    if (m_170 != 1 || V_DistSq(p->m_d0, m_180) > 0.25f)
        MoveTo(&p->m_d0, -1, 0.8f);
    m_2f4 = 0;
    m_18c = 6;
    m_1dc = 3;
    m_1e0 = p;
    return 1;
}

struct s_GAM_fireDef {
    int _00[2];
    float m_8;
    float m_c;
    float m_10;
    unsigned int m_14;
};
class c_GAM_fireSeq {
public:
    void Tick(float dt);                            // 0x1019e870
    s_GAM_fireDef *m_0;
    int m_4;
    float m_8;
    unsigned int m_c;
    float m_10;
};

// FUNCTION: GAME 0x1019e870
void c_GAM_fireSeq::Tick(float dt)
{
    m_8 += dt;
    switch (m_4) {
    case 1:
        if (!m_0) {
            m_4 = 4;
            return;
        }
        if (m_8 >= m_0->m_8) {
            m_8 = 0.0f;
            m_4 = 2;
            float r = m_0->m_c * 0.3f;
            m_10 = GAM_Rnd1() * r + m_0->m_c;
        }
        break;
    case 2:
        if (m_8 >= m_10) {
            m_c++;
            m_8 = 0.0f;
            if (!m_0 || m_c >= m_0->m_14) {
                m_4 = 4;
                return;
            }
            m_4 = 3;
            float r = m_0->m_10 * 0.3f;
            m_10 = GAM_Rnd1() * r + m_0->m_10;
        }
        break;
    case 3:
        if (!m_0) {
            m_4 = 4;
            return;
        }
        if (m_8 >= m_10) {
            m_8 = 0.0f;
            m_4 = 2;
            float r = m_0->m_c * 0.3f;
            m_10 = GAM_Rnd1() * r + m_0->m_c;
        }
        break;
    }
}

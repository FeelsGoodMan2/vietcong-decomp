// Multiplayer, part 4: player search by name, bit stream reading, float packing, player snapshot, kick queue.
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

struct s_GAM_plEnt4 {
    int m_id;
    int _04[9];
    char m_name[0x100];
};
struct s_GAM_cmdArgs {
    int _00;
    char *m_arg;
};
extern s_GAM_plEnt4 *g_mpPlayers[64];
extern void *g_1020da80;

__declspec(dllimport) void CNS_AddTxt(char *txt);
__declspec(dllimport) unsigned int NET_DisconnectPlayer(void *net, void *id);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
void GAM_PlayerCmd(int id, int a, int b);           // 0x10144760

// FUNCTION: GAME 0x10144910
void GAM_FindPlayerCmd(s_GAM_cmdArgs *c, int a, int b)
{
    char msg[0x100];
    char name[0x100];
    char find[0x100];
    int found = 0;
    strcpy(find, c->m_arg);
    COM_TXT_ConvertToSmallCaseString(find);
    for (unsigned int i = 0; i < 64; i++) {
        if (g_mpPlayers[i]) {
            strcpy(name, g_mpPlayers[i]->m_name);
            COM_TXT_ConvertToSmallCaseString(name);
            if (COM_TXT_strings_same(name, find)) {
                if (found) {
                    sprintf(msg, "More %s players found. Use list command and player id please.", name);
                    CNS_AddTxt(msg);
                    return;
                }
                found = g_mpPlayers[i]->m_id;
            }
        }
    }
    if (found) {
        GAM_PlayerCmd(found, a, b);
    } else {
        sprintf(msg, "%s not found. Use list command and player id please.", c->m_arg);
        CNS_AddTxt(msg);
    }
}

// FUNCTION: GAME 0x1014b240
void GAM_BitGet(unsigned char *buf, unsigned int *pos, unsigned char *dst, unsigned int n)
{
    unsigned int left = n;
    unsigned int v = *pos;
    unsigned char *p = buf + (v >> 3);
    unsigned int avail = 8 - (v & 7);
    while (left) {
        unsigned int k = left > 8 ? 8 : left;
        left -= k;
        unsigned char c = 0;
        unsigned int sh = 0;
        while (k) {
            unsigned char b = *p;
            unsigned int m = avail;
            if (avail >= k)
                m = k;
            b >>= 8 - avail;
            b &= 0xff >> (8 - m);
            b <<= sh;
            c |= b;
            sh += m;
            avail -= m;
            if (!avail) {
                p++;
                avail = 8;
            }
            k -= m;
        }
        *dst++ = c;
    }
    *pos += n;
}

// STUB: GAME 0x1014b410 mask and exponent registers assigned in another order
int GAM_PackFloat(float f, int eb, int mb, unsigned int *out)
{
    if (f == 0.0f) {
        *out = (1 << eb) + 3;
        return eb + mb + 1;
    }
    unsigned int bits = *(unsigned int *)&f;
    int sh = 23 - mb;
    unsigned int mm = (0x7fffff << sh) & 0x7fffff;
    int em = 0xff >> (8 - eb);
    int e = (bits >> 23) & 0xff;
    unsigned int sign = bits >> 31;
    e -= 0x80;
    if (e & 0x80000000) {
        if ((unsigned int)e >> (eb - 1) != 0xffffffff >> (eb - 1))
            e = -1 << (eb - 1);
    }
    *out = sign | ((e & em) << 1) | (((bits & mm) >> sh) << (eb + 1));
    return eb + mb + 1;
}

class c_GAM_netPl4 {
public:
    void Tick(float dt, int p);                     // 0x10154700
    void Send(int p, float t, int full, int d);     // 0x10154e30
    int NeedFull()
    {
        if (m_274 > 8.0f) {
            m_274 = 0.0f;
            return 1;
        }
        return 0;
    }

    unsigned char _00[0x270];
    float m_270;
    float m_274;
    int _278;
    float m_27c;
    unsigned char _280[0x29e0];
    unsigned char m_2c60[64];
};

// FUNCTION: GAME 0x10154700
void c_GAM_netPl4::Tick(float dt, int p)
{
    m_270 += dt;
    m_274 += dt;
    m_27c += dt;
    if (m_270 < 0.05f)
        return;
    if (m_27c > 0.6f) {
        m_27c = (rand() * (2.0f / 32767.0f) - 1.0f) * 0.1f;
        unsigned int *d = (unsigned int *)m_2c60;
        unsigned int n = 16;
        do {
            *d++ = 0x01010101u;
        } while (--n);
    }
    int full = m_274 > 8.0f;
    if (full)
        m_274 = 0.0f;
    Send(p, m_270, full, 0);
    m_270 = (rand() * (2.0f / 32767.0f) - 1.0f) * 0.005f;
}

struct s_GAM_vec4 {
    float x, y, z;
};
class c_GAM_pl4 {
public:
    s_GAM_vec4 GetPos();                            // 0x1018b9a0
    float GetA();                                   // 0x1018ba40
    float GetB();                                   // 0x1018ba30
    short GetC();                                   // 0x1018c890
    float Get_f8() { return m_f8; }
    float Get_100() { return m_100; }
    float Get_104() { return m_104; }
    int Get_44c() { return m_44c; }

    int m_00;
    int _04[0x3d];
    float m_f8;
    int _fc;
    float m_100;
    float m_104;
    unsigned char _108[0x1c8];
    int *m_2d0;
    unsigned char _2d4[0x178];
    int m_44c;
    unsigned char _450[0x1d8];
    char m_628;
    char _629[3];
    char m_62c;
};
struct s_GAM_snap4 {
    int m_00;
    int m_04;
    int _08[3];
    s_GAM_vec4 m_14;
    float m_20;
    float m_24;
    float m_28;
    float m_2c;
    float m_30;
    float m_34;
    float m_38;
    char m_3c;
    short m_3e;
    short m_40;
    short m_42;
    int _44[5];
    int m_58;
    char m_5c;
    int m_60[16];
};
class c_GAM_ctl4 {
public:
    void InitSnap();                                // 0x101635a0

    int _00[0x3d];
    c_GAM_pl4 *m_f4;
    int _f8[10];
    s_GAM_snap4 m_120;
    s_GAM_snap4 m_1c0;
};

// FUNCTION: GAME 0x101635a0
void c_GAM_ctl4::InitSnap()
{
    s_GAM_snap4 *s = &m_120;
    s->m_00 = 0;
    s->m_04 = m_f4->m_00;
    s->m_14 = m_f4->GetPos();
    s->m_20 = m_f4->GetA();
    s->m_24 = m_f4->Get_f8();
    s->m_28 = m_f4->GetB();
    s->m_2c = m_f4->Get_100();
    s->m_30 = 0.0f;
    s->m_34 = m_f4->Get_104();
    s->m_38 = 0.0f;
    s->m_3c = m_f4->m_628;
    s->m_3e = m_f4->m_62c;
    s->m_40 = m_f4->Get_44c();
    s->m_42 = m_f4->GetC();
    s->m_58 = m_f4->m_2d0[2];
    s->m_5c = 0;
    memset(s->m_60, 0, sizeof(s->m_60));
    m_1c0 = *s;
}

struct s_GAM_kickEnt {
    void *m_id;
    float m_t;
    int m_08;
};
struct s_GAM_kickList {
    void RemoveAt(unsigned char i)
    {
        m_num--;
        for (unsigned int k = i; k < m_num; k++)
            m_ent[k] = m_ent[k + 1];
    }
    int Add(s_GAM_kickEnt *e)
    {
        if (m_num == 64)
            RemoveAt(0);
        m_ent[m_num++] = *e;
        return m_num;
    }
    unsigned int m_num;
    s_GAM_kickEnt m_ent[64];
};
class c_GAM_kickQueue {
public:
    void Tick(float dt);                            // 0x1016bca0
    s_GAM_kickList m_wait;
    s_GAM_kickList m_done;
};

static inline void Drop(s_GAM_kickList *list)
{
    if (list->m_num == 64)
        list->RemoveAt(0);
}

// FUNCTION: GAME 0x1016bca0
void c_GAM_kickQueue::Tick(float dt)
{
    for (unsigned int i = 0; i < m_wait.m_num; i++) {
        m_wait.m_ent[i].m_t -= dt;
        if (m_wait.m_ent[i].m_t <= 0.0f) {
            NET_DisconnectPlayer(g_1020da80, m_wait.m_ent[i].m_id);
            Drop(&m_done);
            m_done.m_ent[m_done.m_num] = m_wait.m_ent[i];
            m_done.m_num = m_done.m_num + 1;
            m_wait.m_num--;
            m_wait.m_ent[i] = m_wait.m_ent[m_wait.m_num];
            i--;
        }
    }
}

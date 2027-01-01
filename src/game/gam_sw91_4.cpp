// Swarm 91, part 4: speech queue, tick.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
__forceinline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
__forceinline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

struct s_SNDS_SpeechInfo { int m_0; int m_4; };     // +0x04 letter: I, M, S, W
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) int SNDS_PlaySpeech(unsigned long player, unsigned long id, void *ctrl, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
__declspec(dllimport) int SNDS_GetSpeechInfo(unsigned long id, s_SNDS_SpeechInfo *i);

class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    int IsDead();                                   // 0x1018cc80
    void Inc334();                                  // 0x1016fc00
    void LookAtSpeaker(int id);                     // 0x1017bd20
    int _00[0x32];
    unsigned int m_c8;
    int _cc[0x184];
    float m_6dc;                                    // +0x6dc hearing distance of his speech
};
extern c_GAM_player *g_1080d458;
c_GAM_player *GAM_PL_FindByNetId(unsigned int id);  // 0x1018ec80
void SC_SpeachRadio(unsigned long id, unsigned long snd, float *time); // 0x101ba890

struct s_GAM_cam91 { c_Vector3 m_0; };
class c_GAM_drv7 {
public:
#define VX4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
    VX4(0) VX4(4) VX4(8) VX4(12) VX4(16) VX4(20) VX4(24)
    virtual s_GAM_cam91 *GetCamera();               // +0x70
};
extern c_GAM_drv7 *g_1077748c;

class c_GAM_Radio {
public:
    int GetPos(c_Vector3 *out);                     // 0x100cdd00
    void SetFlag80000();                            // 0x100cdf60
    int _00[5];
    float m_14;
};
extern c_GAM_Radio g_106b4508;

class c_GAM_speechS {               // a line of speech with its subtitle
public:
    void Stop(int a, int b);                        // 0x10118c30
    __forceinline void FindPlayer()
    {
        if (m_48 != -1) {
            m_44 = GAM_PL_FindByNetId(m_48);
            if (m_44) {
                m_44->Inc334();
                m_48 = -1;
            }
        }
    }
    unsigned int m_0;
    void **m_4;
    unsigned int m_8;               // sound
    unsigned int m_c;               // speech
    int m_10;
    int m_14, m_18;                 // two group numbers, all of a group are dropped together
    int m_1c;
    int m_20;                       // over the radio
    int m_24;
    int m_28;                       // too far away for the subtitle
    unsigned int m_2c;
    int _30[2];
    float m_38;                     // time left
    float m_3c;                     // length
    int m_40;
    c_GAM_player *m_44;
    int m_48;                       // network id of the player, -1
};
extern c_GAM_speechS g_1071d078[];  // running
extern unsigned int g_1071d06c;
extern c_GAM_speechS g_10775d00[];  // waiting
extern unsigned int g_10770d54;

extern int g_10768760;              // radio chatter: 1 ambient, 2 before and 3 during an answer
extern int g_10768764;
extern float g_10768768;
extern int g_1076876c;
extern int g_10770e90, g_10770e94;
extern unsigned int g_10770e98;
extern int g_10770e9c[5], g_10770eb0[5];

__forceinline void SND_Play(unsigned long id, void *pos, unsigned long type, unsigned long flags)
{
    SNDS_PlaySound(COM_SndExt_GetPlayer(1), id, COM_SndCtrl_Create(pos, type, 0), type, 0, flags, 0, 0);
}
__forceinline void SND_Speak(unsigned long id, void *pos, unsigned long type, unsigned long b, unsigned long flags)
{
    SNDS_PlaySpeech(COM_SndExt_GetPlayer(1), id, COM_SndCtrl_Create(pos, type, b), type, 0, flags, 0);
}

__forceinline void GAM_DropA(const int *ids, unsigned int num)
{
    for (unsigned int k = 0; k < num; k++) {
        int id = ids[k];
        unsigned int i = 0;
        while (i < g_10770d54) {
            if (g_10775d00[i].m_14 == id) {
                g_10775d00[i].Stop(1, 1);
                g_10775d00[i] = g_10775d00[--g_10770d54];
            } else
                i++;
        }
    }
}
__forceinline void GAM_DropB(const int *ids, unsigned int num)
{
    for (unsigned int k = 0; k < num; k++) {
        int id = ids[k];
        unsigned int i = 0;
        while (i < g_10770d54) {
            if (g_10775d00[i].m_18 == id) {
                g_10775d00[i].Stop(1, 1);
                g_10775d00[i] = g_10775d00[--g_10770d54];
            } else
                i++;
        }
    }
}

// STUB: GAME 0x10119370 pointers into the queue kept per member; emutest OK 159/164 branches
void GAM_10119370(float dt)
{
    int a[25], b[25];
    unsigned int numA, numB, i, j;
    int cur;
    s_SNDS_SpeechInfo si;
    c_Vector3 pos;
    float range;
    switch (g_10768760) {
    case 1:
        if (g_10768768 < 10.0f) {
            g_10768768 += dt;
            if (g_10768768 > 10.0f) {
                SC_SpeachRadio(g_10770e9c[0], g_10770eb0[0], 0);
                g_10768768 = GAM_Rnd1() * 5.0f + 120.0f;
            }
        } else {
            g_10768768 -= dt;
            if (g_10768768 < 100.0f) {
                if (g_10770e98 > 1) {
                    unsigned int k = rand() % (g_10770e98 - 1) + 1;
                    SC_SpeachRadio(g_10770e9c[k], g_10770eb0[k], 0);
                }
                g_10768768 = GAM_Rnd1() * 5.0f + 120.0f;
            }
        }
        break;
    case 2:
        g_10768768 -= dt;
        if (!(g_10768768 > 0.0f)) {
            if (!g_1076876c) {
                g_10768760 = 0;
                g_10768764 = 0;
            } else {
                g_10768760 = 3;
                g_10768768 = 0;
                SC_SpeachRadio(g_10770e90, g_10770e94, &g_10768768);
                g_10768768 += 0.5f;
            }
        }
        break;
    case 3:
        g_10768768 -= dt;
        if (!(g_10768768 > 0.0f)) {
            g_10768760 = 0;
            g_10768764 = 0;
        }
        break;
    }
    cur = g_10768764;
    if (!cur)
        cur = -1;

    numB = 0;
    numA = 0;
    i = 0;
    while (i < g_1071d06c) {
        c_GAM_speechS *e = &g_1071d078[i];
        e->FindPlayer();
        if (e->m_44) {
            if (e->m_44->IsDead())
                e->m_38 = -10000.0f;
            else
                e->m_44->LookAtSpeaker(e->m_c);
        }
        float t = e->m_38 - dt;
        e->m_38 = t;
        if (!(t > 0.0f)) {
            if (t < -9999.0f) {
                if (e->m_14)
                    a[numA++] = e->m_14;
                if (e->m_18)
                    b[numB++] = e->m_18;
            }
            e->Stop(1, 0);
            g_1071d06c--;
            for (j = i; j < g_1071d06c; j++)
                g_1071d078[j] = g_1071d078[j + 1];
        } else
            i++;
    }
    GAM_DropA(a, numA);
    GAM_DropB(b, numB);

    numB = 0;
    numA = 0;
    for (i = 0; i < g_10770d54; i++) {
        c_GAM_speechS *q = &g_10775d00[i];
        if (q->m_14 == cur)
            continue;
        q->m_38 -= dt;
        q->FindPlayer();
        if (q->m_44 && q->m_44->IsDead())
            q->m_38 = -10000.0f;
        if (q->m_38 > 0.0f)
            continue;
        if (g_1071d06c < 25 && q->m_38 > -9999.0f) {
            if (q->m_20)
                g_106b4508.SetFlag80000();
            c_GAM_speechS *e = &g_1071d078[g_1071d06c];
            *e = *q;
            e->m_38 = q->m_3c;
            if (e->m_44) {
                range = e->m_44->m_6dc;
                pos = e->m_44->Get_d0();
                if (q->m_c) {
                    SNDS_GetSpeechInfo(q->m_c, &si);
                    switch (si.m_4) {
                    case 'W':
                        range *= 0.5f;
                        break;
                    case 'S':
                        range *= 2.0f;
                        break;
                    case 'I':
                    case 'M':
                        range *= 10.0f;
                        break;
                    }
                }
            } else if (!e->m_40) {
                range = g_106b4508.m_14;
                g_106b4508.GetPos(&pos);
            }
            if (g_1071d078[g_1071d06c].m_40)
                g_1071d078[g_1071d06c].m_28 = 0;
            else
                g_1071d078[g_1071d06c].m_28 = V_Dist(g_1077748c->GetCamera()->m_0, pos) > range ? 1 : 0;
            g_1071d06c++;
            if (q->m_8) {
                if (q->m_44)
                    SND_Play(q->m_8, q->m_44, 7, 0xa0007000);
                else if (q->m_40)
                    SND_Play(q->m_8, 0, 5, 0x7000);
                else if (g_1080d458 && (g_1080d458->m_c8 & 1))
                    SND_Play(q->m_8, 0, 0x11, 0x3007000);
                else
                    SND_Play(q->m_8, 0, 10, 0x80007000);
            }
            if (q->m_c) {
                SNDS_GetSpeechInfo(q->m_c, &si);
                if (q->m_44) {
                    if (si.m_4 != 'I') {
                        if (q->m_2c & 2)
                            SND_Speak(q->m_c, q->m_44, 0x13, q->m_c, 0xa0007000);
                        else
                            SND_Speak(q->m_c, q->m_44, 0x10, q->m_c, 0xa0007000);
                    } else
                        SND_Speak(q->m_c, q->m_44, 0x13, q->m_c, 0x22007000);
                } else if (q->m_40)
                    SND_Speak(q->m_c, 0, 5, 0, 0x7000);
                else if (g_1080d458 && (g_1080d458->m_c8 & 3))
                    SND_Speak(q->m_c, (void *)q->m_c, 0x11, 0, 0x3007000); // the id as position, as in the original
                else if (si.m_4 == 'I' || (q->m_2c & 1))
                    SND_Speak(q->m_c, 0, 0x14, 0, 0x7000);
                else if (q->m_2c & 2)
                    SND_Speak(q->m_c, 0, 0x14, 0, 0x80007000);
                else if (q->m_2c & 0x10)
                    SND_Speak(q->m_c, 0, 0x19, 0, 0x80007000);
                else
                    SND_Speak(q->m_c, 0, 10, 0, 0x80007000);
            }
        } else {
            if (q->m_14)
                a[numA++] = q->m_14;
            if (q->m_18)
                b[numB++] = q->m_18;
            q->Stop(1, 1);
        }
        g_10770d54--;
        for (j = i; j < g_10770d54; j++)
            g_10775d00[j] = g_10775d00[j + 1];
        i--;
    }
    GAM_DropA(a, numA);
    GAM_DropB(b, numB);
}

// Swarm 60, part 11: speech of an AI soldier.
#include <windows.h>
#include <stdlib.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
struct s_SNDC_SampleHeader { int _00[5]; };
__declspec(dllimport) int SNDS_iOpenSpeechFile(unsigned long id, s_SNDC_SampleHeader *h, char *name, char **data);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long i);
__declspec(dllimport) int SNDS_PlaySpeech(unsigned long player, unsigned long id, void *ctrl, unsigned long a, unsigned long b,
                                          unsigned long c, unsigned long d);

struct s_GAM_e920 { int _00[0x1d3]; int m_74c; int _750[0x70]; float m_910[1]; };
class c_GAM_e920Tab {
public:
    s_GAM_e920 *Get(int side, unsigned int i);      // 0x100c5dc0
};
extern float g_106adef0[10][10];
class c_GAM_ai678 {
public:
    int Func_101a5300();                            // 0x101a5300
};
class c_GAM_ply8b {
public:
    int Is_2d0_Inside();                            // 0x1018cca0
    int _00;
    int m_4;
    int m_8;
    unsigned int m_c;
    int _10[0x2f];
    unsigned int m_cc;              // +0xcc
    int _d0[0x7f];
    int m_2cc;                      // +0x2cc
    int _2d0[0xea];
    c_GAM_ai678 *m_678;             // +0x678
    int _67c[0x190];
    float m_cbc[63];                // +0xcbc
    float m_db8;                    // +0xdb8
};
extern c_GAM_ply8b *g_1080d458;
extern int g_1020da7c;
extern float g_10219624[], g_102195bc[];
extern int g_102196f4[], g_1021968c[], g_1021975c[];
struct s_GAM_sayTab { unsigned int m_num; int m_id[5]; };
extern s_GAM_sayTab g_10812678[];
struct s_GAM_diffRnd { unsigned int m_0; float m_4; float m_8; };
void GAM_DiffRange(s_GAM_diffRnd *r);               // 0x101c1e00
float GAM_SpeechMaxTimeId(int id);                  // 0x10118e30

// STUB: GAME 0x101c1fa0 frame 4 bytes short, registers
void GAM_AiSay(c_GAM_ply8b *p, int what, float a, float b, int c)
{
    COM_EXCP_SetProc(0, 0x3ab09c);
    if (p->Is_2d0_Inside() || (p->m_cc & 0x10000))
        return;
    COM_EXCP_SetProc(0, 0x3ab09d);
    if (!c) {
        if (rand() * 3.0518509447574615e-05f > g_10219624[what])
            return;
        if (p->m_db8 > 0.0f)
            return;
        if (p->m_cbc[what] > 0.0f)
            return;
        if (g_1020da7c == 2) {
            if (!p->m_678)
                return;
            if (GAM_SpeechMaxTimeId((int)p) > 0.0f)
                return;
            if (p->m_678->Func_101a5300() && !g_102196f4[what])
                return;
        } else if (p->m_4 == 1) {
            return;
        }
        if (g_1021968c[what])
            p->m_db8 = 3.0f;
        p->m_cbc[what] = g_102195bc[what] * 0.5f;
    }
    COM_EXCP_SetProc(0, 0x3ab0a6);
    int voice = p->m_2cc;
    s_GAM_e920 *g = ((c_GAM_e920Tab *)g_106adef0)->Get(p->m_8, p->m_c);
    int slot;
    if (c) {
        slot = c;
    } else {
        slot = what * 2;
        if (g && g->m_74c)
            slot++;
        else
            slot += 2;
    }
    COM_EXCP_SetProc(0, 0x3ab0a7);
    int idx = slot + voice + voice * 108;
    if (!g_10812678[idx].m_num)
        return;
    s_GAM_diffRnd r;
    GAM_DiffRange(&r);
    if (g && !c) {
        float *tm = g->m_910;
        COM_EXCP_SetProc(0, 0x3ab0a8);
        unsigned int i;
        for (i = 0; i < r.m_0; i++) {
            if (tm[i] == 0.0f) {
            int hostile;
            float v;
            if (g_1080d458 && g_106adef0[p->m_8][g_1080d458->m_8] < 0.0f) {
                hostile = 1;
                v = r.m_4 * 1.8f;
            } else {
                hostile = 0;
                v = r.m_4;
            }
            tm[i] = v;
            for (unsigned int j = 0; j < r.m_0; j++) {
                if (i != j && tm[j] == 0.0f) {
                    tm[j] = ((rand() * 6.103701889514923e-05f - 1.0f) * 0.3f + 1.0f) * r.m_8;
                    if (hostile)
                        tm[j] *= 1.8f;
                }
            }
                break;
            }
        }
        if (i == r.m_0)
            return;
    }
    COM_EXCP_SetProc(0, 0x3ab0a9);
    unsigned int k = rand() % g_10812678[idx].m_num;
    if (a > 0.0f)
        rand();
    unsigned long flags = 0x80007000;
    if (g_1021968c[what])
        flags = 0xa0007000;
    COM_EXCP_SetProc(0, 0x3ab0aa);
    unsigned long prio = g_1021975c[what] ? 0x15 : 0x10;
    COM_EXCP_SetProc(0, 0x3ab0ab);
    unsigned long id;
    for (;;) {
        id = g_10812678[idx].m_id[k];
        if (id == 0x2f9b)
            id = 0x2f9c;
        s_SNDC_SampleHeader h;
        char name[260];
        char *data;
        if (SNDS_iOpenSpeechFile(id, &h, name, &data))
            break;
        if (!--g_10812678[idx].m_num)
            return;
        g_10812678[idx].m_id[k] = g_10812678[idx].m_id[g_10812678[idx].m_num];
        k = rand() % g_10812678[idx].m_num;
    }
    SNDS_PlaySpeech(COM_SndExt_GetPlayer(1), id, COM_SndCtrl_Create(p, prio, id - 0x10000000), prio, 0, flags, 0);
    COM_EXCP_SetProc(0, 0x3ab0ac);
    COM_EXCP_SetProc(0, 0x3ab0ff);
}

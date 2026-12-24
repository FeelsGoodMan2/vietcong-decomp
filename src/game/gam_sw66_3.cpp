#include <windows.h>
#include <string.h>

__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long i);
__declspec(dllimport) char *UNI_UniToAnsi(unsigned short *s, char *d, int n);
__declspec(dllimport) void CNS_AddTxtSysTime(char *s);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
extern "C" int swprintf(unsigned short *buf, const unsigned short *fmt, ...); // 0x101d70cd
void GAM_WcsCat(unsigned short *d, const unsigned short *s); // 0x101d75ae

#pragma pack(push, 1)
struct s_GAM_killMsg {
    unsigned char m_0;
    unsigned char m_1;          // weapon
    int m_2;                    // victim id
    int m_6;                    // killer id
};
#pragma pack(pop)

class s_GAM_PL_678 {
public:
    void Func_101a5070(int i, int id, float t, int v);         // 0x101a5070
};

struct s_GAM_bodyPos { int _00[4]; float m_10; };

class c_GAM_body {
public:
    void SetHp(float hp, int maxHp, int a, float t, int b);    // 0x10188e70
    unsigned char _00[0x2d0];
    s_GAM_bodyPos *m_2d0;
    unsigned char _2d4[0x44c - 0x2d4];
    int m_44c;
    unsigned char _450[0x678 - 0x450];
    s_GAM_PL_678 *m_678;
};

class c_GAM_netPl {
public:
    int m_id;
    int _04[4];
    int m_14;                   // team
    int _18[4];
    char m_name[0xcc];          // +0x28
    c_GAM_body *m_f4;
    unsigned char _f8[0x120 - 0xf8];
    float m_120;
    unsigned char _124[0x2d7c - 0x124];
    int m_2d7c;
    int m_2d80;
    int m_2d84;
};

struct c_GAM_mwp {
    int _00[42];
    int **m_a8;
};
struct s_GAM_wDefK { int m_0; int m_4; };

c_GAM_mwp *GAM_MWP_FindA4(int v);                              // 0x101d0d80
void GAM_DebriefInfo_UpdateKills(c_GAM_netPl *who, c_GAM_netPl *by);   // 0x100d17d0
void GAM_SubtitleAdd(unsigned short *text, int name, int pl, int a4, int a5, float *t, float dur, int a8,
                     unsigned int col);                        // 0x10118ee0
void GAM_AiSay(c_GAM_body *p, int what, float a, float b, int c);   // 0x101c1fa0

extern c_GAM_netPl *g_107ae9c8[64];
extern int g_10777d28;
extern int g_10777d2c;
extern int g_10777328;
extern int g_1020da78[];
extern int g_107cfc58;
extern unsigned char g_107c0f44;
extern char g_108009a4[];
extern void *g_10830024[0xa0];

inline c_GAM_netPl *GAM_FindNetPl66(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

// STUB: GAME 0x10161e50 name[0] store order and a few registers
int GAM_NetKillMsg(s_GAM_killMsg *msg, int skip)
{
    if (skip)
        return 10;

    c_GAM_netPl *victim = GAM_FindNetPl66(msg->m_2);
    c_GAM_netPl *killer = msg->m_6 ? GAM_FindNetPl66(msg->m_6) : 0;
    int force = 0;

    switch (g_10777d28) {
    case 0:
        if (g_10777d2c != 7)
            GAM_DebriefInfo_UpdateKills(victim, killer);
        break;
    case 1:
        if (victim) {
            char name[256];
            unsigned short text[256];
            char kname[256];
            char ansi[256];
            name[0] = 0;
            strcat(name, victim->m_name);
            unsigned int col = 0xccaaaaaa;
            if (!g_1020da78[0])
                victim->m_2d84++;
            if (victim->m_f4)
                victim->m_f4->SetHp(-victim->m_f4->m_2d0->m_10 - 1.0f, 0, 0, victim->m_120 + 66000000.0f, 0);
            if (msg->m_2 == msg->m_6) {
                if (msg->m_1 == 0xc9) {
                    swprintf(text, UNI_AnsiToUniBuf("%S killed by server ( cheating )", 0), name);
                    force = 1;
                    col = 0xddff0000;
                } else {
                    swprintf(text, UNI_AnsiToUniBuf("%S killed himself", 0), name);
                }
                if (!g_1020da78[0])
                    victim->m_2d7c--;
            } else if (killer) {
                int id;

                if (msg->m_1 > 0 && msg->m_1 != 0xc9) {
                    if (msg->m_1 < 0xa0)
                        id = msg->m_1;
                    else if (killer->m_f4) {
                        c_GAM_mwp *m = GAM_MWP_FindA4(killer->m_id);
                        if (m)
                            id = **m->m_a8;
                        else
                            id = killer->m_f4->m_44c;
                    } else
                        id = 0;
                } else
                    id = 0;
                int other = id != 0x34;

                kname[0] = 0;
                strcat(kname, killer->m_name);
                if (!g_1020da78[0]) {
                    if (g_107cfc58 && victim->m_14 == killer->m_14) {
                        if (other)
                            killer->m_2d7c--;
                    } else {
                        killer->m_2d80++;
                        killer->m_2d7c++;
                    }
                }
                unsigned short *sep;
                unsigned short *extra;
                if (msg->m_1 == 0xfe) {
                    extra = WTXT_Get(0x469);
                    sep = (unsigned short *)L" ";
                } else {
                    extra = (unsigned short *)g_108009a4;
                    sep = extra;
                }
                if (id)
                    swprintf(text, (const unsigned short *)L"%S killed by %S (%s%s%s)",
                             name, kname, WTXT_Get(((s_GAM_wDefK *)g_10830024[id])->m_4), sep, extra);
                else if (*extra)
                    swprintf(text, (const unsigned short *)L"%S killed by %S (%s)", name, kname, extra);
                else
                    swprintf(text, (const unsigned short *)L"%S killed by %S", name, kname);
                if (g_107cfc58 && victim->m_14 == killer->m_14 && other) {
                    GAM_WcsCat(text, (const unsigned short *)L" - ");
                    GAM_WcsCat(text, WTXT_Get(0x408));
                    col = 0xddff0000;
                    force = 1;
                }
            } else {
                swprintf(text, (const unsigned short *)L"%S killed", name);
            }
            if (force || !(g_107c0f44 & 0x20))
                GAM_SubtitleAdd(text, 0, -1, 0, 0, 0, 5.0f, 0, col);
            if (g_10777328 == 2) {

                UNI_UniToAnsi(text, ansi, 0xffffff00);
                CNS_AddTxtSysTime(ansi);
            }
        }
        break;
    }

    if (killer && killer->m_f4) {
        GAM_AiSay(killer->m_f4, 6, 2.0f, 0, 0);
        s_GAM_PL_678 *p = killer->m_f4->m_678;
        if (p)
            p->Func_101a5070(2, 5, 8.0f, 0);
    }
    return 10;
}

// Swarm 60, part 13: join menu, collect the loadout files of the selection.
#include <windows.h>
#include <string.h>
#include <math.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_message(char *fmt, ...);
extern HANDLE g_1077774c;

struct s_GAM_spawn {
    int _00[5];
    float m_14[20];
    float m_64[9];
    float m_88;
    float m_8c;
    unsigned int m_90;
    char m_94[0x40];
    char m_d4[0x20];
};
extern s_GAM_spawn g_10797df0[2][40];
struct s_GAM_eqpRec { void *a, *b; };
struct s_GAM_memList { int m_0; int m_4; unsigned int m_num; s_GAM_eqpRec m_c[8]; };
extern s_GAM_memList g_10779350;
struct s_GAM_eqpFile;
extern int *g_107c0fa0;
int GAM_ActiveSide();                               // 0x100367d0
int *GAM_10102370(int i);                           // 0x10102370
int GAM_FindEquip(int team, char *ini, char *cls, s_GAM_eqpFile *out, unsigned int *num, int noX); // 0x1013ece0

inline int GAM_WeapId(s_GAM_spawn *s, float x)
{
    float f = x / s->m_8c - s->m_88;
    float r = (float)fmod(f, 1.0);
    if (r < 0.2f)
        return (int)f;
    if (r > 0.8f)
        return (int)f + 1;
    COM_message("GetWeap() failed");
    return 0;
}

#define GAM_FREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

struct s_GAM_loadOut {
    char *m_0;
    unsigned int m_4;
    unsigned int m_8;
    unsigned int m_c;
    char *m_10[10];
    char *m_38[10];
    int m_60;
    int _64[6];
    int m_7c;
};

class c_GAM_joinMenu {
public:
    int Func_1013d5a0(s_GAM_loadOut *out);
    int m_0;
    int _04[2];
    int m_c;                        // +0x0c
    int m_10;                       // +0x10
    int m_14;                       // +0x14
    int _18[0x73];
    int m_1e4[17];                  // +0x1e4
};

// FUNCTION: GAME 0x1013d5a0
int c_GAM_joinMenu::Func_1013d5a0(s_GAM_loadOut *out)
{
    COM_EXCP_SetProc(0, 0x82a618);
    memset(out, 0, sizeof(*out));
    COM_EXCP_SetProc(0, 0x82a619);
    unsigned int team = m_c;
    COM_EXCP_SetProc(0, 0x82a61a);
    unsigned int level;
    int side;
    int cls;
    switch (m_0) {
    case 1:
        COM_EXCP_SetProc(0, 0x82a61b);
        level = 1;
        switch (team) {
        case 1:
            side = 0;
            break;
        case 3:
            side = 1;
            break;
        default:
            return 0;
        }
        out->m_7c = side + 0x384;
        cls = -1;
        break;
    case 2:
        COM_EXCP_SetProc(0, 0x82a61c);
        if (!g_107c0fa0)
            return 0;
        if (!*g_107c0fa0)
            return 0;
        side = m_10;
        out->m_7c = side + 0x384;
        level = 2;
        if (m_c == -1)
            cls = -1;
        else
            cls = m_1e4[m_c];
        break;
    case 3:
        COM_EXCP_SetProc(0, 0x82a61d);
        level = 3;
        side = m_10;
        cls = m_14;
        out->m_7c = 0x2bd;
        break;
    default:
        return 0;
    }
    COM_EXCP_SetProc(0, 0x82a61e);
    if (cls != -1 && g_10797df0[GAM_ActiveSide()][cls].m_94[0]) {
        COM_EXCP_SetProc(0, 0x82a61f);
        out->m_0 = g_10797df0[GAM_ActiveSide()][cls].m_94;
    } else {
        COM_EXCP_SetProc(0, 0x82a620);
        char *p = (char *)GAM_10102370(side);
        COM_EXCP_SetProc(0, 0x82a621);
        out->m_0 = p + 0x208;
        COM_EXCP_SetProc(0, 0x82a622);
        if (p[0] && p[0x104]) {
            out->m_10[out->m_4] = p;
            out->m_38[out->m_4] = p + 0x104;
            out->m_4++;
        }
    }
    COM_EXCP_SetProc(0, 0x82a623);
    if (level >= 2) {
        COM_EXCP_SetProc(0, 0x82a624);
        if (g_10779350.m_0 != side || g_10779350.m_4 != cls) {
            COM_EXCP_SetProc(0, 0x82a625);
            for (unsigned int i = 0; i < g_10779350.m_num; i++) {
                GAM_FREE(g_10779350.m_c[i].a)
                GAM_FREE(g_10779350.m_c[i].b)
            }
            g_10779350.m_4 = cls;
            g_10779350.m_0 = side;
            COM_EXCP_SetProc(0, 0x82a626);
            if (cls != -1) {
                g_10779350.m_num = 8;
                if (!GAM_FindEquip(side, out->m_0, g_10797df0[GAM_ActiveSide()][cls].m_d4,
                                   (s_GAM_eqpFile *)g_10779350.m_c, &g_10779350.m_num, 0))
                    g_10779350.m_num = 0;
            } else {
                g_10779350.m_num = 0;
            }
        }
        COM_EXCP_SetProc(0, 0x82a627);
        out->m_8 = out->m_4;
        for (unsigned int j = 0; j < g_10779350.m_num; j++) {
            out->m_10[out->m_4] = (char *)g_10779350.m_c[j].a;
            out->m_38[out->m_4] = (char *)g_10779350.m_c[j].b;
            out->m_4++;
        }
        out->m_c = out->m_4;
        COM_EXCP_SetProc(0, 0x82a628);
        if (level >= 3) {
            COM_EXCP_SetProc(0, 0x82a629);
            if (team < g_10797df0[GAM_ActiveSide()][m_14].m_90) {
                s_GAM_spawn *s = &g_10797df0[GAM_ActiveSide()][m_14];
                out->m_60 = GAM_WeapId(s, s->m_64[team]);
            }
            COM_EXCP_SetProc(0, 0x82a62a);
        }
    }
    return 1;
}

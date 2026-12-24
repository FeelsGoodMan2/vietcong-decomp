#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) unsigned int NET_SetGameServerInfo(void *srv, char *info, char *rules, char *extra,
                                                         char *players, unsigned long flag);

struct s_GAM_srvInfo {
    char m_name[0x38];
    unsigned int m_38;          // max players
    int m_3c;                   // dedicated
};

struct s_GAM_srvPl66 {
    int _00[4];
    int m_10;
    int _14[5];
    char m_name[0x2d7c - 0x28];
    int m_2d7c;
    int _2d80[(0x2f80 - 0x2d80) / 4];
    int m_2f80;
};

extern s_GAM_srvInfo g_1079e0b0;
extern char g_1079da50[];
extern char g_107c0fc0[];
extern HANDLE g_1077774c;
extern int g_1071d050;
extern int g_1020da58;
extern int g_1020da5c;
extern unsigned int g_107bddf0;
extern unsigned int g_107bf210;
extern unsigned int g_10777f44;
extern int g_10777da0;
extern int g_10777d9c;
extern s_GAM_srvPl66 *g_107ae9c8[64];
extern void *g_1020da80;

// FUNCTION: GAME 0x101602b0
int GAM_SrvUpdate(int a, int b, int c, int d, int e)
{
    #define info ((s_GAM_srvInfo *)a)
    if (a)
        g_1079e0b0 = *info;
    else
        a = (int)&g_1079e0b0;
    if (b)
        strcpy(g_1079da50, (char *)b);
    if (c)
        strcpy(g_107c0fc0, (char *)c);
    else
        c = (int)g_107c0fc0;

    char *basic;
    if (d) {
        basic = (char *)HeapAlloc(g_1077774c, 0, 0x400);
        if (g_1071d050)
            sprintf(basic, "\\%s\\%d\\%s\\%d\\%s\\%d", "gamever", g_1020da58, "uver", g_1020da5c, "hbver", g_1071d050);
        else
            sprintf(basic, "\\%s\\%d\\%s\\%d", "gamever", g_1020da58, "uver", g_1020da5c);
    } else
        basic = 0;

    unsigned int maxPl = info->m_38 < g_107bddf0 ? info->m_38 : g_107bddf0;
    unsigned int numPl = maxPl < g_107bf210 ? maxPl : g_107bf210;

    char *rules = (char *)HeapAlloc(g_1077774c, 0, 0x400);
    sprintf(rules, "\\%s\\%s\\%s\\%s\\%s\\%s\\%s\\%s\\%s\\%d\\%s\\%d\\%s\\%d", "hostname", info->m_name,
            "mapname", g_1079da50, "gametype", (char *)c, "gamemode", "openplaying", "maxplayers", maxPl,
            "numplayers", numPl, "gamever", g_1020da58);
    if (g_10777f44)
        sprintf(rules + strlen(rules), "\\%s\\%d", "voice", g_10777f44);
    if (info->m_3c) {
        strcat(rules, "\\");
        strcat(rules, "dedic");
        strcat(rules, "\\1");
    }
    if (g_10777da0) {
        strcat(rules, "\\");
        strcat(rules, "vietnam");
        strcat(rules, "\\1");
    }
    if (g_10777d9c) {
        strcat(rules, "\\");
        strcat(rules, "hideip");
        strcat(rules, "\\1");
    }

    char *players = (char *)HeapAlloc(g_1077774c, 0, 0x800);
    players[0] = 0;
    int n = 0;
    for (unsigned int i = 0; i < 64; i++) {
        s_GAM_srvPl66 *p = g_107ae9c8[i];
        if (p && p->m_10 != 2) {
            char line[256];
            sprintf(line, "\\player_%d\\%s\\ping_%d\\%d\\frags_%d\\%d", n, p->m_name, n, p->m_2f80, n, p->m_2d7c);
            if (strlen(players) + strlen(line) < 0x800)
                strcat(players, line);
            n++;
        }
    }

    unsigned long useE = 0;
    if (e)
        useE = 1;
    int res = NET_SetGameServerInfo(g_1020da80, basic, rules, 0, players, useE);
    if (basic)
        HeapFree(g_1077774c, 0, basic);
    if (rules)
        HeapFree(g_1077774c, 0, rules);
    if (players)
        HeapFree(g_1077774c, 0, players);
    return !res || res == 0x10b || res == 0xa;
}
#undef info

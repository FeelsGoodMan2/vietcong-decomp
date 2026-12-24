// Swarm worker 86: write the results of a network game to a text file.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) char *UNI_UniToAnsi(unsigned short *s, char *d, int n);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

struct s_GAM_netPl86 {
    int _00[5];
    int m_14;
    int m_18;
    int _1c;
    unsigned int m_20;
    int _24;
    char m_28[0x2d7c - 0x28];
    int m_2d7c;
    int m_2d80;
    int m_2d84;
    int m_2d88;
    int _2d8c[(0x2f80 - 0x2d8c) / 4];
    int m_2f80;
};
struct s_GAM_row86 {
    char *m_name;
    int m_4;
    int m_team;
    int m_pts;
    int m_frags;
    int m_kills;
    int m_dths;
    int m_ping;
    int _20[4];
};
struct s_GAM_slot86 {
    unsigned int m_count;
    void *m_ents;
    int m_frags;                                    // +8
    int m_pts;                                      // +0xc
    int _10[3];
};
struct s_GAM_teams86 {
    unsigned char _00[0x19c];
    s_GAM_slot86 m_slots[2];
};
extern float g_106adef0[10][10];
extern s_GAM_netPl86 *g_107ae9c8[64];
extern int *g_107c0fa0;
extern int g_1020da78[0x47];
extern int g_1075cde4, g_1075cde8, g_1075cdec;
extern int g_1075ce00, g_1075ce04;
extern unsigned long g_1075cdf0[];
extern unsigned int g_1075ce08[5];
extern char g_107c0f60[];
extern char g_1021e8fc[];

void GAM_LimitText(wchar_t *out, const wchar_t *name, int brief); // 0x101259e0

static __forceinline void GAM_Num86(char *out, int v)
{
    if (v > -1000)
        sprintf(out, "%d", v);
    else
        strcpy(out, "undef");
}

// STUB: GAME 0x10169370 frame 8 bytes larger; emutest OK with g_1075cde4=0 (DIFF only for team index out of range)
int GAM_OpenResult(char *file)
{
    if (!g_107c0fa0 && !g_1020da78[0])
        return 0;
    s_GAM_row86 list[2][64];
    wchar_t wname[256];
    char aname[260];
    char cell[256];
    char num[32];
    s_GAM_row86 row;
    unsigned int count[2];
    SYSTEMTIME t;

    SetFileAttributesA(file, 0x80);
    GetLocalTime(&t);
    FILE *f = fopen(file, "wt");
    fprintf(f, "Vietcong results\n\n");
    fprintf(f, "Map: %s\n", g_107c0f60);
    GAM_LimitText(wname, (wchar_t *)g_1021e8fc, 1);
    fprintf(f, "%s\n", UNI_UniToAnsi((unsigned short *)wname, aname, -256));
    fprintf(f, "Date: %d-%02d-%02d\n", t.wYear, t.wMonth, t.wDay);
    fprintf(f, "Time: %02d:%02d:%02d\n", t.wHour, t.wMinute, t.wSecond);
    count[0] = 0;
    count[1] = 0;

    for (int i = 0; i < 64; i++) {
        s_GAM_netPl86 *p = g_107ae9c8[i];
        if (!p || p->m_18)
            continue;
        int team = p->m_14;
        switch (team) {
        case 0:
            if (g_1075cde8)
                continue;
            break;
        case 1:
            if (g_1075cdec)
                continue;
            break;
        }
        if (p->m_20 < 2 || p->m_20 > 6)
            continue;
        row.m_name = p->m_28;
        row.m_4 = 0;
        int pts;
        if (!g_107c0fa0 && !g_1020da78[0]) {
            row.m_dths = -99999;
            row.m_kills = -99999;
            row.m_frags = -99999;
            pts = -99999;
        } else {
            row.m_dths = p->m_2d84;
            row.m_kills = p->m_2d80;
            row.m_frags = p->m_2d7c;
            pts = p->m_2d88;
        }
        row.m_ping = p->m_2f80;
        row.m_pts = pts;
        row.m_team = team;
        if (g_1075cde4) {
            list[team][count[team]] = row;
            count[team]++;
        } else {
            list[0][count[0]] = row;
            count[0]++;
        }
    }

    int tm;
    for (tm = 0; tm < 2; tm++) {
        unsigned int n = count[tm];
        if (!n)
            continue;
        for (unsigned int k = n; k; k--) {
            for (unsigned int j = 0; j < n - 1; j++) {
                for (int s = 0; s < 5; s++) {
                    unsigned int key = g_1075ce08[s];
                    int dir = (key & 0x80000000) ? -1 : 1;
                    int a, b;
                    switch (key & 0x7fffffff) {
                    case 1:
                        a = list[tm][j].m_pts * dir;
                        b = list[tm][j + 1].m_pts * dir;
                        break;
                    case 2:
                        a = list[tm][j].m_frags * dir;
                        b = list[tm][j + 1].m_frags * dir;
                        break;
                    case 3:
                        a = list[tm][j].m_kills * dir;
                        b = list[tm][j + 1].m_kills * dir;
                        break;
                    case 4:
                        a = list[tm][j].m_dths * dir;
                        b = list[tm][j + 1].m_dths * dir;
                        break;
                    case 5:
                        a = list[tm][j].m_ping * dir;
                        b = list[tm][j + 1].m_ping * dir;
                        break;
                    default:
                        continue;
                    }
                    if (a == b)
                        continue;
                    if (a < b) {
                        row = list[tm][j];
                        list[tm][j] = list[tm][j + 1];
                        list[tm][j + 1] = row;
                    }
                    break;
                }
            }
        }
    }

    for (tm = 0; tm < 2; tm++) {
        unsigned int n = count[tm];
        if (!n)
            continue;
        if (g_1075cde4) {
            if (g_1075ce04 & 1) {
                GAM_Num86(num, ((s_GAM_teams86 *)g_106adef0)->m_slots[tm].m_pts);
                fprintf(f, "\n%S points: %s\n", WTXT_Get(g_1075cdf0[tm]), num);
            } else if (g_1075ce04 & 2) {
                GAM_Num86(num, ((s_GAM_teams86 *)g_106adef0)->m_slots[tm].m_frags);
                fprintf(f, "\n%S frags: %s\n", WTXT_Get(g_1075cdf0[tm]), num);
            } else {
                fprintf(f, "\n%S\n", WTXT_Get(g_1075cdf0[tm]));
            }
        }
        fprintf(f, "\n");
        for (unsigned int i = 0; i < n; i++) {
            row = list[tm][i];
            fprintf(f, row.m_name);
            unsigned int len = strlen(row.m_name);
            unsigned int col = 0x14;
            for (unsigned int s = 0; s < 6; s++) {
                int bit = (1 << s) & g_1075ce00;
                if (!bit)
                    continue;
                switch (bit) {
                case 2:
                    GAM_Num86(num, row.m_pts);
                    sprintf(cell, "pnts: %s", num);
                    break;
                case 4:
                    GAM_Num86(num, row.m_frags);
                    sprintf(cell, "frags: %s", num);
                    break;
                case 8:
                    GAM_Num86(num, row.m_kills);
                    sprintf(cell, "kills: %s", num);
                    break;
                case 0x10:
                    GAM_Num86(num, row.m_dths);
                    sprintf(cell, "dths: %s", num);
                    break;
                default:
                    continue;
                }
                if (len < col) {
                    unsigned int pad = col - len;
                    len += pad;
                    do
                        fprintf(f, " ");
                    while (--pad);
                }
                fprintf(f, cell);
                len += strlen(cell);
                col += 0xc;
            }
            fprintf(f, "\n");
        }
        fprintf(f, "\n");
    }
    fclose(f);
    return 1;
}

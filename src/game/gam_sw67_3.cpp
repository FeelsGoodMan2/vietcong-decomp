// Client side of the "command answer" network message: prints the server's reply to the console.
#include <string.h>
#include <stdio.h>
#include <wchar.h>

__declspec(dllimport) void CNS_AddTxt(char *);
__declspec(dllimport) void CNS_AddTxtSysTime(char *);
__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *, unsigned long);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long);

// Player known to the network layer.
struct c_GAM_netPl {
    unsigned int m_id;              // +0x00
    char _04[0x24];
    char m_name[0x20];              // +0x28
    unsigned short m_nameW[1];      // +0x48
};
extern c_GAM_netPl *g_107ae9c8[64];
extern int g_1020da78[];
extern int g_1020db44;
extern int g_1020db48;
extern char *g_1020dc18[4];         // names of the coop difficulties
extern char g_107c104c[];

struct s_GAM_evCheat { int m_type; unsigned int m_id; unsigned int m_num; unsigned int m_bad; unsigned int m_act; };
class c_GAM_evq {
public:
    void Push(s_GAM_evCheat *e);                    // 0x10112070
};
extern c_GAM_evq g_1071d050;

unsigned int GAM_StrLen(const char *s);             // 0x10023340
void GAM_10115f40(int v);                           // 0x10115f40
void GAM_SubtitleAdd(unsigned short *text, unsigned short *name, int col, int a4, int a5, float *time, float len, int a8, int a9); // 0x10118ee0
unsigned int GAM_PackBits(char *dst, unsigned int *pos, char *src, unsigned int num); // 0x1014b160
int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800

inline c_GAM_netPl *GNET_FindPl(unsigned int id)
{
    for (unsigned int i = 0; i < 64; i++) {
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    }
    return NULL;
}

// Sends a console text to the others.
inline void GNET_SendTxt(char *txt)
{
    if (txt && strlen(txt) <= 0x100) {
        unsigned int pos;
        g_107c104c[0] = 0x44;
        pos = 8;
        unsigned int n = GAM_StrLen(txt) + 1;
        for (unsigned int i = 0; i < n; i++)
            GAM_PackBits(g_107c104c, &pos, &txt[i], 7);
        GAM_1014b800(2, g_107c104c, (pos & 7) ? (pos >> 3) + 1 : pos >> 3, 2, 0);
    }
}

inline void GAM_AdminMsg(unsigned short *w)
{
    GAM_SubtitleAdd(w, NULL, -1, 0, 0, NULL, 10.0f, 0, 0xffff0000);
}

// STUB: GAME 0x101665c0 complete; equal console-print tails are merged differently, ebp is saved later
int GNET_CLN_ComAnswer(char *msg, int force, int quiet)
{
    char num2[12];
    unsigned short w[256];
    unsigned short w2[256];
    char s[512];
    int show = (force || !g_1020da78[0]) && !quiet;

    switch (msg[1]) {
    case 0x1:
        if (show) {
            char text[256];
            int left = *(int *)(msg + 6);
            switch (*(int *)(msg + 2)) {
            case 2:
                CNS_AddTxt("You failed to log in as an administrator - no attempt left ");
                break;
            case 1:
                CNS_AddTxtSysTime("You have become an administrator");
                break;
            case 0:
                sprintf(text, "You failed to log in as an administrator. You have %d attempt(s) left ", left);
                CNS_AddTxt(text);
                break;
            }
        }
        return 10;
    case 0x2:
        if (show) {
            if (msg[2])
                CNS_AddTxtSysTime("Server: Vietnam mode ON");
            else
                CNS_AddTxtSysTime("Server: Vietnam mode OFF");
        }
        return 3;
    case 0x3:
        if (show) {
            if (msg[2])
                CNS_AddTxtSysTime("Server: Autobalance ON");
            else
                CNS_AddTxtSysTime("Server: Autobalance OFF");
        }
        return 3;
    case 0x4:
        if (show) {
            if (msg[2])
                CNS_AddTxtSysTime("Server: Friendly fire ON");
            else
                CNS_AddTxtSysTime("Server: Friendly fire OFF");
        }
        return 3;
    case 0x5:
        if (show) {
            if (msg[2])
                CNS_AddTxtSysTime("Server: Enemy camera ON");
            else
                CNS_AddTxtSysTime("Server: Enemy camera OFF");
        }
        return 3;
    case 0x1e:
        if (show) {
            if (msg[2])
                CNS_AddTxtSysTime("Server: Black death ON");
            else
                CNS_AddTxtSysTime("Server: Black death OFF");
        }
        return 3;
    case 0x6:
        if (show) {
            char text[256];
            sprintf(text, "Server: Engeneer limit : %d", msg[2]);
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x7:
        if (show) {
            char text[256];
            sprintf(text, "Server: Medic limit : %d", msg[2]);
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x8:
        if (show) {
            char text[256];
            sprintf(text, "Server: Sniper limit : %d", msg[2]);
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x9:
        if (show) {
            char text[256];
            sprintf(text, "Server: Radioman limit : %d", msg[2]);
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0xa:
        if (show) {
            char text[256];
            sprintf(text, "Server: Machinegunner limit : %d", msg[2]);
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0xb:
        if (show) {
            char text[256];
            if (msg[2])
                sprintf(text, "Server: AutoKick Idle : %d minutes", msg[2]);
            else
                sprintf(text, "Server: AutoKick Idle : OFF");
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x23:
        if (show) {
            char text[256];
            if (msg[2])
                sprintf(text, "Server: ChangeCurMap voting: Enabled");
            else
                sprintf(text, "Server: ChangeCurMap voting: Disabled");
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x24:
        if (show) {
            char text[256];
            if (msg[2])
                sprintf(text, "Server: RestartMap voting: Enabled");
            else
                sprintf(text, "Server: RestartMap voting: Disabled");
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x27:
        if (show) {
            char text[256];
            strcpy(text, "Server: Lock team: ");
            switch (msg[2]) {
            case 2:
                strcat(text, "VC");
                break;
            case 1:
                strcat(text, "US");
                break;
            case 0:
                strcat(text, "None");
                break;
            }
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x28:
        if (show) {
            char text[256];
            strcpy(text, "Server: Vietnam chat mode: ");
            strcat(text, msg[2] ? "Enabled" : "Disabled");
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x29:
        if (show) {
            char text[256];
            strcpy(text, "Server: BlueHighlight of ally b-trap: ");
            strcat(text, msg[2] ? "Enabled" : "Disabled");
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x2c:
        if (show) {
            char text[256];
            if (msg[2] < 4) {
                sprintf(text, "Server: Coop difficulty set to %s. This change will take effect after the next map restart.",
                    g_1020dc18[msg[2]]);
                CNS_AddTxtSysTime(text);
            }
        }
        return 3;
    case 0x2d:
        if (show) {
            char text[256];
            char t[32];
            if (!msg[2])
                strcpy(t, "default");
            else
                sprintf(t, "%d seconds", msg[2]);
            sprintf(text, "Server: CTF respawn time set to %s.", t);
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x2a:
        if (show) {
            char text[256];
            strcpy(text, "Server: Limited jumping: ");
            strcat(text, msg[2] ? "Enabled" : "Disabled");
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0x2b:
        if (show) {
            char text[256];
            sprintf(text, "Cannot swap player #%d : player is not in the game yet", msg[2]);
            CNS_AddTxtSysTime(text);
        }
        return 3;
    case 0xc:
        if (show) {
            char text[256];
            unsigned int v = *(unsigned int *)(msg + 2);
            if (v)
                sprintf(text, "Server: AutoKick High ping: %d ms", v);
            else
                sprintf(text, "Server: AutoKick High ping: OFF");
            CNS_AddTxtSysTime(text);
        }
        return 6;
    case 0xd:
        if (show) {
            char text[256];
            unsigned int v = *(unsigned int *)(msg + 2);
            unsigned int n = v >> 16;
            if (n)
                sprintf(text, "Server: AutoKick TeamKill: %d , Banned for %d hours", n, v & 0xffff);
            else
                sprintf(text, "Server: AutoKick TeamKill: OFF");
            CNS_AddTxtSysTime(text);
        }
        return 6;
    case 0x20:
        if (show) {
            char text[256];
            unsigned int v = *(unsigned int *)(msg + 2);
            unsigned int n = v >> 16;
            unsigned int d = v & 0xffff;
            g_1020db44 = n;
            g_1020db48 = d;
            if (n)
                sprintf(text, "Server: Spectators limit: %d Delay: %d", n, d);
            else
                sprintf(text, "Server: Spectators limit: %d", n);
            CNS_AddTxtSysTime(text);
        }
        return 6;
    case 0x2e:
        if (show) {
            char text[256];
            char t[32];
            char t2[32];
            unsigned int v = *(unsigned int *)(msg + 2);
            unsigned int m = v >> 16;
            unsigned int s = v & 0xffff;
            if (m) {
                if (m == 1)
                    sprintf(t, "%d minute", m);
                else
                    sprintf(t, "%d minutes", m);
            } else
                strcpy(t, "default");
            if (s)
                sprintf(t2, "%d seconds", s);
            else
                strcpy(t2, "default");
            sprintf(text, "Server: TT mission time set to %s. The change will take effect when the new round starts.", t);
            CNS_AddTxtSysTime(text);
            sprintf(text, "Server: TT respawn time set to %s.", t2);
            CNS_AddTxtSysTime(text);
        }
        return 6;
    case 0xe:
        if (show)
            CNS_AddTxt("You've got no admin rights. Please use startadmin command.");
        return 3;
    case 0xf:
        if (show) {
            char text[256];
            int id = *(int *)(msg + 2);
            c_GAM_netPl *p = GNET_FindPl(id);
            if (p) {
                sprintf(text, "New administrator: %s", p->m_name);
                CNS_AddTxtSysTime(text);
            }
        }
        return 6;
    case 0x10:
        if (show) {
            char text[256];
            int id = *(int *)(msg + 2);
            c_GAM_netPl *p = GNET_FindPl(id);
            if (p) {
                sprintf(text, "%s kicked off by administrator", p->m_name);
                CNS_AddTxtSysTime(text);
                GNET_SendTxt(text);
            }
        }
        return 6;
    case 0x11:
        if (show) {
            char text[256];
            int id = *(int *)(msg + 2);
            int hours = *(int *)(msg + 6);
            c_GAM_netPl *p = GNET_FindPl(id);
            if (p) {
                if (hours == 1)
                    sprintf(text, "%s banned by administrator for 1 hour", p->m_name);
                else
                    sprintf(text, "%s banned by administrator for %d hours", p->m_name, hours);
                CNS_AddTxtSysTime(text);
            }
        }
        return 10;
    case 0x25:
        if (show) {
            int id = *(int *)(msg + 2);
            unsigned int v = *(unsigned int *)(msg + 6);
            c_GAM_netPl *p = GNET_FindPl(id);
            if (p) {
                if (v & 0xffff)
                    swprintf(w2, UNI_AnsiToUniBuf("%s : %s %s %s", 0), WTXT_Get(0x409), p->m_nameW, WTXT_Get(0x40a),
                        WTXT_Get(0x3f2 + (v >> 16)));
                else
                    swprintf(w2, UNI_AnsiToUniBuf("Administrator: %s %s %s", 0), p->m_nameW, WTXT_Get(0x40a),
                        WTXT_Get(0x3f2 + (v >> 16)));
                GAM_AdminMsg(w2);
            }
        }
        return 10;
    case 0x26:
        if (show) {
            int id = *(int *)(msg + 2);
            c_GAM_netPl *p = GNET_FindPl(id);
            if (p) {
                swprintf(w2, UNI_AnsiToUniBuf("%s %s %s", 0), WTXT_Get(0x3fe), p->m_nameW, WTXT_Get(0x3ff));
                GAM_AdminMsg(w2);
            }
        }
        return 10;
    case 0x12:
        if (show) {
            char text[256];
            int id = *(int *)(msg + 2);
            int remote = *(int *)(msg + 6);
            c_GAM_netPl *p = GNET_FindPl(id);
            if (p || id == 1) {
                if (id == 1)
                    sprintf(text, "No administrator logged in");
                else if (remote == 1)
                    sprintf(text, "Remote administrator : %s", p->m_name);
                else
                    sprintf(text, "Administrator : %s", p->m_name);
                CNS_AddTxt(text);
            }
        }
        return 10;
    case 0x13:
        if (show)
            CNS_AddTxtSysTime("Ban list erased");
        return 3;
    case 0x14:
        if (show)
            CNS_AddTxtSysTime("New server password is set");
        return 3;
    case 0x15:
        if (show)
            CNS_AddTxtSysTime("Server password disabled");
        return 3;
    case 0x16:
        if (show)
            CNS_AddTxtSysTime("New server password is not set - password too long");
        return 3;
    case 0x18:
        if (show)
            CNS_AddTxtSysTime("MissionList cleared");
        return 3;
    case 0x19:
        if (show) {
            switch (msg[2]) {
            case 2:
                CNS_AddTxtSysTime("MissionList change failed");
                break;
            case 1:
                CNS_AddTxtSysTime("MissionList changed - reloading current mission");
                GAM_10115f40(0x1d0);
                break;
            case 0:
                CNS_AddTxtSysTime("MissionList changed");
                break;
            }
        }
        return 3;
    case 0x1a:
        if (show) {
            switch (msg[2]) {
            case 2:
                CNS_AddTxtSysTime("MissionList change failed");
                break;
            case 1:
                CNS_AddTxtSysTime("MissionList changed - new end rule for the current mission set");
                break;
            case 0:
                CNS_AddTxtSysTime("MissionList changed ( end rule )");
                break;
            }
        }
        return 3;
    case 0x1b:
        if (show) {
            char text[256];
            if ((unsigned char)msg[2] == 0xff)
                CNS_AddTxtSysTime("Administrator switches to the next map");
            else {
                sprintf(text, "Administrator switches to the map index %d", (unsigned char)msg[2]);
                CNS_AddTxtSysTime(text);
            }
            GAM_10115f40(0x1d0);
        }
        return 3;
    case 0x1c:
        if (show) {
            CNS_AddTxtSysTime("Administrator restarts the map");
            GAM_10115f40(0x1cf);
        }
        return 3;
    case 0x1d:
        if (show)
            CNS_AddTxt("Operations on MissionList are disabled - server changes the map");
        return 3;
    case 0x1f:
        if (show) {
            switch (msg[2]) {
            default:
                COM_message("GAM_COMANSWER_VOTINGSTARTED error");
                break;
            case 2:
                CNS_AddTxtSysTime("Voting disabled by administrator");
                break;
            case 1:
                CNS_AddTxtSysTime("Voting started");
                break;
            case 0:
                CNS_AddTxtSysTime("Voting cannot start - another one is in progress");
                break;
            }
        }
        return 3;
    case 0x21:
        // cheating or a bad connection detected by the server
        if (show) {
            char text[256];
            unsigned int a = *(unsigned int *)(msg + 2);
            unsigned int b = *(unsigned int *)(msg + 6);
            unsigned int ping = a >> 20;
            unsigned int id = a & 0xfffff;
            unsigned int bad = b >> 31;
            unsigned int num = (b >> 16) & 0x7fff;
            c_GAM_netPl *p = GNET_FindPl(id);
            unsigned int act = b & 0xffff;
            if (p && act < 6 && act > 1) {
                sprintf(num2, "#%d", num);
                if (bad)
                    swprintf(w, WTXT_Get(0x472), p->m_name, num2, WTXT_Get(0x46a + act));
                else
                    swprintf(w, WTXT_Get(0x46b), p->m_name, num2, WTXT_Get(0x46a + act));
                GAM_AdminMsg(w);
                if (ping) {
                    swprintf(w, WTXT_Get(0x471), p->m_name, ping);
                    GAM_AdminMsg(w);
                }
            }
            char *acts[6] = { NULL, "just info", "kill", "kick", "ban", "banip" };
            if (bad) {
                if (p)
                    sprintf(text, "%s [%d] - bad connection detected #%d, HradBa cannot work.", p->m_name, id, num);
                else
                    sprintf(text, "[%d] - bad connection detected #%d, HradBa cannot work.", id, num);
            } else {
                if (p)
                    sprintf(text, "%s [%d] - cheating #%d detected.", p->m_name, id, num);
                else
                    sprintf(text, "[%d] - cheating #%d detected.", id, num);
            }
            if (act < 6 && acts[act]) {
                strcat(text, " Penalty: ");
                strcat(text, acts[act]);
            }
            CNS_AddTxtSysTime(text);
            if (ping && p) {
                sprintf(text, "This can be false cheat detection because of %s high ping %d ms", p->m_name, ping);
                CNS_AddTxtSysTime(text);
            }
            s_GAM_evCheat e;
            e.m_type = 0xe;
            e.m_id = id;
            e.m_num = num;
            e.m_bad = bad;
            e.m_act = act;
            g_1071d050.Push(&e);
        }
        return 10;
    case 0x22:
        if (show) {
            switch (msg[2]) {
            case 2:
                CNS_AddTxtSysTime("Invalid end rule");
                break;
            case 1:
                CNS_AddTxtSysTime("Map not found");
                break;
            }
        }
        return 3;
    case 0x17:
        {
            int n = msg[2];
            memcpy(s, msg + 3, n);
            s[n] = 0;
            CNS_AddTxt(s);
            return n + 3;
        }
    default:
        COM_message("GNET_CLN_ComAnswer() undefined");
        return 0;
    }
}

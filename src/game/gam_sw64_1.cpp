// Multiplayer: execution of the console commands registered by the game.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_CNS_execommand {
    int m_id;
    int m_arg[8];
};
struct s_SNDS_SpeechInfo {
    unsigned int m_len;
    int _04;
};
__declspec(dllimport) void CNS_AddTxt(char *txt);
__declspec(dllimport) void CNS_AddTxtSysTime(char *txt);
__declspec(dllimport) void CNS_EnableTxtSysTime(int on);
__declspec(dllimport) void MEM_Log_Blocks(char *file, char *mode);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_GetSpeechInfo(unsigned long id, s_SNDS_SpeechInfo *i);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void INP_Clear(int a);

struct s_GAM_mpPl {
    int m_id;
    int _04[9];
    char m_name[0x20];              // +0x28
    unsigned short m_wname[0x56];   // +0x48
    int m_f4;                       // +0xf4
    int _f8[0xb22];
    int m_kills;                    // +0x2d80
    int m_deaths;                   // +0x2d84
    int _2d88[0x7e];
    int m_ping;                     // +0x2f80
};
struct s_GAM_plHp {
    int _00[2];
    int m_8;
    int m_c;
    int m_10;
};
class c_GAM_plCtl {
public:
    int IsCurPlayer();                              // 0x101a52d0
};
class c_GAM_player {
public:
    void Resupply(int full, int extra);             // 0x10187fe0
    int AddAmmo(short type, int count);             // 0x10188310
    void SetWeapon(int slot, int id, int arg);      // 0x1018d360
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    int _00[0xb4];
    s_GAM_plHp *m_2d0;                              // +0x2d0
    int _2d4[0xe9];
    c_GAM_plCtl *m_678;                             // +0x678
};
class c_GAM_mapList {
public:
    int Remove(unsigned int i);                     // 0x10102a40
    void Rewind();                                  // 0x10102cf0
};
class c_GAM_rules {
public:
    int SetRule(unsigned int i);                    // 0x10135bc0
    void Post(int a, int b);                        // 0x10135c40
};
class c_GAM_banList {
public:
    void Clear(int save);                           // 0x10141420
    int Load(char *name, unsigned int *num);        // 0x10141580
    int Remove(unsigned int i);                     // 0x10141ab0
};
class c_GAM_dwnld {
public:
    int Step();                                     // 0x101120f0
};
class c_GAM_mapCtl {
public:
    void RestartMap();                              // 0x1014f150
};
class c_GAM_replay {
public:
    void Start(char *name);                         // 0x1016a7f0
    int Close();                                    // 0x1016aa10
    int Load(char *name);                           // 0x1016aad0
    int m_mode;
};
class c_GAM_camera {
public:
    void SetMode(int m);                            // 0x10128c80
};
class c_GAM_pgst {
public:
    void Save();                                    // 0x101d38c0
};

extern HANDLE g_1077774c;
struct s_GAM_mpBind {
    char *m_txt;
    char *m_key;
    int _08[5];
};
class c_GAM_mpBinds {
public:
    int Load();                                     // 0x1014a540
    void Clear()
    {
        for (unsigned int i = 0; i < m_num; i++) {
            if (m_arr[i].m_key) {
                HeapFree(g_1077774c, 0, m_arr[i].m_key);
                m_arr[i].m_key = 0;
            }
            if (m_arr[i].m_txt) {
                HeapFree(g_1077774c, 0, m_arr[i].m_txt);
                m_arr[i].m_txt = 0;
            }
        }
        m_num = 0;
    }
    unsigned int m_num;
    int m_4;
    s_GAM_mpBind m_arr[32];
};
struct s_GAM_ignore {
    unsigned int m_num;
    int m_id[64];
};
struct s_GAM_net {
    int m_id;
    int _04[2];
    int m_flags;                    // +0xc
};
struct s_GAM_bmpSave {
    unsigned int m_fps;
    char m_file[0x40];
};

extern int g_1020da7c;
extern int g_1020da80;
extern int g_1054c434;
extern c_GAM_dwnld g_1071d030;
extern int g_10777328;
extern c_GAM_rules g_10777d28;
extern int g_10777d2c;
extern c_GAM_mapList *g_10777f80;
extern int g_10778084;
extern c_GAM_camera g_10778120;
extern int g_10779284;
extern c_GAM_banList g_107793a0;
extern c_GAM_mpBinds g_107943c8;
extern s_GAM_ignore g_10796808;
extern char g_1079de90[100];
extern s_GAM_bmpSave g_1079dfcc;
extern s_GAM_mpPl *g_107ae9c8[64];
extern c_GAM_replay g_107aecc0;
extern c_GAM_mapCtl g_107bdcd4;
extern int g_107c0f4c;
extern s_GAM_net *g_107c0fa0;
extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];
extern c_GAM_player *g_1080d458;
extern int g_1080d460;
extern c_GAM_pgst g_10826d80;
extern unsigned int g_1082ba9c;

int GAM_10142a80(s_CNS_execommand *c, int srv, int to);     // 0x10142a80
int GAM_StringCmd(s_CNS_execommand *c, int srv, int to);    // 0x10143200
int GAM_SwitchCmd(s_CNS_execommand *c, int srv, int to);    // 0x101434c0
int GAM_LimitCmd(s_CNS_execommand *c, int srv, int to);     // 0x10143660
void GAM_KickCmd(int id, int srv, int to);                  // 0x101437d0
void GAM_KickNameCmd(s_CNS_execommand *c, int srv, int to); // 0x101438d0
void GAM_IgnoreCmd(int id);                                 // 0x10143a00
void GAM_IgnoreNameCmd(s_CNS_execommand *c);                // 0x10143b20
void GAM_DownloadsCmd(s_CNS_execommand *c, int srv, int to); // 0x10143c60
void GAM_BanListCmd(s_CNS_execommand *c, int srv, int to);  // 0x10143d90
void GAM_BanCmd(int id, unsigned int hours, int srv, int to); // 0x10143f90
void GAM_BanNameCmd(s_CNS_execommand *c, int srv, int to);  // 0x10144120
void GAM_BanIpCmd(int id, unsigned int hours, int srv, int to); // 0x10144270
void GAM_CmdBan(s_CNS_execommand *c, int srv, int to);      // 0x101444f0
void GAM_BanIpNameCmd(s_CNS_execommand *c, int srv, int to); // 0x10144610
void GAM_ChangeTeamCmd(int id, int srv, int to);            // 0x10144760
void GAM_FindPlayerCmd(s_CNS_execommand *c, int srv, int to); // 0x10144910
void GAM_ClientsCmd(s_CNS_execommand *c, int srv, int to);  // 0x10144a40
void GAM_AdminListCmd(s_CNS_execommand *c, int srv, int to); // 0x10144b50
void GAM_VoiceCmd(s_CNS_execommand *c, int srv, int to);    // 0x10144c30
void GAM_MapListCmd(s_CNS_execommand *c, int srv, int to);  // 0x10144e10
int GAM_10144fb0(int to);                                   // 0x10144fb0
void GAM_CmdMap(s_CNS_execommand *c, int srv, int to);      // 0x10145000
void GAM_AddMapCmd(s_CNS_execommand *c, int srv, int to);   // 0x10145120
void GAM_MapRuleCmd(s_CNS_execommand *c, int srv, int to);  // 0x10145230
void GAM_Srv_OnBan(s_CNS_execommand *c, int srv, int to);   // 0x101453e0
void GAM_AddCheatCmds();                                    // 0x101454d0
void GAM_GiveWeapon(int id);                                // 0x10145750
void GAM_SendAdminCmd(int to, int *a, unsigned int n, unsigned char mask); // 0x10142990
void GAM_SubtitleAdd(unsigned short *text, unsigned short *name, int col, int a4, int a5, float *time, float len, int a8, int a9); // 0x10118ee0
s_GAM_mpPl *GAM_MpPl(int id);                               // 0x1014b590
int GAM_CliSend(int id, char *m, int len, int a, int b);    // 0x1014b640
void GAM_SendChat(int kind, char *txt);                     // 0x10163850
void GAM_SendEvent(int to, char a, unsigned char b, int send, int local); // 0x10166440
void GAM_SendText(int to, char kind, char *text);           // 0x10166550
int GAM_NewResultFile(char *name, char *out);               // 0x10169ca0
void GAM_10169d70(int to, char *s);                         // 0x10169d70
int GAM_GetPlayerIp(int id, char *buf, int len);            // 0x10169e00
void GAM_PrintConn();                                       // 0x1016b360
void GAM_1016b980();                                        // 0x1016b980
void GAM_1016b9d0();                                        // 0x1016b9d0
void GAM_PL_PutOnCannibalMasks();                           // 0x1018efb0

inline unsigned int MinU(unsigned int a, unsigned int b) { return a < b ? a : b; }
inline unsigned int MaxU(unsigned int a, unsigned int b) { return a > b ? a : b; }

// Passes a server command with numeric arguments on to the server.
inline void GAM_AdmFwd(int to, s_CNS_execommand *cmd, int n)
{
    char m[0x100];
    int *c = (int *)cmd;
    if (to && c[0]) {
        m[0] = 0x58;
        m[1] = (char)n;
        m[2] = 0;
        *(int *)(m + 3) = c[0];
        for (int i = 0; i < n; i++)
            ((int *)(m + 7))[i] = c[i + 1];
        GAM_CliSend(to, m, 7 + 4 * n, 1, 0);
    }
}

// STUB: GAME 0x10145830 reload of the health value in two cheats, registers
int GAM_CNS_Exec(s_CNS_execommand *cmd, int to)
{
    int srv;
    char file[0x100];
    char ip[0x100];
    char path[0x100];
    char msg[0x100];
    char txt[0x100];
    s_SNDS_SpeechInfo info;
    float t;
    SYSTEMTIME st;
    if (to) {
        srv = 1;
    } else if (!g_1020da80) {
        if (g_107c0fa0) {
            to = g_107c0fa0->m_id;
            srv = 0;
        } else {
            to = g_107c0f4c;
            srv = 0;
        }
    } else {
        srv = 1;
        to = 0;
    }

    switch (cmd->m_id) {
    case 8:
        if (!srv) {
            if (to) {
                char *s = (char *)cmd->m_arg[0];
                txt[0] = 0x56;
                int l = strlen(s);
                memcpy(txt + 1, s, l + 1);
                GAM_CliSend(to, txt, l + 2, 1, 0);
            } else {
                CNS_AddTxt("disconnected");
            }
        } else {
            CNS_AddTxt("unsupported on server");
        }
        return 1;
    case 1:
        return GAM_10142a80(cmd, srv, to);
    case 9:
        return GAM_StringCmd(cmd, srv, to);
    case 0xa:
        return GAM_SwitchCmd(cmd, srv, to);
    case 2:
        return GAM_LimitCmd(cmd, srv, to);
    case 7:
        if (g_1020da7c != 2) {
            char buf[0x100];
            int n = 0;
            for (int i = 0; i < 64u; i++) {
                s_GAM_mpPl *p = g_107ae9c8[i];
                if (p) {
                    sprintf(buf, "[%d] %s kills: %d   deaths: %d   ping: %d", p->m_id, p->m_name, p->m_kills, p->m_deaths, p->m_ping);
                    CNS_AddTxt(buf);
                    n++;
                }
            }
            sprintf(buf, "Total players: %d", n);
            CNS_AddTxt(buf);
        }
        return 1;
    case 0x15:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_AdmFwd(to, cmd, 0);
            } else if (!GAM_10144fb0(to)) {
                GAM_SendEvent(2, 0x1b, 0xff, 1, 1);
                g_10777d28.Post(1, 0xff);
            }
        }
        return 1;
    case 0x2d:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_AdmFwd(to, cmd, 1);
            } else if (!GAM_10144fb0(to)) {
                if (g_10777d28.SetRule(cmd->m_arg[0]))
                    GAM_SendEvent(2, 0x1b, (unsigned char)cmd->m_arg[0], 1, 1);
            }
        }
        return 1;
    case 0x2e:
        COM_EXCP_SetProc(0, 0x5f43344);
        *(int *)0 = 0;
        return 1;
    case 0x2f:
        if (g_1020da7c != 2)
            GAM_PrintConn();
        return 1;
    case 0x30:
        if (g_1020da7c != 2)
            GAM_1016b980();
        return 1;
    case 0x33:
        if (g_1020da7c != 2)
            GAM_1016b9d0();
        return 1;
    case 0x17:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_AdmFwd(to, cmd, 0);
            } else if (!GAM_10144fb0(to)) {
                GAM_SendEvent(2, 0x1c, 0, 1, 1);
                g_107bdcd4.RestartMap();
            }
        }
        return 1;
    case 0x19:
        if (g_1020da7c != 2) {
            if (GAM_NewResultFile("mpresults", txt)) {
                strcat(txt, " created");
                CNS_AddTxt(txt);
            }
        }
        return 1;
    case 0x1e:
        if (g_1020da7c != 2)
            GAM_MapListCmd(cmd, srv, to);
        return 1;
    case 0x1f:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_AdmFwd(to, cmd, 0);
            } else if (!GAM_10144fb0(to)) {
                g_10777f80->Rewind();
                GAM_SendEvent(2, 0x18, 0, 1, 1);
            }
        }
        return 1;
    case 0x20:
        if (g_1020da7c != 2)
            GAM_CmdMap(cmd, srv, to);
        return 1;
    case 0x2c:
        if (g_1020da7c != 2)
            GAM_AddMapCmd(cmd, srv, to);
        return 1;
    case 0x21:
        if (g_1020da7c != 2)
            GAM_MapRuleCmd(cmd, srv, to);
        return 1;
    case 0x22:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_AdmFwd(to, cmd, 1);
            } else if (!GAM_10144fb0(to)) {
                if (g_10777f80->Remove(cmd->m_arg[0])) {
                    if (to)
                        GAM_SendEvent(to, 0x19, 2, 1, 0);
                    else
                        GAM_SendEvent(0, 0x19, 2, 0, 1);
                } else {
                    GAM_SendEvent(2, 0x19, 0, 1, 1);
                }
            }
        }
        return 1;
    case 0x23:
        if (g_1020da7c != 2)
            GAM_Srv_OnBan(cmd, srv, to);
        return 1;
    case 0x37:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_AdmFwd(to, cmd, 1);
                return 1;
            }
            if (!GAM_GetPlayerIp(cmd->m_arg[0], ip, 0xff)) {
                if (to)
                    GAM_SendText(to, 0x17, "playerip failed");
                else
                    CNS_AddTxt("playerip failed");
            } else {
                sprintf(msg, "player #%d ip: %s", cmd->m_arg[0], ip);
                if (to)
                    GAM_SendText(to, 0x17, msg);
                else
                    CNS_AddTxt(msg);
            }
        }
        return 1;
    case 0x3a:
        if (g_1020da7c != 2)
            GAM_DownloadsCmd(cmd, srv, to);
        return 1;
    case 0x3b:
        if (g_1020da7c != 2)
            GAM_IgnoreCmd(cmd->m_arg[0]);
        return 1;
    case 0x3c:
        if (g_1020da7c != 2)
            GAM_IgnoreNameCmd(cmd);
        return 1;
    case 0x3d: {
        char buf[0x100];
        for (unsigned int i = 0; i < g_10796808.m_num; i++) {
            s_GAM_mpPl *p = GAM_MpPl(g_10796808.m_id[i]);
            if (p)
                sprintf(buf, "player id %d, %s", g_10796808.m_id[i], p->m_name);
            else
                sprintf(buf, "player id %d", g_10796808.m_id[i]);
            CNS_AddTxt(buf);
        }
        sprintf(buf, "Ignored players: %d", g_10796808.m_num);
        CNS_AddTxt(buf);
        return 1;
    }
    case 0x3e: {
        GetLocalTime(&st);
        sprintf(path, "dev\\memory_ingame_a_%d-%02d-%02d--%02d-%02d-%02d.txt", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
        MEM_Log_Blocks(path, 0);
        sprintf(path, "dev\\memory_ingame_b_%d-%02d-%02d--%02d-%02d-%02d.txt", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
        return 1;
    }
    case 3:
        if (g_1020da7c != 2)
            GAM_KickCmd(cmd->m_arg[0], srv, to);
        return 1;
    case 4:
        if (g_1020da7c != 2)
            GAM_KickNameCmd(cmd, srv, to);
        return 1;
    case 0xb:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_AdmFwd(to, cmd, 0);
            } else {
                g_107793a0.Clear(1);
                GAM_SendEvent(to, 0x13, 0, 1, 1);
            }
        }
        return 1;
    case 5:
        if (g_1020da7c != 2)
            GAM_BanCmd(cmd->m_arg[0], cmd->m_arg[1], srv, to);
        return 1;
    case 6:
        if (g_1020da7c != 2)
            GAM_BanNameCmd(cmd, srv, to);
        return 1;
    case 0x1b:
        if (g_1020da7c != 2)
            GAM_BanIpCmd(cmd->m_arg[0], cmd->m_arg[1], srv, to);
        return 1;
    case 0x1c:
        if (g_1020da7c != 2)
            GAM_BanIpNameCmd(cmd, srv, to);
        return 1;
    case 0x35:
        if (g_1020da7c != 2)
            GAM_CmdBan(cmd, srv, to);
        return 1;
    case 0x1d:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_AdmFwd(to, cmd, 2);
            } else {
                char *s = g_107793a0.Remove(cmd->m_arg[0]) ? "ban removed" : "banremove failed";
                if (to)
                    GAM_SendText(to, 0x17, s);
                else
                    CNS_AddTxtSysTime(s);
            }
        }
        return 1;
    case 0x34:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_AdmFwd(to, cmd, 2);
            } else {
                unsigned int all;
                int n = g_107793a0.Load((char *)cmd->m_arg[0], &all);
                sprintf(msg, "BanList '%s' imported, items added: %d / %d", (char *)cmd->m_arg[0], n, all);
                if (to)
                    GAM_SendText(to, 0x17, msg);
                else
                    CNS_AddTxtSysTime(msg);
            }
        }
        return 1;
    case 0x1a:
        if (g_1020da7c != 2)
            GAM_BanListCmd(cmd, srv, to);
        return 1;
    case 0x25:
        if (g_1020da7c != 2)
            GAM_ChangeTeamCmd(cmd->m_arg[0], srv, to);
        return 1;
    case 0x24:
        if (g_1020da7c != 2)
            GAM_FindPlayerCmd(cmd, srv, to);
        return 1;
    case 0x31:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_AdmFwd(to, cmd, 2);
            } else if ((unsigned int)cmd->m_arg[0] < 100) {
                char buf[0x100];
                g_1079de90[cmd->m_arg[0]] = cmd->m_arg[1] == 0;
                if (cmd->m_arg[1])
                    sprintf(buf, "Cheating detection %d is now ON", cmd->m_arg[0]);
                else
                    sprintf(buf, "Cheating detection %d is now OFF", cmd->m_arg[0]);
                if (to)
                    GAM_SendText(to, 0x17, buf);
                else
                    CNS_AddTxt(buf);
            }
        }
        return 1;
    case 0xc:
        if (g_1020da7c != 2)
            GAM_AdminListCmd(cmd, srv, to);
        return 1;
    case 0x3f:
        if (g_1020da7c != 2)
            GAM_VoiceCmd(cmd, srv, to);
        return 1;
    case 0x39:
        if (g_1020da7c != 2)
            GAM_ClientsCmd(cmd, srv, to);
        return 1;
    case 0x2a:
        CNS_EnableTxtSysTime(cmd->m_arg[0]);
        return 1;
    case 0x10:
        g_10777328 = cmd->m_arg[0];
        return 1;
    case 0x11:
        if (g_1020da7c != 2)
            GAM_SendChat(0, (char *)cmd->m_arg[0]);
        return 1;
    case 0x12:
        if (g_1020da7c != 2)
            GAM_SendChat(1, (char *)cmd->m_arg[0]);
        return 1;
    case 0x18:
        if (g_1020da7c != 2) {
            if (!srv) {
                GAM_SendAdminCmd(to, (int *)cmd, 1, 1);
            } else {
                if (!to && g_107c0fa0)
                    to = g_107c0fa0->m_id;
                GAM_10169d70(to, (char *)cmd->m_arg[0]);
            }
        }
        return 1;
    case 0xd:
        g_10778084 = -1;
        CNS_AddTxt("Unlimited quicksave cheat");
        return 1;
    case 0x36:
        if (g_1020da7c != 2) {
            if (g_1020da80) {
                if (!g_1071d030.Step())
                    CNS_AddTxtSysTime("Updating in process");
            } else {
                CNS_AddTxtSysTime("Command is not available for clients");
            }
        }
        return 1;
    case 0x38: {
        sprintf(file, "Reloading MpBind file: %s", "user\\mp_bindkeys.txt");
        CNS_AddTxtSysTime(file);
        g_107943c8.Clear();
        if (g_107943c8.Load())
            CNS_AddTxtSysTime("Reload successful");
        return 1;
    }
    case 0xe: {
        s_GAM_mpPl *p = GAM_MpPl(cmd->m_arg[0]);
        if (!p) {
            CNS_AddTxt("Player not found");
            return 1;
        }
        t = 0.0f;
        float len;
        unsigned long id = cmd->m_arg[1];
        if (SNDS_GetSpeechInfo(id, &info))
            len = (float)info.m_len * 0.001f;
        else
            len = 1.0f;
        GAM_SubtitleAdd(WTXT_Get(id), p->m_wname, p->m_f4, 0, id, &t, len, 0, 0);
        return 1;
    }
    case 0x13:
        g_10779284 = cmd->m_arg[0];
        return 1;
    case 0x16:
        g_1054c434 = cmd->m_arg[0];
        return 1;
    case 0xf:
        if (g_1020da7c == 2)
            GAM_AddCheatCmds();
        return 1;
    case 0x64:
        if (g_10777d2c != 7 && g_1020da7c == 2 && g_1080d458)
            g_1080d458->Resupply(1, 1);
        return 1;
    case 0x65:
        if (g_10777d2c != 7 && g_1020da7c == 2 && g_1080d458) {
            s_GAM_plHp *h = g_1080d458->m_2d0;
            h->m_8 = h->m_10;
            g_1080d458->m_2d0->m_c = h->m_8;
        }
        return 1;
    case 0x66:
        if (g_10777d2c != 7 && g_1020da7c == 2 && g_1080d458) {
            for (unsigned int i = 0; i < g_1080c770; i++) {
                if (g_1080c774[i]->m_678 && g_1080c774[i]->m_678->IsCurPlayer()) {
                    s_GAM_plHp *h = g_1080c774[i]->m_2d0;
                    h->m_8 = h->m_10;
                    g_1080c774[i]->m_2d0->m_c = h->m_8;
                }
            }
        }
        return 1;
    case 0x67:
        if (g_10777d2c != 7 && g_1080d458 && g_1020da7c == 2) {
            g_1080d458->SetWeapon(4, 0x3b, 0);
            g_1080d458->AddAmmo(0x13, 0x7b);
            g_1080d458->SelectWeapon(4);
        }
        return 1;
    case 0x69:
        g_1082ba9c = 100;
        g_10826d80.Save();
        return 1;
    case 0x68:
        if (g_10777d2c != 7 && g_1020da7c == 2 && g_1080d458)
            GAM_GiveWeapon(cmd->m_arg[0]);
        return 1;
    case 0x6a:
        if (g_10777d2c != 7 && g_1020da7c == 2) {
            switch (cmd->m_arg[0]) {
            case 1:
                g_10778120.SetMode(2);
                break;
            case 0:
                g_10778120.SetMode(3);
                break;
            }
        }
        return 1;
    case 0x6c:
        if (g_1020da7c == 2 && g_10777d2c != 7)
            GAM_PL_PutOnCannibalMasks();
        return 1;
    case 0x6b:
        g_1080d460 = !g_1080d460;
        return 1;
    case 0x26:
        if (g_1020da7c != 2 && g_107c0fa0 && (g_107c0fa0->m_flags & 0x20)) {
            g_107aecc0.Start((char *)cmd->m_arg[0]);
            CNS_AddTxt("Replay save started");
            return 1;
        }
        goto nospec;
    case 0x27:
        if (g_1020da7c != 2 && g_107c0fa0 && (g_107c0fa0->m_flags & 0x20)) {
            if (g_107aecc0.Close()) {
                CNS_AddTxt("Replay saved");
                return 1;
            }
            CNS_AddTxt("Use rpstart to start replay first.");
            return 1;
        }
    nospec:
        CNS_AddTxt("Spectator only can save replay");
        return 1;
    case 0x28:
        g_107aecc0.Load((char *)cmd->m_arg[0]);
        INP_Clear(1);
        return 1;
    case 0x29:
        if (g_107aecc0.m_mode == 2) {
            unsigned int n = cmd->m_arg[0];
            char *s = (char *)cmd->m_arg[1];
            n = MaxU(MinU(n, 100), 1);
            g_1079dfcc.m_fps = n;
            if (strlen(s) < 0x3f) {
                strcpy(g_1079dfcc.m_file, s);
            } else {
                memcpy(g_1079dfcc.m_file, s, 0x3f);
                g_1079dfcc.m_file[0x3f] = 0;
            }
            sprintf(txt, "Replay BmpSave set to %d fps, filename: %s", cmd->m_arg[0], (char *)cmd->m_arg[1]);
            CNS_AddTxt(txt);
        } else {
            CNS_AddTxt("Valid in replay mode only");
        }
        return 1;
    default:
        return 0;
    }
}

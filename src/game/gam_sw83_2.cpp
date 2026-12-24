// Server side of the "create player" network message.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void COM_TXT_ConvertToBigCaseString(char *s);
__declspec(dllimport) void COM_AddToLogFile(char *f, char *t);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *s, unsigned short *d);

extern char g_107ad6e0[];
extern char g_107cfc5c[];
inline void GAM_ConLog(char *text)
{
    SYSTEMTIME t;
    char buf[32];
    if (strlen(g_107cfc5c) > 0x30958)
        return;
    GetLocalTime(&t);
    sprintf(buf, "%02d:%02d:%02d.%03d: ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    strcat(g_107cfc5c, buf);
    strcat(g_107cfc5c, text);
    strcat(g_107cfc5c, "\n");
}

#pragma pack(push, 1)
struct s_GAM_msgCreate {
    char m_type;
    int m_auth;
    char m_name[0x20];
    char m_88[0x40];
    char m_d0[0x20];
    unsigned int m_weap[20];
    unsigned int m_num;
    char m_pair[2][2][0x40];
    unsigned int m_14;
    int m_18;
    int m_1c;
    unsigned int m_2f68;
    unsigned int m_2f6c;
    int m_id;
};
#pragma pack(pop)

struct s_GAM_plParW {
    int m_0;
    int m_4;
    int m_8, m_c, m_10;
    int m_14;
    char *m_18;
    unsigned short *m_1c;
    char *m_20;
    char *m_24;
    int *m_28;
    int m_2c[20];
    unsigned int m_7c;
    char **m_80;
    int _84[16];
};
struct s_GAM_plPair {
    char *m_0;
    char *m_4;
};
struct s_GAM_mpPl {
    void Reset();                                   // 0x10157690
};
s_GAM_mpPl *GAM_PL_Create(s_GAM_plParW *p, int a);              // 0x1014d2e0

struct c_GAM_netPl {
    int m_0;
    int _04[9];
    char m_28[0x20];
};
extern c_GAM_netPl *g_107ae9c8[64];

inline c_GAM_netPl *GAM_FindPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_0 == id)
            return g_107ae9c8[i];
    return 0;
}

struct s_GAM_kick12 {
    int _00;
    int m_id;
    int _08[11];
    int m_34;
    int _38[2];
};
extern unsigned int g_107bf210;
extern s_GAM_kick12 g_107bf218[];

inline s_GAM_kick12 *GAM_FindKick(int id)
{
    for (unsigned int i = 0; i < g_107bf210; i++)
        if (g_107bf218[i].m_id == id)
            return &g_107bf218[i];
    return 0;
}

struct s_GAM_kickEnt {
    int m_id;
    float m_time;
    char m_8;
};
class c_GAM_kickQueue5 {
public:
    void Push(int id)
    {
        if (m_num < 64) {
            unsigned int i;
            for (i = 0; i < m_num; i++)
                if (m_e[i].m_id == id)
                    break;
            if (i == m_num) {
                m_e[m_num].m_id = id;
                m_e[m_num].m_time = 15.0f;
                m_e[m_num].m_8 = 0;
                m_num++;
            }
        }
    }
    unsigned int m_num;
    s_GAM_kickEnt m_e[64];
};
extern c_GAM_kickQueue5 g_107c03b0;

struct s_GAM_msg2b {
    char m_0, m_1;
};
extern s_GAM_msg2b g_107ad07e;
struct s_GAM_msgStr {
    char m_c[0x4000];
};
extern s_GAM_msgStr g_107c104c;
extern void *g_10830024[0xa0];

class c_GAM_7793b0 {
public:
    void Send(int to, void *msg, int len, int flags); // 0x10149c80
};
extern c_GAM_7793b0 g_107793b0;

int GAM_10159030(unsigned char *m, s_GAM_msgCreate *out);        // 0x10159030
int GAM_StrUpr(char *s);                                         // 0x10023580
int GAM_FindAdapter(int side, char *name, char *out, DWORD *ip); // 0x100ed7f0
int GAM_FindCaps(int side, DWORD ip, char *a, char *b, char *c, char *d); // 0x100ed920
int GAM_1014b800(int to, void *buf, int len, int b, int c);      // 0x1014b800
int GAM_SetSlotVal(int val, unsigned int id);                    // 0x101646f0
void GAM_SendPlayerIds(int id);                                  // 0x10150620
void GAM_SanitizePlayerName(char *s);                            // 0x101506e0
int GAM_CheckWeap(unsigned int cls, unsigned int slot, unsigned int id, unsigned int *out, int team); // 0x10150780

// STUB: GAME 0x10150890 frame one dword smaller, registers
int GAM_10150890(int from, unsigned char *m)
{
    s_GAM_msgCreate msg;
    int size = GAM_10159030(m, &msg);
    COM_TXT_ConvertToBigCaseString(msg.m_88);
    if (msg.m_88[0]) {
        DWORD ip;
        if (!GAM_FindAdapter(msg.m_14, msg.m_88, msg.m_88, &ip)) {
            char b[4];
            b[0] = 0x16;
            b[1] = (char)msg.m_14;
            g_107793b0.Send(from, b, 2, 0);
        }
        if (msg.m_num > 2)
            msg.m_num = 0;
        for (unsigned int i = 0; i < msg.m_num; i++) {
            GAM_StrUpr(msg.m_pair[i][0]);
            GAM_StrUpr(msg.m_pair[i][1]);
            if (!GAM_FindCaps(msg.m_14, ip, msg.m_pair[i][0], 0, msg.m_pair[i][1], 0)) {
                c_GAM_netPl *p = GAM_FindPl(from);
                char *name = p ? p->m_28 : "undef";
                char text[256];
                sprintf(text, "plx: %s [%d] body: %d side: %d Eqps: %d cur: %d [%s] [%s]", name, from, ip, msg.m_14,
                        msg.m_num, i, msg.m_pair[i][0], msg.m_pair[i][1]);
                COM_AddToLogFile("dev\\headgear_err.txt", text);
                msg.m_num = 0;
                char b[4];
                b[0] = 0x18;
                b[1] = (char)msg.m_14;
                b[2] = (char)ip;
                g_107793b0.Send(from, b, 3, 0);
            } else {
                if (!BF_FileExist(msg.m_pair[i][0]))
                    msg.m_num = 0;
                if (!BF_FileExist(msg.m_pair[i][1]))
                    msg.m_num = 0;
            }
        }
    } else {
        msg.m_num = 0;
    }

    for (unsigned int i = 0; i < 20; i++) {
        unsigned int id = msg.m_weap[i];
        if (id < 0xa0 && g_10830024[id]) {
            if (msg.m_2f68) {
                unsigned int out = id;
                s_GAM_kick12 *k = GAM_FindKick(from);
                if (!k) {
                    char b[5];
                    b[0] = 0x1e;
                    b[1] = (char)msg.m_2f68;
                    b[2] = (char)i;
                    b[3] = (char)msg.m_weap[i];
                    b[4] = (char)id;
                    g_107793b0.Send(from, b, 5, 0);
                    out = 0;
                } else if (id) {
                    if (!GAM_CheckWeap(msg.m_2f68, i, id, &out, k->m_34 & 4)) {
                        char b[5];
                        unsigned int out2;
                        if (!(k->m_34 & 4) && GAM_CheckWeap(msg.m_2f68, i, msg.m_weap[i], &out2, 1))
                            b[0] = 0x20;
                        else
                            b[0] = 0x15;
                        b[1] = (char)msg.m_2f68;
                        b[2] = (char)i;
                        b[3] = (char)msg.m_weap[i];
                        b[4] = (char)out;
                        g_107793b0.Send(from, b, 5, 0);
                        msg.m_weap[i] = out;
                    }
                }
            }
        } else {
            msg.m_weap[i] = 0;
        }
    }

    if (msg.m_14 > 1)
        msg.m_14 = 0;
    if (msg.m_2f68 >= 40)
        msg.m_2f68 = msg.m_14 * 20 + 1;
    if (msg.m_2f6c >= 40)
        msg.m_2f6c = msg.m_14 * 20 + 1;

    sprintf(g_107ad6e0, "GNET_SRV_CreateNPC() h:%d auth:%d name:%s", msg.m_id, msg.m_auth, msg.m_name);
    GAM_ConLog(g_107ad6e0);

    if (!GAM_SetSlotVal(from, msg.m_auth)) {
        g_107ad07e.m_0 = 0x4d;
        g_107ad07e.m_1 = 0;
        GAM_1014b800(from, &g_107ad07e, 2, 1, 0);
        g_107c03b0.Push(from);
        sprintf(g_107ad6e0, "GNET_SRV_CreateNPC() failed to authorize");
        GAM_ConLog(g_107ad6e0);
        return size;
    }

    GAM_SendPlayerIds(msg.m_id);

    s_GAM_plParW par;
    unsigned short wname[256];
    s_GAM_plPair pairs[2];
    par.m_c = msg.m_18;
    par.m_24 = msg.m_d0;
    par.m_0 = 0x13;
    par.m_20 = msg.m_88;
    par.m_10 = msg.m_1c;
    GAM_SanitizePlayerName(msg.m_name);
    par.m_18 = msg.m_name;
    par.m_1c = UNI_AnsiToUni(msg.m_name, wname);
    par.m_7c = msg.m_num;
    par.m_8 = msg.m_14;
    par.m_28 = 0;
    memcpy(par.m_2c, msg.m_weap, sizeof(msg.m_weap));
    par.m_80 = (char **)pairs;
    par.m_4 = 4;
    par.m_14 = 2;
    for (unsigned int k = 0; k < msg.m_num; k++) {
        pairs[k].m_0 = msg.m_pair[k][0];
        pairs[k].m_4 = msg.m_pair[k][1];
    }
    GAM_PL_Create(&par, msg.m_id)->Reset();

    sprintf(g_107ad6e0, "GNET_SRV_CreateNPC, NTM_SRV_CREATEPLAYER2 h:%d name:%s", msg.m_id, msg.m_name);
    GAM_ConLog(g_107ad6e0);

    memcpy(&g_107c104c, m, size);
    g_107c104c.m_c[0] = 0x15;
    GAM_1014b800(2, &g_107c104c, size, 1, 0);
    return size;
}

// Worker 71: client side of the "create player" network message.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long n);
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
    int m_weap[20];
    unsigned int m_num;
    char m_pair[2][2][0x40];
    int m_14;
    int m_18;
    int m_1c;
    int m_2f68;
    int m_2f6c;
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
    int m_0;
    int _04[3];
    int m_10;
    int _14[3];
    int m_20;
    unsigned char _24[0xf4 - 0x24];
    int m_f4;
    unsigned char _f8[0x260 - 0xf8];
    int m_260;
    unsigned char _264[0x2f68 - 0x264];
    int m_2f68;
    int m_2f6c;
};

int GAM_10159030(unsigned char *m, s_GAM_msgCreate *out);        // 0x10159030
s_GAM_mpPl *GAM_PL_Create(s_GAM_plParW *p, int a);              // 0x1014d2e0
void GNET_PL_DoRecover(s_GAM_mpPl *pl);                         // 0x10151bf0
void GAM_SubtitleAdd(unsigned short *text, unsigned short *name, int col, int a4, int a5, float *time, float len, int a8, int a9); // 0x10118ee0

extern int g_10777d28;
extern int g_107c0f58;
extern int g_107cfc58;
extern unsigned int g_1020da78;
extern s_GAM_mpPl *g_107ae9c8[64];
extern int g_107c0f4c;
extern float g_107c0f50;

// FUNCTION: GAME 0x10151310
int GAM_10151310(unsigned char *m, int skip)
{
    COM_EXCP_SetProc(0, 0x44d519);
    s_GAM_msgCreate msg;
    int size = GAM_10159030(m, &msg);
    if (skip)
        return size;

    COM_EXCP_SetProc(0, 0x44d51a);
    if (g_10777d28 == 1 && g_107c0f58 == 8) {
        unsigned short text[256];
        if (g_107cfc58)
            swprintf(text, UNI_AnsiToUniBuf("%S %s (%s)", 0), msg.m_name, WTXT_Get(0x440), WTXT_Get(msg.m_14 + 0x66));
        else
            swprintf(text, UNI_AnsiToUniBuf("%S %s", 0), msg.m_name, WTXT_Get(0x440));
        GAM_SubtitleAdd(text, 0, -1, 0, 0, 0, 5.0f, 0, 0);
    }
    if (g_1020da78)
        return size;

    COM_EXCP_SetProc(0, 0x44d51b);
    sprintf(g_107ad6e0, "GNET_CLN_CreatePlayer: h:%d auth:%d name:%s", msg.m_id, msg.m_auth, msg.m_name);
    GAM_ConLog(g_107ad6e0);

    COM_EXCP_SetProc(0, 0x44d51c);
    unsigned int i;
    for (i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_0 == msg.m_id)
            goto found;
    goto create;
found:
    {
        COM_EXCP_SetProc(0, 0x44d51d);
        sprintf(g_107ad6e0, "already exists!");
        GAM_ConLog(g_107ad6e0);
        if (g_107c0f4c && g_107ae9c8[i]->m_10 == 1)
            g_107c0f50 = 5.0f;
        COM_EXCP_SetProc(0, 0x44d51e);
        s_GAM_mpPl *old = g_107ae9c8[i];
        if (old->m_f4) {
            if (!old->m_260) {
                old->m_20 = 3;
                return size;
            }
            GNET_PL_DoRecover(old);
            return size;
        }
        COM_message("GNET_CLN_CreatePlayer existing");
        COM_EXCP_SetProc(0, 0x44d51f);
    }

create:
    s_GAM_plParW par;
    unsigned short wname[256];
    s_GAM_plPair pairs[2];
    par.m_c = msg.m_18;
    par.m_24 = msg.m_d0;
    par.m_20 = msg.m_88;
    par.m_10 = msg.m_1c;
    par.m_0 = 2;
    par.m_18 = msg.m_name;
    par.m_1c = UNI_AnsiToUni(msg.m_name, wname);
    par.m_28 = 0;
    par.m_8 = msg.m_14;
    memcpy(par.m_2c, msg.m_weap, sizeof(msg.m_weap));
    par.m_4 = 3;
    par.m_14 = 2;
    COM_EXCP_SetProc(0, 0x44d520);
    par.m_7c = msg.m_num;
    par.m_80 = (char **)pairs;
    for (unsigned int k = 0; k < msg.m_num; k++) {
        pairs[k].m_0 = msg.m_pair[k][0];
        pairs[k].m_4 = msg.m_pair[k][1];
    }
    COM_EXCP_SetProc(0, 0x44d521);
    s_GAM_mpPl *pl = GAM_PL_Create(&par, msg.m_id);
    COM_EXCP_SetProc(0, 0x44d522);
    pl->m_2f68 = msg.m_2f68;
    pl->m_2f6c = msg.m_2f6c;
    pl->Reset();
    COM_EXCP_SetProc(0, 0x44d523);
    return size;
}

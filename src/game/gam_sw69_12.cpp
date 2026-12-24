// Swarm 69, part 12: map load.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_EXCP_SetTxtProc(unsigned long a, char *b);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *n);
__declspec(dllimport) void COM_AddToLogFile(char *f, char *t);
__declspec(dllimport) void COM_LDR_DecRefCount();
__declspec(dllimport) int SCR_DeleteScript(int h);
__declspec(dllimport) int SCR_LoadScript(char *n);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int e);

struct s_GAM_mapRec12 {
    int _00[8];
    char *m_20;                     // +0x20
    int m_24;
    int m_28;
    char *m_2c;                     // +0x2c
};
struct s_GAM_ev12 { int m_type; char *m_id; int m_8, m_c; char *m_10; char *m_14; };
class c_GAM_evq12 {
public:
    void Push(s_GAM_ev12 *e);                       // 0x10112070
};
extern c_GAM_evq12 g_1071d050;
struct s_GAM_scrMsg { int m_0, m_4, m_8, m_c, m_10, m_14; };
struct s_GAM_dlState { int _00[16]; unsigned int m_40, m_44; };
extern s_GAM_dlState *g_107ad4cc;
class c_GNET_script {
public:
    void LevelPreInit();                            // 0x1014f050
    int m_00;
};
extern c_GNET_script g_107bdcd4;
class s_GAM_f4c0 {
public:
    void Reset();                                   // 0x1013f4c0
};
extern s_GAM_f4c0 g_1079ca30;

int GAM_FindMap(char *name, s_GAM_mapRec12 **out, char *mod); // 0x101023a0
int GAM_10036f80(int a, int b);                     // 0x10036f80
int ED_SCN_Init(char *name, int a, int b);          // 0x10079bc0
void GAM_10115ef0();                                // 0x10115ef0
void GAM_StopSpeech(int all);                       // 0x10119f10
void GAM_PreReset();                                // 0x101b8b90
void GAM_101c0500(int h);                           // 0x101c0500
void GAM_MP_ResetClassLimits();                     // 0x1013e2d0

extern char g_107ad6e0[];
extern char g_107cfc5c[];
extern char g_107c0f60[];
extern char g_107c0f80[];
extern int g_10777ee8, g_1080d608, g_1020da80, g_107cfc3c;

__forceinline void GAM_ConLog(char *text)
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

inline void GAM_LdrDone()
{
    if (g_107cfc3c) {
        g_107cfc3c = 0;
        COM_LDR_DecRefCount();
    }
}

// STUB: GAME 0x1014f500 edi saved earlier than in the original, logic complete
unsigned int GAM_LoadMap(unsigned char *m)
{
    s_GAM_mapRec12 *rec;
    COM_EXCP_SetProc(0, 0xef452);
    GAM_10115ef0();
    g_1079ca30.Reset();
    GAM_StopSpeech(1);
    if (g_107ad4cc && g_107ad4cc->m_44 < g_107ad4cc->m_40)
        return 4;
    char *mod = m[0x21] ? (char *)m + 0x21 : 0;
    char *name = (char *)m + 1;
    int r = GAM_FindMap(name, &rec, mod);
    COM_EXCP_SetProc(0, 0xef453);
    if (r == 0x13)
        return 2;
    if (r) {
        COM_EXCP_SetProc(0, 0xef454);
        LG(1, "MM_GetMissionInfo(%s) failed", name);
        return 1;
    }
    if (rec->m_24 && !GAM_10036f80(rec->m_24, rec->m_28))
        return 3;
    sprintf(g_107ad6e0, "Loading map: %s", name);
    GAM_ConLog(g_107ad6e0);
    COM_EXCP_SetProc(0, 0xef455);
    s_GAM_ev12 e;
    e.m_type = 7;
    e.m_id = name;
    e.m_8 = rec->m_24;
    e.m_c = rec->m_28;
    e.m_10 = rec->m_20;
    e.m_14 = rec->m_2c;
    g_1071d050.Push(&e);
    GAM_PreReset();
    COM_EXCP_SetProc(0, 0xef456);
    g_1080d608 = g_10777ee8;
    char *scr = rec->m_2c;
    if (g_107bdcd4.m_00) {
        SCR_DeleteScript(g_107bdcd4.m_00);
        SCR_MakeException(0, 0x10001, g_107bdcd4.m_00, 0);
        g_107bdcd4.m_00 = 0;
    }
    g_107bdcd4.m_00 = 0;
    char path[256];
    strcpy(path, scr);
    COM_TXT_CutFilenameExtension(path);
    strcat(path, ".scr");
    g_107bdcd4.m_00 = SCR_LoadScript(path);
    if (g_107bdcd4.m_00) {
        SCR_MakeException(0, 0xffff, g_107bdcd4.m_00, (unsigned int)scr);
        GAM_101c0500(g_107bdcd4.m_00);
        COM_EXCP_SetProc(0, 0xef457);
        sprintf(g_107ad6e0, "=== Loading map : %s ===", name);
        COM_AddToLogFile("dev\\chatlog.txt", g_107ad6e0);
        g_107bdcd4.LevelPreInit();
        COM_EXCP_SetProc(0, 0xef458);
        COM_EXCP_SetTxtProc(3, rec->m_20);
        if (ED_SCN_Init(rec->m_20, 0, 0)) {
            COM_EXCP_SetProc(0, 0xef459);
            strcpy(g_107c0f60, name);
            strcpy(g_107c0f80, (char *)m + 0x21);
            COM_EXCP_SetProc(0, 0xef45a);
            GAM_MP_ResetClassLimits();
            COM_EXCP_SetProc(0, 0xef45b);
            if (g_107bdcd4.m_00) {
                s_GAM_scrMsg s;
                s.m_0 = 1;
                s.m_8 = 1;
                s.m_10 = 0;
                s.m_4 = g_1020da80 != 0;
                COM_EXCP_SetProc(0, 0x63d6ca);
                COM_EXCP_SetProc(7, 0x63d6ca);
                void *ok = SCR_ExecScript(g_107bdcd4.m_00, &s);
                COM_EXCP_SetProc(0, 0x63d6cb);
                COM_EXCP_SetProc(7, 0x63d6cb);
                if (!ok)
                    COM_message("c_GNET_script::LevelInit : %s", SCR_GetExecError(g_107bdcd4.m_00));
            }
            COM_EXCP_SetProc(0, 0xef45c);
            GAM_LdrDone();
            COM_EXCP_SetProc(0, 0xef45d);
            return 0;
        }
        COM_message("GNET_LoadMap() failed");
        COM_EXCP_SetProc(0, 0xef45e);
        GAM_LdrDone();
        COM_EXCP_SetProc(0, 0xef45f);
        return 3;
    }
    return 3;
}

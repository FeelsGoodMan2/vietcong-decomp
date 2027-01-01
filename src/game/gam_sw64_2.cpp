// Game mode tick: start, end and leaving of campaign, single missions, tutorials, loaded and network games.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_CSM_Set(int on);
__declspec(dllimport) void COM_LDR_Reinit(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_LDR_UpdAlpha(unsigned long a);
__declspec(dllimport) void COM_LDR_UpdPerc(float p);
__declspec(dllimport) void COM_LDR_UpdTxt(char *s);
__declspec(dllimport) void COM_LDR_IncRefCount();
__declspec(dllimport) void COM_LDR_DecRefCount();
__declspec(dllimport) void COM_LDR_ZeroRefCount();
__declspec(dllimport) void COM_LDR_DoRender(int a);
__declspec(dllimport) void COM_SndExt_PlayerFade_All(float t, float v);
__declspec(dllimport) void COM_SndExt_RenderFramePlayers(float dt);
__declspec(dllimport) void COM_SndExt_PausePlayers();
__declspec(dllimport) void COM_SndExt_PlayPlayers();
__declspec(dllimport) int SNDS_Music_PauseAll(unsigned long t);
__declspec(dllimport) int SNDS_Music_StopAll();
__declspec(dllimport) void SNDS_DoTick();

class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
class c_Vector2 { public: float x, y; };

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48();
    virtual void SetTitle(char *s);                 // +0x4c
};
class c_GAM_menuFade {
public:
    void Update(float dt);                          // 0x10139b50
    void Init(const c_Vector2 &a, const c_Vector3 &b)
    {
        m_0 = a;
        m_8 = a;
        m_1c = b;
        m_10 = b;
    }
    c_Vector2 m_0;
    c_Vector2 m_8;
    c_Vector3 m_10;
    c_Vector3 m_1c;
};
struct s_GAM_level {
    unsigned int m_exp;
    int _04[3];
    char m_name[0x40];              // +0x10
    unsigned int m_50;
};
class c_GAM_progress {
public:
    void Begin(void *a);                            // 0x101d2ed0
    void Save();                                    // 0x101d38c0
    void GetNews(unsigned short **title, unsigned short **txt); // 0x101d3930
};
struct s_GAM_plE;
class c_GAM_plyM;
class c_GAM_endCam {
public:
    void Start(float a);                            // 0x10132500
    int m_0;
    s_GAM_plE *m_4;
    c_GAM_plyM *m_8;
    int m_c, m_10;
    int _14[3];
    int m_20;
    int m_24;
};

extern HANDLE g_1077774c;
extern c_GAM_drv7 *g_1077748c;
extern s_GAM_level *g_106b4538;
extern unsigned int g_106ae1f4;
extern c_Vector2 g_10209f80;
extern int g_1020da5c;
extern int g_10777710;
extern int g_10777728;
extern int g_10777858;
extern int g_10777f7c;
extern c_Vector3 g_107782c0;
extern char g_10778340[];
extern int g_1077846c;
extern c_GAM_menuFade g_107790f8;
extern int g_10779260;
extern unsigned int g_1080d608;
extern c_GAM_progress g_10826d80;
extern unsigned int g_1082ba9c;
extern float g_1082df7c;

void GAM_CreditsTick(float dt);                             // 0x10034e60
int GAM_QueueFree();                                        // 0x100366b0
int ED_SCN_Init(char *name, int a, int b);                  // 0x10079bc0
int GAM_PLAY_LoadSavedGame(int slot);                       // 0x100ce5f0
void GAM_100dd1a0(int *a, int *b, int c);                   // 0x100dd1a0
int GAM_100e5dd0(unsigned int id, int b, int *c, int *d);   // 0x100e5dd0
void GAM_MenuShutdown();                                    // 0x100e64c0
void GAM_SetMusicName(const char *s);                       // 0x100e6920
void GAM_100ead10(int a, unsigned short *text, unsigned short *cap); // 0x100ead10
void GAM_OpenVoteMenu2();                                   // 0x1011abb0
void GAM_1011e020(float a, float b);                        // 0x1011e020
void GAM_FadeTick(float dt);                                // 0x1011e060
void GAM_1013c240(int a, int b, int c, int d);              // 0x1013c240
void GAM_1014c6d0(int a);                                   // 0x1014c6d0
int GNET_GAM_JoinEx(void *p);                               // 0x1014cdb0
int GNET_GAM_CreateEx(void *a, void *b);                    // 0x1014e130
void GAM_DedicatedMsg();                                    // 0x10162bd0
void GNET_SRV_LoadNextMap(int next, unsigned int idx);      // 0x10163dc0
void GAM_101640e0();                                        // 0x101640e0
void GAM_ConLog(char *text);                                // 0x10165480
void GAM_1016b320();                                        // 0x1016b320
void SC_FadeSoundPlayer(unsigned long a, float b, float c); // 0x101b9c20

class c_GAM_mode {
public:
    int Tick(float dt);                             // 0x10134330
    void Tick2();                                   // 0x10135d00
    void Credits();                                 // 0x10135f00
    void ResetJoin();                               // 0x101363f0
    void Destroy();                                 // 0x10136420
    void SetQuickSavesNr(unsigned int dif);
    void ClearJoin();
    void Clear();
    void Leave(int page);

    int m_0;
    int m_4;                        // kind of game
    int m_8;                        // reason of the end
    float m_c;                      // time to the end
    float m_10;
    int m_14;
    unsigned int m_18;              // level
    int m_1c;
    int m_20;
    struct { int m_24, m_28; char *m_2c; int m_30, m_34, m_38; } m_s;
    int m_3c;
    int m_40[3];
    int m_4c;
    int _50[4];
    int m_60[0x72];
    int m_228;
    int m_22c;
    int m_230;
    float m_234;
    int m_238;
    float m_23c;
    float m_240;
    int _244[2];
    int m_24c;
    unsigned int m_250;
    int m_254;
    int _258[4];
    int m_268[8];
    unsigned short *m_288;
    unsigned short *m_28c;
    int _290[0xb];
    c_GAM_endCam m_2bc;
    int _2e4[0x1e];
    int m_35c;                      // quick saves left
};
extern c_GAM_mode g_10777d28;

inline void c_GAM_mode::SetQuickSavesNr(unsigned int dif)
{
    switch (dif) {
    case 0:
        m_35c = -1;
        break;
    case 1:
        m_35c = 6;
        break;
    case 2:
        m_35c = 5;
        break;
    case 3:
        m_35c = 4;
        break;
    default:
        COM_message("s_GAM_Status::SetQuickSavesNr() failed");
        m_35c = 0;
        break;
    }
}

// Shows the text of the loader while the scene is thrown away.
inline void GAM_LdrText(char *s)
{
    COM_LDR_Reinit(0, 0);
    COM_LDR_UpdAlpha(0xff);
    COM_LDR_UpdPerc(-1.0f);
    COM_LDR_UpdTxt(s);
    COM_LDR_IncRefCount();
    COM_LDR_DoRender(1);
    COM_LDR_DoRender(1);
    COM_LDR_DoRender(1);
    COM_LDR_DecRefCount();
}

inline void GAM_VerText(char *ver)
{
    if (g_10777710)
        strcpy(ver, "Multiplayer demo v1.60");
    else
        sprintf(ver, "v%d.%02d", (unsigned int)g_1020da5c / 100, (unsigned int)g_1020da5c % 100);
}

// Opens or closes the menu.
__forceinline void GAM_ToggleMenu(int news)
{
    unsigned short *text;
    unsigned short *title;

    if (g_10777858 == 8) {
        GAM_MenuShutdown();
        g_10777858 = g_1077846c;
        COM_SndExt_PlayPlayers();
    } else {
        char ver[256];
        g_1077846c = g_10777858;
        g_10779260 = (g_10777858 == 2) + 1;
        COM_SndExt_PausePlayers();
        GAM_VerText(ver);
        GAM_SetMusicName(ver);
        GAM_100e5dd0(2, 0, &g_10779260, &g_10777728);
        g_10777858 = 8;
        if (news) {
            text = 0;
            title = 0;
            g_10826d80.GetNews(&title, &text);
            if (title || text)
                GAM_100ead10(0, title, text);
        }
    }
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
}

__forceinline void c_GAM_mode::ClearJoin()
{
    if (m_s.m_2c) {
        HeapFree(g_1077774c, 0, m_s.m_2c);
        m_s.m_2c = 0;
    }
    memset(&m_s, 0, sizeof(m_s));
}

__forceinline void c_GAM_mode::Clear()
{
    Destroy();
    m_0 = 0;
    memset(m_60, 0, sizeof(m_60));
}

// Back to the menu, to the given page.
__forceinline void c_GAM_mode::Leave(int page)
{
    COM_LDR_ZeroRefCount();
    m_4 = 0;
    GAM_ToggleMenu(m_28c == 0);
    GAM_100ead10(page, m_288, m_28c);
    m_288 = 0;
    m_28c = 0;
}

// STUB: GAME 0x10134330 constants 1 and 3 kept in other registers, so the common tails are not merged
int c_GAM_mode::Tick(float dt)
{
    int kind;

    if (m_8 && g_10777858 == 2) {
        if (m_8 == 1) {
            m_2bc.Start(dt);
        } else {
            float old = m_c;
            float now = m_c - dt;
            m_c = now;
            if (now < 0.0f) {
                m_c = -1.0f;
            } else {
                switch (m_8) {
                case 4:
                    if (old > 8.0f && now <= 8.0f) {
                        GAM_1011e020(1.0f, 3.8f);
                        COM_SndExt_PlayerFade_All(3.9f, 0.0f);
                        SNDS_Music_PauseAll(3900);
                    }
                    break;
                case 3:
                    if (m_4 == 3) {
                        if (old > 0.95f && now <= 0.95f) {
                            GAM_1011e020(1.0f, 0.9f);
                            COM_SndExt_PlayerFade_All(0.9f, 0.0f);
                            SNDS_Music_PauseAll(900);
                        }
                    } else {
                        if (old > 5.0f && now <= 5.0f) {
                            GAM_1011e020(1.0f, 1.9f);
                            COM_SndExt_PlayerFade_All(1.9f, 0.0f);
                            SNDS_Music_PauseAll(1900);
                        }
                    }
                    GAM_FadeTick(dt);
                    SNDS_DoTick();
                    COM_SndExt_RenderFramePlayers(dt);
                    break;
                case 2:
                    if (old > 4.0f && now <= 4.0f)
                        COM_SndExt_PlayerFade_All(3.9f, 0.0f);
                    if (old > 1.0f && m_c <= 1.0f)
                        SNDS_Music_PauseAll(900);
                    break;
                }
            }
        }
        m_10 = dt + dt + m_10;
    }

    switch (m_4) {
    case 8:
        GAM_CreditsTick(dt);
        switch (m_14) {
        case 0x270f:
            m_234 -= dt;
            if (m_234 <= 0.0f) {
                g_10777f7c = 1;
                GAM_1013c240(0, 0, 0, 0);
                GAM_QueueFree();
                m_254 = 0;
                Leave(0);
                ClearJoin();
                Clear();
            }
            break;
        case 0:
            ED_SCN_Init("levels\\potok\\stream_credits.sco", 1, 0);
            m_14 = 1;
            SC_FadeSoundPlayer(0, 0.0f, 0.0f);
            SC_FadeSoundPlayer(5, 0.0f, 0.0f);
            SC_FadeSoundPlayer(1, 0.0f, 0.0f);
            SC_FadeSoundPlayer(2, 0.0f, 0.0f);
            SC_FadeSoundPlayer(0, 0.8f, 1.0f);
            SC_FadeSoundPlayer(5, 0.8f, 1.0f);
            SC_FadeSoundPlayer(1, 0.8f, 1.0f);
            SC_FadeSoundPlayer(2, 0.95f, 1.0f);
            break;
        }
        break;
    case 0:
        if (m_8 == 1 && m_c < 0.0f) {
            COM_LDR_ZeroRefCount();
            m_4 = 0;
            ClearJoin();
            Clear();
            m_8 = 0;
            m_c = 0;
            GAM_1013c240(0, 1, 1, 0);
        }
        break;
    case 6:
        if (!m_14) {
            COM_CSM_Set(0);
            COM_LDR_Reinit(0, 0);
            SNDS_Music_StopAll();
            GAM_PLAY_LoadSavedGame(m_1c);
        }
        break;
    case 7:
        switch (m_14) {
        case 0x270f:
            GAM_LdrText("Releasing scene");
            m_254 = 0;
            Leave(3);
            ClearJoin();
            Clear();
            break;
        case 1:
            if (!m_8)
                g_1082df7c += dt;
            if (m_8 && m_c < 0.0f)
                Tick2();
            break;
        case 0:
            COM_CSM_Set(0);
            COM_LDR_Reinit(0, 0);
            SNDS_Music_StopAll();
            g_10826d80.Begin(m_268);
            m_14 = 1;
            break;
        }
        break;
    case 2:
        switch ((unsigned int)m_14) {
        case 0:
        case 2:
            COM_CSM_Set(0);
            SNDS_Music_StopAll();
            COM_LDR_Reinit(0, 0);
            if (m_18 < 0xf0000000) {
                SetQuickSavesNr(g_1080d608);
                ED_SCN_Init(g_106b4538[m_18].m_name, 1, 0);
                m_14 = 3;
            } else {
                m_35c = 0;
                switch (m_18) {
                case 0xf0000001:
                    ED_SCN_Init("Levels\\Train\\Train.sco", 1, 0);
                    m_14 = 3;
                    break;
                case 0xf0000002:
                    ED_SCN_Init("Levels\\Train\\Train_fire.sco", 1, 0);
                    m_14 = 3;
                    break;
                case 0xf0000003:
                    ED_SCN_Init("Levels\\Train\\Train_heavy.sco", 1, 0);
                    m_14 = 3;
                    break;
                case 0xf0000004:
                    ED_SCN_Init("Levels\\Train\\train_tictac.sco", 1, 0);
                    m_14 = 3;
                    break;
                default:
                    COM_message("Undefined tutorial");
                    m_14 = 3;
                    break;
                }
            }
            break;
        case 3:
            if (m_8 && m_c < 0.0f)
                Tick2();
            break;
        case 0x270f:
            GAM_LdrText("Releasing scene");
            m_254 = 0;
            if (m_18 < 0xf0000000)
                Leave(1);
            else
                Leave(6);
            ClearJoin();
            Clear();
            break;
        }
        break;
    case 9:
        switch (m_3c) {
        case 0x270f:
            GAM_LdrText("Releasing scene");
            m_254 = 0;
            Leave(0);
            ClearJoin();
            Clear();
            break;
        case 0:
            GAM_1016b320();
            m_3c = 1;
            break;
        }
        break;
    case 4:
        switch (m_3c) {
        case 0x270f:
            kind = m_s.m_34;
            goto closenet;
        case 0:
            COM_CSM_Set(1);
            COM_LDR_Reinit(0, 0);
            SNDS_Music_StopAll();
            if (!GNET_GAM_JoinEx(&m_s))
                COM_message("GNET_GAM_JoinEx() failed");
            m_3c = 1;
            break;
        }
        break;
    case 5:
        switch (m_228) {
        case 0x270f:
            kind = m_4c;
        closenet:
            GAM_LdrText("Closing network connection");
            GAM_1014c6d0(1);
            if (m_s.m_38) {
                m_254 = 0;
                Leave(7);
                ClearJoin();
            } else {
                m_254 = 0;
                if (kind == 4) {
                    Leave(5);
                    ClearJoin();
                } else {
                    Leave(4);
                    ResetJoin();
                }
            }
            Clear();
            break;
        case 1:
            if (m_23c > 0.0f) {
                if (m_240 > 0.0f) {
                    m_240 -= dt;
                    if (m_240 <= 0.0f)
                        GAM_101640e0();
                }
                m_23c -= dt;
                if (m_23c <= 0.0f)
                    GNET_SRV_LoadNextMap(m_24c, m_250);
                m_238 = 0;
            } else if (m_238) {
                GAM_ConLog("this->multi_restart");
                GAM_DedicatedMsg();
                m_238 = 0;
            }
            break;
        case 0:
            COM_CSM_Set(1);
            SNDS_Music_StopAll();
            COM_LDR_Reinit(0, 0);
            if (!GNET_GAM_CreateEx(m_40, m_60))
                COM_message("GNET_GAM_CreateEx() failed");
            m_228 = 1;
            break;
        }
        break;
    case 3:
        switch (m_20) {
        case 0x270f:
            GAM_LdrText("Releasing scene");
            m_254 = 0;
            Leave(0);
            ClearJoin();
            Clear();
            break;
        case 1:
            if (m_8 && m_c < 0.0f) {
                switch (m_8) {
                case 1:
                    if (g_10777858 == 2)
                        g_10777d28.Tick2();
                    else
                        COM_message("Camp1 Game release when not in game: %d", g_10777858);
                    break;
                case 2:
                case 3:
                    if (g_10777858 == 2) {
                        unsigned int e = g_106b4538[m_18].m_exp;
                        if (g_1082ba9c < e) {
                            g_1082ba9c = e;
                            g_10826d80.Save();
                        }
                        m_18++;
                        if (m_18 < g_106ae1f4) {
                            m_20 = 0;
                        } else {
                            GAM_1013c240(0, 0, 0, 0);
                            m_20 = 0x270f;
                            PostQuitMessage(0);
                        }
                    } else {
                        COM_message("Camp23 Game release when not in game: %d", g_10777858);
                    }
                    break;
                case 4: {
                    unsigned int e = g_106b4538[m_18].m_exp;
                    if (g_1082ba9c < e) {
                        g_1082ba9c = e;
                        g_10826d80.Save();
                    }
                    Credits();
                    break;
                }
                }
            }
            break;
        case 0: {
            COM_CSM_Set(0);
            SNDS_Music_StopAll();
            SetQuickSavesNr(g_1080d608);
            s_GAM_level *l = &g_106b4538[m_18];
            COM_LDR_Reinit(l->m_exp, l->m_50);
            ED_SCN_Init(g_106b4538[m_18].m_name, 1, 0);
            m_20 = 1;
            break;
        }
        }
        break;
    }

    switch (m_22c) {
    case 1:
        ED_SCN_Init("levels\\C_bunkr_2\\bunkr2.sco", 0, 0);
        GAM_OpenVoteMenu2();
        g_107790f8.Init(g_10209f80, g_107782c0);
        g_10779260 = 1;
        GAM_100dd1a0(&g_10779260, &g_10777728, m_230);
        m_22c = 2;
        break;
    case 2:
        g_107790f8.Update(dt);
        return 0;
    }
    return 0;
}

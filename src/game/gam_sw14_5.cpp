// Swarm 14, part 5: sound debug text, trigger description copy, game shutdown.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_NOD;
struct s_COL_obj;
extern HANDLE g_1077774c;

// ---- sound debug text
struct s_SNDS_DebugInfo {
    int m_0, m_4, m_8, m_c, m_10, m_14, _18[3], m_24, m_28, m_2c;
    int m_30[10];
    unsigned int m_58;
    int _5c[2];
};
struct s_SNDS_PlayerDebugInfo { int m_0, m_4, m_8, m_c, m_10; };
__declspec(dllimport) void SNDS_Debug_GetInfo(s_SNDS_DebugInfo *i, int a);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long id);
__declspec(dllimport) void SNDS_Debug_GetPlayerInfo(unsigned long p, s_SNDS_PlayerDebugInfo *i, int a);
class c_GAM_iface14b {
public:
#define V8(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); \
    virtual void a##4(); virtual void a##5(); virtual void a##6(); virtual void a##7();
    V8(a) V8(b) V8(c) V8(d) V8(e) V8(f) V8(g)
    virtual void h0(); virtual void h1(); virtual void h2();
    virtual unsigned long GetLineH(int font);       // +0xec
    virtual void h4(); virtual void h5(); virtual void h6();
    virtual void __cdecl Print(float x, float y, int font, float sx, float sy, int col, char *fmt, ...); // +0xfc
};
extern c_GAM_iface14b *g_1077748c;
extern float g_107774b8, g_10778f54;
extern int g_10778f4c, g_10778f50;
inline void GAM_DbgNextLine() { g_107774b8 += g_1077748c->GetLineH(g_10778f4c) * g_10778f54; }
inline int GAM_SndVolume(int id, s_SNDS_PlayerDebugInfo *i)
{
    SNDS_Debug_GetPlayerInfo(COM_SndExt_GetPlayer(id), i, 0);
    return i->m_10;
}

// FUNCTION: GAME 0x1012a7b0
void GAM_DbgSound()
{
    s_SNDS_DebugInfo info;
    s_SNDS_PlayerDebugInfo pl;
    SNDS_Debug_GetInfo(&info, 0);
    int n = GAM_SndVolume(5, &pl);
    int h = GAM_SndVolume(2, &pl);
    int s = GAM_SndVolume(1, &pl);
    int g = GAM_SndVolume(0, &pl);
    g_1077748c->Print(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, "Game channels: %d/%d", info.m_10 - info.m_14, info.m_10);
    GAM_DbgNextLine();
    g_1077748c->Print(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, "Soundcard channels: %d/%d  %d/%d  %d",
                      info.m_0, info.m_4, info.m_8, info.m_c, info.m_2c);
    GAM_DbgNextLine();
    g_1077748c->Print(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, "Database: %d/%d  %dkb",
                      info.m_24, info.m_28, info.m_58 >> 10);
    GAM_DbgNextLine();
    g_1077748c->Print(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, "Player volume: G-%d  N-%d  H-%d  S-%d", g, n, h, s);
    GAM_DbgNextLine();
    if (pl.m_0 || pl.m_4) {
        g_1077748c->Print(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, "Player: Alarm: %d  Silent = %d", pl.m_0, pl.m_4);
        GAM_DbgNextLine();
    }
    for (int i = 0; i < 10; i++) {
        g_1077748c->Print(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, "ID: %d", info.m_30[i]);
        GAM_DbgNextLine();
    }
}

// ---- description copy
struct s_GAM_desc14 {
    char *m_s[5];
    int m_14, m_18, m_1c, m_20, m_24, m_28, m_2c, m_30, m_34, m_38, m_3c, m_40, m_44, m_48, m_4c, m_50;
};
#define FREESTR(i) if (d->m_s[i]) { HeapFree(g_1077774c, 0, d->m_s[i]); d->m_s[i] = NULL; }
#define COPYSTR(i, UNDO) \
    if (s->m_s[i]) { \
        d->m_s[i] = (char *)HeapAlloc(g_1077774c, 0, strlen(s->m_s[i]) + 1); \
        if (!d->m_s[i]) { \
            UNDO \
            HeapFree(g_1077774c, 0, d); \
            return NULL; \
        } \
        strcpy(d->m_s[i], s->m_s[i]); \
    } else \
        d->m_s[i] = NULL;

// FUNCTION: GAME 0x100976c0
s_GAM_desc14 *GAM_DescCopy(s_GAM_desc14 *s)
{
    s_GAM_desc14 *d = (s_GAM_desc14 *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_desc14));
    if (!d)
        return NULL;
    COPYSTR(0, ;)
    COPYSTR(1, FREESTR(0))
    COPYSTR(2, FREESTR(1) FREESTR(0))
    COPYSTR(3, FREESTR(2) FREESTR(1) FREESTR(0))
    COPYSTR(4, FREESTR(3) FREESTR(2) FREESTR(1) FREESTR(0))
    d->m_14 = s->m_14;
    d->m_18 = s->m_18;
    d->m_1c = s->m_1c;
    d->m_20 = s->m_20;
    d->m_24 = s->m_24;
    d->m_28 = s->m_28;
    d->m_2c = s->m_2c;
    d->m_30 = s->m_30;
    d->m_34 = s->m_34;
    d->m_38 = s->m_38;
    d->m_3c = s->m_3c;
    d->m_40 = s->m_40;
    d->m_44 = s->m_44;
    d->m_48 = 0;
    d->m_4c = 0;
    d->m_50 = s->m_50;
    return d;
}

// ---- shutdown
__declspec(dllimport) void CNS_Release();
__declspec(dllimport) void PHS_RenderRelease();
__declspec(dllimport) void COM_SDWO_Release();
__declspec(dllimport) void COM_BURN_Release();
__declspec(dllimport) void COM_SndExt_ReleasePlayers();
__declspec(dllimport) void SKE_Release();
__declspec(dllimport) void COL_Release();
__declspec(dllimport) void WAT_Release();
__declspec(dllimport) void COM_ColMat_Release();
__declspec(dllimport) void BES_CAM_Release();
__declspec(dllimport) void BES_REN_Release();
__declspec(dllimport) void COM_FLR_TypesRelease();
__declspec(dllimport) void UTXT_Release();
__declspec(dllimport) void XBES_Release();
__declspec(dllimport) void COM_CSM_Release();
__declspec(dllimport) void COM_DebugerRelease();
__declspec(dllimport) void OSI_Release();
__declspec(dllimport) int COM_SPO_Release();
__declspec(dllimport) void LG(unsigned long a, char *fmt, ...);
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) int PTC_Release(int a);
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *n);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void COL_OBJ_Release(s_COL_obj *o);
struct s_GAM_d4c { int _00[2]; void *m_8; int _0c[3]; };
struct s_GAM_188 { int _00[6]; s_COL_obj *m_18, *m_1c; int _20[2]; };
extern s_GAM_d4c g_10777d4c;
extern s_GAM_188 g_10778188;
extern s_NOD *g_10778158;
void GAM_100e64c0(); // 0x100e64c0
void GAM_1013beb0(int, int); // 0x1013beb0
class c_GAM_10776d20 { public: void Release(); }; // 0x10127610
extern c_GAM_10776d20 g_10776d20;
class c_GAM_107943c8 { public: void Release(); }; // 0x1014a840
extern c_GAM_107943c8 g_107943c8;
class c_GAM_107793a0 { public: void Release(); }; // 0x101414d0
extern c_GAM_107793a0 g_107793a0;
void GAM_100dcee0(int); // 0x100dcee0
class c_GAM_10826d80 { public: void Release(); }; // 0x101d1fc0
extern c_GAM_10826d80 g_10826d80;
class c_GAM_106c2e10 { public: void Release(); }; // 0x100daab0
extern c_GAM_106c2e10 g_106c2e10;
void GAM_101b6730(); // 0x101b6730
class c_GAM_1071d7e8 { public: void Release(); int m_0, _04[3], m_10; }; // 0x1011b9d0
extern c_GAM_1071d7e8 g_1071d7e8;
class c_GAM_10803618 { public: void Release(); }; // 0x101ac200
extern c_GAM_10803618 g_10803618;
void GAM_100cf1e0(); // 0x100cf1e0
void GAM_100ce550(); // 0x100ce550
void GAM_101b42d0(); // 0x101b42d0
void GAM_101c1de0(); // 0x101c1de0
void GAM_1013e750(); // 0x1013e750
void GAM_101b1610(); // 0x101b1610
void GAM_1008a7b0(); // 0x1008a7b0
class c_GAM_10777d28 { public: void Release(); }; // 0x10136420
extern c_GAM_10777d28 g_10777d28;
void GAM_1004d860(int); // 0x1004d860
void GAM_1014c6d0(int); // 0x1014c6d0
void GAM_101ae6f0(); // 0x101ae6f0
class c_GAM_1080c540 { public: void Release(); }; // 0x101b6d40
extern c_GAM_1080c540 g_1080c540;
void GAM_101912e0(); // 0x101912e0
void GAM_10003180(); // 0x10003180
void GAM_10112870(); // 0x10112870
void GAM_1018e870(int); // 0x1018e870
void GAM_101c5060(); // 0x101c5060
void GAM_100c8e50(int); // 0x100c8e50
void GAM_101ce1c0(); // 0x101ce1c0
class c_GAM_10225408 { public: void Release(); }; // 0x10036ad0
extern c_GAM_10225408 g_10225408;
void GAM_100e4390(); // 0x100e4390
void GAM_10023e60(); // 0x10023e60

// FUNCTION: GAME 0x1012a0f0
int GAM_ReleaseAll()
{
    LG(13, "GAM_Release()");
    COM_INFW_SetText("GAM_Release()");
    LG(13, "GG_CloseMenu()");
    GAM_100e64c0();
    LG(13, "GAM_ReleaseAfterLevel()");
    GAM_1013beb0(1, 1);
    g_10776d20.Release();
    g_107943c8.Release();
    g_107793a0.Release();
    CNS_Release();
    GAM_100dcee0(1);
    g_10826d80.Release();
    PHS_RenderRelease();
    COM_SDWO_Release();
    g_106c2e10.Release();
    GAM_101b6730();
    g_1071d7e8.m_10 = 0;
    g_1071d7e8.m_0 = 0;
    g_1071d7e8.Release();
    g_10803618.Release();
    GAM_100cf1e0();
    GAM_100ce550();
    GAM_101b42d0();
    LG(13, "GAM_SPCH_Release()");
    GAM_101c1de0();
    LG(13, "GAM_BARANIM_Release()");
    GAM_1013e750();
    GAM_101b1610();
    LG(13, "COM_BURN_Release()");
    COM_BURN_Release();
    LG(13, "ED_BES_PHS_backup_Release()");
    GAM_1008a7b0();
    LG(13, "GAM_Status.Release()");
    if (g_10777d4c.m_8) {
        HeapFree(g_1077774c, 0, g_10777d4c.m_8);
        g_10777d4c.m_8 = NULL;
    }
    memset(&g_10777d4c, 0, sizeof(g_10777d4c));
    g_10777d28.Release();
    LG(13, "ED_Release()");
    GAM_1004d860(1);
    LG(13, "GNET_Release()");
    GAM_1014c6d0(1);
    LG(13, "GAM_FPV_Release()");
    GAM_101ae6f0();
    COM_SndExt_ReleasePlayers();
    LG(13, "GAM_UC_Release()");
    LG(13, "GAM_PLANM_Release()");
    g_1080c540.Release();
    GAM_101912e0();
    LG(13, "GAM_GFX_IMLs_Release()");
    GAM_10003180();
    LG(13, "GAM_HUD_Release()");
    GAM_10112870();
    LG(13, "GAM_PL_CAM_Release()");
    COL_OBJ_Release(g_10778188.m_18);
    COL_OBJ_Release(g_10778188.m_1c);
    memset(&g_10778188, 0, sizeof(g_10778188));
    LG(13, "GAM_PLS_Release()");
    GAM_1018e870(1);
    LG(13, "GAM_WEAP_Release()");
    GAM_101c5060();
    LG(13, "GAM_PLAY_Release()");
    GAM_100c8e50(1);
    LG(13, "SKE_Release()");
    SKE_Release();
    LG(13, "COL_Release()");
    COL_Release();
    WAT_Release();
    LG(13, "GAM_DropTex_Release()");
    GAM_101ce1c0();
    LG(13, "COM_ColMat_Release()");
    COM_ColMat_Release();
    LG(13, "BES_CAM_Release()");
    BES_CAM_Release();
    LG(13, "BES_REN_Release()");
    BES_REN_Release();
    COM_FLR_TypesRelease();
    LG(13, "PTC_Release()");
    if (!PTC_Release(1))
        return 0;
    UTXT_Release();
    LG(13, "Release scene");
    if (g_10778158) {
        XBES_Remove_Scene(g_10778158);
        BES_ReleaseNOD(g_10778158);
        g_10778158 = NULL;
    }
    LG(13, "Release scene end");
    XBES_Release();
    COM_CSM_Release();
    COM_DebugerRelease();
    OSI_Release();
    COM_SPO_Release();
    g_10225408.Release();
    LG(13, "GG_Exit()");
    GAM_100e4390();
    LG(13, "W_Exit()");
    GAM_10023e60();
    LG(13, "GAM_Release() end");
    return 1;
}

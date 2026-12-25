// Reads a saved game: a list of blocks (id, length, data).
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;
struct s_NOD;
extern HANDLE g_1077774c;
#define GALLOC(n) HeapAlloc(g_1077774c, 0, n)

__declspec(dllimport) void LG(ulong lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(ulong a, ulong b);
__declspec(dllimport) void COM_SndExt_PlayerFade_All(float vol, float time);
__declspec(dllimport) void COM_SndExt_Load(char *buf, ulong &pos);
__declspec(dllimport) void COM_CARS_Load(char *buf, ulong &pos);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, ulong fl);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) ulong BF_FileRead(void *f, void *buf, ulong len);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) s_NOD *BES_GetNod(s_NOD *n, char *name);
__declspec(dllimport) s_NOD *BES_FindSubEntity(s_NOD *n, unsigned __int64 id);
__declspec(dllimport) void GAM_SAV_Get(void *p, char *buf, ulong &pos, ulong n);

class c_Vector3 { public: c_Vector3() {} float x, y, z; };
class c_GAM_cam {
public:
    void SetMode(int m);                            // 0x10128c80
    int _00[3];
    int m_c;
    int _10[5];
    int m_24;
};
class c_GAM_LevelScript { public: void Load(char *buf, ulong &pos); };  // 0x100d0c30
class c_GAM_wpGraph { public: void Load(char *buf, ulong &pos); };      // 0x100c9620
struct s_GAM_sav7 { void Get(char *buf, ulong &pos); };                 // 0x1016ea60
struct s_GAM_eqpAtt { void Load(char *buf, unsigned int *pos); };       // 0x100ce360
class c_GAM_saveObj { public: void Load(char *buf, ulong &pos); };      // 0x10136560
class c_GAM_ldObj { public: void Load(char *buf, ulong &pos); };        // 0x100d0ab0
struct s_GAM_sav50 { void Load(char *buf, ulong &pos); };               // 0x100d0320
struct s_GAM_sav8 { void Get(char *buf, ulong &pos); };                 // 0x101c2930
struct s_SAV_1011e7b0 { void Get(char *buf, ulong &pos); };             // 0x1011e7b0
class c_SC_lightState { public: void Load(char *buf, ulong &pos); };    // 0x100dc530
struct s_SC_save { void Get(char *buf, ulong &pos); };                  // 0x100d2d90
struct s_SC_save2 { void Get(char *buf, ulong &pos); };                 // 0x100d2fa0
struct s_SC_save3 { void Get(char *buf, ulong &pos); };                 // 0x100d33c0
class c_GAM_stats {
public:
    void SetData(void *src, unsigned int n);        // 0x10157ce0
    void Load(char *buf, ulong &pos);               // 0x10158b30
};
class c_GAM_PlScript83 {
public:
    void Load(char *buf, ulong &pos);               // 0x101aafa0
    int _00[6];
    c_GAM_stats *m_18;
    int _1c[0x22];
};
class c_tweap {
public:
    void ChangeFpvModel(char *name);                // 0x101c5790
    int _00[3];
    char m_c[4];                                    // name of the map
};
struct s_ED_slot { char *m_0; void *m_4; s_NOD *m_8; };

extern char g_1080d488[256];                        // loaded scene
extern s_NOD *g_1022fc90;
extern s_ED_slot **g_1022fc94;
extern char g_1080d5e0[];
extern c_GAM_cam g_10778120;
extern c_Vector3 g_10778178;                        // camera position
extern float g_107781bc, g_10777648;
extern int g_106ad6c8;
extern c_GAM_LevelScript g_106ad4b8;
extern c_GAM_wpGraph g_106adef0;
extern s_GAM_sav7 g_108029e8;
extern c_GAM_PlScript83 *g_10802e18[];
extern int g_1080d588;                              // scripts read so far
extern unsigned int g_1080d454;                     // number of scripts
extern s_GAM_eqpAtt g_106b4508;
extern c_GAM_saveObj g_10777d28;
extern c_GAM_ldObj g_106c1930;
extern s_GAM_sav50 g_10777650;
extern c_tweap *g_1083010c;
extern char g_1082f940[0x14];
extern int g_1072341c;
extern char g_107632f0[0x78];
extern char g_1082df44[0x20];
extern s_GAM_sav8 g_108125f0;
extern s_SAV_1011e7b0 g_10770e58;
extern c_SC_lightState g_10718a60;
extern char g_106b45b0[0x54];
extern s_SC_save g_106b0320;
extern s_SC_save2 g_106b4570;
extern s_SC_save3 g_106b4540;
extern float g_10779138, g_1077913c, g_10779140;
extern int g_10777fd4;
extern void *g_1080d458;                            // current player

int ED_SCN_Init(char *name, int game, int load);    // 0x10079bc0
void GAM_1013c980();                                // 0x1013c980
void GAM_Speech_Load(char *buf, ulong &pos);        // 0x10118830
void ED_ReplaceNodObj(s_NOD *n, s_NOD *o, int keep); // 0x1008be50
void GNET_CLN_NDO_StatusSingle(char *msg);          // 0x1015a670
void GAM_LoadObjects(char *p);                      // 0x101b7520
void GAM_SAV_EntScriptsLoad(char *buf, ulong &pos); // 0x101b88b0
void GAM_LoadMapFpv();                              // 0x101d5120
void GAM_PLB_Load(char *buf, ulong &pos);           // 0x100da6b0
void GAM_100d1450(char *buf, ulong &pos);           // 0x100d1450
void GAM_1011df50(char *buf, ulong &pos);           // 0x1011df50
void GAM_LoadScriptState(char *buf, ulong &pos);    // 0x10125f00
void GAM_Tracks_Load(char *buf, ulong &pos);        // 0x101cddc0
void GAM_Claymores_Load(char *buf, ulong &pos);     // 0x101d45f0
void GAM_PL_TimeTick(float dt, int a);              // 0x1018f050
void GAM_1015fd00(float dt);                        // 0x1015fd00

inline void GAM_SAV_MapFpvBesName_Load(char *buf, ulong &pos)
{
    ulong n;
    GAM_SAV_Get(&n, buf, pos, 4);
    if (n) {
        if (g_1083010c)
            g_1083010c->ChangeFpvModel(buf + pos);
        else
            COM_message("GAM_SAV_MapFpvBesName_Load(): map not defined");
        pos += n;
    } else if (g_1083010c) {
        char s[256];
        sprintf(s, "%s\\%s\\%s_fpv.bes", "G\\Weapons", g_1083010c->m_c, g_1083010c->m_c);
        g_1083010c->ChangeFpvModel(s);
    }
    GAM_LoadMapFpv();
}

// FUNCTION: GAME 0x101b7e50
int GAM_SAV_Load(char *name)
{
    ulong pos;
    ulong size, next, len;
    int i, id;

    COM_EXCP_SetProc(0, 0x26a6ac54);
    COM_SndExt_PlayerFade_All(0.0f, 0.05f);
    if (!BF_FileExist(name))
        return 0;
    void *f = BF_FileOpen(name, 0);
    size = (ulong)BF_FileSize(f);
    char *buf = (char *)GALLOC(size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    if (((int *)buf)[1] != 0x20) {
        COM_message("GAM_SAV_Load(), obsolete save version");
        if (buf)
            HeapFree(g_1077774c, 0, buf);
        return 0;
    }
    pos = *(int *)buf + 0x2ee00;                    // behind the picture
    LG(3, "Reading GameSave: %s", name);
    LG(3, "datasize: %d", size);
    while (pos < size) {
        len = *(ulong *)(buf + pos + 4);
        next = pos + len;
        LG(3, "psg block: %d", *(int *)(buf + pos));
        switch (*(int *)(buf + pos)) {
        case 1: {
            char scene[256];
            memcpy(scene, buf + pos + 8, len - 8);
            scene[len - 8] = 0;
            pos += len;
            if (COM_TXT_strings_same(scene, g_1080d488))
                GAM_1013c980();
            else {
                strcpy(g_1080d488, scene);
                ED_SCN_Init(g_1080d488, 1, 1);
            }
            BES_GetNod(g_1022fc90, "#25");
            BES_GetNod(g_1022fc90, "#1");
            break;
        }
        case 7:
            memcpy(g_1080d5e0, buf + pos + 12, *(ulong *)(buf + pos + 8));
            pos += len;
            break;
        case 8:
            pos += 8;
            g_10778120.SetMode(*(int *)(buf + pos));
            pos += 4;
            g_10778120.m_c = *(int *)(buf + pos);
            pos += 4;
            GAM_SAV_Get(&g_10778178, buf, pos, 12);
            GAM_SAV_Get(&g_107781bc, buf, pos, 4);
            GAM_SAV_Get(&g_10777648, buf, pos, 4);
            GAM_SAV_Get(&g_106ad6c8, buf, pos, 4);
            g_10778120.m_24 = 0;
            break;
        case 3:
            pos += 8;
            g_106ad4b8.Load(buf, pos);
            break;
        case 2:
            pos += 8;
            g_106adef0.Load(buf, pos);
            break;
        case 10:
            pos += 8;
            g_108029e8.Get(buf, pos);
            break;
        case 9:
            pos += 8;
            GAM_Speech_Load(buf, pos);
            break;
        case 4: {
            int n = *(int *)(buf + pos + 8);
            if (n > 0x200)
                COM_message("GAM_SAV_BL_PLSCRIPTS: out of limit");
            pos += len;
            g_1080d588 = 0;
            for (i = 0; i < n; i++) {
                g_10802e18[i] = (c_GAM_PlScript83 *)GALLOC(sizeof(c_GAM_PlScript83));
                memset(g_10802e18[i], 0, sizeof(c_GAM_PlScript83));
            }
            g_1080d454 = n;
            break;
        }
        case 5:
            pos += 8;
            g_10802e18[g_1080d588]->Load(buf, pos);
            g_1080d588++;
            break;
        case 6:
            g_10802e18[g_1080d588 - 1]->m_18->SetData(buf + pos + 8, len - 8);
            pos += len;
            break;
        case 21:
            pos += 8;
            g_10802e18[g_1080d588 - 1]->m_18->Load(buf, pos);
            break;
        case 37:                                    // objects moved to another node
            pos += 8;
            GAM_SAV_Get(&id, buf, pos, 4);
            while (id != -1) {
                unsigned __int64 a, b;
                GAM_SAV_Get(&a, buf, pos, 8);
                GAM_SAV_Get(&b, buf, pos, 8);
                s_ED_slot *s = g_1022fc94[id];
                if (s) {
                    s_NOD *na = BES_FindSubEntity(s->m_8, a);
                    s_NOD *nb = BES_FindSubEntity(s->m_8, b);
                    if (na)
                        ED_ReplaceNodObj(na, nb, 1);
                }
                GAM_SAV_Get(&id, buf, pos, 4);
            }
            break;
        case 11:
            GNET_CLN_NDO_StatusSingle(buf + pos + 8);
            pos += len;
            break;
        case 13:
            GAM_LoadObjects(buf + pos + 8);
            pos += len;
            break;
        case 12:
            pos += 8;
            g_106b4508.Load(buf, (unsigned int *)&pos);
            break;
        case 14:
            pos += 8;
            g_10777d28.Load(buf, pos);
            break;
        case 15:
            pos += 8;
            g_106c1930.Load(buf, pos);
            break;
        case 16:
            pos += 8;
            g_10777650.Load(buf, pos);
            break;
        case 17:
            pos += 8;
            COM_CARS_Load(buf, pos);
            break;
        case 18:
            pos += 8;
            GAM_SAV_EntScriptsLoad(buf, pos);
            break;
        case 19:                                    // model of the map in the hand
            pos += 8;
            GAM_SAV_MapFpvBesName_Load(buf, pos);
            break;
        case 20:
            pos += 8;
            GAM_PLB_Load(buf, pos);
            break;
        case 22:
            pos += 8;
            GAM_SAV_Get(g_1082f940, buf, pos, 0x14);
            break;
        case 23:
            pos += 8;
            GAM_SAV_Get(&g_1072341c, buf, pos, 4);
            GAM_SAV_Get(g_107632f0, buf, pos, 0x78);
            break;
        case 24:
            pos += 8;
            GAM_SAV_Get(g_1082df44, buf, pos, 0x20);
            break;
        case 25:
            pos += 8;
            GAM_100d1450(buf, pos);
            break;
        case 26:
            pos += 8;
            g_108125f0.Get(buf, pos);
            break;
        case 27:
            pos += 8;
            GAM_1011df50(buf, pos);
            g_10770e58.Get(buf, pos);
            GAM_LoadScriptState(buf, pos);
            break;
        case 28:
            pos += 8;
            COM_SndExt_Load(buf, pos);
            break;
        case 29:
            pos += 8;
            g_10718a60.Load(buf, pos);
            break;
        case 30:
            pos += 8;
            GAM_SAV_Get(g_106b45b0, buf, pos, 0x54);
            break;
        case 31:
            pos += 8;
            g_106b0320.Get(buf, pos);
            break;
        case 32:
            pos += 8;
            g_106b4570.Get(buf, pos);
            break;
        case 33:
            pos += 8;
            GAM_Tracks_Load(buf, pos);
            break;
        case 34:
            pos += 8;
            GAM_Claymores_Load(buf, pos);
            break;
        case 35:
            pos += 8;
            g_106b4540.Get(buf, pos);
            break;
        case 36:
            pos += 8;
            GAM_SAV_Get(&g_10779138, buf, pos, 4);
            GAM_SAV_Get(&g_1077913c, buf, pos, 4);
            GAM_SAV_Get(&g_10779140, buf, pos, 4);
            break;
        default:
            LG(2, "GAM_SAV_Load, unknown block: %d", *(int *)(buf + pos));
            pos += len;
            break;
        }
        if (next != pos) {
            LG(0, "GAM_SAV_Load error : next_ptr!=ptr  [ %d != %d ]", next, pos);
            COM_message("GAM_SAV_Load error : next_ptr!=ptr  [ %d != %d ]", next, pos);
            if (buf)
                HeapFree(g_1077774c, 0, buf);
            return 0;
        }
    }
    LG(3, "GameSave reading done  [ %d / %d]", pos, size);
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    i = 0;
    g_10777fd4 = 1;
    do {                                            // until the player exists
        GAM_PL_TimeTick(0.0f, 0);
        GAM_1015fd00(0.0f);
        i++;
    } while (!g_1080d458 && i < 200);
    g_10777fd4 = 0;
    return 1;
}

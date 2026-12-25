// Scene start: camera scenes (.bes), scene initialisation, info block at the end of an .sco file.
#include <windows.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 { public: c_Vector3() {} float x, y, z; };
struct s_NOD;
struct I3D_CameraProp {
    c_Vector3 m_pos;
    float m_fov;                                    // +0x0c
    float m_near, m_far, m_18, m_1c, m_20;
    c_Vector3 m_dir;                                // +0x24
    c_Vector3 m_up;                                 // +0x30
    void *m_water;                                  // +0x3c
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long flags, void *p);
__declspec(dllimport) unsigned long XBES_Add_Scene(s_NOD *n);
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *n);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void BES_CAM_Init();
__declspec(dllimport) unsigned long BES_CAM_GetNumber();
__declspec(dllimport) void BES_CAM_Sort();
__declspec(dllimport) char *BES_CAM_GetName(unsigned long i);
__declspec(dllimport) void BES_CAM_SetI3D_cam(unsigned long i, I3D_CameraProp *c);
__declspec(dllimport) void COL_Init();
__declspec(dllimport) void WAT_Init();
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_fpu_set();
__declspec(dllimport) void COM_SndExt_ResetPlayers();

#define VF(n) virtual void V##n();
class c_GAM_drv7 {
public:
    VF(0) VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10) VF(11) VF(12) VF(13) VF(14) VF(15)
    VF(16) VF(17) VF(18) VF(19) VF(20) VF(21) VF(22) VF(23)
    virtual HWND GetWnd();                          // +0x60
};
extern c_GAM_drv7 *g_1077748c;
extern s_NOD *g_10778158;                           // scene with the cameras
extern c_Vector3 g_10778178;                        // camera position
extern float g_10778fa0;                            // field of view in degrees at zoom 1
extern int g_10777858;                              // 1 editor, 2 game

inline HMENU CAM_GetMenu()
{
    HMENU m = GetMenu(g_1077748c->GetWnd());
    if (m) {
        m = GetSubMenu(m, 2);
        m = GetSubMenu(m, 0);
    }
    return m;
}
inline void CAM_ClearMenu()
{
    HMENU m = CAM_GetMenu();
    if (m)
        while (DeleteMenu(m, 1, MF_BYPOSITION))
            ;
}
inline void CAM_AddMenu(unsigned int i, char *name)
{
    char key[2];
    char text[100];
    MENUITEMINFO mi;
    key[0] = (char)('b' + i);
    key[1] = 0;
    sprintf(text, "&%s %s", key, name);
    memset(&mi, 0, sizeof(mi));
    mi.cbSize = sizeof(mi);
    mi.fMask = MIIM_STATE | MIIM_ID | MIIM_TYPE | MIIM_DATA | MIIM_CHECKMARKS;
    mi.fType = MFT_STRING;
    mi.wID = i + 0x9c4a;
    mi.dwTypeData = text;
    mi.cch = 100;
    InsertMenuItem(CAM_GetMenu(), 100, TRUE, &mi);
    DrawMenuBar(g_1077748c->GetWnd());
}
inline void CAM_FillMenu()
{
    unsigned int n = BES_CAM_GetNumber();
    for (unsigned int i = 0; i < n; i++)
        CAM_AddMenu(i, BES_CAM_GetName(i));
}
inline void GAM_SetUserCamera(unsigned int i)
{
    if (i >= BES_CAM_GetNumber())
        COM_message("GAM_SetUserCamera() failed %d / %d", i, BES_CAM_GetNumber());
    else {
        I3D_CameraProp c;
        BES_CAM_SetI3D_cam(i, &c);
        g_10778178 = c.m_pos;
        g_10778fa0 = (c.m_fov * 57.2957795f);
        OSI_Set("Camera set : %s", BES_CAM_GetName(i));
    }
}
// FUNCTION: GAME 0x10137f20
int GAM_LoadScene(char *name)
{
    if (g_10778158) {
        XBES_Remove_Scene(g_10778158);
        BES_ReleaseNOD(g_10778158);
    }
    BES_CAM_Init();
    COL_Init();
    WAT_Init();
    g_10778158 = BES_Load(name, 4, 0);
    if (g_10778158) {
        XBES_Add_Scene(g_10778158);
        if (BES_CAM_GetNumber() > 0) {
            BES_CAM_Sort();
            CAM_ClearMenu();
            CAM_FillMenu();
            GAM_SetUserCamera(0);
        }
        return 1;
    }
    COM_INFW_Release();
    return 0;
}

// FUNCTION: GAME 0x10138160
void GAM_TryToLoadScene(char *name)
{
    if (g_10778158) {
        COM_message("GAM_TryToLoadScene() failed 001");
        return;
    }
    if (BF_FileExist(name))
        GAM_LoadScene(name);
}

int ED_SCN_Open(char *name);                        // 0x10065850
void GAM_1013bd30();                                // 0x1013bd30
void GAM_ChangeEditor_Game(int force, int game, int phys, int load); // 0x1013c240

// FUNCTION: GAME 0x10079bc0
int ED_SCN_Init(char *name, int game, int load)
{
    COM_EXCP_SetProc(0, 0xde2b1);
    COM_fpu_set();
    COM_SndExt_ResetPlayers();
    COM_EXCP_SetProc(0, 0xde2b2);
    if (g_10777858 == 2 && game)
        GAM_ChangeEditor_Game(1, 1, 1, 0);
    COM_EXCP_SetProc(0, 0xde2b3);
    if (!ED_SCN_Open(name))
        return 0;
    COM_EXCP_SetProc(0, 0xde2b4);
    COM_EXCP_SetProc(0, 0xde2b6);
    GAM_1013bd30();
    COM_EXCP_SetProc(0, 0xde2b7);
    g_10777858 = 1;
    GAM_ChangeEditor_Game(1, game, 1, load);
    COM_EXCP_SetProc(0, 0xde2b8);
    return 1;
}

struct s_GAM_SCO_OPEN_info {
    HBITMAP m_0;                                    // preview picture
    SYSTEMTIME m_4;
    SYSTEMTIME m_14;
    char m_24[0x400];
    char m_424[0x400];
    int m_824[11];
    char m_850[0x400];
    char m_c50[0x400];
};
struct s_SCO_infoHdr {                              // last 0x70 bytes of the file
    int m_magic;
    int m_w, m_h;
    unsigned int m_bmpSize;
    long m_bmpPos;
    FILETIME m_14, m_1c;
    unsigned int m_24;
    long m_28;
    unsigned int m_2c;
    long m_30;
    int m_34[11];
    int m_60;
    long m_64;
    unsigned int m_68;
    long m_6c;
};

// FUNCTION: GAME 0x10080f20
int GAM_SCO_OPEN_ReadInfo(char *name, s_GAM_SCO_OPEN_info *info)
{
    int res = 0;
    FILE *f = fopen(name, "rb");
    if (f) {
        s_SCO_infoHdr h;
        fseek(f, 0, SEEK_END);
        long n = ftell(f);
        fseek(f, n - 0x70, SEEK_SET);
        fread(&h, sizeof(h), 1, f);
        if (h.m_magic == 0xabcc) {
            void *bits;
            BITMAPINFO bi;
            HDC dc = CreateCompatibleDC(0);
            memset(&bi, 0, sizeof(bi));
            bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bi.bmiHeader.biWidth = h.m_w;
            bi.bmiHeader.biHeight = h.m_h;
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 24;
            bi.bmiHeader.biCompression = BI_RGB;
            info->m_0 = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, 0, 0);
            DeleteDC(dc);
            fseek(f, h.m_bmpPos, SEEK_SET);
            fread(bits, h.m_bmpSize, 1, f);
            FileTimeToSystemTime(&h.m_14, &info->m_4);
            FileTimeToSystemTime(&h.m_1c, &info->m_14);
            fseek(f, h.m_28, SEEK_SET);
            fread(info->m_24, h.m_24, 1, f);
            fseek(f, h.m_30, SEEK_SET);
            fread(info->m_424, h.m_2c, 1, f);
            info->m_824[0] = h.m_34[0];
            info->m_824[1] = h.m_34[1];
            info->m_824[2] = h.m_34[2];
            info->m_824[3] = h.m_34[3];
            info->m_824[4] = h.m_34[4];
            info->m_824[5] = h.m_34[5];
            info->m_824[6] = h.m_34[6];
            info->m_824[7] = h.m_34[7];
            info->m_824[8] = h.m_34[8];
            info->m_824[9] = h.m_34[9];
            info->m_824[10] = h.m_34[10];
            fseek(f, h.m_64, SEEK_SET);
            if (h.m_60 >= 0x400)
                h.m_60 = 0x3ff;
            fread(info->m_850, h.m_60, 1, f);
            info->m_850[0x3ff] = 0;
            fseek(f, h.m_6c, SEEK_SET);
            fread(info->m_c50, h.m_68, 1, f);
            res = 1;
        }
        fclose(f);
    }
    return res;
}

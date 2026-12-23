// Window layouts, server browser settings, sound script loader, fauna and sound area dialogs, key speed.
#include <windows.h>
#include <math.h>
#include <string.h>

__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) int SCR_DeleteScript(int h);
__declspec(dllimport) int SCR_LoadScript(char *name);
__declspec(dllimport) int SCR_MakeException(int h, unsigned int a, unsigned int b, unsigned int c);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);

extern int g_1071bac0, g_1071bafc, g_1071bb50;
struct s_GAM_rc { int x, y, w, h; };
class c_GAM_skinW {
public:
    int GetMetric(int id, int *out);                // 0x10003320
};

class c_GAM_frameB {
public:
    void Layout();
    int _00[5];
    int m_14, m_18, m_1c;
    c_GAM_skinW *m_20;
    int _24[0x3e];
    s_GAM_rc m_11c, m_12c, m_13c, m_14c, m_15c, m_16c, m_17c;
};

// STUB: GAME 0x1010f920 m_11c.x reloaded after its store, other registers
void c_GAM_frameB::Layout()
{
    int b;
    m_20->GetMetric(0x16, &b);
    int w = g_1071bb50 * 2 + g_1071bac0 + 2;
    m_11c.x = m_14 - w;
    m_11c.w = w;
    m_13c.x = 0;
    m_11c.y = 0;
    m_13c.w = m_11c.x + 1;
    m_13c.y = m_18 - b;
    m_13c.h = b;
    m_12c = m_13c;
    m_14c.w = m_13c.w;
    m_14c.h = m_13c.y - (b - 1) + 1;
    m_11c.h = m_18;
    m_12c.y = 0;
    m_14c.x = 0;
    m_14c.y = b - 1;
    m_15c.x = g_1071bb50 + 1;
    m_15c.y = m_18 - g_1071bafc - g_1071bb50 - 1;
    m_15c.w = g_1071bac0;
    m_15c.h = g_1071bafc;
    m_16c = m_15c;
    m_16c.y += -1 - g_1071bafc - g_1071bb50;
    m_17c = m_16c;
    m_17c.y = g_1071bb50 + 1;
}

class c_GAM_frameC {
public:
    void Layout();
    int _00[5];
    int m_14, m_18, m_1c;
    c_GAM_skinW *m_20;
    int _24[0x33];
    s_GAM_rc m_f0, m_100, m_110, m_120, m_130, m_140, m_150;
};

// FUNCTION: GAME 0x100f7250
void c_GAM_frameC::Layout()
{
    int b;
    m_20->GetMetric(0x16, &b);
    m_110.x = m_14 - (g_1071bb50 * 2 + 2) - g_1071bac0;
    m_110.y = 0;
    m_110.w = g_1071bb50 * 2 + g_1071bac0 + 2;
    m_110.h = m_18;
    m_120.x = g_1071bb50 + 1;
    m_120.y = m_18 - g_1071bafc - g_1071bb50 - 1;
    m_120.w = g_1071bac0;
    m_120.h = g_1071bafc;
    m_130 = m_120;
    m_130.y += -1 - g_1071bafc - g_1071bb50;
    int half = m_110.x / 2 + 1;
    m_f0.x = 0;
    m_f0.y = 0;
    m_f0.w = half / 2;
    m_f0.h = b;
    m_100.x = m_f0.w - 1;
    m_100.y = 0;
    m_100.w = m_110.x - m_100.x + 1;
    m_100.h = b;
    m_140.x = 0;
    m_140.y = b - 1;
    m_140.w = half;
    m_140.h = m_18 - m_140.y;
    m_150.x = half - 1;
    m_150.y = b - 1;
    m_150.w = m_110.x - half + 2;
    m_150.h = m_140.h;
}

void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
LONG GAM_RegClose(HKEY h);                          // 0x10023940
int GAM_RegSetDword(HKEY k, const char *name, DWORD v); // 0x10023820
int GAM_RegSetWStr(HKEY k, const char *name, const unsigned short *str); // 0x100237c0
extern char g_1071c788[];

class c_GAM_srvBrowser {
public:
    void SaveFilters();
    int _00[0xa2];
    int m_288;
    int _28c[6];
    int m_2a4;
    int _2a8[0x79];
    int m_48c;
    int _490;
    int m_494;
    int m_498;
    unsigned short *m_49c;
    int m_4a0;
    int m_4a4;
    int m_4a8;
    int m_4ac;
    int m_4b0;
    int m_4b4;
    int m_4b8;
    int m_4bc;
    int _4c0[5];
    int m_4d4;
    int m_4d8;
    int _4dc[0x1d];
    int m_550;
};

// FUNCTION: GAME 0x100f4cf0
void c_GAM_srvBrowser::SaveFilters()
{
    GAM_GetRegistryPath(g_1071c788, "Multiplayer");
    HKEY k = GAM_RegCreate(g_1071c788);
    if (k) {
        GAM_RegSetDword(k, "Use filters", m_48c);
        GAM_RegSetDword(k, "Filter Players", m_494);
        GAM_RegSetDword(k, "Filter Dedicated", m_4a0);
        GAM_RegSetDword(k, "Filter ServerFull", m_4a4);
        GAM_RegSetDword(k, "Filter VietnamMode", m_4ac);
        GAM_RegSetDword(k, "Filter Version", m_4b0);
        GAM_RegSetDword(k, "Filter NoPassword", m_4b4);
        GAM_RegSetDword(k, "Filter Hradba", m_4b8);
        GAM_RegSetDword(k, "Filter Voice chat", m_4bc);
        GAM_RegSetWStr(k, "Filter GameMode", m_49c);
        if (m_550 == 4) {
            GAM_RegSetDword(k, "Sort column INET", m_4d4);
            GAM_RegSetDword(k, "Sort direction INET", m_4d8);
        } else {
            GAM_RegSetDword(k, "Sort column LAN", m_4d4);
            GAM_RegSetDword(k, "Sort direction LAN", m_4d8);
        }
        if (m_2a4)
            GAM_RegSetDword(k, "Filter Favourites", m_4a8);
        if (m_288)
            GAM_RegSetDword(k, "Filter Ping", m_498);
        GAM_RegClose(k);
    }
}

void GAM_LevelDir(char *out);                       // 0x10139370
void GAM_101c0500(int h);                           // 0x101c0500

class c_GAM_sndScript {
public:
    int Load();
    int m_0;
};

// FUNCTION: GAME 0x100d18d0
int c_GAM_sndScript::Load()
{
    char src[256];
    char name[256];
    if (m_0) {
        SCR_DeleteScript(m_0);
        SCR_MakeException(0, 0x10001, m_0, 0);
        m_0 = 0;
    }
    m_0 = 0;
    COM_INFW_SetText("Init sound script");
    GAM_LevelDir(name);
    strcat(name, "\\scripts\\sound");
    strcpy(src, name);
    strcat(src, ".c");
    strcat(name, ".scr");
    COM_INFW_SetText("Init sound script 2");
    m_0 = SCR_LoadScript(name);
    if (!m_0) {
        COM_INFW_SetText("load sound script failed");
        return 0;
    }
    SCR_MakeException(0, 0xffff, m_0, (unsigned int)"sound.c");
    COM_INFW_SetText("load sound script ok");
    GAM_101c0500(m_0);
    COM_INFW_SetText("load sound script enabled");
    return 1;
}

extern unsigned int g_1054c334;

// FUNCTION: GAME 0x100397f0
BOOL CALLBACK ED_FaunaProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 2:
            EndDialog(h, 0);
            break;
        case 1: {
            unsigned int n = SendDlgItemMessageA(h, 0x4b1, LB_GETCOUNT, 0, 0);
            for (unsigned int i = 0; i < n; i++)
                if (SendDlgItemMessageA(h, 0x4b1, LB_GETSEL, i, 0) > 0)
                    g_1054c334 |= 1 << i;
            if (g_1054c334)
                EndDialog(h, (int)&g_1054c334);
            break;
        }
        }
        break;
    case WM_INITDIALOG:
        g_1054c334 = 0;
        SendDlgItemMessageA(h, 0x4b1, LB_RESETCONTENT, 0, 0);
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Butterfly");
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Dragonfly");
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Wasp");
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Fly");
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Frog");
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Parrot");
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Dove");
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Rat");
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Duck");
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Hen");
        SendDlgItemMessageA(h, 0x4b1, LB_ADDSTRING, 0, (LPARAM)"Buffalo");
        return 0;
    }
    return 0;
}

struct s_COM_sarea {
    int m_0;
    char m_name[0x20];              // +0x04
    int m_24;
    float m_28;
    float m_2c;
    float m_30;
};
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long id);
double ED_atof(const char *s);                      // 0x101d669b
extern unsigned int g_10253260;
extern unsigned int g_1054d9a4[];

// FUNCTION: GAME 0x1008ada0
void ED_SareaStore(HWND h)
{
    char buf[64];
    BOOL ok;
    s_COM_sarea *a = COM_SAREA_Get(g_10253260);
    if (!a->m_name[0])
        return;
    GetDlgItemTextA(h, 0x48f, buf, 63);
    if (buf[0] && !COM_TXT_strings_same(a->m_name, buf)) {
        strcpy(a->m_name, buf);
        HWND list = GetDlgItem(h, 0x48e);
        SendMessageA(list, LB_RESETCONTENT, 0, 0);
        int n = 0;
        for (unsigned int i = 0; i < 64; i++) {
            if (COM_SAREA_Get(i)->m_name[0]) {
                SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)COM_SAREA_Get(i)->m_name);
                if (i == g_10253260)
                    SendMessageA(list, LB_SETCURSEL, n, 0);
                g_1054d9a4[n] = i;
                n++;
            }
        }
    }
    OSI_Set(a->m_name);
    int v = GetDlgItemInt(h, 0x492, &ok, 0);
    if (ok)
        a->m_24 = v;
    GetDlgItemTextA(h, 0x493, buf, 63);
    if (buf[0])
        a->m_30 = (float)ED_atof(buf);
    GetDlgItemTextA(h, 0x490, buf, 63);
    if (buf[0])
        a->m_28 = (float)ED_atof(buf);
    GetDlgItemTextA(h, 0x491, buf, 63);
    if (buf[0])
        a->m_2c = (float)ED_atof(buf);
}

struct s_GUI_v3 {
    float Len() { return (float)sqrt(x * x + y * y + z * z); }
    float x, y, z;
};
struct s_GAM_par20 {
    s_GAM_par20();                                  // 0x100256e0
    int _00[8];
};
struct s_GAM_mtl30 { int m_0[4]; s_GAM_par20 m_10; };
int ED_KeyAdd(s_GAM_mtl30 *a, s_GAM_mtl30 *b, s_GAM_mtl30 *out); // 0x1002a650
class c_GUI_curve {
public:
    int GetTan(unsigned int i, s_GUI_v3 *v, int mode);  // 0x10020fd0
    int _00[4];
};
class c_ED_tracksK {
public:
    int Find(int id, int type);                     // 0x10025dc0
    unsigned int Count(int type)
    {
        switch (type) {
        case 1:
            return m_1b8;
        case 2:
            if (m_1a4 == 2)
                return m_1c4;
        }
        return 0;
    }
    int FindKey(int id, int type)
    {
        for (unsigned int i = 0; i < Count(type); i++) {
            switch (type) {
            case 1:
                if (m_1b0[i]->m_0[0] == id)
                    return i;
                break;
            case 2:
                if (m_1bc[i]->m_0[0] == id)
                    return i;
                break;
            }
        }
        return 0x80000001;
    }
    void Base(s_GAM_mtl30 *k)
    {
        if (k)
            *k = m_100;
    }
    void GetKey(int id, s_GAM_mtl30 *k)
    {
        s_GAM_mtl30 b;
        if (k) {
            int j = Find(id, 1);
            if (j != 0x80000001) {
                *k = *m_1b0[j];
                Base(&b);
                ED_KeyAdd(k, &b, k);
            }
        }
    }
    int GetTan(unsigned int i, s_GUI_v3 *v, int type)
    {
        if (!v)
            return 0;
        if (i >= Count(type))
            return 0;
        switch (type) {
        case 1:
            m_1c8.GetTan(i, v, 5);
            return 1;
        case 2:
            m_1d8.GetTan(i, v, 5);
            return 1;
        }
        return 1;
    }
    int _000[0x40];
    s_GAM_mtl30 m_100;
    int _130[0x1d];
    int m_1a4;
    int m_1a8;
    int _1ac;
    s_GAM_mtl30 **m_1b0;
    int _1b4;
    unsigned int m_1b8;
    s_GAM_mtl30 **m_1bc;
    int _1c0;
    unsigned int m_1c4;
    c_GUI_curve m_1c8;
    c_GUI_curve m_1d8;
};
inline c_ED_tracksK *ED_CurTrack(HWND h)
{
    int i = SendDlgItemMessageA(h, 0x493, LB_GETCARETINDEX, 0, 0);
    if (i == -1)
        return 0;
    i = SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, i, 0);
    return (c_ED_tracksK *)(i != -1 ? i : 0);
}

// FUNCTION: GAME 0x1002bec0
int ED_TrackKey(HWND h, s_GAM_mtl30 *k, float *speed)
{
    c_ED_tracksK *t = ED_CurTrack(h);
    if (!t)
        return -8;
    int id = SendDlgItemMessageA(h, 0x495, 0x8007, 0, 0);
    int i = t->FindKey(id, 1);
    if (i == 0x80000001)
        return i;
    s_GUI_v3 v;
    t->GetKey(id, k);
    t->GetTan(i, &v, t->m_1a8);
    *speed = v.Len();
    return i;
}

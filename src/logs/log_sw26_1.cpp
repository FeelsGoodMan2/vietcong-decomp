// logs.dll: configuration dialog (COM_cfg_menu), its ini reader/writer, key selection.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

struct s_CfgFile {
    char m_cur[0x898];          // +0x00
    char m_dir[0x64];           // +0x898
    char m_mask[0x64];          // +0x8fc
};

struct s_CfgCombo {
    short m_sel;                // +0x00
    short m_02[2];              // +0x02
    char m_item[1][100];        // +0x06
};

struct s_CfgInt {
    int m_val;                  // +0x00
    int m_def;                  // +0x04
    int m_min;                  // +0x08
    int m_max;                  // +0x0c
};

struct s_CfgFloat {
    float m_val;                // +0x00
    float m_def;                // +0x04
    float m_min;                // +0x08
    float m_max;                // +0x0c
};

struct s_INP_UniControl {
    unsigned char m_dev[2];     // +0x00
    unsigned char m_key[2];     // +0x02
};

struct s_CfgEntry {
    char m_text[0x20];          // +0x00
    char m_name[0x20];          // +0x20
    short m_type;               // +0x40
    void *m_data;               // +0x44
    unsigned char m_level;      // +0x48
    unsigned char m_nChild;     // +0x49
    unsigned char m_open;       // +0x4a
    short *m_child;             // +0x4c
};

class c_RenDev {
public:
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
    V4(a) V4(b) V4(c) V4(d) V4(e)
    virtual void e4(); virtual void e5();
    virtual int IsFullscreen();     // +0x58
    virtual void PrepareDialog();   // +0x5c
    virtual HWND GetHWnd();         // +0x60
    virtual HINSTANCE GetInstance(); // +0x64
};

extern c_RenDev *g_1036f8a0;
extern HANDLE g_110cb9f0;
extern s_CfgEntry g_1024b3c8[100];
extern short g_1024d314[];
extern OPENFILENAME g_1024b378;
extern char g_10174ef0[];
extern int g_1024b250;
extern char *g_1024b254;
extern int g_1024b258;
extern int g_1024b364;
extern int g_1024d310;
extern int g_1024d3dc;
extern char g_1024b260[];
extern char g_1024d3e8[];
extern void (*g_1024d308)();

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)

void COM_message(char *fmt, ...); // 0x101383a0
void LG(ulong level, char *fmt, ...); // 0x10138220
void INP_Clear(int block); // 0x101378a0
int BF_FileExist(char *name); // 0x1001c750
FILE *fopen_safe(const char *name, const char *mode); // 0x10138230
int fclose_safe(FILE *f); // 0x10138370
int INP_UC_GetName(s_INP_UniControl *uc, ulong k, char *buf, ulong n); // 0x10136da0
int INP_UC_Set(s_INP_UniControl *uc, ulong k); // 0x10136c50
int INP_GetMouseExclusive(); // 0x101377a0
void INP_MouseSwitchCoopMode(int on); // 0x101377b0
void COM_INFW_SetText(char *fmt, ...); // 0x10138850
void LOG_100e8a60(); // 0x100e8a60
int LOG_10031bd0(char *name); // 0x10031bd0
void LOG_10032510(short i, char *name); // 0x10032510
BOOL CALLBACK LOG_100305b0(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x100305b0

// FUNCTION: LOGS 0x10030230
int COM_LoadSomethingDlg(HWND wnd, char *filter, char *ext, char *dir, char *file)
{
    g_1024b378.lStructSize = sizeof(OPENFILENAME);
    g_1024b378.hInstance = 0;
    g_1024b378.lpstrCustomFilter = 0;
    g_1024b378.nMaxCustFilter = 0;
    g_1024b378.nFilterIndex = 0;
    g_1024b378.nMaxFile = 0x104;
    g_1024b378.nMaxFileTitle = 0x200;
    g_1024b378.lpstrFileTitle = g_10174ef0;
    g_1024b378.Flags = 0xc;
    g_1024b378.nFileOffset = 0;
    g_1024b378.nFileExtension = 0;
    g_1024b378.lCustData = 0;
    g_1024b378.lpfnHook = 0;
    g_1024b378.lpTemplateName = 0;
    g_1024b378.hwndOwner = wnd;
    g_1024b378.lpstrFile = file;
    g_1024b378.lpstrFilter = filter;
    g_1024b378.lpstrDefExt = ext;
    g_1024b378.lpstrInitialDir = dir;
    int r = GetOpenFileName(&g_1024b378); // 0x1014ffd6
    INP_Clear(1);
    return r;
}

// FUNCTION: LOGS 0x100302e0
void LOG_100302e0(HWND list, short i)
{
    int k = SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)g_1024b3c8[i].m_text);
    SendMessageA(list, LB_SETITEMDATA, k, i);
    if (g_1024b3c8[i].m_nChild && g_1024b3c8[i].m_open)
        for (short j = 0; j < g_1024b3c8[i].m_nChild; j++)
            LOG_100302e0(list, g_1024b3c8[i].m_child[j]);
}

// FUNCTION: LOGS 0x10030360
void LOG_10030360(HDC dc, int x, int y)
{
    int i;
    for (i = 2; i < 13; i++) {
        SetPixel(dc, x + 2, y + i, 0x646464);
        SetPixel(dc, x + 12, y + i, 0x646464);
        SetPixel(dc, x + i, y + 2, 0x646464);
        SetPixel(dc, x + i, y + 12, 0x646464);
    }
    for (i = 5; i < 10; i++) {
        SetPixel(dc, x + i, y + 7, 0);
        SetPixel(dc, x + 7, y + i, 0);
    }
}

// FUNCTION: LOGS 0x10030430
void LOG_10030430(HDC dc, int x, int y)
{
    int i;
    for (i = 2; i < 13; i++) {
        SetPixel(dc, x + 2, y + i, 0x646464);
        SetPixel(dc, x + 12, y + i, 0x646464);
        SetPixel(dc, x + i, y + 2, 0x646464);
        SetPixel(dc, x + i, y + 12, 0x646464);
    }
    for (i = 0; i < 5; i++)
        SetPixel(dc, x + 5 + i, y + 7, 0);
}

// FUNCTION: LOGS 0x100304e0
void LOG_100304e0(s_INP_UniControl *uc)
{
    LOG_100e8a60();
    int excl = INP_GetMouseExclusive();
    INP_MouseSwitchCoopMode(0);
    COM_INFW_SetText("Press a key, mouse button or move your mouse, (ESC=Cancel, F12=Clear)");
    INP_UC_Set(uc, 0);
    if (uc->m_dev[0] == 1 && uc->m_key[0] == 0x58)
        uc->m_dev[0] = 0;
    COM_INFW_SetText("Preparing for 2nd input");
    Sleep(500);
    COM_INFW_SetText("Press a key, mouse button or move your mouse, (ESC=Cancel, F12=Clear)");
    INP_UC_Set(uc, 1);
    if (uc->m_dev[1] == 1 && uc->m_key[1] == 0x58)
        uc->m_dev[1] = 0;
    if (!uc->m_dev[0] && uc->m_dev[1]) {
        uc->m_dev[0] = uc->m_dev[1];
        uc->m_key[0] = uc->m_key[1];
        uc->m_dev[1] = 0;
    }
    if (uc->m_dev[0] == uc->m_dev[1] && uc->m_key[0] == uc->m_key[1])
        uc->m_dev[1] = 0;
    LOG_100e8a60();
    INP_MouseSwitchCoopMode(excl);
    INP_Clear(1);
}

// FUNCTION: LOGS 0x10031a20
void LOG_10031a20(short parent, short child)
{
    short n = g_1024b3c8[parent].m_nChild;
    void *old;
    if (n > 0) {
        old = NEW(n * sizeof(short));
        memcpy(old, g_1024b3c8[parent].m_child, n * sizeof(short));
        FREE(g_1024b3c8[parent].m_child);
    }
    g_1024b3c8[parent].m_child = (short *)NEW((n + 1) * sizeof(short));
    if (n > 0) {
        memcpy(g_1024b3c8[parent].m_child, old, n * sizeof(short));
        if (old)
            HeapFree(g_110cb9f0, 0, old);
    }
    g_1024b3c8[parent].m_child[n] = child;
    g_1024b3c8[parent].m_nChild++;
}

// FUNCTION: LOGS 0x10031b10
short LOG_10031b10(char *text, unsigned char level)
{
    short i;
    for (i = 0; i < 100; i++)
        if (!g_1024b3c8[i].m_text[0])
            goto found;
    COM_message("too many nodes");
    return 0;
found:
    strcpy(g_1024b3c8[i].m_text, text);
    g_1024b3c8[i].m_type = 0;
    g_1024b3c8[i].m_data = 0;
    g_1024b3c8[i].m_nChild = 0;
    g_1024b3c8[i].m_child = 0;
    g_1024b3c8[i].m_open = 0;
    g_1024b3c8[i].m_level = level;
    g_1024d314[level] = i;
    if (level > 0)
        LOG_10031a20(g_1024d314[level - 1], i);
    return i;
}

static inline void CFG_SkipLine()
{
    while (1) {
        if (g_1024d3dc >= g_1024b364)
            break;
        g_1024d3dc++;
        if (g_1024b254[g_1024d3dc] == '\r')
            break;
    }
}

// FUNCTION: LOGS 0x10032410
void LOG_10032410(char *out)
{
    char c;
again:
    while (((c = g_1024b254[g_1024d3dc]) < 0x21 || c > 0x8a) && g_1024d3dc < g_1024b364) {
        if (c == '\r')
            g_1024b250++;
        g_1024d3dc++;
    }
    if (g_1024d3dc == g_1024b364) {
        *out = 0;
        return;
    }
    if (c == '/' && g_1024b254[g_1024d3dc + 1] == '/') {
        CFG_SkipLine();
        goto again;
    }
    if ((g_1024b254[g_1024d3dc] == '#') ^ g_1024d310) {
        if (g_1024d310)
            LG(0xc, "error: keyword expected, line %d", g_1024b250);
        else
            LG(0xc, "error: keyword don't expected, line %d", g_1024b250);
        g_1024b258++;
    }
    while (g_1024b254[g_1024d3dc] > 0x20 && g_1024b254[g_1024d3dc] <= 0x8a) {
        *out = g_1024b254[g_1024d3dc];
        out++;
        g_1024d3dc++;
    }
    *out = 0;
}

static inline void CFG_Release()
{
    for (int i = 0; i < 100; i++) {
        FREE(g_1024b3c8[i].m_data);
        FREE(g_1024b3c8[i].m_child);
    }
    memset(g_1024b3c8, 0, sizeof(g_1024b3c8));
}

// FUNCTION: LOGS 0x10032ad0
void LOG_10032ad0(char *name)
{
    char buf[100];
    FILE *f = fopen_safe(name, "wt");
    fprintf(f, "Ini generated...\n\n"); // 0x101505bf
    for (unsigned int i = 0; i < 100; i++) {
        s_CfgEntry *e = &g_1024b3c8[i];
        if (!e->m_type)
            continue;
        fprintf(f, "%s= ", e->m_name);
        switch (e->m_type) {
        case 1:
            fprintf(f, "%d", ((s_CfgInt *)e->m_data)->m_val);
            fprintf(f, "\t\t\t: %s  - <%d,%d>", e->m_text, ((s_CfgInt *)e->m_data)->m_min, ((s_CfgInt *)e->m_data)->m_max);
            break;
        case 2:
            fprintf(f, "%2.5f", ((s_CfgFloat *)e->m_data)->m_val);
            fprintf(f, "\t\t\t: %s  - <%f,%f>", e->m_text, ((s_CfgFloat *)e->m_data)->m_min, ((s_CfgFloat *)e->m_data)->m_max);
            break;
        case 3:
            fprintf(f, "%d , %d , %d", ((short *)e->m_data)[0], ((short *)e->m_data)[1], ((short *)e->m_data)[2]);
            fprintf(f, "\t\t\t: %s  - RGB", e->m_text);
            break;
        case 4:
            fprintf(f, "%s", (char *)e->m_data);
            fprintf(f, "\t\t\t: %s  - text", e->m_text);
            break;
        case 5:
            fprintf(f, "%s", (char *)e->m_data);
            fprintf(f, "\t\t\t: %s  - file *.%s  (dir: %s )", e->m_text, ((s_CfgFile *)e->m_data)->m_mask, ((s_CfgFile *)e->m_data)->m_dir);
            break;
        case 6:
            fprintf(f, "%d", ((s_CfgCombo *)e->m_data)->m_sel);
            fprintf(f, "\t\t\t: %s  - combobox, cur selection: %s", e->m_text, ((s_CfgCombo *)e->m_data)->m_item[((s_CfgCombo *)e->m_data)->m_sel]);
            break;
        case 7:
            fprintf(f, "%d, %d, %d, %d", ((unsigned char *)e->m_data)[0], ((unsigned char *)e->m_data)[2], ((unsigned char *)e->m_data)[1], ((unsigned char *)e->m_data)[3]);
            INP_UC_GetName((s_INP_UniControl *)e->m_data, 0, buf, 99);
            fprintf(f, "\t\t\t: %s : %s", e->m_text, buf);
            break;
        }
        fprintf(f, "\n");
    }
    fclose_safe(f);
}

// FUNCTION: LOGS 0x10032890
void COM_CreateDefaultInit(char *cfg, char *ini)
{
    if (!LOG_10031bd0(cfg)) {
        COM_message("Wrong configuration file");
        return;
    }
    if (BF_FileExist(ini))
        for (short i = 0; i < 100; i++)
            if (g_1024b3c8[i].m_text[0] && g_1024b3c8[i].m_type > 0)
                LOG_10032510(i, ini);
    LOG_10032ad0(ini);
    CFG_Release();
}

// FUNCTION: LOGS 0x10032950
void COM_cfg_menu(char *cfg, char *ini, void (*cb)(), char *title)
{
    g_1036f8a0->PrepareDialog();
    strcpy(g_1024b260, ini);
    strcpy(g_1024d3e8, title);
    if (!LOG_10031bd0(cfg)) {
        COM_message("Wrong configuration file");
        return;
    }
    if (BF_FileExist(ini))
        for (short i = 0; i < 100; i++)
            if (g_1024b3c8[i].m_text[0] && g_1024b3c8[i].m_type > 0)
                LOG_10032510(i, ini);
    g_1024d308 = cb;
    if (g_1036f8a0->IsFullscreen()) {
        HWND wnd = CreateDialogParamA(g_1036f8a0->GetInstance(), "IDD_GAMEPROP", g_1036f8a0->GetHWnd(), (DLGPROC)LOG_100305b0, 0);
        if (!wnd)
            CFG_Release();
        else
            ShowWindow(wnd, SW_SHOW);
    } else {
        DialogBoxParamA(g_1036f8a0->GetInstance(), "IDD_GAMEPROP", g_1036f8a0->GetHWnd(), (DLGPROC)LOG_100305b0, 0);
    }
}

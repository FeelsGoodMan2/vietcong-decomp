// Compass, sound list removal, driver and script DLL loading, small dialogs, voting messages.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <logs.h>
#include <logs_types.h>

extern HANDLE g_heap;

class c_GAM_snd {
public:
    void Stop(int a, int b);                        // 0x10118c30

    unsigned char _00[0x44];
    int m_id;
    int _48;
};

extern unsigned int g_10770d54;
extern c_GAM_snd g_10775d00[];
extern unsigned int g_1071d06c;
extern c_GAM_snd g_1071d078[];

// FUNCTION: GAME 0x1011a0c0
void GAM_SndStopById(int id, int all)
{
    unsigned int i, j;
    for (i = 0; i < g_10770d54; i++)
        if (g_10775d00[i].m_id == id) {
            g_10775d00[i].Stop(1, 1);
            g_10770d54--;
            for (j = i; j < g_10770d54; j++)
                g_10775d00[j] = g_10775d00[j + 1];
            i--;
        }
    if (all)
        for (i = 0; i < g_1071d06c; i++)
            if (g_1071d078[i].m_id == id) {
                g_1071d078[i].Stop(1, 1);
                g_1071d06c--;
                for (j = i; j < g_1071d06c; j++)
                    g_1071d078[j] = g_1071d078[j + 1];
                i--;
            }
}

class c_GAM_cam {
public:
    c_Vector3 *GetPos();                            // 0x1018b9d0
};
extern c_GAM_cam *g_1080d458;

struct s_GAM_v2 {
    float x, y;
};

class c_GAM_mapView {
public:
    void Toggle(int on);                            // 0x1011aec0
    void Center(c_Vector3 *p)
    {
        if (!m_on)
            return;
        c_Vector3 d = *p - m_org;
        m_p = m_c;
        m_p.x += d.x * m_74 + d.y * m_7c;
        m_p.y += d.x * m_78 + d.y * m_80;
    }

    int m_on;
    int m_closing;
    s_GAM_v2 m_p;
    int _10;
    s_GAM_v2 m_c;
    unsigned char _1c[0x10];
    c_Vector3 m_org;                // +0x2c
    unsigned char _38[0x3c];
    float m_74;
    float m_78;
    float m_7c;
    float m_80;
};

// STUB: GAME 0x1011aec0 order of the vector copy and the fld
void c_GAM_mapView::Toggle(int on)
{
    if (on) {
        int was = m_on;
        m_closing = 0;
        m_on = 1;
        if (!was)
            Center(g_1080d458->GetPos());
    } else if (m_closing)
        m_on = 0;
    else
        m_closing = 1;
}

extern unsigned int g_10777f84;
extern unsigned int g_10777f88;
// GLOBAL: GAME 0x10797de4
float g_10797de4;

// FUNCTION: GAME 0x101259e0
void GAM_LimitText(wchar_t *out, const wchar_t *name, int brief)
{
    const wchar_t *lim, *unit;
    unsigned int t;
    if (brief)
        lim = L"Map end rule:";
    else
        lim = (const wchar_t *)WTXT_Get(0x3f5);
    switch (g_10777f84) {
    default:
        *out = 0;
        break;
    case 4:
        if (brief)
            unit = L"point(s)";
        else
            unit = (const wchar_t *)WTXT_Get(0x3f6);
        swprintf(out, L"%S%s %d %s", name, lim, g_10777f88, unit);
        break;
    case 2:
        if (brief)
            unit = L"frag(s)";
        else
            unit = (const wchar_t *)WTXT_Get(0x3f7);
        swprintf(out, L"%S%s %d %s", name, lim, g_10777f88, unit);
        break;
    case 1:
        t = g_10777f88 - (int)g_10797de4;
        if (t > 0xffffff)
            t = 0;
        swprintf(out, L"%S%s %02d:%02d", name, lim, t / 60, t % 60);
        break;
    }
}

// GLOBAL: GAME 0x10777478
FARPROC g_10777478;
// GLOBAL: GAME 0x10777480
FARPROC g_10777480;

// FUNCTION: GAME 0x10128370
HMODULE GAM_LoadDriver(char *name)
{
    LG(13, "Loading DLL: %s", name);
    HMODULE h = LoadLibraryA(name);
    if (!h) {
        LG(2, "%s load failed", name);
        return 0;
    }
    LG(13, "%s load ok", name);
    LG(13, "Getting functions addresses");
    g_10777478 = GetProcAddress(h, "I3D_CreateDriver");
    if (!g_10777478) {
        LG(11, "GPA %s failed", "I3D_CreateDriver");
        return 0;
    }
    LG(13, "GPA %s: 0x%08X", "I3D_CreateDriver", g_10777478);
    g_10777480 = GetProcAddress(h, "I3D_DeleteDriver");
    if (!g_10777480) {
        LG(11, "GPA %s failed", "I3D_DeleteDriver");
        return 0;
    }
    LG(13, "GPA %s: 0x%08X", "I3D_DeleteDriver", g_10777480);
    LG(13, "Getting addresses OK");
    return h;
}

// GLOBAL: GAME 0x10777718
int g_10777718;
// GLOBAL: GAME 0x1077771c
int g_1077771c;
// GLOBAL: GAME 0x10777720
int g_10777720;
// GLOBAL: GAME 0x10777724
int g_10777724;

// FUNCTION: GAME 0x10138ff0
BOOL CALLBACK GAM_OptDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x409:
            g_10777718 = !g_10777718;
            break;
        case IDCANCEL:
            EndDialog(h, 0);
            break;
        case IDOK:
            EndDialog(h, 1);
            break;
        case 0x40a:
            g_1077771c = !g_1077771c;
            break;
        case 0x40c:
            g_10777724 = !g_10777724;
            break;
        case 0x40b:
            g_10777720 = !g_10777720;
            break;
        }
        break;
    case WM_INITDIALOG:
        CheckDlgButton(h, 0x409, g_10777718);
        CheckDlgButton(h, 0x40a, g_1077771c);
        CheckDlgButton(h, 0x40b, g_10777720);
        CheckDlgButton(h, 0x40c, g_10777724);
        SetFocus(GetDlgItem(h, 1));
        return 0;
    }
    return 0;
}

// GLOBAL: GAME 0x1077773c
HWND g_1077773c;
// GLOBAL: GAME 0x10777740
HWND g_10777740;
// GLOBAL: GAME 0x10777744
HWND g_10777744;
int GAM_MakePatch(char *from, char *to);            // 0x1013b570

// FUNCTION: GAME 0x1013b670
BOOL CALLBACK GAM_PatchDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    char from[256];
    char to[256];
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL:
            EndDialog(h, 0);
            break;
        case IDOK:
            GetDlgItemTextA(h, 0x4a9, from, 255);
            GetDlgItemTextA(h, 0x421, to, 255);
            g_1077773c = GetDlgItem(h, 0x4a7);
            g_10777740 = GetDlgItem(h, 0x4a8);
            g_10777744 = GetDlgItem(h, 0x4aa);
            GAM_MakePatch(from, to);
            break;
        }
        break;
    case WM_INITDIALOG:
        SetDlgItemTextA(h, 0x4a9, "..\\new version");
        SetDlgItemTextA(h, 0x421, "..\\patch");
        break;
    }
    return 0;
}

struct s_GAM_mpPl {
    unsigned char _00[0x28];
    char m_name[0x20];
};
s_GAM_mpPl *GAM_MpPl(int id);                       // 0x1014b590
extern int g_1020da78[];

class c_GAM_voting {
public:
    int Read(unsigned char *m, int silent);         // 0x1013f500

    int _00;
    int m_no;
    int _08;
    void *m_data;
    unsigned int m_size;
    int _14;
    int m_18;
    int m_who;
    int m_20;
    int m_24;
    int m_28;
    float m_time;
};

// FUNCTION: GAME 0x1013f500
int c_GAM_voting::Read(unsigned char *m, int silent)
{
    char buf[256];
    if (!g_1020da78[0] && !silent) {
        m_time = m[1];
        m_no = m[2];
        m_who = *(int *)(m + 3);
        m_28 = m[7];
        m_size = m[8];
        m_18 = 0;
        if (!m_who)
            sprintf(buf, "Voting #%d started by Administrator", m_no);
        else {
            s_GAM_mpPl *p = GAM_MpPl(m_who);
            if (p)
                sprintf(buf, "Voting #%d started by %s [%d]", m_no, p->m_name, m_who);
            else
                sprintf(buf, "Voting #%d started by [%d]", m_no, m_who);
        }
        CNS_AddTxtSysTime(buf);
        if (m_size) {
            m_data = HeapAlloc(g_heap, 0, m_size);
            memcpy(m_data, m + 9, m_size);
        }
        m_20 = 0;
        m_24 = 0;
    }
    return m[8] + 9;
}

struct s_GAM_cmdArg {
    int m_00;
    unsigned char *m_data;
    int m_who;
    int m_arg;
    int _10[8];
};

void GAM_NetCmd(s_GAM_cmdArg *a, int n, int b);     // 0x10145120
void GAM_ScreenFade(int a, int b, int c, int d, int e); // 0x10166440
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800

class c_GAM_mapCtl {
public:
    void RestartMap();                              // 0x1014f150
};
class c_GAM_kickList {
public:
    void Add(int id, char c);                       // 0x1016bc50
};
extern int g_10777f6c;
extern c_GAM_mapCtl g_107bdcd4;
extern c_GAM_kickList g_107c03b0;

class c_GAM_voteAct {
public:
    void Run();                                     // 0x1013fdc0

    int _00[2];
    int m_kind;
    unsigned char *m_data;
};

// FUNCTION: GAME 0x1013fdc0
void c_GAM_voteAct::Run()
{
    s_GAM_cmdArg a;
    unsigned char m[2];
    unsigned char *d;
    switch (m_kind) {
    case 3:
        d = m_data;
        a.m_data = d + 5;
        a.m_who = d[0];
        a.m_arg = *(int *)(d + 1);
        GAM_NetCmd(&a, 1, 0);
        break;
    case 2:
        if (g_10777f6c)
            GAM_ScreenFade(0, 0x1d, 0, 0, 1);
        else
            g_107bdcd4.RestartMap();
        break;
    case 1:
        m[0] = 0x4d;
        m[1] = 2;
        GAM_NetSend(*(int *)m_data, m, 2, 1, 0);
        g_107c03b0.Add(*(int *)m_data, 2);
        break;
    }
}

struct s_GAM_verInfo {
    int _00[6];
    int m_18;
    int _1c;
    int m_lang;
};

struct s_GAM_optInit {
    int m_val;
    int m_ofs;
    int _08[2];
    int m_10;
    int m_14;
};

// GLOBAL: GAME 0x10208a24
extern int g_10208a24[];
// GLOBAL: GAME 0x10208ab0
extern s_GAM_optInit g_10208ab0[11];

// STUB: GAME 0x1010ee80 language switch table has two targets only
void GAM_OptDefaults(char *o)
{
    s_GAM_verInfo v;
    VER_GetVersionInfo((s_VER_Settings *)&v);
    switch (v.m_lang) {
    case 2:
    case 8:
    case 9:
    case 10:
        g_10208ab0[0].m_val = 1;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        g_10208ab0[0].m_val = 0;
        break;
    default:
        g_10208ab0[0].m_val = 0;
        break;
    }
    if (v.m_18 == 1) {
        g_10208ab0[3].m_10 = 2;
        g_10208a24[g_10208ab0[3].m_14] = g_10208a24[g_10208ab0[3].m_14 + 1];
        g_10208ab0[4].m_val = 1;
    }
    if (v.m_lang == 2) {
        g_10208ab0[3].m_10 = 0;
        g_10208ab0[4].m_val = 0;
    }
    for (unsigned int i = 0; i < 11; i++)
        *(int *)(o + g_10208ab0[i].m_ofs) = g_10208ab0[i].m_val;
}

class c_GAM_hradba {
public:
    int Load(int *err);                             // 0x10111300
    void Free()
    {
        if (m_dll) {
            m_enter = 0;
            FreeLibrary(m_dll);
            m_dll = 0;
        }
    }

    int _00[2];
    HMODULE m_dll;
    FARPROC m_enter;
};

// FUNCTION: GAME 0x10111300
int c_GAM_hradba::Load(int *err)
{
    char buf[260];
    if (err)
        *err = 11;
    sprintf(buf, "hradba\\actual\\hradba.dll");
    if (BF_FileExist("hradba\\use_deb"))
        strcpy(buf, "..\\src\\hradba\\Debug\\HradBa.dll");
    FILE *f = fopen("hradba\\dllpos.txt", "rb");
    if (f) {
        int n = fread(buf, 1, 260, f);
        fclose(f);
        buf[n] = 0;
    }
    m_dll = LoadLibraryA(buf);
    if (!m_dll) {
        if (err)
            *err = 1;
        return 0;
    }
    m_enter = GetProcAddress(m_dll, "HB_Enter");
    if (!m_enter) {
        Free();
        if (err)
            *err = 2;
        return 0;
    }
    return 1;
}

class c_GAM_lb {
public:
    int GetF4();                                    // 0x10017ee0
    int *Row(int i);                                // 0x1000ede0
};
class c_GAM_cb {
public:
    int Get108();                                   // 0x1000b430
    int Item(int i);                                // 0x1000b400
};

class c_GAM_hudSel {
public:
    void Commit();                                  // 0x100e0df0
    void Check();                                   // 0x100e0520

    unsigned char _00[0xf0];
    c_GAM_lb *m_f0;
    unsigned char _f4[0xc];
    c_GAM_lb *m_100;
    unsigned char _104[0xc];
    c_GAM_cb *m_110[5];
    c_GAM_cb *m_124[5];
    unsigned char _138[0x134];
    int m_26c;
    int _270;
    int *m_274;
    void **m_278;
    int m_27c;
    int m_280;
    int m_284[5];
    int *m_298;
};

// FUNCTION: GAME 0x100e0df0
void c_GAM_hudSel::Commit()
{
    Check();
    c_GAM_cb **l = m_110;
    if (m_26c)
        l = m_124;
    m_27c = m_26c;
    m_298 = m_100->Row(m_100->GetF4());
    m_284[0] = l[0]->Item(l[0]->Get108());
    m_284[1] = l[1]->Item(l[1]->Get108());
    m_284[2] = l[2]->Item(l[2]->Get108());
    m_284[3] = l[3]->Item(l[3]->Get108());
    m_284[4] = l[4]->Item(l[4]->Get108());
    m_280 = *m_f0->Row(m_f0->GetF4());
    *m_278 = &m_27c;
    *m_274 = 13;
}

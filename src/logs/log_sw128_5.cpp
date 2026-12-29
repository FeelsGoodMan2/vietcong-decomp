// logs.dll: exported light map generation and release.
#include <windows.h>
#include <stdio.h>

struct s_BES_LM_calc;
class c_Vector3 {
public:
    float x, y, z;
};

class c_LM_page {
public:
    int m_0;                    // +0x00 flags
    int m_refs;                 // +0x04
    int _08[4];
    int _18;
    c_LM_page *m_next;          // +0x1c

    ~c_LM_page(); // 0x10071890
    int CalcSize(); // 0x100718f0
};

struct s_LM_mat {
    int _00[6];
    int m_18;                   // +0x18
};

struct s_UWpatch {
    int _00[78];
    s_LM_mat *m_138;            // +0x138
    int _13c[7];
    c_LM_page *m_page;          // +0x158
    int _15c[3];
};

struct s_LM_faces {
    unsigned int m_n;           // +0x00
    s_UWpatch *m_f;             // +0x04
};

struct s_LMG_app {
    HWND m_0;                   // +0x00
    int m_4;                    // +0x04
    c_LM_page *m_page;          // +0x08
    int _0c[16];
    unsigned long m_flags;      // +0x4c
    int _50[7];
    s_LM_faces *m_6c;           // +0x6c
    int _70[3];
    float m_prog1;              // +0x7c
    float m_prog2;              // +0x80
    int m_pos1;                 // +0x84
    int m_pos2;                 // +0x88
    int _8c[12];
    int m_bc;                   // +0xbc
    int _c0[3];
    unsigned long m_start;      // +0xcc
    int _d0[12];
    HWND m_dlg;                 // +0x100
    int m_cy;                   // +0x104
    int _108;
    int m_10c;                  // +0x10c
    int m_cx;                   // +0x110
    int m_114;                  // +0x114
    int _118[6];
    char m_text[256];           // +0x130

    void Release(); // 0x10071bd0
    ~s_LMG_app() { Release(); }
};

class c_RenDev {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual HWND GetWnd();      // +0x60
};

extern s_LMG_app *g_10372924;
extern c_RenDev *g_1036f8a0;

void LOG_1006f590(); // 0x1006f590
void LOG_1006f660(char *s); // 0x1006f660
void LOG_1006f6a0(int bar, unsigned int n); // 0x1006f6a0
void LOG_1006f740(int bar, unsigned int n); // 0x1006f740
int LOG_1007c1c0(int flags); // 0x1007c1c0
void LOG_1007c5e0(int more); // 0x1007c5e0
void LOG_1007c6c0(); // 0x1007c6c0
int LOG_100809c0(s_BES_LM_calc *c, int a, int b, int d); // 0x100809c0
void LOG_1008c490(); // 0x1008c490

static __forceinline void LOG_AddLine(const char *s)
{
    SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_ADDSTRING, 0, (LPARAM)s);
    int cnt = SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_GETCOUNT, 0, (LPARAM)s);
    if (cnt != -1 && cnt > 0)
        SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_SETCURSEL, cnt - 1, 0);
}

static __forceinline void LOG_CheckData()
{
    if (g_10372924->m_4) {
        g_10372924->m_10c &= ~4;
        g_10372924->m_flags &= ~1;
        if (g_10372924->m_4 & 1)
            MessageBoxA(g_1036f8a0->GetWnd(), "Zero density in some objects - see list box results", "Data Error", 0);
    }
    if (g_10372924->m_114 && (g_10372924->m_10c & 2)) {
        do
            LOG_1006f590();
        while (g_10372924->m_10c & 2);
    }
}

static __forceinline void LOG_SetRange1()
{
    if (g_10372924->m_dlg) {
        g_10372924->m_prog2 = 32000.0f;
        HWND h = GetDlgItem(g_10372924->m_dlg, 0x478);
        SendMessageA(h, 0x401, 0, 0x7d000000);
    }
    if (g_10372924->m_dlg) {
        g_10372924->m_pos2 = 1;
        int pos = (int)g_10372924->m_prog2;
        HWND h = GetDlgItem(g_10372924->m_dlg, 0x478);
        SendMessageA(h, 0x402, pos, 0);
    }
}

static __forceinline void LOG_SetRange2()
{
    if (g_10372924->m_dlg) {
        g_10372924->m_prog1 = 32000.0f;
        HWND h = GetDlgItem(g_10372924->m_dlg, 0x477);
        SendMessageA(h, 0x401, 0, 0x7d000000);
    }
    if (g_10372924->m_dlg) {
        g_10372924->m_pos1 = 1;
        int pos = (int)g_10372924->m_prog1;
        HWND h = GetDlgItem(g_10372924->m_dlg, 0x477);
        SendMessageA(h, 0x402, pos, 0);
    }
}

extern char g_102411a0[]; // ""

static __forceinline void LOG_SetText(const char *s)
{
    if (g_10372924->m_dlg) {
        if (s)
            SetDlgItemTextA(g_10372924->m_dlg, 0x479, s);
        else
            SetDlgItemTextA(g_10372924->m_dlg, 0x479, g_102411a0);
    }
}

// FUNCTION: LOGS 0x100823e0
void LMG_Release()
{
    LOG_SetRange1();
    LOG_SetRange2();
    LOG_SetText(g_102411a0);
    SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "show less");
    SetWindowPos(g_10372924->m_dlg, HWND_TOPMOST, 0, 0, g_10372924->m_cx, g_10372924->m_cy, SWP_NOMOVE);
    g_10372924->m_10c |= 1;
    SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "- CLOSE -");
    if (!IsDlgButtonChecked(g_10372924->m_dlg, 0x419))
        g_10372924->m_10c |= 4;
    else {
        g_10372924->m_10c &= ~4;
        g_10372924->m_flags &= ~1;
    }
    LOG_1007c1c0(2);
    LOG_CheckData();
    HANDLE h = CreateFileA("C:\\lmgpos.edt", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (h != INVALID_HANDLE_VALUE) {
        RECT r;
        GetWindowRect(g_10372924->m_dlg, &r);
        unsigned long wr = 0;
        WriteFile(h, &r.left, 4, &wr, 0);
        wr = 0;
        WriteFile(h, &r.top, 4, &wr, 0);
        int chk = IsDlgButtonChecked(g_10372924->m_dlg, 0x419);
        wr = 0;
        WriteFile(h, &chk, 4, &wr, 0);
        CloseHandle(h);
    }
    LOG_SetText("Releaseing structures...");
    LOG_1006f590();
    delete g_10372924;
    g_10372924 = 0;
}

// STUB: LOGS 0x10082740 register allocation
void LMG_ComputeLightData(s_BES_LM_calc *c, int a)
{
    if (!LOG_100809c0(c, a, 1, 0))
        return;
    for (;;) {
        if (g_10372924->m_flags & 0x40000000)
            break;
        LOG_AddLine("Creating Triangles Info");
        LOG_1006f590();
        LOG_SetText("Computing triangles positions");
        LOG_1007c1c0(0);
        if (g_10372924->m_flags & 2)
            goto abort;
        LOG_AddLine("Computing Triangles");
        LOG_1006f590();
        unsigned int n = g_10372924->m_6c->m_n;
        if (g_10372924->m_dlg) {
            if (!n)
                n = 1;
            g_10372924->m_prog2 = 32000.0f / (float)(unsigned __int64)n;
            SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x478), 0x401, 0, 0x7d000000);
        }
        if (g_10372924->m_dlg) {
            g_10372924->m_pos2 = 0;
            SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x478), 0x402, 0, 0);
        }
        LARGE_INTEGER t0, t1, freq;
        QueryPerformanceCounter(&t0);
        LOG_SetText("Computing light data");
        LOG_1007c1c0(1);
        QueryPerformanceCounter(&t1);
        QueryPerformanceFrequency(&freq);
        char buf[0x100];
        sprintf(buf, "PT_COMPUTE time: %3.2f", (double)(t1.QuadPart - t0.QuadPart) / (double)freq.QuadPart);
        LOG_AddLine(buf);
        LOG_1006f590();
        if (!(g_10372924->m_flags & 0x40000000))
            goto post;
        if (g_10372924->m_flags & 0x20)
            break;
        if (!LOG_100809c0(c, a, 1, 1))
            return;
    }
    LOG_1008c490();
post:
    {
    if (g_10372924->m_flags & 2) {
        LOG_AddLine("Deleting non-completed LightMaps");
        LOG_1006f590();
        s_UWpatch *f = g_10372924->m_6c->m_f;
        for (unsigned int i = 0; i < g_10372924->m_6c->m_n; i++, f++) {
            if (f->m_138->m_18 == g_10372924->m_bc) {
                if (f->m_page)
                    f->m_page->m_0 |= 0x1000;
                f->m_page = 0;
            }
        }
    }
    LOG_AddLine("Updating LightMaps Metrics");
    LOG_1006f590();
    for (c_LM_page *p = g_10372924->m_page; p;) {
        c_LM_page *next = p->m_next;
        if (p->m_0 & 0x1000) {
            if (--p->m_refs == 0)
                delete p;
        }
        else
            p->CalcSize();
        p = next;
    }
    {
        unsigned long dt = GetTickCount() - g_10372924->m_start;
        unsigned int sec = dt / 1000;
        int ms = (int)(((float)(unsigned __int64)dt * 0.001f - (float)(unsigned __int64)sec) * 1000.0f);
        unsigned int hours = 0;
        unsigned int min = 0;
        if (sec >= 3600) {
            hours = sec / 3600;
            sec -= hours * 3600;
        }
        if (sec >= 60) {
            min = sec / 60;
            sec -= min * 60;
        }
        sprintf(g_10372924->m_text, "%s (ET: %d:%02d:%02d.%03d)", "All Done", hours, min, sec, ms);
    }
    LOG_AddLine(g_10372924->m_text);
    LOG_1006f590();
    }
    LOG_SetRange1();
    LOG_1006f6a0(1, 1);
    LOG_1006f740(1, 1);
    LOG_1006f660("");
    LOG_1007c5e0(1);
    SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "- CLOSE -");
    if (!IsDlgButtonChecked(g_10372924->m_dlg, 0x419))
        g_10372924->m_10c |= 4;
    else {
abort:
        g_10372924->m_10c &= ~4;
        g_10372924->m_flags &= ~1;
    }
    LOG_1007c1c0(2);
    LOG_CheckData();
    LOG_1007c6c0();
    LOG_1006f660("Releaseing structures...");
    LOG_1006f590();
    delete g_10372924;
    g_10372924 = 0;
}

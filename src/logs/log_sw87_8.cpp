// logs.dll: lightmapper, writing the shadow map tree of one light.
#include <windows.h>
#include <stdio.h>

extern HANDLE g_110cb9f0;
extern char g_102411a0[];

struct s_int3 {
    int x, y, z;
};

class c_Vector3 {
public:
    float x, y, z;
};

struct s_LM_vox {
    int _00[6];
    s_int3 m_org;               // +0x18
    int _24[14];
    unsigned char *m_5c;        // +0x5c


    ~s_LM_vox()
    {
        if (m_5c) {
            HeapFree(g_110cb9f0, 0, m_5c);
            m_5c = 0;
        }
    }
};

struct s_LM_lampData {
    int _00[23];
    c_Vector3 *m_pos;           // +0x5c
};

struct s_LM_lamp {
    int _00[9];
    s_LM_lampData *m_24;        // +0x24
};

struct s_LM_obj {               // 0x74 bytes
    s_LM_lamp *m_0;             // +0x00
    int _04;
    unsigned char m_type;       // +0x08
    int _0c[26];
};

struct s_LMG_app {
    int _00[26];
    s_LM_obj *m_obj;            // +0x68
    int _6c[4];
    float m_prog1;              // +0x7c
    int _80[32];
    HWND m_dlg;                 // +0x100
};
extern s_LMG_app *g_10372924;

struct s_LM_job {
    unsigned int m_obj;         // +0x00
    int _04[12];
    HANDLE m_file;              // +0x34
};

void LOG_1006f590(); // 0x1006f590
s_LM_vox *LOG_1007ebf0(s_LM_job *j); // 0x1007ebf0
void LOG_1007e4d0(s_LM_vox *v, int off, s_int3 *mn, s_int3 *mx); // 0x1007e4d0
void LOG_1007e670(HANDLE h, s_LM_vox *v, s_int3 *mn, s_int3 *mx, int a, int b); // 0x1007e670

static __forceinline void LMG_Status(const char *s)
{
    if (g_10372924->m_dlg)
        SetDlgItemTextA(g_10372924->m_dlg, 0x479, s ? s : g_102411a0);
}

static __forceinline void LMG_Log(const char *s)
{
    SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_ADDSTRING, 0, (LPARAM)s);
    int n = SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_GETCOUNT, 0, (LPARAM)s);
    if (n != -1 && n > 0)
        SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_SETCURSEL, n - 1, 0);
}

static __forceinline void Put(HANDLE h, const void *p, DWORD len)
{
    DWORD w = 0;
    WriteFile(h, p, len, &w, 0);
}

static __forceinline void Add(s_int3 &a, s_int3 b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

static __forceinline void Sub(s_int3 &a, s_int3 b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}

// STUB: LOGS 0x1007f410 complete logic, stack slots and prologue order differ; emutest OK
void LOG_1007f410(s_LM_job *j)
{
    if (g_10372924->m_dlg) {
        unsigned int n = j->m_obj ? j->m_obj : 1;
        g_10372924->m_prog1 = 32000.0f / (float)n;
        HWND bar = GetDlgItem(g_10372924->m_dlg, 0x477);
        SendMessageA(bar, WM_USER + 1, 0, MAKELPARAM(0, 32000));
    }
    LOG_1006f590();
    HANDLE h = j->m_file;
    unsigned char type;
    if (!j->m_obj)
        type = 0xff;
    else
        type = g_10372924->m_obj[j->m_obj - 1].m_type;
    s_LM_vox *v = LOG_1007ebf0(j);
    s_int3 mn, mx;
    LOG_1007e4d0(v, 0, &mn, &mx);
    Put(h, &type, 1);
    DWORD w;
    int ofs;
    if (mx.x < mn.x) {
        mn.x = 0;
        Put(h, &mn.x, 4);
        Put(h, &mn.x, 4);
        Put(h, &mn.x, 4);
        Put(h, &mn.x, 4);
        Put(h, &mn.x, 4);
        Put(h, &mn.x, 4);
        Put(h, &ofs, 4);
        w = 0;
        w = SetFilePointer(h, 0, (PLONG)&w, FILE_END);
        if (j->m_obj) {
            c_Vector3 pos = *g_10372924->m_obj[j->m_obj - 1].m_0->m_24->m_pos;
            char text[128];
            sprintf(text, "light affects nothing: %3.3f %3.3f %3.3f", pos.x, pos.y, pos.z);
            LMG_Log(text);
            LOG_1006f590();
        }
    } else {
        Add(mn, v->m_org);
        Add(mx, v->m_org);
        Put(h, &mn.x, 4);
        Put(h, &mn.y, 4);
        Put(h, &mn.z, 4);
        Put(h, &mx.x, 4);
        Put(h, &mx.y, 4);
        Put(h, &mx.z, 4);
        Sub(mn, v->m_org);
        Sub(mx, v->m_org);
        Put(h, &ofs, 4);
        w = 0;
        w = SetFilePointer(h, 0, (PLONG)&w, FILE_END);
        LMG_Status("Writing shadow map tree");
        LOG_1007e670(h, v, &mn, &mx, 0, 1);
    }
    LMG_Status("Releaseing SMP structure");
    delete v;
    LONG hi = 0;
    ofs = SetFilePointer(h, 0, &hi, FILE_END);
    LONG dist = w - 4;
    hi = dist >= 0 ? 0 : -1;
    SetFilePointer(h, dist, &hi, FILE_BEGIN);
    ofs -= w;
    Put(h, &ofs, 4);
    w = 0;
    SetFilePointer(h, 0, (PLONG)&w, FILE_END);
}

// logs.dll: lightmap generator (LMG), scan conversion, sorted point lists, dialogs, texture names and loaded lightmaps.
#define _COMDLG32_
#include <windows.h>
#include <commdlg.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

class c_Vector2 {
public:
    float x, y;
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

class c_Matrix {
public:
    float m[16];
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

struct s_LM_vert {
    float m_0;
    c_Vector2 m_uv;             // +0x04
    c_Vector2 m_e1;             // +0x0c
    c_Vector2 m_e2;             // +0x14
};

struct s_LM_arr {
    void **m_p;                 // +0x00
    unsigned int m_n;           // +0x04
    void Free()
    {
        BES_FREE(m_p);
        m_p = 0;
        m_n = 0;
    }
    void AddUnique(void *e); // 0x10071b00
    void Clear(); // 0x10071ba0
};

struct s_LM_arr2 {
    void **m_p;                 // +0x00
    unsigned int m_n;           // +0x04
    void Free()
    {
        BES_FREE(m_p);
        m_n = 0;
    }
    void Add(void *e); // 0x10072800
    void Remove(void *e); // 0x10072870
    void Clear(); // 0x10072950
};

struct s_LM_mat {
    int m_0;
    s_LM_mat *m_next;           // +0x04
    int _08[4];
    struct s_LM_texref *m_18;   // +0x18
    int _1c[2];
    float m_24;                 // +0x24
    int _28[6];
    float m_40;                 // +0x40
};

struct s_LM_face {
    unsigned int m_flags;       // +0x00
    int _04[55];
    int m_id[3];                // +0xe0
    int m_group;                // +0xec
    int _f0[11];
    c_Vector2 m_uv[3];          // +0x11c
    int _134;
    s_LM_mat *m_138;            // +0x138
    float m_13c;                // +0x13c
    float m_140;                // +0x140
    float m_144;                // +0x144
    int _148;
    s_LM_vert *m_14c;           // +0x14c
    s_LM_arr m_150;             // +0x150
    class c_LM_page *m_page;    // +0x158
    s_LM_arr2 m_15c;            // +0x15c
    int m_164;

    void Release(); // 0x10072980
};

class c_LM_page {
public:
    int m_0;
    int m_refs;                 // +0x04
    int m_w;                    // +0x08
    int m_h;                    // +0x0c
    unsigned int m_n;           // +0x10
    s_LM_vert **m_arr;          // +0x14
    c_LM_page *m_prev;          // +0x18
    c_LM_page *m_next;          // +0x1c

    ~c_LM_page(); // 0x10071890
    int CalcSize(); // 0x100718f0
    int Add(s_LM_face *f); // 0x10071a40
};

struct s_LM_tex {
    s_LM_tex *m_prev;           // +0x00
    s_LM_tex *m_next;           // +0x04
    float m_w;                  // +0x08
    float m_h;                  // +0x0c
    int m_10;                   // +0x10
    int m_id;                   // +0x14
    void *m_data;               // +0x18
    s_LM_tex(); // 0x10084860
    void Delete(); // 0x10084910
    ~s_LM_tex(); // 0x100848b0
};

struct s_LM_obj3 {
    int _00[16];
    struct s_LM_i3d *m_40;      // +0x40
    int _44[6];
    int m_5c;                   // +0x5c
};

struct s_LM_link {
    int m_0;                    // +0x00
    s_LM_link *m_next;          // +0x04
};

struct s_LM_i3d {
    int _00[36];
    s_LM_link *m_90;            // +0x90
};

struct s_LM_obj {
    s_LM_obj3 *m_0;             // +0x00
    int _04[2];
    unsigned int m_n;           // +0x0c
    s_LM_face **m_p;            // +0x10
    int _14[24];

    void Free()
    {
        BES_FREE(m_p);
        m_p = 0;
        m_n = 0;
    }
};

class c_LM_70 {
public:
    unsigned int m_n;           // +0x00
    s_LM_face *m_f;             // +0x04

    ~c_LM_70(); // 0x10072750
};

struct s_LM_faces {
    unsigned int m_n;           // +0x00
    s_LM_face *m_f;             // +0x04

    ~s_LM_faces()
    {
        if (m_f) {
            for (unsigned int i = 0; i < m_n; i++) {
                m_f[i].m_15c.Clear();
                m_f[i].m_150.Clear();
            }
            BES_FREE(m_f);
            m_n = 0;
        }
    }
};

struct s_LM_cell {
    int _00[12];
    s_LM_cell *m_prev;          // +0x30
    s_LM_cell *m_next;          // +0x34
    c_Vector3 m_min;            // +0x38
    c_Vector3 m_max;            // +0x44
    unsigned int m_n;           // +0x50
    unsigned char *m_buf;       // +0x54
    unsigned int m_size;        // +0x58
    int m_5c;
    int m_60;
    void Delete(); // 0x1006f9c0
    void Resize(unsigned int n); // 0x100729e0
};

struct s_LM_list {
    s_LM_cell *m_first;         // +0x00
    s_LM_cell *m_last;          // +0x04
    int m_n;                    // +0x08

    ~s_LM_list()
    {
        while (m_first) {
            s_LM_cell *n = m_first->m_next;
            m_first->Delete();
            m_first = n;
        }
        m_n = 0;
        m_last = 0;
    }
};

struct s_LMG_app {
    HWND m_0;                   // +0x00
    int _04;
    c_LM_page *m_page;          // +0x08
    c_LM_page *m_pageLast;      // +0x0c
    s_LM_tex *m_tex;            // +0x10
    s_LM_tex *m_texLast;        // +0x14
    int _18[13];
    unsigned long m_flags;      // +0x4c
    int _50[5];
    unsigned int m_nObj;        // +0x64
    struct s_LM_obj *m_obj;     // +0x68
    struct s_LM_faces *m_6c;    // +0x6c
    class c_LM_70 *m_70;        // +0x70
    int _74[2];
    float m_prog1;              // +0x7c
    float m_prog2;              // +0x80
    unsigned int m_pos1;        // +0x84
    unsigned int m_pos2;        // +0x88
    int m_8c;                   // +0x8c
    int _90[16];
    c_Vector3 m_min;            // +0xd0
    c_Vector3 m_max;            // +0xdc
    int _e8[6];
    HWND m_dlg;                 // +0x100
    int m_104;                  // +0x104
    int m_108;                  // +0x108
    int m_10c;                  // +0x10c
    int m_110;                  // +0x110
    int _114[2];
    unsigned int m_11c;         // +0x11c
    int _120;
    unsigned int m_124;         // +0x124
    int _128;
    char *m_12c;                // +0x12c
    char m_130[0x1000];         // +0x130
    s_LM_list *m_1130;          // +0x1130
    s_LM_cell *m_cell;          // +0x1134

    void Release(); // 0x10071bd0
    s_LM_tex *FindTex(int id); // 0x10071d60
    s_LM_tex *LoadTex(s_LM_obj3 *o, int b); // 0x10071d80
};

extern s_LMG_app *g_10372924;

struct s_point {
    int x, y;
};

inline void PutX(int *p, int x, int maxSide)
{
    if (maxSide ? x > *p : (x < *p || *p < 0))
        *p = x;
}

inline void PutY(int *buf, int y, int x, int maxSide)
{
    if (maxSide) {
        if (x > buf[y])
            buf[y] = x;
    } else if (x < buf[y] || buf[y] < 0) {
        buf[y] = x;
    }
}

// STUB: LOGS 0x10077760 register allocation (one more spilled value in the original)
void LOG_10077760(s_point *a, s_point *b, int base, int *buf, int maxSide)
{
    int x, y, x1, y1;
    if (a->x < b->x) {
        y1 = b->y;
        y = a->y;
        x1 = b->x;
        x = a->x;
    } else {
        y1 = a->y;
        y = b->y;
        x1 = a->x;
        x = b->x;
    }
    int dx = x1 - x;
    int dy = y1 - y;
    int step;
    if (dy < 0) {
        step = -1;
        dy = -dy;
    } else {
        step = 1;
    }
    y -= base;
    int dy2 = dy * 2;
    int d = dy2 - dx;
    int dx2 = dx * 2;
    for (int i = dx + 1; i; i--) {
        PutY(buf, y, x, maxSide);
        while (d >= 0) {
            PutY(buf, y, x, maxSide);
            y += step;
            d -= dx2;
            if (!dx2)
                break;
        }
        d += dy2;
        x++;
    }
}

// FUNCTION: LOGS 0x100785d0
void LOG_100785d0()
{
    if (g_10372924->m_70) {
        s_LM_face *f = g_10372924->m_70->m_f;
        for (unsigned int i = 0; i < g_10372924->m_70->m_n; i++) {
            f->m_flags &= ~0xc0;
            f++;
        }
    }
}

class c_Vector3b : public c_Vector3 {
public:
    void Sub(c_Vector3 v); // 0x10078ed0
};

// FUNCTION: LOGS 0x10078ed0
void c_Vector3b::Sub(c_Vector3 v)
{
    x -= v.x;
    y -= v.y;
    z -= v.z;
}

// FUNCTION: LOGS 0x10079480
int LOG_10079480(float a, float b)
{
    return (b > a ? b - a : a - b) < 1e-5f;
}

int LOG_100794c0(c_Vector3 *a, c_Vector3 *b); // 0x100794c0
float LOG_10079510(c_Vector3 *v); // 0x10079510

struct s_ScaledPos {
    int v;
};

static __forceinline s_ScaledPos ScalePos(unsigned int pos, float prog)
{
    s_ScaledPos s;
    s.v = (int)(pos * prog);
    return s;
}

// FUNCTION: LOGS 0x1007a580
void LOG_1007a580()
{
    MSG m;
    if (g_10372924->m_dlg) {
        HWND h = GetDlgItem(g_10372924->m_dlg, 0x477);
        g_10372924->m_pos1++;
        g_10372924->m_11c = g_10372924->m_pos1;
        s_ScaledPos s = ScalePos(g_10372924->m_pos1, g_10372924->m_prog1);
        SendMessageA(h, 0x402, s.v, 0);
    }
    if (g_10372924->m_dlg) {
        HWND h = GetDlgItem(g_10372924->m_dlg, 0x478);
        g_10372924->m_pos2++;
        g_10372924->m_124 = g_10372924->m_pos2;
        s_ScaledPos s = ScalePos(g_10372924->m_pos2, g_10372924->m_prog2);
        SendMessageA(h, 0x402, s.v, 0);
    }
    void LOG_1006f270(); // 0x1006f270
    if (PeekMessageA(&m, 0, 0, 0, 1)) {
        if (m.message == WM_KEYDOWN) {
            if ((char)m.wParam == 0x1b) {
                if (!(g_10372924->m_flags & 0x40000000))
                    LOG_1006f270();
                else
                    g_10372924->m_flags |= 2;
            }
        }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    void COM_fpu_set(); // 0x101397d0
    COM_fpu_set();
}

struct s_LM_pairs {
    int m_0;
    unsigned int m_n;           // +0x04
    int *m_8;                   // +0x08
    int *m_c;                   // +0x0c
};

// FUNCTION: LOGS 0x1007a6d0
int LOG_1007a6d0(int e, s_LM_pairs *p)
{
    unsigned int k;
    for (k = 0; k < p->m_n; k++)
        if (p->m_8[k] == e)
            goto found;
    return 0;
found:
    if (k == -1)
        return 0;
    if (k < p->m_n - 1) {
        memcpy(&p->m_8[k], &p->m_8[k + 1], (p->m_n - k - 1) * 4);
        memcpy(&p->m_c[k], &p->m_c[k + 1], (p->m_n - k - 1) * 4);
    }
    p->m_n--;
    return 1;
}

extern float g_10372914;

// FUNCTION: LOGS 0x1007bf80
void LOG_1007bf80(unsigned int start, unsigned int end)
{
    if (start >= g_10372924->m_6c->m_n)
        return;
    float t = 256.0f / (&g_10372924->m_6c->m_f[start])->m_138->m_24;
    float n = (float)(end - start);
    float len = ((float)sqrt(t * t + t * t) + (t + t)) * n * 0.5f;
    float sum = 0;
    unsigned int i;
    s_LM_face *e = (&g_10372924->m_6c->m_f[start]);
    for (i = start; i < end; i++) {
        sum += (e->m_13c + e->m_140 + e->m_144) * 0.5f;
        e++;
    }
    float r = len / sum;
    e = (&g_10372924->m_6c->m_f[start]);
    for (i = start; i < end; i++) {
        e->m_138->m_40 = r * g_10372914;
        e++;
    }
}

void LOG_1006f590(); // 0x1006f590

// FUNCTION: LOGS 0x1007c5e0
void LOG_1007c5e0(int more)
{
    if (more) {
        SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "show less");
        SetWindowPos(g_10372924->m_dlg, HWND_TOPMOST, 0, 0, g_10372924->m_110, g_10372924->m_104, 2);
        g_10372924->m_10c |= 1;
    } else {
        SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "show more");
        SetWindowPos(g_10372924->m_dlg, HWND_TOPMOST, 0, 0, g_10372924->m_110, g_10372924->m_108, 2);
        g_10372924->m_10c &= ~1;
    }
}

inline void ShowMore(int more)
{
    if (more) {
        SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "show less");
        SetWindowPos(g_10372924->m_dlg, HWND_TOPMOST, 0, 0, g_10372924->m_110, g_10372924->m_104, 2);
        g_10372924->m_10c |= 1;
    } else {
        SetDlgItemTextA(g_10372924->m_dlg, 0x40c, "show more");
        SetWindowPos(g_10372924->m_dlg, HWND_TOPMOST, 0, 0, g_10372924->m_110, g_10372924->m_108, 2);
        g_10372924->m_10c &= ~1;
    }
}

// FUNCTION: LOGS 0x1007c690
BOOL LOG_1007c690(HANDLE h, void *p, unsigned long n)
{
    DWORD w = 0;
    return WriteFile(h, p, n, &w, 0);
}

inline BOOL FileWrite(HANDLE h, void *p, unsigned long n)
{
    DWORD w = 0;
    return WriteFile(h, p, n, &w, 0);
}

// FUNCTION: LOGS 0x1007c6c0
void LOG_1007c6c0()
{
    HANDLE h = CreateFileA("C:\\lmgpos.edt", GENERIC_WRITE, 3, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (h != INVALID_HANDLE_VALUE) {
        RECT r;
        GetWindowRect(g_10372924->m_dlg, &r);
        FileWrite(h, &r.left, 4);
        FileWrite(h, &r.top, 4);
        int c = IsDlgButtonChecked(g_10372924->m_dlg, 0x419);
        FileWrite(h, &c, 4);
        CloseHandle(h);
    }
}

// FUNCTION: LOGS 0x1007c780
int LOG_1007c780(float a, float b)
{
    float q = a / b;
    int n = (int)q;
    if (q - n < 0.0001f)
        return n;
    return n + 1;
}

// FUNCTION: LOGS 0x1007cde0
BOOL CALLBACK LOG_1007cde0(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_LBUTTONDOWN:
        SendMessageA(dlg, WM_NCLBUTTONDOWN, 2, lp);
        return 1;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x40c:
            if (g_10372924->m_10c & 4) {
                g_10372924->m_flags &= ~1;
                return 1;
            }
            if (g_10372924->m_10c & 1)
                ShowMore(0);
            else
                ShowMore(1);
            return 1;
        }
        return 0;
    }
    return 0;
}

inline void Progress(int bar, unsigned int n)
{
    if (!g_10372924->m_dlg)
        return;
    int id;
    int pos;
    switch (bar) {
    default:
        g_10372924->m_pos2 = n;
        id = 0x478;
        pos = (int)(n * g_10372924->m_prog2);
        break;
    case 1:
        g_10372924->m_pos1 = n;
        pos = (int)(g_10372924->m_prog1 * n);
        id = 0x477;
        break;
    }
    HWND h = GetDlgItem(g_10372924->m_dlg, id);
    SendMessageA(h, 0x402, pos, 0);
}

// FUNCTION: LOGS 0x1007cef0
DWORD WINAPI LOG_1007cef0(void *arg)
{
    while (g_10372924->m_flags & 1) {
        LOG_1006f590();
        if (!(g_10372924->m_flags & 0x10)) {
            Progress(1, g_10372924->m_11c);
            Progress(2, g_10372924->m_124);
        }
        Sleep(1);
    }
    g_10372924->m_10c &= ~2;
    return 0;
}

inline char RunSame(char c, char *q, int n, int *left)
{
    char run = 1;
    *left = n;
    while (n && run < 127 && c == *q) {
        q++;
        run++;
        *left = --n;
    }
    return run;
}

inline char RunDiff(char *q, int n, int *left)
{
    char run = -1;
    *left = n;
    while (n && run > -127 && q[-1] != *q) {
        q++;
        run--;
        *left = --n;
    }
    return run;
}

// STUB: LOGS 0x1007d000 register allocation of the run counter and remaining count
char LOG_1007d000(char *p, int unused, int *left)
{
    int n = *left;
    if (n == 1) {
        *left = 0;
        return -1;
    }

    char c = *p;
    char *r = p + 1;
    char run;
    int k = n - 1;

    if (c == *r) {
        char *q = r;
        run = 1;
        *left = k;
        while (k && run < 127 && c == *q) {
            q++;
            run++;
            k--;
            *left = k;
        }
    } else {
        char *q = r;
        run = -1;
        *left = k;
        while (k && run > -127 && q[-1] != *q) {
            q++;
            run--;
            k--;
            *left = k;
        }
    }
    return run;
}

// FUNCTION: LOGS 0x1007d430
void LDT_TranslateFileName(char *name, unsigned long *id, unsigned __int64 *key)
{
    if (!name || !*name)
        return;
    unsigned int i;
    for (i = strlen(name); i && name[i] != '\\'; i--)
        ;
    if (name[i] == '\\')
        i++;
    unsigned long hi, lo;
    sscanf(name + i, "%08X_%08X%08X", id, &hi, &lo);
    *key = hi;
    *key <<= 32;
    *key |= lo;
}

// FUNCTION: LOGS 0x1007d4c0
void LMG_CreateObjName(char *s, unsigned long id, unsigned __int64 key)
{
    if (s)
        sprintf(s, "%08X_%08X%08X.ldt", id, (unsigned long)(key >> 32), (unsigned long)key);
}

// FUNCTION: LOGS 0x1007dc90
int LOG_1007dc90(HINSTANCE inst, HWND owner, char *file, char *dir, char *filter)
{
    OPENFILENAMEA o;
    char cwd[MAX_PATH];
    char f[0x800];
    GetCurrentDirectoryA(MAX_PATH, cwd);
    memcpy(f, filter, strlen(filter) + 1);
    int n = strlen(f);
    for (int i = 0; i < n; i++)
        if (f[i] == '|')
            f[i] = 0;
    *file = 0;
    o.lStructSize = sizeof(o);
    o.hwndOwner = owner;
    o.hInstance = inst;
    o.lpstrFilter = f;
    o.lpstrCustomFilter = 0;
    o.nMaxCustFilter = 0;
    o.nFilterIndex = 0;
    o.lpstrFile = file;
    o.nMaxFile = 0x7ff;
    o.lpstrFileTitle = 0;
    o.nMaxFileTitle = 0;
    o.lpstrInitialDir = dir;
    o.lpstrTitle = "Load File...";
    o.Flags = 0x1800;
    o.lpstrDefExt = 0;
    o.lCustData = 0;
    if (GetOpenFileNameA(&o)) {
        SetCurrentDirectoryA(cwd);
        return 1;
    }
    SetCurrentDirectoryA(cwd);
    return 0;
}

// FUNCTION: LOGS 0x1007ddb0
int LOG_1007ddb0(HINSTANCE inst, HWND owner, char *file, char *dir, char *filter)
{
    OPENFILENAMEA o;
    char cwd[MAX_PATH];
    char f[0x800];
    GetCurrentDirectoryA(MAX_PATH, cwd);
    memcpy(f, filter, strlen(filter) + 1);
    int n = strlen(f);
    for (int i = 0; i < n; i++)
        if (f[i] == '|')
            f[i] = 0;
    *file = 0;
    o.lStructSize = sizeof(o);
    o.hwndOwner = owner;
    o.hInstance = inst;
    o.lpstrFilter = f;
    o.lpstrCustomFilter = 0;
    o.nMaxCustFilter = 0;
    o.nFilterIndex = 0;
    o.lpstrFile = file;
    o.nMaxFile = 0x7ff;
    o.lpstrFileTitle = 0;
    o.nMaxFileTitle = 0;
    o.lpstrInitialDir = dir;
    o.lpstrTitle = "Save File...";
    o.Flags = 0x800;
    o.lpstrDefExt = 0;
    o.lCustData = 0;
    if (GetSaveFileNameA(&o)) {
        SetCurrentDirectoryA(cwd);
        return 1;
    }
    SetCurrentDirectoryA(cwd);
    return 0;
}

// FUNCTION: LOGS 0x1007ded0
void LOG_1007ded0(char *path)
{
    if (!path || !*path)
        return;
    DWORD w;
    int len;
    HANDLE h = CreateFileA("C:\\lmgobspth.edt", GENERIC_WRITE, 3, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE)
        return;
    int n;
    for (n = strlen(path); n > 0 && path[n] != '\\'; n--)
        ;
    if (path[n] == '\\') {
        len = n + 2;
        w = 0;
        WriteFile(h, &len, 4, &w, 0);
        w = 0;
        WriteFile(h, path, len - 1, &w, 0);
        char z = 0;
        w = 0;
        WriteFile(h, &z, 1, &w, 0);
    } else {
        len = strlen(path) + 1;
        w = 0;
        WriteFile(h, &len, 4, &w, 0);
        w = 0;
        WriteFile(h, path, strlen(path) + 1, &w, 0);
    }
    CloseHandle(h);
}

struct s_LM_vox {
    int _00[16];
    int m_40;                   // +0x40
    int m_44, m_48, m_4c;       // +0x44
    int m_50;                   // +0x50
    int m_54;                   // +0x54
    int _58;
    unsigned char *m_5c;        // +0x5c
};

struct s_int3 {
    int x, y, z;
};

// FUNCTION: LOGS 0x1007e4d0
void LOG_1007e4d0(s_LM_vox *v, int off, s_int3 *mn, s_int3 *mx)
{
    mn->x = v->m_44;
    mn->y = v->m_48;
    mn->z = v->m_4c;
    mx->z = mx->y = mx->x = -1;
    unsigned char *p = v->m_5c;
    for (int z = 0; z < v->m_4c; z++) {
        for (int y = 0; y < v->m_48; y++) {
            for (int x = 0; x < v->m_44; x++) {
                if (p[off]) {
                    if (x < mn->x)
                        mn->x = x;
                    if (y < mn->y)
                        mn->y = y;
                    if (z < mn->z)
                        mn->z = z;
                    if (x > mx->x)
                        mx->x = x;
                    if (y > mx->y)
                        mx->y = y;
                    if (z > mx->z)
                        mx->z = z;
                }
                p += v->m_40;
            }
        }
    }
}

// FUNCTION: LOGS 0x1007e580
unsigned char LOG_1007e580(s_LM_vox *v, s_int3 *a, s_int3 *b, int off, unsigned char *out)
{
    unsigned char *p;
    char f = 0;
    p = v->m_5c + a->x * v->m_40 + a->y * v->m_50 + a->z * v->m_54;
    *out = *p;
    for (int z = a->z; z <= b->z; z++) {
        unsigned char *q = p;
        for (int y = a->y; y <= b->y; y++) {
            unsigned char *r = q;
            for (int x = a->x; x <= b->x; x++) {
                if (r[off]) {
                    f |= 1;
                    if (f == 3)
                        break;
                }
                else {
                    f |= 2;
                    if (f == 3)
                        break;
                }
                r += v->m_40;
            }
            q += v->m_50;
            if (f == 3)
                break;
        }
        p += v->m_54;
        if (f == 3)
            break;
    }
    return f;
}

struct s_LM_file {
    unsigned long m_id;         // +0x00
    int m_4;
    unsigned long m_lo;         // +0x08
    unsigned long m_hi;         // +0x0c
};

struct s_LM_files {
    int _00[18];
    unsigned int m_n;           // +0x48
    s_LM_file **m_f;            // +0x4c
};

// FUNCTION: LOGS 0x100808c0
int LOG_100808c0(s_LM_files *l)
{
    int asked = 0;
    for (unsigned int i = 0; i < l->m_n; i++) {
        char name[MAX_PATH];
        s_LM_file *f = l->m_f[i];
        unsigned __int64 key = *(unsigned __int64 *)&f->m_lo;
        sprintf(name, "%s\\%08X_%08X%08X.ldt", g_10372924->m_12c, f->m_id, (unsigned long)(key >> 32), (unsigned long)key);
        HANDLE h = CreateFileA(name, GENERIC_READ, 3, 0, OPEN_EXISTING, 0, 0);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        CloseHandle(h);
        DWORD a = GetFileAttributesA(name);
        if (a & 1) {
            if (!asked) {
                if (MessageBoxA(g_10372924->m_0, "READ ONLY FILES - Overwrite??? (no = leave lightmapper)", "He?", MB_YESNO) != IDYES)
                    return 0;
                asked = 1;
            }
            SetFileAttributesA(name, a & ~1);
        }
    }
    return 1;
}

struct s_LM_page2 {
    int _00[7];
    void *m_p;                  // +0x1c
    int m_n;                    // +0x20
};

struct s_LM_tab {
    int _00[5];
    int m_refs;                 // +0x14
    int _18[3];
    unsigned int m_n;           // +0x24
    s_LM_page2 *m_a;            // +0x28

    ~s_LM_tab()
    {
        for (unsigned int i = 0; i < m_n; i++) {
            s_LM_page2 *p = &m_a[i];
            BES_FREE(p->m_p);
            p->m_p = 0;
            p->m_n = 0;
        }
        BES_FREE(m_a);
    }
};

struct s_I3D_LM_loaded {
    int m_0;
    void *m_4;
    void *m_8;
    s_LM_tab **m_c;             // +0x0c
    unsigned int m_n;           // +0x10

    ~s_I3D_LM_loaded()
    {
        for (unsigned int i = 0; i < m_n; i++) {
            s_LM_tab *t = m_c[i];
            if (--t->m_refs == 0)
                delete t;
        }
        BES_FREE(m_c);
        BES_FREE(m_8);
        BES_FREE(m_4);
    }
};

// FUNCTION: LOGS 0x10083750
void LDT_ReleaseLoaded(s_I3D_LM_loaded *l)
{
    if (l) {
        for (unsigned int i = 0; i < l->m_n; i++) {
            s_LM_tab *t = l->m_c[i];
            t->m_refs--;
            if (!t->m_refs)
                delete t;
        }
        BES_FREE(l->m_c);
        BES_FREE(l->m_8);
        BES_FREE(l->m_4);
        operator delete(l);
    }
}

// FUNCTION: LOGS 0x10083870
void LDT_Release(unsigned long id)
{
    s_LM_tab *t = (s_LM_tab *)id;
    if (--t->m_refs == 0 && t) {
        for (unsigned int i = 0; i < t->m_n; i++) {
            s_LM_page2 *p = &t->m_a[i];
            BES_FREE(p->m_p);
            p->m_p = 0;
            p->m_n = 0;
        }
        BES_FREE(t->m_a);
        operator delete(t);
    }
}

// FUNCTION: LOGS 0x10084860
s_LM_tex::s_LM_tex()
{
    memset(this, 0, sizeof(*this));
    if (g_10372924->m_tex) {
        g_10372924->m_texLast->m_next = this;
        m_prev = g_10372924->m_texLast;
        g_10372924->m_texLast = this;
    } else {
        g_10372924->m_tex = this;
        g_10372924->m_texLast = this;
    }
}

inline void TexDtor(s_LM_tex *t)
{
    if (t->m_next)
        t->m_next->m_prev = t->m_prev;
    else
        g_10372924->m_texLast = t->m_prev;
    if (t->m_prev)
        t->m_prev->m_next = t->m_next;
    else
        g_10372924->m_tex = t->m_next;
    BES_FREE(t->m_data);
}

// FUNCTION: LOGS 0x100848b0
s_LM_tex::~s_LM_tex()
{
    TexDtor(this);
}

// FUNCTION: LOGS 0x10084910
void s_LM_tex::Delete()
{
    s_LM_tex *t = this;
    if (t) {
        TexDtor(t);
        operator delete(t);
    }
}

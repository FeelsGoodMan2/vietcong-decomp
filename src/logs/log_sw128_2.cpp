// logs.dll: light map generator, vertex list, page computation and .ldt writer.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

class c_LM_page;
struct s_LM_vert;

struct s_LM_mat {
    ulong m_0;                  // +0x00
    int _04;
    ulong m_8;                  // +0x08
    ulong m_c;                  // +0x0c
    int _10[2];
    char *m_18;                 // +0x18
    int _1c[2];
    float m_density;            // +0x24
};

struct s_LM_vert {
    int _00[8];
    ulong m_20;                 // +0x20
};

struct s_UWpatch {
    unsigned long m_flags;      // +0x00
    int _04[13];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[33];
    int m_id[3];                // +0xe0
    int m_group;                // +0xec
    int _f0[4];
    ulong m_tex;                // +0x100
    int _104[13];
    s_LM_mat *m_138;            // +0x138
    int _13c[4];
    s_LM_vert *m_14c;           // +0x14c
    int _150[2];
    c_LM_page *m_page;          // +0x158
    int _15c[3];
};

class c_LM_page {
public:
    int m_0;                    // +0x00
    int m_refs;                 // +0x04
    int m_w;                    // +0x08
    int m_h;                    // +0x0c
    unsigned int m_n;           // +0x10
    char **m_arr;               // +0x14
    c_LM_page *m_prev;          // +0x18
    c_LM_page *m_next;          // +0x1c

    int Add(s_UWpatch *f);      // 0x10071a40
};

struct s_LM_obj30 {
    int _00[12];
    unsigned int m_30;          // +0x30
    int _34[5];
    c_LM_page **m_48;           // +0x48
};

struct s_LM_faces {
    unsigned int m_n;           // +0x00
    s_UWpatch *m_f;             // +0x04
};

struct s_LMG_app {
    HWND m_0;                   // +0x00
    int _04;
    c_LM_page *m_page;          // +0x08
    c_LM_page *m_pageLast;      // +0x0c
    int _10[15];
    ulong m_flags;              // +0x4c
    int _50[2];
    ulong m_time;               // +0x58
    int m_5c;                   // +0x5c
    int _60[3];
    int *m_6c;                  // +0x6c
    s_LM_faces *m_70;           // +0x70
    c_LM_page *m_74;            // +0x74
    int m_78;                   // +0x78
    int _7c[17];
    s_LM_obj30 **m_c0;          // +0xc0
    int m_c4;                   // +0xc4
    int _c8[14];
    HWND m_dlg;                 // +0x100
    int _104[10];
    char *m_dir;                // +0x12c
    char m_text[256];           // +0x130
    int m_124dummy;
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
extern HANDLE g_110cb9f0;

void COM_fpu_set();
int LOG_100794c0(c_Vector3 *a, c_Vector3 *b); // 0x100794c0
float LOG_10079510(c_Vector3 *v); // 0x10079510
int LOG_10079530(c_Vector3 *v, unsigned int lo, unsigned int hi, c_Vector3 *p, float key); // 0x10079530
int LOG_10079890(c_Vector3 *v, unsigned int lo, unsigned int hi, c_Vector3 *p, float key); // 0x10079890
void LOG_1006f590(); // 0x1006f590
void LOG_10077be0(int idx, s_UWpatch *f); // 0x10077be0
char LOG_1007d000(char *p, int unused, int *left); // 0x1007d000
int LOG_1007d070(HANDLE h, c_LM_page *p); // 0x1007d070
int LOG_1007d4f0(s_LM_mat *mat, s_UWpatch *faces, unsigned int n); // 0x1007d4f0

// FUNCTION: LOGS 0x100796f0
void LOG_100796f0(c_Vector3 *buf, int *count, c_Vector3 *v)
{
    COM_fpu_set();
    if (*count == 0) {
        buf[0] = *v;
        *count = 1;
        return;
    }

    float key = LOG_10079510(v);
    if (*count == 1) {
        if (LOG_100794c0(buf, v))
            return;
        if (LOG_10079510(buf) > key) {
            buf[1] = buf[0];
            buf[0] = *v;
        }
        else
            buf[1] = *v;
        *count = 2;
        return;
    }

    if (*count == 2) {
        if (LOG_100794c0(&buf[0], v))
            return;
        if (LOG_100794c0(&buf[1], v))
            return;
    }

    int idx = LOG_10079530(buf, 0, *count - 1, v, key);
    if (idx == -1)
        return;

    if (LOG_10079510(&buf[idx]) < key)
        idx++;

    if ((unsigned int)*count > (unsigned int)idx) {
        c_Vector3 *p = buf + *count;
        c_Vector3 *q = p - 1;
        int n = *count - idx;
        do {
            *p = *q;
            --p;
            --q;
        } while (--n);
    }

    buf[idx] = *v;
    (*count)++;
}

static __forceinline c_Vector3 LOG_AddV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = b.x + a.x;
    r.y = b.y + a.y;
    r.z = b.z + a.z;
    return r;
}

// STUB: LOGS 0x1007a150 vector temporaries and switch codegen
void LOG_1007a150(void **a, void **b, s_UWpatch *faces, int n)
{
    c_Vector3 *buf = (c_Vector3 *)HeapAlloc(g_110cb9f0, 0, n * 36);
    int count = 0;
    unsigned int i;
    for (i = 0; i < (unsigned int)n; i++) {
        s_UWpatch *f = &faces[i];
        f->m_flags &= ~0x800;
        f->m_group = -1;
        LOG_100796f0(buf, &count, &f->m_pos);
        c_Vector3 p = LOG_AddV(f->m_pos, f->m_e1);
        LOG_100796f0(buf, &count, &p);
        p = LOG_AddV(f->m_pos, f->m_e2);
        LOG_100796f0(buf, &count, &p);
    }
    for (i = 0; i < (unsigned int)n; i++) {
        s_UWpatch *f = &faces[i];
        for (unsigned int m = 0; m < 3; m++) {
            c_Vector3 v;
            switch (m) {
            case 0:
                v = f->m_pos;
                break;
            case 1:
                v = LOG_AddV(f->m_pos, f->m_e1);
                break;
            case 2:
                v = LOG_AddV(f->m_pos, f->m_e2);
                break;
            }
            int c = count;
            COM_fpu_set();
            int r;
            if (c == 0)
                r = -1;
            else if (c == 1)
                r = LOG_100794c0(&buf[0], &v) ? 0 : -1;
            else if (c == 2) {
                if (LOG_100794c0(&buf[0], &v))
                    r = 0;
                else
                    r = LOG_100794c0(&buf[1], &v) ? 1 : -1;
            }
            else {
                float key = LOG_10079510(&v);
                r = LOG_10079890(buf, 0, c - 1, &v, key);
            }
            f->m_id[m] = r;
            if (r == -1) {
                MessageBoxA(0, "E0x835d: Bad vertex index", "Error", 0);
                f->m_id[m] = 0;
            }
        }
        if (f->m_id[0] == f->m_id[1] || f->m_id[0] == f->m_id[2] || f->m_id[1] == f->m_id[2] || f->m_id[1] == f->m_group)
            MessageBoxA(g_1036f8a0->GetWnd(), "Something is wrong.\nTell to Solitude\nfac->vidx[m] == fac->vidx[n].", "Error", 0);
    }
    *a = buf;
    *b = (void *)count;
}

static __forceinline c_LM_page *LOG_NewPage()
{
    c_LM_page *p = (c_LM_page *)operator new(sizeof(c_LM_page));
    if (p) {
        memset(p, 0, sizeof(c_LM_page));
        g_10372924->m_78++;
        if (g_10372924->m_page) {
            p->m_prev = g_10372924->m_pageLast;
            g_10372924->m_pageLast->m_next = p;
            g_10372924->m_pageLast = p;
        }
        else {
            g_10372924->m_page = p;
            g_10372924->m_pageLast = p;
        }
        p->m_refs = 1;
    }
    return p;
}

static __forceinline void LOG_SetDlgText(HWND h, const char *s)
{
    if (h)
        SetDlgItemTextA(h, 0x479, s ? s : "");
}

// STUB: LOGS 0x1007bbe0 register allocation
void LOG_1007bbe0(s_UWpatch *faces, unsigned int n)
{
    s_LMG_app *app = g_10372924;
    int obj = app->m_c4;
    s_LM_mat *mat = faces[0].m_138;
    sprintf(app->m_text, "%s - density: %3.3f", *(char **)(mat->m_18 + 8) + 8, mat->m_density);
    SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_ADDSTRING, 0, (LPARAM)g_10372924->m_text);
    int cnt = SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_GETCOUNT, 0, (LPARAM)g_10372924->m_text);
    if (cnt != -1 && cnt > 0)
        SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_SETCURSEL, cnt - 1, 0);
    LOG_1006f590();
    unsigned int max = 0;
    unsigned int i;
    for (i = 0; i < n; i++) {
        if (faces[i].m_tex == 0xffffffff) {
            faces[i].m_tex = 0;
            if (!(g_10372924->m_flags & 0x40000000))
                MessageBoxA(g_10372924->m_0, "fac->tex_id == 0xffffffff", "Error", 0);
        }
        if (faces[i].m_tex > max)
            max = faces[i].m_tex;
    }
    max++;
    for (unsigned int t = 0; t < max; t++) {
        g_10372924->m_74 = LOG_NewPage();
        obj = g_10372924->m_c4;
        unsigned int sub = 0;
        int done = 0;
        s_UWpatch *f = faces;
        for (unsigned int k = 0; k < n; k++, f++) {
            if (g_10372924->m_flags & 2)
                break;
            if (f->m_tex == t) {
                f->m_page = g_10372924->m_74;
                if (g_10372924->m_74->Add(f)) {
                    if (!(g_10372924->m_flags & 0x40000000) || (f->m_flags & 0x10) || (g_10372924->m_flags & 0x40)) {
                        if (g_10372924->m_70) {
                            s_UWpatch *p = g_10372924->m_70->m_f;
                            for (unsigned int a = 0; a < g_10372924->m_70->m_n; a++, p++)
                                p->m_flags &= 0xffffff3f;
                        }
                        ulong now = GetTickCount();
                        if (now - g_10372924->m_time >= 500) {
                            sprintf(g_10372924->m_text, "Computing light data (%d/%d)", g_10372924->m_5c, *g_10372924->m_6c);
                            LOG_SetDlgText(g_10372924->m_dlg, g_10372924->m_text);
                            g_10372924->m_time = now;
                        }
                        LOG_10077be0(done, f);
                        g_10372924->m_5c++;
                        (*(int *)((char *)g_10372924 + 0x124))++;
                        done++;
                        f->m_14c->m_20 = k;
                    }
                    g_10372924->m_c0[obj]->m_48[sub] = g_10372924->m_74;
                }
                else
                    MessageBoxA(g_10372924->m_dlg, "Error adding triangle to lightmap.", "Error", 0);
            }
            sub++;
            if (sub >= g_10372924->m_c0[obj]->m_30) {
                obj++;
                sub = 0;
            }
        }
    }
    g_10372924->m_c4 = obj;
    LOG_1007d4f0(faces[0].m_138, faces, n);
}

// STUB: LOGS 0x1007d070 register allocation
int LOG_1007d070(HANDLE h, c_LM_page *p)
{
    ulong w0 = 0;
    WriteFile(h, &p->m_w, 4, &w0, 0);
    ulong w = 0;
    WriteFile(h, &p->m_h, 4, &w, 0);
    w = 0;
    unsigned int *num = &p->m_n;
    WriteFile(h, num, 4, &w, 0);
    char **arr = p->m_arr;
    for (unsigned int i = 0; i < *num; i++, arr++) {
        w = 0;
        WriteFile(h, *arr + 0x20, 4, &w, 0);
        w = 0;
        WriteFile(h, *arr + 4, 4, &w, 0);
        w = 0;
        WriteFile(h, *arr + 8, 4, &w, 0);
        w = 0;
        WriteFile(h, *arr + 0xc, 4, &w, 0);
        w = 0;
        WriteFile(h, *arr + 0x10, 4, &w, 0);
        w = 0;
        WriteFile(h, *arr + 0x14, 4, &w, 0);
        w = 0;
        WriteFile(h, *arr + 0x18, 4, &w, 0);
        LONG hi = 0;
        DWORD pos = SetFilePointer(h, 0, &hi, FILE_END);
        w = 0;
        WriteFile(h, *arr + 0x58, 4, &w, 0);
        unsigned char *d = *(unsigned char **)(*arr + 0x54);
        w = 0;
        WriteFile(h, d, 7, &w, 0);
        unsigned int chans = d[0];
        unsigned int rows = *(unsigned short *)(d + 5);
        d += 7;
        w = 0;
        WriteFile(h, d, chans, &w, 0);
        d += chans;
        for (unsigned int j = 0; j < rows; j++) {
            unsigned int len = *(unsigned short *)d;
            w = 0;
            WriteFile(h, d, 2, &w, 0);
            d += 2;
            if (len) {
                ulong total = len * chans;
                char *buf = (char *)HeapAlloc(g_110cb9f0, 0, total);
                unsigned int k = 0;
                for (unsigned int a = 0; a < chans; a++) {
                    unsigned char *src = d + a;
                    for (unsigned int m = len; m; m--) {
                        buf[k++] = *src;
                        src += chans;
                    }
                }
                int left = total;
                if (left) {
                    int off = 0;
                    do {
                        char *q = buf + off;
                        char c = LOG_1007d000(q, off, &left);
                        w = 0;
                        WriteFile(h, &c, 1, &w, 0);
                        if ((signed char)c < 0) {
                            c = -c;
                            w = 0;
                            WriteFile(h, q, (signed char)c, &w, 0);
                        }
                        else {
                            w = 0;
                            WriteFile(h, q, 1, &w, 0);
                        }
                        off += (signed char)c;
                    } while (left);
                }
                if (buf)
                    HeapFree(g_110cb9f0, 0, buf);
            }
            d += len * chans;
            if (j < rows - 1) {
                unsigned char b;
                do {
                    b = *d;
                    w = 0;
                    WriteFile(h, &b, 1, &w, 0);
                    d++;
                } while (b == 0x80 || b == 0x7f);
            }
        }
        hi = 0;
        DWORD end = SetFilePointer(h, 0, &hi, FILE_END);
        hi = 0;
        SetFilePointer(h, pos, &hi, FILE_BEGIN);
        ulong size = end - pos - 4;
        w = 0;
        WriteFile(h, &size, 4, &w, 0);
        hi = 0;
        SetFilePointer(h, 0, &hi, FILE_END);
    }
    return 1;
}

static __forceinline void LOG_DeletePage(c_LM_page *p)
{
    if (p) {
        if (p->m_arr) {
            HeapFree(g_110cb9f0, 0, p->m_arr);
            p->m_arr = 0;
        }
        if (p->m_next)
            p->m_next->m_prev = p->m_prev;
        else
            g_10372924->m_pageLast = p->m_prev;
        if (p->m_prev)
            p->m_prev->m_next = p->m_next;
        else
            g_10372924->m_page = p->m_next;
        operator delete(p);
    }
}

// STUB: LOGS 0x1007d4f0 register allocation
int LOG_1007d4f0(s_LM_mat *mat0, s_UWpatch *faces, unsigned int n)
{
    s_LMG_app *app = g_10372924;
    if (app->m_flags & 2)
        return 0;
    if ((app->m_flags & 0x40000000) && !(app->m_flags & 0x40))
        return 1;
    unsigned int max = 0;
    unsigned int i;
    for (i = 0; i < n; i++)
        if (faces[i].m_tex > max)
            max = faces[i].m_tex;
    s_LM_mat *mat = faces[0].m_138;
    char path[260];
    sprintf(path, "%s\\%08X_%08X%08X.ldt", app->m_dir, mat->m_0, mat->m_c, mat->m_8);
    max++;
    HANDLE h = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, 0);
    ulong written;
    ulong hdr;
    if (h == INVALID_HANDLE_VALUE) {
        HANDLE h2 = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
        if (h2 != INVALID_HANDLE_VALUE) {
            CloseHandle(h2);
            MessageBoxA(g_10372924->m_0, "Read Only file. Nic z toho nebude...", "Error", 0);
            MessageBoxA(g_1036f8a0->GetWnd(), path, "Error", 0);
            g_10372924->m_flags |= 2;
        }
        else {
            MessageBoxA(g_1036f8a0->GetWnd(), "Can't create file", "Error", 0);
            MessageBoxA(g_1036f8a0->GetWnd(), path, "Error", 0);
        }
        h = 0;
    }
    else if (h) {
        hdr = max | 0xfffe0000;
        written = 0;
        WriteFile(h, &hdr, 4, &written, 0);
    }
    for (unsigned int t = 0; t < max; t++) {
        s_UWpatch *f = faces;
        for (i = 0; i < n; i++, f++)
            if (f->m_tex == t)
                break;
        if (i >= n)
            continue;
        LONG hi = 0;
        DWORD pos = SetFilePointer(h, 0, &hi, FILE_END);
        hi = 0;
        written = 0;
        WriteFile(h, &hi, 4, &written, 0);
        LOG_1007d070(h, f->m_page);
        c_LM_page *p = f->m_page;
        if (--p->m_refs == 0)
            LOG_DeletePage(p);
        f->m_page = 0;
        hi = 0;
        DWORD end = SetFilePointer(h, 0, &hi, FILE_END);
        ulong size = end + (4 - pos);
        hi = 0;
        SetFilePointer(h, pos, &hi, FILE_BEGIN);
        written = 0;
        WriteFile(h, &size, 4, &written, 0);
        hi = 0;
        SetFilePointer(h, 0, &hi, FILE_END);
    }
    if (h)
        CloseHandle(h);
    return 1;
}

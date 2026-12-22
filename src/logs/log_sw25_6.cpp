// logs.dll: "bCustTrackBar" window class, a track bar with keys.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

typedef unsigned long ulong;

void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
void LOG_10130670(void *p, ulong n); // 0x10130670

extern char g_102411a0[];

struct s_TBkey {
    int m_pos;                  // +0x00
    int m_sel;                  // +0x04
    int m_old;                  // +0x08
};

class c_TBkeys {
public:
    s_TBkey **m_p;              // +0x00
    ulong m_cap;                // +0x04
    ulong m_n;                  // +0x08

    c_TBkeys()
    {
        m_cap = 0;
        m_n = 0;
        m_p = 0;
    }
    inline int Find(int v)
    {
        for (ulong i = 0; i < m_n; i++) {
            if (m_p[i]->m_old == v)
                return i;
        }
        return -1;
    }
    inline s_TBkey *&operator[](ulong i) { return m_p[i]; }
    inline ulong Add(s_TBkey *k)
    {
        if (m_n >= m_cap) {
            if (!Resize(m_cap + 0x40, 1))
                return 0;
        }
        m_p[m_n] = k;
        m_n++;
        return m_n;
    }
    inline ulong Remove(ulong i)
    {
        if (i >= m_n)
            return 0;
        LOG_1012ef80(&m_p[i], &m_p[i + 1], m_n * 4 - i * 4);
        m_n--;
        LOG_10130670(&m_p[m_n], 4);
        return m_n;
    }
    inline void Clear()
    {
        m_n = 0;
        LOG_10130670(m_p, m_cap * 4);
    }
    int Resize(ulong n, int keep); // 0x10125e10
};

struct s_TBar {
    int m_min;                  // +0x00
    int m_max;                  // +0x04
    int m_pos;                  // +0x08
    int m_moved;                // +0x0c
    c_TBkeys m_keys;            // +0x10
    HWND m_left;                // +0x1c
    HWND m_right;               // +0x20
    HWND m_text;                // +0x24
};

struct s_TBdrag {
    int m_on;                   // +0x00
    POINT m_start;              // +0x04
    POINT m_cur;                // +0x0c
    POINT m_14;                 // +0x14
    int m_text;                 // +0x1c
    int m_keys;                 // +0x20
    int m_24;                   // +0x24
};

int LOG_10124bb0(HWND h); // 0x10124bb0
LRESULT __stdcall LOG_10124730(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x10124730
int LOG_10125700(HWND h, UINT msg, int w, int l); // 0x10125700
int LOG_101259c0(HWND h, int pos, int notify); // 0x101259c0
int LOG_10125ba0(HWND h, int x, int y, int *idx, int near_); // 0x10125ba0

// FUNCTION: LOGS 0x10124a50
int LOG_10124a50(HWND h, LPARAM l)
{
    char buf[256];
    s_TBar *t = new s_TBar;
    t->m_min = 0;
    t->m_max = 100;
    t->m_pos = 0;
    t->m_moved = 0;
    SetWindowLongA(h, 0, (LONG)t);
    HINSTANCE inst = (HINSTANCE)GetWindowLongA(h, GWL_HINSTANCE);
    t->m_left = CreateWindowExA(0, "Button", "<", 0x50008000, 2, 2, 0x14, 0xe, h, 0, inst, 0);
    SetWindowLongA(t->m_left, GWL_ID, 0x4d2);
    t->m_text = CreateWindowExA(0, "Static", g_102411a0, 0x50800101, 0x16, 2, 0x3c, 0xe, h, 0, inst, 0);
    SetWindowLongA(t->m_text, GWL_ID, 0x4d4);
    t->m_right = CreateWindowExA(0, "Button", ">", 0x50008000, 0x52, 2, 0x14, 0xe, h, 0, inst, 0);
    SetWindowLongA(t->m_right, GWL_ID, 0x4d3);
    sprintf(buf, "%d / %d", t->m_min, t->m_max - t->m_min);
    SendMessageA(t->m_text, WM_SETTEXT, 0, (LPARAM)buf);
    s_TBdrag *d = new s_TBdrag;
    d->m_on = 0;
    d->m_start.x = 0;
    d->m_start.y = 0;
    d->m_text = 0;
    d->m_keys = 0;
    d->m_24 = 0;
    SetWindowLongA(h, 4, (LONG)d);
    return 0;
}

// FUNCTION: LOGS 0x10124ee0
int LOG_10124ee0(HWND h, WPARAM w, LPARAM l)
{
    RECT rc;
    POINT pt;
    int idx;
    int sel = 1;
    int any = 0;
    ulong i;
    if (GetClientRect(h, &rc)) {
        GetCursorPos(&pt);
        ScreenToClient(h, &pt);
        if (pt.x >= rc.left && pt.x <= rc.right && pt.y >= rc.top + 10 && pt.y <= rc.bottom) {
            s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
            s_TBdrag *d = (s_TBdrag *)GetWindowLongA(h, 4);
            LOG_10125ba0(h, pt.x, pt.y, &idx, 1);
            if (!(w & 8)) {
                if (idx == -1 || !t->m_keys.m_p[idx]->m_sel) {
                    for (i = 0; i < t->m_keys.m_n; i++)
                        t->m_keys.m_p[i]->m_sel = 0;
                    d->m_24 = 0;
                }
            } else {
                if (idx != -1 && t->m_keys.m_p[idx]->m_sel)
                    sel = 0;
            }
            if (idx != -1) {
                t->m_keys.m_p[idx]->m_sel = sel;
                for (i = 0; i < t->m_keys.m_n; i++) {
                    if (t->m_keys.m_p[i]->m_sel) {
                        any = 1;
                        break;
                    }
                }
                d->m_24 = any;
            }
            SetCapture(h);
            d->m_on = 1;
            d->m_keys = 1;
            GetCursorPos(&d->m_start);
            d->m_cur = d->m_start;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10125060
int LOG_10125060(HWND h, WPARAM w, LPARAM l)
{
    char buf[256];
    POINT p;
    int idx;
    p.x = l & 0xffff;
    p.y = (ulong)l >> 16;
    HMENU menu = CreatePopupMenu();
    int pos = LOG_10125ba0(h, p.x, p.y, &idx, 1);
    if (idx != -1) {
        sprintf(buf, "Key %d", pos);
        AppendMenuA(menu, MF_DISABLED, 0, buf);
        AppendMenuA(menu, MF_SEPARATOR, 0, 0);
        AppendMenuA(menu, MF_STRING, 0x8011, "Delete Key");
        GetCursorPos(&p);
        if (TrackPopupMenu(menu, TPM_RETURNCMD, p.x, p.y, 0, h, 0) == 0x8011)
            SendMessageA(GetParent(h), 0x800e, pos, l);
        DestroyMenu(menu);
        return 1;
    }
    return 0;
}

static inline void TB_Command(HWND h, int id, int code)
{
    POINT p;
    int x;
    if (id == 0x8011)
        Sleep(0);
    if (code == 0) {

        s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
        switch (id) {

        case 0x4d4: {
            SendMessageA(t->m_text, 0xf4, 0x50000000, 1);
            SetCapture(h);
            s_TBdrag *d = (s_TBdrag *)GetWindowLongA(h, 4);
            d->m_on = 1;
            d->m_text = 1;
            GetCursorPos(&d->m_start);
            d->m_cur = d->m_start;
            d->m_14 = d->m_start;
            ScreenToClient(t->m_text, &d->m_14);
            break;
        }
        case 0x4d3:
            SendMessageA(t->m_right, 0xf4, 0x50000000, 1);
            if (t->m_pos < t->m_max)
                x = LOG_101259c0(h, t->m_pos + 1, 1);
            else
                x = LOG_101259c0(h, t->m_min, 1);
            GetCursorPos(&p);
            SetCursorPos(p.x + x, p.y);
            break;
        case 0x4d2:
            SendMessageA(t->m_left, 0xf4, 0x50000000, 1);
            if (t->m_pos > t->m_min)
                x = LOG_101259c0(h, t->m_pos - 1, 1);
            else
                x = LOG_101259c0(h, t->m_max, 1);
            GetCursorPos(&p);
            SetCursorPos(p.x + x, p.y);
            break;
        }
    }
}

// STUB: LOGS 0x10125170 HIWORD test folded to test imm, switch value not copied
int LOG_10125170(HWND h, WPARAM w, LPARAM l)
{
    TB_Command(h, LOWORD(w), HIWORD(w));
    return 0;
}

// STUB: LOGS 0x10125640 register order: ecx/eax for the key array pointer
void LOG_10125640(HWND h, WPARAM w, LPARAM l)
{
    s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
    s_TBdrag *d = (s_TBdrag *)GetWindowLongA(h, 4);
    if (d->m_on) {
        d->m_on = 0;
        d->m_text = 0;
        d->m_keys = 0;
        ReleaseCapture();
    }
    if (t->m_moved) {
        c_TBkeys *k = &t->m_keys;
        if (SendMessageA(GetParent(h), 0x8010, (WPARAM)k, 0)) {
            for (ulong i = 0; i < t->m_keys.m_n; i++) {
                s_TBkey *q = (*k)[i];
                int v = q->m_pos;
                if (q->m_old != v) {
                    if (k->Find(v) != -1) {
                        LOG_10125700(h, 0x8009, v, 1);
                        i--;
                    }
                }
            }
        }
        t->m_moved = 0;
    }
}

// STUB: LOGS 0x10125700 result kept in edi/stack instead of ebx, merged remove tails
int LOG_10125700(HWND h, UINT msg, int w, int l)
{
    RECT r;
    ulong i;
    int res = 0;
    s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
    switch (msg) {
    case 0x8001:
        t->m_min = w;
        break;
    case 0x8002:
        t->m_max = w;
        break;
    case 0x8003:
        t->m_min = w;
        t->m_max = l;
        break;
    case 0x8004:
        LOG_101259c0(h, w, l);
        break;
    case 0x8005:
        return t->m_min;
    case 0x8006:
        return t->m_max;
    case 0x8007:
        return t->m_pos;
    case 0x8008: {
        s_TBkey *k = new s_TBkey;
        k->m_pos = w;
        k->m_sel = 0;
        res = t->m_keys.Add(k);
        break;
    }
    case 0x8009:
        if (l == 0) {
            for (i = 0; i < t->m_keys.m_n; i++) {
                if (t->m_keys.m_p[i]->m_pos == w) {
                    delete t->m_keys.m_p[i];
                    res = t->m_keys.Remove(i);
                    break;
                }
            }
        } else {
            for (i = 0; i < t->m_keys.m_n; i++) {
                if (t->m_keys.m_p[i]->m_old == w) {
                    delete t->m_keys.m_p[i];
                    res = t->m_keys.Remove(i);
                    break;
                }
            }
        }
        break;
    case 0x800a:
        for (i = 0; i < t->m_keys.m_n; i++) {
            if (t->m_keys.m_p[i]->m_pos == t->m_pos)
                return t->m_pos;
        }
        return 0x80000001;
    case 0x800b:
        t->m_keys.Clear();
        t->m_min = w;
        t->m_max = l;
        LOG_101259c0(h, w, 1);
        break;
    case 0x800c: {
        ulong n = 0;
        int *out = (int *)w;
        for (i = 0; i < t->m_keys.m_n; i++) {
            if (t->m_keys.m_p[i]->m_sel) {
                if (w && n < (ulong)l)
                    *out++ = t->m_keys.m_p[i]->m_pos;
                n++;
            }
        }
        return n;
    }
    default:
        return 0;
    }
    GetClientRect(h, &r);
    InvalidateRect(h, &r, 1);
    LOG_10124bb0(h);
    return res;
}

// FUNCTION: LOGS 0x101259c0
int LOG_101259c0(HWND h, int pos, int notify)
{
    char buf[256];
    RECT r;
    s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
    int old = t->m_pos;
    if (!GetClientRect(h, &r))
        return 1;
    if (pos > t->m_max)
        pos = t->m_max;
    if (pos < t->m_min)
        pos = t->m_min;
    float step = (float)(r.right - r.left - 0x68) / (ulong)(t->m_max - t->m_min + 1);
    int x = (int)((float)(pos - t->m_min) * step) + 2;
    if (old > pos) {
        SetWindowPos(t->m_left, 0, x, 2, 0, 0, 0x2255);
        x += 0x14;
        SetWindowPos(t->m_text, 0, x, 2, 0, 0, 0x2255);
        x += 0x3c;
        SetWindowPos(t->m_right, 0, x, 2, 0, 0, 0x2255);
    } else {
        x += 0x50;
        SetWindowPos(t->m_right, 0, x, 2, 0, 0, 0x2255);
        x -= 0x3c;
        SetWindowPos(t->m_text, 0, x, 2, 0, 0, 0x2255);
        x -= 0x14;
        SetWindowPos(t->m_left, 0, x, 2, 0, 0, 0x2255);
    }
    t->m_pos = pos;
    sprintf(buf, "%d / %d", pos, t->m_max - t->m_min);
    SendMessageA(t->m_text, WM_SETTEXT, 0, (LPARAM)buf);
    if (notify)
        SendMessageA(h, 0x800d, pos, old);
    GetClientRect(h, &r);
    InvalidateRect(h, &r, 1);
    LOG_10124bb0(h);
    return (int)((float)(pos - old) * step + 0.5f);
}

static inline int TB_Tolerance(HWND h)
{
    RECT r;
    s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
    if (!GetClientRect(h, &r))
        return 1;
    float f = (float)(r.right - r.left - 4) / (ulong)(t->m_max - t->m_min + 1);
    if (f > 1.0f)
        return 0;
    return (int)(1.0f / f * 2.0f);
}

// STUB: LOGS 0x10125ba0 ebx/ebp saved at entry, best kept in another slot
int LOG_10125ba0(HWND h, int x, int y, int *idx, int near_)
{
    RECT r;
    s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
    int best = t->m_min;
    int bi;
    if (!GetClientRect(h, &r))
        return 1;
    x -= 4;
    int pos = (int)((float)x / ((float)(r.right - r.left - 4) / (ulong)(t->m_max - t->m_min + 1))) + t->m_min;
    if (!near_) {
        if (idx) {
            *idx = -1;
            for (ulong i = 0; i < t->m_keys.m_n; i++) {
                if (t->m_keys.m_p[i]->m_pos == pos) {
                    *idx = i;
                    return pos;
                }
            }
        }
        return pos;
    }
    int tol = TB_Tolerance(h);
    if (idx)
        *idx = -1;
    int found = 0;
    for (ulong j = 0; j < t->m_keys.m_n; j++) {
        int v = t->m_keys.m_p[j]->m_pos;
        if (v >= pos - tol && v <= pos + tol && abs(pos - v) <= abs(pos - best)) {
            best = v;
            bi = j;
            found = 1;
        }
    }
    if (found) {
        if (idx)
            *idx = bi;
        return best;
    }
    return pos;
}

// FUNCTION: LOGS 0x10125d80
int InitTrackBarControl(HINSTANCE inst)
{
    LOGBRUSH lb;
    WNDCLASSEXA wc;
    lb.lbColor = GetSysColor(COLOR_BTNFACE);
    lb.lbStyle = 0;
    lb.lbHatch = 5;
    wc.cbSize = sizeof(wc);
    wc.style = 0;
    wc.lpfnWndProc = LOG_10124730;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 8;
    wc.hInstance = inst;
    wc.hIcon = 0;
    wc.hCursor = 0;
    wc.hbrBackground = CreateBrushIndirect(&lb);
    wc.lpszMenuName = 0;
    wc.lpszClassName = "bCustTrackBar";
    wc.hIconSm = 0;
    return RegisterClassExA(&wc) != 0;
}

// FUNCTION: LOGS 0x10125e10
int c_TBkeys::Resize(ulong n, int keep)
{
    if (n == m_cap) {
        if (!keep)
            m_n = 0;
        return 1;
    }
    s_TBkey **p;
    if (n) {
        p = (s_TBkey **)new char[n * 4 + 4];
        if (!p)
            return 0;
        if (keep) {
            int c = n < m_cap ? n : m_cap;
            for (int i = 0; i < c; i++)
                p[i] = m_p[i];
            if (m_n > n)
                m_n = n;
        } else
            m_n = 0;
    } else
        p = 0;
    delete m_p;
    m_cap = n;
    m_p = p;
    return 1;
}

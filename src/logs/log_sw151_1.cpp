// logs.dll: "bCustTrackBar" window procedure, painting and dragging.
#include <windows.h>
#include <stdio.h>

typedef unsigned long ulong;

void LOG_1012ef80(void *d, void *s, ulong n); // 0x1012ef80
void LOG_10130670(void *p, ulong n); // 0x10130670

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

    inline ulong Remove(ulong i)
    {
        if (i >= m_n)
            return 0;
        LOG_1012ef80(&m_p[i], &m_p[i + 1], m_n * 4 - i * 4);
        m_n--;
        LOG_10130670(&m_p[m_n], 4);
        return m_n;
    }
};

struct s_free10 {
    int _00[4];
    void *m_10;                 // +0x10
    void M_10124ba0(); // 0x10124ba0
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
    ~s_TBar() { ((s_free10 *)this)->M_10124ba0(); }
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

int LOG_10124a50(HWND h, LPARAM l); // 0x10124a50
int LOG_10124bb0(HWND h); // 0x10124bb0
int LOG_10124ee0(HWND h, WPARAM w, LPARAM l); // 0x10124ee0
int LOG_10125060(HWND h, WPARAM w, LPARAM l); // 0x10125060
int LOG_10125170(HWND h, WPARAM w, LPARAM l); // 0x10125170
int LOG_101252e0(HWND h, WPARAM w, LPARAM l); // 0x101252e0
void LOG_10125640(HWND h, WPARAM w, LPARAM l); // 0x10125640
int LOG_10125700(HWND h, UINT msg, int w, int l); // 0x10125700
int LOG_10125ba0(HWND h, int x, int y, int *idx, int near_); // 0x10125ba0

// FUNCTION: LOGS 0x10124730
LRESULT __stdcall LOG_10124730(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    RECT rc;
    RECT rc2;
    switch (msg) {
    case WM_SETFOCUS:
        Sleep(0);
        break;
    case WM_DESTROY: {
        s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
        for (ulong i = t->m_keys.m_n; i > 0; i--) {
            delete t->m_keys.m_p[0];
            t->m_keys.Remove(0);
        }
        s_TBdrag *d = (s_TBdrag *)GetWindowLongA(h, 4);
        delete t;
        delete d;
        break;
    }
    case WM_CREATE:
        return LOG_10124a50(h, l);
    case WM_PAINT:
        return LOG_10124bb0(h);
    case WM_KEYDOWN:
        Sleep(0);
        break;
    case WM_SETFONT: {
        s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
        SendMessageA(t->m_left, WM_SETFONT, w, l);
        SendMessageA(t->m_right, WM_SETFONT, w, l);
        SendMessageA(t->m_text, WM_SETFONT, w, l);
        break;
    }
    case WM_COMMAND:
        return LOG_10125170(h, w, l);
    case WM_LBUTTONUP:
        LOG_10125640(h, w, l);
        break;
    case WM_LBUTTONDOWN: {
        LOG_10124ee0(h, w, l);
        GetClientRect(h, &rc2);
        InvalidateRect(h, &rc2, 1);
        LOG_10124bb0(h);
        break;
    }
    case WM_MOUSEMOVE:
        if (LOG_101252e0(h, w, l)) {
            GetClientRect(h, &rc);
            InvalidateRect(h, &rc, 1);
            LOG_10124bb0(h);
        }
        break;
    case WM_RBUTTONDOWN:
        LOG_10125060(h, w, l);
        break;
    case 0x800d:
        SendMessageA(GetParent(h), msg, w, l);
        break;
    case 0x8001:
    case 0x8002:
    case 0x8003:
    case 0x8004:
    case 0x8005:
    case 0x8006:
    case 0x8007:
    case 0x8008:
    case 0x8009:
    case 0x800a:
    case 0x800b:
    case 0x800c:
        return LOG_10125700(h, msg, w, l);
    default:
        return DefWindowProcA(h, msg, w, l);
    }
    return 1;
}

// FUNCTION: LOGS 0x10124bb0
int LOG_10124bb0(HWND h)
{
    RECT rc;
    RECT upd;
    PAINTSTRUCT ps;
    LOGBRUSH lb;
    if (!GetWindowRect(h, &rc))
        return 1;
    GetUpdateRect(h, &upd, 0);
    HDC dc = BeginPaint(h, &ps);
    int cx = rc.right - rc.left;
    int cy = rc.bottom - rc.top;
    HPEN light = CreatePen(PS_SOLID, 0, 0xeeeeee);
    HPEN dark = CreatePen(PS_SOLID, 0, 0x555555);
    HPEN red = CreatePen(PS_SOLID, 0, 0x7777ee);
    SelectObject(dc, light);
    MoveToEx(dc, cx - 1, 0, 0);
    LineTo(dc, cx - 1, cy - 1);
    LineTo(dc, 0, cy - 1);
    SelectObject(dc, dark);
    LineTo(dc, 0, 0);
    LineTo(dc, cx - 1, 0);
    int mid = cy / 2;
    MoveToEx(dc, 1, mid + 1, 0);
    LineTo(dc, cx - 1, mid + 1);
    SelectObject(dc, light);
    MoveToEx(dc, 1, mid - 1, 0);
    LineTo(dc, cx - 1, mid - 1);
    s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
    lb.lbColor = 0xee7777;
    lb.lbHatch = 5;
    lb.lbStyle = 0;
    HBRUSH blue = CreateBrushIndirect(&lb);
    lb.lbColor = 0xeeeeee;
    lb.lbHatch = 5;
    lb.lbStyle = 0;
    HBRUSH white = CreateBrushIndirect(&lb);
    SelectObject(dc, dark);
    SelectObject(dc, blue);
    float step = (float)(rc.right - rc.left - 4) / (ulong)(t->m_max - t->m_min + 1);
    int top = (rc.bottom - rc.top) / 2 + 2;
    int bottom = top + 0xe;
    for (ulong i = 0; i < t->m_keys.m_n; i++) {
        s_TBkey *k = t->m_keys.m_p[i];
        if (k->m_pos >= t->m_min && k->m_pos <= t->m_max) {
            int x = (int)((float)(k->m_pos - t->m_min) * step + 4.0f);
            RECT e;
            e.left = x - 2;
            e.right = x + 3;
            if (k->m_sel) {
                SelectObject(dc, white);
                Ellipse(dc, e.left, top, e.right, bottom);
                SelectObject(dc, blue);
            } else {
                Ellipse(dc, e.left, top, e.right, bottom);
            }
        }
    }
    SelectObject(dc, red);
    int px = (int)((float)(t->m_pos - t->m_min) * step + 4.0f);
    MoveToEx(dc, px, top, 0);
    LineTo(dc, px, bottom);
    DeleteObject(red);
    DeleteObject(dark);
    DeleteObject(light);
    DeleteObject(blue);
    DeleteObject(white);
    EndPaint(h, &ps);
    return 0;
}

static __forceinline void TB_SaveOld(c_TBkeys *k)
{
    for (ulong i = 0; i < k->m_n; i++)
        k->m_p[i]->m_old = k->m_p[i]->m_pos;
}

// FUNCTION: LOGS 0x101252e0
int LOG_101252e0(HWND h, WPARAM w, LPARAM l)
{
    char buf[256];
    RECT rc;
    POINT p;
    POINT q;
    s_TBar *t = (s_TBar *)GetWindowLongA(h, 0);
    s_TBdrag *d = (s_TBdrag *)GetWindowLongA(h, 4);
    if (!d->m_on)
        return 0;
    if (d->m_text) {
        if (!GetClientRect(h, &rc))
            return 0;
        int cx = rc.right - rc.left - 0x68;
        p.x = ((POINTS *)&l)->x;
        p.y = ((POINTS *)&l)->y;
        float step = (float)cx / (ulong)(t->m_max - t->m_min + 1);
        int pos = LOG_10125ba0(h, p.x, p.y, 0, 0);
        if (pos < t->m_min)
            pos = t->m_min;
        else if (pos > t->m_max)
            pos = t->m_max;
        else if (pos == t->m_pos)
            return 0;
        int x = (int)((float)(pos - t->m_min) * step) + 2;
        int old = t->m_pos;
        t->m_pos = pos;
        if (old > pos) {
            SetWindowPos(t->m_left, 0, x, 2, 0, 0, 0x245);
            x += 0x14;
            SetWindowPos(t->m_text, 0, x, 2, 0, 0, 0x245);
            x += 0x3c;
            SetWindowPos(t->m_right, 0, x, 2, 0, 0, 0x245);
        } else {
            x += 0x50;
            SetWindowPos(t->m_right, 0, x, 2, 0, 0, 0x245);
            x -= 0x3c;
            SetWindowPos(t->m_text, 0, x, 2, 0, 0, 0x245);
            x -= 0x14;
            SetWindowPos(t->m_left, 0, x, 2, 0, 0, 0x245);
        }
        sprintf(buf, "%d / %d", pos, t->m_max - t->m_min);
        SendMessageA(t->m_text, WM_SETTEXT, 0, (LPARAM)buf);
        SendMessageA(h, 0x800d, pos, old);
        return 1;
    }
    if (d->m_keys && d->m_24) {
        p.x = ((POINTS *)&l)->x;
        p.y = ((POINTS *)&l)->y;
        q = d->m_cur;
        ScreenToClient(h, &q);
        int from = LOG_10125ba0(h, q.x, q.y, 0, 0);
        int to = LOG_10125ba0(h, p.x, p.y, 0, 0);
        if (to != from) {
            ulong i;
            if (!t->m_moved) {
                t->m_moved = 1;
                TB_SaveOld(&t->m_keys);
            }
            int size = t->m_keys.m_n * sizeof(int) + 2 * sizeof(int);
            int *out = (int *)operator new(size);
            int n = 0;
            for (i = 0; i < t->m_keys.m_n; i++) {
                if (t->m_keys.m_p[i]->m_sel)
                    out[2 + n++] = t->m_keys.m_p[i]->m_pos;
            }
            out[1] = n;
            out[0] = to - from;
            if (SendMessageA(GetParent(h), 0x800f, (WPARAM)out, 0)) {
                for (i = 0; i < t->m_keys.m_n; i++) {
                    if (t->m_keys.m_p[i]->m_sel)
                        t->m_keys.m_p[i]->m_pos += to - from;
                }
            }
            delete out;
        }
        ClientToScreen(h, &p);
        d->m_cur.x = p.x;
        d->m_cur.y = p.y;
        return 1;
    }
    return 0;
}

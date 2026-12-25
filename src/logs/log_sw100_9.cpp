// logs.dll: light map viewer, window message loop (camera keys, face selection, rendering options).
#include <windows.h>
#include <string.h>

struct s_Item {
    unsigned int m_0;           // +0x00
    int _04[58];
    int m_ec;                   // +0xec
};

struct s_ItemIter {
    int m_state;                // +0x00
    unsigned int m_idx;         // +0x04
    unsigned int m_flags;       // +0x08
};

struct s_LMV_app {
    HWND m_hwnd;                // +0x00
    int _04[10];
    unsigned int m_2c;          // +0x2c
    int _30[9];
    float m_54;                 // +0x54
    float m_58;                 // +0x58
    int _5c[16];
    void *m_9c;                 // +0x9c
    int _a0[4];
    POINT m_b0;                 // +0xb0
    POINT m_b8;                 // +0xb8
};

struct s_LMG_app {
    int _00[19];
    unsigned int m_4c;          // +0x4c
};

extern s_LMG_app *g_10372924;
extern s_LMV_app *g_10372930;
extern int g_10373438[256];
extern int g_10373838;

s_Item *LOG_10086880(s_ItemIter *it, unsigned int flags); // 0x10086880
s_Item *LOG_10086980(s_ItemIter *it); // 0x10086980
void LOG_10086a90(); // 0x10086a90
void LOG_10086db0(); // 0x10086db0
void LOG_100870c0(); // 0x100870c0
void LOG_100871d0(); // 0x100871d0
void LOG_10087300(); // 0x10087300
void LOG_100874a0(); // 0x100874a0
void LOG_10088570(void *p); // 0x10088570
void LOG_10088600(); // 0x10088600
void LOG_100889e0(); // 0x100889e0
void LOG_10089f30(); // 0x10089f30
void LOG_1008b760(); // 0x1008b760

// marks the faces of one group (n = -1: faces without a group), clearing the old selection
static inline void LMV_SelectGroup(int n)
{
    s_ItemIter it1;
    s_ItemIter it2;
    s_Item *a = LOG_10086880(&it1, 1);
    s_Item *b = LOG_10086880(&it2, 0xb);
    for (; b; b = LOG_10086980(&it2))
        b->m_0 &= ~0x10;
    for (; a; a = LOG_10086980(&it1))
        if (a->m_ec == n)
            a->m_0 |= 0x10;
}

// STUB: LOGS 0x10088ac0 case block placement and memset scheduling
void LOG_10088ac0()
{
    int redraw = 1;
    MSG msg;
    while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) {
        if (g_10372930->m_2c & 0x20) {
            if (msg.message != WM_PAINT) {
                if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE)
                    g_10372930->m_2c |= 0x40;
                continue;
            }
        } else {
            switch (msg.message) {
            case WM_ACTIVATE:
                if (g_10372930->m_2c & 0x80) {
                    LOG_10088600();
                    ClipCursor(0);
                    g_10372930->m_2c &= ~0x80;
                    LOG_10088570(g_10372930->m_9c);
                }
                break;
            case WM_KEYUP:
                g_10373438[msg.wParam & 0xff] = 0;
                break;
            case WM_KEYDOWN:
                g_10373438[msg.wParam & 0xff] = 1;
                if (msg.wParam >= 0x30 && msg.wParam <= 0x39) {
                    LMV_SelectGroup(msg.wParam - 0x30);
                    LOG_1008b760();
                }
                switch (msg.wParam) {
                case 0xc0:
                    LMV_SelectGroup(-1);
                    LOG_1008b760();
                    break;
                case VK_ADD:
                    redraw = 0;
                    g_10372930->m_54 *= 1.1f;
                    break;
                case VK_SUBTRACT:
                    if (g_10372930->m_54 > 0.0001f)
                        g_10372930->m_54 *= 0.90909088f;
                default:
                    redraw = 0;
                    break;
                case VK_LEFT:
                case VK_UP:
                case VK_RIGHT:
                case VK_DOWN:
                    redraw = 0;
                    break;
                case 'M':
                    LOG_100870c0();
                    break;
                case 'F':
                    if (g_10372930->m_2c & 0x100)
                        g_10372930->m_2c &= ~0x100;
                    else
                        g_10372930->m_2c |= 0x100;
                    break;
                case 'B':
                    g_10372930->m_2c |= 2;
                    g_10372930->m_2c |= 1;
                    break;
                case 'R':
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        redraw = 0;
                        LOG_10089f30();
                    } else {
                        g_10372930->m_2c &= ~2;
                        g_10372930->m_2c |= 1;
                    }
                    break;
                case 'H':
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        if (GetKeyState(VK_SHIFT) & 0x8000) {
                            s_ItemIter it;
                            for (s_Item *p = LOG_10086880(&it, 0x10); p; p = LOG_10086980(&it)) {
                                unsigned int f = p->m_0;
                                if (f & 0x100) {
                                    f &= ~0x100;
                                    f |= 0x10;
                                } else
                                    f &= ~0x10;
                                p->m_0 = f;
                            }
                        } else {
                            s_ItemIter it;
                            for (s_Item *p = LOG_10086880(&it, 0xb); p; p = LOG_10086980(&it))
                                p->m_0 = (p->m_0 & ~0x10) | 0x100;
                        }
                    } else
                        redraw = 0;
                    break;
                case 'A':
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        s_ItemIter it;
                        for (s_Item *p = LOG_10086880(&it, 3); p; p = LOG_10086980(&it))
                            p->m_0 |= 0x10;
                    } else if (GetKeyState(VK_SHIFT) & 0x8000)
                        LOG_100871d0();
                    else
                        redraw = 0;
                    break;
                case 'O':
                    if (GetKeyState(VK_SHIFT) & 0x8000)
                        LOG_100874a0();
                    else {
                        g_10372930->m_2c &= ~1;
                        g_10372930->m_2c |= 2;
                    }
                    break;
                case 'N':
                    if (GetKeyState(VK_SHIFT) & 0x8000) {
                        if (g_10372930->m_2c & 8)
                            g_10372930->m_2c &= ~8;
                        else
                            g_10372930->m_2c |= 8;
                    } else {
                        if (g_10372930->m_2c & 4)
                            g_10372930->m_2c &= ~4;
                        else
                            g_10372930->m_2c |= 4;
                    }
                    break;
                case 'L':
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        if (g_10372930->m_2c & 0x10)
                            g_10372930->m_2c &= ~0x10;
                        else
                            g_10372930->m_2c |= 0x10;
                    } else {
                        if (g_10372930->m_2c & 0x200)
                            g_10372930->m_2c &= ~0x200;
                        else
                            g_10372930->m_2c |= 0x200;
                    }
                    break;
                case 'Z':
                    if (g_10372930->m_58 > 0.0001f)
                        g_10372930->m_58 *= 0.90909088f;
                    break;
                case 'X':
                    g_10372930->m_58 *= 1.1f;
                    break;
                case 'C':
                    redraw = 0;
                    if ((GetKeyState(VK_CONTROL) & 0x8000) && (GetKeyState(VK_SHIFT) & 0x8000)) {
                        g_10372924->m_4c |= 8;
                        memset(g_10373438, 0, 0x100);       // the original clears only the first 64 entries
                    } else {
                        LOG_10086db0();
                        memset(g_10373438, 0, 0x100);       // the original clears only the first 64 entries
                        redraw = 1;
                    }
                    break;
                case 'T':
                    LOG_10087300();
                    memset(g_10373438, 0, 0x100);       // the original clears only the first 64 entries
                    break;
                case 'D':
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        if (GetKeyState(VK_SHIFT) & 0x8000) {
                            if (g_10373838) {
                                g_10373838 = 0;
                                MessageBoxA(g_10372930->m_hwnd, "Directional light is ON.", "Info", MB_OK);
                            } else {
                                g_10373838 = 1;
                                MessageBoxA(g_10372930->m_hwnd, "Directional light is OFF.", "Info", MB_OK);
                            }
                        } else {
                            s_ItemIter it;
                            for (s_Item *p = LOG_10086880(&it, 0xb); p; p = LOG_10086980(&it))
                                p->m_0 &= ~0x10;
                        }
                    }
                    break;
                case 'I':
                    if ((GetKeyState(VK_CONTROL) & 0x8000) && (GetKeyState(VK_SHIFT) & 0x8000)) {
                        s_ItemIter it;
                        for (s_Item *p = LOG_10086880(&it, 3); p; p = LOG_10086980(&it)) {
                            unsigned int f = p->m_0;
                            if (f & 0x10)
                                f &= ~0x10;
                            else
                                f |= 0x10;
                            p->m_0 = f;
                        }
                    }
                    break;
                }
                if (redraw)
                    LOG_1008b760();
                break;
            case WM_MOUSEMOVE:
                if (g_10372930->m_2c & 0x80) {
                    LOG_10088600();
                    GetCursorPos(&g_10372930->m_b8);
                    LOG_10088600();
                    LOG_10088570(g_10372930->m_9c);
                }
                break;
            case WM_LBUTTONDOWN:
                LOG_10086a90();
                break;
            case WM_RBUTTONDOWN:
                if (!(g_10372930->m_2c & 0x80)) {
                    RECT rc;
                    GetClientRect(g_10372930->m_hwnd, &rc);
                    ClientToScreen(g_10372930->m_hwnd, (POINT *)&rc);
                    ClientToScreen(g_10372930->m_hwnd, (POINT *)&rc.right);
                    GetCursorPos(&g_10372930->m_b0);
                    GetCursorPos(&g_10372930->m_b8);
                    g_10372930->m_2c |= 0x80;
                    ClipCursor(&rc);
                    LOG_10088600();
                }
                break;
            case WM_RBUTTONUP:
                LOG_100889e0();
                break;
            }
        }
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
}

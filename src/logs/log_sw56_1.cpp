// logs.dll: model viewer window creation.
#include <windows.h>
#include <math.h>
#include <string.h>

extern HANDLE g_110cb9f0;
extern HINSTANCE g_110cb8ec;
extern int g_10373838;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_LMG_app {
    int _00[25];
    int m_64;                   // +0x64
    int _68[26];
    c_Vector3 m_d0;             // +0xd0
    c_Vector3 m_dc;             // +0xdc
};

struct s_LMV_buf {
    int m_size;                 // +0x00
    int _04;
    void *m_bits;               // +0x08
    int m_bytes;                // +0x0c
    int m_w;                    // +0x10
    int m_h;                    // +0x14
    int m_pitch;                // +0x18
};

struct s_LMV_app {
    HWND m_hwnd;                // +0x00
    int _04[8];
    float m_24;                 // +0x24
    float m_28;                 // +0x28
    int m_2c;                   // +0x2c
    RECT m_rect;                // +0x30
    float m_40;                 // +0x40
    float m_44;                 // +0x44
    float m_48;                 // +0x48
    float m_4c;                 // +0x4c
    float m_50;                 // +0x50
    float m_54;                 // +0x54
    float m_58;                 // +0x58
    int _5c[16];
    s_LMV_buf *m_9c;            // +0x9c
    void *m_a0;                 // +0xa0
    int _a4[7];
    float m_c0[16];             // +0xc0
    float m_100;                // +0x100
    int _104;

    s_LMV_app();
};

extern s_LMG_app *g_10372924;
extern s_LMV_app *g_10372930;

int __stdcall LOG_1008a460(void *a, int msg, int c, int d); // 0x1008a460
void LOG_10086bf0(const c_Vector3 *pa, const c_Vector3 *pb) throw(); // 0x10086bf0

inline s_LMV_app::s_LMV_app()
{
    memset(this, 0, sizeof(*this));
    m_a0 = operator new(g_10372924->m_64 * 4 + 4);
    g_10373838 = 0;
}

static inline s_LMV_buf *CreateBuf(int w, int h)
{
    s_LMV_buf *b = (s_LMV_buf *)HeapAlloc(g_110cb9f0, 0, sizeof(s_LMV_buf));
    memset(b, 0, sizeof(s_LMV_buf));
    b->m_size = sizeof(s_LMV_buf);
    b->m_w = w;
    b->m_h = h;
    b->m_pitch = w * 3;
    while (b->m_pitch & 3)
        b->m_pitch++;
    b->m_bytes = b->m_pitch * h;
    b->m_bits = HeapAlloc(g_110cb9f0, 0, b->m_bytes);
    memset(b->m_bits, 0, b->m_bytes);
    return b;
}

static inline void Perspective(float *m, float fov)
{
    memset(m, 0, 16 * sizeof(float));
    m[10] = -1.0000200271606445f;
    m[11] = -1.0f;
    m[14] = -0.020000198855996132f;
    m[5] = m[0] = 1.0f / (float)tan(fov * 0.008726646);
}

// STUB: LOGS 0x1008c170 99%: one fmul scheduled after mov ecx,0x10 in the inlined perspective matrix setup
void LOG_1008c170()
{
    g_10372930 = new s_LMV_app;
    g_10372930->m_54 = 6.7275f;
    g_10372930->m_2c = 1;
    g_10372930->m_58 = 0.5f;
    g_10372930->m_hwnd = CreateDialogParamA(g_110cb8ec, MAKEINTRESOURCEA(0x9f), 0, (DLGPROC)LOG_1008a460, 0);
    if (g_10372930->m_hwnd) {
        SetWindowLongA(g_10372930->m_hwnd, GWL_STYLE, GetWindowLongA(g_10372930->m_hwnd, GWL_STYLE) & 0xfff7ffff);
        SetWindowPos(g_10372930->m_hwnd, 0, 0, 0, 0x280, 0x1e0, SWP_NOMOVE);
        ShowWindow(g_10372930->m_hwnd, SW_SHOW);
        GetClientRect(g_10372930->m_hwnd, &g_10372930->m_rect);
        g_10372930->m_40 = (float)(g_10372930->m_rect.right - g_10372930->m_rect.left);
        g_10372930->m_44 = (float)(g_10372930->m_rect.bottom - g_10372930->m_rect.top);
        g_10372930->m_48 = g_10372930->m_40 * 0.5f;
        g_10372930->m_4c = g_10372930->m_44 * 0.5f;
        g_10372930->m_9c = CreateBuf((int)g_10372930->m_40, (int)g_10372930->m_44);
        g_10372930->m_50 = 0.99f;
        LOG_10086bf0(&g_10372924->m_d0, &g_10372924->m_dc);
        g_10372930->m_28 = 0.78539819f;
        g_10372930->m_24 = (float)atan(tan(g_10372930->m_28 * 0.5f) / (g_10372930->m_40 / g_10372930->m_44)) * 2.0f;
        Perspective(g_10372930->m_c0, g_10372930->m_24 * 0.5f);
        g_10372930->m_100 = g_10372930->m_c0[0];
    }
}

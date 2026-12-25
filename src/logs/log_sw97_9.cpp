// logs.dll: lightmap generator (LMG), dialog for the size of a texel.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_Vec3 {
    float x, y, z;
};

struct s_LMG_app {
    int _00[6];
    float m_18;                 // +0x18  size of a texel in x, y, z
    float m_1c;                 // +0x1c
    float m_20;                 // +0x20
    int _24[10];
    unsigned long m_flags;      // +0x4c
    int _50[16];
    int m_90;                   // +0x90  width of the check box
    int _94[21];
    s_Vec3 m_min;               // +0xe8
    s_Vec3 m_max;               // +0xf4
    int _100[12];
    char m_text[0x1000];        // +0x130
};

#define V8(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7();

class c_RenDev {
public:
    V8(v0) V8(v1) V8(v2)
    virtual HWND GetHwnd(); // +0x60
};

extern s_LMG_app *g_10372924;
extern c_RenDev *g_1036f8a0;

static __forceinline unsigned int Count(float len, float size)
{
    if (size <= 0.0f)
        return 0;
    float t = len / size;
    int n = (int)t;
    if (t - n >= 0.0001f)
        n++;
    return n;
}

static __forceinline void FloatStr(char *out, float v)
{
    char fmt[64];
    sprintf(fmt, "%%%d.%df", 5, 5);
    sprintf(out, fmt, v);
    int i = strlen(out) - 1;
    while (i && out[i] == '0') {
        i--;
        out[i + 1] = 0;
    }
    if (out[i] == '.')
        out[i] = 0;
}

// STUB: LOGS 0x1007c7b0 x87 handling of the three sizes, frame 0xc0 vs 0xb4 (emutest OK 43/62)
BOOL CALLBACK LOG_1007c7b0(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            if (g_10372924->m_18 > 0.0f && g_10372924->m_1c > 0.0f && g_10372924->m_20 > 0.0f) {
                if (IsDlgButtonChecked(hwnd, 0x420))
                    g_10372924->m_flags |= 0x80000000;
                else
                    g_10372924->m_flags &= 0x7fffffff;
                if (IsDlgButtonChecked(hwnd, 0x423))
                    g_10372924->m_flags |= 0x1000000;
                else
                    g_10372924->m_flags &= 0xfeffffff;
                EndDialog(hwnd, 1);
            }
            return TRUE;
        case IDCANCEL:
            EndDialog(hwnd, 2);
            return TRUE;
        case 0x419:
        case 0x41a:
        case 0x41b:
        case 0x41c:
        case 0x41d:
        case 0x41e:
        case 0x41f: {
            float v;
            if (GetDlgItemTextA(hwnd, 0x41c, g_10372924->m_text, 0x1000))
                v = (float)atof(g_10372924->m_text);
            else
                v = 0;
            if (IsDlgButtonChecked(hwnd, 0x419)) {
                if (GetDlgItemTextA(hwnd, 0x41d, g_10372924->m_text, 0x1000))
                    g_10372924->m_18 = (float)atof(g_10372924->m_text);
                else
                    g_10372924->m_18 = 0;
            } else
                g_10372924->m_18 = v;
            if (IsDlgButtonChecked(hwnd, 0x41a)) {
                if (GetDlgItemTextA(hwnd, 0x41e, g_10372924->m_text, 0x1000))
                    g_10372924->m_1c = (float)atof(g_10372924->m_text);
                else
                    g_10372924->m_1c = 0;
            } else
                g_10372924->m_1c = v;
            if (IsDlgButtonChecked(hwnd, 0x41b)) {
                if (GetDlgItemTextA(hwnd, 0x41f, g_10372924->m_text, 0x1000))
                    g_10372924->m_20 = (float)atof(g_10372924->m_text);
                else
                    g_10372924->m_20 = 0;
            } else
                g_10372924->m_20 = v;
            float sx = g_10372924->m_18;
            float sy = g_10372924->m_1c;
            float sz = g_10372924->m_20;
            unsigned int nx = Count(g_10372924->m_max.x - g_10372924->m_min.x, sx);
            unsigned int ny = Count(g_10372924->m_max.y - g_10372924->m_min.y, sy);
            unsigned int nz = Count(g_10372924->m_max.z - g_10372924->m_min.z, sz);
            sprintf(g_10372924->m_text, "%d", nx);
            SetDlgItemTextA(hwnd, 0x46e, g_10372924->m_text);
            sprintf(g_10372924->m_text, "%d", ny);
            SetDlgItemTextA(hwnd, 0x46f, g_10372924->m_text);
            sprintf(g_10372924->m_text, "%d", nz);
            SetDlgItemTextA(hwnd, 0x470, g_10372924->m_text);
            int mb = (int)((float)nx * (1.0f / 1024.0f) * (int)ny * (int)nz * (1.0f / 1024.0f));
            if (!mb)
                sprintf(g_10372924->m_text, "%d Bytes", nx * ny * nz);
            else
                sprintf(g_10372924->m_text, "%d MB", mb);
            SetDlgItemTextA(hwnd, 0x48b, g_10372924->m_text);
            break;
        }
        }
        break;
    case WM_INITDIALOG: {
        RECT rcParent, rc, rcBox;
        GetWindowRect(g_1036f8a0->GetHwnd(), &rcParent);
        GetWindowRect(hwnd, &rc);
        SetWindowPos(hwnd, 0, ((rcParent.left + rcParent.right) >> 1) - ((rc.right - rc.left) >> 1),
                     ((rcParent.top + rcParent.bottom) >> 1) - ((rc.bottom - rc.top) >> 1), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
        char buf[64];
        FloatStr(buf, g_10372924->m_18);
        SetDlgItemTextA(hwnd, 0x41c, buf);
        CheckDlgButton(hwnd, 0x420, 0);
        CheckDlgButton(hwnd, 0x423, 0);
        GetWindowRect(GetDlgItem(hwnd, 0x423), &rcBox);
        g_10372924->m_90 = rcBox.right - rcBox.left;
        break;
    }
    case WM_CLOSE:
        EndDialog(hwnd, 2);
        break;
    }
    return FALSE;
}

// Worker 71: editor, shows the selected key of the current track.
#include <windows.h>
#include <stdio.h>
#include <math.h>

struct s_GAM_par20 {
    s_GAM_par20();                                  // 0x100256e0
    float m_10[6];
    float m_28;
    float m_2c;
};
struct s_GAM_mtl30 {
    int m_0;                        // id
    float m_4, m_8, m_c;
    s_GAM_par20 m_10;
};
struct s_GAM_raw30 { int m_0[10]; float m_28; float m_2c; };
int ED_KeyAdd(s_GAM_mtl30 *a, s_GAM_mtl30 *b, s_GAM_mtl30 *out); // 0x1002a650
extern HWND g_10224320;
extern int g_10224324;
extern int g_10224328;

class c_ED_tracksK {
public:
    unsigned int Count(int type)
    {
        switch (type) {
        case 1:
            return m_1b8;
        case 2:
            if (m_1a4 == 2)
                return m_1c4;
        }
        return 0;
    }
    int FindKey(int id, int type)
    {
        for (unsigned int i = 0; i < Count(type); i++) {
            switch (type) {
            case 1:
                if (m_1b0[i]->m_0 == id)
                    return i;
                break;
            case 2:
                if (m_1bc[i]->m_0 == id)
                    return i;
                break;
            }
        }
        return 0x80000001;
    }
    int IdAt(unsigned int i, int type)
    {
        if (i < Count(type)) {
            switch (type) {
            case 1:
                return m_1b0[i]->m_0;
            case 2:
                return m_1bc[i]->m_0;
            }
        }
        return -1;
    }
    int Get(unsigned int i, s_GAM_raw30 *out)
    {
        if (out && i < m_1b8) {
            *out = *(s_GAM_raw30 *)m_1b0[i];
            return 1;
        }
        return 0;
    }
    void Base(s_GAM_mtl30 *k)
    {
        if (k)
            *(s_GAM_raw30 *)k = *(s_GAM_raw30 *)&m_100;
    }
    int _000[0x40];
    s_GAM_raw30 m_100;
    int _130[0x1d];
    int m_1a4;
    int m_1a8;                      // type
    int _1ac;
    s_GAM_mtl30 **m_1b0;
    int _1b4;
    unsigned int m_1b8;
    s_GAM_mtl30 **m_1bc;
    int _1c0;
    unsigned int m_1c4;
};

inline c_ED_tracksK *ED_CurTrack71(HWND h)
{
    int i = SendDlgItemMessageA(h, 0x493, LB_GETCARETINDEX, 0, 0);
    if (i == -1)
        return 0;
    int d = SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, i, 0);
    return d == -1 ? 0 : (c_ED_tracksK *)d;
}
__forceinline void ED_SetFloat71(int id, float v)
{
    HWND h = (HWND)g_10224328;
    char buf[256] = "";
    sprintf(buf, "%.3f", v);
    SetDlgItemTextA(h, id, buf);
}
inline float ED_Half71(double r) { return r > 0.0 ? 0.5f : -0.5f; }
__forceinline void ED_SetSlider71(int id, float f)
{
    double d = f - 1.0f;
    double r;
    if (d != 0.0) {
        if (d > 0.0)
            r = pow(d, 1.0 / 3.0) / 1.1f;
        else
            {
            r = -pow(-d, 1.0 / 3.0);
            r /= 0.7f;
        }
    } else
        r = 0.0;
    float half = ED_Half71(r);
    EnableWindow(GetDlgItem((HWND)g_10224324, id), TRUE);
    SendDlgItemMessageA((HWND)g_10224324, id, 0x405, 1, (int)(r * 100.0 + half));
}

// STUB: GAME 0x1002c100 stack slot order of the rounding locals (16 bytes)
int ED_TrackShow(s_GAM_mtl30 *k, float t)
{
    if (k) {
        ED_SetFloat71(0x469, k->m_10.m_28 * 57.29578f);
        ED_SetFloat71(0x462, t);
        c_ED_tracksK *c = ED_CurTrack71(g_10224320);
        if (!c)
            return 0;
        int idx = c->FindKey(k->m_0, c->m_1a8);
        int next = c->IdAt(idx + 1, c->m_1a8);
        if (next != -1 && next != -6)
            ED_SetSlider71(0x4d9, k->m_10.m_2c);
        else
            EnableWindow(GetDlgItem((HWND)g_10224324, 0x4d9), FALSE);
        int prev = idx - 1;
        s_GAM_raw30 a;
        s_GAM_mtl30 b;
        if (c->Get(prev, &a)) {
            c->Base(&b);
            ED_KeyAdd((s_GAM_mtl30 *)&a, &b, (s_GAM_mtl30 *)&a);
            ED_SetSlider71(0x444, a.m_2c);
        } else
            EnableWindow(GetDlgItem((HWND)g_10224324, 0x444), FALSE);
        ED_SetFloat71(0x41c, k->m_4);
        ED_SetFloat71(0x41d, k->m_8);
        ED_SetFloat71(0x41e, k->m_c);
    } else {
        SetDlgItemTextA((HWND)g_10224328, 0x469, "");
        SetDlgItemTextA((HWND)g_10224328, 0x462, "");
        SetDlgItemTextA((HWND)g_10224328, 0x41c, "");
        SetDlgItemTextA((HWND)g_10224328, 0x41d, "");
        SetDlgItemTextA((HWND)g_10224328, 0x41e, "");
        EnableWindow(GetDlgItem((HWND)g_10224324, 0x444), FALSE);
        EnableWindow(GetDlgItem((HWND)g_10224324, 0x4d9), FALSE);
    }
    return 1;
}

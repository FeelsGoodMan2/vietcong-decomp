// Swarm 45, part 4: editor snapping (cutting a segment with a plane, options dialog).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 Add(c_Vector3 b) const;               // 0x10020a10
    c_Vector3 Sub(c_Vector3 b) const;               // 0x100249b0
};
c_Vector3 GAM_VecScale(float s, const c_Vector3 &v); // 0x10020f80
__declspec(dllimport) void COM_DrawImageHDC(HDC dc, char *name, int x, int y);
int GAM_ED_SnapManager(unsigned long a, void *b);   // 0x100a3ae0

inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Scale(float s, const c_Vector3 &v)
{
    c_Vector3 r;
    r.x = s * v.x;
    r.y = s * v.y;
    r.z = s * v.z;
    return r;
}
inline float V_DotV(const c_Vector3 &a, c_Vector3 b) { return a.z * b.z + a.y * b.y + a.x * b.x; }
inline float V_Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.z * b.z + a.y * b.y; }
inline float V_DotA(c_Vector3 a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// Keeps the part of the segment a-b on the side of the plane (p, n) that n points to. Returns 0 when nothing is left.
// FUNCTION: GAME 0x100a1160
int ED_ClipSegment(c_Vector3 *a, c_Vector3 *b, c_Vector3 *p, c_Vector3 *n, c_Vector3 *oa, c_Vector3 *ob)
{
    float da = V_DotV(V_Sub(*a, *p), *n);
    float db = V_DotV(V_Sub(*b, *p), *n);
    float t;
    if (da >= 0.0f) {
        if (db >= 0.0f) {
            if (oa)
                *oa = *a;
            if (ob)
                *ob = *b;
            return 1;
        }
        if (ob) {
            t = -(V_Dot(V_Sub(*a, *p), *n) / V_Dot(V_Sub(*b, *a), *n));
            if (fabs(t) <= 0.0)
                goto fail;
            *ob = V_Add(V_Scale(t, V_Sub(*b, *a)), *a);
        }
        if (oa)
            *oa = *a;
        return 1;
    }
    if (db >= 0.0f) {
        if (oa) {
            t = -(V_Dot(V_Sub(*a, *p), *n) / V_DotA(b->Sub(*a), *n));
            if (fabs(t) >= 1.0)
                goto fail;
            *oa = a->Add(GAM_VecScale(t, b->Sub(*a)));
        }
        if (ob)
            *ob = *b;
        return 1;
    }
fail:
    return 0;
}

// ---- snap options
struct s_ED_snap {
    int m_0;                                        // to the grid
    int m_4;
    int m_8;                                        // to vertices
    int m_c;                                        // to edges
    int m_10;                                       // to faces
    float m_14;                                     // distance
};
extern s_ED_snap *g_1022fc64;
extern char g_10202f18[], g_10202ef8[], g_10202ed8[], g_10202eb8[], g_10202e98[], g_10202e78[], g_10202e58[], g_10202e38[];

// FUNCTION: GAME 0x100a3670
BOOL CALLBACK ED_SnapDlgProc(HWND w, UINT msg, WPARAM wp, LPARAM lp)
{
    char s[256];
    HDC dc;
    switch (msg) {
    case WM_INITDIALOG:
        g_1022fc64 = (s_ED_snap *)lp;
        CheckDlgButton(w, 0x3ec, g_1022fc64->m_0 == 1);
        CheckDlgButton(w, 0x3ee, g_1022fc64->m_8 == 1);
        CheckDlgButton(w, 0x3ef, g_1022fc64->m_c == 1);
        CheckDlgButton(w, 0x3f0, g_1022fc64->m_10 == 1);
        CheckDlgButton(w, 0x3f2, g_1022fc64->m_4 == 1);
        sprintf(s, "%d", (int)g_1022fc64->m_14);
        SetDlgItemTextA(w, 0x3e9, s);
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x3ec:
            g_1022fc64->m_0 = !g_1022fc64->m_0;
            InvalidateRect(w, 0, 1);
            GAM_ED_SnapManager(3, g_1022fc64);
            return 0;
        case 0x3e9:
            GetDlgItemTextA(w, 0x3e9, s, 0xff);
            g_1022fc64->m_14 = (float)atof(s);
            if (g_1022fc64->m_14 < 1.0f)
                g_1022fc64->m_14 = 1.0f;
            GAM_ED_SnapManager(3, g_1022fc64);
            return 0;
        case 2:
            GAM_ED_SnapManager(2, 0);
            return 0;
        case 0x3ee:
            g_1022fc64->m_8 = !g_1022fc64->m_8;
            InvalidateRect(w, 0, 1);
            GAM_ED_SnapManager(3, g_1022fc64);
            return 0;
        case 0x3f2:
            if (IsDlgButtonChecked(w, 0x3f2) == 1)
                g_1022fc64->m_4 = 1;
            else
                g_1022fc64->m_4 = 0;
            GAM_ED_SnapManager(3, g_1022fc64);
            return 0;
        case 0x3f0:
            g_1022fc64->m_10 = !g_1022fc64->m_10;
            InvalidateRect(w, 0, 1);
            GAM_ED_SnapManager(3, g_1022fc64);
            return 0;
        case 0x3ef:
            g_1022fc64->m_c = !g_1022fc64->m_c;
            InvalidateRect(w, 0, 1);
            GAM_ED_SnapManager(3, g_1022fc64);
            break;
        }
        break;
    case WM_DRAWITEM:
        switch (((DRAWITEMSTRUCT *)lp)->CtlID) {
        case 0x3ec:
            dc = GetDC(GetDlgItem(w, 0x3ec));
            if (dc) {
                if (g_1022fc64->m_0 == 1)
                    COM_DrawImageHDC(dc, g_10202f18, 0, 0);
                else
                    COM_DrawImageHDC(dc, g_10202ef8, 0, 0);
                ReleaseDC(GetDlgItem(w, 0x3ec), dc);
            }
            break;
        case 0x3ee:
            dc = GetDC(GetDlgItem(w, 0x3ee));
            if (dc) {
                if (g_1022fc64->m_8 == 1)
                    COM_DrawImageHDC(dc, g_10202ed8, 0, 0);
                else
                    COM_DrawImageHDC(dc, g_10202eb8, 0, 0);
                ReleaseDC(GetDlgItem(w, 0x3ec), dc);
            }
            break;
        case 0x3ef:
            dc = GetDC(GetDlgItem(w, 0x3ef));
            if (dc) {
                if (g_1022fc64->m_c == 1)
                    COM_DrawImageHDC(dc, g_10202e98, 0, 0);
                else
                    COM_DrawImageHDC(dc, g_10202e78, 0, 0);
                ReleaseDC(GetDlgItem(w, 0x3ec), dc);
            }
            break;
        case 0x3f0:
            dc = GetDC(GetDlgItem(w, 0x3f0));
            if (dc) {
                if (g_1022fc64->m_10 == 1)
                    COM_DrawImageHDC(dc, g_10202e58, 0, 0);
                else
                    COM_DrawImageHDC(dc, g_10202e38, 0, 0);
                ReleaseDC(GetDlgItem(w, 0x3ec), dc);
            }
            break;
        }
        break;
    }
    return 0;
}

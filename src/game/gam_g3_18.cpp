// Group 18 (TODO_3): 3 medium-large functions (2080 B - 2320 B).
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};

struct s_GAM_mat44 {
    float m[16];
};

struct s_ED_cmd {
    unsigned int m_size;
    s_ED_cmd *m_next;
    s_ED_cmd *m_prev;
    unsigned int m_type;
    int m_groupId;
};

class c_ED_undo {
public:
    unsigned int m_flags;
    int _04[3];
    s_ED_cmd *m_undoHead;
    s_ED_cmd *m_undoTail;
    s_ED_cmd *m_redoHead;

    int GetRedoName(char *s);
};

struct s_ED_trProps18 {
    int m_start;
    int m_end;
    int m_mode;
    int m_loop;
    float m_fps;
    float m_scale;
};

struct s_ED_camData18 {
    c_Vector3 pos;
    float fov;
    int _10[5];
    c_Vector3 dir;
    c_Vector3 up;
};

struct s_ED_lightFog18 {
    c_Vector3 m_amb;                                // 0x106a5240
    c_Vector3 m_sunDir;                             // 0x106a524c
    c_Vector3 m_sunCol;                             // 0x106a5258
    int m_fogOn;                                    // 0x106a5264
    int m_68;                                       // 0x106a5268
    unsigned int m_fogCol;                          // 0x106a526c
    int _70[4];
    unsigned int m_skyCol;                          // 0x106a5280
};

struct s_ED_eyedrop18 {
    int m_active;                                   // 0x106aa0c8
    int m_04;                                       // 0x106aa0cc
    int m_kind;                                     // 0x106aa0d0
    unsigned int *m_u32Dst;                         // 0x106aa0d4
    int _10[3];
    float *m_fDst0;                                 // 0x106aa0e4
    float *m_fDst1;                                 // 0x106aa0e8
    float *m_fDst2;                                 // 0x106aa0ec
    HWND m_hBtn;                                    // 0x106aa0f0
    HWND m_hEd0;                                    // 0x106aa0f4
    HWND m_hEd1;                                    // 0x106aa0f8
    HWND m_hEd2;                                    // 0x106aa0fc
    int m_38;                                       // 0x106aa100
    int m_3c;                                       // 0x106aa104
    unsigned int m_prevMode;                        // 0x106aa108
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv18 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7();
    virtual s_ED_camData18 *GetCamData();           // +0x70 (28)
};

__declspec(dllimport) FILE *fopen_safe(const char *, const char *);
__declspec(dllimport) int fclose_safe(FILE *);
__declspec(dllimport) void *BF_FileOpen(char *, unsigned long);
__declspec(dllimport) void BF_FileClose(void *);

int GAM_StrLen(const char *s);                      // 0x10023340
int GUI_ParseFloat(float *out, char *s);            // 0x10023470
s_GAM_mat44 *GAM_MatFromAxes(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, s_GAM_mat44 *m); // 0x10028c80
void ED_ChangeMode(unsigned long mode, int update); // 0x1004e910
void ED_LigDlgFill(HWND w);                         // 0x10058590
void ED_DrawColorBox(HWND w, int id);               // 0x10058a10
void ED_LigDlgUpdate(HWND w);                       // 0x10058de0
void GAM_100591b0(HWND hwnd, int mode, void *color); // 0x100591b0
BOOL ED_AskOpenScs(char *name);                     // 0x100594f0
BOOL ED_AskSaveScs(char *name);                     // 0x100595d0
int ED_SCS_Load(void *f, char *p, void *l);         // 0x10059880
void ED_SaveView(FILE *f);                          // 0x10059c00

extern int g_10224334;
extern int g_10224338;
extern int g_1022433c;
extern int g_10224340;
extern int g_10224344;
extern float g_1022435c;
extern HWND g_10393788;
extern HWND g_1054eee0;
extern RECT g_106a1fdc;
extern s_ED_lightFog18 g_106a5240;
extern s_ED_eyedrop18 g_106aa0c8;
extern int g_106ab3ac;
extern unsigned int g_106ab768;
extern c_GAM_drv18 *g_1077748c;

// FUNCTION: GAME 0x10063b00
int c_ED_undo::GetRedoName(char *s)
{
    if (!m_redoHead)
        return 0;

    switch (m_redoHead->m_type) {
    case 0x02: sprintf(s, "Load entity"); return 1;
    case 0x6c: sprintf(s, "Delete entity"); return 1;
    case 0x32: sprintf(s, "Set Show/Hide types"); return 1;
    case 0x34: sprintf(s, "Change scene grass"); return 1;
    case 0x28: sprintf(s, "Create dummy"); return 1;
    case 0x31: sprintf(s, "Create hier dummy"); return 1;
    case 0x29:
    case 0x2a: sprintf(s, "Create light"); return 1;
    case 0x2b: sprintf(s, "Create event"); return 1;
    case 0x2c:
    case 0x2e: sprintf(s, "Create waypoint"); return 1;
    case 0x30: sprintf(s, "Create SndSwitch"); return 1;
    case 0x2d: sprintf(s, "Create entity ud"); return 1;
    case 0x0a:
    case 0x0b: sprintf(s, "Set pos"); return 1;
    case 0x14: sprintf(s, "Selected change pos"); return 1;
    case 0x15: sprintf(s, "Selected change rot"); return 1;
    case 0x13: sprintf(s, "Selected rot around"); return 1;
    case 0x6b: sprintf(s, "Selected loc rot around"); return 1;
    case 0x16: sprintf(s, "Selected mult scale"); return 1;
    case 0x17: sprintf(s, "Selected set parent"); return 1;
    case 0x1d:
    case 0x2f: sprintf(s, "Selected add/remove way"); return 1;
    case 0x18: sprintf(s, "Hide selected"); return 1;
    case 0x19: sprintf(s, "Unhide all"); return 1;
    case 0x1a: sprintf(s, "Duplicate selected"); return 1;
    case 0x1b: sprintf(s, "Change sel light"); return 1;
    case 0x1c: sprintf(s, "Change sel name"); return 1;
    case 0x36: sprintf(s, "Change LMname"); return 1;
    case 0x45: sprintf(s, "Change sel clipdist"); return 1;
    case 0x46: sprintf(s, "Change sel lm density"); return 1;
    case 0x47: sprintf(s, "Change sel lmcast intensity"); return 0;
    case 0x49: sprintf(s, "Change sel dirmult"); return 1;
    case 0x4e: sprintf(s, "Change sel ambmult"); return 1;
    case 0x4a: sprintf(s, "Change sel refltype"); return 1;
    case 0x4b: sprintf(s, "Change sel reflid"); return 1;
    case 0x4c: sprintf(s, "Change sel dbtype"); return 1;
    case 0x3c: sprintf(s, "Change sel lod"); return 1;
    case 0x3d: sprintf(s, "Change sel dstr"); return 1;
    case 0x3e: sprintf(s, "Change event impulse"); return 1;
    case 0x3f: sprintf(s, "Change event props"); return 1;
    case 0x40: sprintf(s, "Change LM"); return 1;
    case 0x41: sprintf(s, "Change Light LM"); return 1;
    case 0x43: sprintf(s, "Change WP"); return 1;
    case 0x44: sprintf(s, "Change BES flags"); return 0;
    case 0x48: sprintf(s, "Change PL flags"); return 1;
    case 0x4f: sprintf(s, "Change PL script"); return 1;
    case 0x50: sprintf(s, "Change ssw flags"); return 1;
    case 0x53: sprintf(s, "Change ssw env1"); return 1;
    case 0x54: sprintf(s, "Change ssw env2"); return 1;
    case 0x51: sprintf(s, "Change ssw minmax"); return 1;
    case 0x52: sprintf(s, "Change ssw rads"); return 1;
    case 0x0c: sprintf(s, "Change pos"); return 1;
    case 0x0d: sprintf(s, "Change pos"); return 1;
    case 0x20:
    case 0x21: sprintf(s, "Change rot"); return 1;
    case 0x55: sprintf(s, "Change world rot"); return 1;
    case 0x56: sprintf(s, "Change local rot"); return 1;
    case 0x22:
    case 0x23: sprintf(s, "Rotate around"); return 1;
    case 0x24:
    case 0x25: sprintf(s, "Local Rotate around"); return 1;
    case 0x10:
    case 0x11: sprintf(s, "Mult scale"); return 1;
    case 0x03: sprintf(s, "Delete selected"); return 1;
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07: sprintf(s, "Selection / deselection"); return 1;
    case 0x57: sprintf(s, "Add fauna types"); return 1;
    case 0x58: sprintf(s, "Remove fauna types"); return 1;
    case 0x59: sprintf(s, "Change fauna radius"); return 1;
    case 0x5a: sprintf(s, "Change fauna count"); return 1;
    case 0x5b: sprintf(s, "Change fauna hemisphere"); return 1;
    case 0x5c: sprintf(s, "Change fauna colliding"); return 1;
    case 0x5d: sprintf(s, "Change fauna max height"); return 1;
    case 0x5e: sprintf(s, "Change fauna predator radius"); return 1;
    case 0x5f: sprintf(s, "Change fauna shoot radius"); return 1;
    case 0x60: sprintf(s, "Change fauna alert radius koef"); return 1;
    case 0x61: sprintf(s, "Change fauna respawn time"); return 1;
    case 0x62: sprintf(s, "Change fauna AI makes alert"); return 1;
    case 0x63: sprintf(s, "Change portal closing distance"); return 1;
    case 0x64: sprintf(s, "Change portal items clising distance"); return 1;
    case 0x65: sprintf(s, "Change portal start fading distance"); return 1;
    case 0x66: sprintf(s, "Change portal r-color"); return 1;
    case 0x67: sprintf(s, "Change portal g-color"); return 1;
    case 0x68: sprintf(s, "Change portal b-color"); return 1;
    case 0x69: sprintf(s, "Change portal close state"); return 1;
    case 0x6a: sprintf(s, "Change portal draw state"); return 1;
    }
    return 0;
}

static inline float DlgGetFloat18(HWND h, int id, int *ok)
{
    char buf[256] = "";
    GetDlgItemTextA(h, id, buf, sizeof(buf));
    if (!GAM_StrLen(buf)) {
        if (ok) *ok = 0;
        return 0.0f;
    }
    float v;
    if (!GUI_ParseFloat(&v, buf)) {
        if (ok) *ok = 1;
        return v;
    }
    if (ok) *ok = 0;
    return 0.0f;
}

// STUB: GAME 0x1002d4d0 18.5% WM_COMMAND switch table vs binary tree layout
BOOL CALLBACK ED_TrackPropsDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    int ok;

    switch (msg) {
    case WM_NOTIFY:
        {
            NMUPDOWN *ud = (NMUPDOWN *)lp;
            if (ud->hdr.code == UDN_DELTAPOS) {
                switch (wp) {
                case 0x3eb:
                    {
                        int nv = ud->iPos + ud->iDelta;
                        int endPos = (short)SendDlgItemMessageA(h, 0x3ee, UDM_GETPOS, 0, 0);
                        SendDlgItemMessageA(h, 0x3ef, UDM_SETPOS, 0, (unsigned short)(endPos - nv + 1));
                        SendDlgItemMessageA(h, 0x3ee, UDM_SETRANGE, 0, (nv & 0xffff) | 0x7fff0000);
                        return 0;
                    }
                case 0x3ee:
                    {
                        int nv = ud->iPos + ud->iDelta;
                        int startPos = (short)SendDlgItemMessageA(h, 0x3eb, UDM_GETPOS, 0, 0);
                        SendDlgItemMessageA(h, 0x3ef, UDM_SETPOS, 0, (unsigned short)(nv - startPos + 1));
                        SendDlgItemMessageA(h, 0x3eb, UDM_SETRANGE, 0, ((nv & 0xffff) << 16) | 0x8000);
                        return 0;
                    }
                case 0x3ef:
                    {
                        int endPos = (short)SendDlgItemMessageA(h, 0x3ee, UDM_GETPOS, 0, 0);
                        SendDlgItemMessageA(h, 0x3ee, UDM_SETPOS, 0, (unsigned short)(endPos + (short)ud->iDelta));
                        return 1;
                    }
                }
            }
            return 1;
        }
    case WM_INITDIALOG:
        {
            s_ED_trProps18 *p = (s_ED_trProps18 *)lp;
            SetDlgItemInt(h, 0x41c, p->m_start, TRUE);
            SetDlgItemInt(h, 0x462, p->m_end, TRUE);
            SetDlgItemInt(h, 0x464, p->m_end - p->m_start + 1, FALSE);
            SendDlgItemMessageA(h, 0x3eb, UDM_SETRANGE, 0, (((unsigned short)p->m_end) << 16) | 0x8000);
            SendDlgItemMessageA(h, 0x3ee, UDM_SETRANGE, 0, ((unsigned short)p->m_start) | 0x7fff0000);
            SendDlgItemMessageA(h, 0x3ef, UDM_SETRANGE, 0, 0x7fff0001);
            SendDlgItemMessageA(h, 0x3eb, UDM_SETPOS, 0, (unsigned short)p->m_start);
            SendDlgItemMessageA(h, 0x3ee, UDM_SETPOS, 0, (unsigned short)p->m_end);
            SendDlgItemMessageA(h, 0x3ef, UDM_SETPOS, 0, (unsigned short)(p->m_end - p->m_start + 1));
            {
                char buf[256] = "";
                sprintf(buf, "%.3f", (double)p->m_fps);
                SetDlgItemTextA(h, 0x463, buf);
            }
            {
                char buf[256] = "";
                sprintf(buf, "%.3f", (double)p->m_scale);
                SetDlgItemTextA(h, 0x469, buf);
            }
            CheckDlgButton(h, 0x419, p->m_loop);
            CheckDlgButton(h, 0x41a, g_10224334);
            CheckDlgButton(h, 0x423, g_10224338);
            CheckDlgButton(h, 0x425, g_1022433c);
            CheckDlgButton(h, 0x424, g_10224340);
            CheckDlgButton(h, 0x426, g_10224344);
            SendDlgItemMessageA(h, 0x444, TBM_SETRANGE, 1, 0x03e80001);
            SendDlgItemMessageA(h, 0x444, TBM_SETPOS, 1, (int)g_1022435c);
            if (p->m_mode == 1)
                CheckDlgButton(h, 0x41d, 1);
            else if (p->m_mode == 2)
                CheckDlgButton(h, 0x41e, 1);
            SetWindowLongA(h, GWL_USERDATA, (LONG)p);
            return 1;
        }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
        case 0x463:
            switch (GetDlgCtrlID(GetFocus())) {
            case 0x41c:
                {
                    int v = GetDlgItemInt(h, 0x41c, &ok, TRUE);
                    if (ok) {
                        DWORD rng = SendDlgItemMessageA(h, 0x3eb, UDM_GETRANGE, 0, 0);
                        if (v >= (short)LOWORD(rng) && v <= (short)HIWORD(rng)) {
                            SendDlgItemMessageA(h, 0x3eb, UDM_SETPOS, 0, (unsigned short)v);
                            int endPos = (short)SendDlgItemMessageA(h, 0x3ee, UDM_GETPOS, 0, 0);
                            SendDlgItemMessageA(h, 0x3ef, UDM_SETPOS, 0, (unsigned short)(endPos - v + 1));
                            SendDlgItemMessageA(h, 0x3ee, UDM_SETRANGE, 0, (v & 0xffff) | 0x7fff0000);
                        }
                    }
                }
                break;
            case 0x462:
                {
                    int v = GetDlgItemInt(h, 0x462, &ok, TRUE);
                    if (ok) {
                        DWORD rng = SendDlgItemMessageA(h, 0x3ee, UDM_GETRANGE, 0, 0);
                        if (v >= (short)LOWORD(rng) && v <= (short)HIWORD(rng)) {
                            SendDlgItemMessageA(h, 0x3ee, UDM_SETPOS, 0, (unsigned short)v);
                            int startPos = (short)SendDlgItemMessageA(h, 0x3eb, UDM_GETPOS, 0, 0);
                            SendDlgItemMessageA(h, 0x3ef, UDM_SETPOS, 0, (unsigned short)(v - startPos + 1));
                            SendDlgItemMessageA(h, 0x3eb, UDM_SETRANGE, 0, ((v & 0xffff) << 16) | 0x8000);
                        }
                    }
                }
                break;
            case 0x463:
                Sleep(0);
                break;
            case 0x464:
                {
                    int v = GetDlgItemInt(h, 0x464, &ok, TRUE);
                    if (ok) {
                        DWORD rng = SendDlgItemMessageA(h, 0x3ef, UDM_GETRANGE, 0, 0);
                        if (v >= (short)LOWORD(rng) && v <= (short)HIWORD(rng)) {
                            SendDlgItemMessageA(h, 0x3ef, UDM_SETPOS, 0, (unsigned short)v);
                            int startPos = (short)SendDlgItemMessageA(h, 0x3eb, UDM_GETPOS, 0, 0);
                            SendDlgItemMessageA(h, 0x3ee, UDM_SETPOS, 0, (unsigned short)(v - startPos - 1));
                        }
                    }
                }
                break;
            }
            return 1;
        case 0x49b:
            {
                s_ED_trProps18 *p = (s_ED_trProps18 *)GetWindowLongA(h, GWL_USERDATA);
                int v = GetDlgItemInt(h, 0x41c, &ok, TRUE);
                if (ok) p->m_start = v;
                v = GetDlgItemInt(h, 0x462, &ok, TRUE);
                if (ok) p->m_end = v;
                float fv = DlgGetFloat18(h, 0x463, &ok);
                if (ok) p->m_fps = fv;
                p->m_loop = IsDlgButtonChecked(h, 0x419);
                g_10224334 = IsDlgButtonChecked(h, 0x41a);
                g_10224338 = IsDlgButtonChecked(h, 0x423);
                g_1022433c = IsDlgButtonChecked(h, 0x425);
                g_10224340 = IsDlgButtonChecked(h, 0x424);
                g_10224344 = IsDlgButtonChecked(h, 0x426);
                g_1022435c = (float)SendDlgItemMessageA(h, 0x444, TBM_GETPOS, 0, 0);
                p->m_mode = IsDlgButtonChecked(h, 0x41d) ? 1 : 2;
                fv = DlgGetFloat18(h, 0x469, &ok);
                if (ok && fv != 0.0f)
                    p->m_scale = fv;
                EndDialog(h, 0);
            }
            return 1;
        case 0x49c:
            EndDialog(h, 1);
            return 1;
        }
        return 1;
    }
    return 0;
}

static inline void ED_StartEyeDrop3_18(float *r, float *g, float *b, HWND hBtn, HWND hR, HWND hG, HWND hB)
{
    if (g_106aa0c8.m_active == 1 || !r || !g || !b)
        return;
    g_106aa0c8.m_04 = 0;
    g_106aa0c8.m_fDst0 = r;
    g_106aa0c8.m_fDst1 = g;
    g_106aa0c8.m_fDst2 = b;
    g_106aa0c8.m_hBtn = hBtn;
    g_106aa0c8.m_hEd0 = hR;
    g_106aa0c8.m_hEd1 = hG;
    g_106aa0c8.m_hEd2 = hB;
    g_106aa0c8.m_38 = -1;
    g_106aa0c8.m_3c = -1;
    g_106aa0c8.m_prevMode = g_106ab768;
    ED_ChangeMode(9, 0);
    g_106aa0c8.m_kind = 3;
    g_106aa0c8.m_active = 1;
}

static inline void ED_StartEyeDrop1_18(unsigned int *dst, HWND hBtn, HWND hR, HWND hG, HWND hB)
{
    if (g_106aa0c8.m_active == 1 || !dst)
        return;
    g_106aa0c8.m_04 = 0;
    g_106aa0c8.m_u32Dst = dst;
    g_106aa0c8.m_hBtn = hBtn;
    g_106aa0c8.m_hEd0 = hR;
    g_106aa0c8.m_hEd1 = hG;
    g_106aa0c8.m_hEd2 = hB;
    g_106aa0c8.m_38 = -1;
    g_106aa0c8.m_3c = -1;
    g_106aa0c8.m_prevMode = g_106ab768;
    ED_ChangeMode(9, 0);
    g_106aa0c8.m_kind = 1;
    g_106aa0c8.m_active = 1;
}

// STUB: GAME 0x10059ce0 75.1% frame 0x154 vs 0x16c (inlined cross/mat temps in case 0x410)
BOOL CALLBACK ED_Dlg6(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    char fname[256];

    if (g_10393788 != GetFocus()) {
        if (g_10393788) {
            g_10393788 = GetFocus();
            ED_LigDlgUpdate(w);
        } else {
            g_10393788 = GetFocus();
        }
    }

    switch (m) {
    case WM_DESTROY:
        g_106ab3ac = 0;
        ED_LigDlgUpdate(w);
        g_1054eee0 = 0;
        g_10393788 = 0;
        break;
    case WM_DRAWITEM:
        ED_DrawColorBox(w, ((DRAWITEMSTRUCT *)lp)->CtlID);
        break;
    case WM_INITDIALOG:
        g_1054eee0 = w;
        if (w) {
            SetWindowPos(w, 0, g_106a1fdc.left, g_106a1fdc.top,
                g_106a1fdc.right - g_106a1fdc.left, g_106a1fdc.bottom - g_106a1fdc.top, 0);
        }
        ED_LigDlgFill(w);
        g_106ab3ac = 1;
        SetFocus(GetDlgItem(w, 0x40c));
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL:
            SetFocus(g_1077748c->GetWnd());
            break;
        case 0x40c:
            ED_LigDlgUpdate(w);
            if (GetKeyState(VK_SHIFT) & 0x4000) {
                HWND hB = GetDlgItem(w, 0x46e);
                HWND hG = GetDlgItem(w, 0x46a);
                HWND hR = GetDlgItem(w, 0x469);
                HWND hBtn = GetDlgItem(w, 0x40c);
                ED_StartEyeDrop3_18(&g_106a5240.m_amb.x, &g_106a5240.m_amb.y, &g_106a5240.m_amb.z, hBtn, hR, hG, hB);
            } else {
                GAM_100591b0(w, 0, &g_106a5240.m_amb);
            }
            g_106ab3ac = 0;
            ED_LigDlgFill(w);
            g_106ab3ac = 1;
            ED_LigDlgUpdate(w);
            break;
        case 0x40d:
            ED_LigDlgUpdate(w);
            if (GetKeyState(VK_SHIFT) & 0x4000) {
                HWND hB = GetDlgItem(w, 0x464);
                HWND hG = GetDlgItem(w, 0x463);
                HWND hR = GetDlgItem(w, 0x462);
                HWND hBtn = GetDlgItem(w, 0x40d);
                ED_StartEyeDrop1_18(&g_106a5240.m_skyCol, hBtn, hR, hG, hB);
            } else {
                GAM_100591b0(w, 1, &g_106a5240.m_skyCol);
            }
            g_106ab3ac = 0;
            ED_LigDlgFill(w);
            g_106ab3ac = 1;
            ED_LigDlgUpdate(w);
            break;
        case 0x40e:
            ED_LigDlgUpdate(w);
            if (GetKeyState(VK_SHIFT) & 0x4000) {
                HWND hB = GetDlgItem(w, 0x471);
                HWND hG = GetDlgItem(w, 0x470);
                HWND hR = GetDlgItem(w, 0x46f);
                HWND hBtn = GetDlgItem(w, 0x40e);
                ED_StartEyeDrop3_18(&g_106a5240.m_sunCol.x, &g_106a5240.m_sunCol.y, &g_106a5240.m_sunCol.z, hBtn, hR, hG, hB);
            } else {
                GAM_100591b0(w, 0, &g_106a5240.m_sunCol);
            }
            g_106ab3ac = 0;
            ED_LigDlgFill(w);
            g_106ab3ac = 1;
            ED_LigDlgUpdate(w);
            break;
        case 0x40f:
            ED_LigDlgUpdate(w);
            if (GetKeyState(VK_SHIFT) & 0x4000) {
                HWND hB = GetDlgItem(w, 0x478);
                HWND hG = GetDlgItem(w, 0x477);
                HWND hR = GetDlgItem(w, 0x476);
                HWND hBtn = GetDlgItem(w, 0x40f);
                ED_StartEyeDrop1_18(&g_106a5240.m_fogCol, hBtn, hR, hG, hB);
            } else {
                GAM_100591b0(w, 1, &g_106a5240.m_fogCol);
            }
            g_106ab3ac = 0;
            ED_LigDlgFill(w);
            g_106ab3ac = 1;
            ED_LigDlgUpdate(w);
            break;
        case 0x410:
            ED_LigDlgUpdate(w);
            {
                s_ED_camData18 *cam = g_1077748c->GetCamData();
                c_Vector3 right;
                right.x = cam->up.z * cam->dir.y - cam->up.y * cam->dir.z;
                right.y = cam->up.x * cam->dir.z - cam->up.z * cam->dir.x;
                right.z = cam->up.y * cam->dir.x - cam->up.x * cam->dir.y;
                s_GAM_mat44 mat;
                GAM_MatFromAxes(&right, &cam->dir, &cam->up, &mat);
                float inv = 1.0f / (mat.m[15] + mat.m[7]);
                g_106a5240.m_sunDir.x = (mat.m[12] + mat.m[4]) * inv;
                g_106a5240.m_sunDir.y = (mat.m[13] + mat.m[5]) * inv;
                g_106a5240.m_sunDir.z = (mat.m[14] + mat.m[6]) * inv;
            }
            g_106ab3ac = 0;
            ED_LigDlgFill(w);
            g_106ab3ac = 1;
            ED_LigDlgUpdate(w);
            break;
        case 0x411:
            fname[0] = 0;
            if (ED_AskSaveScs(fname)) {
                SetFileAttributesA(fname, FILE_ATTRIBUTE_NORMAL);
                FILE *f = fopen_safe(fname, "wb");
                if (f) {
                    ED_SaveView(f);
                    fclose_safe(f);
                }
            }
            break;
        case 0x412:
            ED_LigDlgUpdate(w);
            g_106a5240.m_sunDir.x = -g_106a5240.m_sunDir.x;
            g_106a5240.m_sunDir.y = -g_106a5240.m_sunDir.y;
            g_106a5240.m_sunDir.z = -g_106a5240.m_sunDir.z;
            g_106ab3ac = 0;
            ED_LigDlgFill(w);
            g_106ab3ac = 1;
            ED_LigDlgUpdate(w);
            break;
        case 0x413:
            fname[0] = 0;
            if (ED_AskOpenScs(fname)) {
                void *hf = BF_FileOpen(fname, 0);
                ED_SCS_Load(hf, 0, 0);
                BF_FileClose(hf);
            }
            break;
        case 0x419:
            g_106a5240.m_fogOn = !g_106a5240.m_fogOn;
            ED_LigDlgUpdate(w);
            break;
        case 0x41a:
            g_106a5240.m_68 = !g_106a5240.m_68;
            ED_LigDlgUpdate(w);
            break;
        case 0x421: case 0x422: case 0x423: case 0x424: case 0x425:
        case 0x462: case 0x463: case 0x464:
        case 0x469: case 0x46a:
        case 0x46e: case 0x46f: case 0x470: case 0x471: case 0x472: case 0x473: case 0x474:
        case 0x476: case 0x477: case 0x478:
            ED_LigDlgUpdate(w);
            break;
        }
        break;
    }
    return 0;
}

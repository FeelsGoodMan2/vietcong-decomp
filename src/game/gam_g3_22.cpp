// Group 22 (TODO_4): 3 large editor functions (3430 B - 3443 B).
#include <windows.h>
#include <commdlg.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3(int a, int b, int c);                 // 0x100209f0
    float x, y, z;

    c_Vector3 Sub(float a, float b, float c) const; // 0x100249b0
    void Normalize();                               // 0x10025020
    float Length();                                 // 0x1002f010
};

struct s_ED_xfHold22 {
    char _00[0x5c];
    c_Vector3 *m_pos;                               // +0x5c

    c_Vector3 GetA();                               // 0x1005e4e0
    c_Vector3 GetB();                               // 0x1005e520
};

struct s_ED_node22 {
    int m_00;
    s_ED_xfHold22 *m_xf;                            // +0x04
    char m_name[0x74];                              // +0x08
    unsigned int m_type;                            // +0x7c
};

struct s_ED_slot22 {
    int m_00;
    int m_04;
    s_ED_node22 *m_node;                            // +0x08
};

struct s_ED_sel22 {
    int m_id;
    s_ED_node22 *m_node;
};

class c_ED_ent_list22 {
public:
    char _00[0x24];
    s_ED_slot22 **m_slots;                          // +0x24 (0x1022fc94)
    unsigned int m_nSlots;                          // +0x28 (0x1022fc98)
    s_ED_sel22 *m_sel;                              // +0x2c (0x1022fc9c)
    unsigned int m_nSel;                            // +0x30 (0x1022fca0)

    char *GetFirstSel08();                          // 0x1004aba0
    void Remove(s_ED_sel22 *s);                     // 0x1004aea0
};

struct s_ED_flags4_22 {
    int m_f[4];                                     // 0x106a2bf8..0x106a2c04
    int AnySet(unsigned char f);                    // 0x1008e760
};

class c_ED_grid22 {
public:
    float m_const;                                  // +0x00 (0x1022ceb8)
    short m_block;                                  // +0x04 (0x1022cebc)
    short m_field;                                  // +0x06 (0x1022cebe)
    int _08;
    unsigned int m_colorB;                          // +0x0c (0x1022cec4)
    int _10[3];
    unsigned int m_planes;                          // +0x1c (0x1022ced4)
    char _20[0x3c];
    short m_level;                                  // +0x5c (0x1022cf14)
    short _5e;
    char _60[0x18];
    float m_78;                                     // +0x78 (0x1022cf30)
    float m_7c;                                     // +0x7c (0x1022cf34)
    char _80[0x64];
    int m_dirty;                                    // +0xe4 (0x1022cf9c)

    void Update();                                  // 0x100a1960
};

struct s_ED_key22 {
    int m_id;
    c_Vector3 m_pos;
    c_Vector3 m_dir;
    c_Vector3 m_up;
    float m_fov;
    float m_2c;
};

struct s_ED_key22c : public s_ED_key22 {
    s_ED_key22c();                                  // 0x100256e0
};

struct s_ED_ang22 {
    int m_id;
    c_Vector3 m_pos;
    float m_10;
};

class c_GUI_curve22 {
public:
    int _00[4];
    int SetPos(unsigned int i, c_Vector3 *v, int mode); // 0x10020d40
    int SetTan(unsigned int i, c_Vector3 *v, int mode); // 0x10020e00
    int AutoTan(unsigned int i);                        // 0x10021b80
    int Set3c(unsigned int i, float v);                 // 0x10021ce0
};

class c_ED_tracks22 {
public:
    char _000[0x100];
    s_ED_key22 m_base;                              // +0x100
    s_ED_key22 m_cur;                               // +0x130
    char _160[0x48];
    int m_mode;                                     // +0x1a8
    int _1ac;
    s_ED_key22 **m_keys1;                           // +0x1b0
    int _1b4;
    unsigned int m_cnt1;                            // +0x1b8
    s_ED_ang22 **m_keys2;                           // +0x1bc
    int _1c0;
    unsigned int m_cnt2;                            // +0x1c4
    c_GUI_curve22 m_curve1;                         // +0x1c8
    c_GUI_curve22 m_curve2;                         // +0x1d8

    int GetKey(int id, s_ED_key22 *out, int rel);   // 0x10024680
    int GetAngAt(unsigned int i, s_ED_ang22 *out, int rel); // 0x10024be0
    int SetAngAt(unsigned int i, s_ED_ang22 *in, int rel);  // 0x10024c90
    int GetKeyAt(unsigned int idx, s_ED_key22 *out, int rel); // 0x10024d70
    int SetBlock(unsigned int i, const s_ED_key22 *src, int unused); // 0x10024ef0
    int GetItem(unsigned int idx, void *out, int type); // 0x10024f40
    int SetTime(int id, float v, int rel);          // 0x10025070
    unsigned int Count(int type);                   // 0x10025d20
    int Find(int id, int type);                     // 0x10025dc0
    void SetB(s_ED_key22 *m, unsigned int fl);      // 0x10025ec0
    int Remove(unsigned int idx, int type);         // 0x100273b0
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv22 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};

struct s_GAM_objSlot22 {
    int m_00;
    int m_04;
};

__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
__declspec(dllimport) int COM_REG_SetDword(char *name, unsigned long val);

int ED_KeySub(s_ED_key22 *a, s_ED_key22 *b, s_ED_key22 *out); // 0x1002a510
int GAM_ListSelData(HWND h, int *outIdx);           // 0x1002aa20
int GAM_LoadObjDlg(HWND w);                         // 0x1002b850
int GAM_1002baf0(HWND dlg);                         // 0x1002baf0
int ED_TrackKey(HWND h, s_ED_key22 *k, float *spd); // 0x1002bec0
float GUI_DlgFloat(HWND h, int id, int *ok);        // 0x1002c040
int ED_TrackShow(s_ED_key22 *k, float t);           // 0x1002c100
int GAM_1002c6f0(HWND dlg);                         // 0x1002c6f0
c_Vector3 GAM_VecScaleR(const c_Vector3 &v, float s); // 0x1002f040
BOOL CALLBACK GAM_100303a0(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x100303a0
int ED_GetNodeTypeRights(unsigned int type);        // 0x10048090
void ED_WIN_OnSelChanged(int force);                // 0x1004f110
void GAM_SetDlgFloat(HWND hwnd, int id, int enable, float v); // 0x1005d3a0

extern int g_101fbdf8;
extern int g_101fbffc;
extern float g_101fc004;
extern HWND g_10224320;
extern HWND g_10224328;
extern int g_1022434c;
extern int g_10224350;
extern int g_10224354;
extern int g_10224358;
extern s_GAM_objSlot22 *g_1022456c;
extern unsigned int g_1022c8e0;
extern c_ED_grid22 g_1022ceb8;
extern c_ED_ent_list22 g_1022fc70;
extern unsigned int g_102536f0;
extern float g_104f59a8;
extern short g_1054eed8;
extern short g_1054ef74;
extern int g_1054ef80;
extern char g_1054ef84[64];
extern c_Vector3 g_1054efc4;
extern c_Vector3 g_1054efd0;
extern c_Vector3 g_1054efdc;
extern int g_1054efe8;
extern int g_1054efec;
extern HWND g_106a1e84;
extern int g_106a1fd8;
extern s_ED_flags4_22 g_106a2bf8;
extern int g_106a2c20;
extern int g_106a2c24;
extern int g_106a2c28;
extern int g_106a2c2c;
extern int g_106a2c30;
extern int g_106a2c34;
extern int g_106a2c38;
extern short g_106ab3a4;
extern c_GAM_drv22 *g_1077748c;
extern float g_10777648;
extern int g_10777858;
extern c_Vector3 g_10778178;
extern float g_107781bc;
extern unsigned long g_10778fa4;
extern int g_1080d608;

static inline void SetDlgFloatInline22(HWND h, int id, int enable, float v)
{
    char buf[100];
    sprintf(buf, "%1.4f", (double)v);
    SetDlgItemTextA(h, id, buf);
    HWND ctrl = GetDlgItem(h, id);
    EnableWindow(ctrl, enable);
    if (enable && GetFocus() == ctrl)
        SendMessageA(ctrl, EM_SETSEL, 0, -1);
}

static inline char *GetFirstSelName22()
{
    if (!g_1022fc70.m_nSel)
        return 0;
    s_ED_node22 *n = g_1022fc70.m_sel[0].m_node;
    if (!n)
        n = g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node;
    return n->m_name;
}

static inline s_ED_node22 *GetFirstSelNode22()
{
    if (!g_1022fc70.m_nSel)
        return 0;
    s_ED_node22 *n = g_1022fc70.m_sel[0].m_node;
    if (!n)
        n = g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node;
    return n;
}

// STUB: GAME 0x1005d770 frame 0x90 vs 0x80 and register choice
void ED_RefreshB()
{
    unsigned int selCnt = g_1022fc70.m_nSel;
    for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
        int id = g_1022fc70.m_sel[i].m_id;
        if (id && g_1022fc70.m_slots[id]->m_node->m_type == 0x11) {
            selCnt = 0;
            break;
        }
    }

    switch (selCnt) {
    case 0:
        if (g_1054ef80) {
            SetDlgFloatInline22(g_106a1e84, 0x40d, 0, 0.0f);
            SetDlgFloatInline22(g_106a1e84, 0x40e, 0, 0.0f);
            SetDlgFloatInline22(g_106a1e84, 0x40f, 0, 0.0f);
            SetDlgFloatInline22(g_106a1e84, 0x410, 0, 0.0f);
            SetDlgFloatInline22(g_106a1e84, 0x411, 0, 0.0f);
            SetDlgFloatInline22(g_106a1e84, 0x412, 0, 0.0f);
            SetDlgFloatInline22(g_106a1e84, 0x413, 0, 100.0f);
            SetDlgFloatInline22(g_106a1e84, 0x415, 0, 100.0f);
            SetDlgFloatInline22(g_106a1e84, 0x416, 0, 100.0f);
            SetDlgFloatInline22(g_106a1e84, 0x41a, 0, 100.0f);
            EnableWindow(GetDlgItem(g_106a1e84, 0x419), 0);
        }
        break;

    case 1:
        {
            c_Vector3 v;
            if (g_1022fc70.m_nSel)
                v = *GetFirstSelNode22()->m_xf->m_pos;

            if (g_1054ef80 != 1
                || (float)fabs(v.x - g_1054efc4.x) >= 1e-6f
                || (float)fabs(v.y - g_1054efc4.y) >= 1e-6f
                || (float)fabs(v.z - g_1054efc4.z) >= 1e-6f
                || !COM_TXT_strings_same(g_1054ef84, GetFirstSelName22())) {
                g_1054efc4 = v;
                SetDlgFloatInline22(g_106a1e84, 0x40d, 1, v.x);
                SetDlgFloatInline22(g_106a1e84, 0x40e, 1, v.y);
                SetDlgFloatInline22(g_106a1e84, 0x40f, 1, v.z);
            }

            if (g_1022fc70.m_nSel)
                v = GetFirstSelNode22()->m_xf->GetA();
            v.x *= 57.2957763671875f;
            v.y *= 57.2957763671875f;
            v.z *= 57.2957763671875f;

            if (g_1054ef80 != 1
                || (float)fabs(v.x - g_1054efd0.x) >= 1e-6f
                || (float)fabs(v.y - g_1054efd0.y) >= 1e-6f
                || (float)fabs(v.z - g_1054efd0.z) >= 1e-6f
                || !COM_TXT_strings_same(g_1054ef84, GetFirstSelName22())) {
                g_1054efd0 = v;
                SetDlgFloatInline22(g_106a1e84, 0x410, 1, v.x);
                SetDlgFloatInline22(g_106a1e84, 0x411, 1, v.y);
                SetDlgFloatInline22(g_106a1e84, 0x412, 1, v.z);
            }

            if (g_1022fc70.m_nSel)
                v = GetFirstSelNode22()->m_xf->GetB();
            v.x *= 100.0f;
            v.y *= 100.0f;
            v.z *= 100.0f;

            if (g_1054ef80 != 1
                || (float)fabs(v.x - g_1054efdc.x) >= 1e-6f
                || (float)fabs(v.y - g_1054efdc.y) >= 1e-6f
                || (float)fabs(v.z - g_1054efdc.z) >= 1e-6f
                || g_1054efe8 != g_1054efec
                || !COM_TXT_strings_same(g_1054ef84, GetFirstSelName22())) {
                g_1054efdc = v;
                g_1054efec = g_1054efe8;
                EnableWindow(GetDlgItem(g_106a1e84, 0x419), 1);
                if (g_1054efe8) {
                    SetDlgFloatInline22(g_106a1e84, 0x41a, 1, 100.0f);
                    SetDlgFloatInline22(g_106a1e84, 0x413, 0, v.x);
                    SetDlgFloatInline22(g_106a1e84, 0x415, 0, v.y);
                    SetDlgFloatInline22(g_106a1e84, 0x416, 0, v.z);
                } else {
                    SetDlgFloatInline22(g_106a1e84, 0x41a, 0, 100.0f);
                    SetDlgFloatInline22(g_106a1e84, 0x413, 1, v.x);
                    GAM_SetDlgFloat(g_106a1e84, 0x415, 1, v.y);
                    GAM_SetDlgFloat(g_106a1e84, 0x416, 1, v.z);
                }
                SetDlgItemTextA(g_106a1e84, 0x414, "Absolute");
                strcpy(g_1054ef84, g_1022fc70.GetFirstSel08());
            }
        }
        break;

    default:
        if (g_1054ef80 != (int)selCnt || g_1054efe8 != g_1054efec) {
            g_1054efec = g_1054efe8;
            GAM_SetDlgFloat(g_106a1e84, 0x40d, 1, 0.0f);
            GAM_SetDlgFloat(g_106a1e84, 0x40e, 1, 0.0f);
            GAM_SetDlgFloat(g_106a1e84, 0x40f, 1, 0.0f);
            GAM_SetDlgFloat(g_106a1e84, 0x410, 1, 0.0f);
            GAM_SetDlgFloat(g_106a1e84, 0x411, 1, 0.0f);
            GAM_SetDlgFloat(g_106a1e84, 0x412, 1, 0.0f);
            GAM_SetDlgFloat(g_106a1e84, 0x413, 1, 0.0f);
            GAM_SetDlgFloat(g_106a1e84, 0x415, 1, 0.0f);
            GAM_SetDlgFloat(g_106a1e84, 0x416, 1, 0.0f);
            EnableWindow(GetDlgItem(g_106a1e84, 0x419), 1);
            if (g_1054efe8) {
                GAM_SetDlgFloat(g_106a1e84, 0x41a, 1, 100.0f);
                GAM_SetDlgFloat(g_106a1e84, 0x413, 0, 100.0f);
                GAM_SetDlgFloat(g_106a1e84, 0x415, 0, 100.0f);
                GAM_SetDlgFloat(g_106a1e84, 0x416, 0, 100.0f);
            } else {
                GAM_SetDlgFloat(g_106a1e84, 0x41a, 0, 100.0f);
                GAM_SetDlgFloat(g_106a1e84, 0x413, 1, 100.0f);
                GAM_SetDlgFloat(g_106a1e84, 0x415, 1, 100.0f);
                GAM_SetDlgFloat(g_106a1e84, 0x416, 1, 100.0f);
            }
            SetDlgItemTextA(g_106a1e84, 0x414, "Relative");
        }
        break;
    }

    g_1054ef80 = selCnt;

    unsigned int j;
    for (j = 0; j < g_1022fc70.m_nSel; j++) {
        s_ED_slot22 *sl = g_1022fc70.m_slots[g_1022fc70.m_sel[j].m_id];
        if (sl && sl->m_node) {
            if (!g_106a2bf8.AnySet((unsigned char)ED_GetNodeTypeRights(sl->m_node->m_type)))
                break;
        }
    }
    if (j < g_1022fc70.m_nSel) {
        EnableWindow(GetDlgItem(g_106a1e84, 0x40d), 0);
        EnableWindow(GetDlgItem(g_106a1e84, 0x40e), 0);
        EnableWindow(GetDlgItem(g_106a1e84, 0x40f), 0);
        EnableWindow(GetDlgItem(g_106a1e84, 0x410), 0);
        EnableWindow(GetDlgItem(g_106a1e84, 0x411), 0);
        EnableWindow(GetDlgItem(g_106a1e84, 0x412), 0);
        EnableWindow(GetDlgItem(g_106a1e84, 0x413), 0);
        EnableWindow(GetDlgItem(g_106a1e84, 0x415), 0);
        EnableWindow(GetDlgItem(g_106a1e84, 0x416), 0);
        EnableWindow(GetDlgItem(g_106a1e84, 0x41a), 0);
        EnableWindow(GetDlgItem(g_106a1e84, 0x419), 0);
    }
}

static inline int GetNodeTypeRightsInline22(unsigned int type)
{
    switch (type) {
    case 0: case 1: case 7: case 0xd: case 0xe: case 0xf: case 0x11: case 0x102:
        return 1;
    case 6:
        return 0xb;
    case 8:
        return 5;
    case 9: case 0x13: case 0x101: case 0x103: case 0x104: case 0x105: case 0x106:
        return 0xa;
    case 0xa:
        return 4;
    case 0x10:
        return 8;
    default:
        LG(1, "ED_GetNodeTypeRights() - unknown node type: %d", type);
        return 0;
    }
}

static inline int AnySetInline22(unsigned char f)
{
    if (g_106a2c20 == 1) return 1;
    if ((f & 1) && g_106a2bf8.m_f[0]) return 1;
    if ((f & 2) && g_106a2bf8.m_f[1]) return 1;
    if ((f & 4) && g_106a2bf8.m_f[2]) return 1;
    if ((f & 8) && g_106a2bf8.m_f[3]) return 1;
    return 0;
}

static inline COLORREF ArgbToRef22(unsigned int c)
{
    return RGB((c >> 16) & 0xff, (c >> 8) & 0xff, c & 0xff);
}

// STUB: GAME 0x1007b730 frame 0x4ac vs 0x488 and register choice
BOOL CALLBACK ED_PropsDlgProc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    char buf[0x400];
    char tmp[0x34];

    switch (m) {
    case WM_DRAWITEM:
        {
            DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)lp;
            if (dis->CtlID == 0x40c) {
                COLORREF cr = ArgbToRef22(g_1022c8e0);
                HWND ctrl = GetDlgItem(w, 0x40c);
                HDC dc = GetDC(ctrl);
                HBRUSH br = CreateSolidBrush(cr);
                RECT rc = { 0, 0, 0, 0 };
                GetClientRect(ctrl, &rc);
                FillRect(dc, &rc, br);
                DeleteObject(br);
                ReleaseDC(ctrl, dc);
            } else if (dis->CtlID == 0x40e) {
                COLORREF cr = ArgbToRef22(g_102536f0);
                HWND ctrl = GetDlgItem(w, 0x40e);
                HDC dc = GetDC(ctrl);
                HBRUSH br = CreateSolidBrush(cr);
                RECT rc = { 0, 0, 0, 0 };
                GetClientRect(ctrl, &rc);
                FillRect(dc, &rc, br);
                DeleteObject(br);
                ReleaseDC(ctrl, dc);
            }
        }
        return 0;

    case WM_INITDIALOG:
        CheckDlgButton(w, 0x419, g_106a2bf8.m_f[0]);
        CheckDlgButton(w, 0x41a, g_106a2bf8.m_f[1]);
        CheckDlgButton(w, 0x41b, g_106a2bf8.m_f[2]);
        CheckDlgButton(w, 0x422, g_106a2bf8.m_f[3]);
        CheckDlgButton(w, 0x423, g_106a2c20);
        CheckDlgButton(w, 0x41c, g_106a2c24);
        if (g_106a2c24) {
            g_106a2c2c = 1;
            EnableWindow(GetDlgItem(w, 0x41e), 0);
        }
        CheckDlgButton(w, 0x41e, g_106a2c2c);
        if (g_106a2c2c) {
            g_106a2c34 = 1;
            EnableWindow(GetDlgItem(w, 0x420), 0);
        }
        CheckDlgButton(w, 0x420, g_106a2c34);
        CheckDlgButton(w, 0x41d, g_106a2c28);
        CheckDlgButton(w, 0x41f, g_106a2c38);
        if (g_1022fc70.m_nSlots)
            EnableWindow(GetDlgItem(w, 0x41d), 0);
        CheckDlgButton(w, 0x421, !g_101fbdf8);

        sprintf(tmp, "%d", (int)(g_101fc004 * (1.0f / 60.0f)));
        SetDlgItemTextA(w, 0x462, tmp);
        sprintf(tmp, "%d", g_101fbffc);
        SetDlgItemTextA(w, 0x464, tmp);

        {
            HWND cb = GetDlgItem(w, 0x4a5);
            SendMessageA(cb, CB_RESETCONTENT, 0, 0);
            SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"0 - Easy");
            SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"1 - Normal");
            SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"2 - Hard");
            SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)"3 - Vietnam");
            SendMessageA(cb, CB_SETCURSEL, g_106a2c30, 0);
            if (g_10777858 == 2)
                EnableWindow(cb, 0);
        }

        g_102536f0 = g_10778fa4;
        g_104f59a8 = g_1022ceb8.m_const;
        g_106ab3a4 = g_1022ceb8.m_block;
        g_1054eed8 = g_1022ceb8.m_field;
        g_1022c8e0 = g_1022ceb8.m_colorB;
        g_1054ef74 = g_1022ceb8.m_level;

        sprintf(buf, "%.2f", (double)g_1022ceb8.m_const);
        SetDlgItemTextA(w, 0x3eb, buf);
        sprintf(buf, "%d", (int)g_106ab3a4);
        SetDlgItemTextA(w, 0x3f5, buf);
        sprintf(buf, "%d", (int)g_1054eed8);
        SetDlgItemTextA(w, 0x469, buf);
        sprintf(buf, "%d", (int)g_1054ef74);
        SetDlgItemTextA(w, 0x46a, buf);

        SetFocus(GetDlgItem(w, IDOK));
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            g_106a2bf8.m_f[0] = IsDlgButtonChecked(w, 0x419);
            g_106a2bf8.m_f[1] = IsDlgButtonChecked(w, 0x41a);
            g_106a2bf8.m_f[2] = IsDlgButtonChecked(w, 0x41b);
            g_106a2bf8.m_f[3] = IsDlgButtonChecked(w, 0x422);
            g_106a2c20 = IsDlgButtonChecked(w, 0x423);
            g_106a2c24 = IsDlgButtonChecked(w, 0x41c);
            g_106a2c2c = IsDlgButtonChecked(w, 0x41e);
            g_106a2c34 = IsDlgButtonChecked(w, 0x420);
            g_106a2c28 = IsDlgButtonChecked(w, 0x41d);
            g_106a2c38 = IsDlgButtonChecked(w, 0x41f);
            g_101fbdf8 = !IsDlgButtonChecked(w, 0x421);

            GetDlgItemTextA(w, 0x462, tmp, 0x31);
            {
                int v = atoi(tmp);
                if (v > 0)
                    g_101fc004 = (float)v * 60.0f;
            }
            GetDlgItemTextA(w, 0x464, tmp, 0x31);
            {
                int v = atoi(tmp);
                if (v > 0)
                    g_101fbffc = v;
            }

            {
                int diff = SendMessageA(GetDlgItem(w, 0x4a5), CB_GETCURSEL, 0, 0);
                g_106a2c30 = diff;
                g_1080d608 = diff;
            }
            ED_WIN_OnSelChanged(g_106a1fd8);

            if (!g_106a2c20) {
                for (;;) {
                    unsigned int i;
                    for (i = 0; i < g_1022fc70.m_nSel; i++) {
                        unsigned int type = g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_type;
                        int rights = GetNodeTypeRightsInline22(type);
                        if (!AnySetInline22((unsigned char)rights))
                            break;
                    }
                    if (i == g_1022fc70.m_nSel)
                        break;
                    g_1022fc70.Remove(&g_1022fc70.m_sel[i]);
                }
            }

            g_10778fa4 = g_102536f0;
            COM_REG_SetDword("PTE_ED_PROP_BKCOLOR", g_102536f0);

            g_1022ceb8.m_const = g_104f59a8;
            g_1022ceb8.m_block = g_106ab3a4;
            g_1022ceb8.m_field = g_1054eed8;
            g_1022ceb8.m_colorB = g_1022c8e0;
            g_1022ceb8.m_level = g_1054ef74;
            g_1022ceb8.m_dirty = 1;
            g_1022ceb8.m_78 = (float)(int)g_1022ceb8.m_block * g_1022ceb8.m_const;
            g_1022ceb8.m_7c = (float)(int)g_1022ceb8.m_field * g_1022ceb8.m_78;

            COM_REG_SetDword("PTE_ED_PROP_GRID_CONST", (unsigned long)(int)g_1022ceb8.m_const);
            COM_REG_SetDword("PTE_ED_PROP_GRID_BLOCK", (int)g_1022ceb8.m_block);
            COM_REG_SetDword("PTE_ED_PROP_GRID_FIELD", (int)g_1022ceb8.m_field);
            COM_REG_SetDword("PTE_ED_PROP_GRID_COLORB", g_1022ceb8.m_colorB);
            COM_REG_SetDword("PTE_ED_PROP_GRID_PLANES", g_1022ceb8.m_planes);
            COM_REG_SetDword("PTE_ED_PROP_GRID_LEVEL", (int)g_1022ceb8.m_level);
            g_1022ceb8.Update();
            // fall through
        case IDCANCEL:
            EndDialog(w, 0);
            SetFocus(g_1077748c->GetWnd());
            break;

        case 0x3eb:
            GetDlgItemTextA(w, 0x3eb, buf, 0x3ff);
            {
                double d = atof(buf);
                if (d >= 0.001f)
                    g_104f59a8 = (float)d;
            }
            break;

        case 0x3f5:
            GetDlgItemTextA(w, 0x3f5, buf, 0x3ff);
            {
                short v = (short)atoi(buf);
                if (v >= 1)
                    g_106ab3a4 = v;
            }
            break;

        case 0x40c:
            {
                COLORREF cr = ArgbToRef22(g_1022c8e0);
                COLORREF cust[16];
                for (int i = 0; i < 16; i++)
                    cust[i] = 0xffffff;
                CHOOSECOLORA cc;
                memset(&cc, 0, sizeof(cc));
                cc.lStructSize = sizeof(cc);
                cc.hwndOwner = w;
                cc.rgbResult = cr;
                cc.lpCustColors = cust;
                cc.Flags = CC_RGBINIT | CC_FULLOPEN;
                if (ChooseColorA(&cc) && cc.rgbResult != cr)
                    cr = cc.rgbResult;
                g_1022c8e0 = 0xff000000 | ((cr & 0xff) << 16) | (cr & 0xff00) | ((cr >> 16) & 0xff);
                InvalidateRect(GetDlgItem(w, 0x40c), 0, 0);
            }
            break;

        case 0x40e:
            {
                COLORREF cr = ArgbToRef22(g_102536f0);
                COLORREF cust[16];
                for (int i = 0; i < 16; i++)
                    cust[i] = 0xffffff;
                CHOOSECOLORA cc;
                memset(&cc, 0, sizeof(cc));
                cc.lStructSize = sizeof(cc);
                cc.hwndOwner = w;
                cc.rgbResult = cr;
                cc.lpCustColors = cust;
                cc.Flags = CC_RGBINIT | CC_FULLOPEN;
                if (ChooseColorA(&cc) && cc.rgbResult != cr)
                    cr = cc.rgbResult;
                g_102536f0 = ((cr & 0xff) << 16) | (cr & 0xff00) | ((cr >> 16) & 0xff);
                InvalidateRect(GetDlgItem(w, 0x40e), 0, 0);
            }
            break;

        case 0x41c:
            g_106a2c24 = IsDlgButtonChecked(w, 0x41c);
            if (g_106a2c24) {
                g_106a2c2c = 1;
                CheckDlgButton(w, 0x41e, 1);
                EnableWindow(GetDlgItem(w, 0x41e), 0);
            } else {
                EnableWindow(GetDlgItem(w, 0x41e), 1);
            }
            // fall through
        case 0x41e:
            g_106a2c2c = IsDlgButtonChecked(w, 0x41e);
            if (g_106a2c2c) {
                g_106a2c34 = 1;
                CheckDlgButton(w, 0x420, 1);
                EnableWindow(GetDlgItem(w, 0x420), 0);
            } else {
                EnableWindow(GetDlgItem(w, 0x420), 1);
            }
            break;

        case 0x469:
            GetDlgItemTextA(w, 0x469, buf, 0x3ff);
            {
                short v = (short)atoi(buf);
                if (v >= 1)
                    g_1054eed8 = v;
            }
            break;

        case 0x46a:
            GetDlgItemTextA(w, 0x46a, buf, 0x3ff);
            {
                short v = (short)atoi(buf);
                if (v >= 0)
                    g_1054ef74 = v;
            }
            break;
        }
        return 0;
    }
    return 0;
}

static inline c_ED_tracks22 *GetCurTrack22(int *outIdx)
{
    int idx = SendDlgItemMessageA(g_10224320, 0x493, LB_GETCARETINDEX, 0, 0);
    if (idx == -1)
        return 0;
    if (outIdx)
        *outIdx = idx;
    int data = SendDlgItemMessageA(g_10224320, 0x493, LB_GETITEMDATA, idx, 0);
    if (data == -1)
        return 0;
    return (c_ED_tracks22 *)data;
}

// STUB: GAME 0x1002e1b0 frame 0xcc vs 0xd8 and helper inlining
BOOL CALLBACK ED_CamTabProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        return 1;

    case WM_HSCROLL:
        switch (LOWORD(wp)) {
        case 0: case 1: case 2: case 3: case 5: case 6: case 7:
            {
                c_ED_tracks22 *tr = GetCurTrack22(0);
                if (!tr)
                    return 1;
                int pos = SendMessageA((HWND)lp, WM_USER, 0, 0);
                double d = (double)pos * 0.01;
                if (d > 0.0)
                    d *= (double)1.1f;
                else
                    d *= (double)0.7f;
                double val = d * d * d + 1.0;

                int keyId = SendDlgItemMessageA(g_10224320, 0x495, 0x8007, 0, 0);
                int ctrlId = GetDlgCtrlID((HWND)lp);
                if (ctrlId == 0x4d9) {
                    if (tr->m_mode == 1) {
                        int idx = tr->Find(keyId, 1);
                        if (idx == (int)0x80000001)
                            return 1;
                        float fv = (float)val;
                        tr->m_curve1.Set3c(idx, fv);
                        s_ED_key22 k;
                        tr->GetKeyAt(idx, &k, 0);
                        k.m_2c = fv;
                        tr->SetBlock(idx, &k, 0);
                    } else {
                        int idx = tr->Find(keyId, 2);
                        if (idx == (int)0x80000001)
                            return 1;
                        float fv = (float)val;
                        tr->m_curve2.Set3c(idx, fv);
                        s_ED_ang22 a;
                        tr->GetAngAt(idx, &a, 0);
                        a.m_10 = fv;
                        tr->SetAngAt(idx, &a, 0);
                    }
                } else if (ctrlId == 0x444) {
                    if (tr->m_mode == 1) {
                        unsigned int i = 0;
                        for (;;) {
                            if (i >= tr->Count(1))
                                return 1;
                            if (tr->m_keys1[i]->m_id == keyId)
                                break;
                            i++;
                        }
                        if (i == 0x80000001)
                            return 1;
                        unsigned int prev = i - 1;
                        s_ED_key22c dummy;
                        s_ED_key22 k;
                        if (prev >= tr->Count(1))
                            return 1;
                        float fv = (float)val;
                        k = *tr->m_keys1[prev];
                        tr->m_curve1.Set3c(prev, fv);
                        k.m_2c = fv;
                        tr->SetBlock(prev, &k, 0);
                    } else {
                        int idx = tr->Find(keyId, 2);
                        if (idx == (int)0x80000001)
                            return 1;
                        unsigned int prev = idx - 1;
                        s_ED_ang22 a;
                        if (tr->GetAngAt(prev, &a, 0) != 0)
                            return 1;
                        float fv = (float)val;
                        tr->m_curve2.Set3c(prev, fv);
                        a.m_10 = fv;
                        tr->SetAngAt(prev, &a, 0);
                    }
                }
            }
            return 1;
        }
        return 1;

    case WM_COMMAND:
        {
            int id = LOWORD(wp);
            switch (id) {
            case IDOK:
                switch (GetDlgCtrlID(GetFocus())) {
                case 0x41c:
                case 0x41d:
                case 0x41e:
                    {
                        c_ED_tracks22 *tr = GetCurTrack22(0);
                        if (!tr)
                            break;
                        c_ED_tracks22 *tr2 = (c_ED_tracks22 *)GAM_ListSelData(g_10224320, 0);
                        s_ED_key22 k;
                        int idx;
                        if (!tr2) {
                            idx = -8;
                        } else {
                            int keyId = SendDlgItemMessageA(g_10224320, 0x495, 0x8007, 0, 0);
                            idx = tr2->Find(keyId, 1);
                            if (idx != (int)0x80000001) {
                                tr2->GetKey(keyId, &k, 1);
                                c_Vector3 tmp;
                                tr2->GetItem(idx, &tmp, tr2->m_mode);
                                tmp.Length();
                            }
                        }
                        if (idx == -8 || idx == (int)0x80000001)
                            break;
                        k.m_fov = GUI_DlgFloat(g_10224328, 0x469, 0) * 0.0174532924f;
                        GUI_DlgFloat(g_10224328, 0x462, 0);
                        k.m_pos.x = GUI_DlgFloat(g_10224328, 0x41c, 0);
                        k.m_pos.y = GUI_DlgFloat(g_10224328, 0x41d, 0);
                        k.m_pos.z = GUI_DlgFloat(g_10224328, 0x41e, 0);
                        k.m_id = SendDlgItemMessageA(g_10224320, 0x495, 0x8007, 0, 0);

                        int kid = k.m_id;
                        s_ED_key22c base, rel;
                        int f = tr->Find(kid, 1);
                        if (f != (int)0x80000001) {
                            (s_ED_key22 &)base = tr->m_base;
                            ED_KeySub(&base, &k, &rel);
                            rel.m_id = kid;
                            *tr->m_keys1[f] = rel;
                        }

                        unsigned int ci = 0;
                        while (ci < tr->Count(1)) {
                            if (tr->m_keys1[ci]->m_id == k.m_id)
                                break;
                            ci++;
                        }
                        if (ci >= tr->Count(1))
                            ci = 0x80000001;
                        tr->m_curve1.SetPos(ci, &k.m_pos, 4);
                        tr->m_cur.m_2c = 1.0f;
                        tr->m_cur = k;
                    }
                    break;
                case 0x462:
                    GAM_1002c6f0(g_10224320);
                    break;
                case 0x469:
                    {
                        s_ED_key22c k;
                        c_ED_tracks22 *tr = (c_ED_tracks22 *)GAM_ListSelData(g_10224320, 0);
                        if (!tr)
                            break;
                        int keyId = SendDlgItemMessageA(g_10224320, 0x495, 0x8007, 0, 0);
                        if (tr->Find(keyId, 1) == (int)0x80000001)
                            break;
                        int ok;
                        float fov = GUI_DlgFloat(g_10224328, 0x469, &ok);
                        if (ok) {
                            fov *= 0.0174532924f;
                            tr->SetTime(keyId, fov, 1);
                            k.m_fov = fov;
                            tr->SetB(&k, 8);
                        }
                    }
                    break;
                }
                break;

            case 0x40c:
                {
                    c_ED_tracks22 *tr = GetCurTrack22(0);
                    if (!tr)
                        break;
                    s_ED_key22c cur;
                    (s_ED_key22 &)cur = tr->m_cur;
                    c_Vector3 diff = cur.m_pos.Sub(g_10778178.x, g_10778178.y, g_10778178.z);
                    g_107781bc = (float)atan2(-diff.x, diff.y);
                    g_10777648 = -(float)atan2(diff.z, sqrt(diff.x * diff.x + diff.y * diff.y));
                    diff.Normalize();
                    c_Vector3 sc = GAM_VecScaleR(diff, 2.0f);
                    g_10778178 = cur.m_pos.Sub(sc.x, sc.y, sc.z);
                }
                break;

            case 0x40e:
                if (!IsDlgButtonChecked(g_10224320, 0x419)) {
                    MessageBoxA(g_10224320, "Only in Animate mode", "Info", 0);
                } else {
                    GAM_1002baf0(g_10224320);
                    s_ED_key22c k;
                    float spd;
                    int r = ED_TrackKey(g_10224320, &k, &spd);
                    if (r == -8 || r == (int)0x80000001)
                        ED_TrackShow(0, 0.0f);
                    else
                        ED_TrackShow(&k, spd);
                }
                break;

            case 0x416:
                {
                    c_ED_tracks22 *tr = GetCurTrack22(0);
                    if (!tr)
                        break;
                    int mode = tr->m_mode;
                    int f = tr->Find(tr->m_cur.m_id, mode);
                    if (f != (int)0x80000001)
                        tr->Remove(f, mode);
                    SendDlgItemMessageA(g_10224320, 0x495, 0x8009, tr->m_cur.m_id, 0);
                }
                break;

            case 0x49e:
                {
                    c_ED_tracks22 *tr = GetCurTrack22(0);
                    if (!tr)
                        break;
                    int mode = tr->m_mode;
                    int f = tr->Find(tr->m_cur.m_id, mode);
                    if (f != (int)0x80000001) {
                        if (mode == 1)
                            tr->m_curve1.AutoTan(f);
                        else if (mode == 2)
                            tr->m_curve2.AutoTan(f);
                    }
                    s_ED_key22c k;
                    float spd;
                    int r = ED_TrackKey(g_10224320, &k, &spd);
                    if (r == -8 || r == (int)0x80000001)
                        ED_TrackShow(0, 0.0f);
                    else
                        ED_TrackShow(&k, spd);
                }
                break;

            case 0x49f:
                Sleep(0);
                break;

            case 0x4a0:
                {
                    c_ED_tracks22 *tr = GetCurTrack22(0);
                    if (!tr)
                        break;
                    int mode = tr->m_mode;
                    int f = tr->Find(tr->m_cur.m_id, mode);
                    if (f != (int)0x80000001) {
                        if (mode == 1) {
                            c_Vector3 z;
                            z.x = 0.0f;
                            z.y = 0.0f;
                            z.z = 0.0f;
                            tr->m_curve1.SetTan(f, &z, 4);
                        } else if (mode == 2) {
                            tr->m_curve2.SetTan(f, &c_Vector3(0, 0, 0), 4);
                        }
                    }
                    s_ED_key22c k;
                    float spd;
                    int r = ED_TrackKey(g_10224320, &k, &spd);
                    if (r == -8 || r == (int)0x80000001)
                        ED_TrackShow(0, 0.0f);
                    else
                        ED_TrackShow(&k, spd);
                }
                break;

            case 0x4a4:
                GAM_LoadObjDlg(g_10224320);
                break;

            case 0x4da:
                DialogBoxParamA(g_1077748c->GetInst(), (LPCSTR)0xb2, g_10224320, GAM_100303a0, 0);
                break;
            }

            if (HIWORD(wp) == 0) {
                switch (id) {
                case 0x419:
                    {
                        int idx;
                        if (GetCurTrack22(&idx))
                            g_1022456c[idx].m_04 = IsDlgButtonChecked(h, 0x419) ? 1 : 0;
                    }
                    break;
                case 0x41a:
                    if (IsDlgButtonChecked(h, 0x41a))
                        CheckDlgButton(h, 0x41b, 0);
                    g_10224350 = 0;
                    g_1022434c = !g_1022434c;
                    break;
                case 0x41b:
                    if (IsDlgButtonChecked(h, 0x41b))
                        CheckDlgButton(h, 0x41a, 0);
                    g_1022434c = 0;
                    g_10224354 = 0;
                    g_10224350 = !g_10224350;
                    break;
                case 0x41e:
                    g_10224358 = IsDlgButtonChecked(h, 0x426) ? 4 : 2;
                    break;
                case 0x423:
                    g_10224358 = 1;
                    break;
                }
            }
        }
        return 1;
    }
    return 0;
}

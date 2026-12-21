// Editor dialogs and helpers: anim key lookup, name tree storage, tree view and list box fillers.
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <stdio.h>
#include <string.h>
#include <logs.h>

struct s_ED_animHdr {
    int _00[2];
    int m_num[3];                   // +0x08
    int m_start;                    // +0x14
    int m_end;                      // +0x18
};

struct s_ED_key5 {
    int _00;
    int m_t;
    int _08[3];
};

struct s_ED_key6 {
    int _00;
    int m_t;
    int _08[4];
};

struct s_ED_anim {
    s_ED_animHdr *m_hdr;
    s_ED_key5 *m_a;
    s_ED_key6 *m_b;
    s_ED_key5 *m_c;
};

class c_ED_anims {
public:
    int FindA(unsigned int i, int t, int mode, s_ED_key5 *out); // 0x10034010
    int FindB(unsigned int i, int t, int mode, s_ED_key6 *out); // 0x100340c0
    int FindC(unsigned int i, int t, int mode, s_ED_key5 *out); // 0x10034170

    s_ED_anim **m_items;
    int _04;
    unsigned int m_num;
};

// STUB: GAME 0x10034010 second copy of the tail not merged
int c_ED_anims::FindA(unsigned int i, int t, int mode, s_ED_key5 *out)
{
    int r = -1;
    int k;
    s_ED_key5 *p;
    if (i < m_num) {
        s_ED_anim *a = m_items[i];
        switch (mode) {
        case 2:
            if (t > a->m_hdr->m_end)
                goto fail;
            for (k = a->m_hdr->m_num[0] - 1; k >= 0; k--) {
                if (t > a->m_a[k].m_t)
                    break;
                r = k;
            }
            if (r == -1)
                goto fail;
            p = &a->m_a[r];
            break;
        case 1:
            if (t < a->m_hdr->m_start)
                goto fail;
            for (k = 0; k < a->m_hdr->m_num[0]; k++) {
                if (t < a->m_a[k].m_t)
                    break;
                r = k;
            }
            if (r == -1)
                goto fail;
            p = &a->m_a[r];
            break;
        default:
            goto fail;
        }
        *out = *p;
        return 1;
    }
fail:
    return 0;
}

// FUNCTION: GAME 0x100340c0
int c_ED_anims::FindB(unsigned int i, int t, int mode, s_ED_key6 *out)
{
    int r = -1;
    int k;
    if (i < m_num) {
        s_ED_anim *a = m_items[i];
        switch (mode) {
        case 2:
            if (t <= a->m_hdr->m_end) {
                for (k = a->m_hdr->m_num[1] - 1; k >= 0; k--) {
                    if (t > a->m_b[k].m_t)
                        break;
                    r = k;
                }
                if (r != -1) {
                    *out = a->m_b[r];
                    return 1;
                }
            }
            break;
        case 1:
            if (t >= a->m_hdr->m_start) {
                for (k = 0; k < a->m_hdr->m_num[1]; k++) {
                    if (t < a->m_b[k].m_t)
                        break;
                    r = k;
                }
                if (r != -1) {
                    *out = a->m_b[r];
                    return 1;
                }
            }
            break;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10034170
int c_ED_anims::FindC(unsigned int i, int t, int mode, s_ED_key5 *out)
{
    int r = -1;
    int k;
    if (i < m_num) {
        s_ED_anim *a = m_items[i];
        switch (mode) {
        case 2:
            if (t <= a->m_hdr->m_end) {
                for (k = a->m_hdr->m_num[2] - 1; k >= 0; k--) {
                    if (t > a->m_c[k].m_t)
                        break;
                    r = k;
                }
                if (r != -1) {
                    *out = a->m_c[r];
                    return 1;
                }
            }
            break;
        case 1:
            if (t >= a->m_hdr->m_start) {
                for (k = 0; k < a->m_hdr->m_num[2]; k++) {
                    if (t < a->m_c[k].m_t)
                        break;
                    r = k;
                }
                if (r != -1) {
                    *out = a->m_c[r];
                    return 1;
                }
            }
            break;
        }
    }
    return 0;
}

struct s_ED_name {
    char *m_name;
    s_ED_name *m_left;
    s_ED_name *m_right;
};

struct s_ED_nameRec {
    int m_name;
    int m_len;
    int m_left;
    int m_right;
};

// FUNCTION: GAME 0x10056210
int ED_SaveNames(s_ED_name *n, int pos, FILE *f)
{
    s_ED_nameRec r;
    r.m_name = pos + sizeof(r);
    r.m_len = strlen(n->m_name) + 1;
    int next = r.m_name + r.m_len;
    if (n->m_left) {
        r.m_left = next;
        next = ED_SaveNames(n->m_left, next, f);
    } else
        r.m_left = 0;
    if (n->m_right) {
        r.m_right = next;
        next = ED_SaveNames(n->m_right, next, f);
    } else
        r.m_right = 0;
    fseek(f, pos, SEEK_SET);
    fwrite(&r, sizeof(r), 1, f);
    fwrite(n->m_name, strlen(n->m_name) + 1, 1, f);
    return next;
}

struct s_ED_exp {
    char *m_name;
    s_ED_exp *m_next;
    s_ED_exp *m_child;
};

// GLOBAL: GAME 0x10393a20
TVITEMA g_10393a20;
// GLOBAL: GAME 0x1022faec
char g_1022faec[0x100];

int ED_StrICmp(const char *a, const char *b);       // 0x101d6700

// FUNCTION: GAME 0x100563a0
void ED_ExpandTree(s_ED_exp *list, HWND h, HTREEITEM it)
{
    g_10393a20.mask = TVIF_TEXT;
    g_10393a20.pszText = g_1022faec;
    g_10393a20.cchTextMax = 0xff;
    while (it) {
        g_10393a20.hItem = it;
        SendMessageA(h, TVM_GETITEMA, 0, (LPARAM)&g_10393a20);
        for (s_ED_exp *e = list; e; e = e->m_next) {
            if (!ED_StrICmp(g_1022faec, e->m_name)) {
                SendMessageA(h, TVM_EXPAND, TVE_EXPAND, (LPARAM)it);
                ED_ExpandTree(e->m_child, h, (HTREEITEM)SendMessageA(h, TVM_GETNEXTITEM, TVGN_CHILD, (LPARAM)it));
                break;
            }
        }
        it = (HTREEITEM)SendMessageA(h, TVM_GETNEXTITEM, TVGN_NEXT, (LPARAM)it);
    }
}

extern int g_106a5240[], g_106a5258[], g_106a524c[], g_106a5264, g_106a526c, g_106a5270, g_106a5274, g_106a5268;
extern int g_106a5280, g_106a5278, g_106a527c, g_106a5284, g_106a5290, g_106a5294;

// FUNCTION: GAME 0x10059c00
void ED_SaveView(FILE *f)
{
    int ver = 2;
    fwrite_safe(&ver, 1, 4, f);
    fwrite_safe(g_106a5240, 1, 12, f);
    fwrite_safe(g_106a5258, 1, 12, f);
    fwrite_safe(g_106a524c, 1, 12, f);
    fwrite_safe(&g_106a5264, 1, 4, f);
    fwrite_safe(&g_106a526c, 1, 4, f);
    fwrite_safe(&g_106a5270, 1, 4, f);
    fwrite_safe(&g_106a5274, 1, 4, f);
    fwrite_safe(&g_106a5268, 1, 4, f);
    fwrite_safe(&g_106a5280, 1, 4, f);
    fwrite_safe(&g_106a5278, 1, 4, f);
    fwrite_safe(&g_106a527c, 1, 4, f);
    fwrite_safe(&g_106a5284, 1, 4, f);
    fwrite_safe(&g_106a5290, 1, 4, f);
    fwrite_safe(&g_106a5294, 1, 4, f);
}

struct s_ED_mapName {
    char m_name[0x2c];
};

extern unsigned int g_106a2cb0;
extern s_ED_mapName g_106a2cb4[];

// FUNCTION: GAME 0x1005a5f0
void ED_FillMapList(HWND h)
{
    int sel = SendMessageA(GetDlgItem(h, 0x483), LB_GETCURSEL, 0, 0);
    HWND lb = GetDlgItem(h, 0x483);
    SendMessageA(lb, LB_RESETCONTENT, 0, 0);
    for (unsigned int i = 0; i < g_106a2cb0; i++)
        SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)g_106a2cb4[i].m_name);
    if (sel >= 0)
        SendMessageA(lb, LB_SETCURSEL, sel, 0);
    SendDlgItemMessageA(h, 0x552, CB_ADDSTRING, 0, (LPARAM)"LOW");
    SendDlgItemMessageA(h, 0x552, CB_ADDSTRING, 0, (LPARAM)"MEDIUM");
    SendDlgItemMessageA(h, 0x552, CB_ADDSTRING, 0, (LPARAM)"HIGH");
}

// GLOBAL: GAME 0x1054d9a0
int g_1054d9a0;

// FUNCTION: GAME 0x1005cba0
BOOL CALLBACK ED_ModeDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL:
            EndDialog(h, 0);
            break;
        case IDOK:
            g_1054d9a0 = IsDlgButtonChecked(h, 0x419) == 1;
            if (IsDlgButtonChecked(h, 0x41d) == 1)
                EndDialog(h, 1);
            else
                EndDialog(h, 2);
            break;
        }
        break;
    case WM_INITDIALOG:
        CheckRadioButton(h, 0x41d, 0x41e, 0x41d);
        CheckDlgButton(h, 0x419, g_1054d9a0);
        SetFocus(GetDlgItem(h, 1));
        break;
    }
    return 0;
}

struct s_ED_lightSel {
    unsigned char _00[0x80];
    int m_light;
};

// GLOBAL: GAME 0x1054d33c
s_ED_lightSel *g_1054d33c;

void ED_LightDlgSync(HWND h);                       // 0x100722d0
extern "C" int __stdcall ED_ChooseColor(CHOOSECOLORA *c); // 0x101d526c

// STUB: GAME 0x100740e0 light pointer loaded into eax, byte order of the colour mix
void ED_PickLightColor(HWND h)
{
    COLORREF cust[16];
    CHOOSECOLORA cc;
    ED_LightDlgSync(h);
    for (int i = 0; i < 16; i++)
        cust[i] = 0xffffff;
    unsigned long c = LIG_GetDwColor(LIG_LIGHT_GetColor((s_lig_light *)g_1054d33c->m_light));
    unsigned long rgb = (((GetRValue(c) << 8) + GetGValue(c)) << 8) + GetBValue(c);
    memset(&cc, 0, sizeof(cc));
    cc.lStructSize = sizeof(cc);
    cc.hwndOwner = h;
    cc.rgbResult = rgb;
    cc.lpCustColors = cust;
    cc.Flags = CC_RGBINIT | CC_FULLOPEN;
    if (ED_ChooseColor(&cc) && rgb != cc.rgbResult) {
        int r = GetRValue(cc.rgbResult);
        int g = GetGValue(cc.rgbResult);
        int b = GetBValue(cc.rgbResult);
        SetDlgItemInt(h, 0x41c, r, TRUE);
        SetDlgItemInt(h, 0x41d, g, TRUE);
        SetDlgItemInt(h, 0x41e, b, TRUE);
        ED_LightDlgSync(h);
    }
}

struct s_ED_clip {
    int _00[2];
    float m_fps;
    unsigned int m_frames;
};

struct s_ED_clipItem {
    unsigned char _00[0x140];
    s_ED_clip **m_140;
    unsigned char _144[0x14];
};

extern HWND g_104f59b0;
extern unsigned int g_104f5ad4;
extern s_ED_clipItem g_104f5adc[];

// FUNCTION: GAME 0x10084c30
void ED_FillClipInfo()
{
    char buf[256];
    HWND lb = GetDlgItem(g_104f59b0, 0x465);
    SendMessageA(lb, LB_RESETCONTENT, 0, 0);
    if (g_104f5ad4 >= 0x400)
        return;
    s_ED_clipItem *it = &g_104f5adc[g_104f5ad4];
    if (!it->m_140)
        return;
    sprintf(buf, "lenght: %2.2f sec", (float)it->m_140[0]->m_frames / it->m_140[0]->m_fps);
    SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)buf);
    sprintf(buf, "frames: %d", it->m_140[0]->m_frames);
    SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)buf);
    sprintf(buf, "fps: %2.2f", it->m_140[0]->m_fps);
    SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)buf);
}

extern unsigned int g_104f5ad8;

struct s_ED_clipRow {
    unsigned char _00[0x100];
    char m_name[0x48];
    float m_len;                    // +0x148
    unsigned char _14c[0xc];
};

#define ED_ROWS ((s_ED_clipRow *)g_104f5adc)

// STUB: GAME 0x10084d40 sel kept in its argument slot
unsigned int ED_SortClips(unsigned int sel)
{
    for (unsigned int i = 0; i < g_104f5ad8; i++)
        for (unsigned int j = 0; j < g_104f5ad8 - 1; j++)
            if (strcmp(ED_ROWS[j].m_name, ED_ROWS[j + 1].m_name) > 0) {
                if (sel == j)
                    sel = j + 1;
                else if (sel == j + 1)
                    sel = j;
                s_ED_clipRow t = ED_ROWS[j];
                ED_ROWS[j] = ED_ROWS[j + 1];
                ED_ROWS[j + 1] = t;
            }
    return sel;
}

extern int g_1054badc;
extern float g_1054bae4;
// GLOBAL: GAME 0x1054baec
float g_1054baec;

static inline float ED_CurLen()
{
    if (g_104f5ad4 < 0x400)
        return ED_ROWS[g_104f5ad4].m_len;
    return 1.0f;
}

double ED_atof(const char *s);                      // 0x101d669b

// FUNCTION: GAME 0x100854c0
void ED_OnTimeEdit()
{
    char buf[64];
    if (g_1054badc)
        return;
    if (!GetDlgItemTextA(g_104f59b0, 0x41c, buf, 63))
        return;
    float f = ED_atof(buf);
    if (f < 0.0f)
        f = 0.0f;
    if (f > ED_CurLen())
        f = ED_CurLen();
    g_1054bae4 = g_1054baec = f;
}

struct s_ED_ref {
    int m_id;
    s_ED_clip *m_obj;
};

struct s_ED_grp {
    char m_name[0x20];
    unsigned int m_num;
    s_ED_ref *m_refs;
    int m_28;
};

class c_ED_groups {
public:
    void Save(FILE *f, int old);                    // 0x10088540

    unsigned int m_num;
    s_ED_grp m_grp[1];
};

// STUB: GAME 0x10088540 scratch register rotation
void c_ED_groups::Save(FILE *f, int old)
{
    int mark;
    if (!old) {
        mark = -1;
        fwrite_safe(&mark, 1, 4, f);
    }
    fwrite_safe(&m_num, 1, 4, f);
    int none[2] = { 0, 0 };
    for (unsigned int i = 0; i < m_num; i++) {
        fwrite_safe(m_grp[i].m_name, 1, 0x20, f);
        fwrite_safe(&m_grp[i].m_num, 1, 4, f);
        for (unsigned int j = 0; j < m_grp[i].m_num; j++) {
            fwrite_safe(&m_grp[i].m_refs[j].m_id, 1, 4, f);
            s_ED_clip *o = m_grp[i].m_refs[j].m_obj;
            if (o)
                fwrite_safe((char *)o + 0x50, 1, 8, f);
            else
                fwrite_safe(none, 1, 8, f);
        }
        if (!old)
            fwrite_safe(&m_grp[i].m_28, 1, 4, f);
    }
}

struct s_ED_phs {
    int _00;
    unsigned char m_04;
};

struct s_ED_node {
    int _00[2];
    char m_name[0x50];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_nch;             // +0x68
    s_ED_node **m_ch;               // +0x6c
    int _70;
    s_ED_node *m_74;
    int _78;
    int m_7c;
    s_ED_phs *m_80;
    int _84;
    void *m_88;
    void *m_8c;
    c_COM_BURN_obj *m_90;
};

void ED_InitDyn(s_ED_node *n, int a, int b, void *c, int d, int e); // 0x1008a4d0
void ED_InitDyn2(s_ED_phs *p, int a, int b, s_ED_node *n, int c);   // 0x10089f50
extern HANDLE g_heap;

// FUNCTION: GAME 0x1008a5f0
void ED_InitDynTree(s_ED_node *n, void *a, int b, int c)
{
    if (n->m_58 & 0x8000)
        return;
    if (n->m_7c == 1 && n->m_80 && (n->m_80->m_04 & 8)) {
        if (n->m_88) {
            ED_InitDyn(n, 0, 0, a, b, c);
            if (n->m_74->m_90)
                n->m_90 = COM_BURNOBJ_Duplicate(n->m_74->m_90, (s_NOD *)n);
        } else
            LG(1, "dynamic object with missing phs_init: %s", n->m_name);
    }
    for (unsigned int i = 0; i < n->m_nch; i++)
        ED_InitDynTree(n->m_ch[i], a, b, c);
}

// FUNCTION: GAME 0x1008a6a0
void ED_InitBurnTree(s_ED_node *n, int burn, int b)
{
    if (n->m_58 & 0x8000)
        return;
    if (n->m_7c == 1) {
        if (n->m_80) {
            if (!(n->m_80->m_04 & 8))
                goto kids;
        } else if (!(n->m_58 & 0x2000))
            goto kids;
        s_ED_node *s = n->m_74;
        if (s && s->m_88 && !s->m_8c) {
            ED_InitDyn2(s->m_80, 0, 0, n, b);
            if (burn && s->m_8c && !s->m_90 && !(s->m_58 & 0x20)) {
                s->m_90 = (c_COM_BURN_obj *)HeapAlloc(g_heap, 0, 0x28);
                if (!COM_BURNOBJ_Init(s->m_90, (s_NOD *)s)) {
                    if (s->m_90) {
                        HeapFree(g_heap, 0, s->m_90);
                        s->m_90 = 0;
                    }
                }
            }
        }
    }
kids:
    for (unsigned int i = 0; i < n->m_nch; i++)
        ED_InitBurnTree(n->m_ch[i], burn, b);
}

struct s_ED_area {
    int m_00;
    char m_name[0x20];
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
};

// FUNCTION: GAME 0x1008b690
void ED_SaveAreas(FILE *f)
{
    unsigned int i, len;
    i = 2;
    fwrite_safe(&i, 1, 4, f);
    for (i = 1; i < 0x40; i++) {
        s_ED_area *a = (s_ED_area *)COM_SAREA_Get(i);
        if (a->m_name[0]) {
            fwrite_safe(&i, 1, 4, f);
            len = strlen(a->m_name);
            fwrite_safe(&len, 1, 4, f);
            fwrite_safe(a->m_name, 1, len, f);
            fwrite_safe(&a->m_24, 1, 4, f);
            fwrite_safe(&a->m_28, 1, 4, f);
            fwrite_safe(&a->m_2c, 1, 4, f);
            fwrite_safe(&a->m_00, 1, 4, f);
            fwrite_safe(&a->m_30, 1, 4, f);
        }
    }
    len = -1;
    fwrite_safe(&len, 1, 4, f);
}

struct s_ED_scol {
    unsigned char _00[0x5c];
    void *m_5c;
    int _60;
    unsigned int m_64;
};

struct s_ED_scr {
    int _00;
    s_ED_scol *m_04;
    char m_name[0x54];
    int m_5c;
    unsigned char _60[0x20];
    int *m_80;
};

unsigned int ED_fread(void *p, unsigned int size, unsigned int n, FILE *f); // 0x101d5d3f

static inline int ED_ReadBase(FILE *f, s_ED_scr *s)
{
    unsigned int len;
    if (ED_fread(&len, 1, 4, f) < 4)
        return 0;
    if (len > ED_fread(s->m_name, 1, len, f))
        return 0;
    if (s->m_04) {
        if (ED_fread(s->m_04->m_5c, 1, 0x24, f) < 0x24)
            return 0;
        s->m_04->m_64 |= 4;
    }
    if (ED_fread(&s->m_5c, 1, 4, f) < 4)
        return 0;
    return 1;
}

// STUB: GAME 0x100904e0 scratch register rotation after the length check
int ED_ReadScrA(FILE *f, s_ED_scr *s)
{
    unsigned short ver;
    if (!s->m_80)
        return 0;
    if (ED_fread(&ver, 1, 2, f) < 2)
        return 0;
    switch (ver) {
    case 1:
        if (!ED_ReadBase(f, s))
            return 0;
        return ED_fread(&s->m_80[1], 1, 4, f) >= 4;
    }
    return 0;
}

// STUB: GAME 0x100905c0 scratch register rotation after the length check
int ED_ReadScrB(FILE *f, s_ED_scr *s)
{
    unsigned short ver;
    if (!s->m_80)
        return 0;
    if (ED_fread(&ver, 1, 2, f) < 2)
        return 0;
    switch (ver) {
    case 1:
        if (!ED_ReadBase(f, s))
            return 0;
        if (ED_fread(s->m_80, 1, 12, f) < 12)
            return 0;
        s->m_80[2] = -1;
        return 1;
    }
    return 0;
}

// STUB: GAME 0x100906b0 scratch register rotation after the length check
int ED_ReadScrC(FILE *f, s_ED_scr *s)
{
    unsigned short ver;
    if (ED_fread(&ver, 1, 2, f) < 2)
        return 0;
    switch (ver) {
    case 1:
        if (!ED_ReadBase(f, s))
            return 0;
        return ED_fread(&s->m_80, 1, 4, f) >= 4;
    }
    return 0;
}

// STUB: GAME 0x10090780 scratch register rotation after the length check
int ED_ReadScrD(FILE *f, s_ED_scr *s)
{
    unsigned short ver;
    if (!s->m_80)
        return 0;
    if (ED_fread(&ver, 1, 2, f) < 2)
        return 0;
    switch (ver) {
    case 1:
        if (!ED_ReadBase(f, s))
            return 0;
        return ED_fread(s->m_80, 1, 8, f) >= 8;
    }
    return 0;
}

// STUB: GAME 0x10090860 scratch register rotation after the length check
int ED_ReadScrE(FILE *f, s_ED_scr *s)
{
    unsigned short ver;
    if (!s->m_80)
        return 0;
    if (ED_fread(&ver, 1, 2, f) < 2)
        return 0;
    switch (ver) {
    case 1:
        if (!ED_ReadBase(f, s))
            return 0;
        return ED_fread(s->m_80, 1, 4, f) >= 4;
    }
    return 0;
}

struct s_ED_v3 {
    float x, y, z;
};

// GLOBAL: GAME 0x106ad170
s_ED_v3 g_106ad170[6];

// FUNCTION: GAME 0x100a7e60
void ED_InitIconQuad()
{
    g_106ad170[0].x = 0.05f;
    g_106ad170[0].y = -0.05f;
    g_106ad170[0].z = 0.0f;
    g_106ad170[1].x = 0.05f;
    g_106ad170[1].y = 0.05f;
    g_106ad170[1].z = 0.0f;
    g_106ad170[2].x = 0.0f;
    g_106ad170[2].y = 0.05f;
    g_106ad170[2].z = 0.0f;
    g_106ad170[3].x = 0.05f;
    g_106ad170[3].y = -0.05f;
    g_106ad170[3].z = 0.0f;
    g_106ad170[4].x = 0.0f;
    g_106ad170[4].y = 0.05f;
    g_106ad170[4].z = 0.0f;
    g_106ad170[5].x = 0.0f;
    g_106ad170[5].y = -0.05f;
    g_106ad170[5].z = 0.0f;
}

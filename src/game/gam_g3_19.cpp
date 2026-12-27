// Group 19 (TODO_3): 3 medium-large dialog procedures (1927 B - 2447 B).
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>

struct s_ED_sel {
    int m_0;
    void *m_4;
};

struct s_ED_phs19 {
    int m_00;
    int m_04;
    int m_08;
    float m_0c;
    float m_10;
    float m_14;
    int m_18;
    int m_1c;
};

struct s_ED_obj19 {
    int m_00;
    unsigned int m_flags;                           // +0x04
    char _08[0x2c];
    s_ED_phs19 *m_34;                               // +0x34
};

struct s_NOD19 {
    char _00[0x58];
    unsigned int m_58;
    char _5c[0x18];
    s_NOD19 *m_74;
    int _78;
    int m_7c;
    s_ED_obj19 *m_80;
    int _84;
    s_ED_phs19 *m_88;
};

struct s_ED_tree {
    char *m_name;
    int m_isDir;
    s_ED_tree *m_sib;
    s_ED_tree *m_child;
};

struct st_img_imageinfo {
    unsigned int m_fmt;                             // +0x00
    unsigned int m_w;                               // +0x04
    unsigned int m_h;                               // +0x08
    int _0c[4];
    unsigned int m_mips;                            // +0x1c
    int _20[2];
};

struct s_ED_quadVtx19 {
    float x, y, z, rhw;
    unsigned int col;
    float u, v;
};

struct s_ED_ddsItem19 {
    char *m_path;
    int m_lbIdx;
    HTREEITEM m_hItem;
    s_ED_ddsItem19 *m_next;
    s_ED_ddsItem19 *m_prev;
};

struct s_GAM_desc19 {
    char *m_00;
    char *m_04;
    char *m_08;
    char *m_0c;
    char *m_10;
    int _14[13];
    s_GAM_desc19 *m_next;                           // +0x48
    s_GAM_desc19 *m_prev;                           // +0x4c
    int m_lbIdx;                                    // +0x50
};

struct s_GAM_b5List19 {
    char *m_00;
    char *m_04;
    char *m_08;
    s_GAM_desc19 *m_head;
};

struct s_ED_mpArg19 {
    s_GAM_desc19 *m_item;
    char *m_04;
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv19 {
public:
    V10(A)
    virtual void Clear(int a, int b, int c, int d, int e, unsigned int col, int g); // +0x28 (10)
    virtual void B1(); virtual void B2(); virtual void B3(); virtual void B4();
    virtual void B5(); virtual void B6(); virtual void B7(); virtual void B8(); virtual void B9();
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7(); virtual void C8(); virtual void C9();
    V10(D) V10(E)
    virtual void DrawPrim(void *v, int cnt, int fvf, int type, void *tex, int a, int b, int c); // +0xc8 (50)
    virtual void F1(); virtual void F2(); virtual void F3(); virtual void F4();
    virtual void F5(); virtual void F6(); virtual void F7(); virtual void F8(); virtual void F9();
    V10(G) V10(H) V10(I) V10(J)
    virtual void K0();
    virtual void *LoadTex(char *name, int a, int b); // +0x194 (101)
    virtual void K2();
    virtual void FreeTex(void *tex);                // +0x19c (103)
    virtual void K4(); virtual void K5(); virtual void K6(); virtual void K7(); virtual void K8(); virtual void K9();
    V10(L) V10(M) V10(N) V10(O) V10(P) V10(Q) V10(R) V10(S) V10(T)
    virtual void U0(); virtual void U1();
    virtual HBITMAP CaptureRect(RECT *rc);          // +0x328 (202)
};

__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) int IMG_GetImageInfo(char *, st_img_imageinfo *);

void ED_TreeFill(s_ED_tree *t, HWND w, HTREEITEM parent); // 0x10052ce0
s_ED_tree *GAM_FreeLNodes(s_ED_tree *n);            // 0x10052e10
s_ED_tree *GAM_10054150(char *prefix, char *pattern); // 0x10054150
HBITMAP ED_LoadBmp(char *name, int *outW, int *outH, int bpp); // 0x1005c1a0
void TREE_GetPath(HWND tree, HTREEITEM it, char *out, char *leaf); // 0x10096840
s_GAM_desc19 *GAM_10097640();                       // 0x10097640
s_GAM_desc19 *GAM_DescCopy(s_GAM_desc19 *s);        // 0x100976c0
void GAM_FreeBuf5(s_GAM_desc19 *b);                 // 0x10097a40
void GAM_10097be0(s_GAM_b5List19 *p);               // 0x10097be0
BOOL CALLBACK GAM_10098a80(HWND, UINT, WPARAM, LPARAM); // 0x10098a80

extern s_NOD19 *g_101fdaf4;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern HTREEITEM g_102536e4;
extern char g_1039378c[];
extern s_ED_ddsItem19 *g_103952cc;
extern int g_1054eedc;
extern s_ED_ddsItem19 **g_1054ef70;
extern s_GAM_b5List19 *g_10551eb8;
extern RECT g_106a1fdc;
extern char g_106a28dc[];
extern int g_106abbc0;
extern int g_106abbc4;
extern c_GAM_drv19 *g_1077748c;
extern HANDLE g_1077774c;

// STUB: GAME 0x10056450 30.4% ebx/ebp register swap and switch tree layout
BOOL CALLBACK ED_Dlg11(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_DESTROY:
        g_101fdaf4 = (s_NOD19 *)1;
        g_106abbc0 = 0;
        g_106abbc4 = 0;
        break;
    case WM_INITDIALOG:
        if (w) {
            SetWindowPos(w, 0, g_106a1fdc.left, g_106a1fdc.top,
                g_106a1fdc.right - g_106a1fdc.left, g_106a1fdc.bottom - g_106a1fdc.top, 0);
        }
        SendMessageA(w, 0x46f, 0, 0);
        break;
    case WM_COMMAND:
        if (LOWORD(wp) == 0x537 && HIWORD(wp) == CBN_SELENDOK) {
            int sel = SendDlgItemMessageA(w, 0x537, CB_GETCURSEL, 0, 0) + 1;
            s_ED_obj19 *obj = g_101fdaf4->m_80;
            if (g_106abbc0 == 2) {
                switch (g_106abbc4) {
                case 1:
                    if (sel == 2) {
                        s_ED_phs19 *p = (s_ED_phs19 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_phs19));
                        g_101fdaf4->m_88 = p;
                        if (!p) break;
                        memset(p, 0, sizeof(s_ED_phs19));
                        if (g_101fdaf4->m_58 & 0x4000000) {
                            g_101fdaf4->m_88->m_18 = 2;
                            g_101fdaf4->m_88->m_1c = 2;
                        } else {
                            g_101fdaf4->m_88->m_18 = 0;
                            g_101fdaf4->m_88->m_1c = 0;
                        }
                        g_101fdaf4->m_88->m_14 = 800.0f;
                        g_101fdaf4->m_88->m_0c = 1.0f;
                        g_101fdaf4->m_88->m_10 = 0.5f;
                        g_101fdaf4->m_88->m_00 = 1;
                        g_101fdaf4->m_88->m_0c = 0.0f;
                        obj->m_flags |= 8;
                        g_106abbc4 = 2;
                    } else if (sel == 3) {
                        s_ED_phs19 *p = (s_ED_phs19 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_phs19));
                        g_101fdaf4->m_88 = p;
                        if (!p) break;
                        memset(p, 0, sizeof(s_ED_phs19));
                        if (g_101fdaf4->m_58 & 0x4000000) {
                            g_101fdaf4->m_88->m_18 = 2;
                            g_101fdaf4->m_88->m_1c = 2;
                        } else {
                            g_101fdaf4->m_88->m_18 = 0;
                            g_101fdaf4->m_88->m_1c = 0;
                        }
                        g_101fdaf4->m_88->m_14 = 800.0f;
                        g_101fdaf4->m_88->m_0c = 1.0f;
                        g_101fdaf4->m_88->m_10 = 0.5f;
                        g_101fdaf4->m_88->m_00 = 1;
                        s_ED_phs19 *p2 = (s_ED_phs19 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_phs19));
                        obj->m_34 = p2;
                        if (!p2) {
                            if (g_101fdaf4->m_88) {
                                HeapFree(g_1077774c, 0, g_101fdaf4->m_88);
                                g_101fdaf4->m_88 = 0;
                            }
                            g_101fdaf4->m_88 = 0;
                            break;
                        }
                        memset(p2, 0, sizeof(s_ED_phs19));
                        obj->m_34->m_14 = 800.0f;
                        obj->m_34->m_0c = 1.0f;
                        obj->m_34->m_10 = 0.5f;
                        obj->m_34->m_00 = 1;
                        obj->m_flags |= 8;
                        g_106abbc4 = 4;
                    }
                    break;
                case 2:
                    if (sel == 1) {
                        if (g_101fdaf4->m_88) {
                            HeapFree(g_1077774c, 0, g_101fdaf4->m_88);
                            g_101fdaf4->m_88 = 0;
                        }
                        g_101fdaf4->m_88 = 0;
                        obj->m_flags &= ~8;
                        g_106abbc4 = 1;
                    } else if (sel == 3) {
                        s_ED_phs19 *p2 = (s_ED_phs19 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_phs19));
                        obj->m_34 = p2;
                        if (!p2) break;
                        memset(p2, 0, sizeof(s_ED_phs19));
                        obj->m_34->m_14 = 800.0f;
                        obj->m_34->m_0c = 1.0f;
                        obj->m_34->m_10 = 0.5f;
                        obj->m_34->m_00 = 1;
                        g_106abbc4 = 4;
                    }
                    break;
                case 4:
                    if (sel == 1) {
                        if (g_101fdaf4->m_88) {
                            HeapFree(g_1077774c, 0, g_101fdaf4->m_88);
                            g_101fdaf4->m_88 = 0;
                        }
                        g_101fdaf4->m_88 = 0;
                        if (obj->m_34) {
                            HeapFree(g_1077774c, 0, obj->m_34);
                            obj->m_34 = 0;
                        }
                        obj->m_34 = 0;
                        obj->m_flags &= ~8;
                        g_106abbc4 = 1;
                    } else if (sel == 2) {
                        if (obj->m_34) {
                            HeapFree(g_1077774c, 0, obj->m_34);
                            obj->m_34 = 0;
                        }
                        obj->m_34 = 0;
                        g_101fdaf4->m_88->m_0c = 0.0f;
                        g_106abbc4 = 2;
                    }
                    break;
                }
            } else if (g_106abbc0 == 3) {
                switch (g_106abbc4) {
                case 1:
                    if (sel == 2) {
                        obj->m_flags |= 8;
                        g_101fdaf4->m_88->m_0c = 0.0f;
                        g_106abbc4 = 2;
                    } else if (sel == 3) {
                        obj->m_flags |= 8;
                        g_101fdaf4->m_88->m_0c = g_101fdaf4->m_74->m_88->m_0c;
                        g_106abbc4 = 3;
                    } else if (sel == 4) {
                        obj->m_flags |= 8;
                        goto alloc_custom;
                    }
                    break;
                case 2:
                    if (sel == 1) {
                        obj->m_flags &= ~8;
                        g_106abbc4 = 1;
                    } else if (sel == 3) {
                        g_101fdaf4->m_88->m_0c = g_101fdaf4->m_74->m_88->m_0c;
                        g_106abbc4 = 3;
                    } else if (sel == 4) {
                        goto alloc_custom;
                    }
                    break;
                case 3:
                    if (sel == 1) {
                        obj->m_flags &= ~8;
                        g_106abbc4 = 1;
                    } else if (sel == 2) {
                        g_101fdaf4->m_88->m_0c = 0.0f;
                        g_106abbc4 = 2;
                    } else if (sel == 4) {
                    alloc_custom:
                        s_ED_phs19 *p2 = (s_ED_phs19 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_phs19));
                        obj->m_34 = p2;
                        if (!p2) break;
                        memset(p2, 0, sizeof(s_ED_phs19));
                        obj->m_34->m_14 = g_101fdaf4->m_74->m_88->m_14;
                        obj->m_34->m_0c = g_101fdaf4->m_74->m_88->m_0c;
                        obj->m_34->m_10 = g_101fdaf4->m_74->m_88->m_10;
                        obj->m_34->m_00 = 1;
                        g_106abbc4 = 4;
                    }
                    break;
                case 4:
                    if (sel == 1) {
                        if (obj->m_34) {
                            HeapFree(g_1077774c, 0, obj->m_34);
                            obj->m_34 = 0;
                        }
                        obj->m_34 = 0;
                        obj->m_flags &= ~8;
                        g_106abbc4 = 1;
                    } else if (sel == 2) {
                        if (obj->m_34) {
                            HeapFree(g_1077774c, 0, obj->m_34);
                            obj->m_34 = 0;
                        }
                        obj->m_34 = 0;
                        g_106abbc4 = 2;
                    } else if (sel == 3) {
                        if (obj->m_34) {
                            HeapFree(g_1077774c, 0, obj->m_34);
                            obj->m_34 = 0;
                        }
                        obj->m_34 = 0;
                        g_101fdaf4->m_88->m_0c = 0.0f;
                        g_106abbc4 = 3;
                    }
                    break;
                }
            }
        }
        break;
    case 0x46f:
        if (g_1022fca0 == 1 && g_1022fc9c[0].m_4 && ((s_NOD19 *)g_1022fc9c[0].m_4)->m_80) {
            s_NOD19 *n = (s_NOD19 *)g_1022fc9c[0].m_4;
            if (g_101fdaf4 == n)
                break;
            g_101fdaf4 = n;
            if (n->m_74->m_88)
                g_106abbc0 = 3;
            else
                g_106abbc0 = (n->m_58 & 0x2000000) ? 2 : 1;

            s_ED_obj19 *obj = n->m_80;
            switch (g_106abbc0) {
            case 1:
                g_106abbc4 = 1;
                break;
            case 2:
                if (!n->m_88)
                    g_106abbc4 = 1;
                else
                    g_106abbc4 = obj->m_34 ? 4 : 2;
                break;
            case 3:
                if (0 == (obj->m_flags & 8))
                    g_106abbc4 = 1;
                else if (obj->m_34)
                    g_106abbc4 = 4;
                else if (n->m_88->m_0c < 0.001f)
                    g_106abbc4 = 2;
                else
                    g_106abbc4 = 3;
                break;
            default:
                g_106abbc4 = 0;
                break;
            }
        } else {
            if (!g_101fdaf4)
                break;
            g_101fdaf4 = 0;
            g_106abbc0 = 0;
        }

        SendDlgItemMessageA(w, 0x537, CB_RESETCONTENT, 0, 0);
        CheckDlgButton(w, 0x419, 0);
        if (g_101fdaf4) {
            EnableWindow(GetDlgItem(w, 0x537), TRUE);
            switch (g_106abbc0) {
            case 1:
                SendDlgItemMessageA(w, 0x537, CB_ADDSTRING, 0, (LPARAM)"Static");
                EnableWindow(GetDlgItem(w, 0x419), FALSE);
                SendDlgItemMessageA(w, 0x537, CB_SETCURSEL, 0, 0);
                break;
            case 2:
                SendDlgItemMessageA(w, 0x537, CB_ADDSTRING, 0, (LPARAM)"Static");
                SendDlgItemMessageA(w, 0x537, CB_ADDSTRING, 0, (LPARAM)"Touchable");
                SendDlgItemMessageA(w, 0x537, CB_ADDSTRING, 0, (LPARAM)"Custom-Physical");
                EnableWindow(GetDlgItem(w, 0x419), TRUE);
                if (g_106abbc4 == 1)
                    SendDlgItemMessageA(w, 0x537, CB_SETCURSEL, 0, 0);
                else if (g_106abbc4 == 2)
                    SendDlgItemMessageA(w, 0x537, CB_SETCURSEL, 1, 0);
                else if (g_106abbc4 == 4)
                    SendDlgItemMessageA(w, 0x537, CB_SETCURSEL, 2, 0);
                break;
            case 3:
                SendDlgItemMessageA(w, 0x537, CB_ADDSTRING, 0, (LPARAM)"Static");
                SendDlgItemMessageA(w, 0x537, CB_ADDSTRING, 0, (LPARAM)"Touchable");
                SendDlgItemMessageA(w, 0x537, CB_ADDSTRING, 0, (LPARAM)"Physical");
                SendDlgItemMessageA(w, 0x537, CB_ADDSTRING, 0, (LPARAM)"Custom-Physical");
                EnableWindow(GetDlgItem(w, 0x419), TRUE);
                SendDlgItemMessageA(w, 0x537, CB_SETCURSEL, g_106abbc4 - 1, 0);
                break;
            }
        } else {
            EnableWindow(GetDlgItem(w, 0x537), FALSE);
            EnableWindow(GetDlgItem(w, 0x419), FALSE);
        }
        EnableWindow(GetDlgItem(w, 0x537), FALSE);
        EnableWindow(GetDlgItem(w, 0x419), FALSE);
        break;
    }
    return 0;
}

static inline void ED_FreeTree19(s_ED_tree *n)
{
    while (n) {
        s_ED_tree *cur = n;
        n = n->m_sib;
        if (cur->m_child)
            GAM_FreeLNodes(cur->m_child);
        if (cur->m_name) {
            HeapFree(g_1077774c, 0, cur->m_name);
            cur->m_name = 0;
        }
        if (cur)
            HeapFree(g_1077774c, 0, cur);
    }
}

// STUB: GAME 0x100969e0 49.9% frame 0x130 vs 0x12c and aspect ratio float conversion
BOOL CALLBACK ED_CbfDdsDlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    RECT rc;
    s_ED_quadVtx19 v[4];
    st_img_imageinfo info;
    TVITEMA tvi;

    switch (msg) {
    case WM_INITDIALOG:
        g_1054ef70 = (s_ED_ddsItem19 **)lp;
        g_103952cc = 0;
        g_102536e4 = 0;
        {
            HIMAGELIST il = ImageList_Create(16, 16, ILC_COLOR32, 0, 1);
            HBITMAP bmp = ED_LoadBmp("dev\\editor\\ed_db_folder1.bmp", 0, 0, 0);
            ImageList_Add(il, bmp, 0);
            DeleteObject(bmp);

            bmp = ED_LoadBmp("dev\\editor\\ed_tex_dds.tga", 0, 0, 0);
            int saved = g_1054eedc;
            g_1054eedc = ImageList_Add(il, bmp, 0);
            DeleteObject(bmp);

            SendMessageA(GetDlgItem(dlg, 0x4fc), TVM_SETIMAGELIST, 0, (LPARAM)il);
            s_ED_tree *t = GAM_10054150(0, "*.dds");
            ED_TreeFill(t, GetDlgItem(dlg, 0x4fc), 0);
            ED_FreeTree19(t);

            g_1054eedc = saved;
            SendDlgItemMessageA(dlg, 0x53c, LB_SETHORIZONTALEXTENT, 500, 0);
            SetFocus(GetDlgItem(dlg, 0x4fc));
        }
        break;
    case WM_DRAWITEM:
        if (((DRAWITEMSTRUCT *)lp)->CtlID == 0x40c) {
            GetClientRect(GetDlgItem(dlg, 0x40c), &rc);
            HDC dc = GetDC(GetDlgItem(dlg, 0x40c));
            if (!dc) break;

            if (g_102536e4) {
                TREE_GetPath(GetDlgItem(dlg, 0x4fc), g_102536e4, g_1039378c, 0);
                IMG_GetImageInfo(g_1039378c, &info);
                int dxt;
                if (0 != (info.m_fmt & 1)) dxt = 1;
                else if (0 != (info.m_fmt & 2)) dxt = 2;
                else if (0 != (info.m_fmt & 4)) dxt = 3;
                else if (0 != (info.m_fmt & 8)) dxt = 4;
                else dxt = (info.m_fmt & 0x10) ? 5 : 0;

                sprintf(g_1039378c, "Preview - %dx%d DXT%d mips:%d", info.m_w, info.m_h, dxt, info.m_mips);
                SetWindowTextA(GetDlgItem(dlg, 0x53d), g_1039378c);
                FillRect(dc, &rc, (HBRUSH)GetStockObject(DKGRAY_BRUSH));

                if (info.m_w > info.m_h)
                    rc.bottom = (int)(((double)info.m_h / (double)(int)info.m_w) * rc.bottom);
                else if (info.m_w < info.m_h)
                    rc.right = (int)(((double)info.m_w / (double)(int)info.m_h) * rc.right);

                v[0].x = 0.0f; v[0].y = 0.0f; v[0].z = 0.0f; v[0].rhw = 1.0f; v[0].col = 0xffffffff; v[0].u = 0.0f; v[0].v = 0.0f;
                v[1].x = (float)rc.right; v[1].y = 0.0f; v[1].z = 0.0f; v[1].rhw = 1.0f; v[1].col = 0xffffffff; v[1].u = 1.0f; v[1].v = 0.0f;
                v[2].x = (float)rc.right; v[2].y = (float)rc.bottom; v[2].z = 0.0f; v[2].rhw = 1.0f; v[2].col = 0xffffffff; v[2].u = 1.0f; v[2].v = 1.0f;
                v[3].x = 0.0f; v[3].y = (float)rc.bottom; v[3].z = 0.0f; v[3].rhw = 1.0f; v[3].col = 0xffffffff; v[3].u = 0.0f; v[3].v = 1.0f;

                TREE_GetPath(GetDlgItem(dlg, 0x4fc), g_102536e4, g_1039378c, 0);
                void *tex = g_1077748c->LoadTex(g_1039378c, 0, 0);
                if (tex) {
                    g_1077748c->Clear(rc.left, rc.top, rc.right, rc.bottom, 1, 0xff80ff80, 0);
                    g_1077748c->DrawPrim(v, 2, 0x144, 6, tex, 1, 0, 1);
                    g_1077748c->FreeTex(tex);
                    HBITMAP cap = g_1077748c->CaptureRect(&rc);
                    dc = GetDC(GetDlgItem(dlg, 0x40c));
                    HDC mdc = CreateCompatibleDC(0);
                    DIBSECTION ds;
                    GetObjectA(cap, sizeof(ds), &ds);
                    HGDIOBJ old = SelectObject(mdc, cap);
                    StretchBlt(dc, 0, 0, rc.right, rc.bottom, mdc, 0, 0, ds.dsBm.bmWidth, ds.dsBm.bmHeight, SRCCOPY);
                    SelectObject(mdc, old);
                    DeleteDC(mdc);
                    ReleaseDC(GetDlgItem(dlg, 0x40c), dc);
                }
            } else {
                SetWindowTextA(GetDlgItem(dlg, 0x53d), "Preview");
                FillRect(dc, &rc, (HBRUSH)GetStockObject(DKGRAY_BRUSH));
            }
            ReleaseDC(GetDlgItem(dlg, 0x40c), dc);
        }
        break;
    case WM_NOTIFY:
        {
            NMHDR *nm = (NMHDR *)lp;
            if (nm->code == TVN_SELCHANGEDA) {
                NMTREEVIEWA *ntv = (NMTREEVIEWA *)lp;
                g_102536e4 = ntv->itemNew.hItem;
                tvi.mask = TVIF_TEXT | TVIF_CHILDREN;
                tvi.hItem = g_102536e4;
                tvi.pszText = g_1039378c;
                tvi.cchTextMax = 0xff;
                SendMessageA(GetDlgItem(dlg, 0x4fc), TVM_GETITEMA, 0, (LPARAM)&tvi);
                if (tvi.cChildren > 0)
                    g_102536e4 = 0;
                InvalidateRect(GetDlgItem(dlg, 0x40c), 0, FALSE);
            } else if (nm->code == NM_DBLCLK) {
                if (!g_102536e4) break;
                TREE_GetPath(GetDlgItem(dlg, 0x4fc), g_102536e4, g_1039378c, 0);
                s_ED_ddsItem19 *p = g_103952cc;
                while (p) {
                    if (!_stricmp(p->m_path, g_1039378c))
                        break;
                    p = p->m_next;
                }
                if (p) break;

                int lbIdx = SendDlgItemMessageA(dlg, 0x53c, LB_ADDSTRING, 0, (LPARAM)g_1039378c);
                HTREEITEM hIt = g_102536e4;
                s_ED_ddsItem19 *it = (s_ED_ddsItem19 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_ddsItem19));
                if (it) {
                    it->m_path = (char *)HeapAlloc(g_1077774c, 0, strlen(g_1039378c) + 1);
                    if (!it->m_path) {
                        HeapFree(g_1077774c, 0, it);
                        it = 0;
                    } else {
                        strcpy(it->m_path, g_1039378c);
                        it->m_lbIdx = lbIdx;
                        it->m_hItem = hIt;
                        it->m_next = 0;
                        it->m_prev = 0;
                    }
                }
                it->m_next = g_103952cc;
                it->m_prev = 0;
                if (g_103952cc)
                    g_103952cc->m_prev = it;
                g_103952cc = it;
            }
        }
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            *g_1054ef70 = g_103952cc;
            EndDialog(dlg, 1);
            break;
        case IDCANCEL:
            while (g_103952cc) {
                s_ED_ddsItem19 *it = g_103952cc;
                g_103952cc = it->m_next;
                if (it->m_path) {
                    HeapFree(g_1077774c, 0, it->m_path);
                    it->m_path = 0;
                }
                if (it)
                    HeapFree(g_1077774c, 0, it);
            }
            *g_1054ef70 = 0;
            EndDialog(dlg, 0);
            break;
        case 0x53c:
            if (HIWORD(wp) == LBN_DBLCLK) {
                int sel = SendDlgItemMessageA(dlg, 0x53c, LB_GETCARETINDEX, 0, 0);
                s_ED_ddsItem19 *p = g_103952cc;
                while (p && p->m_lbIdx != sel)
                    p = p->m_next;
                if (p) {
                    SendDlgItemMessageA(dlg, 0x53c, LB_DELETESTRING, sel, 0);
                    if (p->m_next)
                        p->m_next->m_prev = p->m_prev;
                    if (p->m_prev)
                        p->m_prev->m_next = p->m_next;
                    else
                        g_103952cc = p->m_next;
                    if (p->m_hItem == g_102536e4) {
                        g_102536e4 = 0;
                        InvalidateRect(GetDlgItem(dlg, 0x40c), 0, FALSE);
                    }
                    if (p->m_path) {
                        HeapFree(g_1077774c, 0, p->m_path);
                        p->m_path = 0;
                    }
                    HeapFree(g_1077774c, 0, p);
                }
            } else {
                int sel = SendDlgItemMessageA(dlg, 0x53c, LB_GETCARETINDEX, 0, 0);
                s_ED_ddsItem19 *p = g_103952cc;
                while (p && p->m_lbIdx != sel)
                    p = p->m_next;
                if (p && p->m_hItem != g_102536e4) {
                    g_102536e4 = p->m_hItem;
                    InvalidateRect(GetDlgItem(dlg, 0x40c), 0, FALSE);
                }
            }
            break;
        }
        break;
    }
    return 0;
}

// FUNCTION: GAME 0x10099980
BOOL CALLBACK ED_MpEditorDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    s_ED_mpArg19 arg;
    RECT rc;
    BITMAP bm;

    switch (msg) {
    case WM_DRAWITEM:
        {
            DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)lp;
            if (dis->CtlID == 0x40c) {
                GetClientRect(GetDlgItem(h, 0x40c), &rc);
                FillRect(dis->hDC, &rc, (HBRUSH)GetStockObject(DKGRAY_BRUSH));
                GAM_10097be0(g_10551eb8);
                if (g_10551eb8->m_08) {
                    HBITMAP bmp = (HBITMAP)LoadImageA(0, g_10551eb8->m_08, IMAGE_BITMAP, 0, 0, 0x90);
                    if (bmp) {
                        GetObjectA(bmp, sizeof(bm), &bm);
                        HDC mdc = CreateCompatibleDC(0);
                        if (mdc) {
                            HGDIOBJ old = SelectObject(mdc, bmp);
                            StretchBlt(dis->hDC, rc.left, rc.top, rc.right, rc.bottom, mdc, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);
                            SelectObject(mdc, old);
                        }
                        DeleteDC(mdc);
                    }
                    DeleteObject(bmp);
                }
            }
        }
        break;
    case WM_INITDIALOG:
        g_10551eb8 = (s_GAM_b5List19 *)lp;
        if (g_10551eb8->m_00)
            SetWindowTextA(GetDlgItem(h, 0x3ec), g_10551eb8->m_00);
        {
            for (s_GAM_desc19 *it = g_10551eb8->m_head; it; it = it->m_next)
                SendDlgItemMessageA(h, 0x4dc, LB_ADDSTRING, 0, (LPARAM)it->m_00);
        }
        SetFocus(GetDlgItem(h, 0x3ec));
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            if (!g_10551eb8->m_00) {
                COM_message("ERROR: Expected game name.");
                return 0;
            }
            if (strstr(g_10551eb8->m_00, " ") || strstr(g_10551eb8->m_00, "\t")) {
                COM_message("ERROR: Mission name contains white characters.");
                return 0;
            }
            if (!g_10551eb8->m_head) {
                COM_message("ERROR: Expected any game type.");
                return 0;
            }
            if (!g_10551eb8->m_08)
                COM_message("WARNING: No preview image found.");
            EndDialog(h, 1);
            break;
        case IDCANCEL:
            EndDialog(h, 0);
            break;
        case 0x3ec:
            GetDlgItemTextA(h, 0x3ec, g_106a28dc, 0x1ff);
            if (g_10551eb8->m_00) {
                if (!strcmp(g_10551eb8->m_00, g_106a28dc))
                    return 0;
                HeapFree(g_1077774c, 0, g_10551eb8->m_00);
                g_10551eb8->m_00 = 0;
                g_10551eb8->m_00 = 0;
            }
            if (g_106a28dc[0]) {
                g_10551eb8->m_00 = (char *)HeapAlloc(g_1077774c, 0, strlen(g_106a28dc) + 1);
                if (!g_10551eb8->m_00) {
                    COM_message("ERROR: Out of memory.");
                    return 0;
                }
                strcpy(g_10551eb8->m_00, g_106a28dc);
            }
            break;
        case 0x40d:
            {
                int caret = SendDlgItemMessageA(h, 0x4dc, LB_GETCARETINDEX, 0, 0);
                s_GAM_desc19 *item = GAM_10097640();
                if (!item) {
                    COM_message("ERROR: Out of memory");
                    return 0;
                }
                arg.m_item = item;
                arg.m_04 = g_10551eb8->m_04;
                if (DialogBoxParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xd4), h, GAM_10098a80, (LPARAM)&arg) == 1) {
                    item->m_lbIdx = SendDlgItemMessageA(h, 0x4dc, LB_ADDSTRING, 0, (LPARAM)item->m_00);
                    for (s_GAM_desc19 *p = g_10551eb8->m_head; p; p = p->m_next) {
                        if (p->m_lbIdx >= item->m_lbIdx)
                            p->m_lbIdx++;
                    }
                    item->m_next = g_10551eb8->m_head;
                    item->m_prev = 0;
                    if (g_10551eb8->m_head)
                        g_10551eb8->m_head->m_prev = item;
                    g_10551eb8->m_head = item;
                } else {
                    GAM_FreeBuf5(item);
                }
                SetFocus(GetDlgItem(h, 0x4dc));
                SendDlgItemMessageA(h, 0x4dc, LB_SETCARETINDEX, caret, 0);
            }
            break;
        case 0x40e:
            {
                int caret = SendDlgItemMessageA(h, 0x4dc, LB_GETCARETINDEX, 0, 0);
                s_GAM_desc19 *p = g_10551eb8->m_head;
                while (p && p->m_lbIdx != caret)
                    p = p->m_next;
                if (!p) {
                    COM_message("ERROR: No game type found.");
                    return 0;
                }
                if (p->m_next)
                    p->m_next->m_prev = p->m_prev;
                if (p->m_prev)
                    p->m_prev->m_next = p->m_next;
                else
                    g_10551eb8->m_head = p->m_next;
                SendDlgItemMessageA(h, 0x4dc, LB_DELETESTRING, caret, 0);
                for (s_GAM_desc19 *q = g_10551eb8->m_head; q; q = q->m_next) {
                    if (q->m_lbIdx >= caret)
                        q->m_lbIdx--;
                }
                if (caret > 0)
                    caret--;
                GAM_FreeBuf5(p);
                SetFocus(GetDlgItem(h, 0x4dc));
                SendDlgItemMessageA(h, 0x4dc, LB_SETCARETINDEX, caret, 0);
            }
            break;
        case 0x40f:
            {
                int caret = SendDlgItemMessageA(h, 0x4dc, LB_GETCARETINDEX, 0, 0);
                s_GAM_desc19 *p = g_10551eb8->m_head;
                while (p && p->m_lbIdx != caret)
                    p = p->m_next;
                if (!p) {
                    COM_message("ERROR: No game type found.");
                    return 0;
                }
                s_GAM_desc19 *cp = GAM_DescCopy(p);
                if (!cp) {
                    COM_message("ERROR: Out of memory");
                    return 0;
                }
                arg.m_item = cp;
                arg.m_04 = g_10551eb8->m_04;
                if (DialogBoxParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xd4), h, GAM_10098a80, (LPARAM)&arg) == 1) {
                    cp->m_next = p->m_next;
                    if (p->m_next)
                        p->m_next->m_prev = cp;
                    cp->m_prev = p->m_prev;
                    if (p->m_prev)
                        p->m_prev->m_next = cp;
                    else
                        g_10551eb8->m_head = cp;
                    GAM_FreeBuf5(p);
                    SendDlgItemMessageA(h, 0x4dc, LB_DELETESTRING, caret, 0);
                    for (s_GAM_desc19 *q = g_10551eb8->m_head; q; q = q->m_next) {
                        if (q != cp && q->m_lbIdx >= cp->m_lbIdx)
                            q->m_lbIdx--;
                    }
                    cp->m_lbIdx = SendDlgItemMessageA(h, 0x4dc, LB_ADDSTRING, 0, (LPARAM)cp->m_00);
                    for (s_GAM_desc19 *q2 = g_10551eb8->m_head; q2; q2 = q2->m_next) {
                        if (q2 != cp && q2->m_lbIdx >= cp->m_lbIdx)
                            q2->m_lbIdx++;
                    }
                } else {
                    GAM_FreeBuf5(cp);
                }
                SetFocus(GetDlgItem(h, 0x4dc));
                SendDlgItemMessageA(h, 0x4dc, LB_SETCARETINDEX, caret, 0);
            }
            break;
        }
        break;
    }
    return 0;
}

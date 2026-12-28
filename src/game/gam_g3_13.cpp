// Group 13 (TODO_3): 10 small functions (558 B - 596 B).
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};

struct s_GAM_mat44 {
    float m[16];
};

struct s_ED_trs {
    c_Vector3 pos;
    c_Vector3 rot;
    c_Vector3 scale;
};

struct s_sphere {
    c_Vector3 pos;
    float rad;
};

struct s_ED_para13 {
    int m_00;
    float m_04;
    int m_08;
    int m_0c;
    float m_10;
};

struct s_ED_mapName {
    char m_name[0x2c];
};

struct st_img_imageinfo {
    int m_00;
    unsigned int m_w;
    unsigned int m_h;
    int _0c[5];
    unsigned char *m_data;
};

struct s_ED_snd13 {
    int m_00;
    char *m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    s_ED_snd13 *m_1c;
    int m_20;
    char *m_24;
};

struct s_ED_sndList13 {
    s_ED_snd13 *m_00;
};

struct s_ED_sndGrp13 {
    int m_00;
    unsigned int m_04;
    void *m_08;
    s_ED_sndGrp13 *m_0c;
    int m_10;
    char *m_14;
};

struct s_ED_sndGrpList13 {
    s_ED_sndGrp13 *m_00;
};

struct s_ED_sndHdr13 {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    unsigned int m_len1;
    unsigned int m_len2;
};

struct s_ED_grpHdr13 {
    int m_00;
    unsigned int m_cnt;
    unsigned int m_len;
};

class c_ED_obj13 {
public:
    virtual void V00();                             // +0x00
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual int Collect(int a, int *out, int max);  // +0x10
};

struct s_COM_sarea {
    unsigned int m_flags;
    char m_name[0x20];
    int m_24;
    float m_28;
    float m_2c;
    float m_30;
};

class c_GAM_wnode13 {
public:
    c_GAM_wnode13 *m_parent;
    unsigned int m_numDeps;
    unsigned int **m_deps;
    s_GAM_mat44 m_world;
    c_Vector3 m_scale;
    float m_maxScale;
    s_ED_trs *m_trs;
    int _60;
    unsigned int m_flags;

    s_GAM_mat44 GetWorld();                         // 0x10032ee0
    int IsHidden();                                 // 0x100332c0
    int IsFlag8();                                  // 0x10087b80
    void GetScale(c_Vector3 *out);                  // 0x10087ba0
};

struct s_ED_sph13 {
    c_Vector3 m_local;
    c_Vector3 m_world;
    float m_rad;
    c_GAM_wnode13 *m_wn;
    unsigned int m_flags;
};

class c_ED_renObj13 {
public:
    virtual void Render();                          // +0x00
    int _04[2];
    s_ED_sph13 *m_sph;
};

struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode13 *m_4;
    char _08[0x60];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    void *m_80;
};

struct s_ED_slot {
    int _00[2];
    s_NOD *m_8;
};

struct s_ED_sel {
    int m_0;
    s_NOD *m_4;
};

class c_ED_ent_list {
public:
    void Add(s_ED_sel *s);                          // 0x1004ac10
    void Remove(s_ED_sel *s);                       // 0x1004aea0
};

struct s_ED_98000_item {
    char *m_s0;
    char *m_s1;
    char *m_s2;
    char *m_s3;
    char *m_s4;
    int _14[13];
    s_ED_98000_item *m_next;
    int _4c[2];
};

struct s_ED_98000 {
    char *m_s0;
    char *m_s1;
    char *m_s2;
    s_ED_98000_item *m_head;
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv13 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
};

__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) int IMG_LoadImage(char *, st_img_imageinfo *);
__declspec(dllimport) void IMG_Free(void *);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long);
__declspec(dllimport) int REN_sphere_visible_planes(s_sphere *, int);
__declspec(dllimport) int COM_REG_SetDword(char *, unsigned long);
__declspec(dllimport) int COM_REG_GetDword(char *, unsigned long *, unsigned long);
__declspec(dllimport) unsigned int fwrite_safe(void *, unsigned int, unsigned int, FILE *);

void GAM_CollectLights(s_NOD *n);                   // 0x1005a880

extern int g_101fc400;
extern int g_101fde00;
extern unsigned long g_1022c8f0;
extern unsigned long g_1022c8f4;
extern unsigned long g_1022c8f8;
extern unsigned long g_1022c8fc;
extern unsigned long g_1022c900;
extern unsigned long g_1022c904;
extern unsigned long g_1022c908;
extern s_ED_para13 *g_1022eb04;
extern int g_1022ef0c[500];
extern c_ED_ent_list g_1022fc70;
extern s_ED_slot **g_1022fc94;
extern unsigned int g_1022fc98;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern unsigned long g_10253260;
extern int g_1054c32c;
extern unsigned int g_1054eed0;
extern int g_10551ba0;
extern float g_106a1e6c;
extern unsigned int g_106a2cb0;
extern s_ED_mapName g_106a2cb4[];
extern c_GAM_drv13 *g_1077748c;
extern HANDLE g_1077774c;

// FUNCTION: GAME 0x10093340
BOOL CALLBACK ED_ParachuteDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    char buf[56];
    unsigned int i;

    switch (msg) {
    case WM_INITDIALOG:
        g_1022eb04 = (s_ED_para13 *)lp;
        g_1022eb04->m_08 = 0;
        g_1022eb04->m_0c = 0;
        g_1022eb04->m_10 = -1.0f;
        if (g_101fde00 == 1) {
            g_1022eb04->m_00 = -1;
            g_1022eb04->m_04 = 0.0f;
        } else {
            g_1022eb04->m_00 = g_1054c32c;
            g_1022eb04->m_04 = g_106a1e6c;
        }
        SendMessageA(GetDlgItem(h, 0x521), CB_ADDSTRING, 0, (LPARAM)"None");
        for (i = 0; i < g_106a2cb0; i++)
            SendMessageA(GetDlgItem(h, 0x521), CB_ADDSTRING, 0, (LPARAM)g_106a2cb4[i].m_name);
        SendMessageA(GetDlgItem(h, 0x521), CB_SETCURSEL, g_1022eb04->m_00 + 1, 0);
        sprintf(buf, "%.2f", (double)g_1022eb04->m_04);
        SetDlgItemTextA(h, 0x41c, buf);
        SetFocus(GetDlgItem(h, IDOK));
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            g_1054c32c = g_1022eb04->m_00;
            g_106a1e6c = g_1022eb04->m_04;
            g_101fde00 = 0;
            EndDialog(h, 1);
            break;
        case IDCANCEL:
            EndDialog(h, 0);
            break;
        case 0x41c:
            GetDlgItemTextA(h, 0x41c, buf, 0x32);
            g_1022eb04->m_04 = (float)atof(buf);
            break;
        case 0x521:
            g_1022eb04->m_00 = SendMessageA(GetDlgItem(h, 0x521), CB_GETCURSEL, 0, 0);
            if (g_1022eb04->m_00 <= 0)
                g_1022eb04->m_00 = -1;
            else
                g_1022eb04->m_00--;
            break;
        }
        break;
    }
    return 0;
}

// FUNCTION: GAME 0x1005c1a0
HBITMAP ED_LoadBmp(char *name, int *outW, int *outH, int bpp)
{
    st_img_imageinfo img;
    BITMAPINFO bi;

    img.m_00 = 0;
    if (!IMG_LoadImage(name, &img))
        return 0;

    int planes;
    if (!bpp) {
        HDC dc = GetDC(0);
        bpp = GetDeviceCaps(dc, BITSPIXEL);
        planes = GetDeviceCaps(dc, PLANES);
        ReleaseDC(0, dc);
    } else {
        planes = 1;
    }

    HBITMAP bmp = CreateBitmap(img.m_w, img.m_h, planes, bpp, 0);
    if (!bmp)
        return 0;

    if (outW)
        *outW = img.m_w;
    if (outH)
        *outH = img.m_h;

    memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biBitCount = 24;
    bi.bmiHeader.biClrImportant = 0;
    bi.bmiHeader.biClrUsed = 0;
    bi.bmiHeader.biCompression = BI_RGB;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biSizeImage = img.m_w * img.m_h * 3;
    bi.bmiHeader.biWidth = img.m_w;
    bi.bmiHeader.biHeight = img.m_h;
    bi.bmiHeader.biXPelsPerMeter = 0;
    bi.bmiHeader.biYPelsPerMeter = 0;

    unsigned char *dst = (unsigned char *)HeapAlloc(g_1077774c, 0, img.m_w * img.m_h * 3);
    unsigned char *src = img.m_data;
    for (unsigned int y = 0; y < img.m_h; y++) {
        for (unsigned int x = 0; x < img.m_w; x++) {
            dst[(y * img.m_w + x) * 3 + 0] = src[((img.m_h - y - 1) * img.m_w + x) * 3 + 2];
            dst[(y * img.m_w + x) * 3 + 1] = src[((img.m_h - y - 1) * img.m_w + x) * 3 + 1];
            dst[(y * img.m_w + x) * 3 + 2] = src[((img.m_h - y - 1) * img.m_w + x) * 3 + 0];
        }
    }

    HDC dc = GetDC(g_1077748c->GetWnd());
    int r = SetDIBits(dc, bmp, 0, img.m_h, dst, &bi, DIB_RGB_COLORS);
    ReleaseDC(g_1077748c->GetWnd(), dc);
    if (r != (int)img.m_h)
        COM_message("ED_CreateBitmapFromFile: SetDIBits() failed");

    if (dst)
        HeapFree(g_1077774c, 0, dst);
    IMG_Free(img.m_data);
    return bmp;
}

// STUB: GAME 0x10093610 15.6% register allocation (edi zero reg) and error-return sharing
int GAM_10093610(char *fname, s_ED_sndList13 *list1, s_ED_sndGrpList13 *list2)
{
    FILE *f = fopen(fname, "wb");
    if (!f)
        return 0;

    unsigned int n1 = 0;
    for (s_ED_snd13 *p = list1->m_00; p; p = p->m_1c) {
        if (p->m_04)
            n1++;
    }

    unsigned int n2 = 0;
    for (s_ED_sndGrp13 *q = list2->m_00; q; q = q->m_0c) {
        if (q->m_04 > 0)
            n2++;
    }

    if (fwrite(&n1, 1, 4, f) < 4) {
        fclose(f);
        return 0;
    }
    if (fwrite(&n2, 1, 4, f) < 4) {
        fclose(f);
        return 0;
    }

    for (s_ED_snd13 *p2 = list1->m_00; p2; p2 = p2->m_1c) {
        if (p2->m_04) {
            s_ED_sndHdr13 h;
            h.m_00 = p2->m_00;
            h.m_04 = p2->m_08;
            h.m_08 = p2->m_0c;
            h.m_0c = p2->m_10;
            h.m_10 = p2->m_14;
            h.m_14 = p2->m_18;
            h.m_len1 = strlen(p2->m_04) + 1;
            h.m_len2 = strlen(p2->m_24) + 1;
            if (fwrite(&h, 1, sizeof(h), f) < sizeof(h)) {
                fclose(f);
                return 0;
            }
            if (fwrite(p2->m_04, 1, h.m_len1, f) < h.m_len1) {
                fclose(f);
                return 0;
            }
            if (fwrite(p2->m_24, 1, h.m_len2, f) < h.m_len2) {
                fclose(f);
                return 0;
            }
        }
    }

    for (s_ED_sndGrp13 *q2 = list2->m_00; q2; q2 = q2->m_0c) {
        if (q2->m_04 >= 1) {
            s_ED_grpHdr13 gh;
            gh.m_00 = q2->m_00;
            gh.m_cnt = q2->m_04;
            gh.m_len = strlen(q2->m_14) + 1;
            if (fwrite(&gh, 1, sizeof(gh), f) < sizeof(gh)) {
                fclose(f);
                return 0;
            }
            if (fwrite(q2->m_08, 1, gh.m_cnt * 4, f) < gh.m_cnt * 4) {
                fclose(f);
                return 0;
            }
            if (fwrite(q2->m_14, 1, gh.m_len, f) < gh.m_len) {
                fclose(f);
                return 0;
            }
        }
    }

    fclose(f);
    return 1;
}

// FUNCTION: GAME 0x1005a8f0
void GAM_1005a8f0()
{
    s_ED_sel s1;
    s_ED_sel s2;
    g_1054eed0 = 0;

    for (unsigned int i = 0; i < g_1022fca0; i++) {
        s_NOD *n = g_1022fc9c[i].m_4;
        if (n) {
            if ((n->m_7c == 1 || n->m_7c == 0) && n->m_80)
                g_1054eed0 += ((c_ED_obj13 *)n->m_80)->Collect(1, &g_1022ef0c[g_1054eed0], 500 - g_1054eed0);
            for (unsigned int c = 0; c < n->m_68; c++) {
                if (n->m_6c[c])
                    GAM_CollectLights(n->m_6c[c]);
            }
        } else {
            int idx = g_1022fc9c[i].m_0;
            if (idx && g_1022fc94[idx] && g_1022fc94[idx]->m_8) {
                s_NOD *r = g_1022fc94[idx]->m_8;
                if ((r->m_7c == 1 || r->m_7c == 0) && r->m_80)
                    g_1054eed0 += ((c_ED_obj13 *)r->m_80)->Collect(1, &g_1022ef0c[g_1054eed0], 500 - g_1054eed0);
                for (unsigned int c = 0; c < r->m_68; c++) {
                    if (r->m_6c[c])
                        GAM_CollectLights(r->m_6c[c]);
                }
            }
        }
    }

    for (unsigned int a = 0; a < g_1054eed0; a++) {
        for (unsigned int b = a + 1; b < g_1054eed0; b++) {
            if (g_1022ef0c[b] == g_1022ef0c[a]) {
                g_1054eed0--;
                g_1022ef0c[b] = g_1022ef0c[g_1054eed0];
            }
        }
    }

    while (g_1022fca0 > 0) {
        s1 = g_1022fc9c[0];
        g_1022fc70.Remove(&s1);
    }

    g_101fc400 = 1;
    for (unsigned int s = 0; s < g_1022fc98; s++) {
        if (g_1022fc94[s] && g_1022fc94[s]->m_8 && g_1022fc94[s]->m_8->m_7c == 7 && g_1022fc94[s]->m_8->m_80) {
            for (unsigned int k = 0; k < g_1054eed0; k++) {
                if ((int)g_1022fc94[s]->m_8->m_80 == g_1022ef0c[k]) {
                    s2.m_0 = s;
                    s2.m_4 = 0;
                    g_1022fc70.Add(&s2);
                }
            }
        }
    }
}

// STUB: GAME 0x100544e0 24.0% stack slot layout and register allocation
int GAM_100544e0(HWND tree, HTREEITEM item, char *fname)
{
    char text[256];
    TVITEMA tvi;
    int cap = 0;
    char *buf;
    int curLen;

    if (item) {
        curLen = 0;
        do {
            tvi.mask = TVIF_TEXT;
            tvi.hItem = item;
            tvi.pszText = text;
            tvi.cchTextMax = 0xff;
            SendMessageA(tree, TVM_GETITEMA, 0, (LPARAM)&tvi);
            int addLen = strlen(text) + 1;
            int need = curLen + addLen;
            if (cap <= need) {
                int newCap = cap + ((unsigned int)(need - cap + 50) / 50) * 50;
                char *nb = (char *)HeapAlloc(g_1077774c, 0, newCap);
                if (!nb)
                    return -2;
                if (cap > 0) {
                    memcpy(nb, buf, curLen);
                    if (buf)
                        HeapFree(g_1077774c, 0, buf);
                }
                nb[curLen] = 0;
                buf = nb;
                cap = newCap;
            }
            for (int k = curLen; k >= 0; k--)
                buf[k + addLen] = buf[k];
            memcpy(buf, text, addLen - 1);
            if (!curLen)
                buf[addLen - 1] = 0;
            else
                buf[addLen - 1] = '\\';
            curLen = need;
            item = (HTREEITEM)SendMessageA(tree, TVM_GETNEXTITEM, TVGN_PARENT, (LPARAM)item);
        } while (item);
    } else {
        buf = text;
        text[0] = 0;
    }

    FILE *f = fopen(fname, "wt");
    if (!f) {
        if (cap > 0 && buf)
            HeapFree(g_1077774c, 0, buf);
        return -1;
    }

    if (fprintf(f, buf) < 0) {
        if (cap > 0 && buf)
            HeapFree(g_1077774c, 0, buf);
        fclose(f);
        return -3;
    }

    fclose(f);
    if (cap > 0 && buf)
        HeapFree(g_1077774c, 0, buf);
    return 0;
}

// FUNCTION: GAME 0x1008af60
void ED_SareaShow(HWND h)
{
    char buf[64];

    g_10551ba0 = 1;
    s_COM_sarea *sa = COM_SAREA_Get(g_10253260);
    if (sa->m_name[0]) {
        EnableWindow(GetDlgItem(h, 0x48f), TRUE);
        EnableWindow(GetDlgItem(h, 0x492), TRUE);
        EnableWindow(GetDlgItem(h, 0x493), TRUE);
        EnableWindow(GetDlgItem(h, 0x490), TRUE);
        EnableWindow(GetDlgItem(h, 0x491), TRUE);
        EnableWindow(GetDlgItem(h, 0x419), TRUE);
        EnableWindow(GetDlgItem(h, 0x41a), TRUE);

        SetDlgItemTextA(h, 0x48f, sa->m_name);
        SetDlgItemInt(h, 0x492, sa->m_24, FALSE);
        sprintf(buf, "%3.2f", (double)sa->m_28);
        SetDlgItemTextA(h, 0x490, buf);
        sprintf(buf, "%3.2f", (double)sa->m_30);
        SetDlgItemTextA(h, 0x493, buf);
        sprintf(buf, "%3.2f", (double)sa->m_2c);
        SetDlgItemTextA(h, 0x491, buf);
        CheckDlgButton(h, 0x419, sa->m_flags & 1);
        CheckDlgButton(h, 0x41a, sa->m_flags & 2);
    } else {
        SetDlgItemTextA(h, 0x48f, "");
        SetDlgItemTextA(h, 0x492, "");
        SetDlgItemTextA(h, 0x493, "");
        SetDlgItemTextA(h, 0x490, "");
        SetDlgItemTextA(h, 0x491, "");
        CheckDlgButton(h, 0x419, 0);
        CheckDlgButton(h, 0x41a, 0);

        EnableWindow(GetDlgItem(h, 0x48f), FALSE);
        EnableWindow(GetDlgItem(h, 0x492), FALSE);
        EnableWindow(GetDlgItem(h, 0x493), FALSE);
        EnableWindow(GetDlgItem(h, 0x490), FALSE);
        EnableWindow(GetDlgItem(h, 0x491), FALSE);
        EnableWindow(GetDlgItem(h, 0x419), FALSE);
        EnableWindow(GetDlgItem(h, 0x41a), FALSE);
    }
    g_10551ba0 = 0;
}

static inline c_Vector3 MatMulPt13(const s_GAM_mat44 *m, const c_Vector3 *v)
{
    c_Vector3 r;
    if (!m) {
        r = *v;
        return r;
    }
    float inv = 1.0f / (m->m[11] * v->z + m->m[3] * v->x + m->m[7] * v->y + m->m[15]);
    r.x = (m->m[8] * v->z + m->m[4] * v->y + v->x * m->m[0] + m->m[12]) * inv;
    r.y = (m->m[9] * v->z + m->m[1] * v->x + m->m[5] * v->y + m->m[13]) * inv;
    r.z = (m->m[10] * v->z + m->m[2] * v->x + m->m[6] * v->y + m->m[14]) * inv;
    return r;
}

#define MAX2_13(a, b) ((a) > (b) ? (a) : (b))

static inline int IsDirty4_13(c_GAM_wnode13 *wn)
{
    if (wn->m_flags & 4)
        return 1;
    if (wn->m_parent)
        return wn->m_parent->IsHidden();
    return 0;
}

// STUB: GAME 0x1009b380 65.5% fld term order in matrix-point product and scale struct copy
void GAM_RenderNodeRec(s_NOD *n)
{
    if (n->m_7c == 1) {
        c_ED_renObj13 *obj = (c_ED_renObj13 *)n->m_80;
        s_ED_sph13 *sp = obj->m_sph;

        if ((sp->m_flags & 4) || IsDirty4_13(sp->m_wn)) {
            sp->m_flags &= ~4;
            c_GAM_wnode13 *wn = sp->m_wn;
            wn->GetWorld();
            sp->m_world = MatMulPt13(&wn->m_world, &sp->m_local);
        }

        s_sphere vs;
        vs.pos = sp->m_world;

        s_ED_sph13 *sp2 = obj->m_sph;
        c_GAM_wnode13 *wn = sp2->m_wn;

        if ((wn->m_flags & 8) || (wn->m_parent && wn->m_parent->IsFlag8())) {
            for (unsigned int i = 0; i < wn->m_numDeps; i++)
                *wn->m_deps[i] |= 8;

            wn->m_flags &= ~8;
            if (wn->m_parent) {
                wn->m_parent->GetScale(&wn->m_scale);
                if (wn->m_trs) {
                    wn->m_scale.x *= wn->m_trs->scale.x;
                    wn->m_scale.y *= wn->m_trs->scale.y;
                    wn->m_scale.z *= wn->m_trs->scale.z;
                }
            } else if (wn->m_trs) {
                wn->m_scale.x = wn->m_trs->scale.x;
                wn->m_scale.y = wn->m_trs->scale.y;
                wn->m_scale.z = wn->m_trs->scale.z;
            } else {
                wn->m_scale.x = wn->m_scale.y = wn->m_scale.z = 1.0f;
            }

            wn->m_maxScale = MAX2_13(wn->m_scale.x, MAX2_13(wn->m_scale.y, wn->m_scale.z));
        }

        vs.rad = wn->m_maxScale * sp2->m_rad;
        if (REN_sphere_visible_planes(&vs, 6))
            obj->Render();
    }

    for (unsigned int i = 0; i < n->m_68; i++)
        GAM_RenderNodeRec(n->m_6c[i]);
}

// FUNCTION: GAME 0x10058b90
void GAM_10058b90(HWND h, unsigned int ctrlId)
{
    COLORREF col;

    switch (ctrlId) {
    case 0x40c:
        col = RGB(GetDlgItemInt(h, 0x41c, 0, FALSE), GetDlgItemInt(h, 0x41d, 0, FALSE), GetDlgItemInt(h, 0x41e, 0, FALSE));
        break;
    case 0x415:
        col = RGB(GetDlgItemInt(h, 0x4b4, 0, FALSE), GetDlgItemInt(h, 0x4b5, 0, FALSE), GetDlgItemInt(h, 0x4b6, 0, FALSE));
        break;
    case 0x416:
        col = RGB(GetDlgItemInt(h, 0x477, 0, FALSE), GetDlgItemInt(h, 0x479, 0, FALSE), GetDlgItemInt(h, 0x47b, 0, FALSE));
        break;
    case 0x417:
        col = RGB(GetDlgItemInt(h, 0x47c, 0, FALSE), GetDlgItemInt(h, 0x47d, 0, FALSE), GetDlgItemInt(h, 0x47e, 0, FALSE));
        break;
    case 0x418:
        col = RGB(GetDlgItemInt(h, 0x485, 0, FALSE), GetDlgItemInt(h, 0x486, 0, FALSE), GetDlgItemInt(h, 0x487, 0, FALSE));
        break;
    case 0x41b:
        col = RGB(GetDlgItemInt(h, 0x495, 0, FALSE), GetDlgItemInt(h, 0x496, 0, FALSE), GetDlgItemInt(h, 0x497, 0, FALSE));
        break;
    case 0x7a7:
        col = RGB(GetDlgItemInt(h, 0x490, 0, FALSE), GetDlgItemInt(h, 0x491, 0, FALSE), GetDlgItemInt(h, 0x492, 0, FALSE));
        break;
    default:
        return;
    }

    HDC dc = GetDC(GetDlgItem(h, ctrlId));
    HBRUSH br = CreateSolidBrush(col);
    RECT rc;
    memset(&rc, 0, sizeof(rc));
    GetClientRect(GetDlgItem(h, ctrlId), &rc);
    FillRect(dc, &rc, br);
    DeleteObject(br);
    ReleaseDC(GetDlgItem(h, ctrlId), dc);
}

// FUNCTION: GAME 0x100896c0
BOOL CALLBACK ED_CollectorDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        COM_REG_GetDword("ED_COLLECTOR_BES", &g_1022c8f0, 1);
        COM_REG_GetDword("ED_COLLECTOR_TEX", &g_1022c8f4, 1);
        COM_REG_GetDword("ED_COLLECTOR_TEXFIRSTVALID", &g_1022c8f8, 0);
        COM_REG_GetDword("ED_COLLECTOR_MAX", &g_1022c8fc, 0);
        COM_REG_GetDword("ED_COLLECTOR_PSD", &g_1022c900, 0);
        COM_REG_GetDword("ED_COLLECTOR_SELECTED", &g_1022c904, 0);
        COM_REG_GetDword("ED_COLLECTOR_BUILDTREE", &g_1022c908, 1);
        CheckDlgButton(h, 0x419, g_1022c8f0);
        CheckDlgButton(h, 0x41a, g_1022c8f4);
        CheckDlgButton(h, 0x41c, g_1022c8f8);
        CheckDlgButton(h, 0x41b, g_1022c8fc);
        CheckDlgButton(h, 0x41f, g_1022c900);
        CheckDlgButton(h, 0x41d, g_1022c904);
        CheckDlgButton(h, 0x41e, g_1022c908);
        EnableWindow(GetDlgItem(h, 0x41c), g_1022c8f4);
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            g_1022c8f0 = IsDlgButtonChecked(h, 0x419);
            g_1022c8f4 = IsDlgButtonChecked(h, 0x41a);
            g_1022c8f8 = IsDlgButtonChecked(h, 0x41c);
            g_1022c8fc = IsDlgButtonChecked(h, 0x41b);
            g_1022c900 = IsDlgButtonChecked(h, 0x41f);
            g_1022c904 = IsDlgButtonChecked(h, 0x41d);
            g_1022c908 = IsDlgButtonChecked(h, 0x41e);
            COM_REG_SetDword("ED_COLLECTOR_BES", g_1022c8f0);
            COM_REG_SetDword("ED_COLLECTOR_TEX", g_1022c8f4);
            COM_REG_SetDword("ED_COLLECTOR_TEXFIRSTVALID", g_1022c8f8);
            COM_REG_SetDword("ED_COLLECTOR_MAX", g_1022c8fc);
            COM_REG_SetDword("ED_COLLECTOR_PSD", g_1022c900);
            COM_REG_SetDword("ED_COLLECTOR_SELECTED", g_1022c904);
            COM_REG_SetDword("ED_COLLECTOR_BUILDTREE", g_1022c908);
            EndDialog(h, 1);
            break;
        case IDCANCEL:
            EndDialog(h, 0);
            break;
        case 0x41a:
            g_1022c8f4 = !g_1022c8f4;
            EnableWindow(GetDlgItem(h, 0x41c), g_1022c8f4);
            break;
        }
        break;
    }
    return 0;
}

// FUNCTION: GAME 0x10098000
void ED_Save98000(s_ED_98000 *p, FILE *f)
{
    unsigned int val = 0xaaee;
    fwrite_safe(&val, 1, 4, f);
    if (!p) {
        val = 0;
        fwrite_safe(&val, 1, 4, f);
        return;
    }

    val = sizeof(s_ED_98000);
    if (p->m_s0)
        val += strlen(p->m_s0) + 1;
    if (p->m_s1)
        val += strlen(p->m_s1) + 1;
    if (p->m_s2)
        val += strlen(p->m_s2) + 1;
    for (s_ED_98000_item *it = p->m_head; it; it = it->m_next) {
        val += sizeof(s_ED_98000_item);
        if (it->m_s0)
            val += strlen(it->m_s0) + 1;
        if (it->m_s1)
            val += strlen(it->m_s1) + 1;
        if (it->m_s2)
            val += strlen(it->m_s2) + 1;
        if (it->m_s3)
            val += strlen(it->m_s3) + 1;
        if (it->m_s4)
            val += strlen(it->m_s4) + 1;
    }

    fwrite_safe(&val, 1, 4, f);
    fwrite_safe(p, 1, sizeof(s_ED_98000), f);
    if (p->m_s0)
        fwrite_safe(p->m_s0, 1, strlen(p->m_s0) + 1, f);
    if (p->m_s1)
        fwrite_safe(p->m_s1, 1, strlen(p->m_s1) + 1, f);
    if (p->m_s2)
        fwrite_safe(p->m_s2, 1, strlen(p->m_s2) + 1, f);
    for (s_ED_98000_item *it2 = p->m_head; it2; it2 = it2->m_next) {
        fwrite_safe(it2, 1, sizeof(s_ED_98000_item), f);
        if (it2->m_s0)
            fwrite_safe(it2->m_s0, 1, strlen(it2->m_s0) + 1, f);
        if (it2->m_s1)
            fwrite_safe(it2->m_s1, 1, strlen(it2->m_s1) + 1, f);
        if (it2->m_s2)
            fwrite_safe(it2->m_s2, 1, strlen(it2->m_s2) + 1, f);
        if (it2->m_s3)
            fwrite_safe(it2->m_s3, 1, strlen(it2->m_s3) + 1, f);
        if (it2->m_s4)
            fwrite_safe(it2->m_s4, 1, strlen(it2->m_s4) + 1, f);
    }
}

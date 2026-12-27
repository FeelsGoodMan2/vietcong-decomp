// Group 12 (TODO_3): 10 small functions (411 B - 556 B).
#include <windows.h>
#include <commdlg.h>
#include <ctype.h>
#include <math.h>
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

struct s_BF_FindFile {
    int _00[4];
};

class c_ske_stream_inner {
public:
    int _00[2];
    float m_08;
    unsigned int m_0c;
};

class c_ske_stream {
public:
    c_ske_stream_inner *m_00;
};

struct s_ED_anmStg12 {
    int m_00;
    void *m_04;
    int m_08;

    void LoadEvents(char *name);                    // 0x10085ff0
};

struct s_ED_clip12 {
    char m_path[0x100];
    char m_name[0x40];
    c_ske_stream *m_stream;
    float m_len1;
    float m_len2;
    s_ED_anmStg12 m_stg;
};

struct s_ED_anmState12 {
    HWND m_hwnd;
    char _004[0x11c];
    c_ske_stream *m_baseAnim;
    unsigned int m_curIdx;
    unsigned int m_numClips;
    s_ED_clip12 m_clips[0x400];
    int m_5612c;
    int m_56130;
    float m_56134;
    float m_56138;
    float m_5613c;
    float m_56140;
    float m_56144;
};

struct s_GAM_eqpModels12 {
    int _00;
    void Release();                                 // 0x101917f0
};

struct s_GAM_growRec12 {
    char _00[0x40];
    void Clear();                                   // 0x100d5a30
    void Save(FILE *f, int a);                      // 0x100db530
};

struct s_COM_GROW_type {
    char _00[0x18];
};

class c_GAM_wnode {
public:
    int _00[3];
    s_GAM_mat44 m_0c;
    int _4c[4];
    s_ED_trs *m_5c;
    int _60;
    unsigned int m_64;

    s_GAM_mat44 GetWorld();                         // 0x10032ee0
};

struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode *m_4;
    char m_name[0x60];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
};

struct s_ED_slot {
    int _00[2];
    s_NOD *m_8;

    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
};

struct s_ED_sel {
    int m_0;
    s_NOD *m_4;
};

class c_ED_ent_list {
public:
    int _00[9];
    s_ED_slot **m_slots;
    int _28;
    s_ED_sel *m_sel;
    unsigned int m_numSel;

    void CloneSel();                                // 0x10046d10
    void Add(s_ED_sel *s);                          // 0x1004ac10
    void Remove(s_ED_sel *s);                       // 0x1004aea0
    void Func_10047160(unsigned int count, c_Vector3 delta);
};

struct s_ED_cmd {
    unsigned int m_size;
    s_ED_cmd *m_next;
    s_ED_cmd *m_prev;
    unsigned int m_type;
    int m_10;
};

struct s_GAM_tree {
    char *m_name;
    int m_isDir;
    s_GAM_tree *m_sib;
    s_GAM_tree *m_child;
};

struct s_GAM_testDlg {
    HWND m_hwnd;
};

class c_COM_WP {
public:
    c_Vector3 m_pos;
    unsigned int m_0c;
    int _10;
    s_NOD *m_14;
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv12 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7();
    virtual c_Vector3 *GetCamPos();                 // +0x70 (28)
    virtual void C9();
    V10(D) V10(E) V10(F) V10(G) V10(H) V10(I) V10(J) V10(K)
    virtual void L0(); virtual void L1(); virtual void L2(); virtual void L3();
    virtual void L4();
    virtual void SetSubLevel(char *s);              // +0x1cc (115)
};

__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) void LG(unsigned long, char *, ...);
__declspec(dllimport) void INP_Clear(int);
__declspec(dllimport) int BF_FileExist(char *);
__declspec(dllimport) char *BF_FindFirstFileBF(char *, int, s_BF_FindFile *);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *);
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *);
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *);
__declspec(dllimport) int COM_TXT_strings_same(char *, char *);
__declspec(dllimport) void COM_TXT_leave_filename(char *);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *);
__declspec(dllimport) s_COM_GROW_type *COM_GROW_GetType(unsigned long);
__declspec(dllimport) unsigned int COM_SPO_GetSectorBoundingSphere(s_NOD *, c_Vector3 *, float *);
__declspec(dllimport) void COM_SPO_UpdateSectorItemsDependences(s_NOD *, c_Vector3 *, float *, unsigned int);
__declspec(dllimport) unsigned long COM_WP_GetNr();
__declspec(dllimport) c_COM_WP *COM_WP_Get(short);
__declspec(dllimport) int COM_COL_SphereCollide(s_sphere *);

void GAM_101913c0(char *dir);                       // 0x101913c0
void ANED_LoadModel(char *name);                    // 0x10084b40
BOOL CALLBACK ED_AnimDlgProc(HWND, UINT, WPARAM, LPARAM); // 0x100863c0
char *GAM_GetLevelSubDir();                         // 0x10139390
unsigned int GAM_LoadGrow(char *name);              // 0x100dbbe0
int GAM_CollectSectorSpheres(s_NOD *n, c_Vector3 *pos, float *rad); // 0x10043b80
BOOL CALLBACK GAM_PropPageProc(HWND, UINT, WPARAM, LPARAM); // 0x1004fc70
s_GAM_tree *GAM_TreeMerge(s_GAM_tree *a, s_GAM_tree *b); // 0x10054000

extern int g_101fc400;
extern c_Vector3 g_102256e8[2264];
extern OPENFILENAMEA g_10226e70;
extern float g_1022c110[2264];
extern char g_1022cd40[0x100];
extern int g_1022db38[];
extern char g_1022f6e0[0x100];
extern c_ED_ent_list g_1022fc70;
extern s_NOD *g_1022fc90;
extern int g_1025324c;
extern s_ED_anmState12 g_104f59b0;
extern s_NOD *g_1054d33c;
extern int g_1054dac4;
extern unsigned int g_1054eee8;
extern s_ED_cmd *g_1054eef8;
extern s_ED_cmd *g_1054eefc;
extern s_ED_cmd *g_1054ef00;
extern float g_10551cb8;
extern unsigned int g_106a1e70;
extern char g_106aa2d0[];
extern s_GAM_growRec12 g_106c91e8[];
extern unsigned int g_1071ba88;
extern c_GAM_drv12 *g_1077748c;
extern HANDLE g_1077774c;
extern s_GAM_eqpModels12 g_10803b68;

static inline c_Vector3 ED_MatPos12(const s_GAM_mat44 *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float inv = 1.0f / m->m[15];
    v.x = m->m[12] * inv;
    v.y = m->m[13] * inv;
    v.z = m->m[14] * inv;
    return v;
}

static inline c_Vector3 WP_GetPos12(c_COM_WP *wp)
{
    if (wp->m_0c & 4) {
        c_GAM_wnode *wn = wp->m_14->m_4;
        wn->GetWorld();
        wp->m_pos = ED_MatPos12(&wn->m_0c);
        wp->m_0c &= ~4;
    }
    return wp->m_pos;
}

// FUNCTION: GAME 0x10086be0
void GAM_10086be0()
{
    char buf[128];

    if (g_104f59b0.m_baseAnim)
        ISKE_Release_c_AnimData(g_104f59b0.m_baseAnim);
    g_10803b68.Release();

    for (unsigned int i = 0; i < g_104f59b0.m_numClips; i++) {
        if (g_104f59b0.m_clips[i].m_stg.m_04) {
            HeapFree(g_1077774c, 0, g_104f59b0.m_clips[i].m_stg.m_04);
            g_104f59b0.m_clips[i].m_stg.m_04 = 0;
        }
        if (g_104f59b0.m_clips[i].m_stream)
            ISKE_Release_c_AnimData(g_104f59b0.m_clips[i].m_stream);
        g_104f59b0.m_clips[i].m_name[0] = 0;
        g_104f59b0.m_clips[i].m_path[0] = 0;
    }

    memset(&g_104f59b0, 0, sizeof(g_104f59b0));
    g_104f59b0.m_5613c = -1.0f;
    g_104f59b0.m_56140 = -1.0f;
    g_104f59b0.m_56144 = -1.0f;
    g_104f59b0.m_56138 = 1.0f;
    g_104f59b0.m_curIdx = 0xffffffff;
    g_104f59b0.m_56130 = 1;

    GAM_101913c0("G\\Characters\\Anims");
    if (!BF_FileExist("G\\CHARACTERS\\CUP_BANGS\\CUP_bangs.bes")) {
        COM_message("'G\\CHARACTERS\\CUP_BANGS\\CUP_bangs.bes' not found");
        return;
    }

    sprintf(buf, "%s\\a000   m-16 stoj klidovy BM.stg", "G\\Characters\\Anims");
    if (!BF_FileExist(buf)) {
        COM_message("%s not found", buf);
        return;
    }

    ANED_LoadModel("G\\CHARACTERS\\CUP_BANGS\\CUP_bangs.bes");
    CreateDialogParamA(g_1077748c->GetInst(), "IDD_ED_ANIMEDITOR", g_1077748c->GetWnd(), ED_AnimDlgProc, 0);
    ShowWindow(g_104f59b0.m_hwnd, SW_SHOW);
    g_104f59b0.m_baseAnim = SKE_LoadAnimData(buf);
}

static inline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline c_Vector3 operator*(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static inline float VecLen12(const c_Vector3 &v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// STUB: GAME 0x100591b0 96.8% fstp/shr instruction scheduling in case 0
void GAM_100591b0(HWND hwnd, int mode, void *color)
{
    COLORREF cust[16];
    CHOOSECOLORA cc;
    COLORREF rgb;
    c_Vector3 *vf;
    unsigned long *vu;

    switch (mode) {
    case 0:
        vf = (c_Vector3 *)color;
        rgb = (int)(vf->x * 255.0f) - (((int)(vf->z * -255.0f) << 8) + (int)(vf->y * -255.0f)) * 256;
        break;
    case 1:
        vu = (unsigned long *)color;
        {
            unsigned long c = *vu;
            rgb = ((c & 0xff) << 16) + (c & 0xff00) + ((c >> 16) & 0xff);
        }
        break;
    }

    for (int i = 0; i < 16; i++)
        cust[i] = 0xffffff;

    memset(&cc, 0, sizeof(cc));
    cc.lStructSize = sizeof(cc);
    cc.hwndOwner = hwnd;
    cc.rgbResult = rgb;
    cc.lpCustColors = cust;
    cc.Flags = CC_RGBINIT | CC_FULLOPEN;

    if (ChooseColorA(&cc)) {
        switch (mode) {
        case 0:
            vf->x = (float)(cc.rgbResult & 0xff) * (1.0f / 255.0f);
            vf->y = (float)((cc.rgbResult >> 8) & 0xff) * (1.0f / 255.0f);
            vf->z = (float)((cc.rgbResult >> 16) & 0xff) * (1.0f / 255.0f);
            break;
        case 1:
            {
                unsigned long r = cc.rgbResult;
                *vu = (((r & 0xff) + 0xff00) << 16) + (r & 0xff00) + ((r >> 16) & 0xff);
            }
            break;
        }
    }
}

// FUNCTION: GAME 0x100dc290
void GAM_100dc290()
{
    unsigned int i;
    char path[256];

    for (i = 0; i < g_1071ba88; i++)
        g_106c91e8[i].Clear();
    g_1071ba88 = 0;

    sprintf(path, "%s\\grow.dat", GAM_GetLevelSubDir());
    if (GAM_LoadGrow(path)) {
        for (unsigned int j = 0; j < g_1071ba88; j++)
            g_106c91e8[j].Clear();
        g_1071ba88 = 0;
        COM_message("Grow.dat update failed");
        return;
    }

    SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen(path, "wb");
    if (f) {
        unsigned int tmp = 1;
        fwrite(&tmp, 1, 4, f);
        fwrite(&g_1071ba88, 1, 4, f);
        for (tmp = 0; tmp < g_1071ba88; tmp++)
            fwrite(COM_GROW_GetType(tmp), 1, 0x18, f);
        for (tmp = 0; tmp < g_1071ba88; tmp++)
            g_106c91e8[tmp].Save(f, 1);
        fclose(f);
    }

    COM_message("Grow.dat updated");
    for (unsigned int k = 0; k < g_1071ba88; k++)
        g_106c91e8[k].Clear();
    g_1071ba88 = 0;
}

// FUNCTION: GAME 0x100742f0
BOOL CALLBACK ED_LodDlg(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    char buf[64];

    switch (m) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            GetDlgItemTextA(h, 0x443, buf, 0x3f);
            if (buf[0]) {
                g_10551cb8 = (float)atof(buf);
                EndDialog(h, 1);
            }
            break;
        case IDCANCEL:
            EndDialog(h, 0);
            break;
        case 3:
            {
                c_Vector3 *cam = g_1077748c->GetCamPos();
                c_GAM_wnode *wn = g_1054d33c->m_4;
                wn->GetWorld();
                c_Vector3 p = ED_MatPos12(&wn->m_0c);
                c_Vector3 c = *cam;
                g_10551cb8 = VecLen12(p - c);
                goto set_text;
            }
        }
        break;
    case WM_INITDIALOG:
    set_text:
        sprintf(buf, "%2.2f", (double)g_10551cb8);
        SetDlgItemTextA(h, 0x443, buf);
        SetFocus(GetDlgItem(h, 0x443));
        SendMessageA(GetDlgItem(h, 0x443), EM_SETSEL, 0, -1);
        break;
    }
    return 0;
}

// STUB: GAME 0x10079cd0 94.6% push ebx hoisted above WM_INITDIALOG branch
BOOL CALLBACK ED_ScenePropsDlg(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    char buf[64];

    switch (m) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            GetDlgItemTextA(w, 0x41c, buf, 0x3f);
            if (buf[0]) {
                if (!COM_TXT_strings_same(g_106aa2d0, buf)) {
                    strcpy(g_106aa2d0, buf);
                    g_1077748c->SetSubLevel(g_106aa2d0);
                    unsigned int sz = strlen(buf) + 0x19;
                    s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, sz);
                    c->m_size = sz;
                    c->m_type = 0x36;
                    strcpy((char *)c + 0x14, buf);
                    if (g_1054ef00) {
                        s_ED_cmd *p = g_1054ef00;
                        do {
                            s_ED_cmd *next = p->m_next;
                            if (p)
                                HeapFree(g_1077774c, 0, p);
                            p = next;
                        } while (p);
                        g_1054ef00 = 0;
                    }
                    c->m_10 = g_1025324c;
                    if (g_1054eef8) {
                        g_1054eefc->m_next = c;
                        c->m_prev = g_1054eefc;
                        c->m_next = 0;
                        g_1054eefc = c;
                    } else {
                        g_1054eefc = c;
                        g_1054eef8 = c;
                        c->m_next = 0;
                        c->m_prev = 0;
                    }
                    g_1054eee8 |= 3;
                }
                EndDialog(w, 1);
            }
            break;
        case IDCANCEL:
            EndDialog(w, 0);
            return 0;
        }
        break;
    case WM_INITDIALOG:
        SetDlgItemTextA(w, 0x41c, g_106aa2d0);
        SetFocus(GetDlgItem(w, 0x41c));
        return 0;
    }
    return 0;
}

// STUB: GAME 0x10084f80 89.0% post-inc register choice and rep movsd setup order
int GAM_10084f80(char *path)
{
    char sto[512];

    if (g_104f59b0.m_numClips != 0x400) {
        for (unsigned int i = 0; i < g_104f59b0.m_numClips; i++) {
            if (COM_TXT_strings_same(g_104f59b0.m_clips[i].m_path, path))
                return i;
        }

        s_ED_clip12 *c = &g_104f59b0.m_clips[g_104f59b0.m_numClips];
        memset(c, 0, sizeof(*c));
        c->m_stream = SKE_LoadAnimData(path);
        if (c->m_stream) {
            strcpy(c->m_path, path);
            COM_TXT_leave_filename(c->m_path);
            COM_TXT_CutFilenameExtension(c->m_path);
            strcpy(c->m_name, c->m_path);
            strcpy(c->m_path, path);

            c->m_len2 = (float)(c->m_stream->m_00->m_0c - 1) / c->m_stream->m_00->m_08;
            c->m_len1 = (float)(c->m_stream->m_00->m_0c) / c->m_stream->m_00->m_08;

            strcpy(sto, c->m_path);
            COM_TXT_CutFilenameExtension(sto);
            strcat(sto, ".sto");
            c->m_stg.LoadEvents(sto);

            g_104f59b0.m_numClips++;
            return g_104f59b0.m_numClips - 1;
        }
    }
    return -1;
}

// FUNCTION: GAME 0x10047160
void c_ED_ent_list::Func_10047160(unsigned int count, c_Vector3 delta)
{
    if (!m_numSel)
        return;

    g_1054dac4++;
    for (unsigned int i = 0; i < count; i++) {
        g_1022fc70.CloneSel();
        c_Vector3 off;
        off = delta * (float)(i + 1);

        for (unsigned int j = 0; j < g_106a1e70; j++)
            m_slots[g_1022db38[j]]->Prop(0xa, 0, &off);

        unsigned int total = 0;
        for (unsigned int j2 = 0; j2 < g_106a1e70; j2++) {
            s_NOD *n = m_slots[g_1022db38[j2]]->m_8;
            unsigned int cnt = 0;
            if (n->m_7c == 0xd)
                cnt = COM_SPO_GetSectorBoundingSphere(n, g_102256e8, g_1022c110);
            for (unsigned int c = 0; c < n->m_68; c++)
                cnt += GAM_CollectSectorSpheres(n->m_6c[c], &g_102256e8[cnt], &g_1022c110[cnt]);
            total += cnt;
        }
        if (total > 0)
            COM_SPO_UpdateSectorItemsDependences(g_1022fc90, g_102256e8, g_1022c110, total);
    }

    while (m_numSel > 0) {
        s_ED_sel s = m_sel[0];
        Remove(&s);
    }

    g_101fc400 = 1;
    s_ED_sel s;
    s.m_4 = 0;
    for (unsigned int k2 = 0; k2 < g_106a1e70; k2++) {
        s.m_0 = g_1022db38[k2];
        Add(&s);
    }
    g_1054dac4--;
}

// FUNCTION: GAME 0x10060110
int ED_AskBesFile(HWND w, char *oldName, char *out)
{
    char oldDir[256];
    char initDir[256];
    char title[300];

    memset(&g_10226e70, 0, sizeof(g_10226e70));
    if (oldName) {
        sprintf(title, "Select BES instead of '%s'", oldName);
        g_10226e70.lpstrTitle = title;
        strcpy(out, oldName);
        COM_TXT_leave_filename(out);
    }

    GetCurrentDirectoryA(0xff, oldDir);
    if (!SetCurrentDirectoryA(g_1022cd40))
        strcpy(g_1022cd40, "g");
    SetCurrentDirectoryA(oldDir);

    strcpy(initDir, g_1022cd40);
    g_10226e70.lStructSize = sizeof(g_10226e70);
    g_10226e70.hwndOwner = g_1077748c->GetWnd();
    g_10226e70.hInstance = g_1077748c->GetInst();
    g_10226e70.lpstrFilter = "Ptero-Engine-II BES (*.bes)\0*.bes\0";
    g_10226e70.lpstrCustomFilter = 0;
    g_10226e70.nMaxCustFilter = 0;
    g_10226e70.nFilterIndex = 1;
    g_10226e70.lpstrFile = out;
    g_10226e70.nMaxFile = 0x104;
    g_10226e70.lpstrFileTitle = 0;
    g_10226e70.nMaxFileTitle = 0;
    g_10226e70.lpstrInitialDir = initDir;
    g_10226e70.Flags = 0x28106c;
    g_10226e70.nFileOffset = 0;
    g_10226e70.nFileExtension = 0;
    g_10226e70.lpstrDefExt = "bes";
    g_10226e70.lCustData = 0;
    g_10226e70.lpfnHook = (LPOFNHOOKPROC)GAM_PropPageProc;
    g_10226e70.lpTemplateName = "IDD_ED_OPENBES";

    int res = GetOpenFileNameA(&g_10226e70);
    if (res) {
        strcpy(g_1022cd40, out);
        unsigned int len = strlen(g_1022cd40);
        while (len && g_1022cd40[len] != '\\')
            len--;
        g_1022cd40[len] = 0;
    }
    INP_Clear(1);
    return res;
}

// STUB: GAME 0x10054150 44.3% backslash branch layout and register allocation
s_GAM_tree *GAM_10054150(char *prefix, char *pattern)
{
    s_BF_FindFile ff;
    s_GAM_tree *root = 0;

    char *fn = BF_FindFirstFileBF(pattern, 1, &ff);
    while (fn) {
        char *p;
        if (prefix) {
            int k = 0;
            while (fn[k] && prefix[k]) {
                if (toupper(fn[k]) != toupper(prefix[k]))
                    break;
                k++;
            }
            if (prefix[k])
                goto next;
            p = fn + k + 1;
        } else {
            p = fn;
        }

        if (p) {
            s_GAM_tree *chain = 0;
            int idx = 0;
            while (1) {
                char ch = *p;
                g_1022f6e0[idx] = ch;
                if (!ch)
                    break;
                if (ch == '\\') {
                    g_1022f6e0[idx] = 0;
                    s_GAM_tree *node = (s_GAM_tree *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_tree));
                    node->m_name = (char *)HeapAlloc(g_1077774c, 0, strlen(g_1022f6e0) + 1);
                    strcpy(node->m_name, g_1022f6e0);
                    node->m_isDir = 1;
                    node->m_sib = 0;
                    node->m_child = 0;
                    if (!chain) {
                        chain = node;
                    } else {
                        s_GAM_tree *t = chain;
                        while (t->m_child)
                            t = t->m_child;
                        t->m_child = node;
                    }
                    idx = 0;
                    p++;
                } else {
                    idx++;
                    p++;
                }
            }
            s_GAM_tree *node = (s_GAM_tree *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_tree));
            node->m_name = (char *)HeapAlloc(g_1077774c, 0, strlen(g_1022f6e0) + 1);
            strcpy(node->m_name, g_1022f6e0);
            node->m_isDir = 0;
            node->m_sib = 0;
            node->m_child = 0;
            if (!chain) {
                chain = node;
            } else {
                s_GAM_tree *t = chain;
                while (t->m_child)
                    t = t->m_child;
                t->m_child = node;
            }
            root = GAM_TreeMerge(root, chain);
        }
    next:
        fn = BF_FindNextFile(&ff);
    }

    return root;
}

// STUB: GAME 0x101b36a0 20.0% frame 4B smaller and register allocation
void GAM_101b36a0(s_GAM_testDlg *dlg)
{
    unsigned int n = COM_WP_GetNr();
    s_sphere sph;
    sph.rad = 0.33f;

    for (unsigned int i = 0; i < n; i++) {
        c_COM_WP *wp = COM_WP_Get((short)i);
        if (!wp->m_14)
            continue;

        char buf[128];
        sprintf(buf, "placing : wp %d/%d", i, n);
        SetWindowTextA(dlg->m_hwnd, buf);

        c_Vector3 pos = WP_GetPos12(wp);
        float zBase = pos.z + 0.33f;
        float lo = 0.0f;
        float hi = 1.0f;
        do {
            float mid = (hi + lo) * 0.5f;
            sph.pos.x = pos.x;
            sph.pos.y = pos.y;
            sph.pos.z = zBase - mid;
            if (COM_COL_SphereCollide(&sph))
                hi = mid;
            else
                lo = mid;
        } while (hi - lo > 0.01f);

        LG(3, "%s move by %2.2f", wp->m_14->m_name, (double)lo);
        wp->m_14->m_4->m_5c->pos.z -= lo;
        wp->m_14->m_4->m_64 |= 4;
        wp->m_0c |= 4;
        WP_GetPos12(wp);
    }
}

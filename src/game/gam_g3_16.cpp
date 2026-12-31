// Group 16 (TODO_3): 3 medium-large functions (1736 B - 1871 B).
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>

struct s_ED_sel {
    int m_0;
    void *m_4;
};

struct s_ED_group16 {
    char m_name[0x20];
    unsigned int m_count;
    s_ED_sel *m_sel;
    int m_28;
};

class c_ED_groups16 {
public:
    unsigned int m_count;
    s_ED_group16 m_grps[64];

    int AddGroup(char *name);                       // 0x10088380
    void Reset(int idx);                            // 0x10088420
    void RemoveAt(unsigned int i);                  // 0x100884a0
    void Apply(int idx);                            // 0x10088500
};

class c_ED_ent_list {
public:
    void ClearSel();                                // 0x1004abd0
    void Add(s_ED_sel *s);                          // 0x1004ac10
    void Remove(s_ED_sel *s);                       // 0x1004aea0
};

struct s_ED_tree {
    char *m_name;
    int m_isDir;
    s_ED_tree *m_sib;
    s_ED_tree *m_child;
};

struct s_BF_FindFile {
    int _00[4];
};

struct s_BF_BF {
    int m_00;
    int _04[3];
};

struct s_GAM_animEvt;

struct s_ED_anmStg16 {
    int m_00;
    void *m_04;
    int m_sel;

    s_GAM_animEvt *AddEvent();                      // 0x10085e60
};

struct s_ED_clip16 {
    char m_path[0x100];
    char m_name[0x40];
    void *m_stream;
    float m_len1;
    float m_len2;
    s_ED_anmStg16 m_stg;

    s_GAM_animEvt *Cur();                           // 0x10085f10
    void Pop();                                     // 0x10085f30
    void SaveSto();                                 // 0x10086120
};

struct s_ED_anmState16 {
    HWND m_hwnd;
    char _004[0x118];
    int m_11c;                                      // 0x104f5acc
    void *m_baseAnim;                               // 0x104f5ad0
    unsigned int m_curIdx;                          // 0x104f5ad4
    unsigned int m_numClips;                        // 0x104f5ad8
    s_ED_clip16 m_clips[0x400];                     // 0x104f5adc
    int m_playState;                                // 0x1054badc
    int m_loopFlags;                                // 0x1054bae0
    float m_time;                                   // 0x1054bae4
    float m_speed;                                  // 0x1054bae8
    float m_lastTime;                               // 0x1054baec
    float m_lastSpeed;                              // 0x1054baf0
    float m_lastBarTime;                            // 0x1054baf4

    float GetCur();                                 // 0x10086bb0
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv16 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
};

__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) void INP_Clear(int);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *);
__declspec(dllimport) void COM_WPOS_Get(unsigned long, RECT *, unsigned long *);
__declspec(dllimport) char *BF_FindFirstFile(char *, int, s_BF_FindFile *);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *);
__declspec(dllimport) void *BF_FileOpen(char *, unsigned long);
__declspec(dllimport) int BF_GetFileInfo(void *, s_BF_BF *);
__declspec(dllimport) void BF_FileClose(void *);

BOOL CALLBACK GAM_NameDlgProc(HWND, UINT, WPARAM, LPARAM); // 0x1004fac0
void ED_TreeFill(s_ED_tree *t, HWND w, HTREEITEM parent); // 0x10052ce0
s_ED_tree *GAM_FreeLNodes(s_ED_tree *n);            // 0x10052e10
s_ED_tree *GAM_LoadLNodes(char *name);              // 0x10052e70
int ED_TreeSave(char *name, s_ED_tree *t);          // 0x100531c0
s_ED_tree *ED_ScanDir(char *dir, char *mask);       // 0x10053d00
s_ED_tree *GAM_TreeMerge(s_ED_tree *a, s_ED_tree *b); // 0x10054000
s_ED_tree *GAM_10054150(char *prefix, char *pattern); // 0x10054150
void ED_FillMapList(HWND h);                        // 0x1005a5f0
void ED_SelMaxCounts(int *a, int *b);               // 0x1005a740
void GAM_1005a8f0();                                // 0x1005a8f0
BOOL ED_AskStage(HWND w, char *name);               // 0x10060040
int ED_AskBesFile(HWND w, char *oldName, char *out); // 0x10060110
void ANED_FillEventList();                          // 0x10084aa0
void ANED_LoadModel(char *name);                    // 0x10084b40
void ED_FillClipInfo();                             // 0x10084c30
unsigned int ED_SortClips(unsigned int sel);        // 0x10084d40
void ED_AnimFill(unsigned int idx);                 // 0x10084e40
unsigned int GAM_10084f80(char *path);              // 0x10084f80
void LIB_Remove(unsigned int idx);                  // 0x10085160
void GAM_ReadChk419();                              // 0x10085490
void ED_OnTimeEdit();                               // 0x100854c0
void GAM_ReadSpeedEdit();                           // 0x100855a0
void GAM_ReadInt463();                              // 0x10085600
void ANED_ReadColMat();                             // 0x10085640
void ED_AnimAdvance(float dt);                      // 0x10085a10
int GAM_EditAnimEvent(s_GAM_animEvt *e);            // 0x10085e00
void GAM_SwitchToAnimEditor();                      // 0x10139880

extern int g_101fc400;
extern int g_1022cc20;
extern int g_1022cc3c;
extern int g_1022ce74;
extern char g_1022daf0[];
extern c_ED_ent_list g_1022fc70;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern int g_1023027c;
extern int g_10253268;
extern int g_102536f4;
extern int g_10393a18;
extern int g_10395304;
extern int g_103a57f0;
extern s_ED_anmState16 g_104f59b0;
extern int g_1054bb14;
extern int g_1054c328;
extern int g_1054c330;
extern int g_1054eecc;
extern HWND g_1054eee0;
extern RECT g_106a1fdc;
extern int g_106a2bf8[10];
extern int g_106a2c20;
extern c_ED_groups16 g_106a2cb0;
extern int g_106a5298;
extern int g_106aa0bc;
extern int g_106aa0c0;
extern int g_106ab3b0;
extern c_GAM_drv16 *g_1077748c;
extern HANDLE g_1077774c;
extern char g_10778474[];

static inline void ED_Dlg7_SyncCombo(HWND w)
{
    int sel = SendMessageA(GetDlgItem(w, 0x483), LB_GETCURSEL, 0, 0);
    if (sel >= 0) {
        int s2 = SendMessageA(GetDlgItem(w, 0x483), LB_GETCURSEL, 0, 0);
        SendDlgItemMessageA(w, 0x552, CB_SETCURSEL, g_106a2cb0.m_grps[s2].m_28, 0);
    }
}

// STUB: GAME 0x1005ab30 36.7% push ebp hoisting and struct base offset folding
BOOL CALLBACK ED_Dlg7(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    char buf[100];

    switch (m) {
    case WM_INITDIALOG:
        g_1054eee0 = w;
        if (w) {
            SetWindowPos(w, 0, g_106a1fdc.left, g_106a1fdc.top,
                g_106a1fdc.right - g_106a1fdc.left, g_106a1fdc.bottom - g_106a1fdc.top, 0);
        }
        ED_FillMapList(w);
        ED_Dlg7_SyncCombo(w);
        CheckDlgButton(w, 0x419, g_1022cc20);
        {
            int st, dyn;
            ED_SelMaxCounts(&st, &dyn);
            sprintf(buf, "Static: %d", st);
            SetDlgItemTextA(w, 0x4e2, buf);
            sprintf(buf, "Dynamic: %d", dyn);
            SetDlgItemTextA(w, 0x4e3, buf);
        }
        if (!g_106a2c20 && !g_106a2bf8[0])
            EnableWindow(GetDlgItem(w, 0x412), FALSE);
        SetFocus(GetDlgItem(w, 0x483));
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL:
            SetFocus(g_1077748c->GetWnd());
            break;
        case 0x40c:
            if (!g_1022fca0) {
                COM_message("Nothing selected");
            } else {
                strcpy(g_1022daf0, "Create selection group");
                if (DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_NEWLIB", w, GAM_NameDlgProc, 0)) {
                    INP_Clear(1);
                    COM_TXT_ConvertToSmallCaseString(g_1022daf0);
                    int idx = g_106a2cb0.AddGroup(g_1022daf0);
                    ED_FillMapList(w);
                    SendMessageA(GetDlgItem(w, 0x483), LB_SETCURSEL, idx, 0);
                }
            }
            ED_Dlg7_SyncCombo(w);
            break;
        case 0x40d:
            {
                int sel = SendMessageA(GetDlgItem(w, 0x483), LB_GETCURSEL, 0, 0);
                if (sel >= 0) {
                    g_106a2cb0.RemoveAt(sel);
                    ED_FillMapList(w);
                    if (sel > 0)
                        sel--;
                    SendMessageA(GetDlgItem(w, 0x483), LB_SETCURSEL, sel, 0);
                }
                ED_Dlg7_SyncCombo(w);
            }
            break;
        case 0x40e:
            {
                int sel = SendMessageA(GetDlgItem(w, 0x483), LB_GETCURSEL, 0, 0);
                if (sel >= 0) {
                    while (g_1022fca0 > 0) {
                        s_ED_sel s = g_1022fc9c[0];
                        g_1022fc70.Remove(&s);
                    }
                    g_101fc400 = 1;
                    g_106a2cb0.Apply(sel);
                }
                ED_Dlg7_SyncCombo(w);
            }
            break;
        case 0x40f:
            {
                int sel = SendMessageA(GetDlgItem(w, 0x483), LB_GETCURSEL, 0, 0);
                if (sel >= 0) {
                    s_ED_group16 *grp = &g_106a2cb0.m_grps[sel];
                    for (unsigned int i = 0; i < grp->m_count; i++)
                        g_1022fc70.Add(&grp->m_sel[i]);
                }
                ED_Dlg7_SyncCombo(w);
            }
            break;
        case 0x410:
            {
                int sel = SendMessageA(GetDlgItem(w, 0x483), LB_GETCURSEL, 0, 0);
                if (sel >= 0)
                    g_106a2cb0.Reset(sel);
                ED_Dlg7_SyncCombo(w);
            }
            break;
        case 0x411:
            g_1022cc3c = 0;
            break;
        case 0x412:
            GAM_1005a8f0();
            break;
        case 0x419:
            g_1022cc20 = !g_1022cc20;
            break;
        case 0x483:
            if (HIWORD(wp) == LBN_DBLCLK) {
                int sel = SendMessageA(GetDlgItem(w, 0x483), LB_GETCURSEL, 0, 0);
                if (sel >= 0) {
                    g_1022fc70.ClearSel();
                    g_106a2cb0.Apply(sel);
                }
            }
            ED_Dlg7_SyncCombo(w);
            break;
        case 0x552:
            if (GetDlgCtrlID(GetFocus()) == 0x552) {
                int cb = SendDlgItemMessageA(w, 0x552, CB_GETCURSEL, 0, 0);
                if (cb >= 0) {
                    int sel = SendMessageA(GetDlgItem(w, 0x483), LB_GETCURSEL, 0, 0);
                    g_106a2cb0.m_grps[sel].m_28 = cb;
                }
            }
            break;
        }
        break;
    }
    return 0;
}

static inline void ED_FreeTree16(s_ED_tree *n)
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

static __forceinline HTREEITEM ED_InsertTreeItem16(HWND tree, HTREEITEM parent, HTREEITEM after, char *text, int img)
{
    TVINSERTSTRUCTA tvis;
    tvis.hParent = parent;
    tvis.hInsertAfter = after;
    tvis.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
    tvis.item.pszText = text;
    tvis.item.cchTextMax = lstrlenA(text);
    tvis.item.iImage = img;
    tvis.item.iSelectedImage = img;
    return (HTREEITEM)SendMessageA(tree, TVM_INSERTITEMA, 0, (LPARAM)&tvis);
}

static __forceinline HTREEITEM ED_InsertItemRef(HWND tree, HTREEITEM parent, HTREEITEM after, char *text, const int &img)
{
    TVINSERTSTRUCTA tvis;
    tvis.hParent = parent;
    tvis.hInsertAfter = after;
    tvis.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
    tvis.item.pszText = text;
    tvis.item.cchTextMax = lstrlenA(text);
    tvis.item.iSelectedImage = tvis.item.iImage = img;
    return (HTREEITEM)SendMessageA(tree, TVM_INSERTITEMA, 0, (LPARAM)&tvis);
}

static __forceinline s_ED_tree *ED_NewDirNode(const char *name)
{
    s_ED_tree *n = (s_ED_tree *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_tree));
    n->m_name = (char *)HeapAlloc(g_1077774c, 0, strlen(name) + 1);
    strcpy(n->m_name, name);
    n->m_isDir = 1;
    n->m_sib = 0;
    n->m_child = 0;
    return n;
}

static __forceinline s_ED_tree *ED_DropTree(s_ED_tree *n)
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
    return n;
}

// FUNCTION: GAME 0x10053600
int GAM_10053600(HWND tree, char *cacheFile, char *dir, int addSpecial)
{
    SendMessageA(tree, TVM_DELETEITEM, 0, (LPARAM)TVI_ROOT);

    s_ED_tree *root = GAM_LoadLNodes(cacheFile);
    if (!root) {
        s_ED_tree *pkg = ED_NewDirNode("Package");
        pkg->m_child = GAM_10054150(dir, "*.bes");
        if (!pkg->m_child)
            pkg = ED_DropTree(pkg);

        s_ED_tree *prog = ED_NewDirNode("Progress");
        prog->m_child = ED_ScanDir(dir, "*.*");
        if (!prog->m_child)
            prog = ED_DropTree(prog);

        root = GAM_TreeMerge(pkg, prog);
        if (root)
            ED_TreeSave(cacheFile, root);
    }

    if (root) {
        ED_TreeFill(root, tree, 0);
        ED_DropTree(root);
    }

    if (addSpecial == 1) {
        HTREEITEM sp = ED_InsertItemRef(tree, 0, TVI_FIRST, "special objects", g_106aa0c0);
        ED_InsertItemRef(tree, sp, TVI_SORT, "light", g_1022ce74);
        ED_InsertItemRef(tree, sp, TVI_SORT, "scripting helper", g_1054eecc);
        ED_InsertItemRef(tree, sp, TVI_SORT, "fauna", g_102536f4);
        {
            TVINSERTSTRUCTA tvis;
            tvis.hParent = sp;
            tvis.hInsertAfter = TVI_SORT;
            tvis.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
            tvis.item.pszText = "player";
            tvis.item.cchTextMax = lstrlenA("player");
            tvis.item.iSelectedImage = g_106ab3b0;
            tvis.item.iImage = g_106ab3b0;
            SendMessageA(tree, TVM_INSERTITEMA, 0, (LPARAM)&tvis);
        }
        ED_InsertItemRef(tree, sp, TVI_SORT, "event", g_1054c328);
        ED_InsertItemRef(tree, sp, TVI_SORT, "dummy", g_1054bb14);
        ED_InsertItemRef(tree, sp, TVI_SORT, "sound switch", g_10393a18);
        ED_InsertItemRef(tree, sp, TVI_SORT, "way point", g_106a5298);
        ED_InsertItemRef(tree, sp, TVI_SORT, "MP helper", g_10395304);
        ED_InsertItemRef(tree, sp, TVI_SORT, "Recovery point", g_1023027c);
        ED_InsertItemRef(tree, sp, TVI_SORT, "Spectator camera", g_103a57f0);
        ED_InsertItemRef(tree, sp, TVI_SORT, "level item", g_106aa0bc);
        ED_InsertItemRef(tree, sp, TVI_SORT, "Northstar", g_1054c330);
    }

    if (g_10778474[0]) {
        HTREEITEM cur = ED_InsertItemRef(tree, 0, TVI_FIRST, "current level", g_10253268);
        s_ED_tree *lvl = ED_ScanDir(g_10778474, "*.*");
        if (lvl) {
            ED_TreeFill(lvl, tree, cur);
            ED_DropTree(lvl);
        }
    }

    return 1;
}

// STUB: GAME 0x100863c0 35.0% frame size 0x438 vs 0x468 and WM_HSCROLL int/uint cast
BOOL CALLBACK ED_AnimDlgProc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    char buf[1024];
    s_BF_FindFile ff;
    s_BF_BF info;
    RECT rc;

    switch (m) {
    case WM_INITDIALOG:
        g_104f59b0.m_hwnd = h;
        {
            unsigned int sel = ED_SortClips(g_104f59b0.m_curIdx);
            if (sel == 0xeeeeeeee && g_104f59b0.m_numClips > 0)
                sel = 0;
            g_104f59b0.m_curIdx = sel;
            HWND lb = GetDlgItem(g_104f59b0.m_hwnd, 0x464);
            SendMessageA(lb, LB_RESETCONTENT, 0, 0);
            for (unsigned int i = 0; i < g_104f59b0.m_numClips; i++)
                SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)g_104f59b0.m_clips[i].m_name);
            SendMessageA(lb, LB_SETCURSEL, sel, 0);
            ED_FillClipInfo();
            ANED_FillEventList();
            HWND tb = GetDlgItem(g_104f59b0.m_hwnd, 0x444);
            SendMessageA(tb, TBM_SETRANGEMAX, 1, 1000);
            SendMessageA(tb, TBM_SETRANGEMIN, 1, 0);
            SendMessageA(tb, TBM_SETPOS, 1, 0);
            if (g_104f59b0.m_loopFlags & 1)
                CheckDlgButton(h, 0x419, 1);
            else
                CheckDlgButton(h, 0x419, 0);
            COM_WPOS_Get(5, &rc, 0);
            SetWindowPos(h, 0, rc.left, rc.top, 0, 0, SWP_NOSIZE);
        }
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL:
            GAM_SwitchToAnimEditor();
            break;
        case 0x40c:
            g_104f59b0.m_playState = 1;
            break;
        case 0x40d:
            g_104f59b0.m_playState = 0;
            break;
        case 0x40e:
            g_104f59b0.m_playState = 2;
            break;
        case 0x40f:
            ED_AnimAdvance(g_104f59b0.m_speed * -0.05f);
            break;
        case 0x410:
            if (g_104f59b0.m_curIdx < 0x400)
                LIB_Remove(g_104f59b0.m_curIdx);
            break;
        case 0x411:
            if (g_104f59b0.m_numClips == 0x400) {
                COM_message("Stgs limit nr reached");
            } else {
                buf[0] = 0;
                if (ED_AskStage(g_104f59b0.m_hwnd, buf)) {
                    unsigned int idx = GAM_10084f80(buf);
                    if (idx < 0x400)
                        ED_AnimFill(idx);
                }
            }
            break;
        case 0x412:
            buf[0] = 0;
            if (ED_AskBesFile(g_104f59b0.m_hwnd, 0, buf))
                ANED_LoadModel(buf);
            break;
        case 0x413:
            g_104f59b0.m_time = 0.0f;
            break;
        case 0x414:
            ED_AnimAdvance(g_104f59b0.m_speed * 0.05f);
            break;
        case 0x415:
            g_104f59b0.m_time = g_104f59b0.GetCur();
            break;
        case 0x416:
            if (g_104f59b0.m_curIdx < 0x400) {
                s_GAM_animEvt *e = g_104f59b0.m_clips[g_104f59b0.m_curIdx].m_stg.AddEvent();
                if (e) {
                    if (GAM_EditAnimEvent(e))
                        ANED_FillEventList();
                    else
                        g_104f59b0.m_clips[g_104f59b0.m_curIdx].Pop();
                }
                g_104f59b0.m_clips[g_104f59b0.m_curIdx].SaveSto();
            }
            break;
        case 0x417:
            if (g_104f59b0.m_curIdx < 0x400) {
                g_104f59b0.m_clips[g_104f59b0.m_curIdx].Pop();
                ANED_FillEventList();
                g_104f59b0.m_clips[g_104f59b0.m_curIdx].SaveSto();
            }
            break;
        case 0x418:
            {
                s_GAM_animEvt *e = g_104f59b0.m_clips[g_104f59b0.m_curIdx].Cur();
                if (e) {
                    GAM_EditAnimEvent(e);
                    ANED_FillEventList();
                    g_104f59b0.m_clips[g_104f59b0.m_curIdx].SaveSto();
                }
            }
            break;
        case 0x419:
            GAM_ReadChk419();
            break;
        case 0x41a:
            {
                char *fn = BF_FindFirstFile("g\\characters\\anims\\*.stg", 1, &ff);
                while (fn) {
                    void *hf = BF_FileOpen(fn, 0);
                    if (BF_GetFileInfo(hf, &info) && info.m_00 == (int)hf)
                        GAM_10084f80(fn);
                    BF_FileClose(hf);
                    fn = BF_FindNextFile(&ff);
                }
                ED_AnimFill(0xeeeeeeee);
            }
            break;
        case 0x41c:
            ED_OnTimeEdit();
            break;
        case 0x41d:
            GAM_ReadSpeedEdit();
            break;
        case 0x423:
            g_104f59b0.m_11c = (IsDlgButtonChecked(g_104f59b0.m_hwnd, 0x423) == 1);
            break;
        case 0x462:
            ANED_ReadColMat();
            break;
        case 0x463:
            GAM_ReadInt463();
            break;
        case 0x464:
            {
                HWND lb = GetDlgItem(g_104f59b0.m_hwnd, 0x464);
                if (g_104f59b0.m_curIdx < 0x400)
                    g_104f59b0.m_clips[g_104f59b0.m_curIdx].SaveSto();
                g_104f59b0.m_curIdx = SendMessageA(lb, LB_GETCURSEL, 0, 0);
                ED_FillClipInfo();
                ANED_FillEventList();
            }
            break;
        case 0x466:
            if (g_104f59b0.m_curIdx < 0x400) {
                g_104f59b0.m_clips[g_104f59b0.m_curIdx].m_stg.m_sel =
                    SendMessageA(GetDlgItem(g_104f59b0.m_hwnd, 0x466), LB_GETCURSEL, 0, 0);
            }
            if (HIWORD(wp) == LBN_DBLCLK) {
                s_GAM_animEvt *e = g_104f59b0.m_clips[g_104f59b0.m_curIdx].Cur();
                if (e) {
                    GAM_EditAnimEvent(e);
                    ANED_FillEventList();
                    g_104f59b0.m_clips[g_104f59b0.m_curIdx].SaveSto();
                }
            }
            break;
        }
        break;
    case WM_HSCROLL:
        if ((HWND)lp == GetDlgItem(g_104f59b0.m_hwnd, 0x444)) {
            unsigned int pos = (unsigned int)SendMessageA(GetDlgItem(g_104f59b0.m_hwnd, 0x444), TBM_GETPOS, 0, 0);
            float len = g_104f59b0.GetCur();
            double dpos = (double)pos;
            float t = (float)(len * dpos * 0.001f);
            g_104f59b0.m_time = t;
            g_104f59b0.m_lastBarTime = t;
        }
        break;
    }
    return 0;
}

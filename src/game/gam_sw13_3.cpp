// Editor image list, exit cleanup, resource tree scan, LOD distance edit, line clipping.
#include <windows.h>
#include <commctrl.h>
#include <io.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

struct s_NOD;
class c_OctTree;
extern HANDLE g_1077774c;
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_REG_SetDword(char *n, unsigned long v);
__declspec(dllimport) void COM_SphTree_Release(c_OctTree *t);
__declspec(dllimport) void COM_WPOS_Set(unsigned long id, RECT *r, unsigned long f);
__declspec(dllimport) void INP_Clear(int a);
__declspec(dllimport) FILE *fopen_safe(const char *n, const char *m);
__declspec(dllimport) int fclose_safe(FILE *f);
__declspec(dllimport) void COM_SAREA_Release();
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);

HBITMAP ED_LoadBmp(char *name, int a, int b, int c); // 0x1005c1a0
extern int g_103a57f4, g_1025326c, g_1054eedc, g_1054bb14, g_1054c328, g_102536f4, g_10393a18, g_106ab3b0, g_1022ce74, g_106a5298;
extern int g_103952c4, g_106a2be4, g_10253268, g_106aa0c0, g_1054eecc, g_106aa0bc, g_1023027c, g_103a57f0, g_10395304, g_1054c330;
#define ED_ADDIMG(var, name) \
    b = ED_LoadBmp(name, 0, 0, 0); \
    var = ImageList_Add(l, b, 0); \
    DeleteObject(b);

// FUNCTION: GAME 0x10053300
int ED_InitTreeImages(HWND tree)
{
    HBITMAP b;
    HIMAGELIST l = ImageList_Create(16, 16, ILC_COLOR32, 0, 1);
    ED_ADDIMG(g_103a57f4, "dev\\editor\\ed_db_folder1.bmp")
    ED_ADDIMG(g_1025326c, "dev\\editor\\ed_db_na.bmp")
    ED_ADDIMG(g_1054eedc, "dev\\editor\\ed_list_bes.tga")
    ED_ADDIMG(g_1054bb14, "dev\\editor\\ed_list_dum.tga")
    ED_ADDIMG(g_1054c328, "dev\\editor\\ed_list_event.tga")
    ED_ADDIMG(g_102536f4, "dev\\editor\\ed_list_fauna.tga")
    ED_ADDIMG(g_10393a18, "dev\\editor\\ed_list_sndsw.tga")
    ED_ADDIMG(g_106ab3b0, "dev\\editor\\ed_list_player.tga")
    ED_ADDIMG(g_1022ce74, "dev\\editor\\ed_list_light.tga")
    ED_ADDIMG(g_106a5298, "dev\\editor\\ed_list_wp.tga")
    ED_ADDIMG(g_103952c4, "dev\\editor\\ed_dir_bigfile.tga")
    ED_ADDIMG(g_106a2be4, "dev\\editor\\ed_dir_gecko.tga")
    ED_ADDIMG(g_10253268, "dev\\editor\\ed_dir_level.tga")
    ED_ADDIMG(g_106aa0c0, "dev\\editor\\ed_dir_special.tga")
    ED_ADDIMG(g_1054eecc, "dev\\editor\\ed_list_scripthlp.tga")
    ED_ADDIMG(g_106aa0bc, "dev\\editor\\ed_list_levelitem.tga")
    ED_ADDIMG(g_1023027c, "dev\\editor\\ed_list_recover.tga")
    ED_ADDIMG(g_103a57f0, "dev\\editor\\ed_list_speccam.tga")
    ED_ADDIMG(g_10395304, "dev\\editor\\ed_list_mphelp.tga")
    ED_ADDIMG(g_1054c330, "dev\\editor\\ed_list_north.tga")
    SendMessageA(tree, TVM_SETIMAGELIST, 0, (LPARAM)l);
    return 1;
}

class c_ED_gizmo {
public:
    void Reset();                                   // 0x100a1800
};
extern c_ED_gizmo g_1022ceb8;
struct s_ED_txt { void *m_0; int _4[10]; };
extern s_ED_txt g_106a2cd8[];
extern unsigned int g_106a2cb0;
struct s_ED_regVal { unsigned long m_0; char m_4[0x24]; };
extern s_ED_regVal g_1054cfc4[22];
struct s_ED_viewMode { int m_0; int m_4; char m_8[0x20]; };
extern s_ED_viewMode g_1054c340[15];
void ED_SaveModes(s_ED_viewMode *m, int n);         // 0x10088a50
extern c_OctTree *g_106ab3b4;
extern void *g_103952c8;
extern HWND g_104f59b0;
void ANED_Release();                                // 0x100862f0
void ED_SaveView(FILE *f);                          // 0x10059c00
void ED_SaveSettings();                             // 0x1004cc60
struct s_GAM_tnodeR {
    void Remove(s_GAM_tnodeR **child);              // 0x10042730
    void Free()
    {
        if (--m_60 == 0) {
            if (m_0)
                m_0->Remove((s_GAM_tnodeR **)&m_64);
            if (m_8) {
                HeapFree(g_1077774c, 0, m_8);
                m_8 = 0;
            }
            if (m_68) {
                HeapFree(g_1077774c, 0, m_68);
                m_68 = 0;
            }
            if (m_5c) {
                HeapFree(g_1077774c, 0, m_5c);
                m_5c = 0;
            }
            s_GAM_tnodeR *t = this;
            if (t)
                HeapFree(g_1077774c, 0, t);
        }
    }
    s_GAM_tnodeR *m_0;
    int _4;
    void *m_8;
    int _c[20];
    void *m_5c;
    int m_60;
    int m_64;
    void *m_68;
};
extern s_GAM_tnodeR *g_1022cbf4;
extern s_GAM_tnodeR *g_1022cc1c;
extern HWND g_106a1e78;
extern HWND g_10395708;
void GAM_EditorRelease();                           // 0x1004d790
class s_GAM_bufSet {
public:
    void Clear();                                   // 0x10066fb0
};
extern s_GAM_bufSet g_10250b48;
void GAM_DeleteEmptyPtl();                          // 0x100677e0
extern s_NOD *g_106ab3cc[0xe6];
struct s_GAM_b5List;
extern s_GAM_b5List *g_106abb80;
void GAM_FreeB5List(s_GAM_b5List *l);               // 0x100988d0
extern HIMAGELIST g_103957ec;
class c_ED_pairSet {
public:
    void Set(int a);                                // 0x1004dbc0
};
class c_ED_oneSet {
public:
    void Set(int a);                                // 0x1004db60
};
extern c_ED_pairSet g_106ab3b8;
extern c_ED_oneSet g_10230270;
extern c_ED_oneSet g_1022eae8;
int GAM_ED_SnapManager(unsigned long a, void *b);   // 0x100a3ae0

// FUNCTION: GAME 0x1004d860
void ED_Exit()
{
    unsigned int i;
    g_1022ceb8.Reset();
    for (i = 0; i < g_106a2cb0; i++) {
        if (g_106a2cd8[i].m_0) {
            HeapFree(g_1077774c, 0, g_106a2cd8[i].m_0);
            g_106a2cd8[i].m_0 = 0;
        }
    }
    g_106a2cb0 = 0;
    for (i = 0; i < 22; i++)
        COM_REG_SetDword(g_1054cfc4[i].m_4, g_1054cfc4[i].m_0);
    ED_SaveModes(g_1054c340, 15);
    if (g_106ab3b4) {
        COM_SphTree_Release(g_106ab3b4);
        g_106ab3b4 = 0;
    }
    if (g_103952c8) {
        HeapFree(g_1077774c, 0, g_103952c8);
        g_103952c8 = 0;
    }
    if (g_104f59b0) {
        RECT r;
        GetWindowRect(g_104f59b0, &r);
        COM_WPOS_Set(5, &r, 0);
        DestroyWindow(g_104f59b0);
        g_104f59b0 = 0;
        ANED_Release();
        INP_Clear(1);
    }
    SetFileAttributesA("cfg\\editor.scs", FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen_safe("cfg\\editor.scs", "wb");
    if (!f)
        LG(1, "ED_OnExit_SaveSCS");
    else {
        ED_SaveView(f);
        fclose_safe(f);
    }
    ED_SaveSettings();
    COM_SAREA_Release();
    if (g_1022cbf4) {
        g_1022cbf4->Free();
        g_1022cbf4 = 0;
    }
    if (g_1022cc1c) {
        g_1022cc1c->Free();
        g_1022cc1c = 0;
    }
    if (g_106a1e78)
        SendMessageA(g_106a1e78, WM_COMMAND, 2, 0);
    GAM_EditorRelease();
    g_10250b48.Clear();
    GAM_DeleteEmptyPtl();
    for (i = 0; i < 0xe6; i++) {
        if (g_106ab3cc[i]) {
            BES_ReleaseNOD(g_106ab3cc[i]);
            g_106ab3cc[i] = 0;
        }
    }
    if (g_106abb80) {
        GAM_FreeB5List(g_106abb80);
        g_106abb80 = 0;
    }
    if (g_103957ec) {
        ImageList_Destroy(g_103957ec);
        g_103957ec = 0;
    }
    if (g_10395708)
        SendMessageA(g_10395708, WM_COMMAND, 2, 0);
    g_106ab3b8.Set(0);
    g_10230270.Set(0);
    g_1022eae8.Set(0);
    GAM_ED_SnapManager(2, 0);
}

struct s_ED_dirNode {
    char *m_name;
    int m_dir;
    s_ED_dirNode *m_next;
    s_ED_dirNode *m_child;
};
s_ED_dirNode *GAM_FreeLNodes(s_ED_dirNode *n);      // 0x10052e10
int ED_StrICmp(const char *a, const char *b);       // 0x101d6700
extern int g_1022ef08;
s_ED_dirNode *ED_ScanDirR(char *dir, char *mask);   // 0x10053d00
inline s_ED_dirNode *ED_DirNew(char *name, int dir)
{
    s_ED_dirNode *n = (s_ED_dirNode *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_dirNode));
    n->m_name = (char *)HeapAlloc(g_1077774c, 0, strlen(name) + 1);
    strcpy(n->m_name, name);
    n->m_dir = dir;
    n->m_next = 0;
    n->m_child = 0;
    return n;
}
inline s_ED_dirNode *ED_DirPrev(s_ED_dirNode *l, s_ED_dirNode *n)
{
    if (!l)
        return 0;
    s_ED_dirNode *prev = 0;
    while (l) {
        if (l->m_dir != n->m_dir) {
            if (l->m_dir != 1)
                break;
        } else if (ED_StrICmp(l->m_name, n->m_name) > 0)
            break;
        prev = l;
        l = l->m_next;
    }
    return prev;
}
inline void ED_DirInsert(s_ED_dirNode **l, s_ED_dirNode *prev, s_ED_dirNode *n)
{
    if (!*l)
        *l = n;
    else if (!prev) {
        n->m_next = *l;
        *l = n;
    } else {
        n->m_next = prev->m_next;
        prev->m_next = n;
    }
}
inline void ED_DirFree(s_ED_dirNode *n)
{
    while (n) {
        s_ED_dirNode *p = n;
        n = n->m_next;
        if (p->m_child)
            GAM_FreeLNodes(p->m_child);
        if (p->m_name) {
            HeapFree(g_1077774c, 0, p->m_name);
            p->m_name = 0;
        }
        if (p)
            HeapFree(g_1077774c, 0, p);
    }
}

// STUB: GAME 0x10053d00 zero cached in ebx, frame 4 bytes larger
s_ED_dirNode *ED_ScanDir(char *dir, char *mask)
{
    s_ED_dirNode *list = 0;
    s_ED_dirNode *n, *prev;
    char path[0x100];
    _finddata_t fd;
    sprintf(path, "%s\\%s", dir, mask);
    long h = _findfirst(path, &fd);
    if (h != -1) {
    do {
        if (fd.name[0] == '.')
            continue;
        if (fd.attrib & _A_SUBDIR) {
            n = ED_DirNew(fd.name, 1);
            prev = ED_DirPrev(list, n);
            sprintf(path, "%s\\%s", dir, fd.name);
            n->m_child = ED_ScanDirR(path, mask);
            if (n->m_child)
                ED_DirInsert(&list, prev, n);
            else
                ED_DirFree(n);
        } else {
            for (g_1022ef08 = 0; fd.name[g_1022ef08]; g_1022ef08++)
                if (fd.name[g_1022ef08] == '.' && !ED_StrICmp(&fd.name[g_1022ef08], ".BES"))
                    break;
            if (fd.name[g_1022ef08] == '.') {
                n = ED_DirNew(fd.name, 0);
                prev = ED_DirPrev(list, n);
                ED_DirInsert(&list, prev, n);
            }
        }
    } while (_findnext(h, &fd) != -1);
    _findclose(h);
    }
    return list;
}

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drvL {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};
extern c_GAM_drvL *g_1077748c;
struct s_ED_lods { int m_0; int m_4; float *m_8; };
struct s_ED_lodObj { int m_0; int m_4; float *m_8; int _c[3]; s_ED_lods *m_18; };
struct s_ED_ent { int _00[31]; int m_7c; s_ED_lodObj *m_80; };
extern s_ED_ent *g_1054d33c;
extern float g_10551cb8;
extern float g_1054d860[];
struct s_ED_sel { unsigned int m_0; s_ED_ent *m_4; };
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern int g_1025324c;
struct s_ED_cmd { int m_0; s_ED_cmd *m_4; s_ED_cmd *m_8; int m_c; int m_10; int m_14; float m_18; };
extern s_ED_cmd *g_1054ef00;
extern s_ED_cmd *g_1054eef8;
extern s_ED_cmd *g_1054eefc;
extern unsigned int g_1054eee8;
inline void ED_CmdFreeList(s_ED_cmd *p)
{
    do {
        s_ED_cmd *n = p->m_4;
        if (p)
            HeapFree(g_1077774c, 0, p);
        p = n;
    } while (p);
}
inline void ED_CmdAdd(s_ED_cmd *c)
{
    if (g_1054ef00) {
        ED_CmdFreeList(g_1054ef00);
        g_1054ef00 = 0;
    }
    c->m_10 = g_1025324c;
    if (g_1054eef8) {
        g_1054eefc->m_4 = c;
        c->m_8 = g_1054eefc;
        c->m_4 = 0;
        g_1054eefc = c;
    } else {
        g_1054eefc = c;
        g_1054eef8 = c;
        c->m_4 = 0;
        c->m_8 = 0;
    }
    g_1054eee8 |= 3;
}
BOOL CALLBACK ED_LodDlg(HWND h, UINT m, WPARAM wp, LPARAM lp); // 0x100742f0

// STUB: GAME 0x100744b0 two callee-saved registers swapped
void ED_EditLod(HWND h)
{
    char buf[0x40];
    s_ED_lods *l;
    s_ED_lodObj *o;
    float old;
    unsigned int i;
    HWND list = GetDlgItem(h, 0x442);
    int k = SendMessageA(list, LB_GETCARETINDEX, 0, 0);
    if (g_1054d33c->m_7c != 0x12) {
        l = g_1054d33c->m_80->m_18;
        if (k < 0 || k >= l->m_4)
            return;
        old = l->m_8[k];
        if (l->m_8[k] < 3.4028234663852886e+38f)
            g_10551cb8 = (float)sqrt(l->m_8[k]);
        else
            g_10551cb8 = -1.0f;
    } else {
        o = g_1054d33c->m_80;
        if (k < 0 || k >= o->m_4)
            return;
        g_10551cb8 = old = o->m_8[k];
    }
    if (DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_LODEDIT", h, ED_LodDlg, 0)) {
        if (g_1054d33c->m_7c != 0x12) {
            int ch;
            if (g_10551cb8 <= 0.0f) {
                for (i = 0; i < g_1022fca0; i++) {
                    s_ED_ent *e = g_1022fc9c[i].m_4;
                    if (e && k < (unsigned int)e->m_80->m_18->m_4)
                        e->m_80->m_18->m_8[k] = 3.4028234663852886e+38f;
                }
                ch = old < 3.4028234663852886e+38f;
            } else {
                float v = g_10551cb8 * g_10551cb8;
                for (i = 0; i < g_1022fca0; i++) {
                    s_ED_ent *e = g_1022fc9c[i].m_4;
                    if (e && k < (unsigned int)e->m_80->m_18->m_4)
                        e->m_80->m_18->m_8[k] = v;
                }
                ch = fabs(old - l->m_8[k]) > 0.01;
            }
            if (ch) {
                s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_cmd));
                c->m_c = 0x3c;
                c->m_0 = sizeof(s_ED_cmd);
                c->m_14 = k;
                c->m_18 = l->m_8[k];
                ED_CmdAdd(c);
            }
            g_1054d860[k] = l->m_8[k];
        } else {
            if (g_10551cb8 <= 0.0f)
                g_10551cb8 = -1.0f;
            g_1054d860[k] = g_10551cb8;
            o->m_8[k] = g_10551cb8;
        }
        SendMessageA(list, LB_DELETESTRING, k, 0);
        sprintf(buf, "%d: %2.2f", k, g_10551cb8);
        SendMessageA(list, LB_INSERTSTRING, k, (LPARAM)buf);
        SendMessageA(list, LB_SETCURSEL, k, 0);
    }
    INP_Clear(1);
}

float GAM_Trunc(float x);                           // 0x10023d50
class c_GUI_canvasC {
public:
    int ClipLine(int *px0, int *py0, int *px1, int *py1);
    int _00[6];
    int m_18;
    int m_1c;
};

// FUNCTION: GAME 0x10006100
int c_GUI_canvasC::ClipLine(int *px0, int *py0, int *px1, int *py1)
{
    int x0 = *px0;
    int y0 = *py0;
    int x1 = *px1;
    int y1 = *py1;
    for (;;) {
        unsigned char a = 0, b = 0;
        if (x0 < 0)
            a = 1;
        if (x0 >= m_18)
            a |= 2;
        if (y0 < 0)
            a |= 4;
        if (y0 >= m_1c)
            a |= 8;
        if (x1 < 0)
            b = 1;
        if (x1 >= m_18)
            b |= 2;
        if (y1 < 0)
            b |= 4;
        if (y1 >= m_1c)
            b |= 8;
        if (!(a | b))
            break;
        if (a & b)
            return 0;
        if (a & 0xf) {
            if (a & 1) {
                y0 = y1 + (int)GAM_Trunc((float)(y0 - y1) / (x0 - x1) * -x1);
                x0 = 0;
                continue;
            }
            if (a & 4) {
                x0 = x1 + (int)GAM_Trunc((float)(x0 - x1) / (y0 - y1) * -y1);
                y0 = 0;
                continue;
            }
            if (a & 2) {
                y0 = y1 + (int)GAM_Trunc((float)(y0 - y1) / (x0 - x1) * (m_18 - x1));
                x0 = m_18 - 1;
                continue;
            }
            if (a & 8) {
                x0 = x1 + (int)GAM_Trunc((float)(x0 - x1) / (y0 - y1) * (m_1c - y1));
                y0 = m_1c - 1;
                continue;
            }
        }
        if (b & 1) {
            y1 = y0 + (int)GAM_Trunc((float)(y1 - y0) / (x1 - x0) * -x0);
            x1 = 0;
            continue;
        }
        if (b & 4) {
            x1 = x0 + (int)GAM_Trunc((float)(x1 - x0) / (y1 - y0) * -y0);
            y1 = 0;
            continue;
        }
        if (b & 2) {
            y1 = y0 + (int)GAM_Trunc((float)(y1 - y0) / (x1 - x0) * (m_18 - x0));
            x1 = m_18 - 1;
            continue;
        }
        if (b & 8) {
            x1 = x0 + (int)GAM_Trunc((float)(x1 - x0) / (y1 - y0) * (m_1c - y0));
            y1 = m_1c - 1;
            continue;
        }
    }
    *px0 = x0;
    *py0 = y0;
    *px1 = x1;
    *py1 = y1;
    return 1;
}

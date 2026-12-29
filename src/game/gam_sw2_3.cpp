// Swarm part 2/3: node positions, addon archives, text and tree files.
#include <windows.h>
#include <commctrl.h>
#include <ctype.h>
#include <io.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_NOD;
class c_POS;
class c_Matrix;
struct s_BF_FindFile { int m[4]; };
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
__declspec(dllimport) void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *n);
__declspec(dllimport) char *BF_FindFirstFile(char *name, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) unsigned long BF_LoadBF(char *name, unsigned long f);
__declspec(dllimport) unsigned long BF_UnloadBF(char *name);
__declspec(dllimport) void COM_TXT_CutFilename(char *s);
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *s, char *dir);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *s, unsigned short *d);

extern HANDLE g_1077774c;

#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();
class c_GAM_drvN {
public:
    VT10(0) VT10(1) VT10(2) VT10(3) VT10(4) VT10(5) VT10(6) VT10(7) VT10(8) VT10(9)
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void FreeTex(int id);                   // +0x19c
};
extern c_GAM_drvN *g_1077748c;

struct s_GAM_queued { int m_0; int m_4; int _08[6]; s_GAM_queued *m_20; };
extern unsigned int g_10224db4;
extern void *g_10224dbc;
extern int g_10224dac;
extern int g_10224ff4;
extern int g_1022457c;
extern void **g_10224588;
extern void *g_10224dcc;
extern void *g_10224580;
extern s_GAM_queued *g_10224584;

// FUNCTION: GAME 0x100366b0
int GAM_QueueFree()
{
    if (0 == (g_10224db4 & 1))
        return 0;
    if (g_10224dbc) {
        HeapFree(g_1077774c, 0, g_10224dbc);
        g_10224dbc = 0;
    }
    for (int i = g_10224dac; i != g_10224ff4; i = (i + 1) % g_1022457c) {
        if (g_10224588[i]) {
            HeapFree(g_1077774c, 0, g_10224588[i]);
            g_10224588[i] = 0;
        }
    }
    if (g_10224588) {
        HeapFree(g_1077774c, 0, g_10224588);
        g_10224588 = 0;
    }
    if (g_10224dcc) {
        HeapFree(g_1077774c, 0, g_10224dcc);
        g_10224dcc = 0;
    }
    if (g_10224580) {
        HeapFree(g_1077774c, 0, g_10224580);
        g_10224580 = 0;
    }
    while (g_10224584) {
        s_GAM_queued *q = g_10224584;
        g_10224584 = q->m_20;
        g_1077748c->FreeTex(q->m_4);
        if (q)
            HeapFree(g_1077774c, 0, q);
    }
    return 0;
}

struct s_GAM_addon { unsigned short *m_0; char *m_4; char *m_8; };
class c_GAM_addons {
public:
    void Add(char *dir, char *name, char *ver);     // 0x10036c00
    void Select(unsigned int i);                    // 0x10036d70
    unsigned int m_0;
    s_GAM_addon *m_4;
    unsigned int m_8;
};

// FUNCTION: GAME 0x10036c00
void c_GAM_addons::Add(char *dir, char *name, char *ver)
{
    s_GAM_addon *p = (s_GAM_addon *)HeapAlloc(g_1077774c, 0, (m_0 + 1) * sizeof(s_GAM_addon));
    if (m_0) {
        memcpy(p, m_4, m_0 * sizeof(s_GAM_addon));
        if (m_4) {
            HeapFree(g_1077774c, 0, m_4);
            m_4 = 0;
        }
    }
    m_4 = p;
    s_GAM_addon *e = &p[m_0++];
    if (dir) {
        e->m_4 = (char *)HeapAlloc(g_1077774c, 0, strlen(dir) + 1);
        strcpy(e->m_4, dir);
        COM_TXT_CutFilename(e->m_4);
        COM_TXT_ReleativeToDir(e->m_4, "addons\\");
        COM_TXT_ConvertToSmallCaseString(e->m_4);
    } else
        e->m_4 = 0;
    e->m_0 = (unsigned short *)HeapAlloc(g_1077774c, 0, strlen(name) * 2 + 2);
    UNI_AnsiToUni(name, e->m_0);
    if (ver) {
        e->m_8 = (char *)HeapAlloc(g_1077774c, 0, strlen(ver) + 1);
        strcpy(e->m_8, ver);
    } else
        e->m_8 = 0;
}

inline void GAM_AddonUnload(s_GAM_addon *a)
{
    s_BF_FindFile ff;
    char s[0x104];
    if (!a->m_4)
        return;
    sprintf(s, "addons\\%s\\*.cbf", a->m_4);
    for (char *f = BF_FindFirstFile(s, 0, &ff); f; f = BF_FindNextFile(&ff)) {
        unsigned long e = BF_UnloadBF(f);
        if (e)
            COM_message("BF_UnloadBF(%s) error %d", f, e);
    }
}
inline void GAM_AddonLoad(s_GAM_addon *a)
{
    s_BF_FindFile ff;
    char s[0x104];
    if (!a->m_4)
        return;
    sprintf(s, "addons\\%s\\*.cbf", a->m_4);
    for (char *f = BF_FindFirstFile(s, 0, &ff); f; f = BF_FindNextFile(&ff)) {
        unsigned long e = BF_LoadBF(f, 2);
        if (e)
            COM_message("BF_LoadBF(%s) error %d", f, e);
    }
}
extern char g_10225414[];

// FUNCTION: GAME 0x10036d70
void c_GAM_addons::Select(unsigned int i)
{
    if (i < m_0) {
        GAM_AddonUnload(&m_4[m_8]);
        m_8 = i;
        if (m_4[i].m_4)
            strcpy(g_10225414, m_4[i].m_4);
        else
            g_10225414[0] = 0;
        GAM_AddonLoad(&m_4[m_8]);
    }
}

extern int g_1022c8e8;
extern int g_1022fbfc;

// FUNCTION: GAME 0x10037570
void GAM_ScanDir(char *dir, char *mask, void (*cb)(char *dir, _finddata_t *f))
{
    char sub[0x100];
    char s[0x100];
    _finddata_t fd;
    long h;
    sprintf(s, "%s\\%s", dir, "*.*");
    h = _findfirst(s, &fd);
    if (h == -1)
        return;
    do {
        if (fd.name[0] != '.') {
            if (0 != (fd.attrib & _A_SUBDIR)) {
                sprintf(sub, "%s\\%s", dir, fd.name);
                GAM_ScanDir(sub, mask, cb);
            } else {
                g_1022c8e8 = strlen(fd.name) - 1;
                g_1022fbfc = strlen(mask) - 1;
                while (g_1022c8e8 >= 0 && g_1022fbfc >= 0) {
                    if (fd.name[g_1022c8e8] == '.')
                        break;
                    if (mask[g_1022fbfc] == '.')
                        break;
                    if (toupper(fd.name[g_1022c8e8]) != toupper(mask[g_1022fbfc]))
                        break;
                    g_1022c8e8--;
                    g_1022fbfc--;
                }
                if (toupper(fd.name[g_1022c8e8]) == toupper(mask[g_1022fbfc]))
                    cb(dir, &fd);
            }
        }
    } while (_findnext(h, &fd) != -1);
    _findclose(h);
}

struct s_GAM_mat3 { float m[4][4]; };
struct s_GAM_xf { float m_0, m_4, m_8, m_c, m_10, m_14, m_18, m_1c, m_20; };
class c_GAM_posN {
public:
    void SetParent(c_GAM_posN *p);                  // 0x10042600
    void Remove(unsigned int *kid);                 // 0x10042730
    int IsChanged();                                // 0x100332c0
    void GetWorld(s_GAM_mat3 *m);                   // 0x10032ee0
    s_GAM_mat3 World()
    {
        s_GAM_mat3 r;
        GetWorld(&r);
        return r;
    }
    void Release(unsigned int *kid)
    {
        if (kid) {
            unsigned int i;
            for (i = 0; i < m_4; i++)
                if (m_8[i] == kid)
                    break;
            m_4--;
            m_8[i] = m_8[m_4];
        }
        if (--m_60 == 0) {
            if (m_0)
                m_0->Remove(&m_64);
            if (m_8) {
                HeapFree(g_1077774c, 0, m_8);
                m_8 = NULL;
            }
            if (m_68) {
                HeapFree(g_1077774c, 0, m_68);
                m_68 = NULL;
            }
            if (m_5c) {
                HeapFree(g_1077774c, 0, m_5c);
                m_5c = NULL;
            }
            if (this)
                HeapFree(g_1077774c, 0, this);
        }
    }
    void AddKid(unsigned int *kid)
    {
        if (kid) {
            unsigned int n = m_4;
            m_4 = n + 1;
            unsigned int **p = (unsigned int **)HeapAlloc(g_1077774c, 0, m_4 * 4);
            if (m_8) {
                memcpy(p, m_8, n * 4);
                if (m_8) {
                    HeapFree(g_1077774c, 0, m_8);
                    m_8 = NULL;
                }
            }
            m_8 = p;
            p[n] = kid;
        }
        m_60++;
    }
    c_GAM_posN *m_0;
    unsigned int m_4;
    unsigned int **m_8;
    s_GAM_mat3 m_c;
    int _4c[4];
    s_GAM_xf *m_5c;
    int m_60;
    unsigned int m_64;
    s_GAM_mat3 *m_68;
};

// FUNCTION: GAME 0x10042600
void c_GAM_posN::SetParent(c_GAM_posN *p)
{
    if (m_0)
        m_0->Release(&m_64);
    m_0 = p;
    if (p)
        p->AddKid(&m_64);
}

struct s_NOD {
    s_NOD *m_0;
    c_GAM_posN *m_4;
    int _08[0x14];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
};
struct s_ED_slot3 {
    void Free(int a, int b, int c);                 // 0x1003ba50
    int _00[2];
    s_NOD *m_8;
};
struct s_ED_scn { char *m_0; s_NOD *m_4; };
struct s_ED_sel3 { int m_0; s_NOD *m_4; };
struct s_ED_txt { void *m_0; int _04[10]; };
extern unsigned int g_106a2cb0;
extern s_ED_txt g_106a2cd8[];

class c_ED_list3 {
public:
    void Release();                                 // 0x1004b030
    int m_0;
    s_ED_scn *m_4;
    unsigned int m_8;
    unsigned int m_c;
    unsigned int m_10;
    int m_14;
    int m_18;
    int _1c;
    s_NOD *m_20;
    s_ED_slot3 **m_24;
    unsigned int m_28;
    s_ED_sel3 *m_2c;
    unsigned int m_30;
};

inline void ED_TxtFree()
{
    for (unsigned int i = 0; i < g_106a2cb0; i++)
        if (g_106a2cd8[i].m_0) {
            HeapFree(g_1077774c, 0, g_106a2cd8[i].m_0);
            g_106a2cd8[i].m_0 = 0;
        }
    g_106a2cb0 = 0;
}
inline void ED_PosDetach(c_GAM_posN *p)
{
    if (p->m_0) {
        p->m_0->Release(&p->m_64);
    }
    p->m_0 = 0;
}

// FUNCTION: GAME 0x1004b030
void c_ED_list3::Release()
{
    unsigned int i;
    ED_TxtFree();
    for (i = 0; i < m_28; i++) {
        if (m_24[i] && m_24[i]->m_8 && m_24[i]->m_8->m_0 != m_20) {
            BES_NOD_SetParent(m_24[i]->m_8, m_20);
            ED_PosDetach(m_24[i]->m_8->m_4);
        }
    }
    for (i = 0; i < m_28; i++)
        if (m_24[i])
            m_24[i]->Free(0x63, 0, 0);
    if (m_24) {
        HeapFree(g_1077774c, 0, m_24);
        m_24 = 0;
    }
    m_28 = 0;
    m_0 = 0;
    for (i = 0; i < m_c; i++) {
        s_ED_scn *s = &m_4[i];
        if (s->m_4) {
            if (s->m_0) {
                HeapFree(g_1077774c, 0, s->m_0);
                s->m_0 = 0;
            }
            XBES_Remove_Scene(s->m_4);
            BES_ReleaseNOD(s->m_4);
            s->m_0 = 0;
            s->m_4 = 0;
        }
    }
    if (m_4) {
        HeapFree(g_1077774c, 0, m_4);
        m_4 = 0;
    }
    m_c = 0;
    m_8 = 0;
    if (m_2c) {
        HeapFree(g_1077774c, 0, m_2c);
        m_2c = 0;
    }
    m_30 = 0;
    m_14 = 0;
    m_18 = 0;
    m_10 = 0;
    if (m_20) {
        if (m_20->m_68)
            LG(1, "c_ED_ent_list::Release: this->root_nod->children!=0");
        BES_ReleaseNOD(m_20);
        m_20 = 0;
    }
}

// FUNCTION: GAME 0x100523d0
unsigned int GAM_LogLineKind(char *s)
{
    char t[100];
    int i = 0;
    int n;
    unsigned int k;
    while (s[i] && s[i] != ':')
        i++;
    if (!s[i])
        return 0;
    i++;
    while (s[i] && (s[i] == ' ' || s[i] == '\t'))
        i++;
    if (!s[i])
        return 0;
    n = 0;
    while (s[i] && s[i] != ' ' && s[i] != '\t' && s[i] != ':' && n < 100) {
        char c = s[i];
        i++;
        t[n++] = c;
    }
    if (!s[i])
        return 0;
    if (n >= 100)
        return 0;
    t[n] = 0;
    if (!strcmp(t, "Info"))
        k = 1;
    else if (!strcmp(t, "WARNING"))
        k = 2;
    else if (!strcmp(t, "ERROR"))
        k = 4;
    else
        return 0;
    while (s[i] && (s[i] == ' ' || s[i] == '\t'))
        i++;
    if (!s[i])
        return 0;
    return s[i] == ':' ? k : 0;
}

struct s_GAM_tree { char *m_0; int m_4; s_GAM_tree *m_8; s_GAM_tree *m_c; };

inline s_GAM_tree *GAM_TreeTake(s_GAM_tree *t)
{
    s_GAM_tree *k = t->m_c;
    if (t->m_0) {
        HeapFree(g_1077774c, 0, t->m_0);
        t->m_0 = 0;
    }
    HeapFree(g_1077774c, 0, t);
    return k;
}

static __forceinline int TreeCmp(s_GAM_tree *t, s_GAM_tree *b)
{
    if (t->m_4 == b->m_4)
        return stricmp(t->m_0, b->m_0);
    if (t->m_4 == 1)
        return -1;
    return 1;
}

// FUNCTION: GAME 0x10054000
s_GAM_tree *GAM_TreeMerge(s_GAM_tree *a, s_GAM_tree *b)
{
    if (!a)
        return b;
    if (!b)
        return a;
    if (b->m_8)
        a = GAM_TreeMerge(a, b->m_8);
    s_GAM_tree *prev;
    if (a) {
        s_GAM_tree *t = a;
        prev = 0;
        do {
            if (t->m_4 != b->m_4) {
                if (t->m_4 != 1)
                    break;
            } else if (stricmp(t->m_0, b->m_0) > 0)
                break;
            prev = t;
            t = t->m_8;
        } while (t);
    } else
        prev = 0;
    if (!prev) {
        if (TreeCmp(a, b) == 0) {
            s_GAM_tree *k = GAM_TreeTake(b);
            a->m_c = GAM_TreeMerge(a->m_c, k);
            return a;
        }
        if (a)
            b->m_8 = a;
        return b;
    }
    {
        if (TreeCmp(prev, b) == 0) {
            s_GAM_tree *k = GAM_TreeTake(b);
            prev->m_c = GAM_TreeMerge(prev->m_c, k);
            return a;
        }
    }
    b->m_8 = prev->m_8;
    prev->m_8 = b;
    return a;
}

// STUB: GAME 0x10054380 read loop block order, early return and spilled char
HTREEITEM GAM_TreeOpenPath(HWND w, char *name)
{
    char line[0x400];
    char s[0x100];
    TV_ITEMA it;
    int n;
    int c;
    HTREEITEM h = (HTREEITEM)SendMessageA(w, TVM_GETNEXTITEM, TVGN_ROOT, 0);
    FILE *f = fopen(name, "rt");
    if (!f)
        return 0;
    while (1) {
        n = 0;
        while (n < 0x400) {
            c = fgetc(f);
            if (c == -1 || c == '\\')
                break;
            if (c == '\r' || c == '\n')
                continue;
            line[n] = c;
            n++;
        }
        if (n == 0x400) {
            fclose(f);
            return 0;
        }
        line[n] = 0;
        while (1) {
            it.hItem = h;
            it.mask = TVIF_TEXT;
            it.pszText = s;
            it.cchTextMax = 0xff;
            SendMessageA(w, TVM_GETITEMA, 0, (LPARAM)&it);
            if (!stricmp(s, line))
                break;
            h = (HTREEITEM)SendMessageA(w, TVM_GETNEXTITEM, TVGN_NEXT, (LPARAM)h);
            if (!h) {
                fclose(f);
                return 0;
            }
        }
        if (c == '\\') {
            h = (HTREEITEM)SendMessageA(w, TVM_GETNEXTITEM, TVGN_CHILD, (LPARAM)h);
            continue;
        }
        break;
    }
    SendMessageA(w, TVM_SELECTITEM, TVGN_CARET, (LPARAM)h);
    fclose(f);
    return h;
}

struct s_GAM_openNode { char *m_0; s_GAM_openNode *m_4; s_GAM_openNode *m_8; };
extern TV_ITEMA g_10393760;
extern char g_10252eb4[];

// FUNCTION: GAME 0x100560e0
s_GAM_openNode *GAM_TreeOpened(HWND w, HTREEITEM h)
{
    s_GAM_openNode *first = 0;
    g_10393760.mask = TVIF_TEXT | TVIF_STATE;
    g_10393760.pszText = g_10252eb4;
    g_10393760.cchTextMax = 0xff;
    while (h) {
        g_10393760.hItem = h;
        SendMessageA(w, TVM_GETITEMA, 0, (LPARAM)&g_10393760);
        if (0 != (g_10393760.state & TVIS_EXPANDED)) {
            s_GAM_openNode *n = (s_GAM_openNode *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_openNode));
            n->m_0 = (char *)HeapAlloc(g_1077774c, 0, strlen(g_10252eb4) + 1);
            strcpy(n->m_0, g_10252eb4);
            n->m_4 = 0;
            if (!first)
                first = n;
            else {
                s_GAM_openNode *p = first;
                while (p->m_4)
                    p = p->m_4;
                p->m_4 = n;
            }
            n->m_8 = GAM_TreeOpened(w, (HTREEITEM)SendMessageA(w, TVM_GETNEXTITEM, TVGN_CHILD, (LPARAM)h));
        }
        h = (HTREEITEM)SendMessageA(w, TVM_GETNEXTITEM, TVGN_NEXT, (LPARAM)h);
    }
    return first;
}

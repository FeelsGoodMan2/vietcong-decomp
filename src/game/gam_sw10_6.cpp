// Editor: unique entity names, new entity, texture list dialog, track list proc; add-on scan.
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
struct s_BF_FindFile { int _00[4]; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) char *BF_FindFirstFile(char *name, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) unsigned long BF_LoadBF(char *name, unsigned long f);
__declspec(dllimport) unsigned long BF_UnloadBF(char *name);
__declspec(dllimport) void *INI_read_file(const char *file, char *sec, const char *type, int *ok, int a);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void COM_EXPC_SetGnetVersion(unsigned long v);

extern HANDLE g_1077774c;

struct s_ED_mat { float m[16]; };
class c_ED_node {
public:
    void GetWorld(s_ED_mat *m);                     // 0x10032ee0
    s_ED_mat *World()
    {
        s_ED_mat w;
        GetWorld(&w);
        return &m_c;
    }
    int _00[3];
    s_ED_mat m_c;
};
struct s_NOD {
    int m_0;
    c_ED_node *m_4;
    char m_8[0x74];
    int m_7c;
};
struct s_ED_slot {
    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
    int Load(unsigned int id, int a, char *name, int b); // 0x10043bf0
    int _00[2];
    s_NOD *m_8;
};
struct s_ED_sel { int m_0; int m_4; };
class c_ED_ent_list {
public:
    unsigned int AddSlot(unsigned int idx);         // 0x1004a860
    void Detach(s_NOD *n);                          // 0x10047890
    void LinkTo(int id);                            // 0x100464a0
    void Remove(s_ED_sel *s);                       // 0x1004aea0
    void Add(s_ED_sel *s);                          // 0x1004ac10
    void UniqueName(unsigned int id, int a);        // 0x10044710
    int _00[9];
    s_ED_slot **m_24;
    unsigned int m_28;
    s_ED_sel *m_2c;
    unsigned int m_30;
};
extern c_ED_ent_list g_1022fc70;
extern int g_106a529c[];
extern int g_1054dac4;
extern int g_101fc400;

// FUNCTION: GAME 0x10044710
void c_ED_ent_list::UniqueName(unsigned int id, int a)
{
    char base[256];
    char other[256];
    int num;
    char *name = m_24[id]->m_8->m_8;
    int i = strlen(name) - 1;
    while (i > 0 && isdigit(name[i]))
        i--;
    strcpy(base, name);
    if (i > 0 && name[i] == '#') {
        base[i] = 0;
        atoi(name + i + 1);
    }
    int found = 0;
    int cnt = 0;
    for (unsigned int k = 0; k < m_28; k++) {
        if (m_24[k] && k != id && cnt < 5000) {
            char *nm = m_24[k]->m_8->m_8;
            int n = strlen(nm) - 1;
            while (n > 0 && isdigit(nm[n]))
                n--;
            strcpy(other, nm);
            if (n > 0 && nm[n] == '#') {
                other[n] = 0;
                num = atoi(nm + n + 1);
            } else
                num = -1;
            if (!strcmp(other, base)) {
                if (num < 0)
                    num = 0;
                int j;
                for (j = cnt; j > 0 && g_106a529c[j - 1] > num; j--)
                    g_106a529c[j] = g_106a529c[j - 1];
                g_106a529c[j] = num;
                cnt++;
            }
            if (!strcmp(m_24[k]->m_8->m_8, m_24[id]->m_8->m_8))
                found = 1;
        }
    }
    if (found) {
        if (strlen(base) > 0x3f)
            COM_message("ERROR: memory buffer for entity name overflow,\n       cannot create unigue name for entity:\n       '%s'", m_24[id]->m_8->m_8);
        strcat(base, "#");
        int j;
        for (j = 1; j < cnt; j++)
            if (g_106a529c[j - 1] + 1 < g_106a529c[j]) {
                num = g_106a529c[j - 1] + 1;
                break;
            }
        if (j == cnt)
            num = g_106a529c[cnt - 1] + 1;
        sprintf(other, "%d", num);
        if (strlen(other) + strlen(base) > 0x3f)
            COM_message("ERROR: memory buffer for entity name overflow,\n       cannot create unigue name for entity:\n       '%s'", m_24[id]->m_8->m_8);
        strcat(base, other);
        strcpy(m_24[id]->m_8->m_8, base);
    }
}

void ED_PlaceNew(s_ED_slot *s);                     // 0x1004dc60

inline c_Vector3 ED_MatPos(s_ED_mat *m)
{
    if (!m)
        return c_Vector3(0.0f, 0.0f, 0.0f);
    float f = 1.0f / m->m[15];
    return c_Vector3(m->m[12] * f, m->m[13] * f, m->m[14] * f);
}
inline void ED_ClearSel()
{
    while (g_1022fc70.m_30 > 0) {
        s_ED_sel t = g_1022fc70.m_2c[0];
        g_1022fc70.Remove(&t);
    }
    g_101fc400 = 1;
}
inline void ED_SelectOnly(int id)
{
    s_ED_sel s;
    s.m_0 = id;
    s.m_4 = 0;
    ED_ClearSel();
    g_1022fc70.Add(&s);
    g_101fc400 = 1;
}

// STUB: GAME 0x1005c8c0 stack slots of the two selection temporaries swapped
int ED_NewEntity(int type, unsigned int idx, int b)
{
    if (type == 0xf)
        for (unsigned int i = 1; i < g_1022fc70.m_28; i++)
            if (g_1022fc70.m_24[i] && g_1022fc70.m_24[i]->m_8 && g_1022fc70.m_24[i]->m_8->m_7c == 0x106) {
                COM_message("ERROR: Northstar already in scene.");
                return 0;
            }
    unsigned int id = g_1022fc70.AddSlot(idx);
    s_ED_slot *s = g_1022fc70.m_24[id];
    if (!s->Load(id, type, 0, b)) {
        if (g_1022fc70.m_24[id]->m_8)
            g_1022fc70.Detach(g_1022fc70.m_24[id]->m_8);
        g_1022fc70.m_24[id]->Prop(0x63, 0, 0);
        g_1022fc70.m_24[id] = 0;
        return 0;
    }
    if (!g_1054dac4) {
        switch (type) {
        default:
            ED_PlaceNew(s);
            ED_SelectOnly(id);
            g_1022fc70.UniqueName(id, 1);
            break;
        case 7: {
            c_Vector3 sum(0.0f, 0.0f, 0.0f);
            float n = 0.0f;
            for (unsigned int i = 0; i < g_1022fc70.m_30; i++) {
                if (!g_1022fc70.m_2c[i].m_4) {
                    c_Vector3 p = ED_MatPos(g_1022fc70.m_24[g_1022fc70.m_2c[i].m_0]->m_8->m_4->World());
                    sum.x += p.x;
                    sum.y += p.y;
                    sum.z += p.z;
                    n += 1.0f;
                }
            }
            sum.x /= n;
            sum.y /= n;
            sum.z /= n;
            s->Prop(0xb, 0, &sum);
            g_1022fc70.LinkTo(id);
            ED_SelectOnly(id);
            g_1022fc70.UniqueName(id, 1);
            break;
        }
        case 9:
            break;
        }
    }
    return id;
}

struct s_ED_texLst { s_NOD *m_nod; int m_4; s_ED_texLst *m_next; };
extern s_ED_texLst *g_106abba0;
s_ED_texLst *GAM_CollectNods13(s_NOD *n);           // 0x100399b0

inline void ED_TexFree()
{
    while (g_106abba0) {
        s_ED_texLst *p = g_106abba0;
        g_106abba0 = g_106abba0->m_next;
        if (p)
            HeapFree(g_1077774c, 0, p);
    }
}
inline void ED_TexMark(HWND h)
{
    char s[100];
    int n = SendDlgItemMessageA(h, 0x4c3, LB_GETSELCOUNT, 0, 0);
    int *buf = (int *)HeapAlloc(g_1077774c, 0, n * sizeof(int));
    if (buf) {
        SendDlgItemMessageA(h, 0x4c3, LB_GETSELITEMS, n, (LPARAM)buf);
        for (int i = n - 1; i >= 0; i--) {
            SendDlgItemMessageA(h, 0x4c3, LB_GETTEXT, buf[i], (LPARAM)s);
            for (s_ED_texLst *l = g_106abba0; l; l = l->m_next)
                if (!strcmp(s, l->m_nod->m_8)) {
                    l->m_4 = 1;
                    break;
                }
        }
        HeapFree(g_1077774c, 0, buf);
    }
}

// STUB: GAME 0x10039a40 register save order and shared epilogue differ
BOOL CALLBACK ED_TexListProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 5:
            ED_TexFree();
            EndDialog(h, 0);
            break;
        case 3:
            ED_TexMark(h);
            EndDialog(h, 2);
            break;
        case 0x4c2:
            ED_TexMark(h);
            EndDialog(h, 1);
            break;
        case 0x4c3:
            break;
        default:
            return 0;
        }
        break;
    case WM_INITDIALOG:
        SendDlgItemMessageA(h, 0x4c3, LB_RESETCONTENT, 0, 0);
        ED_TexFree();
        g_106abba0 = GAM_CollectNods13(0);
        for (s_ED_texLst *l = g_106abba0; l; l = l->m_next)
            SendDlgItemMessageA(h, 0x4c3, LB_ADDSTRING, 0, (LPARAM)l->m_nod->m_8);
        break;
    }
    return 0;
}

struct s_GAM_par20 {
    s_GAM_par20();                                  // 0x100256e0
    int _00[8];
};
struct s_GAM_mtl30 { int m_0[4]; s_GAM_par20 m_10; };
struct s_GAM_key5 { int m_t; c_Vector3 m_04; float m_10; };
struct s_ED_deltaList;
class c_ED_tracks {
public:
    int Func_10025290(s_ED_deltaList *l);           // 0x10025290
    int Sample(int t, s_GAM_mtl30 *out);            // 0x10026a50
    int SampleKey(int t, s_GAM_mtl30 *out, s_GAM_key5 *k); // 0x10026b40
    void SetB(s_GAM_mtl30 *m, unsigned int fl);     // 0x10025ec0
    int SetK(const s_GAM_key5 *p, int mask);        // 0x10026020
    int _00[0x4c];
    int m_130;
    int _134[0x15];
    int m_188;
    int _18c[4];
    float m_19c;
    int _1a0;
    int m_1a4;
};
extern float g_10224360;
int ED_TrackKey(HWND h, s_GAM_mtl30 *k, int *t);    // 0x1002bec0
void ED_TrackShow(s_GAM_mtl30 *k, int t);           // 0x1002c100

inline c_ED_tracks *ED_CurTrack(HWND h)
{
    int i = SendDlgItemMessageA(h, 0x493, LB_GETCARETINDEX, 0, 0);
    if (i == -1)
        return 0;
    int d = SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, i, 0);
    return d == -1 ? 0 : (c_ED_tracks *)d;
}
inline c_ED_tracks *ED_SelTrack(HWND h, unsigned int i)
{
    unsigned int n = SendDlgItemMessageA(h, 0x493, LB_GETSELCOUNT, 0, 0);
    if (n == -1 || i >= n)
        return 0;
    int *buf = (int *)HeapAlloc(g_1077774c, 0, n * sizeof(int));
    SendDlgItemMessageA(h, 0x493, LB_GETSELITEMS, n, (LPARAM)buf);
    int d = SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, buf[i], 0);
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    return (c_ED_tracks *)d;
}

// FUNCTION: GAME 0x1002dee0
LRESULT CALLBACK ED_TrackProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    WNDPROC *old = (WNDPROC *)GetWindowLongA(h, GWL_USERDATA);
    if (!old)
        return 0;
    switch (msg) {
    default:
        return CallWindowProcA(*old, h, msg, wp, lp);
    case 0x8010: {
        c_ED_tracks *t = ED_CurTrack(h);
        if (!t)
            return 0;
        int r = t->Func_10025290((s_ED_deltaList *)wp);
        if (r) {
            int time = SendDlgItemMessageA(h, 0x495, 0x8007, 0, 0);
            unsigned int cnt = SendDlgItemMessageA(h, 0x493, LB_GETSELCOUNT, 0, 0);
            for (unsigned int i = 0; i < cnt; i++) {
                c_ED_tracks *d = ED_SelTrack(h, i);
                if (d) {
                    d->m_130 = time;
                    s_GAM_mtl30 k;
                    s_GAM_key5 k5;
                    switch (d->m_1a4) {
                    case 2:
                        if (!d->SampleKey(time, &k, &k5)) {
                            d->SetB(&k, 0xf);
                            d->SetK(&k5, 0xf);
                        }
                        break;
                    case 1:
                        if (!d->Sample(time, &k))
                            d->SetB(&k, 0xf);
                        break;
                    }
                    if (cnt == 1)
                        g_10224360 = (float)(time - d->m_188) / d->m_19c;
                }
            }
            {
            s_GAM_mtl30 k;
            int x;
            int e = ED_TrackKey(h, &k, &x);
            if (e != -8 && e != 0x80000001)
                ED_TrackShow(&k, x);
            else
                ED_TrackShow(0, 0);
            }
        }
        return r;
    }
    case 0x800f:
        if (!ED_CurTrack(h))
            return 0;
        return 1;
    }
}

struct s_GAM_addon { unsigned short *m_0; char *m_4; char *m_8; };
class c_GAM_addons {
public:
    void Scan();
    void Add(char *dir, char *name, char *ver);     // 0x10036c00
    inline int Find(char *name);
    inline void Select(unsigned int i);
    unsigned int m_0;
    s_GAM_addon *m_4;
    unsigned int m_8;
};
extern char g_1021e8fc[];
extern char g_10225414[];
extern int g_1020da58;
extern int g_1020da5c;

inline int c_GAM_addons::Find(char *name)
{
    char s[0x104];
    strcpy(s, name);
    COM_TXT_ConvertToSmallCaseString(s);
    for (unsigned int i = 0; i < m_0; i++)
        if (COM_TXT_strings_same(m_4[i].m_4, s))
            return i;
    return 0;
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
inline void c_GAM_addons::Select(unsigned int i)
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

// FUNCTION: GAME 0x100367f0
void c_GAM_addons::Scan()
{
    s_BF_FindFile ff;
    int ok;
    Add(g_1021e8fc, "Vietcong", "g\\textures\\THUMB_VC.bmp");
    for (char *f = BF_FindFirstFile("addons\\*.ini", 1, &ff); f; f = BF_FindNextFile(&ff)) {
        char *t = (char *)INI_read_file(f, "ADDON_NAME", "s", &ok, 0);
        if (ok) {
            char s[0x104];
            strcpy(s, f);
            COM_TXT_CutFilenameExtension(s);
            strcat(s, ".bmp");
            Add(f, t, s);
            if (t)
                HeapFree(g_1077774c, 0, t);
        }
    }
    m_8 = 0;
    int i = Find(g_10225414);
    g_1020da58 = 0xc6;
    g_1020da5c = 0xa0;
    COM_EXPC_SetGnetVersion(0xc6);
    Select(i);
}

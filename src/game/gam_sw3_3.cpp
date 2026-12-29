// Editor dialogs and lists: sound selection, texture check, level entries, object replacement.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_PHS_do {
public:
    int _00[5];
    c_PHS_do *m_14, *m_18;
};
class c_SPO_Walker;
struct c_PHS_dynamo { int _00[0x5b]; };
struct st_img_imageinfo { int _00[7]; unsigned int m_1c; int _20; };
struct s_BF_FindFile { int _00[4]; };
struct s_SNDS_ImportSound {
    int m_0;
    int _04;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    int m_18;
    int _1c[3];
    float m_28;
    int m_2c;
    int _30[10];
    char *m_58;
};
struct s_SNDS_ImportMSound { int m_0; int _04[5]; int m_18; int _1c[2]; int m_24; int m_28; int m_2c; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int IMG_GetImageInfo(char *name, st_img_imageinfo *i);
__declspec(dllimport) char *BF_FindFirstFile(char *name, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) int SNDS_ImportSoundDatabase(s_SNDS_ImportSound *s, unsigned long n, s_SNDS_ImportMSound *m, unsigned long mn, char *name, unsigned long fl);
__declspec(dllimport) void PHS_SetObjectParent(c_PHS_do *o, c_PHS_do *p);
__declspec(dllimport) c_PHS_do *PHS_GetObjectParent(c_PHS_do *o);
__declspec(dllimport) int PHS_GetObjectChildren(c_PHS_do *o, c_PHS_do **l, unsigned long *n);
__declspec(dllimport) void PHS_GetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void PHS_SetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void SPO_WALKER_Release(c_SPO_Walker *w);

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

struct s_ED_walk {

    int _00[4];
    s_ED_walk *m_10;
};
struct s_ED_link {

    int _00;
    s_ED_link *m_4;
};
struct s_ED_vis { int _00[7]; };
struct s_ED_objD {
    int _00[10];
    s_ED_vis *m_28;
    int _2c[3];
    s_ED_walk *m_38;
    s_ED_link *m_3c;
    int _40;
    c_SPO_Walker *m_44;
};
struct s_ED_nod {
    int _00[0x1c];
    s_ED_nod *m_70;
    int _74[2];
    int m_7c;
    s_ED_objD *m_80;
    int _84;
    int *m_88;
    c_PHS_do *m_8c;
};
void ED_ReleaseNodObj(s_ED_nod *n);                 // 0x1008bda0
void ED_BuildNodObj(s_ED_nod *o, s_ED_nod *n, int keep, c_PHS_do *par); // 0x1008bc80
void GNET_NDO_Change(s_ED_nod *o, s_ED_nod *n);     // 0x101609f0


inline void ED_MoveObjData(s_ED_nod *a, s_ED_nod *b)
{
    if (a && b && a->m_7c == 1 && b->m_7c == 1) {
        s_ED_objD *d = a->m_80;
        s_ED_objD *e = b->m_80;
        if (d->m_28 && e->m_28)
            *e->m_28 = *d->m_28;
        while (e->m_3c) {
            s_ED_link *n = e->m_3c->m_4;
            GFREE(e->m_3c);
            e->m_3c = n;
        }
        e->m_3c = d->m_3c;
        d->m_3c = 0;
        while (e->m_38) {
            s_ED_walk *n = e->m_38->m_10;
            GFREE(e->m_38);
            e->m_38 = n;
        }
        e->m_38 = d->m_38;
        d->m_38 = 0;
        if (e->m_44)
            SPO_WALKER_Release(e->m_44);
        if (d->m_44) {
            e->m_44 = d->m_44;
            d->m_44 = 0;
        } else
            e->m_44 = 0;
    }
}

static __forceinline void ED_ClearLinks(c_PHS_do **l)
{
    for (int i = 0; i < 2; i++)
        l[i] = 0;
}

// FUNCTION: GAME 0x1008be50
void ED_ReplaceNodObj(s_ED_nod *n, s_ED_nod *o, int keep)
{
    c_PHS_dynamo dyn;
    c_PHS_do *ch[10];
    unsigned long cnt;
    c_PHS_do *rl[2]; c_PHS_do *l[2];
    if (o == n->m_70)
        return;
    if (!n->m_70 || !o || !o->m_88)
        keep = 0;
    if (keep) {
        PHS_GetObjectKinetics(n->m_70->m_8c, &dyn);
        rl[0] = PHS_GetObjectParent(n->m_70->m_8c);
    }
    if (o) {
        ED_BuildNodObj(o, n, keep, rl[0]);
        if (keep) {
            cnt = 10;
            PHS_GetObjectChildren(n->m_70->m_8c, ch, &cnt);
            for (unsigned int i = 0; i < cnt; i++)
                PHS_SetObjectParent(ch[i], o->m_8c);
        }
    }
    GNET_NDO_Change(n->m_70, o);
    if (n)
        ED_MoveObjData(n->m_70, o);
    if (n->m_70) {
        if (n->m_70->m_8c) {
            l[0] = n->m_70->m_8c->m_14;
            l[1] = n->m_70->m_8c->m_18;
        }
        ED_ReleaseNodObj(n->m_70);
    } else
        ED_ClearLinks(l);
    n->m_70 = o;
    if (o && keep) {
        c_PHS_do *h = o->m_8c;
        if (h) {
            h->m_14 = l[0];
            h->m_18 = l[1];
        }
        PHS_SetObjectKinetics(n->m_70->m_8c, &dyn);
    }
}

struct s_ED_sndSrc {
    char *m_0;
    int m_4;
    float m_8;
    float m_c;
    int m_10;
    int m_14;
    int m_18;
    s_ED_sndSrc *m_1c;
};
struct s_ED_msndSrc { int m_0, m_4, m_8; s_ED_msndSrc *m_c; };
int GAM_Round(float x);                             // 0x10023d80
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180

// FUNCTION: GAME 0x10093c00
int ED_ImportSounds(s_ED_sndSrc *s, s_ED_msndSrc *m, char *name, unsigned long fl)
{
    s_SNDS_ImportMSound *ms = 0;
    unsigned int n = 0;
    s_ED_sndSrc *p;
    for (p = s; p; p = p->m_1c)
        n++;
    unsigned int mn = 0;
    s_ED_msndSrc *q;
    for (q = m; q; q = q->m_c)
        mn++;
    s_SNDS_ImportSound *is = (s_SNDS_ImportSound *)HeapAlloc(g_1077774c, 0, n * sizeof(s_SNDS_ImportSound));
    GAM_ZeroMem(is, n * sizeof(s_SNDS_ImportSound));
    if (mn) {
        ms = (s_SNDS_ImportMSound *)HeapAlloc(g_1077774c, 0, mn * sizeof(s_SNDS_ImportMSound));
        GAM_ZeroMem(ms, mn * sizeof(s_SNDS_ImportMSound));
    }
    for (unsigned int i = 0; i < n; i++) {
        is[i].m_58 = s->m_0;
        switch (s->m_14) {
        case 1:
            is[i].m_c |= 0x10;
            break;
        case 2:
            is[i].m_c |= 8;
            break;
        case 3:
            is[i].m_c |= 0x20;
            break;
        case 4:
            is[i].m_c |= 0x80;
            break;
        case 5:
            is[i].m_c |= 0x40;
            break;
        case 6:
            is[i].m_c |= 0x100;
            break;
        case 7:
            is[i].m_c |= 0x200;
            break;
        case 9:
            is[i].m_c |= 4;
            break;
        case 8:
            break;
        }
        if (s->m_18)
            is[i].m_c |= 1;
        is[i].m_10 = GAM_Round(s->m_c);
        is[i].m_14 = 500;
        is[i].m_2c = s->m_10;
        is[i].m_8 = GAM_Round(s->m_8);
        is[i].m_28 = 1.0f;
        is[i].m_0 = s->m_4;
        is[i].m_18 = 10;
        s = s->m_1c;
    }
    if (mn) {
        q = m;
        for (unsigned int j = 0; j < mn; j++) {
            ms[j].m_2c = q->m_0;
            ms[j].m_24 = q->m_4;
            ms[j].m_28 = q->m_8;
            ms[j].m_18 = 10;
            ms[j].m_0 = 1;
            q = q->m_c;
        }
    }
    return SNDS_ImportSoundDatabase(is, n, ms, mn, name, fl);
}

struct s_ED_sndSel { char *m_0; int m_4; };
struct s_ED_sndIt { int m_0; int m_4; s_ED_sndIt *m_8; };
extern s_ED_sndSel *g_10393990;
extern s_ED_sndIt *g_1054ee5c;
extern char g_10252fb4[];
extern HWND g_1022c8e4;
void GAM_SndList_Add(char *dir, struct _finddata_t *fd); // 0x10093de0
void GAM_10037570(char *dir, char *mask, void (*cb)(char *, struct _finddata_t *)); // 0x10037570

static __forceinline void EdCmd(HWND h, WPARAM wp)
{
    switch (LOWORD(wp)) {
    case 2:
        EndDialog(h, 0);
        return;
    case 1: {
        int i = SendDlgItemMessageA(h, 0x4dc, LB_GETCURSEL, 0, 0);
        if (i == -1) {
            COM_message("ERROR: No sound file selected.");
            return;
        }
        s_ED_sndIt *s;
        for (s = g_1054ee5c; s; s = s->m_8)
            if (s->m_0 == i)
                break;
        SendDlgItemMessageA(h, 0x4dc, LB_GETTEXT, i, (LPARAM)g_10393990->m_0);
        g_10393990->m_4 = s->m_4;
        EndDialog(h, 1);
        break;
    }
    }
}

// FUNCTION: GAME 0x10093eb0
BOOL CALLBACK ED_SndSelProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COMMAND:
        EdCmd(h, wp);
        break;
    case WM_INITDIALOG:
        g_10393990 = (s_ED_sndSel *)lp;
        strcpy(g_10252fb4, g_10393990->m_0);
        g_1022c8e4 = GetDlgItem(h, 0x4dc);
        g_1054ee5c = 0;
        GAM_10037570(g_10252fb4, "*.wav", GAM_SndList_Add);
        GAM_10037570(g_10252fb4, "*.ogg", GAM_SndList_Add);
        return 1;
    case WM_DESTROY:
        while (g_1054ee5c) {
            s_ED_sndIt *t = g_1054ee5c;
            g_1054ee5c = g_1054ee5c->m_8;
            if (t)
                HeapFree(g_1077774c, 0, t);
        }
        return 1;
    }
    return 0;
}

class c_GAM_drvD {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual int V22_(); // +0x58
};
extern c_GAM_drvD *g_1077748c;
struct s_ED_find { int _00[5]; char m_14[0x104]; };
extern HWND g_106ab764;
extern int g_106ab768;
extern HCURSOR g_1077928c;
extern int g_101fc3c8;
extern FILE *g_1054d99c;
extern int g_1054c338;
extern int g_106ab3a8;
extern int g_102536e0;
extern int g_1022ead8;

// FUNCTION: GAME 0x10096620
void ED_CheckTexture(char *dir, s_ED_find *fd)
{
    char buf[0x200];
    st_img_imageinfo inf;
    sprintf(buf, "%s\\%s", dir, fd->m_14);
    if (g_106ab764) {
        if (g_106ab768 != -1) {
            g_1077928c = LoadCursorA(0, IDC_WAIT);
            SetCursor(g_1077928c);
            g_101fc3c8 = g_106ab768;
            g_106ab768 = -1;
        }
        if (g_1077748c && g_1077748c->V22_() == 1)
            SendMessageA(g_106ab764, 0x401, 2, (LPARAM)buf);
    }
    if (!IMG_GetImageInfo(buf, &inf)) {
        fprintf(g_1054d99c, "ERROR in checking file: %s\n", buf);
        g_1054c338++;
        g_106ab3a8++;
        return;
    }
    if (inf.m_1c < 2) {
        fprintf(g_1054d99c, "%s\n", buf);
        g_102536e0++;
        g_106ab3a8++;
        return;
    }
    g_1022ead8++;
    g_106ab3a8++;
}

struct s_ED_level { int m_0; char *m_4; char *m_8; int m_c; };

// FUNCTION: GAME 0x10097ad0
s_ED_level *ED_NewLevel(char *name)
{
    s_ED_level *l = (s_ED_level *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_level));
    if (!l)
        return 0;
    l->m_0 = 0;
    l->m_4 = (char *)HeapAlloc(g_1077774c, 0, strlen(name) + 1);
    if (!l->m_4) {
        HeapFree(g_1077774c, 0, l);
        return 0;
    }
    strcpy(l->m_4, name);
    l->m_8 = (char *)HeapAlloc(g_1077774c, 0, strlen(l->m_4) + strlen("\\thumb.bmp") + 1);
    if (!l->m_8) {
        HeapFree(g_1077774c, 0, l);
        return 0;
    }
    strcpy(l->m_8, l->m_4);
    strcat(l->m_8, "\\thumb.bmp");
    l->m_c = 0;
    return l;
}

void ED_GetSceneName(char *name);                   // 0x1012a0c0
void ED_GetGameDir(char *name);                     // 0x1012a060

// FUNCTION: GAME 0x10097be0
void ED_SetLevelThis(s_ED_level *l)
{
    char name[0x104];
    char path[0x104];
    ED_GetSceneName(name);
    if (!name[0]) {
        COM_message("Level must be saved before you can edit it.");
        return;
    }
    ED_GetGameDir(path);
    strcat(path, "\\data\\");
    strcat(path, name);
    GFREE(l->m_4);
    GFREE(l->m_8);
    l->m_4 = (char *)HeapAlloc(g_1077774c, 0, strlen(path) + 1);
    strcpy(l->m_4, path);
    l->m_8 = (char *)HeapAlloc(g_1077774c, 0, strlen(l->m_4) + strlen("\\thumb.bmp") + 1);
    strcpy(l->m_8, l->m_4);
    strcat(l->m_8, "\\thumb.bmp");
}

// FUNCTION: GAME 0x1009a9c0
void ED_FreeOctName(char *dir, char *name, char *out, int maxLen)
{
    s_BF_FindFile ff;
    char mask[0x200];
    sprintf(mask, "%s\\data\\*.oct", dir);
    strcpy(out, name);
    for (;;) {
        char *s = BF_FindFirstFile(mask, 1, &ff);
        while (s) {
            int i;
            for (i = strlen(s) - 1; i >= 0; i--)
                if (s[i] == '\\')
                    break;
            if (i >= 0)
                s[i] = 0;
            for (i--; i >= 0; i--)
                if (s[i] == '\\')
                    break;
            if (!_stricmp(&s[i + 1], name))
                break;
            s = BF_FindNextFile(&ff);
        }
        if (!s)
            break;
        sprintf(out, "%s%d", 1);
    }
}

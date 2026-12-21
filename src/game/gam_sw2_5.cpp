// Swarm part 2/5: lightmap files, node parameters, scene chunks, animation stages.
#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_NOD;
struct s_BF_FindFile { int m[4]; };
struct _parsed_buffer_t;
class c_ske_stream;
__declspec(dllimport) void INP_Clear(int a);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void BES_NOD_LM_Delete(s_NOD *n, int a, unsigned long id, char *dir);
__declspec(dllimport) char *BF_FindFirstFile(char *name, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long m);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) FILE *fopen_safe(const char *name, const char *m);
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int s, unsigned int n, FILE *f);
__declspec(dllimport) int fclose_safe(FILE *f);
__declspec(dllimport) int COM_IFB_GetNumGroups(_parsed_buffer_t *p);
__declspec(dllimport) int COM_IFB_GetNthGroup(_parsed_buffer_t *p, int i, char *s, int n);
__declspec(dllimport) int COM_IFB_GetGroupNumKeys(_parsed_buffer_t *p, const char *g);
__declspec(dllimport) int COM_IFB_GetGroupNthKey(_parsed_buffer_t *p, const char *g, int i, char *s, int n);
__declspec(dllimport) s_NOD *COM_SPO_GetSPOSectorNOD(void *p);
__declspec(dllimport) void COM_WPOS_Set(unsigned long id, RECT *r, unsigned long f);
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);

extern HANDLE g_1077774c;

struct s_SPO_link { void *m_0; s_SPO_link *m_4; };
struct s_GAM_pair { int m_0, m_4; };
struct s_GAM_emit { int m_0; int _4; s_GAM_pair m_8; s_GAM_emit *m_10; int _14; };

#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();
class c_ED_drv5 {
public:
    VT10(0) VT10(1)
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    VT10(3) VT10(4) VT10(5) VT10(6) VT10(7) VT10(8)
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual int GetLightNum();                      // +0x184
    virtual void V98();
    virtual void V99();
    VT10(10)
    virtual void V110();
    virtual void V111();
    virtual void LightCalc(void *p, int a, int b, int c); // +0x1c0
    virtual void V113();
    virtual void V114();
    virtual void SetLMDir(char *s);                 // +0x1cc
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    VT10(12) VT10(13) VT10(14) VT10(15) VT10(16) VT10(17)
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void SetEmitType(void *n, int t);       // +0x2f4
    virtual void V190();
    virtual s_SPO_link *GetLinks(void *p);          // +0x2fc
    virtual void SetEmits(void *n, s_GAM_emit *e);  // +0x300
};
extern c_ED_drv5 *g_1077748c;

struct s_NOD {
    int _00[26];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    void *m_80;
};
struct s_ED_slot {
    void Free(int a, int b, int c);                 // 0x1003ba50
    int _00[2];
    s_NOD *m_8;
};
struct s_ED_sel { int m_0; s_NOD *m_4; };
class c_ED_entListS {
public:
    void Detach(s_NOD *n);                          // 0x10047890
};
extern c_ED_entListS g_1022fc70;
extern s_ED_slot **g_1022fc94;
extern unsigned int g_1022fc98;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern int g_1054dac4;
extern char g_106aa2d0[0x40];
extern float g_106aa31c;
extern int g_106aa320;

extern OPENFILENAMEA g_10226e70;

// FUNCTION: GAME 0x10060040
BOOL ED_AskStage(int a, char *name)
{
    memset(&g_10226e70, 0, sizeof(g_10226e70));
    g_10226e70.lStructSize = sizeof(g_10226e70);
    g_10226e70.hwndOwner = g_1077748c->GetWnd();
    g_10226e70.hInstance = g_1077748c->GetInst();
    g_10226e70.lpstrFilter = "Ptero-Engine-II Animation data (*.stg)\0*.stg\0";
    g_10226e70.lpstrCustomFilter = 0;
    g_10226e70.nMaxCustFilter = 0;
    g_10226e70.nFilterIndex = 1;
    g_10226e70.lpstrFile = name;
    g_10226e70.nMaxFile = 0x104;
    g_10226e70.lpstrFileTitle = 0;
    g_10226e70.nMaxFileTitle = 0;
    g_10226e70.lpstrInitialDir = "G\\Characters\\Anims";
    g_10226e70.Flags = 0x28100c;
    g_10226e70.nFileOffset = 0;
    g_10226e70.nFileExtension = 0;
    g_10226e70.lpstrDefExt = "stg";
    g_10226e70.lpstrTitle = "Add Stage";
    g_10226e70.lCustData = 0;
    BOOL r = GetOpenFileNameA(&g_10226e70);
    INP_Clear(1);
    return r;
}

struct s_ED_v3 { float x, y, z; };
extern int g_103957f0;
class c_ED_undoMove {
public:
    void Set(int kind, s_ED_v3 *v);                 // 0x10066b00
    void Flush();                                   // 0x10066480
    int m_0;
    s_ED_v3 m_4;
};

// FUNCTION: GAME 0x10066b00
void c_ED_undoMove::Set(int kind, s_ED_v3 *v)
{
    if (kind == m_0) {
        if (v) {
            if (kind != 5) {
                s_ED_v3 t = *v;
                m_4.x += t.x;
                m_4.y += t.y;
                m_4.z += t.z;
            } else {
                m_4.x *= v->x;
                m_4.y *= v->y;
                m_4.z *= v->z;
            }
        }
    } else {
        if (g_103957f0)
            g_103957f0 = 0;
        Flush();
        m_0 = kind;
        if (v)
            m_4 = *v;
        else
            memset(&m_4, 0, sizeof(m_4));
    }
}

char *GAM_LevelDirPtr();                            // 0x10139390

// FUNCTION: GAME 0x10067860
void ED_DeleteLM(int all)
{
    char s[0x100];
    unsigned int i;
    sprintf(s, "%s\\ldt", GAM_LevelDirPtr());
    if (all) {
        for (i = 0; i < g_1022fc98; i++)
            if (g_1022fc94[i])
                BES_NOD_LM_Delete(g_1022fc94[i]->m_8, 1, i, s);
    } else {
        for (i = 0; i < g_1022fca0; i++) {
            if (g_1022fc9c[i].m_4)
                BES_NOD_LM_Delete(g_1022fc9c[i].m_4, 0, g_1022fc9c[i].m_0, s);
            else
                BES_NOD_LM_Delete(g_1022fc94[g_1022fc9c[i].m_0]->m_8, 1, g_1022fc9c[i].m_0, s);
        }
    }
}

BOOL CALLBACK ED_ScenePropsDlg(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10079cd0
void GAM_LevelDir(char *out);                       // 0x10139370

// FUNCTION: GAME 0x10067930
int ED_DeleteLcp()
{
    if (!g_106aa2d0[0]) {
        COM_message("Please select Lightmap directory first");
        DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_SCENEPROPS", g_1077748c->GetWnd(), (DLGPROC)ED_ScenePropsDlg, 0);
        INP_Clear(1);
        if (!g_106aa2d0[0])
            return 0;
    }
    char s[0x100];
    s_BF_FindFile ff;
    GAM_LevelDir(s);
    strcat(s, "\\ldt\\*.lcp");
    char *f = BF_FindFirstFile(s, 0, &ff);
    while (f) {
        SetFileAttributesA(f, FILE_ATTRIBUTE_NORMAL);
        DeleteFileA(f);
        f = BF_FindNextFile(&ff);
    }
    return 1;
}

struct s_ED_secRef { s_NOD *m_0; int m_4; s_ED_secRef *m_8; };
struct s_ED_objX { int _00[15]; s_SPO_link *m_3c; };

// FUNCTION: GAME 0x10067f50
s_ED_secRef *ED_SecRefs(s_NOD *n, s_ED_secRef *list)
{
    s_SPO_link *l;
    if (n->m_7c == 1 && n->m_80) {
        for (l = ((s_ED_objX *)n->m_80)->m_3c; l; l = l->m_4) {
            s_NOD *s = COM_SPO_GetSPOSectorNOD(l->m_0);
            if (s) {
                s_ED_secRef *e;
                for (e = list; e; e = e->m_8)
                    if (e->m_0 == s)
                        break;
                if (!e) {
                    e = (s_ED_secRef *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_secRef));
                    e->m_8 = list;
                    e->m_0 = s;
                    e->m_4 = 1;
                    list = e;
                } else
                    e->m_4++;
            }
        }
    } else if (n->m_7c == 7 && n->m_80) {
        for (l = g_1077748c->GetLinks(n->m_80); l; l = l->m_4) {
            s_NOD *s = COM_SPO_GetSPOSectorNOD(l->m_0);
            if (s) {
                s_ED_secRef *e;
                for (e = list; e; e = e->m_8)
                    if (e->m_0 == s)
                        break;
                if (!e) {
                    e = (s_ED_secRef *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_secRef));
                    e->m_8 = list;
                    e->m_0 = s;
                    e->m_4 = 1;
                    list = e;
                } else
                    e->m_4++;
            }
        }
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        list = ED_SecRefs(n->m_6c[i], list);
    return list;
}

inline int ED_FindSlot(s_NOD *n)
{
    for (unsigned int k = 0; k < g_1022fc98; k++)
        if (g_1022fc94[k] && g_1022fc94[k]->m_8 == n)
            return k;
    return -1;
}

// FUNCTION: GAME 0x10068750
void ED_FreeAttached()
{
    g_1054dac4++;
    for (unsigned int i = 1; i < g_1022fc98; i++) {
        if (g_1022fc94[i] && g_1022fc94[i]->m_8 && g_1022fc94[i]->m_8->m_7c == 0x103 && g_1022fc94[i]->m_8->m_80) {
            for (unsigned int j = 0; j < g_1022fc94[i]->m_8->m_68; j++) {
                int k = ED_FindSlot(g_1022fc94[i]->m_8->m_6c[j]);
                if (g_1022fc94[k]->m_8)
                    g_1022fc70.Detach(g_1022fc94[k]->m_8);
                g_1022fc94[k]->Free(0x63, 0, 0);
                g_1022fc94[k] = 0;
            }
        }
    }
    g_1054dac4--;
}

// FUNCTION: GAME 0x10068880
void ED_FillGroups(s_GAM_pair *cur, _parsed_buffer_t *p, HWND groups, HWND keys)
{
    char s[0x80];
    char t[0x80];
    SendMessageA(groups, CB_RESETCONTENT, 0, (LPARAM)s);
    int n = COM_IFB_GetNumGroups(p);
    for (int i = 0; i < n; i++) {
        COM_IFB_GetNthGroup(p, i, s, 0x7f);
        SendMessageA(groups, CB_ADDSTRING, 0, (LPARAM)s);
        if (i == cur->m_0 - 1) {
            SendMessageA(keys, CB_RESETCONTENT, 0, (LPARAM)s);
            int m = COM_IFB_GetGroupNumKeys(p, s);
            for (int j = 0; j < m; j++) {
                COM_IFB_GetGroupNthKey(p, s, j, t, 0x7f);
                SendMessageA(keys, CB_ADDSTRING, 0, (LPARAM)t);
            }
            SendMessageA(keys, CB_SETCURSEL, cur->m_4 - 1, 0);
        }
    }
    SendMessageA(groups, CB_SETCURSEL, cur->m_0 - 1, 0);
}

struct s_ED_par1 { int m_0; char m_4[0x40]; };
struct s_ED_par2 {
    int m_0;
    float m_4;
    int m_8;
    char m_c, m_d;
    float m_10, m_14, m_18, m_1c, m_20;
    char m_24;
    int m_28, m_2c;
};
struct s_ED_par3 { int m_0, m_4, m_8; };

// FUNCTION: GAME 0x1007a230
void ED_NodeNewParams(s_NOD *n)
{
    switch (n->m_7c) {
    case 0x101: {
        s_ED_par1 *p = (s_ED_par1 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_par1));
        n->m_80 = p;
        p->m_0 = 1;
        p->m_4[0] = 0;
        break;
    }
    case 0x102: {
        s_ED_par2 *p = (s_ED_par2 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_par2));
        p->m_0 = 0;
        p->m_4 = 10.0f;
        p->m_8 = 1;
        p->m_c = 0;
        p->m_d = 0;
        p->m_10 = 10.0f;
        p->m_14 = 5.0f;
        p->m_18 = 15.0f;
        p->m_1c = 20.0f;
        p->m_20 = 5.0f;
        p->m_24 = 1;
        p->m_28 = -1;
        p->m_2c = 0;
        n->m_80 = p;
        break;
    }
    case 0x103: {
        s_ED_par3 *p = (s_ED_par3 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_par3));
        p->m_4 = -1;
        p->m_0 = -1;
        p->m_8 = -1;
        n->m_80 = p;
        break;
    }
    case 0x104:
        n->m_80 = (void *)-1;
        break;
    case 0x105: {
        s_GAM_pair *p = (s_GAM_pair *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_pair));
        p->m_0 = -1;
        p->m_4 = 0;
        n->m_80 = p;
        break;
    }
    case 0x106:
        n->m_80 = 0;
        break;
    }
}

// FUNCTION: GAME 0x1007a400
void ED_NodeCopyParams(s_NOD *n, s_NOD *src)
{
    switch (n->m_7c) {
    case 0x101: {
        s_ED_par1 *p = (s_ED_par1 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_par1));
        n->m_80 = p;
        p->m_0 = ((s_ED_par1 *)src->m_80)->m_0;
        strcpy(p->m_4, ((s_ED_par1 *)src->m_80)->m_4);
        break;
    }
    case 0x102: {
        s_ED_par2 *p = (s_ED_par2 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_par2));
        s_ED_par2 *q = (s_ED_par2 *)src->m_80;
        p->m_0 = q->m_0;
        p->m_4 = q->m_4;
        p->m_8 = q->m_8;
        p->m_c = q->m_c;
        p->m_d = q->m_d;
        p->m_10 = q->m_10;
        p->m_14 = q->m_14;
        p->m_18 = q->m_18;
        p->m_1c = q->m_1c;
        p->m_20 = q->m_20;
        p->m_24 = q->m_24;
        p->m_28 = q->m_28;
        p->m_2c = q->m_2c;
        n->m_80 = p;
        break;
    }
    case 0x103: {
        s_ED_par3 *p = (s_ED_par3 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_par3));
        s_ED_par3 *q = (s_ED_par3 *)src->m_80;
        p->m_4 = q->m_4;
        p->m_0 = q->m_0;
        p->m_8 = q->m_8;
        n->m_80 = p;
        break;
    }
    case 0x104:
        n->m_80 = src->m_80;
        break;
    case 0x105: {
        s_GAM_pair *p = (s_GAM_pair *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_pair));
        s_GAM_pair *q = (s_GAM_pair *)src->m_80;
        p->m_0 = q->m_0;
        p->m_4 = q->m_4;
        n->m_80 = p;
        break;
    }
    case 0x106:
        n->m_80 = 0;
        break;
    }
}

// FUNCTION: GAME 0x10081f70
void GAM_LoadEmits(void *n, char *buf, int *pos)
{
    *pos += 8;
    int type = *(int *)(buf + *pos);
    *pos += 4;
    g_1077748c->SetEmitType(n, type);
    if (type == 1) {
        unsigned int num = *(unsigned int *)(buf + *pos);
        *pos += 4;
        s_GAM_emit *list = 0;
        for (unsigned int i = 0; i < num; i++) {
            s_GAM_emit *e = (s_GAM_emit *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_emit));
            e->m_0 = *(int *)(buf + *pos);
            *pos += 4;
            e->m_8 = *(s_GAM_pair *)(buf + *pos);
            *pos += 8;
            e->m_10 = list;
            list = e;
        }
        g_1077748c->SetEmits(n, list);
    }
}

// FUNCTION: GAME 0x10083eb0
void GAM_LoadSceneProps(char *buf, int *pos)
{
    unsigned int flags = *(unsigned int *)(buf + *pos);
    *pos += 4;
    unsigned int bit = 1;
    for (int i = 0; i < 32; i++) {
        if (flags & bit) {
            switch (bit) {
            case 1:
                memcpy(g_106aa2d0, buf + *pos, 0x40);
                g_1077748c->SetLMDir(g_106aa2d0);
                *pos += 0x40;
                break;
            case 2:
                *pos += 8;
                break;
            case 4:
                g_106aa31c = *(float *)(buf + *pos);
                *pos += 4;
                break;
            case 8:
                g_106aa320 = *(int *)(buf + *pos);
                *pos += 4;
                break;
            }
        }
        bit <<= 1;
    }
}

struct s_ED_animEv { int m_0[4]; int m_10, m_14, m_18, m_1c, m_20, m_24; };
struct s_ED_anim {
    char m_0[0x100];
    char m_100[0x40];
    c_ske_stream *m_140;
    float m_144;
    float m_148;
    unsigned int m_14c;
    s_ED_animEv *m_150;
    int m_154;
};
struct s_ED_animWin {
    HWND m_0;
    int _04[0x47];
    c_ske_stream *m_120;
    unsigned int m_124;
    unsigned int m_128;
    s_ED_anim m_12c[0x400];
    int _5612c;
    int m_56130;
    float m_56134;
    float m_56138;
    float m_5613c, m_56140, m_56144;
};
extern s_ED_animWin g_104f59b0;

unsigned int ED_AnimFind(char *name);               // 0x10084d40
void ED_AnimSelect();                               // 0x10084c30
void ED_AnimEvents(float t, float dt);              // 0x100856f0

// FUNCTION: GAME 0x10084e40
void ED_AnimFill(char *name)
{
    unsigned int i;
    unsigned int k = ED_AnimFind(name);
    if (k == 0xeeeeeeee && g_104f59b0.m_128 > 0)
        k = 0;
    g_104f59b0.m_124 = k;
    HWND w = GetDlgItem(g_104f59b0.m_0, 0x464);
    SendMessageA(w, LB_RESETCONTENT, 0, 0);
    for (i = 0; i < g_104f59b0.m_128; i++)
        SendMessageA(w, LB_ADDSTRING, 0, (LPARAM)g_104f59b0.m_12c[i].m_100);
    SendMessageA(w, LB_SETCURSEL, k, 0);
    ED_AnimSelect();
    w = GetDlgItem(g_104f59b0.m_0, 0x466);
    SendMessageA(w, LB_RESETCONTENT, 0, 0);
    if (g_104f59b0.m_124 < 0x400) {
        s_ED_anim *a = &g_104f59b0.m_12c[g_104f59b0.m_124];
        for (i = 0; i < a->m_14c; i++)
            SendMessageA(w, LB_ADDSTRING, 0, (LPARAM)&a->m_150[i]);
        SendMessageA(w, LB_SETCURSEL, a->m_154, 0);
    }
}

// FUNCTION: GAME 0x10085a10
void ED_AnimAdvance(float dt)
{
    ED_AnimEvents(g_104f59b0.m_56134, dt);
    g_104f59b0.m_56134 += dt;
    if (dt > 0.0f) {
        if (g_104f59b0.m_56130 & 1) {
            while (g_104f59b0.m_56134 >= g_104f59b0.m_12c[g_104f59b0.m_124].m_144)
                g_104f59b0.m_56134 -= g_104f59b0.m_12c[g_104f59b0.m_124].m_144;
        } else if (g_104f59b0.m_56134 >= g_104f59b0.m_12c[g_104f59b0.m_124].m_148)
            g_104f59b0.m_56134 = g_104f59b0.m_12c[g_104f59b0.m_124].m_148;
    } else if (g_104f59b0.m_56134 < 0.0f) {
        if (g_104f59b0.m_56130 & 1) {
            while (g_104f59b0.m_56134 < 0.0f)
                g_104f59b0.m_56134 += g_104f59b0.m_12c[g_104f59b0.m_124].m_144;
        } else
            g_104f59b0.m_56134 = 0.0f;
    }
}

class c_ED_ANM_stg {
public:
    void LoadEvents(char *name);                    // 0x10085ff0
    void SaveEvents(char *name);                    // 0x100861b0
    unsigned int m_0;
    s_ED_animEv *m_4;
};

// STUB: GAME 0x10085ff0 late saves of ebx and ebp after the exist test
void c_ED_ANM_stg::LoadEvents(char *name)
{
    if (BF_FileExist(name)) {
    int ver;
    void *f = BF_FileOpen(name, 0);
    BF_FileRead(f, &ver, 4);
    switch (ver) {
    case 1:
        break;
    default:
        COM_message("c_ED_ANM_stg::LoadEvents: unsopported version: %s", name);
        BF_FileClose(f);
        return;
    }
    BF_FileRead(f, &m_0, 4);
    if (m_4) {
        HeapFree(g_1077774c, 0, m_4);
        m_4 = 0;
    }
    m_4 = (s_ED_animEv *)HeapAlloc(g_1077774c, 0, m_0 * sizeof(s_ED_animEv));
    for (unsigned int i = 0; i < m_0; i++) {
        BF_FileRead(f, m_4[i].m_0, 0x10);
        BF_FileRead(f, &m_4[i].m_14, 4);
        BF_FileRead(f, &m_4[i].m_10, 4);
        BF_FileRead(f, &m_4[i].m_18, 4);
        BF_FileRead(f, &m_4[i].m_20, 4);
        BF_FileRead(f, &m_4[i].m_24, 4);
        BF_FileRead(f, &m_4[i].m_1c, 4);
    }
    BF_FileClose(f);
    }
}

// FUNCTION: GAME 0x100861b0
void c_ED_ANM_stg::SaveEvents(char *name)
{
    SetFileAttributesA(name, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen_safe(name, "wb");
    if (!f) {
        COM_message("Cannot save %s", name);
        return;
    }
    unsigned int i = 1;
    fwrite_safe(&i, 1, 4, f);
    fwrite_safe(&m_0, 1, 4, f);
    for (i = 0; i < m_0; i++) {
        fwrite_safe(m_4[i].m_0, 1, 0x10, f);
        fwrite_safe(&m_4[i].m_14, 1, 4, f);
        fwrite_safe(&m_4[i].m_10, 1, 4, f);
        fwrite_safe(&m_4[i].m_18, 1, 4, f);
        fwrite_safe(&m_4[i].m_20, 1, 4, f);
        fwrite_safe(&m_4[i].m_24, 1, 4, f);
        fwrite_safe(&m_4[i].m_1c, 1, 4, f);
    }
    fclose_safe(f);
}

class c_ED_skel { public: void Release(); };        // 0x101917f0
extern c_ED_skel g_10803b68;

// FUNCTION: GAME 0x10086d80
void ED_AnimClose()
{
    if (!g_104f59b0.m_0)
        return;
    RECT r;
    GetWindowRect(g_104f59b0.m_0, &r);
    COM_WPOS_Set(5, &r, 0);
    DestroyWindow(g_104f59b0.m_0);
    g_104f59b0.m_0 = 0;
    if (g_104f59b0.m_120)
        ISKE_Release_c_AnimData(g_104f59b0.m_120);
    g_10803b68.Release();
    for (unsigned int i = 0; i < g_104f59b0.m_128; i++) {
        s_ED_anim *a = &g_104f59b0.m_12c[i];
        if (a->m_150) {
            HeapFree(g_1077774c, 0, a->m_150);
            a->m_150 = 0;
        }
        if (a->m_140)
            ISKE_Release_c_AnimData(a->m_140);
        a->m_100[0] = 0;
        a->m_0[0] = 0;
    }
    memset(&g_104f59b0, 0, sizeof(g_104f59b0));
    g_104f59b0.m_5613c = -1.0f;
    g_104f59b0.m_56140 = -1.0f;
    g_104f59b0.m_56144 = -1.0f;
    g_104f59b0.m_56138 = 1.0f;
    g_104f59b0.m_124 = -1;
    g_104f59b0.m_56130 = 1;
    INP_Clear(1);
}

void ED_MarkLit(s_NOD *n, char *p, unsigned int num, int whole); // 0x1004b290

// FUNCTION: GAME 0x10089920
void ED_LightSel(int sel, int a, int b, int c)
{
    if (c)
        a = 0;
    if (!sel) {
        g_1077748c->LightCalc(0, a, b, c);
        return;
    }
    int num = g_1077748c->GetLightNum();
    char *p = (char *)HeapAlloc(g_1077774c, 0, num);
    memset(p, 0, num);
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        s_NOD *n = g_1022fc94[g_1022fc9c[i].m_0]->m_8;
        if (n->m_7c == 0) {
            if (g_1022fc9c[i].m_4)
                ED_MarkLit(g_1022fc9c[i].m_4, p, num, 0);
            else
                ED_MarkLit(n, p, num, 1);
        }
    }
    g_1077748c->LightCalc(p, a, b, c);
    if (p)
        HeapFree(g_1077774c, 0, p);
}

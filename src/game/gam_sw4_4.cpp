// Settings lists, key pages, speech stop, vote menus and screen fade.
#include <windows.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct c_cface;
struct s_bound { float m[6]; };
struct s_SNDS_SpeechInfo { int m_0; int m_4; };
struct s_SNDS_SoundCapability { int m_0; int _04[3]; unsigned int m_10; int _14[3]; };
struct s_SNDS_SoundCapabilityExt;
struct s_SNDS_PlayerInit { int m_0; float m_4; void *m_8; int m_c; };
struct s_SNDS_PlayerParams { int m_0; int m_4; };
struct s_BF_FindFile { int m_0[4]; };
__declspec(dllimport) int SNDS_GetSpeechInfo(unsigned long id, s_SNDS_SpeechInfo *i);
__declspec(dllimport) unsigned int NET_GetHostInfo_Int(void *net, void *h, char *n, int def, int *out);
__declspec(dllimport) int SNDS_TestSoundCapabilities(HWND w, s_SNDS_SoundCapability *c, s_SNDS_SoundCapabilityExt *e);
__declspec(dllimport) int CRPT_CheckCertificateFolder(char *a, char *b, char *c, unsigned long *v);
__declspec(dllimport) int CRPT_CheckCertificateFile(char *a, char *b, char *c, unsigned long *v);
__declspec(dllimport) int LOG_CopyFolderFromCbf(char *a, char *b, char *c);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long cp);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned long BF_FileWrite(void *f, void *p, unsigned long n);
__declspec(dllimport) c_cface *COL_GetLineFirstCollision(c_Vector3 *p, c_Vector3 *d, float *t, int f);
__declspec(dllimport) int COL_CFaces_GetSceneBoundFromCfaceList(s_bound *b);
__declspec(dllimport) int SNDS_Player_SetParams(unsigned long h, s_SNDS_PlayerParams *p);
__declspec(dllimport) int SNDS_Player_Create(s_SNDS_PlayerInit *p, int a, unsigned long *out);
__declspec(dllimport) char *BF_FindFirstFile(char *n, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);

extern HANDLE g_1077774c;

#define VV5(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4();
#define VV10(p) VV5(p) virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
class c_GAM_drvW {
public:
    VV10(V0)
    virtual void Blit(int x, int y, int w, int h, int a, int b, int c); // +0x28
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual unsigned int GetW(); // +0x3c
    virtual unsigned int GetH(); // +0x40
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual HWND GetWnd(); // +0x60
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual c_Vector3 *GetCam(); // +0x70
    virtual void V29();
    VV10(V3)
    VV10(V4)
    virtual void DrawPrim(void *v, unsigned int n, int fvf, int type, int tex, int a, int b, int c); // +0xc8
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual unsigned int FontH(int f); // +0xec
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual float TextW(int f, float s, char *t); // +0x100
    virtual void V65();
    virtual void Print(float x, float y, int f, float sx, float sy, int col, unsigned short *t); // +0x108
    virtual void V67();
    virtual void V68();
    virtual void SetState(int a); // +0x114
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void SetFilter(int a); // +0x130
    virtual void V77();
    virtual void V78();
    virtual void V79();
    VV10(V8)
    VV10(V9)
    virtual void V100();
    virtual void V101();
    virtual int LoadTex(char *n, int f); // +0x198
};
extern c_GAM_drvW *g_1077748c;

unsigned int GAM_GetTime();                         // 0x10023a30
int GAM_vsprintf(char *b, const char *f, va_list a); // 0x100233b0
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrCpy(char *d, const char *s);             // 0x10023210
int GAM_SPrintf(char *d, char *f, ...);             // 0x10023370
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *d, const void *s, unsigned int n); // 0x100231b0
float GAM_fsin(float x);                            // 0x10023d10
float GAM_fcos(float x);                            // 0x10023d30
float GAM_Trunc(float x);                           // 0x10023d50
unsigned int GAM_Random(unsigned int n);            // 0x10023ce0
int GAM_HashAdd(void *h, int key, void *r, int t);  // 0x10023af0
int GAM_HashGet(void *h, int key, void *out);       // 0x10023b60
int GAM_HashAt(void *h, unsigned int i, int *key, void *out); // 0x10023b80
int GAM_HashDel(void *h, int key);                  // 0x10023ba0
int GAM_HashNum(void *h, unsigned int *out);        // 0x10023be0
int GAM_HashName(void *h, int key, char *name);     // 0x10023c70
int GAM_HeapFree(int a, void *p);                   // 0x100012d0
void *GAM_HashNew(void *f, int a);                  // 0x10023c90
int GAM_GetFileName(char *d, const char *p);        // 0x100220c0
void GAM_RegPath(char *dst, char *key);             // 0x10128c10
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
LONG GAM_RegClose(HKEY h);                          // 0x10023940
int GAM_RegSetDword(HKEY k, const char *n, DWORD v); // 0x10023820
int GAM_RegSetBin(HKEY k, const char *n, const BYTE *d, DWORD l); // 0x10023860
int GAM_RegSetStr(HKEY k, const char *n, const char *s); // 0x10023750

class c_GAM_list1 {
public:
    void Clear();                                   // 0x1000b4f0
    void SetVisRows(unsigned int n);                // 0x1000b1f0
    unsigned int AddItemA(int a);                   // 0x1000b260
    unsigned int AddItemB(int a);                   // 0x1000b300
    void SetData(int i, int d);                     // 0x1000b3e0
    int GetData(int i);                             // 0x1000b400
    unsigned int Count();                           // 0x1000b420
    int GetSel();                                   // 0x1000b430
    void SetSel(int i, int f);                      // 0x1000b440
};
class c_GAM_list2 {
public:
    int GetSel();                                   // 0x10017ee0
    unsigned int Count();                           // 0x1000dc90
    int Clear();                                    // 0x1000e020
    int Insert(int pos, int text);                  // 0x1000e940
    void SetData(int i, int d);                     // 0x1000edb0
    int GetData(int i);                             // 0x1000ede0
};

class c_HUD_MenuS {
public:
    int Open(int id, unsigned int cap);             // 0x10117360
    int AddItem(int a, unsigned short *t, int b, int c, int d); // 0x10117420
    void Close()
    {
        if (m_14) {
            HeapFree(g_1077774c, 0, m_14);
            m_14 = 0;
        }
        m_10 = 0;
        m_4 = 0;
        m_0 = 0;
    }
    void SetTitle(unsigned short *t)
    {
        m_20 = 0;
        m_a8 = 0;
        m_a4 = 0;
        if (wcslen(t) < 0x3f)
            wcscpy(m_24, t);
        else
            wcscpy(m_24, UNI_AnsiToUniBuf("Title too long...", 0));
    }
    int m_0, m_4, m_8, m_c, m_10;
    void *m_14;
    int m_18, m_1c, m_20;
    unsigned short m_24[0x40];
    int m_a4, m_a8;
};
extern c_HUD_MenuS g_10768790;

// FUNCTION: GAME 0x1011abb0
void GAM_OpenVoteMenu2()
{
    if (g_10768790.m_10) {
        g_10768790.Close();
        return;
    }
    g_10768790.Open(0x65, 8);
    g_10768790.SetTitle(WTXT_Get(0x826));
    g_10768790.AddItem(0x3f2, WTXT_Get(0x820), 0, 0, 0);
    g_10768790.AddItem(0x3f3, WTXT_Get(0x821), 0, 0, 0);
    g_10768790.AddItem(0x3f4, WTXT_Get(0x822), 0, 0, 0);
    g_10768790.AddItem(0x3f5, WTXT_Get(0x823), 0, 0, 0);
    g_10768790.AddItem(0x3f6, WTXT_Get(0x824), 0, 0, 0);
    g_10768790.AddItem(0x3f7, WTXT_Get(0x825), 0, 0, 0);
}

__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
class c_GAM_radioS {
public:
    void ClrBusy();                                 // 0x100cdf20
    void ClrFlag80000();                            // 0x100cdf80
};
extern c_GAM_radioS g_106b4508;
class c_GAM_levScr {
public:
    void SetTime(int a);                            // 0x100c4eb0
};
extern c_GAM_levScr g_106ad4b8;
class c_GAM_plyS {
public:
    void Dec334();                                  // 0x1016fc10
    int _00[0x32];
    int m_c8;
};
extern c_GAM_plyS *g_1080d458;
extern int g_10768788;
class c_GAM_speechS {
public:
    void Stop(int a, int b);                        // 0x10118c30
    unsigned int m_0;
    void **m_4;
    int _08[2];
    int m_10;
    int _14[2];
    int m_1c, m_20, m_24, m_28, m_2c;
    int _30[5];
    c_GAM_plyS *m_44;
    int m_48;
};

// FUNCTION: GAME 0x10118c30
void c_GAM_speechS::Stop(int a, int b)
{
    if (!b && m_2c & 4) {
        if (g_1080d458 && g_1080d458->m_c8 & 3)
            SNDS_PlaySound(COM_SndExt_GetPlayer(1), 0x28b4, COM_SndCtrl_Create(0, 0x11, 0), 0x11, 0, 0x3007000, 0, 0);
        else if (m_2c & 1)
            SNDS_PlaySound(COM_SndExt_GetPlayer(1), 0x28b4, COM_SndCtrl_Create(0, 0x14, 0), 0x14, 0, 0x7000, 0, 0);
        else if (m_2c & 2)
            SNDS_PlaySound(COM_SndExt_GetPlayer(1), 0x28b4, COM_SndCtrl_Create(0, 0x14, 0), 0x14, 0, 0x80007000, 0, 0);
        else
            SNDS_PlaySound(COM_SndExt_GetPlayer(1), 0x28b4, COM_SndCtrl_Create(0, 10, 0), 10, 0, 0x80007000, 0, 0);
    }
    if (m_1c) {
        g_106b4508.ClrBusy();
        g_10768788 = 0;
    }
    if (m_24)
        g_106b4508.ClrFlag80000();
    if (a && m_10)
        g_106ad4b8.SetTime(m_10);
    if (m_44) {
        m_44->Dec334();
        m_44 = 0;
    }
    for (unsigned int i = 0; i < m_0; i++)
        if (m_4[i]) {
            HeapFree(g_1077774c, 0, m_4[i]);
            m_4[i] = 0;
        }
    if (m_4) {
        HeapFree(g_1077774c, 0, m_4);
        m_4 = 0;
    }
    m_0 = 0;
}

int GAM_AToI(unsigned int *out, char *s);           // 0x100233d0
struct s_GAM_optDefR { char *m_0; int m_4; unsigned int m_8, m_c; int m_10, m_14; };
extern s_GAM_optDefR g_102065d0[38];
class c_GAM_editT {
public:
    unsigned int GetText(char *b, unsigned int n);  // 0x1000c450
};
struct s_GAM_opts { int _00[10]; unsigned int m_28; int m_2c; char m_30[0x15]; char m_45[0x15]; char m_5a[0x100]; };
class c_GAM_srvEdit {
public:
    void ReadTexts();                               // 0x100fbea0
    int _00[0x5f];
    c_GAM_editT *m_17c, *m_180, *m_184, *m_188;
    int _18c[0x9b];
    s_GAM_opts *m_3f8;
};

// FUNCTION: GAME 0x100fbea0
void c_GAM_srvEdit::ReadTexts()
{
    char buf[12];
    unsigned int i;
    unsigned int n;
    int blank;
    blank = 1;
    n = m_17c->GetText(m_3f8->m_30, 20);
    for (i = 0; i < n; i++)
        if (m_3f8->m_30[i] != ' ')
            blank = 0;
    if (blank)
        m_3f8->m_30[0] = 0;
    blank = 1;
    n = m_180->GetText(m_3f8->m_45, 20);
    for (i = 0; i < n; i++)
        if (m_3f8->m_45[i] != ' ')
            blank = 0;
    if (blank)
        m_3f8->m_45[0] = 0;
    blank = 1;
    n = m_188->GetText(m_3f8->m_5a, 255);
    for (i = 0; i < n; i++)
        if (m_3f8->m_5a[i] != ' ')
            blank = 0;
    if (blank)
        m_3f8->m_5a[0] = 0;
    buf[0] = 0;
    m_184->GetText(buf, 10);
    GAM_AToI(&i, buf);
    if (i > g_102065d0[7].m_c)
        i = g_102065d0[7].m_c;
    if (i < g_102065d0[7].m_8)
        m_3f8->m_28 = g_102065d0[7].m_8;
    else
        m_3f8->m_28 = i;
}

struct s_GAM_plHp { int _00[2]; float m_8, m_c, m_10; };
struct s_GAM_plyH { int _00[0xb4]; s_GAM_plHp *m_2d0; int _2d4[0x164]; float m_864; };
extern float g_10768750, g_1071d8c0[], g_1020963c[], g_1077737c, g_1020962c, g_107414c0, g_107632d8, g_10762b00;
void GAM_DrawHealth(float x, float y, float a, float b, float k); // 0x1011dba0

// FUNCTION: GAME 0x10113580
void GAM_HudHealth(s_GAM_plyH *p, float dt)
{
    float a, b;
    a = p->m_2d0->m_8 / p->m_2d0->m_10;
    if (a < 0.0f) {
        a = 0.0f;
        b = 0.0f;
    } else {
        b = p->m_2d0->m_c / p->m_2d0->m_10;
        if (b < 0.0f)
            b = 0.0f;
    }
    if (a != g_10768750) {
        g_10768750 = a;
        g_1071d8c0[0] = g_1020963c[0];
    }
    if (p->m_864 > 0.0f) {
        g_1077737c -= dt;
        if (g_1077737c <= 0.0f) {
            g_1077737c += 0.5f;
            g_1020962c = 1.8f;
            g_1020963c[0] = 1.0f;
            g_1071d8c0[0] = 1.0f;
        }
    } else {
        g_1020962c = 0.3f;
        g_1020963c[0] = 2.0f;
    }
    float k = (g_1071d8c0[0] + 1.0f) * 0.5f;
    if (k > 1.0f)
        k = 1.0f;
    GAM_DrawHealth(g_10762b00 + 11.0f, g_107632d8 + g_107414c0 - 19.0f, a, b, k);
}

struct s_GAM_slider {
    void Set(int a, int b)
    {
        m_8 = a;
        m_c = b;
    }
    int m_0, m_4, m_8, m_c, m_10, m_14, m_18;
};
class c_GAM_widW {
public:
    void SetText(const char *s);                    // 0x10002ba0
    void SetTextW(const unsigned short *s);         // 0x10002c40
    void SetSlider(s_GAM_slider *s);                // 0x10013430
    int SetEdit(const char *s);                     // 0x1000c2e0
};
class c_GAM_list3 {
public:
    c_GAM_widW *GetEdit();                          // 0x10017ee0
};
struct s_GAM_idVal { int m_0, m_4; };
struct s_GAM_optRow { int _00[2]; int m_8; int _0c[3]; };
class c_GAM_optPageA {
public:
    void SetNames(unsigned int i, s_GAM_idVal *v, unsigned int n, int cur); // 0x10100520
    void SetNums(unsigned int i, s_GAM_idVal *v, unsigned int n, unsigned int cur); // 0x10100680
    int _00[0x47];
    void **m_11c;
    int m_120;
    s_GAM_optRow *m_124;
};

// STUB: GAME 0x10100520 register rotation
void c_GAM_optPageA::SetNames(unsigned int i, s_GAM_idVal *v, unsigned int n, int cur)
{
    char buf[20];
    char buf2[20];
    unsigned int j;
    void **w0;
    if (i > 13)
        return;
    w0 = &m_11c[i];
    if (!*w0)
        return;
    switch (m_124[i].m_8) {
    case 3: {
        c_GAM_widW *w = (c_GAM_widW *)*w0;
        for (j = 0; j < n; j++)
            if (v[j].m_4 == cur) {
                w->SetTextW(WTXT_Get(v[j].m_0));
                return;
            }
        GAM_SPrintf(buf, "%d", cur);
        w->SetText(buf);
        break;
    }
    case 1: {
        c_GAM_list1 *l = (c_GAM_list1 *)*w0;
        int found = 0;
        for (j = 0; j < n; j++) {
            int k = l->AddItemB((int)WTXT_Get(v[j].m_0));
            l->SetData(k, v[j].m_4);
            if (v[j].m_4 == cur) {
                l->SetSel(k, 1);
                found = 1;
            }
        }
        if (!found) {
            GAM_SPrintf(buf2, "%d", cur);
            ((c_GAM_list3 *)l)->GetEdit()->SetEdit(buf2);
        }
        if (n < 10)
            l->SetVisRows(n);
        break;
    }
    }
}

// STUB: GAME 0x10100680 slot pointer kept in eax in the original
void c_GAM_optPageA::SetNums(unsigned int i, s_GAM_idVal *v, unsigned int n, unsigned int cur)
{
    char buf[20];
    if (i > 13 || !m_11c[i])
        return;
    switch (m_124[i].m_8) {
    case 3: {
        c_GAM_widW *w = (c_GAM_widW *)m_11c[i];
        GAM_SPrintf(buf, "%d", cur);
        w->SetText(buf);
        break;
    }
    case 2: {
        s_GAM_slider s;
        GAM_ZeroMem(&s, sizeof(s));
        int hi = v->m_4;
        int lo = v->m_0;
        s.m_14 = 1;
        s.m_0 = 1;
        s.m_18 = 1;
        s.m_c = hi;
        s.m_8 = lo;
        s.m_4 = 2;
        s.m_10 = cur;
        ((c_GAM_widW *)m_11c[i])->SetSlider(&s);
        break;
    }
    case 1: {
        c_GAM_list1 *l = (c_GAM_list1 *)m_11c[i];
        for (unsigned int j = 0; j < n; j++) {
            GAM_SPrintf(buf, "%d", v[j].m_4);
            int k = l->AddItemA((int)buf);
            l->SetData(k, v[j].m_4);
            if (v[j].m_4 == cur)
                l->SetSel(k, 1);
        }
        if (n < 10)
            l->SetVisRows(n);
        break;
    }
    }
}

class c_GAM_optPage {
public:
    void SetNames(unsigned int i, s_GAM_idVal *v, unsigned int n, int cur); // 0x100fd0a0
    int _00[0x63];
    void **m_18c;
    int _190[0x9c];
    unsigned int m_400;
    s_GAM_optRow *m_404;
};

// FUNCTION: GAME 0x100fd0a0
void c_GAM_optPage::SetNames(unsigned int i, s_GAM_idVal *v, unsigned int n, int cur)
{
    char buf[20];
    char buf2[20];
    unsigned int j;
    if (i >= m_400)
        return;
    switch (m_404[i].m_8) {
    case 3: {
        c_GAM_widW *w = (c_GAM_widW *)m_18c[i];
        for (j = 0; j < n; j++)
            if (v[j].m_4 == cur) {
                w->SetTextW(WTXT_Get(v[j].m_0));
                return;
            }
        GAM_SPrintf(buf, "%d", cur);
        w->SetText(buf);
        break;
    }
    case 1: {
        c_GAM_list1 *l = (c_GAM_list1 *)m_18c[i];
        int found = 0;
        for (j = 0; j < n; j++) {
            int k = l->AddItemB((int)WTXT_Get(v[j].m_0));
            l->SetData(k, v[j].m_4);
            if (v[j].m_4 == cur) {
                l->SetSel(k, 1);
                found = 1;
            }
        }
        if (!found) {
            GAM_SPrintf(buf2, "%d", cur);
            ((c_GAM_list3 *)l)->GetEdit()->SetEdit(buf2);
        }
        if (n < 10)
            l->SetVisRows(n);
        break;
    }
    }
}

struct s_GAM_vmDef {
    int _00[13];
    unsigned int m_34, m_38, m_3c;
    int m_40, m_44, m_48, m_4c, m_50, m_54, m_58;
};
struct s_GAM_vmRow {
    int m_0;
    int m_4;
    unsigned int m_8;
    int m_c, m_10;
};
struct s_GAM_rangeCfg { int m_0, m_4, m_8, m_c, m_10, m_14; };
class c_GAM_rangeCtl {
public:
    int SetCfg(const s_GAM_rangeCfg *p);            // 0x10015090
    int GetCfg(s_GAM_rangeCfg *p);                  // 0x10015100
};
extern unsigned int g_1071bae8;
class c_GAM_vmDlg {
public:
    void ShowVal(s_GAM_vmDef *d, s_GAM_vmRow *r);   // 0x100fe720
    int _00[0x5e];
    c_GAM_rangeCtl *m_178;
    c_GAM_widW *m_17c;
};

// FUNCTION: GAME 0x100fe720
void c_GAM_vmDlg::ShowVal(s_GAM_vmDef *d, s_GAM_vmRow *r)
{
    s_GAM_rangeCfg c;
    char buf[100];
    m_178->GetCfg(&c);
    switch (r->m_4) {
    case 4:
        c.m_10 = 1;
        c.m_14 = 1;
        c.m_4 = d->m_4c;
        c.m_8 = d->m_50;
        c.m_c = r->m_10;
        break;
    case 2:
        c.m_10 = 1;
        c.m_14 = 1;
        c.m_4 = d->m_40;
        c.m_8 = d->m_44;
        c.m_c = r->m_c;
        break;
    case 1:
        c.m_14 = g_1071bae8 < d->m_38 - d->m_34 ? 10 : 1;
        c.m_10 = 10;
        c.m_4 = d->m_34;
        c.m_8 = d->m_38;
        c.m_c = r->m_8;
        break;
    }
    m_178->SetCfg(&c);
    switch (r->m_4) {
    case 4:
        GAM_SPrintf(buf, "%d", r->m_10);
        break;
    case 2:
        GAM_SPrintf(buf, "%d", r->m_c);
        break;
    case 1:
        GAM_SPrintf(buf, "%02d:%02d", r->m_8 / 60, r->m_8 % 60);
        break;
    default:
        buf[0] = 0;
        break;
    }
    m_17c->SetText(buf);
}

struct s_GAM_vtx { float x, y, z, rhw; unsigned long col; float u, v; };
struct s_GAM_quadW {
    float x0, y0, x1, y1, u0, v0, u1, v1;
    unsigned long col;
    s_GAM_vtx *buf;
    unsigned int *num;
};
void GAM_AddQuadW(s_GAM_quadW *q, float s);         // 0x10112e70
struct s_GAM_gameS { int _00[0x3d]; int *m_f4; };
extern s_GAM_gameS *g_107c0fa0;
extern float g_10777380;

// STUB: GAME 0x101162a0 float global stored then reloaded for the compare
void GAM_DrawFade(float dt)
{
    unsigned int n;
    s_GAM_quadW q;
    s_GAM_vtx v[6];
    if (*g_107c0fa0->m_f4 == 2) {
        g_10777380 += dt;
        if (g_10777380 > 0.0f) {
            n = 0;
            q.num = &n;
            q.buf = v;
            q.u0 = 0.0f;
            q.v0 = 0.0f;
            q.u1 = 1.0f;
            q.v1 = 1.0f;
            q.x0 = 0.0f;
            q.y0 = 0.0f;
            q.x1 = g_1077748c->GetW();
            q.y1 = g_1077748c->GetH();
            float a = g_10777380 * 0.5f;
            if (a >= 1.0f)
                a = 1.0f;
            q.col = (int)(a * 255.0f) << 24;
            GAM_AddQuadW(&q, 1.0f);
            g_1077748c->DrawPrim(v, n / 3, 0x144, 4, 0, 3, 1, 1);
        }
    } else
        g_10777380 = 0.0f;
}

struct s_GAM_saveRec { int m_0; int m_4; int m_8; SYSTEMTIME m_c; int m_1c; int m_20; int m_24; };
class c_GAM_listSv {
public:
    unsigned int Count();                           // 0x1000dc90
    void Select(int a, int b);                      // 0x1000dca0
    int GetData(int i);                             // 0x1000ede0
};
class c_GAM_ctlSv {
public:
    void ClrFlag(unsigned int f);                   // 0x10001950
    void SetText(const char *s);                    // 0x10002ba0
    void SetTextW(const unsigned short *s);         // 0x10002c40
};
extern char g_1021e8fc[];
class c_GAM_saveSel {
public:
    int Select(unsigned int i);                     // 0x100dd920
    void SetShot(int a);                            // 0x100dda80
    int _00[0x5c];
    c_GAM_listSv *m_170;
    int _174[3];
    c_GAM_ctlSv *m_180;
    c_GAM_ctlSv *m_184;
    int m_188;
    c_GAM_ctlSv *m_18c;
    int _190[2];
    s_GAM_saveRec *m_198;
};

// STUB: GAME 0x100dd920 register choice, extra copy of the record pointer
int c_GAM_saveSel::Select(unsigned int i)
{
    unsigned short buf[0x1000];
    if (i < m_170->Count()) {
        m_170->Select(i, 1);
        int k = m_170->GetData(i);
        GAM_ZeroMem(buf, sizeof(buf));
        s_GAM_saveRec *t = &m_198[k];
        swprintf(buf, L"[%02d:%02d:%02d - %02d.%02d.%d]\n%s %s\n%s", t->m_c.wHour, t->m_c.wMinute, t->m_c.wSecond, t->m_c.wDay, t->m_c.wMonth, t->m_c.wYear, WTXT_Get(0x20dc),
                 WTXT_Get(m_198[k].m_20 + 0x20dd), WTXT_Get(m_198[k].m_8));
        m_180->SetTextW(buf);
        SetShot(m_198[k].m_0);
        m_18c->ClrFlag(0x40);
        m_184->ClrFlag(0x40);
        return 1;
    }
    m_170->Select(0xeeeeeeee, 1);
    m_180->SetText(g_1021e8fc);
    SetShot(-1);
    return 0;
}

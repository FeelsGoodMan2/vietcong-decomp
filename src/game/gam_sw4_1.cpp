// HUD drawing, adapter lists, console keys and option files.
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

// STUB: GAME 0x100f8c90 register choice, seps kept in ebp in the original
int GAM_SplitTokens(char *dst, char *src, char *seps)
{
    int tok = 0;
    int eq = 0;
    char c = *src;
    if (!c) {
        dst[0] = 0;
        dst[1] = 0;
        return 0;
    }
    int n = 0;
    for (; c; c = *++src) {
        char *s;
        for (s = seps; *s; s++)
            if (c == *s) {
                if (c == '=') {
                    if (eq)
                        continue;
                    eq = 1;
                }
                if (tok) {
                    n++;
                    *dst++ = 0;
                    tok = 0;
                }
                goto next;
            }
        *dst++ = c;
        tok = 1;
    next:;
    }
    if (tok)
        n++;
    *dst = 0;
    return n;
}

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

struct s_GAM_mod { char *m_0; int m_4; int m_8; int _0c; int m_10; int m_14; };
class c_GAM_modDlg {
public:
    int AddMod(s_GAM_mod *m, char *sel);            // 0x100f7b90
    int _00[0x42];
    c_GAM_list1 *m_108;
    c_GAM_list1 *m_10c;
    int _110[0x26];
    int m_1a8, m_1ac;
    void *m_1b0, *m_1b4;
};

// FUNCTION: GAME 0x100f7b90
int c_GAM_modDlg::AddMod(s_GAM_mod *m, char *sel)
{
    c_GAM_list1 *l;
    int *cnt;
    void **h;
    char *s;
    switch (m->m_10) {
    case 2:
        l = m_108;
        s = sel;
        cnt = &m_1a8;
        h = &m_1b4;
        break;
    case 1:
        l = m_10c;
        cnt = &m_1ac;
        h = &m_1b0;
        s = sel + 0x208;
        break;
    default:
        return 0;
    }
    if (GAM_HashAdd(*h, *cnt, m, -2))
        return 0;
    int i = l->AddItemB(m->m_8);
    l->SetData(i, *cnt);
    if (!GAM_StrCmpI(s, m->m_0))
        l->SetSel(i, 1);
    (*cnt)++;
    return 1;
}

extern int g_1071baf0;
extern int g_1071bb30;
class c_GAM_winR {
public:
    void GetPos(int *x, int *y);                    // 0x10003030
    void GetSize(int *w, int *h);                   // 0x10003010
    void Redraw();                                  // 0x10003170
    int Refresh();                                  // 0x100110c0
};
extern c_GAM_winR *g_1071bad4;

// FUNCTION: GAME 0x100e6860
void GAM_RedrawSides()
{
    if (g_1071baf0) {
        int x, y, w, h;
        g_1071bad4->GetPos(&x, &y);
        if (x) {
            w = g_1077748c->GetW();
            h = g_1077748c->GetH();
        }
        g_1077748c->Blit(0, 0, x, h, 1, 0, 0);
        int r = g_1071bb30 + x;
        if (r < w)
            g_1077748c->Blit(r, 0, w, h, 1, 0, 0);
        g_1071baf0--;
    }
    g_1071bad4->Refresh();
}

extern FILE *g_1071c0ec;

// FUNCTION: GAME 0x100eb910
void GAM_MMLog(char *fmt, ...)
{
    char buf[0x200];
    unsigned int t = GAM_GetTime();
    unsigned int ms = t % 1000;
    t /= 1000;
    unsigned int s = t % 60;
    t /= 60;
    unsigned int m = t % 60;
    t /= 60;
    va_list ap;
    va_start(ap, fmt);
    GAM_vsprintf(buf, fmt, ap);
    fprintf(g_1071c0ec, "%d %02d:%02d:%02d:%03d  %s\n", t / 24, t % 24, m, s, ms, buf);
    fflush(g_1071c0ec);
}

struct s_GAM_grRow { int m_0, m_4, m_8, m_c; };
struct s_GAM_grCell { int m_0, m_4, m_8, m_c, m_10; };
class c_GAM_gridW {
public:
    VV10(V0)
    virtual void V10();
    virtual int GetSel(); // +0x2c
    unsigned int Count();                           // 0x10017ed0
};
class c_GAM_gridOwner {
public:
    void Commit(int a);                             // 0x100fede0
    void GetRow(int i, int *a, int *b, int *c, s_GAM_grCell **d); // 0x100fefd0
    void GetRows(s_GAM_grRow **out, unsigned int *cnt); // 0x100ff0c0
    int _00[0x3f];
    c_GAM_gridW *m_fc;
    int _100[0x21];
    int m_184;
};

// FUNCTION: GAME 0x100ff0c0
void c_GAM_gridOwner::GetRows(s_GAM_grRow **out, unsigned int *cnt)
{
    s_GAM_grCell *c;
    Commit(m_fc->GetSel());
    unsigned int n = m_fc->Count();
    s_GAM_grRow *r = (s_GAM_grRow *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_grRow));
    for (unsigned int i = 0; i < n; i++) {
        GetRow(i, &r[i].m_0, &r[i].m_4, &r[i].m_8, &c);
        if (c->m_4 == 1)
            r[i].m_c = c->m_8;
        if (c->m_4 == 4)
            r[i].m_c = c->m_10;
        if (c->m_4 == 2)
            r[i].m_c = c->m_c;
    }
    m_184 = 0;
    *out = r;
    *cnt = n;
}

struct s_GAM_cfgRow { int _00[2]; void *m_8; };
class c_GAM_cfgDlg {
public:
    int Send(int msg, void *a, int b);              // 0x100027c0
    void Fill(void *h, int sel, int c);             // 0x100fe9b0
    void Select(int key, int b, int c);             // 0x100feac0
    int _00[0x5a];
    void *m_168;
    c_GAM_list1 *m_16c;
};

// FUNCTION: GAME 0x100feac0
void c_GAM_cfgDlg::Select(int key, int b, int c)
{
    s_GAM_cfgRow *r;
    if (key == -1)
        GAM_HashAt(m_168, 0, &key, 0);
    if (!GAM_HashGet(m_168, key, &r)) {
        for (unsigned int i = 0; i < m_16c->Count(); i++)
            if (m_16c->GetData(i) == key) {
                m_16c->SetSel(i, 1);
                Send(0x6610, r, 0);
                Fill(r->m_8, b, c);
                break;
            }
        GAM_HashDel(m_168, key);
    }
}

extern int g_10768750, g_10768754, g_10768758, g_1076875c;
extern float g_1077734c;
extern int g_1071d8c0[];
extern int g_10777324, g_10779294, g_10777350, g_10777354, g_10777358, g_10777344, g_10777340, g_10776d1c;
extern int g_10768544, g_1075ce1c, g_107632ec, g_1075cda0, g_1075cda4;
extern float g_10777430, g_10777434, g_10777438, g_10209624;
extern int g_10768760[11];
extern int g_10762afc, g_10777020;
inline void GAM_SetFade(double t)
{
    g_1077734c = (float)t;
    if ((float)fabs(t) < 0.05f) {
        g_10777438 = 0.0f;
        g_10777430 = 0.0f;
        g_10777434 = 0.0f;
    } else {
        g_10777430 = 0.0f;
        g_10777434 = 1e7f;
    }
}

// FUNCTION: GAME 0x10112940
void GAM_HudReset()
{
    g_10768754 = -1;
    g_10768758 = -1;
    g_1076875c = -1;
    memset(g_1071d8c0, 0, 16);
    g_10777324 = 0;
    g_10779294 = 0;
    g_10777350 = 0;
    g_10777354 = 0;
    g_10777358 = 0;
    g_10777344 = 0;
    g_10777340 = 0;
    g_10776d1c = 0;
    g_10768544 = 0;
    g_1075ce1c = 0;
    *(float *)&g_10768750 = 3.402823466e+38f;
    g_107632ec = 0;
    g_1075cda0 = 0;
    g_1075cda4 = 0;
    GAM_SetFade(0.0);
    memset(g_10768760, 0, sizeof(g_10768760));
    g_10762afc = 0;
    g_10209624 = -1.0f;
    g_10777020 = 0;
}

struct s_GAM_optDef { char *m_0; int _04[4]; int m_14; };
extern s_GAM_optDef g_102065d0[38];
struct s_GAM_opts { int _00[12]; char m_30[0x15]; char m_45[0x15]; char m_5a[0x40]; };
extern char g_1071c788[];

// STUB: GAME 0x100f9d50 register choice, string length stays in eax
int GAM_SaveServerOpts(s_GAM_opts *o)
{
    GAM_RegPath(g_1071c788, "Multiplayer");
    HKEY k = GAM_RegCreate(g_1071c788);
    if (!k)
        return 0;
    for (s_GAM_optDef *d = g_102065d0; d < &g_102065d0[38]; d++)
        GAM_RegSetDword(k, d->m_0, *(DWORD *)((char *)o + d->m_14));
    char buf[200];
    unsigned int i;
    char *s = o->m_30;
    unsigned int n = GAM_StrLen(s);
    if (!n)
        GAM_RegSetBin(k, "Password", (BYTE *)s, 0);
    else {
        for (i = 0; i < n; i++)
            buf[i] = s[i] ^ 0x1f;
        GAM_RegSetBin(k, "Password", (BYTE *)buf, n);
    }
    s = o->m_45;
    n = GAM_StrLen(s);
    if (!n)
        GAM_RegSetBin(k, "Admin password", (BYTE *)s, 0);
    else {
        for (i = 0; i < n; i++)
            buf[i] = s[i] ^ 0x1f;
        GAM_RegSetBin(k, "Admin password", (BYTE *)buf, n);
    }
    GAM_RegSetStr(k, "Server join message", o->m_5a);
    GAM_RegClose(k);
    return 1;
}

class c_GAM_winM {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Move(int x, int y); // +0x10
    void GetPos(int *x, int *y);                    // 0x10003030
    void GetSize(int *w, int *h);                   // 0x10003010
    void Redraw();                                  // 0x10003170
};
struct s_GAM_winItem { int m_0; int m_4; c_GAM_winM *m_8; };
class c_GAM_winArr {
public:
    int MoveAll(int x, int y, int gap, int rel);    // 0x100ea8a0
    s_GAM_winItem *At(unsigned int i)
    {
        if (i >= m_10)
            return 0;
        return m_8[i];
    }
    void GetRect(unsigned int i, int *x, int *y, int *w, int *h)
    {
        if (i < m_10) {
            m_8[i]->m_8->GetSize(w, h);
            m_8[i]->m_8->GetPos(x, y);
        }
    }
    int _00[2];
    s_GAM_winItem **m_8;
    int m_c;
    unsigned int m_10;
};

// FUNCTION: GAME 0x100ea8a0
int c_GAM_winArr::MoveAll(int x, int y, int gap, int rel)
{
    int off = 0;
    for (unsigned int i = 0; i < m_10; i++) {
        s_GAM_winItem *it = At(i);
        int px, py;
        it->m_8->GetPos(&px, &py);
        if (rel) {
            if (x != -0x8000)
                px += x;
            if (y != -0x8000)
                py += y;
        } else {
            if (x != -0x8000)
                px = x;
            if (y != -0x8000 && it->m_0 != 0x20010) {
                int rc[4];
                py = off + y;
                GetRect(i, &rc[0], &rc[1], &rc[2], &rc[3]);
                off += rc[3] + gap;
            }
        }
        it->m_8->Move(px, py);
        it->m_8->Redraw();
    }
    return 0;
}

struct s_GAM_recon {
    int _00[6];
    unsigned int m_18;
    int _1c[2];
    int m_24;
    int _28[0x16];
    unsigned int m_80;
    int _84[9];
    int m_a8;
};
class c_GAM_reconO {
public:
    int Grade(int a, int b, unsigned int c);        // 0x100e2b60
    int _00[0x78];
    s_GAM_recon *m_1e0;
};

// FUNCTION: GAME 0x100e2b60
int c_GAM_reconO::Grade(int a, int b, unsigned int c)
{
    s_GAM_recon *p = m_1e0;
    float f = 0.0f;
    float ka, kb, kc;
    if (p->m_80)
        f = (float)p->m_18 / (float)p->m_80;
    switch (a) {
    case 1:
        ka = 2.8f;
        break;
    case 2:
        ka = 3.5f;
        break;
    case 3:
        ka = 4.0f;
        break;
    default:
        ka = 2.0f;
        break;
    }
    switch (b) {
    case 0:
        kb = 1.25f;
        break;
    case 1:
        kb = 1.0f;
        break;
    case 2:
        kb = 0.9f;
        break;
    default:
        kb = 0.8f;
        break;
    }
    if (c < 30)
        kc = 0.5f;
    else if (c < 50)
        kc = 0.75f;
    else if (c < 75)
        kc = 1.0f;
    else
        kc = 1.25f;
    int r = (int)GAM_Trunc(kc * kb * ka * f);
    if (p->m_24)
        r++;
    if (r > 6 && p->m_a8 != 3)
        r = 6;
    return r;
}

extern float g_1020966c, g_10209670, g_10209674, g_10209680, g_107414b8, g_107414bc, g_107414c0;
struct s_GAM_hudTxt { short m_0; short m_2; char *m_4; int m_8; int m_c; float m_10; float m_14; };
extern s_GAM_hudTxt g_1071db90[];
extern int g_10777444, g_10776d18;

// FUNCTION: GAME 0x1011f3c0
void GAM_HudClock(char *t)
{
    g_1077748c->FontH(3);
    float y0 = g_10209680 * 10.0f + g_107414bc + g_10209674 - 1.0f;
    float h = g_10209670 + g_107414bc - 1.0f - y0;
    float y = (h - g_1077748c->FontH(3)) * 0.5f + y0;
    float x = g_107414b8 + g_1020966c - 1.0f - 15.0f;
    x -= g_1077748c->TextW(3, 1.0f, t);
    g_1071db90[g_10777444].m_0 = 0;
    g_1071db90[g_10777444].m_4 = t;
    g_1071db90[g_10777444].m_8 = 3;
    g_1071db90[g_10777444].m_10 = x;
    g_1071db90[g_10777444].m_14 = y;
    g_1071db90[g_10777444].m_c = g_10776d18;
    g_10777444++;
}

struct s_GAM_statP { int _00[2]; unsigned int m_8; int _0c[8]; int m_2c; };
struct s_GAM_stat { int _00[3]; int m_c; s_GAM_statP *m_10; unsigned int m_14; int _18[9]; int m_3c; };
extern s_GAM_stat *g_107632d4;
extern float g_102096d4, g_10768218, g_1076821c, g_10770d28;
int GAM_HudRect2(float x0, float y0, float x1, float y1, int col); // 0x10120530
int GAM_StatNext(int g);                            // 0x10121600
void GAM_StatRow(int i);                            // 0x10120a60

// FUNCTION: GAME 0x10122480
int GAM_StatRest()
{
    int n = 0;
    for (int i = 0; i < g_107632d4->m_c; i++)
        if (g_107632d4->m_10[i].m_8 >= g_107632d4->m_14 && !g_107632d4->m_10[i].m_2c)
            n++;
    if (n > 0) {
        GAM_HudRect2(g_10768218 + 1.0f, g_1076821c - 1.0f, g_10768218 + g_10770d28 - 1.0f, g_1076821c + g_102096d4 - 0.5f, g_107632d4->m_3c);
        float x = g_10768218;
        int first = 0;
        int k;
        do {
            k = GAM_StatNext(g_107632d4->m_14);
            if (k < 0)
                continue;
            if (!first) {
                first = 1;
                g_1076821c = g_1076821c + g_102096d4;
            }
            g_10768218 = x;
            GAM_StatRow(k);
            g_107632d4->m_10[k].m_2c = 1;
        } while (k >= 0);
        g_10768218 = x;
    }
    return 0;
}

extern int g_1071bac0, g_1071bafc, g_1071bb50;
struct s_GAM_rc {
    void Set(int a, int b, int c, int d)
    {
        x = a;
        y = b;
        w = c;
        h = d;
    }
    int x, y, w, h;
};
class c_GAM_skinW {
public:
    int GetMetric(int id, int *out);                // 0x10003320
};
class c_GAM_frame {
public:
    void Layout();                                  // 0x10110940
    int _00[5];
    int m_14, m_18, m_1c;
    c_GAM_skinW *m_20;
    int _24[0x44];
    s_GAM_rc m_134, m_144, m_154, m_164, m_174, m_184;
};

// STUB: GAME 0x10110940 store and load order of the rectangle fields
void c_GAM_frame::Layout()
{
    unsigned int b;
    m_20->GetMetric(0x16, (int *)&b);
    int w = g_1071bb50 * 2 + g_1071bac0 + 2;
    m_134.x = m_14 - w;
    m_134.w = w;
    m_134.h = m_18;
    m_154.x = 0;
    m_134.y = 0;
    m_154.y = m_18 - b;
    m_154.w = m_134.x + 1;
    m_154.h = b;
    m_144 = m_154;
    m_164.w = m_154.w;
    m_144.y = 0;
    m_164.x = 0;
    m_164.h = m_154.y - (b - 1) + 1;
    m_164.y = b - 1;
    m_184.w = m_14 - b;
    m_184.y = b / 2 + b * 4 - 3;
    m_184.x = b / 2;
    m_184.h = b;
    m_174.x = g_1071bb50 + 1;
    m_174.w = g_1071bac0;
    m_174.h = g_1071bafc;
    m_174.y = g_1071bb50 + 1;
}

struct s_GAM_plInit { int m_0; int m_4; float m_8; int m_c; };
struct s_GAM_dir { float x, y; };
class c_GAM_orbit {
public:
    void Update();                                  // 0x10111110
    float m_0, m_4, m_8;
    int _0c[6];
    float m_24, m_28, m_2c, m_30;
    int m_34;
    float m_38, m_3c;
};

// STUB: GAME 0x10111110 sine and cosine reloaded from the stack, copies through integer registers
void c_GAM_orbit::Update()
{
    s_GAM_dir d;
    if (m_2c > 12.566370964f) {
        float t = m_2c * 0.079577468f;
        m_2c = (t - GAM_Trunc(t)) * 12.566370964f;
    }
    if (m_2c > 6.283185482f) {
        float a = 10.995574951f - m_2c;
        d.y = GAM_fsin(a);
        d.x = GAM_fcos(a);
        m_4 = d.y;
        m_24 = (d.y + 1.0f) * m_30;
        m_38 = m_24;
        m_28 = d.x * m_30;
        m_0 = -d.x;
        m_3c = m_28;
    } else {
        float a = m_2c + 1.570796371f;
        d.y = GAM_fsin(a);
        d.x = GAM_fcos(a);
        m_0 = d.x;
        m_24 = d.y * m_30 - m_30;
        m_38 = m_24;
        m_28 = d.x * m_30;
        m_4 = -d.y;
        m_3c = m_28;
    }
}

extern float g_10770d30;
extern int g_1075cd78[9];
extern void *g_10723420;

inline void GAM_ClearMsg() { memset(g_10768760, 0, sizeof(g_10768760)); }

// STUB: GAME 0x10112760 mov ecx / xor eax order before the memset, zero not reused
void GAM_HudLoadTex()
{
    g_10770d30 = 256.0f;
    g_1075cd78[0] = g_1077748c->LoadTex("g\\textures\\hud\\hud_1", 9);
    g_1075cd78[1] = g_1077748c->LoadTex("g\\textures\\hud\\compass_body", 9);
    g_1075cd78[2] = g_1077748c->LoadTex("g\\textures\\hud\\compass_needle", 9);
    g_1075cd78[3] = g_1077748c->LoadTex("g\\textures\\hud\\HudBlood", 1);
    g_1075cd78[4] = g_1077748c->LoadTex("g\\textures\\hud\\THP_help", 9);
    g_1075cd78[5] = g_1077748c->LoadTex("g\\textures\\hud\\binocular", 5);
    g_1075cd78[6] = g_1077748c->LoadTex("g\\textures\\hud\\ammo_ico", 9);
    g_1075cd78[7] = g_1077748c->LoadTex("g\\textures\\hud\\hud_mp", 9);
    g_1075cd78[8] = g_1077748c->LoadTex("g\\textures\\hud\\vysec", 9);
    GAM_ClearMsg();
    g_10723420 = 0;
}

struct s_GAM_vtx { float x, y, z, rhw; unsigned long col; float u, v; };
struct s_GAM_quadW {
    float x0, y0, x1, y1, u0, v0, u1, v1;
    unsigned long col;
    s_GAM_vtx *buf;
    int *num;
};

// FUNCTION: GAME 0x10112e70
void GAM_AddQuadW(s_GAM_quadW *q, float s)
{
    s_GAM_vtx *v = &q->buf[*q->num];
    *q->num += 6;
    for (int i = 0; i < 6; i++) {
        v[i].col = q->col;
        v[i].z = 0.0f;
        v[i].rhw = 1.0f;
    }
    q->u0 *= s;
    q->v0 *= s;
    q->u1 *= s;
    q->v1 *= s;
    v->x = q->x0;
    v->y = q->y0;
    v->u = q->u0;
    v->v = q->v0;
    v++;
    v->x = q->x1;
    v->y = q->y0;
    v->u = q->u1;
    v->v = q->v0;
    v++;
    v->x = q->x0;
    v->y = q->y1;
    v->u = q->u0;
    v->v = q->v1;
    v++;
    v->x = q->x1;
    v->y = q->y0;
    v->u = q->u1;
    v->v = q->v0;
    v++;
    v->x = q->x1;
    v->y = q->y1;
    v->u = q->u1;
    v->v = q->v1;
    v++;
    v->x = q->x0;
    v->y = q->y1;
    v->u = q->u0;
    v->v = q->v1;
}

struct s_GAM_txtLine { unsigned short m_txt[0x66]; int m_cc; int m_d0; float m_d4; float m_d8; };
extern s_GAM_txtLine g_107414c8[];
extern int g_10777474;

// STUB: GAME 0x10122d30 sum of two products not factored in the original
int GAM_DrawTexts(float x, float y, float sx, float sy, float k, int font)
{
    g_1077748c->SetFilter(0);
    for (int i = 0; i < g_10777474; i++) {
        if (g_107414c8[i].m_cc == font) {
            g_1077748c->Print(sx * g_107414c8[i].m_d4 + x,
                              y + sy * g_107414c8[i].m_d8 + g_1077748c->FontH(g_107414c8[i].m_cc) * (1.0f - k) * sy / 2.0f,
                              g_107414c8[i].m_cc, sx, sy * k, g_107414c8[i].m_d0, g_107414c8[i].m_txt);
        } else
            g_1077748c->Print(sx * g_107414c8[i].m_d4 + x, sy * g_107414c8[i].m_d8 + y, g_107414c8[i].m_cc, sx, sy, g_107414c8[i].m_d0,
                              g_107414c8[i].m_txt);
    }
    return 0;
}

class c_GAM_radioW {
public:
    int GetPos(c_Vector3 *o);                       // 0x100cdd00
};
extern c_GAM_radioW g_106b4508;
class c_GAM_plyW {
public:
    c_Vector3 GetPos();                             // 0x1018b9a0
    int _00[0x32];
    int m_c8;
};
extern c_GAM_plyW *g_1080d458;
class c_GAM_speech {
public:
    c_Vector3 GetPos();                             // 0x1011a240
    int _00[3];
    unsigned long m_c;
    int _10[7];
    int m_2c;
    int _30[4];
    int m_40;
    c_GAM_plyW *m_44;
};

// FUNCTION: GAME 0x1011a240
c_Vector3 c_GAM_speech::GetPos()
{
    c_Vector3 v;
    s_SNDS_SpeechInfo in;
    if (!m_c) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1000.0f;
        return v;
    }
    SNDS_GetSpeechInfo(m_c, &in);
    if (m_44) {
        if (in.m_4 == 0x49)
            goto cam;
        if (m_2c & 2)
            return *g_1077748c->GetCam();
        return m_44->GetPos();
    }
    if (m_40)
        return *g_1077748c->GetCam();
    if (g_1080d458 && g_1080d458->m_c8 & 3)
        return *g_1077748c->GetCam();
    if (in.m_4 != 0x49 && !(m_2c & 1)) {
        if (m_2c & 2) {
        cam:
            return *g_1077748c->GetCam();
        }
        g_106b4508.GetPos(&v);
        return v;
    }
    return *g_1077748c->GetCam();
}

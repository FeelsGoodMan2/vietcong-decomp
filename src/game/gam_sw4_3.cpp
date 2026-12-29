// Player launchers, settings pages, quick fight options and compass.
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

extern int g_1071bbac, g_1071bbd4, g_1071bb6c, g_1071baac, g_1071baa8, g_1071bbd0, g_1071bae4;
extern void *g_1071bb00;

// FUNCTION: GAME 0x100e3fb0
int GAM_LoadSscList()
{
    s_BF_FindFile ff;
    char path[0x104];
    g_1071bbac = -1;
    g_1071bb00 = GAM_HashNew(GAM_HeapFree, 0);
    g_1071bbd4 = 0;
    g_1071bb6c = 0;
    g_1071baac = 0;
    g_1071baa8 = 0;
    if (g_1071bbd0)
        return 1;
    g_1071bae4 = -1;
    int n = 0;
    GAM_SPrintf(path, "%s\\*.%s", "Snd\\SSC", "ssc");
    char *s = BF_FindFirstFile(path, 0, &ff);
    while (s) {
        char *p = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(s) + 1);
        GAM_StrCpy(p, s);
        unsigned int l = GAM_GetFileName(path, s);
        for (unsigned int i = 0; i < l; i++)
            if (path[i] == '.')
                path[i] = 0;
        n++;
        GAM_HashAdd(g_1071bb00, n, p, -2);
        GAM_HashName(g_1071bb00, n, path);
        s = BF_FindNextFile(&ff);
    }
    g_1071bbd0 = 1;
    return 1;
}

int GAM_10110a50(int a, void *b, int c, int d);     // 0x10110a50
struct s_GAM_orbInit { void *m_0; float m_4; float m_8; int m_c; };
class c_GAM_orbitI {
public:
    c_GAM_orbitI *Init(s_GAM_orbInit *a);           // 0x10110c30
    void Update();                                  // 0x10111110
    void Load(void *a);                             // 0x10110f90
    float m_0, m_4, m_8;
    unsigned long m_c;
    void *m_10;
    int m_14, m_18, m_1c, m_20;
    float m_24, m_28, m_2c, m_30, m_34, m_38, m_3c, m_40, m_44, m_48, m_4c;
    unsigned int m_50;
};

// FUNCTION: GAME 0x10110c30
c_GAM_orbitI *c_GAM_orbitI::Init(s_GAM_orbInit *a)
{
    s_SNDS_PlayerInit in;
    m_18 = 0;
    m_1c = 0;
    m_14 = -1;
    m_20 = 0;
    m_34 = a->m_4;
    m_2c = GAM_Random(100) * 0.062831856f;
    m_30 = a->m_8;
    m_24 = 0.0f;
    m_28 = 0.0f;
    m_50 = GAM_GetTime();
    m_0 = 0.0f;
    m_4 = 0.0f;
    m_8 = 0.0f;
    m_44 = 0.0f;
    m_48 = 0.0f;
    m_4c = 1.0f;
    m_38 = 0.0f;
    m_3c = 0.0f;
    m_40 = 0.0f;
    Update();
    GAM_ZeroMem(&in, sizeof(in));
    in.m_0 = 8;
    in.m_4 = 2.0f;
    in.m_8 = GAM_10110a50;
    SNDS_Player_Create(&in, 0, &m_c);
    if (a->m_c) {
        s_SNDS_PlayerParams par;
        GAM_ZeroMem(&par, sizeof(par));
        par.m_4 = 0;
        par.m_0 = 5;
        SNDS_Player_SetParams(m_c, &par);
        par.m_4 = a->m_c;
        par.m_0 = 0x64;
        SNDS_Player_SetParams(m_c, &par);
    }
    m_10 = GAM_HashNew(GAM_HeapFree, 0);
    if (a->m_0)
        Load(a->m_0);
    return this;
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
inline void GAM_VmPick(s_GAM_vmDef *d, s_GAM_vmRow *r)
{
    if (d->m_58 & 1)
        r->m_4 = 1;
    else if (d->m_58 & 2)
        r->m_4 = 2;
    else
        r->m_4 = (unsigned char)d->m_58 & 4;
}
class c_GAM_vmDlg {
public:
    void Show(s_GAM_vmDef *d, s_GAM_vmRow *r);      // 0x100fe880
    void ShowVal(s_GAM_vmDef *d, s_GAM_vmRow *r);   // 0x100fe720
    int _00[0x5d];
    c_GAM_list1 *m_174;
};

// STUB: GAME 0x100fe880 register choice, low byte mask of the flags
void c_GAM_vmDlg::Show(s_GAM_vmDef *d, s_GAM_vmRow *r)
{
    int mask = 1;
    m_174->Clear();
    if (d->m_58 & 1 && (r->m_8 < d->m_34 || r->m_8 > d->m_38))
        r->m_8 = d->m_3c;
    if (d->m_58 & 2 && (r->m_c < d->m_40 || r->m_c > d->m_44))
        r->m_c = d->m_48;
    if (d->m_58 & 4 && (r->m_10 < d->m_4c || r->m_10 > d->m_50))
        r->m_10 = d->m_54;
    if (r->m_4 == -1)
        GAM_VmPick(d, r);
    else if (!(d->m_58 & r->m_4))
        GAM_VmPick(d, r);
    for (unsigned int i = 0; i < 3; i++) {
        if (d->m_58 & mask) {
            int k = m_174->AddItemB((int)WTXT_Get(0x1798 + i));
            m_174->SetData(k, mask);
            if (r->m_4 == mask) {
                m_174->SetSel(k, 1);
                ShowVal(d, r);
            }
        }
        mask <<= 1;
    }
}

struct s_GAM_snd4d {
    int Stop(int a, int b);                         // 0x10118c30
    int _00[16];
    int m_40, m_44, m_48;
};
extern s_GAM_snd4d g_10775d00[], g_1071d078[];
extern unsigned int g_10770d54, g_1071d06c;

// FUNCTION: GAME 0x10119f90
void GAM_SpeechPurge(int all)
{
    unsigned int i, k;
    for (i = 0; i < g_10770d54; i++)
        if (!g_10775d00[i].m_44 && !g_10775d00[i].m_40) {
            g_10775d00[i].Stop(1, 1);
            g_10770d54--;
            for (k = i; k < g_10770d54; k++)
                g_10775d00[k] = g_10775d00[k + 1];
            i--;
        }
    if (all)
        for (i = 0; i < g_1071d06c; i++)
            if (!g_1071d078[i].m_44 && !g_1071d078[i].m_40) {
                g_1071d078[i].Stop(1, 1);
                g_1071d06c--;
                for (k = i; k < g_1071d06c; k++)
                    g_1071d078[k] = g_1071d078[k + 1];
                i--;
            }
}

extern float g_10723310, g_10209660, g_10209664, g_10209668, g_10762b00, g_107414b8, g_107414bc, g_107414c0;
extern float g_1020966c, g_10209670, g_10209674, g_1020967c, g_10209680;

// FUNCTION: GAME 0x1011edb0
void GAM_ChatRect(float *a, float *b)
{
    unsigned int w = (unsigned int)g_10723310;
    if (w <= 640) {
        g_107414b8 = g_10762b00 + g_10209660;
        g_1020966c = w - g_10209660 * 2.0f;
    } else if (w <= 1024) {
        g_107414b8 = g_10209664 + g_10762b00;
        g_1020966c = w - g_10209664 * 2.0f;
    } else {
        g_107414b8 = g_10209668 + g_10762b00;
        g_1020966c = w - g_10209668 * 2.0f;
    }
    g_107414bc = (g_107414c0 - g_10209670) * 0.5f;
    a[0] = g_1020966c + g_107414b8 - g_1020967c - 1.0f;
    a[1] = g_10209674 + g_10209680 + g_107414bc - 1.0f;
    b[0] = g_1020966c + g_107414b8 - 1.0f;
    b[1] = g_10209680 * 10.0f + g_10209674 + g_107414bc - 1.0f;
}

extern char *g_102054b0[5];
class c_GAM_quickOpt {
public:
    int Save();                                     // 0x100e0520
    int _00[0x3c];
    c_GAM_list2 *m_f0;
    int _f4[3];
    c_GAM_list2 *m_100;
    int _104[3];
    c_GAM_list1 *m_110[5];
    c_GAM_list1 *m_124[5];
    int _138[0x4d];
    int m_26c;
};

// FUNCTION: GAME 0x100e0520
int c_GAM_quickOpt::Save()
{
    char path[0x104];
    GAM_RegPath(path, "QuickFight");
    HKEY k = GAM_RegCreate(path);
    if (!k)
        return 0;
    GAM_RegSetDword(k, "Side", m_26c);
    GAM_RegSetDword(k, "LevelID", *(int *)m_f0->GetData(m_f0->GetSel()));
    GAM_RegSetDword(k, "Difficulty", m_100->GetData(m_100->GetSel()));
    for (unsigned int i = 0; i < 5; i++) {
        GAM_SPrintf(path, "US %s", g_102054b0[i]);
        GAM_RegSetDword(k, path, m_110[i]->GetData(m_110[i]->GetSel()));
        GAM_SPrintf(path, "VC %s", g_102054b0[i]);
        GAM_RegSetDword(k, path, m_124[i]->GetData(m_124[i]->GetSel()));
    }
    GAM_RegClose(k);
    return 1;
}

int GAM_EnumServers(int *ids, unsigned int *n);     // 0x10126840
class c_GAM_srvSel {
public:
    int FindPos(unsigned int second, int id);       // 0x101065f0
    int _00[0x75];
    c_GAM_list2 *m_1d4, *m_1d8;
};

// STUB: GAME 0x101065f0 register and stack slot choice of the two id arrays
int c_GAM_srvSel::FindPos(unsigned int second, int id)
{
    unsigned int n, i, j, k;
    c_GAM_list2 *l;
    if (second)
        l = m_1d4;
    else
        l = m_1d8;
    GAM_EnumServers(0, &n);
    int *ids = new int[n];
    GAM_ZeroMem(ids, n * 4);
    GAM_EnumServers(ids, &n);
    unsigned int c = l->Count();
    int *cur = new int[c];
    for (i = 0; i < c; i++)
        cur[i] = l->GetData(i);
    for (i = 0; i < n; i++)
        if (ids[i] == id) {
            for (j = 0; j < c; j++)
                for (k = 0; k < n; k++)
                    if (cur[j] == ids[k] && i < k)
                        return j;
            delete ids;
            delete cur;
            return j;
        }
    return -1;
}

struct s_NSP_InputLevel;
__declspec(dllimport) int NSP_Client_TestInputLevel(void *d, unsigned long n, unsigned long a, unsigned long b, unsigned long c, unsigned long e, s_NSP_InputLevel *l);
struct s_GAM_voicePkt { void *m_0; unsigned int m_4; unsigned int m_8; };
extern s_GAM_voicePkt g_1071cee0[3];
extern int g_1071d01c, g_1071cc0c, g_1071cc08, g_1071cbe0;
class c_GAM_voiceDlg {
public:
    void Notify(int a, int msg, int b, int c);      // 0x1010ce40
    int _00[0x3c];
    int m_f0;
};

// FUNCTION: GAME 0x1010b970
void GAM_VoiceIn(void *d, unsigned int n, c_GAM_voiceDlg *g)
{
    int ok = 1;
    if (g_1071cc0c == 2)
        ok = NSP_Client_TestInputLevel(d, n >> 1, g->m_f0, 0x10, 0x89d, g_1071cc08, (s_NSP_InputLevel *)&g_1071cbe0);
    if (ok) {
        if (g_1071d01c == 3) {
            if (g_1071cee0[0].m_0) {
                HeapFree(g_1077774c, 0, g_1071cee0[0].m_0);
                g_1071cee0[0].m_0 = 0;
            }
            for (unsigned int i = 0; i < 2; i++)
                g_1071cee0[i] = g_1071cee0[i + 1];
            g_1071d01c--;
        }
        g_1071cee0[g_1071d01c].m_4 = n;
        g_1071cee0[g_1071d01c].m_0 = HeapAlloc(g_1077774c, 0, n);
        g_1071cee0[g_1071d01c].m_8 = GAM_GetTime() + 0xaf;
        GAM_CopyMem(g_1071cee0[g_1071d01c].m_0, d, n);
        g_1071d01c++;
        g->Notify(0, 0x80001002, 0, 0);
    } else
        g->Notify(0, 0x80001003, 0, 0);
}

class c_GAM_objective {
public:
    void Draw();                                    // 0x1011e630
    int m_0;
    int m_4[3];
    unsigned int m_10[3];
    unsigned int m_1c;
    int m_20;
};

// FUNCTION: GAME 0x1011e630
void c_GAM_objective::Draw()
{
    unsigned short buf[0x100];
    if (!m_0)
        return;
    float y = g_1077748c->GetH() * 0.85f;
    float lh = g_1077748c->FontH(2);
    y -= lh * 3.0f + 20.0f;
    for (unsigned int i = 0; i < 3; i++) {
        if (m_4[i]) {
            if (m_1c > i)
                g_1077748c->Print(20.0f, y, 2, 1.0f, 1.0f, -1, WTXT_Get(m_4[i]));
            else if (m_1c == i && m_10[i] < 0xff) {
                wcscpy(buf, WTXT_Get(m_4[i]));
                buf[m_20] = 0;
                g_1077748c->Print(20.0f, y, 2, 1.0f, 1.0f, -1, buf);
            }
        }
        y += lh;
    }
}

extern float g_1075ca54, g_10777484, g_10777488;
extern int g_10763368;
extern unsigned short g_10768548[];

// FUNCTION: GAME 0x10115f60
void GAM_DrawFadeText()
{
    if (g_1075ca54 > 0.0f) {
        int a;
        if (g_1075ca54 < 0.5f)
            a = (int)(g_1075ca54 * 400.0f);
        else
            a = 200;
        a <<= 24;
        if (g_10763368)
            g_1077748c->Print((g_10777488 - g_1077748c->TextW(0, 1.0f, (char *)WTXT_Get(g_10763368))) * 0.5f, g_10777484 * 0.5f + 70.0f, 0, 1.0f, 1.0f,
                              a + 0xffffff, WTXT_Get(g_10763368));
        else
            g_1077748c->Print((g_10777488 - g_1077748c->TextW(0, 1.0f, (char *)g_10768548)) * 0.5f, g_10777484 * 0.5f + 70.0f, 0, 1.0f, 1.0f, a + 0xffffff,
                              g_10768548);
    }
}

struct s_GAM_genDef { char *m_0; int m_4; unsigned int m_8; int m_c; unsigned int m_10; int m_14; };
extern s_GAM_genDef g_10208aa0[11];
struct s_GAM_genOpt { int m_0[11]; };
extern s_GAM_genOpt g_1071cc20;
extern char g_1071cc4c[];
extern int g_1071d024;
void GAM_OptDefaults(s_GAM_genOpt *o);              // 0x1010ee80
HKEY GAM_RegOpen(char *p);                          // 0x10023910
int GAM_RegQuery(HKEY k, const char *n, BYTE *d, DWORD l); // 0x100238a0
class c_GAM_genPage {
public:
    void Reset(int def);                            // 0x1010f7d0
    int _00[0x3c];
    unsigned int m_f0;
    int *m_f4;
    int _f8[8];
    c_GAM_list1 **m_118;
};

// FUNCTION: GAME 0x1010f7d0
void c_GAM_genPage::Reset(int def)
{
    s_GAM_genOpt o;
    if (def)
        GAM_OptDefaults(&o);
    else {
        if (!g_1071d024) {
            GAM_OptDefaults(&g_1071cc20);
            GAM_RegPath(g_1071cc4c, "General settings");
            HKEY k = GAM_RegOpen(g_1071cc4c);
            if (k) {
                for (unsigned int i = 0; i < 11; i++) {
                    unsigned int *v = (unsigned int *)((char *)&g_1071cc20 + g_10208aa0[i].m_14);
                    GAM_RegQuery(k, g_10208aa0[i].m_0, (BYTE *)v, 4);
                    if (*v >= g_10208aa0[i].m_8)
                        *v = g_10208aa0[i].m_10;
                }
                GAM_RegClose(k);
                g_1071d024 = 1;
            }
        }
        o = g_1071cc20;
    }
    for (unsigned int n = 0; n < m_f0; n++) {
        m_f4[n] = *(int *)((char *)&o + g_10208aa0[n].m_14);
        if (m_118[n]) {
            unsigned int c = m_118[n]->Count();
            for (unsigned int j = 0; j < c; j++)
                if (m_f4[n] == m_118[n]->GetData(j)) {
                    m_118[n]->SetSel(j, 1);
                    break;
                }
        }
    }
}

struct s_GAM_vtx { float x, y, z, rhw; unsigned long col; float u, v; };
struct s_GAM_quadW {
    float x0, y0, x1, y1, u0, v0, u1, v1;
    unsigned long col;
    s_GAM_vtx *buf;
    unsigned int *num;
};
void GAM_AddQuadW(s_GAM_quadW *q, float s);         // 0x10112e70
extern int g_1075cd78[9];
class c_GAM_plyC {
public:
    c_Vector3 *GetPos();                            // 0x1018b9d0
};
void GAM_MapToScreen(int a, c_Vector3 *p, float s, float *out); // 0x10113e80

// FUNCTION: GAME 0x101140a0
void GAM_DrawMapIcon(int map, c_GAM_plyC *p, float a, int type)
{
    unsigned int n;
    float out[2];
    s_GAM_quadW q;
    s_GAM_vtx v[6];
    GAM_MapToScreen(map, p->GetPos(), 1.0f, out);
    n = 0;
    q.num = &n;
    q.buf = v;
    q.x0 = out[0] - 7.0f;
    q.y0 = out[1] - 7.0f;
    q.x1 = out[0] + 8.0f;
    q.y1 = out[1] + 8.0f;
    switch (type) {
    case 3:
        q.u0 = 138.0f;
        break;
    case 2:
        q.u0 = 121.0f;
        break;
    default:
        return;
    }
    q.v0 = 150.0f;
    q.u1 = q.u0 + 15.0f;
    q.v1 = 165.0f;
    if (a > 1.0f)
        a = 1.0f;
    q.col = (int)(a * 255.0f) << 23;
    GAM_AddQuadW(&q, 1.0f / 255.0f);
    g_1077748c->DrawPrim(v, n / 3, 0x144, 4, g_1075cd78[0], 3, 1, 1);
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
    void SetSlider(s_GAM_slider *s);                // 0x10013430
};
struct s_GAM_idVal { int m_0, m_4; };
struct s_GAM_optRow { int _00[2]; int m_8; int _0c[3]; };
class c_GAM_optPage {
public:
    void SetOpt(unsigned int i, s_GAM_idVal *v, unsigned int n, unsigned int cur); // 0x100fd200
    int _00[0x63];
    void **m_18c;
    int _190[0x9c];
    unsigned int m_400;
    s_GAM_optRow *m_404;
};

// STUB: GAME 0x100fd200 register rotation in the slider case
void c_GAM_optPage::SetOpt(unsigned int i, s_GAM_idVal *v, unsigned int n, unsigned int cur)
{
    char buf[20];
    if (i >= m_400)
        return;
    switch (m_404[i].m_8) {
    case 3: {
        c_GAM_widW *w = (c_GAM_widW *)m_18c[i];
        GAM_SPrintf(buf, "%d", cur);
        w->SetText(buf);
        break;
    }
    case 2: {
        s_GAM_slider s;
        GAM_ZeroMem(&s, sizeof(s));
        s_GAM_idVal r;
        r.m_4 = v->m_4;
        r.m_0 = v->m_0;
        s.m_14 = 1;
        s.m_0 = 1;
        s.m_18 = 1;
        s.m_c = r.m_4;
        s.m_8 = r.m_0;
        s.m_4 = 2;
        s.m_10 = cur;
        ((c_GAM_widW *)m_18c[i])->SetSlider(&s);
        break;
    }
    case 1: {
        c_GAM_list1 *l = (c_GAM_list1 *)m_18c[i];
        int k;
        unsigned int j;
        for (j = 0; j < n; j++) {
            GAM_SPrintf(buf, "%d", v[j].m_4);
            k = l->AddItemA((int)buf);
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

__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
class c_GAM_hradba {
public:
    int Check(unsigned long ver, int *err);         // 0x101115f0
    unsigned int FindBest();                        // 0x101114a0
};

// FUNCTION: GAME 0x101114a0
unsigned int c_GAM_hradba::FindBest()
{
    char name[0x104];
    WIN32_FIND_DATAA fd;
    char path[0x104];
    HANDLE h;
    while ((h = FindFirstFileA("hradba\\versions\\hradba*.cbf", &fd)) != INVALID_HANDLE_VALUE) {
        unsigned int best = 0;
        do {
            strcpy(name, fd.cFileName);
            COM_TXT_leave_filename(name);
            COM_TXT_CutFilenameExtension(name);
            if (strlen(name) == 11) {
                for (unsigned int i = 0; i < 5; i++)
                    if (name[6 + i] < '0' || name[6 + i] > '9')
                        goto next;
                unsigned int v = atoi(name + 6);
                if (v > best)
                    best = v;
            }
        next:;
        } while (FindNextFileA(h, &fd));
        FindClose(h);
        if (!best)
            break;
        if (Check(best, 0))
            return best;
        sprintf(path, "hradba\\versions\\HradBa%05d.cbf", best);
        SetFileAttributesA(path, 0x80);
        if (!DeleteFileA(path))
            break;
    }
    return 0;
}

class c_GAM_mapPin {
public:
    void Drag(float dx, float dy);                  // 0x1011af80
    int Project(float *ox, float *oy);              // 0x1011b960
    int _00[2];
    float m_8, m_c;
    int m_10;
};

// FUNCTION: GAME 0x1011af80
void c_GAM_mapPin::Drag(float dx, float dy)
{
    c_Vector3 p, d;
    s_bound b;
    m_8 += dx;
    m_c += dy;
    float w = g_1077748c->GetW() - 10;
    if (m_8 < 10.0f)
        m_8 = 10.0f;
    if (m_8 > w)
        m_8 = w;
    float h = g_1077748c->GetH() - 10;
    if (m_c < 10.0f)
        m_c = 10.0f;
    if (m_c > h)
        m_c = h;
    Project(&p.x, &p.y);
    COL_CFaces_GetSceneBoundFromCfaceList(&b);
    p.z = b.m[5] + 1.0f;
    d.x = 1.0f;
    d.y = 1.0f;
    d.z = b.m[4] - 1.0f - p.z;
    if (COL_GetLineFirstCollision(&p, &d, &dx, 1)) {
        m_10 = 1;
        return;
    }
    m_10 = 0;
}

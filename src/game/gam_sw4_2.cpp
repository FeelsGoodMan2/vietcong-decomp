// Mod lists, saves by date, console keys, HUD quads and server option files.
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

struct s_GAM_mod { char *m_0; int m_4; int m_8; int _0c; int m_10; int m_14; };
class c_GAM_modDlg {
public:
    int AddMod(s_GAM_mod *m, char *sel);            // 0x100f7b90
    int Fill(char *sel);                            // 0x100f7c40
    int _00[0x2e];
    void *m_b8;
    int _bc[0x13];
    c_GAM_list1 *m_108;
    c_GAM_list1 *m_10c;
    int _110[0x25];
    int m_1a4;
};
extern void *g_1071cba8;

// FUNCTION: GAME 0x100f7c40
int c_GAM_modDlg::Fill(char *sel)
{
    s_GAM_mod *e = 0;
    unsigned int n;
    int key;
    if (!GAM_HashNum(g_1071cba8, &n) && n) {
        int mask = (m_1a4 != 0) + 1;
        for (unsigned int i = 0; i < n; i++)
            if (!GAM_HashAt(g_1071cba8, i, &key, &e)) {
                if (e->m_14 & mask)
                    AddMod(e, sel);
                GAM_HashDel(g_1071cba8, key);
            }
        if (m_108->GetSel() == 0xeeeeeeee)
            m_108->SetSel(0, 1);
        if (m_10c->GetSel() == 0xeeeeeeee)
            m_10c->SetSel(0, 1);
        if (m_b8) {
            HeapFree(g_1077774c, 0, m_b8);
            m_b8 = 0;
        }
        return 1;
    }
    return 0;
}

struct s_GAM_saveRec { int m_0; int m_4; int m_8; SYSTEMTIME m_c; int _1c[2]; int m_24; };
class c_GAM_saveDlg {
public:
    int FillSaves(int type, s_GAM_saveRec *r, unsigned int n); // 0x100dd800
    int _00[0x5c];
    c_GAM_list2 *m_170;
};

// FUNCTION: GAME 0x100dd800
int c_GAM_saveDlg::FillSaves(int type, s_GAM_saveRec *r, unsigned int n)
{
    int cnt = 0;
    m_170->Clear();
    for (unsigned int i = 0; i < n; i++) {
        unsigned int pos = m_170->Count();
        for (unsigned int j = 0; j < m_170->Count(); j++) {
            FILETIME a, b;
            int k = m_170->GetData(j);
            SystemTimeToFileTime(&r[k].m_c, &a);
            SystemTimeToFileTime(&r[i].m_c, &b);
            if (CompareFileTime(&a, &b) < 0) {
                pos = j;
                break;
            }
        }
        if (r[i].m_24 == type) {
            int k = m_170->Insert(pos, r[i].m_4);
            m_170->SetData(k, i);
            cnt++;
        }
    }
    return cnt;
}

struct s_GAM_conCmd { char *m_0; int m_4; };
extern s_GAM_conCmd g_10205fa0[];
extern const s_GAM_conCmd g_101e8838;
int GAM_PLAY_SaveExists(int f);                     // 0x100cea50
class c_GAM_console {
public:
    int Exec(int id, char *arg, int star);          // 0x100e98b0
    int AddLine(char *s);                           // 0x100e9050
};

// FUNCTION: GAME 0x100e9050
int c_GAM_console::AddLine(char *s)
{
    int i, len, star, off;
    i = 0;
    if (g_10205fa0[i].m_0 == g_101e8838.m_0)
        goto end;
    while (1) {
        if (g_10205fa0[i].m_4 == g_101e8838.m_4)
            goto end;
        len = strlen(g_10205fa0[i].m_0);
        star = *s == '*';
        off = star;
        if (!star && *s == '?')
            off = 1;
        if (!_strnicmp(s + off, g_10205fa0[i].m_0, len)) {
            char c = s[off + len];
            if (c == '=' || c == ' ' || c == '[' || c == '(' || c == '\t' || !c)
                goto found;
        }
        i++;
        if (g_10205fa0[i].m_0 == g_101e8838.m_0)
            goto end;
    }
    goto end;
found:
    if (!star && *s == '?' && g_10205fa0[i].m_4 == 0x20030 && !GAM_PLAY_SaveExists(1))
        star = 1;
    Exec(g_10205fa0[i].m_4, s + off + len, star);
end:
    return 0;
}

struct s_GAM_host { void *m_0; int m_4, m_8, m_c, m_10; };
class c_GAM_hosts {
public:
    int OnHost(int ev, int b, int c, void *h);      // 0x10105140
    int _00[3];
    int m_c, m_10;
    s_GAM_host *m_14;
    void *m_18;
};

// FUNCTION: GAME 0x10105140
int c_GAM_hosts::OnHost(int ev, int b, int c, void *h)
{
    switch (ev) {
    case 1: {
        if (!m_14) {
            m_14 = (s_GAM_host *)HeapAlloc(g_1077774c, 0, 50 * sizeof(s_GAM_host));
            m_10 = 50;
            m_c = 0;
        } else if (m_c == m_10) {
            s_GAM_host *n = (s_GAM_host *)HeapAlloc(g_1077774c, 0, (m_10 + 50) * sizeof(s_GAM_host));
            GAM_CopyMem(n, m_14, m_10 * sizeof(s_GAM_host));
            if (m_14) {
                HeapFree(g_1077774c, 0, m_14);
                m_14 = 0;
            }
            m_14 = n;
            m_10 += 50;
        }
        s_GAM_host *r = &m_14[m_c];
        void *net = m_18;
        r->m_0 = h;
        NET_GetHostInfo_Int(net, h, "gamever", 0, &r->m_8);
        NET_GetHostInfo_Int(net, r->m_0, "uver", 0x60, &r->m_4);
        NET_GetHostInfo_Int(net, h, "numplayers", 0, &r->m_10);
        NET_GetHostInfo_Int(net, h, "maxplayers", 0, &r->m_c);
        m_c++;
        break;
    }
    }
    return 1;
}

class c_GAM_ctl {
public:
    unsigned long GetFlags();                       // 0x100019b0
    void SetHidden(int on);                         // 0x10002940
    unsigned int GetMode();                         // 0x1000a740
};
struct s_GAM_sndTest { int m_0[0x165]; };
int GAM_1010b670(int dev, s_GAM_sndTest *t, int *lvl); // 0x1010b670
extern int g_1071cbf4, g_1071cc1c, g_1071cc0c, g_10208994;
class c_GAM_sndPage {
public:
    int IsOn()
    {
        if (m_1b8->GetFlags() & 0x40)
            return 1;
        return m_1b8->GetMode() == 1;
    }
    void Refresh();                                 // 0x1010e5d0
    int _00[0x47];
    int m_11c, m_120, m_124;
    int _128[0x21];
    c_GAM_ctl *m_1ac;
    int _1b0[2];
    c_GAM_ctl *m_1b8, *m_1bc, *m_1c0;
    int _1c4[5];
    c_GAM_ctl *m_1d8;
};

// FUNCTION: GAME 0x1010e5d0
void c_GAM_sndPage::Refresh()
{
    int lvl;
    s_SNDS_SoundCapability cap;
    s_GAM_sndTest t;
    SNDS_TestSoundCapabilities(g_1077748c->GetWnd(), &cap, 0);
    GAM_1010b670(g_1071cbf4, &t, &lvl);
    m_1bc->SetHidden(lvl);
    if (cap.m_10 > 1)
        m_1c0->SetHidden(1);
    else
        m_1c0->SetHidden(0);
    if (!g_1071cc1c && cap.m_0)
        m_1b8->SetHidden(1);
    else
        m_1b8->SetHidden(0);
    if (g_1071cc0c == 2)
        m_1ac->SetHidden(1);
    else
        m_1ac->SetHidden(0);
    if (m_11c != g_1071cbf4 || m_120 != g_1071cc1c || m_124 != IsOn()) {
        if (g_10208994) {
            m_1d8->SetHidden(1);
            return;
        }
    }
    m_1d8->SetHidden(0);
}

struct s_GAM_txtOut { int m_0[3]; };
int GAM_GetTexts(int row, int grp, s_GAM_txtOut *out, unsigned int *cnt); // 0x100d1b70
class c_GAM_quickDlg {
public:
    void FillList(c_GAM_list1 *l, s_GAM_txtOut *t, unsigned int n, int sel); // 0x100e0370
    void FillTexts(int a, int b);                   // 0x100e0400
    int _00[0x44];
    c_GAM_list1 *m_110;
    int _114[4];
    c_GAM_list1 *m_124;
    int _128[0x52];
    int m_270;
};

// FUNCTION: GAME 0x100e0400
void c_GAM_quickDlg::FillTexts(int a, int b)
{
    unsigned int n;
    s_GAM_txtOut *t;
    m_110->Clear();
    n = 0;
    GAM_GetTexts(0, m_270, 0, &n);
    t = (s_GAM_txtOut *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_txtOut));
    GAM_GetTexts(0, m_270, t, &n);
    FillList(m_110, t, n, a);
    if (t)
        HeapFree(g_1077774c, 0, t);
    m_124->Clear();
    n = 0;
    GAM_GetTexts(1, m_270, 0, &n);
    t = (s_GAM_txtOut *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_txtOut));
    GAM_GetTexts(1, m_270, t, &n);
    FillList(m_124, t, n, b);
    if (t)
        HeapFree(g_1077774c, 0, t);
}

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
extern c_HUD_MenuS g_1071dad0;

// FUNCTION: GAME 0x1011aa80
void GAM_OpenVoteMenu()
{
    if (g_10768790.m_10) {
        if (g_10768790.m_0 == 0x64)
            g_10768790.Close();
        return;
    }
    g_1071dad0.Close();
    g_10768790.Open(0x64, 4);
    g_10768790.SetTitle(WTXT_Get(0x82a));
    g_10768790.AddItem(0x3e8, WTXT_Get(0x82b), 2, 0, 0);
    g_10768790.AddItem(0x3ea, WTXT_Get(0x82d), 3, 0, 0);
}

struct s_GAM_vtx { float x, y, z, rhw; unsigned long col; float u, v; };
struct s_GAM_quadW {
    float x0, y0, x1, y1, u0, v0, u1, v1;
    unsigned long col;
    s_GAM_vtx *buf;
    unsigned int *num;
};
void GAM_AddQuadW(s_GAM_quadW *q, float s);         // 0x10112e70
class c_GAM_sideOf {
public:
    int IsFriend(void *p);                          // 0x100c5b60
};
extern c_GAM_sideOf g_106adef0;
extern void *g_1080d458;
extern float g_10770d30;
extern int g_1075cd78[9];
class c_GAM_hudMark {
public:
    void Draw();                                    // 0x1011b1f0
    int m_0, m_4;
    float m_8, m_c;
    int m_10;
};

// FUNCTION: GAME 0x1011b1f0
void c_GAM_hudMark::Draw()
{
    unsigned int n;
    s_GAM_quadW q;
    s_GAM_vtx v[12];
    if (!m_0)
        return;
    q.num = &n;
    n = 0;
    q.buf = v;
    q.col = 0xffffffff;
    if (!g_1080d458)
        return;
    if (g_106adef0.IsFriend(g_1080d458)) {
        q.x0 = m_8 - 16.0f;
        q.y0 = m_c - 16.0f;
        q.x1 = m_8 + 16.0f;
        q.y1 = m_c + 16.0f;
        if (m_10) {
            q.u0 = 160.0f;
            q.v0 = 0.0f;
            q.u1 = 191.0f;
        } else {
            q.u0 = 192.0f;
            q.v0 = 0.0f;
            q.u1 = 223.0f;
        }
        q.v1 = 31.0f;
        GAM_AddQuadW(&q, 1.0f / g_10770d30);
    }
    if (n > 0)
        g_1077748c->DrawPrim(v, n / 3, 0x144, 4, g_1075cd78[0], 3, 1, 1);
}

// FUNCTION: GAME 0x1011bbc0
void GAM_HudBlood(float x, float y, float w, float h, unsigned long col)
{
    unsigned int n;
    s_GAM_quadW q;
    s_GAM_vtx v[6];
    n = 0;
    q.num = &n;
    q.buf = v;
    q.u0 = 0.0f;
    q.v0 = 0.0f;
    q.u1 = 1.0f;
    q.v1 = 1.0f;
    float hw = g_1077748c->GetW() * w * 0.5f;
    float hh = g_1077748c->GetH() * h * 0.5f;
    q.col = col;
    q.x0 = x - hw;
    q.y0 = y - hh;
    q.x1 = hw + x;
    q.y1 = hw + y;
    GAM_AddQuadW(&q, 1.0f);
    g_1077748c->SetState(1);
    g_1077748c->DrawPrim(v, n / 3, 0x144, 4, g_1075cd78[3], 3, 1, 1);
}

class c_GAM_hradba {
public:
    int Check(unsigned long ver, int *err);         // 0x101115f0
};

// FUNCTION: GAME 0x101115f0
int c_GAM_hradba::Check(unsigned long ver, int *err)
{
    unsigned long v;
    char path[0x104];
    sprintf(path, "hradba\\versions\\HradBa%05d.cbf", ver);
    if (err)
        *err = 11;
    if (!LOG_CopyFolderFromCbf(path, "_hb_folder", "hradba\\actual")) {
        if (err)
            *err = 1;
    } else if (CRPT_CheckCertificateFile("hradba\\actual\\hradba.dll", "hradba\\actual\\hradba.crf", "ini\\crpt\\hb_public.key", &v)) {
        if (v != ver) {
            if (err)
                *err = 2;
        } else if (CRPT_CheckCertificateFolder("hradba\\actual\\data\\*.*", "hradba\\actual\\data.crf", "ini\\crpt\\hbdata_public.key", &v)) {
            if (v == ver)
                return 1;
            if (err)
                *err = 3;
        } else if (err)
            *err = 6;
    } else if (err)
        *err = 5;
    return 0;
}

struct s_GAM_vtxC { float x, y, z, rhw; unsigned long col; };
extern s_GAM_vtxC g_107633f8[];
extern unsigned int g_10777440;
extern s_GAM_vtxC g_1075ce20[];
extern unsigned int g_1077745c;
extern s_GAM_vtxC g_1071e4f0[];
extern unsigned int g_10777470;
#define GAM_PUTV(a, n, X, Y) \
    a[n].x = X; \
    a[n].y = Y; \
    a[n].z = 0.0f; \
    a[n].rhw = 1.0f; \
    a[n].col = col; \
    n++;
#define GAM_PUTR(a, n) \
    GAM_PUTV(a, n, x0, y0) \
    GAM_PUTV(a, n, x1, y0) \
    GAM_PUTV(a, n, x1, y1) \
    GAM_PUTV(a, n, x0, y0) \
    GAM_PUTV(a, n, x1, y1) \
    GAM_PUTV(a, n, x0, y1)

// FUNCTION: GAME 0x1011eee0
void GAM_HudRect1(float x0, float y0, float x1, float y1, unsigned long col)
{
    GAM_PUTR(g_107633f8, g_10777440)
}

// FUNCTION: GAME 0x10120530
int GAM_HudRect2(float x0, float y0, float x1, float y1, unsigned long col)
{
    GAM_PUTR(g_1075ce20, g_1077745c)
    return 0;
}

// FUNCTION: GAME 0x10122a60
int GAM_HudRect3(float x0, float y0, float x1, float y1, unsigned long col)
{
    if (g_10777470 + 6 < 1000) {
        GAM_PUTR(g_1071e4f0, g_10777470)
        return 0;
    }
    return -1;
}

struct s_GAM_optDef { char *m_0; int _04[4]; int m_14; };
extern s_GAM_optDef g_102065d0[38];
struct s_GAM_opts { int _00[12]; char m_30[0x15]; char m_45[0x15]; char m_5a[0x40]; };
class c_GAM_srvPage {
public:
    void SaveFile(void *f);                         // 0x10101410
    int _00[0x74];
    s_GAM_opts m_1d0;
};

// FUNCTION: GAME 0x10101410
void c_GAM_srvPage::SaveFile(void *f)
{
    char a[0x400];
    char b[0x1000];
    for (s_GAM_optDef *d = g_102065d0; d < &g_102065d0[38]; d++)
        if (d != &g_102065d0[4] && d != &g_102065d0[11]) {
            GAM_SPrintf(a, "%s = %d\n", d->m_0, *(int *)((char *)&m_1d0 + d->m_14));
            BF_FileWrite(f, a, GAM_StrLen(a));
        }
    GAM_SPrintf(b, "%s = %s\n", "Password", m_1d0.m_30);
    BF_FileWrite(f, b, GAM_StrLen(b));
    GAM_SPrintf(b, "%s = %s\n", "Admin password", m_1d0.m_45);
    BF_FileWrite(f, b, GAM_StrLen(b));
    GAM_SPrintf(b, "%s = %s\n", "Server join message", m_1d0.m_5a);
    BF_FileWrite(f, b, GAM_StrLen(b));
}

class c_GAM_cfgFill {
public:
    int Send(int msg, void *a, int b);              // 0x100027c0
    void Show(int *r, int c);                       // 0x100fe880
    void Fill(void *h, int sel, int c);             // 0x100fe9b0
    int _00[0x5c];
    c_GAM_list1 *m_170;
    int _174[3];
    unsigned int m_180;
};

// FUNCTION: GAME 0x100fe9b0
void c_GAM_cfgFill::Fill(void *h, int sel, int c)
{
    int *e;
    int key;
    unsigned int n;
    m_170->Clear();
    if (sel == -1)
        GAM_HashAt(h, 0, &sel, 0);
    GAM_HashNum(h, &n);
    m_170->SetVisRows(m_180);
    for (unsigned int i = 0; i < n; i++) {
        GAM_HashAt(h, i, &key, &e);
        int k = m_170->AddItemA(*e);
        m_170->SetData(k, key);
        if (key == sel) {
            m_170->SetSel(k, 1);
            Send(0x6611, e, 0);
            Show(e, c);
        }
        GAM_HashDel(h, key);
    }
    m_170->GetData(m_170->GetSel());
}

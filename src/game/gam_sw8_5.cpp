// Assorted game functions, second pass (slice 8, part 5).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

class c_GAM_drv8 {
public:
    virtual void V0();
    virtual void V4();
    virtual void V8();
    virtual void Vc();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual HWND GetWnd(); // +0x60
    virtual HINSTANCE GetInst(); // +0x64
    virtual void V68();
    virtual void V6c();
    virtual c_Vector3 *GetCam(); // +0x70
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void GetScreen(float *x, float *y, float *w, float *h); // +0x84
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Vb8();
    virtual void Vbc();
    virtual void Vc0();
    virtual void Vc4();
    virtual void DrawPrim(void *v, unsigned int n, int fvf, int type, int tex, int a, int b, int c); // +0xc8
    virtual void Vcc();
    virtual void Vd0();
    virtual void Vd4();
    virtual void Vd8();
    virtual void Vdc();
    virtual void Ve0();
    virtual void Ve4();
    virtual void Ve8();
    virtual unsigned int FontH(int f); // +0xec
    virtual void Vf0();
    virtual void Vf4();
    virtual void Vf8();
    virtual void Print(float x, float y, int font, float sx, float sy, int col, char *fmt, ...); // +0xfc
    virtual float TextW(int f, float s, unsigned short *t); // +0x100
    virtual void V104();
    virtual void V108();
    virtual void V10c();
    virtual void V110();
    virtual void SetZ(int a); // +0x114
    virtual void V118();
    virtual void V11c();
    virtual void V120();
    virtual void V124();
    virtual void V128();
    virtual void V12c();
    virtual void V130();
    virtual void V134();
    virtual void V138();
    virtual void V13c();
    virtual void V140();
    virtual void V144();
    virtual void V148();
    virtual void V14c();
    virtual void V150();
    virtual void V154();
    virtual void V158();
    virtual void V15c();
    virtual void V160();
    virtual void V164();
    virtual void V168();
    virtual void V16c();
    virtual void V170();
    virtual void V174();
    virtual void V178();
    virtual void V17c();
    virtual void V180();
    virtual void V184();
    virtual void V188();
    virtual void V18c();
    virtual void V190();
    virtual void V194();
    virtual int LoadTex(char *n, int f); // +0x198
    virtual void FreeTex(int t); // +0x19c
    virtual void V1a0();
    virtual void V1a4();
    virtual void V1a8();
    virtual void V1ac();
    virtual void V1b0();
    virtual void V1b4();
    virtual void V1b8();
    virtual void V1bc();
    virtual void V1c0();
    virtual void V1c4();
    virtual void V1c8();
    virtual void V1cc();
    virtual void V1d0();
    virtual void V1d4();
    virtual void V1d8();
    virtual void V1dc();
    virtual void V1e0();
    virtual void V1e4();
    virtual void V1e8();
    virtual void V1ec();
    virtual void V1f0();
    virtual void V1f4();
    virtual void V1f8();
    virtual void V1fc();
    virtual void V200();
    virtual void V204();
    virtual void V208();
    virtual void V20c();
    virtual void V210();
    virtual void V214();
    virtual void V218();
    virtual void V21c();
    virtual void V220();
    virtual void V224();
    virtual void V228();
    virtual void V22c();
    virtual void V230();
    virtual void V234();
    virtual void V238();
    virtual void V23c();
    virtual void V240();
    virtual void V244();
    virtual void V248();
    virtual void V24c();
    virtual void V250();
    virtual void V254();
    virtual void V258();
    virtual void V25c();
    virtual void V260();
    virtual void V264();
    virtual void V268();
    virtual void V26c();
    virtual void V270();
    virtual void V274();
    virtual void V278();
    virtual void V27c();
    virtual void V280();
    virtual void V284();
    virtual void V288();
    virtual void V28c();
    virtual void V290();
    virtual void V294();
    virtual void V298();
    virtual void V29c();
    virtual void V2a0();
    virtual void V2a4();
    virtual void V2a8();
    virtual void V2ac();
    virtual void V2b0();
    virtual void V2b4();
    virtual void V2b8();
    virtual void V2bc();
    virtual void V2c0();
    virtual void V2c4();
    virtual void V2c8();
    virtual void V2cc();
    virtual void SetPiece(int h, void *p, float r, int c); // +0x2d0
    virtual void V2d4();
    virtual void V2d8();
    virtual void DelPiece(int h); // +0x2dc
};
extern c_GAM_drv8 *g_1077748c;

struct s_GAM_mat8 { float m[4][4]; };
inline c_Vector3 GAM_MatPos8(s_GAM_mat8 *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
struct s_GAM_xf8 { float m_0[3]; float m_c[3]; float m_18[3]; };
class c_GAM_node8 {
public:
    void GetWorld(s_GAM_mat8 *m);                   // 0x10032ee0
    void Remove(void *child);                       // 0x10042730
    void SetX(float v) { m_5c->m_0[0] = v; m_64 |= 4; }
    void SetY(float v) { m_5c->m_0[1] = v; m_64 |= 4; }
    void SetZ(float v) { m_5c->m_0[2] = v; m_64 |= 4; }
    void SetRotX(float v) { m_5c->m_c[0] = v; m_64 |= 4; }
    void SetRotY(float v) { m_5c->m_c[1] = v; m_64 |= 4; }
    void SetRotZ(float v) { m_5c->m_c[2] = v; m_64 |= 4; }
    void SetPos(c_Vector3 p) { *(c_Vector3 *)m_5c->m_0 = p; m_64 |= 4; }
    void SetRot(const c_Vector3 &r) { m_5c->m_c[0] = r.x; m_5c->m_c[1] = r.y; m_5c->m_c[2] = r.z; m_64 |= 4; }
    void SetScale(float x, float y, float z) { m_5c->m_18[0] = x; m_5c->m_18[1] = y; m_5c->m_18[2] = z; m_64 |= 0xc; }
    c_Vector3 WorldPos()
    {
        s_GAM_mat8 w;
        GetWorld(&w);
        return GAM_MatPos8(&m_c);
    }
    int _00[3];
    s_GAM_mat8 m_c;
    int _4c[4];
    s_GAM_xf8 *m_5c;
    int m_60;
    int m_64;
    int _68[6];
    struct s_kid { int m_0; } *m_80;
};

__declspec(dllimport) int DWNLD_Init();
__declspec(dllimport) void DWNLD_Exit();
struct s_DWNLD_FileParams { int m_0, m_4, m_8; int (*m_c)(int a, int b, void *o); void *m_10; };
__declspec(dllimport) void *DWNLD_GetHttpFile(char *file, char *url, s_DWNLD_FileParams *p);
__declspec(dllimport) void CNS_AddTxtSysTime(char *t);
__declspec(dllimport) void COM_AddToLogFile(char *file, char *t);
__declspec(dllimport) void COM_CreateDirForFile(char *file);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *f);
struct INP_Mouse { float m_0, m_4, m_8, m_c, m_10, m_14; int _18[10]; int m_40, m_44, m_48, m_4c; };
__declspec(dllimport) INP_Mouse *INP_GetMouseState();
struct s_NOD;
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) int SCR_LoadScript(char *name);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long f);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);

struct s_GAM_saveInf { int m_0[3]; SYSTEMTIME m_c; int m_1c[3]; };
int GAM_SaveList(s_GAM_saveInf *l, unsigned int *cnt, int a); // 0x100ce7c0
inline unsigned __int64 GAM_TimeNum(unsigned short y, unsigned short mo, unsigned short d, unsigned short h,
    unsigned short mi, unsigned short s, unsigned short ms)
{
    return (((((((unsigned __int64)y * 12 + mo) * 31 + d) * 24 + h) * 60 + mi) * 60 + s) * 1000) + ms;
}

// FUNCTION: GAME 0x100ceb50
int GAM_NewestSave()
{
    unsigned int cnt = 0;
    int best;
    GAM_SaveList(0, &cnt, 1);
    if (!cnt)
        return -1;
    s_GAM_saveInf *l = (s_GAM_saveInf *)HeapAlloc(g_1077774c, 0, cnt * sizeof(s_GAM_saveInf));
    GAM_SaveList(l, &cnt, 1);
    unsigned __int64 mx = 0;
    for (unsigned int i = 0; i < cnt; i++) {
        unsigned __int64 t = GAM_TimeNum(l[i].m_c.wYear, l[i].m_c.wMonth, l[i].m_c.wDay, l[i].m_c.wHour,
            l[i].m_c.wMinute, l[i].m_c.wSecond, l[i].m_c.wMilliseconds);
        if (t > mx) {
            mx = t;
            best = i;
        }
    }
    if (!mx)
        return -1;
    if (l)
        HeapFree(g_1077774c, 0, l);
    return best;
}

int GAM_101122f0(int a, int b, void *o);            // 0x101122f0
class c_GAM_updChk {
public:
    void Tick(float dt);                            // 0x10112140
    void Finish();                                  // 0x101125f0
    void ReadInfo();                                // 0x101123b0
    int m_0, m_4, m_8;
    float m_c, m_10;
    int m_14;
    void *m_18;
};

// STUB: GAME 0x10112140 shared m_0 = 0 block placed in the other case
void c_GAM_updChk::Tick(float dt)
{
    switch (m_0) {
    case 5:
        m_18 = 0;
        DWNLD_Exit();
        if (m_4) {
            Finish();
            return;
        }
        CNS_AddTxtSysTime("HB update check: new version download failed");
        COM_AddToLogFile("hradba\\hb_updatechecks.txt", "Info: new version download failed");
        if (m_c > 0.0f)
            m_0 = 1;
        else
            m_0 = 0;
        break;
    case 3:
        m_18 = 0;
        DWNLD_Exit();
        if (m_4) {
            ReadInfo();
            return;
        }
        CNS_AddTxtSysTime("HB update check: failed to download info file");
        if (m_c > 0.0f)
            m_0 = 1;
        else
            m_0 = 0;
        break;
    case 1:
        m_c -= dt;
        if (m_c <= 0.0f) {
            char ver[32];
            char url[128];
            s_DWNLD_FileParams p;
            m_c = m_10;
            DWNLD_Init();
            COM_CreateDirForFile("hradba\\download\\version.dat");
            memset(&p, 0, sizeof(p));
            p.m_0 = sizeof(p);
            p.m_4 = 800;
            p.m_c = GAM_101122f0;
            p.m_10 = this;
            sprintf(ver, "%d", 0xc6);
            sprintf(url, "www.pterodon-download.com/hradba/version.%s", ver);
            m_18 = DWNLD_GetHttpFile("hradba\\download\\version.dat", url, &p);
            m_0 = 2;
        }
    }
}

struct s_GAM_optDef { int m_0; char *m_4; int m_8, m_c, m_10, m_14; };
extern s_GAM_optDef g_10208ab4[11];
inline void GAM_SetOpt(int i, int a, char *n, int id, int c, int d, int e)
{
    g_10208ab4[i].m_0 = a;
    g_10208ab4[i].m_4 = n;
    g_10208ab4[i].m_8 = id;
    g_10208ab4[i].m_c = c;
    g_10208ab4[i].m_10 = d;
    g_10208ab4[i].m_14 = e;
}

// FUNCTION: GAME 0x1010ec60
void GAM_InitOptDefs()
{
    GAM_SetOpt(0, 0, "Show hint windows", 0x1c9c, 2, 2, 1);
    GAM_SetOpt(1, 4, "Crosshair shape", 0x1c9e, 5, 4, 0);
    GAM_SetOpt(2, 0x18, "Crosshair color index", 0x1ca0, 5, 9, 0);
    GAM_SetOpt(3, 0x14, "Level of blood", 0x1ca2, 3, 0xe, 2);
    GAM_SetOpt(4, 0x1c, "Reality switch", 0x1ca4, 3, 0x11, 0);
    GAM_SetOpt(5, 0x20, "Whistle", 0x1ca6, 2, 0x14, 1);
    GAM_SetOpt(6, 8, "Aim switch", 0x1ca8, 2, 0x16, 0);
    GAM_SetOpt(7, 0xc, "Ingame menu mouse control", 0x1caa, 3, 0x18, 1);
    GAM_SetOpt(8, 0x10, "Check for updates", 0x1cac, 2, 0x1b, 1);
    GAM_SetOpt(9, 0x24, "Bayonet", 0x1cde, 2, 0x1d, 0);
    g_10208ab4[10].m_0 = 0x28;
}

struct s_GAM_cprop { int m_0; char *m_4; };
struct s_GAM_cnode8 { int _00[2]; char m_8[0x78]; s_GAM_cprop *m_80; };
void GAM_101c0500(int h);                           // 0x101c0500
class c_GAM_scrHelper8 {
public:
    int Set(s_GAM_cnode8 *n);                       // 0x100d2fe0
    void CallScript(int id);                        // 0x100d3140
    s_GAM_cnode8 *m_0;
    int m_4, m_8;
    float m_c;
};

// FUNCTION: GAME 0x100d2fe0
int c_GAM_scrHelper8::Set(s_GAM_cnode8 *n)
{
    char path[260];
    char name[260];
    char buf[256];
    memset(this, 0, sizeof(*this));
    m_0 = n;
    m_8 = 0;
    m_c = 1.0f;
    strcpy(name, n->m_80->m_4);
    strcpy(path, name);
    COM_TXT_CutFilenameExtension(path);
    strcat(path, ".scr");
    m_4 = SCR_LoadScript(path);
    if (!m_4) {
        COM_message("ScriptHelper '%s' error, script '%s'", m_0->m_8, name);
        return 0;
    }
    sprintf(buf, "ScriptHelper %s - %s", m_0->m_8, name);
    SCR_MakeException(0, 0xffff, m_4, (unsigned int)buf);
    GAM_101c0500(m_4);
    CallScript(1);
    return 1;
}

struct s_GAM_setA { int m_0, m_4; void *m_8; };
struct s_GAM_setB {
    int m_0;
    void *m_4;
    void Release()
    {
        s_GAM_setB *t = this;
        GFREE(m_4);
        if (t)
            HeapFree(g_1077774c, 0, t);
    }
};
class c_GAM_nodSet8 {
public:
    void Clear();                                   // 0x100d5a30
    int m_0;
    unsigned int m_4;
    s_NOD **m_8;
    void **m_c;
    void *m_10;
    s_GAM_setB **m_14;
    int _18[8];
    unsigned int m_38;
    s_GAM_setA *m_3c;
};

// FUNCTION: GAME 0x100d5a30
void c_GAM_nodSet8::Clear()
{
    for (unsigned int i = 0; i < m_38; i++) {
        s_GAM_setA *e = &m_3c[i];
        e->m_4 = 0;
        GFREE(e->m_8);
    }
    GFREE(m_3c);
    for (unsigned int j = 0; j < m_4; j++) {
        if (m_8[j])
            BES_ReleaseNOD(m_8[j]);
        if (m_14[j]) {
            m_14[j]->Release();
            m_14[j] = 0;
        }
        if (m_c && m_c[j]) {
            HeapFree(g_1077774c, 0, m_c[j]);
            m_c[j] = 0;
        }
    }
    GFREE(m_c);
    GFREE(m_14);
    GFREE(m_10);
    GFREE(m_8);
    m_4 = 0;
    memset(this, 0, sizeof(*this));
}

struct s_GAM_v2f { float x, y; };
extern s_GAM_v2f g_10204bb0[9];
class c_GAM_cellI {
public:
    void Tick(float dt);                            // 0x100d78b0
    int _00[9];
};
class c_GAM_cells8 {
public:
    void Load(c_Vector3 *p);                        // 0x100d7610
    int GetIdx(float x, float y)
    {
        unsigned int cx, cy;
        if (x < m_50 || y < m_54)
            return -1;
        if (m_44 > 0.0f) {
            cx = (int)((x - m_50) / m_44);
            cy = (int)((y - m_54) / m_44);
        } else {
            cy = 0;
            cx = 0;
        }
        if (cx >= m_60 || cy >= m_64)
            return -1;
        return m_60 * cy + cx;
    }
    int _00[17];
    float m_44;
    int _48[2];
    float m_50, m_54;
    int _58[2];
    unsigned int m_60, m_64;
    c_GAM_cellI *m_68;
};
extern c_GAM_cells8 g_106c7768;
void GAM_DebrisTick(float dt);                      // 0x100d61e0

// FUNCTION: GAME 0x100d8c00
void GAM_CellsTick(float dt)
{
    c_Vector3 cam = *g_1077748c->GetCam();
    for (int i = 0; i < 9; i++) {
        int k = g_106c7768.GetIdx(g_106c7768.m_44 * g_10204bb0[i].x + cam.x,
            g_106c7768.m_44 * g_10204bb0[i].y + cam.y);
        if (k >= 0)
            g_106c7768.m_68[k].Tick(dt);
    }
    GAM_DebrisTick(dt);
    c_Vector3 p = *g_1077748c->GetCam();
    g_106c7768.Load(&p);
}

extern int g_10778f4c;
extern int g_10778f50;
extern float g_10778f54;
extern float g_107774b8;

// FUNCTION: GAME 0x1012ab30
void GAM_DrawMouse()
{
    char buf[200];
    INP_Mouse *m = INP_GetMouseState();
    sprintf(buf, "X:%2.2f  Y:%2.2f  Z:%2.2f  rX:%2.2f  rY:%2.2f  rZ:%2.2f", m->m_0, m->m_4, m->m_8, m->m_c, m->m_10, m->m_14);
    g_1077748c->Print(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, buf);
    g_107774b8 += g_1077748c->FontH(g_10778f4c) * g_10778f54;
    sprintf(buf, "bA:%d  bB:%d  bC:%d  bD:%d", m->m_40, m->m_44, m->m_48, m->m_4c);
    g_1077748c->Print(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, buf);
    g_107774b8 += g_1077748c->FontH(g_10778f4c) * g_10778f54;
}

extern char g_106c9154[100];
extern char g_107188f4[100];
extern char g_106c4e4c[50][100];
extern char g_106c63e0[50][100];
extern char g_106c3020[256];
extern char g_106c2c0c[256];
extern char g_106c2c08;
extern int g_1071ba98;
void GAM_100dadb0();                                // 0x100dadb0
inline int ED_CmpCode(char *tab, char *enc, char *s)
{
    for (int j = 0; j < 100; j++) {
        if (!s[j])
        {
            if (enc[j] == 0)
                return 1;
            return 0;
        }
        if (!enc[j])
            return 0;
        if (tab[s[j]] != enc[j])
            return 0;
    }
    return 0;
}

// FUNCTION: GAME 0x100db220
BOOL CALLBACK ED_UserDlg(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(w)) {
        case 2:
            EndDialog(h, 0);
            return 1;
        case 1:
            GetWindowTextA(GetDlgItem(h, 0x4a6), g_106c9154, 99);
            GetWindowTextA(GetDlgItem(h, 0x4a7), g_107188f4, 99);
            for (int i = 0; i < g_1071ba98; i++)
                if (ED_CmpCode(g_106c3020, g_106c4e4c[i], g_106c9154) && ED_CmpCode(g_106c2c0c, g_106c63e0[i], g_107188f4)) {
                    g_106c2c08 = (char)i;
                    EndDialog(h, 1);
                    return 1;
                }
            MessageBoxA(h, "User registration failed.\nPlease insert valid user name and password.", "Error", MB_ICONHAND);
            return 1;
        }
        break;
    case WM_INITDIALOG:
        GAM_100dadb0();
        g_1071ba98 = 0;
        void *f = BF_FileOpen("dev\\gameu.dat", 0x80000000);
        if (f) {
            BF_FileRead(f, &g_1071ba98, 4);
            BF_FileRead(f, g_106c4e4c, 5000);
            BF_FileRead(f, g_106c3020, 256);
            BF_FileRead(f, g_106c63e0, 5000);
            BF_FileRead(f, g_106c2c0c, 256);
            BF_FileClose(f);
        }
        SetFocus(GetDlgItem(h, 0x4a6));
        return 1;
    }
    return 0;
}

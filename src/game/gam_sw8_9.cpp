// Assorted game functions, second pass (slice 8, part 9).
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

// FUNCTION: GAME 0x100eaa50
int GAM_StrToInt(char *s)
{
    int base = 10;
    int r = 0;
    int i = 0;
    int len = strlen(s) + 1;
    char *b = new char[len];
    b = _strupr(strcpy(b, s));
    while (b[i] == '0')
        i++;
    if (b[i] == 'X') {
        base = 16;
        i++;
    } else if (b[len - 2] == 'B') {
        base = 2;
        b[len - 2] = 0;
    }
    if (b[len - 2] == 'O') {
        base = 8;
        b[len - 2] = 0;
    }
    for (; b[i]; i++) {
        char c = b[i];
        switch (base) {
        case 16:
            if (c < '0' || (c > '9' && c < 'A') || c > 'F')
                goto err;
            if (c > '9')
                c -= 7;
            break;
        case 10:
            if (c < '0' || c > '9')
                goto err;
            break;
        case 8:
            if (c < '0' || c > '7')
                goto err;
            break;
        case 2:
            if (c < '0' || c > '1')
                goto err;
            break;
        }
        r = r * base + c - '0';
    }
    delete b;
    return r;
err:
    SetLastError(-1);
    return -1;
}

__declspec(dllimport) int COM_RemoveDirectory(char *d);
__declspec(dllimport) void CNS_AddTxtSysTime(char *t);
class c_GAM_hradba {
public:
    int Init(int a);                                // 0x10111720
    int InitVer(unsigned long ver);                 // 0x101118a0
    int Check(unsigned long ver, int *err);         // 0x101115f0
    unsigned long FindBest();                       // 0x101114a0
    int Load(int *err);                             // 0x10111300
    int Start(int flags);                           // 0x10111fb0
    int Clean(int *err)
    {
        int r = COM_RemoveDirectory("hradba\\actual");
        if (err)
            *err = r;
        return r == 0 || r == -5;
    }
    void Unload()
    {
        if (m_8) {
            m_c = 0;
            FreeLibrary(m_8);
            m_8 = 0;
        }
        m_0 = 0;
    }
    unsigned long m_0;
    int m_4;
    HMODULE m_8;
    int m_c;
};

// FUNCTION: GAME 0x10111720
int c_GAM_hradba::Init(int a)
{
    int err;
    char msg[256];
    if (!Clean(&err)) {
        sprintf(msg, "HradBa init failed: cannot delete 'Hradba\\Actual' folder [%d]", err);
        CNS_AddTxtSysTime(msg);
        return 0;
    }
    m_0 = FindBest();
    if (!m_0) {
        CNS_AddTxtSysTime("HradBa init failed: no valid version found");
        return 0;
    }
    if (m_0 < 0xca) {
        sprintf(msg, "HradBa init failed: this engine version requires higher HradBa version ( found: %d req.: %d", m_0, 0xca);
        CNS_AddTxtSysTime(msg);
        m_0 = 0;
        return 0;
    }
    if (!Load(0)) {
        CNS_AddTxtSysTime("HradBa init failed: cannot load HradBa.dll");
        m_0 = 0;
        return 0;
    }
    m_4 = 1;
    if (!a)
        m_4 = 3;
    if (!Start(m_4)) {
        Unload();
        CNS_AddTxtSysTime("HradBa init failed: Init_DLL failed");
        return 0;
    }
    sprintf(msg, "HradBa initialized, version %d", m_0);
    CNS_AddTxtSysTime(msg);
    return 1;
}

// FUNCTION: GAME 0x101118a0
int c_GAM_hradba::InitVer(unsigned long ver)
{
    int err;
    char msg[128];
    char txt[256];
    char del[256];
    if (!Clean(&err)) {
        sprintf(del, "HradBa init failed: cannot delete 'Hradba\\Actual' folder [%d]", err);
        CNS_AddTxtSysTime(del);
        return 0;
    }
    if (!Check(ver, &err)) {
        sprintf(txt, "HradBa init failed: no valid version found, reason %d", err);
        CNS_AddTxtSysTime(txt);
        return 1;
    }
    if (!Load(&err)) {
        sprintf(txt, "HradBa init failed: cannot load HradBa.dll, reason %d", err);
        CNS_AddTxtSysTime(txt);
        m_0 = 0;
        return 0;
    }
    m_4 = 2;
    if (!Start(2)) {
        Unload();
        CNS_AddTxtSysTime("HradBa init failed: Init_DLL failed");
        return 0;
    }
    m_0 = ver;
    sprintf(msg, "HradBa initialized, version %d", ver);
    CNS_AddTxtSysTime(msg);
    return 2;
}

struct s_SNDS_SoundParams { int _00[2]; float m_8, m_c, m_10, m_14; };
__declspec(dllimport) int SNDS_GetSoundInfo(unsigned long id, s_SNDS_SoundParams *p);
__declspec(dllimport) int SNDS_Player_Stop(unsigned long p);
__declspec(dllimport) int SNDS_Player_RenderFrame(unsigned long p);
__declspec(dllimport) int SNDS_PlaySound(unsigned long p, unsigned long id, void *o, unsigned long a, unsigned long b,
    unsigned long c, unsigned long d, unsigned long e);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long f);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
unsigned int GAM_10023a30();                        // 0x10023a30
unsigned int GAM_Random(unsigned int n);            // 0x10023ce0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
struct s_GAM_musSnd { unsigned long m_0; int m_4; unsigned int m_8, m_c, m_10; int m_14, m_18; float m_1c, m_20; };
int GUI_HashAdd(void *h, int key, void *rec, int t); // 0x10023af0
int GUI_HashFind(void *h, unsigned int *out);       // 0x10023be0
int GUI_HashAt(void *h, int i, unsigned long *key, s_GAM_musSnd **out); // 0x10023b80
int GUI_HashDel(void *h, unsigned long k);          // 0x10023ba0
struct s_GAM_musHdr { int m_0; unsigned int m_4; int m_8, m_c; };
struct s_GAM_musRec { int m_0, m_4, m_8, m_c, m_10; };
class c_GAM_music {
public:
    int Load(char *name);                           // 0x10110f90
    int Update();                                   // 0x10110d80
    void Move();                                    // 0x10111110
    int _00[3];
    unsigned long m_c;
    void *m_10;
    unsigned int m_14;
    int m_18, m_1c;
    int m_20;
    int _24[2];
    float m_2c;
    int m_30;
    union { int m_34; float m_34f; };
    int _38[6];
    unsigned int m_50;
};

// FUNCTION: GAME 0x10110f90
int c_GAM_music::Load(char *name)
{
    s_GAM_musHdr hdr;
    s_GAM_musRec rec;
    s_SNDS_SoundParams inf;
    void *f = BF_FileOpen(name, 0x80000000);
    if (!f)
        return 0;
    if (BF_FileSize(f) < sizeof(hdr)) {
        BF_FileClose(f);
        return 0;
    }
    BF_FileRead(f, &hdr, sizeof(hdr));
    if (hdr.m_0 != 0x435353) {
        BF_FileClose(f);
        return 0;
    }
    m_34 = hdr.m_c;
    m_30 = hdr.m_8;
    for (unsigned int i = 0; i < hdr.m_4; i++) {
        BF_FileRead(f, &rec, sizeof(rec));
        s_GAM_musSnd *s = (s_GAM_musSnd *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_musSnd));
        GAM_ZeroMem(s, sizeof(s_GAM_musSnd));
        s->m_4 = rec.m_4;
        s->m_14 = rec.m_c;
        s->m_18 = rec.m_10;
        s->m_8 = rec.m_8;
        s->m_0 = rec.m_0;
        if (SNDS_GetSoundInfo(rec.m_0, &inf)) {
            s->m_1c = (inf.m_10 + inf.m_14) * 0.5f;
            s->m_20 = (inf.m_8 + inf.m_c) * 0.5f;
        }
        s->m_c = GAM_10023a30() - s->m_8;
        s->m_10 = GAM_Random(100);
        m_20++;
        GUI_HashAdd(m_10, m_20, s, -2);
    }
    BF_FileClose(f);
    return 1;
}

// FUNCTION: GAME 0x10110d80
int c_GAM_music::Update()
{
    unsigned int v;
    unsigned int cnt;
    if (m_18)
        return 0;
    unsigned long key;
    s_GAM_musSnd *s;
    if (m_1c)
        return 1;
    v = GAM_10023a30();
    int t = v;
    float w = (t - m_50) * 0.001f;
    m_2c += (w * m_34f);
    Move();
    if (!GUI_HashFind(m_10, &cnt) && cnt) {
        for (int i = 0; i < cnt; i++) {
            if (!GUI_HashAt(m_10, i, &key, &s)) {
                if (s->m_10 * s->m_8 / 100 + s->m_c + s->m_8 < t) {
                    if (s->m_4 & 1)
                        SNDS_PlaySound(m_c, s->m_0, this, key, 0, 0, 0, 0);
                    else
                        SNDS_PlaySound(m_c, s->m_0, this, key, 0, 0x80000000, 0, 0);
                    s->m_c = t;
                    s->m_10 = GAM_Random(100);
                }
                GUI_HashDel(m_10, key);
            }
        }
    }
    if (!(m_14 != -1 && t > m_14)) {
        m_50 = t;
        return SNDS_Player_RenderFrame(m_c);
    }
    m_14 = -1;
    m_18 = 1;
    SNDS_Player_Stop(m_c);
    return 0;
}

void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegOpen(char *path);                       // 0x10023910
int GAM_RegQuery(HKEY k, const char *name, void *data, DWORD len); // 0x100238a0
LONG GAM_RegClose(HKEY h);                          // 0x10023940
struct s_GAM_gfxCfg { float m_0, m_4, m_8; int m_c; float m_10; };
extern s_GAM_gfxCfg g_1071cdc8;
extern int g_1071d028;
extern char g_1071cf04[];
struct s_GUI_slideInfo { int _00[2]; float m_8; int _0c[2]; };
class c_GUI_slide8 {
public:
    void Get(s_GUI_slideInfo *o);                   // 0x10014c60
    int SetSlide(s_GUI_slideInfo *s);               // 0x10014b60
};
class c_GUI_check8 {
public:
    void SetMode(unsigned int v);                   // 0x1000a700
};
inline void GAM_GfxDefaults(s_GAM_gfxCfg *c)
{
    GAM_ZeroMem(c, sizeof(*c));
    c->m_0 = 1.0f;
    c->m_4 = 1.0f;
    c->m_8 = 0.5f;
    c->m_c = 1;
    c->m_10 = 0.5f;
}
class c_GAM_gfxDlg {
public:
    void SetValues(int def);                        // 0x101104e0
    int _00[0x3c];
    s_GAM_gfxCfg m_f0;
    int _104[7];
    c_GUI_slide8 *m_120, *m_124, *m_128, *m_12c;
    c_GUI_check8 *m_130;
};

// FUNCTION: GAME 0x101104e0
void c_GAM_gfxDlg::SetValues(int def)
{
    s_GUI_slideInfo s;
    if (def)
        GAM_GfxDefaults(&m_f0);
    else {
        if (!g_1071d028) {
            GAM_GfxDefaults(&g_1071cdc8);
            GAM_GetRegistryPath(g_1071cf04, "Graphics settings");
            HKEY k = GAM_RegOpen(g_1071cf04);
            if (k) {
                GAM_RegQuery(k, "Effect details", &g_1071cdc8.m_0, 4);
                GAM_RegQuery(k, "Player details", &g_1071cdc8.m_4, 4);
                GAM_RegQuery(k, "Graphics details", &g_1071cdc8.m_8, 4);
                GAM_RegQuery(k, "Grass grow", &g_1071cdc8.m_c, 4);
                GAM_RegQuery(k, "Gamma correction", &g_1071cdc8.m_10, 4);
                GAM_RegClose(k);
                g_1071d028 = 1;
            }
        }
        m_f0 = g_1071cdc8;
    }
    m_120->Get(&s);
    s.m_8 = m_f0.m_0;
    m_120->SetSlide(&s);
    m_124->Get(&s);
    s.m_8 = m_f0.m_4;
    m_124->SetSlide(&s);
    m_12c->Get(&s);
    s.m_8 = m_f0.m_10;
    m_12c->SetSlide(&s);
    m_128->Get(&s);
    s.m_8 = m_f0.m_8;
    m_128->SetSlide(&s);
    m_130->SetMode(m_f0.m_c != 0);
}

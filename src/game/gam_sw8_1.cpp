// Assorted game functions, second pass (slice 8, part 1).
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

__declspec(dllimport) void COM_SHM_InitPos(c_Vector3 *p);
__declspec(dllimport) float COM_SHM_IsLightActive(unsigned char a);
__declspec(dllimport) float COL_ColMat_GetEnvVisibility(c_Vector3 *a, c_Vector3 *b, float c);
__declspec(dllimport) void COM_LDR_Reinit(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_LDR_UpdAlpha(unsigned long a);
__declspec(dllimport) void COM_LDR_UpdPerc(float a);
__declspec(dllimport) void COM_LDR_UpdTxt(char *t);
__declspec(dllimport) void COM_LDR_IncRefCount();
__declspec(dllimport) void COM_LDR_DecRefCount();
__declspec(dllimport) void COM_LDR_DoRender(int a);
__declspec(dllimport) void COM_LDR_Start(unsigned long a, unsigned long b);
__declspec(dllimport) char *UTXT_GetFolder();
__declspec(dllimport) int SNDS_Music_StopAll();
__declspec(dllimport) int SNDS_GetEnvironment(unsigned long *a, unsigned long *b, float *c);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long f);
__declspec(dllimport) char *SCR_GetExecError(int a);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int a, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
struct s_COM_Flare { int m_0; c_Vector3 m_4; };
__declspec(dllimport) void COM_FLR_Release(s_COM_Flare *f);

// STUB: GAME 0x1011bfd0 register allocation
int GAM_DashPts(int x, int w, int y, int h, int d, int *px, int *py)
{
    int n = 0;
    int step = h - 2 * d;
    int xe = w - d;
    int ye = step + d;
    int len = xe > ye ? ye : xe;
    int cx = x;
    int cy = y;
    xe += x;
    ye += y;
    while (len > 0) {
        px[n] = cx;
        py[n] = cy;
        n++;
        cx += len;
        cy += len;
        px[n] = cx;
        py[n] = cy;
        n++;
        len = xe - cx;
        if (len > step)
            len = step;
        if (len + cy >= ye)
            cy = y + d;
    }
    px[n] = xe;
    py[n] = ye;
    n++;
    xe += d;
    ye += d;
    px[n] = xe;
    py[n] = ye;
    return n + 1;
}

// FUNCTION: GAME 0x1012dc40
void GAM_AxisRotMat(c_Vector3 *v, float a, s_GAM_mat8 *m)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    float t = 1.0f - c;
    float x = v->x;
    float y = v->y;
    float z = v->z;
    m->m[0][3] = 0.0f;
    m->m[1][3] = 0.0f;
    m->m[2][3] = 0.0f;
    m->m[3][3] = 1.0f;
    m->m[0][0] = x * x * t + c;
    m->m[0][1] = x * y * t + z * s;
    m->m[0][2] = x * z * t - y * s;
    m->m[1][0] = x * y * t - z * s;
    m->m[1][1] = y * y * t + c;
    m->m[1][2] = y * z * t + x * s;
    m->m[2][0] = x * z * t + y * s;
    m->m[2][1] = y * z * t - x * s;
    m->m[2][2] = z * z * t + c;
}

struct s_GAM_camSrc8 { c_Vector3 m_pos; int _0c[2]; float m_14; int _18[3]; c_Vector3 m_dir; };
extern s_GAM_camSrc8 g_10800a38;
extern int g_10778f4c;
extern int g_10778f50;
extern float g_10778f54;
extern float g_107774b8;
inline c_Vector3 V_Scale(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

// FUNCTION: GAME 0x1012bd00
void GAM_DrawAiVisib()
{
    c_Vector3 v = V_Scale(g_10800a38.m_dir, g_10800a38.m_14);
    COM_SHM_InitPos(g_1077748c->GetCam());
    g_1077748c->Print(10.0f, g_107774b8, 1, 1.0f, 1.0f, g_10778f50, "Ai visibility: %2.2f  SHM dir: %2.2f",
        COL_ColMat_GetEnvVisibility(&g_10800a38.m_pos, &v, 0.0f), COM_SHM_IsLightActive(0xff));
    g_107774b8 += g_1077748c->FontH(g_10778f4c) * g_10778f54;
}

void SC_FadeSoundPlayer(unsigned long a, float b, float c); // 0x101b9c20
void SC_SND_MusicStopFade(unsigned long a, unsigned long b); // 0x101bd810
int SC_FadeTo(int a, float b);                     // 0x101bf930
void GAM_1013c240(int a, int b, int c, int d);      // 0x1013c240
extern int g_10777f7c;
struct s_GAM_credIni { float m_x, m_y, m_w, m_h; char m_10, m_11; };
void GAM_10034a80(char *name, s_GAM_credIni *c);    // 0x10034a80
void GAM_PreReset();                                // 0x101b8b90
extern int g_10779274;
extern float g_10777644;
void GAM_1013beb0(int a, int b);                    // 0x1013beb0
int GAM_PlaySound5(unsigned long id);               // 0x101263f0
int GAM_100ceb50();                                 // 0x100ceb50
class c_GAM_plyM {
public:
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
};
struct s_GAM_mpPl8 { int _00[0x3d]; c_GAM_plyM *m_f4; };
s_GAM_mpPl8 *GAM_MpPl_1014b590(int id);             // 0x1014b590
struct s_GAM_plE { int _00[0x317]; int m_c5c; };
struct s_GAM_objDef { int m_0, m_4; char *m_8; char *m_c; int m_10, m_14; };
class c_GAM_endCam {
public:
    void Start(float a);                            // 0x10132500
    int m_0;
    s_GAM_plE *m_4;
    c_GAM_plyM *m_8;
    int m_c, m_10;
    int _14[3];
    int m_20;
    int m_24;
};
class c_GAM_misEnd {
public:
    void Tick2();                                   // 0x10135d00
    void Credits();                                 // 0x10135f00
    void Fail(s_GAM_objDef *d);                     // 0x10136010
    void Die(s_GAM_plE *p);                         // 0x101366e0
    int m_0, m_4, m_8;
    float m_c, m_10;
    int m_14, m_18, m_1c, m_20;
    struct { int m_24, m_28; char *m_2c; int m_30, m_34, m_38; } m_s;
    int m_3c;
    int _40[8];
    int m_60[0x72];
    int m_228;
    int _22c[2];
    float m_234;
    int _238[0x21];
    c_GAM_endCam m_2bc;
    int _2e4[0x1c];
    unsigned long m_354;
    int m_358;
    int _35c[6];
    char m_374[0x100];
};

// FUNCTION: GAME 0x10135d00
void c_GAM_misEnd::Tick2()
{
    switch (m_4) {
    case 2:
    case 7:
        m_14 = 9999;
        break;
    case 3:
        m_20 = 9999;
        break;
    case 5:
        m_228 = 9999;
        break;
    case 8:
        m_14 = 9999;
        SC_FadeSoundPlayer(0, 0.0f, 0.95f);
        SC_FadeSoundPlayer(5, 0.0f, 0.95f);
        SC_FadeSoundPlayer(1, 0.0f, 0.95f);
        SC_FadeSoundPlayer(2, 0.0f, 0.95f);
        SC_SND_MusicStopFade(0x21, 0x3b6);
        SC_FadeTo(1, 1.0f);
        m_234 = 1.1f;
        return;
    case 4:
    case 9:
        m_3c = 9999;
        break;
    }
    COM_LDR_Reinit(0, 0);
    COM_LDR_UpdAlpha(0xff);
    COM_LDR_UpdPerc(-1.0f);
    COM_LDR_UpdTxt("Releasing scene");
    COM_LDR_IncRefCount();
    COM_LDR_DoRender(1);
    COM_LDR_DoRender(1);
    COM_LDR_DoRender(1);
    COM_LDR_DecRefCount();
    g_10777f7c = 1;
    GAM_1013c240(0, 0, 0, 0);
}

// FUNCTION: GAME 0x10135f00
void c_GAM_misEnd::Credits()
{
    s_GAM_credIni c;
    char name[256];
    g_1077748c->GetScreen(&c.m_x, &c.m_y, &c.m_w, &c.m_h);
    float d;
    c.m_x += (d = c.m_h * 0.05f);
    c.m_w -= d * 2.0f;
    c.m_y += c.m_h * 0.15f;
    c.m_h *= 0.7f;
    c.m_y += g_1077748c->FontH(2);
    c.m_h -= g_1077748c->FontH(2) * 2;
    c.m_10 = 0x16;
    c.m_11 = 1;
    sprintf(name, "ini\\txt\\%s\\credits.ini", UTXT_GetFolder());
    GAM_10034a80(name, &c);
    GAM_PreReset();
    m_0 = 0;
    m_14 = 0;
    m_8 = 0;
    m_18 = 0;
    m_4 = 8;
}

// FUNCTION: GAME 0x10136010
void c_GAM_misEnd::Fail(s_GAM_objDef *d)
{
    g_10779274 = 1;
    g_10777644 = -0.3f;
    COM_LDR_Start(0, 0);
    GAM_1013beb0(1, 1);
    GFREE(m_s.m_2c);
    memset(&m_s, 0, sizeof(m_s));
    memset(m_60, 0, sizeof(m_60));
    m_4 = 4;
    m_0 = 1;
    m_3c = 0;
    m_s.m_24 = d->m_0;
    m_s.m_28 = d->m_4;
    m_s.m_2c = (char *)HeapAlloc(g_1077774c, 0, strlen(d->m_8) + 1);
    m_s.m_38 = d->m_14;
    strcpy(m_s.m_2c, d->m_8);
    m_s.m_34 = d->m_10;
    if (d->m_c)
        strcpy(m_374, d->m_c);
    else
        m_374[0] = 0;
}

// STUB: GAME 0x101366e0 ebx/edi swapped
void c_GAM_misEnd::Die(s_GAM_plE *p)
{
    unsigned long a, b;
    float f;
    if (m_0 != 1 && !m_8) {
        m_8 = 1;
        m_c = 10.0f;
        m_10 = 0.0f;
        SNDS_Music_StopAll();
        GAM_PlaySound5(0x871);
        m_2bc.m_0 = 1;
        m_2bc.m_4 = p;
        m_2bc.m_8 = 0;
        m_2bc.m_c = 0;
        m_2bc.m_20 = 0;
        m_2bc.m_10 = 0;
        SNDS_GetEnvironment(&a, &b, &f);
        if (f < 0.5f)
            a = b;
        m_358 = 0;
        m_354 = a;
        m_2bc.m_24 = (m_4 == 3 && GAM_100ceb50() != -1) ? 1 : 0;
        if (p) {
            p = (s_GAM_plE *)GAM_MpPl_1014b590(p->m_c5c);
            if (p && ((s_GAM_mpPl8 *)p)->m_f4 && !((s_GAM_mpPl8 *)p)->m_f4->Is_2d0_08_NotPositive())
                m_2bc.m_8 = ((s_GAM_mpPl8 *)p)->m_f4;
        }
        m_2bc.Start(0.01f);
    }
}

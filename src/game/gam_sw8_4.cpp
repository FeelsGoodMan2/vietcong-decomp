// Assorted game functions, second pass (slice 8, part 4).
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

__declspec(dllimport) void *BF_FileCreate(char *name, int a);
__declspec(dllimport) unsigned long BF_FileWrite(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
struct s_NOD { int m_0; c_GAM_node8 *m_4; };
__declspec(dllimport) s_NOD *BES_GetNod(s_NOD *n, char *name);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);

class c_GAM_skin8 {
public:
    int GetMetric(int id, unsigned int *out);       // 0x10003320
};
struct s_GAM_rc8 { unsigned int x, y, w, h; };
extern unsigned int g_1071bb50;
extern unsigned int g_1071bafc;
extern unsigned int g_1071bac0;
class c_GAM_srvDlg {
public:
    void Layout();                                  // 0x100fe590
    int _00[5];
    unsigned int m_14, m_18;
    int _1c;
    c_GAM_skin8 *m_20;
    int _24[0x38];
    s_GAM_rc8 m_104, m_114, m_124, m_134, m_144;
    unsigned int m_154[4];
    int _164[7];
    unsigned int m_180;
};

// FUNCTION: GAME 0x100fe590
void c_GAM_srvDlg::Layout()
{
    unsigned int v;
    m_20->GetMetric(0x16, &v);
    m_180 = m_18 / v * 3 / 5;
    m_134.x = 0;
    m_134.y = 0;
    m_134.w = m_14;
    m_134.h = m_18 - g_1071bb50 * 2 - g_1071bafc - 1;
    m_144.x = 0;
    m_144.y = m_134.h - 1;
    m_144.w = m_14;
    m_144.h = m_18 - m_144.y;
    m_104.x = g_1071bb50 + 1;
    m_104.y = m_144.y + g_1071bb50 + 1;
    m_104.w = g_1071bac0;
    m_104.h = g_1071bafc;
    m_114 = m_104;
    m_114.x = m_104.x + g_1071bac0 + g_1071bb50;
    m_124 = m_104;
    m_124.x = m_14 - g_1071bac0 - g_1071bb50 - 1;
    v = m_14 - v;
    m_154[0] = v * 35 / 100;
    m_154[1] = v * 39 / 100;
    m_154[2] = v * 13 / 100;
    m_154[3] = v - m_154[2] - m_154[1] - m_154[0];
}

struct s_GAM_srvRow { void *m_0; void *m_4; int m_8, m_c; };
struct s_GAM_srvEnt { char *m_0; int m_4; void *m_8; };
int GUI_HashGet(void *h, void *k, s_GAM_srvEnt **out); // 0x10023b60
int GUI_HashDel(void *h, void *k);                  // 0x10023ba0
int GUI_StrLen(char *s);                            // 0x10023340
class c_GAM_srvGrid {
public:
    void SaveList();                                // 0x100ff3b0
    void GetRows(s_GAM_srvRow **out, unsigned int *cnt); // 0x100ff0c0
    int _00[0x5a];
    void *m_168;
};

// FUNCTION: GAME 0x100ff3b0
void c_GAM_srvGrid::SaveList()
{
    void *f = BF_FileCreate("Cfg\\ServerList.cfg", 1);
    if (f) {
        s_GAM_srvRow *rows;
        unsigned int cnt;
        s_GAM_srvEnt *a, *b;
        GetRows(&rows, &cnt);
        if (!cnt) {
            BF_FileClose(f);
            return;
        }
        for (unsigned int i = 0; i < cnt; i++) {
            if (!GUI_HashGet(m_168, rows[i].m_0, &a)) {
                if (!GUI_HashGet(a->m_8, rows[i].m_4, &b)) {
                    BF_FileWrite(f, a->m_0, GUI_StrLen(a->m_0) + 1);
                    BF_FileWrite(f, b->m_0, GUI_StrLen(b->m_0) + 1);
                    BF_FileWrite(f, &rows[i].m_8, 4);
                    BF_FileWrite(f, &rows[i].m_c, 4);
                    GUI_HashDel(a->m_8, rows[i].m_4);
                }
                GUI_HashDel(m_168, rows[i].m_0);
            }
        }
        BF_FileClose(f);
        if (rows)
            HeapFree(g_1077774c, 0, rows);
    }
}

struct s_GAM_capRow { char *m_0; char *m_4; int m_8, m_c, m_10, m_14; };
int GUI_HashFind(void *h, unsigned int *out);       // 0x10023be0
int GUI_HashAt(void *h, int i, void **key, s_GAM_capRow **out); // 0x10023b80
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GUI_Sprintf(char *out, const char *f, ...);     // 0x10023370
int GAM_RegQuery(HKEY k, const char *name, char *data, DWORD len); // 0x100238a0
int GAM_StrUpr(char *s);                            // 0x10023580
struct s_GAM_capTxt { char m_0[0x104]; char m_104[0x104]; char m_208[0x104]; };
extern void *g_1071cba8;

// FUNCTION: GAME 0x10101d90
void GAM_ReadCaps(HKEY k, s_GAM_capTxt *o, int side)
{
    int t = 1;
    s_GAM_capRow *r = 0;
    void *key;
    unsigned int cnt;
    unsigned int i;
    int bit = (side != 0) + 1;
    if (!GUI_HashFind(g_1071cba8, &cnt) && cnt) {
        for (i = 0; i < cnt; i++)
            if (!GUI_HashAt(g_1071cba8, i, &key, &r)) {
                if (r->m_10 == 1 && (r->m_14 & bit) && r->m_0) {
                    GAM_StrCpy(o->m_208, r->m_0);
                    t = r->m_c;
                    i = cnt;
                }
                GUI_HashDel(g_1071cba8, key);
            }
        for (i = 0; i < cnt; i++)
            if (!GUI_HashAt(g_1071cba8, i, &key, &r)) {
                if (r->m_10 == 2 && (r->m_14 & bit) && r->m_0 && r->m_4) {
                    GAM_StrCpy(o->m_0, r->m_0);
                    GUI_Sprintf(o->m_104, r->m_4, t, r->m_c);
                    i = cnt;
                }
                GUI_HashDel(g_1071cba8, key);
            }
    }
    if (k) {
        GAM_RegQuery(k, "Body BES", o->m_208, 0x104);
        GAM_StrUpr(o->m_208);
        GAM_RegQuery(k, "Cap BES", o->m_0, 0x104);
        GAM_StrUpr(o->m_0);
        GAM_RegQuery(k, "Cap EQP", o->m_104, 0x104);
        GAM_StrUpr(o->m_104);
    }
}

void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
int GAM_RegSetDword(HKEY k, const char *name, DWORD v); // 0x10023820
LONG GAM_RegClose(HKEY h);                          // 0x10023940
extern char g_1071cddc[];
extern DWORD g_1071cbe8, g_1071cbec, g_1071cbf0, g_1071cbf4, g_1071cbf8, g_1071cbfc;
extern DWORD g_1071cc00, g_1071cc04, g_1071cc08, g_1071cc0c, g_1071cc10, g_1071cc14, g_1071cc18, g_1071cc1c;
extern float g_10208990;

// FUNCTION: GAME 0x1010b2a0
int GAM_SaveAudioCfg()
{
    GAM_GetRegistryPath(g_1071cddc, "Audio settings");
    HKEY k = GAM_RegCreate(g_1071cddc);
    if (!k)
        return 0;
    GAM_RegSetDword(k, "Music volume", g_1071cbe8);
    GAM_RegSetDword(k, "Sfx volume", g_1071cbec);
    GAM_RegSetDword(k, "Speech volume", g_1071cbf0);
    GAM_RegSetDword(k, "Quality", g_1071cbf4);
    GAM_RegSetDword(k, "Use NetSpeech", g_1071cbfc);
    GAM_RegSetDword(k, "Speaker configuration", g_1071cbf8);
    GAM_RegSetDword(k, "Microphone volume", g_1071cc00);
    GAM_RegSetDword(k, "Microphone boost", g_1071cc04);
    GAM_RegSetDword(k, "Recording mode", g_1071cc0c);
    GAM_RegSetDword(k, "Reverse stereo", g_1071cc10);
    GAM_RegSetDword(k, "Disable EAX", g_1071cc14);
    GAM_RegSetDword(k, "Input level", g_1071cc08);
    GAM_RegSetDword(k, "Multichannel Music", g_1071cc18);
    GAM_RegSetDword(k, "Software buffers", g_1071cc1c);
    GAM_RegClose(k);
    g_10208990 = g_1071cbf4 * 0.2f;
    if (g_10208990 > 1.0f)
        g_10208990 = 1.0f;
    return 1;
}

float GAM_fsqrt(float x);                           // 0x10023cf0
inline float V_Len2(float x, float y) { return GAM_fsqrt(x * x + y * y); }
void GAM_FillMem(void *p, int elsz, unsigned int count, int value); // 0x10023150
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
class c_GAM_voiceDlg {
public:
    void Notify(int a, int msg, int b, int c);      // 0x1010ce40
};
struct s_GAM_voicePkt { void *m_0; unsigned int m_4; unsigned int m_8; };
extern s_GAM_voicePkt g_1071cee0[3];
extern int g_1071d01c, g_1071d018, g_1071d020, g_1071cbd8;
extern c_Vector3 g_1071cd50[];
struct s_GAM_voiceOut {
    float m_0, m_4, m_8, m_c;
    int _10[2];
    float m_18;
    int _1c;
    void *m_20;
    unsigned int m_24;
};

// STUB: GAME 0x1010b7f0 operand order of the length
int GAM_VoiceCb(unsigned int fl, unsigned int id, c_GAM_voiceDlg *dlg, s_GAM_voiceOut *o)
{
    unsigned int n = id & 0xff;
    unsigned int start = id & 0x80000000;
    unsigned int stop = id & 0x40000000;
    if (!g_1071d018)
        return 0;
    if (fl & 8)
        o->m_18 = 1.0f;
    if (fl & 1) {
        o->m_0 = g_1071cd50[n].x;
        o->m_4 = g_1071cd50[n].y;
        o->m_8 = 0.0f;
    }
    if (fl & 2) {
        float y = g_1071cd50[n].y;
        float x = g_1071cd50[n].x;
        o->m_c = GAM_fsqrt(y * y + x * x);
    }
    if (fl & 0x40) {
        if (!g_1071d01c) {
            if (g_1071cbd8) {
                GAM_FillMem(o->m_20, 1, o->m_24, 0);
                g_1071cbd8 = 0;
                return 1;
            }
            return 0;
        }
        unsigned int len = g_1071cee0[0].m_4;
        if (len > o->m_24)
            len = o->m_24;
        GAM_CopyMem(o->m_20, g_1071cee0[0].m_0, len);
        if (g_1071cee0[0].m_0) {
            HeapFree(g_1077774c, 0, g_1071cee0[0].m_0);
            g_1071cee0[0].m_0 = 0;
        }
        for (unsigned int i = 0; i < 2; i++)
            g_1071cee0[i] = g_1071cee0[i + 1];
        g_1071d01c--;
    }
    if (fl & 0x80000000) {
        if (start)
            dlg->Notify(0, 0x80001001, 0, 0);
        if (stop)
            g_1071d020 = 0;
    }
    return 1;
}

struct s_GAM_quad8 {
    float m_x0, m_y0, m_x1, m_y1;
    float m_u0, m_v0, m_u1, m_v1;
    unsigned long m_col;
    void *m_buf;
    int *m_num;
};
int GAM_AddQuad(s_GAM_quad8 *q, float z);           // 0x10112e70
extern int g_1075cd78;
extern float g_10770d30;

// FUNCTION: GAME 0x101136d0
void GAM_DrawBar(float x, float y, float v, float w, float h, unsigned long col)
{
    int n;
    s_GAM_quad8 q;
    float yb, xm;
    char buf[0x150];
    if (v < -1.0f)
        v = -1.0f;
    n = 0;
    q.m_num = &n;
    q.m_buf = buf;
    q.m_u0 = 124.0f;
    q.m_v0 = 181.0f;
    q.m_u1 = 127.0f;
    q.m_v1 = 184.0f;
    if (v < 0.0f) {
        q.m_u0 = 139.0f;
        q.m_u1 = 142.0f;
    }
    q.m_x0 = x;
    q.m_y0 = y;
    q.m_x1 = xm = (float)fabs(v) * w + x;
    q.m_y1 = yb = y + h;
    q.m_col = col | 0xffffff;
    GAM_AddQuad(&q, 1.0f / g_10770d30);
    q.m_u0 = 154.0f;
    q.m_v0 = 181.0f;
    q.m_u1 = 157.0f;
    q.m_v1 = 184.0f;
    q.m_x0 = xm;
    q.m_y0 = y;
    q.m_x1 = x + w;
    q.m_y1 = yb;
    q.m_col = col | 0xffffff;
    GAM_AddQuad(&q, 1.0f / g_10770d30);
    g_1077748c->SetZ(0);
    g_1077748c->DrawPrim(buf, (unsigned int)n / 3, 0x144, 4, g_1075cd78, 3, 1, 1);
    g_1077748c->SetZ(1);
}

extern s_NOD *g_1022fc90;
extern int g_10777330;
extern int g_1072341c;
extern float g_10770ed8;
s_NOD *ED_FindByType(unsigned int start, int type); // 0x100a0b20
inline c_Vector3 GAM_MatUp(s_GAM_mat8 *m, const c_Vector3 &a)
{
    c_Vector3 v;
    if (!m)
        return a;
    float w = 1.0f / (m->m[3][3] + m->m[1][3]);
    v.x = (m->m[3][0] + m->m[1][0]) * w;
    v.y = (m->m[3][1] + m->m[1][1]) * w;
    v.z = (m->m[3][2] + m->m[1][2]) * w;
    return v;
}
inline c_Vector3 GAM_WorldUp(c_GAM_node8 *n, const c_Vector3 &a)
{
    s_GAM_mat8 w;
    n->GetWorld(&w);
    return GAM_MatUp(&n->m_c, a);
}
inline float V_Ang2(const c_Vector3 &a, const c_Vector3 &b)
{
    return (float)atan2(a.x - b.x, a.y - b.y);
}

// STUB: GAME 0x1011e110 frame layout of the temporary vectors
void GAM_FindNorth()
{
    g_10777330 = 0;
    g_1072341c = 0;
    s_NOD *n = BES_GetNod(g_1022fc90, "!northstar!");
    if (!n) {
        n = ED_FindByType(0, 0x106);
        if (!n) {
            g_10770ed8 = 0.0f;
            return;
        }
    }
    c_Vector3 u;
    u.x = 0.0f;
    u.y = 1.0f;
    u.z = 0.0f;
    u = GAM_WorldUp(n->m_4, u);
    g_10770ed8 = COM_hlp_SetZero2Pi(V_Ang2(u, n->m_4->WorldPos()));
}

struct s_GAM_menuIt { int m_0; int _04[4]; };
struct s_GAM_menuT { int _00[0x26]; s_GAM_menuIt m_98[13]; };
extern float g_10723310;
extern s_GAM_menuT *g_107620f0;
extern float g_10762b00;
extern float g_10209660, g_10209664, g_10209668, g_1020966c, g_10209670, g_10209674, g_1020967c, g_10209680;
extern float g_107414b8, g_107414bc, g_107414c0;

// FUNCTION: GAME 0x10120130
int GAM_MenuHit(float x, float y, s_GAM_menuT *m)
{
    g_107620f0 = m;
    unsigned int w = (unsigned int)g_10723310;
    if (w <= 640) {
        g_107414b8 = g_10209660 + g_10762b00;
        g_1020966c = w - g_10209660 * 2.0f;
    } else if (w <= 1024) {
        g_107414b8 = g_10209664 + g_10762b00;
        g_1020966c = w - g_10209664 * 2.0f;
    } else {
        g_107414b8 = g_10209668 + g_10762b00;
        g_1020966c = w - g_10209668 * 2.0f;
    }
    g_107414bc = (g_107414c0 - g_10209670) * 0.5f;
    float yy = g_10209674 + g_107414bc - 1.0f;
    for (int i = 0; i < 13; i++) {
        if (m->m_98[i].m_0 && x >= g_107414b8 && g_1020967c + g_107414b8 - 1.0f >= x
            && y >= yy && g_10209680 + yy - 1.0f >= y)
            return i;
        yy += g_10209680 - 1.0f;
    }
    return -1;
}

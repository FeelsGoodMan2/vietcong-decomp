// Assorted game functions, second pass (slice 8, part 7).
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

#include <float.h>
struct s_COM_Flare;
class c_SPO_Walker;
__declspec(dllimport) void COM_FLR_Release(s_COM_Flare *f);
__declspec(dllimport) void SPO_WALKER_Release(c_SPO_Walker *w);
__declspec(dllimport) int SCR_DeleteScript(int h);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) char *SCR_GetExecError(int a);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int a, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned int NET_EnumGames(void *c);
__declspec(dllimport) unsigned int NET_CloseConnection(void *c);
__declspec(dllimport) unsigned int NET_EnumGamesTick(void *c);
__declspec(dllimport) unsigned int NET_InitConnection(unsigned long a, unsigned long b, void *d,
    int (*cb)(unsigned long, void *, void *, void *, void *), void **c, void *u);
struct s_NOD { int _00[0x1e]; int m_78; };
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);

struct s_GAM_cellG;
struct s_GAM_grassP {
    int Get(s_GAM_cellG *g, int i, c_Vector3 *out); // 0x100d6e80
    short m_0[5];
};
struct s_GAM_cellG { int _00[7]; unsigned int m_1c; s_GAM_grassP *m_20; };
inline float V_Sq(float x) { return x * x; }
class c_GAM_cells8 {
public:
    int SnapPos(c_Vector3 *p);                      // 0x100d7610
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
    int _00[16];
    float m_40;
    float m_44;
    int _48[2];
    float m_50, m_54;
    int _58[2];
    unsigned int m_60, m_64;
    s_GAM_cellG *m_68;
};

// STUB: GAME 0x100d7610 ebx pushed later than in the original
int c_GAM_cells8::SnapPos(c_Vector3 *p)
{
    unsigned int i;
    int k = GetIdx(p->x, p->y);
    if (k < 0)
        return 0;
    s_GAM_cellG *c = &m_68[k];
    if (!c->m_1c)
        return 0;
    float r2 = V_Sq(m_40);
    float best = FLT_MAX;
    for (i = 0; i < c->m_1c; i++) {
        c_Vector3 o;
        c->m_20[i].Get(c, -1, &o);
        float d = V_DistSq(o, *p);
        if (d < best) {
            best = d;
            p->z = o.z;
            if (d < r2)
                break;
        }
    }
    return 1;
}

struct s_GAM_itFx {
    int m_0;
    s_COM_Flare *m_4;
    int m_8;
    void Release()
    {
        s_GAM_itFx *t = this;
        if (m_4) {
            COM_FLR_Release(m_4);
            m_4 = 0;
        }
        if (m_8) {
            g_1077748c->DelPiece(m_8);
            m_8 = 0;
        }
        if (t)
            HeapFree(g_1077774c, 0, t);
    }
};
struct s_GAM_itFx2 {
    int m_0;
    int m_4;
    void Release()
    {
        s_GAM_itFx2 *t = this;
        if (m_4) {
            g_1077748c->DelPiece(m_4);
            m_4 = 0;
        }
        if (t)
            HeapFree(g_1077774c, 0, t);
    }
};
struct s_GAM_itMsg { int m_0; s_NOD *m_4; int _08[5]; float m_1c; };
extern int g_106c2bdc;
class c_GAM_Item8 {
public:
    void Func_100cb820();                           // 0x100cb820
    int m_0, m_4, m_8;
    s_NOD *m_c;
    int m_10;
    int m_14;
    int m_18;
    void *m_1c;
    s_GAM_itFx *m_20;
    s_GAM_itFx2 *m_24;
    c_SPO_Walker *m_28;
    int m_2c;
    void *m_30;
};

// FUNCTION: GAME 0x100cb820
void c_GAM_Item8::Func_100cb820()
{
    if (m_1c) {
        g_106c2bdc--;
        GFREE(m_1c);
    }
    if (m_20) {
        m_20->Release();
        m_20 = 0;
    }
    if (m_24) {
        m_24->Release();
        m_24 = 0;
    }
    m_c->m_78 = 0;
    if (m_14) {
        s_GAM_itMsg msg;
        memset(&msg, 0, sizeof(msg));
        msg.m_0 = 5;
        msg.m_1c = 0.0f;
        msg.m_4 = m_c;
        COM_EXCP_SetProc(0, 0x63d6bc);
        COM_EXCP_SetProc(7, 0x63d6bc);
        void *r = SCR_ExecScript(m_14, &msg);
        COM_EXCP_SetProc(0, 0x63d6bd);
        COM_EXCP_SetProc(7, 0x63d6bd);
        if (!r)
            COM_message("c_GAM_Item::SCR_DoTick() error\n\n%s", SCR_GetExecError(m_14));
        SCR_DeleteScript(m_14);
        SCR_MakeException(0, 0x10001, m_14, 0);
        m_14 = 0;
    }
    if (m_28) {
        SPO_WALKER_Release(m_28);
        m_28 = 0;
    }
    BES_ReleaseNOD(m_c);
    GFREE(m_30);
    m_4 = 0;
    m_8 = 0;
    c_GAM_Item8 *t = this;
    if (t)
        HeapFree(g_1077774c, 0, t);
}

struct s_GAM_v3a {
    float x, y, z;
    void Add(c_Vector3 v) { x += v.x; y += v.y; z += v.z; }
    void Scale(float f) { x *= f; y *= f; z *= f; }
};
struct s_GAM_hidE { int m_0; c_Vector3 GetPos(); }; // 0x1018b9a0
struct s_GAM_hidS {
    s_GAM_hidE *Get(unsigned int i) { return m_10[i]; }
    int _00[3];
    unsigned int m_c;
    s_GAM_hidE **m_10;
};
class c_GAM_hidPts {
public:
    void Func_100c8350();                           // 0x100c8350
    s_GAM_hidS *m_0;
    int m_4;
    s_GAM_v3a m_8;
    s_GAM_v3a m_14;
    unsigned int m_20;
    c_Vector3 m_24[1];
};

// FUNCTION: GAME 0x100c8350
void c_GAM_hidPts::Func_100c8350()
{
    unsigned int i;
    if (m_20) {
        memset(&m_14, 0, sizeof(m_14));
        for (i = 0; i < m_20; i++)
            m_14.Add(m_24[i]);
        m_14.Scale(1.0f / m_20);
        m_4 |= 1;
    } else
        m_4 &= ~1;
    memset(&m_8, 0, sizeof(m_8));
    unsigned int n = 0;
    for (i = 0; i < m_0->m_c; i++)
        if (m_0->Get(i)->m_0 == 1) {
            c_Vector3 p;
            p = m_0->Get(i)->GetPos();
            m_8.Add(p);
            n++;
        }
    if (n) {
        m_8.Scale(1.0f / n);
        m_4 |= 2;
    } else
        m_4 &= ~2;
}

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_GetKeys(char *a, char *b);                 // 0x1016db90
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_EnumCb(unsigned long a, void *b, void *c, void *d, void *e); // 0x10104f30
extern const GUID g_101e8858;
struct s_GAM_netKey { int m_0; char m_4[0x3c]; char m_40[0x3c]; char m_7c[0x14]; };
struct s_GAM_netDesc { int m_0; GUID m_4; int m_14; char m_18[0x104]; int m_11c; s_GAM_netKey *m_120; };
class c_GAM_srvEnum {
public:
    int Func_10104f80(unsigned long t);             // 0x10104f80
    int m_0;
    void *m_4, *m_8;
    int m_c, m_10;
    void *m_14, *m_18;
    int m_1c;
    unsigned long m_20, m_24, m_28;
};

// FUNCTION: GAME 0x10104f80
int c_GAM_srvEnum::Func_10104f80(unsigned long t)
{
    if (m_18)
        NET_EnumGamesTick(m_18);
    if (m_20 < t) {
        s_GAM_netKey k;
        s_GAM_netDesc d;
        m_20 = m_24 + t;
        if (m_8)
            NET_CloseConnection(m_8);
        GFREE(m_4);
        m_8 = m_18;
        m_4 = m_14;
        m_0 = m_c;
        if (m_c)
            m_1c = 1;
        m_c = 0;
        m_14 = 0;
        m_18 = 0;
        GAM_ZeroMem(&d, sizeof(d));
        GAM_ZeroMem(&k, sizeof(k));
        k.m_0 = sizeof(k);
        GAM_GetKeys(k.m_40, k.m_7c);
        GAM_StrCpy(k.m_4, k.m_40);
        d.m_0 = sizeof(d);
        d.m_4 = g_101e8858;
        d.m_14 = 0;
        d.m_18[0] = 0;
        d.m_120 = &k;
        d.m_11c = 0;
        unsigned int r = NET_InitConnection(m_28, 3, &d, GAM_EnumCb, &m_18, this);
        if (r == 0 || r == 0x10b || r == 10)
            NET_EnumGames(m_18);
    }
    return m_1c;
}

int GAM_GetToken(char *dst, char *src, char open, char close, char *skip); // 0x100ea2a0
int GAM_StrToInt(char *s);                          // 0x100eaa50
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
struct s_GAM_helpLn { unsigned short *m_0; char *m_4; char *m_8; unsigned short *m_c; int m_10; };
class c_GAM_helpFile {
public:
    int ParseHead(char *s, s_GAM_helpLn *o);        // 0x100e9170
};

// FUNCTION: GAME 0x100e9170
int c_GAM_helpFile::ParseHead(char *s, s_GAM_helpLn *o)
{
    char ws[3];
    int r = 0;
    char buf[260];
    ws[0] = ' ';
    ws[1] = '\t';
    ws[2] = 0;
    if (s[0] != '[')
        return 0xffff8000;
    int i = 1;
    unsigned short v = *(unsigned short *)(s + 1);
    if (v == 0x3e2d) {
        r = 1;
        i = 3;
    } else if (v == 0x2d3c) {
        do {
            i += 2;
            r--;
        } while (*(unsigned short *)(s + i) == 0x2d3c);
    }
    char *p = &s[i];
    if (s[i] == '#') {
        GAM_GetToken(buf, p, '#', ']', ws);
        o->m_0 = WTXT_Get(GAM_StrToInt(buf));
    } else {
        unsigned int n;
        for (n = 0; p[n] && p[n] != ']'; n++)
            ;
        n = p[n] == ']' ? n : 0;
        if (o->m_0) {
            GAM_CopyMem(buf, p, n);
            buf[n] = 0;
            GAM_StrToWcs(o->m_0, buf);
        }
    }
    i += GAM_GetToken(o->m_4, p, '"', '"', 0);
    i += GAM_GetToken(o->m_8, s + i, '"', '"', 0);
    i += GAM_GetToken(buf, s + i, '"', '"', 0);
    if (buf[0] == '#')
        o->m_c = WTXT_Get(GAM_StrToInt(buf + 1));
    else
        GAM_StrToWcs(o->m_c, buf);
    GAM_GetToken(buf, s + i, ',', ')', ws);
    o->m_10 = GAM_StrToInt(buf);
    return r;
}

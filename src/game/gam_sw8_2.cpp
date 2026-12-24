// Assorted game functions, second pass (slice 8, part 2).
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

__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long f);
__declspec(dllimport) char *SCR_GetExecError(int a);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int a, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
struct s_COM_Flare { int m_0; c_Vector3 m_4; };
__declspec(dllimport) void COM_FLR_Release(s_COM_Flare *f);

struct s_GAM_v2f { float x, y; };
class c_GAM_map2 {
public:
    int Set(s_GAM_v2f *a1, s_GAM_v2f *a2, s_GAM_v2f *b1, s_GAM_v2f *b2, float ang); // 0x101279c0
    void Inv(const s_GAM_v2f &p, s_GAM_v2f *o)
    {
        o->x = p.x * m_10 + p.y * m_14 + m_28;
        o->y = p.x * m_18 + p.y * m_1c + m_2c;
    }
    void SetI(s_GAM_v2f *a, s_GAM_v2f *b, float ang) { Set(&a[0], &a[1], &b[0], &b[1], ang); }
    float InvX(const s_GAM_v2f &p) { return p.x * m_10 + p.y * m_14 + m_28; }
    float InvY(const s_GAM_v2f &p) { return p.x * m_18 + p.y * m_1c + m_2c; }
    float m_0, m_4, m_8, m_c;
    float m_10, m_14, m_18, m_1c;
    float m_20, m_24;
    float m_28, m_2c;
};
class c_GAM_pl8 {
public:
    c_Vector3 GetPos();                             // 0x1018b9a0
    float GetAngle();                               // 0x101ae960
    float GetB();                                   // 0x1018ba30
};
extern c_GAM_pl8 *g_1080d458;
struct s_GAM_nod8 { int m_0; c_GAM_node8 *m_4; };
extern s_GAM_nod8 *g_10770ecc;
extern float g_10770ed8;
class c_GAM_mapPos {
public:
    void Draw(int a);                               // 0x1011b0b0
    int _00[11];
    float m_2c, m_30;
    int _34;
    float m_38;
    int _3c;
    float m_40;
    int _44[6];
    float m_5c, m_60;
    int _64;
    float m_68;
    int _6c;
    float m_70;
};

// FUNCTION: GAME 0x1011b0b0
void c_GAM_mapPos::Draw(int a)
{
    if (g_1080d458 && g_10770ecc) {
        s_GAM_v2f a[2], b[2];
        c_GAM_map2 m;
        a[0].x = m_2c;
        a[0].y = m_30;
        a[1].x = m_5c;
        a[1].y = m_60;
        b[0].x = m_38;
        b[0].y = m_40;
        b[1].x = m_68;
        b[1].y = m_70;
        m.SetI(a, b, g_10770ed8);
        s_GAM_v2f p;
        p.x = g_1080d458->GetPos().x;
        p.y = g_1080d458->GetPos().y;
        s_GAM_v2f q;
        m.Inv(p, &q);
        s_GAM_nod8 *n = g_10770ecc;
        n->m_4->SetX(q.x);
        n->m_4->SetY(-0.012f);
        n->m_4->SetZ(q.y);
        float ang = g_10770ed8;
        n->m_4->SetRotY(ang - g_1080d458->GetAngle());
    }
}

extern float g_1020968c;
extern float g_10209690;
extern float g_10209694;
extern float g_10209698;
extern float g_1020969c;
extern float g_102096a0;
extern float g_102096a4;
extern float g_102096a8;
extern float g_102096b4;
extern float g_10770ec4;
extern float g_107632dc;
extern float g_1076884c;
extern float g_10762b00;
extern float g_10776510;
extern float g_10770d28;
extern int g_1077744c;
extern unsigned short g_10776918[];
struct s_GAM_hintT { unsigned short *m_0; unsigned short *m_4; int _08[5]; int m_1c; };
extern s_GAM_hintT *g_107632d4;
void GAM_WcsCpy(unsigned short *d, const unsigned short *s); // 0x101d75d8
void GAM_WcsCat(unsigned short *d, const unsigned short *s); // 0x101d75ae

// STUB: GAME 0x101202a0 tail of the last if/else not merged
int GAM_CalcHintW()
{
    float w = g_10209690;
    if (0 != (g_107632d4->m_1c & 1))
        w = g_10209690 + g_10209694;
    if (0 != (g_107632d4->m_1c & 2))
        w += g_10209698;
    if (0 != (g_107632d4->m_1c & 4))
        w += g_1020969c;
    if (0 != (g_107632d4->m_1c & 8))
        w += g_102096a0;
    if (0 != (g_107632d4->m_1c & 0x10))
        w += g_102096a4;
    if (0 != (g_107632d4->m_1c & 0x20))
        w += g_102096a8;
    g_10770ec4 = 0.0f;
    g_10776918[0] = 0;
    if (g_107632d4->m_0)
        GAM_WcsCpy(g_10776918, g_107632d4->m_0);
    if (g_107632d4->m_4) {
        GAM_WcsCat(g_10776918, UNI_AnsiToUniBuf(" / ", 0));
        GAM_WcsCat(g_10776918, g_107632d4->m_4);
    }
    if (g_10776918[0]) {
        float t = g_1077748c->TextW(g_1077744c, 1.0f, g_10776918) + g_102096b4 * 2.0f;
        if (t > w)
            g_10770ec4 = t - w;
        else
            g_10770ec4 = 0.0f;
    }
    float tot = g_10770ec4 + w;
    float av = g_107632dc - g_1020968c * 2.0f;
    float x;
    if (av > tot) {
        g_1076884c = 1.0f;
        x = (av - tot) * 0.5f + g_10762b00;
    } else {
        g_1076884c = av / tot;
        x = g_10762b00;
    }
    g_10776510 = x + g_1020968c;
    g_10770d28 = tot;
    return 0;
}

struct s_GAM_hlpMsg {
    int m_0;
    c_Vector3 m_4;
    int m_10;
    void *m_14;
    int m_18, m_1c;
};
class c_GAM_scrHelper8 {
public:
    void CallScript(int id);                        // 0x100d3140
    s_GAM_nod8 *m_0;
    int m_4, m_8, m_c;
};

// FUNCTION: GAME 0x100d3140
void c_GAM_scrHelper8::CallScript(int id)
{
    if (m_4) {
        s_GAM_hlpMsg msg;
        msg.m_14 = m_0;
        msg.m_0 = id;
        msg.m_4 = m_0->m_4->WorldPos();
        msg.m_10 = ((c_GAM_node8 *)m_0)->m_80->m_0;
        msg.m_18 = m_8;
        msg.m_1c = m_c;
        COM_EXCP_SetProc(0, 0x73bfa5);
        COM_EXCP_SetProc(7, 0x73bfa5);
        void *r = SCR_ExecScript(m_4, &msg);
        COM_EXCP_SetProc(0, 0x73bfa6);
        COM_EXCP_SetProc(7, 0x73bfa7);
        if (!r)
            COM_message("c_GAM_ScriptHelper::_CallScript(%d): %s", id, SCR_GetExecError(m_4));
        m_c = msg.m_1c;
        m_8 = 0;
    }
}

struct s_GAM_sph8 { c_Vector3 m_0; float m_c; };
struct s_GAM_sphT { c_Vector3 m_0; float m_c; int m_10, m_14; };
extern unsigned int g_106c4e48;
extern s_GAM_sphT g_106c78d8[];
extern char g_106c2d10[];
inline int V_Hit(c_Vector3 a, c_Vector3 b, const float &ra, const float &rb)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    float r = ra + rb;
    return x * x + y * y + z * z < r * r;
}

// FUNCTION: GAME 0x100d5fd0
void GAM_FindSph(s_GAM_sph8 *a, unsigned int n, s_GAM_sphT **out, unsigned int *num)
{
    unsigned int i, j, k;
    if (!g_106c4e48) {
        *num = 0;
        return;
    }
    memset(g_106c2d10, 0, g_106c4e48);
    for (i = 0; i < n; i++)
        for (j = 0; j < g_106c4e48; j++)
            if (V_Hit(a[i].m_0, g_106c78d8[j].m_0, a[i].m_c, g_106c78d8[j].m_c))
                g_106c2d10[j] = 1;
    k = 0;
    for (j = 0; j < g_106c4e48; j++)
        if (g_106c2d10[j])
            out[k++] = &g_106c78d8[j];
    *num = k;
}

struct s_GAM_cellR {
    c_GAM_node8 *m_0;
    int m_4;
    void *m_8;
    int _0c[0x14];
    void *m_5c;
    int m_60;
    int m_64;
    void *m_68;
    void Release()
    {
        if (--m_60 == 0) {
            if (m_0)
                m_0->Remove(&m_64);
            GFREE(m_8);
            GFREE(m_68);
            GFREE(m_5c);
            s_GAM_cellR *t = this;
            if (t)
                HeapFree(g_1077774c, 0, t);
        }
    }
};
struct s_GAM_cellI { int _00[8]; void *m_20; };
class c_GAM_cells8 {
public:
    void Func_100d7780();                           // 0x100d7780
    int m_0, m_4;
    void *m_8;
    int _0c[0x15];
    unsigned int m_60, m_64;
    s_GAM_cellI *m_68;
    s_GAM_cellR *m_6c;
};

// FUNCTION: GAME 0x100d7780
void c_GAM_cells8::Func_100d7780()
{
    if (m_6c) {
        m_6c->Release();
        m_6c = 0;
    }
    if (m_0) {
        g_1077748c->FreeTex(m_0);
        m_0 = 0;
    }
    m_4 = 0;
    GFREE(m_8);
    if (m_68) {
        for (unsigned int i = 0; i < m_60 * m_64; i++)
            GFREE(m_68[i].m_20);
        GFREE(m_68);
        m_64 = 0;
        m_60 = 0;
    }
}

struct s_GAM_glowO8 { int m_0; s_GAM_nod8 *m_4; };
struct s_GAM_glow8 { int _00[6]; s_GAM_glowO8 *m_18; int _1c[5]; float *m_30; };
class c_GAM_glowFx {
public:
    void Tick(float dt);                            // 0x100ca650
    s_GAM_glow8 *m_0;
    s_COM_Flare *m_4;
    int m_8;
};

// FUNCTION: GAME 0x100ca650
void c_GAM_glowFx::Tick(float dt)
{
    float *t = m_0->m_30;
    float v = *t;
    if (v > 0.0f) {
        v -= dt;
        *t = v;
        if (v > 0.0f) {
            c_Vector3 p = m_0->m_18->m_4->m_4->WorldPos();
            if (m_4)
                m_4->m_4 = p;
            if (m_8)
                g_1077748c->SetPiece(m_8, &p, 80.0f, 0);
        } else {
            if (m_4) {
                COM_FLR_Release(m_4);
                m_4 = 0;
            }
            if (m_8) {
                g_1077748c->DelPiece(m_8);
                m_8 = 0;
            }
        }
    }
}

struct s_GAM_hidP { int m_0, m_4; c_Vector3 m_8; int _14; float m_18; int m_1c; };
struct s_GAM_hidL { int _00[0xc9]; unsigned int m_324; s_GAM_hidP m_328[1]; };
struct s_GAM_hidE { int m_0; int _04[0x19d]; s_GAM_hidL *m_678; };
struct s_GAM_hidS { int _00[3]; unsigned int m_c; s_GAM_hidE **m_10; };
class c_GAM_hidPts {
public:
    void Func_100c8220();                           // 0x100c8220
    s_GAM_hidS *m_0;
    int _04[7];
    unsigned int m_20;
    c_Vector3 m_24[1];
};

// STUB: GAME 0x100c8220 esi/edi swapped
void c_GAM_hidPts::Func_100c8220()
{
    unsigned int k;
    m_20 = 0;
    for (unsigned int i = 0; i < m_0->m_c; i++) {
        s_GAM_hidE *e = m_0->m_10[i];
        s_GAM_hidL *l = e->m_678;
        if (l && e->m_0 == 1)
            for (unsigned int j = 0; j < l->m_324; j++)
                if (l->m_328[j].m_18 < 0.0f) {
                    for (k = 0; k < m_20; k++)
                        if (V_DistSq(l->m_328[j].m_8, m_24[k]) < 4.0f)
                            break;
                    if (k == m_20) {
                        c_Vector3 *d = &m_24[m_20];
                        d->x = l->m_328[j].m_8.x;
                        d->y = l->m_328[j].m_8.y;
                        d->z = l->m_328[j].m_8.z;
                        m_20++;
                    }
                }
    }
}

struct s_GAM_quad8 {
    float m_x0, m_y0, m_x1, m_y1;
    float m_u0, m_v0, m_u1, m_v1;
    unsigned long m_col;
    void *m_buf;
    int *m_num;
};
int GAM_AddQuad(s_GAM_quad8 *q, float z);           // 0x10112e70
extern int g_1075cd94;

// FUNCTION: GAME 0x10126700
void GAM_DrawCorner(float a)
{
    float x, y, w, h;
    int n = 0;
    s_GAM_quad8 q;
    char buf[168];
    q.m_num = &n;
    q.m_buf = buf;
    g_1077748c->GetScreen(&x, &y, &w, &h);
    q.m_col = 0xffffff - ((int)(a * -255.0f) << 24);
    q.m_u0 = 4.0f;
    q.m_v0 = 71.0f;
    q.m_u1 = 50.0f;
    q.m_v1 = 116.0f;
    x += w - 5.0f - 50.0f - 4.0f;
    q.m_x0 = x;
    y += 80.0f;
    q.m_y0 = y;
    q.m_x1 = x + 50.0f - 4.0f;
    q.m_y1 = y + 116.0f - 71.0f;
    GAM_AddQuad(&q, 1.0f / 256.0f);
    g_1077748c->DrawPrim(buf, (unsigned int)n / 3, 0x144, 4, g_1075cd94, 3, 1, 1);
}

struct s_GAM_mpPl8 { int _00[0x3d]; c_GAM_pl8 *m_f4; };
s_GAM_mpPl8 *GAM_MpPl_1014b590(int id);             // 0x1014b590
struct s_GAM_blip { float m_0, m_4, m_8, m_c; };
class c_GAM_blips {
public:
    void Add(int id, float d);                      // 0x10126d40
    int m_0;
    s_GAM_blip m_4[16];
};
inline float V_Ang2(const c_Vector3 &a, c_Vector3 b)
{
    return (float)atan2(a.x - b.x, a.y - b.y);
}

// FUNCTION: GAME 0x10126d40
void c_GAM_blips::Add(int id, float d)
{
    if (m_0 != 16) {
        s_GAM_mpPl8 *q = GAM_MpPl_1014b590(id);
        if (q && q->m_f4) {
            float r;
            if (d < 20.0f) {
                r = 0.2f;
                d = 0.5f;
            } else if (d > 80.0f) {
                r = 0.6f;
                d = 1.0f;
            } else {
                d = (d - 20.0f) * (1.0f / 60.0f);
                r = d * 0.4f + 0.2f;
                d = (d + 1.0f) * 0.5f;
            }
            m_4[m_0].m_4 = r;
            m_4[m_0].m_8 = r;
            m_4[m_0].m_c = d;
            d = V_Ang2(q->m_f4->GetPos(), g_1080d458->GetPos());
            m_4[m_0].m_0 = d - g_1080d458->GetB();
            m_0++;
        }
    }
}

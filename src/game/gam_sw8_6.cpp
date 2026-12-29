// Assorted game functions, second pass (slice 8, part 6).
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

extern int g_10210e30[18];

// FUNCTION: GAME 0x100c89a0
void GAM_SetSkinIds(int side)
{
    memset(g_10210e30, 0, sizeof(g_10210e30));
    switch (side) {
    case 1:
        g_10210e30[3] = 0x28ff;
        g_10210e30[4] = 0x2900;
        g_10210e30[5] = 0x2901;
        g_10210e30[6] = 0x28fc;
        g_10210e30[7] = 0x28fd;
        g_10210e30[8] = 0x28fe;
        g_10210e30[9] = 0x290b;
        g_10210e30[10] = 0x290c;
        g_10210e30[11] = 0x290d;
        g_10210e30[12] = 0x2902;
        g_10210e30[13] = 0x2903;
        g_10210e30[14] = 0x2907;
        g_10210e30[15] = 0x2912;
        g_10210e30[16] = 0x2913;
        g_10210e30[17] = 0x290a;
        break;
    case 0:
        g_10210e30[3] = 0x2ae2;
        g_10210e30[4] = 0x2ae3;
        g_10210e30[5] = 0x28a4;
        g_10210e30[6] = 0x2adc;
        g_10210e30[7] = 0x2add;
        g_10210e30[8] = 0x28a1;
        g_10210e30[9] = 0x2ada;
        g_10210e30[10] = 0x2adb;
        g_10210e30[11] = 0x28a0;
        g_10210e30[12] = 0x2ade;
        g_10210e30[13] = 0x2adf;
        g_10210e30[14] = 0x28a2;
        g_10210e30[15] = 0x2ae0;
        g_10210e30[16] = 0x2ae1;
        g_10210e30[17] = 0x28a3;
        break;
    }
}

struct s_sphere { c_Vector3 m_0; float m_c; };
struct s_NOD { int m_0; c_GAM_node8 *m_4; char m_8[32]; };
class c_POS;
class c_Matrix { public: float m[4][4]; };
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_EXCP_SetTxtProc(unsigned long a, char *t);
__declspec(dllimport) int REN_sphere_visible(s_sphere *s);
__declspec(dllimport) void REN_RenderNOD(s_NOD *n, unsigned long f);
__declspec(dllimport) void BES_NOD_SetObjsAlpha(s_NOD *n, unsigned char a);
__declspec(dllimport) s_NOD *BES_GetChild(s_NOD *n, char *name);
__declspec(dllimport) void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) int SNDS_Music_Play(unsigned long a, unsigned long b, void *c);
__declspec(dllimport) int SNDS_Music_Stop(unsigned long a);

struct s_GAM_rndO { int m_0; s_NOD *m_4; };
class c_GAM_rndItem {
public:
    void Func_100d9f90();                           // 0x100d9f90
    s_NOD *m_0;
    s_GAM_rndO *m_4;
    float m_8;
};

// FUNCTION: GAME 0x100d9f90
void c_GAM_rndItem::Func_100d9f90()
{
    COM_EXCP_SetProc(0, 0x49e4f7e);
    COM_EXCP_SetProc(1, (unsigned long)this);
    COM_EXCP_SetProc(0, 0x2e2f1aed);
    COM_EXCP_SetProc(2, (unsigned long)m_4);
    COM_EXCP_SetProc(0, 0x2e2f1aee);
    COM_EXCP_SetProc(3, (unsigned long)m_4->m_4);
    COM_EXCP_SetProc(0, 0x2e2f1aef);
    COM_EXCP_SetTxtProc(0, m_4->m_4->m_8);
    COM_EXCP_SetProc(4, (unsigned long)m_4->m_4->m_4);
    s_sphere s;
    s.m_0 = m_4->m_4->m_4->WorldPos();
    s.m_c = 0.1f;
    COM_EXCP_SetProc(0, 0x49e4f7f);
    if (REN_sphere_visible(&s)) {
        COM_EXCP_SetProc(0, 0x49e4f80);
        if (m_8 < 1.5f) {
            float a = m_8 * (1.0f / 1.5f);
            BES_NOD_SetObjsAlpha(m_0, (unsigned char)(a * 255.0f));
        }
        COM_EXCP_SetProc(0, 0x49e4f81);
        REN_RenderNOD(m_0, 0);
        COM_EXCP_SetProc(0, 0x49e4f82);
    }
    COM_EXCP_SetProc(0, 0x49e4f83);
}

class c_GAM_anim8 {
public:
    unsigned int Count();                           // 0x10034850
    char *GetName(unsigned int i);                  // 0x10034860
    int Eval(int idx, float t, c_Matrix *m, int n); // 0x10033970
};
struct s_GAM_animKey { float m_0; c_GAM_node8 *m_4; };
class c_GAM_animIt {
public:
    void Render(int idx);                           // 0x100dcb80
    c_GAM_anim8 *m_0;
    s_NOD *m_4;
    float m_8, m_c;
    int m_10, m_14;
    s_GAM_animKey *m_18;
};

// FUNCTION: GAME 0x100dcb80
void c_GAM_animIt::Render(int idx)
{
    for (unsigned int i = 0; i < m_0->Count(); i++) {
        char *name = m_0->GetName(i);
        if (name) {
            s_NOD *n = BES_GetChild(m_4, name);
            if (n) {
                c_Matrix m;
                m_0->Eval(i, m_18[idx].m_0, &m, 7);
                BES_POS_FillMoveFromMatrix((c_POS *)n->m_4, &m);
            }
        }
    }
    c_GAM_node8 *src = m_18[idx].m_4;
    m_4->m_4->SetPos(*(c_Vector3 *)src->m_5c->m_0);
    c_Vector3 r;
    r.x = src->m_5c->m_c[0];
    r.y = src->m_5c->m_c[1];
    r.z = src->m_5c->m_c[2];
    m_4->m_4->SetRot(r);
    m_4->m_4->SetScale(src->m_5c->m_18[0], src->m_5c->m_18[1], src->m_5c->m_18[2]);
    if (m_8 > 0.0f) {
        unsigned char a;
        float t = m_18[idx].m_0;
        if (t + m_8 > m_c)
            a = (unsigned char)((m_c - m_18[idx].m_0) * 255.0f / m_8);
        else
            a = 0xff;
        BES_NOD_SetObjsAlpha(m_4, a);
    }
    REN_RenderNOD(m_4, 0);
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
    void Detach(int a);                             // 0x10042730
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
class c_GAM_obj335 {
public:
    ~c_GAM_obj335();                                // 0x10033580
};
struct s_GAM_dynRef { int m_0; s_GAM_cellR *m_4; };
struct s_GAM_dynLst {
    unsigned int m_0;
    int m_4;
    s_GAM_dynRef *m_8;
    void Detach()
    {
        for (unsigned int j = 0; j < m_0; j++) {
            s_GAM_dynRef *r = &m_8[j];
            if (r->m_4) {
                r->m_4->Detach(0);
                r->m_4 = 0;
            }
        }
        GFREE(m_8);
        m_4 = 0;
        m_0 = 0;
    }
    void Release()
    {
        for (unsigned int j = 0; j < m_0; j++) {
            s_GAM_dynRef *r = &m_8[j];
            if (r->m_4) {
                r->m_4->Release();
                r->m_4 = 0;
            }
        }
        GFREE(m_8);
        m_4 = 0;
        m_0 = 0;
    }
};
struct s_GAM_dynEnt {
    c_GAM_obj335 *m_0;
    s_NOD *m_4;
    int m_8, m_c;
    s_GAM_dynLst m_10;
};
extern s_GAM_dynEnt g_10718570[32];

// FUNCTION: GAME 0x100dcee0
void GAM_FreeDyn(int full)
{
    for (unsigned int i = 0; i < 32; i++) {
        s_GAM_dynEnt *e = &g_10718570[i];
        s_GAM_dynLst *l = &e->m_10;
        if (full) {
            for (unsigned int j = 0; j < l->m_0; j++) {
                s_GAM_dynRef *r = &l->m_8[j];
                if (r->m_4) {
                    r->m_4->Detach(0);
                    r->m_4 = 0;
                }
            }
            GFREE(l->m_8);
            s_NOD *n = e->m_4;
            l->m_4 = 0;
            l->m_0 = 0;
            if (n) {
                BES_ReleaseNOD(n);
                e->m_4 = 0;
            }
            if (e->m_0) {
                delete e->m_0;
                e->m_0 = 0;
            }
        } else {
            l->Release();
        }
    }
}

struct s_GAM_mapRow { int m_0, m_4, m_8; unsigned short *m_c; int m_10; };
class c_GAM_list8 {
public:
    int GetF4();                                    // 0x10017ee0
    s_GAM_mapRow *GetData(int i);                   // 0x1000ede0
    int Clear();                                    // 0x1000e020
    unsigned int Add(unsigned short *t);            // 0x1000e610
    void SetData(int i, int d);                     // 0x1000edb0
    void Select(int a, int b);                      // 0x1000dca0
};
class c_GAM_text8 { public: void SetTextW(const unsigned short *s); }; // 0x10002c40
class c_GAM_combo8 {
public:
    int Get108();                                   // 0x1000b430
    int Conv(int v);                                // 0x1000b400
};
class c_GAM_mapDlg {
public:
    int OnMsg(void *id, unsigned int msg, int a, int b); // 0x100dfca0
    void SetMap(int a, int b);                      // 0x100e02c0
    void FillTexts(int a, int b);                   // 0x100e0400
    void Validate();                                // 0x100e0d70
    void Switch(int on);                            // 0x100e0c80
    void Commit();                                  // 0x100e0df0
    int _00[0x3c];
    c_GAM_list8 *m_f0;
    int m_f4;
    c_GAM_text8 *m_f8;
    int m_fc;
    void *m_100;
    int m_104;
    void *m_108;
    void *m_10c;
    c_GAM_combo8 *m_110;
    int _114[4];
    c_GAM_combo8 *m_124;
    int _128[0x51];
    int m_26c, m_270;
};

// FUNCTION: GAME 0x100dfca0
int c_GAM_mapDlg::OnMsg(void *id, unsigned int msg, int p, int q)
{
    int r = 0;
    switch (msg) {
    case 0x501:
        if (id == m_f0) {
            int b = 0;
            int a = 0;
            s_GAM_mapRow *d = m_f0->GetData(m_f0->GetF4());
            m_270 = d->m_0;
            m_f8->SetTextW(d->m_c);
            SetMap(d->m_10, d->m_4);
            int s = m_110->Get108();
            if (s != 0xeeeeeeee)
                a = m_110->Conv(s);
            s = m_124->Get108();
            if (s != 0xeeeeeeee)
                b = m_124->Conv(s);
            FillTexts(a, b);
            Validate();
            r = 1;
        }
        if (id == m_100)
            r = 1;
        break;
    case 0x101:
        if (id == m_108) {
            Switch((m_26c - 1) & 1);
            r = 1;
        }
        if (id == m_10c) {
            Commit();
            r = 1;
        }
        break;
    case 0x503:
        if (id == m_f0) {
            Commit();
            r = 1;
        }
        break;
    case 0x701:
        Validate();
        r = 1;
        break;
    }
    return r;
}

class c_GAM_music {
public:
    ~c_GAM_music();                                 // 0x10110d60
    int Update();                                   // 0x10110d80
    int Play(int ms);                               // 0x10110f00
};
extern int g_1071bbd0;
extern unsigned int g_1071bbd4;
extern unsigned int g_1071baa8;
extern unsigned long g_1071bbac;
extern c_GAM_music *g_1071baac;
extern c_GAM_music *g_1071bb6c;
unsigned int GAM_10023a30();                        // 0x10023a30
void GAM_100e3cb0();                                // 0x100e3cb0
inline void GAM_MusicStart()
{
    if (g_1071bbd0 && !(g_1071bbd4 & 0x20)) {
        if (g_1071bbd4 & 1)
            SNDS_Music_Stop(g_1071bbac);
        g_1071bbac = 1;
        g_1071bbd4 |= 1;
        SNDS_Music_Play(1, 100, (void *)2);
    }
}

// FUNCTION: GAME 0x100e3e50
int GAM_MusicTick()
{
    if (g_1071bbd0) {
        unsigned int t = GAM_10023a30();
        if (g_1071baac && !g_1071baac->Update()) {
            if (g_1071baac)
                delete g_1071baac;
            g_1071baac = 0;
        }
        if (!(g_1071bbd4 & 3)) {
            if (g_1071bbd4 & 0x40)
                GAM_MusicStart();
            else
                GAM_100e3cb0();
        } else if (g_1071bbd4 & 2) {
            g_1071bb6c->Update();
            if (g_1071baa8 && g_1071baa8 < t) {
                g_1071baa8 = 0;
                g_1071bbd4 &= ~2;
                if (g_1071baac)
                    delete g_1071baac;
                g_1071baac = g_1071bb6c;
                g_1071bb6c->Play(2000);
                if (g_1071bbd4 & 0x40)
                    GAM_MusicStart();
                else
                    GAM_100e3cb0();
            }
        }
    }
    return 1;
}

struct s_GAM_sphT { c_Vector3 m_0; float m_c; int m_10, m_14; };
struct s_GAM_sphL { unsigned int m_0; s_GAM_sphT *m_4; };
struct s_GAM_posA { c_Vector3 m_0; float m_c; };
extern unsigned int g_106c4e48;
extern s_GAM_sphT g_106c78d8[];
inline c_Vector3 GAM_XForm(s_GAM_mat8 *m, const c_Vector3 &p)
{
    c_Vector3 v;
    if (!m)
        return p;
    float w = 1.0f / (p.x * m->m[0][3] + p.y * m->m[1][3] + p.z * m->m[2][3] + m->m[3][3]);
    v.x = (p.x * m->m[0][0] + p.y * m->m[1][0] + p.z * m->m[2][0] + m->m[3][0]) * w;
    v.y = (p.x * m->m[0][1] + p.y * m->m[1][1] + p.z * m->m[2][1] + m->m[3][1]) * w;
    v.z = (p.x * m->m[0][2] + p.y * m->m[1][2] + p.z * m->m[2][2] + m->m[3][2]) * w;
    return v;
}

// STUB: GAME 0x100d5e50 frame layout and register allocation
void GAM_AddSpheres(s_GAM_sphL *l, s_GAM_posA *p)
{
    unsigned int n = g_106c4e48;
    if (n == 0x100)
        return;
    s_GAM_mat8 m;
    float a = p->m_c;
    float c = (float)cos(a);
    float s = (float)sin(a);
    memset(&m, 0, sizeof(m));
    m.m[0][0] = c;
    m.m[0][1] = -s;
    m.m[1][0] = s;
    m.m[1][1] = c;
    m.m[2][2] = 1.0f;
    m.m[3][3] = 1.0f;
    *(c_Vector3 *)m.m[3] = p->m_0;
    for (unsigned int i = 0; i < l->m_0; i++) {
        s_GAM_sphT *t = &g_106c78d8[n];
        *t = l->m_4[i];
        t->m_0 = GAM_XForm(&m, l->m_4[i].m_0);
        g_106c4e48 = ++n;
        if (n == 0x100)
            return;
    }
}

int GAM_EnumItems(int *ids, unsigned int *n);       // 0x10126840
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
unsigned short *GAM_INV_GetItemText(int id);        // 0x10126900
struct s_GAM_idList { unsigned int m_0; int *m_4; };
class c_GAM_itemDlg {
public:
    void SetIds(s_GAM_idList *l);                   // 0x10106990
    void SetDefault();                              // 0x10106730
    int _00[0x75];
    c_GAM_list8 *m_1d4;
    c_GAM_list8 *m_1d8;
};

// FUNCTION: GAME 0x10106990
void c_GAM_itemDlg::SetIds(s_GAM_idList *a)
{
    unsigned int cnt;
    unsigned int i, j;
    if (!a)
        return;
    if (!a->m_0) {
        SetDefault();
        return;
    }
    m_1d4->Clear();
    m_1d8->Clear();
    GAM_EnumItems(0, &cnt);
    int *ids = new int[cnt];
    GAM_ZeroMem(ids, cnt * 4);
    GAM_EnumItems(ids, &cnt);
    s_GAM_idList l = *a;
    for (i = 0; i < l.m_0; i++)
        for (j = 0; j < cnt; j++)
            if (ids[j] == l.m_4[i]) {
                ids[j] = 0xaaaaaaaa;
                break;
            }
    for (i = 0; i < cnt; i++)
        if (ids[i] != 0xaaaaaaaa)
        {
            unsigned int r = m_1d4->Add(GAM_INV_GetItemText(ids[i]));
            m_1d4->SetData(r, ids[i]);
        }
    m_1d4->Select(0, 1);
    for (i = 0; i < l.m_0; i++) {
        unsigned int r = m_1d8->Add(GAM_INV_GetItemText(l.m_4[i]));
        m_1d8->SetData(r, l.m_4[i]);
    }
    m_1d8->Select(0, 1);
    delete ids;
}

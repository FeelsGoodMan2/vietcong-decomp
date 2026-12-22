// Assorted game functions, second pass (slice 8, part 11).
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
    virtual int FitW(int f, float s, float w, unsigned short *t); // +0x104
    virtual void PrintW(float x, float y, int font, float sx, float sy, int col, unsigned short *t); // +0x108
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

unsigned int GAM_101d7632(const unsigned short *s); // 0x101d7632
void GAM_CON_ExpandKeysE(unsigned short *s, int n); // 0x1011be50
extern unsigned short g_10762b04[];
extern int g_10777388, g_1077738c, g_10777390;
extern int g_107773c8, g_107773cc, g_107773d0, g_107773d4;
extern int g_10777408, g_1077740c, g_10777414, g_10777418, g_10777424, g_1077742c;
extern float g_10777398, g_1077741c, g_10777420;
inline int GAM_IsSep(unsigned short c)
{
    return c == ' ' || c == '\t' || c == '.' || c == ',' || c == ';' || c == '\'' || c == '"';
}

// STUB: GAME 0x1011c2f0 one more stack slot and different register allocation
void GAM_CON_PrintText(unsigned short *t)
{
    if (!t)
        return;
    g_1077740c += g_10777414;
    GAM_CON_ExpandKeysE(t, GAM_101d7632(t));
    int col = ((int)(g_10777398 * 255.0f) << 24) | (g_10777424 & 0xffffff);
    int x = g_107773cc + g_10777408 + g_10777388;
    float w = (float)(g_10777390 - g_107773d0 - x + g_10777388);
    int n = GAM_101d7632(g_10762b04);
    int i = 0;
    while (i < n) {
        unsigned short *s = &g_10762b04[i];
        int k = g_1077748c->FitW(g_10777418, g_1077741c, w, s);
        int e = i + k;
        if (e < n && !GAM_IsSep(g_10762b04[e])) {
            e--;
            while (e > i && !GAM_IsSep(g_10762b04[e]))
                e--;
            if (e > i)
                k = e - i + 1;
        }
        i += k;
        unsigned short c = g_10762b04[i];
        g_10762b04[i] = 0;
        if (!g_1077742c)
            g_1077748c->PrintW((float)x, (float)g_107773d4 + g_1077738c + g_1077740c, g_10777418, g_1077741c, g_10777420, col, s);
        g_10762b04[i] = c;
        g_1077740c += (int)(g_1077748c->FontH(g_10777418) * g_10777420);
    }
    g_10777414 = g_107773c8;
}

// Assorted game functions, second pass (slice 8, part 10).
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
void GAM_101d75d8(unsigned short *d, const unsigned short *s); // 0x101d75d8
unsigned short *GAM_10112ac0(int key);              // 0x10112ac0
extern int g_10777428;
extern unsigned short g_10762b04[];

// FUNCTION: GAME 0x1011be50
void GAM_CON_ExpandKeys(unsigned short *s, int n)
{
    unsigned short key[20];
    int i, k;
    int o;
    if (!g_10777428) {
        memcpy(g_10762b04, s, n * 2);
        g_10762b04[n] = 0;
        return;
    }
    i = 0;
    o = 0;
    for (; i < n; i++) {
        if (s[i] == '^') {
            for (k = i + 1; k < n && k - i - 1 < 20 && isdigit(s[k]); k++)
                key[k - i - 1] = s[k];
            if (k > i + 1) {
                k = k - i - 1;
                key[k] = 0;
                unsigned short *p = GAM_10112ac0(_wtoi((wchar_t *)key));
                if (p) {
                    GAM_101d75d8(&g_10762b04[o], p);
                    o += GAM_101d7632(p);
                    i += k;
                } else
                    g_10762b04[o++] = s[i];
            } else
                g_10762b04[o++] = s[i];
        } else
            g_10762b04[o++] = s[i];
    }
    g_10762b04[o] = 0;
}

struct s_GAM_quad8 {
    float m_x0, m_y0, m_x1, m_y1;
    float m_u0, m_v0, m_u1, m_v1;
    unsigned long m_col;
    void *m_buf;
    unsigned int *m_num;
};
int GAM_AddQuad(s_GAM_quad8 *q, float z);           // 0x10112e70
struct s_GAM_vert8 { float m_0[4]; int m_10; float m_14[2]; };
struct s_GAM_face8 { int _00[60]; int m_f0; };
class c_GAM_plr8 {
public:
    void GetGroup(c_GAM_plr8 **out, unsigned int *n, int a); // 0x1017b720
    int IsDead();                                   // 0x1018cc80
    void *EnsureWeaponDef();                        // 0x1018d570
    int _00[4];
    int m_10;
    int _14[0x2d];
    int m_c8;
    int _cc[0x10];
    s_GAM_face8 *m_10c;
    int _110[0x358];
    unsigned long m_e70;
};
extern float g_10762b00;
extern int g_1071dad0;
extern float g_1077735c[];

// FUNCTION: GAME 0x1011ad10
void GAM_DrawGroup(c_GAM_plr8 *p)
{
    unsigned int cnt;
    c_GAM_plr8 *w = p;
    float y;
    c_GAM_plr8 *list[32];
    s_GAM_quad8 q;
    unsigned int n = 32;
    s_GAM_vert8 v[6];
    w->GetGroup(list, &n, 1);
    y = 40.0f;
    for (int i = 0; i < n; i++) {
        q.m_x0 = (10.0f + g_10762b00);
        cnt = 0;
        q.m_num = &cnt;
        q.m_buf = v;
        q.m_y0 = y;
        q.m_x1 = (10.0f + g_10762b00) + 64.0f;
        q.m_u0 = 0.0f;
        q.m_y1 = y + 64.0f;
        q.m_v0 = 0.0f;
        q.m_u1 = 1.0f;
        q.m_v1 = 1.0f;
        if (list[i]->IsDead())
            q.m_col = 0x50888888;
        else if (g_1071dad0)
            q.m_col = 0xffffffff;
        else if (g_1077735c[list[i]->m_10] > 0.0f) {
            float a = g_1077735c[list[i]->m_10] * 255.0f;
            if (a > 255.0f)
                a = 255.0f;
            q.m_col = ((int)a << 24) + 0xffffff;
        }
        else
            q.m_col = 0;
        if (q.m_col) {
            GAM_AddQuad(&q, 1.0f);
            g_1077748c->DrawPrim(v, cnt / 3, 0x144, 4, list[i]->m_10c->m_f0, 3, 1, 1);
        }
        y += 80.0f;
    }
}

extern float g_10770d30;
extern int g_1075cd78;

// FUNCTION: GAME 0x10126be0
void GAM_DrawStance(c_GAM_plr8 *p, int up)
{
    unsigned int n = 0;
    float y0, h, w, x0;
    s_GAM_quad8 q;
    s_GAM_vert8 v[12];
    g_1077748c->GetScreen(&x0, &y0, &w, &h);
    float x = x0 + w - 41.0f;
    float y = y0 + h - 122.0f;
    if (up)
        y -= 40.0f;
    q.m_num = &n;
    q.m_buf = v;
    q.m_u0 = 129.0f;
    if (p->m_c8 & 0x200)
        q.m_u0 = 164.0f;
    q.m_v0 = 114.0f;
    q.m_u1 = q.m_u0 + 33.0f;
    q.m_v1 = 147.0f;
    q.m_col = 0xffffffff;
    q.m_x0 = x;
    q.m_y0 = y;
    q.m_x1 = x + 33.0f;
    q.m_y1 = y + 33.0f;
    GAM_AddQuad(&q, 1.0f / g_10770d30);
    g_1077748c->SetZ(0);
    g_1077748c->DrawPrim(v, n / 3, 0x144, 4, g_1075cd78, 3, 1, 1);
    g_1077748c->SetZ(1);
}

struct s_GAM_eq8 { int _00[3]; char m_c[1]; };
extern s_GAM_eq8 *g_10830024[0xa0];
extern c_GAM_plr8 *g_1080d458;

// FUNCTION: GAME 0x10138790
int CALLBACK GAM_WeaponDlgProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp)
{
    char buf[1000];
    unsigned int i;
    int n;
    switch (msg) {
    case WM_INITDIALOG: {
        HWND list = GetDlgItem(wnd, 0x3f5);
        int sel;
        while (SendMessageA(list, LB_DELETESTRING, 0, 0) > 0)
            ;
        n = 0;
        sel = 0;
        for (i = 0; i < 0xa0; i++)
            if (g_10830024[i]) {
                sprintf(buf, "%s", g_10830024[i]->m_c);
                SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)buf);
                if (g_10830024[i] == g_1080d458->EnsureWeaponDef())
                    sel = n;
                n++;
            }
        SendMessageA(list, LB_SETCURSEL, sel, 0);
        SetFocus(wnd);
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK: {
            HWND list = GetDlgItem(wnd, 0x3f5);
            int r = SendMessageA(list, LB_GETCURSEL, 0, 0);
            n = 0;
            for (i = 0; i < 0xa0; i++)
                if (g_10830024[i]) {
                    if (r == n)
                        break;
                    n++;
                }
            if (i == 0xa0)
                EndDialog(wnd, 0);
            EndDialog(wnd, i);
            break;
        }
        case IDCANCEL:
            EndDialog(wnd, 0);
            break;
        }
        break;
    }
    return 0;
}

__declspec(dllimport) int SNDS_SetHearableRatio(float f);
__declspec(dllimport) int SNDS_GetHearableRatio(float *f);
__declspec(dllimport) int SNDS_SetEnvironment(unsigned long a, unsigned long b, float f);
__declspec(dllimport) int SNDS_GetEnvironment(unsigned long *a, unsigned long *b, float *f);
__declspec(dllimport) void COM_SndExt_PlayerFade_SetInWater(float a, float b);
__declspec(dllimport) void *COM_SndCtrl_Create(void *a, unsigned long b, unsigned long c);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long a);
__declspec(dllimport) int SNDS_PlaySound(unsigned long p, unsigned long id, void *o, unsigned long a, unsigned long b,
    unsigned long c, unsigned long d, unsigned long e);
extern int g_107790c0;
extern float g_107790c4, g_107790c8, g_107790d4;
extern unsigned long g_107790cc, g_107790d0;

// FUNCTION: GAME 0x1012e400
void GAM_SetInWater(c_GAM_plr8 *p, float dt)
{
    int in = p != 0;
    if (in == g_107790c0) {
        if (in) {
            g_107790c4 += dt * 3.0f;
            if (g_107790c4 > 1.0f)
                g_107790c4 = 1.0f;
        } else {
            g_107790c4 -= dt * 3.0f;
            if (g_107790c4 < 0.0f)
                g_107790c4 = 0.0f;
        }
        return;
    }
    g_107790c0 = in;
    if (in) {
        SNDS_GetHearableRatio(&g_107790c8);
        SNDS_GetEnvironment(&g_107790cc, &g_107790d0, &g_107790d4);
        g_107790c4 = 0.1f;
        SNDS_SetHearableRatio(g_107790c8 * 0.3f);
        SNDS_SetEnvironment(22, 0, 1.0f);
        COM_SndExt_PlayerFade_SetInWater(0.5f, 0.4f);
        if (p->m_e70)
            SNDS_PlaySound(COM_SndExt_GetPlayer(4), p->m_e70, COM_SndCtrl_Create(0, 0x17, 0), 0x17, 0, 0x2002000, 0, 0);
    } else {
        SNDS_SetHearableRatio(g_107790c8);
        SNDS_SetEnvironment(g_107790cc, g_107790d0, g_107790d4);
        COM_SndExt_PlayerFade_SetInWater(1.0f, 0.4f);
    }
}

__declspec(dllimport) void *INI_read_file(const char *file, char *sec, char *fmt, unsigned long *n, int a);
__declspec(dllimport) void INI_release(void *p);
__declspec(dllimport) void COM_TXT_CutSpacesAtEnd(char *t);
__declspec(dllimport) void COM_TXT_CutSpacesOnBegining(char *t);
__declspec(dllimport) void COM_message(char *fmt, ...);
struct s_NOD;
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
class c_GAM_effEnt {
public:
    void Remove(void *child);                       // 0x10042730
};
class c_GAM_effObj {
public:
    ~c_GAM_effObj() { Release(); }
    void Release();                                 // 0x10033580
    int m_0;
};
struct s_GAM_effUse { int m_0; c_GAM_effEnt *m_4; };
class c_GAM_geff {
public:
    int Load(char *a, char *b, float f);            // 0x100dc8d0
    void Free()
    {
        for (unsigned int i = 0; i < m_10; i++) {
            s_GAM_effUse *u = &m_18[i];
            if (u->m_4) {
                u->m_4->Remove(0);
                u->m_4 = 0;
            }
        }
        GFREE(m_18);
        m_14 = 0;
        m_10 = 0;
        if (m_4) {
            BES_ReleaseNOD(m_4);
            m_4 = 0;
        }
        if (m_0) {
            delete m_0;
            m_0 = 0;
        }
    }
    c_GAM_effObj *m_0;
    s_NOD *m_4;
    int m_8, m_c;
    unsigned int m_10, m_14;
    s_GAM_effUse *m_18;
};
extern c_GAM_geff g_10718570[32];

// FUNCTION: GAME 0x100dcd00
void GAM_GEFF_Load()
{
    unsigned int i;
    unsigned long n;
    float f;
    char *ini;
    char b[256];
    char a[256];
    for (i = 0; i < 32; i++)
        g_10718570[i].Free();
    ini = (char *)INI_read_file("ini\\geff.txt", "GEFF", "issf", &n, 0);
    i = 0;
    if (n > 0) {
        char *p = ini;
        do {
            unsigned int id = *(unsigned int *)p;
            p += 4;
            if (id > 0 && id < 32) {
                strcpy(a, p);
                p += 64;
                COM_TXT_CutSpacesOnBegining(a);
                COM_TXT_CutSpacesAtEnd(a);
                strcpy(b, p);
                p += 64;
                COM_TXT_CutSpacesOnBegining(b);
                COM_TXT_CutSpacesAtEnd(b);
                f = *(float *)p;
                p += 4;
                g_10718570[id].Load(a, b, f);
            } else {
                if (id >= 32)
                    COM_message("ini\\geff.txt item index out of range");
                p += 128;
            }
            i++;
        } while (i < n);
    }
    INI_release(ini);
}

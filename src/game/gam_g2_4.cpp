// Part A group 4: font helpers, sarea, mission end, class limits, replay ctor, timer init, step-out-car.
#include <windows.h>
#include <string.h>

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

class c_Vector3 {
public:
    float x, y, z;
};

struct s_COM_sarea {
    unsigned char _00[0x30];
    float m_30;
};

__declspec(dllimport) unsigned long COM_WAY_FindSndSw(c_Vector3 *p);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long id);

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual c_Vector3 *GetCam();                    // +0x70 (28)
    virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual float TextWidth(int font, float scale, char *s); // +0xf0 (60)
    virtual void V61();
    virtual void Print(float x, float y, int font, float sx, float sy, unsigned long col, char *s); // +0xf8 (62)
};
extern c_GAM_drv7 *g_1077748c;

class c_GAM_ply8 {
public:
    float GetSAreaValue();                          // 0x10177ce0
};
extern c_GAM_ply8 *g_1080d458;
extern int g_1077814c;

class c_GAM_c2480 {
public:
    float Func_10128cb0();
};

class c_GAM_10777d28 {
public:
    void Func_101366b0();
    void Func_10136800();

    int m_00;
    int m_04;
    int m_08;
    float m_0c;
    float m_10;
};

extern unsigned int g_107792a8[40];

class c_GAM_79dfc8 {
public:
    c_GAM_79dfc8();

    int m_00;
    int m_04;
    char m_08[0x80];
    int m_88;
    int m_8c;
};

extern int g_107943c0;

class c_GAM_4f50 {
public:
    c_GAM_4f50(int a, int b);                       // 0x10104f50

    unsigned char _00[0x2c];
};

class c_GAM_timer {
public:
    void Init();

    unsigned long m_00;
    c_GAM_4f50 *m_04;
};

class c_GAM_player {
public:
    void USE_Do(int a);                             // 0x10179d90
};

struct s_GAM_PL_678 {
    void UpdateOcc();                               // 0x101a4040
    void Func_101a4240();

    c_GAM_player *m_00;
    int _04[7];
    int m_20;
    int _24[11];
    int m_50;
    int _54[3];
    int m_60;
    unsigned char _64[0x10c];
    int m_170;
};

// FUNCTION: GAME 0x10122d00
float GAM_10122d00(char *s, int font)
{
    if (s)
        return g_1077748c->TextWidth(font, 1.0f, s);
    return 0.0f;
}

// STUB: GAME 0x10128cb0 VC6 tail-calls GetSAreaValue instead of call+ret
float c_GAM_c2480::Func_10128cb0()
{
    if (g_1077814c && g_1080d458)
        return g_1080d458->GetSAreaValue();
    unsigned long sw = COM_WAY_FindSndSw(g_1077748c->GetCam());
    if (sw)
        return COM_SAREA_Get(sw)->m_30 * 0.01f;
    return 1.0f;
}

// FUNCTION: GAME 0x101366b0
void c_GAM_10777d28::Func_101366b0()
{
    if (m_00 == 1 || m_08)
        return;
    m_08 = 4;
    m_0c = 12.0f;
    m_10 = 0.0f;
}

// STUB: GAME 0x10136800 VC6 caches zero in edx for m_10 store
void c_GAM_10777d28::Func_10136800()
{
    if (m_00 == 1 || m_08)
        return;
    m_08 = 3;
    if (m_04 == 3) {
        m_0c = 1.0f;
        m_10 = 0.0f;
        return;
    }
    m_0c = 6.0f;
    m_10 = 0.0f;
}

// FUNCTION: GAME 0x1013e320
void SC_MP_SRV_SetClassLimitsForDM()
{
    memset(g_107792a8, 0, sizeof(g_107792a8));
    g_107792a8[19] = (unsigned int)-1;
    g_107792a8[39] = (unsigned int)-1;
}

// FUNCTION: GAME 0x10149350
c_GAM_79dfc8::c_GAM_79dfc8()
{
    m_00 = 0;
    m_04 = 25;
    strcpy(m_08, "vcreplay");
    m_8c = 0;
    m_88 = 0;
}

// FUNCTION: GAME 0x10149860
void c_GAM_timer::Init()
{
    g_107943c0 = 0;
    m_04 = new c_GAM_4f50(4, 1800000);
    m_00 = timeGetTime();
}

// FUNCTION: GAME 0x101a4240
void s_GAM_PL_678::Func_101a4240()
{
    m_00->USE_Do(0);
    m_20 = 0;
    m_50 = 0;
    m_60 = 0;
    m_170 = 0;
    UpdateOcc();
}

// FUNCTION: GAME 0x101b95f0
void SC_Fnt_Write(float a, float b, char *c, float d, unsigned long e)
{
    g_1077748c->Print(a, b, 0, d, d, e, c);
}

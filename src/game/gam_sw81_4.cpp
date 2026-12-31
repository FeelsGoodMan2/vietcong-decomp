// Swarm worker 81: debug text overlay.
#include <windows.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
__declspec(dllimport) int INP_GetKey(unsigned long key);
__declspec(dllimport) unsigned long DEV_REN_GetAndClear_DEV_REN_sphere_visible_count();
__declspec(dllimport) void CALC_STAT_DoTick(float dt);
__declspec(dllimport) int CALC_STAT_WriteInfo(unsigned long i, char *buf);
__declspec(dllimport) void PHS_GetSndPhsInfo(unsigned long *a, unsigned long *b, unsigned long *c, unsigned long *d,
                                             unsigned long *e, c_Vector3 *pos, float *f, float *g, float *h,
                                             float *i, char **log);
__declspec(dllimport) int COM_REN_GetCameraLocked();

class c_GAM_drv7 {
public:
#define V8(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); \
    virtual void a##4(); virtual void a##5(); virtual void a##6(); virtual void a##7();
    V8(a) V8(b) V8(c)
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual float *GetCam();                        // +0x70
    virtual void d5(); virtual void d6(); virtual void d7();
    V8(e) V8(f) V8(g)
    virtual void h0(); virtual void h1(); virtual void h2();
    virtual unsigned int FontH(int font);           // +0xec
    virtual void h4(); virtual void h5(); virtual void h6();
    virtual void __cdecl Print(float x, float y, int font, float sx, float sy, int col, char *fmt, ...); // +0xfc
};
extern c_GAM_drv7 *g_1077748c;
extern float g_107774b8, g_10778f54;
extern int g_10778f4c, g_10778f50;
extern int g_10777d28, g_10777d94;
extern int g_10778f48, g_10778f58, g_10778f5c, g_10778f60, g_10778f64, g_10778f68, g_10778f6c;
extern int g_10778f70, g_10778f74, g_10778f78, g_10778f7c, g_10778f80, g_10778f84, g_10778144;
extern float g_10777648, g_107781bc;
extern c_Vector3 g_10778178;
extern int g_10777858;
extern unsigned int g_108036cc;
extern float g_108036a8[];
struct c_GAM_ply8 {
    int _00[0x18a];
    int m_628;
    int m_62c;
};
extern c_GAM_ply8 *g_1080d458;
class c_GAM_player;
extern c_GAM_player *g_1080d45c;

class c_GAM_bmap {
public:
    unsigned char GetA(float x, float y);           // 0x100d94a0
    unsigned char GetB(float x, float y);           // 0x100d9500
};
struct s_GAM_d9940 {
    float Get14();                                  // 0x100d9940
};
struct s_GAM_rel12 { int _00[4]; };
extern s_GAM_rel12 g_106c4e10;

void GAM_1012a470();                                // 0x1012a470
void GAM_1012a5c0();                                // 0x1012a5c0
void GAM_DbgSound();                                // 0x1012a7b0
void GAM_DrawMouse();                               // 0x1012ab30
void GAM_DrawOsi();                                 // 0x1012af30
void GAM_1012afb0();                                // 0x1012afb0
void GAM_DrawCamLock();                             // 0x1012b150
void GAM_1012b1d0(c_GAM_player *p);                 // 0x1012b1d0
void GAM_1012bac0();                                // 0x1012bac0
void GAM_DrawAiVisib();                             // 0x1012bd00

inline void GAM_DbgNextLine81() { g_107774b8 += g_1077748c->FontH(g_10778f4c) * g_10778f54; }

#define DBG_PRINT g_1077748c->Print(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50,
static __forceinline void GAM_DbgAddKey(char *text, unsigned int key)
{
    char num[10];
    sprintf(num, "%d ", key);
    strcat(text, num);
}

// FUNCTION: GAME 0x1012be00
void GAM_1012be00(float dt)
{
    unsigned int i;
    char text[260];
    g_107774b8 = 5.0f;
    if (g_10777d28 == 1 && g_10777d94) {
        DBG_PRINT "DEDICATED SERVER RUNNING");
        GAM_DbgNextLine81();
    }
    if (g_10778f48)
        GAM_1012a470();
    if (g_10778f58) {
        strcpy(text, "keys: ");
        for (i = 0; i < 256; i++) {
            if (INP_GetKey(i))
                GAM_DbgAddKey(text, i);
        }
        DBG_PRINT text);
        GAM_DbgNextLine81();
    }
    if (g_10778f5c)
        GAM_DrawMouse();
    if (g_10778f60) {
        DBG_PRINT "Cam pos: %3.2f,%3.2f,%3.2f  rx: %2.2f  rz: %2.2f", g_10778178.x, g_10778178.y,
                  g_10778178.z, g_10777648, g_107781bc);
        GAM_DbgNextLine81();
    }
    if (g_10778f64) {
        DBG_PRINT "sph tests: %d", DEV_REN_GetAndClear_DEV_REN_sphere_visible_count());
        GAM_DbgNextLine81();
    }
    if (g_10778f68) {
        i = 0;
        CALC_STAT_DoTick(dt);
        while (CALC_STAT_WriteInfo(i, text)) {
            if (i == 0)
                GAM_DbgNextLine81();
            DBG_PRINT text);
            GAM_DbgNextLine81();
            i++;
        }
    }
    if (g_10778f6c)
        GAM_1012afb0();
    if (g_10778f70) {
        GAM_1012a5c0();
        GAM_DbgSound();
    }
    if (g_10778f74) {
        unsigned long idx0, idx1, id0, id1, id2;
        c_Vector3 pos;
        float vol, fre, loo, fri;
        char *log;
        PHS_GetSndPhsInfo(&idx0, &idx1, &id0, &id1, &id2, &pos, &vol, &fre, &loo, &fri, &log);
        DBG_PRINT "SndPhs: idx[%d,%d],id=[%d,%d,%d],pos[%.1f,%.1f,%.1f],vol=%.1f,fre=%.1f,loo=%.1f,fri=%.1f,log=%s",
                  idx0, idx1, id0, id1, id2, pos.x, pos.y, pos.z, vol, fre, loo, fri, log);
        GAM_DbgNextLine81();
    }
    if (g_10778f78 && g_1080d458) {
        DBG_PRINT "cur anim group and id: %c  %d", g_1080d458->m_628 + 'A', g_1080d458->m_62c);
        GAM_DbgNextLine81();
        if (g_108036cc > 0) {
            DBG_PRINT "fpv anim time: %2.2f", g_108036a8[g_108036cc * 11]);
            GAM_DbgNextLine81();
        }
    }
    if (g_10778f7c && g_10777858 == 2) {
        DBG_PRINT "Level Bitmap : Ai:%d  Rain:%d  VisMult: %2.4f",
                  ((c_GAM_bmap *)&g_106c4e10)->GetB(g_1077748c->GetCam()[0], g_1077748c->GetCam()[1]),
                  ((c_GAM_bmap *)&g_106c4e10)->GetA(g_1077748c->GetCam()[0], g_1077748c->GetCam()[1]),
                  ((s_GAM_d9940 *)&g_106c4e10)->Get14());
        GAM_DbgNextLine81();
    }
    if (g_10778f80)
        GAM_1012bac0();
    if (g_10778f84)
        GAM_DrawAiVisib();
    if (g_10778144) {
        DBG_PRINT "Game paused");
        GAM_DbgNextLine81();
    }
    if (COM_REN_GetCameraLocked())
        GAM_DrawCamLock();
    GAM_DrawOsi();
    GAM_1012b1d0(g_1080d45c);
}

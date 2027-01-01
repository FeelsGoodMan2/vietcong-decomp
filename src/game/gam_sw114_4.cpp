// Speech subtitles.
#include <windows.h>
#include <math.h>
#include <float.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
class c_GAM_speech {
public:
    c_Vector3 GetPos();                             // 0x1011a240
    unsigned int m_0;               // lines
    char **m_4;
    int _08[8];
    int m_28;
    int m_2c;                       // flags
    unsigned int m_30;              // color
    float m_34;
    int _38[5];
};
class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27();
    virtual c_Vector3 *GetCam();                    // +0x70
    virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual unsigned int LineH(int font);           // +0xec
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65();
    virtual void Print(float x, float y, float z, float sx, float sy, unsigned int color,
                       char *s);                    // +0x108
};
extern int g_107967fc;
extern unsigned int g_1071d06c;
extern c_GAM_speech g_1071d078[];
extern int g_107776d0, g_10779290, g_10779294, g_10777324;
extern float g_10777488, g_10777484;
extern int g_1020da7c;
extern int g_10777d28;
extern c_GAM_drv7 *g_1077748c;

// STUB: GAME 0x1011a360 registers and x87 order, logic complete
void GAM_1011a360(int a)
{
    if (g_107967fc || !g_1071d06c)
        return;
    float y;
    if (!g_107776d0 && !g_10779290 && !g_10779294 && !g_10777324) {
        if (a)
            return;
        if (g_1020da7c == 2)
            y = g_10777484 * 0.5f + 100.0f;
        else
            y = g_10777484 - 140.0f;
    } else {
        if (!a)
            return;
        y = g_10777484 * 0.85f + 10.0f;
    }
    float x;
    if (g_10777d28 != 1) {
        float best = FLT_MAX;
        int bi;
        for (unsigned int i = 0; i < g_1071d06c; i++) {
            c_Vector3 p = g_1071d078[i].GetPos();
            c_Vector3 c;
            c = *g_1077748c->GetCam();
            float dx = p.x - c.x;
            float dy = p.y - c.y;
            float dz = p.z - c.z;
            float d = (float)sqrt(dx * dx + dy * dy + dz * dz);
            if (d < best) {
                best = d;
                bi = i;
            }
        }
        if (!(best < FLT_MAX))
            return;
        c_GAM_speech *e = &g_1071d078[bi];
        if (e->m_2c & 8)
            x = (g_10777488 - 600.0f) * 0.5f;
        else
            x = 135.0f;
        float yy = y;
        if (e->m_28)
            return;
        for (unsigned int j = 0; j < e->m_0; j++) {
            float f = j ? e->m_34 : 0.0f;
            unsigned int col = e->m_30 ? e->m_30 : 0xc8ffffff;
            g_1077748c->Print(f + x, yy, 0.0f, 1.0f, 1.0f, col, e->m_4[j]);
            yy += (float)g_1077748c->LineH(0);
        }
    } else {
        for (unsigned int i = 0; i < g_1071d06c; i++) {
            c_GAM_speech *e = &g_1071d078[i];
            if (e->m_2c & 8)
                x = (g_10777488 - 600.0f) * 0.5f;
            else
                x = 135.0f;
            float yy = y;
            if (!e->m_28) {
                for (unsigned int j = 0; j < e->m_0; j++) {
                    float f = j ? e->m_34 : 0.0f;
                    unsigned int col = e->m_30 ? e->m_30 : 0xc8ffffff;
                    g_1077748c->Print(f + x, yy, 0.0f, 1.0f, 1.0f, col, e->m_4[j]);
                    yy += (float)g_1077748c->LineH(0);
                }
                y = yy;
            }
        }
    }
}

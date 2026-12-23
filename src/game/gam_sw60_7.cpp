// Swarm 60, part 7: spectator overlay.
#include <windows.h>
#include <stdio.h>
#include <math.h>
#include <wchar.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long buf);

class c_GAM_drv607 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32();
    virtual void GetRect(float *x, float *y, float *w, float *h); // +0x84
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59(); virtual void V60(); virtual void V61();
    virtual void V62(); virtual void V63();
    virtual float TextW(int font, float sx, unsigned short *s); // +0x100
    virtual void V65();
    virtual void Print(float x, float y, int font, float sx, float sy, int col, unsigned short *s); // +0x108
};
extern c_GAM_drv607 *g_1077748c;
struct s_GAM_rel12 { int m_0; float m_4, m_8; };
extern s_GAM_rel12 g_107aecc0;
extern s_GAM_rel12 g_1079dfc8;
extern int g_1079dfcc;

class c_GAM_spectator {
public:
    void UpdatePlayers();                           // 0x101486d0
    void Draw();
    int m_mode;
    float m_4;
    unsigned char m_8;              // +0x08
    int _0c[0x14f];
    unsigned short *m_548;          // +0x548
    unsigned int m_54c;
    int *m_550;                     // +0x550
    unsigned short *m_554[64];      // +0x554
    float m_654[5];                 // +0x654
    int m_668;                      // +0x668
    int m_66c;                      // +0x66c
};

// STUB: GAME 0x10147230 frame size 4 bytes short, registers
void c_GAM_spectator::Draw()
{
    UpdatePlayers();
    if (!m_548 || (m_8 & 1))
        return;
    float x0, y0, w, h;
    g_1077748c->GetRect(&x0, &y0, &w, &h);
    float right = x0 + w;
    float bottom = y0 + h;
    float tw = g_1077748c->TextW(6, 1.0f, m_548);
    g_1077748c->Print(right - tw - 20.0f, bottom - 20.0f, 6, 1.0f, 1.0f, -1, m_548);
    if (m_550) {
        unsigned int cnt;
        int first;
        if (m_54c <= 8) {
            first = 0;
            cnt = m_54c;
        } else {
            first = *m_550 - 4;
            cnt = 8;
            if (first < 0)
                first = 0;
            else if (first + 8 > (int)m_54c)
                first = m_54c - 8;
        }
        float y = y0 + h - 40.0f - (int)(cnt * 20);
        for (unsigned int i = 0; i < cnt; i++, first++) {
            int col = first == *m_550 ? 0xffffffff : 0xff999999;
            float lw = g_1077748c->TextW(6, 1.0f, m_554[first]);
            g_1077748c->Print(right - lw - 15.0f, y, 6, 1.0f, 1.0f, col, m_554[first]);
            y += 20.0f;
        }
    }
    if (g_107aecc0.m_0 != 2)
        return;
    wchar_t buf[128];
    float a = g_107aecc0.m_4;
    float b = g_107aecc0.m_8;
    swprintf(buf, (wchar_t *)UNI_AnsiToUniBuf("%s: %02d:%02d.%d / %02d:%02d.%d", 0), WTXT_Get(0x1cd),
             (unsigned int)(a * (1.0f / 60.0f)), (unsigned int)a % 60, (unsigned int)(a * 10.0f) % 10,
             (unsigned int)(b * (1.0f / 60.0f)), (unsigned int)b % 60, (unsigned int)(b * 10.0f) % 10);
    g_1077748c->Print(x0 + 15.0f, y0 + h - 20.0f, 6, 1.0f, 1.0f, -1, (unsigned short *)buf);
    if (!g_1079dfc8.m_0) {
        float z = m_654[m_668];
        if (fmod(z, 1.0) < 0.01f)
            swprintf(buf, (wchar_t *)UNI_AnsiToUniBuf("%s: %1.0fx", 0), WTXT_Get(0x1cb), z);
        else if (fmod(z, 0.1f) < 0.01f)
            swprintf(buf, (wchar_t *)UNI_AnsiToUniBuf("%s: %1.1fx", 0), WTXT_Get(0x1cb), z);
        else
            swprintf(buf, (wchar_t *)UNI_AnsiToUniBuf("%s %1.2fx", 0), WTXT_Get(0x1cb), z);
        if (m_66c) {
            wcscat(buf, (wchar_t *)UNI_AnsiToUniBuf(" ", 0));
            wcscat(buf, (wchar_t *)WTXT_Get(0x1cc));
        }
    } else {
        swprintf(buf, (wchar_t *)UNI_AnsiToUniBuf("%s %d fps", 0), WTXT_Get(0x1ce), g_1079dfcc);
    }
    g_1077748c->Print(x0 + 15.0f, y0 + h - 40.0f, 6, 1.0f, 1.0f, -1, (unsigned short *)buf);
}

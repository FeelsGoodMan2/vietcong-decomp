// Swarm 60, part 2: icon list with counters and timers.
#include <windows.h>
#include <stdio.h>

struct s_GAM_tlv {
    float x, y, z, rhw;
    unsigned int col;
    float u, v;
};

class c_GAM_drv60 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int c, int tex, int e, int f, int g); // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual unsigned int FontH(int font);           // +0xec
    virtual void V60(); virtual void V61();
    virtual void Print(float x, float y, int font, float sx, float sy, int col, char *s); // +0xf8
};
extern c_GAM_drv60 *g_1077748c;
extern int g_10209744, g_10209748, g_1020974c, g_10209750;
extern float g_10209754, g_10209758, g_1020975c, g_10209760, g_10209764, g_10209768, g_1020976c, g_10209770,
    g_10209774, g_10209778, g_1020977c, g_10209780;
extern float g_10762b00;
extern float g_107632d8;
extern int g_1075cd78[9];

struct s_GAM_icon {
    int m_0;                        // cell
    int m_4;                        // text kind
    int m_8;                        // value
    unsigned int m_c;               // colour
};

// FUNCTION: GAME 0x10125fc0
int GAM_10125fc0(s_GAM_icon *list, unsigned int num)
{
    if (num > 0) {
        if (!list)
            return -1;
        float x = g_10762b00 + g_10209774;
        float y = g_107632d8 + g_10209778;
        for (unsigned int i = 0; i < num; i++) {
            int id = list[i].m_0;
            float tv = g_10209758;
            if (id >= g_1020974c * g_10209750)
                return -2;
            while (id >= g_1020974c) {
                id -= g_1020974c;
                tv += g_10209768 + g_10209760;
            }
            float tu = (g_10209764 + g_1020975c) * id;
            tu += g_10209754;
            s_GAM_tlv v[4];
            v[0].x = x;
            v[0].y = y;
            v[0].z = 0;
            v[0].rhw = 1.0f;
            v[0].col = list[i].m_c;
            v[0].u = tu / g_1020976c;
            v[0].v = tv / g_10209770;
            v[1].x = g_10209764 + x;
            v[1].y = y;
            v[1].z = 0;
            v[1].rhw = 1.0f;
            v[1].col = list[i].m_c;
            v[1].u = (g_10209764 + tu) / g_1020976c;
            v[1].v = tv / g_10209770;
            v[2].x = g_10209764 + x;
            v[2].y = g_10209768 + y;
            v[2].z = 0;
            v[2].rhw = 1.0f;
            v[2].col = list[i].m_c;
            v[2].u = (g_10209764 + tu) / g_1020976c;
            v[2].v = (g_10209768 + tv) / g_10209770;
            v[3].x = x;
            v[3].y = g_10209768 + y;
            v[3].z = 0;
            v[3].rhw = 1.0f;
            v[3].col = list[i].m_c;
            v[3].u = tu / g_1020976c;
            v[3].v = (g_10209768 + tv) / g_10209770;
            g_1077748c->Draw(v, 2, 0x144, 6, g_1075cd78[g_10209748], 3, 0, 1);
            char s[100];
            switch (list[i].m_4) {
            case 0:
                break;
            case 1:
                sprintf(s, "%d", list[i].m_8);
                g_1077748c->Print(g_10209780 + g_10209764 + x,
                                  (g_10209768 - g_1077748c->FontH(g_10209744)) * 0.5f + y, g_10209744, 1.0f, 1.0f,
                                  (list[i].m_c & 0xff000000) + 0xbda86e, s);
                break;
            case 2: {
                int sec = list[i].m_8;
                if (sec < 0)
                    return -3;
                int min = sec / 60;
                sec -= min * 60;
                int hour = min / 60;
                min -= hour * 60;
                if (hour > 0)
                    sprintf(s, "%d:%02d:%02d", hour, min, sec);
                else
                    sprintf(s, "%02d:%02d", min, sec);
                g_1077748c->Print(g_10209780 + g_10209764 + x,
                                  (g_10209768 - g_1077748c->FontH(g_10209744)) * 0.5f + y, g_10209744, 1.0f, 1.0f,
                                  (list[i].m_c & 0xff000000) + 0xbda86e, s);
                break;
            }
            default:
                return -4;
            }
            y = g_1020977c + g_10209768 + y;
        }
    }
    return 0;
}

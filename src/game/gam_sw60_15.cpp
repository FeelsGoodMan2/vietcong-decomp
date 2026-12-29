// Swarm 60, part 15: profiler report.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) float COM_PROF2_GetPerc(unsigned long id);
__declspec(dllimport) float COM_PROF2_GetMs(unsigned long id);
__declspec(dllimport) float COM_PROF2_GetPercAvr(unsigned long id);
__declspec(dllimport) float COM_PROF2_GetMsAvr(unsigned long id);

extern int g_1020a3f8[];
extern char *g_1020a378[];
extern int g_1020a480[];
extern int g_1020a4b8[];

#define V10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); \
    virtual void v##n##8(); virtual void v##n##9();
class c_GAM_drv615 {
public:
    V10(0)
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual unsigned int GetW();                    // +0x3c
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    V10(2) V10(3) V10(4) V10(5)
    virtual float StrW(int font, float sx, char *s); // +0xf0
    virtual void v61(); virtual void v62();
    virtual void Print(float x, float y, int font, float sx, float sy, int col, char *fmt, ...); // +0xfc
};
extern c_GAM_drv615 *g_1077748c;

// FUNCTION: GAME 0x1013ac60
void GAM_ReportMods(char *out)
{
    float y = 5.0f;
    for (int i = 0; g_1020a3f8[i] != -1; i++) {
        int id = g_1020a3f8[i];
        char name[256];
        float perc, ms, percA, msA;
        float x;
        if (id != 0xdddddddd) {
            if (id != 0xeeeeeeee) {
                x = 0.0f;
                strcpy(name, g_1020a378[id]);
                perc = COM_PROF2_GetPerc(id);
                ms = COM_PROF2_GetMs(id);
                if (out) {
                    percA = COM_PROF2_GetPercAvr(id);
                    msA = COM_PROF2_GetMsAvr(id);
                }
                switch (id) {
                case 2:
                    perc -= COM_PROF2_GetPerc(8);
                    ms -= COM_PROF2_GetMs(8);
                    if (out) {
                        percA -= COM_PROF2_GetPercAvr(8);
                        msA -= COM_PROF2_GetMsAvr(8);
                    }
                    break;
                case 3:
                    perc -= COM_PROF2_GetPerc(4) + COM_PROF2_GetPerc(5);
                    ms -= COM_PROF2_GetMs(4) + COM_PROF2_GetMs(5);
                    if (out) {
                        percA -= COM_PROF2_GetPercAvr(4) + COM_PROF2_GetPercAvr(5);
                        msA -= COM_PROF2_GetMsAvr(4) + COM_PROF2_GetMsAvr(5);
                    }
                    break;
                }
            } else {
                y += 10.0f;
                percA = msA = ms = perc = x = 0.0f;
                strcpy(name, "Game ticks:");
                for (int j = 0; g_1020a4b8[j]; j++) {
                    perc += COM_PROF2_GetPerc(g_1020a4b8[j]);
                    ms += COM_PROF2_GetMs(g_1020a4b8[j]);
                    if (out) {
                        percA += COM_PROF2_GetPercAvr(g_1020a4b8[j]);
                        msA += COM_PROF2_GetMsAvr(g_1020a4b8[j]);
                    }
                }
                x = -30.0f;
            }
        } else {
            percA = msA = ms = perc = x = 0.0f;
            strcpy(name, "Rendering:");
            for (int k = 0; g_1020a480[k]; k++) {
                perc += COM_PROF2_GetPerc(g_1020a480[k]);
                ms += COM_PROF2_GetMs(g_1020a480[k]);
                if (out) {
                    percA += COM_PROF2_GetPercAvr(g_1020a480[k]);
                    msA += COM_PROF2_GetMsAvr(g_1020a480[k]);
                }
            }
            x = -30.0f;
        }
        if (out) {
            char line[256];
            sprintf(line, "%2.1f [%2.2f]\t\t%2.1f [%2.2f]\t%s\n", percA, msA, perc, ms, name);
            strcat(out, line);
        } else {
            float w = g_1077748c->StrW(0, 0.9f, name);
            g_1077748c->Print((float)g_1077748c->GetW() + x - 100.0f - w, y, 0, 0.9f, 0.9f, -1, "%s %2.1f [%2.2f]",
                              name, perc, ms);
            y += 16.0f;
        }
    }
}

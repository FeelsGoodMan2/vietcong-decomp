// logs.dll: profiler (COM_PROF_*, COM_PROF2_*) and the tokenizer of ini\ptc.txt.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_Prof {
    __int64 m_calls;            // +0x00
    __int64 m_time;             // +0x08
    __int64 m_start;            // +0x10
    int m_on;                   // +0x18
    int _1c;
};

struct s_ProfName {
    unsigned long m_id;         // +0x00
    char m_name[64];            // +0x04
};

extern LARGE_INTEGER g_10f4ca80;
extern LARGE_INTEGER g_10f9b600;
extern double g_10f4cf88;
extern double g_10f4cf90;
extern int g_10f4d018;
extern s_Prof g_10f4d020[9999];
extern s_Prof g_10f9b200[32];
extern s_ProfName g_1017d820[];
extern float g_10f9b688;
extern float g_10f9b68c;
extern float g_10f4cf98[32];
extern float g_10f9b608[32];
extern float g_10f4c580[32][10];
extern float g_10f4ca88[32][10];
extern int g_10fa3870;
extern char *g_10fa3874;
extern int g_10fa3878;
extern int g_10fa387c;
extern int g_10fa38d0;
extern int g_10fa3cd8;
extern char g_1017dfe4[80][30];

void LG(unsigned long lvl, char *fmt, ...); // 0x10138220

// FUNCTION: LOGS 0x100dcfd0
void COM_PROF_Init()
{
    LARGE_INTEGER f;
    if (!QueryPerformanceFrequency(&f)) {
        LG(10, "QueryPerformanceFrequency");
        g_10f4cf90 = 1.0;
        return;
    }
    g_10f4cf90 = f.HighPart * 4294967296.0 + f.LowPart;
    QueryPerformanceCounter(&f);
    g_10f9b600 = f;
    memset(g_10f4d020, 0, sizeof(s_Prof) * 9999);
    g_10f4d018 = 1;
}

// FUNCTION: LOGS 0x100dd070
void COM_PROF_Begin(unsigned long i)
{
    if (!g_10f4d018)
        return;
    if (g_10f4d020[i].m_on)
        LG(1, "COM_PROF_Begin(%d) failed", i);
    g_10f4d020[i].m_on = 1;
    g_10f4d020[i].m_calls++;
    QueryPerformanceCounter(&g_10f4ca80);
    g_10f4d020[i].m_start = g_10f4ca80.QuadPart;
}

// FUNCTION: LOGS 0x100dd0f0
void COM_PROF_End(unsigned long i)
{
    if (!g_10f4d018)
        return;
    if (g_10f4d020[i].m_on != 1) {
        LG(1, "COM_PROF_End(%d) failed", i);
        return;
    }
    g_10f4d020[i].m_on = 0;
    QueryPerformanceCounter(&g_10f4ca80);
    g_10f4d020[i].m_time += g_10f4ca80.QuadPart - g_10f4d020[i].m_start;
}

// FUNCTION: LOGS 0x100dd160
void COM_PROF_Stop()
{
    QueryPerformanceCounter(&g_10f4ca80);
    __int64 d = g_10f4ca80.QuadPart - g_10f9b600.QuadPart;
    g_10f4d018 = 0;
    g_10f4cf88 = d / g_10f4cf90;
}

inline void PROF_GetName(unsigned long id, char *name)
{
    int i = 0;
    while (g_1017d820[i].m_id) {
        if (g_1017d820[i].m_id == id)
            break;
        i++;
    }
    if (g_1017d820[i].m_id != id)
        name[0] = 0;
    else
        strcpy(name, g_1017d820[i].m_name);
}

// FUNCTION: LOGS 0x100dd1b0
void COM_PROF_OutputResults(char *file)
{
    FILE *f = fopen(file, "wt");
    fprintf(f, "Profiling time: %4.4f sec\n\n", g_10f4cf88);
    unsigned long best;
    for (;;) {
        __int64 max = 0;
        for (unsigned long i = 0; i < 9999; i++) {
            if (g_10f4d020[i].m_time > max) {
                max = g_10f4d020[i].m_time;
                best = i;
            }
        }
        if (max <= 0)
            break;
        double t = max / g_10f4cf90;
        g_10f4d020[best].m_time = 0;
        char name[64];
        PROF_GetName(best, name);
        fprintf(f, "%2.3f%% - %d %s: time: %4.4f [%d calls]\n", t * 100.0 / g_10f4cf88, best, name, t, g_10f4d020[best].m_calls);
    }
    fclose(f);
}

// FUNCTION: LOGS 0x100dd320
void COM_PROF2_Begin(unsigned long i)
{
    g_10f9b200[i].m_on++;
    g_10f9b200[i].m_calls++;
    QueryPerformanceCounter(&g_10f4ca80);
    g_10f9b200[i].m_start = g_10f4ca80.QuadPart;
}

// FUNCTION: LOGS 0x100dd370
void COM_PROF2_End(unsigned long i)
{
    if (g_10f9b200[i].m_on != 1)
        return;
    g_10f9b200[i].m_on = 0;
    QueryPerformanceCounter(&g_10f4ca80);
    g_10f9b200[i].m_time += g_10f4ca80.QuadPart - g_10f9b200[i].m_start;
}

// STUB: LOGS 0x100dd3c0 original keeps the float constants 100 and 1000 as dwords
void COM_PROF2_DoTick(float dt)
{
    g_10f9b688 += dt;
    g_10f9b68c += 1.0f;
    if (g_10f9b688 < 1.0f)
        return;
    if (g_10f4cf90 == 0.0) {
        QueryPerformanceFrequency(&g_10f4ca80);
        g_10f4cf90 = g_10f4ca80.HighPart * 4294967296.0 + g_10f4ca80.LowPart;
    }
    for (unsigned int i = 0; i < 32; i++) {
        double t = g_10f9b200[i].m_time / g_10f4cf90;
        float perc = (float)(t * 100.0f / g_10f9b688);
        g_10f4cf98[i] = perc;
        float ms = (float)(t / g_10f9b68c * 1000.0f);
        g_10f9b608[i] = ms;
        for (int j = 0; j < 9; j++) {
            g_10f4c580[i][j] = g_10f4c580[i][j + 1];
            g_10f4ca88[i][j] = g_10f4ca88[i][j + 1];
        }
        g_10f4c580[i][9] = perc;
        g_10f4ca88[i][9] = ms;
    }
    memset(g_10f9b200, 0, sizeof(s_Prof) * 32);
    g_10f9b688 = 0;
    g_10f9b68c = 0;
}

// FUNCTION: LOGS 0x100dd4f0
float COM_PROF2_GetPerc(unsigned long i)
{
    return g_10f4cf98[i];
}

// FUNCTION: LOGS 0x100dd500
float COM_PROF2_GetMs(unsigned long i)
{
    return g_10f9b608[i];
}

// FUNCTION: LOGS 0x100dd510
float COM_PROF2_GetPercAvr(unsigned long i)
{
    float s = 0;
    for (int j = 0; j < 10; j++)
        s += g_10f4c580[i][j];
    return s * 0.1f;
}

// FUNCTION: LOGS 0x100dd540
float COM_PROF2_GetMsAvr(unsigned long i)
{
    float s = 0;
    for (int j = 0; j < 10; j++)
        s += g_10f4ca88[i][j];
    return s * 0.1f;
}

inline int PTC_Same(char *a, char *b)
{
    int i = 0;
    while (*a == *b) {
        if (*b == 0)
            return 1;
        a++;
        b++;
        i++;
        if (i >= 19)
            return 1;
    }
    return 0;
}


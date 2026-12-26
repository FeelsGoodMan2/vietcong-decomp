// logs.dll: game property settings read from the ini file.
#include <windows.h>
#include <string.h>

void *INI_read_file(const char *file, char *sect, char *fmt, unsigned long *n, int a); // 0x10068880
void INI_release(void *p); // 0x10068950

struct s_CfgEntry {
    char m_text[0x20];          // +0x00
    char m_name[0x20];          // +0x20
    short m_type;               // +0x40
    void *m_data;               // +0x44
    unsigned char m_level;      // +0x48
    unsigned char m_nChild;     // +0x49
    unsigned char m_open;       // +0x4a
    short *m_child;             // +0x4c
};

struct s_CfgCombo {
    short m_sel;                // +0x00
    short m_02[2];              // +0x02
    char m_item[1][100];        // +0x06
};

struct s_CfgInt {
    int m_val;                  // +0x00
    int m_def;                  // +0x04
    int m_min;                  // +0x08
    int m_max;                  // +0x0c
};

struct s_CfgFloat {
    float m_val;                // +0x00
    float m_def;                // +0x04
    float m_min;                // +0x08
    float m_max;                // +0x0c
};

struct s_INP_UniControl {
    unsigned char m_dev[2];     // +0x00
    unsigned char m_key[2];     // +0x02
};

struct s_CfgColor {
    short m_r, m_g, m_b;        // +0x00
    short m_defR, m_defG, m_defB; // +0x06
};

extern s_CfgEntry g_1024b3c8[100];
extern char g_10174ea0[][10];
extern s_CfgInt *g_1024d410;
extern s_CfgFloat *g_1024d414;
extern s_CfgColor *g_1024b244;
extern char *g_1024b374;
extern char *g_1024b24c;
extern s_CfgCombo *g_1024b370;
extern s_INP_UniControl *g_1024d418;

// FUNCTION: LOGS 0x10032510
void LOG_10032510(short i, char *name)
{
    unsigned long n;
    int *v = (int *)INI_read_file(name, g_1024b3c8[i].m_name, g_10174ea0[g_1024b3c8[i].m_type], &n, 0);
    if (n > 0) {
        switch (g_1024b3c8[i].m_type) {
        case 1:
            g_1024d410 = (s_CfgInt *)g_1024b3c8[i].m_data;
            g_1024d410->m_val = v[0];
            if (g_1024d410->m_val < g_1024d410->m_min)
                g_1024d410->m_val = g_1024d410->m_min;
            if (g_1024d410->m_val > g_1024d410->m_max)
                g_1024d410->m_val = g_1024d410->m_max;
            break;
        case 2:
            g_1024d414 = (s_CfgFloat *)g_1024b3c8[i].m_data;
            g_1024d414->m_val = *(float *)v;
            if (g_1024d414->m_val < g_1024d414->m_min)
                g_1024d414->m_val = g_1024d414->m_min;
            if (g_1024d414->m_val > g_1024d414->m_max)
                g_1024d414->m_val = g_1024d414->m_max;
            break;
        case 3:
            g_1024b244 = (s_CfgColor *)g_1024b3c8[i].m_data;
            g_1024b244->m_r = (short)v[0];
            g_1024b244->m_g = (short)v[1];
            g_1024b244->m_b = (short)v[2];
            if (g_1024b244->m_r < 0)
                g_1024b244->m_r = 0;
            if (g_1024b244->m_r > 255)
                g_1024b244->m_r = 255;
            if (g_1024b244->m_g < 0)
                g_1024b244->m_g = 0;
            if (g_1024b244->m_g > 255)
                g_1024b244->m_g = 255;
            if (g_1024b244->m_b < 0)
                g_1024b244->m_b = 0;
            if (g_1024b244->m_b > 255)
                g_1024b244->m_b = 255;
            break;
        case 4:
            g_1024b374 = (char *)g_1024b3c8[i].m_data;
            strcpy(g_1024b374, (char *)v);
            break;
        case 5:
            g_1024b24c = (char *)g_1024b3c8[i].m_data;
            strcpy(g_1024b24c, (char *)v);
            break;
        case 6:
            g_1024b370 = (s_CfgCombo *)g_1024b3c8[i].m_data;
            g_1024b370->m_sel = (short)v[0];
            if (g_1024b370->m_sel >= g_1024b370->m_02[1] || g_1024b370->m_sel < 0)
                g_1024b370->m_sel = 0;
            break;
        case 7:
            g_1024d418 = (s_INP_UniControl *)g_1024b3c8[i].m_data;
            g_1024d418->m_dev[0] = (unsigned char)v[0];
            g_1024d418->m_key[0] = (unsigned char)v[1];
            g_1024d418->m_dev[1] = (unsigned char)v[2];
            g_1024d418->m_key[1] = (unsigned char)v[3];
            break;
        }
    } else {
        switch (g_1024b3c8[i].m_type) {
        case 1:
            g_1024d410 = (s_CfgInt *)g_1024b3c8[i].m_data;
            g_1024d410->m_val = g_1024d410->m_def;
            break;
        case 2:
            g_1024d414 = (s_CfgFloat *)g_1024b3c8[i].m_data;
            g_1024d414->m_val = g_1024d414->m_def;
            break;
        case 3:
            g_1024b244 = (s_CfgColor *)g_1024b3c8[i].m_data;
            g_1024b244->m_r = g_1024b244->m_defR;
            g_1024b244->m_g = g_1024b244->m_defG;
            g_1024b244->m_b = g_1024b244->m_defB;
            break;
        case 4:
            g_1024b374 = (char *)g_1024b3c8[i].m_data;
            strcpy(g_1024b374, g_1024b374 + 1000);
            break;
        case 5:
            g_1024b24c = (char *)g_1024b3c8[i].m_data;
            strcpy(g_1024b24c, g_1024b24c + 1000);
            break;
        case 6:
            g_1024b370 = (s_CfgCombo *)g_1024b3c8[i].m_data;
            g_1024b370->m_sel = g_1024b370->m_02[0];
            break;
        case 7:
            g_1024d418 = (s_INP_UniControl *)g_1024b3c8[i].m_data;
            *(int *)g_1024d418 = *(int *)(g_1024d418 + 1);
            break;
        }
    }
    INI_release(v);
}

// logs.dll: configuration file reader.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

struct s_CfgFile {
    char m_cur[0x7d0];          // +0x00
    char m_filter[200];         // +0x7d0
    char m_dir[0x64];           // +0x898
    char m_mask[10];            // +0x8fc
};

struct s_CfgCombo {
    short m_sel;                // +0x00
    short m_def;                // +0x02
    short m_n;                  // +0x04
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

struct s_CfgColor {
    short m_r, m_g, m_b;        // +0x00
    short m_dr, m_dg, m_db;     // +0x06
};

struct s_INP_UniControl {
    unsigned char m_dev[2];     // +0x00
    unsigned char m_key[2];     // +0x02
    unsigned char m_defDev[2];  // +0x04
    unsigned char m_defKey[2];  // +0x06
};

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

extern HANDLE g_110cb9f0;
extern s_CfgEntry g_1024b3c8[100];
extern char g_10174d90[9][30];          // command names of the file
extern char *g_1024b254;
extern int g_1024b250;
extern int g_1024b258;
extern int g_1024b364;
extern int g_1024d310;
extern int g_1024d3dc;
extern s_CfgInt *g_1024d410;
extern s_CfgFloat *g_1024d414;
extern s_CfgColor *g_1024b244;
extern char *g_1024b374;
extern char *g_1024b24c;
extern s_CfgCombo *g_1024b370;
extern s_INP_UniControl *g_1024d418;

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)

void LG(ulong level, char *fmt, ...); // 0x10138220
void *BF_FileOpen(char *name, ulong mode); // 0x1001a0f0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
void BF_FileClose(void *f); // 0x1001a2c0
short LOG_10031b10(char *text, unsigned char level); // 0x10031b10
void LOG_10032410(char *out); // 0x10032410

static inline void CFG_Release()
{
    for (int i = 0; i < 100; i++) {
        FREE(g_1024b3c8[i].m_data);
        FREE(g_1024b3c8[i].m_child);
    }
    memset(g_1024b3c8, 0, 100 * sizeof(s_CfgEntry));
}

static __forceinline int CFG_Find(const char *s)
{
    for (int i = 0; i < 9; i++) {
        int j = 0;
    next:
        if (s[j] != g_10174d90[i][j])
            continue;
        if (!s[j])
            return i;
        if (++j < 19)
            goto next;
        return i;
    }
    return -1;
}

static __forceinline int CFG_Command(const char *s)
{
    if (s[0] == '#') {
        int i = 0;
        while (1) {
            int j = 0;
            while (1) {
                if (g_10174d90[i][j] != s[j + 1])
                    break;
                if (!s[j + 1] || ++j >= 19)
                    return i;
            }
            if (++i >= 9)
                break;
        }
        char msg[200];
        strcpy(msg, "error: '");
        strcat(msg, s);
        strcat(msg, "', line ");
        LG(0xc, "%s %d", msg, g_1024b250);
        g_1024b258++;
    }
    return -1;
}

// FUNCTION: LOGS 0x10031bd0
int LOG_10031bd0(char *name)
{
    char buf[1000];
    short node;

    CFG_Release();
    void *f = BF_FileOpen(name, 0);
    if (!f)
        return 0;
    g_1024b364 = (int)BF_FileSize(f);
    g_1024b254 = (char *)NEW(g_1024b364);
    BF_FileRead(f, g_1024b254, g_1024b364);
    BF_FileClose(f);
    g_1024b258 = 0;
    g_1024d3dc = 0;
    g_1024b250 = 1;
    while (g_1024d3dc < g_1024b364) {
        g_1024d310 = 1;
        LOG_10032410(buf);
        g_1024d310 = 0;
        int cmd = CFG_Command(buf);
        switch (cmd) {
        case -1:
            break;
        case 0: {
            LOG_10032410(buf);
            int level = atoi(buf);
            LOG_10032410(buf);
            node = LOG_10031b10(buf, level);
            LOG_10032410(buf);
            strcpy(g_1024b3c8[node].m_name, buf);
            break;
        }
        case 2:
            g_1024b3c8[node].m_type = 1;
            g_1024d410 = (s_CfgInt *)(g_1024b3c8[node].m_data = NEW(0x10));
            LOG_10032410(buf);
            g_1024d410->m_min = atoi(buf);
            LOG_10032410(buf);
            g_1024d410->m_max = atoi(buf);
            LOG_10032410(buf);
            g_1024d410->m_def = atoi(buf);
            g_1024d410->m_val = g_1024d410->m_def;
            break;
        case 3:
            g_1024b3c8[node].m_type = 2;
            g_1024d414 = (s_CfgFloat *)(g_1024b3c8[node].m_data = NEW(0x10));
            LOG_10032410(buf);
            g_1024d414->m_min = (float)atof(buf);
            LOG_10032410(buf);
            g_1024d414->m_max = (float)atof(buf);
            LOG_10032410(buf);
            g_1024d414->m_def = (float)atof(buf);
            g_1024d414->m_val = g_1024d414->m_def;
            break;
        case 4:
            g_1024b3c8[node].m_type = 3;
            g_1024b244 = (s_CfgColor *)(g_1024b3c8[node].m_data = NEW(0xc));
            LOG_10032410(buf);
            g_1024b244->m_dr = atoi(buf);
            LOG_10032410(buf);
            g_1024b244->m_dg = atoi(buf);
            LOG_10032410(buf);
            g_1024b244->m_db = atoi(buf);
            g_1024b244->m_r = g_1024b244->m_dr;
            g_1024b244->m_g = g_1024b244->m_dg;
            g_1024b244->m_b = g_1024b244->m_db;
            break;
        case 5:
            g_1024b3c8[node].m_type = 4;
            g_1024b374 = (char *)(g_1024b3c8[node].m_data = NEW(0x7d0));
            LOG_10032410(buf);
            strcpy(g_1024b374 + 0x3e8, buf);
            break;
        case 6:
            g_1024b3c8[node].m_type = 5;
            g_1024b24c = (char *)(g_1024b3c8[node].m_data = NEW(0x906));
            LOG_10032410(buf);
            strcpy(((s_CfgFile *)g_1024b24c)->m_dir, buf);
            LOG_10032410(buf);
            strcpy(((s_CfgFile *)g_1024b24c)->m_mask, buf);
            LOG_10032410(buf);
            strcat(buf, " (*.");
            strcat(buf, ((s_CfgFile *)g_1024b24c)->m_mask);
            strcat(buf, ")");
            memset(((s_CfgFile *)g_1024b24c)->m_filter, 0, 200);
            strcpy(((s_CfgFile *)g_1024b24c)->m_filter, buf);
            break;
        case 7: {
            g_1024b3c8[node].m_type = 6;
            g_1024b370 = (s_CfgCombo *)(g_1024b3c8[node].m_data = NEW(0x7d6));
            LOG_10032410(buf);
            g_1024b370->m_n = atoi(buf);
            int n = g_1024b370->m_n;
            for (int i = 0; i < n; i++) {
                LOG_10032410(buf);
                strcpy(g_1024b370->m_item[i], buf);
            }
            LOG_10032410(buf);
            g_1024b370->m_def = atoi(buf);
            g_1024b370->m_sel = g_1024b370->m_def;
            break;
        }
        case 8:
            g_1024b3c8[node].m_type = 7;
            g_1024d418 = (s_INP_UniControl *)(g_1024b3c8[node].m_data = NEW(8));
            LOG_10032410(buf);
            g_1024d418->m_defDev[0] = atoi(buf);
            LOG_10032410(buf);
            g_1024d418->m_defKey[0] = atoi(buf);
            LOG_10032410(buf);
            g_1024d418->m_defDev[1] = atoi(buf);
            LOG_10032410(buf);
            g_1024d418->m_defKey[1] = atoi(buf);
            *(int *)g_1024d418->m_dev = *(int *)g_1024d418->m_defDev;
            break;
        default:
            LG(0xc, "Unknown command: %d", cmd);
            break;
        }
    }
    FREE(g_1024b254);
    return 1;
}

// Editor: append the info block (screenshot, file times, author, object counts, level) to a saved .scs file.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_GAM_hobjN { int _00[0x1f]; int m_7c; };
struct s_GAM_hobj { int _00[2]; s_GAM_hobjN *m_8; };
extern s_GAM_hobj **g_1022fc94;
extern unsigned int g_1022fc98;
extern char g_10395308[];
extern char g_106aa2d0[];
extern char g_106ab780[];
extern char g_10778474[];
void ED_GetSceneName(char *name);                   // 0x1012a0c0

class c_GAM_drvE {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75(); virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79(); virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83(); virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87(); virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91(); virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95(); virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99(); virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103(); virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107(); virtual void V108(); virtual void V109();
    virtual int *GetStats();       // +0x1b8
    virtual void V111(); virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115(); virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119(); virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123(); virtual void V124(); virtual void V125(); virtual void V126(); virtual void V127(); virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131(); virtual void V132(); virtual void V133(); virtual void V134(); virtual void V135(); virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139(); virtual void V140(); virtual void V141(); virtual void V142(); virtual void V143(); virtual void V144(); virtual void V145(); virtual void V146(); virtual void V147(); virtual void V148(); virtual void V149(); virtual void V150(); virtual void V151(); virtual void V152(); virtual void V153(); virtual void V154(); virtual void V155(); virtual void V156(); virtual void V157(); virtual void V158(); virtual void V159(); virtual void V160(); virtual void V161(); virtual void V162(); virtual void V163(); virtual void V164(); virtual void V165(); virtual void V166(); virtual void V167(); virtual void V168(); virtual void V169(); virtual void V170(); virtual void V171(); virtual void V172(); virtual void V173(); virtual void V174(); virtual void V175(); virtual void V176(); virtual void V177(); virtual void V178(); virtual void V179(); virtual void V180(); virtual void V181(); virtual void V182(); virtual void V183(); virtual void V184(); virtual void V185(); virtual void V186(); virtual void V187(); virtual void V188(); virtual void V189(); virtual void V190(); virtual void V191(); virtual void V192(); virtual void V193(); virtual void V194();
    virtual void GetCounts(int *a, int *b); // +0x30c
    virtual void V196(); virtual void V197(); virtual void V198(); virtual void V199();
    virtual HBITMAP Shot(int w, int h);     // +0x320
};
extern c_GAM_drvE *g_1077748c;

struct s_GAM_scsInfo {
    int m_magic;
    int m_w, m_h;
    unsigned int m_size;
    long m_pos;
    FILETIME m_created, m_written;
    int m_authorLen;
    long m_authorPos;
    int m_descLen;
    long m_descPos;
    int m_num0;
    int m_tris;
    int m_num9, m_num8;
    int m_stat[6];
    int m_octSize;
    int m_levelLen;
    long m_levelPos;
    int m_subLen;
    long m_subPos;
};

// FUNCTION: GAME 0x10081560
void ED_SaveScs(char *name)
{
    s_GAM_scsInfo info;
    FILETIME created, written;
    HANDLE h = CreateFileA(name, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_READONLY, 0);
    if (h != INVALID_HANDLE_VALUE) {
        GetFileTime(h, &created, 0, &written);
        FileTimeToLocalFileTime(&created, &info.m_created);
        FileTimeToLocalFileTime(&written, &info.m_written);
        CloseHandle(h);
    }
    FILE *f = fopen(name, "ab");
    if (!f)
        return;
    fseek(f, 0, SEEK_END);
    info.m_magic = 0xabcc;
    HBITMAP bmp = g_1077748c->Shot(0x85, 0x64);
    DIBSECTION ds;
    GetObjectA(bmp, sizeof(ds), &ds);
    info.m_w = 0x85;
    info.m_h = 0x64;
    info.m_size = ds.dsBm.bmWidthBytes * ds.dsBm.bmHeight;
    info.m_pos = ftell(f);
    fwrite(ds.dsBm.bmBits, info.m_size, 1, f);
    DeleteObject(bmp);

    char text[256];
    DWORD n = 0xff;
    GetUserNameA(text, &n);
    strcat(text, " / ");
    n = 0xff - strlen(text);
    GetComputerNameA(text + strlen(text), &n);
    info.m_authorLen = strlen(text) + 1;
    info.m_authorPos = ftell(f);
    fwrite(text, info.m_authorLen, 1, f);
    strcpy(text, "Under construction!");
    info.m_descLen = strlen(text) + 1;
    info.m_descPos = ftell(f);
    fwrite(text, info.m_descLen, 1, f);

    int cnt = 0;
    unsigned int i;
    for (i = 0; i < g_1022fc98; i++)
        if (g_1022fc94[i] && g_1022fc94[i]->m_8 && g_1022fc94[i]->m_8->m_7c == 0)
            cnt++;
    info.m_num0 = cnt;
    int a, b;
    g_1077748c->GetCounts(&a, &b);
    info.m_tris = a + b;
    cnt = 0;
    for (i = 0; i < g_1022fc98; i++)
        if (g_1022fc94[i] && g_1022fc94[i]->m_8 && g_1022fc94[i]->m_8->m_7c == 9)
            cnt++;
    info.m_num9 = cnt;
    cnt = 0;
    for (i = 0; i < g_1022fc98; i++)
        if (g_1022fc94[i] && g_1022fc94[i]->m_8 && g_1022fc94[i]->m_8->m_7c == 8)
            cnt++;
    info.m_num8 = cnt;
    int *st = g_1077748c->GetStats();
    if (st) {
        info.m_stat[0] = st[0];
        info.m_stat[1] = st[2];
        info.m_stat[2] = st[1];
        info.m_stat[3] = st[3];
        info.m_stat[4] = st[5];
        info.m_stat[5] = st[4];
    } else {
        info.m_stat[0] = 0;
        info.m_stat[1] = 0;
        info.m_stat[2] = 0;
        info.m_stat[3] = 0;
        info.m_stat[4] = 0;
        info.m_stat[5] = 0;
    }

    int total = 0;
    sprintf(g_10395308, "%s\\data\\%s\\col.oct", g_10778474, g_106aa2d0);
    h = CreateFileA(g_10395308, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_READONLY, 0);
    if (h != INVALID_HANDLE_VALUE) {
        total = GetFileSize(h, 0);
        CloseHandle(h);
    }
    sprintf(g_10395308, "%s\\data\\%s\\wat.oct", g_10778474, g_106aa2d0);
    h = CreateFileA(g_10395308, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_READONLY, 0);
    if (h != INVALID_HANDLE_VALUE) {
        total += GetFileSize(h, 0);
        CloseHandle(h);
    }
    info.m_octSize = total;
    info.m_levelLen = strlen(g_106ab780) + 1;
    info.m_levelPos = ftell(f);
    fwrite(g_106ab780, info.m_levelLen, 1, f);
    ED_GetSceneName(text);
    info.m_subLen = strlen(text) + 1;
    info.m_subPos = ftell(f);
    fwrite(text, info.m_subLen, 1, f);
    fwrite(&info, sizeof(info), 1, f);
    fclose(f);
}

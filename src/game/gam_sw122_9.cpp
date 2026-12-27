// swarm worker 122: file transfer and connection object
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned __int64 BF_FileSize(char *name);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long n);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) int COM_CopyFile(char *src, char *dst, unsigned long max);
__declspec(dllimport) int CRPT_GetHash(unsigned char *d, unsigned long n, unsigned char *h);
__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) void COM_TXT_CutFilename(char *s);

extern HANDLE g_1077774c;

struct s_GAM_fileSrc122 {
    int m_0;
    int m_4;
    int m_8;
    int m_c[4];
    char **m_1c;
    char **m_20;
    int m_24;
};

class c_GAM_bbox84 {
public:
    int Init(s_GAM_fileSrc122 *src, int ctx);       // 0x1016bea0
    void SendList();                                // 0x1016c5e0

    int m_0;
    int _04;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20[4];
    char **m_30;
    char **m_34;
    unsigned int *m_38;
    int m_3c;
    unsigned int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int _50;
    int m_54;
    int m_58;
};

// STUB: GAME 0x1016bea0 register allocation
int c_GAM_bbox84::Init(s_GAM_fileSrc122 *src, int ctx)
{
    m_40 = 0;
    if (src->m_1c[0]) {
        do {
            void *f = BF_FileOpen(src->m_1c[m_40], 0);
            if (!f)
                return 0;
            if (!BF_FileSize(f))
                return 0;
            BF_FileClose(f);
            m_40++;
        } while (src->m_1c[m_40]);
    }
    m_8 = ctx;
    m_0 = 1;
    m_c = src->m_0;
    m_58 = src->m_24;
    m_18 = src->m_4;
    m_1c = src->m_8;
    m_20[0] = src->m_c[0];
    m_20[1] = src->m_c[1];
    m_20[2] = src->m_c[2];
    m_20[3] = src->m_c[3];
    m_14 = 0;
    m_30 = (char **)HeapAlloc(g_1077774c, 0, m_40 * 4);
    m_34 = (char **)HeapAlloc(g_1077774c, 0, m_40 * 4);
    m_38 = (unsigned int *)HeapAlloc(g_1077774c, 0, m_40 * 4);
    for (unsigned int i = 0; i < m_40; i++) {
        m_30[i] = (char *)HeapAlloc(g_1077774c, 0, strlen(src->m_1c[i]) + 1);
        strcpy(m_30[i], src->m_1c[i]);
        m_34[i] = (char *)HeapAlloc(g_1077774c, 0, strlen(src->m_20[i]) + 1);
        strcpy(m_34[i], src->m_20[i]);
        m_38[i] = (unsigned int)BF_FileSize(m_30[i]);
    }
    m_48 = 0;
    m_54 = 0;
    m_44 = 0;
    m_4c = 0;
    m_10 = 1;
    m_3c = 0;
    SendList();
    return 1;
}

class c_GAM_dlTask {
public:
    int Text(char *buf);                            // 0x1016c1c0

    int m_0;
    int _04;
    int m_8;
    int m_c;
    int m_10;
    int _14[7];
    char **m_30;
    int _34;
    unsigned int *m_38;
    unsigned int *m_3c;
    unsigned int m_40;
    unsigned int m_44;
    int _48;
    unsigned int m_4c;
};

// FUNCTION: GAME 0x1016c1c0
int c_GAM_dlTask::Text(char *buf)
{
    if (m_0) {
        __try {
            if (m_44 >= m_40) {
                sprintf(buf, "t%d [%d] st:%d finished", m_8, m_c, m_10);
                return 1;
            }
            sprintf(buf, "t%d [%d] st:%d file: %s [%d/%d] kB: %d/%d/%d", m_8, m_c, m_10, m_30[m_44], m_44, m_40,
                    m_4c >> 10, m_3c[m_44] >> 10, m_38[m_44] >> 10);
            return 1;
        } __except (1) {
        }
    }
    return 0;
}

extern unsigned char g_107c104c[];
int GAM_1014b640(int to, void *buf, int len, int b, int c); // 0x1014b640

class c_GAM_download12 {
public:
    void Func_1016c730();                           // 0x1016c730

    int _00[2];
    int m_8;
    int m_c;
    int _10[9];
    char **m_34;
    int _38[2];
    unsigned int m_40;
};

// STUB: GAME 0x1016c730 register allocation
void c_GAM_download12::Func_1016c730()
{
    g_107c104c[0] = 0x81;
    g_107c104c[1] = 1;
    g_107c104c[2] = (unsigned char)m_8;
    int len = 3;
    for (unsigned int i = 0; i < m_40; i++) {
        char name[0x104];
        char path[0x104];
        strcpy(name, m_34[i]);
        strcpy(path, m_34[i]);
        COM_TXT_leave_filename(name);
        COM_TXT_CutFilename(path);
        strcat(path, "\\unfinished\\");
        strcat(path, name);
        if (BF_FileExist(path)) {
            COM_CopyFile(path, m_34[i], 0xf4240);
            void *f = BF_FileOpen(m_34[i], 0);
            unsigned long size = (unsigned long)BF_FileSize(f);
            *(unsigned long *)(g_107c104c + len) = size;
            len += 4;
            if (size) {
                unsigned char *p = (unsigned char *)HeapAlloc(g_1077774c, 0, size);
                BF_FileRead(f, p, size);
                if (CRPT_GetHash(p, size, g_107c104c + len))
                    len += 0x14;
                else
                    *(int *)(g_107c104c + len - 4) = 0;
                if (p)
                    HeapFree(g_1077774c, 0, p);
            }
            BF_FileClose(f);
        } else {
            *(int *)(g_107c104c + len) = 0;
            len += 4;
        }
    }
    GAM_1014b640(m_c, g_107c104c, len, 1, 0);
}

struct s_NetParams { int m_0; };
__declspec(dllimport) unsigned int NET_SetTrafficParams(void *a, void *b, s_NetParams *p);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_10023a30();                                 // 0x10023a30

struct s_GAM_netSet {
    void *m_0;
    void *m_4;
    int m_8;
    int m_c;
    int m_10;
    unsigned int m_14;
};

class c_GAM_netConn {
public:
    c_GAM_netConn(s_GAM_netSet *s);                 // 0x1016dbf0

    int m_0;
    void *m_4;
    void *m_8;
    int m_c;
    void *m_10;
    int m_14;
    int m_18;
    void *m_1c;
    int m_20;
    int m_24;
    int _28[0x100];
    int m_428;
    void *m_42c;
    unsigned int m_430;
    int m_434;
    int m_438;
    int m_43c;
    int m_440;
    unsigned int m_444;
    int m_448;
    void *m_44c;
    int m_450;
    void *m_454;
    int m_458;
    int m_45c;
    int m_460;
    int m_464;
    int m_468;
    int m_46c;
    int m_470;
    int m_474;
    int m_478;
    int m_47c;
    int m_480;
    int m_484[4];
    int m_494;
    int m_498;
    int m_49c;
    int m_4a0;
};

// STUB: GAME 0x1016dbf0 register allocation
c_GAM_netConn::c_GAM_netConn(s_GAM_netSet *s)
{
    m_0 = s->m_8;
    m_8 = s->m_4;
    m_4 = s->m_0;
    m_14 = 0x1000;
    m_10 = HeapAlloc(g_1077774c, 0, 0x1000);
    m_18 = 0;
    m_20 = 0xa;
    m_1c = HeapAlloc(g_1077774c, 0, 0xc8);
    m_24 = 0;
    m_428 = 0;
    m_448 = s->m_10;
    m_444 = s->m_14;
    if (m_444 > 0x3e8)
        m_444 = 0x3e8;
    m_430 = 0xbb8 / m_444;
    if (m_430 < 5)
        m_430 = 5;
    m_454 = 0;
    m_458 = 0;
    m_42c = HeapAlloc(g_1077774c, 0, m_430 * 12);
    m_434 = 0;
    m_44c = HeapAlloc(g_1077774c, 0, m_430 * 12);
    m_450 = 0;
    m_49c = 0;
    m_438 = 0;
    m_43c = 0;
    m_440 = 0;
    int n;
    switch (s->m_c) {
    case 1:
        m_494 = 0x19000;
        n = 0x32;
        break;
    case 3:
        m_494 = 0x2800;
        n = 0x12c;
        break;
    case 4:
        m_494 = 0x2800;
        n = 0xc8;
        break;
    case 2:
        m_494 = 0x1400;
        n = 0x190;
        break;
    default:
        m_494 = 0x1400;
        n = 0x190;
        break;
    }
    s_NetParams params;
    GAM_ZeroMem(&params, 4);
    params.m_0 = n;
    NET_SetTrafficParams(m_4, m_8, &params);
    for (int k = 0; k < 4; k++)
        m_484[k] = m_494;
    m_46c = m_494;
    m_47c = 0;
    m_45c = 0;
    m_43c = 0;
    m_464 = 0;
    m_468 = 0;
    m_470 = 0;
    m_474 = 0;
    m_450 = 0;
    m_478 = 0;
    GAM_ZeroMem(m_454, m_458 * 8);
    m_498 = GAM_10023a30();
    m_4a0 = 0;
}

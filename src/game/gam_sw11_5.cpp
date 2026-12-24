#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

class c_Vector3 {
public:
    float x, y, z;
};
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)

extern HANDLE g_1077774c;
class c_UNET_Connection;
class c_HTTP_File;
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) int SNDS_GetSoundLength(unsigned long id, unsigned long *len);
__declspec(dllimport) unsigned long UNET_Init();
__declspec(dllimport) unsigned long UNET_Exit();
__declspec(dllimport) c_UNET_Connection *UNET_NewConnection(char *host, unsigned long port);
__declspec(dllimport) c_HTTP_File *HTTP_NewFile(c_UNET_Connection *c);

int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
int GAM_WcsToStr(char *dst, const unsigned short *src); // 0x100239f0
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
LONG GAM_RegClose(HKEY h);                          // 0x10023940
int GAM_RegQuerySize(HKEY k, const char *name, DWORD *out); // 0x10023710
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len); // 0x100238a0
int GAM_RegSetDword(HKEY k, const char *name, DWORD v); // 0x10023820
int GAM_RegSetBin(HKEY k, const char *name, const BYTE *data, DWORD len); // 0x10023860

struct s_GAM_capTxt { char m_0[0x104]; char m_104[0x104]; char m_208[0x104]; };
int GAM_MMProfile(void *p);                         // 0x100f8ac0
void GAM_MMLog(char *fmt, ...);                     // 0x100eb910
int GAM_LoadTx3Dir(char *dir);                      // 0x100ed120
int GAM_LoadAccess(char *name);                     // 0x100ed200
void GAM_ReadCaps(HKEY k, s_GAM_capTxt *o, int side); // 0x10101d90
int GAM_FindAdapter(int side, char *name, char *out, DWORD *ip); // 0x100ed7f0
int GAM_FindCaps(int side, DWORD ip, char *a, char *b, char *c, char *d); // 0x100ed920
extern int g_1071cbac, g_1071cba4, g_1071cba8, g_1020da58, g_1020da5c, g_1071c11c, g_1071c784;
extern char g_1071bd08[], g_1071c228[], g_1071c0d4[], g_1071c788[];
extern unsigned short g_1071c240[], g_1071c0f0[];
extern FILE *g_1071c0ec;
extern s_GAM_capTxt g_1071c270, g_1071c890;

// STUB: GAME 0x10101f50 two DWORD stack slots swapped
int GAM_MMInit()
{
    DWORD n;
    char name[260];
    DWORD len;
    if (g_1071cbac)
        return 1;
    if (!GAM_MMProfile(g_1071bd08))
        return 1;
    g_1071c0ec = fopen("MultiplayerMenu.log", "wt");
    GAM_MMLog("MM module started");
    if (!(g_1071cba4 = GAM_LoadTx3Dir("Ini\\Multiplayer\\Maps")))
        return 4;
    if (!(g_1071cba8 = GAM_LoadAccess("Ini\\Multiplayer\\Player\\Accessories\\default.txt")))
        return 4;
    n = 260;
    GetUserName(name, &n);
    n = GAM_StrLen(name);
    if (n > 20)
        n = 20;
    name[20] = 0;
    int prev = ' ';
    for (unsigned int i = 0; i < n; i++) {
        if (prev == ' ') {
            if (name[i] >= 'a' && name[i] <= 'z')
                name[i] -= 0x20;
        } else {
            if (name[i] >= 'A' && name[i] <= 'Z')
                name[i] += 0x20;
        }
        prev = name[i];
    }
    GAM_StrCpy(g_1071c228, name);
    GAM_StrCpy(g_1071c0d4, name);
    GAM_StrToWcs(g_1071c240, g_1071c228);
    GAM_StrToWcs(g_1071c0f0, g_1071c0d4);
    GAM_GetRegistryPath(g_1071c788, "Multiplayer");
    GAM_sprintf(name, "%s\\US", g_1071c788);
    HKEY k = GAM_RegOpen(name);
    if (k) {
        GAM_RegQuerySize(k, "Name", &len);
        if (!GAM_RegQuery(k, "Name", (BYTE *)g_1071c240, 42))
            g_1071c240[len / 2] = 0;
        GAM_ReadCaps(k, &g_1071c270, 0);
        GAM_RegClose(k);
        GAM_WcsToStr(g_1071c228, g_1071c240);
    } else
        GAM_ReadCaps(0, &g_1071c270, 0);
    GAM_GetRegistryPath(g_1071c788, "Multiplayer");
    GAM_sprintf(name, "%s\\VC", g_1071c788);
    k = GAM_RegOpen(name);
    if (k) {
        GAM_RegQuerySize(k, "Name", &len);
        if (!GAM_RegQuery(k, "Name", (BYTE *)g_1071c0f0, 42))
            g_1071c0f0[len / 2] = 0;
        GAM_ReadCaps(k, &g_1071c890, 1);
        GAM_RegClose(k);
        GAM_WcsToStr(g_1071c0d4, g_1071c0f0);
    } else
        GAM_ReadCaps(0, &g_1071c890, 1);
    g_1071c11c = g_1020da58;
    g_1071c784 = g_1020da5c;
    g_1071cbac = 1;
    GAM_FindAdapter(0, g_1071c270.m_208, g_1071c270.m_208, &len);
    GAM_FindCaps(0, len, g_1071c270.m_0, g_1071c270.m_0, g_1071c270.m_104, g_1071c270.m_104);
    GAM_FindAdapter(1, g_1071c890.m_208, g_1071c890.m_208, &len);
    GAM_FindCaps(1, len, g_1071c890.m_0, g_1071c890.m_0, g_1071c890.m_104, g_1071c890.m_104);
    return 0;
}

float GAM_fsin(float x);                            // 0x10023d10
float GAM_fcos(float x);                            // 0x10023d30
struct s_GAM_dirPt { float m_0; float m_4; unsigned long m_8; };
extern s_GAM_dirPt g_1071cd50[];
class c_GAM_node {
public:
    void SetFlagBits(unsigned int f);               // 0x100018f0
};
class c_GAM_dirDlg {
public:
    void Start(int lvl);                            // 0x1010e2b0
    int _000[61];
    unsigned long m_f4;
    int _0f8[24];
    int m_158;
    int _15c[27];
    c_GAM_node *m_1c8;
};
#define DIR_PT(i, id, a) \
    g_1071cd50[i].m_8 = id; \
    g_1071cd50[i].m_0 = GAM_fsin(a) * 10.0f; \
    g_1071cd50[i].m_4 = GAM_fcos(a) * 10.0f;

// Speaker test: queues the spoken directions for the chosen layout.
// FUNCTION: GAME 0x1010e2b0
void c_GAM_dirDlg::Start(int lvl)
{
    unsigned int n;
    int t = 0;
    switch (lvl) {
    case 1:
    case 2:
        DIR_PT(0, 0xa29, 4.712389f);
        DIR_PT(1, 0xa2a, 1.5707964f);
        n = 2;
        break;
    case 3:
        DIR_PT(0, 0xa2b, 5.4977875f);
        DIR_PT(1, 0xa2c, 0.7853982f);
        DIR_PT(2, 0xa2d, 3.926991f);
        DIR_PT(3, 0xa2e, 2.3561945f);
        n = 4;
        break;
    case 4:
        DIR_PT(0, 0xa2b, 5.4977875f);
        DIR_PT(1, 0xa28, 0.0f);
        DIR_PT(2, 0xa2c, 0.7853982f);
        DIR_PT(3, 0xa2d, 3.926991f);
        DIR_PT(4, 0xa2e, 2.3561945f);
        n = 5;
        break;
    default:
        return;
    }
    m_1c8->SetFlagBits(0x40);
    for (unsigned int i = 0; i < n; i++) {
        unsigned int f = i;
        if (i + 1 == n)
            f |= 0x80000000;
        SNDS_PlaySound(m_f4, g_1071cd50[i].m_8, (void *)f, (unsigned long)this, 0, 0x8200ffff, t, 0);
        unsigned long len = 0;
        SNDS_GetSoundLength(g_1071cd50[i].m_8, &len);
        t += len + 10;
    }
}

HANDLE GAM_CreateFile(const char *name);            // 0x10022f90
HANDLE GAM_OpenFile(const char *name, unsigned char mode); // 0x10022fc0
BOOL GAM_CloseHandle(HANDLE h);                     // 0x10023000
int GAM_DeleteFile(const char *name, int f);        // 0x10023010
int GAM_ReadFile(HANDLE h, void *buf, DWORD n);     // 0x10023040
int GAM_WriteFile(HANDLE h, const void *buf, DWORD n); // 0x10023080
int GAM_FileSize(HANDLE h, DWORD *size);            // 0x100230c0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_SetEvent(HANDLE h, int set);                // 0x10023690
int GAM_wcslen(const unsigned short *s);            // 0x10023990
struct s_GAM_favSrv {
    int m_0;
    char m_4[16];
    unsigned short m_14, m_16;
    int m_18, m_1c;
    unsigned short *m_20;
    char *m_24;
};
int GUI_HashAt(void *h, int i, void **key, s_GAM_favSrv **out); // 0x10023b80
int GUI_HashDel(void *h, void *k);                  // 0x10023ba0
int GUI_HashCount(void *h, unsigned int *out);      // 0x10023be0
struct s_GAM_chunk { int m_0; unsigned int m_4; };
inline void FAV_Xor(char *d, const char *s, unsigned int n)
{
    for (unsigned int i = 0; i < n; i++)
        d[i] = s[i] ^ 0x1f;
}
class c_GAM_mmDlg {
public:
    void SaveFavourites();                          // 0x100f5260
    int _000[351];
    void *m_57c;
};

// FUNCTION: GAME 0x100f5260
void c_GAM_mmDlg::SaveFavourites()
{
    HANDLE f = GAM_CreateFile("Cfg\\favourites.cfg");
    if (f) {
        s_GAM_chunk h;
        unsigned int cnt;
        void *key;
        s_GAM_favSrv *e;
        GAM_ZeroMem(&h, sizeof(h));
        h.m_0 = 0x48574112;
        GAM_WriteFile(f, &h, sizeof(h));
        if (!GUI_HashCount(m_57c, &cnt) && cnt) {
            for (unsigned int i = 0; i < cnt; i++) {
                if (!GUI_HashAt(m_57c, i, &key, &e)) {
                    h.m_0 = 1;
                    h.m_4 = GAM_wcslen(e->m_20) * 2;
                    GAM_WriteFile(f, &h, sizeof(h));
                    GAM_WriteFile(f, e->m_20, h.m_4);
                    if (e->m_0) {
                        h.m_0 = 2;
                        h.m_4 = 0;
                        GAM_WriteFile(f, &h, sizeof(h));
                    }
                    h.m_0 = 3;
                    h.m_4 = GAM_StrLen(e->m_4);
                    GAM_WriteFile(f, &h, sizeof(h));
                    FAV_Xor(e->m_4, e->m_4, h.m_4);
                    GAM_WriteFile(f, e->m_4, h.m_4);
                    FAV_Xor(e->m_4, e->m_4, h.m_4);
                    h.m_0 = 4;
                    h.m_4 = 2;
                    GAM_WriteFile(f, &h, sizeof(h));
                    GAM_WriteFile(f, &e->m_14, 2);
                    h.m_0 = 5;
                    h.m_4 = 4;
                    GAM_WriteFile(f, &h, sizeof(h));
                    GAM_WriteFile(f, &e->m_18, h.m_4);
                    h.m_0 = 6;
                    h.m_4 = 4;
                    GAM_WriteFile(f, &h, sizeof(h));
                    GAM_WriteFile(f, &e->m_1c, h.m_4);
                    if (e->m_24) {
                        h.m_0 = 7;
                        h.m_4 = GAM_StrLen(e->m_24);
                        GAM_WriteFile(f, &h, sizeof(h));
                        FAV_Xor(e->m_24, e->m_24, h.m_4);
                        GAM_WriteFile(f, e->m_24, h.m_4);
                        FAV_Xor(e->m_24, e->m_24, h.m_4);
                    }
                    GUI_HashDel(m_57c, key);
                }
            }
        }
        GAM_CloseHandle(f);
    }
}

struct s_GAM_stamp { int y, mo, d, h, mi, s; };
void GAM_GetSysTime(s_GAM_stamp *t);                // 0x10023a40
int GAM_StampToSec(s_GAM_stamp *t);                 // 0x10023ab0
struct s_GAM_verTxt { void *m_0; unsigned int m_4; };
int GAM_ParseVersion(char *name, s_GAM_verTxt *v);  // 0x100ebbb0
struct s_GAM_updReq { HANDLE m_0; char *m_4; unsigned long m_8; char *m_c; char *m_10; int m_14; unsigned int m_18; };
class c_GAM_unet { public: virtual void V0(); virtual void Release(); virtual int Open(); };
class c_GAM_http { public: virtual void V0(); virtual void Release(); virtual int Get(char *url, char *file, int f); };
extern int g_1071cbb0;

// Thread: asks the update server for a newer version and its description.
// STUB: GAME 0x100ebe60 ebx/edi allocation
DWORD WINAPI GAM_UpdateThread(s_GAM_updReq *q)
{
    s_GAM_updReq r = *q;
    char host[260];
    char ver[260];
    char desc[260];
    s_GAM_verTxt v;
    DWORD size;
    c_GAM_unet *c;
    c_GAM_http *h = NULL;
    void *mem = NULL;
    int found = 0;
    v.m_0 = NULL;
    GAM_StrCpy(desc, r.m_10);
    GAM_StrCpy(ver, r.m_c);
    GAM_StrCpy(host, r.m_4);
    GAM_SetEvent(r.m_0, 1);
    if (!UNET_Init()) {
        c = (c_GAM_unet *)UNET_NewConnection(host, r.m_8);
        if (!c->Open()) {
            h = (c_GAM_http *)HTTP_NewFile((c_UNET_Connection *)c);
            int k = h->Get(ver, "Cfg\\version.tmp", 0);
            if (k) {
                if (k != 7)
                    goto done;
            } else {
                if (GAM_ParseVersion("Cfg\\version.tmp", &v))
                    goto done;
                if (v.m_4 > r.m_18) {
                    if (h->Get(desc, "Cfg\\description.tmp", 0))
                        goto done;
                    HANDLE f = GAM_OpenFile("Cfg\\description.tmp", 1);
                    if (!f)
                        goto done;
                    GAM_FileSize(f, &size);
                    mem = HeapAlloc(g_1077774c, 0, size);
                    int e = GAM_ReadFile(f, mem, size);
                    GAM_CloseHandle(f);
                    if (e)
                        goto done;
                    GAM_GetRegistryPath(g_1071c788, "Multiplayer");
                    HKEY k = GAM_RegCreate(g_1071c788);
                    if (!k)
                        goto done;
                    GAM_RegSetDword(k, "Update version downloaded", v.m_4);
                    GAM_RegSetBin(k, "Update description", (BYTE *)mem, size);
                    GAM_RegClose(k);
                    found = 1;
                }
            }
            GAM_GetRegistryPath(g_1071c788, "Multiplayer");
            HKEY k2 = GAM_RegCreate(g_1071c788);
            if (k2) {
                s_GAM_stamp t;
                GAM_GetSysTime(&t);
                GAM_RegSetDword(k2, "Update last check", GAM_StampToSec(&t));
                GAM_RegClose(k2);
            }
        }
    done:
        if (v.m_0) {
            HeapFree(g_1077774c, 0, v.m_0);
            v.m_0 = NULL;
        }
        GAM_DeleteFile("Cfg\\version.tmp", 0);
        GAM_DeleteFile("Cfg\\description.tmp", 0);
        if (mem)
            HeapFree(g_1077774c, 0, mem);
        if (c) {
            if (h)
                h->Release();
            c->Release();
        }
        UNET_Exit();
        if (found)
            g_1071cbb0 = 1;
        LG(1, "Thread ended");
    }
    return (DWORD)-1;
}

class c_GAM_drv14 {
public:
    V16(A) V16(B) V16(C) virtual void Z48(); virtual void Z49();
    virtual void DrawPrim(void *v, int n, int fvf, int type, int tex, int a, int b, int c); // 0xc8
    V4(D) V4(E)
    virtual unsigned int FontH(int font);           // 0xec
    V16(F)
    virtual void V130(int a);                       // 0x130
};
extern c_GAM_drv14 *g_1077748c;
struct s_GAM_vtx20 { float x, y, z, rhw; int col; };
struct s_GAM_sbGrp { int _00[4]; int m_10; };
struct s_GAM_sbRow { int _00[2]; unsigned int m_8; int _0c[8]; int m_2c; };
struct s_GAM_sb {
    unsigned long m_0;
    int m_4;
    unsigned int m_8;
    s_GAM_sbRow *m_c;
    unsigned int m_10;
    s_GAM_sbGrp *m_14;
    int _18[7];
    int m_34;
};
extern s_GAM_sb *g_10770d24;
extern s_GAM_vtx20 g_10723428[], g_1071e4f0[];
extern int g_10777468, g_10777464, g_1077746c, g_10777470, g_10777474;
extern float g_102096ec, g_102096f0, g_102096f4, g_102096f8, g_102096fc, g_10209740, g_10770e84;
extern float g_10723310, g_107414c0, g_10762b00, g_107632d8;
extern int g_1020972c;
int GAM_AddLine(float a, float b, float c, float d, int col); // 0x101229d0
int GAM_AddMsgLine(float x, float y, unsigned long id, int font, int col); // 0x10122ba0
void GAM_SbHead();                                  // 0x10122e60
void GAM_SbRows();                                  // 0x10124870
void GAM_SbTexts(float x, float y, float sx, float sy, float k, float a); // 0x10122d30

inline int SB_AddLine(float a, float b, float c, float d, int col)
{
    unsigned int n = g_10777468;
    if (n + 2 < 1000) {
        g_10723428[n].x = a;
        g_10723428[n].y = b;
        g_10723428[n].z = 0;
        g_10723428[n].rhw = 1.0f;
        g_10723428[n].col = col;
        n++;
        g_10723428[n].x = c;
        g_10723428[n].y = d;
        g_10723428[n].z = 0;
        g_10723428[n].rhw = 1.0f;
        g_10723428[n].col = col;
        n++;
        g_10777468 = n;
        return 0;
    }
    return -1;
}

// FUNCTION: GAME 0x10124de0
void GAM_ScoreBoard(s_GAM_sb *p)
{
    if (p) {
        unsigned int i;
        g_10770d24 = p;
        for (i = 0; i < g_10770d24->m_10; i++)
            g_10770d24->m_14[i].m_10 = 0;
        for (i = 0; i < g_10770d24->m_8; i++)
            g_10770d24->m_c[i].m_2c = 0;
        for (i = 0; i < g_10770d24->m_8; i++)
            if (g_10770d24->m_c[i].m_8 < g_10770d24->m_10)
                g_10770d24->m_14[g_10770d24->m_c[i].m_8].m_10++;
        g_10777468 = 0;
        g_10777464 = 0;
        g_1077746c = 0;
        g_10777470 = 0;
        g_10777474 = 0;
        SB_AddLine(0, 0, g_102096f4, 0, g_10770d24->m_34);
        GAM_AddLine(0, g_102096fc, g_102096f4, g_102096fc, g_10770d24->m_34);
        GAM_AddLine(0, g_102096f8, g_102096f4, g_102096f8, g_10770d24->m_34);
        GAM_AddLine(0, 0, 0, g_102096f8, g_10770d24->m_34);
        GAM_AddLine(g_102096f4, 0, g_102096f4, g_102096f8, g_10770d24->m_34);
        GAM_AddMsgLine(15.0f, (g_102096fc - g_1077748c->FontH(g_1020972c)) * 0.5f, g_10770d24->m_0, g_1020972c, g_10770d24->m_34);
        GAM_SbHead();
        GAM_SbRows();
        float sx = g_10723310 / (g_102096ec * 2.0f + g_102096f4);
        float sy = g_107414c0 / (g_102096f0 * 2.0f + g_102096f8);
        float x = g_102096ec * sx + g_10762b00;
        float y = g_102096f0 * sy + g_107632d8;
        g_1077748c->V130(0);
        int k;
        if (g_10777470 > 2) {
            if (!g_1077746c) {
                for (k = 0; k < g_10777470; k++) {
                    g_1071e4f0[k].x = g_1071e4f0[k].x * sx + x;
                    g_1071e4f0[k].y = g_1071e4f0[k].y * sy + y;
                }
                g_1077746c = 1;
            }
            g_1077748c->DrawPrim(g_1071e4f0, g_10777470 / 3, 0x44, 4, 0, 3, 0, 1);
        }
        g_1077748c->V130(0);
        if (g_10777468 > 1) {
            if (!g_10777464) {
                for (k = 0; k < g_10777468; k++) {
                    g_10723428[k].x = g_10723428[k].x * sx + x;
                    g_10723428[k].y = g_10723428[k].y * sy + y;
                }
                g_10777464 = 1;
            }
            g_1077748c->DrawPrim(g_10723428, g_10777468 / 2, 0x44, 2, 0, 3, 0, 1);
        }
        GAM_SbTexts(x, y, sx, sy, g_10209740, g_10770e84);
    }
}

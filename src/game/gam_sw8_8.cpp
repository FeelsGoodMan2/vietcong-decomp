// Assorted game functions, second pass (slice 8, part 8).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

class c_GAM_drv8 {
public:
    virtual void V0();
    virtual void V4();
    virtual void V8();
    virtual void Vc();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual HWND GetWnd(); // +0x60
    virtual HINSTANCE GetInst(); // +0x64
    virtual void V68();
    virtual void V6c();
    virtual c_Vector3 *GetCam(); // +0x70
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void GetScreen(float *x, float *y, float *w, float *h); // +0x84
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Vb8();
    virtual void Vbc();
    virtual void Vc0();
    virtual void Vc4();
    virtual void DrawPrim(void *v, unsigned int n, int fvf, int type, int tex, int a, int b, int c); // +0xc8
    virtual void Vcc();
    virtual void Vd0();
    virtual void Vd4();
    virtual void Vd8();
    virtual void Vdc();
    virtual void Ve0();
    virtual void Ve4();
    virtual void Ve8();
    virtual unsigned int FontH(int f); // +0xec
    virtual void Vf0();
    virtual void Vf4();
    virtual void Vf8();
    virtual void Print(float x, float y, int font, float sx, float sy, int col, char *fmt, ...); // +0xfc
    virtual float TextW(int f, float s, unsigned short *t); // +0x100
    virtual void V104();
    virtual void V108();
    virtual void V10c();
    virtual void V110();
    virtual void SetZ(int a); // +0x114
    virtual void V118();
    virtual void V11c();
    virtual void V120();
    virtual void V124();
    virtual void V128();
    virtual void V12c();
    virtual void V130();
    virtual void V134();
    virtual void V138();
    virtual void V13c();
    virtual void V140();
    virtual void V144();
    virtual void V148();
    virtual void V14c();
    virtual void V150();
    virtual void V154();
    virtual void V158();
    virtual void V15c();
    virtual void V160();
    virtual void V164();
    virtual void V168();
    virtual void V16c();
    virtual void V170();
    virtual void V174();
    virtual void V178();
    virtual void V17c();
    virtual void V180();
    virtual void V184();
    virtual void V188();
    virtual void V18c();
    virtual void V190();
    virtual void V194();
    virtual int LoadTex(char *n, int f); // +0x198
    virtual void FreeTex(int t); // +0x19c
    virtual void V1a0();
    virtual void V1a4();
    virtual void V1a8();
    virtual void V1ac();
    virtual void V1b0();
    virtual void V1b4();
    virtual void V1b8();
    virtual void V1bc();
    virtual void V1c0();
    virtual void V1c4();
    virtual void V1c8();
    virtual void V1cc();
    virtual void V1d0();
    virtual void V1d4();
    virtual void V1d8();
    virtual void V1dc();
    virtual void V1e0();
    virtual void V1e4();
    virtual void V1e8();
    virtual void V1ec();
    virtual void V1f0();
    virtual void V1f4();
    virtual void V1f8();
    virtual void V1fc();
    virtual void V200();
    virtual void V204();
    virtual void V208();
    virtual void V20c();
    virtual void V210();
    virtual void V214();
    virtual void V218();
    virtual void V21c();
    virtual void V220();
    virtual void V224();
    virtual void V228();
    virtual void V22c();
    virtual void V230();
    virtual void V234();
    virtual void V238();
    virtual void V23c();
    virtual void V240();
    virtual void V244();
    virtual void V248();
    virtual void V24c();
    virtual void V250();
    virtual void V254();
    virtual void V258();
    virtual void V25c();
    virtual void V260();
    virtual void V264();
    virtual void V268();
    virtual void V26c();
    virtual void V270();
    virtual void V274();
    virtual void V278();
    virtual void V27c();
    virtual void V280();
    virtual void V284();
    virtual void V288();
    virtual void V28c();
    virtual void V290();
    virtual void V294();
    virtual void V298();
    virtual void V29c();
    virtual void V2a0();
    virtual void V2a4();
    virtual void V2a8();
    virtual void V2ac();
    virtual void V2b0();
    virtual void V2b4();
    virtual void V2b8();
    virtual void V2bc();
    virtual void V2c0();
    virtual void V2c4();
    virtual void V2c8();
    virtual void V2cc();
    virtual void SetPiece(int h, void *p, float r, int c); // +0x2d0
    virtual void V2d4();
    virtual void V2d8();
    virtual void DelPiece(int h); // +0x2dc
};
extern c_GAM_drv8 *g_1077748c;

struct s_GAM_mat8 { float m[4][4]; };
inline c_Vector3 GAM_MatPos8(s_GAM_mat8 *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
struct s_GAM_xf8 { float m_0[3]; float m_c[3]; float m_18[3]; };
class c_GAM_node8 {
public:
    void GetWorld(s_GAM_mat8 *m);                   // 0x10032ee0
    void Remove(void *child);                       // 0x10042730
    void SetX(float v) { m_5c->m_0[0] = v; m_64 |= 4; }
    void SetY(float v) { m_5c->m_0[1] = v; m_64 |= 4; }
    void SetZ(float v) { m_5c->m_0[2] = v; m_64 |= 4; }
    void SetRotX(float v) { m_5c->m_c[0] = v; m_64 |= 4; }
    void SetRotY(float v) { m_5c->m_c[1] = v; m_64 |= 4; }
    void SetRotZ(float v) { m_5c->m_c[2] = v; m_64 |= 4; }
    void SetPos(c_Vector3 p) { *(c_Vector3 *)m_5c->m_0 = p; m_64 |= 4; }
    void SetRot(const c_Vector3 &r) { m_5c->m_c[0] = r.x; m_5c->m_c[1] = r.y; m_5c->m_c[2] = r.z; m_64 |= 4; }
    void SetScale(float x, float y, float z) { m_5c->m_18[0] = x; m_5c->m_18[1] = y; m_5c->m_18[2] = z; m_64 |= 0xc; }
    c_Vector3 WorldPos()
    {
        s_GAM_mat8 w;
        GetWorld(&w);
        return GAM_MatPos8(&m_c);
    }
    int _00[3];
    s_GAM_mat8 m_c;
    int _4c[4];
    s_GAM_xf8 *m_5c;
    int m_60;
    int m_64;
    int _68[6];
    struct s_kid { int m_0; } *m_80;
};

struct s_SNDS_OptionsParams { int _00[5]; int m_14; int m_18; };
__declspec(dllimport) int SNDS_GetOptionsParams(s_SNDS_OptionsParams *p);
__declspec(dllimport) int CRPT_DeCryptData(unsigned char *s, unsigned long n, unsigned char *d, unsigned long *dn, char *key);
struct s_DWNLD_FileParams { int m_0, m_4, m_8; int (*m_c)(int a, int b, void *o); void *m_10; };
__declspec(dllimport) void *DWNLD_GetHttpFile(char *file, char *url, s_DWNLD_FileParams *p);
__declspec(dllimport) int DWNLD_Init();
__declspec(dllimport) void CNS_AddTxtSysTime(char *t);
__declspec(dllimport) void COM_AddToLogFile(char *file, char *t);
__declspec(dllimport) void COM_CreateDirForFile(char *file);
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int size, unsigned int n, FILE *f);
__declspec(dllimport) FILE *fopen_safe(const char *name, const char *mode);
__declspec(dllimport) int fclose_safe(FILE *f);
__declspec(dllimport) void COM_CreateDirectory(char *d);
__declspec(dllimport) void COM_TXT_leave_filename(char *f);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *f);
struct s_BF_FindFile { int _00[4]; };
__declspec(dllimport) char *BF_FindFirstFile(char *mask, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);

int GAM_GetToken(char *dst, char *src, char open, char close, char *skip); // 0x100ea2a0
struct s_GAM_helpRef { int m_0, m_4, m_8, m_c, m_10; };
struct s_GAM_helpVec {
    s_GAM_helpRef *m_0;
    unsigned int m_4, m_8;
    int Resize(unsigned int n)
    {
        s_GAM_helpRef *p;
        if (n == m_4)
            return 1;
        if (n) {
            p = new s_GAM_helpRef[n + 1];
            if (!p)
                return 0;
            int m = n < m_4 ? n : m_4;
            for (int i = 0; i < m; i++)
                p[i] = m_0[i];
            if (m_8 > n)
                m_8 = n;
        } else
            p = 0;
        delete m_0;
        m_4 = n;
        m_0 = p;
        return 1;
    }
    void Add(const s_GAM_helpRef &r)
    {
        if (m_8 >= m_4 && !Resize(m_4 + 0x40))
            return;
        m_0[m_8] = r;
        m_8++;
    }
};
int GAM_StrToIntE(char *s);                         // 0x100eaa50
class c_GAM_helpFile {
public:
    int ParseRef(char *s);                          // 0x100e9470
    int _00[0x22];
    s_GAM_helpVec m_88;
};

// STUB: GAME 0x100e9470 spill store in the inlined vector resize
int c_GAM_helpFile::ParseRef(char *s)
{
    char ws[3];
    s_GAM_helpRef r;
    char buf[260];
    int i;
    ws[0] = ' ';
    ws[1] = '\t';
    ws[2] = 0;
    i = GAM_GetToken(buf, s, '(', ',', ws) - 1;
    r.m_0 = GAM_StrToIntE(buf);
    i += GAM_GetToken(buf, s + i, ',', ',', ws) - 1;
    r.m_4 = GAM_StrToIntE(buf);
    i += GAM_GetToken(buf, s + i, ',', ',', ws) - 1;
    r.m_8 = GAM_StrToIntE(buf);
    i += GAM_GetToken(buf, s + i, ',', ',', ws) - 1;
    r.m_c = GAM_StrToIntE(buf);
    GAM_GetToken(buf, s + i, ',', ')', ws);
    r.m_10 = GAM_StrToIntE(buf);
    m_88.Add(r);
    return r.m_0;
}

struct s_GAM_saveInf { unsigned int m_0; unsigned short *m_4; int m_8; SYSTEMTIME m_c; int m_1c, m_20, m_24; };
struct s_GAM_saveHdr { int m_0, m_4; SYSTEMTIME m_8; int m_18, m_1c, m_20, m_24; };
int GAM_ReadHeader(char *name, void *buf);          // 0x101b7d30
extern char *g_106c2bf0;
extern char g_106adbf4[];
struct s_GAM_profRow { int m_0; char *m_4; int m_8; };
extern s_GAM_profRow *g_1022540c;
extern int g_10225410;

// FUNCTION: GAME 0x100ce7c0
int GAM_PLAY_EnumSavedGames(s_GAM_saveInf *l, unsigned int *cnt, int ok)
{
    s_GAM_saveHdr hdr;
    s_BF_FindFile find;
    char path[512];
    unsigned int n;
    if (l) {
        GFREE(g_106c2bf0);
        g_106c2bf0 = (char *)HeapAlloc(g_1077774c, 0, *cnt * 64);
    }
    if (g_1022540c[g_10225410].m_4) {
        sprintf(g_106adbf4, "%s\\%s", "Saves", g_1022540c[g_10225410].m_4);
        COM_CreateDirectory(g_106adbf4);
    } else
        strcpy(g_106adbf4, "Saves");
    sprintf(path, "%s\\*.psg", g_106adbf4);
    char *name = BF_FindFirstFile(path, 0, &find);
    n = 0;
    while (name) {
        if (GAM_ReadHeader(name, &hdr) && hdr.m_4 == 0x20 && (!ok || hdr.m_20)) {
            if (l && n < *cnt) {
                l[n].m_0 = n;
                l[n].m_4 = WTXT_Get(hdr.m_18);
                l[n].m_8 = hdr.m_1c;
                l[n].m_c = hdr.m_8;
                l[n].m_24 = hdr.m_20;
                l[n].m_20 = hdr.m_24;
                strcpy(path, name);
                COM_TXT_leave_filename(path);
                COM_TXT_CutFilenameExtension(path);
                if (strlen(path) >= 63) {
                    n--;
                    COM_message("GAM_PLAY_EnumSavedGames error: %s", path);
                } else
                    strcpy(&g_106c2bf0[n * 64], path);
            }
            n++;
        }
        name = BF_FindNextFile(&find);
    }
    int r = *cnt >= n;
    *cnt = n;
    return r;
}

void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegOpen(char *path);                       // 0x10023910
int GAM_RegQuery(HKEY k, const char *name, void *data, DWORD len); // 0x100238a0
LONG GAM_RegClose(HKEY h);                          // 0x10023940
extern char g_1071cddc[];
extern DWORD g_1071cbe8, g_1071cbec, g_1071cbf0, g_1071cbf4, g_1071cbf8, g_1071cbfc;
extern DWORD g_1071cc00, g_1071cc04, g_1071cc08, g_1071cc0c, g_1071cc10, g_1071cc14, g_1071cc18, g_1071cc1c;
extern int g_1071d014;
extern float g_10208990;

// FUNCTION: GAME 0x1010b420
void GAM_LoadAudioCfg(int def)
{
    s_SNDS_OptionsParams p;
    g_1071cbf8 = SNDS_GetOptionsParams(&p) ? p.m_14 : 0;
    g_1071cbe8 = 80;
    g_1071cbec = 90;
    g_1071cbf0 = 90;
    g_1071cc00 = 70;
    g_1071cc04 = 1;
    g_1071cc08 = 50;
    g_1071cbf4 = 2;
    g_1071cbfc = 0;
    g_1071cc0c = 1;
    g_1071cc10 = 0;
    g_1071cc14 = 1;
    g_1071cc18 = 0;
    g_1071cc1c = 1;
    g_1071d014 = 1;
    if (!def) {
        GAM_GetRegistryPath(g_1071cddc, "Audio settings");
        HKEY k = GAM_RegOpen(g_1071cddc);
        if (k) {
            GAM_RegQuery(k, "Music volume", &g_1071cbe8, 4);
            GAM_RegQuery(k, "Sfx volume", &g_1071cbec, 4);
            GAM_RegQuery(k, "Speech volume", &g_1071cbf0, 4);
            GAM_RegQuery(k, "Quality", &g_1071cbf4, 4);
            GAM_RegQuery(k, "Use NetSpeech", &g_1071cbfc, 4);
            GAM_RegQuery(k, "Speaker configuration", &g_1071cbf8, 4);
            GAM_RegQuery(k, "Microphone volume", &g_1071cc00, 4);
            GAM_RegQuery(k, "Microphone boost", &g_1071cc04, 4);
            GAM_RegQuery(k, "Recording mode", &g_1071cc0c, 4);
            GAM_RegQuery(k, "Reverse stereo", &g_1071cc10, 4);
            GAM_RegQuery(k, "Disable EAX", &g_1071cc14, 4);
            GAM_RegQuery(k, "Input level", &g_1071cc08, 4);
            GAM_RegQuery(k, "Multichannel Music", &g_1071cc18, 4);
            GAM_RegQuery(k, "Software buffers", &g_1071cc1c, 4);
            GAM_RegClose(k);
            if (g_1071cbf4 > 5)
                g_1071cbf4 = 5;
            g_10208990 = g_1071cbf4 * 0.2f;
            if (g_10208990 > 1.0f)
                g_10208990 = 1.0f;
        }
    }
}

int GAM_EnumItems(int *ids, unsigned int *n);       // 0x10126840
int GAM_GetOrder10(int *ids, unsigned int *n);      // 0x10126880
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
unsigned short *GAM_INV_GetItemText(int id);        // 0x10126900
class c_GAM_list8 {
public:
    int Clear();                                    // 0x1000e020
    unsigned int Add(unsigned short *t);            // 0x1000e610
    void SetData(int i, int d);                     // 0x1000edb0
    void Select(int a, int b);                      // 0x1000dca0
};
class c_GAM_itemDlg {
public:
    void SetDefault();                              // 0x10106730
    int _00[0x75];
    c_GAM_list8 *m_1d4;
    c_GAM_list8 *m_1d8;
};

// FUNCTION: GAME 0x10106730
void c_GAM_itemDlg::SetDefault()
{
    unsigned int cnt, num;
    unsigned int i, j;
    m_1d4->Clear();
    m_1d8->Clear();
    GAM_EnumItems(0, &cnt);
    int *ids = new int[cnt];
    GAM_ZeroMem(ids, cnt * 4);
    GAM_EnumItems(ids, &cnt);
    GAM_GetOrder10(0, &num);
    int *def = new int[num];
    GAM_ZeroMem(def, num * 4);
    GAM_GetOrder10(def, &num);
    for (i = 0; i < num; i++)
        for (j = 0; j < cnt; j++)
            if (ids[j] == def[i]) {
                ids[j] = 0xaaaaaaaa;
                break;
            }
    for (i = 0; i < cnt; i++)
        if (ids[i] != 0xaaaaaaaa) {
            unsigned int r = m_1d4->Add(GAM_INV_GetItemText(ids[i]));
            m_1d4->SetData(r, ids[i]);
        }
    m_1d4->Select(0, 1);
    for (i = 0; i < num; i++) {
        unsigned int r = m_1d8->Add(GAM_INV_GetItemText(def[i]));
        m_1d8->SetData(r, def[i]);
    }
    m_1d8->Select(0, 1);
    delete ids;
    delete def;
}

int GAM_101122f0(int a, int b, void *o);            // 0x101122f0
extern unsigned long g_1071d050;
class c_GAM_updChk {
public:
    void ReadInfo();                                // 0x101123b0
    int m_0, m_4, m_8;
    float m_c, m_10;
    unsigned long m_14;
    void *m_18;
};

// FUNCTION: GAME 0x101123b0
void c_GAM_updChk::ReadInfo()
{
    unsigned long len;
    s_DWNLD_FileParams p;
    char buf[128];
    unsigned char out[128];
    char msg[128];
    char name[256];
    char url[256];
    char file[256];
    unsigned long ver = 0;
    if (m_c > 0.0f)
        m_0 = 1;
    else
        m_0 = 0;
    FILE *f = fopen("hradba\\download\\version.dat", "rb");
    if (f) {
        fread(buf, 1, 128, f);
        fclose(f);
        len = 128;
        if (CRPT_DeCryptData((unsigned char *)buf, 128, out, &len, "ini\\crpt\\hbversion_public.key") && len == 100) {
            for (len = 4; len < 100; len++)
                if (out[len] != len)
                    break;
            if (len == 100) {
                ver = *(unsigned long *)out;
                sprintf(buf, "Info: version detected: %d", ver);
                COM_AddToLogFile("hradba\\hb_updatechecks.txt", buf);
                sprintf(name, "hradba\\versions\\HradBa%05d.cbf", ver);
                if (ver > g_1071d050 && !BF_FileExist(name)) {
                    sprintf(buf, "Info: downloading version %d", ver);
                    COM_AddToLogFile("hradba\\hb_updatechecks.txt", buf);
                    DWNLD_Init();
                    memset(&p, 0, sizeof(p));
                    p.m_0 = sizeof(p);
                    p.m_4 = 2000;
                    p.m_c = GAM_101122f0;
                    p.m_10 = this;
                    m_14 = ver;
                    sprintf(file, "hradba\\download\\HradBa%05d.cbf", ver);
                    sprintf(url, "www.pterodon-download.com/hradba/hradba%05d.cbf", ver);
                    m_18 = DWNLD_GetHttpFile(file, url, &p);
                    m_0 = 4;
                    sprintf(msg, "HB update check: downloading new version: %d", ver);
                    CNS_AddTxtSysTime(msg);
                } else
                    CNS_AddTxtSysTime("HB update check: no new version");
            }
        }
    }
    if (!ver) {
        CNS_AddTxtSysTime("HB update check: incorrect info file");
        COM_AddToLogFile("hradba\\hb_updatechecks.txt", "Warning: Incorrect file downloaded !");
    }
    DeleteFileA("hradba\\download\\version.dat");
}

void GAM_LevelDir(char *out);                       // 0x10139370
struct s_GAM_rainL { unsigned int m_0; int m_4; float m_8; int _0c[10]; };
struct s_GAM_rainC { void *m_0; int m_4, m_8, m_c, m_10, m_14, m_18; int m_1c; void *m_20; };
class c_GAM_rainMap {
public:
    void Save();                                    // 0x100d6fe0
    int m_0;
    unsigned int m_4;
    s_GAM_rainL *m_8;
    int _0c[13];
    int m_40, m_44;
    int _48[2];
    int m_50, m_54, m_58, m_5c;
    unsigned int m_60, m_64;
    s_GAM_rainC *m_68;
};

// FUNCTION: GAME 0x100d6fe0
void c_GAM_rainMap::Save()
{
    unsigned int i;
    float sum;
    int n;
    char path[512];
    GAM_LevelDir(path);
    strcat(path, "\\rain.dat");
    COM_CreateDirForFile(path);
    SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen_safe(path, "wb");
    i = 2;
    fwrite_safe(&i, 1, 4, f);
    fwrite_safe(&m_4, 1, 4, f);
    sum = 0.0f;
    for (i = 0; i < m_4; i++)
        sum += m_8[i].m_0 * m_8[i].m_8;
    fwrite_safe(&sum, 1, 4, f);
    fwrite_safe(&m_40, 1, 4, f);
    fwrite_safe(&m_44, 1, 4, f);
    fwrite_safe(&m_50, 1, 4, f);
    fwrite_safe(&m_58, 1, 4, f);
    fwrite_safe(&m_54, 1, 4, f);
    fwrite_safe(&m_5c, 1, 4, f);
    fwrite_safe(&m_60, 1, 4, f);
    fwrite_safe(&m_64, 1, 4, f);
    for (i = 0; i < m_64 * m_60; i++) {
        if (!m_68[i].m_0) {
            n = -1;
            fwrite_safe(&n, 1, 4, f);
        } else {
            fwrite_safe(m_68[i].m_0, 1, 4, f);
            fwrite_safe(&m_68[i].m_1c, 1, 4, f);
            fwrite_safe(&m_68[i].m_4, 1, 4, f);
            fwrite_safe(&m_68[i].m_8, 1, 4, f);
            fwrite_safe(&m_68[i].m_c, 1, 4, f);
            fwrite_safe(&m_68[i].m_10, 1, 4, f);
            fwrite_safe(&m_68[i].m_14, 1, 4, f);
            fwrite_safe(&m_68[i].m_18, 1, 4, f);
            if (m_68[i].m_1c)
                fwrite_safe(m_68[i].m_20, 1, m_68[i].m_1c * 10, f);
        }
    }
    fclose_safe(f);
}

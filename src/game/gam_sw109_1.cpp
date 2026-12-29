#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
};
struct s_NOD;
struct s_SNDS_SoundCapabilityExt;
struct s_SNDS_SoundCapability {
    int m_00;
    int _04[3];
    unsigned int m_10;
    int _14[3];
};
struct s_SNDS_InitData {
    int m_00;
    unsigned int m_04;
    int m_08;
    int _0c[2];
    unsigned int m_14;
    int m_18;
};

__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) unsigned long BF_FileRead(void *h, void *buf, unsigned long n);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *h);
__declspec(dllimport) unsigned __int64 BF_FileSeek(void *h, unsigned __int64 pos);
__declspec(dllimport) void BF_FileClose(void *h);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *s, unsigned short *out);
__declspec(dllimport) int COM_LoadSomethingDlg(HWND w, char *filter, char *ext, char *dir, char *out);
__declspec(dllimport) void COM_REN_DisableSectorOptimalizatin(int on);
__declspec(dllimport) s_NOD *BES_GetNod(s_NOD *root, char *name);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) FILE *fopen_safe(const char *name, const char *mode);
__declspec(dllimport) unsigned int fread_safe(void *buf, unsigned int size, unsigned int n, FILE *f);
__declspec(dllimport) unsigned int fwrite_safe(void *buf, unsigned int size, unsigned int n, FILE *f);
__declspec(dllimport) int fclose_safe(FILE *f);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long i, unsigned long v);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int SNDS_TestSoundCapabilities(HWND w, s_SNDS_SoundCapability *cap, s_SNDS_SoundCapabilityExt *ext);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_SndExt_PlayPlayers();
__declspec(dllimport) void COM_SndExt_PausePlayers();

#define VD(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); \
    virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7(); virtual void V##n##8(); virtual void V##n##9();

class c_GAM_drv7 {
public:
    VD(0)
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void SetTitle(char *s);                                     // +0x4c
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual HWND GetWnd();                                              // +0x60
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    VD(3)
    virtual void V40();
    virtual void SetCursorTex(int x, int y, char *name);                // +0xa4
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    VD(5) VD(6) VD(7) VD(8) VD(9)
    virtual void V100();
    virtual void V101();
    virtual int LoadTex(char *name, int fmt);                           // +0x198
    virtual void FreeTex(int tex);                                      // +0x19c
};
extern c_GAM_drv7 *g_1077748c;
extern HANDLE g_1077774c;

// ---- command line -------------------------------------------------------
int GAM_StrLen(const char *s);                                          // 0x10023340
int GAM_StrCpy(char *dst, const char *src);                             // 0x10023210
int GAM_StrLwr(char *s);                                                // 0x10023610
int GAM_StrCmpI(const char *a, const char *b);                          // 0x10023250
void GAM_ZeroMem(void *p, unsigned int n);                              // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n);           // 0x100231b0
extern char g_10777750[];

// FUNCTION: GAME 0x10137b10
int GAM_DED_CheckCmdLine(char *cmd, unsigned long type, void *out, unsigned long size)
{
    char *key = 0;
    char *val = 0;
    char *quot = 0;
    unsigned int len = GAM_StrLen(cmd);
    if (len < 2)
        return 0;
    unsigned int i = 0;
    unsigned int n = len + 1;
    g_10777750[0] = 0;
    unsigned int state = 0;
    int found = 0;
    int opt = 0;
    char *buf = (char *)HeapAlloc(g_1077774c, 0, n);
    GAM_StrCpy(buf, cmd);
    char c;
    for (; i < n; i++) {
        switch (state) {
        case 0:
            c = buf[i];
            if (c == '-') {
                if (buf[i + 1] == '-') {
                    do {
                        c = buf[i + 2];
                        i++;
                    } while (c == '-');
                }
                state = 1;
            } else if (c == '"') {
                state = 3;
            } else if (c != ' ' && c != 0) {
                i--;
                state = 2;
            }
            break;
        case 1:
            if (!key)
                key = buf + i;
            c = buf[i];
            if (c != ' ' && c != 0)
                break;
            opt = 0;
            buf[i] = 0;
            GAM_StrLwr(key);
            switch (type) {
            case 2:
                if (!GAM_StrCmpI(key, "addon"))
                    opt = 2;
            case 1:
                if (!GAM_StrCmpI(key, "dedicated")) {
                    opt = 1;
                    found |= 1;
                }
                break;
            }
            key = 0;
            state = 0;
            buf[i] = c;
            break;
        case 2:
            if (!val)
                val = buf + i;
            c = buf[i];
            if (c != ' ' && c != 0)
                break;
            buf[i] = 0;
            switch (opt) {
            case 1:
                GAM_StrCpy(g_10777750, val);
                break;
            case 2: {
                unsigned int l = strlen(val) + 1;
                if (l < size) {
                    memcpy(out, val, l);
                    found |= 2;
                }
                break;
            }
            }
            val = 0;
            state = 0;
            buf[i] = c;
            break;
        case 3:
            if (!quot)
                quot = buf + i;
            c = buf[i];
            if (c != '"' && c != 0)
                break;
            buf[i] = 0;
            switch (opt) {
            case 1:
                GAM_StrCpy(g_10777750, quot);
                break;
            case 2: {
                unsigned int l = strlen(quot) + 1;
                if (l < size) {
                    memcpy(out, quot, l);
                    found |= 2;
                }
                break;
            }
            }
            quot = 0;
            state = 0;
            buf[i] = c;
            break;
        }
    }
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    return (found & type) != 0;
}

// ---- weapon order -------------------------------------------------------
int GAM_GetOrder10(int *out, unsigned int *n);                          // 0x10126880

struct s_GAM_invHead { unsigned int m_magic; unsigned int m_ver; unsigned int m_sec; };
struct s_GAM_invSec { unsigned int m_magic; int m_04, m_08; unsigned int m_count; };

// FUNCTION: GAME 0x1010af50
int GAM_OPT_GetInventorySettings(unsigned long *ids, unsigned long *n)
{
    char path[260];
    char ctr[260];
    void *h;
    sprintf(path, "%s%s", "cfg\\", "pten_last.ctl");
    if (BF_FileExist(path)) {
        h = BF_FileOpen(path, 0x80000000);
        if (!h)
            return 0;
        GAM_ZeroMem(path, 260);
        BF_FileRead(h, path, (unsigned long)BF_FileSize(h));
        BF_FileClose(h);
        int len = GAM_StrLen(path);
        if (!len)
            return 0;
        GAM_ZeroMem(ctr, 260);
        GAM_StrCpy(ctr, "cfg\\");
        int l2 = GAM_StrLen("cfg\\");
        GAM_StrCpy(ctr + l2, path);
        GAM_StrCpy(ctr + l2 + len, ".ctr");
    } else
        GAM_StrCpy(ctr, "Ini\\Options\\pten_default.ctr");
    if (!BF_FileExist(ctr))
        return 0;
    h = BF_FileOpen(ctr, 0x80000000);
    if (!h)
        return 0;
    s_GAM_invHead head;
    BF_FileRead(h, &head, sizeof(head));
    if (head.m_magic != 0x43545253 || head.m_ver != 0xc)
        return 0;
    unsigned int *data = 0;
    s_GAM_invSec sec;
    GAM_ZeroMem(&sec, sizeof(sec));
    BF_FileSeek(h, (unsigned int)(head.m_ver + head.m_sec * 24));
    if (BF_FileRead(h, &sec, sizeof(sec)) && sec.m_magic == 0x78686663) {
        if (sec.m_count) {
            data = new unsigned int[sec.m_count];
            if (BF_FileRead(h, data, sec.m_count * 4) != sec.m_count * 4) {
                delete data;
                data = 0;
            }
        }
    }
    unsigned int cnt = sec.m_count;
    if (!n)
        return 0;
    if (!sec.m_count) {
        GAM_GetOrder10(0, &cnt);
        if (!ids) {
            *n = cnt;
            return 0;
        }
    }
    if (*n < cnt) {
        *n = cnt;
        return 0;
    }
    *n = cnt;
    if (!ids)
        return 0;
    if (sec.m_count) {
        GAM_CopyMem(ids, data, cnt * 4);
        *n = sec.m_count;
    } else
        GAM_GetOrder10((int *)ids, (unsigned int *)n);
    if (data)
        delete data;
    BF_FileClose(h);
    return 1;
}

// ---- default / custom player --------------------------------------------
struct s_GAM_tnodeR {
    void Remove(s_GAM_tnodeR **child);              // 0x10042730
};

struct s_GAM_camSrc {
    c_Vector3 m_pos;
    unsigned char _0c[0x18];
};
extern s_GAM_camSrc g_10800a38;
extern c_Vector3 g_10800a5c;

struct s_GAM_nodeX109 { float m[9]; };

struct s_GAM_node109 {
    s_GAM_tnodeR *m_00;
    int m_04;
    void *m_08;
    float m_0c[4][4];
    int _4c[4];
    float *m_5c;
    int m_60;
    int m_64;
    int m_68;
};

struct s_GAM_plW;
struct s_GAM_plParW {
    int m_0;
    int m_4;
    int m_8, m_c, m_10;
    int m_14;
    char *m_18;
    unsigned short *m_1c;
    char *m_20;
    int m_24;
    s_GAM_node109 *m_28;
    int m_2c[20];
    int m_7c;
    int m_80;
    int _84[16];
};
s_GAM_plW *GAM_PL_Create(s_GAM_plParW *p, int a);   // 0x1014d2e0
void GAM_MP_DisconnectAll();                        // 0x1015a830
struct c_GAM_ply8;
extern c_GAM_ply8 *g_1080d458;

#define GAM_NEWNODE109(n)                                                       \
    n = (s_GAM_node109 *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_node109));       \
    par.m_28 = n;                                                               \
    memset(n, 0, sizeof(*n));                                                   \
    n->m_00 = 0;                                                                \
    n->m_60 = 1;                                                                \
    n->m_04 = 0;                                                                \
    n->m_08 = 0;                                                                \
    n->m_5c = 0;                                                                \
    n->m_64 = 0;                                                                \
    n->m_68 = 0;                                                                \
    n->m_5c = (float *)HeapAlloc(g_1077774c, 0, 0x24);                          \
    memset(n->m_5c, 0, 0x24);                                                   \
    n->m_5c[8] = 1.0f;                                                          \
    n->m_5c[7] = 1.0f;                                                          \
    n->m_5c[6] = 1.0f;                                                          \
    memset(n->m_0c, 0, sizeof(n->m_0c));                                        \
    n->m_0c[1][1] = 1.0f;                                                       \
    n->m_0c[2][2] = 1.0f;                                                       \
    n->m_0c[3][3] = 1.0f;                                                       \
    n->m_0c[0][0] = 1.0f;                                                       \
    n->m_64 |= 0xc;

#define GAM_PLACENODE109(n)                                                     \
    *(c_Vector3 *)n->m_5c = g_10800a38.m_pos;                                   \
    n->m_64 |= 4;                                                               \
    n->m_5c[5] = (float)atan2(g_10800a5c.x, g_10800a5c.y);                      \
    n->m_64 |= 4;

static __forceinline void SetNodePos(s_GAM_node109 *n, c_Vector3 v)
{
    *(c_Vector3 *)n->m_5c = v;
    n->m_64 |= 4;
}

static __forceinline void SetNodeYaw(s_GAM_node109 *n, float a)
{
    n->m_5c[5] = a;
    n->m_64 |= 4;
}

// FUNCTION: GAME 0x10190670
void GAM_PL_CreateDefaultPlayer(int a)
{
    if (g_1080d458)
        return;
    if (!a)
        GAM_MP_DisconnectAll();
    unsigned short name[256];
    s_GAM_plParW par;
    par.m_0 = 0;
    par.m_20 = "ini\\player\\default.ini";
    par.m_4 = a ? 2 : 1;
    par.m_18 = "player";
    par.m_1c = UNI_AnsiToUni("player", name);
    s_GAM_node109 *n;
    GAM_NEWNODE109(n)
    SetNodePos(par.m_28, g_10800a38.m_pos);
    SetNodeYaw(par.m_28, (float)atan2(g_10800a5c.x, g_10800a5c.y));
    memset(par.m_2c, 0, sizeof(par.m_2c));
    par.m_10 = a ? 1 : 0;
    par.m_2c[0] = 0x1e;
    par.m_2c[1] = 7;
    par.m_2c[2] = 1;
    par.m_2c[3] = 0x13;
    par.m_2c[4] = 0x3b;
    par.m_2c[5] = 0x32;
    par.m_2c[9] = 0x3a;
    par.m_24 = 0;
    par.m_14 = 2;
    par.m_7c = 0;
    par.m_80 = 0;
    par.m_0 = 2;
    GAM_PL_Create(&par, 0);
    n = par.m_28;
    if (--n->m_60 == 0) {
        if (n->m_00)
            n->m_00->Remove((s_GAM_tnodeR **)&n->m_64);
        if (n->m_08) {
            HeapFree(g_1077774c, 0, n->m_08);
            n->m_08 = 0;
        }
        if (n->m_68) {
            HeapFree(g_1077774c, 0, (void *)n->m_68);
            n->m_68 = 0;
        }
        if (n->m_5c) {
            HeapFree(g_1077774c, 0, n->m_5c);
            n->m_5c = 0;
        }
        if (n)
            HeapFree(g_1077774c, 0, n);
    }
}

// FUNCTION: GAME 0x10190490
void GAM_PL_CreateCustomePlayer(int a)
{
    char path[256];
    path[0] = 0;
    if (!COM_LoadSomethingDlg(g_1077748c->GetWnd(), "*.ini", "ini", "ini\\players", path))
        return;
    if (!a)
        GAM_MP_DisconnectAll();
    unsigned short name[256];
    s_GAM_plParW par;
    par.m_0 = 0;
    par.m_4 = a ? 2 : 1;
    par.m_20 = path;
    par.m_18 = "player";
    par.m_1c = UNI_AnsiToUni("player", name);
    s_GAM_node109 *n;
    GAM_NEWNODE109(n)
    SetNodePos(par.m_28, g_10800a38.m_pos);
    SetNodeYaw(par.m_28, (float)atan2(g_10800a5c.x, g_10800a5c.y));
    memset(par.m_2c, 0, sizeof(par.m_2c));
    par.m_10 = a ? 1 : 0;
    par.m_2c[0] = 0;
    par.m_2c[1] = 0;
    par.m_2c[2] = 1;
    par.m_2c[3] = 0;
    par.m_24 = 0;
    par.m_14 = 2;
    par.m_7c = 0;
    par.m_80 = 0;
    par.m_0 = 2;
    GAM_PL_Create(&par, 0);
}

// ---- level bitmap -------------------------------------------------------
struct s_GAM_matW { float m[4][4]; };
class c_GAM_nodeW {
public:
    void GetWorld(s_GAM_matW *m);                   // 0x10032ee0
    int _00[3];
    s_GAM_matW m_c;
};
struct s_ED_ent {
    int m_0;
    c_GAM_nodeW *m_4;
};
s_ED_ent *ED_FindByType(unsigned int start, int type);  // 0x100a0b20
void ED_Menu_Pressed(unsigned long id);             // 0x100894c0
void GAM_10089ae0(void *p);                         // 0x10089ae0
extern int g_10779264;
extern int g_10777640;
extern int g_1077926c;
extern char g_10777928[];
extern int g_107790e0, g_107790e4;
extern float g_10779268;
extern s_NOD *g_1022fc90;
extern int g_1054d064;

inline c_Vector3 GAM_MatPosW(s_GAM_matW *m)
{
    c_Vector3 v;
    if (!m) {
        c_Vector3 z;
        memset(&z, 0, sizeof(z));
        return z;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
inline c_Vector3 GAM_MatMulW(c_Vector3 v, s_GAM_matW *m)
{
    if (!m)
        return v;
    c_Vector3 r;
    float w = 1.0f / (v.z * m->m[2][3] + v.y * m->m[1][3] + v.x * m->m[0][3] + m->m[3][3]);
    r.x = (v.z * m->m[2][0] + v.y * m->m[1][0] + v.x * m->m[0][0] + m->m[3][0]) * w;
    r.y = (v.z * m->m[2][1] + v.y * m->m[1][1] + v.x * m->m[0][1] + m->m[3][1]) * w;
    r.z = (v.z * m->m[2][2] + v.y * m->m[1][2] + v.x * m->m[0][2] + m->m[3][2]) * w;
    return r;
}

// STUB: GAME 0x10139110 block order around the node lookup
void GAM_SwitchToLevelBitmap(int on)
{
    if (g_10779264) {
        g_10779264 = 0;
        if (g_10777640)
            ED_Menu_Pressed(0x9dab);
        if (g_1077926c)
            g_1077748c->FreeTex(g_1077926c);
    } else {
        GAM_10089ae0(g_10777928);
        g_107790e0 = 0;
        g_107790e4 = 0;
        g_10779268 = 0.0f;
        g_10779264 = 1;
        if (on) {
            s_ED_ent *e = (s_ED_ent *)BES_GetNod(g_1022fc90, "!northstar!");
            if (!e)
                e = ED_FindByType(0, 0x106);
            if (e) {
                c_Vector3 v;
                v.x = 0.0f;
                v.y = 1.0f;
                v.z = 0.0f;
                s_GAM_matW m;
                c_GAM_nodeW *q = e->m_4;
                q->GetWorld(&m);
                c_Vector3 d = GAM_MatMulW(v, &q->m_c);
                q = e->m_4;
                q->GetWorld(&m);
                c_Vector3 p = GAM_MatPosW(&q->m_c);
                g_10779268 = COM_hlp_SetZero2Pi((float)atan2(d.x - p.x, d.y - p.y));
            }
            g_1077926c = g_1077748c->LoadTex("dev\\tex\\map_overlay", 4);
        }
        g_10777640 = g_1054d064;
        if (g_1054d064)
            ED_Menu_Pressed(0x9dab);
    }
    COM_REN_DisableSectorOptimalizatin(g_10779264);
}

// ---- last files ---------------------------------------------------------
struct s_GAM_lfName { char s[250]; };
extern s_GAM_lfName g_10778678[9];
void GAM_10003180(const void *s);                   // 0x10003180

// FUNCTION: GAME 0x10138500
void GAM_LF_Add(char *s)
{
    FILE *f = fopen_safe("cfg\\files.cfg", "rb");
    if (!f) {
        memset(g_10778678, 0, sizeof(g_10778678));
    } else {
        fread_safe(g_10778678, 1, sizeof(g_10778678), f);
        fclose_safe(f);
    }
    if (s) {
        COM_EXCP_SetProc(0, 0x32853662);
        COM_EXCP_SetProc(1, (unsigned long)s);
        COM_EXCP_SetProc(0, 0x32853663);
        COM_EXCP_SetProc(2, strlen(s));
        COM_EXCP_SetProc(0, 0x32853664);
        char buf[260];
        strcpy(buf, s);
        COM_EXCP_SetProc(0, 0x32853665);
        COM_TXT_ConvertToSmallCaseString(buf);
        unsigned int i = 0;
        for (; i < 9; i++)
            if (!strcmp(buf, g_10778678[i].s))
                break;
        if (i == 9)
            i = 8;
        for (unsigned int j = i; j > 0; j--)
            strcpy(g_10778678[j].s, g_10778678[j - 1].s);
        strcpy(g_10778678[0].s, buf);
    }
    GAM_10003180(g_10778678);
    SetFileAttributesA("cfg\\files.cfg", 0x80);
    f = fopen_safe("cfg\\files.cfg", "wb");
    fwrite_safe(g_10778678, 1, sizeof(g_10778678), f);
    fclose_safe(f);
}

// ---- audio options ------------------------------------------------------
void GAM_LoadAudioCfg(int def);                     // 0x1010b420
int GAM_Round(float x);                             // 0x10023d80
extern int g_1071d014;
extern int g_1071cc1c;
extern int g_1071cbf8;
extern unsigned int g_10208998[];

// FUNCTION: GAME 0x1010b670
int GUI_OPT_AUDIO_GetSNDSInitData(unsigned long dev, s_SNDS_InitData *t, int *lvl)
{
    s_SNDS_SoundCapability cap;
    if (!SNDS_TestSoundCapabilities(g_1077748c->GetWnd(), &cap, 0))
        return 0;
    if (!g_1071d014)
        GAM_LoadAudioCfg(0);
    if (dev > 5)
        dev = 5;
    float v = (float)dev * 0.2f;
    t->m_08 = cap.m_00;
    t->m_18 = 0xfa - (int)(v * 170.0f);

    MEMORYSTATUS ms;
    GlobalMemoryStatus(&ms);
    t->m_14 = GAM_Round((float)(ms.dwAvailPhys / 5) * v) + ms.dwAvailPhys / 5;
    if (t->m_14 < 0xf00000)
        t->m_14 = 0xf00000;

    if (dev == 5) {
        if (cap.m_10 > g_10208998[4] + 2) {
            t->m_04 = cap.m_10 - 1;
            if (cap.m_00)
                t->m_04--;
        } else {
            t->m_04 = g_10208998[4];
        }
    } else if (dev == 0) {
        t->m_04 = g_10208998[0];
        if (cap.m_00)
            t->m_04--;
    } else {
        t->m_04 = g_10208998[dev];
    }

    if (lvl) {
        *lvl = 1;
        if (g_1071cc1c)
            *lvl = 0;
        if (dev + 2 <= 5)
            *lvl = 0;
        if (g_1071cbf8 != 3 && g_1071cbf8 != 4)
            *lvl = 0;
    }
    return 1;
}

// ---- cursor -------------------------------------------------------------
struct s_GAM_mpInfo;
class c_GAM_3d530 {
public:
    int GetInfo(s_GAM_mpInfo *out);                 // 0x1013d530
};
extern c_GAM_3d530 g_107965d8;
extern int g_10777858;
extern int g_10778154;
extern int g_10797180;
extern int g_10778124;
extern int g_10779288;
extern int g_10209fb8;
extern HCURSOR g_1077928c;

// FUNCTION: GAME 0x10129ec0
void GAM_SetCursor()
{
    int m;
    switch (g_10777858) {
    case 1:
        m = g_10778154 != 0;
        break;
    case 18:
        m = 1;
        break;
    case 2:
        if (g_107965d8.GetInfo(0))
            m = 2;
        else if (g_10797180)
            m = 2;
        else if (g_10778124)
            m = 0;
        else
            m = g_10778154 != 0;
        break;
    case 8:
    case 16:
    case 17:
        m = 2;
        break;
    }
    if (!g_10779288 && m == 2)
        m = 1;
    if (m != g_10209fb8) {
        g_10209fb8 = m;
        switch (m) {
        case 2:
            SetCursor(0);
            break;
        case 1:
            g_1077748c->SetCursorTex(0, 0, 0);
            break;
        }
    }
    switch (m) {
    case 2:
        g_1077748c->SetCursorTex(0, 0, "G\\textures\\cursor.tga");
        break;
    case 1:
        if (!g_1077928c) {
            g_1077928c = LoadCursorA(0, IDC_ARROW);
            if (!g_1077928c)
                COM_message("Load IDC_ARROW failed");
        }
        SetCursor(g_1077928c);
        break;
    case 0:
        SetCursor(0);
        g_1077748c->SetCursorTex(0, 0, 0);
        break;
    }
}

// ---- game menu ----------------------------------------------------------
class c_GAM_progress {
public:
    void GetNews(unsigned short **title, unsigned short **txt); // 0x101d3930
};
extern c_GAM_progress g_10826d80;
void GAM_MenuShutdown();                            // 0x100e64c0
void GAM_SetMusicName(const char *s);               // 0x100e6920
int GAM_100e5dd0(unsigned int id, int b, int *c, int *d);   // 0x100e5dd0
void GAM_100ead10(int a, unsigned short *text, unsigned short *cap);    // 0x100ead10
extern int g_1077846c;
extern int g_10779260;
extern int g_10777710;
extern unsigned int g_1020da5c;
extern int g_10777728;
extern char g_10778340[];

// FUNCTION: GAME 0x101398e0
void GAM_GMNU_Init(int news)
{
    if (g_10777858 == 8) {
        GAM_MenuShutdown();
        g_10777858 = g_1077846c;
        COM_SndExt_PlayPlayers();
    } else {
        g_1077846c = g_10777858;
        g_10779260 = (g_10777858 == 2) + 1;
        COM_SndExt_PausePlayers();
        char buf[256];
        if (g_10777710)
            strcpy(buf, "Multiplayer demo v1.60");
        else
            sprintf(buf, "v%d.%02d", g_1020da5c / 100, g_1020da5c % 100);
        GAM_SetMusicName(buf);
        GAM_100e5dd0(2, 0, &g_10779260, &g_10777728);
        g_10777858 = 8;
        if (news) {
            unsigned short *txt = 0;
            unsigned short *title = 0;
            g_10826d80.GetNews(&title, &txt);
            if (title || txt)
                GAM_100ead10(0, title, txt);
        }
    }
    sprintf(g_10778340, "%s : Vietcong", "Ptero-Engine-II");
    g_1077748c->SetTitle(g_10778340);
}

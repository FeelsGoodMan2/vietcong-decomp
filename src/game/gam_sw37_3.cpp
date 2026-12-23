// Swarm 37: input packet, helper counting, map file check, object tick, labels, player creation.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct parsed_buffer_t;

__declspec(dllimport) int COM_IFB_GetNthGroup(parsed_buffer_t *p, int n, char *out, int len);
__declspec(dllimport) int COM_IFB_GetGroupNthKey(parsed_buffer_t *p, const char *g, int n, char *out, int len);
__declspec(dllimport) int COM_IFB_GetGroupKeyNthParam(parsed_buffer_t *p, const char *g, const char *k, int n, char *out, int len);

struct s_SW37_inp {
    unsigned char m_type;
    unsigned char m_1;
    unsigned short m_flags;
    unsigned short m_4;
    unsigned short m_6;
    unsigned char m_8[6];
    unsigned char m_e, m_f;
    unsigned char m_10[20];
};
extern s_SW37_inp g_107adbf8;
extern int g_10777d88, g_10777d8c, g_10777da0, g_10777da8;
extern unsigned int g_10777ee4, g_10777eec, g_10777ef0;
extern unsigned int g_10777f18, g_10777f1c, g_10777f20, g_10777f24, g_10777f28, g_10777f2c;
extern unsigned int g_10778098;
extern unsigned int g_107792a8[];
extern unsigned int g_1020db44;
extern unsigned int g_1020db48;
int GAM_1014b800(int a, void *buf, int len, int b, int c);    // 0x1014b800
void GAM_1014ff40(void *buf, int b, int c);                   // 0x1014ff40

// FUNCTION: GAME 0x1014ea80
void GAM_1014ea80(int id, int a)
{
    g_107adbf8.m_type = 4;
    g_107adbf8.m_flags = 0;
    if (a)
        g_107adbf8.m_flags = 0x80;
    if (g_10777d8c)
        g_107adbf8.m_flags |= 1;
    if (g_10777d88)
        g_107adbf8.m_flags |= 2;
    if (g_10777da0)
        g_107adbf8.m_flags |= 4;
    if (g_10778098 & 8)
        g_107adbf8.m_flags |= 8;
    if (g_10777da8)
        g_107adbf8.m_flags |= 0x10;
    if (g_10778098 & 0x20)
        g_107adbf8.m_flags |= 0x20;
    if (g_10778098 & 0x40)
        g_107adbf8.m_flags |= 0x40;
    if (g_10778098 & 0x100)
        g_107adbf8.m_flags |= 0x100;
    if (g_10778098 & 0x200)
        g_107adbf8.m_flags |= 0x200;
    g_107adbf8.m_1 = (unsigned char)g_10777ef0;
    g_107adbf8.m_6 = 0xffff;
    if (g_10777ee4 <= 0xffff)
        g_107adbf8.m_6 = g_10777ee4;
    g_107adbf8.m_4 = 0xffff;
    if (g_10777eec <= 0xffff)
        g_107adbf8.m_4 = g_10777eec;
    g_107adbf8.m_8[0] = 0xff;
    if (g_10777f18 <= 0xff)
        g_107adbf8.m_8[0] = g_10777f18;
    g_107adbf8.m_8[1] = 0xff;
    if (g_10777f2c <= 0xff)
        g_107adbf8.m_8[1] = g_10777f2c;
    g_107adbf8.m_8[2] = 0xff;
    if (g_10777f24 <= 0xff)
        g_107adbf8.m_8[2] = g_10777f24;
    g_107adbf8.m_8[3] = 0xff;
    if (g_10777f20 <= 0xff)
        g_107adbf8.m_8[3] = g_10777f20;
    g_107adbf8.m_8[4] = 0xff;
    if (g_10777f1c <= 0xff)
        g_107adbf8.m_8[4] = g_10777f1c;
    g_107adbf8.m_8[5] = 0xff;
    if (g_10777f28 <= 0xff)
        g_107adbf8.m_8[5] = g_10777f28;
    for (unsigned int i = 0; i < 20; i++)
        g_107adbf8.m_10[i] = g_107792a8[i] > 0xff ? 0xff : g_107792a8[i];
    g_107adbf8.m_e = (unsigned char)g_1020db44;
    g_107adbf8.m_f = (unsigned char)g_1020db48;
    if (id)
        GAM_1014b800(id, &g_107adbf8, 0x24, 1, 0);
    else
        GAM_1014ff40(&g_107adbf8, 1, 0);
}

struct s_SW37_hn { int _00[0x1f]; int m_7c; int *m_80; };
struct s_SW37_ho { int _00[2]; s_SW37_hn *m_8; };
extern s_SW37_ho **g_1022fc94;
extern unsigned int g_1022fc98;

// FUNCTION: GAME 0x100689c0
int ED_LoadHelper(int a, int b, parsed_buffer_t *p, int *c, int *d)
{
    if (c)
        *c = -1;
    if (d)
        *d = -1;
    char grp[0x80];
    if (!COM_IFB_GetNthGroup(p, a, grp, 0x7f))
        return 0;
    char key[0x80];
    if (!COM_IFB_GetGroupNthKey(p, grp, b, key, 0x7f))
        return 0;
    char v[0x80];
    if (!COM_IFB_GetGroupKeyNthParam(p, grp, key, 1, v, 0x7f))
        return 0;
    char num[0x34];
    if (!COM_IFB_GetGroupKeyNthParam(p, grp, key, 2, num, 0x31))
        return 0;
    unsigned int n = atoi(num);
    if (d)
        *d = n;
    unsigned int count = 0;
    for (unsigned int i = 1; i < g_1022fc98; i++) {
        s_SW37_ho *h = g_1022fc94[i];
        if (h && h->m_8 && h->m_8->m_7c == 0x103) {
            int *x = h->m_8->m_80;
            if (x) {
                if ((a == 0 && (unsigned int)b < 2 && x[0] - 1 == a && (unsigned int)(x[1] - 1) < 2)
                    || (x[0] - 1 == a && x[1] - 1 == b)) {
                    if (++count > n) {
                        if (c)
                            *c = count;
                        return 0;
                    }
                }
            }
        }
    }
    if (c)
        *c = count;
    return 1;
}

__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);

extern HANDLE g_1077774c;
struct s_ED_ren { char *m_0; char *m_4; };
extern s_ED_ren g_1054bb24[];
extern unsigned int g_10551ba4;
struct s_SW37_rec { int m_0; int m_4; int m_8; int m_c; int _10[2]; char m_18[1]; };

inline int SW37_FindRen(char *n)
{
    for (unsigned int i = 0; i < g_10551ba4; i++)
        if (COM_TXT_strings_same(n, g_1054bb24[i].m_0))
            return i;
    return -1;
}

class c_ED_cmds {
public:
    int Check(char *name);
};

// FUNCTION: GAME 0x10060670
int c_ED_cmds::Check(char *name)
{
    for (unsigned int i = 0; i < g_10551ba4; i++) {
        if (g_1054bb24[i].m_0) {
            HeapFree(g_1077774c, 0, g_1054bb24[i].m_0);
            g_1054bb24[i].m_0 = 0;
        }
        if (g_1054bb24[i].m_4) {
            HeapFree(g_1077774c, 0, g_1054bb24[i].m_4);
            g_1054bb24[i].m_4 = 0;
        }
    }
    g_10551ba4 = 0;
    if (!BF_FileExist(name))
        return 0;
    void *f = BF_FileOpen(name, 0);
    unsigned int size = (unsigned int)BF_FileSize(f);
    char *buf = (char *)HeapAlloc(g_1077774c, 0, size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    unsigned int pos = 0x64;
    if (size > pos) {
        s_SW37_rec *r;
        do {
            r = (s_SW37_rec *)(buf + pos);
            pos += r->m_0;
            switch (r->m_c) {
            case 2: {
                char *n = r->m_18;
                if (*n && !BF_FileExist(n)) {
                    COM_TXT_ConvertToSmallCaseString(n);
                    if (SW37_FindRen(n) == -1) {
                        if (buf)
                            HeapFree(g_1077774c, 0, buf);
                        return 0;
                    }
                }
                break;
            }
            }
        } while (r->m_4 && pos < size);
    }
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    return 1;
}

class c_GAM_mwp {
public:
    void Tick(float dt);                            // 0x101d0850
};
extern c_GAM_mwp *g_1082e494[];
extern unsigned int g_1083034c;
void GAM_Tracks_Tick(float dt);                     // 0x101cdc40
class c_GAM_d1d30 {
public:
    void Destroy();                                 // 0x101d1d30
};
struct s_SW37_t14 { int _00[5]; float m_14; };
struct s_SW37_an { int _00[6]; s_SW37_t14 *m_18; };
struct s_GAM_mobj {
    int m_0;
    int _04;
    int m_8;
    float m_c;
    int _10;
    int m_14;
    int _18[9];
    c_Vector3 m_3c;
    s_SW37_an *m_48;
};
extern s_GAM_mobj *g_1082cab8[1];
extern unsigned int g_1082ed64;
extern int *g_107c0fa0;
int GAM_10165570(int to, int a, int b);             // 0x10165570
void GAM_101ce9c0(float *pos, int id, float a, float b, int c, int d);  // 0x101ce9c0
struct s_GAM_clayEnt {
    int m_0;
    int _04[5];
    s_SW37_an *m_18;
    int _1c;
    int m_20;
};
extern s_GAM_clayEnt *g_1082ed6c[1];
extern unsigned int g_1082ed68;
void GAM_MineRemove(int id, char boom, int own, int req, int send); // 0x101d42c0

// FUNCTION: GAME 0x101c51c0
void GAM_101c51c0(float dt)
{
    unsigned int i;
    for (i = 0; i < g_1083034c; i++)
        g_1082e494[i]->Tick(dt);
    GAM_Tracks_Tick(dt);
    for (unsigned int j = 0; j < g_1082ed64; j++) {
        s_GAM_mobj *m = g_1082cab8[j];
        if (m->m_8 == 2)
            m->m_c -= dt;
        if (m->m_48 && m->m_48->m_18->m_14 != 0.0f) {
            if (g_107c0fa0)
                GAM_10165570(*g_107c0fa0, m->m_0, 1);
            c_Vector3 p = m->m_3c;
            int own = m->m_14;
            int id = m->m_0;
            for (unsigned int k = 0; k < g_1082ed64; k++) {
                if (g_1082cab8[k]->m_0 == id) {
                    if (g_1082cab8[k])
                        ((c_GAM_d1d30 *)g_1082cab8[k])->Destroy();
                    g_1082cab8[k] = g_1082cab8[--g_1082ed64];
                }
            }
            GAM_101ce9c0(&p.x, 0xc7, 7.0f, 150.0f, own, 0x34);
        }
    }
    for (unsigned int n = 0; n < g_1082ed68; n++) {
        s_GAM_clayEnt *e = g_1082ed6c[n];
        if (e->m_18 && !e->m_20 && e->m_18->m_18->m_14 != 0.0f) {
            e->m_20 = 1;
            GAM_MineRemove(e->m_0, 1, 0, 1, 1);
        }
    }
}

inline c_Vector3 operator*(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
struct s_SW37_label {
    int _00[3];
    c_Vector3 m_c;
    c_Vector3 m_18;
    c_Vector3 m_24;
    int _30[6];
    c_Vector3 m_48;
    c_Vector3 m_54;
    int m_60;
    int m_64;
    float m_68, m_6c, m_70, m_74;
};
extern s_SW37_label g_10718b78[];
extern unsigned int g_1071ba8c;

// STUB: GAME 0x100d4300 vector temporaries and loop induction
void GAM_100d4300(float dt)
{
    unsigned int count = g_1071ba8c;
    if (count > 0) {
    for (unsigned int i = 0; i < count; i++) {
        s_SW37_label &e = g_10718b78[i];
        e.m_68 += dt * e.m_70;
        if (e.m_68 > e.m_74 + e.m_6c) {
            e = g_10718b78[--count];
            i--;
            continue;
        }
        if (e.m_68 < e.m_74) {
            e.m_48 = e.m_c;
            e.m_60 = 0xff - (int)(e.m_68 * 255.0f / e.m_74);
        } else {
            e.m_48 = e.m_c + e.m_24 * (e.m_68 - e.m_74);
            e.m_60 = 0;
        }
        if (e.m_68 > e.m_6c)
            e.m_54 = e.m_18;
        else
            e.m_54 = e.m_c + e.m_24 * e.m_68;
        e.m_64 = 0xff;
    }
    g_1071ba8c = count;
    }
}

struct s_GAM_plCfg {
    int m_0;
    int m_4;
    int m_8;
    int _0c[16];
    char m_4c[0x20];
    int m_6c, m_70, m_74, m_78, m_7c;
    int _80[(0x214 - 0x80) / 4];
    int m_214, m_218, m_21c;
};
int GAM_LoadPlCfg(s_GAM_plCfg *c, char *name);      // 0x1018f980
void GAM_LoadHands(char *name);                     // 0x101ae720
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) void COM_message(char *fmt, ...);
class c_GAM_player {
public:
    void Load(s_GAM_plCfg *c);                      // 0x1016f070
    void Release();                                 // 0x1016fc10
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    void SetPhase(float f)
    {
        m_30c = 0;
        m_310 = 0;
        m_314 = 0;
        m_328 = f;
        m_318 = 0;
        m_31c = 0;
        m_320 = 0;
        m_324 = 0;
        if (m_328 < 0.0f || m_328 > 2.0f) {
            COM_message("cur_phase error 3");
            m_328 = 1.0f;
        }
    }
    int _000[0x30c / 4];
    int m_30c, m_310, m_314, m_318;
    char m_31c;
    int m_320, m_324;
    float m_328;
    int _32c[(0xdc0 - 0x32c) / 4];
};
class c_GAM_mpPl {
public:
    void Func_10157a60(int a, int b);               // 0x10157a60
};
struct s_GAM_plCreate {
    char m_ini[0x40];
    int m_40;
    c_GAM_mpPl *m_pl;
    char *m_name;
    unsigned int m_4c;
    int m_mode;
};
extern c_GAM_player *g_1080d458;
class c_GAM_cam {
public:
    void SetMode(int m);                            // 0x10128c80
};
extern c_GAM_cam g_10778120;

// STUB: GAME 0x101908b0 registers of the config stores
c_GAM_player *GAM_CreatePl(s_GAM_plCreate *c)
{
    s_GAM_plCfg cfg;
    memset(&cfg, 0, sizeof cfg);
    if (!GAM_LoadPlCfg(&cfg, c->m_ini))
        return 0;
    c->m_pl->Func_10157a60(cfg.m_214, cfg.m_218);
    cfg.m_0 = c->m_mode;
    cfg.m_4 = (int)c->m_pl;
    cfg.m_8 = (int)c->m_name;
    cfg.m_6c = 0;
    cfg.m_70 = 0;
    cfg.m_74 = 0;
    cfg.m_78 = 0;
    cfg.m_7c = 0;
    cfg.m_21c = 0;
    c_GAM_player *p = (c_GAM_player *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_player));
    COM_INFW_Create();
    if (cfg.m_0 == 1)
        GAM_LoadHands(cfg.m_4c);
    p->Load(&cfg);
    COM_INFW_Release();
    p->SetPhase((float)c->m_4c);
    if (c->m_mode == 1) {
        if (g_1080d458) {
            g_1080d458->Release();
            g_1080d458 = 0;
        }
        if (c->m_40 == 1) {
            g_1080d458 = p;
            p->SelectWeapon(2);
            g_10778120.SetMode(3);
        }
    }
    return p;
}

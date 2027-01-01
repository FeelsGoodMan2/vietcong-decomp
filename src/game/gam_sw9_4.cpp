// Multiplayer: state capture for sending, chat receiving, player recovery, replay recording, chat keys, object states.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
struct s_NOD;
class c_COM_BURN_obj { public: unsigned int m_flags; };
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_NormalcVec3toChar3(c_Vector3 *v, char *d);
__declspec(dllimport) void COM_BURNOBJ_Load(c_COM_BURN_obj *o, char *buf, unsigned long &pos);
__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long key);
__declspec(dllimport) void COM_CreateDirForFile(char *s);

extern HANDLE g_1077774c;
extern int g_1020da78;

class c_GAM_weapon {
public:
    int Check();                                    // 0x101c7950
};
struct s_GAM_mwp {
    float Get_9c() { return m_9c; }
    float Get_a0() { return m_a0; }
    int _00[39]; float m_9c; float m_a0; int _a4[9]; char m_c8;
};
s_GAM_mwp *GAM_MWP_FindA4(int v);                   // 0x101d0d80
class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    float Get_f4();                                 // 0x1018ba40
    float Get_fc();                                 // 0x1018ba30
    int Get_328State();                             // 0x1018c890
    c_GAM_weapon *EnsureWeapon();                   // 0x1018d510
    float Get_f8() { return m_f8; }
    float Get_100() { return m_100; }
    float Get_104() { return m_104; }
    int Get_628() { return m_628; }
    int Get_62c() { return m_62c; }
    int Get_44c() { return m_44c; }
    int _00[62];
    float m_f8;
    int _fc;
    float m_100;
    float m_104;
    int _108[0xd1];
    int m_44c;
    int _450[0x76];
    int m_628;
    int m_62c;
    int _630[0x193];
    c_Vector3 m_c7c;
    c_Vector3 m_c88;
    c_Vector3 m_c94;
};
class c_GAM_mpPl {
public:
    s_GAM_mwp *GetMwp() { return GAM_MWP_FindA4(m_id); }
    void Capture();                                 // 0x10154800
    int m_id;
    int _04[9];
    char m_name[0xcc];              // +0x28
    c_GAM_player *m_ply;            // +0xf4
    int _f8[4];
    float m_108;
    int _10c[5];
    int m_120;
    int _124;
    char m_128;
    float m_12c;
    float m_130;
    c_Vector3 m_134;
    float m_140;
    float m_144;
    float m_148;
    float m_14c;
    int m_150;
    float m_154;
    int m_158;
    char m_15c;
    short m_15e;
    short m_160;
    unsigned short m_162;
    char m_164;
    char _165[9];
    char m_16e[3];
    char m_171[3];
    char m_174[3];
};
extern c_GAM_mpPl *g_107ae9c8[64];
inline c_GAM_mpPl *GAM_MpPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

static __forceinline int MpPlId(const c_GAM_mpPl *s)
{
    return s->m_id;
}

// FUNCTION: GAME 0x10154800
void c_GAM_mpPl::Capture()
{
    c_GAM_player *p = m_ply;
    if (!p)
        return;
    m_120 = 0;
    m_134 = p->Get_d0();
    m_140 = p->Get_f4();
    m_144 = p->Get_f8();
    m_148 = p->Get_fc();
    m_14c = p->Get_100();
    m_150 = 0;
    m_154 = p->Get_104();
    m_158 = 0;
    m_15c = p->Get_628();
    m_15e = p->Get_62c();
    COM_NormalcVec3toChar3(&p->m_c7c, m_16e);
    COM_NormalcVec3toChar3(&p->m_c88, m_171);
    COM_NormalcVec3toChar3(&p->m_c94, m_174);
    m_160 = p->Get_44c();
    if (p->EnsureWeapon())
        m_164 = p->EnsureWeapon()->Check() != 0;
    else
        m_164 = 0;
    m_162 = p->Get_328State();
    s_GAM_mwp *w = GAM_MWP_FindA4(MpPlId(this));
    if (w) {
        m_128 = w->m_c8;
        m_12c = w->Get_9c();
        m_130 = w->Get_a0();
    } else
        m_128 = 0;
}

void GAM_BitGet(char *buf, unsigned int *pos, void *dst, unsigned int n); // 0x1014b240
class c_GAM_idset {
public:
    int Has(int v);                                 // 0x1014ae10
};
extern c_GAM_idset g_10796808;
class c_GAM_chatOut {
public:
    void Print(int id, char *name, char *text, int kind, int sys); // 0x1013e510
};
extern c_GAM_chatOut g_10794330;

// STUB: GAME 0x10163ba0 extra register copy of the sender id
int GAM_RecvChat(char *buf, int skip)
{
    char txt[0x400];
    char name[0x100];
    unsigned int pos;
    int id;
    int kind;
    int len;
    char c;
    pos = 8;
    id = 0;
    GAM_BitGet(buf, &pos, &id, 13);
    kind = 0;
    GAM_BitGet(buf, &pos, &kind, 1);
    char *t = txt;
    do {
        c = 0;
        GAM_BitGet(buf, &pos, &c, 7);
        *t++ = c;
    } while (c);
    len = (pos & 7) ? (pos >> 3) + 1 : pos >> 3;
    if (skip)
        return len;
    c_GAM_mpPl *p = GAM_MpPl(id);
    if ((unsigned int)id > 2 && !p)
        return len;
    switch (id) {
    default:
        name[0] = 0;
        strcat(name, p->m_name);
        break;
    case 2:
        strcpy(name, "Server message");
        break;
    case 1:
        strcpy(name, "Host on DC");
        break;
    }
    if (!g_10796808.Has(id))
        g_10794330.Print(id, name, txt, kind, 0);
    return len;
}

#pragma pack(push, 1)
struct s_GAM_msgRecIn { char m_type; c_Vector3 m_pos; float m_d; };
struct s_GAM_msgRec { char m_type; int m_id; c_Vector3 m_pos; float m_11; float m_15; };
#pragma pack(pop)
extern s_GAM_msgRec g_107cfc08;
extern char g_107ad6e0[];
struct s_GAM_evRec { int m_0; int m_4; c_Vector3 m_8; int _14[5]; };
class c_GAM_cb {
public:
    void Call(s_GAM_evRec *e);                      // 0x10112070
};
extern c_GAM_cb g_1071d050;
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
void GAM_CliRecover(s_GAM_msgRec *m, int a);        // 0x10152070

// FUNCTION: GAME 0x10151ee0
int GNET_SRV_RecoverPlayer(int id, s_GAM_msgRecIn *m)
{
    g_107cfc08.m_type = 12;
    g_107cfc08.m_id = id;
    g_107cfc08.m_pos = m->m_pos;
    g_107cfc08.m_11 = m->m_d;
    sprintf(g_107ad6e0, "GNET_SRV_RecoverPlayer: %d  %2.2f,%2.2f,%2.2f", id, m->m_pos.x, m->m_pos.y, m->m_pos.z);
    c_GAM_mpPl *p = GAM_MpPl(id);
    if (!p) {
        COM_message("GNET_SRV_RecoverPlayer() failed: %d", id);
        g_107cfc08.m_15 = -1.11f;
    } else
        g_107cfc08.m_15 = p->m_108;
    if ((float)fabs(m->m_pos.x) > 100000.0f) {
        LG(2, "pl pos error GNET_SRV_RecoverPlayer : %2.2f %2.2f %2.2f", m->m_pos.x, m->m_pos.y, m->m_pos.z);
        COM_message("pl pos error GNET_SRV_RecoverPlayer : %2.2f %2.2f %2.2f", m->m_pos.x, m->m_pos.y, m->m_pos.z);
    }
    GAM_NetSend(2, &g_107cfc08, sizeof(g_107cfc08), 1, 0);
    GAM_CliRecover(&g_107cfc08, 0);
    s_GAM_evRec ev;
    ev.m_0 = 0xcb;
    ev.m_4 = id;
    ev.m_8 = m->m_pos;
    g_1071d050.Call(&ev);
    return sizeof(g_107cfc08);
}

extern int g_10777f84;
extern int g_10777f88;
extern int g_10777f8c;
extern float g_10797de4;
extern char g_1077809c[];
struct s_GAM_repHdr { char m_map[0x20]; int m_20; int m_24; int m_28; float m_2c; };
struct s_GAM_repBuf {
    void Save(FILE *f)
    {
        fwrite(&m_4, 1, 4, f);
        fwrite(m_0, 1, m_4, f);
    }
    void Free()
    {
        if (m_0) {
            HeapFree(g_1077774c, 0, m_0);
            m_0 = 0;
        }
        m_4 = 0;
        m_8 = 0;
    }
    void *m_0;
    unsigned int m_4;
    int m_8;
    int m_c;
};
class c_GAM_replay {
public:
    void Players(FILE *f);                          // 0x1016add0
    void SaveDrops(FILE *f);                        // 0x1016afc0
    void Start(char *name);                         // 0x1016a7f0
    void SaveKeys(FILE *f)
    {
        fwrite(&m_68, 1, 4, f);
        if (m_68)
            fwrite(m_70, 1, m_68 * 20, f);
    }
    int m_0;
    int m_4;
    int _08;
    s_GAM_repBuf *m_c;
    s_GAM_repBuf *m_10;
    FILE *m_14;
    int _18[19];
    int m_64;
    unsigned int m_68;
    int m_6c;
    void *m_70;
};

// FUNCTION: GAME 0x1016a7f0
void c_GAM_replay::Start(char *name)
{
    char path[0x100];
    s_GAM_repHdr h;
    int v;
    if (m_10) {
        SaveKeys(m_14);
        m_10->Save(m_14);
        fclose(m_14);
        m_10->Free();
        if (m_10) {
            HeapFree(g_1077774c, 0, m_10);
            m_10 = 0;
        }
    }
    m_64 = 0;
    m_68 = 0;
    m_6c = 0;
    if (m_70) {
        HeapFree(g_1077774c, 0, m_70);
        m_70 = 0;
    }
    m_10 = (s_GAM_repBuf *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_repBuf));
    memset(m_10, 0, sizeof(s_GAM_repBuf));
    m_10->m_c = 1000000;
    sprintf(path, "replay\\%s.rep", name);
    SetFileAttributesA(path, 0x80);
    COM_CreateDirForFile(path);
    m_14 = fopen(path, "wb");
    v = 3;
    fwrite(&v, 1, 4, m_14);
    m_c->Save(m_14);
    Players(m_14);
    SaveDrops(m_14);
    strcpy(h.m_map, g_1077809c);
    h.m_2c = g_10797de4;
    h.m_20 = g_10777f84;
    h.m_24 = g_10777f88;
    h.m_28 = g_10777f8c;
    fwrite(&h, 1, sizeof(h), m_14);
    m_4 = 0;
}

struct s_GAM_quick { int m_0; int _04; int m_8; int _0c[2]; };
extern s_GAM_quick g_107969d8[7][7];
void GAM_SendChat(int kind, char *txt);             // 0x10163850
void GNET_SendComCo(int to, unsigned int a, unsigned int b, int c); // 0x10165410
struct s_GAM_chatKey {
    unsigned long m_key;
    char *m_team;
    char *m_all;
    int m_c;
    int m_10;
    int m_14;
    int m_18;
};
class c_GAM_chatKeys {
public:
    void Tick(int id, float dt);                    // 0x1014a8b0
    unsigned int m_num;
    s_GAM_chatKey m_keys[256];
    float m_wait;
};

// FUNCTION: GAME 0x1014a8b0
void c_GAM_chatKeys::Tick(int id, float dt)
{
    if (m_wait > 0.0f) {
        m_wait = m_wait - dt;
        return;
    }
    for (unsigned int i = 0; i < m_num; i++) {
        if (INP_GetKeyJustPressed(m_keys[i].m_key)) {
            if (m_keys[i].m_all) {
                GAM_SendChat(0, m_keys[i].m_all);
                m_wait = m_wait < 2.0f ? 2.0f : m_wait;
            }
            if (m_keys[i].m_team) {
                GAM_SendChat(1, m_keys[i].m_team);
                m_wait = m_wait < 2.0f ? 2.0f : m_wait;
            }
            if (m_keys[i].m_14 && g_107969d8[m_keys[i].m_14 - 1][m_keys[i].m_18 - 1].m_0) {
                GNET_SendComCo(id, m_keys[i].m_14 - 1, m_keys[i].m_18 - 1, 0);
                m_wait = m_wait < 2.0f ? 2.0f : m_wait;
            }
            if (m_keys[i].m_c && g_107969d8[m_keys[i].m_c - 1][m_keys[i].m_10 - 1].m_8) {
                GNET_SendComCo(id, m_keys[i].m_c - 1, m_keys[i].m_10 - 1, 1);
                m_wait = m_wait < 2.0f ? 2.0f : m_wait;
            }
        }
    }
}

struct s_GAM_trs { int m_0[7]; };
struct s_GAM_doPos { int _00[2]; float m_8; float m_c; s_GAM_trs m_10; s_GAM_trs m_2c; };
struct s_GAM_doPhy { int _00[3]; s_GAM_doPos *m_c; };
struct s_GAM_doExt { int _00[35]; s_GAM_doPhy *m_8c; c_COM_BURN_obj *m_90; };
struct s_GAM_ndo { int _00[28]; s_GAM_doExt *m_70; };
extern s_GAM_ndo **g_107cfc34;
extern unsigned int g_107cfc2c;
void GAM_WEAP_SetDamageDO(s_GAM_ndo *n, float v);   // 0x101cbde0

// FUNCTION: GAME 0x1015a4e0
unsigned int GAM_NdoStatus2(char *msg, int full, int skip)
{
    unsigned int n = *(unsigned int *)(msg + 1);
    unsigned long pos = 5;
    unsigned int i;
    if (!g_1020da78 && !skip) {
        for (i = 0; i < n; i++) {
            unsigned int id = *(unsigned int *)(msg + pos);
            pos += 4;
            if (full) {
                float f = *(float *)(msg + pos);
                pos += 4;
                GAM_WEAP_SetDamageDO(g_107cfc34[id], f);
            }
            if (id < g_107cfc2c && g_107cfc34[id]->m_70 && g_107cfc34[id]->m_70->m_8c) {
                s_GAM_doPos *p = g_107cfc34[id]->m_70->m_8c->m_c;
                s_GAM_trs *t = (s_GAM_trs *)(msg + pos);
                p->m_10 = *t;
                p->m_2c = *t;
                p->m_c = 1.0f;
                p->m_8 = 1.0f;
                pos += 0x1c;
                if (full) {
                    switch (msg[pos++]) {
                    case 3:
                        if (g_107cfc34[id]->m_70->m_90)
                            COM_BURNOBJ_Load(g_107cfc34[id]->m_70->m_90, msg, pos);
                        else
                            COM_message("NTM_SRV_NDO_STATUS2: burnobj failed");
                        break;
                    case 2:
                        if (g_107cfc34[id]->m_70->m_90)
                            g_107cfc34[id]->m_70->m_90->m_flags &= ~1;
                        break;
                    }
                }
            } else {
                pos += 0x1c;
                if (full)
                    pos++;
            }
        }
    } else {
        for (i = 0; i < n; i++) {
            pos += 4;
            if (full)
                pos += 4;
            pos += 0x1c;
            if (full)
                pos++;
        }
    }
    return pos;
}

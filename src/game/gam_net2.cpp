// Multiplayer: status dialog text, ban and map commands, server info file, player bit list, burn and HP messages.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <logs.h>

extern HWND g_10797dd0;

// FUNCTION: GAME 0x1013fe70
void GAM_SrvDlgText(int line, unsigned short *text)
{
    char buf[500];
    switch (line) {
    case 2:
        if (!SetDlgItemTextW(g_10797dd0, 0x4aa, text))
            SetDlgItemTextA(g_10797dd0, 0x4aa, UNI_UniToAnsi(text, buf, 500));
        break;
    case 1:
        if (!SetDlgItemTextW(g_10797dd0, 0x4a8, text))
            SetDlgItemTextA(g_10797dd0, 0x4a8, UNI_UniToAnsi(text, buf, 500));
        break;
    case 0:
        if (!SetDlgItemTextW(g_10797dd0, 0x4a7, text))
            SetDlgItemTextA(g_10797dd0, 0x4a7, UNI_UniToAnsi(text, buf, 500));
        break;
    }
}

struct s_GAM_admCmd {
    int _00;
    char *m_name;
    char *m_arg;
    unsigned int m_kind;
    int m_num;
};

class c_GAM_banList {
public:
    void Add(char *name, char *ip, int a, float secs, int b); // 0x10141940
};
extern c_GAM_banList g_107793a0;

int GAM_IsIp(char *ip);                             // 0x10144470
void GAM_AdmForward(int id, s_GAM_admCmd *c, int kind, int n); // 0x10142990
void GAM_SendText(int id, int kind, char *text);    // 0x10166550
void GAM_SendEvent(int id, int a, int b, int c, int d); // 0x10166440

// FUNCTION: GAME 0x101444f0
void GAM_CmdBan(s_GAM_admCmd *c, int local, int id)
{
    char buf[256];
    if (strlen(c->m_name) > 15) {
        CNS_AddTxtSysTime("Error: username too long");
        return;
    }
    if (!GAM_IsIp(c->m_arg)) {
        CNS_AddTxtSysTime("Error: no valid IP adress");
        return;
    }
    if (!local) {
        GAM_AdmForward(id, c, 3, 3);
        return;
    }
    g_107793a0.Add(c->m_name, c->m_arg, 0, c->m_kind * 3600.0f, 3);
    sprintf(buf, "BanList added: user: %s ip: %s hours: %d", c->m_name, c->m_arg, c->m_kind);
    if (id)
        GAM_SendText(id, 0x17, buf);
    else
        CNS_AddTxtSysTime(buf);
}

class c_GAM_mapList {
public:
    int Add(char *map, char *mode, int kind, int num); // 0x10102840
    char *Next();                                   // 0x10102d40
};
class c_GAM_msgBox {
public:
    void Post(int a, int b);                        // 0x10135c40
};
extern int g_10777f6c;
extern c_GAM_mapList *g_10777f80;
extern c_GAM_msgBox g_10777d28;

// FUNCTION: GAME 0x10145000
void GAM_CmdMap(s_GAM_admCmd *c, int local, int id)
{
    int kind, num;
    if (!local) {
        GAM_AdmForward(id, c, 4, 2);
        return;
    }
    if (g_10777f6c) {
        if (id)
            GAM_SendEvent(id, 0x1d, 0, 1, 0);
        else
            GAM_SendEvent(0, 0x1d, 0, 0, 1);
        return;
    }
    num = c->m_num;
    switch (c->m_kind) {
    case 2:
        kind = 4;
        break;
    case 1:
        kind = 2;
        break;
    case 0:
        kind = 1;
        num *= 60;
        break;
    }
    if (g_10777f80->Add(c->m_name, c->m_arg, kind, num)) {
        if (id)
            GAM_SendEvent(id, 0x19, 2, 1, 0);
        else
            GAM_SendEvent(0, 0x19, 2, 0, 1);
        return;
    }
    if (c->m_name == g_10777f80->Next()) {
        GAM_SendEvent(2, 0x19, 1, 1, 1);
        g_10777d28.Post(0, 0xff);
    } else
        GAM_SendEvent(2, 0x19, 0, 1, 1);
}

// GLOBAL: GAME 0x1077809c
extern char g_1077809c[];

class c_GAM_srvInfo {
public:
    int Save();                                     // 0x1014a470
    int Write(char *file);                          // 0x1014a190
};

// FUNCTION: GAME 0x1014a470
int c_GAM_srvInfo::Save()
{
    SYSTEMTIME t;
    char file[256];
    char msg[512];
    GetLocalTime(&t);
    sprintf(file, "dev\\srvinfo\\%s-%d-%02d-%02d_%02d-%02d-%02d.txt", g_1077809c, t.wYear, t.wMonth, t.wDay, t.wHour,
            t.wMinute, t.wSecond);
    COM_TXT_RemoveWrongCharsFromFilename(file);
    COM_CreateDirForFile(file);
    if (Write(file)) {
        sprintf(msg, "Server info saved : %s", file);
        CNS_AddTxt(msg);
        return 1;
    }
    return 0;
}

struct s_GAM_netObj2 {
    unsigned char _00[0x2d0];
    int *m_2d0;
};

class c_GAM_netPl {
public:
    void Tick(float dt, int i);                     // 0x10154700

    int m_id;
    int _04[3];
    int m_state;
    unsigned char _14[0x14];
    char m_name[0xcc];
    class c_GAM_body *m_body;       // +0xf4
    unsigned char _f8[0x1ce];
    short m_2c6;
    short m_2c8;
    short m_2ca;
    short m_2cc;
    unsigned char _2ce[10];
    int m_2d8;
    unsigned char _2dc[0x2aa0];
    int m_2d7c;
    int m_2d80;
    int m_2d84;
    int m_2d88;
};

class c_GAM_body {
public:
    void SetHp(int hp, int maxHp, int a, float t, int b); // 0x10188e70
    void SetPart(int part, int v, int a);           // 0x101893a0

    unsigned char _00[0x2d0];
    int *m_2d0;
};

extern c_GAM_netPl *g_107ae9c8[64];

int GAM_PutBits(void *buf, unsigned int *ofs, void *val, int bits); // 0x1014b160
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
struct s_GAM_bitBuf {
    unsigned char m[4];
};
extern s_GAM_bitBuf g_107c104c;

// FUNCTION: GAME 0x10150620
void GAM_SendPlayerIds(int id)
{
    unsigned int ofs = 0;
    int v = 0x41;
    GAM_PutBits(&g_107c104c, &ofs, &v, 8);
    for (unsigned int i = 0; i < 64; i++) {
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id && g_107ae9c8[i]->m_id != id) {
            v = g_107ae9c8[i]->m_id;
            GAM_PutBits(&g_107c104c, &ofs, &v, 13);
        }
    }
    v = 0;
    GAM_PutBits(&g_107c104c, &ofs, &v, 13);
    GAM_NetSend(id, &g_107c104c, (ofs & 7) ? (ofs >> 3) + 1 : ofs >> 3, 1, 0);
}

// GLOBAL: GAME 0x108009a0
float g_108009a0;
void GAM_SendStats();                               // 0x10155a60

// FUNCTION: GAME 0x10155bc0
void GAM_NetPlayersTick(float dt)
{
    unsigned int i;
    for (i = 0; i < 64; i++) {
        c_GAM_netPl *p = g_107ae9c8[i];
        if (p) {
            p->m_2c8 = (short)g_107ae9c8[i]->m_2d80;
            p->m_2ca = (short)g_107ae9c8[i]->m_2d84;
            p->m_2c6 = (short)g_107ae9c8[i]->m_2d7c;
            p->m_2cc = (short)g_107ae9c8[i]->m_2d88;
            if (g_107ae9c8[i]->m_body)
                p->m_2d8 = g_107ae9c8[i]->m_body->m_2d0[2];
        }
    }
    g_108009a0 += dt;
    if (g_108009a0 > 0.15f) {
        GAM_SendStats();
        g_108009a0 = 0.15f;
    }
    for (i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_state == 4)
            g_107ae9c8[i]->Tick(dt, i);
}

static inline c_GAM_netPl *GAM_FindPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

#pragma pack(push, 1)
struct s_GAM_hpPart {
    int m_part;
    int m_val;
};
struct s_GAM_msgHp {
    unsigned char m_type;
    int m_hp;
    int m_max;
    unsigned int m_num;
    s_GAM_hpPart m_parts[1];
};
struct s_GAM_pv3 {
    float x, y, z;
};
struct s_GAM_msgSnd {
    unsigned char m_type;
    s_GAM_pv3 m_pos;
    int m_kind;
    int m_a;
    int m_b;
};
#pragma pack(pop)

// FUNCTION: GAME 0x101574d0
int GAM_NetUpdateHp(int id, s_GAM_msgHp *m, int skip)
{
    int size = m->m_num * 8 + 13;
    if (!skip) {
        c_GAM_netPl *p = GAM_FindPl(id);
        if (!p) {
            LG(2, "GNET_CLN_UpdateHP 001");
            return size;
        }
        c_GAM_body *b = p->m_body;
        if (!b) {
            LG(2, "GNET_CLN_UpdateHP 002");
            return size;
        }
        b->SetHp(m->m_hp, m->m_max, 0, -1.0f, 0);
        s_GAM_hpPart *q = m->m_parts;
        for (unsigned int i = 0; i < m->m_num; i++)
            b->SetPart(q[i].m_part, q[i].m_val, 0);
    }
    return size;
}

struct s_GAM_burnNode {
    unsigned char _00[0x90];
    c_COM_BURN_obj *m_burn;
};
struct s_GAM_dynObj {
    unsigned char _00[0x70];
    s_GAM_burnNode *m_node;
};
extern unsigned int g_107cfc2c;
extern s_GAM_dynObj **g_107cfc34;

// FUNCTION: GAME 0x10161240
int GAM_NetBurn(unsigned char *m, int apply)
{
    unsigned int size = *(unsigned short *)(m + 1);
    unsigned int pos = 3;
    if (apply) {
        while (pos < size) {
            unsigned int id = *(unsigned short *)(m + pos);
            pos += 2;
            c_COM_BURN_obj *o;
            if (id < g_107cfc2c && g_107cfc34[id]->m_node)
                o = g_107cfc34[id]->m_node->m_burn;
            else
                o = 0;
            unsigned long a, b;
            for (a = m[pos++]; a < 0xff; a = m[pos++])
                for (b = m[pos++]; b < 0xff; b = m[pos++])
                    if (o)
                        COM_BURNOBJ_NET_Burn(o, a, b);
        }
    }
    return size;
}

extern unsigned int g_1079e0ac;
// GLOBAL: GAME 0x107aef00
s_GAM_msgSnd g_107aef00[1];
extern s_GAM_msgSnd g_1079ca90;
void GAM_SndExplode(s_GAM_pv3 *pos, int id, float r0, float r1, int a, int b); // 0x101ce9c0

// FUNCTION: GAME 0x10161c60
void GAM_FlushSounds()
{
    for (unsigned int i = 0; i < g_1079e0ac; i++) {
        s_GAM_msgSnd *s = &g_107aef00[i];
        switch (s->m_kind) {
        case 3:
            GAM_SndExplode(&s->m_pos, 0xc6, 10.0f, 1000.0f, s->m_a, s->m_b);
            break;
        case 2:
            GAM_SndExplode(&s->m_pos, 0xc7, 6.0f, 200.0f, s->m_a, s->m_b);
            break;
        case 1:
            GAM_SndExplode(&s->m_pos, 0xc7, 7.0f, 150.0f, s->m_a, s->m_b);
            break;
        }
        g_1079ca90.m_type = 0x47;
        g_1079ca90.m_pos = s->m_pos;
        g_1079ca90.m_kind = s->m_kind;
        g_1079ca90.m_a = s->m_a;
        g_1079ca90.m_b = s->m_b;
        for (unsigned int j = 0; j < 64; j++)
            if (g_107ae9c8[j] && g_107ae9c8[j]->m_state == 4)
                GAM_NetSend(g_107ae9c8[j]->m_id, &g_1079ca90, sizeof(g_1079ca90), 1, 0);
    }
    g_1079e0ac = 0;
}

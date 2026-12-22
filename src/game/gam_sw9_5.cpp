// Multiplayer: class selection, kill message, client send, spectator start, download check, use check.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 { public: float x, y, z; };
struct I3D_CameraProp { c_Vector3 m_pos; int _0c[4]; float m_1c; };
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);
__declspec(dllimport) unsigned int NET_SendMessageToServer(void *net, unsigned long id, void *buf, unsigned long len, unsigned long rel);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *s, unsigned short *d);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long fl);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *d, unsigned long n);
__declspec(dllimport) int CRPT_GetHash(unsigned char *d, unsigned long n, unsigned long *h);
__declspec(dllimport) I3D_CameraProp *REN_Get_REN_camera();

extern HANDLE g_1077774c;
extern void *g_1020da84;

class c_GAM_netConn {
public:
    unsigned int Send(void *data, unsigned long len, unsigned char flags, int d); // 0x1016dfc0
};
class c_GAM_link {
public:
    void Init(void *net, int id, int a);            // 0x10164c20
    c_GAM_netConn *m_conn;
    int _04[21];
    char m_58;
};
struct s_GAM_mpPl {
    int m_id;
    int _04;
    int m_8;
    int _0c[2];
    int m_team;                     // +0x14
    int _18[2];
    unsigned int m_20;
    int _24[41];
    int m_c8;
    int _cc[16];
    int m_10c;
    int _110[87];
    unsigned int m_26c;
    int m_270;
    int _274[0xac1];
    int m_2d78;
    int m_2d7c;
    int m_2d80;
    int m_2d84;
    int m_2d88;
    int _2d8c[0x77];
    int m_2f68;
    int m_2f6c;
    int _2f70[4];
    int m_2f80;
    float m_2f84;
    int _2f88;
    c_GAM_link m_link;              // +0x2f8c
};
extern s_GAM_mpPl *g_107ae9c8[64];
inline s_GAM_mpPl *GAM_MpPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}
#pragma pack(push, 1)
struct s_GAM_msg10b { char m_type; char m_1; int m_2; int m_6; };
struct s_GAM_msg9 { char m_type; int m_1; int m_5; };
struct s_GAM_msgDl { char m_type; char m_1; char m_2; char m_num; int m_len[64]; };
#pragma pack(pop)
extern s_GAM_msg10b g_107ad7e0;
extern s_GAM_msg9 g_107c0c10;
extern s_GAM_msgDl g_107c104c;
extern unsigned int g_107792a8[40];
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
void GAM_CliMsg(void *buf, int a, int b);           // 0x101665c0

inline void GAM_SendSet(int id, char what, int val)
{
    g_107ad7e0.m_type = 0x57;
    g_107ad7e0.m_1 = what;
    g_107ad7e0.m_2 = id;
    g_107ad7e0.m_6 = val;
    GAM_NetSend(2, &g_107ad7e0, sizeof(g_107ad7e0), 1, 0);
    GAM_CliMsg(&g_107ad7e0, 1, 0);
}

inline unsigned int GAM_CountCls(int cls)
{
    unsigned int n = 0;
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && (g_107ae9c8[i]->m_2f68 == cls || g_107ae9c8[i]->m_2f6c == cls))
            n++;
    return n;
}

// FUNCTION: GAME 0x10165650
int GAM_SetClass(s_GAM_mpPl *p, int team, int cls, int slot)
{
    if (p->m_20 < 5 || p->m_20 > 6)
        return 0;
    int a = p->m_2f68;
    int b = p->m_2f6c;
    p->m_2f68 = 0;
    p->m_2f6c = 0;
    unsigned int n = GAM_CountCls(cls);
    p->m_2f68 = a;
    p->m_2f6c = b;
    if (n >= g_107792a8[cls])
        return 0;
    g_107ad7e0.m_type = 0x20;
    g_107ad7e0.m_2 = p->m_id;
    g_107ad7e0.m_6 = cls;
    g_107ad7e0.m_1 = team != p->m_team;
    GAM_NetSend(2, &g_107ad7e0, sizeof(g_107ad7e0), 1, 0);
    if (team != p->m_team) {
        GAM_SendSet(p->m_id, 0x25, (team << 16) + slot);
        g_107c0c10.m_type = 0x45;
        g_107c0c10.m_1 = team;
        g_107c0c10.m_5 = cls;
        GAM_NetSend(p->m_id, &g_107c0c10, sizeof(g_107c0c10), 1, 0);
    } else {
        p->m_2f6c = cls;
        GAM_SendSet(p->m_id, 0x26, 0);
    }
    return 1;
}

struct s_GAM_evKill { int m_0; int m_4; int m_8; int m_c; int _10[6]; };
class c_GAM_cb {
public:
    void Call(s_GAM_evKill *e);                     // 0x10112070
};
extern c_GAM_cb g_1071d050;
struct s_GAM_scrMsg { int m_0; s_GAM_mpPl *m_4; s_GAM_mpPl *m_8; int _0c; int m_10; int _14; };
class c_GNET_script {
public:
    void KillInfo(s_GAM_mpPl *a, s_GAM_mpPl *b)
    {
        s_GAM_scrMsg m;
        if (!m_h)
            return;
        m.m_0 = 7;
        m.m_4 = a;
        m.m_8 = b;
        m.m_10 = 0;
        COM_EXCP_SetProc(0, 0x63d6d4);
        COM_EXCP_SetProc(7, 0x63d6d4);
        void *r = SCR_ExecScript(m_h, &m);
        COM_EXCP_SetProc(0, 0x63d6d5);
        COM_EXCP_SetProc(7, 0x63d6d5);
        if (!r)
            COM_message("c_GNET_script::KillInfo : %s", SCR_GetExecError(m_h));
    }
    int m_h;
};
extern c_GNET_script g_107bdcd4;
extern int g_107cfc58;

inline void GAM_AddFrag(int who, int by)
{
    s_GAM_mpPl *v = 0;
    if (who) {
        v = GAM_MpPl(who);
        if (v) {
            v->m_2d84++;
            if (who == by) {
                v->m_2d7c--;
                v->m_2d78 = 0;
            }
        }
    }
    if (by && by != who && v) {
        s_GAM_mpPl *k = GAM_MpPl(by);
        if (k) {
            if (g_107cfc58 && k->m_team == v->m_team)
                k->m_2d7c--;
            else {
                k->m_2d80++;
                k->m_2d7c++;
            }
            k->m_2d78 = 0;
        }
    }
}

// STUB: GAME 0x10162460 zero kept in ebx from the start
void GAM_SrvKill(int who, int by, int how)
{
    s_GAM_mpPl *q = GAM_MpPl(by);
    s_GAM_mpPl *p = GAM_MpPl(who);
    g_107bdcd4.KillInfo(p, q);
    GAM_AddFrag(who, by);
    g_107ad7e0.m_type = 0x50;
    g_107ad7e0.m_1 = how;
    g_107ad7e0.m_2 = who;
    g_107ad7e0.m_6 = by;
    GAM_NetSend(2, &g_107ad7e0, sizeof(g_107ad7e0), 1, 0);
    s_GAM_evKill ev;
    ev.m_0 = 0xcc;
    ev.m_4 = who;
    ev.m_8 = by;
    ev.m_c = how;
    g_1071d050.Call(&ev);
}

extern int g_1079e1f4[0x100];
extern int g_1079e17c;
extern int g_1079e180;
extern int g_107c0f4c;
extern c_GAM_netConn *g_107c0f54;
extern unsigned int g_107ae998;
inline void GNET_SRV_MsgTest(unsigned int type)
{
    if (type >= 0x100)
        COM_message("GNET_SRV_MsgTest: out of range");
    else
        g_1079e1f4[type]++;
}

inline void GNET_SendMode(char type, int &rel, float &d, int &fl)
{
    switch ((unsigned char)type) {
    case 0x3: case 0x4: case 0x5: case 0x6: case 0x9: case 0xa: case 0xb: case 0xc:
    case 0xd: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x19: case 0x1a:
    case 0x1b: case 0x1c: case 0x1e: case 0x1f: case 0x20: case 0x21: case 0x22: case 0x23:
    case 0x24: case 0x25: case 0x26: case 0x2a: case 0x32: case 0x33: case 0x35: case 0x36:
    case 0x37: case 0x38: case 0x39: case 0x3a: case 0x3b: case 0x46: case 0x47: case 0x4b:
    case 0x4c: case 0x4d: case 0x50: case 0x5a: case 0x5b:
        rel = 1;
        d = 0;
        fl = 2;
        break;
    default:
        if (rel)
            fl = 2;
        else
            fl = 0;
        break;
    }
}

// STUB: GAME 0x1014b640 delivery flag kept in a register instead of the argument slot
void GAM_CliSend(int id, char *buf, int len, int rel, float d)
{
    int fl;
    if (!g_1020da84)
        return;
    GNET_SRV_MsgTest((unsigned char)*buf);
    g_1079e17c += len;
    g_1079e180++;
    GNET_SendMode(*buf, rel, d, fl);
    s_GAM_mpPl *p = GAM_MpPl(id);
    if (p) {
        p->m_link.m_conn->Send(buf, len, fl, (int)(d * 1000.0f));
        return;
    }
    if (g_107c0f4c == id && g_107c0f54) {
        g_107c0f54->Send(buf, len, fl, (int)(d * 1000.0f));
        return;
    }

    g_107ae998 = NET_SendMessageToServer(g_1020da84, id, (void *)(rel != 0), (unsigned long)buf, len);
    if (g_107ae998 && g_107ae998 != 0x10b && g_107ae998 != 10)
        LG(1, "GNET_SendMessageToServer 001");
}

struct s_GAM_plPar {
    int m_0;
    int m_4;
    int _08[4];
    char *m_18;
    unsigned short *m_1c;
    char *m_20;
    char *m_24;
    int _28[39];
};
struct s_GAM_lnk { s_GAM_lnk *m_next; };
class c_GAM_joinMenu {
public:
    void Open(int force);                           // 0x1013cd20
};
class c_GAM_ae320 {
public:
    void Start();                                   // 0x10146f90
};
extern s_GAM_lnk *g_107bdcc8;
extern s_GAM_lnk *g_107bdccc;
extern c_GAM_joinMenu g_107965d8;
extern c_GAM_ae320 g_107ae320;
extern int g_107aecc0;
extern int g_107c0f58;
extern char g_1021e8fc[];
char *GAM_10102360();                               // 0x10102360
s_GAM_mpPl *GAM_PL_Create(s_GAM_plPar *p, int a);   // 0x1014d2e0

// FUNCTION: GAME 0x10169f90
int GAM_ReplayBegin(char spect)
{
    s_GAM_plPar par;
    char name[0x100];
    unsigned short nameW[0x100];
    s_GAM_mpPl *p;
    if (spect) {
        while (g_107bdcc8) {
            s_GAM_lnk *c = g_107bdcc8;
            s_GAM_lnk *n = c->m_next;
            if (c)
                HeapFree(g_1077774c, 0, c);
            g_107bdcc8 = n;
        }
        g_107bdccc = 0;
        memset(&par, 0, sizeof(par));
        par.m_0 = 0x13;
        par.m_4 = 1;
        sprintf(name, "Spectator(%s)", GAM_10102360());
        par.m_18 = name;
        par.m_1c = UNI_AnsiToUni(name, nameW);
        par.m_20 = g_1021e8fc;
        par.m_24 = g_1021e8fc;
        if (g_107aecc0 == 2)
            p = GAM_PL_Create(&par, 1);
        else
            p = GAM_PL_Create(&par, 0);
        p->m_8 = 1;
        memset(&p->m_2d7c, 0, 16);
        p->m_26c |= 4;
        p->m_270 = 0;
        p->m_link.Init(g_1020da84, p->m_id, 0);
        p->m_20 = 5;
        p->m_10c = 0;
        p->m_2f80 = 0;
        p->m_2f84 = 0.5f;
        p->m_c8 = -1;
        p->m_link.m_58 = 1;
        g_107c0f58 = 10;
        g_107ae320.Start();
        return 2;
    }
    g_107c0f58 = 5;
    g_107965d8.Open(1);
    return 2;
}

class c_GAM_download {
public:
    int RecvHashes(char *buf, int skip);            // 0x1016c960
    int _00[2];
    int m_8;
    int m_c;
    int m_10;
    int _14[7];
    char **m_30;
    int _34[2];
    unsigned int *m_3c;
    unsigned int m_40;
    int _44[2];
    unsigned int m_4c;
};
inline int GAM_SameHash(char *a, char *b)
{
    for (unsigned int i = 0; i < 20; i++)
        if (a[i] != b[i])
            return 0;
    return 1;
}

// FUNCTION: GAME 0x1016c960
int c_GAM_download::RecvHashes(char *buf, int skip)
{
    unsigned int i;
    int pos = 3;
    if (skip) {
        for (i = 0; i < m_40; i++) {
            int n = *(int *)(buf + pos);
            pos += 4;
            if (n)
                pos += 20;
        }
        return pos;
    }
    m_3c = (unsigned int *)HeapAlloc(g_1077774c, 0, m_40 * 4);
    for (i = 0; i < m_40; i++) {
        unsigned int size = *(unsigned int *)(buf + pos);
        pos += 4;
        if (size) {
            void *f = BF_FileOpen(m_30[i], 0);
            if (size > (unsigned int)BF_FileSize(f))
                size = 0;
            else {
                char hash[20];
                unsigned char *d = (unsigned char *)HeapAlloc(g_1077774c, 0, size);
                BF_FileRead(f, d, size);
                if (!CRPT_GetHash(d, size, (unsigned long *)hash) || !GAM_SameHash(hash, buf + pos))
                    size = 0;
                if (d)
                    HeapFree(g_1077774c, 0, d);
            }
            BF_FileClose(f);
            pos += 20;
        }
        m_3c[i] = size;
    }
    g_107c104c.m_type = (char)0x80;
    g_107c104c.m_1 = 5;
    g_107c104c.m_2 = m_8;
    g_107c104c.m_num = m_40;
    for (i = 0; i < m_40; i++)
        g_107c104c.m_len[i] = m_3c[i];
    GAM_NetSend(m_c, &g_107c104c, m_40 * 4 + 4, 1, 0);
    m_10 = 2;
    m_4c = m_3c[0];
    return pos;
}

class c_GAM_node {
public:
    void SetPos(c_Vector3 p)
    {
        *m_5c = p;
        m_64 |= 4;
    }
    int _00[23];
    c_Vector3 *m_5c;
    int _60;
    unsigned int m_64;
};
struct s_GAM_useObj { int _00; c_GAM_node *m_4; };
struct s_GAM_2d0 { int _00[2]; float m_8; };
extern unsigned int g_10210f58[3][2];
class c_GAM_plP {
public:
    int CheckLod(s_GAM_useObj **out);               // 0x10179550
    int _00[5];
    int m_14;
    int _18[46];
    c_Vector3 m_d0;
    c_Vector3 m_dc;
    int _e8[122];
    s_GAM_2d0 *m_2d0;
    int _2d4[21];
    float m_328;
    int _32c[17];
    s_GAM_useObj *m_370[2];
};
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

// FUNCTION: GAME 0x10179550
int c_GAM_plP::CheckLod(s_GAM_useObj **out)
{
    unsigned int k;
    *out = 0;
    if (m_14)
        return 1;
    if (m_328 == 2.0f)
        k = 2;
    else {
        if (m_328 >= 1.0f)
            k = 1;
        else
            k = 0;
        if (!m_370[k])
            return 1;
    }
    float d = V_Dist(REN_Get_REN_camera()->m_pos, m_d0) * REN_Get_REN_camera()->m_1c;
    int run = m_dc.x * m_dc.x + m_dc.y * m_dc.y + m_dc.z * m_dc.z > 1.0f ? 1 : 0;
    if (d < g_10210f58[k][run])
        return 1;
    if (k < 2 && m_2d0->m_8 > 0.0f) {
        *out = m_370[k];
        m_370[k]->m_4->SetPos(m_d0);
        return 1;
    }
    return 0;
}

// Client side of the network game: connection states and all messages that come from the server.
#include <windows.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct I3D_CameraProp;
class c_PHS_do;
struct s_NSP_ClientInit {
    int m_id;                               // +0x0
    int m_4;                                // +0x4
    int m_8;                                // +0x8
    void *m_proc;                           // +0xc
    int m_10;                               // +0x10
    int m_14;                               // +0x14
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *s, unsigned short *d);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long cp);
__declspec(dllimport) void CNS_AddTxtSysTime(char *s);
__declspec(dllimport) unsigned long BF_LoadBF(char *name, unsigned long f);
__declspec(dllimport) unsigned long NSP_Client_Close();
__declspec(dllimport) unsigned long NSP_Client_Init(s_NSP_ClientInit *c);
__declspec(dllimport) unsigned long NSP_Client_PutMessage(void *m, unsigned long *len);
__declspec(dllimport) unsigned int NET_ReadMessages(void *srv, void **type, void **from, void *buf, unsigned long *len);
__declspec(dllimport) unsigned int NET_DisconnectPlayer(void *srv, void *id);
__declspec(dllimport) unsigned int NET_SendMessageToServer(void *srv, void *id, unsigned long rel, void *buf, unsigned long len);
__declspec(dllimport) void COM_LDR_Reinit(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_LDR_UpdAlpha(unsigned long a);
__declspec(dllimport) void COM_LDR_UpdPerc(float f);
__declspec(dllimport) void COM_LDR_UpdTxt(char *s);
__declspec(dllimport) void COM_LDR_IncRefCount();
__declspec(dllimport) void COM_LDR_DecRefCount();
__declspec(dllimport) void COM_LDR_DoRender(int a);

extern HANDLE g_1077774c;
#define GAM_FREE(p) HeapFree(g_1077774c, 0, (p))

#pragma pack(push, 1)
struct s_GAM_msgPing { char m_0; int m_1; };
struct s_GAM_msgKick { char m_0; unsigned short m_1; };
struct s_GAM_msg3 { unsigned char m_0, m_1, m_2; };
struct s_GAM_msgAuth { unsigned char m_type; int m_1; int m_flags; int m_9; int m_d; };
struct s_GAM_netShot { unsigned char m_0[0x40]; };
struct s_GAM_msgHp;
struct s_GAM_msgRecov;
struct s_GAM_killMsg;
struct s_GAM_msgPick;
struct s_GAM_2a8e;
#pragma pack(pop)

struct s_GAM_wslot { int _0[2]; int m_8; int m_c; };
struct c_GAM_weapon {
    void *NetShot(s_GAM_netShot *m);                // 0x101c9ef0
};
class c_GAM_mwp;
class c_GAM_player {
public:
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
    void LeaveAny();                                // 0x1017cb00
    c_GAM_weapon *EnsureWeapon();                   // 0x1018d510
    void CurWeapon_101c98c0();                      // 0x10180b80
    void Resupply(int full, int extra);             // 0x10187fe0
    void SetHp(int hp, int maxHp, int a, float t, int b); // 0x10188e70
    void Set_d0(c_Vector3 v);                       // 0x1018b980
    void Set_fc(float v);                           // 0x1018ba10
    void EnterVeh(c_GAM_mwp *m);                    // 0x1017d550
    void SetAction(int type, int net);              // 0x1017f6b0
    void Clear6c0(int unused);                      // 0x101782e0
    void PICK_Do(int id);                           // 0x101782f0
    void PICK_DoAmmo(int id);                       // 0x10178c30

    int m_0;                                // +0x0
    int _4[4];
    int m_14;                               // +0x14
    int _18[0x3d];
    int *m_10c;                             // +0x10c
    int _110[0x70];
    s_GAM_wslot *m_2d0;                     // +0x2d0
    int _2d4[0x1f9];
    float m_ab8;                            // +0xab8
    int _abc[0x1f];
    float m_b38;                            // +0xb38
};
class c_GAM_pinger {
public:
    int OnMsg(unsigned char *p);                    // 0x1016e040
};
class c_GAM_dummyConn {
public:
    ~c_GAM_dummyConn();                             // 0x1016de20
    void Func_1016e190();                           // 0x1016e190
    int m_0;
};
// Player of the network game.
struct c_GAM_netPl {
    void Reset();                                   // 0x10157690
    void SendCreateMessage();                       // 0x101592c0
    void Tick(float dt);                            // 0x10159ad0

    int m_id;                               // +0x0
    int m_req;                              // +0x4, handle of the running join request
    int m_8;                                // +0x8
    unsigned char m_c;                      // +0xc
    unsigned char _d[3];
    unsigned int m_10;                      // +0x10, 1 local, 2 bot, 3 and 4 remote
    int _14[3];
    unsigned int m_20;                      // +0x20, state: 3 wait for recover, 5 alive, 6 dead
    int m_24;                               // +0x24
    char m_name[0x20];                      // +0x28
    unsigned short m_nameW[0x56];           // +0x48
    c_GAM_player *m_ply;                    // +0xf4
    int _f8[3];
    float m_104;                            // +0x104, time until recover
    int _108[6];
    int m_120[0x28];                        // +0x120
    int m_1c0[0x28];                        // +0x1c0
    int m_260;                              // +0x260
    int _264[0x742];
    int m_1f6c[0x384];
    int m_2d7c, m_2d80, m_2d84, m_2d88;     // +0x2d7c
    int _2d8c[0x78];
    int m_2f6c;                             // +0x2f6c
    int _2f70[4];
    int m_2f80;                             // +0x2f80, ping
    int _2f84[2];
    c_GAM_pinger *m_ping;                   // +0x2f8c
};
struct s_GAM_cf730 {
    void Activate(int v);                           // 0x101cf700
    void Clear();                                   // 0x101cf730
};
class c_GAM_mwp : public s_GAM_cf730 {
public:
    unsigned char _0[0xc8];
    unsigned short m_c8;                    // +0xc8
    unsigned char _ca[2];
    float m_cc;                             // +0xcc
};

struct s_GAM_plPair { char *m_0; char *m_4; };
struct s_GAM_plPar {
    int m_0;
    int m_4;
    int m_8, m_c, m_10;
    int m_14;
    char *m_18;                             // name
    unsigned short *m_1c;                   // wide name
    char *m_20;
    int m_24;
    int m_28;
    int m_2c[20];
    unsigned int m_7c;                      // number of pairs
    s_GAM_plPair *m_80;
    int _84[16];
};
struct s_GAM_clsTab { int m_id; unsigned int m_num; int m_cls[20]; };
struct s_GAM_profile { int m_0; char *m_name; int m_8; };
struct s_GAM_netcfg {
    unsigned char _00[0x20];
    int m_20;
    int m_24;
    unsigned char _28[0x10];
};

// Message queue: messages that are handled later.
struct s_GAM_qItem {
    s_GAM_qItem *m_next;
    float m_time;
    int m_type;
    int m_from;
    unsigned int m_len;
    unsigned char m_data[4];
};
class c_GAM_queue {
public:
    int Pop(void *out, unsigned long *len, int *a, int *b); // 0x1016a120
    void Push(int type, int from, unsigned int delay, void *data, unsigned int len)
    {
        s_GAM_qItem *q = (s_GAM_qItem *)HeapAlloc(g_1077774c, 0, len + 0x18);
        q->m_type = type;
        q->m_time = delay + m_time;
        q->m_from = from;
        q->m_len = len;
        q->m_next = 0;
        memcpy(q->m_data, data, len);
        if (!m_first)
            m_first = q;
        else
            m_last->m_next = q;
        m_last = q;
    }

    s_GAM_qItem *m_first;
    s_GAM_qItem *m_last;
    float m_time;
};

// Buffer of recorded messages: time, type, from, length, data.
class c_GAM_pktBuf {
public:
    void Put(const void *data, unsigned int len, int type, int from, int t); // 0x1016a1c0
    void Free()
    {
        if (m_buf) {
            GAM_FREE(m_buf);
            m_buf = 0;
        }
        m_used = 0;
        m_cap = 0;
    }
    void SetBegin(unsigned int pos)
    {
        if (pos > m_used) {
            COM_message("c_GNET_repbuf::SetBegin(%d) failed (%d)", pos, m_used);
            return;
        }
        unsigned int n = m_used - pos;
        char *t = (char *)HeapAlloc(g_1077774c, 0, n);
        memcpy(t, m_buf + pos, n);
        memcpy(m_buf, t, n);
        m_used = n;
        if (t)
            GAM_FREE(t);
    }
    // Start of the last message of type 4; 9 when there is none, as in the original
    unsigned int FindLast()
    {
        unsigned int last = 9;
        unsigned int i = 0;
        if (m_used) {
            do {
                if (m_buf[i + 0x10] == 4)
                    last = i;
                i += 0xc;
                unsigned int n = *(unsigned int *)(m_buf + i);
                i = i + n + 4;
            } while (i != m_used);
        }
        return last;
    }

    char *m_buf;
    unsigned int m_used;
    unsigned int m_cap;
    int m_grow;
};
class c_GNET_replay {
public:
    int IsMsgForMain(char *msg, int type);          // 0x1016a400
    int IsMsgForSave(char *m, int type);            // 0x1016a4f0
    int Read(void *dst, unsigned long *len, int *type, int *from); // 0x1016b1c0
    void CloseSave()
    {
        if (m_save) {
            FILE *f = m_file;
            fwrite(&m_68, 1, 4, f);
            if (m_68)
                fwrite(m_70, 1, m_68 * 20, f);
            f = m_file;
            c_GAM_pktBuf *b = m_save;
            fwrite(&b->m_used, 1, 4, f);
            fwrite(b->m_buf, 1, b->m_used, f);
            fclose(m_file);
            m_save->Free();
            if (m_save) {
                GAM_FREE(m_save);
                m_save = 0;
            }
        }
    }
    void CutMain()
    {
        if (m_main) {
            unsigned int pos = m_main->FindLast();
            if (pos)
                m_main->SetBegin(pos);
        }
    }
    void Record(unsigned char *p, unsigned int len, int type, int from)
    {
        if (m_main && IsMsgForMain((char *)p, type))
            m_main->Put(p, len, type, from, 0);
        if (m_save && IsMsgForSave((char *)p, type))
            m_save->Put(p, len, type, from, m_4);
    }

    int m_0;                                // +0x0, 2 while a replay is played
    int m_4;
    int _08;
    c_GAM_pktBuf *m_main;                   // +0xc
    c_GAM_pktBuf *m_save;                   // +0x10
    FILE *m_file;                           // +0x14
    int _18[20];
    unsigned int m_68;                      // +0x68
    int m_6c;
    void *m_70;                             // +0x70, camera keys of 20 bytes
};

extern unsigned char g_1079ca84[3];
int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800

class c_GAM_download {
public:
    void Reset();                                   // 0x1016c090
    int Read(int a, unsigned char *m, int c);       // 0x1016c2d0
    int Data(unsigned char *m);                     // 0x1016cd40
    void SetLens(unsigned int n, unsigned int *src); // 0x1016cc90
    void Cancel()
    {
        if (m_0) {
            g_1079ca84[0] = 0x80;
            g_1079ca84[1] = 3;
            g_1079ca84[2] = m_idx;
            GAM_1014b800(m_who, g_1079ca84, 3, 1, 0);
        }
        m_state = 5;
    }

    int m_0;
    int m_4;
    unsigned char m_idx;                    // +0x8
    char _09[3];
    int m_who;                              // +0xc
    int m_state;                            // +0x10
    int _14[0x1c];
};
struct s_GAM_dlList {
    int _0[3];
    c_GAM_download *m_cur;                  // +0xc
    int _10[0x84];
};

class c_GAM_hradba {
public:
    int InitVer(unsigned long ver);                 // 0x101118a0
    void Call(void *e);                             // 0x10112070
    int m_0;
};
struct s_GAM_evHrad { int m_type; int m_from; int m_len; unsigned char *m_data; };
class c_GAM_chk {
public:
    void Answer(int to, int a, int b);              // 0x100d3960
    int m_0;
};
class c_GAM_misEnd {
public:
    void SetErr(char *a, unsigned short *b);        // 0x10135ce0
    void Tick2();                                   // 0x10135d00
    int m_0;
};
class c_GAM_joinMenu {
public:
    void Open(int force);                           // 0x1013cd20
    void Join(int force);                           // 0x1013cf00
    void Start(int v);                              // 0x1013d9e0
    int m_0;
};
class c_GAM_chatOut {
public:
    void Print(int id, char *name, char *text, int kind, int sys); // 0x1013e510
    int m_0;
};
class c_GAM_797de0 {
public:
    int Func_1013efe0(unsigned char *msg, int b);   // 0x1013efe0
    int m_0;
};
class c_GAM_voting {
public:
    int Read(unsigned char *m, int silent);         // 0x1013f500
    void Set20(int a, int b, int c);                // 0x1013f620
    int m_0;
};
class c_GAM_srvInfo {
public:
    int Read(char *m);                              // 0x1014a080
    int Save();                                     // 0x1014a470
    int m_0;
};
class c_GAM_idset {
public:
    int Remove(int v);                              // 0x1014ada0
    void Replace(int v, int w);                     // 0x1014ade0
    int Has(int v);                                 // 0x1014ae10
    int m_0;
};
class c_GAM_sndList {
public:
    void Add(int a, c_Vector3 *pos, float f);       // 0x100d0530
    int m_0;
};
struct s_GAM_glowEnt {
    int m_0;
    int m_4;
    int _8[0x62];
    int m_190;                              // +0x190
};
struct s_GAM_bodyEnt { unsigned char _0[0x8c]; c_PHS_do *m_8c; };
struct s_GAM_objEnt { unsigned char _0[0x70]; s_GAM_bodyEnt *m_70; };

void GAM_10003180(const char *s, ...);              // 0x10003180
void GAM_LoadTexDBs();                              // 0x10036f10
int GAM_NetObjRemove(int id, unsigned char defer, void *obj); // 0x100cc760
void GAM_GlowPurge();                               // 0x100cc8d0
int GAM_100cd1b0(unsigned char *m, int skip);       // 0x100cd1b0
s_GAM_glowEnt *GAM_GlowFind(int id);                // 0x100cd590
int GAM_LoadStatics(char *buf, int skip);           // 0x100cf820
void GAM_100d1f60();                                // 0x100d1f60
int GAM_MMInit();                                   // 0x10101f50
void GAM_MMExit();                                  // 0x101022a0
char *GAM_10102360();                               // 0x10102360
char *GAM_10102370(int i);                          // 0x10102370
void GAM_1010b640(s_GAM_netcfg *c);                 // 0x1010b640
void GAM_10115f10(const unsigned short *s);         // 0x10115f10
void GAM_10115f40(int v);                           // 0x10115f40
void GAM_SubtitleAdd(unsigned short *text, unsigned short *name, int col, int a4, int a5, float *time, float len, int a8, int a9); // 0x10118ee0
void GAM_CamToSpectator();                          // 0x10131410
void GAM_QuickCmd(int id, int a, int b, int quiet); // 0x1013eab0
void GAM_BitGet(unsigned char *buf, unsigned int *pos, void *dst, unsigned int n); // 0x1014b240
c_GAM_netPl *GAM_MP_FindPlayer(int id);             // 0x1014b590
void GAM_CliSend(int id, void *m, int len, int a, float b); // 0x1014b640
void GNET_CLN_delete_dummy_player();                // 0x1014ccc0
int *GAM_PL_Create(s_GAM_plPar *p, int a);          // 0x1014d2e0
int GNET_CLN_LoadMap(unsigned char *m, int silent); // 0x1014fa30
int GAM_1014ff40(void *m, int b, int skip);         // 0x1014ff40
void GAM_SanitizePlayerName(char *s);               // 0x101506e0
int GAM_10151130(unsigned char *m, int skip);       // 0x10151130
int GAM_10151310(unsigned char *m, int skip);       // 0x10151310
void GAM_RemoveClient(int id);                      // 0x10151870
void GNET_PL_DoRecover(c_GAM_netPl *pl);            // 0x10151bf0
int GNET_PL_Recover(s_GAM_msgRecov *m, int skip);   // 0x10152070
int GNET_CLN_PL_SideWeap(unsigned char *m);         // 0x101532e0
int GAM_10153ae0(unsigned char *m, int skip);       // 0x10153ae0
int GAM_DecodeMissile(unsigned char *m, s_GAM_netShot *out); // 0x101560f0
int GAM_NetUpdateHp(int id, s_GAM_msgHp *m, int skip); // 0x101574d0
unsigned int GAM_NdoStatus2(char *msg, int full, int skip); // 0x1015a4e0
int GAM_1016e880(const unsigned char *s, int *out); // 0x1016e880
int GAM_NetBurn(unsigned char *m, int apply);       // 0x10161240
void GAM_MsgPickup(s_GAM_msgPick *m);               // 0x101617d0
int GAM_NetKillMsg(s_GAM_killMsg *msg, int skip);   // 0x10161e50
void GNET_RestartMission();                         // 0x10162860
void GAM_10162d40();                                // 0x10162d40
int GAM_RecvChat(char *buf, int skip);              // 0x10163ba0
int GAM_EndResults();                               // 0x10164110
int GNET_CLN_AuthReply(int from, unsigned char *m); // 0x101647a0
void GAM_10164b40();                                // 0x10164b40
void GAM_ConLog(char *text);                        // 0x10165480
void GAM_101659d0(float dt);                        // 0x101659d0
void GAM_SetLoadout(int a, int side, int set);      // 0x10165cf0
int GNET_CLN_ComAnswer(char *msg, int force, int quiet); // 0x101665c0
int GAM_ReplayBegin(char spect);                    // 0x10169f90
int GNET_CLN_TraficStatus(int from, unsigned char *m); // 0x1016b6c0
int GAM_1016ba20(int a, void *msg);                 // 0x1016ba20
void GAM_MISS_NetCame(s_GAM_netShot *m);            // 0x101cb4c0
void GAM_WEAP_DamageDO(c_PHS_do *o, c_Vector3 *pos, c_Vector3 *dir, float dmg, int who); // 0x101cbea0
void GAM_101ce9c0(float *pos, int id, float a, float b, int c, int d); // 0x101ce9c0
c_GAM_mwp *GAM_MWP_FindC8(short v);                 // 0x101d0b20
c_GAM_mwp *GAM_MWP_Find(char *name);                // 0x101d0d30
void GAM_BTRAP_Update(int a, int id, int c, int own, c_Vector3 *pos, int send); // 0x101d1010
void GAM_BTRAP_Remove(int id, int send, int boom);  // 0x101d11f0
void GAM_Claymore_Update(int a, int id, int own, c_Vector3 *pos, float ang, int send); // 0x101d4170
void GAM_MineRemove(int id, int boom, int own, int req, int send); // 0x101d42c0

extern int g_1020da78[];
extern int g_1020da7c;
extern int g_1020da80;
extern void *g_1020da84;
extern s_GAM_clsTab g_1020da94[2];
extern unsigned int g_1020db48;                     // delay of the messages for spectators
extern char g_1020db54[20];                         // name from the command line
extern s_GAM_profile *g_1022540c;
extern int g_10225410;
extern s_GAM_glowEnt **g_106ad2a8;
extern unsigned int g_106aff10;
extern c_GAM_chk g_106b4378;
extern c_GAM_sndList g_106c1930;
extern c_GAM_hradba g_1071d050;
extern int g_10777344;
extern float g_1077734c;
extern int g_107776f4;
extern int g_10777710;
extern c_GAM_misEnd g_10777d28;
extern int g_10777f6c, g_10777f70;
extern c_GAM_srvInfo g_107793b0;
extern c_GAM_chatOut g_10794330;
extern c_GAM_joinMenu g_107965d8;
extern c_GAM_idset g_10796808;
extern c_GAM_797de0 g_10797de0;
extern c_GAM_voting g_1079ca30;
extern int g_1079ca60, g_1079ca64, g_1079ca68;
extern int g_1079defc, g_1079df00;                  // received bytes and messages
extern s_GAM_netShot g_1079e5f4;
extern s_GAM_dlList g_107ad080[3];
extern char g_107ad6e0[];
extern unsigned int g_107ae998;                     // last network error
extern unsigned char g_107ae99c;
extern c_GAM_netPl *g_107ae9c8[64];
extern c_GNET_replay g_107aecc0;
extern s_GAM_msgKick g_107aedbd;
extern unsigned char g_107af228[60000];
extern s_GAM_msgPing g_107bdc88;
extern c_GAM_queue g_107bdcc8;
extern int g_107bddf4;
extern int g_107c0f40[];
extern void *g_107c0f48;                            // dummy player: handle of the join request, id, time
extern int g_107c0f4c;
extern float g_107c0f50;
extern c_GAM_dummyConn *g_107c0f54;
extern unsigned int g_107c0f58;                     // state of the client
extern float g_107c0f5c;
extern int *g_107c0fa0;                             // own player
extern float g_107c0fac, g_107c0fb0;
extern int g_107c0fb8;                              // voice chat on
extern unsigned int g_107cfc2c;
extern s_GAM_objEnt **g_107cfc34;
extern float g_107cfc48;
extern char g_107cfc5c[];
extern c_GAM_player *g_1080d458;
extern int g_1080d5e0[0x1000];

#define P_INT(o) (*(int *)(p + (o)))
#define P_UINT(o) (*(unsigned int *)(p + (o)))
#define P_FLT(o) (*(float *)(p + (o)))
#define P_U16(o) (*(unsigned short *)(p + (o)))
#define P_S16(o) (*(short *)(p + (o)))
#define NET_BAD(e) ((e) && (e) != 0x10b && (e) != 10)
#define BITS_LEN(n) (((n) & 7) ? ((n) >> 3) + 1 : (n) >> 3)

__forceinline void GNET_LogAdd(char *text)
{
    if (strlen(g_107cfc5c) > 0x30958)
        return;
    SYSTEMTIME t;
    char buf[32];
    GetLocalTime(&t);
    sprintf(buf, "%02d:%02d:%02d.%03d: ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    strcat(g_107cfc5c, buf);
    strcat(g_107cfc5c, text);
    strcat(g_107cfc5c, "\n");
}
#define NETLOG(a) { sprintf a; GNET_LogAdd(g_107ad6e0); }

__forceinline c_GAM_netPl *GNET_FindPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

__forceinline void GNET_VoiceInit(int id)
{
    s_NSP_ClientInit ci;
    s_GAM_netcfg cfg;
    GAM_1010b640(&cfg);
    ci.m_4 = cfg.m_24;
    ci.m_proc = GAM_10162d40;
    ci.m_14 = 1;
    ci.m_10 = 4;
    ci.m_8 = cfg.m_20;
    ci.m_id = id;
    NSP_Client_Init(&ci);
}

__forceinline void GNET_DelDummy()
{
    GAM_10003180("gnet1.1");
    if (g_107c0f54) {
        g_107c0f54->Func_1016e190();
        delete g_107c0f54;
        g_107c0f54 = 0;
    }
    GAM_10003180("gnet1.2");
    if (g_107c0f4c) {
        GAM_10003180("gnet1.3");
        g_107ae998 = NET_DisconnectPlayer(g_1020da84, (void *)g_107c0f4c);
        GAM_10003180("gnet1.4");
        if (NET_BAD(g_107ae998)) {
            GAM_10003180("gnet1.5");
            COM_message("GNET_CLN_delete_dummy_player failed");
        }
    }
    GAM_10003180("gnet1.6");
    g_107c0f50 = 0.0f;
    g_107c0f4c = 0;
    g_107c0f48 = 0;
    GAM_10003180("gnet1.6");
}

// Writes the received block to a file when a message in it is wrong.
__forceinline void GNET_DumpMsg(char *name, unsigned long size)
{
    SetFileAttributes(name, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen(name, "wb");
    fwrite(g_107af228, 1, size, f);
    fclose(f);
}

// Asks the server to delete the dummy player that kept the connection while the map was loading.
__forceinline void GNET_DelDummyRequest()
{
    NETLOG((g_107ad6e0, "send NTM_CLN_WANTDELETE_DUMMY %d", g_107c0f4c));
    g_107ae99c = 0x3c;
    g_107ae998 = NET_SendMessageToServer(g_1020da84, (void *)g_107c0f4c, 1, &g_107ae99c, 1);
    if (NET_BAD(g_107ae998))
        LG(1, "GNET_CLN_delete_dummy_player_send_request 001");
}

// STUB: GAME 0x1015c370 complete; smaller frame (block locals share slots), register constants, tail merging
int GAM_1015c370(float dt)
{
    int ret = 0;
    unsigned long len;                      // bytes left in the block
    int type;                               // 4: system message
    int from;
    int skip;                               // only parse the message
    unsigned char *p;
    unsigned int i;

    COM_EXCP_SetProc(0, 0x1b70f);
    if (g_107aecc0.m_0 != 2) {
        GAM_101659d0(dt);
        if (g_107c0fb0 > g_107c0fac && g_107c0fb0 > 50.0f) {
            int *me = g_107c0fa0;
            if (me && !g_1020da80) {
                int a = (int)(g_107c0fb0 * (1.0f / 60.0f));
                int b = (int)(g_107c0fac * (1.0f / 60.0f));
                if (a != b) {
                    g_107bdc88.m_0 = 0x28;
                    g_107bdc88.m_1 = a;
                    GAM_CliSend(*me, &g_107bdc88, 5, 1, 0.0f);
                }
            }
        }
        g_107c0fac = g_107c0fb0;
    } else
        g_107c0f58 = 10;
    COM_EXCP_SetProc(0, 0x1b71a);
    COM_EXCP_SetProc(1, g_107c0f58);

    switch (g_107c0f58) {
    case 1:
        if (!g_107c0f48) {
            g_10777d28.SetErr(" ", WTXT_Get(0x4ad));
            NETLOG((g_107ad6e0, "GNET_CLN_props.dummy_player_conhandle==NULL"));
            goto lost;
        }
        if (g_107c0f4c) {
            if (!g_107c0f40[0]) {
                s_GAM_msgAuth m;
                m.m_type = 0x4b;
                m.m_flags = 0;
                if (g_10225410 && !_stricmp(g_1022540c[g_10225410].m_name, "fistalpha")) {
                    char path[256];
                    sprintf(path, "add%sf%sal%sf%sal%s01.%s", "ons\\", "ist", "pha\\", "ist", "pha_", "cbf");
                    FILE *f = fopen(path, "rb");
                    if (f) {
                        fseek(f, 0, SEEK_END);
                        int n = ftell(f);
                        fclose(f);
                        if (n == 0x276ac69a)
                            m.m_flags |= 4;
                    }
                }
                if (g_10777710)
                    m.m_flags |= 0xc;
                m.m_1 = g_1079ca68;
                m.m_9 = g_1079ca60;
                m.m_d = g_1079ca64;
                GAM_CliSend(g_107c0f4c, &m, 0x11, 1, 0.0f);
            } else {
                g_107ae99c = 3;
                GAM_CliSend(g_107c0f4c, &g_107ae99c, 1, 1, 0.0f);
            }
            g_107c0f58 = 2;
            g_107c0f5c = 0.0f;
        }
        break;
    case 6:
        if (!g_107bddf4) {
            s_GAM_plPar par;
            s_GAM_plPair pair;
            char name[256];
            unsigned short nameW[256];
            par.m_0 = 0;
            par.m_4 = 1;
            char *prof = GAM_10102370(g_1020da94[0].m_id);
            par.m_20 = prof + 0x208;
            strcpy(name, GAM_10102360());
            GAM_SanitizePlayerName(name);
            if (g_1020db54[0])
                memcpy(name, g_1020db54, 20);
            name[20] = 0;
            par.m_18 = name;
            par.m_1c = UNI_AnsiToUni(name, nameW);
            par.m_28 = 0;
            memset(par.m_2c, 0, sizeof(par.m_2c));
            if (g_1020da94[0].m_num > 0)
                memcpy(par.m_2c, g_1020da94[0].m_cls, g_1020da94[0].m_num * sizeof(int));
            par.m_24 = 0;
            par.m_8 = g_1020da94[0].m_id;
            par.m_10 = 0xff;
            par.m_c = 0;
            par.m_7c = 0;
            par.m_80 = &pair;
            if (prof[0]) {
                pair.m_0 = prof;
                pair.m_4 = prof + 0x104;
                par.m_7c = 1;
            }
            par.m_0 = 0x13;
            par.m_14 = 2;
            g_107c0fa0 = GAM_PL_Create(&par, 0);
            g_107c0f58 = 7;
        } else
            GNET_DelDummy();
        break;
    case 2:
    case 4:
        for (i = 0; i < 3; i++)
            if (g_107ad080[i].m_cur)
                goto read;
        g_107c0f5c += dt;
        if (g_107c0f5c < 40.0f)
            break;
        NETLOG((g_107ad6e0, "client_status_contload_timer: %2.2f", g_107c0f5c));
    case 0x63:
        LG(3, "GNET_CLN_STATUS_DISCONNECTED, closing client");
        goto lost;
    case 5:
    case 7:
    case 8:
        if (g_107cfc48 > 0.0f)
            g_107cfc48 -= dt;
    case 11:
        for (i = 0; i < 64; i++) {
            if (!g_107ae9c8[i] || !g_107ae9c8[i]->m_ply)
                continue;
            if (g_107ae9c8[i]->m_10 == 1) {
                if (g_107c0f58 != 8)
                    continue;
            } else if (g_107ae9c8[i]->m_10 > 2 && g_107ae9c8[i]->m_10 <= 4)
                continue;
            switch (g_107ae9c8[i]->m_20) {
            case 3:
                if (g_107ae9c8[i]->m_24 || g_107ae9c8[i]->m_260)
                    GNET_PL_DoRecover(g_107ae9c8[i]);
                break;
            case 5:
                g_107ae9c8[i]->Tick(dt);
                if (g_10777d28.m_0 == 1 && g_107ae9c8[i]->m_ply->Is_2d0_08_NotPositive()) {
                    g_107ae9c8[i]->m_20 = 6;
                    g_107ae9c8[i]->m_104 = 4.0f;
                    if (g_107ae9c8[i]->m_10 == 1) {
                        GAM_CamToSpectator();
                        g_1080d458 = 0;
                    }
                }
                break;
            case 6:
                g_107ae9c8[i]->Tick(dt);
                if (g_10777d28.m_0 == 1 && !(g_107ae9c8[i]->m_104 > 0.0f) && g_107ae9c8[i]->m_10 != 2)
                    g_107ae9c8[i]->m_20 = 3;
                break;
            }
        }
        break;
    }

read:
    for (;;) {
        if (g_107aecc0.m_0 == 2) {
            len = 60000;
            if (!g_107aecc0.Read(g_107af228, &len, &type, &from))
                break;
            p = g_107af228;
            skip = 0;
        } else {
            len = 60000;
            int r = g_107bdcc8.Pop(g_107af228, &len, &type, &from);
            if (r == 2) {
                COM_message("GNET_DoTick_Client: GNET_Spectator.GetMsg: NET_ERR_BUFFERSMALL");
                return 0;
            }
            if (r == 1) {
                p = g_107af228;
                skip = 0;
            } else {
                len = 60000;
                from = 1;
                g_107ae998 = NET_ReadMessages(g_1020da84, (void **)&type, (void **)&from, g_107af228, &len);
                if (g_107ae998 == 10) {
                    COM_message("GNET_DoTick_Client: NET_ReadMessages : NET_ERR_BUFFERSMALL");
                    return 0;
                }
                p = g_107af228;
                if (g_107ae998)
                    break;
                if (g_107c0fa0 && (((c_GAM_netPl *)g_107c0fa0)->m_c & 0x20))
                    skip = 1;
                else
                    skip = 0;
                g_1079defc += len;
                g_1079df00++;
            }
        }

        unsigned long size = len;
        ret = 1;
        if (type != 4) {
            while (len > 0) {
                int save;                       // queue the message, to handle it after the delay
                int used;                       // length of the message, 0 = error
                c_GAM_netPl *pl;
                COM_EXCP_SetProc(0, p[0] + 0xf1b30);
                save = skip;
                switch (p[0]) {
                case 0x6e:
                case 0x6f:
                case 0x70:
                    pl = GNET_FindPl(from);
                    if (pl)
                        used = pl->m_ping->OnMsg(p);
                    else if (g_107c0f4c == from)
                        used = ((c_GAM_pinger *)g_107c0f54)->OnMsg(p);
                    else {
                        int l;
                        if (GAM_1016e880(p, &l))
                            COM_message("GNET_CLN_Traffic_Came() a sakra");
                        used = l;
                    }
                    save = 0;
                    break;
                case 0xe: {
                    int srv = 0;
                    if (g_1020da78[0])
                        srv = 1;
                    unsigned int pos = 8;
                    int id = 0;
                    GAM_BitGet(p, &pos, &id, 13);
                    while (id) {
                        int ping = 0;
                        GAM_BitGet(p, &pos, &ping, 11);
                        if (!srv) {
                            pl = GNET_FindPl(id);
                            if (pl)
                                pl->m_2f80 = ping;
                        }
                        int next = 0;
                        GAM_BitGet(p, &pos, &next, 13);
                        id = next;
                    }
                    used = BITS_LEN(pos);
                    save = 0;
                    break;
                }
                case 0x4c:
                    used = GNET_CLN_AuthReply(from, p);
                    save = 0;
                    break;
                case 0x82:
                    CNS_AddTxtSysTime("The new HradBa version downloaded from the game server");
                    switch (g_1071d050.InitVer(P_INT(1))) {
                    case 2:
                        g_107c0f58 = 1;
                        break;
                    default:
                        g_10777d28.SetErr(" ", WTXT_Get(0x48c));
                        g_107c0f58 = 0x63;
                        break;
                    }
                    used = 5;
                    save = 0;
                    break;
                case 0x83: {
                    s_GAM_evHrad ev;
                    used = P_INT(1);
                    ev.m_type = 5;
                    ev.m_from = from;
                    ev.m_len = used;
                    ev.m_data = p + 5;
                    g_1071d050.Call(&ev);
                    used += 5;
                    save = 0;
                    break;
                }
                case 0x86:
                    g_106b4378.Answer(from, p[1], p[2]);
                    used = 3;
                    save = 0;
                    break;
                case 0x88:
                    switch (p[1]) {
                    case 0:
                        g_107c0f58 = 0x63;
                        used = 2;
                        break;
                    case 1:
                        if (!BF_LoadBF((char *)p + 3, 2)) {
                            GAM_MMExit();
                            GAM_MMInit();
                            g_107c0f58 = 4;
                            g_10777d28.SetErr(0, 0);
                            GAM_LoadTexDBs();
                        } else
                            g_107c0f58 = 0x63;
                        used = p[2] + 2;
                        break;
                    default:
                        COM_message("GNET_CLN_UploadMapResult %d", p[1]);
                        used = 2;
                        break;
                    }
                    break;
                case 0x89:
                    GAM_100d1f60();
                    GAM_GlowPurge();
                    used = 1;
                    break;
                case 0x8a:
                    g_10796808.Replace(P_INT(1), P_INT(5));
                    used = 9;
                    break;
                case 0x8b:
                    g_10796808.Remove(P_INT(1));
                    used = 5;
                    break;
                case 0x8c: {
                    unsigned char on = p[1];
                    NSP_Client_Close();
                    if (on && g_107c0fb8 && g_107c0fa0 && *g_107c0fa0)
                        GNET_VoiceInit(*g_107c0fa0);
                    used = 2;
                    break;
                }
                case 0x4d:
                    if (!skip)
                        goto serverLost;
                    used = 2;
                    break;
                case 0x55:
                    if (!skip) {
                        int what = P_INT(1);
                        pl = GNET_FindPl(P_INT(5));
                        if (pl) {
                            int id;
                            switch (what) {
                            case 4:
                                id = 0x4a6;
                                break;
                            case 5:
                                id = 0x4a5;
                                break;
                            case 6:
                                id = 0x4a4;
                                break;
                            }
                            unsigned short w[256];
                            swprintf((wchar_t *)w, (wchar_t *)UNI_AnsiToUniBuf("%s : %s", 0), WTXT_Get(id), pl->m_nameW);
                            GAM_10115f10(w);
                        }
                    }
                    used = 9;
                    break;
                case 0x57:
                    used = GNET_CLN_ComAnswer((char *)p, 0, skip);
                    break;
                case 0x4:
                    used = GAM_1014ff40(p, 0, skip);
                    break;
                case 0x5:
                    COM_EXCP_SetProc(0, 0xef421);
                    used = GNET_CLN_LoadMap(p, skip);
                    COM_EXCP_SetProc(0, 0xef483);
                    break;
                case 0x6:
                    if (!skip && g_107c0f58 != 3) {
                        if (g_107aecc0.m_0 == 2) {
                            g_10777f6c = 0;
                            g_10777f70 = 0;
                            g_107c0f58 = 8;
                        } else if (g_107c0f58 != 4)
                            COM_message("GNET_CLN_LoadDone failed 001");
                        else {
                            g_10777f6c = 0;
                            g_10777f70 = 0;
                            if (!g_107bddf4) {
                                g_107c0f58 = 5;
                                g_107965d8.Open(1);
                            } else
                                g_107c0f58 = 11;
                        }
                    }
                    used = 1;
                    break;
                case 0x80:
                    switch (p[1]) {
                    case 1: {
                        s_GAM_dlList *l = &g_107ad080[p[2]];
                        if (l->m_cur) {
                            l->m_cur->Reset();
                            l->m_cur = 0;
                        }
                        if (l->m_cur) {
                            GAM_FREE(l->m_cur);
                            l->m_cur = 0;
                        }
                        l->m_cur = (c_GAM_download *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_download));
                        used = l->m_cur->Read(from, p, p[2]);
                        break;
                    }
                    case 2: {
                        c_GAM_download *d = g_107ad080[p[2]].m_cur;
                        if (!d)
                            used = P_INT(3) + 7;
                        else if (d->m_who != from) {
                            d->Cancel();
                            used = 0;
                        } else
                            used = d->Data(p);
                        break;
                    }
                    case 3: {
                        c_GAM_download *d = g_107ad080[p[2]].m_cur;
                        if (d)
                            d->Cancel();
                        used = 3;
                        break;
                    }
                    case 5: {
                        // no check for a missing download in the original either
                        unsigned int n = p[3];
                        c_GAM_download *d = g_107ad080[p[2]].m_cur;
                        if (d && d->m_who == from)
                            d->SetLens(n, (unsigned int *)(p + 4));
                        else
                            d->Cancel();
                        used = n * 4 + 4;
                        break;
                    }
                    default:
                        used = 0;
                        COM_message("unsup: NTM_SRV_UPLOADMANAGER: %d", p[1]);
                        break;
                    }
                    break;
                case 0x8:
                    used = g_10797de0.Func_1013efe0(p, skip);
                    break;
                case 0x9:
                    used = GAM_10151130(p, skip);
                    break;
                case 0x15:
                    used = GAM_10151310(p, skip);
                    break;
                case 0xa:
                    if (!skip) {
                        NETLOG((g_107ad6e0, "GNET_PL_RemoveStub() h:%d", P_INT(1)));
                        GAM_RemoveClient(P_INT(1));
                    }
                    used = 5;
                    break;
                case 0xc:
                    if (g_1020da78[0])
                        used = 0x19;
                    else
                        used = GNET_PL_Recover((s_GAM_msgRecov *)p, skip);
                    break;
                case 0xd:
                    if (!g_1020da78[0] && !skip) {
                        pl = GAM_MP_FindPlayer(P_INT(1));
                        if (pl) {
                            if (pl->m_20 > 3)
                                pl->m_20 = 3;
                            memset(pl->m_120, 0, sizeof(pl->m_120));
                            memset(pl->m_1c0, 0, sizeof(pl->m_1c0));
                            if (pl->m_ply) {
                                if (pl->m_ply->m_14)
                                    pl->m_ply->LeaveAny();
                                pl->m_ply->m_0 = 0;
                            }
                            if (pl->m_ply == g_1080d458)
                                g_1080d458 = 0;
                        }
                    }
                    used = 5;
                    break;
                case 0x18:
                    used = GAM_10153ae0(p, skip);
                    break;
                case 0x1a:
                    if (!g_1020da78[0] && !skip)
                        used = GNET_CLN_PL_SideWeap(p);
                    else
                        used = 0xe2;
                    break;
                case 0x10:
                    if (g_107c0f58 >= 5 && !skip) {
                        used = GAM_DecodeMissile(p, &g_1079e5f4);
                        GAM_MISS_NetCame(&g_1079e5f4);
                    } else
                        used = GAM_DecodeMissile(p, &g_1079e5f4);
                    break;
                case 0x31:
                    if (!skip) {
                        pl = GNET_FindPl(P_U16(1));
                        if (pl && pl->m_ply && pl->m_ply->EnsureWeapon())
                            pl->m_ply->EnsureWeapon()->NetShot(0);
                    }
                    used = 3;
                    break;
                case 0x2e:
                    if (!g_1020da78[0] && !skip)
                        GAM_BTRAP_Update(P_INT(1), P_INT(5), P_INT(0xd), P_INT(9), (c_Vector3 *)(p + 0x11), skip);
                    used = 0x29;
                    break;
                case 0x30:
                    if (!g_1020da78[0] && !skip)
                        GAM_BTRAP_Remove(P_INT(1), skip, P_INT(5));
                    used = 9;
                    break;
                case 0x7d:
                    if (!g_1020da78[0] && !skip)
                        GAM_Claymore_Update(P_INT(1), P_INT(5), P_INT(9), (c_Vector3 *)(p + 0xd), P_FLT(0x19), skip);
                    used = 0x1d;
                    break;
                case 0x7f:
                    if (!g_1020da78[0] && !skip)
                        GAM_MineRemove(P_INT(2), p[1], skip, skip, 1);
                    used = 6;
                    break;
                case 0x3f: {
                    int id = P_U16(1);
                    if (!skip) {
                        pl = GNET_FindPl(id);
                        if (pl && pl->m_10 >= 3 && pl->m_10 <= 4 && pl->m_ply)
                            pl->m_ply->CurWeapon_101c98c0();
                    }
                    used = 3;
                    break;
                }
                case 0x40:
                    if (!skip)
                        GAM_10115f40(P_U16(1));
                    used = 3;
                    break;
                case 0x44: {
                    char text[256];
                    char c;
                    unsigned int pos = 8;
                    char *d = text;
                    do {
                        c = 0;
                        GAM_BitGet(p, &pos, &c, 7);
                        *d++ = c;
                    } while (c);
                    if (!skip) {
                        unsigned short w[256];
                        UNI_AnsiToUni(text, w);
                        GAM_SubtitleAdd(w, 0, -1, 0, 0, 0, 10.0f, 0, 0xffff0000);
                    }
                    used = BITS_LEN(pos);
                    break;
                }
                case 0x45:
                    if (!skip)
                        GAM_SetLoadout(from, P_INT(1), P_INT(5));
                    used = 9;
                    break;
                case 0x41: {
                    int to = from;
                    unsigned int pos = 0;
                    int b = 0;
                    int id;
                    GAM_BitGet(p, &pos, &b, 8);
                    NETLOG((g_107ad6e0, "Checking missing players"));
                    for (;;) {
                        id = 0;
                        GAM_BitGet(p, &pos, &id, 13);
                        if (!id)
                            break;
                        if (skip)
                            continue;
                        if (GNET_FindPl(id))
                            continue;
                        sprintf(g_107ad6e0, "   Missing player found: %d", id);
                        GAM_ConLog(g_107ad6e0);
                        g_107aedbd.m_0 = 0x42;
                        g_107aedbd.m_1 = (unsigned short)id;
                        GAM_CliSend(to, &g_107aedbd, 3, 1, 0.0f);
                    }
                    used = BITS_LEN(pos);
                    break;
                }
                case 0x43:
                    if (!skip) {
                        int v = P_INT(5);
                        int id = (P_INT(1) << 16) + from;
                        for (i = 0; i < g_106aff10; i++)
                            if (g_106ad2a8[i]->m_190 == id)
                                break;
                        if (i < g_106aff10)
                            g_106ad2a8[i]->m_4 = v;
                        else
                            COM_message("GNET_CLN_Item_HasLocalAnswer failed");
                    }
                    used = 9;
                    break;
                case 0x13:
                    if (!skip) {
                        pl = GNET_FindPl(P_INT(1));
                        if (pl && pl->m_ply) {
                            pl->m_ply->m_2d0->m_8 = P_INT(5);
                            pl->m_ply->m_2d0->m_c = P_INT(9);
                            pl->m_ply->m_ab8 = 0.0f;
                        }
                    }
                    used = 0xd;
                    break;
                case 0x25: {
                    int full = p[1];
                    if (!skip) {
                        pl = GNET_FindPl(from);
                        // 1 instead of 2 is what the original returns here
                        if (!pl || !pl->m_ply) {
                            used = 1;
                            break;
                        }
                        pl->m_ply->Resupply(full, 0);
                    }
                    used = 2;
                    break;
                }
                case 0x26:
                    if (g_107c0f58 >= 4 && !skip)
                        used = GAM_EndResults();
                    else
                        used = 1;
                    break;
                case 0x27:
                    g_107cfc48 = P_FLT(1);
                    used = 5;
                    save = 0;
                    break;
                case 0x11:
                    used = GAM_NetUpdateHp(from, (s_GAM_msgHp *)p, skip);
                    break;
                case 0x1c:
                    if (!skip) {
                        pl = GNET_FindPl(from);
                        if (!pl)
                            LG(2, "GNET_CLN_UpdateCurHP 001");
                        else if (!pl->m_ply)
                            LG(2, "GNET_CLN_UpdateCurHP 002");
                        else
                            pl->m_ply->SetHp(P_INT(1), 0, 0, -1.0f, 0);
                    }
                    used = 5;
                    break;
                case 0x1d:
                    if (!skip) {
                        pl = GNET_FindPl(P_INT(1));
                        if (!pl)
                            COM_message("GNET_CLN_UpdateCurStats() failed");
                        else {
                            pl->m_2d80 = P_S16(5);
                            pl->m_2d84 = P_S16(7);
                            pl->m_2d7c = P_S16(9);
                            pl->m_2d88 = P_S16(0xb);
                        }
                    }
                    used = 0xd;
                    break;
                case 0x16: {
                    int who = from;
                    if (!skip) {
                        OSI_Set("Improving pos...[%2.2f,%2.2f,%2.2f]", P_FLT(1), P_FLT(5), P_FLT(9));
                        c_GAM_player *a = GNET_FindPl(who)->m_ply;
                        if (a != g_1080d458)
                            COM_message("GNET_CLN_PL_ImprovePos() warning");
                        a->Set_d0(*(c_Vector3 *)(p + 1));
                    }
                    used = 0xd;
                    break;
                }
                case 0x63:
                    if (!skip) {
                        c_GAM_player *a = GNET_FindPl(from)->m_ply;
                        if (a != g_1080d458)
                            COM_message("GNET_CLN_PL_PlaceBack() warning");
                        else {
                            a->Set_d0(*(c_Vector3 *)(p + 1));
                            a->Set_fc(P_FLT(0xd));
                            a->m_b38 = 5.0f;
                            g_1077734c = 5.5f;
                        }
                    }
                    used = 0x11;
                    break;
                case 0x66:
                    used = GNET_CLN_TraficStatus(from, p);
                    break;
                case 0x67:
                    used = GAM_1016ba20(from, p);
                    break;
                case 0x6b:
                    used = g_107793b0.Read((char *)p + 1);
                    g_107793b0.Save();
                    used++;
                    break;
                case 0x6d: {
                    char name[256];
                    int n = p[1];
                    memcpy(name, p + 2, n);
                    name[n] = 0;
                    n += 2;
                    unsigned short id = P_U16(n);
                    n += 2;
                    unsigned short own = P_U16(n);
                    n += 2;
                    c_GAM_mwp *m = GAM_MWP_Find(name);
                    if (m) {
                        if (id) {
                            m->m_c8 = id;
                            m->Activate(own);
                        } else
                            m->m_cc = 5.0f;
                    }
                    used = n;
                    break;
                }
                case 0x79: {
                    unsigned short who = P_U16(3);
                    c_GAM_mwp *m = GAM_MWP_FindC8(P_U16(1));
                    if (m) {
                        pl = GNET_FindPl(who);
                        if (pl && pl->m_ply && (pl->m_10 == 1 || pl->m_10 == 2))
                            pl->m_ply->EnterVeh(m);
                        else
                            m->Activate(who);
                    }
                    used = 5;
                    break;
                }
                case 0x7b: {
                    unsigned short id = P_U16(1);
                    if (!g_1020da78[0]) {
                        c_GAM_mwp *m = GAM_MWP_FindC8(id);
                        if (m)
                            m->Clear();
                    }
                    used = 3;
                    break;
                }
                case 0x69:
                    pl = GNET_FindPl(from);
                    if (pl && pl->m_ply)
                        pl->m_ply->m_ab8 = 2.5f;
                    used = 1;
                    break;
                case 0x23:
                    used = GAM_RecvChat((char *)p, skip);
                    break;
                case 0x5d: {
                    char text[0x400];
                    char name[256];
                    char c;
                    unsigned int pos = 8;
                    int who = 0;
                    GAM_BitGet(p, &pos, &who, 13);
                    char *d = text;
                    do {
                        c = 0;
                        GAM_BitGet(p, &pos, &c, 7);
                        *d++ = c;
                    } while (c);
                    int n = BITS_LEN(pos);
                    if (!skip) {
                        pl = GNET_FindPl(who);
                        if (pl) {
                            name[0] = 0;
                            strcat(name, pl->m_name);
                        } else
                            strcpy(name, "Host on DC");
                        strcat(name, " ( Administrator )");
                        g_10794330.Print(who, name, text, 0, 1);
                    }
                    used = n;
                    break;
                }
                case 0x2:
                    if (!skip && !g_10796808.Has(P_S16(1))) {
                        unsigned int c = p[3];
                        GAM_QuickCmd(P_S16(1), (c >> 4) & 7, c & 0xf, c >> 7);
                    }
                    used = 4;
                    break;
                case 0x3d: {
                    int id = from;
                    if (id == g_107c0f4c) {
                        NETLOG((g_107ad6e0, "NTM_CLN_WANTDELETE_DUMMY %d", id));
                        GNET_CLN_delete_dummy_player();
                    } else if (g_107aecc0.m_0 != 2) {
                        sprintf(g_107ad6e0, "Failed: NTM_CLN_WANTDELETE_DUMMY %d", id);
                        GAM_ConLog(g_107ad6e0);
                        COM_message("GNET_CLN_DeleteDummy(%d) failed, dummy: %d", id, g_107c0f4c);
                    }
                    used = 1;
                    save = 0;
                    break;
                }
                case 0x29:
                    if (g_107c0f58 >= 4 && !skip)
                        used = GAM_NdoStatus2((char *)p, 0, 0);
                    else
                        used = GAM_NdoStatus2((char *)p, 0, 1);
                    break;
                case 0x2a:
                    if (g_107c0f58 != 0x63 && !skip && g_107c0f58 >= 4)
                        used = GAM_NdoStatus2((char *)p, 1, 0);
                    else
                        used = GAM_NdoStatus2((char *)p, 1, 1);
                    break;
                case 0x2b:
                    if (g_107c0f58 > 2 && !skip && !g_1020da78[0] && P_UINT(1) < g_107cfc2c) {
                        s_GAM_bodyEnt *b = g_107cfc34[P_UINT(1)]->m_70;
                        if (b && b->m_8c)
                            GAM_WEAP_DamageDO(b->m_8c, 0, 0, P_FLT(9), P_INT(5));
                    }
                    used = 0xd;
                    break;
                case 0x2c:
                    if (g_107c0f58 > 2 && !g_1020da78[0] && g_107c0f58 >= 4 && !skip)
                        used = GAM_NetBurn(p, 1);
                    else
                        used = GAM_NetBurn(p, 0);
                    break;
                case 0x33:
                    if (g_107c0f58 >= 4 && !skip)
                        GAM_MsgPickup((s_GAM_msgPick *)p);
                    used = 0x11;
                    break;
                case 0x34:
                    used = GAM_100cd1b0(p, skip);
                    break;
                case 0x36:
                    if (g_107c0f58 >= 4 && !skip && !g_1020da78[0]) {
                        COM_EXCP_SetProc(0, 0x132270);
                        if (g_1080d458 && g_1080d458->m_10c && *g_1080d458->m_10c == P_INT(1)) {
                            COM_EXCP_SetProc(0, 0x132272);
                            g_1080d458->PICK_Do(P_INT(5));
                        }
                        COM_EXCP_SetProc(0, 0x132273);
                        GAM_NetObjRemove(P_INT(5), p[9], 0);
                        COM_EXCP_SetProc(0, 0x132274);
                    }
                    used = 0xa;
                    break;
                case 0x37:
                    if (g_107c0f58 >= 4 && !skip && g_1080d458)
                        g_1080d458->Clear6c0(P_INT(1));
                    used = 5;
                    break;
                case 0x39:
                    if (g_107c0f58 >= 4 && !skip && g_1080d458)
                        g_1080d458->PICK_DoAmmo(P_INT(1));
                    used = 5;
                    break;
                case 0x3a:
                    used = GAM_LoadStatics((char *)p, skip);
                    break;
                case 0x3b:
                    if (g_107c0f58 >= 4 && !skip) {
                        s_GAM_glowEnt *g = GAM_GlowFind(P_INT(1));
                        if (g)
                            g->m_0 &= ~2;
                    }
                    used = 5;
                    break;
                case 0x47:
                    if (g_107c0f58 >= 4 && !skip) {
                        if (g_1020da78[0])
                            COM_message("GNET_EXPL_CLN_Do on server");
                        else {
                            switch (P_INT(0xd)) {
                            case 1:
                                GAM_101ce9c0((float *)(p + 1), 0xc7, 7.0f, 150.0f, P_INT(0x11), P_INT(0x15));
                                break;
                            case 2:
                                GAM_101ce9c0((float *)(p + 1), 0xc7, 6.0f, 200.0f, P_INT(0x11), P_INT(0x15));
                                break;
                            case 3:
                                GAM_101ce9c0((float *)(p + 1), 0xc6, 10.0f, 1000.0f, P_INT(0x11), P_INT(0x15));
                                break;
                            }
                        }
                    }
                    used = 0x19;
                    break;
                case 0x49:
                    used = g_1079ca30.Read(p, skip);
                    break;
                case 0x5e:
                    if (!g_1020da78[0] && !skip)
                        g_1079ca30.Set20(p[1], p[2], p[3]);
                    used = 4;
                    break;
                case 0x61:
                    used = GAM_ReplayBegin(p[1]);
                    save = 0;
                    break;
                case 0x51:
                    if (!skip) {
                        pl = GNET_FindPl(P_S16(1));
                        if (pl && pl->m_ply && pl->m_10 >= 3 && pl->m_10 <= 4)
                            pl->m_ply->SetAction(p[3], 0);
                    }
                    used = 4;
                    break;
                case 0x54:
                    if (!g_1020da78[0] && !skip)
                        g_106c1930.Add(skip, (c_Vector3 *)(p + 1), P_FLT(0xd));
                    used = 0x11;
                    break;
                case 0x20:
                    if (!skip) {
                        int side = P_INT(6);
                        pl = GNET_FindPl(P_INT(2));
                        if (pl) {
                            pl->m_2f6c = side;
                            if (pl == (c_GAM_netPl *)g_107c0fa0 && !p[1])
                                g_107965d8.Start(side);
                        }
                    }
                    used = 0xa;
                    break;
                case 0x21:
                    if (!skip) {
                        GAM_10115f40(0x3f4);
                        g_107965d8.Join(1);
                    }
                    used = 1;
                    break;
                case 0x50:
                    used = GAM_NetKillMsg((s_GAM_killMsg *)p, skip);
                    break;
                case 0x5a:
                    if (!skip)
                        g_1080d5e0[P_INT(1)] = P_INT(5);
                    used = 9;
                    break;
                case 0x5b:
                    if (g_107c0f58 >= 4 && !skip) {
                        NETLOG((g_107ad6e0, "NTM_SRV_RESTARTMISSION"));
                        GNET_RestartMission();
                    }
                    used = 1;
                    break;
                case 0x5c: {
                    unsigned int n = P_U16(2);
                    if (!skip) {
                        unsigned short *ids = (unsigned short *)(p + 4);
                        for (unsigned int k = 0; k < n; k++) {
                            s_GAM_glowEnt *g = GAM_GlowFind(ids[k]);
                            if (g)
                                g->m_0 |= 1;
                        }
                    }
                    used = n * 2 + 4;
                    break;
                }
                case 0x5f: {
                    unsigned char st = p[1];
                    if (!g_1020da78[0]) {
                        if (st == 3) {
                            g_107c0f58 = 0x63;
                            NETLOG((g_107ad6e0, "GNET_CLN_OVERHEAT_KICKING"));
                            g_10777d28.SetErr(" ", WTXT_Get(0x4ac));
                            goto lost;
                        }
                        g_10777344 = st;
                    }
                    used = 2;
                    save = 0;
                    break;
                }
                case 0x64:
                    NSP_Client_PutMessage(p + 1, (unsigned long *)&used);
                    used++;
                    save = 0;
                    break;
                default:
                    GNET_DumpMsg("cln_um.dat", size);
                    GAM_10003180("CLIENT: Unsolved message: %d", p[0]);
                    COM_message("CLIENT: unsolved message %d", p[0]);
                    used = 0;
                    break;
                }

                COM_EXCP_SetProc(0, p[0] + 0xe7ef0);
                COM_EXCP_SetProc(1, used);
                if (!used)
                    break;
                if ((unsigned int)used > len) {
                    GNET_DumpMsg("cln_um2.dat", size);
                    GAM_10003180("CLIENT: wrong size: %d", p[0]);
                    COM_message("CLIENT: wrong size %d", p[0]);
                    break;
                }
                if (!skip || !save) {
                    if (p[0] == 5) {
                        g_107aecc0.CloseSave();
                        g_107aecc0.CutMain();
                    }
                    g_107aecc0.Record(p, used, type, from);
                }
                if (save)
                    g_107bdcc8.Push(type, from, g_1020db48, p, used);
                len -= used;
                p += used;
            }
            COM_EXCP_SetProc(0, 0xe8bf5);
        } else {
            int *sys = (int *)g_107af228;
            if (sys[1] == 4) {
                COM_message("NET_MSG_DESTROYCLIENT: %d", sys[2]);
                g_10777d28.SetErr(" ", WTXT_Get(0x4aa));
                goto lost;
            }
            if (sys[1] != 9) {
                COM_message("Unknown system message");
                continue;
            }
            LG(3, "CLN: join response %d", sys[4]);
            if (g_107c0f48 == (void *)sys[2]) {
                if (NET_BAD(sys[3])) {
                    g_107c0f48 = 0;
                    COM_message("Client dummy player creation failed");
                    continue;
                }
                NETLOG((g_107ad6e0, "dummy new handle: %d", sys[4]));
                g_107c0f4c = sys[4];
                g_107c0f50 = 0.0f;
                GAM_10164b40();
                continue;
            }
            for (i = 0; i < 64; i++)
                if (g_107ae9c8[i] && g_107ae9c8[i]->m_req == sys[2])
                    break;
            if (i == 64)
                continue;
            g_107ae9c8[i]->m_req = 0;
            if (NET_BAD(sys[3])) {
                COM_message("Kurva Join failed : %d", sys[3]);
                g_10777d28.SetErr(" ", WTXT_Get(0x4af));
                g_107c0f58 = 0x63;
                NETLOG((g_107ad6e0, "join resp on gamepl failed"));
                continue;
            }
            if (g_107c0f4c && g_107ae9c8[i]->m_10 == 1) {
                if (!g_1020da78[0])
                    g_107c0f50 = 60.0f;
                else
                    GNET_DelDummyRequest();
            }
            g_107ae9c8[i]->m_id = sys[4];
            g_107ae9c8[i]->Reset();
            g_107ae9c8[i]->SendCreateMessage();
            switch (g_1020da78[0]) {
            case 0:
                g_107ae9c8[i]->m_20 = 1;
                break;
            case 1:
            case 2:
                if (g_10777d28.m_0 == 1 && g_107ae9c8[i]->m_10 != 2)
                    g_107ae9c8[i]->m_20 = 2;
                else
                    g_107ae9c8[i]->m_20 = 3;
                break;
            }
            if (g_1020da7c != 2 && g_107ae9c8[i]->m_10 == 1 && !g_107776f4) {
                NSP_Client_Close();
                if (g_107c0fb8)
                    GNET_VoiceInit(g_107ae9c8[i]->m_id);
            }
        }
    }
    COM_EXCP_SetProc(0, 0xe8bf6);
    return ret;

serverLost:
    g_107c0f58 = 0x63;
    NETLOG((g_107ad6e0, "came NTM_SRV_DOSERVERLOST: %d", p[1]));
    switch (p[1]) {
    case 0:
        g_10777d28.SetErr(" ", WTXT_Get(0x4ad));
        break;
    case 1:
        g_10777d28.SetErr(" ", WTXT_Get(0x4ae));
        break;
    case 2:
        g_10777d28.SetErr(" ", WTXT_Get(0x4ab));
        break;
    case 3:
        g_10777d28.SetErr(" ", WTXT_Get(0x4aa));
        break;
    case 4:
        g_10777d28.SetErr(" ", WTXT_Get(0x4a9));
        break;
    case 5:
        g_10777d28.SetErr(" ", WTXT_Get(0x4a8));
        break;
    case 6:
        g_10777d28.SetErr(" ", WTXT_Get(0x4a7));
        break;
    case 7:
        g_10777d28.SetErr(" ", WTXT_Get(0x48c));
        break;
    }

lost:
    COM_LDR_Reinit(0, 0);
    COM_LDR_UpdAlpha(0xff);
    COM_LDR_UpdPerc(-1.0f);
    COM_LDR_UpdTxt("Server lost");
    COM_LDR_UpdPerc(-1.0f);
    COM_LDR_IncRefCount();
    COM_LDR_DoRender(1);
    COM_LDR_DoRender(1);
    COM_LDR_DoRender(1);
    COM_LDR_DecRefCount();
    g_10777d28.Tick2();
    return 1;
}

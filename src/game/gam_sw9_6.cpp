// Multiplayer: hit message, object states, server start and shutdown, network overlay, connection watch.
#include <windows.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 { public: float x, y, z; };
class c_PHS_do;
class c_COM_BURN_obj { public: unsigned int m_flags; };
struct s_NetConnectionInfo { unsigned int m_sent; int m_guar; int m_drop; int m_flow; int _10; int m_ping; int _18; unsigned int m_q; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_BURNOBJ_Load(c_COM_BURN_obj *o, char *buf, unsigned long &pos);
__declspec(dllimport) void COM_BURN_obj_LoadStatus_Fake(unsigned char *buf, unsigned long &pos);
__declspec(dllimport) int PHS_SetObjectNetInfo(c_PHS_do *o, void *d);
__declspec(dllimport) void PHS_ObjectIsTeleported(c_PHS_do *o);
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) unsigned long NSP_Server_Close();
__declspec(dllimport) unsigned int NET_CloseGame(void *c);
__declspec(dllimport) unsigned int NET_CloseConnection(void *c);
__declspec(dllimport) unsigned int NET_GetConnectionInfo(void *net, unsigned int id, s_NetConnectionInfo *info);

extern HANDLE g_1077774c;
extern int g_1020da78;
extern int g_1020da7c;
extern void *g_1020da80;
extern void *g_1020da84;
struct s_GAM_mpPl {
    int m_id;
    int _04[3];
    int m_10;
    int _14[5];
    char m_name[0x2f70];            // +0x28
    float m_2f98;
    int _2f9c[18];
    unsigned char m_2fe4;
};
extern s_GAM_mpPl *g_107ae9c8[64];
extern s_GAM_mpPl *g_107c0fa0;
inline s_GAM_mpPl *GAM_MpPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

#pragma pack(push, 1)
struct s_GAM_msgHit {
    char m_type;
    int m_1;
    int m_5;
    c_Vector3 m_9;
    c_Vector3 m_15;
    c_Vector3 m_21;
    c_Vector3 m_2d;
    unsigned int m_len;
    unsigned int m_flags;
    unsigned char m_seq;
    char m_data[0x100];
};
#pragma pack(pop)
extern s_GAM_msgHit *g_107c0328;
extern s_GAM_msgHit g_107c104c;
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
void GAM_100cc2c0(int a, int b, c_Vector3 *c, int d, char *e, c_Vector3 *f, c_Vector3 *g, c_Vector3 *h, int i, int j, int k, int l, int m, int n); // 0x100cc2c0

// FUNCTION: GAME 0x10161300
void GAM_SendHit(s_GAM_mpPl *p, int a, char *data, int len, c_Vector3 *pos, int e, c_Vector3 *v1, c_Vector3 *v2, c_Vector3 *v3, int f, int loc, int fl)
{
    if (g_1020da78)
        loc = 0;
    g_107c0328 = &g_107c104c;
    g_107c0328->m_type = 0x32;
    g_107c0328->m_1 = a;
    g_107c0328->m_9 = *pos;
    if (v2)
        g_107c0328->m_21 = *v2;
    else
        memset(&g_107c0328->m_21, 0, 12);
    if (v1)
        g_107c0328->m_15 = *v1;
    else
        memset(&g_107c0328->m_15, 0, 12);
    if (v3)
        g_107c0328->m_2d = *v3;
    else
        memset(&g_107c0328->m_2d, 0, 12);
    g_107c0328->m_5 = e;
    g_107c0328->m_len = len;
    g_107c0328->m_flags = 0;
    if (f)
        g_107c0328->m_flags |= 1;
    g_107c0328->m_flags |= fl & 0xff;
    if (loc) {
        p->m_2fe4++;
        if (!p->m_2fe4)
            p->m_2fe4 = 1;
        g_107c0328->m_seq = p->m_2fe4;
    } else
        g_107c0328->m_seq = 0;
    if (len)
        memcpy(g_107c104c.m_data, data, len);
    GAM_CliSend(p->m_id, g_107c0328, len + 0x42, 1, 0);
    if (loc)
        GAM_100cc2c0(a, 0xffffff, pos, len, data, v1, &g_107c0328->m_21, &g_107c0328->m_2d, 0, 0, 0, 1, (p->m_2fe4 << 16) + p->m_id, fl);
}

struct s_GAM_doExt { int _00[2]; char m_name[0x84]; c_PHS_do *m_8c; c_COM_BURN_obj *m_90; };
struct s_GAM_ndo { int _00[28]; s_GAM_doExt *m_70; };
extern s_GAM_ndo **g_107cfc34;
extern unsigned int g_107cfc2c;
void GAM_WEAP_SetDamageDO(s_GAM_ndo *n, float v);   // 0x101cbde0

// FUNCTION: GAME 0x1015a670
void GNET_CLN_NDO_StatusSingle(char *msg)
{
    unsigned int n = *(unsigned int *)msg;
    unsigned long pos = 4;
    for (unsigned int i = 0; i < n; i++) {
        unsigned int id = *(unsigned int *)(msg + pos);
        pos += 4;
        float f = *(float *)(msg + pos);
        pos += 4;
        if (id < g_107cfc2c)
            GAM_WEAP_SetDamageDO(g_107cfc34[id], f);
        if (f < 3.402823466e+38f) {
            if (id < g_107cfc2c && g_107cfc34[id]->m_70 && g_107cfc34[id]->m_70->m_8c) {
                int len = *(int *)(msg + pos);
                pos += 4;
                PHS_SetObjectNetInfo(g_107cfc34[id]->m_70->m_8c, msg + pos);
                PHS_ObjectIsTeleported(g_107cfc34[id]->m_70->m_8c);
                pos += len;
                switch (msg[pos++]) {
                case 3:
                    if (g_107cfc34[id]->m_70->m_90)
                        COM_BURNOBJ_Load(g_107cfc34[id]->m_70->m_90, msg, pos);
                    else {
                        COM_BURN_obj_LoadStatus_Fake((unsigned char *)msg, pos);
                        COM_message("NTM_SRV_NDO_STATUS2: burnobj failed: %s", g_107cfc34[id]->m_70->m_name);
                    }
                    break;
                case 2:
                    if (g_107cfc34[id]->m_70->m_90)
                        g_107cfc34[id]->m_70->m_90->m_flags &= ~1;
                    break;
                }
            } else {
                COM_message("GNET_CLN_NDO_StatusSingle() error");
                pos += *(int *)(msg + pos) + 4;
                int kind = msg[pos++];
                if (kind == 3)
                    COM_BURN_obj_LoadStatus_Fake((unsigned char *)msg, pos);
            }
        }
    }
}

struct s_GAM_srvPar { char m_0[0x20]; char m_20[0x18]; int m_38; int m_3c; };
class c_GAM_pair2 {
public:
    void Clear();                                   // 0x1011bbb0
};
struct s_GAM_srv {
    char m_0[0x20];
    char m_20[0xf4];
    int m_114;
    int m_118;
    int m_11c;
    int _120[0x94c];
};
struct s_GAM_srvLog {
    void Init()
    {
        m_100c = 0;
        m_0 = 0;
        for (unsigned int i = 0; i < 0x400; i++)
            m_8[i] = 0;
        m_1008 = 100;
    }
    float m_0;
    int _04;
    int m_8[0x400];
    int m_1008;
    float m_100c;
};
extern s_GAM_srv g_107bdcd8;
extern s_GAM_srvLog g_107bf210;
extern int g_1079de90[0x19];
extern int g_107c03b0;
extern int g_107c06b4;
extern c_GAM_pair2 g_107793b0;
extern int g_107ad7ec[0x100];
extern int g_107790b4;
extern HINSTANCE g_10778170;
extern HWND g_1020da90;
struct s_GAM_modeName { int m_0; char *m_4; };
extern s_GAM_modeName g_1020da60[3];
BOOL CALLBACK GAM_BanDlgProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp); // 0x1014be90
void GNET_SRV_FillMissionName();                    // 0x1014c090
void GAM_SrvDlgUpdate();                            // 0x1014bf20
// STUB: GAME 0x1014c1c0 store order around the log clear
void GNET_SRV_Init(s_GAM_srvPar *p)
{
    char buf[0x100];
    RECT rc;
    memset(&g_107bdcd8, 0, sizeof(g_107bdcd8));
    memset(g_1079de90, 0, sizeof(g_1079de90));
    g_107c03b0 = 0;
    g_107c06b4 = 0;
    g_107793b0.Clear();
    memset(g_107ad7ec, 0, sizeof(g_107ad7ec));
    strcpy(g_107bdcd8.m_0, p->m_0);
    strcpy(g_107bdcd8.m_20, p->m_20);
    g_107bdcd8.m_11c = p->m_3c;
    g_107bdcd8.m_114 = p->m_38;
    g_107bf210.Init();
    if (g_1020da7c != 2)
        GNET_SRV_FillMissionName();
    else
        g_107bdcd8.m_118 = g_107bdcd8.m_114;
    if (g_107790b4) {
        g_1020da90 = CreateDialogParamA(g_10778170, "IDD_NET_SERVER", 0, (DLGPROC)GAM_BanDlgProc, 0);
        if (!g_1020da90) {
            COM_message("GNET_SRV_Init failed");
            return;
        }
        GetWindowRect(g_1020da90, &rc);
        SetWindowPos(g_1020da90, (HWND)1, GetSystemMetrics(0) - rc.right, 0, 0, 0, 1);
        ShowWindow(g_1020da90, 5);
        GAM_SrvDlgUpdate();
    }
    for (unsigned int i = 0; i < 3; i++)
        if (g_1020da60[i].m_0 == g_1020da7c)
            break;
    if (g_1020da90) {
        sprintf(buf, "Server");
        SetWindowTextA(g_1020da90, buf);
    }
}

class c_GAM_download {
public:
    void Reset();                                   // 0x1016c090
    int _00[3];
    int m_c;
    int _10[0x1d];
};
struct s_GAM_slot220 { unsigned int m_num; c_GAM_download *m_4; c_GAM_download *m_8; int _0c[0x85]; };
extern s_GAM_slot220 g_107ad084[3];
class c_GAM_netConn {
public:
    ~c_GAM_netConn() { Destroy(); }
    void Close();                                   // 0x1016e190
    void Destroy();                                 // 0x1016de20
};
struct s_GNET_client {
    int m_id;
    int m_con;
    c_GAM_netConn *m_8;
    int _0c[2];
    float m_14;
    int _18[11];
    float m_44;
    int m_48;
    float m_4c;
};
extern s_GNET_client g_107bde00[32];
extern unsigned int g_107bddf8;
struct s_GAM_dwnld {
    void Exit();                                    // 0x101120b0
};
struct s_GAM_plugin {
    void Unload();                                  // 0x101112b0
};
extern s_GAM_dwnld g_1071d030;
extern s_GAM_plugin g_1071d050;
void GAM_Trace(const char *s);                      // 0x10003180

// STUB: GAME 0x1014c380 slot loop base register offset by 4
void GNET_SRV_Done()
{
    unsigned int i;
    for (i = 0; i < 3; i++) {
        for (unsigned int k = 0; k < g_107ad084[i].m_num; k++)
            g_107ad084[i].m_4[k].Reset();
        g_107ad084[i].m_num = 0;
        if (g_107ad084[i].m_4) {
            HeapFree(g_1077774c, 0, g_107ad084[i].m_4);
            g_107ad084[i].m_4 = 0;
        }
        if (g_107ad084[i].m_8) {
            g_107ad084[i].m_8->Reset();
            g_107ad084[i].m_8 = 0;
        }
        if (g_107ad084[i].m_8) {
            HeapFree(g_1077774c, 0, g_107ad084[i].m_8);
            g_107ad084[i].m_8 = 0;
        }
    }
    g_1071d030.Exit();
    g_1071d050.Unload();
    GAM_Trace("gnet3.1");
    g_107bdcd8.m_114 = 0;
    GAM_Trace("gnet3.2");
    GAM_Trace("gnet3.3");
    if (g_1020da90) {
        DestroyWindow(g_1020da90);
        g_1020da90 = 0;
    }
    GAM_Trace("gnet3.4");
    if (g_1020da80) {
        g_107c03b0 = 0;
        g_107c06b4 = 0;
        GAM_Trace("gnet3.5");
        COM_INFW_Create();
        COM_INFW_SetText("Closing NSP server");
        NSP_Server_Close();
        GAM_Trace("gnet3.6");
        COM_INFW_SetText("Closing Game");
        NET_CloseGame(g_1020da80);
        GAM_Trace("gnet3.7");
        COM_INFW_SetText("Closing connection : host");
        NET_CloseConnection(g_1020da80);
        COM_INFW_Release();
        g_1020da80 = 0;
        GAM_Trace("gnet3.8");
    }
    for (i = 0; i < g_107bddf8; i++) {
        if (g_107bde00[i].m_8) {
            g_107bde00[i].m_8->Close();
            if (g_107bde00[i].m_8) {
                delete g_107bde00[i].m_8;
                g_107bde00[i].m_8 = 0;
            }
            g_107bde00[i].m_8 = 0;
        }
    }
    GAM_Trace("gnet3.9");
    memset(&g_107bdcd8, 0, sizeof(g_107bdcd8));
}

#define V8(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7();
class c_GAM_iface {
public:
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void DrawTxt(float x, float y, int f, float sx, float sy, int col, char *s); // +0xf8
    virtual void DrawFmt(float x, float y, int f, float sx, float sy, int col, char *fmt, ...); // +0xfc
};
extern c_GAM_iface *g_1077748c;
extern int g_107c0f4c;
extern int g_106ad6c8;
extern int g_107cfc4c;
extern int g_107cfc50;

inline void GAM_DrawClientInfo()
{
    char buf[0x100];
    s_NetConnectionInfo info;
        int id;
        float q;
        if (g_107c0f4c) {
            id = g_107c0f4c;
            q = 0;
        } else {
            id = 0;
            if (g_107c0fa0 && g_107c0fa0->m_id) {
                id = g_107c0fa0->m_id;
                q = g_107c0fa0->m_2f98;
            }
        }
        if (id) {
        NET_GetConnectionInfo(g_1020da84, id, &info);
        sprintf(buf, "PlHandle: %d Sent: %d[guar:%d] Drop: %d Flow %d ping:%d q:%d cur_qual:%2.2f ", id, info.m_sent, info.m_guar, info.m_drop, info.m_flow, info.m_ping, info.m_q, q);
        g_1077748c->DrawTxt(10.0f, 400.0f, 1, 0.9f, 0.9f, -1, buf);
        }
}
inline void GAM_DrawServerInfo()
{
    char buf[0x100];
    s_NetConnectionInfo info;
    g_1077748c->DrawFmt(10.0f, 350.0f, 1, 0.9f, 0.9f, -1, "Use_LiveTime: %d InstantRecovery: %d GNET_MP_ItemNoDisappear: %d", g_106ad6c8, g_107cfc4c, g_107cfc50);
    unsigned int y = 366;
    for (unsigned int i = 0; i < g_107bddf8; i++) {
        char *name;
        s_GAM_mpPl *p = GAM_MpPl(g_107bde00[i].m_id);
        if (!p)
            name = "Dummy";
        else {
            if (!p->m_id || (p->m_10 != 1 && p->m_10 != 4))
                continue;
            name = p->m_name;
        }
        NET_GetConnectionInfo(g_1020da80, g_107bde00[i].m_id, &info);
        sprintf(buf, "%s [%d] : Sent: %d [guar:%d] Drop: %d Flow %d ping:%d q: %d cur_qual: %2.2f", name, g_107bde00[i].m_id, info.m_sent, info.m_guar, info.m_drop, info.m_flow, info.m_ping, info.m_q, g_107bde00[i].m_14);
        g_1077748c->DrawTxt(10.0f, (float)y, 1, 0.9f, 0.9f, -1, buf);
        y += 16;
    }
}

// STUB: GAME 0x10164e50 placement of the shared return
int GAM_DrawNetInfo()
{
    if (g_1020da7c != 2) {
    if (!g_1020da78) {
        GAM_DrawClientInfo();
        return 1;
    }
    GAM_DrawServerInfo();
    }
    return 1;
}

#pragma pack(push, 1)
struct s_GAM_msg2 { char m_type; char m_01; };
#pragma pack(pop)
extern s_GAM_msg2 g_107ad07e;
extern float g_107bf200;
extern unsigned int g_107bddfc;
extern int g_10777344;
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
// STUB: GAME 0x101657e0 register choice in the slot search loop
void GAM_WatchConns(float dt)
{
    s_NetConnectionInfo info;
    int lvl;
    g_107bf200 += dt;
    if (g_107bf200 < 0.9f)
        return;
    g_107bddfc = 0;
    for (unsigned int i = 0; i < g_107bddf8; i++) {
        for (unsigned int s = 0; s < 3; s++) {
            for (unsigned int k = 0; k < g_107ad084[s].m_num; k++) {
                if (g_107ad084[s].m_4[k].m_c == g_107bde00[i].m_id) {
                    g_107bde00[i].m_44 = 0;
                    g_107bde00[i].m_48 = 0;
                    goto next;
                }
            }
        }
        g_107bde00[i].m_4c += g_107bf200;
        if (g_107bde00[i].m_4c > 90.0f) {
            NET_GetConnectionInfo(g_1020da80, g_107bde00[i].m_id, &info);
            if (info.m_q > 2000) {
                g_107bde00[i].m_44 += g_107bf200;
                if (g_107bde00[i].m_44 > 5.0f) {
                    g_107bddfc++;
                    if (g_107bde00[i].m_44 > 90.0f)
                        lvl = 3;
                    else if (g_107bde00[i].m_44 > 45.0f)
                        lvl = 2;
                    else
                        lvl = 1;
                }
            } else {
                g_107bde00[i].m_44 = 0;
                lvl = 0;
            }
            if (lvl != g_107bde00[i].m_48) {
                g_107bde00[i].m_48 = lvl;
                g_107ad07e.m_type = 0x5f;
                g_107ad07e.m_01 = lvl;
                GAM_NetSend(g_107bde00[i].m_id, &g_107ad07e, 2, 2, 0);
            }
        }
next:;
    }
    if (g_107bddf8 > 1) {
        float r = (float)g_107bddfc / (float)(g_107bddf8 - 1);
        if (r > 0.9f)
            g_10777344 = 2;
        else if (r > 0.5f)
            g_10777344 = 1;
        else
            g_10777344 = 0;
    }
    g_107bf200 = 0;
}

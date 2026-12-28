// Multiplayer server: time step of one player (timers, ammo box, recover phases).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int e);

extern HANDLE g_1077774c;
extern int g_10777d28;
extern float g_10777f64;
extern int g_10777f6c;
extern char g_107ad6e0[];
extern char g_107cfc5c[];

inline float GAM_Rnd(float r) { return (rand() * 6.103701889514923e-05f - 1.0f) * r; }

inline void GAM_ConLog(char *text)
{
    SYSTEMTIME t;
    char buf[32];
    if (strlen(g_107cfc5c) > 0x30958)
        return;
    GetLocalTime(&t);
    sprintf(buf, "%02d:%02d:%02d.%03d: ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    strcat(g_107cfc5c, buf);
    strcat(g_107cfc5c, text);
    strcat(g_107cfc5c, "\n");
}

class s_GAM_PL_stats {
public:
    void Func_10192000();                           // 0x10192000
    void Limit()
    {
        m_10 = 190.0f;
        if (m_c > 190.0f)
            m_c = 190.0f;
    }
    int _00[2];
    float m_8;
    float m_c;
    float m_10;
};
class c_GAM_player {
public:
    void Resupply(int full, int extra);             // 0x10187fe0
    int _00;
    int m_4;
    int _08[0xb2];
    s_GAM_PL_stats *m_2d0;
};

class c_GAM_mpPl;
class c_GAM_srvInv {
public:
    void Update(float dt);                          // 0x10167eb0
    void DoReload(int slot, int b);                 // 0x10168190
    void Refill()
    {
        if (Alive()) {
            DoReload(1, 0);
            m_1d8 = 1;
            m_1d4 = 2.0f;
        }
    }
    int Alive();
    c_GAM_mpPl *m_0;
    int _04[0x74];
    float m_1d4;
    int m_1d8;
};
class c_GAM_mpView {
public:
    void Tick(float dt, c_GAM_mpPl *p);             // 0x1016bdc0
};
struct s_GAM_loadout { int m_0; unsigned int m_4; int m_8[20]; };

#pragma pack(push, 1)
struct s_GAM_msgHealth { unsigned char m_type; int m_id; float m_5; float m_9; };
struct s_GAM_msg2b { unsigned char m_type; unsigned char m_1; };
struct s_GAM_msgClass {
    unsigned char m_type;
    char _1;
    int m_id;
    int m_6;
    int _a;
    char m_e[0x40];
    char m_4e[20];
    char m_62[0x80];
};
struct s_GAM_msgRecover { unsigned char m_type; float m_1, m_5, m_9; float m_d; int _11[2]; };
struct s_GAM_msgRecTime { unsigned char m_type; float m_1; };
#pragma pack(pop)
extern s_GAM_msgHealth g_107ae9b8;
extern s_GAM_msg2b g_107ad07e;
extern s_GAM_msgClass g_107cfab0;
extern s_GAM_msgRecover g_107ad058;
extern s_GAM_msgRecTime g_107aed38;

int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800
int GNET_SRV_RecoverPlayer(int id, s_GAM_msgRecover *m); // 0x10151ee0
void GAM_101532e0(s_GAM_msgClass *m);               // 0x101532e0

struct s_GAM_spawn { float x, y, z; float m_rot; };
struct s_GAM_scrMsg { int m_0; int m_4; int m_8; int m_c; int m_10; float m_14; };

class c_GNET_script {
public:
    float RecoverTime(void *pl, int norecov)
    {
        if (!m_00)
            return 0.0f;
        s_GAM_scrMsg m;
        m.m_0 = 5;
        m.m_10 = 0;
        m.m_4 = (int)pl;
        m.m_8 = norecov;
        COM_EXCP_SetProc(0, 0x63d6ce);
        COM_EXCP_SetProc(7, 0x63d6ce);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6cf);
        COM_EXCP_SetProc(7, 0x63d6cf);
        if (!r)
            COM_message("c_GNET_script::LevelInit : %s", SCR_GetExecError(m_00));
        return m.m_14;
    }
    void RecoverPos(int side, s_GAM_spawn *s, void *pl)
    {
        if (m_00) {
            s_GAM_scrMsg m;
            m.m_0 = 6;
            m.m_10 = 0;
            m.m_4 = side;
            m.m_8 = (int)s;
            m.m_c = (int)pl;
            COM_EXCP_SetProc(0, 0x63d6d0);
            COM_EXCP_SetProc(7, 0x63d6d0);
            void *r = SCR_ExecScript(m_00, &m);
            COM_EXCP_SetProc(0, 0x63d6d1);
            COM_EXCP_SetProc(7, 0x63d6d1);
            s->z += 0.1f;
            if (!r)
                COM_message("c_GNET_script::LevelInit : %s", SCR_GetExecError(m_00));
        }
    }
    int m_00;
};
extern c_GNET_script g_107bdcd4;

class c_GAM_mpPl {
public:
    void TickHost(float dt);
    void Send(int rel, int all);                    // 0x101634e0

    int m_id;
    int _04[2];
    int m_c;
    int m_10;
    int m_14;
    int _18[2];
    unsigned int m_20;
    int _24;
    char m_name[0xcc];
    c_GAM_player *m_ply;            // +0xf4
    int _f8[5];
    int m_10c;
    unsigned int m_110;
    float m_114;
    int _118[0xb18];
    float m_2d78;
    int _2d7c[7];
    s_GAM_loadout *m_2d98;
    char m_2d9c[0x40];
    char m_2ddc[0x80];
    s_GAM_loadout *m_2e5c;
    char m_2e60[0x40];
    char m_2ea0[0x80];
    float m_2f20;
    float m_2f24;
    int _2f28[0x13];
    float m_2f74;
    float m_2f78;
    int _2f7c[0x1d];
    float m_2ff0;
    int _2ff4[3];
    float m_3000;
    float m_3004;
    int _3008[5];
    float m_301c;
    float m_3020;
    float m_3024;
    int _3028[2];
    c_GAM_mpView *m_3030;
    c_GAM_srvInv m_3034;
};
inline int c_GAM_srvInv::Alive() { return m_0 && m_0->m_ply && m_0->m_ply->m_4 != 3; }

// STUB: GAME 0x10157e60 the two "norecov" blocks are merged into one in the original (tail merging), all else equal
void c_GAM_mpPl::TickHost(float dt)
{
    s_GAM_spawn s;

    m_2f20 -= dt;
    COM_EXCP_SetProc(0, 0x12689);
    if (m_2f24 > 0.0f)
        m_2f24 += dt;
    if (m_2ff0 < -1.0f) {
        m_2ff0 += dt;
        if (m_2ff0 > -1.0f)
            m_2ff0 = -1.0f;
    } else
        m_3000 += dt;
    m_3004 -= dt;
    m_301c += dt;
    m_3020 -= dt;
    m_3024 -= dt;
    if (g_10777d28 == 1 && m_ply) {
        if (m_ply->m_2d0->m_8 > 190.0f) {
            m_ply->m_2d0->m_8 = 190.0f;
            m_ply->m_2d0->m_10 = 190.0f;
            if (m_ply->m_2d0->m_c > 190.0f)
                m_ply->m_2d0->m_c = 190.0f;
        }
        if (m_3030 && m_10 == 4)
            m_3030->Tick(dt, this);
    }
    if (m_2f74 > 0.0f) {
        m_2f74 -= dt;
        if (m_2f74 <= 0.0f) {
            COM_EXCP_SetProc(0, 0x1268a);
            if (m_ply)
                m_ply->m_2d0->Func_10192000();
            g_107ae9b8.m_type = 0x13;
            g_107ae9b8.m_id = m_id;
            g_107ae9b8.m_5 = m_ply->m_2d0->m_8;
            g_107ae9b8.m_9 = m_ply->m_2d0->m_c;
            GAM_1014b800(2, &g_107ae9b8, sizeof(g_107ae9b8), 1, 0);
        }
    }
    m_3034.Update(dt);
    COM_EXCP_SetProc(0, 0x1268b);
    if (m_2f78 > 0.0f) {
        m_2f78 -= dt;
        if (m_2f78 <= 0.0f) {
            COM_EXCP_SetProc(0, 0x1268c);
            if (m_ply)
                m_ply->Resupply(1, 0);
            g_107ad07e.m_type = 0x25;
            g_107ad07e.m_1 = 1;
            GAM_1014b800(m_id, &g_107ad07e, sizeof(g_107ad07e), 1, 0);
            m_3034.Refill();
        }
    }
    if (m_10 != 2) {
        COM_EXCP_SetProc(0, 0x1268d);
        if (m_20 >= 5 && m_20 <= 6) {
            m_2d78 -= dt;
            if (m_2d78 < 0.0f) {
                COM_EXCP_SetProc(0, 0x1268e);
                Send(0, 0);
                m_2d78 = GAM_Rnd(2.0f) + 10.0f;
            }
        }
    }
    COM_EXCP_SetProc(0, 0x1268f);
    if (g_10777f64 <= 0.0f && (m_c & 1)) {
        COM_EXCP_SetProc(0, 0x12690);
        COM_EXCP_SetProc(1, m_10c);
        switch (m_10c) {
        case 2:
            if (m_20 == 5) {
                sprintf(g_107ad6e0, "recover_phase=0, %d [%s]", m_id, m_name);
                GAM_ConLog(g_107ad6e0);
                m_10c = 0;
            }
            break;
        case 1:
            COM_EXCP_SetProc(0, 0x1269c);
            if (m_20 == 3 && m_110 != 3) {
                COM_EXCP_SetProc(0, 0x1269d);
                sprintf(g_107ad6e0, "recover_phase=1 norecov, %d [%s]", m_id, m_name);
                GAM_ConLog(g_107ad6e0);
                m_10c = 1;
                m_114 = g_107bdcd4.RecoverTime(this, 1);
                m_110 = m_20;
                goto send;
            }
            if (m_114 > 0.0f) {
                m_114 -= dt;
                if (m_114 <= 0.0f) {
                    int side;
                    sprintf(g_107ad6e0, "recover_phase=2, %d [%s] change: %d", m_id, m_name, m_2d98);
                    GAM_ConLog(g_107ad6e0);
                    m_10c = 2;
                    if (m_ply && !m_2d98 && m_2e5c) {
                        m_2d98 = m_2e5c;
                        strcpy(m_2d9c, m_2e60);
                        memcpy(m_2ddc, m_2ea0, sizeof(m_2ddc));
                        m_2e5c = 0;
                    }
                    if (m_2e5c) {
                        HeapFree(g_1077774c, 0, m_2e5c);
                        m_2e5c = 0;
                    }
                    if (m_2d98) {
                        COM_EXCP_SetProc(0, 0x1269e);
                        g_107cfab0.m_type = 0x1a;
                        strcpy(g_107cfab0.m_e, m_2d9c);
                        g_107cfab0.m_id = m_id;
                        g_107cfab0.m_6 = m_2d98->m_0;
                        COM_EXCP_SetProc(0, 0x1269f);
                        for (unsigned int i = 0; i < m_2d98->m_4; i++)
                            g_107cfab0.m_4e[i] = (char)m_2d98->m_8[i];
                        COM_EXCP_SetProc(0, 0x126a0);
                        memcpy(g_107cfab0.m_62, m_2ddc, sizeof(g_107cfab0.m_62));
                        COM_EXCP_SetProc(0, 0x126a1);
                        GAM_1014b800(2, &g_107cfab0, sizeof(g_107cfab0), 1, 0);
                        COM_EXCP_SetProc(0, 0x126a2);
                        GAM_101532e0(&g_107cfab0);
                        side = m_2d98->m_0;
                        COM_EXCP_SetProc(0, 0x126a3);
                        if (m_2d98) {
                            HeapFree(g_1077774c, 0, m_2d98);
                            m_2d98 = 0;
                        }
                    } else
                        side = m_14;
                    COM_EXCP_SetProc(0, 0x126a4);
                    g_107bdcd4.RecoverPos(side, &s, this);
                    memset(&g_107ad058, 0, sizeof(g_107ad058));
                    g_107ad058.m_1 = s.x;
                    g_107ad058.m_5 = s.y;
                    g_107ad058.m_9 = s.z;
                    g_107ad058.m_d = s.m_rot;
                    COM_EXCP_SetProc(0, 0x126a5);
                    GNET_SRV_RecoverPlayer(m_id, &g_107ad058);
                }
            }
            COM_EXCP_SetProc(0, 0x126a6);
            break;
        case 0:
            if (g_10777f6c)
                break;
            if (m_20 == 3) {
                sprintf(g_107ad6e0, "recover_phase=1 norecov, %d [%s]", m_id, m_name);
                GAM_ConLog(g_107ad6e0);
                m_10c = 1;
                m_114 = g_107bdcd4.RecoverTime(this, 1);
                m_110 = m_20;
                goto send;
            } else if (m_20 == 6) {
                sprintf(g_107ad6e0, "recover_phase=1 death, %d [%s]", m_id, m_name);
                GAM_ConLog(g_107ad6e0);
                m_10c = 1;
                m_114 = g_107bdcd4.RecoverTime(this, 0);
                m_110 = m_20;
            send:
                if (m_10 != 2 && (m_114 > 5.0f || m_114 < 0.0f)) {
                    g_107aed38.m_type = 0x27;
                    g_107aed38.m_1 = m_114;
                    GAM_1014b800(m_id, &g_107aed38, sizeof(g_107aed38), 1, 0);
                }
            }
            break;
        }
    }
    COM_EXCP_SetProc(0, 0x126bf);
}

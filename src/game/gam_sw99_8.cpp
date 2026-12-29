// Swarm worker 99: server: a new client joins; how often a player's state is sent to another one.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_NetAddress { int m_0, m_4; char *m_8; int m_c; };
__declspec(dllimport) unsigned int NET_GetClientAddress(void *net, void *id, s_NetAddress *a);
__declspec(dllimport) void COM_message(char *fmt, ...);

void GAM_10003180(const char *s, ...);              // 0x10003180
void GAM_SrvDlgUpdate();                            // 0x1014bf20

class c_GAM_link {
public:
    void Init(void *net, int id, int a);            // 0x10164c20
};
struct s_GAM_cln12 {
    int m_0, m_4;
    int m_8;                                        // c_GAM_link
    int _0c[2];
    float m_14;
    int _18[0xd];
    int m_4c;
};
typedef char sz_cln[sizeof(s_GAM_cln12) == 0x50 ? 1 : -1];
class c_GAM_evq {
public:
    void Call(int a);                               // 0x10112070
};
struct s_GAM_joinEv { int m_0, m_4, m_8; char *m_c; int m_10; };
struct s_GAM_joinMsg {
    int _00[2];
    int m_8;
    int m_c;
    unsigned char m_10;
    char _11[3];
    signed char m_14;
};

extern char g_107ad6e0[];
extern char g_107cfc5c[];
extern int g_107bddf8;
extern s_GAM_cln12 g_107bde00[];
extern int g_1020da80;
extern c_GAM_evq g_1071d050;

static __forceinline void GAM_SrvLog()
{
    if (strlen(g_107cfc5c) <= 0x30958) {
        SYSTEMTIME st;
        GetLocalTime(&st);
        char buf[0x20];
        sprintf(buf, "%02d:%02d:%02d.%03d: ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
        strcat(g_107cfc5c, buf);
        strcat(g_107cfc5c, g_107ad6e0);
        strcat(g_107cfc5c, "\n");
    }
}

struct s_GAM_clns12 {
    int m_num;
    int _04;
    s_GAM_cln12 m_c[1];
};

static __forceinline s_GAM_clns12 *GAM_Clns()
{
    return (s_GAM_clns12 *)&g_107bddf8;
}

static __forceinline void GAM_ClnName(int id, char *name)
{
    s_NetAddress a;
    memset(&a, 0, sizeof(a));
    a.m_0 = 0x10;
    a.m_8 = name;
    a.m_c = 0x80;
    unsigned int err = NET_GetClientAddress((void *)g_1020da80, (void *)id, &a);
    if (err != 0 && err != 0x10b && err != 0xa) {
        name[0] = 'X';
        name[1] = 0;
    }
}

// FUNCTION: GAME 0x1014e340
void GNET_SRV_AddClient(void *msg)
{
    s_GAM_joinMsg *m = (s_GAM_joinMsg *)msg;
    s_GAM_joinEv ev;
    char name[0x80];
    GAM_10003180("Add client: %d", m->m_8);
    sprintf(g_107ad6e0, "add cln: %d srvcon: %d", m->m_8, m->m_c);
    GAM_SrvLog();
    GAM_Clns()->m_c[GAM_Clns()->m_num].m_0 = m->m_8;
    GAM_Clns()->m_c[GAM_Clns()->m_num].m_4 = m->m_c;
    ((c_GAM_link *)&GAM_Clns()->m_c[GAM_Clns()->m_num].m_8)->Init((void *)g_1020da80, m->m_8, 1);
    GAM_Clns()->m_c[GAM_Clns()->m_num].m_4c = 0;
    GAM_Clns()->m_num++;
    ev.m_0 = 0x64;
    ev.m_4 = m->m_8;
    ev.m_8 = m->m_c;
    ev.m_c = name;
    if (m->m_10 & 1) {
        switch (m->m_14) {
        case 2:
            ev.m_10 = 2;
            break;
        default:
            ev.m_10 = 0;
            break;
        }
    } else {
        switch (m->m_14) {
        case 2:
            COM_message("Join logic error");
            break;
        }
        ev.m_10 = 1;
    }
    GAM_ClnName(m->m_8, name);
    g_1071d050.Call((int)&ev);
    GAM_SrvDlgUpdate();
}

struct s_GAM_cam { int _00[5]; float m_14; };
class c_GAM_drv7 {
public:
#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();
    VT10(0) VT10(1)
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_cam *GetCam();                    // +0x70
#undef VT10
};
extern c_GAM_drv7 *g_1077748c;

class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    void GetDir(c_Vector3 *d, float a, int b);      // 0x1018c930
};

class c_GAM_netPl4 {
public:
    float Interval(c_GAM_netPl4 *o);                // 0x10154970

    int m_id;
    int _04[2];
    unsigned char m_c;
    char _0d[3];
    int _10[4];
    int m_20;                                       // +0x20
    int _24[0x34];
    c_GAM_player *m_ply;                            // +0xf4
};

static __forceinline s_GAM_cln12 *GNET_FindClient(int id)
{
    for (unsigned int i = 0; i < (unsigned int)g_107bddf8; i++)
        if (g_107bde00[i].m_0 == id)
            return &g_107bde00[i];
    COM_message("GNET_FindClient(%d) failed", id);
    return 0;
}

// STUB: GAME 0x10154970 x87 order of the vector code
float c_GAM_netPl4::Interval(c_GAM_netPl4 *o)
{
    float t;
    if (o->m_c & 0x20)
        t = 100.0f;
    else {
        switch (o->m_20) {
        case 5:
        case 6:
            t = 1.0f;
            break;
        default:
            t = 5.0f;
            goto done;
        }
    }
    if (m_20 == 5 && m_ply && o->m_ply) {
        c_Vector3 p1 = m_ply->Get_d0();
        c_Vector3 p2 = o->m_ply->Get_d0();
        float dx = p1.x - p2.x;
        float dy = p1.y - p2.y;
        float dz = p1.z - p2.z;
        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
        if (dist > g_1077748c->GetCam()->m_14)
            t *= 30.0f;
        else if (dist > 20.0f) {
            c_Vector3 dir;
            m_ply->GetDir(&dir, 0.0f, 0);
            c_Vector3 d;
            d.x = p2.x - p1.x;
            d.y = p2.y - p1.y;
            d.z = p2.z - p1.z;
            c_Vector3 v = d;
            float len = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
            if (len > 0.0f) {
                float k = 1.0f / len;
                v.x = d.x * k;
                v.y = d.y * k;
                v.z = d.z * k;
            }
            if (dir.y * v.y + dir.z * v.z + dir.x * v.x < 0.0f)
                t *= 3.0f;
            else if (dist > 40.0f)
                t *= 2.0f;
        }
    }
done:
    s_GAM_cln12 *c = GNET_FindClient(m_id);
    if (c)
        return 1.0f / (15.0f - c->m_14 * 8.0f) * t;
    return 0.25f * t;
}

// Swarm 14, part 4: HUD control names, digit texture coordinates, tail chain init, menu shutdown.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
__declspec(dllimport) void COM_message(char *fmt, ...);

// ---- control names
struct s_INP_UniControl { unsigned int m_0; };
__declspec(dllimport) int INP_UC_GetNameW(s_INP_UniControl *c, unsigned long a, unsigned short *out, unsigned long n);
extern unsigned int g_10777b90[];
extern unsigned short g_1076336c[];

// FUNCTION: GAME 0x10112ac0
unsigned short *GAM_HUD_GetTextByID(unsigned int key)
{
    switch (key) {
    case 1: key = g_10777b90[0]; break;
    case 2: key = g_10777b90[1]; break;
    case 3: key = g_10777b90[2]; break;
    case 4: key = g_10777b90[3]; break;
    case 5: key = g_10777b90[4]; break;
    case 6: key = g_10777b90[5]; break;
    case 7: key = g_10777b90[6]; break;
    case 8: key = g_10777b90[7]; break;
    case 9: key = g_10777b90[8]; break;
    case 10: key = g_10777b90[9]; break;
    case 11: key = g_10777b90[10]; break;
    case 12: key = g_10777b90[11]; break;
    case 13: key = g_10777b90[12]; break;
    case 14: key = g_10777b90[13]; break;
    case 15: key = g_10777b90[14]; break;
    case 16: key = g_10777b90[15]; break;
    case 17: key = g_10777b90[18]; break;
    case 18: key = g_10777b90[19]; break;
    case 19: key = g_10777b90[20]; break;
    case 20: key = g_10777b90[21]; break;
    case 48: key = g_10777b90[23]; break;
    case 47: key = g_10777b90[24]; break;
    case 21: key = g_10777b90[22]; break;
    case 22: key = g_10777b90[25]; break;
    case 24: key = g_10777b90[31]; break;
    case 25: key = g_10777b90[32]; break;
    case 26: key = g_10777b90[48]; break;
    case 27: key = g_10777b90[37]; break;
    case 28: key = g_10777b90[38]; break;
    case 29: key = g_10777b90[39]; break;
    case 30: key = g_10777b90[40]; break;
    case 31: key = g_10777b90[41]; break;
    case 32: key = g_10777b90[42]; break;
    case 33: key = g_10777b90[43]; break;
    case 34: key = g_10777b90[44]; break;
    case 35: key = g_10777b90[45]; break;
    case 36: key = g_10777b90[46]; break;
    case 37: key = g_10777b90[47]; break;
    case 38: key = g_10777b90[33]; break;
    case 39: key = g_10777b90[34]; break;
    case 40: key = g_10777b90[35]; break;
    case 41: key = g_10777b90[36]; break;
    case 42: key = g_10777b90[56]; break;
    case 43: key = g_10777b90[57]; break;
    case 44: key = g_10777b90[58]; break;
    case 45: key = g_10777b90[59]; break;
    case 46: key = g_10777b90[60]; break;
    default:
        COM_message("GAM_HUD_GetTextByID(%d) failed", key);
        return NULL;
    }
    INP_UC_GetNameW((s_INP_UniControl *)&key, 0, g_1076336c, 0x3f);
    return g_1076336c;
}

// ---- texture coordinates of seven quads
struct s_GAM_uv { float u, v; };
extern s_GAM_uv g_106acd70[7][6];

// FUNCTION: GAME 0x100a7f20
void GAM_InitQuadUv()
{
    g_106acd70[0][0].u = 0.0f;
    g_106acd70[0][0].v = 0.6774f;
    g_106acd70[0][1].u = 0.0f;
    g_106acd70[0][1].v = 0.0f;
    g_106acd70[0][2].u = 0.0745f;
    g_106acd70[0][2].v = 0.0f;
    g_106acd70[0][3].u = 0.0f;
    g_106acd70[0][3].v = 0.6774f;
    g_106acd70[0][4].u = 0.0745f;
    g_106acd70[0][4].v = 0.0f;
    g_106acd70[0][5].u = 0.0745f;
    g_106acd70[0][5].v = 0.6774f;
    g_106acd70[1][0].u = 0.0794f;
    g_106acd70[1][0].v = 0.6774f;
    g_106acd70[1][1].u = 0.0794f;
    g_106acd70[1][1].v = 0.0f;
    g_106acd70[1][2].u = 0.1529f;
    g_106acd70[1][2].v = 0.0f;
    g_106acd70[1][3].u = 0.0794f;
    g_106acd70[1][3].v = 0.6774f;
    g_106acd70[1][4].u = 0.1529f;
    g_106acd70[1][4].v = 0.0f;
    g_106acd70[1][5].u = 0.1529f;
    g_106acd70[1][5].v = 0.6774f;
    g_106acd70[2][0].u = 0.1579f;
    g_106acd70[2][0].v = 0.6774f;
    g_106acd70[2][1].u = 0.1579f;
    g_106acd70[2][1].v = 0.0f;
    g_106acd70[2][2].u = 0.2313f;
    g_106acd70[2][2].v = 0.0f;
    g_106acd70[2][3].u = 0.1579f;
    g_106acd70[2][3].v = 0.6774f;
    g_106acd70[2][4].u = 0.2313f;
    g_106acd70[2][4].v = 0.0f;
    g_106acd70[2][5].u = 0.2313f;
    g_106acd70[2][5].v = 0.6774f;
    g_106acd70[3][0].u = 0.2392f;
    g_106acd70[3][0].v = 0.6774f;
    g_106acd70[3][1].u = 0.2392f;
    g_106acd70[3][1].v = 0.0f;
    g_106acd70[3][2].u = 0.3098f;
    g_106acd70[3][2].v = 0.0f;
    g_106acd70[3][3].u = 0.2392f;
    g_106acd70[3][3].v = 0.6774f;
    g_106acd70[3][4].u = 0.3098f;
    g_106acd70[3][4].v = 0.0f;
    g_106acd70[3][5].u = 0.3098f;
    g_106acd70[3][5].v = 0.6774f;
    g_106acd70[4][0].u = 0.3176f;
    g_106acd70[4][0].v = 0.6774f;
    g_106acd70[4][1].u = 0.3176f;
    g_106acd70[4][1].v = 0.0f;
    g_106acd70[4][2].u = 0.3882f;
    g_106acd70[4][2].v = 0.0f;
    g_106acd70[4][3].u = 0.3176f;
    g_106acd70[4][3].v = 0.6774f;
    g_106acd70[4][4].u = 0.3882f;
    g_106acd70[4][4].v = 0.0f;
    g_106acd70[4][5].u = 0.3882f;
    g_106acd70[4][5].v = 0.6774f;
    g_106acd70[5][0].u = 0.396f;
    g_106acd70[5][0].v = 0.6774f;
    g_106acd70[5][1].u = 0.396f;
    g_106acd70[5][1].v = 0.0f;
    g_106acd70[5][2].u = 0.4666f;
    g_106acd70[5][2].v = 0.0f;
    g_106acd70[5][3].u = 0.396f;
    g_106acd70[5][3].v = 0.6774f;
    g_106acd70[5][4].u = 0.4666f;
    g_106acd70[5][4].v = 0.0f;
    g_106acd70[5][5].u = 0.4666f;
    g_106acd70[5][5].v = 0.6774f;
    g_106acd70[6][0].u = 0.4745f;
    g_106acd70[6][0].v = 0.6774f;
    g_106acd70[6][1].u = 0.4745f;
    g_106acd70[6][1].v = 0.0f;
    g_106acd70[6][2].u = 0.545f;
    g_106acd70[6][2].v = 0.0f;
    g_106acd70[6][3].u = 0.4745f;
    g_106acd70[6][3].v = 0.6774f;
    g_106acd70[6][4].u = 0.545f;
    g_106acd70[6][4].v = 0.0f;
    g_106acd70[6][5].u = 0.545f;
    g_106acd70[6][5].v = 0.6774f;
}

// ---- chain
struct s_GAM_anH { int _00[2]; float m_8; unsigned int m_c; };
struct s_GAM_an { int _00[2]; s_GAM_anH **m_8; };
struct s_GAM_chain {
    c_Vector3 m_pts[21];
    c_Vector3 m_fc, m_108, m_114, m_120, m_12c;
    s_GAM_an *m_138;
    float m_13c, m_140;
    c_Vector3 m_144;
    float m_150;
    int m_154, m_158, m_15c;
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Cross(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.z * b.y - a.y * b.z;
    r.y = a.x * b.z - a.z * b.x;
    r.z = a.y * b.x - a.x * b.y;
    return r;
}
inline float V_LenF(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline void V_Normalize(c_Vector3 &v)
{
    float l = V_LenF(v.x, v.y, v.z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v.x *= l;
        v.y *= l;
        v.z *= l;
    }
}
inline float GAM_AnimRate(s_GAM_an *a) { return (*a->m_8)->m_c / (*a->m_8)->m_8; }

inline float GAM_RndTo(float f) { return f * ((rand() % 1001) * 0.001f); }

// FUNCTION: GAME 0x100bc780
int GAM_ChainInit(s_GAM_chain *o, c_Vector3 *p, int kind, s_GAM_an *anim)
{
    if (kind < 0 || kind >= 2)
        return -1;
    o->m_pts[0] = *p;
    for (int i = 0; i < 20; i++)
        o->m_pts[i + 1] = p[i];
    o->m_fc = V_Sub(o->m_pts[2], o->m_pts[1]);
    V_Normalize(o->m_fc);
    o->m_108 = *p;
    o->m_114 = *p;
    o->m_138 = anim;
    o->m_13c = 0;
    o->m_140 = GAM_AnimRate(anim);
    o->m_120 = V_Sub(o->m_pts[2], o->m_pts[1]);
    V_Normalize(o->m_120);
    o->m_12c.x = -o->m_120.y;
    o->m_12c.y = o->m_120.x;
    o->m_12c.z = 0;
    o->m_12c = V_Cross(o->m_12c, o->m_120);
    V_Normalize(o->m_12c);
    o->m_144.x = 0;
    o->m_144.y = 0;
    o->m_144.z = 0;
    o->m_150 = GAM_RndTo(o->m_140);
    o->m_154 = 1;
    o->m_15c = 1;
    o->m_158 = kind;
    return 0;
}

// ---- menu shutdown
struct s_SNDS_PlayerParams { unsigned long m_0, m_4; };
__declspec(dllimport) int SNDS_Music_StopFade(unsigned long a, unsigned long t);
__declspec(dllimport) int SNDS_Player_SetParams(unsigned long a, s_SNDS_PlayerParams *p);
__declspec(dllimport) void SNDS_DoTick();
__declspec(dllimport) int SNDS_Player_RenderFrame(unsigned long a);
__declspec(dllimport) int SNDS_Music_Stop(unsigned long a);
__declspec(dllimport) int SNDS_Player_Destroy(unsigned long a);
__declspec(dllimport) int SNDS_SetEnvironment(unsigned long a, unsigned long b, float c);
__declspec(dllimport) int SNDS_SetHearableRatio(float a);
__declspec(dllimport) int SNDS_Music_UnPauseAll(unsigned long t);
__declspec(dllimport) int SCR_DeleteScript(int h);
class c_GAM_music {
public:
    ~c_GAM_music();                                 // 0x10110d60
    int Play(int ms);                               // 0x10110f00
};
class c_GAM_uniPage { public: virtual ~c_GAM_uniPage(); };
class c_GAM_winR { public: void Release(); };       // 0x100018a0
class c_GAM_font { public: int Release(); };        // 0x100054f0
extern int g_1071bbd8, g_1071bae0, g_1071bbd0, g_1071bbc8, g_1071bb34, g_1071bb68;
extern unsigned int g_1071bb88;
extern unsigned int g_1071bbd4;
extern unsigned long g_1071bbac, g_1071bb64, g_1071baf4, g_1071baf8;
extern float g_1071bacc, g_1071bad0;
extern int *g_1071bbb4;
extern void *g_1071bb00;
extern c_GAM_music *g_1071baac, *g_1071bb6c;
extern c_GAM_uniPage *g_1071bbc0, *g_1071bbc4;
extern c_GAM_winR *g_1071bad4;
extern c_GAM_font *g_1071bac8, *g_1071bb5c;
unsigned int GAM_GetTime();                         // 0x10023a30
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_100e3e50();                                // 0x100e3e50
void GAM_100eacb0();                                // 0x100eacb0
int GAM_HashFree(void *h, int a, int b);            // 0x10023cb0
void GAM_100011b0();                                // 0x100011b0

static __forceinline void DEL_PAGE(c_GAM_uniPage *&p)
{
    if (p) {
        delete p;
        p = NULL;
    }
}

// FUNCTION: GAME 0x100e64c0
void GAM_MenuShutdown()
{
    if (!g_1071bbd8)
        return;
    int fade, t;
    if (g_1071bbb4 && *g_1071bbb4 == 0x18) {
        t = 1200;
        fade = 1200;
    } else {
        t = 480;
        fade = 460;
        if (!g_1071bae0)
            fade = 1500;
    }
    if (g_1071bbd0) {
        g_1071bbd4 |= 0x20;
        if (g_1071bbd4 & 1)
            SNDS_Music_StopFade(g_1071bbac, fade);
        if (g_1071bbd4 & 2) {
            g_1071bbd4 &= ~2;
            delete g_1071baac;
            g_1071baac = g_1071bb6c;
            g_1071baac->Play(t);
        }
    }
    unsigned int end = GAM_GetTime() + t;
    s_SNDS_PlayerParams p;
    GAM_ZeroMem(&p, sizeof(p));
    p.m_4 = t;
    p.m_0 = 0x1e;
    SNDS_Player_SetParams(g_1071bb64, &p);
    while (end > GAM_GetTime()) {
        Sleep(10);
        SNDS_DoTick();
        if (g_1071bb64 != -1)
            SNDS_Player_RenderFrame(g_1071bb64);
        GAM_100e3e50();
    }
    switch (g_1071bb88) {
    case 2:
        GAM_100eacb0();
        break;
    case 13:
        Sleep(0);
        break;
    case 19:
        DEL_PAGE(g_1071bbc0);
        DEL_PAGE(g_1071bbc4);
        SCR_DeleteScript(g_1071bbc8);
        break;
    case 0x14:
        DEL_PAGE(g_1071bbc0);
        SCR_DeleteScript(g_1071bbc8);
        break;
    case 0x15:
        DEL_PAGE(g_1071bbc0);
        SCR_DeleteScript(g_1071bbc8);
        break;
    case 0x16:
        DEL_PAGE(g_1071bbc0);
        SCR_DeleteScript(g_1071bbc8);
        break;
    case 0x17:
        DEL_PAGE(g_1071bbc0);
        SCR_DeleteScript(g_1071bbc8);
        break;
    case 0x19:
        DEL_PAGE(g_1071bbc0);
        SCR_DeleteScript(g_1071bbc8);
        break;
    case 0x18:
        DEL_PAGE(g_1071bbc0);
        SCR_DeleteScript(g_1071bbc8);
        break;
    case 0x1a:
        DEL_PAGE(g_1071bbc0);
        SCR_DeleteScript(g_1071bbc8);
        break;
    case 0xffff:
        DEL_PAGE(g_1071bbc0);
        SCR_DeleteScript(g_1071bbc8);
        break;
    case 0x1b:
        DEL_PAGE(g_1071bbc0);
        SCR_DeleteScript(g_1071bbc8);
        break;
    default:
        return;
    }
    if (g_1071bbd0) {
        GAM_HashFree(g_1071bb00, 1, 0);
        g_1071bbd4 |= 0x20;
        if (g_1071bbd4 & 1)
            SNDS_Music_Stop(g_1071bbac);
        if (g_1071baac)
            delete g_1071baac;
        if (g_1071bbd4 & 2) {
            if (g_1071bb6c)
                delete g_1071bb6c;
            g_1071bb6c = NULL;
            if (g_1071baac) {
                delete g_1071baac;
                g_1071baac = NULL;
            }
        }
        g_1071bbd0 = 0;
    }
    SNDS_Player_Destroy(g_1071bb64);
    if (g_1071bb34)
        SNDS_SetEnvironment(g_1071baf4, g_1071baf8, g_1071bacc);
    SNDS_SetHearableRatio(g_1071bad0);
    if (g_1071bb68)
        SNDS_Music_UnPauseAll(1000);
    g_1071bad4->Release();
    if (g_1071bac8)
        g_1071bac8->Release();
    if (g_1071bb5c)
        g_1071bb5c->Release();
    GAM_100011b0();
    g_1071bb88 = 0;
}

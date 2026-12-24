#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned int NET_JoinPlayerAsync(void *srv, void **id, unsigned long a, unsigned long b,
                                                       void *data, unsigned long size);
void GAM_101d75d8(unsigned short *d, const unsigned short *s);      // 0x101d75d8

struct s_GAM_plW;
struct s_GAM_plParW {
    int m_0;
    int m_4;                    // team
    int m_8, m_c, m_10;
    int m_14;
    char *m_18;                 // name
    unsigned short *m_1c;       // wide name
    char *m_20;
    int m_24;                   // icon name
    int *m_28;
    int m_2c[20];
    unsigned int m_7c;          // number of pairs
    char **m_80;
    int _84[16];
};

struct s_GAM_plPair66 {
    char *m_0;
    char *m_4;
};

struct s_GAM_plNew66 {
    int m_0;
    void *m_4;
    int _08;
    int m_c;
    int m_10, m_14, m_18, m_1c;
    int _20;
    int *m_24;
    char m_28[0x20];
    unsigned short m_48[0x20];
    char m_88[0x48];
    char m_d0[0x20];
    int m_f0;
    unsigned char _f4[0x264 - 0xf4];
    float m_264;
    float m_268;
    unsigned char _26c[0x2d28 - 0x26c];
    float m_2d28[20];
    unsigned char _2d78[0x2d8c - 0x2d78];
    unsigned int m_2d8c;
    s_GAM_plPair66 *m_2d90;
    int m_2d94;
    unsigned char _2d98[0x2f28 - 0x2d98];
    int m_2f28[8];
    int m_2f48[8];
    unsigned char _2f68[0x32e4 - 0x2f68];
};

struct s_GAM_evC8 {
    int m_0;
    int m_4, m_8, m_c, m_10, m_14, m_18;
    unsigned int m_1c;
    char *m_20;
    char *m_24;
    int _28[30];
};

class c_GAM_cb {
public:
    void Call(int a);                               // 0x10112070
};
extern c_GAM_cb g_1071d050;

class c_GAM_drv66i {
public:
#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();
    VT10(0) VT10(1) VT10(2) VT10(3) VT10(4) VT10(5) VT10(6) VT10(7) VT10(8) VT10(9)
    virtual void V100();
    virtual void V101();
    virtual int LoadTex(char *name, int fmt);       // +0x198
#undef VT10
};
extern c_GAM_drv66i *g_1077748c;
extern HANDLE g_1077774c;
extern s_GAM_plNew66 *g_107ae9c8[64];
extern int g_1020da78[];
extern void *g_1020da84;
extern unsigned int g_107ae998;
extern int *g_107c0fa0;

inline s_GAM_plNew66 **GAM_FreePlayer66()
{
    for (unsigned int i = 0; i < 64; i++)
        if (!g_107ae9c8[i])
            return &g_107ae9c8[i];
    COM_message("GNET_GetFreePlayer failed");
    return 0;
}

#define GAM_RND01() ((float)rand() * (1.0f / 32767.0f))

// STUB: GAME 0x1014d2e0 two locals swapped and scheduling, logic complete
s_GAM_plW *GAM_PL_Create(s_GAM_plParW *p, int a)
{
    s_GAM_plNew66 **slot = GAM_FreePlayer66();
    if (!slot)
        return 0;

    s_GAM_evC8 ev;
    ev.m_0 = 0xc8;
    ev.m_4 = a;
    ev.m_8 = (int)p->m_18;
    ev.m_c = p->m_8;
    ev.m_10 = p->m_c;
    ev.m_14 = p->m_10;
    ev.m_18 = (int)p->m_20;
    ev.m_1c = p->m_7c;
    if (p->m_7c > 0) {
        ev.m_20 = p->m_80[0];
        ev.m_24 = p->m_80[1];
    } else {
        ev.m_20 = 0;
        ev.m_24 = 0;
    }
    g_1071d050.Call((int)&ev);

    void *id;
    if (!a) {
        unsigned long flags;
        unsigned char team;
        switch (p->m_4) {
        default:
            COM_message("GNET_CreateLocalPlayer(), error : %d", p->m_4);
        case 1:
            flags = 0;
            team = 1;
            break;
        case 2:
            flags = 1;
            team = 2;
            break;
        }
        g_107ae998 = NET_JoinPlayerAsync(g_1020da84, &id, flags, g_1020da78[0] != 0, &team, 1);
        if (g_107ae998 && g_107ae998 != 0x10b && g_107ae998 != 0xa) {
            COM_message("NET_JoinPlayerAsync failed");
            return 0;
        }
    } else
        id = 0;

    s_GAM_plNew66 *pl = (s_GAM_plNew66 *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_plNew66));
    *slot = pl;
    memset(pl, 0, sizeof(s_GAM_plNew66));
    if (p->m_4 == 1)
        g_107c0fa0 = (int *)pl;

    pl->m_268 = GAM_RND01() * 2.5f + 0.4f;
    float r1 = GAM_RND01();
    pl->m_264 = (float)rand() + r1;         // the original does not scale this one
    for (int i = 0; i < 20; i++)
        pl->m_2d28[i] = pl->m_268 * pl->m_264;

    pl->m_c = p->m_0;
    if (!p->m_20[0])
        pl->m_c |= 0x20;
    pl->m_10 = p->m_4;
    pl->m_14 = p->m_8;
    pl->m_18 = p->m_c;
    pl->m_1c = p->m_10;
    pl->m_4 = id;
    pl->m_0 = a;
    pl->m_24 = p->m_28;
    if (pl->m_24)
        pl->m_24[0x18]++;
    pl->m_2d94 = p->m_14;

    char *name = p->m_18;
    char *src = "Player";
    if (name) {
        for (char *s = name; *s; s++) {
            if ((*s >= 'A' && *s <= 'Z') || (*s >= 'a' && *s <= 'z')) {
                src = name;
                break;
            }
        }
    }
    strcpy(pl->m_28, src);
    GAM_101d75d8(pl->m_48, p->m_1c);
    strcpy(pl->m_88, p->m_20);
    if (p->m_24) {
        char buf[256];
        strcpy(pl->m_d0, (char *)p->m_24);
        sprintf(buf, "g\\characters\\icons\\%s", p->m_24);
        pl->m_f0 = g_1077748c->LoadTex(buf, 9);
    }
    for (int j = 0; j < 20; j++)
        pl->m_2d28[j] = ((float)(unsigned int)p->m_2c[j] + pl->m_264) * pl->m_268;
    memcpy(pl->m_2f28, p->_84, sizeof(pl->m_2f28));
    memcpy(pl->m_2f48, p->_84 + 8, sizeof(pl->m_2f48));

    pl->m_2d8c = p->m_7c;
    if (p->m_7c) {
        pl->m_2d90 = (s_GAM_plPair66 *)HeapAlloc(g_1077774c, 0, p->m_7c * sizeof(s_GAM_plPair66));
        for (unsigned int k = 0; k < pl->m_2d8c; k++) {
            unsigned int len = strlen(p->m_80[k * 2]) + 1;
            pl->m_2d90[k].m_0 = (char *)HeapAlloc(g_1077774c, 0, len);
            memcpy(pl->m_2d90[k].m_0, p->m_80[k * 2], len);
            len = strlen(p->m_80[k * 2 + 1]) + 1;
            pl->m_2d90[k].m_4 = (char *)HeapAlloc(g_1077774c, 0, len);
            memcpy(pl->m_2d90[k].m_4, p->m_80[k * 2 + 1], len);
        }
    } else
        pl->m_2d90 = 0;
    return (s_GAM_plW *)pl;
}

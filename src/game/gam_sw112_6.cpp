// Respawn point colours, server cheat log and cheat reports.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct _parsed_buffer_t { int _00[0x86]; };
__declspec(dllimport) int COM_IFB_Init(_parsed_buffer_t *p, char *name);
__declspec(dllimport) int COM_IFB_GetNumGroups(_parsed_buffer_t *p);
__declspec(dllimport) int COM_IFB_GetNthGroup(_parsed_buffer_t *p, int i, char *out, int len);
__declspec(dllimport) int COM_IFB_GetGroupKeyNthParam(_parsed_buffer_t *p, const char *group, const char *key, int n,
                                                      char *out, int len);
__declspec(dllimport) void COM_IFB_Release(_parsed_buffer_t *p);
extern int g_10230270;                              // number of entries
extern int *g_10230274;                             // id of each
extern unsigned long *g_10230278;                   // colour of each
extern HANDLE g_1077774c;

__forceinline void ED_FreeRespawn()
{
    if (g_10230274) {
        HeapFree(g_1077774c, 0, g_10230274);
        g_10230274 = 0;
    }
    if (g_10230278) {
        HeapFree(g_1077774c, 0, g_10230278);
        g_10230278 = 0;
    }
}

inline int ED_RespawnColor(_parsed_buffer_t *pb, char *group, int k, char *val)
{
    if (!COM_IFB_GetGroupKeyNthParam(pb, group, "color", k, val, 0x31))
        return 0xff;
    return atoi(val);
}

static __forceinline int ED_SetRespawnNum(int n)
{
    if (g_10230270 == n)
        return 1;
    if (n < 0)
        return 0;
    if (n == 0) {
        if (g_10230270 > 0)
            ED_FreeRespawn();
        return 1;
    }
    int *a = (int *)HeapAlloc(g_1077774c, 0, n * 4);
    if (!a)
        return 0;
    unsigned long *b = (unsigned long *)HeapAlloc(g_1077774c, 0, n * 4);
    if (!b) {
        HeapFree(g_1077774c, 0, a);
        return 0;
    }
    if (g_10230270 > 0)
        ED_FreeRespawn();
    g_10230270 = n;
    g_10230274 = a;
    g_10230278 = b;
    return 1;
}

static __forceinline int ED_ReadRespawn(char *file)
{
    _parsed_buffer_t pb;
    if (!COM_IFB_Init(&pb, file))
        return 0;
    int n = COM_IFB_GetNumGroups(&pb);
    if (!ED_SetRespawnNum(n)) {
        COM_IFB_Release(&pb);
        return 0;
    }
    for (int i = 0; i < n; i++) {
        char name[0x80];
        char val[0x34];
        COM_IFB_GetNthGroup(&pb, i, name, 0x7f);
        if (COM_IFB_GetGroupKeyNthParam(&pb, name, "ID", 0, val, 0x31)) {
            g_10230274[i] = atoi(val);
            int r = ED_RespawnColor(&pb, name, 0, val);
            int g = ED_RespawnColor(&pb, name, 1, val);
            int b = ED_RespawnColor(&pb, name, 2, val);
            g_10230278[i] = ((((r | 0x4400) << 8) | g) << 8) | b;
        }
    }
    COM_IFB_Release(&pb);
    return 1;
}

// FUNCTION: GAME 0x10068b80
void ED_LoadRespawnColors()
{
    ED_ReadRespawn("dev\\editor\\respawn_points.ini");
}

// ---- cheat log -----------------------------------------------------------
#pragma pack(push, 1)
struct s_GAM_cheatRec {
    unsigned char m_0;                              // length
    unsigned char m_1;                              // type, first byte of the message
    unsigned char m_2[0x31];
};
struct s_GAM_cheatEnt {
    int m_0;                                        // player id
    char m_4[0x10];                                 // name
    unsigned short m_14[7];                         // invalid messages
    unsigned short _22;
    unsigned int m_24;                              // records used
    s_GAM_cheatRec m_28[10];
    unsigned char _226[2];
};
#pragma pack(pop)

class c_GAM_srvInfo {
public:
    int Write(char *file);                          // 0x1014a190
    unsigned int m_0;                               // entries
    unsigned int m_4;                               // oldest one of the ring
    s_GAM_cheatEnt m_8[200];
};

// FUNCTION: GAME 0x1014a190
int c_GAM_srvInfo::Write(char *file)
{
    SetFileAttributesA(file, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen(file, "wt");
    if (!f)
        return 0;
    fprintf(f, "players: %d\n", m_0);
    unsigned int start = m_0 < 200 ? 0 : m_4;
    unsigned int i = start;
    if (m_0) {
        do {
            s_GAM_cheatEnt *e = &m_8[i];
            fprintf(f, "\n%d) %s\n", e->m_0, e->m_4);
            fprintf(f, " invmsl: ");
            for (unsigned int k = 0; k < 7; k++) {
                if (k > 0)
                    fprintf(f, ", ");
                fprintf(f, "%d", e->m_14[k]);
            }
            fprintf(f, "\n");
            fprintf(f, " cheates: %d\n", e->m_24);
            for (unsigned int j = 0; j < e->m_24; j++) {
                s_GAM_cheatRec *r = &e->m_28[j];
                unsigned char *d = r->m_2;
                fprintf(f, "%d) %d", j, r->m_1);
                switch (r->m_1) {
                case 2:
                    fprintf(f, "  sp: %2.2f  mt: %2.4f", *(float *)d, *(float *)(d + 4));
                    break;
                case 4: {
                    fprintf(f, "  tmis: %d weaps:", d[0]);
                    for (unsigned int w = 0; w < 10; w++)
                        fprintf(f, " %d", d[w + 1]);
                    break;
                }
                case 5:
                    fprintf(f, "  index: %d tw: %d  magsize: %d", d[0], d[1], d[2]);
                    break;
                case 6:
                    fprintf(f, "  w4: %d", d[0]);
                    break;
                case 7:
                    fprintf(f, "  w5: %d", d[0]);
                    break;
                case 8:
                    fprintf(f, "  w8: %d", d[0]);
                    break;
                case 20:
                case 21:
                    fprintf(f, "  cl:%d sl:%d ow:%d nw:%d", d[0], d[1], d[2], d[3]);
                    break;
                }
                fprintf(f, "\n");
            }
            if (++i == 200)
                i = 0;
        } while (i != start && i < m_0);
    }
    fclose(f);
    return 1;
}

// ---- cheat report ---------------------------------------------------------
struct s_GAM_evCheat {
    int m_0;
    int m_4;                                        // player
    int m_8;                                        // length
    int m_c;                                        // what to do
    unsigned int m_10;                              // hours of the ban
    void *m_14;                                     // message
    int m_18;
};
class c_GAM_cb {
public:
    void Call(s_GAM_evCheat *a);                   // 0x10112070
};
extern c_GAM_cb g_1071d050;
class c_GAM_idRef {
public:
    void Kill(int a);                               // 0x101575b0
    unsigned char _00[0x28];
    char m_28[0x20];                                // name
};
struct s_GAM_ent40b { unsigned char _00[0x18]; char m_18[0x10]; };
class c_GAM_banList {
public:
    void Add(char *name, char *ip, char *id, float secs, int kind); // 0x10141940
};
extern c_GAM_banList g_107793a0;
class c_GAM_kickQueue5 {
public:
    void Add(int id, char c);                       // 0x1016bc50
};
extern c_GAM_kickQueue5 g_107c03b0;

void GAM_101664f0(int to, char a, int b, int c, int remote); // 0x101664f0
c_GAM_idRef *GAM_MP_FindPlayer(int id);             // 0x1014b590
s_GAM_ent40b *GAM_1014b610(int id);                 // 0x1014b610
int GAM_10169e00(int to, char *out, int size);      // 0x10169e00
int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800

class c_GAM_7793b0 {
public:
    int Send(int to, void *msg, int len, int flags); // 0x10149c80
    unsigned int Add(int id);                       // 0x10149ac0
    unsigned int m_0, m_4;
    s_GAM_cheatEnt m_8[200];
};

// STUB: GAME 0x10149c80 copy loop and register use, logic complete
int c_GAM_7793b0::Send(int to, void *msg, int len, int flags)
{
    s_GAM_evCheat ev;
    ev.m_0 = 6;
    ev.m_4 = to;
    ev.m_8 = len & 0xff;
    ev.m_c = 2;
    ev.m_10 = 0;
    ev.m_14 = msg;
    ev.m_18 = 0;
    g_1071d050.Call(&ev);
    unsigned char type = *(unsigned char *)msg;
    if ((type >= 6 && type <= 8) || !ev.m_c)
        return 0;

    s_GAM_cheatEnt *e = &m_8[Add(to)];
    if (e->m_24 == 10) {
        e->m_24 = 9;
        for (unsigned int k = 0; k < e->m_24; k++)
            e->m_28[k] = e->m_28[k + 1];
    }
    if ((unsigned char)len > 0x32)
        *(unsigned char *)&len = 0x32;
    e->m_28[e->m_24].m_0 = (unsigned char)len;
    memcpy(&e->m_28[e->m_24].m_1, msg, len & 0xff);
    e->m_24++;

    GAM_101664f0(2, 0x21, to + ((flags & 0xfff) << 20), (((ev.m_18 << 15) + *(unsigned char *)msg) << 16) + ev.m_c, 0);
    c_GAM_idRef *pl = GAM_MP_FindPlayer(to);
    char reason[128];
    char *why;
    switch (ev.m_c) {
    case 2:
        if (pl) {
            pl->Kill(*(unsigned char *)msg);
            return ev.m_c;
        }
        break;
    case 4:
        why = 0;
        goto ban;
    case 5:
        why = GAM_10169e00(to, reason, 0x80) ? reason : 0;
    ban: {
        s_GAM_ent40b *x = GAM_1014b610(to);
        if (!x)
            return ev.m_c;
        float secs = ev.m_10 > 0 ? (float)ev.m_10 * 3600.0f : 0.0f;
        if (pl)
            g_107793a0.Add(pl->m_28, why, x->m_18, secs, 4);
        else
            g_107793a0.Add(0, why, x->m_18, secs, 4);
        break;
    }
    case 3:
        break;
    default:
        return ev.m_c;
    }
    unsigned char out[2];
    out[0] = 0x4d;
    out[1] = 3;
    GAM_1014b800(to, out, 2, 1, 0);
    g_107c03b0.Add(to, 8);
    return ev.m_c;
}

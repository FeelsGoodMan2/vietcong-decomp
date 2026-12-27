// swarm worker 122: players, AI, network
#include <windows.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long i, unsigned long v);

class c_PHS_do;
struct s_PHS_do_static { float m[7]; };
__declspec(dllimport) int PHS_IsObjectFrozen(c_PHS_do *p);
__declspec(dllimport) void PHS_GetObjectStatic(c_PHS_do *o, s_PHS_do_static *s);
__declspec(dllimport) void PHS_SetObjectStatic(c_PHS_do *o, s_PHS_do_static *a, s_PHS_do_static *b, float t);

struct s_GAM_doData122 {
    int m_0;
    float m_4;
    float m_8;
    float m_c;
    s_PHS_do_static m_10;
    s_PHS_do_static m_2c;
};
struct s_GAM_do122 {
    int _00[3];
    s_GAM_doData122 *m_c;
};
struct s_GAM_body122 {
    int _00[0x23];
    s_GAM_do122 *m_8c;
};
struct s_GAM_ent122 {
    int _00[0x1c];
    s_GAM_body122 *m_70;
};

extern int g_1020da78[];
extern int g_1020da80;
extern float g_107cfc28;
extern unsigned int g_107cfc2c;
extern s_GAM_ent122 **g_107cfc34;
extern char *g_107cfc38;

struct s_GAM_objMsg122 {
    unsigned char m_type;
    unsigned char m_1[4];
    unsigned char m_data[4];
};
extern s_GAM_objMsg122 g_107c104c;

int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800

// STUB: GAME 0x10160f80 register allocation, one local less
void GAM_10160f80(float dt)
{
    switch ((unsigned int)g_1020da78[0]) {
    case 1:
    case 2: {
        for (unsigned int i = 0; i < g_107cfc2c; i++) {
            s_GAM_ent122 *e = g_107cfc34[i];
            if (e && e->m_70 && e->m_70->m_8c)
                e->m_70->m_8c->m_c->m_4 += dt;
        }
        g_107cfc28 -= dt;
        if (g_107cfc28 <= 0.0f) {
            g_107cfc28 = 0.1f;
            unsigned int count = 0;
            int pos = 5;
            unsigned char *dst = g_107c104c.m_data;
            for (unsigned int j = 0; j < g_107cfc2c; j++) {
                s_GAM_ent122 *e = g_107cfc34[j];
                if (!e || !e->m_70 || !e->m_70->m_8c)
                    continue;
                s_GAM_do122 *o = e->m_70->m_8c;
                int moving = !PHS_IsObjectFrozen((c_PHS_do *)o);
                if (moving)
                    g_107cfc38[j] = 1;
                else {
                    if (!g_107cfc38[j])
                        continue;
                    g_107cfc38[j] = 0;
                }
                s_PHS_do_static st;
                *(unsigned int *)dst = j;
                pos += 4;
                dst += 4;
                PHS_GetObjectStatic((c_PHS_do *)o, &st);
                st.m[0] = o->m_c->m_4;
                *(s_PHS_do_static *)dst = st;
                pos += 0x1c;
                dst += 0x1c;
                count++;
            }
            if (count) {
                g_107c104c.m_type = 0x29;
                *(unsigned int *)g_107c104c.m_1 = count;
                GAM_1014b800(2, &g_107c104c, pos, 0, 0);
            }
        }
        break;
    }
    case 0: {
        for (unsigned int i = 0; i < g_107cfc2c; i++) {
            s_GAM_ent122 *e = g_107cfc34[i];
            if (e && e->m_70 && e->m_70->m_8c) {
                e->m_70->m_8c->m_c->m_8 += dt;
                s_GAM_do122 *o = g_107cfc34[i]->m_70->m_8c;
                s_GAM_doData122 *c = o->m_c;
                float t = c->m_8 / c->m_c;
                if (t < 1.0f)
                    PHS_SetObjectStatic((c_PHS_do *)o, &c->m_10, &c->m_2c, t);
                else
                    PHS_SetObjectStatic((c_PHS_do *)o, &c->m_2c, 0, 1.0f);
            }
        }
        break;
    }
    }
}

struct s_GAM_pickItem122 {
    unsigned int m_flags;
    int m_4;
    int m_8;
};
s_GAM_pickItem122 *GAM_100cd590(int id);            // 0x100cd590

struct s_GAM_ev122 {
    int m_type;
    int m_from;
    int m_id;
    s_GAM_pickItem122 *m_obj;
    int _10;
};
class c_GAM_evq {
public:
    void Push(s_GAM_ev122 *e);                      // 0x10112070
};
extern c_GAM_evq g_1071d050;

class c_GAM_itemR;
class c_GAM_srvInv {
public:
    void Add(c_GAM_itemR *it);                      // 0x10168a90
};

struct c_GAM_netPl122 {
    int m_id;
    int _04[3];
    int m_10;
    int m_14;
    int _18[0x37];
    int *m_f4;
};
extern c_GAM_netPl122 *g_107ae9c8[64];

inline c_GAM_netPl122 *GAM_FindPl122(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

class c_GAM_player {
public:
    void PICK_Do(int id);                           // 0x101782f0
};
struct s_GAM_ply122 {
    int _00[0x43];
    int *m_10c;
};
extern s_GAM_ply122 *g_1080d458;

#pragma pack(push, 1)
struct s_GAM_msgPick122 {
    unsigned char m_type;
    int m_from;
    int m_id;
    unsigned char m_9;
};
struct s_GAM_msgId122 {
    unsigned char m_type;
    int m_val;
};
#pragma pack(pop)
extern s_GAM_msgPick122 g_107c0bc0;
extern s_GAM_msgId122 g_107bdc88;

class c_GAM_netObj;
int GAM_100cc760(int id, unsigned char defer, c_GAM_netObj *obj); // 0x100cc760

// FUNCTION: GAME 0x101618a0
int GAM_101618a0(int from, unsigned char *m)
{
    COM_EXCP_SetProc(0, 0x119bd0);
    s_GAM_pickItem122 *item = GAM_100cd590(*(int *)(m + 1));
    COM_EXCP_SetProc(0, 0x119bd1);
    COM_EXCP_SetProc(1, (unsigned long)item);
    COM_EXCP_SetProc(0, 0xb0162a);
    if (item) {
        COM_EXCP_SetProc(1, item->m_8);
        COM_EXCP_SetProc(2, item->m_4);
        COM_EXCP_SetProc(3, item->m_flags);
    }
    COM_EXCP_SetProc(0, 0xb0162b);
    s_GAM_ev122 ev;
    ev.m_id = *(int *)(m + 1);
    ev.m_type = 0x12e;
    ev.m_from = from;
    ev.m_obj = item;
    g_1071d050.Push(&ev);
    if (item && !(item->m_flags & 2)) {
        COM_EXCP_SetProc(0, 0xb0162c);
        c_GAM_netPl122 *pl = GAM_FindPl122(from);
        if (pl) {
            COM_EXCP_SetProc(0, 0xb0162d);
            ((c_GAM_srvInv *)((char *)pl + 0x3034))->Add((c_GAM_itemR *)item);
        }
        COM_EXCP_SetProc(0, 0x119bd2);
        g_107c0bc0.m_type = 0x36;
        g_107c0bc0.m_id = *(int *)(m + 1);
        g_107c0bc0.m_from = from;
        unsigned int v = item->m_flags;
        g_107c0bc0.m_9 = v & 1;
        GAM_1014b800(2, &g_107c0bc0, 0xa, 1, 0);
        COM_EXCP_SetProc(0, 0x132270);
        if (g_1080d458 && g_1080d458->m_10c && *g_1080d458->m_10c == g_107c0bc0.m_from) {
            COM_EXCP_SetProc(0, 0x132272);
            ((c_GAM_player *)g_1080d458)->PICK_Do(g_107c0bc0.m_id);
        }
        COM_EXCP_SetProc(0, 0x132273);
        GAM_100cc760(g_107c0bc0.m_id, g_107c0bc0.m_9, 0);
        COM_EXCP_SetProc(0, 0x132274);
    }
    else {
        COM_EXCP_SetProc(0, 0x119bd3);
        g_107bdc88.m_type = 0x37;
        g_107bdc88.m_val = *(int *)(m + 1);
        GAM_1014b800(from, &g_107bdc88, 5, 1, 0);
    }
    COM_EXCP_SetProc(0, 0x119bd4);
    return 5;
}

void GAM_BitGet(unsigned char *buf, unsigned int *pos, void *dst, unsigned int n); // 0x1014b240
int GAM_PutBits(void *buf, unsigned int *ofs, void *val, int bits); // 0x1014b160
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_RecvChat(char *buf, int skip);              // 0x10163ba0
extern int g_107bddf4;

inline unsigned int GAM_Bytes122(unsigned int bits)
{
    return (bits & 7) ? (bits >> 3) + 1 : bits >> 3;
}

// STUB: GAME 0x10163990 register allocation around the send test
int GAM_SrvChat(int from, unsigned char *m)
{
    c_GAM_netPl122 *pl = GAM_FindPl122(from);
    unsigned int pos = 8;
    int v = 0;
    GAM_BitGet(m, &pos, &v, 1);
    int team = v;
    char text[0x400];
    char *p = text;
    char ch;
    do {
        ch = 0;
        GAM_BitGet(m, &pos, &ch, 7);
        *p++ = ch;
    } while (ch);
    v = GAM_Bytes122(pos);
    if (from == 1 || (pl && pl->m_f4)) {
        int who = from;
        g_107c104c.m_type = 0x23;
        pos = 8;
        GAM_PutBits(&g_107c104c, &pos, &who, 0xd);
        GAM_PutBits(&g_107c104c, &pos, &team, 1);
        unsigned int n = GAM_StrLen(text) + 1;
        for (unsigned int i = 0; i < n; i++)
            GAM_PutBits(&g_107c104c, &pos, &text[i], 7);
        int other;
        if (from != 1)
            other = *pl->m_f4 != 1;
        else {
            other = 0;
            team = 0;
        }
        for (unsigned int j = 0; j < 64; j++) {
            c_GAM_netPl122 *q = g_107ae9c8[j];
            if (!q || !q->m_id || q->m_id == from || q->m_10 == 2)
                continue;
            if (team && pl->m_14 != q->m_14)
                continue;
            if (other && (!q->m_f4 || *q->m_f4 == 1))
                continue;
            GAM_1014b800(q->m_id, &g_107c104c, GAM_Bytes122(pos), 2, 0);
        }
        if (g_1020da80 && g_107bddf4)
            GAM_RecvChat((char *)&g_107c104c, 0);
    }
    return v;
}

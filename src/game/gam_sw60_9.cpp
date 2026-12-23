// Swarm 60, part 9: client side of the side and weapon change of a player.
#include <windows.h>
#include <string.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void LG(unsigned long a, char *fmt, ...);
extern HANDLE g_1077774c;

struct s_GAM_member { int _00[2]; int m_8; unsigned int m_c; int _10[0x3f]; int m_10c; };
class c_GAM_PLAY_member;
class c_GAM_PLAY_group {
public:
    void RemPl(c_GAM_PLAY_member *p);               // 0x100c76c0
    char _00[0x920];
};
struct s_GAM_side { int _00[3]; unsigned int m_num; c_GAM_PLAY_group *m_grp; int _14[2]; };
extern s_GAM_side g_106ae080[];
class c_GAM_player {
public:
    void Release();                                 // 0x1016fc10
    int _00[2];
    int m_8;
    unsigned int m_c;
    int _10[0x3f];
    int *m_10c;                     // +0x10c
};
class c_GAM_PL_LIST {
public:
    void RemovePlayer(c_GAM_player *pl);            // 0x10191780
};
extern int g_1080c770;
void GAM_RemovePlayerFromLists(int id);             // 0x101b5e30
class c_GAM_plP {
public:
    void SetWeapons(unsigned char *ids);            // 0x10176bf0
};
class c_GAM_7793b0 {
public:
    void Send(int to, void *msg, int len, int flags); // 0x10149c80
};
extern c_GAM_7793b0 g_107793b0;
class c_GAM_2d8c {
public:
    void FreePairs();                               // 0x10151930
};
class c_GAM_mpPl {
public:
    void CreatePl();                                // 0x101577d0
    int m_id;                       // +0x00
    int _04[4];
    int m_14;                       // +0x14
    int _18[0x1c];
    char m_88[0x40];                // +0x88
    int m_c8;                       // +0xc8
    int m_cc;                       // +0xcc
    int _d0[9];
    c_GAM_player *m_f4;             // +0xf4
    int _f8[0x5b];
    float m_264;                    // +0x264
    float m_268;                    // +0x268
    int _26c[0xaaf];
    float m_2d28[20];               // +0x2d28
    int _2d78[5];
    int m_2d8c;                     // +0x2d8c
    char **m_2d90;                  // +0x2d90
    int _2d94[0x76];
    int m_2f6c;                     // +0x2f6c
};
extern c_GAM_mpPl *g_107ae9c8[64];
struct s_GAM_classF { char m_0; char _01[0xf3]; };
extern s_GAM_classF g_1079a4a4[];
int GAM_StrUpr(char *s);                            // 0x10023580
int GAM_FindAdapter(int lan, char *name, char *out, int *ip); // 0x100ed7f0
int GAM_FindCaps(int side, DWORD ip, char *a, char *b, char *c, char *d); // 0x100ed920

inline c_GAM_mpPl *GAM_FindPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

// FUNCTION: GAME 0x101532e0
int GNET_CLN_PL_SideWeap(unsigned char *m)
{
    int ip;
    COM_EXCP_SetProc(0, 0x726dc0);
    c_GAM_mpPl *p = GAM_FindPl(*(int *)(m + 2));
    COM_EXCP_SetProc(0, 0x726dc1);
    if (p) {
        COM_EXCP_SetProc(0, 0x726dc2);
        for (unsigned int i = 0; i < 20; i++)
            p->m_2d28[i] = (m[0x4e + i] + p->m_264) * p->m_268;
        COM_EXCP_SetProc(0, 0x726dc3);
        int cls;
        if (g_1079a4a4[p->m_2f6c].m_0)
            cls = p->m_2f6c;
        else
            cls = -1;
        COM_EXCP_SetProc(0, 0x726dc4);
        if (p->m_f4 && p->m_14 == *(int *)(m + 6) && p->m_c8 == cls && p->m_cc == p->m_2f6c) {
            COM_EXCP_SetProc(0, 0x726dd2);
            c_GAM_plP *pl = (c_GAM_plP *)p->m_f4;
            if (pl)
                pl->SetWeapons(m + 0x4e);
        } else {
            COM_EXCP_SetProc(0, 0x726dc5);
            if (p->m_f4) {
                GAM_RemovePlayerFromLists((int)p->m_f4);
                c_GAM_player *x = p->m_f4;
                s_GAM_side *s = &g_106ae080[x->m_8];
                if (s->m_num > x->m_c)
                    s->m_grp[x->m_c].RemPl((c_GAM_PLAY_member *)x);
                ((c_GAM_PL_LIST *)&g_1080c770)->RemovePlayer(p->m_f4);
                p->m_f4->m_10c = 0;
                if (p->m_f4) {
                    p->m_f4->Release();
                    p->m_f4 = 0;
                }
            }
            COM_EXCP_SetProc(0, 0x726dc6);
            p->m_14 = *(int *)(m + 6);
            char *name = (char *)m + 0xe;

            int res = GAM_FindAdapter(*(int *)(m + 6), name, name, &ip);
            if (!res) {
                COM_EXCP_SetProc(0, 0x726dc7);
                char msg[4];
                msg[0] = 0x17;
                msg[1] = (char)m[6];
                g_107793b0.Send(p->m_id, msg, 2, 0);
            }
            COM_EXCP_SetProc(0, 0x726dc8);
            strcpy(p->m_88, name);
            COM_EXCP_SetProc(0, 0x726dc9);
            ((c_GAM_2d8c *)p)->FreePairs();
            COM_EXCP_SetProc(0, 0x726dca);
            char *s1 = (char *)m + 0x62;
            if (*s1) {
                COM_EXCP_SetProc(0, 0x726dcb);
                GAM_StrUpr(s1);
                char *s2 = (char *)m + 0xa2;
                GAM_StrUpr(s2);
                COM_EXCP_SetProc(0, 0x726dcc);
                if (!GAM_FindCaps(*(int *)(m + 6), ip, s1, 0, s2, 0)) {
                    COM_EXCP_SetProc(0, 0x726dcd);
                    p->m_2d8c = 0;
                    char msg[4];
                    msg[0] = 0x19;
                    msg[1] = (char)m[6];
                    msg[2] = (char)ip;
                    g_107793b0.Send(p->m_id, msg, 3, 0);
                } else {
                    COM_EXCP_SetProc(0, 0x726dce);
                    p->m_2d8c = 1;
                    p->m_2d90 = (char **)HeapAlloc(g_1077774c, 0, 8);
                    p->m_2d90[0] = (char *)HeapAlloc(g_1077774c, 0, strlen(s1) + 1);
                    strcpy(p->m_2d90[0], s1);
                    p->m_2d90[1] = (char *)HeapAlloc(g_1077774c, 0, strlen(s2) + 1);
                    strcpy(p->m_2d90[1], s2);
                }
                COM_EXCP_SetProc(0, 0x726dcf);
            }
            COM_EXCP_SetProc(0, 0x726dd0);
            p->CreatePl();
            COM_EXCP_SetProc(0, 0x726dd1);
        }
        COM_EXCP_SetProc(0, 0x726dd3);
    } else {
        LG(1, "GNET_CLN_PL_SideWeap: player not found: %d", *(int *)(m + 2));
    }
    COM_EXCP_SetProc(0, 0x726dd4);
    return 0xe2;
}

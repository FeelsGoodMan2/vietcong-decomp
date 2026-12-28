// Multiplayer server: state message of a client (position checks, speed check, unpacking of the changed parts).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void OSI_Set(char *fmt, ...);

class c_Vector3 {
public:
    float x, y, z;
};
__forceinline float V_Dist2D(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    return (float)sqrt(x * x + y * y);
}

class c_GAM_player {
public:
    char *GetName();                                // 0x10181500
    int CheckMove(c_Vector3 *from, c_Vector3 *to, float dt, float r, c_Vector3 *out); // 0x1018cd10
    int m_0;
    int _04[0xc0];
    int m_304;
};
class c_GAM_mpPl {
public:
    int m_id;
    int _04[7];
    int m_20;
    int _24[0x34];
    c_GAM_player *m_ply;            // +0xf4
    int _f8[0x5d];
    int m_26c;
    int _270[4];
    float m_280;                    // state of the player, as in s_GAM_netState
    int m_284;
    unsigned char m_288;
    float m_28c;
    float m_290;
    c_Vector3 m_294;
    float m_2a0;
    float m_2a4;
    float m_2a8;
    float m_2ac;
    float m_2b0;
    float m_2b4;
    float m_2b8;
    unsigned char m_2bc;
    unsigned short m_2be;
    unsigned short m_2c0;
    unsigned short m_2c2;
    unsigned char m_2c4;
    char _2c5[9];
    unsigned char m_2ce[10];
    int _2d8[0xa12];
    unsigned char m_2b20[0x40];
    int _2b60[0x108];
    unsigned int m_2f80;
    int _2f84[0x1b];
    float m_2ff0;
    c_Vector3 m_2ff4;
    float m_3000;
    int _3004;
    float m_3008;
    float m_300c;
    int m_3010;
    int m_3014;
    float m_3018;
    float m_301c;
    float m_3020;
    float m_3024;
};
extern c_GAM_mpPl *g_107ae9c8[64];

inline c_GAM_mpPl *GAM_FindPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

#pragma pack(push, 1)
struct s_GAM_msgStatus { unsigned char m_type; int m_flags; float m_time; };
struct s_GAM_msgBack { unsigned char m_type; c_Vector3 m_pos; float m_rot; };
struct s_GAM_msgPos { unsigned char m_type; c_Vector3 m_pos; };
struct s_GAM_msgSpeed { unsigned char m_type; float m_speed; float m_dt; };
#pragma pack(pop)
extern s_GAM_msgBack g_107c0bd0;
extern s_GAM_msgPos g_107c0f30;

struct s_GAM_evStatus { int m_0; int m_4; int *m_8; unsigned char *m_c; int _10[6]; };
struct s_GAM_evPos { int m_0; int m_4; c_Vector3 m_8; int m_14; float m_18; int _1c[3]; };
class c_GAM_cb {
public:
    void Call(void *e);                             // 0x10112070
};
extern c_GAM_cb g_1071d050;
class c_GAM_netA { public: void Send(int to, void *msg, int len, int flags); }; // 0x10149c80
extern c_GAM_netA g_107793b0;

struct s_GAM_cln12 { int m_id; int _04[19]; };
extern s_GAM_cln12 g_107bde00[];
extern unsigned int g_107bddf8;
extern unsigned int g_107bf204;
extern float g_1077927c;
extern void *g_10830024[0xa0];
extern HWND g_1020da90;

int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800
void GAM_BitGet(unsigned char *buf, unsigned int *pos, void *dst, unsigned int n); // 0x1014b240

// Counterpart of GAM_PackFloat (0x1014b410).
__forceinline float GAM_UnpackFloat(unsigned int v, int eb, int mb)
{
    unsigned int r = (v + 0x3fffdd) << (31 - eb - mb);
    if (!r)
        return 0.0f;
    r = v << 31;
    v >>= 1;
    unsigned int e = v;
    __asm {
        mov eax, e
        and eax, 0xff
        mov ecx, 8
        sub ecx, eb
        shl al, cl
        sar al, cl
        add al, 0x80
        shl eax, 23
        or r, eax
    }
    r |= (v & 0x1fffe0) << 2;
    return *(float *)&r;
}
inline unsigned int GAM_PingLimit(unsigned int n)
{
    return n > 0x15e ? (n > 0x3e8 ? 0x3e8 : n) : 0;
}

// STUB: GAME 0x101525b0 asm float unpacking written; registers differ
int GNET_SRV_PL_Status(int id, unsigned char *m)
{
    c_GAM_player *ply;
    float dt;
    unsigned int pos;
    int skip = 1;
    unsigned int bit;
    unsigned int n;
    int flags;
    unsigned int packed;

    c_GAM_mpPl *pl = GAM_FindPl(id);
    if (!pl) {
        COM_message("GNET_SRV_PL_Status3() failed, client: %d", id);
    } else if (pl->m_20 == 5 || pl->m_20 == 6) {
        ply = pl->m_ply;
        if (!ply) {
            COM_message("GNET_SRV_PL_Status2() failed");
        } else {
            dt = ((s_GAM_msgStatus *)m)->m_time - pl->m_280;
            if (dt > 0.0f && pl->m_3020 <= 0.0f) {
                if (((s_GAM_msgStatus *)m)->m_time - pl->m_3018 + 5.0f < pl->m_301c) {
                    if (pl->m_26c & 1) {
                        pl->m_3020 = 5.0f;
                        pl->m_301c = -20.0f;
                        pl->m_3024 = 10.0f;
                        g_107c0bd0.m_type = 0x63;
                        g_107c0bd0.m_pos = pl->m_294;
                        g_107c0bd0.m_rot = pl->m_2a8;
                        GAM_1014b800(pl->m_id, &g_107c0bd0, sizeof(g_107c0bd0), 1, 0);
                        goto parse;
                    }
                    pl->m_3024 = 5.0f;
                }
                pl->m_3018 = ((s_GAM_msgStatus *)m)->m_time;
                pl->m_301c = 0.0f;
                pl->m_280 = ((s_GAM_msgStatus *)m)->m_time;
                pl->m_26c |= 2;
                memset(pl->m_2b20, 1, sizeof(pl->m_2b20));
                skip = 0;
            }
        }
    }
parse:
    union {
        s_GAM_evStatus s;
        s_GAM_evPos p;
    } ev;
    ev.s.m_0 = 0xcd;
    ev.s.m_4 = id;
    ev.s.m_8 = &skip;
    ev.s.m_c = m;
    g_1071d050.Call(&ev);
    flags = ((s_GAM_msgStatus *)m)->m_flags;
    pos = sizeof(s_GAM_msgStatus) * 8;
    bit = 1;
    for (n = 0; n < 20; n++) {
        if (flags & bit) {
            switch (bit) {
            case 1:
                if (skip)
                    pos += 2;
                else {
                    int v = 0;
                    GAM_BitGet(m, &pos, &v, 2);
                    pl->m_284 = v;
                }
                break;
            case 8:
                if (skip)
                    pos += 8;
                else {
                    unsigned char b = 0;
                    GAM_BitGet(m, &pos, &b, 8);
                    pl->m_2a0 = b * 0.00390625f * 6.28318548f - 3.14159274f;
                }
                break;
            case 0x10:
                if (skip)
                    pos += 8;
                else {
                    unsigned char b = 0;
                    GAM_BitGet(m, &pos, &b, 8);
                    pl->m_2a4 = b * 0.00390625f * 6.28318548f - 3.14159274f;
                }
                break;
            case 0x20: {
                GAM_BitGet(m, &pos, &packed, 22);
                if (!skip)
                    pl->m_2a8 = GAM_UnpackFloat(packed, 5, 16);
                break;
            }
            case 0x40: {
                GAM_BitGet(m, &pos, &packed, 22);
                if (!skip)
                    pl->m_2ac = GAM_UnpackFloat(packed, 5, 16);
                break;
            }
            case 2:
                if (skip)
                    pos += 3;
                else {
                    unsigned char b = 0;
                    GAM_BitGet(m, &pos, &b, 3);
                    pl->m_2bc = b;
                }
                break;
            case 4:
                if (skip)
                    pos += 10;
                else {
                    int v = 0;
                    GAM_BitGet(m, &pos, &v, 10);
                    pl->m_2be = (unsigned short)v;
                }
                break;
            case 0x80: {
                GAM_BitGet(m, &pos, &packed, 22);
                if (!skip)
                    pl->m_2b4 = GAM_UnpackFloat(packed, 5, 16);
                break;
            }
            case 0x1000:
                if (skip)
                    pos += 2;
                else {
                    int v = 0;
                    GAM_BitGet(m, &pos, &v, 2);
                    pl->m_2c2 = (unsigned short)v;
                }
                break;
            case 0x800:
                if (skip)
                    pos += 7;
                else {
                    int v = 0;
                    GAM_BitGet(m, &pos, &v, 6);
                    unsigned int w = (unsigned short)v;
                    if (w == 0 || (w < 0xa0 && g_10830024[w]))
                        pl->m_2c0 = (unsigned short)v;
                    unsigned char b = 0;
                    GAM_BitGet(m, &pos, &b, 1);
                    pl->m_2c4 = b != 0;
                }
                break;
            case 0x100: {
                c_Vector3 to;
                GAM_BitGet(m, &pos, &packed, 22);
                to.x = GAM_UnpackFloat(packed, 5, 16);
                GAM_BitGet(m, &pos, &packed, 22);
                to.y = GAM_UnpackFloat(packed, 5, 16);
                GAM_BitGet(m, &pos, &packed, 22);
                to.z = GAM_UnpackFloat(packed, 5, 16);
                if (!skip) {
                    if (ply->m_304) {
                        c_Vector3 p;
                        if (pl->m_26c & 1) {
                            if (!ply->CheckMove(&pl->m_294, &to, dt, 0.1f, &p)) {
                                pl->m_3024 = 8.0f;
                                pl->m_2ff0 = -3.0f;
                                g_107c0f30.m_type = 0x16;
                                g_107c0f30.m_pos = p;
                                GAM_1014b800(id, &g_107c0f30, sizeof(g_107c0f30), 1, 0);
                                ev.p.m_14 = 3;
                            } else
                                ev.p.m_14 = 2;
                        } else {
                            p = to;
                            pl->m_26c |= 1;
                            ev.p.m_14 = 1;
                        }
                        pl->m_294 = p;
                    } else {
                        pl->m_294 = to;
                        ev.p.m_14 = 0;
                    }
                    ev.p.m_4 = id;
                    ev.p.m_0 = 0xce;
                    ev.p.m_8 = pl->m_294;
                    ev.p.m_18 = ((s_GAM_msgStatus *)m)->m_time;
                    g_1071d050.Call(&ev);
                    if (*(int *)&pl->m_2ff0 == 0xbf800000) { // -1.0f
                        pl->m_3000 = 0.0f;
                        pl->m_2ff0 = ((s_GAM_msgStatus *)m)->m_time;
                        pl->m_2ff4 = pl->m_294;
                    }
                    if (pl->m_3000 > 3.0f) {
                        if (pl->m_2ff0 >= 0.0f) {
                            float d = ((s_GAM_msgStatus *)m)->m_time - pl->m_2ff0;
                            if (g_1077927c <= 0.0f && pl->m_3024 <= 0.0f) {
                                pl->m_3008 += d;
                                pl->m_300c += pl->m_3000;
                                if (pl->m_3008 > 400.0f) {
                                    pl->m_3008 = 0.0f;
                                    pl->m_300c = 0.0f;
                                    pl->m_3010 = 0;
                                    pl->m_3014 = 0;
                                }
                                if (pl->m_300c + 4.0f < pl->m_3008) {
                                    if (++pl->m_3010 == 2) {
                                        unsigned char b = 9;
                                        g_107793b0.Send(pl->m_id, &b, 1, 0);
                                        pl->m_3010 = 0;
                                    }
                                    pl->m_3008 = 0.0f;
                                    pl->m_300c = 0.0f;
                                } else
                                    pl->m_3010 = 0;
                                if (d > 2.0f && pl->m_3024 <= 0.0f) {
                                    float speed = V_Dist2D(pl->m_2ff4, pl->m_294) / d;
                                    OSI_Set("pl_speed: %2.2f", speed);
                                    if (speed > 6.0f) {
                                        if (++pl->m_3014 == 2) {
                                            s_GAM_msgSpeed s;
                                            s.m_type = 2;
                                            s.m_speed = speed;
                                            s.m_dt = d;
                                            g_107793b0.Send(pl->m_id, &s, sizeof(s), GAM_PingLimit(pl->m_2f80));
                                        }
                                    }
                                }
                            }
                        }
                        pl->m_3000 = 0.0f;
                        pl->m_2ff0 = ((s_GAM_msgStatus *)m)->m_time;
                        pl->m_2ff4 = pl->m_294;
                    }
                }
                break;
            }
            case 0x20000:
                if (skip)
                    pos += 72;
                else
                    GAM_BitGet(m, &pos, pl->m_2ce, 72);
                break;
            case 0x80000: {
                unsigned char on;
                GAM_BitGet(m, &pos, &on, 1);
                if (skip) {
                    if (on)
                        pos += 8;
                } else if (on) {
                    GAM_BitGet(m, &pos, &pl->m_288, 8);
                    GAM_BitGet(m, &pos, &pl->m_28c, 32);
                    GAM_BitGet(m, &pos, &pl->m_290, 32);
                } else
                    pl->m_288 = 0;
                break;
            }
            case 0x40000: {
                int v;
                GAM_BitGet(m, &pos, &v, 32);
                break;
            }
            }
        }
        bit <<= 1;
    }
    if (!skip) {
        HWND h = GetDlgItem(g_1020da90, 0x408);
        SendMessageA(h, LB_RESETCONTENT, 0, 0);
        if (g_107bf204 < g_107bddf8) {
            c_GAM_mpPl *p = GAM_FindPl(g_107bde00[g_107bf204].m_id);
            if (p && p->m_ply) {
                char text[100];
                sprintf(text, "Player info: %s    Mode: %d", p->m_ply->GetName(), p->m_ply->m_0);
                SendMessageA(h, LB_ADDSTRING, 0, (LPARAM)text);
            }
        }
    }
    return (pos & 7) ? (pos >> 3) + 1 : pos >> 3;
}
#pragma optimize("", on)

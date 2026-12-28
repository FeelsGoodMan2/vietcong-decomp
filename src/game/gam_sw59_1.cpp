// Multiplayer server: packing of the changed player states for one client.
#include <windows.h>
#include <math.h>
#include <string.h>

struct s_GAM_zeros { unsigned char m_0[3]; unsigned char m_3[3]; unsigned char m_6[3]; };
inline int GAM_Differ(const s_GAM_zeros *a, const s_GAM_zeros *b)
{
    for (unsigned int j = 0; j < 3; j++)
        if (a->m_0[j] != b->m_0[j] || a->m_3[j] != b->m_3[j] || a->m_6[j] != b->m_6[j])
            return 1;
    return 0;
}

// State of a player as it goes over the net (0xa0 bytes).
struct s_GAM_netState {
    float m_0;
    int m_4;
    unsigned char m_8;
    float m_c;
    float m_10;
    float m_14, m_18, m_1c;
    float m_20;
    float m_24;
    float m_28;
    float m_2c;
    float m_30;
    float m_34;
    float m_38;
    unsigned char m_3c;
    short m_3e;
    short m_40;
    short m_42;
    unsigned char m_44;
    short m_46;
    short m_48;
    short m_4a;
    short m_4c;
    s_GAM_zeros m_4e;
    float m_58;
    unsigned char m_5c;
    float m_60[16];
};

class c_GAM_player {
public:
    int Is_2d0_Inside();                            // 0x1018cca0
};

#pragma pack(push, 1)
struct s_GAM_netShot { unsigned char m_0; short m_1; unsigned char m_3, m_4, m_5; };
#pragma pack(pop)
class c_GAM_mpView {
public:
    int Pending() { return m_10 != 0; }
    void Take(s_GAM_netShot *s)
    {
        if (!m_10 || !s)
            return;
        m_10 = 0;
        m_8 = 0x28;
        m_c = 15.0f;
        s->m_0 = m_1c;
        s->m_1 = m_20;
        s->m_3 = m_1d;
        s->m_4 = m_1e;
        s->m_5 = m_1f;
    }
    int _00[2];
    int m_8;
    float m_c;
    int m_10;
    int _14[2];
    unsigned char m_1c, m_1d, m_1e, m_1f;
    short m_20;
};

class c_GAM_netPl4 {
public:
    void Send(int p, float t, int full, int d);
    float Interval(c_GAM_netPl4 *o);                // 0x10154970

    int m_id;
    int _04[7];
    int m_20;
    int _24[0x34];
    c_GAM_player *m_ply;            // +0xf4
    int _f8[0x5d];
    int m_26c;
    int _270[4];
    s_GAM_netState m_280;
    s_GAM_netState m_320[64];
    unsigned char m_2b20[64];
    float m_2b60[64];
    unsigned char m_2c60[64];
    unsigned char m_2ca0[0x80];
    unsigned int m_2d20;
    unsigned int m_2d24;
    int _2d28[0xc2];
    c_GAM_mpView *m_3030;
};

#pragma pack(push, 1)
struct s_GAM_msgStates { unsigned char m_type; unsigned char m_num; unsigned char m_data[1]; };
#pragma pack(pop)

extern c_GAM_netPl4 *g_107ae9c8[64];
extern s_GAM_msgStates g_107c104c;

float GAM_Trunc(float x);                           // 0x10023d50
unsigned int GAM_PackBits(void *dst, unsigned int *pos, void *src, unsigned int num); // 0x1014b160
int GAM_PackFloat(float f, int eb, int mb, unsigned int *out); // 0x1014b410
int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800

inline unsigned char GAM_PackTurn(float a)
{
    a = a * 0.159154937f;
    return (unsigned char)((a - GAM_Trunc(a)) * 256.0f);
}

// The original checks here that a value fits into n bits with a few lines of inline assembly; nothing uses the result.
static __forceinline void GAM_FitsBits(int v, int n)
{
    int r;
    __asm {
        mov eax, v
        mov ecx, n
        test eax, 0x80000000
        je positive
        sar eax, cl
        cmp eax, -1
        je done
        mov r, 0
        jmp done
    positive:
        dec ecx
        shr eax, cl
        or eax, eax
        je done
        mov r, 0
    done:
    }
}

// STUB: GAME 0x10154e30 asm range check (result unused) written; registers differ around it
void c_GAM_netPl4::Send(int p, float t, int full, int d)
{
    unsigned int i;
    unsigned int k;
    unsigned int flags;
    unsigned int pos;
    int forced;                     // not set on the other path in the original either
    int rel;

    if (m_26c & 4) {
        m_26c &= ~4;
        full = 1;
        forced = 1;
    }
    rel = 0;
    for (i = 0; i < 64; i++) {
        m_2b60[i] = t + m_2b60[i];
        if (g_107ae9c8[i] && i != (unsigned int)p && g_107ae9c8[i]->m_ply
            && (!g_107ae9c8[i]->m_ply->Is_2d0_Inside() || forced)
            && (g_107ae9c8[i]->m_20 == 5 || g_107ae9c8[i]->m_20 == 6)
            && ((Interval(g_107ae9c8[i]) < m_2b60[i] && g_107ae9c8[i]->m_2b20[p]) || full || m_2c60[i])) {
            int f = m_2c60[i];
            m_2c60[i] = 0;
            m_2b60[i] = 0;
            g_107ae9c8[i]->m_2b20[p] = 0;
            c_GAM_netPl4 *c = g_107ae9c8[i];
            s_GAM_netState *l = &c->m_320[p];
            flags = 0;
            c->m_280.m_30 = c->m_280.m_2c - c->m_280.m_28;
            c->m_280.m_38 = c->m_280.m_34 - c->m_280.m_28;
            if (full || c->m_280.m_4 != l->m_4)
                flags |= 1;
            if (full || f || d || (float)fabs(c->m_280.m_14 - l->m_14) > 0.05f
                || (float)fabs(c->m_280.m_18 - l->m_18) > 0.05f || (float)fabs(c->m_280.m_1c - l->m_1c) > 0.05f)
                flags |= 0x100;
            if (full || (float)fabs(c->m_280.m_20 - l->m_20) > 0.08f)
                flags |= 8;
            if (full || (float)fabs(c->m_280.m_24 - l->m_24) > 0.08f)
                flags |= 0x10;
            if (full || (float)fabs(c->m_280.m_28 - l->m_28) > 0.08f)
                flags |= 0x20;
            if (full || (float)fabs(c->m_280.m_30 - l->m_30) > 0.08f)
                flags |= 0x40;
            if (full || (float)fabs(c->m_280.m_38 - l->m_38) > 0.08f)
                flags |= 0x80;
            if (full || c->m_280.m_3c != l->m_3c)
                flags |= 2;
            if (full || f || c->m_280.m_3e != l->m_3e)
                flags |= 4;
            if (full || c->m_280.m_40 != l->m_40 || c->m_280.m_44 != l->m_44)
                flags |= 0x800;
            if (full || c->m_280.m_42 != l->m_42)
                flags |= 0x1000;
            if (full || c->m_280.m_58 != l->m_58)
                flags |= 0x200;
            if (m_3030 && m_3030->m_10) {
                flags |= 0x40000;
                rel |= 0x1010;
            }
            if (full || c->m_280.m_48 != l->m_48)
                flags |= 0x2000;
            if (full || c->m_280.m_4a != l->m_4a)
                flags |= 0x8000;
            if (full || c->m_280.m_46 != l->m_46)
                flags |= 0x10000;
            if (full || c->m_280.m_4c != l->m_4c)
                flags |= 0x4000;
            if (full || GAM_Differ(&c->m_280.m_4e, &l->m_4e))
                flags |= 0x20000;
            if (full || c->m_280.m_8 != l->m_8 || (float)fabs(c->m_280.m_c - l->m_c) > 0.05f
                || (float)fabs(c->m_280.m_10 - l->m_10) > 0.05f)
                flags |= 0x80000;
            for (k = 0; k < 16; k++) {
                if (c->m_280.m_60[k] != l->m_60[k]) {
                    flags |= 0x400;
                    c->m_280.m_5c = (unsigned char)k;
                    break;
                }
            }

            unsigned char *buf = g_107ae9c8[i]->m_2ca0;
            unsigned char b;
            pos = 0;
            if (flags & 1) {
                GAM_PackBits(buf, &pos, &c->m_280.m_4, 2);
                l->m_4 = c->m_280.m_4;
            }
            if (flags & 2) {
                GAM_PackBits(buf, &pos, &c->m_280.m_3c, 3);
                l->m_3c = c->m_280.m_3c;
            }
            if (flags & 4) {
                GAM_PackBits(buf, &pos, &c->m_280.m_3e, 10);
                l->m_3e = c->m_280.m_3e;
            }
            if (flags & 8) {
                b = GAM_PackTurn(c->m_280.m_20 + 3.14159274f);
                GAM_PackBits(buf, &pos, &b, 8);
                l->m_20 = c->m_280.m_20;
            }
            if (flags & 0x10) {
                b = GAM_PackTurn(c->m_280.m_24 + 3.14159274f);
                GAM_PackBits(buf, &pos, &b, 8);
                l->m_24 = c->m_280.m_24;
            }
            if (flags & 0x20) {
                b = 1;
                if (c->m_280.m_28 <= l->m_28)
                    b = 0;
                GAM_PackBits(buf, &pos, &b, 1);
                b = GAM_PackTurn(c->m_280.m_28);
                GAM_PackBits(buf, &pos, &b, 8);
                l->m_28 = c->m_280.m_28;
            }
            if (flags & 0x40) {
                b = GAM_PackTurn(c->m_280.m_30 + 3.14159274f);
                GAM_PackBits(buf, &pos, &b, 8);
                l->m_2c = c->m_280.m_2c;
                l->m_30 = c->m_280.m_30;
            }
            if (flags & 0x80) {
                b = GAM_PackTurn(c->m_280.m_38 + 3.14159274f);
                GAM_PackBits(buf, &pos, &b, 8);
                l->m_34 = c->m_280.m_34;
                l->m_38 = c->m_280.m_38;
            }
            if (flags & 0x100) {
                unsigned int v;
                GAM_PackFloat(c->m_280.m_14, 5, 16, &v);
                GAM_PackBits(buf, &pos, &v, 22);
                l->m_14 = c->m_280.m_14;
                GAM_PackFloat(c->m_280.m_18, 5, 16, &v);
                GAM_PackBits(buf, &pos, &v, 22);
                l->m_18 = c->m_280.m_18;
                if (!full && !d && (float)fabs(c->m_280.m_1c - l->m_1c) <= 0.05f) {
                    v = 0;
                    GAM_PackBits(buf, &pos, &v, 1);
                } else {
                    v = 1;
                    GAM_PackBits(buf, &pos, &v, 1);
                    GAM_PackFloat(c->m_280.m_1c, 5, 16, &v);
                    GAM_PackBits(buf, &pos, &v, 22);
                    l->m_1c = c->m_280.m_1c;
                }
            }
            if (flags & 0x800) {
                GAM_PackBits(buf, &pos, &c->m_280.m_40, 6);
                l->m_40 = c->m_280.m_40;
                GAM_PackBits(buf, &pos, &c->m_280.m_44, 1);
                l->m_44 = c->m_280.m_44;
            }
            if (flags & 0x1000) {
                GAM_PackBits(buf, &pos, &c->m_280.m_42, 2);
                l->m_42 = c->m_280.m_42;
            }
            if (flags & 0x200) {
                GAM_PackBits(buf, &pos, &c->m_280.m_58, 32);
                l->m_58 = c->m_280.m_58;
            }
            if (flags & 0x400) {
                GAM_PackBits(buf, &pos, &k, 4);
                GAM_PackBits(buf, &pos, &c->m_280.m_60[k], 32);
                l->m_60[k] = c->m_280.m_60[k];
            }
            if (flags & 0x2000) {
                GAM_PackBits(buf, &pos, &c->m_280.m_48, 10);
                l->m_48 = c->m_280.m_48;
            }
            if (flags & 0x8000) {
                GAM_PackBits(buf, &pos, &c->m_280.m_4a, 10);
                l->m_4a = c->m_280.m_4a;
            }
            if (flags & 0x10000) {
                GAM_FitsBits(c->m_280.m_46, 10);
                GAM_PackBits(buf, &pos, &c->m_280.m_46, 10);
                l->m_46 = c->m_280.m_46;
            }
            if (flags & 0x4000) {
                GAM_PackBits(buf, &pos, &c->m_280.m_4c, 10);
                l->m_4c = c->m_280.m_4c;
            }
            if (flags & 0x20000) {
                GAM_PackBits(buf, &pos, &c->m_280.m_4e, 72);
                l->m_4e = c->m_280.m_4e;
            }
            if (flags & 0x40000) {
                s_GAM_netShot s;
                m_3030->Take(&s);
                GAM_PackBits(buf, &pos, &s, 48);
            }
            if (flags & 0x80000) {
                unsigned char on;
                if (c->m_280.m_8 && m_ply && !m_ply->Is_2d0_Inside()) {
                    on = 1;
                    GAM_PackBits(buf, &pos, &on, 1);
                    GAM_PackBits(buf, &pos, &c->m_280.m_8, 8);
                    GAM_PackBits(buf, &pos, &c->m_280.m_c, 32);
                    GAM_PackBits(buf, &pos, &c->m_280.m_10, 32);
                } else {
                    on = 0;
                    GAM_PackBits(buf, &pos, &on, 1);
                }
                l->m_8 = c->m_280.m_8;
            }
            g_107ae9c8[i]->m_2d24 = flags;
            g_107ae9c8[i]->m_2d20 = pos;
        } else if (g_107ae9c8[i])
            g_107ae9c8[i]->m_2d20 = 0;
    }

    unsigned int num = 0;
    pos = 0;
    for (i = 0; i < 64; i++) {
        if (g_107ae9c8[i] && i != (unsigned int)p && g_107ae9c8[i]->m_2d20) {
            flags = g_107ae9c8[i]->m_2d24;
            s_GAM_netState *st = &g_107ae9c8[i]->m_280;
            int id = g_107ae9c8[i]->m_id;
            GAM_PackBits(g_107c104c.m_data, &pos, &id, 13);
            GAM_PackBits(g_107c104c.m_data, &pos, st, 32);
            GAM_PackBits(g_107c104c.m_data, &pos, &flags, 20);
            GAM_PackBits(g_107c104c.m_data, &pos, g_107ae9c8[i]->m_2ca0, g_107ae9c8[i]->m_2d20);
            num++;
        }
    }
    if (num > 0) {
        g_107c104c.m_type = 0x18;
        g_107c104c.m_num = (unsigned char)num;
        if (pos & 7)
            pos = (pos >> 3) + 3;
        else
            pos = (pos >> 3) + 2;
        int mode = full ? 2 : 0;
        if (rel)
            mode = 2;
        GAM_1014b800(m_id, &g_107c104c, pos, mode, 0);
    }
}
#pragma optimize("", on)

// Network: decoding the player status updates of the server.
#include <windows.h>
#include <math.h>

__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);

class c_Vector3 {
public:
    float x, y, z;
};

float GAM_Trunc(float x);                           // 0x10023d50
void GAM_BitGet(unsigned char *buf, unsigned int *pos, void *dst, unsigned int n); // 0x1014b240
int GAM_IsAnimId_10173210(unsigned int id);         // 0x10173210
unsigned int GAM_MoveDirAnim(unsigned int anim, float speed, float heading, c_Vector3 *dirv); // 0x10172d00

__forceinline float GAM_UnpackFloat(unsigned int v, int eb, int mb)
{
    unsigned int r = (v + 0x3fffdd) << (31 - eb - mb);
    if (!r)
        return 0.0f;
    r = v << 31;
    v >>= 1;
    unsigned int e = v & 0xff;
    e = (unsigned char)(((signed char)(e << (8 - eb)) >> (8 - eb)) + 0x80);
    r |= e << 23;
    r |= (v & 0x1fffe0) << 2;
    return *(float *)&r;
}
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline float V_Len(const c_Vector3 &v) { return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

class c_GAM_player {
public:
    void Func_10188e70(float hp, int by, int a, float t, int b); // 0x10188e70
    int Is_2d0_Inside();                            // 0x1018cca0
    int m_0;
};
class c_GAM_ply7 {
public:
    void SetAreaHP(unsigned int area, float hp, int quick); // 0x101893a0
};

struct s_GAM_plState88 {
    float m_0;
    int m_4;
    char m_8[4];
    char m_c[4];
    char m_10[4];
    c_Vector3 m_14;
    float m_20;
    float m_24;
    float m_28;
    float m_2c;
    float m_30;
    float m_34;
    float m_38;
    unsigned char m_3c;
    char _3d;
    unsigned short m_3e;
    unsigned short m_40;
    unsigned short m_42;
    unsigned char m_44;
    char _45;
    short m_46;
    short m_48;
    short m_4a;
    short m_4c;
    unsigned char m_4e[10];
    float m_58;
    int _5c;
    float m_60[16];
};
class c_GAM_mpPl {
public:
    void Capture();                                 // 0x10154800
    int m_id;
    int _04[0x3c];
    c_GAM_player *m_f4;
    int _f8[8];
    float m_118;
    float m_11c;
    int _120[5];
    c_Vector3 m_134;
    int _140[0x20];
    s_GAM_plState88 m_1c0;
    int _260[(0x2d7c - 0x260) / 4];
    int m_2d7c;
    int m_2d80;
    int m_2d84;
    int m_2d88;
};
extern c_GAM_mpPl *g_107ae9c8[64];

struct s_GAM_look88 {
    int _00[4];
    int m_10;
    int _14[2];
    unsigned char m_1c;
    unsigned char m_1d;
    unsigned char m_1e;
    unsigned char m_1f;
    short m_20;
};
extern int *g_107c0fa0;

inline c_GAM_mpPl *GAM_FindPl88(int id)
{
    for (int i = 0; i < 64; i++) {
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    }
    return 0;
}

#pragma optimize("y", off)
// STUB: GAME 0x10153ae0 full logic, frame 0x130 vs 0x128 shifts slots and code
int GAM_10153ae0(unsigned char *m, int skip)
{
    unsigned int pos = 0x10;
    unsigned int num = m[1];
    for (unsigned int k = 0; k < num; k++) {
        int id = 0;
        float time;
        unsigned int flags;
        GAM_BitGet(m, &pos, &id, 0xd);
        GAM_BitGet(m, &pos, &time, 0x20);
        flags = 0;
        GAM_BitGet(m, &pos, &flags, 0x14);

        c_GAM_mpPl *pl;
        s_GAM_plState88 *st;
        s_GAM_plState88 local;
        if (!skip) {
            pl = GAM_FindPl88(id);
            if (pl && pl->m_f4 && pl->m_f4->Is_2d0_Inside())
                pl = 0;
        } else
            pl = 0;
        if (!pl)
            st = &local;
        else {
            st = &pl->m_1c0;
            if (st->m_0 > 0.0f) {
                if (st->m_0 < time) {
                    pl->Capture();
                    pl->m_118 = 0.0f;
                    pl->m_11c = (time - st->m_0) * 1.2f;
                    if (pl->m_11c > 4.0f)
                        pl->m_118 = pl->m_11c = 1.0f;
                } else {
                    LG(3, "Old status %2.2f / %2.2f", time, st->m_0);
                    pl = 0;
                    st = &local;
                }
            } else {
                pl->Capture();
                pl->m_118 = pl->m_11c = 1.0f;
            }
        }
        st->m_0 = time;

        if (flags & 1) {
            unsigned char b = 0;
            GAM_BitGet(m, &pos, &b, 2);
            st->m_4 = b;
            if (pl)
                pl->m_f4->m_0 = st->m_4;
        }
        if (flags & 2) {
            unsigned char b = 0;
            GAM_BitGet(m, &pos, &b, 3);
            st->m_3c = b;
        }
        if (flags & 4) {
            int v = 0;
            GAM_BitGet(m, &pos, &v, 0xa);
            st->m_3e = (unsigned short)v;
        }
        if (flags & 8) {
            unsigned char b = 0;
            GAM_BitGet(m, &pos, &b, 8);
            st->m_20 = (float)(int)b * 0.00390625f * 6.2831855f - 3.1415927f;
        }
        if (flags & 0x10) {
            unsigned char b = 0;
            GAM_BitGet(m, &pos, &b, 8);
            st->m_24 = (float)(int)b * 0.00390625f * 6.2831855f - 3.1415927f;
        }
        if (flags & 0x20) {
            unsigned char b = 0;
            GAM_BitGet(m, &pos, &b, 1);
            int up = b;
            unsigned char c = 0;
            GAM_BitGet(m, &pos, &c, 8);
            float f = (float)(int)c * 0.00390625f;
            float t = st->m_28 * 0.15915494f;
            float whole = GAM_Trunc(t);
            float frac = t - whole;
            if (frac < 0.0f) {
                frac += 1.0f;
                whole -= 1.0f;
            }
            if (up) {
                if (f < frac)
                    whole += 1.0f;
            } else {
                if (f > frac)
                    whole -= 1.0f;
            }
            float ang = (whole + f) * 6.2831855f;
            st->m_28 = ang;
            st->m_2c = ang + st->m_30;
            st->m_34 = ang + st->m_38;
        }
        if (flags & 0x40) {
            unsigned char b = 0;
            GAM_BitGet(m, &pos, &b, 8);
            st->m_30 = (float)(int)b * 0.00390625f * 6.2831855f - 3.1415927f;
            st->m_2c = st->m_30 + st->m_28;
        }
        if (flags & 0x80) {
            unsigned char b = 0;
            GAM_BitGet(m, &pos, &b, 8);
            st->m_38 = (float)(int)b * 0.00390625f * 6.2831855f - 3.1415927f;
            st->m_34 = st->m_38 + st->m_28;
        }
        if (flags & 0x100) {
            unsigned int v;
            GAM_BitGet(m, &pos, &v, 0x16);
            st->m_14.x = GAM_UnpackFloat(v, 5, 16);
            GAM_BitGet(m, &pos, &v, 0x16);
            st->m_14.y = GAM_UnpackFloat(v, 5, 16);
            int hasZ = 0;
            GAM_BitGet(m, &pos, &hasZ, 1);
            v = hasZ;
            if (hasZ) {
                GAM_BitGet(m, &pos, &v, 0x16);
                st->m_14.z = GAM_UnpackFloat(v, 5, 16);
            }
            if (pl && pl->m_118 != 0.0f) {
                float dist = V_Len(V_Sub(st->m_14, pl->m_134));
                if (dist > 15.0f)
                    pl->m_118 = pl->m_11c = 1.0f;
                else {
                    float w = dist * 0.16666667f;
                    if (w > 5.0f)
                        w = 5.0f;
                    if (w > pl->m_11c)
                        pl->m_11c = w;
                    if (pl->m_11c > 0.5f && dist > 1.0f && GAM_IsAnimId_10173210(st->m_3e)) {
                        c_Vector3 d = V_Sub(st->m_14, pl->m_134);
                        st->m_3e = (unsigned short)GAM_MoveDirAnim(st->m_3e,
                            dist / (pl->m_11c * 0.8333333f), st->m_34, &d);
                    }
                }
            }
        }
        if (flags & 0x800) {
            int v = 0;
            GAM_BitGet(m, &pos, &v, 6);
            st->m_40 = (unsigned short)v;
            v = 0;
            GAM_BitGet(m, &pos, &v, 1);
            st->m_44 = (short)v != 0;
        }
        if (flags & 0x1000) {
            int v = 0;
            GAM_BitGet(m, &pos, &v, 2);
            st->m_42 = (unsigned short)v;
        }
        if (flags & 0x200) {
            float hp;
            GAM_BitGet(m, &pos, &hp, 0x20);
            st->m_58 = hp;
            if (pl)
                pl->m_f4->Func_10188e70(st->m_58, 0, 0, time, 0);
        }
        if (flags & 0x400) {
            unsigned char area = 0;
            GAM_BitGet(m, &pos, &area, 4);
            unsigned int i = area;
            float hp;
            GAM_BitGet(m, &pos, &hp, 0x20);
            st->m_60[i] = hp;
            if (pl)
                ((c_GAM_ply7 *)pl->m_f4)->SetAreaHP(i, hp, 0);
        }
        if (flags & 0x2000) {
            int v = 0;
            GAM_BitGet(m, &pos, &v, 0xa);
            st->m_48 = (short)v;
        }
        if (flags & 0x8000) {
            int v = 0;
            GAM_BitGet(m, &pos, &v, 0xa);
            st->m_4a = (short)v;
        }
        if (flags & 0x10000) {
            int v = 0;
            GAM_BitGet(m, &pos, &v, 0xa);
            if (v & 0xfffffe00)
                v += 0xfffffc00;
            st->m_46 = (short)v;
        }
        if (flags & 0x4000) {
            int v = 0;
            GAM_BitGet(m, &pos, &v, 0xa);
            st->m_4c = (short)v;
        }
        if (pl) {
            pl->m_2d80 = st->m_48;
            pl->m_2d84 = st->m_4a;
            pl->m_2d7c = st->m_46;
            pl->m_2d88 = st->m_4c;
        }
        if (flags & 0x20000)
            GAM_BitGet(m, &pos, st->m_4e, 0x48);
        if (flags & 0x40000) {
            unsigned char look[8];
            GAM_BitGet(m, &pos, look, 0x30);
            if (g_107c0fa0) {
                s_GAM_look88 *l = (s_GAM_look88 *)g_107c0fa0[0x3030 / 4];
                if (l) {
                    l->m_1c = look[0];
                    l->m_20 = *(short *)(look + 1);
                    l->m_1d = look[3];
                    l->m_1e = look[4];
                    l->m_1f = look[5];
                    l->m_10 = 1;
                }
            }
        }
        if (flags & 0x80000) {
            unsigned char c;
            GAM_BitGet(m, &pos, &c, 1);
            if (c) {
                GAM_BitGet(m, &pos, st->m_8, 8);
                GAM_BitGet(m, &pos, st->m_c, 0x20);
                GAM_BitGet(m, &pos, st->m_10, 0x20);
            } else
                st->m_8[0] = 0;
        }
    }
    if (pos & 7)
        return (pos >> 3) + 1;
    return pos >> 3;
}

// Swarm 37: small helpers, sector sphere test, chat history packer, node state loader.
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

class c_GAM_refObj {
public:
    void Release();                                 // 0x100018a0
};
class c_GAM_wnd5;
class c_GAM_nodeOwner : public c_GAM_refObj {};
class c_GAM_node {
public:
    c_GAM_nodeOwner *GetOwnerRef();                 // 0x10002710
};
int GAM_MsgBox(c_GAM_wnd5 *w, unsigned short *text, unsigned short *cap, int a, int b);  // 0x10012c70
void GAM_100ead70(int a, int b, int c);             // 0x100ead70

class c_GAM_1071bbe8 {
public:
    int _00[3];
    c_GAM_node *m_c;
};
extern c_GAM_1071bbe8 *g_1071bbe8;

inline c_GAM_node *GAM_PickParent(c_GAM_node **p) { return p ? g_1071bbe8->m_c : *p; }

static __forceinline void GAM_GetParent(c_GAM_1071bbe8 *g, c_GAM_node **out)
{
    if (out)
        *out = g->m_c;
}

// FUNCTION: GAME 0x100ead10
void GAM_100ead10(int a, unsigned short *text, unsigned short *cap)
{
    if (g_1071bbe8) {
        if (text && cap) {
            c_GAM_node *n;
            GAM_GetParent(g_1071bbe8, &n);
            c_GAM_nodeOwner *o = n->GetOwnerRef();
            GAM_MsgBox((c_GAM_wnd5 *)o, text, cap, 1, 0);
            o->Release();
        }
        GAM_100ead70(a, 0, 0);
    }
}

#pragma optimize("y", off)
// STUB: GAME 0x1014b4f0 registers, frame pointer
float GAM_1014b4f0(unsigned int v, int n, int m)
{
    if (!((v - (1 << n) - 3) << (31 - n - m)))
        return 0.0f;
    union { unsigned int u; float f; } r;
    r.u = v << 31;
    v >>= 1;
    char c = (char)(v & 0xff);
    c <<= 8 - n;
    c >>= 8 - n;
    r.u |= (unsigned int)(unsigned char)(c + 0x80) << 23;
    r.u |= ((v >> n) << (23 - m)) & 0x7fffff;
    return r.f;
}
#pragma optimize("", on)

struct s_SW37_ball {
    c_Vector3 m_0;
    float m_c;
};
struct s_SW37_vol {
    int _00[3];
    unsigned int m_c;
    s_SW37_ball *m_10;
};

inline int GAM_InBall(const s_SW37_ball &b, c_Vector3 p)
{
    float x = b.m_0.x - p.x;
    float y = b.m_0.y - p.y;
    float z = b.m_0.z - p.z;
    float r = b.m_c;
    return x * x + y * y + z * z < r * r;
}

class c_SW37_vols {
public:
    int Find(c_Vector3 *pos, unsigned int *count, s_SW37_vol **out);

    int _00[0x233];
    unsigned int m_8cc;
    s_SW37_vol *m_8d0[1];
};

// STUB: GAME 0x100c8040 pointer strength reduction and registers
int c_SW37_vols::Find(c_Vector3 *pos, unsigned int *count, s_SW37_vol **out)
{
    unsigned int n = 0;
    for (unsigned int i = 0; i < m_8cc; i++) {
        s_SW37_vol *v = m_8d0[i];
        if (v->m_c) {
            for (unsigned int j = 0; j < v->m_c; j++) {
                if (GAM_InBall(v->m_10[j], *pos)) {
                    if (n == *count)
                        return 0;
                    out[n++] = v;
                    break;
                }
            }
        }
    }
    if (n) {
        *count = n;
        return 1;
    }
    for (unsigned int k = 0; k < m_8cc; k++) {
        if (!m_8d0[k]->m_c) {
            *out = 0;
            *count = 1;
            return 1;
        }
    }
    *count = 0;
    return 1;
}

#pragma pack(push, 2)
struct s_SW37_pos {
    int m_0, m_4, m_8;
    short m_c;
};
#pragma pack(pop)
struct s_SW37_quad { int m_0[4]; };
struct s_SW37_pstr {
    unsigned char m_len;
    char m_s[0x32];
};
struct s_SW37_entry {
    short m_0;
    short _02;
    s_SW37_quad m_4;
    s_SW37_pos m_14;
    short _22;
    int m_24;
    s_SW37_pstr m_28[10];
    short _226;
};
class c_SW37_hist {
public:
    unsigned int Pack(unsigned char *buf, unsigned int size);

    unsigned int m_0;
    unsigned int m_4;
    s_SW37_entry m_8[200];
};

// FUNCTION: GAME 0x10149f20
unsigned int c_SW37_hist::Pack(unsigned char *buf, unsigned int size)
{
    *(short *)buf = (short)m_0;
    *(short *)(buf + 2) = (short)m_4;
    unsigned int len = 4;
    unsigned int start = m_0 < 200 ? 0 : m_4;
    unsigned int i = start;
    if (m_0) {
        do {
            if (len + 0x228 >= size)
                return 0;
            s_SW37_entry *e = &m_8[i];
            *(short *)(buf + len) = e->m_0;
            len += 2;
            *(s_SW37_quad *)(buf + len) = e->m_4;
            len += 16;
            *(s_SW37_pos *)(buf + len) = e->m_14;
            len += 14;
            buf[len] = (unsigned char)e->m_24;
            len++;
            for (unsigned int j = 0; j < (unsigned int)e->m_24; j++) {
                buf[len] = e->m_28[j].m_len;
                len++;
                if (e->m_28[j].m_len) {
                    memcpy(buf + len, e->m_28[j].m_s, e->m_28[j].m_len);
                    len += e->m_28[j].m_len;
                }
            }
            if (++i == 200)
                i = 0;
        } while (i != start && i < m_0);
    }
    return len;
}

struct s_SW37_vals {
    int m_0;
    unsigned int m_4;
    int *m_8;
};
struct s_SW37_st {
    int _00[3];
    int m_c;
    int m_10;
    float m_14;
    float m_18;
};
union s_SW37_flags {
    unsigned int all;
    struct {
        unsigned int low : 4;
        unsigned int mid : 3;
    } bits;
};
struct s_SW37_obj {
    int m_0;
    s_SW37_flags m_4;
    int _08[3];
    int m_14;
    s_SW37_vals *m_18;
    int _1c[3];
    s_SW37_st *m_28;
};
extern unsigned int g_1054eec4;

inline int GAM_Rd37(const unsigned char *buf, int *pos)
{
    int v = *(const int *)(buf + *pos);
    return v;
}

// FUNCTION: GAME 0x10081e00
void GAM_10081e00(s_SW37_obj *o, const unsigned char *buf, int *pos)
{
    int *w = pos;
    *w += 8;
    s_SW37_vals *d = (o && o->m_14 == 1) ? o->m_18 : 0;
    int n = buf[(*w)++];
    unsigned int k;
    for (k = 0; k < n; k++) {
        if (d && d->m_4 > k)
            d->m_8[k] = *(const int *)(buf + *w);
        *w += 4;
    }
    if (buf[*w] == 0xff) {
        (*w)++;
        if (d)
            d->m_0 = *(const int *)(buf + *w);
        *w += 4;
    }
    n = buf[(*w)++];
    for (unsigned int k2 = 0; k2 < n; k2++)
        *w += 4;
    if (o) {
        s_SW37_flags old = o->m_4;
        o->m_4.all = (*(const unsigned int *)(buf + *w));
        *w += 4;
        int v = old.bits.mid;
        o->m_4.bits.mid = v;
        o->m_28->m_14 = *(const float *)(buf + *w);
        *w += 4;
        o->m_28->m_14 = o->m_28->m_14 > 0.0f ? o->m_28->m_14 : 0.0f;
        if (g_1054eec4 > 0xff000001) {
            o->m_28->m_18 = *(const float *)(buf + *w);
            *w += 4;
            o->m_28->m_18 = o->m_28->m_18 > 0.0f ? o->m_28->m_18 : 0.0f;
        }
        o->m_28->m_c = *(const int *)(buf + *w);
        *w += 4;
        o->m_28->m_10 = *(const int *)(buf + *w);
        *w += 4;
    }
    else if (g_1054eec4 > 0xff000001)
        *w += 0x14;
    else
        *w += 0x10;
}

// logs.dll: reads the text properties of a mesh into its render object.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

struct s_Mesh {
    unsigned int m_n;           // +0x00
    unsigned int m_36;          // +0x04
    char *m_prop;               // +0x08
};

struct s_NODphy {
    int m_0;                    // +0x00
    unsigned long m_flags;      // +0x04
    int m_defMat;               // +0x08 four letters
    float m_weight;             // +0x0c
    float m_moment;             // +0x10
    float m_density;            // +0x14
    int m_colShp;               // +0x18
    int m_misShp;               // +0x1c
};

struct c_POS;

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    int _48[16];
    s_NODphy *m_88;             // +0x88
};

struct s_RobjLod {
    int m_flags;                // +0x00
    int m_n;                    // +0x04
    float *m_dist2;             // +0x08
    void **m_obj;               // +0x0c
    float m_dol2;               // +0x10
    int m_14;                   // +0x14
    float m_alphaMult;          // +0x18
    int m_1c, m_20;             // +0x1c
};

struct s_RobjLight {
    float m_0, m_4;             // +0x00
    float m_8, m_c, m_10;       // +0x08
};

class c_Robj {
public:
    void *m_vt;                 // +0x00
    unsigned long m_flags;      // +0x04
    s_NOD *m_nod;               // +0x08
    int m_0c, m_10;
    int m_14;                   // +0x14
    s_RobjLod *m_18;            // +0x18
    int m_1c, m_20;
    s_RobjLight *m_24;          // +0x24
};

struct s_TexAnim {
    unsigned char m_type;       // +0x00
    unsigned char m_1, m_2;     // +0x01
    float m_4, m_8;             // +0x04
    float m_c, m_10;            // +0x0c
    float m_14, m_18;           // +0x14
    float m_1c, m_20;           // +0x1c
};

struct s_TexAnims {
    int m_0;                    // +0x00
    unsigned char m_on[4];      // +0x04
    s_TexAnim m_a[3];           // +0x08
};

extern HANDLE g_110cb9f0;
extern int g_1018c990;
extern int g_1018c994;
extern int *g_1018fe4c;
extern int g_1022d5e0[16];

#define ANIMS ((s_TexAnims *)g_1018fe4c)

void *INI_read(char *buf, ulong len, char *sect, char *fmt, ulong *n, int hex); // 0x10068410
void INI_release(void *p); // 0x10068950
void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

static __forceinline void NeedPhy(s_NOD *n)
{
    if (!n->m_88) {
        n->m_88 = (s_NODphy *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NODphy));
        memset(n->m_88, 0, sizeof(s_NODphy));
        n->m_88->m_0 = 1;
    }
}

static __forceinline s_RobjLod *NewLod(c_Robj *o)
{
    s_RobjLod *l = (s_RobjLod *)HeapAlloc(g_110cb9f0, 0, sizeof(s_RobjLod));
    o->m_18 = l;
    memset(l, 0, sizeof(s_RobjLod));
    l->m_1c = -1;
    l->m_20 = -1;
    return l;
}

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

// STUB: LOGS 0x10005f70 registers
void LOG_10005f70(c_Robj *o, s_Mesh *m, unsigned int *flags)
{
    ulong n;
    ulong len;
    int inf;
    ulong i;
    void *p;
    s_RobjLod *l;
    if (!m->m_prop)
        return;
    for (len = 0; m->m_prop[len]; len++)
        ;
    len++;
    inf = 0x7f800000;
    p = INI_read(m->m_prop, len, "BarAnim", "ii", &n, 0);
    if (n > 0) {
        g_1018c990 = ((int *)p)[0];
        g_1018c994 = ((int *)p)[1];
        INI_release(p);
        *flags |= 0x8000;
        return;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Ladder", "i", &n, 0);
    if (n > 0)
        *flags |= 0x10000;
    INI_release(p);
    p = INI_read(m->m_prop, len, "Phy_weight", "f", &n, 0);
    if (n > 0) {
        NeedPhy(o->m_nod);
        o->m_nod->m_88->m_weight = *(float *)p;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Phy_moment", "f", &n, 0);
    if (n > 0) {
        NeedPhy(o->m_nod);
        o->m_nod->m_88->m_moment = *(float *)p;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Phy_density", "f", &n, 0);
    if (n > 0) {
        NeedPhy(o->m_nod);
        o->m_nod->m_88->m_density = *(float *)p;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Phy_defmat", "s", &n, 0);
    if (n > 0) {
        NeedPhy(o->m_nod);
        unsigned char *s = (unsigned char *)p;
        if (s[0] >= 'a' && s[0] <= 'z')
            s[0] -= 0x20;
        if (s[1] >= 'a' && s[1] <= 'z')
            s[1] -= 0x20;
        o->m_nod->m_88->m_defMat = *(int *)p;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Phy_colshp", "i", &n, 0);
    if (n > 0) {
        NeedPhy(o->m_nod);
        o->m_nod->m_88->m_colShp = *(int *)p;
        if (o->m_nod->m_88->m_colShp == 4 || o->m_nod->m_88->m_colShp == 6)
            o->m_nod->m_88->m_flags |= 4;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Phy_misshp", "i", &n, 0);
    if (n > 0) {
        NeedPhy(o->m_nod);
        o->m_nod->m_88->m_misShp = *(int *)p;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Phy_status", "i", &n, 0);
    if (n > 0) {
        NeedPhy(o->m_nod);
        switch (*(int *)p) {
        case 3:
            o->m_nod->m_88->m_flags |= 1;
            o->m_nod->m_88->m_flags |= 0x10;
            break;
        case 2:
            o->m_nod->m_88->m_flags |= 1;
            break;
        case 1:
            o->m_nod->m_88->m_flags |= 2;
            break;
        }
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Phy_WPObstacle", "i", &n, 0);
    if (n > 0 && *(int *)p)
        o->m_nod->m_88->m_flags |= 8;
    INI_release(p);
    p = INI_read(m->m_prop, len, "TexMove", "iff", &n, 0);
    if (n > 0) {
        *flags |= 0x2000;
        g_1018fe4c = (int *)HeapAlloc(g_110cb9f0, 0, sizeof(s_TexAnims));
        memset(g_1018fe4c, 0, sizeof(s_TexAnims));
        float *f = (float *)p;
        for (i = 0; i < n; i++) {
            ulong id = *(ulong *)f++;
            if (id < 3) {
                ANIMS->m_on[id] = 1;
                ANIMS->m_a[id].m_type = 0;
                ANIMS->m_a[id].m_c = *f++;
                ANIMS->m_a[id].m_10 = *f++;
                ANIMS->m_a[id].m_4 = 0;
                ANIMS->m_a[id].m_8 = 0;
            } else {
                LG(1, "TexMove: Incorrect tex_id (%d), max is %d", id, 2);
                f += 2;
            }
        }
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "TexPing", "ifffifffi", &n, 0);
    if (n > 0) {
        *flags |= 0x2000;
        if (!g_1018fe4c) {
            g_1018fe4c = (int *)HeapAlloc(g_110cb9f0, 0, sizeof(s_TexAnims));
            memset(g_1018fe4c, 0, sizeof(s_TexAnims));
        }
        float *f = (float *)p;
        for (i = 0; i < n; i++) {
            ulong id = *(ulong *)f++;
            if (id < 3) {
                ANIMS->m_on[id] = 1;
                ANIMS->m_a[id].m_type = 1;
                ANIMS->m_a[id].m_c = *f++;
                ANIMS->m_a[id].m_14 = *f++;
                ANIMS->m_a[id].m_18 = *f++ - ANIMS->m_a[id].m_14;
                ANIMS->m_a[id].m_1 = *(int *)f++ != 0;
                ANIMS->m_a[id].m_10 = *f++;
                ANIMS->m_a[id].m_1c = *f++;
                ANIMS->m_a[id].m_20 = *f++ - ANIMS->m_a[id].m_1c;
                ANIMS->m_a[id].m_2 = *(int *)f++ != 0;
            } else {
                LG(1, "TexPing: Incorrect tex_id (%d), max is %d", id, 2);
                f += 8;
            }
        }
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Lod", "f", &n, 0);
    if (n > 0) {
        o->m_14 = 1;
        l = NewLod(o);
        l->m_alphaMult = 0.8f;
        l->m_n = n;
        l->m_dist2 = (float *)HeapAlloc(g_110cb9f0, 0, n * 4);
        l->m_obj = (void **)HeapAlloc(g_110cb9f0, 0, n * 4);
        for (i = 0; i < n; i++) {
            if (((float *)p)[i] > 0.0f) {
                float v = ((float *)p)[i];
                l->m_dist2[i] = v * v;
            } else
                l->m_dist2[i] = *(float *)&inf;
        }
        memset(l->m_obj, 0, n * 4);
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "LastLodAlpha", "i", &n, 0);
    if (n > 0 && *(int *)p && o->m_14 == 1) {
        l = o->m_18;
        l->m_flags |= 1;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Dol", "f", &n, 0);
    if (n == 1) {
        o->m_14 = 1;
        if (!o->m_18) {
            l = NewLod(o);
            l->m_alphaMult = 0.8f;
        }
        float v = *(float *)p;
        l->m_dol2 = v * v;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "AlphaMult", "f", &n, 0);
    if (n == 1) {
        o->m_14 = 1;
        if (!o->m_18)
            l = NewLod(o);
        l->m_alphaMult = *(float *)p;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "DolNoAlpha", "i", &n, 0);
    if (n == 1)
        l->m_flags |= 2;
    INI_release(p);
    p = INI_read(m->m_prop, len, "Islod", "f", &n, 0);
    if (n == 1 || o->m_nod->m_name[0] == '>') {
        o->m_14 = 2;
        FREE(o->m_18);
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Isdstr", "f", &n, 0);
    if (n == 1) {
        COM_message("Isdstr keyword not supported");
        FREE(o->m_18);
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Lighting", "fffff", &n, 0);
    if (n == 1) {
        float *f = (float *)p;
        o->m_24 = (s_RobjLight *)HeapAlloc(g_110cb9f0, 0, sizeof(s_RobjLight));
        o->m_24->m_0 = f[0];
        o->m_24->m_4 = f[1];
        o->m_24->m_8 = f[2] * (1.0f / 255.0f);
        o->m_24->m_c = f[3] * (1.0f / 255.0f);
        o->m_24->m_10 = f[4] * (1.0f / 255.0f);
        o->m_24->m_0 = o->m_24->m_0 > 0.0f ? o->m_24->m_0 : 0.0f;
        o->m_24->m_4 = o->m_24->m_4 > 0.0f ? o->m_24->m_4 : 0.0f;
    }
    INI_release(p);
    p = INI_read(m->m_prop, len, "Wobble", "ffffff", &n, 0);
    if (n == 1) {
        float *f = (float *)p;
        *flags |= 0x1000;
        memset(g_1022d5e0, 0, sizeof(g_1022d5e0));
        ((float *)g_1022d5e0)[7] = f[0] * 0.017453292f;
        ((float *)g_1022d5e0)[8] = f[1] * 0.017453292f;
        ((float *)g_1022d5e0)[9] = f[2] * 0.017453292f;
        ((float *)g_1022d5e0)[4] = f[3];
        ((float *)g_1022d5e0)[5] = f[4];
        ((float *)g_1022d5e0)[6] = f[5];
    }
    INI_release(p);
}

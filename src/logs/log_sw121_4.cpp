// logs.dll: creation of a shader (state blocks) from a parsed description.
#include <windows.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

struct s_SHstage {
    char a, b, c;
};

struct s_SHsrcpass {            // 0x20 bytes
    int _00;
    char m_c0, m_c1, m_c2;      // +0x04
    char m_c3, m_c4, m_c5;      // +0x07
    char m_c6;                  // +0x0a
    char _0b;
    int m_0c;                   // +0x0c
    ulong m_stages;             // +0x10
    s_SHstage m_st[4];          // +0x14
};

struct s_SHdesc {
    ulong m_n;                  // +0x00
    s_SHsrcpass m_pass[4];      // +0x04
    int m_84;                   // +0x84
};

struct s_SHpass {               // 0x24 bytes
    ulong m_flags;
    ulong m_h[2];
    int m_0c;
    ulong m_stages;
    int m_14[4];
};

class c_SH {
public:
    ulong m_n;                  // +0x00
    s_SHpass *m_pass;           // +0x04
    int m_8;                    // +0x08

    c_SH() { m_n = 0; m_pass = 0; m_8 = 0; }
};

struct s_SBdesc {
    int m_n;
    int *m_index;
    int *m_type;
    ulong *m_val;
};

class c_RenDev {
public:
#define V4(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
#define V64(n) V16(n##a) V16(n##b) V16(n##c) V16(n##d)
    V64(a) V16(b) V4(c)
    virtual void SetSBMode(int m);                  // +0x150
    V16(d) V4(e) V4(f)
    virtual ulong TEX_GetMaxStages();               // +0x1b4
    V16(g) V16(h) V16(i) V4(j)
    virtual void v162();
    virtual ulong CreateSB(s_SBdesc *d, int *fail); // +0x28c
};

extern c_RenDev *g_1036f8a0;

void LG(ulong lvl, char *fmt, ...); // 0x10138220

// STUB: LOGS 0x10104a10 register allocation
c_SH *LOG_10104a10(s_SHdesc *d, int *err, int f)
{
    ulong val[32];
    int type[32];
    int index[32];
    if (err)
        *err = 0;
    if (d->m_n > 1 && f) {
        LG(3, "COM_SH_Create: phases>1 - mutlipass rendering disabled");
        return 0;
    }
    ulong i;
    for (i = 0; i < d->m_n; i++) {
        if (d->m_pass[i].m_stages > g_1036f8a0->TEX_GetMaxStages()) {
            LG(3, "COM_SH_Create: stages>i3d->TEX_GetMaxStages   (%d>%d)", d->m_pass[i].m_stages,
               g_1036f8a0->TEX_GetMaxStages());
            return 0;
        }
    }
    c_SH *sh = (c_SH *)HeapAlloc(g_110cb9f0, 0, sizeof(c_SH));
    sh->m_n = 0;
    sh->m_pass = 0;
    sh->m_8 = 0;
    sh->m_8 = d->m_84;
    sh->m_n = d->m_n;
    sh->m_pass = (s_SHpass *)HeapAlloc(g_110cb9f0, 0, d->m_n * sizeof(s_SHpass));
    s_SHpass *out = sh->m_pass;
    for (i = 0; i < d->m_n; i++, out++) {
        s_SHsrcpass *p = &d->m_pass[i];
        out->m_0c = p->m_0c;
        out->m_flags = 0;
        out->m_stages = p->m_stages;
        ulong j;
        for (j = 0; j < out->m_stages; j++)
            out->m_14[j] = p->m_st[j].a % 100;
        s_SBdesc sb;
        int fail;
        sb.m_index = index;
        sb.m_n = 0;
        sb.m_type = type;
        sb.m_val = val;
        if (p->m_c0 != 2) {
            val[0] = p->m_c0;
            type[0] = 1;
            type[1] = 2;
            val[1] = p->m_c1;
            type[2] = 3;
            val[2] = p->m_c2;
            sb.m_n = 3;
        } else
            out->m_flags |= 2;
        if (p->m_c3 != 2) {
            val[sb.m_n] = p->m_c3;
            type[sb.m_n] = 0xb;
            sb.m_n++;
            type[sb.m_n] = 0xc;
            val[sb.m_n] = p->m_c4;
            sb.m_n++;
            type[sb.m_n] = 0xd;
            val[sb.m_n] = (unsigned char)p->m_c5;
            sb.m_n++;
        } else
            out->m_flags |= 1;
        if (p->m_c6) {
            type[sb.m_n] = 0x15;
            val[sb.m_n] = p->m_c6;
            sb.m_n++;
        } else
            out->m_flags |= 4;
        for (j = 0; j < p->m_stages; j++) {
            if (p->m_st[j].c) {
                switch (j) {
                case 0: out->m_flags |= 8; break;
                case 1: out->m_flags |= 0x10; break;
                case 2: out->m_flags |= 0x20; break;
                case 3: out->m_flags |= 0x40; break;
                }
            }
            val[sb.m_n] = p->m_st[j].b;
            index[sb.m_n] = j;
            type[sb.m_n] = 0x65;
            sb.m_n++;
            val[sb.m_n] = p->m_st[j].a;
            index[sb.m_n] = j;
            type[sb.m_n] = 0x66;
            sb.m_n++;
        }
        g_1036f8a0->SetSBMode(0);
        out->m_h[0] = g_1036f8a0->CreateSB(&sb, &fail);
        g_1036f8a0->SetSBMode(1);
        out->m_h[1] = g_1036f8a0->CreateSB(&sb, &fail);
        if (fail && err)
            *err = 1;
    }
    g_1036f8a0->SetSBMode(0);
    return sh;
}

// logs.dll: collision material ini file loading.
#include <windows.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

struct s_COM_missilegroup {     // 0x2c bytes
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    float m_18;                 // +0x18
    float m_1c;                 // +0x1c
    float m_20;                 // +0x20
    int m_24;                   // +0x24
    float m_28;                 // +0x28
};

struct s_COM_chargroup {        // 0xc bytes
    int m_0;
    int m_4;
    float m_8;
};

class c_COM_ColMat {
public:
    s_COM_missilegroup m_grp[12];   // +0x000 (0x210)
    int m_210;                      // +0x210 flags
    int m_214;
    int m_218;
    int m_21c;
    float m_220;
    float m_224;
    float m_228;
    float m_22c;
    int m_230;
    s_COM_chargroup m_chr[8][32];   // +0x234
    int m_e34;
    int m_e38;
    float m_e3c;
    float m_e40;
    float m_e44;
    float m_e48;
    float m_e4c;
    int m_e50;
    int m_e54;                      // water level
    int m_e58;                      // water colour
    int m_e5c;
    int m_e60;
    int _e64[3];
    int m_e70;
    int m_e74;
    float m_e78;
    int m_e7c[2];
    int m_e84[2];
    int m_e8c;
    int m_e90;
    float m_e94;
    float m_e98;
    float m_e9c;
    float m_ea0;
    int m_ea4;
    int m_ea8;
    float m_eac;
    float m_eb0;
    int m_eb4;
    int m_eb8;
    float m_ebc;
    c_COM_ColMat *m_ec0;            // +0xec0 wet variant

    int Load(char *name); // 0x1003ee10
};

int CRP_GetFilename(char *name, char *out, int f); // 0x1013c500
ulong CRP_ReadFile(char *name, char *out, ulong max); // 0x1013c5c0
int BF_FileExist(char *name); // 0x1001c750
unsigned __int64 BF_FileSize(char *name); // 0x1001c780
void *INI_read(char *buf, ulong len, char *sect, char *fmt, ulong *n, int hex); // 0x10068410
void INI_release(void *p); // 0x10068950
void COM_message(char *fmt, ...); // 0x101383a0

#define NOINT 0x1f2e3d4c
#define NOFLT 321321.125f

static inline void SetI(int &d, int v) { if (v != NOINT) d = v; }
static inline void SetF(float &d, float v) { if (v != NOFLT) d = v; }

union u_v { int i; float f; };

#define READ(sect, fmt) v = (u_v *)INI_read(buf, len, sect, fmt, &n, 1); e = v;
#define DONE INI_release(v);

// STUB: LOGS 0x1003ee10 register allocation
int c_COM_ColMat::Load(char *name)
{
    char crp[256];
    ulong n, len, i;
    u_v *v, *e;
    CRP_GetFilename(name, crp, 1);
    if (!BF_FileExist(crp))
        return 0;
    ulong size = (ulong)BF_FileSize(crp);
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, size + 1);
    len = CRP_ReadFile(name, buf, size);

    READ("MAT_MISSILE_GROUP", "iifffffiiiif")
    for (i = 0; i < n; i++, e += 12) {
        int id = e[0].i;
        if (id == NOINT) {
            COM_message("MAT_MISSILE_GROUP id must be specified");
            INI_release(v);
            return 0;
        }
        int val = e[1].i;
        if (val != NOINT) {
            if (val == 2)
                m_grp[id].m_0 = 100;
            else
                m_grp[id].m_0 = val;
        }
        SetF(m_grp[id].m_14, e[2].f);
        SetF(m_grp[id].m_18, e[3].f);
        if (e[4].f != NOFLT)
            m_grp[id].m_1c = e[4].f - m_grp[id].m_14;
        if (e[5].f != NOFLT)
            m_grp[id].m_20 = e[5].f - m_grp[id].m_18;
        SetF(m_grp[id].m_10, e[6].f);
        SetI(m_grp[id].m_4, e[7].i);
        SetI(m_grp[id].m_8, e[8].i);
        SetI(m_grp[id].m_c, e[9].i);
        SetI(m_grp[id].m_24, e[10].i);
        float r = e[11].f;
        if (r != NOFLT) {
            m_grp[id].m_28 = r * r;
            if (m_grp[id].m_28 < 0.1f)
                m_grp[id].m_28 = 100.0f;
        }
    }
    DONE

    READ("MAT_MISSILE_EXT", "iff")
    for (i = 0; i < n; i++, e += 3) {
        ulong id = e[0].i;
        if (id < 2) {
            m_e7c[id] = e[1].i;
            m_e84[id] = e[2].i;
        } else
            COM_message("MAT_MISSILE_EXT= %d [our of range] : %s", id, name);
    }
    DONE

    READ("MAT_WATERLEVEL", "iiiiffi")
    for (i = 0; i < n; i++, e += 7) {
        m_e54 = e[0].i;
        m_e58 = (((e[1].i << 8) + e[2].i) << 8) + e[3].i;
        m_e5c = e[4].i;
        m_e60 = e[5].i;
        m_e70 = e[6].i;
    }
    DONE

    READ("MAT_CHAR_GROUP", "iiiif")
    for (i = 0; i < n; i++, e += 5) {
        ulong grp = e[0].i;
        ulong ev = e[1].i;
        if (grp >= 8) {
            COM_message("MAT_CHAR_GROUP: group_id > %d", 7);
            break;
        }
        if (ev >= 32) {
            COM_message("MAT_CHAR_GROUP: event_id > %d", 31);
            break;
        }
        if (ev) {
            if (e[2].i != NOINT)
                m_chr[grp][ev].m_0 = e[2].i;
            SetI(m_chr[grp][ev].m_4, e[3].i);
            SetF(m_chr[grp][ev].m_8, e[4].f);
        }
    }
    DONE

#define EACH(k) for (i = 0; i < n; i++, e += k)
    READ("MAT_CHAR_SLOWDOWN", "i")
    EACH(1) SetI(m_214, e[0].i);
    DONE

    READ("MAT_GOTHROW", "iifff")
    EACH(5) {
        SetI(m_218, e[0].i);
        SetI(m_21c, e[1].i);
        SetF(m_220, e[2].f);
        SetF(m_224, e[3].f);
        SetF(m_22c, e[4].f);
    }
    DONE

    READ("MAT_AIVISIBILITY", "f")
    EACH(1) SetF(m_228, e[0].f);
    DONE

    READ("MAT_RAIN", "i")
    EACH(1) SetI(m_230, e[0].i);
    DONE

    READ("MAT_BURN", "ifffi")
    EACH(5) {
        SetI(m_e34, e[0].i);
        SetF(m_e3c, e[1].f);
        SetF(m_e40, e[2].f);
        SetF(m_e44, e[3].f);
        SetI(m_e38, e[4].i);
    }
    DONE

    READ("MAT_PHS_LOOSER", "ff")
    EACH(2) {
        SetF(m_e48, e[0].f);
        SetF(m_e4c, e[1].f);
        if (m_e48 < 0.01f)
            m_e48 = 0.01f;
        if (m_e4c < 0.01f)
            m_e4c = 0.01f;
    }
    DONE

    READ("MAT_SNDMAT", "i")
    EACH(1) SetI(m_e50, e[0].i);
    DONE

    READ("MAT_VEH", "i")
    EACH(1) SetI(m_e74, e[0].i);
    DONE

    READ("MAT_CARPTC", "iiffff")
    EACH(6) {
        SetI(m_e8c, e[0].i);
        SetI(m_e90, e[1].i);
        SetF(m_e94, e[2].f);
        SetF(m_e98, e[3].f);
        SetF(m_e9c, e[4].f);
        SetF(m_ea0, e[5].f);
    }
    DONE

    READ("MAT_DAMAGE", "f")
    EACH(1) SetF(m_e78, e[0].f);
    DONE

#define FLAG(bit) EACH(1) { if (e[0].i != NOINT) { if (e[0].i) m_210 |= bit; else m_210 &= bit; } }
    READ("MAT_NOSHADOW", "i")
    FLAG(1)
    DONE

    READ("MAT_PLAYERNOFRICTION", "i")
    FLAG(2)
    DONE

    READ("MAT_AISEETHRU", "i")
    FLAG(4)
    DONE

    READ("MAT_EXPL", "ifififi")
    EACH(7) {
        SetI(m_ea4, e[0].i);
        SetF(m_eac, e[1].f);
        SetI(m_eb4, e[2].i);
        SetF(m_ebc, e[3].f);
        SetI(m_ea8, e[4].i);
        SetF(m_eb0, e[5].f);
        SetI(m_eb8, e[6].i);
    }
    DONE

    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    return 0;
}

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

    void Load(char *name); // 0x1003ee10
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

static __forceinline void SetFlag(int &flags, int v, int bit)
{
    if (v != NOINT) {
        if (v)
            flags |= bit;
        else
            flags &= bit;
    }
}

// FUNCTION: LOGS 0x1003ee10
void c_COM_ColMat::Load(char *name)
{
    char crp[256];
    ulong n, len, i;
    u_v *v, *e;
    int k;
    CRP_GetFilename(name, crp, 1);
    if (!BF_FileExist(crp))
        return;
    ulong size = (ulong)BF_FileSize(crp);
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, size + 1);
    len = CRP_ReadFile(name, buf, size);

    READ("MAT_MISSILE_GROUP", "iifffffiiiif")
    k = 0;
    for (i = 0; i < n; i++) {
        int id = e[k++].i;
        if (id == NOINT) {
            COM_message("MAT_MISSILE_GROUP id must be specified");
            INI_release(v);
            return;
        }
        int val = e[k++].i;
        if (val != NOINT) {
            switch (val) {
            case 2:
                m_grp[id].m_0 = 100;
                break;
            default:
                m_grp[id].m_0 = val;
                break;
            }
        }
        SetF(m_grp[id].m_14, e[k++].f);
        SetF(m_grp[id].m_18, e[k++].f);
        float f = e[k++].f;
        if (f != NOFLT)
            m_grp[id].m_1c = f - m_grp[id].m_14;
        f = e[k++].f;
        if (f != NOFLT)
            m_grp[id].m_20 = f - m_grp[id].m_18;
        SetF(m_grp[id].m_10, e[k++].f);
        SetI(m_grp[id].m_4, e[k++].i);
        SetI(m_grp[id].m_8, e[k++].i);
        SetI(m_grp[id].m_c, e[k++].i);
        SetI(m_grp[id].m_24, e[k++].i);
        float r = e[k++].f;
        if (r != NOFLT) {
            m_grp[id].m_28 = r * r;
            if (m_grp[id].m_28 < 0.1f)
                m_grp[id].m_28 = 100.0f;
        }
    }
    DONE

    READ("MAT_MISSILE_EXT", "iff")
    k = 0;
    for (i = 0; i < n; i++) {
        ulong id = e[k++].i;
        if (id < 2) {
            m_e7c[id] = e[k++].i;
            m_e84[id] = e[k++].i;
        } else {
            COM_message("MAT_MISSILE_EXT= %d [our of range] : %s", id, name);
            k += 2;
        }
    }
    DONE

    READ("MAT_WATERLEVEL", "iiiiffi")
    k = 0;
    for (i = 0; i < n; i++) {
        m_e54 = e[k++].i;
        int cr = e[k++].i;
        int cg = e[k++].i;
        int cb = e[k++].i;
        m_e58 = (((cr << 8) + cg) << 8) + cb;
        m_e5c = e[k++].i;
        m_e60 = e[k++].i;
        m_e70 = e[k++].i;
    }
    DONE

    READ("MAT_CHAR_GROUP", "iiiif")
    k = 0;
    for (i = 0; i < n; i++) {
        ulong grp = e[k++].i;
        ulong ev = e[k++].i;
        if (grp >= 8) {
            COM_message("MAT_CHAR_GROUP: group_id > %d", 7);
            break;
        }
        if (ev >= 32) {
            COM_message("MAT_CHAR_GROUP: event_id > %d", 31);
            break;
        }
        if (ev) {
            SetI(m_chr[grp][ev].m_0, e[k++].i);
            SetI(m_chr[grp][ev].m_4, e[k++].i);
            SetF(m_chr[grp][ev].m_8, e[k++].f);
        } else
            k += 3;
    }
    DONE

    READ("MAT_CHAR_SLOWDOWN", "i")
    k = 0;
    for (i = 0; i < n; i++) SetI(m_214, e[k++].i);
    DONE

    READ("MAT_GOTHROW", "iifff")
    k = 0;
    for (i = 0; i < n; i++) {
        SetI(m_218, e[k++].i);
        SetI(m_21c, e[k++].i);
        SetF(m_220, e[k++].f);
        SetF(m_224, e[k++].f);
        SetF(m_22c, e[k++].f);
    }
    DONE

    READ("MAT_AIVISIBILITY", "f")
    k = 0;
    for (i = 0; i < n; i++) SetF(m_228, e[k++].f);
    DONE

    READ("MAT_RAIN", "i")
    k = 0;
    for (i = 0; i < n; i++) SetI(m_230, e[k++].i);
    DONE

    READ("MAT_BURN", "ifffi")
    k = 0;
    for (i = 0; i < n; i++) {
        SetI(m_e34, e[k++].i);
        SetF(m_e3c, e[k++].f);
        SetF(m_e40, e[k++].f);
        SetF(m_e44, e[k++].f);
        SetI(m_e38, e[k++].i);
    }
    DONE

    READ("MAT_PHS_LOOSER", "ff")
    k = 0;
    for (i = 0; i < n; i++) {
        SetF(m_e48, e[k++].f);
        SetF(m_e4c, e[k++].f);
        if (m_e48 < 0.01f)
            m_e48 = 0.01f;
        if (m_e4c < 0.01f)
            m_e4c = 0.01f;
    }
    DONE

    READ("MAT_SNDMAT", "i")
    k = 0;
    for (i = 0; i < n; i++) SetI(m_e50, e[k++].i);
    DONE

    READ("MAT_VEH", "i")
    k = 0;
    for (i = 0; i < n; i++) SetI(m_e74, e[k++].i);
    DONE

    READ("MAT_CARPTC", "iiffff")
    k = 0;
    for (i = 0; i < n; i++) {
        SetI(m_e8c, e[k++].i);
        SetI(m_e90, e[k++].i);
        SetF(m_e94, e[k++].f);
        SetF(m_e98, e[k++].f);
        SetF(m_e9c, e[k++].f);
        SetF(m_ea0, e[k++].f);
    }
    DONE

    READ("MAT_DAMAGE", "f")
    k = 0;
    for (i = 0; i < n; i++) SetF(m_e78, e[k++].f);
    DONE

    READ("MAT_NOSHADOW", "i")
    k = 0;
    for (i = 0; i < n; i++) SetFlag(m_210, e[k++].i, 1);
    DONE

    READ("MAT_PLAYERNOFRICTION", "i")
    k = 0;
    for (i = 0; i < n; i++) SetFlag(m_210, e[k++].i, 2);
    DONE

    READ("MAT_AISEETHRU", "i")
    k = 0;
    for (i = 0; i < n; i++) SetFlag(m_210, e[k++].i, 4);
    DONE

    READ("MAT_EXPL", "ifififi")
    k = 0;
    for (i = 0; i < n; i++) {
        SetI(m_ea4, e[k++].i);
        SetF(m_eac, e[k++].f);
        SetI(m_eb4, e[k++].i);
        SetF(m_ebc, e[k++].f);
        SetI(m_ea8, e[k++].i);
        SetF(m_eb0, e[k++].f);
        SetI(m_eb8, e[k++].i);
    }
    DONE

    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
}

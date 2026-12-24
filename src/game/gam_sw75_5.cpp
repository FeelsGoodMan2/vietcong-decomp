// what the player can interact with: team mate (medic, ammo, ...) or a scripted character
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);

class c_Vector3 {
public:
    float x, y, z;
};

int GAM_AAE_HasAmmo(int i);                         // 0x101d0e50

class c_GAM_Radio {
public:
    int GetPos(c_Vector3 *out);                     // 0x100cdd00
};
class c_GAM_player;
struct s_GAM_plRef {
    c_GAM_player *Get();                            // 0x100cdfa0
    int IsOther();                                  // 0x100cdfb0
    int m_type;
    c_GAM_player *m_pl;
};
class c_GAM_plP {
public:
    void FindNear(c_GAM_player **list, unsigned int *count, float dist, float ang); // 0x1017af90
};

struct s_GAM_wpMode { short m_ammo; short _02[25]; };
struct s_GAM_wpDefI {
    int _00[29];
    int m_74;                       // +0x74
    char _78[0x32];
    s_GAM_wpMode m_aa[1];           // +0xaa
};
class c_GAM_weapM {
public:
    short GetCurBatchMagazineId();                  // 0x101c9eb0
    s_GAM_wpDefI *m_def;
    int _04[8];
    float m_24;                     // +0x24
    int _28[6];
    float m_40;                     // +0x40
    int _44[2];
    float m_4c;                     // +0x4c
};
struct s_GAM_ammoMax { short m_max; short _02; };
extern s_GAM_ammoMax g_1082f95a[];

struct s_GAM_hpI {
    int _00[2];
    float m_8;                      // +0x08
    float m_c;
};
struct s_GAM_teamId { int _00[2]; int m_8; int m_c; };
struct s_GAM_PL_678 {
    s_GAM_teamId *m_0;
    int _04[0x300];
    unsigned int m_c04;             // +0xc04
    int _c08[0x85];
    int m_e1c;                      // +0xe1c
};

class c_GAM_player {
public:
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    int InteractGet(c_GAM_player **out);            // 0x10179790
    c_GAM_weapM *EnsureWeaponI()
    {
        if (!m_448 && m_04 == 3 && m_678->m_c04 < 2) {
            SelectWeapon(2);
            if (!m_448) {
                SelectWeapon(1);
                if (!m_448)
                    SelectWeapon(0);
            }
        }
        return m_448;
    }
    int WeaponReady()
    {
        if (m_448) {
            if (m_6c8)
                return 0;
            if (m_448->m_40 > 0.0f)
                return 0;
            if (!m_448->m_def->m_74) {
                if (m_448->m_4c > 0.0f)
                    return 0;
                if (!(m_448->m_24 >= 1.0f))
                    return 0;
            }
        }
        return 1;
    }

    int _00;
    int m_04;                       // +0x04
    int m_8, m_c;
    int m_10;                       // +0x10
    int _14[0x13];
    int m_60;                       // +0x60
    int _64[0x19];
    int m_c8;                       // +0xc8
    int _cc;
    float m_d0, m_d4;               // +0xd0
    int _d8[0xd];
    int m_10c;                      // +0x10c
    int _110[0x70];
    s_GAM_hpI *m_2d0;               // +0x2d0
    int _2d4[0x19];
    int m_338;                      // +0x338
    int _33c[0x2f];
    c_GAM_weapM *m_3f8[20];         // +0x3f8
    c_GAM_weapM *m_448;             // +0x448
    int m_44c;                      // +0x44c
    int _450;
    short m_454[0x112];             // +0x454
    s_GAM_PL_678 *m_678;            // +0x678
    int _67c[0x13];
    int m_6c8;                      // +0x6c8
};

struct s_GAM_interact {
    int m_0;
    int m_4;                        // result
    int m_8;
    int m_c;
    void *m_10;
    int m_14, m_18;
};
class c_GAM_plScr {
public:
    int m_0;                        // busy
    int _4;
    void *m_8;
    int m_c;                        // script
    int _10[2];
    int m_18;                       // character id
    void InteractGet(s_GAM_interact *p)
    {
        p->m_0 = 4;
        p->m_c = m_18;
        p->m_10 = m_8;
        p->m_14 = 0;
        p->m_18 = 0;
        p->m_4 = 0;
        m_0 = 1;
        COM_EXCP_SetProc(0, 0x63d6e6);
        COM_EXCP_SetProc(7, 0x63d6e6);
        void *r = SCR_ExecScript(m_c, p);
        COM_EXCP_SetProc(0, 0x63d6e7);
        COM_EXCP_SetProc(7, 0x63d6e7);
        m_0 = 0;
        if (!r)
            COM_message("c_GAM_PlScript::InteractGet: %s", SCR_GetExecError(m_c));
    }
};

extern s_GAM_plRef g_106b4508;
extern int g_106b4514;
extern int g_106b4518;
extern int g_10777d2c;
extern c_GAM_plScr *g_10802e18[];
extern unsigned int g_1080d454;
extern c_GAM_player *g_1080d458;

inline int GAM_PlayerKind(c_GAM_player *p)
{
    if (p->m_10 == 1 && p->m_678 && g_1080d458 && g_1080d458->m_8 == p->m_678->m_0->m_8
        && g_1080d458->m_c == p->m_678->m_0->m_c)
        return g_10777d2c == 7 ? 0 : 100;
    for (unsigned int j = 0; j < 20; j++) {
        if (p->m_3f8[j]) {
            switch (p->m_3f8[j]->m_def->m_74) {
            case 2:
                return 2;
            case 3:
                return 3;
            }
        }
    }
    return 0;
}

// STUB: GAME 0x10179790 register assignment and block order in the kind switch; reread ok
int c_GAM_player::InteractGet(c_GAM_player **out)
{
    c_Vector3 pos;
    if (g_106b4514 && !g_106b4518 && g_106b4508.IsOther() && ((c_GAM_Radio *)&g_106b4508)->GetPos(&pos)
        && !g_106b4508.Get()->m_60 && (g_106b4508.Get()->m_338 & 1) && WeaponReady()
        && !(g_106b4508.Get()->m_c8 & 0x80000)) {
        float dx = m_d0 - pos.x;
        float dy = m_d4 - pos.y;
        if (dx * dx + dy * dy < 2.25f) {
            if (out)
                *out = 0;
            return 4;
        }
    }

    c_GAM_player *list[20];
    unsigned int count = 20;
    ((c_GAM_plP *)this)->FindNear(list, &count, 2.8f, 0.9424779f);
    unsigned int i;
    for (i = 0; i < count; i++) {
        c_GAM_player *p = list[i];
        if (!(p->m_2d0->m_8 > 0.0f))
            continue;
        if (p->m_04 != 3)
            continue;
        if (p->m_678->m_e1c == 2)
            continue;
        if (p->m_60)
            continue;
        int kind = GAM_PlayerKind(p);
        switch (kind) {
        case 2:
            if (!(m_2d0->m_8 > 0.0f) || !(m_2d0->m_8 < m_2d0->m_c))
                continue;
            break;
        case 3: {
            if (!EnsureWeaponI())
                continue;
            if (!GAM_AAE_HasAmmo(m_44c))
                continue;
            int mag = EnsureWeaponI()->GetCurBatchMagazineId();
            int t = EnsureWeaponI()->m_def->m_aa[mag].m_ammo;
            if (m_454[t] >= g_1082f95a[t].m_max)
                continue;
            break;
        }
        case 4:
            if (!WeaponReady())
                continue;
            break;
        default:
            if (!kind)
                continue;
            break;
        }
        if (out)
            *out = list[i];
        return kind;
    }

    for (i = 0; i < count; i++) {
        c_GAM_player *p = list[i];
        if (!(p->m_2d0->m_8 > 0.0f))
            continue;
        unsigned int j;
        for (j = 0; j < g_1080d454; j++)
            if (g_10802e18[j]->m_18 == p->m_10c)
                break;
        if (j >= g_1080d454)
            continue;
        c_GAM_plScr *s = g_10802e18[j];
        if (s->m_0)
            continue;
        s_GAM_interact par;
        s->InteractGet(&par);
        if (par.m_4) {
            if (out)
                *out = list[i];
            return par.m_4 + 0xf0000;
        }
    }
    return 0;
}

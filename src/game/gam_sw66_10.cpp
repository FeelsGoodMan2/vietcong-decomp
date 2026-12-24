#include <windows.h>
#include <math.h>

struct s_NOD;
struct c_POS;
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *par, c_POS *pos, unsigned long fl);
__declspec(dllimport) s_NOD *BES_GetNod(s_NOD *n, char *name);
__declspec(dllimport) s_NOD *BES_GetParentEntity(s_NOD *n);

struct c_Vector3 {
    float x, y, z;
};
struct s_ED_mat { float m[4][4]; };
struct s_GAM_xform {
    c_Vector3 m_pos;
    c_Vector3 m_rot;
    c_Vector3 m_scale;
};

class c_GAM_wnode {
public:
    void GetWorld(s_ED_mat *m);                     // 0x10032ee0
    s_ED_mat *World()
    {
        s_ED_mat t;
        GetWorld(&t);
        return &m_c;
    }
    int _00[3];
    s_ED_mat m_c;
    int _4c[4];
    s_GAM_xform *m_xf;              // +0x5c
    int _60;
    unsigned int m_64;
};

struct s_NOD {
    int _00;
    c_GAM_wnode *m_4;
};

inline c_Vector3 GAM_MatPos66(s_ED_mat *m)
{
    if (!m) {
        c_Vector3 z;
        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 0.0f;
        return z;
    }
    float w = 1.0f / m->m[3][3];
    c_Vector3 v;
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}

struct s_GAM_plK66 { int _00[5]; int m_14; };
s_GAM_plK66 *GAM_MP_FindPlayer(int id);             // 0x1014b590

struct s_GAM_nodP;
class c_GAM_item {
public:
    int _00[6];
    struct s_GAM_itemNod { int _00; s_NOD *m_4; } *m_18;
};
c_GAM_item *GAM_ItemCreate(int type, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int stab, s_GAM_nodP *from,
                           int a11, int a12, int a13, int flags);   // 0x100cc2c0

extern s_NOD *g_10830344[2];

struct s_two66 { c_Vector3 a, b; };

class c_GAM_trap {
public:
    void Set(int a, int b, int c, int d, c_Vector3 *pos); // 0x101d1850

    int m_0;
    int m_4;
    unsigned int m_8;
    float m_c;
    int m_10;
    int m_14;
    c_Vector3 m_18;
    c_Vector3 m_24;
    c_Vector3 m_30;
    c_Vector3 m_3c;
    c_GAM_item *m_48;
    s_NOD *m_4c[2];
};

// STUB: GAME 0x101d1850 registers and x87 order in the wire part, logic complete
void c_GAM_trap::Set(int a, int b, int c, int d, c_Vector3 *pos)
{
    m_0 = a;
    m_4 = b;
    if (c == 2 && m_8 < 2)
        m_c = 4.0f;
    m_8 = c;
    m_14 = d;
    s_GAM_plK66 *p = GAM_MP_FindPlayer(d);
    if (p)
        m_10 = p->m_14;
    else
        m_10 = -2;

    if ((unsigned int)c >= 1) {
        m_18 = pos[0];
        if (!m_4c[0])
            m_4c[0] = BES_NOD_Duplicate(g_10830344[0], 0, 0, 0);
        c_GAM_wnode *w = m_4c[0]->m_4;
        w->m_xf->m_pos = m_18;
        w->m_64 |= 4;
        s_NOD *n = BES_GetNod(m_4c[0], "konec dratu");
        if (!n) {
            COM_message("btrap pin, 'konec dratu' not found");
            m_30 = m_18;
        } else
            m_30 = GAM_MatPos66(n->m_4->World());
    }
    if ((unsigned int)c >= 2) {
        *(s_two66 *)&m_18 = *(s_two66 *)pos;
        if (!m_48) {
            c_Vector3 p0 = m_18;
            float dx = m_24.x - p0.x;
            float dy = m_24.y - p0.y;
            float ang = 1.57079637f - (float)atan2(-dx, dy);
            c_Vector3 v = m_24;
            v.z += 0.28f;
            c_Vector3 rot;
            rot.x = 0.0f;
            rot.y = 0.0f;
            rot.z = ang;
            m_48 = GAM_ItemCreate(0x8f, 0, (int)&v, 0, 0, 0, 0, (int)&rot, 0, 0, 0, 1, 0, 0);
            COM_EXCP_SetProc(0, 0x2c040904);
            s_NOD *par = BES_GetParentEntity(m_48->m_18->m_4);
            COM_EXCP_SetProc(0, 0x2c040905);
            s_NOD *n = BES_GetNod(par, "zacatek dratu");
            if (!n) {
                COM_message("btrap grenade, 'zacatek dratu' not found");
                m_3c = m_24;
            } else
                m_3c = GAM_MatPos66(n->m_4->World());

            if (!m_4c[1])
                m_4c[1] = BES_NOD_Duplicate(g_10830344[1], 0, 0, 0);
            c_GAM_wnode *w = m_4c[1]->m_4;
            w->m_xf->m_pos.x = 0.0f;
            w->m_xf->m_pos.y = 0.0f;
            w->m_xf->m_pos.z = 0.0f;
            w->m_64 |= 4;
            w = m_4c[1]->m_4;
            w->m_xf->m_rot.x = 0.0f;
            w->m_xf->m_rot.y = 0.0f;
            w->m_xf->m_rot.z = 0.0f;
            w->m_64 |= 4;
            c_Vector3 e;
            n = BES_GetNod(m_4c[1], "Konec dratu");
            if (!n) {
                COM_message("btrap wire, 'Konec dratu' not found");
                e.x = 0.0f;
                e.y = 0.0f;
                e.z = 0.0f;
            } else
                e = GAM_MatPos66(n->m_4->World());
            w = m_4c[1]->m_4;
            w->m_xf->m_pos = m_30;
            w->m_64 |= 4;

            c_Vector3 dir;
            dir.x = m_3c.x - m_30.x;
            dir.y = m_3c.y - m_30.y;
            dir.z = m_3c.z - m_30.z;
            w = m_4c[1]->m_4;
            w->m_xf->m_rot.x = 0.0f;
            w->m_xf->m_rot.y = (float)atan2(dir.z, (float)sqrt(dir.y * dir.y + dir.x * dir.x));
            w->m_xf->m_rot.z = -(float)atan2(-dir.x, dir.y) - 1.57079637f;
            w->m_64 |= 4;
            w = m_4c[1]->m_4;
            w->m_xf->m_scale.x = (float)sqrt(dir.z * dir.z + dir.y * dir.y + dir.x * dir.x) /
                                 (float)sqrt(e.x * e.x + e.z * e.z + e.y * e.y);
            w->m_64 |= 0xc;
        }
    }
}

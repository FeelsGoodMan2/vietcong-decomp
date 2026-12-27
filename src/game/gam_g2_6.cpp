// Part A group 6: editor deleting dtors, NiG check, anim-editor UI update, EffSph collector, save modes, eqp cleanup.
#include <windows.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_NOD;
class c_ISKE;
class c_COM_ColMat;

__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) s_NOD *BES_NOD_GetEntity(s_NOD *root, char *name);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) c_COM_ColMat *COM_COLMAT_GetFromName(unsigned long name, int a);
__declspec(dllimport) int COM_REG_SetDword(char *key, unsigned long val);
__declspec(dllimport) void ISKE_RemAttObjExt(c_ISKE *iske, s_NOD *nod, void *eqp);
__declspec(dllimport) void EQP_Release(void *eqp);
__declspec(dllimport) void ISKE_Release(c_ISKE *iske);

extern HANDLE g_1077774c;
extern s_NOD *g_1022fc90;
extern HWND g_104f59b0;
extern unsigned int g_104f5ad4;

struct s_ED_clipRow {
    unsigned char _00[0x100];
    char m_name[0x48];
    float m_len;
    unsigned char _14c[0xc];
};
extern s_ED_clipRow g_104f5adc[];

extern float g_1054bae4;
extern float g_1054bae8;
extern float g_1054baec;
extern float g_1054baf0;
extern float g_1054baf4;

struct s_ED_slot {
    void *ScalarDtor(unsigned int flags);

    char *m_0;
    void *m_4;
    s_NOD *m_8;
};

class c_ED_oneSet {
public:
    void *Set(int a);

    int m_0;
    void *m_4;
    void *m_8;
};

struct s_ED_pair {
    s_NOD *m_0;
    s_NOD *m_4;
    char m_8[0x200];
};

class c_ED_pairSet {
public:
    void *Set(int a);

    s_ED_pair *m_0;
    int m_4;
    int m_8;
};

struct s_GAM_pos5c {
    float m_00[6];
    float m_18;
    float m_1c;
    float m_20;
};

struct s_GAM_mat44 {
    c_Vector3 GetPos()
    {
        c_Vector3 v;
        if (!this) {
            memset(&v, 0, sizeof(v));
            return v;
        }
        float w = 1.0f / m[15];
        v.x = w * m[12];
        v.y = w * m[13];
        v.z = w * m[14];
        return v;
    }

    float m[16];
};

struct s_GAM_flagNode {
    unsigned int m_00;
};

class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();                         // 0x10032ee0
    int IsFlag8();                                  // 0x10087b80
    void GetScale(c_Vector3 *out);                  // 0x10087ba0

    c_GAM_wnode *m_00;
    unsigned int m_04;
    s_GAM_flagNode **m_08;
    s_GAM_mat44 m_0c;
    c_Vector3 m_4c;
    float m_58;
    s_GAM_pos5c *m_5c;
    int _60;
    unsigned int m_64;
};

struct s_GAM_nod87 {
    s_GAM_nod87 *m_00;
    c_GAM_wnode *m_04;
    char m_08[0x50];
    unsigned int m_58;
    int _5c[2];
    float m_64;
    unsigned int m_68;
    s_GAM_nod87 **m_6c;
};

struct s_GAM_effSph {
    c_Vector3 m_pos;
    float m_radius;
    c_COM_ColMat *m_colmat;
    unsigned int m_flags;
};

struct s_ED_viewMode {
    int m_0;
    unsigned long m_4;
    char m_8[0x20];
};

class c_GAM_740f28 {
public:
    void Func_101b4b30();

    int _00;
    void *m_04;
    int m_08;
    void *m_0c;
    s_NOD *m_10;
    unsigned int m_14;
    unsigned char _18[0x500];
    s_NOD *m_518[10];
    void *m_540[10];
    unsigned char _568[0x14];
    s_NOD *m_57c;
    c_ISKE *m_580;
};

// FUNCTION: GAME 0x10042860
void *s_ED_slot::ScalarDtor(unsigned int flags)
{
    if (m_4) {
        HeapFree(g_1077774c, 0, m_4);
        m_4 = 0;
    }
    if (m_0) {
        HeapFree(g_1077774c, 0, m_0);
        m_0 = 0;
    }
    if (m_8) {
        BES_NOD_SetParent(m_8, 0);
        BES_ReleaseNOD(m_8);
    }
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x1004db60
void *c_ED_oneSet::Set(int a)
{
    if (m_0 > 0) {
        if (m_4) {
            HeapFree(g_1077774c, 0, m_4);
            m_4 = 0;
        }
        if (m_8) {
            HeapFree(g_1077774c, 0, m_8);
            m_8 = 0;
        }
    }
    if (a & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x1004dbc0
void *c_ED_pairSet::Set(int a)
{
    if (m_8 > 0) {
        for (int i = 0; i < m_4; i++) {
            if (m_0[i].m_4) {
                BES_ReleaseNOD(m_0[i].m_4);
                m_0[i].m_4 = 0;
            }
            if (m_0[i].m_0) {
                BES_ReleaseNOD(m_0[i].m_0);
                m_0[i].m_0 = 0;
            }
            m_0[i].m_8[0] = 0;
        }
        m_4 = 0;
        if (m_0) {
            HeapFree(g_1077774c, 0, m_0);
            m_0 = 0;
        }
        m_0 = 0;
        m_8 = 0;
    }
    if (a & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x10079ef0
void GAM_10079ef0()
{
    if (!g_1022fc90)
        return;
    s_GAM_nod87 *n = (s_GAM_nod87 *)BES_NOD_GetEntity(g_1022fc90, "NiG");
    if (!n)
        return;
    if (n->m_00->m_00) {
        COM_message("NiG dummy must in scene root");
        return;
    }
    float *p = n->m_04->m_5c->m_00;
    if ((float)fabs(p[0]) > 0.001f || (float)fabs(p[1]) > 0.001f || (float)fabs(p[2]) > 0.001f) {
        COM_message("NiG dummy must be placed in [0,0,0]");
        return;
    }
    n->m_58 |= 0x8000;
}

static inline float ED_CurLen()
{
    if (g_104f5ad4 < 0x400)
        return g_104f5adc[g_104f5ad4].m_len;
    return 1.0f;
}

// FUNCTION: GAME 0x10085340
void GAM_10085340()
{
    char buf[64];
    if ((float)fabs(g_1054bae4 - g_1054baec) > 0.001f) {
        g_1054baec = g_1054bae4;
        sprintf(buf, "%2.4f", g_1054bae4);
        SetDlgItemTextA(g_104f59b0, 0x41c, buf);
    }
    if ((float)fabs(g_1054bae8 - g_1054baf0) > 0.1f) {
        g_1054baf0 = g_1054bae8;
        sprintf(buf, "%3.1f%%", g_1054bae8 * 100.0f);
        SetDlgItemTextA(g_104f59b0, 0x41d, buf);
    }
    if ((float)fabs(g_1054bae4 - g_1054baf4) > 0.001f) {
        g_1054baf4 = g_1054bae4;
        float len = ED_CurLen();
        SendMessageA(GetDlgItem(g_104f59b0, 0x444), 0x405, 1, (LPARAM)(int)(g_1054bae4 * 1000.0f / len));
    }
}

#define GAM_MAX(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: GAME 0x10087990
void GAM_CollectEffSph(void *node, s_GAM_effSph *out, unsigned int *n)
{
    s_GAM_nod87 *nd = (s_GAM_nod87 *)node;
    if (nd->m_08[0] == '@') {
        c_COM_ColMat *cm = COM_COLMAT_GetFromName(*(unsigned long *)(nd->m_08 + 1), 1);
        if (cm) {
            if (out) {
                out[*n].m_colmat = cm;
                out[*n].m_flags = nd->m_08[3] - '0';
                if (out[*n].m_flags > 9)
                    out[*n].m_flags = 0;
                c_GAM_wnode *p = nd->m_04;
                p->GetWorld();
                out[*n].m_pos = p->m_0c.GetPos();
                p = nd->m_04;
                if ((p->m_64 & 8) || (p->m_00 && p->m_00->IsFlag8())) {
                    for (unsigned int k = 0; k < p->m_04; k++)
                        p->m_08[k]->m_00 |= 8;
                    p->m_64 &= ~8;
                    if (p->m_00) {
                        p->m_00->GetScale(&p->m_4c);
                        if (p->m_5c) {
                            p->m_4c.x *= p->m_5c->m_18;
                            p->m_4c.y *= p->m_5c->m_1c;
                            p->m_4c.z *= p->m_5c->m_20;
                        }
                    } else if (p->m_5c) {
                        p->m_4c.x = p->m_5c->m_18;
                        p->m_4c.y = p->m_5c->m_1c;
                        p->m_4c.z = p->m_5c->m_20;
                    } else {
                        p->m_4c.x = p->m_4c.y = p->m_4c.z = 1.0f;
                    }
                    p->m_58 = GAM_MAX(p->m_4c.x, GAM_MAX(p->m_4c.y, p->m_4c.z));
                }
                out[*n].m_radius = p->m_58 * nd->m_64;
            }
            (*n)++;
        }
    }
    for (unsigned int i = 0; i < nd->m_68; i++)
        GAM_CollectEffSph(nd->m_6c[i], out, n);
}

// FUNCTION: GAME 0x10088a50
void ED_SaveModes(s_ED_viewMode *m, int n)
{
    for (unsigned int i = 0; i < (unsigned int)n; i++)
        COM_REG_SetDword(m[i].m_8, m[i].m_4);
}

// FUNCTION: GAME 0x101b4b30
void c_GAM_740f28::Func_101b4b30()
{
    for (unsigned int i = 0; i < m_14; i++) {
        if (m_518[i]) {
            ISKE_RemAttObjExt(m_580, m_518[i], m_540[i]);
            BES_ReleaseNOD(m_518[i]);
            m_518[i] = 0;
        }
        if (m_540[i]) {
            EQP_Release(m_540[i]);
            m_540[i] = 0;
        }
    }
    m_14 = 0;
    if (m_10 && m_0c) {
        ISKE_RemAttObjExt(m_580, m_10, m_0c);
        BES_ReleaseNOD(m_10);
        EQP_Release(m_0c);
        m_10 = 0;
        m_0c = 0;
    }
    m_08 = 0;
    if (m_04) {
        HeapFree(g_1077774c, 0, m_04);
        m_04 = 0;
    }
    if (m_57c) {
        BES_ReleaseNOD(m_57c);
        m_57c = 0;
    }
    if (m_580) {
        ISKE_Release(m_580);
        m_580 = 0;
    }
}

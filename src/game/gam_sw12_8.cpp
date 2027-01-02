// Weapon model loading, network dynamic object snapshot.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <float.h>

struct s_NOD {
    int _00[2];
    char m_name[0x64];
};
class c_ske_stream;
__declspec(dllimport) int BF_FileExist(char *n);
__declspec(dllimport) s_NOD *BES_Load(char *n, unsigned long a, void *b);
__declspec(dllimport) unsigned long XBES_Add_Scene(s_NOD *n);
__declspec(dllimport) void *EQP_LoadFile(char *n);
__declspec(dllimport) int SCR_LoadScript(char *n);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *n);
void GAM_101c0500(int h);                           // 0x101c0500

#define V8(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); \
    virtual void V##n##4(); virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7();
class c_GAM_drv12d {
public:
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11)
    virtual void V120(); virtual void V121(); virtual void V122();
    virtual void V123(); virtual void V124(); virtual void V125();
    virtual void *LoadTex(char *n, int a);          // +0x198
};
class c_GAM_wmodel {
public:
    void Load(int a);                               // 0x100ca360
};
extern c_GAM_drv12d *g_1077748c;
extern c_GAM_wmodel g_106c0b18;
extern char *g_1021a404[33];
extern char *g_1021a488[16];

class c_GAM_wpnDef12 {
public:
    void LoadModels(int fpv);                       // 0x101c59e0
    int m_id;
    int _04[2];
    char m_name[0x14];
    char *m_bes;
    char _24[0x150 - 0x24];
    s_NOD *m_150;
    void *m_154;
    s_NOD *m_158;
    void *m_15c;
    s_NOD *m_160;
    void *m_164;
    s_NOD *m_168;
    int _16c;
    int m_170;
    int m_174;
    c_ske_stream *m_178[33];
    c_ske_stream *m_1fc[16];
    void *m_23c;
};

inline c_ske_stream *GAM_LoadStg(char *n)
{
    if (!BF_FileExist(n))
        return 0;
    return SKE_LoadAnimData(n);
}

// FUNCTION: GAME 0x101c59e0
void c_GAM_wpnDef12::LoadModels(int fpv)
{
    char bes[260];
    char buf[256];
    char eqp[260];
    char scr[260];
    unsigned int i;
    if (fpv) {
        if (!m_150) {
            if (m_bes)
                strcpy(bes, m_bes);
            else
                sprintf(bes, "%s\\%s\\%s_fpv.bes", "G\\Weapons", m_name, m_name);
            sprintf(eqp, "%s\\%s\\eqp\\%s_fpv.eqp", "G\\Weapons", m_name, m_name);
            if (BF_FileExist(bes) && BF_FileExist(eqp)) {
                m_150 = BES_Load(bes, 0, 0);
                XBES_Add_Scene(m_150);
                m_154 = EQP_LoadFile(eqp);
            }
            if (!m_160) {
                sprintf(bes, "%s\\%s\\%s_mag.bes", "G\\Weapons", m_name, m_name);
                sprintf(eqp, "%s\\%s\\eqp\\%s_mag.eqp", "G\\Weapons", m_name, m_name);
                if (BF_FileExist(bes) && BF_FileExist(eqp)) {
                    m_160 = BES_Load(bes, 0, 0);
                    XBES_Add_Scene(m_160);
                    m_164 = EQP_LoadFile(eqp);
                }
            }
        }
        if (!m_170) {
            sprintf(scr, "%s\\%s\\%s_fpv.scr", "G\\Weapons", m_name, m_name);
            if (BF_FileExist(scr)) {
                m_170 = SCR_LoadScript(scr);
                if (m_170) {
                    GAM_101c0500(m_170);
                    sprintf(buf, "WEAP: %s", bes);
                    SCR_MakeException(0, 0xffff, m_170, (unsigned int)buf);
                }
            }
        }
        if (!m_178[0]) {
            for (i = 0; i < 33; i++) {
                sprintf(buf, "%s\\%s\\movement\\%s.stg", "G\\Weapons", m_name, g_1021a404[i]);
                m_178[i] = (BF_FileExist(buf)
                    || (sprintf(buf, "%s\\!default\\%s.stg", "G\\Weapons", g_1021a404[i]), BF_FileExist(buf)))
                    ? SKE_LoadAnimData(buf) : 0;
            }
        }
        if (!m_23c) {
            sprintf(scr, "g\\textures\\hud\\%s", m_name);
            m_23c = g_1077748c->LoadTex(scr, 9);
        }
    }
    if (!m_1fc[0]) {
        for (i = 0; i < 16; i++) {
            sprintf(buf, "%s\\%s\\3pv\\%s.stg", "G\\Weapons", m_name, g_1021a488[i]);
            m_1fc[i] = GAM_LoadStg(buf);
        }
    }
    if (!m_158) {
        sprintf(bes, "%s\\%s\\%s_3pv.bes", "G\\Weapons", m_name, m_name);
        sprintf(eqp, "%s\\%s\\eqp\\%s_3pv.eqp", "G\\Weapons", m_name, m_name);
        if (BF_FileExist(bes) && BF_FileExist(eqp)) {
            m_158 = BES_Load(bes, 0, 0);
            XBES_Add_Scene(m_158);
            m_15c = EQP_LoadFile(eqp);
        }
    }
    if (!m_168) {
        sprintf(bes, "%s\\%s\\%s_cart.bes", "G\\Weapons", m_name, m_name);
        if (BF_FileExist(bes)) {
            m_168 = BES_Load(bes, 0, 0);
            XBES_Add_Scene(m_168);
        }
    }
    if (!m_174) {
        sprintf(scr, "%s\\%s\\%s_3pv.scr", "G\\Weapons", m_name, m_name);
        if (BF_FileExist(scr)) {
            m_174 = SCR_LoadScript(scr);
            GAM_101c0500(m_174);
        }
    }
    if (m_id == 27)
        g_106c0b18.Load(0x94);
}

struct s_PHS_do_static { int m[7]; };
struct s_GAM_phsRef { int _00; int m_4; };
class c_PHS_do {
public:
    int _00[3];
    s_GAM_phsRef *m_c;
    int _10;
    int m_14;
};
class c_COM_BURN_obj {
public:
    unsigned char m_flags;
    char _01[3];
    s_NOD *m_4;
    int _08;
    int m_c;
};
struct s_GAM_ndoNod {
    int _00[0x23];
    c_PHS_do *m_8c;
    c_COM_BURN_obj *m_90;
};
struct s_GAM_ndo {
    int _00[0x1c];
    s_GAM_ndoNod *m_70;
};
__declspec(dllimport) s_NOD *BES_GetParentEntity(s_NOD *n);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) int PHS_GetObjectNetInfo(c_PHS_do *o, void *buf, unsigned long *len);
__declspec(dllimport) void PHS_GetObjectStatic(c_PHS_do *o, s_PHS_do_static *s);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lev, char *fmt, ...);
__declspec(dllimport) void COM_BURNOBJ_Save(c_COM_BURN_obj *o, char *buf, unsigned long &pos);
extern unsigned int g_107cfc2c;
extern s_GAM_ndo **g_107cfc34;

static __forceinline s_NOD *GetBurnParent(c_COM_BURN_obj *o)
{
    s_NOD *nod = o->m_4;
    return BES_GetParentEntity(nod);
}

// FUNCTION: GAME 0x10160c50
void GNET_NDO_FillStatus(char *buf, unsigned int *num, unsigned int *size, int full)
{
    unsigned int count = 0;
    unsigned long pos = 0;
    unsigned int i;
    for (i = 0; i < g_107cfc2c; i++) {
        *(unsigned int *)(buf + pos) = i;
        pos += 4;
        if (g_107cfc34[i] && g_107cfc34[i]->m_70 && g_107cfc34[i]->m_70->m_8c) {
            s_NOD *p = BES_GetParentEntity((s_NOD *)g_107cfc34[i]->m_70);
            if (p)
                COM_TXT_strings_same(p->m_name, "njh_liska01 spalena33");
            *(int *)(buf + pos) = g_107cfc34[i]->m_70->m_8c->m_14;
            pos += 4;
            if (full) {
                unsigned long len = 0x4000;
                if (!PHS_GetObjectNetInfo(g_107cfc34[i]->m_70->m_8c, &buf[pos + 4], &len))
                    COM_message("GNET_NDO_FillStatus() error");
                *(unsigned long *)(buf + pos) = len;
                pos = pos + len + 4;
            } else {
                s_PHS_do_static st;
                PHS_GetObjectStatic(g_107cfc34[i]->m_70->m_8c, &st);
                st.m[0] = g_107cfc34[i]->m_70->m_8c->m_c->m_4;
                *(s_PHS_do_static *)(buf + pos) = st;
                pos += sizeof(st);
            }
            if (g_107cfc34[i]->m_70->m_90) {
                if (!(g_107cfc34[i]->m_70->m_90->m_flags & 2) && !g_107cfc34[i]->m_70->m_90->m_c) {
                    buf[pos] = 2;
                    pos++;
                } else {
                    if (!g_107cfc34[i]->m_70->m_90->m_c) {
                    p = GetBurnParent(g_107cfc34[i]->m_70->m_90);
                    if (p)
                        LG(3, "CANBURN: %s : %s", p->m_name, g_107cfc34[i]->m_70->m_90->m_4->m_name);
                    else
                        LG(3, "CANBURN: %s", g_107cfc34[i]->m_70->m_90->m_4->m_name);
                    buf[pos] = 1;
                    pos++;
                } else {
                    p = GetBurnParent(g_107cfc34[i]->m_70->m_90);
                    if (p)
                        LG(3, "BURNING: %s : %s", p->m_name, g_107cfc34[i]->m_70->m_90->m_4->m_name);
                    else
                        LG(3, "BURNING: %s", g_107cfc34[i]->m_70->m_90->m_4->m_name);
                    buf[pos] = 3;
                    pos++;
                    COM_BURNOBJ_Save(g_107cfc34[i]->m_70->m_90, buf, pos);
                    }
                }
            } else {
                buf[pos] = 0;
                pos++;
            }
        } else {
            *(float *)(buf + pos) = FLT_MAX;
            pos += 4;
        }
        count++;
    }
    if (num)
        *num = count;
    if (size)
        *size = pos;
}

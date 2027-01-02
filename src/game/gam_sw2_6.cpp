// Swarm part 2/6: scene saving, undo menu, lights, node scale, dynamic objects.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

struct s_NOD;
class c_POS;
class c_PHS_do;
class c_COM_BURN_obj;
struct I3D_obj;
struct s_lig_light;
struct s_PHS_CreateDO;
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) FILE *fopen_safe(const char *name, const char *m);
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int s, unsigned int n, FILE *f);
__declspec(dllimport) int fclose_safe(FILE *f);
__declspec(dllimport) s_lig_light *BES_CreateLight(c_POS *p, unsigned long a, unsigned long b);
__declspec(dllimport) I3D_obj *BES_CreateI3DObject_Instance(I3D_obj *o, s_NOD *n);
__declspec(dllimport) c_PHS_do *PHS_DO_Create(s_PHS_CreateDO *d);
__declspec(dllimport) c_COM_BURN_obj *COM_BURNOBJ_Duplicate(c_COM_BURN_obj *o, s_NOD *n);
__declspec(dllimport) void COM_BURNOBJ_SetFromOther(c_COM_BURN_obj *a, c_COM_BURN_obj *b);

extern HANDLE g_1077774c;

struct s_V3 {
    s_V3() {}
    s_V3(float a, float b, float c) : x(a), y(b), z(c) {}
    float x, y, z;
};
struct s_ED_cam { s_V3 m_0; float _0c[6]; s_V3 m_24; };

#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();
class c_ED_drv6 {
public:
    VT10(0) VT10(1)
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual HWND GetWnd();                          // +0x60
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual s_ED_cam *GetCam();                     // +0x70
    virtual void V29();
    VT10(3) VT10(4) VT10(5) VT10(6) VT10(7) VT10(8) VT10(9)
    VT10(10) VT10(11) VT10(12) VT10(13) VT10(14) VT10(15) VT10(16) VT10(17) VT10(18)
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void SetLight(s_lig_light *l, unsigned int on); // +0x304
};
extern c_ED_drv6 *g_1077748c;

struct s_GAM_mat { float m[4][4]; };
struct s_GAM_xf { int m_0[5]; float m_14; s_V3 m_18; };
class c_GAM_posN {
public:
    int IsFlag8();                                  // 0x10087b80
    void GetScale(s_V3 *out);                       // 0x10087ba0
    void GetWorld(s_GAM_mat *m);                    // 0x10032ee0
    c_GAM_posN *m_0;
    unsigned int m_4;
    unsigned int **m_8;
    s_GAM_mat m_c;
    s_V3 m_4c;
    float m_58;
    s_GAM_xf *m_5c;
    int m_60;
    unsigned int m_64;
};
struct I3D_list { int m_0; int m_4; int m_8; I3D_obj **m_c; int m_10; float m_14; };
struct I3D_obj { int m_0; unsigned char m_4; char _5[15]; int m_14; I3D_list *m_18; };
struct s_ED_phsParam { int m_0; unsigned char m_4; };
struct s_NOD {
    s_NOD *m_0;
    c_GAM_posN *m_4;
    char m_8[0x50];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70;
    s_NOD *m_74;
    int _78;
    int m_7c;
    I3D_obj *m_80;
    int _84;
    s_ED_phsParam *m_88;
    c_PHS_do *m_8c;
    c_COM_BURN_obj *m_90;
};
struct s_ED_slot { int _00[2]; s_NOD *m_8; };
struct s_ED_sel { int m_0; s_NOD *m_4; };
extern s_NOD *g_1022fc90;
extern s_ED_slot **g_1022fc94;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;

struct s_ED_chunk { int m_0; s_ED_chunk *m_4; };
struct s_ED_scnHdr {
    int m_0;
    SYSTEMTIME m_4;
    s_V3 m_14;
    float m_20, m_24;
    int _28[25];
};
class c_ED_scene {
public:
    void Save(char *name);                          // 0x1005fed0
    int _00[4];
    s_ED_chunk *m_10;
};
extern char g_106aa2d0[0x40];
extern float g_106aa31c;
extern int g_106aa320;
extern unsigned __int64 g_1054eef0;
void ED_SaveSlots(FILE *f);                         // 0x10059c00
void ED_SaveTail(FILE *f);                          // 0x1008b690
unsigned __int64 GAM_Ticks();                       // 0x10059360

class c_ED_undo {
public:
    int GetUndoName(char *s);                       // 0x10062520
    int GetRedoName(char *s);                       // 0x10063b00
    unsigned int m_0;
};
extern c_ED_undo g_1054eee8;

// FUNCTION: GAME 0x1005fed0
void c_ED_scene::Save(char *name)
{
    s_ED_scnHdr h;
    int id;
    memset(&h, 0, sizeof(h));
    h.m_0 = 2;
    GetSystemTime(&h.m_4);
    s_ED_cam *c = g_1077748c->GetCam();
    h.m_14 = c->m_0;
    h.m_20 = -(float)atan2(c->m_24.x, c->m_24.y);
    h.m_24 = -(float)atan2(c->m_24.z, sqrt(c->m_24.x * c->m_24.x + c->m_24.y * c->m_24.y));
    SetFileAttributesA(name, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen_safe(name, "wb");
    if (!f) {
        COM_message("Cannot save scene");
        return;
    }
    fwrite_safe(&h, 1, 0x64, f);
    for (s_ED_chunk *p = m_10; p; p = p->m_4)
        fwrite_safe(p, 1, p->m_0, f);
    ED_SaveSlots(f);
    id = 13;
    fwrite_safe(&id, 1, 4, f);
    fwrite_safe(g_106aa2d0, 1, 0x40, f);
    fwrite_safe(&g_106aa31c, 1, 4, f);
    fwrite_safe(&g_106aa320, 1, 4, f);
    ED_SaveTail(f);
    fclose_safe(f);
    g_1054eee8.m_0 &= ~2;
    g_1054eef0 = GAM_Ticks();
}

struct s_ED_cmd {
    int m_0;
    s_ED_cmd *m_4;
    s_ED_cmd *m_8;
    int m_c;
    int _10;
    int m_14;
    char m_18;
};
class c_ED_cmds {
public:
    void DropSel(int check);                        // 0x10062410
    void Exec(s_ED_cmd *c);                         // 0x10060810
    int _00[4];
    s_ED_cmd *m_10;
};

// FUNCTION: GAME 0x10062410
void c_ED_cmds::DropSel(int check)
{
    for (s_ED_cmd *g = m_10; g; g = g->m_4) {
        if (check && g->m_c == 3) {
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                if (!g_1022fc9c[i].m_4) {
                    int slot = g_1022fc9c[i].m_0;
                    if (g_1022fc94[slot]->m_8->m_7c == 0) {
                        int first = 1;
                        s_ED_cmd *next;
                        for (s_ED_cmd *c = g; c; c = next) {
                            next = c->m_8;
                            switch (c->m_c) {
                            case 1:
                                if (next) {
                                    m_10 = c;
                                    next = c->m_8;
                                    c->m_8 = 0;
                                    for (s_ED_cmd *t = next; t; t = next) {
                                        next = next->m_8;
                                        if (t)
                                            HeapFree(g_1077774c, 0, t);
                                    }
                                }
                                break;
                            case 2:
                                if (first && c->m_14 == slot) {
                                    c->m_18 = 0;
                                    first = 0;
                                }
                                break;
                            }
                        }
                    }
                }
            }
        }
        Exec(g);
    }
}

struct s_lig_light {
    void Setc(float f) { m_c = f; m_20 |= 4; }
    void Set10(float f) { m_10 = f; m_20 |= 4; }
    void Set14(float f) { m_14 = f; m_20 |= 4; }
    void Set18(float f) { m_18 = f; m_20 |= 4; }
    void Set1c(float f) { m_1c = f; m_20 |= 4; }
    s_V3 m_0;
    float m_c, m_10, m_14, m_18, m_1c;
    unsigned int m_20;
    int _24[4];
    s_V3 m_34;
};
extern unsigned int g_1054eec4;

// FUNCTION: GAME 0x10082010
void GAM_LoadLight(s_NOD *n, char *buf, int *pos)
{
    s_lig_light *l;
    *pos += 8;
    if (g_1054eec4 <= 0xff000003) {
        l = BES_CreateLight((c_POS *)n->m_4, 0, 0);
        n->m_80 = (I3D_obj *)l;
    } else {
        l = BES_CreateLight((c_POS *)n->m_4, 0, *(unsigned long *)(buf + *pos));
        n->m_80 = (I3D_obj *)l;
        *pos += 4;
    }
    l->m_0 = *(s_V3 *)(buf + *pos);
    *pos += 12;
    l->m_20 = *(unsigned int *)(buf + *pos);
    *pos += 4;
    l->m_34 = *(s_V3 *)(buf + *pos);
    *pos += 12;
    l->Setc(*(float *)(buf + *pos));
    *pos += 4;
    l->Set18(*(float *)(buf + *pos));
    *pos += 4;
    l->Set14(*(float *)(buf + *pos));
    *pos += 4;
    l->Set10(*(float *)(buf + *pos));
    *pos += 4;
    l->Set1c(*(float *)(buf + *pos));
    *pos += 4;
    g_1077748c->SetLight(l, l->m_20 >> 31);
}

// FUNCTION: GAME 0x10087ba0
void c_GAM_posN::GetScale(s_V3 *out)
{
    if ((m_64 & 8) || (m_0 && m_0->IsFlag8())) {
        for (unsigned int i = 0; i < m_4; i++)
            *m_8[i] |= 8;
        m_64 &= ~8;
        if (m_0) {
            m_0->GetScale(&m_4c);
            if (m_5c) {
                m_4c.x *= m_5c->m_18.x;
                m_4c.y *= m_5c->m_18.y;
                m_4c.z *= m_5c->m_18.z;
            }
        } else if (m_5c) {
            m_4c.x = m_5c->m_18.x;
            m_4c.y = m_5c->m_18.y;
            m_4c.z = m_5c->m_18.z;
        } else
            m_4c.x = m_4c.y = m_4c.z = 1.0f;
        m_58 = max(m_4c.x, max(m_4c.y, m_4c.z));
    }
    if (out)
        *out = m_4c;
}

// FUNCTION: GAME 0x10088900
void ED_UpdateUndoMenu()
{
    MENUITEMINFOA mi;
    char s[100];
    char t[100];
    HMENU m = GetMenu(g_1077748c->GetWnd());
    m = GetSubMenu(m, 1);
    s[0] = 0;
    int r = g_1054eee8.GetUndoName(s);
    sprintf(t, "&Undo %s\tCtrl+Z", s);
    memset(&mi, 0, sizeof(mi));
    mi.cbSize = sizeof(mi);
    mi.fMask = MIIM_TYPE;
    mi.fType = MFT_STRING;
    mi.dwTypeData = t;
    SetMenuItemInfoA(m, 0, TRUE, &mi);
    if (r)
        EnableMenuItem(m, 0, MF_BYPOSITION);
    else
        EnableMenuItem(m, 0, MF_BYPOSITION | MF_GRAYED);
    s[0] = 0;
    r = g_1054eee8.GetRedoName(s);
    sprintf(t, "&Redo %s\tCtrl+Y", s);
    memset(&mi, 0, sizeof(mi));
    mi.cbSize = sizeof(mi);
    mi.fMask = MIIM_TYPE;
    mi.fType = MFT_STRING;
    mi.dwTypeData = t;
    SetMenuItemInfoA(m, 1, TRUE, &mi);
    if (r)
        EnableMenuItem(m, 1, MF_BYPOSITION);
    else
        EnableMenuItem(m, 1, MF_BYPOSITION | MF_GRAYED);
}

static __forceinline s_V3 GAM_MatPos(const s_GAM_mat *m)
{
    s_V3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}

static __forceinline float NOD_GetAngle(s_NOD *n)
{
    return n->m_4->m_5c->m_14;
}

// FUNCTION: GAME 0x10089e40
int GAM_FindPoint(s_NOD *n, char *name, s_V3 *out, float *ang)
{
    if (n->m_7c != 0x104 && COM_TXT_strings_same(n->m_8, name)) {
        s_GAM_mat m;
        c_GAM_posN *p = n->m_4;
        p->GetWorld(&m);
        *out = GAM_MatPos(&p->m_c);
        if (ang)
            *ang = NOD_GetAngle(n);
        return 1;
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        if ((n->m_6c[i]->m_58 & 8) && GAM_FindPoint(n->m_6c[i], name, out, ang))
            return 1;
    return 0;
}

struct s_PHS_CreateDO {
    c_PHS_do *m_0;
    c_PHS_do *m_4;
    s_NOD *m_8;
    c_GAM_posN *m_c;
    unsigned int m_10;
    int _14[16];
    int m_54;
    int _58[17];
};

// FUNCTION: GAME 0x1008a4d0
void ED_InitDyn(s_NOD *n, s_NOD *parent, c_PHS_do *owner, int stat, int e, int noCol)
{
    s_PHS_CreateDO d;
    memset(&d, 0, sizeof(d));
    d.m_8 = n;
    d.m_0 = n->m_74->m_8c;
    d.m_54 = e;
    if (stat) {
        d.m_10 |= 1;
        if (n->m_88->m_4 & 8)
            d.m_10 |= 0x10;
        if (n->m_88->m_4 & 0x10)
            d.m_10 |= 0x400;
    } else {
        if (n->m_88->m_4 & 1)
            d.m_10 |= 1;
        if (n->m_88->m_4 & 2)
            d.m_10 |= 4;
        if (n->m_88->m_4 & 8)
            d.m_10 |= 0x10;
        if (n->m_88->m_4 & 0x10)
            d.m_10 |= 0x400;
    }
    if (!parent)
        parent = n;
    d.m_c = parent->m_4;
    if (owner)
        d.m_4 = owner;
    else if (!parent->m_0 || !(d.m_4 = parent->m_0->m_8c))
        d.m_4 = 0;
    if (noCol)
        d.m_10 |= 0x800;
    n->m_8c = PHS_DO_Create(&d);
}

extern char *g_106a2c4c;
extern unsigned int g_1054cab8;
extern unsigned int g_1022db34;
extern int g_10253270;
void ED_SaveDyn(s_NOD *n);                          // 0x1008a7f0
void ED_DynMode(s_NOD *n, int a, int b);            // 0x1008a6a0
void ED_DynCreate(s_NOD *n, int a, int b, int c);   // 0x1008a5f0

// FUNCTION: GAME 0x1008aa30
void ED_StoreDyn()
{
    if (g_106a2c4c) {
        HeapFree(g_1077774c, 0, g_106a2c4c);
        g_106a2c4c = 0;
    }
    g_1054cab8 = 0;
    g_1022db34 = 0;
    g_10253270 = 0;
    s_NOD *n = g_1022fc90;
    if (n->m_88) {
        g_1022db34 = 0x1000;
        char *p = (char *)HeapAlloc(g_1077774c, 0, g_1022db34);
        memcpy(p, g_106a2c4c, g_1054cab8);
        if (g_106a2c4c) {
            HeapFree(g_1077774c, 0, g_106a2c4c);
            g_106a2c4c = 0;
        }
        g_106a2c4c = p;
        *(s_GAM_xf *)(g_106a2c4c + g_1054cab8) = *n->m_4->m_5c;
        g_1054cab8 += 0x24;
        *(c_GAM_posN **)(g_106a2c4c + g_1054cab8) = n->m_4->m_0;
        g_1054cab8 += 4;
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        ED_SaveDyn(n->m_6c[i]);
    ED_DynMode(g_1022fc90, 1, 0);
    ED_DynCreate(g_1022fc90, 0, 0, 0);
}

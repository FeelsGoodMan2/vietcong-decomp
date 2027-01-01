// c_GAM_item::Init - puts a new item of one type into the world.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
struct s_NOD { int _00[0x1e]; int m_78; };
class c_POS;
struct s_sphere;
struct s_ED_mat;
struct s_GAM_dmpNod;
class c_PHS_do;
struct s_PHS_do_static { int m_0; float m_pos[3]; float m_rot[3]; };
struct c_PHS_dynamo { int _00[4]; c_Vector3 m_10; int m_n; float m_20[20]; c_Vector3 m_70[20]; int _160[3]; };

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *a, s_NOD *b, c_POS *c, unsigned long d);
__declspec(dllimport) void BES_NOD_SetI3DobjFlags(s_NOD *n, unsigned long f);
__declspec(dllimport) void BES_NOD_Set_WorldBsph(s_NOD *n, s_sphere *s);
__declspec(dllimport) c_PHS_do *BES_GetFirstDobj(s_NOD *n);
__declspec(dllimport) void PHS_ObjectIsTeleported(c_PHS_do *o);
__declspec(dllimport) int PHS_SetObjectGhostFlag(c_PHS_do *o, int f);
__declspec(dllimport) int PHS_SetObjectFrozenFlag(c_PHS_do *o, int f);
__declspec(dllimport) int PHS_ObjectUsesEulerAngles(c_PHS_do *o);
__declspec(dllimport) void PHS_GetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void PHS_SetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void PHS_GetObjectStatic(c_PHS_do *o, s_PHS_do_static *s);
__declspec(dllimport) int SCR_LoadScript2(int h);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);

struct s_GAM_mat44 {
    float m[4][4];
    s_GAM_mat44() {}
    s_GAM_mat44(const s_GAM_mat44 &o) { memcpy(m, o.m, sizeof(m)); }
};
struct s_GAM_xform {
    c_Vector3 m_pos;
    c_Vector3 m_rot;
    float m_scale[3];
};

void ED_MatFromAngles(s_ED_mat *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx,
                      float ty, float tz);              // 0x1003a520
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);   // 0x10033250
void ED_DynMode(s_NOD *n, int a, int b);                // 0x1008a6a0
void ED_DynCreate(s_NOD *n, int a, int b, int c);       // 0x1008a5f0
void GAM_DumpPhsTree(s_GAM_dmpNod *n, unsigned int depth); // 0x100ca770

class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();                             // 0x10032ee0
    int IsChanged();                                    // 0x100332c0

    int IsChangedI() { return (m_64 & 4) || (m_parent && m_parent->IsChanged()); }

    void Rebuild()
    {
        for (unsigned int i = 0; i < m_4; i++)
            *m_8[i] |= 4;
        m_64 &= ~4;
        if (m_parent) {
            if (m_xf) {
                s_GAM_mat44 local;
                ED_MatFromAngles((s_ED_mat *)&local, m_xf->m_rot.x, m_xf->m_rot.y, m_xf->m_rot.z,
                                 m_xf->m_scale[0], m_xf->m_scale[1], m_xf->m_scale[2], m_xf->m_pos.x,
                                 m_xf->m_pos.y, m_xf->m_pos.z);
                m_c = GAM_MatMul(m_parent->GetWorld(), local);
            } else {
                m_c = GAM_MatMul(m_parent->GetWorld(), *m_68);
            }
        } else {
            if (m_xf)
                ED_MatFromAngles((s_ED_mat *)&m_c, m_xf->m_rot.x, m_xf->m_rot.y, m_xf->m_rot.z,
                                 m_xf->m_scale[0], m_xf->m_scale[1], m_xf->m_scale[2], m_xf->m_pos.x,
                                 m_xf->m_pos.y, m_xf->m_pos.z);
            else
                m_c = *m_68;
        }
    }

    void SetAngles(const c_Vector3 *a)
    {
        m_xf->m_rot.x = a->x;
        m_xf->m_rot.y = a->y;
        m_xf->m_rot.z = a->z;
        m_64 |= 4;
    }
    void MarkChildren()
    {
        for (unsigned int i = 0; i < m_4; i++)
            *m_8[i] |= 4;
    }

    c_GAM_wnode *m_parent;          // +0x00
    unsigned int m_4;               // children
    unsigned int **m_8;
    s_GAM_mat44 m_c;                // +0x0c
    c_Vector3 m_4c;
    float m_58;
    s_GAM_xform *m_xf;              // +0x5c
    int m_60;
    unsigned int m_64;              // +0x64
    s_GAM_mat44 *m_68;
};

struct s_GAM_doRef { int m_0; c_GAM_wnode *m_4; };
struct s_GAM_doPos {
    int m_0, m_4;
    float m_8, m_c;
    s_PHS_do_static m_10;
    s_PHS_do_static m_2c;
};
class c_PHS_do {
public:
    int m_0;
    s_GAM_doRef *m_4;
    int m_8;
    s_GAM_doPos *m_c;
};

class c_GAM_wmodel {
public:
    void Load(int a);                               // 0x100ca360
    int m_0;
    int m_4;
    char *m_8;                      // +0x8 name
    s_NOD *m_c;                     // +0xc model
    s_NOD *m_10;                    // +0x10 second model
    int m_14;
    int m_18;
    int _1c[3];
    int m_28;                       // +0x28 script
};

struct s_GAM_mpS { int _00[0x3d]; unsigned char *m_f4; };
s_GAM_mpS *GAM_MP_FindPlayer(int id);               // 0x1014b590

class c_GAM_item;
class c_GAM_itemFx {
public:
    void Init(c_GAM_item *it);                      // 0x100ca4d0
    int _00[3];
};
struct s_GAM_lightRec { c_GAM_item *m_0; int m_4; };
struct s_GAM_smokeRec { c_GAM_item *m_0; float m_4; c_Vector3 m_8; c_Vector3 m_14; };
struct s_GAM_light95 {
    float m_0, m_4, m_8, m_c;
    int _10[2];
    float m_18, m_1c;
    int m_20;
    int m_24;
    c_Vector3 m_28;
    int _34[3];
    int m_40;
};

class c_GAM_radio95 {
public:
    void Update();                                  // 0x100cdfd0
    int m_0;
    int m_4;
    c_PHS_do *m_8;
};

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
#define V64(a) V16(a##0) V16(a##1) V16(a##2) V16(a##3)
class c_GAM_drvL {
public:
    V64(A) V64(B) V16(C) V16(D) V4(E) V4(F) V4(G) virtual void H0(); virtual void H1(); virtual void H2();
    virtual int AddLight(s_GAM_light95 *l);         // +0x2bc
};

class c_GAM_item {
public:
    int Init(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11); // 0x100ca880

    int m_0;
    int m_4;
    int m_8;                        // +0x8 type
    s_NOD *m_c;
    int m_10;
    int m_14;                       // +0x14 script
    c_PHS_do *m_18;
    s_GAM_smokeRec *m_1c;
    c_GAM_itemFx *m_20;
    s_GAM_lightRec *m_24;
    int m_28;
    unsigned int m_2c;              // data size
    void *m_30;                     // data
    int m_34;
    int m_38;
    unsigned char m_3c[64];
    float m_7c[64];
    c_Vector3 m_17c;
    float m_188;
    int m_18c;
    int m_190;
};

extern HANDLE g_1077774c;
extern c_GAM_drvL *g_1077748c;
extern int g_106ad6c8, g_10777d28, g_107cfc50, g_1020da7c, g_106c2bdc;
extern c_GAM_radio95 g_106b4508;
extern c_GAM_wmodel g_106bf1a8[];

inline c_Vector3 ItemPos(const c_GAM_wnode *n)
{
    const s_GAM_mat44 *m = &n->m_c;
    c_Vector3 v;
    if (m) {
        float w = 1.0f / m->m[3][3];
        v.x = m->m[3][0] * w;
        v.y = m->m[3][1] * w;
        v.z = m->m[3][2] * w;
    } else {
        v.x = 0;
        v.y = 0;
        v.z = 0;
    }
    return v;
}

// STUB: GAME 0x100ca880 inlined node matrix code and stack layout
int c_GAM_item::Init(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11)
{
    const c_Vector3 *pos = (const c_Vector3 *)a3;
    const c_Vector3 *vel = (const c_Vector3 *)a6;
    const c_Vector3 *push = (const c_Vector3 *)a7;
    const c_Vector3 *ang = (const c_Vector3 *)a8;
    unsigned int size = a4;
    s_NOD *model;
    c_PHS_dynamo dyn;
    c_PHS_dynamo d2;
    unsigned int i;

    COM_EXCP_SetProc(0, 0xd9490);
    COM_EXCP_SetProc(0, 0xd9491);
    m_4 = a2;
    m_0 = 0;
    m_8 = a1;
    m_34 = a10;
    m_190 = a11;
    if (pos)
        m_38 = 1;
    else
        m_38 = 0;
    COM_EXCP_SetProc(0, 0xd9492);
    memset(m_3c, 0, sizeof(m_3c));
    for (i = 0; i < 64; i++)
        m_3c[i] |= 3;
    memset(m_7c, 0, sizeof(m_7c));
    COM_EXCP_SetProc(0, 0xd9493);
    COM_EXCP_SetProc(0, 0xd9495);
    if (g_106ad6c8) {
        COM_EXCP_SetProc(0, 0xd9495);
        if (g_10777d28 == 1) {
            if (g_107cfc50)
                goto none;
            m_10 = g_106bf1a8[a1].m_18;
        } else {
            COM_EXCP_SetProc(0, 0xd9496);
            m_10 = g_106bf1a8[a1].m_14;
        }
    } else {
    none:
        m_10 = 0;
    }
    m_18c = m_10;
    COM_EXCP_SetProc(0, 0xd9497);
    COM_EXCP_SetProc(0, 0xd9498);
    g_106bf1a8[a1].Load(a1);
    COM_EXCP_SetProc(0, 0xd9499);
    if (!g_106bf1a8[a1].m_c) {
        COM_message("Failed to init item %d", a1);
        return 0;
    }
    COM_EXCP_SetProc(0, 0xd94a3);
    if (size) {
        COM_EXCP_SetProc(0, 0xd949b);
        unsigned int len = size;
        if (size & 3)
            size = (size >> 2) * 4 + 4;
        m_2c = size;
        m_30 = HeapAlloc(g_1077774c, 0, size);
        memcpy(m_30, (const void *)a5, len);
        COM_EXCP_SetProc(0, 0xd949c);
    } else {
        COM_EXCP_SetProc(0, 0xd949d);
        m_30 = 0;
        m_2c = 0;
        COM_EXCP_SetProc(0, 0xd949e);
    }
    if (a9 && g_106bf1a8[a1].m_10) {
        COM_EXCP_SetProc(0, 0xd949f);
        model = g_106bf1a8[a1].m_10;
        COM_EXCP_SetProc(0, 0xd949f);
    } else {
        COM_EXCP_SetProc(0, 0xd94a1);
        model = g_106bf1a8[a1].m_c;
        if (g_106bf1a8[a1].m_10 && (a1 == 0x32 || a1 == 0x3b)) {
            COM_EXCP_SetProc(0, 0xd94a2);
            if (size > 0 && *(const float *)a5 > 0.0f)
                model = g_106bf1a8[a1].m_10;
            COM_EXCP_SetProc(0, 0xd94a3);
        }
    }
    COM_EXCP_SetProc(0, 0xd94a4);
    m_c = BES_NOD_Duplicate(model, 0, 0, 0);
    COM_EXCP_SetProc(0, 0xd94a5);
    BES_NOD_SetI3DobjFlags(m_c, 0xc00);
    COM_EXCP_SetProc(0, 0xd94a6);
    if (pos) {
        COM_EXCP_SetProc(0, 0xd94a7);
        m_17c = *pos;
    } else {
        COM_EXCP_SetProc(0, 0xd94a8);
        m_17c.x = 0;
        m_17c.y = 0;
        m_17c.z = 0;
    }
    COM_EXCP_SetProc(0, 0xd94a9);
    m_188 = 0.5f;
    COM_EXCP_SetProc(0, 0xd94aa);
    BES_NOD_Set_WorldBsph(m_c, (s_sphere *)&m_17c);
    COM_EXCP_SetProc(0, 0xd94ab);
    ED_DynMode(m_c, 0, 1);
    COM_EXCP_SetProc(0, 0xd94ac);
    int owner = 0;
    switch (m_8) {
    case 0x3b:
        COM_EXCP_SetProc(0, 0xd94ae);
        if (m_2c == 8) {
            s_GAM_mpS *p = GAM_MP_FindPlayer(((int *)m_30)[1]);
            if (p && p->m_f4)
                owner = *(int *)(p->m_f4 + 0x304);
        }
        break;
    case 0x94:
        COM_EXCP_SetProc(0, 0xd94ad);
        if (m_2c == 4) {
            s_GAM_mpS *p = GAM_MP_FindPlayer(((int *)m_30)[0]);
            if (p && p->m_f4)
                owner = *(int *)(p->m_f4 + 0x304);
        }
        break;
    }
    COM_EXCP_SetProc(0, 0xd94af);
    ED_DynCreate(m_c, 1, owner, 1);
    COM_EXCP_SetProc(0, 0xd94b0);
    m_18 = BES_GetFirstDobj(m_c);
    COM_EXCP_SetProc(0, 0xd94b1);
    if (!m_18) {
        GAM_DumpPhsTree((s_GAM_dmpNod *)m_c, 0);
        COM_message("c_GAM_Item::Init() - no dobj found, type: %d", m_8);
        return 0;
    }
    if (pos) {
        COM_EXCP_SetProc(0, 0xd94b2);
        c_GAM_wnode *n = m_18->m_4->m_4;
        n->m_xf->m_pos = *pos;
        n->m_64 |= 4;
        COM_EXCP_SetProc(0, 0xd94b3);
        PHS_ObjectIsTeleported(m_18);
    } else {
        COM_EXCP_SetProc(0, 0xd94b4);
        COM_EXCP_SetProc(0, 0xd94b5);
        PHS_SetObjectGhostFlag(m_18, 1);
        COM_EXCP_SetProc(0, 0xd94b6);
        PHS_SetObjectFrozenFlag(m_18, 1);
    }
    COM_EXCP_SetProc(0, 0xd94b7);
    if (ang) {
        if (PHS_ObjectUsesEulerAngles(m_18)) {
            m_18->m_4->m_4->SetAngles(ang);
        } else if (pos) {
            s_GAM_mat44 mat;
            float cx = (float)cos(ang->x);
            float cy = (float)cos(ang->y);
            float cz = (float)cos(ang->z);
            float sx = (float)sin(ang->x);
            float sy = (float)sin(ang->y);
            float sz = (float)sin(ang->z);
            mat.m[0][0] = cz * cy;
            mat.m[0][1] = -(sz * cy);
            mat.m[0][2] = sy;
            mat.m[0][3] = 0;
            mat.m[1][0] = sy * sx * cz + sz * cx;
            float t = sz * sy;
            mat.m[1][1] = cz * cx - t * sx;
            mat.m[1][2] = -(sx * cy);
            mat.m[1][3] = 0;
            mat.m[2][0] = sz * sx - sy * cz * cx;
            mat.m[2][1] = sx * cz + t * cx;
            mat.m[2][2] = cy * cx;
            mat.m[2][3] = 0;
            mat.m[3][0] = pos->x;
            mat.m[3][1] = pos->y;
            mat.m[3][2] = pos->z;
            mat.m[3][3] = 1.0f;
            m_18->m_4->m_4->SetAngles(ang);
            c_GAM_wnode *n = m_18->m_4->m_4;
            if (!(n->m_64 & 2) && n->IsChanged())
                n->Rebuild();
            n->m_c = mat;
            m_18->m_4->m_4->MarkChildren();
        }
    }
    COM_EXCP_SetProc(0, 0xd94b9);
    if (vel || push) {
        COM_EXCP_SetProc(0, 0xd94ba);
        PHS_GetObjectKinetics(m_18, &dyn);
        COM_EXCP_SetProc(0, 0xd94bb);
        if (vel)
            dyn.m_10 = *vel;
        COM_EXCP_SetProc(0, 0xd94bc);
        if (push) {
            COM_EXCP_SetProc(0, 0xd94bd);
            float l = (float)sqrt(push->x * push->x + push->y * push->y + push->z * push->z);
            dyn.m_70[dyn.m_n].x = push->x / l;
            dyn.m_70[dyn.m_n].y = push->y / l;
            dyn.m_70[dyn.m_n].z = push->z / l;
            dyn.m_20[dyn.m_n] = l;
            dyn.m_n++;
            COM_EXCP_SetProc(0, 0xd94be);
        }
        COM_EXCP_SetProc(0, 0xd94bf);
        PHS_SetObjectKinetics(m_18, &dyn);
    }
    COM_EXCP_SetProc(0, 0xd94c0);
    if (a1 == 0x3c) {
        c_PHS_do *o = m_18;
        if (g_1020da7c == 2) {
            if (g_106b4508.m_0 == 2)
                COM_message("c_GAM_Radio::OnGround: reinit");
            g_106b4508.m_0 = 2;
            g_106b4508.m_8 = o;
            g_106b4508.Update();
        }
    }
    COM_EXCP_SetProc(0, 0xd94c1);
    m_18->m_c = (s_GAM_doPos *)HeapAlloc(g_1077774c, 0, 0x48);
    COM_EXCP_SetProc(0, 0xd94c2);
    m_18->m_c->m_0 = a2;
    COM_EXCP_SetProc(0, 0xd94c3);
    PHS_GetObjectStatic(m_18, &m_18->m_c->m_10);
    COM_EXCP_SetProc(0, 0xd94c4);
    m_18->m_c->m_10.m_0 = 0;
    m_18->m_c->m_2c = m_18->m_c->m_10;
    m_18->m_c->m_8 = 1.0f;
    m_18->m_c->m_c = 1.0f;
    COM_EXCP_SetProc(0, 0xd94c5);
    COM_EXCP_SetProc(0, 0xd94c6);
    if ((a1 == 0x3b || a1 == 0x32) && m_30 && *(float *)m_30 != 0.0f) {
        s_GAM_smokeRec *r = (s_GAM_smokeRec *)HeapAlloc(g_1077774c, 0, 0x20);
        m_1c = r;
        r->m_0 = this;
        r->m_4 = 0.5f;
        c_GAM_wnode *n = m_18->m_4->m_4;
        n->GetWorld();
        r->m_8 = ItemPos(n);
        PHS_GetObjectKinetics(m_18, &d2);
        r->m_14 = d2.m_10;
        g_106c2bdc++;
    } else {
        m_1c = 0;
    }
    COM_EXCP_SetProc(0, 0xd94c7);
    if (a1 == 0x95 || a1 == 0x8c) {
        if (!m_2c) {
            m_2c = 4;
            m_30 = HeapAlloc(g_1077774c, 0, 4);
            *(float *)m_30 = 12.0f;
        }
        m_20 = (c_GAM_itemFx *)HeapAlloc(g_1077774c, 0, 0xc);
        m_20->Init(this);
    } else {
        m_20 = 0;
    }
    if (a1 == 0x8e) {
        s_GAM_lightRec *rec = (s_GAM_lightRec *)HeapAlloc(g_1077774c, 0, 8);
        m_24 = rec;
        rec->m_0 = this;
        c_GAM_wnode *n = m_18->m_4->m_4;
        if (!(n->m_64 & 2) && n->IsChangedI())
            n->Rebuild();
        s_GAM_light95 light;
        c_Vector3 p = ItemPos(n);
        p.z += 0.3f;
        light.m_28 = p;
        light.m_0 = 0.80392158f;
        light.m_4 = 1.0f;
        light.m_8 = 0.51372552f;
        light.m_c = 2.5f;
        light.m_18 = 0;
        light.m_1c = 1.0f;
        light.m_20 = 0x80;
        light.m_40 = 0;
        rec->m_4 = g_1077748c->AddLight(&light);
        if (!rec->m_4)
            COM_message("c_GAM_Item_LightStick::Init() failed to create light");
    } else {
        m_24 = 0;
    }
    COM_EXCP_SetProc(0, 0xd94c8);
    if (g_106bf1a8[a1].m_28) {
        char name[128];
        m_14 = SCR_LoadScript2(g_106bf1a8[a1].m_28);
        COM_EXCP_SetProc(0, 0xd94c9);
        sprintf(name, "ITEM [%d] %s", a1, g_106bf1a8[a1].m_8);
        COM_EXCP_SetProc(0, 0xd94ca);
        SCR_MakeException(0, 0xffff, m_14, (unsigned int)name);
        COM_EXCP_SetProc(0, 0xd94cb);
        m_c->m_78 = m_14;
    } else {
        m_14 = 0;
    }
    COM_EXCP_SetProc(0, 0xd94cc);
    if (m_14) {
        int msg[8];
        memset(msg, 0, sizeof(msg));
        msg[7] = 0;
        msg[0] = 3;
        msg[1] = (int)m_c;
        COM_EXCP_SetProc(0, 0x63d6ba);
        COM_EXCP_SetProc(7, 0x63d6ba);
        void *ok = SCR_ExecScript(m_14, msg);
        COM_EXCP_SetProc(0, 0x63d6bb);
        COM_EXCP_SetProc(7, 0x63d6bb);
        if (!ok)
            COM_message("c_GAM_Item::SCR_DoTick() error\n\n%s", SCR_GetExecError(m_14));
    }
    COM_EXCP_SetProc(0, 0xd94cd);
    return 1;
}

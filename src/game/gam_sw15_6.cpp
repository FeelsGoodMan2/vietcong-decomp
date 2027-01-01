// Trip wires, weapon blocked by walls, loaded model list, use text, server ammo check.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void operator+=(c_Vector3 v);                   // 0x100264c0
    void Scale(float k)
    {
        x *= k;
        y *= k;
        z *= k;
    }
};
inline float V_LenSq(float x, float y, float z) { return x * x + y * y + z * z; }
inline float V_Len3(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float V_DistR(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    float r = V_Len3(x, y, z);
    return r;
}
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline c_Vector3 V_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_ScaleV(c_Vector3 a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline c_Vector3 V_Scale(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = f * a.x;
    r.y = f * a.y;
    r.z = f * a.z;
    return r;
}

struct s_NOD;
class c_POS;
class c_ske_skelet;
class c_ISKE_COL;
class c_ISKE_obj_list;
class c_ISKE {
public:
    c_ske_skelet *m_0;
    int _04[15];
    c_ISKE_COL *m_40;
    c_ISKE_obj_list *m_44;
};
class c_PHS_do;
struct s_ISKE_COL_info { c_Vector3 *m_0; c_Vector3 *m_4; int _08[17]; };
struct s_INP_UniControl;
__declspec(dllimport) int CALC_NearestLineLine(c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, c_Vector3 *d, float *t, float *u);
__declspec(dllimport) void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out);
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *p, c_Vector3 *d, int a, c_PHS_do *o, int b);
__declspec(dllimport) int ISKE_COL_LineCollideThru(c_ISKE_COL *c, s_ISKE_COL_info *i);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long flags, void *info);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *parent, c_POS *pos, unsigned long flags);
__declspec(dllimport) void BES_NOD_SetI3DobjFlags(s_NOD *n, unsigned long flags);
__declspec(dllimport) unsigned long XBES_Add_Scene(s_NOD *n);
__declspec(dllimport) c_ISKE *BES_GetFirst_ISKE(s_NOD *n);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *COM_MSHDEF_XLoadData(c_ske_skelet *s, char *name);
__declspec(dllimport) c_ISKE *ISKE_Create();
__declspec(dllimport) c_ske_skelet *SKE_DuplicateSkeleton(c_ske_skelet *s);
__declspec(dllimport) void ISKE_COL_Duplicate(c_ISKE *from, c_ISKE *to);
__declspec(dllimport) void ISKE_Init(c_ISKE *s, unsigned long a, unsigned long b);
__declspec(dllimport) void ISKE_Obj_list_AddRef(c_ISKE_obj_list *l);
__declspec(dllimport) unsigned long ISKE_CalculateLods(c_ISKE *s);
__declspec(dllimport) void ISKE_InitLod(c_ISKE *s, unsigned long n, float *d);
__declspec(dllimport) int INP_UC_GetNameW(s_INP_UniControl *c, unsigned long i, unsigned short *out, unsigned long n);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long n);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

extern HANDLE g_1077774c;
struct s_GAM_mode { int m_0; int _04[23]; int m_60; };
extern s_GAM_mode g_10777d28;
extern int *g_107c0fa0;
extern s_INP_UniControl g_10777bd8[];
extern float g_1077927c;

int GAM_10165570(int to, int a, int b);             // 0x10165570
void GAM_SndExplode(c_Vector3 *pos, int id, float r0, float r1, int a, int b); // 0x101ce9c0

class c_GAM_mwpObj {
public:
    void Destroy();                                 // 0x101d1d30
    int m_0;
};
extern c_GAM_mwpObj *g_1082cab8[];
extern unsigned int g_1082ed64;
inline void GAM_MWP_Remove(int id)
{
    for (unsigned int i = 0; i < g_1082ed64; i++) {
        if (g_1082cab8[i]->m_0 == id) {
            if (g_1082cab8[i])
                g_1082cab8[i]->Destroy();
            g_1082cab8[i] = g_1082cab8[--g_1082ed64];
        }
    }
}
class c_GAM_wire {
public:
    void Cross(c_Vector3 *a, c_Vector3 *b, float r);
    int m_0;
    int _04;
    int m_8;
    float m_c;
    int _10;
    int m_14;
    int _18[6];
    c_Vector3 m_30;
    c_Vector3 m_3c;
};

// STUB: GAME 0x101d14e0 operand order of the scale by t
void c_GAM_wire::Cross(c_Vector3 *a, c_Vector3 *b, float r)
{
    c_Vector3 d, p, q;
    float t, u;
    if (m_8 != 2 || m_c > 0.0f)
        return;
    d = V_SubV(*b, *a);
    if (V_LenSq(d.x, d.y, d.z) > 1e-8f) {
        if (!CALC_NearestLineLine(a, b, &m_30, &m_3c, &t, &u))
            return;
        if (t < 0.0f)
            t = 0.0f;
        else if (t > 1.0f)
            t = 1.0f;
        if (u < 0.0f)
            u = 0.0f;
        else if (u > 1.0f)
            u = 1.0f;
        p = V_Add(*a, V_ScaleV(d, t));
        q = V_Add(m_30, V_Scale(V_SubV(m_3c, m_30), u));
    } else {
        d = V_SubV(m_3c, m_30);
        p = *a;
        CALC_NearestPointLineSegment(a, &m_30, &d, &q);
    }
    if (V_DistR(p, q) < r) {
        if (g_107c0fa0)
            GAM_10165570(*g_107c0fa0, m_0, 1);
        c_Vector3 pos = m_3c;
        int v = m_14;
        GAM_MWP_Remove(m_0);
        GAM_SndExplode(&pos, 0xc7, 7.0f, 150.0f, v, 0x34);
    }
}

struct s_GAM_wpShot { int _00; int m_4; int _08[39]; };
struct s_GAM_wpMag {
    int _00[45];
    unsigned int m_b4;
    s_GAM_wpShot *m_b8;
    int _bc[2];
};
struct s_GAM_wpUnder { int _00[49]; unsigned int m_c4; s_GAM_wpShot *m_c8; };
struct s_GAM_wpDef {
    int _00[29];
    int m_74;
    int _78[5];
    float m_8c;
    int _90[6];
    short m_a8;
    short _aa;
    int _ac[25];
    unsigned int m_110;
    s_GAM_wpMag *m_114;
    int _118[81];
    s_GAM_wpUnder *m_25c;
};
class c_GAM_weapon { public: s_GAM_wpDef *m_0; };
struct s_GAM_state { int _00[2]; float m_8; float m_c; };
struct s_GAM_plName { int _00[18]; unsigned short m_48[1]; };
class c_GAM_ai { public: int _00; };
class c_GAM_player {
public:
    c_Vector3 GetViewOffset(float t, int a);        // 0x1018be50
    void GetDir(c_Vector3 *d, int a, int b);        // 0x1018c930
    c_GAM_weapon *EnsureWeapon();                   // 0x1018d510
    void FindNear(c_GAM_player **list, unsigned int *count, float dist, float ang); // 0x1017af90
    void UpdateBlocked(float dt);
    float AmmoRatio();                              // 0x101b59d0
    int UseText(unsigned short *out);
    s_GAM_wpDef *GetWeapDef()
    {
        if (!m_448 && m_4 == 3)
            EnsureWeapon();
        if (!m_448)
            return 0;
        return m_448->m_0;
    }
    int Stance()
    {
        if (m_328 == 2.0f)
            return 2;
        if (m_328 >= 1.0f)
            return 1;
        return 0;
    }
    int _00;
    int m_4;
    int m_8;
    int _0c[2];
    int m_14;
    int _18[44];
    unsigned int m_c8;
    int _cc;
    c_Vector3 m_d0;
    int _dc[12];
    s_GAM_plName *m_10c;
    int _110[112];
    s_GAM_state *m_2d0;
    int _2d4[20];
    float m_324;
    float m_328;
    int _32c[19];
    c_ISKE *m_378;
    int _37c[51];
    c_GAM_weapon *m_448;
    int _44c[139];
    c_GAM_ai *m_678;
    int _67c[4];
    float m_68c;
    int _690[267];
    float m_abc;
    int m_ac0;
    int _ac4[14];
    float m_afc;
};
extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];
extern float g_106adef0[][10];

// STUB: GAME 0x1018df60 ebx/edi constants and stack slot of the start position
void c_GAM_player::UpdateBlocked(float dt)
{
    c_Vector3 q, p, d;
    unsigned int i;
    s_ISKE_COL_info info;
    float l, t;
    if (m_4 != 1)
        return;
    if (m_14 || !m_448 || !m_448->m_0) {
        m_ac0 = 0;
        return;
    }
    m_abc -= dt;
    m_afc -= dt;
    if (m_abc > 0.0f)
        return;
    m_abc = 0.1f;
    if (m_afc > 0.0f) {
        m_ac0 = 1;
        return;
    }
    p = m_d0;
    t = m_328;
    p += GetViewOffset(t, 1);
    q = p;
    switch (Stance()) {
    case 2:
        break;
    default:
        if (m_324 == 0.0f)
            q.z = p.z - 0.2f;
    }
    GetDir(&d, 0, 0);
    l = V_Len3(d.y, d.z, d.x);
    if (l > 0.0f) {
        l = 1.0f / l;
        d.x = d.x * l;
        d.y *= l;
        d.z *= l;
    }
    d.Scale(GetWeapDef()->m_8c);
    if (COL_GetLineCollision(&q, &d, 1, 0, 0)) {
        m_ac0 = 1;
        return;
    }
    for (i = 0; i < g_1080c770; i++) {
        c_GAM_player *o = g_1080c774[i];
        if ((~o->m_c8 & 0x2000) && !(g_106adef0[o->m_8][m_8] < 0.0f) && (g_10777d28.m_0 != 1 || g_10777d28.m_60)
            && o != this && V_DistSq(o->m_d0, m_d0) < 2.25f) {
            info.m_0 = &q;
            info.m_4 = &d;
            if (o->m_378 && o->m_378->m_40 && ISKE_COL_LineCollideThru(o->m_378->m_40, &info)) {
                m_ac0 = 1;
                m_afc = 0.4f;
                return;
            }
        }
    }
    m_ac0 = 0;
}

struct s_GAM_bes {
    char m_name[0x104];
    s_NOD *m_nod;
    c_ISKE *m_ske;
    c_ske_skelet *m_skel;
    void *m_xd;
};
class c_GAM_render {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual int V24();
};
extern c_GAM_render *g_1077748c;
struct s_BES_nameInfo { int m_0; char *m_4; };
class c_GAM_PL_LoadedBES_list {
public:
    s_NOD *LoadBES(char *name, c_ISKE **ske, float *lods, void **xd);
    unsigned int m_num;
    s_GAM_bes *m_4[64];
};

// FUNCTION: GAME 0x10191ab0
s_NOD *c_GAM_PL_LoadedBES_list::LoadBES(char *name, c_ISKE **ske, float *lods, void **xd)
{
    char low[252];
    char xdt[252];
    s_BES_nameInfo info;
    s_GAM_bes *e;
    unsigned int i;
    strcpy(low, name);
    COM_TXT_ConvertToSmallCaseString(low);
    LG(3, "c_GAM_PL_LoadedBES_list::LoadBES : %s", low);
    for (i = 0; i < m_num; i++)
        if (!strcmp(m_4[i]->m_name, low))
            break;
    if (i == m_num) {
        LG(3, "c_GAM_PL_LoadedBES_list::LoadBES : not found, loading BES");
        m_4[m_num] = (s_GAM_bes *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_bes));
        e = m_4[m_num];
        if (ske) {
            info.m_0 = 8;
            info.m_4 = "\6   head";
            e->m_nod = BES_Load(low, 0x18, &info);
        } else
            e->m_nod = BES_Load(low, 0, 0);
        if (e->m_nod) {
            XBES_Add_Scene(e->m_nod);
            strcpy(e->m_name, low);
            m_num++;
            if (ske) {
                e->m_ske = BES_GetFirst_ISKE(e->m_nod);
                e->m_skel = e->m_ske->m_0;
                e->m_xd = 0;
                if (g_1077748c->V24()) {
                    strcpy(xdt, name);
                    COM_TXT_CutFilenameExtension(xdt);
                    strcat(xdt, ".xdt");
                    if (BF_FileExist(xdt))
                        e->m_xd = COM_MSHDEF_XLoadData(e->m_skel, xdt);
                }
            } else {
                e->m_xd = 0;
                e->m_ske = 0;
                e->m_skel = 0;
            }
        } else
            e->m_xd = 0;
    } else {
        e = m_4[i];
        LG(3, "c_GAM_PL_LoadedBES_list::LoadBES : found, using #%d", i);
    }
    if (ske) {
        c_ISKE *s = ISKE_Create();
        s->m_0 = SKE_DuplicateSkeleton(e->m_skel);
        if (e->m_ske->m_40)
            ISKE_COL_Duplicate(e->m_ske, s);
        else
            s->m_40 = 0;
        ISKE_Init(s, 10, 0x1c);
        s->m_44 = e->m_ske->m_44;
        ISKE_Obj_list_AddRef(e->m_ske->m_44);
        unsigned int n = ISKE_CalculateLods(s);
        if (n > 4) {
            LG(2, "c_GAM_PL_LoadedBES_list::LoadBES");
            n = 4;
        }
        ISKE_InitLod(s, n, lods);
        *ske = s;
    }
    s_NOD *r = BES_NOD_Duplicate(e->m_nod, 0, 0, 0);
    if (ske)
        BES_NOD_SetI3DobjFlags(r, 0xc00);
    else
        BES_NOD_SetI3DobjFlags(r, 0x400);
    if (xd)
        *xd = e->m_xd;
    return r;
}

inline int GAM_Hurt(c_GAM_player *p) { return p->m_2d0->m_8 > 0.0f && p->m_2d0->m_8 < p->m_2d0->m_c; }

inline int GAM_HurtOrDead(c_GAM_player *p)
{
    s_GAM_state *s = p->m_2d0;
    return (s->m_8 > 0.0f && s->m_8 < s->m_c) || s->m_8 <= 0.0f;
}

// STUB: GAME 0x101b5a80 shared text blocks merged at the last use instead of the first
int c_GAM_player::UseText(unsigned short *out)
{
    unsigned int n, i;
    c_GAM_player *list[20];
    unsigned short key[128];
    c_GAM_player *p;
    if (m_68c > 0.0f || !m_448)
        return 0;
    INP_UC_GetNameW(g_10777bd8, 0, key, 127);
    switch (m_448->m_0->m_74) {
    case 3:
        n = 20;
        FindNear(list, &n, 1.8f, 1.8849558f);
        if (g_10777d28.m_0 == 1) {
            if (n) {
                p = list[0];
                goto ammo;
            }
        } else {
            for (i = 0; i < n; i++) {
                if (list[i]->m_678 && list[i]->AmmoRatio() < 0.9f) {
                    p = list[i];
                    goto ammo;
                }
            }
        }
        swprintf(out, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x83d), key, WTXT_Get(0x840));
        return 1;
    ammo:
        swprintf(out, UNI_AnsiToUniBuf("%s (%s) %s %s", 0), WTXT_Get(0x83d), key, WTXT_Get(0x841), p->m_10c->m_48);
        return 1;
    case 2:
        if (GAM_Hurt(this)) {
        self:
            swprintf(out, UNI_AnsiToUniBuf("%s (%s) %s", 0), WTXT_Get(0x83d), key, WTXT_Get(0x83e));
            return 1;
        }
        n = 20;
        FindNear(list, &n, 1.8f, 1.8849558f);
        for (i = 0; i < n; i++) {
            if (GAM_HurtOrDead(list[i]) && list[i]->m_8 == m_8) {
                p = list[i];
                swprintf(out, UNI_AnsiToUniBuf("%s (%s) %s %s", 0), WTXT_Get(0x83d), key, WTXT_Get(0x83f), p->m_10c->m_48);
                return 1;
            }
        }
        break;
    case 1:
        n = 20;
        FindNear(list, &n, 1.8f, 1.8849558f);
        for (i = 0; i < n; i++) {
            if (GAM_HurtOrDead(list[i]) && list[i]->m_8 == m_8) {
                p = list[i];
                swprintf(out, UNI_AnsiToUniBuf("%s (%s) %s %s", 0), WTXT_Get(0x83d), key, WTXT_Get(0x83f), p->m_10c->m_48);
                return 1;
            }
        }
        if (GAM_Hurt(this))
            goto self;
        break;
    }
    return 0;
}

extern s_GAM_wpDef *g_10830024[0xa0];
struct s_GAM_mwpRec { int _00[42]; struct s_GAM_mwpW *m_a8; };
struct s_GAM_mwpW { s_GAM_wpDef *m_0; };
s_GAM_mwpRec *GAM_MWP_FindA4(int v);                // 0x101d0d80
class c_GAM_netA { public: void Send(int to, void *msg, unsigned int len, int flags); }; // 0x10149c80
extern c_GAM_netA g_107793b0;
struct s_GAM_invSlot { int m_id; int m_4; int _08[2]; unsigned char m_10; char _11[3]; };
struct s_GAM_mpPl { int m_id; int _04[60]; c_GAM_player *m_f4; };
struct s_GAM_invHit { int m_id; float m_t; };
class c_GAM_srvInv {
public:
    int CheckShot(int id);
    s_GAM_mpPl *m_0;
    s_GAM_invSlot m_slots[20];
    int _194[19];
    unsigned int m_1e0;
    s_GAM_invHit m_1e4[8];
    int m_224;
    s_GAM_invHit m_228[16];
    int m_2a8;
};

// STUB: GAME 0x10168700 return 1 blocks merged at the end
int c_GAM_srvInv::CheckShot(int id)
{
    char msg[20];
    unsigned int j, k;
    s_GAM_wpDef *d;
    if (g_10777d28.m_0 != 1)
        return 1;
    if (!m_0 || !m_0->m_f4 || m_0->m_f4->m_4 == 3)
        return 1;
    for (unsigned int i = 0; i < 20; i++) {
        if (!m_slots[i].m_id)
            continue;
        d = g_10830024[m_slots[i].m_id];
        if (!d)
            continue;
        for (j = 0; j < d->m_110; j++)
            for (k = 0; k < d->m_114[j].m_b4; k++)
                if (d->m_114[j].m_b8[k].m_4 == id) {
                    if (d->m_114[j].m_b4 > 1) {
                        m_slots[i].m_10++;
                        if (m_slots[i].m_10 == d->m_114[j].m_b4)
                            m_slots[i].m_10 = 0;
                    }
                    if (d->m_a8 > 0 && !m_slots[i].m_10) {
                        m_slots[i].m_4--;
                        if (m_slots[i].m_4 < -d->m_a8 && !(g_1077927c > 0.0f) && !m_2a8) {
                            m_2a8 = 1;
                                            msg[0] = 5;
                            msg[1] = (char)i;
                            msg[2] = (char)m_slots[i].m_id;
                            msg[3] = (char)d->m_a8;
                            g_107793b0.Send(m_0->m_id, msg, 4, 0);
                        }
                    }
                    return 1;
                }
        if (d->m_25c) {
            for (k = 0; k < d->m_25c->m_c4; k++)
                if (d->m_25c->m_c8[k].m_4 == id)
                    return 1;
        }
    }
    s_GAM_mwpRec *r = GAM_MWP_FindA4(m_0->m_id);
    if (r && r->m_a8 && r->m_a8->m_0) {
        d = r->m_a8->m_0;
        for (j = 0; j < d->m_110; j++)
            for (k = 0; k < d->m_114[j].m_b4; k++)
                if (d->m_114[j].m_b8[k].m_4 == id)
                    return 1;
    }
    for (unsigned int n = 0; n < m_1e0; n++) {
        d = g_10830024[m_1e4[n].m_id];
        if (d) {
            for (j = 0; j < d->m_110; j++)
                for (k = 0; k < d->m_114[j].m_b4; k++)
                    if (d->m_114[j].m_b8[k].m_4 == id)
                        return 0;
        }
    }
    if (m_224 == 16) {
        msg[0] = 4;
        msg[1] = (char)id;
        for (j = 0; j < 10; j++)
            msg[2 + j] = (char)m_slots[j].m_id;
        g_107793b0.Send(m_0->m_id, msg, 12, 0);
        m_224 = 0;
        return 0;
    }
    m_228[m_224].m_id = id;
    m_228[m_224].m_t = 0.0f;
    return 0;
}

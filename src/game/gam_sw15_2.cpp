// Player input filter, multiplayer recover, collision spheres, player release, teleport, bot idle look.
#include <windows.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3 &operator+=(c_Vector3 b)
    {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
};
struct s_sphere { c_Vector3 m_pos; float m_r; };
inline float V_LenSq(float x, float y, float z) { return x * x + y * y + z * z; }
inline float V_Len3(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float V_LenP(const c_Vector3 *v)
{
    float r = V_Len3(v->x, v->y, v->z);
    return r;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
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

struct s_NOD;
class c_ISKE;
class c_SPO_Walker;
struct s_COL_obj;
struct s_COM_COL_sphdo {
    int _00[9];
    s_sphere m_24;
    int m_34;
    s_sphere *m_38;
};
__declspec(dllimport) void COL_OBJ_Release(s_COL_obj *o);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) void ISKE_Release(c_ISKE *s);
__declspec(dllimport) void COM_COL_SphDO_Remove(s_COM_COL_sphdo *s);
__declspec(dllimport) int COM_COL_SphDO_CollideStatic(s_COM_COL_sphdo *s, unsigned long n);
__declspec(dllimport) void COM_MSHDEF_XReleaseSpeech(void *s);
__declspec(dllimport) void COM_SNEAK_GetSphere(void *s, unsigned long i, s_sphere *out);
__declspec(dllimport) void SPO_WALKER_Release(c_SPO_Walker *w);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

struct s_GAM_input {
    int m_00, m_04, m_08, m_0c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28, m_2c, m_30, m_34, m_38, m_3c;
    int m_40, m_44, m_48, m_4c, m_50, m_54, m_58, m_5c, m_60, m_64, m_68, m_6c, m_70, m_74, m_78, m_7c;
    int m_80, m_84, m_88, m_8c, m_90, m_94, m_98, m_9c, m_a0, m_a4;
    int m_a8[11];
    int m_d4;
    void Stop()
    {
        m_18 = 0;
        m_1c = 0;
        m_20 = 0;
        m_24 = 0;
        m_28 = 0;
        m_30 = 0;
        m_44 = 0;
        m_48 = 0;
    }
};
class c_GAM_item15 {
public:
    void Release();                                 // 0x101c69f0
    int _00[16];
    float m_40;
    int _44[2];
    float m_4c;
    int _50[28];
    unsigned int m_c0;
    int _c4[10];
    float m_ec;
    float m_f0;
};
class c_GAM_ai15 {
public:
    void Func_101a4040();                           // 0x101a4040
    void Forget(void *e);                           // 0x101b5450
    void ForgetP(void *e) { if (this) Forget(e); }
    void Reset()
    {
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        Func_101a4040();
    }
    void Free()
    {
        c_GAM_ai15 *t = this;
        if (m_278) {
            HeapFree(g_1077774c, 0, m_278);
            m_278 = 0;
        }
        m_270 = 0;
        m_274 = 0;
        if (t)
            HeapFree(g_1077774c, 0, t);
    }
    int _00[8];
    int m_20;
    int _24[11];
    int m_50;
    int _54[3];
    int m_60;
    int _64[67];
    int m_170;
    int _174[63];
    int m_270;
    int m_274;
    void *m_278;
    int _27c[5];
    int m_290;
    int _294[604];
    unsigned int m_c04;
    int _c08[127];
    int m_e04;
};
struct s_GAM_PL_stats { void Free(); };             // 0x10192120
class c_GAM_anim { public: void Release(); int _00[8]; }; // 0x101b04c0
struct s_GAM_snd15 { void Release(); int m_0; int m_4; int m_8; int m_c; }; // 0x1017f040
struct s_GAM_snds15 {
    s_GAM_snd15 m_e[5];
    int m_50;
    void Release()
    {
        int i;
        for (i = 0; i < 5; i++)
            if (m_e[i].m_4)
                m_e[i].m_8 = 1;
        for (i = 0; i < 5; i++)
            m_e[i].Release();
        m_50 = -1;
    }
};
struct s_GAM_corpse {
    unsigned int m_num;
    c_Vector3 m_4[10];
    c_Vector3 m_7c;
};
class c_GAM_player {
public:
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    s_sphere *GetSphere(unsigned int set, unsigned int i); // 0x10187780
    void Eqp3pv_Remove(unsigned int slot);          // 0x1017ea80
    void ShowRecoil(int on);                        // 0x101b63c0
    void FilterInput(s_GAM_input *in);
    void SphDo_Update();
    void Release();
    int Teleport(c_Vector3 *p, s_GAM_corpse *h);
    void UpdateIdleLook(float dt);
    void ReleaseSpeech()
    {
        if (m_b78) {
            COM_MSHDEF_XReleaseSpeech(m_b78);
            m_b78 = 0;
        }
        m_b74 = 0;
    }
    void RemoveEqp3()
    {
        if (m_c6c) {
            Eqp3pv_Remove(3);
            m_c6c = 0;
            m_c68 = 0;
            m_c64 = 0;
        }
    }
    int HasAi() { return m_678 != 0; }
    void ForgetAi(c_GAM_player *p) { if (m_678) m_678->Forget(p); }
    int SphHit() { return COM_COL_SphDO_CollideStatic(m_304, 6); }
    void SphSet(int set, const c_Vector3 &pos)
    {
        for (unsigned int i = 0; i < 3; i++) {
            m_304->m_38[i] = *GetSphere(set, i);
            m_304->m_38[i].m_pos += pos;
        }
    }
    void SphBig(int set, const c_Vector3 &pos)
    {
        m_304->m_24 = m_218[set];
        m_304->m_24.m_pos += pos;
    }

    int _00;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int _14[19];
    int m_60;
    int _64[25];
    unsigned int m_c8;
    unsigned int m_cc;
    c_Vector3 m_d0;
    c_Vector3 m_dc;
    int _e8[5];
    float m_fc;
    float m_100;
    float m_104;
    int _108[68];
    s_sphere m_218[2];
    int _238[38];
    s_GAM_PL_stats *m_2d0;
    int _2d4[12];
    s_COM_COL_sphdo *m_304;
    void *m_308;
    int _30c;
    int m_310;
    int _314[5];
    float m_328;
    int _32c[2];
    int m_334;
    int _338[12];
    float m_368;
    s_NOD *m_36c;
    s_NOD *m_370;
    s_NOD *m_374;
    c_ISKE *m_378;
    int _37c[31];
    c_GAM_item15 *m_3f8[20];
    c_GAM_item15 *m_448;
    int m_44c;
    int _450[18];
    s_COL_obj *m_498;
    void *m_49c;
    int _4a0[8];
    c_GAM_anim m_4c0[2];
    int _500[94];
    c_GAM_ai15 *m_678;
    int _67c[19];
    int m_6c8;
    int _6cc[9];
    c_Vector3 m_6f0[10];
    float m_768;
    float m_76c;
    int m_770;
    int m_774;
    float m_778;
    float m_77c;
    int _780;
    float m_784;
    float m_788;
    float m_78c;
    int _790[162];
    s_GAM_snds15 m_a18;
    int _a6c[19];
    float m_ab8;
    int _abc[2];
    float m_ac4;
    int _ac8[27];
    float m_b34;
    int _b38[15];
    int m_b74;
    void *m_b78;
    int _b7c[2];
    float m_b84;
    int _b88[54];
    c_SPO_Walker *m_c60;
    int m_c64;
    int m_c68;
    int m_c6c;
    int _c70;
    float m_c74;
    int _c78[10];
    int m_ca0;
};

extern int g_10779294;
extern int g_1080366c;

// FUNCTION: GAME 0x1017f3c0
void c_GAM_player::FilterInput(s_GAM_input *in)
{
    if (m_448 && (m_448->m_ec > 0.0f || m_448->m_f0 > 0.0f)) {
        in->m_60 = 1;
        in->m_54 = 0;
        in->m_5c = 0;
    }
    if (!m_6c8 && m_368 <= 0.0f && (!m_448 || m_448->m_4c <= 0.0f)) {
        if (m_b34 > 0.0f)
            in->m_54 = 1;
    } else {
        in->m_60 = 1;
        in->m_54 = 0;
        in->m_5c = 0;
    }
    if (m_b84 > 0.0f) {
        in->m_3c = 0;
        in->m_40 = 0;
    }
    if (m_678) {
        switch (m_678->m_e04) {
        case 1:
            goto stop0;
        case 2:
            goto stop0;
        case 3:
        stop0:
            in->m_04 = 0;
            in->m_08 = 0;
            goto stop;
        }
    }
    if (m_ab8 > 0.0f || (m_c8 & 0x400000)) {
    stop:
        in->Stop();
    }
    if (m_ac4 > 0.0f || (m_c8 & 0x100)) {
        in->m_80 = 0;
        in->m_7c = 0;
        in->m_78 = 0;
        in->m_74 = 0;
        if (m_678) {
            in->m_4c = 0;
            in->m_54 = 0;
        }
    }
    if (in->m_58)
        m_ca0 = !m_ca0;
    in->m_5c = in->m_54;
    if (m_ca0)
        in->m_54 = 1;
    if (in->m_60)
        in->m_54 = 0;
    if ((m_44c == 0x3b || m_44c == 0x32) && m_448->m_c0 > 0) {
        if (m_308 && (in->m_54 || in->m_74))
            in->Stop();
        if (in->m_54) {
            in->m_5c = 1;
            in->m_54 = 0;
        }
    }
    if (in->m_54 && m_328 > 1.0f) {
        in->m_18 = 0;
        in->m_1c = 0;
        in->m_20 = 0;
        in->m_24 = 0;
    }
    if (in->m_54) {
        if (!m_448 && m_4 == 3 && m_678->m_c04 < 2) {
            SelectWeapon(2);
            if (!m_448) {
                SelectWeapon(1);
                if (!m_448)
                    SelectWeapon(0);
            }
        }
        if (m_448 && m_448->m_40 > 0.0f)
            in->m_54 = 0;
    }
    if (m_4 == 1 && (g_10779294 || (m_cc & 0x200) || g_1080366c)) {
        in->m_74 = 0;
        in->m_78 = 0;
        memset(in->m_a8, 0, sizeof(in->m_a8));
        in->m_7c = 0;
        in->m_80 = 0;
        in->m_84 = 0;
        in->m_88 = 0;
        in->m_d4 = 0;
        in->m_90 = 0;
        in->m_8c = 0;
        in->m_68 = 0;
        in->m_54 = 0;
        in->m_a0 = 0;
        in->m_a4 = 0;
        in->m_64 = 0;
        m_c8 &= ~0x20000;
    }
}

struct s_GAM_mat { float m[4][4]; };
struct s_GAM_angs { int _00[5]; float m_14; float Ang() { return m_14; } };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_mat *m);                    // 0x10032ee0
    int _00[3];
    s_GAM_mat m_c;
    int _4c[4];
    s_GAM_angs *m_5c;
    float GetRot() { float a = m_5c->m_14; return a; }
};
inline c_Vector3 GAM_MatPos(s_GAM_mat *m)
{
    c_Vector3 v;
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
#pragma pack(push, 1)
struct s_GAM_eqpSlot { char m_type; int m_val; };
struct s_GAM_msgRecover {
    char m_type;
    c_Vector3 m_pos;
    float m_ang;
    int m_11;
    unsigned int m_num;
    s_GAM_eqpSlot m_e[41];
};
struct s_GAM_msgClass {
    char m_type;
    char m_1;
    int m_2;
    int m_6;
    int m_a;
    char m_map[0x40];
    char m_cls[0x94];
};
#pragma pack(pop)
union u_GAM_msg { s_GAM_msgClass c; s_GAM_msgRecover r; };
struct s_GAM_clsTab {
    int m_id;
    unsigned int m_num;
    int m_cls[20];
};
struct s_GAM_eqpDef { char m_type; int m_val; int _08[5]; };
struct s_GAM_plSetup { int _00[4]; int m_10; int _14; unsigned int m_18; s_GAM_eqpDef *m_1c; };
struct s_GAM_plObj { int _00[180]; s_GAM_plSetup *m_2d0; };
struct s_GAM_mpPl {
    int m_id;
    int _04[3];
    int m_10;
    int _14[3];
    int m_20;
    c_GAM_wnode *m_24;
    int _28[51];
    s_GAM_plObj *m_f4;
    int _f8[90];
    int m_260;
};
char *GAM_10102370(int i);                          // 0x10102370
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
extern s_GAM_clsTab g_1020da94[2];
extern s_GAM_msgRecover g_107ad058;
extern s_GAM_msgClass g_107cfab0;
extern u_GAM_msg g_107c104c;
inline int GAM_SameCls(s_GAM_clsTab *a, s_GAM_clsTab *b)
{
    if (a->m_id != b->m_id || a->m_num != b->m_num)
        return 0;
    for (unsigned int i = 0; i < b->m_num; i++)
        if (a->m_cls[i] != b->m_cls[i])
            return 0;
    return 1;
}
inline float GAM_NodRot(c_GAM_wnode *n) { return n->m_5c->m_14; }

// STUB: GAME 0x10151bf0 induction base of the class compare loop
void GNET_PL_DoRecover(s_GAM_mpPl *pl)
{
    unsigned int i;
    if (pl->m_10 == 1 && !GAM_SameCls(&g_1020da94[0], &g_1020da94[1])) {
        COM_message("GNET_PL_DoRecover() - what it's doing here?");
        g_1020da94[0] = g_1020da94[1];
        memset(&g_107c104c.c, 0, sizeof(g_107c104c.c));
        g_107c104c.c.m_type = 0x19;
        g_107c104c.c.m_6 = g_1020da94[1].m_id;
        g_107c104c.c.m_1 = 0;
        strcpy(g_107c104c.c.m_map, GAM_10102370(g_107cfab0.m_6) + 0x208);
        for (i = 0; i < g_1020da94[0].m_num; i++)
            g_107c104c.c.m_cls[i] = (char)g_1020da94[0].m_cls[i];
        COM_message("GNET_PL_DoRecover() - sending haluz");
        GAM_CliSend(pl->m_id, &g_107cfab0, 0xe2, 1, 0);
        GAM_CliSend(pl->m_id, &g_107c104c, 0xe2, 1, 0);
    }
    g_107c104c.r.m_type = 0xb;
    s_GAM_plSetup *st = pl->m_f4->m_2d0;
    if (pl->m_260) {
        g_107c104c.r.m_pos.x = 0.0f;
        g_107c104c.r.m_pos.y = 0.0f;
        g_107c104c.r.m_pos.z = 50.0f;
        g_107c104c.r.m_ang = 0.0f;
    } else if (pl->m_24) {
        s_GAM_mat m;
        c_GAM_wnode *n = pl->m_24;
        n->GetWorld(&m);
        g_107c104c.r.m_pos = GAM_MatPos(&n->m_c);
        g_107c104c.r.m_ang = COM_hlp_SetZero2Pi(GAM_NodRot(pl->m_24));
    } else {
        COM_message("No recover place defined");
        g_107c104c.r.m_pos.x = 0.0f;
        g_107c104c.r.m_pos.y = 0.0f;
        g_107c104c.r.m_pos.z = 100.0f;
        g_107c104c.r.m_ang = 0.0f;
    }
    g_107c104c.r.m_11 = st->m_10;
    g_107c104c.r.m_num = st->m_18;
    for (i = 0; i < g_107c104c.r.m_num; i++) {
        if (st->m_1c[i].m_type >= 0x10)
            COM_message("GNET_PL_DoRecover) failed 005");
        s_GAM_eqpSlot *e = &g_107c104c.r.m_e[i];
        e->m_type = st->m_1c[i].m_type;
        e->m_val = st->m_1c[i].m_val;
    }
    int len = g_107ad058.m_num * 5 + 0x19;
    if ((float)fabs(g_107c104c.r.m_pos.x) > 100000.0f)
        LG(2, "pl pos error GNET_PL_DoRecover 22: %2.2f %2.2f %2.2f", g_107c104c.r.m_pos.x, g_107c104c.r.m_pos.y, g_107c104c.r.m_pos.z);
    GAM_CliSend(pl->m_id, &g_107c104c, len, 1, 0);
    pl->m_20 = 4;
}

extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];

// FUNCTION: GAME 0x101725c0
void c_GAM_player::SphDo_Update()
{
    int set;
    if (!m_304 || m_60)
        return;
    if (m_308) {
        COM_SNEAK_GetSphere(m_308, 0, &m_304->m_38[0]);
        COM_SNEAK_GetSphere(m_308, 1, &m_304->m_38[1]);
        COM_SNEAK_GetSphere(m_308, 2, &m_304->m_38[2]);
        m_304->m_24.m_pos = m_304->m_38[0].m_pos;
        m_304->m_24.m_r = m_304->m_38[2].m_r * 3.0f + m_304->m_38[0].m_r;
        return;
    }
    switch (m_310) {
    case 0:
        if (m_328 >= 1.0f)
            set = 1;
        else
            set = 0;
        break;
    case 1:
    case 6:
        set = 1;
        break;
    case 2:
    case 4:
        set = 0;
        break;
    default:
        COM_message("c_GAM_player::SphDo_Update error");
        return;
    }
    SphSet(set, m_d0);
    if ((m_cc & 0x100) && m_678 && m_678->m_20 == 1) {
        for (unsigned int i = 0; i < g_1080c770; i++) {
            c_GAM_player *o = g_1080c774[i];
            if (o != this && (~o->m_c8 & 0x2000) && o->m_678 && V_DistSq(m_d0, o->m_d0) < 0.8f)
                o->m_c74 = 0.4f;
        }
    }
    if (m_c74 > 0.0f)
        m_304->m_34 = 0;
    else
        m_304->m_34 = 3;
    SphBig(set, m_d0);
}

class c_GAM_memSides { public: void Forget(int id); }; // 0x100c5ab0
extern c_GAM_memSides g_106adef0;
extern c_GAM_player *g_10723420;
extern c_GAM_player *g_1080d45c;

inline void GAM_RemovePlayerFromLists(c_GAM_player *pl)
{
    if (!pl)
        return;
    LG(3, "GAM_RemovePlayerFromLists: GAM: %d", pl);
    for (unsigned int i = 0; i < g_1080c770; i++) {
        if (g_1080c774[i]->HasAi())
            g_1080c774[i]->ForgetAi(pl);
    }
    g_106adef0.Forget((int)pl);
}

// Removes the ammo model held in the left hand (slot 3) and clears its two times and its name.
static __forceinline void HandEqp_Remove(c_GAM_player *pl, int *from, int *to, int *name)
{
    if (*name) {
        pl->Eqp3pv_Remove(3);
        *name = 0;
        *to = 0;
        *from = 0;
    }
}

// FUNCTION: GAME 0x1016fc10
void c_GAM_player::Release()
{
    unsigned int i;
    if (!m_334) {
        COM_message("c_GAM_player::Release, this->RefCount==0");
        return;
    }
    if (--m_334 != 0)
        return;
    if (this == g_10723420)
        g_10723420 = 0;
    GAM_RemovePlayerFromLists(this);
    if (m_c60) {
        SPO_WALKER_Release(m_c60);
        m_c60 = 0;
    }
    ReleaseSpeech();
    HandEqp_Remove(this, &m_c64, &m_c68, &m_c6c);
    m_a18.Release();
    for (i = 0; i < 4; i++)
        Eqp3pv_Remove(i);
    ShowRecoil(0);
    for (i = 0; i < 2; i++)
        m_4c0[i].Release();
    if (m_304) {
        COM_COL_SphDO_Remove(m_304);
        void *sp = m_304->m_38;
        if (sp)
            HeapFree(g_1077774c, 0, sp);
        GFREE(m_304);
    }
    if (m_678) {
        m_678->Free();
        m_678 = 0;
    }
    for (i = 0; i < 20; i++) {
        if (m_3f8[i]) {
            m_3f8[i]->Release();
            m_3f8[i] = 0;
        }
    }
    m_448 = 0;
    m_44c = 0;
    GFREE(m_49c);
    COL_OBJ_Release(m_498);
    if (m_2d0) {
        m_2d0->Free();
        m_2d0 = 0;
    }
    if (m_36c) {
        BES_ReleaseNOD(m_36c);
        m_36c = 0;
    }
    if (m_370) {
        BES_ReleaseNOD(m_370);
        m_370 = 0;
    }
    if (m_374) {
        BES_ReleaseNOD(m_374);
        m_374 = 0;
    }
    if (m_378) {
        ISKE_Release(m_378);
        m_378 = 0;
    }
    if (this == g_1080d45c)
        g_1080d45c = 0;
    c_GAM_player *t = this;
    if (t)
        HeapFree(g_1077774c, 0, t);
}

// FUNCTION: GAME 0x101b56d0
int c_GAM_player::Teleport(c_Vector3 *p, s_GAM_corpse *h)
{
    unsigned int i, k;
    if (m_304) {
        SphSet(0, *p);
        SphBig(0, *p);
    }
    if (SphHit()) {
        SphDo_Update();
        return 0;
    }
    m_d0 = *p;
    memset(&m_dc, 0, sizeof(m_dc));
    m_dc.z = -1.0f;
    if (m_498)
        COL_OBJ_SetPos(m_498, &m_d0);
    c_Vector3 d = V_SubV(h->m_7c, *p);
    if (V_LenSq(d.x, d.y, d.z) > 0.0f)
        m_fc = m_100 = m_104 = (float)atan2(d.x, d.y);
    SphDo_Update();
    for (i = 0; i < h->m_num; i++) {
        k = i + h->m_num;
        if (k < 10)
            m_6f0[k] = m_6f0[i];
        m_6f0[i] = h->m_4[i];
    }
    for (i = k + 1; i < 10; i++)
        m_6f0[i] = m_6f0[k];
    if (m_678)
        m_678->Reset();
    LG(3, "Teleported : %d/%d/%d:  %2.2f %2.2f %2.2f", m_8, m_c, m_10, p->x, p->y, p->z);
    return 1;
}

inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }
class c_GAM_seat { public: float GetAng(c_GAM_player *p); int _00[584]; }; // 0x100c79a0
struct s_GAM_seats { c_GAM_seat *m_0; int _04[6]; };
extern s_GAM_seats g_106ae090[];

// STUB: GAME 0x1017d940 edi/edx choice for the position pointer
void c_GAM_player::UpdateIdleLook(float dt)
{
    int still;
    if (V_Dist(m_6f0[2], m_d0) > 3.0f) {
        for (int i = 9; i > 0; i--)
            m_6f0[i] = m_6f0[i - 1];
        m_6f0[0] = m_d0;
    }
    if (!m_678)
        return;
    still = V_LenP(&m_dc) < 0.1f;
    m_678->m_290 = 0;
    m_78c -= dt;
    if (still && m_78c > 0.0f) {
        m_768 = m_784;
        m_76c = m_788;
        return;
    }
    m_76c = FLT_MAX;
    switch (m_774) {
    case 2:
        if (still) {
        m_77c -= dt;
        if (m_77c < 0.0f)
            m_770 = 1;
        m_678->m_290 = 1;
        m_778 -= dt;
        if (m_778 <= 0.0f) {
            m_778 = GAM_Rnd1() * 2.0f + 3.0f;
            float a = g_106ae090[m_8].m_0[m_c].GetAng(this);
            m_768 = GAM_Rnd1() * 0.3f + a;
        }
        break;
        }
    reset:
        m_774 = 0;
        break;
    case 1:
        if (!still)
            goto reset;
        m_778 -= dt;
        if (m_778 <= 0.0f) {
            m_774 = 2;
            m_778 = 0;
        }
        break;
    case 0:
        m_770 = 0;
        if (still) {
            m_774 = 1;
            m_778 = GAM_Rnd1() + 1.5f;
            m_77c = GAM_Rnd1() * 25.0f + 30.0f;
        }
        break;
    }
    if (m_774 != 2)
        m_768 = m_fc;
}

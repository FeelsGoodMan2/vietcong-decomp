// game.dll - assorted small functions (save getters, cursor, console, registry paths).
#include <windows.h>
#include <logs.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <stdio.h>

extern HANDLE g_heap;
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210

struct s_VER_Settings {
    int m_00;
    unsigned long m_04;
    unsigned char _08[0x1c];
};

struct s_CNS_execommand {
    int m_00;
    unsigned char _04[0x2c];
};

int GAM_CNS_Exec(s_CNS_execommand *cmd, int a);     // 0x10145830

struct s_SAV_1011e7b0 {
    unsigned long m_00;
    float m_04[3];
    float m_10[3];
    unsigned long m_1c;
    unsigned long m_20;
    unsigned long m_24;
    void Get(char *buf, unsigned long &pos);
};

// FUNCTION: GAME 0x1011e7b0
void s_SAV_1011e7b0::Get(char *buf, unsigned long &pos)
{
    GAM_SAV_Get(&m_00, buf, pos, 4);
    GAM_SAV_Get(m_04, buf, pos, 12);
    GAM_SAV_Get(m_10, buf, pos, 12);
    GAM_SAV_Get(&m_1c, buf, pos, 4);
    GAM_SAV_Get(&m_20, buf, pos, 4);
    GAM_SAV_Get(&m_24, buf, pos, 4);
}

struct s_GAM_nodRes {
    unsigned int m_ref;
    void *m_mem;
    struct s_NOD *m_nod;
    void Free()
    {
        if (m_nod) {
            BES_ReleaseNOD(m_nod);
            m_nod = NULL;
        }
        if (m_mem) {
            HeapFree(g_heap, 0, m_mem);
            m_mem = NULL;
        }
    }
};

struct s_GAM_nodResTab {
    s_GAM_nodRes m_e[64];
    int Release(unsigned int i);
    void ReleaseAll();                              // 0x10127610
};

static __forceinline void NodResDec(s_GAM_nodRes &r)
{
    if (--r.m_ref == 0)
        r.Free();
}

// FUNCTION: GAME 0x10127610
void s_GAM_nodResTab::ReleaseAll()
{
    for (int i = 0; i < 64; i++) {
        if (m_e[i].m_ref > 0) {
            m_e[i].m_ref = 1;
            NodResDec(m_e[i]);
        }
    }
}

// FUNCTION: GAME 0x101275b0
int s_GAM_nodResTab::Release(unsigned int i)
{
    if (i < 64) {
        if (m_e[i].m_nod) {
            if (--m_e[i].m_ref == 0)
                m_e[i].Free();
            return 1;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10128c10
void GAM_GetRegistryPath(char *dst, char *sub)
{
    s_VER_Settings s;
    VER_GetVersionInfo(&s);
    int n = GAM_StrCpy(dst, VER_GetRegistryRoot(s.m_04));
    if (sub) {
        if (dst[n - 1] != '\\') {
            dst[n] = '\\';
            n++;
        }
        GAM_StrCpy(dst + n, sub);
    }
}

// GLOBAL: GAME 0x1077928c
HCURSOR g_1077928c;

// FUNCTION: GAME 0x10129e70
void GAM_ShowCursor(int on)
{
    if (on) {
        if (!g_1077928c) {
            g_1077928c = LoadCursorA(NULL, IDC_ARROW);
            if (!g_1077928c)
                COM_message("Load IDC_ARROW failed");
        }
        SetCursor(g_1077928c);
    } else {
        SetCursor(NULL);
    }
}

// FUNCTION: GAME 0x10136840
void GAM_CNS_Process()
{
    s_CNS_execommand cmd;
    if (CNS_GetCommand(&cmd)) {
        if (!GAM_CNS_Exec(&cmd, 0))
            COM_message("GAM_CNS_Process() : unprocessed command: %d", cmd.m_00);
        CNS_RelCommand(&cmd);
    }
}

class c_PHS_do {
public:
    unsigned char _00[0x10];
    unsigned long m_flags;          // +0x10
};

struct s_NOD {
    unsigned char _00[0x8c];
    c_PHS_do *m_dobj;               // +0x8c
};

class c_GAM_sndObj {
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
    virtual void V11(int a, int b);
};

struct s_GAM_tree {
    unsigned char _00[0x58];
    unsigned int m_58;              // +0x58
    unsigned char _5c[0xc];
    unsigned int m_count;           // +0x68
    s_GAM_tree **m_child;           // +0x6c
    unsigned char _70[4];
    s_NOD *m_nod;                   // +0x74
    unsigned char _78[4];
    int m_7c;                       // +0x7c
    c_GAM_sndObj *m_80;             // +0x80
};

// FUNCTION: GAME 0x10139460
void GAM_TreeReIndexMaterials(s_GAM_tree *t)
{
    if (t->m_nod && t->m_nod->m_dobj && (t->m_nod->m_dobj->m_flags & 0x20)) {
        PHS_DO_ReIndexMaterials(t->m_nod->m_dobj);
        t->m_nod->m_dobj->m_flags &= ~0x20;
    }
    for (unsigned int i = 0; i < t->m_count; i++)
        GAM_TreeReIndexMaterials(t->m_child[i]);
}

// FUNCTION: GAME 0x1013bd50
void GAM_Tree1013bd50(s_GAM_tree *t)
{
    if (t->m_7c == 1 && t->m_80)
        t->m_80->V11(0x21, 0);
    for (unsigned int i = 0; i < t->m_count; i++)
        GAM_Tree1013bd50(t->m_child[i]);
}

extern int g_10777858;
void GAM_1013c240(int a, int b, int c, int d);      // 0x1013c240

// FUNCTION: GAME 0x1013c980
void GAM_1013c980()
{
    COM_fpu_set();
    COM_SndExt_ResetPlayers();
    if (g_10777858 == 2)
        GAM_1013c240(1, 1, 1, 0);
    g_10777858 = 1;
    GAM_1013c240(1, 1, 1, 1);
}

// GLOBAL: GAME 0x1077929c
float g_1077929c;

inline float GAM_FRand() { return (float)rand() * (1.0f / 32767.0f); }

struct s_GAM_13e050 {
    int m_00, m_04, m_08;
    unsigned char _0c[0x20c];
    int m_218, m_21c, m_220, m_224;
    void Init();
};

// FUNCTION: GAME 0x1013e050
void s_GAM_13e050::Init()
{
    m_00 = 0;
    m_04 = 0;
    m_08 = -1;
    m_218 = 0;
    m_21c = 0;
    m_220 = -1;
    m_224 = 0;
    float v = GAM_FRand();
    g_1077929c = 120.0f * v + 60.0f;
}

extern int g_10777f84;
extern int g_10777f88;
// GLOBAL: GAME 0x10777f8c
int g_10777f8c;
extern int g_1020da78[0x47];
int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800

#pragma pack(push, 1)
struct s_GAM_msg8 {
    unsigned char m_00;
    unsigned char m_01;
    unsigned char m_02;
    int m_03;
    int m_07;
};
#pragma pack(pop)

class c_GAM_797de0 {
public:
    void Func_1013ef90(int a);                      // 0x1013ef90
    int Func_1013efe0(unsigned char *msg, int b);   // 0x1013efe0

    float m_00;
    int m_04;
    unsigned char m_08;
};

// FUNCTION: GAME 0x1013ef90
void c_GAM_797de0::Func_1013ef90(int a)
{
    s_GAM_msg8 m;
    m.m_01 = (unsigned char)g_10777f84;
    m.m_03 = g_10777f88;
    m.m_07 = m_04;
    m.m_00 = 8;
    m.m_02 = m_08;
    GAM_1014b800(a, &m, 0xb, 1, 0);
}

// FUNCTION: GAME 0x1013efe0
int c_GAM_797de0::Func_1013efe0(unsigned char *msg, int b)
{
    if (!b && !g_1020da78[0]) {
        g_10777f84 = msg[1];
        g_10777f88 = *(int *)(msg + 3);
        g_10777f8c = msg[2];
        m_04 = *(int *)(msg + 7);
    }
    return 0xb;
}

struct s_GAM_e20 {
    unsigned char _00[8];
    int m_08, m_0c, m_10;
    unsigned char _14[4];
    char *m_18;
    unsigned char _1c[4];
};

class c_GAM_list20 {
public:
    int Has(int *v);                                // 0x10141d20
    int HasName(char *s);                           // 0x10141d70

    int m_00;
    unsigned int m_04;
    s_GAM_e20 *m_08;
};

// STUB: GAME 0x10141d20 loop-invariant hoisting of v[0]/v[1] differs
int c_GAM_list20::Has(int *v)
{
    for (unsigned int i = 0; i < m_04; i++) {
        if (m_08[i].m_08 == v[0] && m_08[i].m_0c == v[1] && m_08[i].m_10 == v[2])
            return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10141d70
int c_GAM_list20::HasName(char *s)
{
    for (unsigned int i = 0; i < m_04; i++) {
        if (m_08[i].m_18 && COM_TXT_strings_same(m_08[i].m_18, s))
            return 1;
    }
    return 0;
}

// GLOBAL: GAME 0x10777f6c
int g_10777f6c;
void GAM_10166440(int a, int b, int c, int d, int e); // 0x10166440

// FUNCTION: GAME 0x10144fb0
int GAM_10144fb0(int a)
{
    if (g_10777f6c) {
        if (a)
            GAM_10166440(a, 0x1d, 0, 1, 0);
        else
            GAM_10166440(0, 0x1d, 0, 0, 1);
        return 1;
    }
    return 0;
}

// GLOBAL: GAME 0x107943c0
int g_107943c0;

class c_GAM_104f80 {
public:
    int Func_10104f80(unsigned long t);             // 0x10104f80
};

class c_GAM_timer {
public:
    void Tick();                                    // 0x101498d0
    void Func_10149930();                           // 0x10149930

    unsigned long m_00;
    c_GAM_104f80 *m_04;
};

// FUNCTION: GAME 0x101498d0
void c_GAM_timer::Tick()
{
    if (m_04) {
        unsigned long dt = timeGetTime() - m_00;
        if (dt) {
            m_00 = timeGetTime();
            g_107943c0 += dt;
            OSI_Set("global_testik: %d", g_107943c0);
            if (m_04->Func_10104f80(timeGetTime()))
                Func_10149930();
        }
    }
}

class c_GNET_SrvStats {
public:
    int Index(int pl);                              // 0x10149ac0
    short *PlInvMsl(int pl, unsigned int k);        // 0x10149c30

    unsigned char _00[0x1c];
    short m_1c[1][276];
};

// FUNCTION: GAME 0x10149c30
short *c_GNET_SrvStats::PlInvMsl(int pl, unsigned int k)
{
    int i = Index(pl);
    if (k < 7) {
        ++m_1c[i][k];
        return &m_1c[i][k];
    }
    COM_message("c_GNET_SrvStats::PlInvMsl() error");
}

class c_GAM_14afa0 {
public:
    void Reset();                                   // 0x1014afa0

    unsigned char _00[0x14];
    float m_14[20];
    float m_64[9];
    float m_88;
    float m_8c;
    int m_90;
    unsigned char _94[0x60];
};

// FUNCTION: GAME 0x1014afa0
void c_GAM_14afa0::Reset()
{
    int i;
    for (i = 0; i < 20; i++)
        m_14[i] = m_88 * m_8c;
    for (i = 0; i < 9; i++)
        m_64[i] = m_88 * m_8c;
    m_90 = 0;
}

struct s_GAM_link {
    s_GAM_link *m_next;
};

// GLOBAL: GAME 0x107bdcc8
s_GAM_link *g_107bdcc8;
// GLOBAL: GAME 0x107bdccc
s_GAM_link *g_107bdccc;

// FUNCTION: GAME 0x1014b0d0
void GAM_FreeLinks()
{
    while (g_107bdcc8) {
        s_GAM_link *n = g_107bdcc8->m_next;
        if (g_107bdcc8)
            HeapFree(g_heap, 0, g_107bdcc8);
        g_107bdcc8 = n;
    }
    g_107bdccc = NULL;
}

struct s_GNET_client {
    int m_id;
    unsigned char _04[0x4c];
};

extern int g_107bddf8;
// GLOBAL: GAME 0x107bde00
s_GNET_client g_107bde00[32];

// FUNCTION: GAME 0x1014b5c0
s_GNET_client *GNET_FindClient(int id)
{
    for (unsigned int i = 0; i < (unsigned int)g_107bddf8; i++) {
        if (g_107bde00[i].m_id == id)
            return &g_107bde00[i];
    }
    COM_message("GNET_FindClient(%d) failed", id);
    return NULL;
}

struct s_GAM_3buf {
    unsigned char _00[8];
    void *m_08;
    void *m_0c;
    void *m_10;
};

// FUNCTION: GAME 0x1014d160
void GAM_Free3buf(s_GAM_3buf *s)
{
    if (s->m_08) {
        HeapFree(g_heap, 0, s->m_08);
        s->m_08 = NULL;
    }
    if (s->m_0c) {
        HeapFree(g_heap, 0, s->m_0c);
        s->m_0c = NULL;
    }
    if (s->m_10) {
        HeapFree(g_heap, 0, s->m_10);
        s->m_10 = NULL;
    }
}

class c_GAM_blob260 {
public:
    void SetData(void *src, unsigned int n);        // 0x10157ce0

    unsigned char _00[0x260];
    void *m_260;
};

// FUNCTION: GAME 0x10157ce0
void c_GAM_blob260::SetData(void *src, unsigned int n)
{
    if (m_260) {
        HeapFree(g_heap, 0, m_260);
        m_260 = NULL;
    }
    m_260 = HeapAlloc(g_heap, 0, n);
    memcpy(m_260, src, n);
}

// GLOBAL: GAME 0x1020da80
int g_1020da80;
extern void *g_1020da84;
int GAM_1015a870(int a);                            // 0x1015a870
int GAM_1015c370(float dt);                         // 0x1015c370
int GAM_101aa470();                                 // 0x101aa470

class c_GAM_6ad4b8 {
public:
    int Func_100c5070();                            // 0x100c5070

    int m_00;
};

extern c_GAM_6ad4b8 g_106ad4b8;

// FUNCTION: GAME 0x10160250
void GAM_10160250()
{
    unsigned int ok = 0;
    int n = 1000;
    do {
        int r;
        if (g_1020da80)
            r = GAM_1015a870(0);
        else
            r = 0;
        if (g_1020da84)
            r |= GAM_1015c370(0);
        r += GAM_101aa470();
        r += g_106ad4b8.Func_100c5070();
        if (r)
            ok = 0;
        else
            ok++;
    } while (--n && ok < 4);
}

// GLOBAL: GAME 0x107cfc30
unsigned int g_107cfc30;
// GLOBAL: GAME 0x107cfc38
void *g_107cfc38;
extern unsigned int g_107cfc2c;
extern void *g_107cfc34;

// FUNCTION: GAME 0x10160bb0
void GAM_10160bb0()
{
    if (g_107cfc34) {
        HeapFree(g_heap, 0, g_107cfc34);
        g_107cfc34 = NULL;
    }
    if (g_107cfc38) {
        HeapFree(g_heap, 0, g_107cfc38);
        g_107cfc38 = NULL;
    }
    g_107cfc2c = 0;
    g_107cfc30 = 0;
}

struct s_GAM_static {
    unsigned char _00[8];
    float m_08;
    float m_0c;
    unsigned char m_10[0x1c];
    unsigned char m_2c[0x1c];
};

struct s_GAM_phsdo {
    unsigned char _00[0xc];
    s_GAM_static *m_0c;
};

// FUNCTION: GAME 0x10160c00
void GAM_SetStatic(c_PHS_do *p)
{
    s_GAM_static *c = ((s_GAM_phsdo *)p)->m_0c;
    float r = c->m_08 / c->m_0c;
    if (r >= 1.0f)
        PHS_SetObjectStatic(p, (s_PHS_do_static *)c->m_2c, NULL, 1.0f);
    else
        PHS_SetObjectStatic(p, (s_PHS_do_static *)c->m_10, (s_PHS_do_static *)c->m_2c, r);
}

struct s_GAM_netcfg {
    unsigned char _00[0x20];
    int m_20;
    int m_24;
    unsigned char _28[0x10];
};

struct s_NSP_ClientInit {
    int m_00;
    int m_04;
    int m_08;
    void *m_0c;
    int m_10;
    int m_14;
};

void GAM_1010b640(s_GAM_netcfg *c);                 // 0x1010b640
void GAM_10162d40();                                // 0x10162d40

class c_GAM_nspClient {
public:
    unsigned long Init();                           // 0x1016db30

    int m_00;
};

// FUNCTION: GAME 0x1016db30
unsigned long c_GAM_nspClient::Init()
{
    s_NSP_ClientInit ci;
    s_GAM_netcfg cfg;
    GAM_1010b640(&cfg);
    ci.m_04 = cfg.m_24;
    ci.m_0c = GAM_10162d40;
    ci.m_14 = 1;
    ci.m_10 = 4;
    ci.m_08 = cfg.m_20;
    ci.m_00 = m_00;
    return NSP_Client_Init(&ci);
}

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180

// FUNCTION: GAME 0x1016db90
void GAM_GetKeys(char *a, char *b)
{
    s_VER_Settings s;
    GAM_ZeroMem(&s, sizeof(s));
    VER_GetVersionInfo(&s);
    GAM_StrCpy(a, "v2e#c-ng");
    a[1] = 'i';
    a[3] = 't';
    a[5] = 'o';
    GAM_StrCpy(b, "bqW8m1");
    b[2] = '9';
    b[5] = 'E';
}

struct s_GAM_sav7 {
    unsigned long m_00, m_04, m_08, m_0c, m_10, m_14, m_18;
    void Extend();
    void Get(char *buf, unsigned long &pos);        // 0x1016ea60
};

// FUNCTION: GAME 0x1016ea60
void s_GAM_sav7::Get(char *buf, unsigned long &pos)
{
    int ver;
    GAM_SAV_Get(&ver, buf, pos, 4);
    GAM_SAV_Get(&m_00, buf, pos, 4);
    GAM_SAV_Get(&m_04, buf, pos, 4);
    GAM_SAV_Get(&m_08, buf, pos, 4);
    GAM_SAV_Get(&m_0c, buf, pos, 4);
    GAM_SAV_Get(&m_10, buf, pos, 4);
    GAM_SAV_Get(&m_14, buf, pos, 4);
    GAM_SAV_Get(&m_18, buf, pos, 4);
}

// FUNCTION: GAME 0x1016ea00
void s_GAM_sav7::Extend()
{
    int ver = 1;
    GAM_SAV_Extend(&ver, 4);
    GAM_SAV_Extend(&m_00, 4);
    GAM_SAV_Extend(&m_04, 4);
    GAM_SAV_Extend(&m_08, 4);
    GAM_SAV_Extend(&m_0c, 4);
    GAM_SAV_Extend(&m_10, 4);
    GAM_SAV_Extend(&m_14, 4);
    GAM_SAV_Extend(&m_18, 4);
}

class c_GAM_ac2f0 {
public:
    void Clear();                                   // 0x101ac2f0

    unsigned char _00[0x48];
    int m_48, m_4c, m_50, m_54, m_58, m_5c, m_60, m_64, m_68;
    unsigned char _6c[0x48];
    int m_b4;
    int m_b8[0x58];
    int m_218;
    int m_21c[0x58];
    int m_37c;
    int m_380[0x50];
};

// FUNCTION: GAME 0x101ac2f0
void c_GAM_ac2f0::Clear()
{
    m_48 = 0;
    m_4c = 0;
    m_50 = 0;
    m_54 = 0;
    m_58 = 0;
    m_5c = 0;
    m_60 = 0;
    m_64 = 0;
    m_68 = 0;
    m_b4 = 0;
    memset(m_b8, 0, sizeof(m_b8));
    m_218 = 0;
    memset(m_21c, 0, sizeof(m_21c));
    m_37c = 0;
    memset(m_380, 0, sizeof(m_380));
}

struct s_GAM_selfFree {
    void Free(int self);                            // 0x10085f80

    int m_00;
    void *m_04;
};

class c_GAM_anim {
public:
    void Release();                                 // 0x101b04c0

    c_ske_stream *m_00;
    void *m_04;
    unsigned char _08[0x14];
    s_GAM_selfFree *m_1c;
};

// FUNCTION: GAME 0x101b04c0
void c_GAM_anim::Release()
{
    if (m_04) {
        if (m_00) {
            ISKE_Release_c_AnimData(m_00);
            m_00 = NULL;
        }
        if (m_04) {
            HeapFree(g_heap, 0, m_04);
            m_04 = NULL;
        }
    } else {
        m_00 = NULL;
    }
    if (m_1c) {
        m_1c->Free(1);
        m_1c = NULL;
    }
}

struct s_GAM_ctrls {
    int m_00;
    unsigned char _04[0x1dc];
};

int GAM_1010ac60(s_GAM_ctrls *c, int *n);           // 0x1010ac60
void GAM_101b38f0(s_GAM_ctrls *c, int n);           // 0x101b38f0

// FUNCTION: GAME 0x101b41e0
void GAM_OPT_SetControlsStart()
{
    int n = 0x3b;
    s_GAM_ctrls c;
    if (!GAM_1010ac60(&c, &n)) {
        COM_message("GAM_OPT_SetControlsStart() failed 1");
        return;
    }
    GAM_101b38f0(&c, n);
}

class c_GAM_attObj {
public:
    void Detach();                                  // 0x101b4ae0

    void DetachAll();                               // 0x101b4a70

    unsigned char _00[8];
    int m_08;
    void *m_0c;
    s_NOD *m_10;
    unsigned int m_14;
    unsigned char _18[0x500];
    s_NOD *m_518[10];
    void *m_540[10];
    unsigned char _568[0x18];
    c_ISKE *m_580;
};

// FUNCTION: GAME 0x101b4a70
void c_GAM_attObj::DetachAll()
{
    for (unsigned int i = 0; i < m_14; i++) {
        if (m_518[i]) {
            ISKE_RemAttObjExt(m_580, m_518[i], m_540[i]);
            BES_ReleaseNOD(m_518[i]);
            m_518[i] = NULL;
        }
        if (m_540[i]) {
            EQP_Release(m_540[i]);
            m_540[i] = NULL;
        }
    }
    m_14 = 0;
}

// FUNCTION: GAME 0x101b4ae0
void c_GAM_attObj::Detach()
{
    if (m_10 && m_0c) {
        ISKE_RemAttObjExt(m_580, m_10, m_0c);
        BES_ReleaseNOD(m_10);
        EQP_Release(m_0c);
        m_10 = NULL;
        m_0c = NULL;
    }
    m_08 = 0;
}

struct s_GAM_animRef {
    c_ske_stream *m_anim;
    int m_04;
};

// GLOBAL: GAME 0x1080bf58
s_GAM_animRef g_1080bf58[2][32];
// GLOBAL: GAME 0x1080c874
unsigned int g_1080c874[2];

// FUNCTION: GAME 0x101b6730
void GAM_ReleaseAnimRefs()
{
    for (unsigned int j = 0; j < 2; j++)
        for (unsigned int i = 0; i < g_1080c874[j]; i++)
            ISKE_Release_c_AnimData(g_1080bf58[j][i].m_anim);
    memset(g_1080c874, 0, sizeof(g_1080c874));
}

#pragma pack(push, 1)
struct s_GAM_v3m {
    float x, y, z;
};
struct s_GAM_msg42 {
    char m_00;
    int m_01;
    int m_05;
    s_GAM_v3m m_09;
    unsigned char _15[0x2d];
};
struct s_GAM_msgExpl {
    char m_00;
    s_GAM_v3m m_01;
    int m_0d;
    int m_11;
    int m_15;
};
#pragma pack(pop)

void GAM_101614f0(int a, s_GAM_msg42 *m, int b, int c); // 0x101614f0

// FUNCTION: GAME 0x101bd070
void SC_Item_Create(int a, s_GAM_v3m *pos)
{
    s_GAM_msg42 m;
    memset(&m, 0, sizeof(m));
    m.m_01 = a;
    m.m_09 = *pos;
    GAM_101614f0(0, &m, 0, 0);
}

void GAM_10161d70(s_GAM_msgExpl *m);                // 0x10161d70
void GAM_10161b30(int a, s_GAM_v3m *p, int b, int c, int d); // 0x10161b30

// FUNCTION: GAME 0x101bff40
void SC_MP_SRV_DoExplosion(s_GAM_v3m *pos, int a)
{
    s_GAM_msgExpl m;
    if (g_1020da78[0]) {
        m.m_0d = a;
        m.m_01 = *pos;
        m.m_11 = 0;
        m.m_15 = 0;
        GAM_10161d70(&m);
    } else {
        COM_message("SC_MP_SRV_DoExplosion() on client!");
    }
}

struct s_GAM_col70 {
    unsigned char _00[0x70];
    s_NOD *m_70;
};

// FUNCTION: GAME 0x101bdfd0
int SC_NOD_GetCollision2(s_GAM_col70 *p, int clr)
{
    int r;
    if (p->m_70 && p->m_70->m_dobj) {
        c_PHS_do *d = p->m_70->m_dobj;
        unsigned int f = d->m_flags;
        r = f & 0x40;
        if (clr)
            d->m_flags = f & ~0x40;
    } else {
        r = 0;
        COM_message("SC_NOD_GetCollision2failed");
    }
    return r;
}

extern s_NOD *g_1022fc90;
void GAM_101c0070(s_NOD *n, int a, int b, int *out, int c, int d); // 0x101c0070

// FUNCTION: GAME 0x101c0170
void SC_MP_GetRecovers(int a, int b, int *c)
{
    s_NOD *n = g_1022fc90;
    int x;
    memset(&x, 0, 4);
    if (n) {
        GAM_101c0070(n, a, b, &x, *c, x);
        *c = x;
    } else {
        *c = x;
    }
}

class c_GAM_setters {
public:
    void Set0c(int v);                              // 0x10127b90
};

class c_GAM_range2 {
public:
    int InRange();                                  // 0x101281f0
};

class c_GAM_bufs {
public:
    void Free();                                    // 0x10128280
};

// GLOBAL: GAME 0x10777378
c_GAM_bufs *g_10777378;

// FUNCTION: GAME 0x101c04b0
void SC_HUD_TextWriterRelease(int v)
{
    if (g_10777378) {
        ((c_GAM_setters *)g_10777378)->Set0c(v);
        if (((c_GAM_range2 *)g_10777378)->InRange() == 1) {
            c_GAM_bufs *p = g_10777378;
            if (p) {
                p->Free();
                operator delete(p);
            }
            g_10777378 = NULL;
        }
    }
}


struct s_GAM_a4 {
    int m_00;
    int m_04;
    unsigned char _08[0x9c];
};

struct s_GAM_c4 {
    unsigned char _00[0xb4];
    unsigned int m_b4;
    s_GAM_a4 *m_b8;
    unsigned char _bc[8];
};

class c_GAM_c5710 {
public:
    int Has(int id);                                // 0x101c5710

    unsigned char _00[0x110];
    unsigned int m_110;
    s_GAM_c4 *m_114;
};

struct s_GAM_a4list {
    unsigned int m_n;           // +0x00
    s_GAM_a4 *m_e;              // +0x04
};

// FUNCTION: GAME 0x101c5710
int c_GAM_c5710::Has(int id)
{
    unsigned int num = m_110;
    for (unsigned int i = 0; i < num; i++) {
        s_GAM_a4list *l = (s_GAM_a4list *)&m_114[i].m_b4;
        unsigned int cnt = l->m_n;
        for (unsigned int j = 0; j < cnt; j++)
            if (l->m_e[j].m_04 == id)
                return 1;
    }
    return 0;
}

struct s_GAM_xy {
    int x, y;
    void Clear() { x = 0; y = 0; }
};

class c_GAM_c5eb0 {
public:
    void Init();                                    // 0x101c5eb0
    void Func_101c9c50(int a);                      // 0x101c9c50

    unsigned char _00[0x24];
    float m_24;
    int m_28, m_2c, m_30;
    s_GAM_xy m_34;
    unsigned char _3c[4];
    int m_40;
    unsigned char _44[8];
    int m_4c;
    unsigned char _50[0x6c];
    int m_bc, m_c0, m_c4, m_c8, m_cc;
    unsigned char _d0[0x14];
    int m_e4;
    unsigned char _e8[0x10];
    int m_f8, m_fc;
};

// FUNCTION: GAME 0x101c5eb0
void c_GAM_c5eb0::Init()
{
    m_24 = 1.0f;
    m_28 = 0;
    m_2c = 0;
    m_30 = 0;
    memset(&m_34, 0, 8);
    m_40 = 0;
    m_4c = 0;
    m_bc = 0;
    m_c0 = 0;
    m_c4 = 0;
    m_c8 = 0;
    m_cc = 0;
    m_e4 = 0;
    m_f8 = 0;
    m_fc = 0;
    Func_101c9c50(0);
}

class c_GAM_c5f10 {
public:
    void Func_101c5f10(int a, int b, void *c, int d); // 0x101c5f10
};

// GLOBAL: GAME 0x10830024
void *g_10830024[0xa0];

// FUNCTION: GAME 0x101c6940
c_GAM_c5f10 *GAM_101c6940(int a, unsigned int i, int c)
{
    if (i >= 0xa0)
        return NULL;
    if (!g_10830024[i])
        return NULL;
    c_GAM_c5f10 *p = (c_GAM_c5f10 *)HeapAlloc(g_heap, 0, 0x100);
    p->Func_101c5f10(a, 0, g_10830024[i], c);
    return p;
}

struct s_GAM_mag {
    unsigned char _00[0x10];
    short m_10;
    unsigned char _12[0xb2];
};

struct s_GAM_weapDefM {
    unsigned char _00[0x74];
    int m_74;
    unsigned char _78[0x98];
    unsigned int m_110;
    s_GAM_mag *m_114;
};

class c_GAM_weapM {
public:
    short GetCurBatchMagazineId();                  // 0x101c9eb0

    s_GAM_weapDefM *m_def;
    unsigned char _04[0x28];
    unsigned int m_2c;
};

// FUNCTION: GAME 0x101c9eb0
short c_GAM_weapM::GetCurBatchMagazineId()
{
    s_GAM_weapDefM *d = m_def;
    if (d->m_74)
        return 0;
    if (m_2c >= d->m_110) {
        LG(2, "c_weap::GetCurBatchMagazineId error");
        return 0;
    }
    return d->m_114[m_2c].m_10;
}

// GLOBAL: GAME 0x1082df44
char g_1082df44[32];

// FUNCTION: GAME 0x101d0dc0
void GAM_101d0dc0()
{
    memset(g_1082df44, 0, sizeof(g_1082df44));
    g_1082df44[1] = 1;
    g_1082df44[2] = 1;
    g_1082df44[4] = 1;
    g_1082df44[7] = 1;
    g_1082df44[8] = 1;
    g_1082df44[9] = 1;
    g_1082df44[10] = 1;
    g_1082df44[12] = 1;
    g_1082df44[14] = 1;
    g_1082df44[15] = 1;
    g_1082df44[16] = 1;
    g_1082df44[0x1d] = 1;
    g_1082df44[0x1e] = 1;
}

void GAM_100cc760(int a, int b, void *c);           // 0x100cc760

class c_GAM_d1d30 {
public:
    void Destroy();                                 // 0x101d1d30

    unsigned char _00[0x48];
    void *m_48;
    s_NOD *m_4c[2];
};

// FUNCTION: GAME 0x101d1d30
void c_GAM_d1d30::Destroy()
{
    if (m_48) {
        GAM_100cc760(0, 0, m_48);
        m_48 = NULL;
    }
    for (int i = 0; i < 2; i++) {
        if (m_4c[i]) {
            BES_ReleaseNOD(m_4c[i]);
            m_4c[i] = NULL;
        }
    }
    if (this)
        HeapFree(g_heap, 0, this);
}

// FUNCTION: GAME 0x10126880
int GAM_GetOrder10(int *out, unsigned int *n)
{
    if (!out) {
        *n = 10;
        return 0;
    }
    if (*n < 10)
        return 0;
    out[0] = 0;
    out[1] = 1;
    out[2] = 2;
    out[3] = 3;
    out[4] = 4;
    out[5] = 9;
    out[6] = 6;
    out[7] = 7;
    out[8] = 5;
    out[9] = 8;
    *n = 10;
    return 1;
}

class c_GAM_viewCfg {
public:
    c_GAM_viewCfg();                                // 0x10128210

    int m_00;
    float m_04, m_08, m_0c;
    int m_10, m_14, m_18;
    int m_1c;
    float m_20, m_24;
    int m_28;
    float m_2c;
    int m_30;
    float m_34;
    int m_38;
    float m_3c;
    int m_40, m_44, m_48;
    int m_4c, m_50;
};

// FUNCTION: GAME 0x10128210
c_GAM_viewCfg::c_GAM_viewCfg()
{
    m_00 = 0;
    m_04 = 1.0f;
    m_08 = 2.0f;
    m_0c = 3.0f;
    m_10 = 0;
    m_14 = 0;
    m_18 = 0;
    m_20 = 800.0f;
    m_24 = 600.0f;
    m_28 = 0;
    m_2c = 1.0f;
    m_30 = 0;
    m_34 = 1.0f;
    m_38 = 0x1e;
    m_3c = 1.0f;
    m_1c = -1;
    m_40 = 0;
    m_44 = 0;
    m_48 = 0;
    m_4c = 1;
    m_50 = 1;
}

class c_GAM_cursor {
public:
    unsigned int Get04();                           // 0x10102d30
};

// GLOBAL: GAME 0x10777f80
c_GAM_cursor *g_10777f80;

class c_GAM_d28b {
public:
    int Func_10135bc0(unsigned int i);              // 0x10135bc0
    void Func_10135c40(int a, int b);               // 0x10135c40

    int m_00;
    unsigned char _04[0x238];
    float m_23c;
    float m_240;
    int m_244;
    unsigned char _248[4];
    int m_24c;
    int m_250;
};

// FUNCTION: GAME 0x10135bc0
int c_GAM_d28b::Func_10135bc0(unsigned int i)
{
    if (i >= g_10777f80->Get04())
        return 0;
    if (!m_244) {
        if (m_00 == 1) {
            m_24c = 0;
            m_250 = i;
            m_23c = 4.0f;
            m_240 = 0.1f;
            m_244 = 1;
        } else {
            COM_message("s_GAM_Status::LoadNextMap in single");
        }
    }
    return 1;
}

// FUNCTION: GAME 0x10135c40
void c_GAM_d28b::Func_10135c40(int a, int b)
{
    if (!m_244) {
        if (m_00 == 1) {
            m_24c = a;
            m_250 = b;
            if (a) {
                m_23c = 6.0f;
                m_240 = 2.0f;
            } else {
                m_23c = 4.0f;
                m_240 = 0.1f;
            }
            m_244 = 1;
        } else {
            COM_message("s_GAM_Status::LoadNextMap in single");
        }
    }
}

class c_GAM_heapBuf {
public:
    void Free();                                    // 0x10102610
};

class c_GAM_36420 {
public:
    void Destroy();                                 // 0x10136420

    unsigned char _00[0x40];
    void *m_40;
    void *m_44;
    void *m_48;
    unsigned char _4c[0x20c];
    c_GAM_heapBuf *m_258;
};

// FUNCTION: GAME 0x10136420
void c_GAM_36420::Destroy()
{
    if (m_44) {
        HeapFree(g_heap, 0, m_44);
        m_44 = NULL;
    }
    if (m_48) {
        HeapFree(g_heap, 0, m_48);
        m_48 = NULL;
    }
    if (m_40) {
        HeapFree(g_heap, 0, m_40);
        m_40 = NULL;
    }
    c_GAM_heapBuf *p = m_258;
    if (p) {
        p->Free();
        operator delete(p);
        m_258 = NULL;
    }
}

// FUNCTION: GAME 0x10148be0
void GAM_TreeCollect(s_GAM_tree *t, char c, s_GAM_tree **out, unsigned int *n, unsigned int max)
{
    if (t->m_7c == 0x105 && t->m_80 && *(char *)t->m_80 == c && *n < max) {
        out[*n] = t;
        (*n)++;
    }
    for (unsigned int i = 0; i < t->m_count; i++) {
        if (t->m_child[i]->m_58 & 8)
            GAM_TreeCollect(t->m_child[i], c, out, n, max);
    }
}

struct s_GAM_mpInfo {
    int m[0x65];
};

extern int *g_107c0fa0;

class c_GAM_3d530 {
public:
    int GetInfo(s_GAM_mpInfo *out);                 // 0x1013d530

    int m_00;
    unsigned char _04[0x18];
    s_GAM_mpInfo m_1c;
    unsigned char _1b0[0x74];
    int m_224;
};

// FUNCTION: GAME 0x1013d530
int c_GAM_3d530::GetInfo(s_GAM_mpInfo *out)
{
    if (out)
        memset(out, 0, sizeof(*out));
    if (m_224)
        return 0;
    switch (m_00) {
    case 1:
    case 3:
        break;
    case 2:
        if (!g_107c0fa0)
            return 0;
        if (*g_107c0fa0)
            break;
        return 0;
    default:
        return 0;
    }
    if (out)
        *out = m_1c;
    return 1;
}

struct s_GAM_e1c {
    void *m_00;
    void *m_04;
    unsigned char _08[0x14];
};

class c_GAM_a840 {
public:
    void Clear();                                   // 0x1014a840

    unsigned int m_00;
    unsigned char _04[4];
    s_GAM_e1c m_e[1];
};

// FUNCTION: GAME 0x1014a840
void c_GAM_a840::Clear()
{
    for (unsigned int i = 0; i < m_00; i++) {
        if (m_e[i].m_04) {
            HeapFree(g_heap, 0, m_e[i].m_04);
            m_e[i].m_04 = NULL;
        }
        if (m_e[i].m_00) {
            HeapFree(g_heap, 0, m_e[i].m_00);
            m_e[i].m_00 = NULL;
        }
    }
    m_00 = 0;
}

void GAM_101ce9c0(float *pos, int id, float a, float b, int c, int d); // 0x101ce9c0

// FUNCTION: GAME 0x10161b90
void GAM_10161b90(s_GAM_msgExpl *m)
{
    switch (m->m_0d) {
    case 1:
        GAM_101ce9c0(&m->m_01.x, 0xc7, 7.0f, 150.0f, m->m_11, m->m_15);
        break;
    case 2:
        GAM_101ce9c0(&m->m_01.x, 0xc7, 6.0f, 200.0f, m->m_11, m->m_15);
        break;
    case 3:
        GAM_101ce9c0(&m->m_01.x, 0xc6, 10.0f, 1000.0f, m->m_11, m->m_15);
        break;
    }
}

struct s_GAM_mpPl {
    unsigned char _00[0x10];
    int m_10;
    int m_14;
};

// GLOBAL: GAME 0x107ae9c8
s_GAM_mpPl *g_107ae9c8[64];

// FUNCTION: GAME 0x10164aa0
int GAM_PickSide(s_GAM_mpPl *self)
{
    unsigned int cnt[2];
    memset(cnt, 0, sizeof(cnt));
    for (unsigned int i = 0; i < 64; i++) {
        s_GAM_mpPl *p = g_107ae9c8[i];
        if (p && p != self)
            cnt[p->m_14]++;
    }
    if (cnt[1] == cnt[0])
        return rand() % 2;
    return cnt[1] < cnt[0];
}

class c_GAM_netConn {
public:
    void Destroy();                                 // 0x1016de20
    unsigned int Send(void *data, unsigned long len, unsigned char flags, int d); // 0x1016dfc0
    unsigned int Func_1016de90(void *data, unsigned long len, unsigned char flags, int d); // 0x1016de90
    int GetInfo(int *out);                          // 0x1016e120

    int m_00;
    void *m_04;
    void *m_08;
    int m_0c;
    void *m_10;
    unsigned char _14[8];
    void *m_1c;
    unsigned char _20[0x40c];
    void *m_42c;
    unsigned char _430[0x1c];
    void *m_44c;
    unsigned char _450[0x2c];
    int m_47c;
};

// FUNCTION: GAME 0x1016de20
void c_GAM_netConn::Destroy()
{
    if (m_10) {
        HeapFree(g_heap, 0, m_10);
        m_10 = NULL;
    }
    if (m_1c) {
        HeapFree(g_heap, 0, m_1c);
        m_1c = NULL;
    }
    if (m_42c) {
        HeapFree(g_heap, 0, m_42c);
        m_42c = NULL;
    }
    if (m_44c) {
        HeapFree(g_heap, 0, m_44c);
        m_44c = NULL;
    }
}

// FUNCTION: GAME 0x1016dfc0
unsigned int c_GAM_netConn::Send(void *data, unsigned long len, unsigned char flags, int d)
{
    if (!m_0c) {
        unsigned long f = 0;
        if (flags & 2)
            f = 1;
        if (flags & 4)
            f |= 2;
        if (flags & 8)
            f |= 4;
        if (m_00)
            return NET_SendMessage(m_04, m_08, f, data, len);
        return NET_SendMessageToServer(m_04, m_08, f, data, len);
    }
    Func_1016de90(data, len, flags, d);
    return 0;
}

struct s_GAM_connInfo {
    int m_00, m_04, m_08, m_0c, m_10, m_14;
    unsigned char _18[8];
};

// FUNCTION: GAME 0x1016e120
int c_GAM_netConn::GetInfo(int *out)
{
    s_GAM_connInfo ci;
    unsigned int r = NET_GetConnectionInfo(m_04, m_08, (s_NetConnectionInfo *)&ci);
    if (r == 0 || r == 0x10b || r == 0xa) {
        out[2] = ci.m_0c;
        out[4] = ci.m_10;
        out[0] = ci.m_08 + ci.m_00;
        out[1] = ci.m_00;
        out[6] = ci.m_14;
        return m_47c;
    }
    return 0;
}

class c_GAM_33580 {
public:
    void Func_10033580();                           // 0x10033580
};

class c_GAM_ad280 {
public:
    void Release();                                 // 0x101ad280

    unsigned char _00[0x54];
    int m_54;
    int m_58;
    int m_5c;
    float m_60;
    unsigned char _64[0x470];
    c_ske_stream *m_4d4;
    unsigned char _4d8[4];
    s_NOD *m_4dc;
    void *m_4e0;
    c_GAM_33580 *m_4e4;
};

// FUNCTION: GAME 0x101ad280
void c_GAM_ad280::Release()
{
    if (m_4d4) {
        ISKE_Release_c_AnimData(m_4d4);
        m_4d4 = NULL;
    }
    if (m_4dc) {
        BES_ReleaseNOD(m_4dc);
        m_4dc = NULL;
    }
    if (m_4e0) {
        EQP_Release(m_4e0);
        m_4e0 = NULL;
    }
    c_GAM_33580 *p = m_4e4;
    if (p) {
        p->Func_10033580();
        operator delete(p);
        m_4e4 = NULL;
    }
    m_58 = 0;
}

struct s_GAM_lig88 {
    int m[9];
    int m_fog[13];
};

class c_GAM_ligBlend {
public:
    void Set(const s_GAM_lig88 *l, float t);        // 0x100dc5d0
};

// GLOBAL: GAME 0x10718a60
c_GAM_ligBlend g_10718a60;

void GAM_10059880(void *f, int a, s_GAM_lig88 *l);  // 0x10059880

// FUNCTION: GAME 0x101b9d40
void SC_SwitchSceneSCS(char *name, float t)
{
    s_GAM_lig88 l;
    if (!BF_FileExist(name)) {
        COM_message("SC_SwitchSceneSCS() '%s' not found", name);
        return;
    }
    void *f = BF_FileOpen(name, 0);
    GAM_10059880(f, 0, &l);
    BF_FileClose(f);
    g_10718a60.Set(&l, t);
}

class c_GAM_manm {
public:
    int Func_10033970(int idx, int d, c_Matrix *m, int n); // 0x10033970
    int Find(char *name);                           // 0x100338e0
};

struct s_GAM_manmTgt {
    int m_00;
    c_POS *m_04;
};

// FUNCTION: GAME 0x101be8d0
void SC_MANM_Set(c_GAM_manm *m, int idx, s_GAM_manmTgt *t, int d)
{
    float mat[16];
    if (!m) {
        COM_message("SC_MANM_Set() failed: manm_id==NULL");
        return;
    }
    if (m->Func_10033970(idx, d, (c_Matrix *)mat, 7))
        BES_POS_FillMoveFromMatrix(t->m_04, (c_Matrix *)mat);
    else
        COM_message("SC_MANM_Set() failed, manm_index: %d", idx);
}

// GLOBAL: GAME 0x10777f08
unsigned int g_10777f08;
// GLOBAL: GAME 0x10777f0c
unsigned int g_10777f0c;
// GLOBAL: GAME 0x10777f10
unsigned int g_10777f10;
// GLOBAL: GAME 0x10777f14
unsigned int g_10777f14;

// FUNCTION: GAME 0x101bfff0
void SC_MP_SRV_GetAtgSettings(float *out)
{
    out[0] = (float)g_10777f08 * 60.0f;
    out[1] = (float)g_10777f10;
    out[2] = (float)g_10777f0c * 60.0f;
    out[3] = (float)g_10777f14;
}

class c_GAM_24590;
void GAM_Delete24590(c_GAM_24590 *p);               // 0x10032ba0
c_GAM_24590 *GAM_10031f40(char *name);              // 0x10031f40

struct s_GAM_curveSnd {
    int m_ref;
    c_GAM_24590 *m_04;
    int m_08, m_0c, m_10, m_14, m_18;
    unsigned char _1c[0xc];

    void Release()
    {
        if (--m_ref == 0) {
            if (m_04) {
                GAM_Delete24590(m_04);
                m_04 = NULL;
            }
            if (this)
                HeapFree(g_heap, 0, this);
        }
    }
};

// GLOBAL: GAME 0x10826d78
unsigned int g_10826d78;
// GLOBAL: GAME 0x108125f8
s_GAM_curveSnd *g_108125f8[0x20];

// FUNCTION: GAME 0x101c24a0
void GAM_CurveSnd_Create(char *name, int b, int c, int d)
{
    if (g_10826d78 == 0x20) {
        COM_message("GAM_CurveSnd_Create() failed");
        return;
    }
    s_GAM_curveSnd *p = (s_GAM_curveSnd *)HeapAlloc(g_heap, 0, 0x28);
    p->m_04 = GAM_10031f40(name);
    if (p->m_04) {
        p->m_08 = b;
        p->m_0c = c;
        p->m_10 = d;
        p->m_14 = 0;
        p->m_18 = 0;
        p->m_ref = 1;
        g_108125f8[g_10826d78++] = p;
    }
}

// FUNCTION: GAME 0x101c2690
void GAM_CurveSnds_Release()
{
    for (unsigned int i = 0; i < g_10826d78; i++)
        g_108125f8[i]->Release();
    g_10826d78 = 0;
}

// FUNCTION: GAME 0x101c2700
void GAM_CurveSnds_Fce(s_GAM_curveSnd *p, int op)
{
    switch (op) {
    case 1:
        p->m_ref++;
        break;
    case 2:
        p->m_14 = 0;
        p->Release();
        break;
    default:
        COM_message("GAM_CurveSnds_Fce() undefined type: %d", op);
        break;
    }
}

struct s_GAM_track {
    void Release()
    {
        if (m_04) {
            HeapFree(g_heap, 0, m_04);
            m_04 = NULL;
        }
    }

    unsigned int m_00;
    void *m_04;
    int m_08;
    int m_0c;
};

// GLOBAL: GAME 0x1082baa4
unsigned int g_1082baa4;
// GLOBAL: GAME 0x1083001c
int g_1083001c;
// GLOBAL: GAME 0x1082f954
int g_1082f954;
// GLOBAL: GAME 0x1082f9dc
s_GAM_track *g_1082f9dc[0x20];

// FUNCTION: GAME 0x101cdbc0
void GAM_Tracks_Release()
{
    for (unsigned int i = 0; i < g_1082baa4; i++) {
        if (g_1082f9dc[i]) {
            s_GAM_track *p = g_1082f9dc[i];
            p->Release();
            if (p)
                HeapFree(g_heap, 0, p);
            g_1082f9dc[i] = NULL;
        }
    }
    g_1082baa4 = 0;
    g_1083001c = 0;
    g_1082f954 = 0;
}

// FUNCTION: GAME 0x101cddc0
void GAM_Tracks_Load(char *buf, unsigned long &pos)
{
    GAM_Tracks_Release();
    GAM_SAV_Get(&g_1082baa4, buf, pos, 4);
    GAM_SAV_Get(&g_1083001c, buf, pos, 4);
    GAM_SAV_Get(&g_1082f954, buf, pos, 4);
    for (unsigned int i = 0; i < g_1082baa4; i++) {
        s_GAM_track *p = (s_GAM_track *)HeapAlloc(g_heap, 0, 0x10);
        g_1082f9dc[i] = p;
        GAM_SAV_Get(&p->m_00, buf, pos, 4);
        GAM_SAV_Get(&p->m_08, buf, pos, 4);
        GAM_SAV_Get(&p->m_0c, buf, pos, 4);
        unsigned int n = p->m_00 * 60;
        p->m_04 = HeapAlloc(g_heap, 0, n);
        GAM_SAV_Get(p->m_04, buf, pos, n);
    }
}

// FUNCTION: GAME 0x101cdd40
void GAM_Tracks_Extend()
{
    GAM_SAV_Extend(&g_1082baa4, 4);
    GAM_SAV_Extend(&g_1083001c, 4);
    GAM_SAV_Extend(&g_1082f954, 4);
    for (unsigned int i = 0; i < g_1082baa4; i++) {
        s_GAM_track *p = g_1082f9dc[i];
        GAM_SAV_Extend(p, 4);
        GAM_SAV_Extend(&p->m_08, 4);
        GAM_SAV_Extend(&p->m_0c, 4);
        GAM_SAV_Extend(p->m_04, p->m_00 * 60);
    }
}

struct s_GAM_ntree {
    int m_00;
    c_POS *m_04;
    char m_name[0x60];
    unsigned int m_count;           // +0x68
    s_GAM_ntree **m_child;          // +0x6c
};

// FUNCTION: GAME 0x101ce300
void GAM_WEAP_BES_AddFlash(s_GAM_ntree *t, s_GAM_ntree **out, unsigned int *n)
{
    if (COM_TXT_strings_same_len(t->m_name, "flash", 5)) {
        if (*n < 3) {
            out[*n] = t;
            (*n)++;
        } else {
            LG(2, "GAM_WEAP_BES_AddFlash: max flash count reached");
        }
    }
    for (unsigned int i = 0; i < t->m_count; i++)
        GAM_WEAP_BES_AddFlash(t->m_child[i], out, n);
}

struct s_GAM_scrObj {
    unsigned char _00[0x170];
    int m_170;
    int m_174;
};

// FUNCTION: GAME 0x101cf270
void GAM_DeleteScripts()
{
    for (s_GAM_scrObj **p = (s_GAM_scrObj **)g_10830024; p < (s_GAM_scrObj **)g_10830024 + 0xa0; p++) {
        if (*p) {
            if ((*p)->m_170) {
                SCR_DeleteScript((*p)->m_170);
                SCR_MakeException(0, 0x10001, (*p)->m_170, 0);
                (*p)->m_170 = 0;
            }
            if ((*p)->m_174) {
                SCR_DeleteScript((*p)->m_174);
                (*p)->m_174 = 0;
            }
        }
    }
}

struct s_GAM_blk14 {
    int m[5];
};

struct s_GAM_sndObj24 {
    unsigned char _00[0x24];
    s_GAM_blk14 *m_24;
};

// FUNCTION: GAME 0x101d1d90
void GAM_Tree101d1d90(s_GAM_tree *t, s_GAM_blk14 *b)
{
    if (t->m_7c == 1) {
        s_GAM_sndObj24 *o = (s_GAM_sndObj24 *)t->m_80;
        if (o) {
            if (!o->m_24)
                o->m_24 = (s_GAM_blk14 *)HeapAlloc(g_heap, 0, 0x14);
            *o->m_24 = *b;
        }
    }
    for (unsigned int i = 0; i < t->m_count; i++)
        GAM_Tree101d1d90(t->m_child[i], b);
}

// FUNCTION: GAME 0x101d29b0
void GAM_TreeCollectName(s_GAM_tree *t, s_GAM_tree **out, unsigned int *n, unsigned int max, char *name, unsigned long len)
{
    if (0x101 == t->m_7c) {
        if (*n < max) {
            if (COM_TXT_strings_same_len(name, (char *)t + 8, len)) {
                out[*n] = t;
                (*n)++;
            }
        }
    }
    for (int i = 0; i < t->m_count; i++) {
        if (t->m_child[i]->m_58 & 8)
            GAM_TreeCollectName(t->m_child[i], out, n, max, name, len);
    }
}

HKEY GAM_RegCreate(const char *key);                // 0x100238e0
int GAM_RegSetDword(HKEY k, const char *name, DWORD v); // 0x10023820
LONG GAM_RegClose(HKEY h);                          // 0x10023940

class c_GAM_pgst {
public:
    void Load();                                    // 0x101d22a0
    void Save();                                    // 0x101d38c0

    unsigned char _00[0x4d1c];
    DWORD m_4d1c;
    DWORD m_4d20;
};

// FUNCTION: GAME 0x101d38c0
void c_GAM_pgst::Save()
{
    char key[0x104];
    sprintf(key, "%s", LOG_GetRegistryRoot());
    HKEY h = GAM_RegCreate(key);
    if (h) {
        GAM_RegSetDword(h, "Pgst", m_4d1c);
        GAM_RegSetDword(h, "Pgsti", m_4d20);
        GAM_RegClose(h);
    }
}

// GLOBAL: GAME 0x107965d8
int g_107965d8;
// GLOBAL: GAME 0x10797df0
c_GAM_14afa0 g_10797df0[2][40];

int GAM_101c2b20(char *name, int a);                // 0x101c2b20
extern c_GAM_797de0 g_10797de0;

// FUNCTION: GAME 0x1013cc90
void GAM_MP_LoadIni()
{
    g_107965d8 = 0;
    for (unsigned int j = 0; j < 2; j++) {
        for (unsigned int i = 0; i < 40; i++) {
            int k;
            for (k = 0; k < 20; k++)
                g_10797df0[j][i].m_14[k] = g_10797df0[j][i].m_88 * g_10797df0[j][i].m_8c;
            for (k = 0; k < 9; k++)
                g_10797df0[j][i].m_64[k] = g_10797df0[j][i].m_88 * g_10797df0[j][i].m_8c;
            g_10797df0[j][i].m_90 = 0;
        }
    }
    GAM_101c2b20("ini\\mp.txt", 0);
    if (!GAM_101c2b20("ini\\mpfa.txt", 1))
        GAM_101c2b20("ini\\mp.txt", 1);
    g_10797de0.m_00 = 0.0f;
}

class c_GAM_vote {
public:
    void Func_1013fd30(int a, int b, int yes);      // 0x1013fd30

    unsigned char _00[8];
    int m_08;
    int *m_0c;
    unsigned char _10[0x10];
    int m_20;
    int m_24;
    int m_28;
};

// FUNCTION: GAME 0x1013fd30
void c_GAM_vote::Func_1013fd30(int a, int b, int yes)
{
    int id = m_0c ? *m_0c : 0;
    if (m_08 == a && id == b) {
        if (yes)
            m_20++;
        else
            m_24++;
        m_28 = 0;
        for (s_GAM_mpPl **p = g_107ae9c8; p < g_107ae9c8 + 64; p++)
            if (*p && (*p)->m_10 != 2)
                m_28++;
        unsigned char m[4];
        m[0] = 0x5e;
        m[1] = (unsigned char)m_20;
        m[2] = (unsigned char)m_24;
        m[3] = (unsigned char)m_28;
        GAM_1014b800(2, m, 4, 1, 0);
    }
}

// GLOBAL: GAME 0x107c0220
int g_107c0220;
// GLOBAL: GAME 0x107bf204
int g_107bf204;
extern int g_1020da7c;

// FUNCTION: GAME 0x1014be90
BOOL CALLBACK GAM_BanDlgProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        if (g_1020da7c == 2)
            EnableWindow(GetDlgItem(hwnd, 0x405), FALSE);
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x402: {
            HWND item = GetDlgItem(hwnd, 0x402);
            int r = SendMessageA(item, LB_GETCURSEL, 0, 0);
            if (r != -1)
                g_107bf204 = r;
            break;
        }
        case 0x405:
            g_107c0220 = 1;
            break;
        }
        break;
    }
    return 0;
}

struct s_GAM_ban20 {
    void Load(FILE *f);                             // 0x101411e0
    void Save(FILE *f);                             // 0x101412c0
    unsigned char _00[0x20];
};

class c_GAM_banList {
public:
    void Load();                                    // 0x10141380
    void Save();                                    // 0x101414d0
    void Clear(int save);                           // 0x10141420

    float m_00;
    unsigned int m_04;
    s_GAM_ban20 *m_08;
};

// FUNCTION: GAME 0x10141380
void c_GAM_banList::Load()
{
    FILE *f = fopen("cfg\\ban2.dat", "rb");
    if (f) {
        fread(&m_04, 1, 4, f);
        if (m_04) {
            m_08 = (s_GAM_ban20 *)HeapAlloc(g_heap, 0, m_04 << 5);
            for (unsigned int i = 0; i < m_04; i++)
                m_08[i].Load(f);
        }
        fclose(f);
    }
    m_00 = 120.0f;
}

struct s_GNET_scrMsg {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
};

#undef SendMessage
extern int g_107bddf4;

class c_GNET_script {
public:
    void RestartMap();                              // 0x1014f150
    void RenderHud();                               // 0x1014f2c0
    void SendMessage(int a, int b);                 // 0x1014f350
    void RulesChanged(int rule, int v);
    void LevelPreInit();
    void DoTick(float a);

    int m_00;
};

// FUNCTION: GAME 0x1014f150
void c_GNET_script::RestartMap()
{
    if (m_00) {
        s_GNET_scrMsg m;
        m.m_00 = 0xa;
        m.m_10 = 0;
        COM_EXCP_SetProc(0, 0x63d6ca);
        COM_EXCP_SetProc(7, 0x63d6ca);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6cb);
        COM_EXCP_SetProc(7, 0x63d6cb);
        if (!r)
            COM_message("c_GNET_script::RestartMap : %s", SCR_GetExecError(m_00));
    }
}

// FUNCTION: GAME 0x1014f2c0
void c_GNET_script::RenderHud()
{
    if (m_00) {
        s_GNET_scrMsg m;
        m.m_00 = 2;
        m.m_10 = 0;
        m.m_04 = g_107bddf4;
        COM_EXCP_SetProc(0, 0x63d6d2);
        COM_EXCP_SetProc(7, 0x63d6d2);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6d3);
        COM_EXCP_SetProc(7, 0x63d6d3);
        if (!r)
            COM_message("c_GNET_script::RenderHud : %s", SCR_GetExecError(m_00));
    }
}

// FUNCTION: GAME 0x1014f350
void c_GNET_script::SendMessage(int a, int b)
{
    if (m_00) {
        s_GNET_scrMsg m;
        m.m_00 = 8;
        m.m_10 = 0;
        m.m_04 = a;
        m.m_08 = b;
        COM_EXCP_SetProc(0, 0x63d6d6);
        COM_EXCP_SetProc(7, 0x63d6d6);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6d7);
        COM_EXCP_SetProc(7, 0x63d6d7);
        if (!r)
            COM_message("c_GNET_script::SendMessage : %s", SCR_GetExecError(m_00));
    }
}

struct s_GAM_ptrPair {
    void *m_a;
    void *m_b;
};

class c_GAM_2d8c {
public:
    void FreePairs();                               // 0x10151930

    unsigned char _00[0x2d8c];
    unsigned int m_2d8c;
    s_GAM_ptrPair *m_2d90;
};

// FUNCTION: GAME 0x10151930
void c_GAM_2d8c::FreePairs()
{
    if (m_2d8c) {
        for (unsigned int i = 0; i < m_2d8c; i++) {
            if (m_2d90[i].m_a) {
                HeapFree(g_heap, 0, m_2d90[i].m_a);
                m_2d90[i].m_a = NULL;
            }
            if (m_2d90[i].m_b) {
                HeapFree(g_heap, 0, m_2d90[i].m_b);
                m_2d90[i].m_b = NULL;
            }
        }
        if (m_2d90) {
            HeapFree(g_heap, 0, m_2d90);
            m_2d90 = NULL;
        }
        m_2d8c = 0;
    }
}

struct s_NSP_ServerInit {
    int m_00, m_04, m_08;
    void *m_0c;
    int m_10, m_14, m_18, m_1c, m_20, m_24, m_28;
};

// GLOBAL: GAME 0x10777f44
int g_10777f44;
void GAM_10162d00();                                // 0x10162d00

// FUNCTION: GAME 0x1014d7b0
void GAM_NSP_ServerInit(int a)
{
    s_NSP_ServerInit si;
    GAM_ZeroMem(&si, sizeof(si));
    si.m_10 = a;
    si.m_00 = 2;
    si.m_04 = 0x7d;
    si.m_08 = 0x2b11;
    si.m_18 = 0x14d;
    si.m_0c = GAM_10162d00;
    si.m_28 = 1;
    switch (g_10777f44) {
    case 2:
        si.m_20 = 3;
        break;
    default:
        COM_message("VoiceQuality error");
    case 1:
        si.m_20 = 2;
        break;
    }
    si.m_24 = 100;
    NSP_Server_Init(&si);
}

struct s_GAM_msgStr;
extern s_GAM_msgStr g_107c104c;
void GAM_1014b160(void *buf, unsigned int *pos, void *v, int bits); // 0x1014b160
int GAM_StrLen(const char *s);                      // 0x10023340

// FUNCTION: GAME 0x10169d70
void GAM_10169d70(int a, char *s)
{
    *(char *)&g_107c104c = 0x5d;
    int v;
    unsigned int pos = 8;
    v = a;
    GAM_1014b160(&g_107c104c, &pos, &v, 13);
    int w = GAM_StrLen(s);
    for (unsigned int i = 0; i < (w + 1); i++)
        GAM_1014b160(&g_107c104c, &pos, i + s, 7);
    GAM_1014b800(2, &g_107c104c, (pos & 7) ? (pos >> 3) + 1 : pos >> 3, 2, 0);
}

struct s_GAM_qItem {
    s_GAM_qItem *m_next;
    float m_04;
    int m_08;
    int m_0c;
    unsigned int m_10;
    unsigned char m_data[1];
};

class c_GAM_queue {
public:
    int Pop(void *out, unsigned int *len, int *a, int *b); // 0x1016a120

    s_GAM_qItem *m_00;
    s_GAM_qItem *m_04;
    float m_08;
};

// FUNCTION: GAME 0x1016a120
int c_GAM_queue::Pop(void *out, unsigned int *len, int *a, int *b)
{
    if (m_00 && m_00->m_04 <= m_08) {
        *len = m_00->m_10;
        if (m_00->m_10 <= *len) {
        memcpy(out, m_00->m_data, m_00->m_10);
        *a = m_00->m_08;
        *b = m_00->m_0c;
        s_GAM_qItem *n = m_00->m_next;
        if (m_00) {
            HeapFree(g_heap, 0, m_00);
            m_00 = NULL;
        }
        m_00 = n;
        if (!m_00)
            m_04 = 0;
        return 1;
        }
        return 2;
    }
    return 0;
}

struct s_GAM_item14 {
    int m_00;
    unsigned char _04[0x10];
};

class c_GAM_ae320 {
public:
    int Func_10147e00(s_GAM_item14 *e);             // 0x10147e00
};

// GLOBAL: GAME 0x107ae320
c_GAM_ae320 g_107ae320;

class c_GAM_items14 {
public:
    void Add(int v);                                // 0x1016a5f0

    unsigned char _00[0x68];
    unsigned int m_68;
    unsigned int m_6c;
    s_GAM_item14 *m_70;
};

// FUNCTION: GAME 0x1016a5f0
void c_GAM_items14::Add(int v)
{
    if (m_68 == m_6c) {
        m_6c += 2000;
        s_GAM_item14 *p = (s_GAM_item14 *)HeapAlloc(g_heap, 0, m_6c * sizeof(s_GAM_item14));
        if (m_70) {
            memcpy(p, m_70, m_68 * sizeof(s_GAM_item14));
            if (m_70) {
                HeapFree(g_heap, 0, m_70);
                m_70 = NULL;
            }
        }
        m_70 = p;
    }
    s_GAM_item14 *e = &m_70[m_68];
    if (g_107ae320.Func_10147e00(e)) {
        e->m_00 = v;
        m_68++;
    }
}

// FUNCTION: GAME 0x101b6790
void GAM_SetBesFromAnm(s_GAM_ntree *t, c_GAM_manm *m, int d)
{
    float mat[16];
    int idx = m->Find(t->m_name);
    if (idx != -1) {
        if (m->Func_10033970(idx, d, (c_Matrix *)mat, 7))
            BES_POS_FillMoveFromMatrix(t->m_04, (c_Matrix *)mat);
        else
            COM_message("GAM_SetBesFromAnm() failed, : %s [%d]", t->m_name, idx);
    }
    for (unsigned int i = 0; i < t->m_count; i++)
        GAM_SetBesFromAnm(t->m_child[i], m, d);
}

struct s_GAM_pickItem;
s_GAM_pickItem *GAM_100cd590(int id);               // 0x100cd590

struct s_SAV_101d46d0 {
    unsigned long m_00;
    unsigned long m_04;
    unsigned long m_08;
    float m_0c[3];
    s_GAM_pickItem *m_18;
    unsigned long m_1c;
    unsigned long m_20;
    void Get(char *buf, unsigned long &pos);
};

// FUNCTION: GAME 0x101d46d0
void s_SAV_101d46d0::Get(char *buf, unsigned long &pos)
{
    unsigned long ver;
    int id;
    GAM_SAV_Get(&ver, buf, pos, 4);
    GAM_SAV_Get(&m_00, buf, pos, 4);
    GAM_SAV_Get(&m_04, buf, pos, 4);
    GAM_SAV_Get(&m_08, buf, pos, 4);
    GAM_SAV_Get(m_0c, buf, pos, 12);
    GAM_SAV_Get(&m_1c, buf, pos, 4);
    GAM_SAV_Get(&m_20, buf, pos, 4);
    GAM_SAV_Get(&id, buf, pos, 4);
    if (id == -1)
        m_18 = NULL;
    else
        m_18 = GAM_100cd590(id);
}

struct s_GAM_line14 {
    int m_00;
    int m_04;
    int m_08;
    float m_0c;
    int m_10;
};

// GLOBAL: GAME 0x10777468
unsigned int g_10777468;
// GLOBAL: GAME 0x10723428
s_GAM_line14 g_10723428[1000];

// FUNCTION: GAME 0x101229d0
int GAM_AddLine(int a, int b, int c, int d, int col)
{
    unsigned int n = g_10777468;
    if (n + 2 < 1000) {
        g_10723428[n].m_00 = a;
        g_10723428[n].m_04 = b;
        g_10723428[n].m_08 = 0;
        g_10723428[n].m_0c = 1.0f;
        g_10723428[n].m_10 = col;
        n++;
        g_10723428[n].m_00 = c;
        g_10723428[n].m_04 = d;
        g_10723428[n].m_08 = 0;
        g_10723428[n].m_0c = 1.0f;
        g_10723428[n].m_10 = col;
        n++;
        g_10777468 = n;
        return 0;
    }
    return -1;
}

struct s_SAV_10126420 {
    unsigned long m_00;
    unsigned long m_04;
    unsigned long m_08;
    unsigned long m_0c;
    unsigned long m_10;
    unsigned long m_14;
    unsigned long m_18;
    unsigned long m_1c;
    unsigned long m_20;
    unsigned long m_24;
    unsigned long m_28;
    void Get(char *buf, unsigned long &pos);
};

// FUNCTION: GAME 0x10126420
void s_SAV_10126420::Get(char *buf, unsigned long &pos)
{
    GAM_SAV_Get(&m_00, buf, pos, 4);
    GAM_SAV_Get(&m_04, buf, pos, 4);
    GAM_SAV_Get(&m_08, buf, pos, 4);
    GAM_SAV_Get(&m_10, buf, pos, 4);
    GAM_SAV_Get(&m_14, buf, pos, 4);
    GAM_SAV_Get(&m_1c, buf, pos, 4);
    GAM_SAV_Get(&m_20, buf, pos, 4);
    GAM_SAV_Get(&m_24, buf, pos, 4);
    GAM_SAV_Get(&m_28, buf, pos, 4);
    m_0c = 0;
}

void GAM_1013a340(UINT a, UINT b);                  // 0x1013a340

// FUNCTION: GAME 0x1013ab60
BOOL CALLBACK GAM_TexOptimDlgProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    UINT a;
    HWND v = hwnd;
    switch (msg) {
    case WM_INITDIALOG:
        CheckDlgButton(v, 0x4a1, 0);
        CheckDlgButton(v, 0x4a2, 0);
        SetFocus(GetDlgItem(v, 0x4a3));
        return 0;
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
            return 0;
        case 0x4a3:
            {
                a = IsDlgButtonChecked(v, 0x4a1);
                GAM_1013a340(a, IsDlgButtonChecked(v, 0x4a2));
            }
        case 2:
            EndDialog(v, 0);
        }
    }
    return 0;
}

class c_GAM_6b4508 {
public:
    void Func_100cdee0();                           // 0x100cdee0
};

extern c_GAM_6b4508 g_106b4508;

// GLOBAL: GAME 0x10768760
int g_10768760;
// GLOBAL: GAME 0x10768768
float g_10768768;
// GLOBAL: GAME 0x10768770
int g_10768770;
// GLOBAL: GAME 0x10768774
int g_10768774;
// GLOBAL: GAME 0x10768778
int g_10768778;
// GLOBAL: GAME 0x10768788
int g_10768788;

// FUNCTION: GAME 0x1011a8b0
void HUD_SPCH_RadioBegin()
{
    if (g_10768770)
        COM_message("HUD_SPCH_RadioBegin() error");
    g_10768788 = g_10768770 = ++g_10768774;
    g_10768778 = 1;
    g_106b4508.Func_100cdee0();
}

struct s_GAM_PL_10c;
class c_GAM_player;
extern c_GAM_player *g_curPlayer;
struct s_GAM_cp {
    unsigned char _00[0x10c];
    s_GAM_PL_10c *m_10c;
};
extern int g_10770e88;
extern int g_10770e8c;
void SC_P_SpeachMes(s_GAM_PL_10c *pl, int a, int b, float *t, int c); // 0x101ba340

// FUNCTION: GAME 0x1011a850
void HUD_SPCH_Speak()
{
    g_10768760 = 2;
    g_10768768 = 0;
    SC_P_SpeachMes(((s_GAM_cp *)g_curPlayer)->m_10c, g_10770e88, g_10770e8c, &g_10768768, 0);
    g_10768768 += 0.5f;
    g_106b4508.Func_100cdee0();
}

extern int g_107cfc58;
struct s_GAM_teamPl {
    unsigned char _00[8];
    int m_08;
    int m_0c;
};
// GLOBAL: GAME 0x10723420
s_GAM_teamPl *g_10723420;
// GLOBAL: GAME 0x10770edc
float g_10770edc;

static inline int GAM_IsCoop() { return g_107cfc58 || g_1020da7c == 2; }

// FUNCTION: GAME 0x10112e20
void GAM_10112e20(s_GAM_teamPl *a, s_GAM_teamPl *b)
{
    if (!GAM_IsCoop() || (a->m_08 == b->m_08 && a->m_0c == b->m_0c)) {
        if (GAM_IsCoop()) {
            g_10723420 = b;
            g_10770edc = 1.5f;
        }
    }
}

HANDLE GAM_CreateFile(const char *name);            // 0x10022f90
BOOL GAM_CloseHandle(HANDLE h);                     // 0x10023000
int GAM_WriteFile(HANDLE h, const void *buf, DWORD n); // 0x10023080
int GAM_10023a30();                                 // 0x10023a30

// GLOBAL: GAME 0x1071cbd4
float g_1071cbd4;
// GLOBAL: GAME 0x1071bbf0
int g_1071bbf0[4];

// FUNCTION: GAME 0x10104ed0
void GAM_PtfSave(float dt)
{
    g_1071cbd4 += dt;
    if (g_1071cbd4 >= 60.0f) {
        g_1071cbd4 = 0.1f;
        HANDLE h = GAM_CreateFile("Cfg\\ptf.cfg");
        if (h) {
            g_1071bbf0[3] = GAM_10023a30();
            GAM_WriteFile(h, g_1071bbf0, 0x10);
            GAM_CloseHandle(h);
        }
    }
}

// GLOBAL: GAME 0x1071bb70
int g_1071bb70[6];
// GLOBAL: GAME 0x102059b0
char *g_102059b0[6];
// GLOBAL: GAME 0x1071bb08
char *g_1071bb08;
// GLOBAL: GAME 0x1071badc
int g_1071badc;

// FUNCTION: GAME 0x100e4fc0
int GAM_100e4fc0(int key, int b, int msg)
{
    int r = 0;
    if (msg == WM_KEYUP) {
        for (unsigned int i = 0; i < 6; i++) {
            if (g_1071bb70[i] == key) {
                GAM_StrCpy(g_1071bb08, g_102059b0[i]);
                g_1071badc = 0;
            }
        }
        r = 1;
    }
    return r;
}

// FUNCTION: GAME 0x100a97f0
float *GAM_MatFromAxesF(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, float *f)
{
    f[0] = x->x;
    f[1] = x->y;
    f[2] = x->z;
    f[3] = 0.0f;
    f[4] = y->x;
    f[5] = y->y;
    f[6] = y->z;
    f[7] = 0.0f;
    f[8] = z->x;
    f[9] = z->y;
    f[10] = z->z;
    f[11] = 0.0f;
    f[12] = 0.0f;
    f[13] = 0.0f;
    f[14] = 0.0f;
    f[15] = 1.0f;
    return f;
}

// GLOBAL: GAME 0x104f5ad4
unsigned int g_104f5ad4;
// GLOBAL: GAME 0x1054badc
int g_1054badc;
// GLOBAL: GAME 0x1054bae8
float g_1054bae8;
void GAM_10085a10(float v);                         // 0x10085a10
void GAM_10085340();                                // 0x10085340

// FUNCTION: GAME 0x10086ea0
void GAM_10086ea0(float dt)
{
    if (g_104f5ad4 >= 0x400)
        g_1054badc = 0;
    switch (g_1054badc) {
    case 1:
        GAM_10085a10(g_1054bae8 * dt);
        break;
    case 2:
        GAM_10085a10(-(g_1054bae8 * dt));
        break;
    }
    GAM_10085340();
}

// GLOBAL: GAME 0x104f59b0
HWND g_104f59b0;
// GLOBAL: GAME 0x1054baf0
float g_1054baf0;

// FUNCTION: GAME 0x100855a0
void GAM_ReadSpeedEdit()
{
    char buf[0x40];
    if (GetDlgItemTextA(g_104f59b0, 0x41d, buf, 0x3f)) {
        float f = (float)atof(buf);
        if (f < 1.0f)
            f = 1.0f;
        g_1054bae8 = g_1054baf0 = f * 0.01f;
    }
}

struct s_GAM_keyMsg {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
};

// GLOBAL: GAME 0x1071bbc0
int g_1071bbc0;
// GLOBAL: GAME 0x1071bbc8
int g_1071bbc8;

// FUNCTION: GAME 0x1001aab0
int GAM_ScrKeyHandler(int a, int key, int msg)
{
    s_GAM_keyMsg m;
    memset(&m, 0, sizeof(m));
    m.m_00 = g_1071bbc0;
    if (msg == WM_KEYUP) {
        m.m_04 = 0x10000001;
        m.m_08 = key;
    }
    if (m.m_04)
        SCR_ExecScript(g_1071bbc8, &m);
    return 0;
}

static inline int GAM_IsDelim(char c, const char *d)
{
    for (; *d; d++)
        if (c == *d)
            return 1;
    return 0;
}

// FUNCTION: GAME 0x10021e80
int GAM_Tokenize(char *out, const char *src, const char *delims)
{
    if (!*src) {
        out[0] = 0;
        out[1] = 0;
        return 0;
    }
    int inTok = 0;
    int n = 0;
    do {
        if (GAM_IsDelim(*src, delims)) {
            if (inTok) {
                n++;
                *out++ = 0;
                inTok = 0;
            }
        } else {
            *out = *src;
            inTok = 1;
            out++;
        }
    } while (*++src);
    if (inTok)
        n++;
    *out = 0;
    return n;
}

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0

class c_GAM_str {
public:
    char *Get();                                    // 0x10003df0
    int Func_10003e00();                            // 0x10003e00
};

class c_GAM_editBox {
public:
    void MarkDirty();                               // 0x10003170
    int SetText(c_GAM_str *s);                      // 0x1000c3a0

    unsigned char _00[0xf0];
    unsigned short *m_f0;           // +0xf0
    unsigned int m_f4;              // +0xf4
    unsigned char _f8[0xc];
    unsigned int m_104;             // +0x104
};

// FUNCTION: GAME 0x1000c3a0
int c_GAM_editBox::SetText(c_GAM_str *s)
{
    unsigned int n = s->Func_10003e00();
    GAM_ZeroMem(m_f0, m_f4 * 2);
    GAM_CopyMem(m_f0, s->Get(), n > m_f4 ? m_f4 * 2 : n * 2);
    m_104 = n;
    MarkDirty();
    return 1;
}

class c_GAM_vbuf {
public:
    void *Append(const void *data, unsigned int len); // 0x10009b50

    unsigned char _00[0x10];
    char *m_base;                   // +0x10
    unsigned int m_used;            // +0x14
    unsigned int m_committed;       // +0x18
};

// FUNCTION: GAME 0x10009b50
void *c_GAM_vbuf::Append(const void *data, unsigned int len)
{
    if (m_used + len > m_committed) {
        unsigned int grow = ((m_used - m_committed + len) / 0x1000 + 1) * 0x1000;
        if (!VirtualAlloc(m_base + m_committed, grow, MEM_COMMIT, PAGE_READWRITE))
            return NULL;
        m_committed += grow;
    }
    char *dst = m_base + m_used;
    GAM_CopyMem(dst, data, len);
    m_used += len;
    return dst;
}

class c_GAM_listInner {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void SetSize(int w, int h);
    void GetSize(int *w, int *h);                   // 0x10003010
    unsigned int Func_1000dc90();                   // 0x1000dc90
    int Func_1000e250();                            // 0x1000e250
    unsigned int Func_1000e5b0(int a);              // 0x1000e5b0
    unsigned int Func_1000e610(int a);              // 0x1000e610
};

class c_GAM_combo {
public:
    void SetVisRows(unsigned int n);                // 0x1000b1f0
    unsigned int AddItemA(int a);                   // 0x1000b260
    unsigned int AddItemB(int a);                   // 0x1000b300
    void Func_1000b440(unsigned int i, int f);      // 0x1000b440

    unsigned char _00[0xf8];
    c_GAM_listInner *m_f8;          // +0xf8
    unsigned char _fc[8];
    unsigned int m_104;             // +0x104
    unsigned int m_108;             // +0x108
};

// FUNCTION: GAME 0x1000b1f0
void c_GAM_combo::SetVisRows(unsigned int n)
{
    m_104 = n;
    c_GAM_listInner *in = m_f8;
    unsigned int rows = in->Func_1000dc90();
    if (rows > m_104)
        rows = m_104;
    if (!rows)
        rows = 1;
    int w, h;
    in->GetSize(&w, &h);
    h = in->Func_1000e250() * rows + 1;
    in->SetSize(w, h);
}

int GAM_10004a60(const RECT *r, int x, int y);      // 0x10004a60

class c_GAM_hitWnd {
public:
    int HitTest(int x, int y);                      // 0x1000a880

    unsigned char _00[0xc];
    RECT m_0c;                      // +0x0c
    unsigned char _1c[0xe0];
    RECT m_fc;                      // +0xfc
    RECT m_10c;                     // +0x10c
};

// FUNCTION: GAME 0x1000a880
int c_GAM_hitWnd::HitTest(int x, int y)
{
    int r = GAM_10004a60(&m_0c, x, y);
    if (!r)
        return r;
    if (GAM_10004a60(&m_10c, x, y))
        return 1;
    return GAM_10004a60(&m_fc, x, y) != 0;
}

// FUNCTION: GAME 0x10004a90
int GAM_ClipRect(RECT *d, const RECT *c)
{
    if (d->left < c->right && c->left < d->right && d->top < c->bottom && c->top < d->bottom) {
        if (d->left < c->left)
            d->left = c->left;
        if (d->top < c->top)
            d->top = c->top;
        if (d->right > c->right)
            d->right = c->right;
        if (d->bottom > c->bottom)
            d->bottom = c->bottom;
        return 1;
    }
    return 0;
}

int GAM_10023990(const char *s);                    // 0x10023990
int GAM_10023950(char *d, const char *s);           // 0x10023950
int GAM_10023b10(int tab, int key, void *v, int a, int b); // 0x10023b10

class c_GAM_nameNode {
public:
    int GetName(char *out, unsigned int *size);     // 0x10002ce0
    int AddPair(int a, int b);                      // 0x10002750

    unsigned char _00[0xb8];
    char *m_b8;                     // +0xb8
    unsigned char _bc[0x28];
    int m_e4;                       // +0xe4
};

// FUNCTION: GAME 0x10002ce0
int c_GAM_nameNode::GetName(char *out, unsigned int *size)
{
    if (!out)
        return 5;
    if (!m_b8)
        return 9;
    if (size) {
        unsigned int n = GAM_10023990(m_b8);
        if (*size < n)
            return 0xa;
        *size = n + 2;
    }
    GAM_10023950(out, m_b8);
    return 0;
}

struct s_GAM_pair {
    int a;
    int b;
};

// FUNCTION: GAME 0x10002750
int c_GAM_nameNode::AddPair(int a, int b)
{
    s_GAM_pair *p = (s_GAM_pair *)HeapAlloc(g_heap, 0, 8);
    if (!p)
        return 6;
    p->a = a;
    p->b = b;
    int r = GAM_10023b10(m_e4, a, p, -1, 0);
    if (r) {
        HeapFree(g_heap, 0, p);
        return r;
    }
    return 0;
}

// FUNCTION: GAME 0x100a7bb0
int GAM_InSphere(const c_Vector3 *p, const c_Vector3 *c, float r)
{
    c_Vector3 d = *p - *c;
    if (d.x * d.x + d.y * d.y + d.z * d.z <= r * r)
        return 1;
    return 0;
}

struct s_GAM_profile {
    int m_00;
    char *m_name;
    int m_08;
};

struct s_GAM_profInfo {
    unsigned int m_idx;
    int m_id;
    int m_08;
    int m_0c;
};

extern unsigned int g_10225408;
extern s_GAM_profile *g_1022540c;
extern int g_10225410;
// GLOBAL: GAME 0x106adbf4
char g_106adbf4[0x104];

// FUNCTION: GAME 0x100ce580
char *GAM_GetSaveDir()
{
    char *n = g_1022540c[g_10225410].m_name;
    if (n) {
        sprintf(g_106adbf4, "%s\\%s", "Saves", n);
        COM_CreateDirectory(g_106adbf4);
        return g_106adbf4;
    }
    strcpy(g_106adbf4, "Saves");
    return g_106adbf4;
}

extern void *g_106c2bf0;
int GAM_101b7d70(char *path, int a); // 0x101b7d70

void GAM_101b7e50(char *path); // 0x101b7e50

// FUNCTION: GAME 0x100ce5f0
int GAM_PLAY_LoadSavedGame(int slot)
{
    char path[0x100];
    if (!g_106c2bf0) {
        COM_message("GAM_PLAY_LoadSavedGame error");
        return 0;
    }
    sprintf(path, "%s\\%s.psg", GAM_GetSaveDir(), (char *)g_106c2bf0 + slot * 0x40);
    if (g_106c2bf0) {
        HeapFree(g_heap, 0, g_106c2bf0);
        g_106c2bf0 = NULL;
    }
    COM_SndExt_ResetPlayers();
    GAM_101b7e50(path);
    return 1;
}

// FUNCTION: GAME 0x100ce6f0
int GAM_PLAY_SaveSlotLoad(int slot, int a)
{
    char path[0x100];
    if (!g_106c2bf0) {
        COM_message("GAM_PLAY_GetPicture320x200xBGRA error");
        return 0;
    }
    sprintf(path, "%s\\%s.psg", GAM_GetSaveDir(), (char *)g_106c2bf0 + slot * 0x40);
    return GAM_101b7d70(path, a);
}

struct s_GAM_drillInfo {
    int m_id;
    unsigned short *m_name;
    int m_text;
    char *m_thumb;
};

int GAM_ReadHeader(char *name, void *buf); // 0x101b7d30

struct s_GAM_psgHdr {
    int m_00;
    int m_04;
    int _08[6];
    int m_20;
    int _24;
};

struct s_GAM_psgFind {
    int v[4];
};

// FUNCTION: GAME 0x100cea50
int GAM_PLAY_SaveExists(int checkFlag)
{
    s_GAM_psgFind ff;
    s_GAM_psgHdr hdr;
    char buf[0x200];
    sprintf(buf, "%s\\*.psg", GAM_GetSaveDir());
    for (char *name = BF_FindFirstFile(buf, 0, (s_BF_FindFile *)&ff); name;
         name = BF_FindNextFile((s_BF_FindFile *)&ff)) {
        if (GAM_ReadHeader(name, &hdr) && hdr.m_04 == 0x20 && (!checkFlag || hdr.m_20)) {
            BF_FindFileStop((s_BF_FindFile *)&ff);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x100cecc0
void GAM_PLAY_DeleteSaves(unsigned int n, int *slots)
{
    char path[0x100];
    for (unsigned int i = 0; i < n; i++) {
        sprintf(path, "%s\\%s.psg", GAM_GetSaveDir(), (char *)g_106c2bf0 + slots[i] * 0x40);
        SetFileAttributesA(path, 0x80);
        DeleteFileA(path);
    }
}

// FUNCTION: GAME 0x100ceee0
int GAM_GetDrillCamps(s_GAM_drillInfo *out, int *count)
{
    if (!out) {
        *count = 4;
        return 0;
    }
    out[0].m_text = 0x7f;
    out[0].m_id = 1;
    out[0].m_name = WTXT_Get(0x7e);
    out[0].m_thumb = "G\\TEXTURES\\Thumbs\\drillcamp1.bmp";
    out[1].m_text = 0x81;
    out[1].m_id = 2;
    out[1].m_name = WTXT_Get(0x80);
    out[1].m_thumb = "G\\TEXTURES\\Thumbs\\drillcamp2.bmp";
    out[2].m_text = 0x83;
    out[2].m_id = 3;
    out[2].m_name = WTXT_Get(0x82);
    out[2].m_thumb = "G\\TEXTURES\\Thumbs\\drillcamp3.bmp";
    out[3].m_text = 0x85;
    out[3].m_id = 4;
    out[3].m_name = WTXT_Get(0x84);
    out[3].m_thumb = "G\\TEXTURES\\Thumbs\\drillcamp4.bmp";
    return 1;
}

// FUNCTION: GAME 0x100cef90
int GAM_GetProfiles(s_GAM_profInfo *out, unsigned int *count, int *cur)
{
    if (!out) {
        *count = g_10225408;
        return 0;
    }
    for (unsigned int i = 0; i < g_10225408; i++) {
        out[i].m_08 = 0;
        out[i].m_idx = i;
        out[i].m_id = g_1022540c[i].m_00;
        out[i].m_0c = g_1022540c[i].m_08;
    }
    *cur = g_10225410;
    return 1;
}

struct s_GAM_hnode {
    unsigned char _00[0x58];
    unsigned int m_58;
};

struct s_GAM_hobj {
    unsigned char _00[8];
    s_GAM_hnode *m_08;
};

struct s_GAM_hent {
    int m_id;
    int m_04;
};

struct s_GAM_hgrp {
    unsigned char _00[0x20];
    unsigned int m_count;           // +0x20
    s_GAM_hent *m_ents;             // +0x24
    int m_level;                    // +0x28
};

extern s_GAM_hobj **g_1022fc94;

class c_GAM_hgrps {
public:
    void HideBelow(int level);                      // 0x10088830
    void Reset(int idx);                            // 0x10088420
    void Apply(int idx);                            // 0x10088500

    unsigned int m_num;
    s_GAM_hgrp m_grps[1];
};

// FUNCTION: GAME 0x10088830
void c_GAM_hgrps::HideBelow(int level)
{
    for (unsigned int i = 0; i < m_num; i++) {
        if (m_grps[i].m_level < level) {
            for (unsigned int j = 0; j < m_grps[i].m_count; j++) {
                // the entry's own node, or else the node of the object it names
                s_GAM_hnode *node = (s_GAM_hnode *)m_grps[i].m_ents[j].m_04;
                if (!node) {
                    s_GAM_hobj *o = g_1022fc94[m_grps[i].m_ents[j].m_id];
                    if (!o)
                        continue;
                    node = o->m_08;
                    if (!node)
                        continue;
                }
                node->m_58 |= 0x8000;
            }
        }
    }
}

class c_GAM_SoundScript {
public:
    void SceneInit();                               // 0x100d1a50

    int m_00;
};

// FUNCTION: GAME 0x100d1a50
void c_GAM_SoundScript::SceneInit()
{
    if (m_00) {
        int m = 1;
        COM_EXCP_SetProc(0, 0x63d6c8);
        COM_EXCP_SetProc(7, 0x63d6c8);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6c9);
        COM_EXCP_SetProc(7, 0x63d6c9);
        if (!r)
            COM_message("c_GAM_SoundScript::SceneInit: %s", SCR_GetExecError(m_00));
    }
}

struct s_SAV_ent14 {
    float m_v[3];
    unsigned long m_0c;
    unsigned long m_10;
};

struct s_SAV_100d0a30 {
    unsigned long m_00;
    float m_04[3];
    unsigned long m_10, m_14, m_18, m_1c, m_20;
    unsigned int m_count;
    s_SAV_ent14 m_ents[1];
    void Extend();
};

// FUNCTION: GAME 0x100d0a30
void s_SAV_100d0a30::Extend()
{
    GAM_SAV_Extend(&m_00, 4);
    GAM_SAV_Extend(m_04, 12);
    GAM_SAV_Extend(&m_10, 4);
    GAM_SAV_Extend(&m_14, 4);
    GAM_SAV_Extend(&m_18, 4);
    GAM_SAV_Extend(&m_1c, 4);
    GAM_SAV_Extend(&m_20, 4);
    GAM_SAV_Extend(&m_count, 4);
    for (unsigned int i = 0; i < m_count; i++) {
        GAM_SAV_Extend(m_ents[i].m_v, 12);
        GAM_SAV_Extend(&m_ents[i].m_0c, 4);
    }
}

class c_GAM_lightObj {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual int Collect(int a, int *out, int max);
};

struct s_GAM_lnode {
    unsigned char _00[0x68];
    unsigned int m_num;             // +0x68
    s_GAM_lnode **m_kids;           // +0x6c
    unsigned char _70[0xc];
    int m_type;                     // +0x7c
    c_GAM_lightObj *m_80;           // +0x80
};

// GLOBAL: GAME 0x1054eed0
int g_1054eed0;
// GLOBAL: GAME 0x1022ef0c
int g_1022ef0c[500];

// FUNCTION: GAME 0x1005a880
void GAM_CollectLights(s_GAM_lnode *n)
{
    if (n->m_type == 1 || n->m_type == 0) {
        c_GAM_lightObj *o = n->m_80;
        if (o)
            g_1054eed0 += o->Collect(1, &g_1022ef0c[g_1054eed0], 500 - g_1054eed0);
    }
    for (unsigned int i = 0; i < n->m_num; i++)
        if (n->m_kids[i])
            GAM_CollectLights(n->m_kids[i]);
}

// GLOBAL: GAME 0x106ad1c0
float g_106ad1c0[12];

// FUNCTION: GAME 0x100adc50
void GAM_InitColTab()
{
    g_106ad1c0[0] = 0.8666f;
    g_106ad1c0[1] = 0.6774f;
    g_106ad1c0[2] = 0.8666f;
    g_106ad1c0[3] = 0;
    g_106ad1c0[4] = 0.9372f;
    g_106ad1c0[5] = 0;
    g_106ad1c0[6] = 0.8666f;
    g_106ad1c0[7] = 0.6774f;
    g_106ad1c0[8] = 0.9372f;
    g_106ad1c0[9] = 0;
    g_106ad1c0[10] = 0.9372f;
    g_106ad1c0[11] = 0.6774f;
}

void GAM_101d59e6(void *p);                         // 0x101d59e6

struct s_GAM_lk68 {
    unsigned char _00[0x64];
    s_GAM_lk68 *m_64;
    s_GAM_lk68 *m_68;
};

struct s_GAM_lk4 {
    unsigned char _00[0x10];
    s_GAM_lk68 *m_10;
    unsigned long _14;
    s_GAM_lk68 *m_18;
    unsigned long _1c;
    s_GAM_lk68 *m_20;
    unsigned long _24;
    s_GAM_lk68 *m_28;
};

// FUNCTION: GAME 0x100b0810
int GAM_FreeLk4(s_GAM_lk4 *p)
{
    s_GAM_lk68 *n;
    while ((n = p->m_10) != NULL) {
        p->m_10 = n->m_68;
        GAM_101d59e6(n);
    }
    while ((n = p->m_18) != NULL) {
        p->m_18 = n->m_68;
        GAM_101d59e6(n);
    }
    while ((n = p->m_20) != NULL) {
        p->m_20 = n->m_64;
        GAM_101d59e6(n);
    }
    while ((n = p->m_28) != NULL) {
        p->m_28 = n->m_64;
        GAM_101d59e6(n);
    }
    return 0;
}

struct s_GAM_colHold {
    s_COL_obj *m_00;
    unsigned char _04[0xdc];
    s_COL_obj *m_e0;                // +0xe0
    int m_e4, m_e8, m_ec, m_f0, m_f4, m_f8;
    unsigned char _fc[0xc];
    int m_108;                      // +0x108
    int m_10c;                      // +0x10c
    unsigned char _110[0xc];
    float m_11c;                    // +0x11c
    int m_120;                      // +0x120
    int m_124;                      // +0x124
};

// GLOBAL: GAME 0x106ad298
int g_106ad298;

// FUNCTION: GAME 0x100b34b0
int GAM_ColHoldRelease(s_GAM_colHold *p)
{
    COL_OBJ_Release(p->m_00);
    if (p->m_e0) {
        COL_OBJ_Release(p->m_e0);
        p->m_e0 = NULL;
    }
    p->m_e4 = 0;
    p->m_e8 = 0;
    p->m_ec = 0;
    p->m_f0 = 0;
    p->m_f4 = 0;
    p->m_f8 = 0;
    p->m_108 = g_106ad298;
    p->m_10c = 0;
    p->m_120 = 0;
    p->m_124 = 0;
    p->m_11c = 1.0f;
    return 0;
}

// GLOBAL: GAME 0x106ad248
float g_106ad248[12];

// FUNCTION: GAME 0x100abaa0
void GAM_InitColTab2()
{
    g_106ad248[0] = 0.7921f;
    g_106ad248[1] = 0.6774f;
    g_106ad248[2] = 0.7921f;
    g_106ad248[3] = 0;
    g_106ad248[4] = 0.8588f;
    g_106ad248[5] = 0;
    g_106ad248[6] = 0.7921f;
    g_106ad248[7] = 0.6774f;
    g_106ad248[8] = 0.8588f;
    g_106ad248[9] = 0;
    g_106ad248[10] = 0.8588f;
    g_106ad248[11] = 0.6774f;
}

struct s_GAM_cam54 {
    int m_00, m_04, m_08, m_0c, m_10;
    int m_14;
    int m_18;
    float m_1c, m_20, m_24;
    int m_28;
    float m_2c, m_30, m_34;
    int m_38;
    float m_3c, m_40, m_44;
    int m_48, m_4c;
    int m_50;
};

// FUNCTION: GAME 0x10097640
s_GAM_cam54 *GAM_NewCam54()
{
    s_GAM_cam54 *c = (s_GAM_cam54 *)HeapAlloc(g_heap, 0, 0x54);
    if (!c)
        return NULL;
    c->m_00 = 0;
    c->m_04 = 0;
    c->m_08 = 0;
    c->m_0c = 0;
    c->m_10 = 0;
    c->m_18 = 0;
    c->m_28 = 0;
    c->m_38 = 0;
    c->m_48 = 0;
    c->m_4c = 0;
    c->m_14 = 0x40;
    c->m_1c = 1.0f;
    c->m_20 = 60.0f;
    c->m_24 = 20.0f;
    c->m_2c = 1.0f;
    c->m_30 = 100.0f;
    c->m_34 = 20.0f;
    c->m_3c = 1.0f;
    c->m_40 = 30.0f;
    c->m_44 = 10.0f;
    c->m_50 = -1;
    return c;
}

class c_GAM_intVec {
public:
    void Add(int v);                                // 0x10083e30

    unsigned long _00;
    unsigned int m_04;
    int *m_08;
    unsigned char _0c[0x54];
    int m_60;
};

// FUNCTION: GAME 0x10083e30
void c_GAM_intVec::Add(int v)
{
    if (v) {
        unsigned int n = m_04;
        m_04 = n + 1;
        int *p = (int *)HeapAlloc(g_heap, 0, (n + 1) * 4);
        if (m_08) {
            memcpy(p, m_08, n * 4);
            if (m_08) {
                HeapFree(g_heap, 0, m_08);
                m_08 = NULL;
            }
        }
        m_08 = p;
        p[n] = v;
    }
    m_60++;
}

extern unsigned int g_1022fca0;
extern s_GAM_hent *g_1022fc9c;

// FUNCTION: GAME 0x10088420
void c_GAM_hgrps::Reset(int idx)
{
    s_GAM_hgrp *g = &m_grps[idx];
    if (g->m_ents) {
        HeapFree(g_heap, 0, g->m_ents);
        g->m_ents = NULL;
    }
    g->m_count = g_1022fca0;
    g->m_ents = (s_GAM_hent *)HeapAlloc(g_heap, 0, g->m_count * sizeof(s_GAM_hent));
    memcpy(g->m_ents, g_1022fc9c, g->m_count * sizeof(s_GAM_hent));
    g->m_level = 10;
}

struct s_GAM_wnode {
    unsigned char _00[0x58];
    unsigned int m_58;
    unsigned char _5c[0xc];
    unsigned int m_num;
    s_NOD **m_kids;
    unsigned char _70[0x28];
    int m_98;
};

void GAM_10079fb0(s_NOD *n);                        // 0x10079fb0

// FUNCTION: GAME 0x10079ff0
void GAM_UnhideLevel()
{
    if (g_1022fc90) {
        s_GAM_wnode *n = (s_GAM_wnode *)BES_FindNodNameBegin(g_1022fc90, "NiG", 3, 1, 0);
        if (n)
            n->m_58 &= ~0x8000;
        s_GAM_wnode *r = (s_GAM_wnode *)g_1022fc90;
        r->m_58 &= ~0x8000;
        for (unsigned int i = 0; i < r->m_num; i++)
            GAM_10079fb0(r->m_kids[i]);
        BES_NOD_ClearAllStaticBounds(g_1022fc90);
        BES_NOD_DeinicializeWobble(g_1022fc90);
    }
}

class c_GAM_szObj {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void GetCounts(int *a, int *b);
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void Msg(int code, int a);              // +0x2c
};

struct s_GAM_sznode {
    unsigned char _00[0x68];
    unsigned int m_num;             // +0x68
    s_GAM_sznode **m_kids;          // +0x6c
    unsigned char _70[0xc];
    int m_type;                     // +0x7c
    c_GAM_szObj *m_80;              // +0x80
};

// FUNCTION: GAME 0x1005a6c0
void GAM_MaxCounts(s_GAM_sznode *n, int *pa, int *pb)
{
    if (n->m_type == 1 || n->m_type == 0) {
        if (n->m_80) {
            int a, b;
            n->m_80->GetCounts(&a, &b);
            if (*pa < a)
                *pa = a;
            if (*pb < b)
                *pb = b;
        }
    }
    for (unsigned int i = 0; i < n->m_num; i++)
        if (n->m_kids[i])
            GAM_MaxCounts(n->m_kids[i], pa, pb);
}

struct s_GAM_dlnk {
    unsigned long _00;
    s_GAM_dlnk *m_next;
    s_GAM_dlnk *m_prev;
    unsigned long _0c;
    int m_10;
};

// GLOBAL: GAME 0x1025324c
int g_1025324c;

class c_GAM_dlist {
public:
    void Append(s_GAM_dlnk *e);                     // 0x1005fe50

    unsigned int m_flags;
    unsigned char _04[0xc];
    s_GAM_dlnk *m_head;             // +0x10
    s_GAM_dlnk *m_tail;             // +0x14
    s_GAM_dlnk *m_free;             // +0x18
};

static inline void GAM_FreeDlnks(s_GAM_dlnk *p)
{
    while (p) {
        s_GAM_dlnk *n = p->m_next;
        if (p)
            HeapFree(g_heap, 0, p);
        p = n;
    }
}

// FUNCTION: GAME 0x1005fe50
void c_GAM_dlist::Append(s_GAM_dlnk *e)
{
    if (m_free) {
        GAM_FreeDlnks(m_free);
        m_free = NULL;
    }
    e->m_10 = g_1025324c;
    if (m_head) {
        m_tail->m_next = e;
        s_GAM_dlnk *t = m_tail;
        e->m_next = NULL;
        e->m_prev = t;
        m_tail = e;
    } else {
        m_tail = e;
        m_head = e;
        e->m_next = NULL;
        e->m_prev = NULL;
    }
    m_flags |= 3;
}

// FUNCTION: GAME 0x100643a0
BOOL CALLBACK GAM_SceneWiz3Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        return 0;
    case WM_COMMAND:
        if (LOWORD(wp) == 0x542) {
            HDC dc = GetDC(GetDlgItem(hwnd, 0x53f));
            COM_DrawImageHDC(dc, "dev\\editor\\new_scene_wizard3.tga", 0, 0);
            ReleaseDC(GetDlgItem(hwnd, 0x53f), dc);
            SetWindowTextA(GetDlgItem(hwnd, 0x542), (char *)lp);
        }
        break;
    }
    return 0;
}

// FUNCTION: GAME 0x1005d3a0
void GAM_SetDlgFloat(HWND hwnd, int id, int focus, float v)
{
    char buf[0x64];
    sprintf(buf, "%1.4f", v);
    SetDlgItemTextA(hwnd, id, buf);
    HWND item = GetDlgItem(hwnd, id);
    EnableWindow(item, focus);
    if (focus && GetFocus() == item)
        SendMessageA(item, EM_SETSEL, 0, -1);
}

struct s_GAM_findFile {
    int v[4];
};

// FUNCTION: GAME 0x100677e0
void GAM_DeleteEmptyPtl()
{
    s_GAM_findFile ff;
    char buf[0x100];
    sprintf(buf, "%s\\*.ptl", "dev\\libs");
    for (char *name = BF_FindFirstFile(buf, 0, (s_BF_FindFile *)&ff); name;
         name = BF_FindNextFile((s_BF_FindFile *)&ff)) {
        if (BF_FileSize(name) == 0) {
            SetFileAttributesA(name, FILE_ATTRIBUTE_NORMAL);
            DeleteFileA(name);
        }
    }
}

// GLOBAL: GAME 0x10250b48
unsigned int g_10250b48;
// GLOBAL: GAME 0x10250b8c
char g_10250b8c[1000];
// GLOBAL: GAME 0x10250f74
char *g_10250f74[1000];
// GLOBAL: GAME 0x10251f14
char *g_10251f14[1000];

struct s_GAM_selNames {
    char *m_def[1000];          // +0x000
    char *m_name[1000];         // +0xfa0
};

// FUNCTION: GAME 0x1004fa40
void GAM_FillSelList(HWND hwnd)
{
    HWND lb = GetDlgItem(hwnd, 0x42a);
    SendMessageA(lb, LB_RESETCONTENT, 0, 0);
    for (unsigned int i = 0; i < g_10250b48; i++) {
        if (((s_GAM_selNames *)g_10250f74)->m_name[i])
            SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)((s_GAM_selNames *)g_10250f74)->m_name[i]);
        else
            SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)((s_GAM_selNames *)g_10250f74)->m_def[i]);
        if (g_10250b8c[i])
            SendMessageA(lb, LB_SETSEL, 1, i);
    }
}

// GLOBAL: GAME 0x1022cc40
char g_1022cc40[0x100];
void GAM_1004fb50(HWND hwnd);                       // 0x1004fb50

// FUNCTION: GAME 0x1004fc70
BOOL CALLBACK GAM_PropPageProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_NOTIFY:
        if (((NMHDR *)lp)->code == (UINT)-602) {
            SendMessageA(GetParent(hwnd), 0x464, 0x100, (LPARAM)g_1022cc40);
            GAM_1004fb50(hwnd);
        }
        return 1;
    case WM_DRAWITEM:
        if (((int *)lp)[1] == 0x40c)
            GAM_1004fb50(hwnd);
        return 1;
    }
    return 0;
}

unsigned int GAM_1004e380(s_GAM_hnode *n);          // 0x1004e380

// FUNCTION: GAME 0x1004e610
unsigned int GAM_SelFlags()
{
    unsigned int r = 0;
    switch (g_1022fca0) {
    case 0:
        break;
    case 1: {
        s_GAM_hnode *v = (s_GAM_hnode *)g_1022fc9c[0].m_04;
        if (!v)
            v = g_1022fc94[g_1022fc9c[0].m_id]->m_08;
        r = GAM_1004e380(v);
        break;
    }
    default:
        r = 0x73ee;
        for (unsigned int i = 0; i < g_1022fca0; i++) {
            s_GAM_hnode *v = (s_GAM_hnode *)g_1022fc9c[i].m_04;
            if (!v)
                v = g_1022fc94[g_1022fc9c[i].m_id]->m_08;
            r &= GAM_1004e380(v);
        }
        break;
    }
    return r;
}

int GAM_10031fc0(char *name);                       // 0x10031fc0
int GAM_10032240(char *name);                       // 0x10032240

// FUNCTION: GAME 0x10031f40
int GAM_LoadAnimFile(char *name)
{
    if (!BF_FileExist(name))
        return 0;
    void *f = BF_FileOpen(name, 0x80000000);
    if (!f)
        return 0;
    unsigned int magic;
    BF_FileRead(f, &magic, 4);
    BF_FileClose(f);
    switch (magic) {
    case 0x325f4142:
        return GAM_10032240(name);
    case 0x6d6e4142:
        return GAM_10031fc0(name);
    }
    return 0;
}

int GAM_10023cb0(int a, int b, int c);              // 0x10023cb0

struct s_GAM_tri3 {
    void *m_00;
    void *m_04;
    int m_08;
};

// FUNCTION: GAME 0x100eb9d0
int GAM_FreeTri3(int unused, s_GAM_tri3 *p)
{
    if (p->m_00) {
        HeapFree(g_heap, 0, p->m_00);
        p->m_00 = NULL;
    }
    if (p->m_04) {
        HeapFree(g_heap, 0, p->m_04);
        p->m_04 = NULL;
    }
    GAM_10023cb0(p->m_08, 1, 0);
    if (p)
        HeapFree(g_heap, 0, p);
    return 1;
}

// GLOBAL: GAME 0x106aa31c
float g_106aa31c;

class c_GAM_bmap {
public:
    unsigned char GetA(float x, float y);           // 0x100d94a0
    unsigned char GetB(float x, float y);           // 0x100d9500
    void Free(unsigned char mask);                  // 0x100d9420

    unsigned int m_flags;           // +0x00
    int m_w;                        // +0x04
    int m_h;                        // +0x08
    int m_ox;                       // +0x0c
    int m_oy;                       // +0x10
    unsigned char _14[0x18];
    unsigned char *m_2c;            // +0x2c
    unsigned char *m_30;            // +0x30
    unsigned char *m_34;            // +0x34
};

// FUNCTION: GAME 0x100d94a0
unsigned char c_GAM_bmap::GetA(float x, float y)
{
    if (m_flags & 1) {
        int ix = (int)(g_106aa31c * x) + m_ox;
        int iy = m_oy - (int)(g_106aa31c * y);
        if (ix >= 0 && ix < m_w && iy >= 0 && iy < m_h)
            return m_2c[m_w * iy + ix];
    }
    return 0;
}

// FUNCTION: GAME 0x100d9500
unsigned char c_GAM_bmap::GetB(float x, float y)
{
    if (!(m_flags & 4))
        return 0xfe;
    int ix = (int)(g_106aa31c * x) + m_ox;
    int iy = m_oy - (int)(g_106aa31c * y);
    if (ix >= 0 && ix < m_w && iy >= 0 && iy < m_h)
        return m_34[m_w * iy + ix];
    return 0;
}

class c_GAM_mapProj {
public:
    int Project(float *ox, float *oy);              // 0x1011b960

    int m_00;
    unsigned long _04;
    float m_08, m_0c;
    unsigned long _10;
    float m_14, m_18;
    unsigned char _1c[0x10];
    float m_2c, m_30;
    unsigned char _34[0x50];
    float m_84, m_88, m_8c, m_90;
};

// FUNCTION: GAME 0x1011b960
int c_GAM_mapProj::Project(float *ox, float *oy)
{
    if (!m_00)
        return 0;
    float dx = m_08 - m_14;
    float dy = m_0c - m_18;
    float r[2];
    r[0] = dy * m_88 + dx * m_84;
    r[1] = dy * m_90 + dx * m_8c;
    *ox = r[0] + m_2c;
    *oy = r[1] + m_30;
    return 1;
}

// FUNCTION: GAME 0x100d9420
void c_GAM_bmap::Free(unsigned char mask)
{
    if (mask & 1) {
        if (m_2c) {
            HeapFree(g_heap, 0, m_2c);
            m_2c = NULL;
        }
        m_flags &= ~1;
    }
    if (mask & 2) {
        if (m_30) {
            HeapFree(g_heap, 0, m_30);
            m_30 = NULL;
        }
        m_flags &= ~2;
    }
    if (mask & 4) {
        if (m_34) {
            HeapFree(g_heap, 0, m_34);
            m_34 = NULL;
        }
        m_flags &= ~4;
    }
}

struct s_GAM_mat4 {
    float m[16];
};

static inline s_GAM_mat4 GAM_Ident4()
{
    s_GAM_mat4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        r.m[i * 5] = 1.0f;
    return r;
}

// FUNCTION: GAME 0x100d6f60
s_GAM_mat4 GAM_RotZ(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    s_GAM_mat4 m;
    m = GAM_Ident4();
    m.m[0] = c;
    m.m[5] = c;
    m.m[1] = -s;
    m.m[4] = s;
    return m;
}

// FUNCTION: GAME 0x100ea1a0
int GAM_SquashLine(char *out, char *in)
{
    unsigned int n = GAM_StrLen(in);
    int o = 0;
    int sp = 1;
    for (unsigned int i = 0; i < n; i++) {
        char c = in[i];
        if (c == ' ' || c == '\t') {
            if (sp) {
                out[o++] = ' ';
                sp = 0;
            }
        } else {
            if (c == ';')
                break;
            out[o++] = c;
            sp = 1;
        }
    }
    out[o] = 0;
    return o;
}

struct s_GAM_free3 {
    void *m_00;
    void *m_04;
    void *m_08;
};

// FUNCTION: GAME 0x100ebb40
int GAM_FreeFree3(int unused, s_GAM_free3 *p)
{
    if (p->m_08) {
        HeapFree(g_heap, 0, p->m_08);
        p->m_08 = NULL;
    }
    if (p->m_00) {
        HeapFree(g_heap, 0, p->m_00);
        p->m_00 = NULL;
    }
    if (p->m_04) {
        HeapFree(g_heap, 0, p->m_04);
        p->m_04 = NULL;
    }
    if (p)
        HeapFree(g_heap, 0, p);
    return 1;
}

struct s_GAM_free4 {
    void *m_00;
    void *m_04;
    void *m_08;
    unsigned long _0c[2];
    void *m_14;
};

// FUNCTION: GAME 0x100f9cd0
void GAM_FreeFree4(s_GAM_free4 *p)
{
    if (p->m_08) {
        HeapFree(g_heap, 0, p->m_08);
        p->m_08 = NULL;
    }
    if (p->m_14) {
        HeapFree(g_heap, 0, p->m_14);
        p->m_14 = NULL;
    }
    if (p->m_04) {
        HeapFree(g_heap, 0, p->m_04);
        p->m_04 = NULL;
    }
    if (p->m_00) {
        HeapFree(g_heap, 0, p->m_00);
        p->m_00 = NULL;
    }
}

struct s_GAM_lim {
    unsigned char _00[0x34];
    unsigned int m_34, m_38;
    unsigned long _3c;
    unsigned int m_40, m_44;
    unsigned long _48;
    unsigned int m_4c, m_50;
};

static inline unsigned int GAM_ClampU(unsigned int v, unsigned int lo, unsigned int hi)
{
    if (v < lo)
        v = lo;
    if (v > hi)
        v = hi;
    return v;
}

// FUNCTION: GAME 0x10102e10
unsigned int __stdcall GAM_LimClamp(s_GAM_lim *l, int type, unsigned int v)
{
    switch (type) {
    case 1:
        if (v < l->m_34)
            v = l->m_34;
        if (v > l->m_38)
            v = l->m_38;
        break;
    case 2:
        if (v < l->m_40)
            v = l->m_40;
        if (v > l->m_44)
            v = l->m_44;
        break;
    case 4:
        if (v < l->m_4c)
            v = l->m_4c;
        if (v > l->m_50)
            v = l->m_50;
        break;
    }
    return v;
}

class c_GAM_wpnAnim {
public:
    int GetWeapA(int i);                            // 0x1014aec0
    int GetWeapB(int i);                            // 0x1014af30

    unsigned char _00[0x14];
    float m_14[20];                 // +0x14
    float m_64[9];                  // +0x64
    float m_88;                     // +0x88
    float m_8c;                     // +0x8c
};

// FUNCTION: GAME 0x1014aec0
int c_GAM_wpnAnim::GetWeapA(int i)
{
    float f = m_14[i] / m_8c - m_88;
    float r = (float)fmod(f, 1.0);
    if (r < 0.2f)
        return (int)f;
    if (r > 0.8f)
        return (int)f + 1;
    COM_message("GetWeap() failed");
    return 0;
}

// FUNCTION: GAME 0x1014af30
int c_GAM_wpnAnim::GetWeapB(int i)
{
    float f = m_64[i] / m_8c - m_88;
    float r = (float)fmod(f, 1.0);
    if (r < 0.2f)
        return (int)f;
    if (r > 0.8f)
        return (int)f + 1;
    COM_message("GetWeap() failed");
    return 0;
}

class c_GAM_gnWpn {
public:
    int GNGetWeap(int i);                           // 0x1016da80

    unsigned char _00[0x264];
    float m_264;                    // +0x264
    float m_268;                    // +0x268
    unsigned char _26c[0x2abc];
    float m_2d28[1];                // +0x2d28
};

// FUNCTION: GAME 0x1016da80
int c_GAM_gnWpn::GNGetWeap(int i)
{
    float f = m_2d28[i] / m_268 - m_264;
    float r = (float)fmod(f, 1.0);
    if (r < 0.2f)
        return (int)f;
    if (r > 0.8f)
        return (int)f + 1;
    COM_message("GNGetWeap() failed");
    return 0;
}

// FUNCTION: GAME 0x10144470
int GAM_IsIpAddr(char *s)
{
    unsigned int n = 0;
    if (strlen(s) <= 20) {
        unsigned int i = 0;
        unsigned int start = 0;
        while (n < 4 && s[i]) {
            while (s[i] && s[i] != '.')
                i++;
            if (s[i] == '.' && n > 2)
                goto fail;
            if ((unsigned int)atoi(s + start) > 255)
                goto fail;
            n++;
            if (s[i])
                i++;
            start = i;
        }
        if (s[i] == 0 && n == 4)
            return 1;
    }
fail:
    return 0;
}

struct s_GAM_v3c {
    float x, y, z;
};

struct s_GAM_visOut {
    int m_id;
    s_GAM_v3c m_pos;
    int m_val;
};

struct s_GAM_visItem {
    s_GAM_v3c m_pos;                // +0x00
    int m_id;                       // +0x0c
    float m_t;                      // +0x10
    unsigned long _14;
    int m_val;                      // +0x18
    unsigned long _1c;
};

class c_GAM_visList {
public:
    void Collect(s_GAM_visOut *out, unsigned int *n); // 0x101939a0

    unsigned char _00[0xc];
    unsigned int m_count;           // +0x0c
    unsigned char _10[8];
    s_GAM_visItem m_items[1];       // +0x18
};

// FUNCTION: GAME 0x101939a0
void c_GAM_visList::Collect(s_GAM_visOut *out, unsigned int *n)
{
    unsigned int cnt = 0;
    for (unsigned int i = 0; i < m_count; i++) {
        if (m_items[i].m_t < 0.0f) {
            out[cnt].m_id = m_items[i].m_id;
            out[cnt].m_pos = m_items[i].m_pos;
            out[cnt].m_val = m_items[i].m_val;
            cnt++;
            if (cnt == *n)
                return;
        }
    }
    *n = cnt;
}

// GLOBAL: GAME 0x10803b28
float g_10803b28[12];

// FUNCTION: GAME 0x101b1630
void GAM_InitDirTab()
{
    g_10803b28[0] = 1.0f;
    g_10803b28[1] = 0;
    g_10803b28[2] = 0;
    g_10803b28[3] = -1.0f;
    g_10803b28[4] = 0;
    g_10803b28[5] = 0;
    g_10803b28[6] = 0;
    g_10803b28[7] = 1.0f;
    g_10803b28[8] = 0;
    g_10803b28[9] = 0;
    g_10803b28[10] = -1.0f;
    g_10803b28[11] = 0;
}

// FUNCTION: GAME 0x101bd6f0
void SC_SND_PlaySound3DSpec(unsigned long id, void *pos, int kind)
{
    unsigned long pl;
    switch (kind) {
    case 0:
        pl = COM_SndExt_GetPlayer(6);
        break;
    case 1:
        pl = COM_SndExt_GetPlayer(7);
        break;
    default:
        pl = 0;
        break;
    }
    if (!pos)
        SNDS_PlaySound(pl, id, 0, 0xe, 0, 0xc0001000, 0, 0);
    else
        SNDS_PlaySound(pl, id, COM_SndCtrl_Create(pos, 1, 0), 1, 0, 0x80001000, 0, 0);
}

struct s_GAM_v3p {
    float x, y, z;
};

#pragma pack(push, 1)
struct s_GAM_msg7d {
    unsigned char m_type;
    s_GAM_v3p m_a;
    s_GAM_v3p m_b;
    float m_f;
};
#pragma pack(pop)

struct s_GAM_syncEnt {
    s_GAM_v3p m_a;
    s_GAM_v3p m_b;
    unsigned long _18;
    float m_1c;
};

// GLOBAL: GAME 0x1082ed68
unsigned int g_1082ed68;
// GLOBAL: GAME 0x1082ed6c
s_GAM_syncEnt *g_1082ed6c[1];

static __forceinline float GAM_GetSyncEntFloat(const s_GAM_syncEnt *e)
{
    return e->m_1c;
}

// FUNCTION: GAME 0x101d4490
void GAM_SendSyncEnts(int to)
{
    for (unsigned int i = 0; i < g_1082ed68; i++) {
        s_GAM_syncEnt *e = g_1082ed6c[i];
        s_GAM_msg7d m;
        m.m_type = 0x7d;
        m.m_a.x = e->m_a.x;
        m.m_a.y = e->m_a.y;
        m.m_a.z = e->m_a.z;
        m.m_b = e->m_b;
        m.m_f = GAM_GetSyncEntFloat(e);
        GAM_1014b800(to, &m, 0x1d, 1, 0);
    }
}

struct s_GAM_rec5 {
    unsigned char b[5];
};

class c_GAM_pk5 {
public:
    void Pack(struct s_GAM_pk34 *p, int i);         // 0x10087ff0

    s_GAM_rec5 m_recs[1];
};

struct s_GAM_pk34 {
    unsigned char _00[0x34];
    unsigned int m_34;
};

// FUNCTION: GAME 0x10087ff0
void c_GAM_pk5::Pack(s_GAM_pk34 *p, int i)
{
    if (!p) {
        m_recs[i].b[0] = 0;
        return;
    }
    s_GAM_rec5 *d = &m_recs[i];
    d->b[0] = (unsigned char)p->m_34;
    d->b[1] = (unsigned char)(p->m_34 >> 8);
    d->b[2] = (unsigned char)(p->m_34 >> 16);
    d->b[3] = (unsigned char)(p->m_34 >> 24);
    d->b[4] = 0;
}

struct s_GAM_hitInfo {
    unsigned char _00[0x18];
    float m_18;
};

static inline unsigned char GAM_Bit8(unsigned int f)
{
    return (unsigned char)(f & 8);
}

// FUNCTION: GAME 0x10094040
int GAM_HitFilter(unsigned int flags, int *a, int *out, s_GAM_hitInfo *hi)
{
    if (flags & 0x80000000) {
        *out = 1;
        return 1;
    }
    if (!*a)
        return 0;
    if (0 != (flags & 8))
        hi->m_18 = 100.0f;
    return 1;
}

// FUNCTION: GAME 0x100d5ba0
void GAM_SzBroadcast1b(s_GAM_sznode *n)
{
    if (n->m_type == 1)
        n->m_80->Msg(0x1b, 0);
    for (unsigned int i = 0; i < n->m_num; i++)
        GAM_SzBroadcast1b(n->m_kids[i]);
}

class c_GAM_pair {
public:
    void Free();                                    // 0x101d2970

    void *m_00;
    void *m_04;
};

// FUNCTION: GAME 0x101d2970
void c_GAM_pair::Free()
{
    if (m_00) {
        HeapFree(g_heap, 0, m_00);
        m_00 = NULL;
    }
    if (m_04) {
        HeapFree(g_heap, 0, m_04);
        m_04 = NULL;
    }
}

struct s_GAM_rec24 {
    int v[6];
};

class c_GAM_rec24s {
public:
    void Set(unsigned int n, s_GAM_rec24 *src);     // 0x10127680

    unsigned char _00[0x300];
    unsigned int m_300;
    s_GAM_rec24 m_304[32];
};

// FUNCTION: GAME 0x10127680
void c_GAM_rec24s::Set(unsigned int n, s_GAM_rec24 *src)
{
    if (n > 32)
        n = 32;
    m_300 = n;
    if (n)
        memcpy(m_304, src, n * sizeof(s_GAM_rec24));
}

struct s_GAM_netOut {
    unsigned char *m_buf;
    int m_len;
    unsigned long _08;
    int m_reliable;
};

// FUNCTION: GAME 0x10162d00
int GAM_NetSend64(int code, int to, s_GAM_netOut *o)
{
    if (code == 0x100) {
        o->m_buf[0] = 0x64;
        GAM_1014b800(to, o->m_buf, o->m_len, o->m_reliable ? 1 : 4, 0);
    }
    return 1;
}

// FUNCTION: GAME 0x10065e50
void GAM_MenuCheck(HMENU menu, UINT item, int on)
{
    MENUITEMINFOA mi;
    mi.fState = on ? MFS_CHECKED : 0;
    mi.cbSize = sizeof(mi);
    mi.fMask = MIIM_STATE;
    SetMenuItemInfoA(menu, item, FALSE, &mi);
}

struct s_GAM_btree {
    unsigned long _00;
    s_GAM_btree *m_04;
    s_GAM_btree *m_08;
};

// FUNCTION: GAME 0x10056360
void GAM_FreeBTree(s_GAM_btree *n)
{
    if (n) {
        if (n->m_04)
            GAM_FreeBTree(n->m_04);
        if (n->m_08)
            GAM_FreeBTree(n->m_08);
        HeapFree(g_heap, 0, n);
    }
}

struct s_GAM_v3d {
    float x, y, z;
};

struct s_GAM_xf5c {
    unsigned char _00[0xc];
    s_GAM_v3d m_0c;
    s_GAM_v3d m_18;
};

class c_GAM_xfHold {
public:
    s_GAM_v3d GetA();                               // 0x1005e4e0
    s_GAM_v3d GetB();                               // 0x1005e520

    unsigned char _00[0x5c];
    s_GAM_xf5c *m_5c;
};

// FUNCTION: GAME 0x1005e4e0
s_GAM_v3d c_GAM_xfHold::GetA()
{
    s_GAM_v3d r;
    r.x = m_5c->m_0c.x;
    r.y = m_5c->m_0c.y;
    r.z = m_5c->m_0c.z;
    return r;
}

// FUNCTION: GAME 0x1005e520
s_GAM_v3d c_GAM_xfHold::GetB()
{
    s_GAM_v3d r;
    r.x = m_5c->m_18.x;
    r.y = m_5c->m_18.y;
    r.z = m_5c->m_18.z;
    return r;
}

class c_GAM_dlistF {
public:
    void FreeChain(s_GAM_dlnk *p);                  // 0x1005fe20
};

// FUNCTION: GAME 0x1005fe20
void c_GAM_dlistF::FreeChain(s_GAM_dlnk *p)
{
    if (p) {
        do {
            s_GAM_dlnk *n = p->m_next;
            if (p)
                HeapFree(g_heap, 0, p);
            p = n;
        } while (p);
    }
}

// GLOBAL: GAME 0x1054bae0
unsigned int g_1054bae0;

// FUNCTION: GAME 0x10085490
void GAM_ReadChk419()
{
    if (IsDlgButtonChecked(g_104f59b0, 0x419) == 1)
        g_1054bae0 |= 1;
    else
        g_1054bae0 &= ~1;
}

void GAM_10079ef0();                                // 0x10079ef0

// FUNCTION: GAME 0x10079f80
void GAM_BuildStaticBounds()
{
    BES_NOD_CreateStaticBounds_Init();
    BES_NOD_CreateStaticBounds(g_1022fc90);
    BES_NOD_CreateStaticBounds_Release();
    BES_NOD_ClearNoSenceStaticBounds(g_1022fc90);
    GAM_10079ef0();
}

// FUNCTION: GAME 0x1007c4d0
void GAM_1007c4d0(s_GAM_wnode *n)
{
    n->m_98 = 0;
    n->m_58 &= ~8;
    for (unsigned int i = 0; i < n->m_num; i++)
        GAM_1007c4d0((s_GAM_wnode *)n->m_kids[i]);
}

struct s_GAM_wbuf {
    unsigned long _00;
    unsigned int m_04;
};

// GLOBAL: GAME 0x1022fc68
s_GAM_wbuf *g_1022fc68;
// GLOBAL: GAME 0x102536e8
unsigned int g_102536e8;

// FUNCTION: GAME 0x1007c730
void GAM_FlushWBuf(FILE *fp)
{
    g_1022fc68->m_04 = g_102536e8;
    fwrite_safe(g_1022fc68, 1, g_102536e8, fp);
    g_102536e8 = 0;
}

class c_GAM_LevelScript {
public:
    void Message(int a, int b);                     // 0x100c5030
    void SceneInit();
    void LightStick_Used();
    void SceneRelease();
    void MusicDone(int a);
    int GetMusic(int a, int *out);
    int SpeachDone(struct s_GAM_spk *s, int a);
    int SpeachCheck(struct s_GAM_spk *s, int a);
    void LoudShot(struct s_GAM_spk *s, const c_Vector3 *pos);
    void SetTime(int a);
    int FlushEvents();
    void DoTick(float dt);
    void Save();
    void Load(char *buf, unsigned long &pos);
    inline void JustLoaded();

    int m_00;
    float m_04;
    float m_08;
    int m_0c;
    int m_10[64];
    int m_110[64];
};

struct s_GAM_lsMsg {
    int m_00;
    int _04[8];
};

inline void c_GAM_LevelScript::JustLoaded()
{
    if (m_00) {
        s_GAM_lsMsg m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 0xb;
        COM_EXCP_SetProc(0, 0x63d6ac);
        COM_EXCP_SetProc(7, 0x63d6ac);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6ad);
        COM_EXCP_SetProc(7, 0x63d6ad);
        if (!r)
            COM_message("c_GAM_LevelScript::JustLoaded: %s", SCR_GetExecError(m_00));
    }
}

// FUNCTION: GAME 0x100c5230
void c_GAM_LevelScript::SceneInit()
{
    if (m_00) {
        s_GAM_lsMsg m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 7;
        COM_EXCP_SetProc(0, 0x63d6aa);
        COM_EXCP_SetProc(7, 0x63d6aa);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6ab);
        COM_EXCP_SetProc(7, 0x63d6ab);
        if (!r)
            COM_message("c_GAM_LevelScript::SceneInit: %s", SCR_GetExecError(m_00));
    }
}

// FUNCTION: GAME 0x100c5360
void c_GAM_LevelScript::LightStick_Used()
{
    if (m_00) {
        s_GAM_lsMsg m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 13;
        COM_EXCP_SetProc(0, 0x63d6b0);
        COM_EXCP_SetProc(7, 0x63d6b0);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6b1);
        COM_EXCP_SetProc(7, 0x63d6b1);
        if (!r)
            COM_message("c_GAM_LevelScript::LightStick_Used: %s", SCR_GetExecError(m_00));
    }
}

// FUNCTION: GAME 0x100c54c0
void c_GAM_LevelScript::SceneRelease()
{
    if (m_00) {
        s_GAM_lsMsg m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 8;
        COM_EXCP_SetProc(0, 0x63d6b4);
        COM_EXCP_SetProc(7, 0x63d6b4);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6b5);
        COM_EXCP_SetProc(7, 0x63d6b5);
        if (!r)
            COM_message("c_GAM_LevelScript::SceneRelease: %s", SCR_GetExecError(m_00));
    }
}

// FUNCTION: GAME 0x100c52c0
void c_GAM_LevelScript::MusicDone(int a)
{
    if (m_00) {
        s_GAM_lsMsg m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 0xc;
        m._04[0] = a;
        COM_EXCP_SetProc(0, 0x63d6ae);
        COM_EXCP_SetProc(7, 0x63d6ae);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6af);
        COM_EXCP_SetProc(7, 0x63d6af);
        if (!r)
            COM_message("c_GAM_LevelScript::MusicDone: %s", SCR_GetExecError(m_00));
    }
}

// FUNCTION: GAME 0x100c53f0
int c_GAM_LevelScript::GetMusic(int a, int *out)
{
    if (!m_00)
        return 0;
    memset(out, 0, 0x20);
    s_GAM_lsMsg m;
    memset(&m, 0, sizeof(m));
    m.m_00 = 0xf;
    m._04[0] = a;
    m._04[1] = (int)out;
    m._04[2] = 0x12d687;
    COM_EXCP_SetProc(0, 0x63d72e);
    COM_EXCP_SetProc(7, 0x63d72e);
    void *r = SCR_ExecScript(m_00, &m);
    COM_EXCP_SetProc(0, 0x63d72f);
    COM_EXCP_SetProc(7, 0x63d72f);
    if (!r)
        COM_message("c_GAM_LevelScript::GetMusic: %s", SCR_GetExecError(m_00));
    if (m._04[2] == 0x12d687)
        COM_message("Missing SC_LEV_MES_GETMUSIC in level.c");
    return m._04[2];
}

struct s_GAM_spk {
    unsigned char _00[0x10c];
    int m_10c;
};

// FUNCTION: GAME 0x100c5550
int c_GAM_LevelScript::SpeachDone(s_GAM_spk *s, int a)
{
    if (!m_00)
        return 0;
    s_GAM_lsMsg m;
    m.m_00 = 5;
    m._04[0] = a;
    m._04[1] = s->m_10c;
    m._04[3] = 0;
    m._04[4] = 0;
    COM_EXCP_SetProc(0, 0x63d6b6);
    COM_EXCP_SetProc(7, 0x63d6b6);
    int *r = (int *)SCR_ExecScript(m_00, &m);
    COM_EXCP_SetProc(0, 0x63d6b7);
    COM_EXCP_SetProc(7, 0x63d6b7);
    if (!r) {
        COM_message("c_GAM_LevelScript::SpeachDone : %s", SCR_GetExecError(m_00));
        return 0;
    }
    return *r;
}

// FUNCTION: GAME 0x100c5610
int c_GAM_LevelScript::SpeachCheck(s_GAM_spk *s, int a)
{
    if (!m_00)
        return 0;
    s_GAM_lsMsg m;
    m.m_00 = 6;
    m._04[0] = a;
    m._04[1] = s->m_10c;
    m._04[3] = 0;
    m._04[4] = 0;
    COM_EXCP_SetProc(0, 0x63d6b8);
    COM_EXCP_SetProc(7, 0x63d6b8);
    int *r = (int *)SCR_ExecScript(m_00, &m);
    COM_EXCP_SetProc(0, 0x63d6b9);
    COM_EXCP_SetProc(7, 0x63d6b9);
    if (!r) {
        COM_message("c_GAM_LevelScript::SpeachDone : %s", SCR_GetExecError(m_00));
        return 0;
    }
    return *r ? m._04[2] : 0;
}

// FUNCTION: GAME 0x100c4f60
void c_GAM_LevelScript::LoudShot(s_GAM_spk *s, const c_Vector3 *pos)
{
    if (m_00) {
        s_GAM_lsMsg m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 0xa;
        if (s)
            m._04[0] = s->m_10c;
        else
            m._04[0] = 0;
        *(c_Vector3 *)&m._04[5] = *pos;
        COM_EXCP_SetProc(0, 0x63d6a4);
        COM_EXCP_SetProc(7, 0x63d6a4);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6a5);
        COM_EXCP_SetProc(7, 0x63d6a5);
        if (!r)
            COM_message("c_GAM_LevelScript::LoudShot : %s", SCR_GetExecError(m_00));
    }
}

// FUNCTION: GAME 0x100c5070
int c_GAM_LevelScript::FlushEvents()
{
    int ret = 0u < (unsigned int)m_0c;
    for (unsigned int i = 0; i < (unsigned int)m_0c; i++) {
        s_GAM_lsMsg m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 4;
        m._04[0] = m_10[i];
        m._04[1] = m_110[i];
        COM_EXCP_SetProc(0, 0x63d6a6);
        COM_EXCP_SetProc(7, 0x63d6a6);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6a7);
        COM_EXCP_SetProc(7, 0x63d6a7);
        if (!r)
            COM_message("c_GAM_PlScript::DoTick: SC_LEV_MES_EVENT: %s", SCR_GetExecError(m_00));
    }
    m_0c = 0;
    return ret;
}

// FUNCTION: GAME 0x100c4eb0
void c_GAM_LevelScript::SetTime(int a)
{
    if (m_00) {
        s_GAM_lsMsg m;
        *(float *)&m._04[3] = m_08 - m_04;
        m.m_00 = 2;
        m._04[0] = a;
        *(float *)&m._04[4] = m_08;
        COM_EXCP_SetProc(0, 0x9fbe2);
        COM_EXCP_SetProc(7, 0x9fbe2);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x9fbe3);
        COM_EXCP_SetProc(7, 0x9fbe3);
        if (!r)
            COM_message("c_GAM_LevelScript::SpeachDone : %s", SCR_GetExecError(m_00));
        m_04 = m_08 = *(float *)&m._04[4];
    }
}

// FUNCTION: GAME 0x100c5160
void c_GAM_LevelScript::DoTick(float dt)
{
    if (m_00) {
        FlushEvents();
        m_04 -= dt;
        if (m_04 < 0.0f) {
            s_GAM_lsMsg m;
            m.m_00 = 0;
            *(float *)&m._04[3] = m_08 - m_04;
            *(float *)&m._04[4] = m_08;
            COM_EXCP_SetProc(0, 0x63d6a8);
            COM_EXCP_SetProc(7, 0x63d6a8);
            void *r = SCR_ExecScript(m_00, &m);
            COM_EXCP_SetProc(0, 0x63d6a9);
            COM_EXCP_SetProc(7, 0x63d6a9);
            if (!r)
                COM_message("c_GAM_LevelScript::DoTick : %s", SCR_GetExecError(m_00));
            m_04 = m_08 = *(float *)&m._04[4];
        }
    }
}

// FUNCTION: GAME 0x100c5030
void c_GAM_LevelScript::Message(int a, int b)
{
    if (m_0c == 64) {
        COM_message("c_GAM_LevelScript::Message() failed - list full");
        return;
    }
    m_10[m_0c] = a;
    m_110[m_0c] = b;
    m_0c++;
}

struct s_GAM_e920 {
    void Func_100c71c0(void *owner, void *p);       // 0x100c71c0
    unsigned char _00[0x920];
};

struct s_GAM_e920Set {
    unsigned int m_num;
    s_GAM_e920 *m_items;
    unsigned char _08[0x14];
};

class c_GAM_e920Tab {
public:
    int Has(int side, unsigned int i);              // 0x100c5a70
    s_GAM_e920 *Get(int side, unsigned int i);      // 0x100c5dc0

    unsigned char _00[0x19c];
    s_GAM_e920Set m_sets[1];        // +0x19c
};

// FUNCTION: GAME 0x100c5a70
int c_GAM_e920Tab::Has(int side, unsigned int i)
{
    if (m_sets[side].m_num <= i)
        return 0;
    return &m_sets[side].m_items[i] != NULL;
}

// FUNCTION: GAME 0x100c5dc0
s_GAM_e920 *c_GAM_e920Tab::Get(int side, unsigned int i)
{
    if (i >= m_sets[side].m_num)
        return NULL;
    return &m_sets[side].m_items[i];
}

struct s_GAM_v4p {
    float x, y, z, w;
};

class c_GAM_ptQ {
public:
    int Peek(s_GAM_v3d *out);                       // 0x100c8530

    unsigned char _00[0x328];
    s_GAM_v4p m_pts[63];            // +0x328
    unsigned char _718[0xc];
    unsigned int m_724;
    unsigned int m_728;
};

// FUNCTION: GAME 0x100c8530
int c_GAM_ptQ::Peek(s_GAM_v3d *out)
{
    if (m_728 < m_724) {
        *out = *(s_GAM_v3d *)&m_pts[m_728];
        return 1;
    }
    return 0;
}

// GLOBAL: GAME 0x104f5ac8
unsigned int g_104f5ac8;

// FUNCTION: GAME 0x10085600
void GAM_ReadInt463()
{
    BOOL ok;
    unsigned int v = GetDlgItemInt(g_104f59b0, 0x463, &ok, FALSE);
    if (ok) {
        g_104f5ac8 = v;
        if (v < 8)
            return;
    }
    g_104f5ac8 = 0;
}

// GLOBAL: GAME 0x106a2c4c
void *g_106a2c4c;
// GLOBAL: GAME 0x1054cab8
int g_1054cab8;
// GLOBAL: GAME 0x1022db34
int g_1022db34;
// GLOBAL: GAME 0x10253270
int g_10253270;

// FUNCTION: GAME 0x1008a7b0
void GAM_1008a7b0()
{
    if (g_106a2c4c) {
        HeapFree(g_heap, 0, g_106a2c4c);
        g_106a2c4c = NULL;
    }
    g_1054cab8 = 0;
    g_1022db34 = 0;
    g_10253270 = 0;
}

class c_GAM_selSet {
public:
    void Add(s_GAM_hent *e);                        // 0x1004ac10
};

// GLOBAL: GAME 0x1022fc70
c_GAM_selSet g_1022fc70;

// FUNCTION: GAME 0x10088500
void c_GAM_hgrps::Apply(int idx)
{
    s_GAM_hgrp *g = &m_grps[idx];
    for (unsigned int i = 0; i < g->m_count; i++)
        g_1022fc70.Add(&g->m_ents[i]);
}

struct s_GAM_e158 {
    float m_f;
    unsigned char _04[0x154];
};

class c_GAM_e158Tab {
public:
    float GetCur();                                 // 0x10086bb0

    unsigned char _00[0x124];
    unsigned int m_124;
    unsigned char _128[0x14c];
    s_GAM_e158 m_ents[0x400];       // +0x274
};

// FUNCTION: GAME 0x10086bb0
float c_GAM_e158Tab::GetCur()
{
    if (m_124 < 0x400)
        return m_ents[m_124].m_f;
    return 1.0f;
}

struct s_GAM_lnode70 {
    unsigned char _00[0x68];
    unsigned int m_num;             // +0x68
    s_GAM_lnode70 **m_kids;           // +0x6c
    s_GAM_lnode70 *m_70;              // +0x70
};

void GAM_1008be50(s_GAM_lnode70 *a, s_GAM_lnode70 *b, int c); // 0x1008be50

// FUNCTION: GAME 0x1008abb0
void GAM_LinkSelf(s_GAM_lnode70 *n)
{
    if (n->m_70 != n)
        GAM_1008be50(n, n, 0);
    for (unsigned int i = 0; i < n->m_num; i++)
        GAM_LinkSelf(n->m_kids[i]);
}

// FUNCTION: GAME 0x100ea260
unsigned int GAM_TokLen(char *s)
{
    unsigned int i = 0;
    unsigned int n = GAM_StrLen(s);
    for (; i < n; i++) {
        char c = s[i];
        if (c == ' ' || c == '"' || c == ',' || c == ')')
            break;
    }
    return i;
}

struct s_GAM_q16 {
    int v[4];
};

class c_GAM_q16 {
public:
    void Rewind();                                  // 0x10102cf0
    int Remove(unsigned int i);                     // 0x10102a40

    s_GAM_q16 *m_00;
    unsigned int m_04;
    unsigned long _08;
    unsigned int m_0c;
};

// FUNCTION: GAME 0x10102cf0
void c_GAM_q16::Rewind()
{
    s_GAM_q16 t = m_00[m_0c];
    *m_00 = t;
    m_04 = 1;
    m_0c = 0;
}

float GAM_10023d50(float x);                        // 0x10023d50

// FUNCTION: GAME 0x1014b3c0
int GAM_AngleToByte(float a)
{
    a *= 0.15915494f;
    return (int)((a - GAM_10023d50(a)) * 256.0f);
}

// GLOBAL: GAME 0x106ad6c8
int g_106ad6c8;

void GAM_100cf210(s_NOD *n, int a);                 // 0x100cf210

// FUNCTION: GAME 0x100cf690
void GAM_100cf690()
{
    int save = g_106ad6c8;
    g_106ad6c8 = 0;
    GAM_100cf210(g_1022fc90, g_1020da78[0] != 0);
    g_106ad6c8 = save;
}

// GLOBAL: GAME 0x1071bbb4
int *g_1071bbb4;
// GLOBAL: GAME 0x1071bb8c
int *g_1071bb8c;

// FUNCTION: GAME 0x100e58c0
int GAM_100e58c0(int a, int b, int code, int v)
{
    int r = 0;
    switch (code) {
    case 0x6604:
        *g_1071bbb4 = 0x18;
        break;
    case 0x6605:
        *g_1071bbb4 = 5;
        *g_1071bb8c = v;
        r = 1;
        break;
    }
    return r;
}

// GLOBAL: GAME 0x102030f4
float g_102030f4 = 0.1f;
// GLOBAL: GAME 0x10203134
float g_10203134 = 0.8f;
// GLOBAL: GAME 0x106ad280
float g_106ad280;

// FUNCTION: GAME 0x100b4030
void GAM_100b4030()
{
    float t = g_10203134 * g_102030f4 * g_102030f4;
    g_106ad280 = (t + t) * 0.2f;
}

// GLOBAL: GAME 0x10203174
float g_10203174 = 0.2f;
// GLOBAL: GAME 0x102031c8
float g_102031c8 = 1.5f;
// GLOBAL: GAME 0x106ad240
float g_106ad240;

// FUNCTION: GAME 0x100b6c40
void GAM_100b6c40()
{
    float t = g_102031c8 * g_10203174 * g_10203174;
    g_106ad240 = (t + t) * 0.2f;
}

// GLOBAL: GAME 0x10203210
float g_10203210 = 0.15f;
// GLOBAL: GAME 0x10203264
float g_10203264 = 1.5f;
// GLOBAL: GAME 0x106ad1f0
float g_106ad1f0;

// FUNCTION: GAME 0x100b99b0
void GAM_100b99b0()
{
    float t = g_10203264 * g_10203210 * g_10203210;
    g_106ad1f0 = (t + t) * 0.2f;
}

class c_GAM_mat10 {
public:
    void SetPair(int i, int j, float v);            // 0x100c58f0

    float m[10][10];
};

// FUNCTION: GAME 0x100c58f0
void c_GAM_mat10::SetPair(int i, int j, float v)
{
    m[i][j] = v;
    m[j][i] = v;
}

// GLOBAL: GAME 0x106c4e38
int g_106c4e38;
char *GAM_10139390();                               // 0x10139390

static __forceinline void BuildLevelOct(int a, int flags)
{
    COL_BuildOCT_from_NOD_2(GAM_10139390(), 0, a, flags);
    COL_OCT_Fill_ColMats();
}

// FUNCTION: GAME 0x10079b90
void GAM_BuildOct(int a)
{
    BuildLevelOct(a, g_106c4e38);
}

class c_GAM_efe70 {
public:
    void Func_100efe70(int a, int b, int c, int d); // 0x100efe70
};

struct s_GAM_efArgs {
    c_GAM_efe70 *m_obj;
    int m_04;
    int m_08;
};

class c_GAM_efCall {
public:
    void Call(int a, int b, s_GAM_efArgs *p);       // 0x100eeb10
};

// FUNCTION: GAME 0x100eeb10
void c_GAM_efCall::Call(int a, int b, s_GAM_efArgs *p)
{
    p->m_obj->Func_100efe70(p->m_04, a, b, p->m_08);
}

struct s_GAM_e920Ref {
    unsigned long _00;
    int m_04;
};

class c_GAM_e920Own {
public:
    void Dispatch(s_GAM_e920Ref *r);                // 0x100c6f10

    unsigned char _00[0x10];
    s_GAM_e920 *m_10;
};

// FUNCTION: GAME 0x100c6f10
void c_GAM_e920Own::Dispatch(s_GAM_e920Ref *r)
{
    m_10[r->m_04].Func_100c71c0(this, r);
}

class c_GAM_ev12b {
public:
    void Func_10112310(int a, int b);               // 0x10112310
};

// FUNCTION: GAME 0x101122f0
int GAM_101122f0(int a, int b, c_GAM_ev12b *o)
{
    o->Func_10112310(a, b);
    return 1;
}

class c_GAM_d60 {
public:
    void Func_10103d60(int a, int b, int c, int d); // 0x10103d60
};

// FUNCTION: GAME 0x10103970
void GAM_10103970(int a, int b, int c, int d, c_GAM_d60 *o)
{
    o->Func_10103d60(a, b, c, d);
}

// GLOBAL: GAME 0x106a2cb0
int g_106a2cb0;

// FUNCTION: GAME 0x10037520
void GAM_10037520() { g_106a2cb0 = 0; }

// GLOBAL: GAME 0x106aa0c8
int g_106aa0c8;

// FUNCTION: GAME 0x10037560
void GAM_10037560() { g_106aa0c8 = 0; }

// GLOBAL: GAME 0x106ac564
float g_106ac564;
// GLOBAL: GAME 0x106ac568
float g_106ac568;
// GLOBAL: GAME 0x106ad288
float g_106ad288;

// FUNCTION: GAME 0x100b4060
void GAM_100b4060() { g_106ac564 = g_106ad280 * 9.424778f; }

// FUNCTION: GAME 0x100b6c70
void GAM_100b6c70() { g_106ac568 = g_106ad240 * 9.424778f; }

// FUNCTION: GAME 0x100b99e0
void GAM_100b99e0() { g_106ad288 = g_106ad1f0 * 9.424778f; }

// GLOBAL: GAME 0x10777738
int g_10777738;
// GLOBAL: GAME 0x10777854
unsigned int g_10777854;
// GLOBAL: GAME 0x10778164
unsigned int g_10778164;

void GAM_1013b0c0(char *msg);                       // 0x1013b0c0

struct s_GAM_fileHit {
    unsigned char _00[0x10];
    unsigned int m_size;
};

// FUNCTION: GAME 0x1013b470
void GAM_OnFileFound(int a, s_GAM_fileHit *f)
{
    g_10777738++;
    g_10777854 += f->m_size;
    if (g_10777854 > g_10778164 + 300000) {
        g_10778164 = g_10777854;
        GAM_1013b0c0("Searching files...");
    }
}

struct s_GAM_i3n {
    unsigned char _00[0x58];
    unsigned int m_58;
    unsigned char _5c[0xc];
    unsigned int m_num;             // +0x68
    s_GAM_i3n **m_kids;             // +0x6c
    unsigned long _70;
    s_GAM_i3n *m_74;                // +0x74
    unsigned char _78[8];
    I3D_obj *m_80;                  // +0x80
};

// FUNCTION: GAME 0x1008bc20
void GAM_CollectI3D(s_GAM_i3n *n, I3D_obj **out, int *cnt)
{
    unsigned int i;
again:
    i = 0;
next:
    if (i >= n->m_num)
        return;
    if (!(n->m_kids[i]->m_58 & 0x20)) {
        i++;
        goto next;
    }
    n = n->m_kids[i];
    n->m_80 = BES_CreateI3DObject_Instance(n->m_74->m_80, (s_NOD *)n);
    out[*cnt] = n->m_80;
    (*cnt)++;
    goto again;
}

#pragma pack(push, 1)
struct s_GAM_v3pk {
    float x, y, z;
};

struct s_GAM_pkt3v {
    char m_type;
    int m_id;
    int m_05;
    s_GAM_v3pk m_a;
    s_GAM_v3pk m_b;
    unsigned char _21[0x21];
};
#pragma pack(pop)

void GAM_101614f0(int a, void *p, int b, int c);    // 0x101614f0

// FUNCTION: GAME 0x101bd0c0
void SC_Item_Create2(int id, const s_GAM_v3pk *a, const s_GAM_v3pk *b)
{
    s_GAM_pkt3v p;
    memset(&p, 0, sizeof(p));
    p.m_id = id;
    p.m_a = *a;
    p.m_b = *b;
    GAM_101614f0(0, &p, 0, 0);
}

struct s_GAM_pe8 {
    void *m_00;
    void *m_04;
};

// GLOBAL: GAME 0x106ad2ac
s_GAM_pe8 *g_106ad2ac[1];
// GLOBAL: GAME 0x106c2be4
unsigned int g_106c2be4;
void GAM_10032ba0(void *p);                         // 0x10032ba0

// FUNCTION: GAME 0x100cfbd0
void GAM_FreePe8()
{
    for (unsigned int i = 0; i < g_106c2be4; i++) {
        s_GAM_pe8 *e = g_106ad2ac[i];
        if (e->m_00) {
            HeapFree(g_heap, 0, e->m_00);
            e->m_00 = NULL;
        }
        if (e->m_04) {
            GAM_10032ba0(e->m_04);
            e->m_04 = NULL;
        }
        if (g_106ad2ac[i]) {
            HeapFree(g_heap, 0, g_106ad2ac[i]);
            g_106ad2ac[i] = NULL;
        }
    }
    g_106c2be4 = 0;
}

struct s_GAM_txtSlot {
    unsigned long m_id;
    unsigned char _04[0x1c];
};

struct s_GAM_txtRow {
    s_GAM_txtSlot m_s[4];
};

struct s_GAM_txtGrp {
    s_GAM_txtRow m_r[2];
    unsigned char _100[0x14];
};

// GLOBAL: GAME 0x10829528
s_GAM_txtGrp g_10829528[1];

struct s_GAM_txtOut {
    int m_idx;
    int m_04;
    unsigned short *m_txt;
};

// FUNCTION: GAME 0x100d1b70
int GAM_GetTexts(int row, int grp, s_GAM_txtOut *out, unsigned int *cnt)
{
    unsigned short **p = &out->m_txt;
    unsigned int n = 0;
    for (unsigned int i = 0; i < 4; i++) {
        s_GAM_txtSlot *s = &g_10829528[grp].m_r[row].m_s[i];
        if (s->m_id) {
            if (out && n < *cnt) {
                ((int *)p)[-2] = i;
                ((int *)p)[-1] = 0;
                *p = WTXT_Get(s->m_id);
            }
            n++;
            p += 3;
        }
    }
    if (n > *cnt) {
        *cnt = n;
        return 0;
    }
    *cnt = n;
    return 1;
}

class c_GAM_scnObj {
public:
    void Release();                                 // 0x100ca440

    unsigned char _00[8];
    void *m_08;
    s_NOD *m_0c;
    s_NOD *m_10;
    unsigned char _14[0x14];
    int m_28;
};

// FUNCTION: GAME 0x100ca440
void c_GAM_scnObj::Release()
{
    if (m_0c) {
        XBES_Remove_Scene(m_0c);
        BES_ReleaseNOD(m_0c);
        m_0c = NULL;
    }
    if (m_10) {
        XBES_Remove_Scene(m_10);
        BES_ReleaseNOD(m_10);
        m_10 = NULL;
    }
    if (m_28) {
        SCR_DeleteScript(m_28);
        SCR_MakeException(0, 0x10001, m_28, 0);
        m_28 = 0;
    }
    if (m_08) {
        HeapFree(g_heap, 0, m_08);
        m_08 = NULL;
    }
}

struct s_GAM_snd14 {
    s_GAM_v3p m_pos;
    float m_f;
    int m_a;
};

class c_GAM_sndList {
public:
    void Add(int a, s_GAM_v3p *pos, float f);       // 0x100d0530

    unsigned char _00[0x24];
    int m_24;
    s_GAM_snd14 m_e[1];
};

// FUNCTION: GAME 0x100d0530
void c_GAM_sndList::Add(int a, s_GAM_v3p *pos, float f)
{
    m_e[m_24].m_pos = *pos;
    SNDS_PlaySound(0, 0x256, COM_SndCtrl_Create(&pos, 1, 0), 1, 0, 0x80004000, 0, 0);
    m_e[m_24].m_f = f;
    m_e[m_24].m_a = a;
    m_24++;
}


// FUNCTION: GAME 0x10102a40
int c_GAM_q16::Remove(unsigned int i)
{
    unsigned int n = m_04;
    if (!n)
        return 0xc;
    if (i >= n)
        return 0xd;
    if (m_0c == i)
        return 0x10;
    if (m_0c > i)
        m_0c--;
    unsigned int sz = (n - (i + 1)) * sizeof(s_GAM_q16);
    if (sz)
        GAM_CopyMem(&m_00[i], &m_00[i + 1], sz);
    m_04--;
    return 0;
}

// FUNCTION: GAME 0x101b8eb0
int SC_IsNear3D(const c_Vector3 *a, const c_Vector3 *b, float r)
{
    c_Vector3 t = *b;
    float dx = a->x - t.x;
    float dy = a->y - t.y;
    float dz = a->z - t.z;
    return dz * dz + dy * dy + dx * dx < r * r;
}

struct s_GAM_sndPP {
    int m_00;
    int m_04;
};

class c_GAM_music {
public:
    int Play(int ms);                               // 0x10110f00

    unsigned char _00[0xc];
    unsigned long m_0c;
    unsigned long _10;
    int m_14;
    int m_18;
};

// FUNCTION: GAME 0x10110f00
int c_GAM_music::Play(int ms)
{
    if (m_18)
        return 0;

    int result = 1;
    if (ms) {
        s_GAM_sndPP pp;
        GAM_ZeroMem(&pp, sizeof(pp));
        pp.m_04 = ms;
        pp.m_00 = 0;
        SNDS_Player_SetParams(m_0c, (s_SNDS_PlayerParams *)&pp);
        m_14 = GAM_10023a30() + ms;
    } else {
        SNDS_Player_Stop(m_0c);
        m_18 = 1;
    }
    return result;
}

// FUNCTION: GAME 0x101b97b0
void SC_DoExplosion(s_GAM_v3m *pos, int a)
{
    if (g_107c0fa0) {
        GAM_10161b30(*g_107c0fa0, pos, a, 0, 0);
        return;
    }
    s_GAM_msgExpl m;
    m.m_00 = 0x46;
    m.m_01 = *pos;
    m.m_0d = a;
    m.m_11 = 0;
    m.m_15 = 0;
    GAM_10161d70(&m);
}

struct s_GAM_camState {
    void *m_vt;
    int m_mode;                     // +0x04
    unsigned char _08[0x10];
    float m_18;                     // +0x18
    int m_1c;                       // +0x1c
    unsigned char _20[0x38];
    s_GAM_v3m m_58;                 // +0x58
    unsigned char _64[0x24];
    int m_88;                       // +0x88
    float m_8c;                     // +0x8c
    unsigned char _90[0xc];
    float m_9c;                     // +0x9c
};

struct s_GAM_camSrc {
    s_GAM_v3m m_pos;                // +0x00
    unsigned char _0c[0x18];
    float m_dir[3];                 // +0x24
};

extern s_GAM_camState g_10778120;
extern s_GAM_camSrc g_10800a38;
extern float g_10777648;
void GAM_1012e880(int a);                           // 0x1012e880

// FUNCTION: GAME 0x10131410
void GAM_CamToSpectator()
{
    g_10778120.m_88 = 1;
    g_10778120.m_8c = 3.0f;
    if (g_10778120.m_mode != 4) {
        COM_SPO_CameraTeleported();
        g_10778120.m_mode = 4;
    }
    g_10778120.m_1c = *g_107c0fa0;
    g_10778120.m_18 = 2.0f;
    GAM_1012e880(0);
    g_10778120.m_58 = g_10800a38.m_pos;
    g_10778120.m_9c = -(float)atan2(g_10800a38.m_dir[0], g_10800a38.m_dir[1]);
    g_10777648 = -(float)atan2(g_10800a38.m_dir[2],
        sqrt(g_10800a38.m_dir[0] * g_10800a38.m_dir[0] + g_10800a38.m_dir[1] * g_10800a38.m_dir[1]));
}

static inline void GAM_Cross(const c_Vector3 &a, c_Vector3 v, float &x, float &y, float &z)
{
    x = v.z * a.y - v.y * a.z;
    y = v.x * a.z - v.z * a.x;
    z = v.y * a.x - v.x * a.y;
}

// FUNCTION: GAME 0x1012ce30
int GAM_MatFromDirUpT(const c_Vector3 *a, const c_Vector3 *b, float *f)
{
    c_Vector3 v = *b;
    float x = v.z * a->y - v.y * a->z;
    float y = v.x * a->z - v.z * a->x;
    v.z = v.y * a->x - v.x * a->y;
    f[0] = x;
    f[1] = a->x;
    f[2] = b->x;
    f[3] = 0.0f;
    f[4] = y;
    f[5] = a->y;
    f[6] = b->y;
    f[7] = 0.0f;
    f[8] = v.z;
    f[9] = a->z;
    f[10] = b->z;
    f[11] = 0.0f;
    f[12] = 0.0f;
    f[13] = 0.0f;
    f[14] = 0.0f;
    f[15] = 1.0f;
    return 0;
}

// FUNCTION: GAME 0x1012db90
int GAM_MatFromDirUp(const c_Vector3 *a, const c_Vector3 *b, float *f)
{
    c_Vector3 v = *b;
    float x = v.z * a->y - v.y * a->z;
    float y = v.x * a->z - v.z * a->x;
    v.z = v.y * a->x - v.x * a->y;
    f[0] = x;
    f[1] = y;
    f[2] = v.z;
    f[3] = 0.0f;
    f[4] = a->x;
    f[5] = a->y;
    f[6] = a->z;
    f[7] = 0.0f;
    f[8] = b->x;
    f[9] = b->y;
    f[10] = b->z;
    f[11] = 0.0f;
    f[12] = 0.0f;
    f[13] = 0.0f;
    f[14] = 0.0f;
    f[15] = 1.0f;
    return 0;
}

typedef void (*t_GAM_findCb)(const char *dir, struct _finddata_t *fd);

// FUNCTION: GAME 0x1013b4b0
void GAM_FindFilesRec(const char *dir, const char *mask, t_GAM_findCb cb)
{
    char path[0x100];
    char sub[0x100];
    struct _finddata_t fd;
    long h;
    sprintf(path, "%s\\%s", dir, mask);
    h = _findfirst(path, &fd);
    if (h == -1)
        return;
    do {
        if (fd.name[0] != '.') {
            if (fd.attrib & _A_SUBDIR) {
                sprintf(sub, "%s\\%s", dir, fd.name);
                GAM_FindFilesRec(sub, mask, cb);
            } else {
                cb(dir, &fd);
            }
        }
    } while (_findnext(h, &fd) != -1);
    _findclose(h);
}

// FUNCTION: GAME 0x101506e0
void GAM_SanitizePlayerName(char *s)
{
    COM_TXT_CutSpacesOnBegining(s);
    COM_TXT_CutSpacesAtEnd(s);
    unsigned int len = strlen(s) + 1;
    int i = 0;
    while (s[i]) {
        if (s[i] < 0x20 || s[i] > 0x7d || s[i] == '\\' || s[i] == '`') {
            memcpy(&s[i], &s[i + 1], len - i);
        } else {
            i++;
        }
    }
    if (!*s)
        strcpy(s, "Player");
}

struct s_GAM_hp2d0 {
    int _00;
    int _04;
    int m_08;
};

struct s_GAM_mpSt {
    unsigned char _00[0x2d0];
    s_GAM_hp2d0 *m_2d0;
};

class c_GAM_mpPl3 {
public:
    void Func_101631a0(float a, int id, int b, int c, int d); // 0x101631a0

    int m_00;
    unsigned char _04[0xf0];
    s_GAM_mpSt *m_f4;
};

#pragma pack(push, 1)
struct s_GAM_msg1c {
    char m_00;
    int m_01;
};
#pragma pack(pop)

extern s_GAM_msg1c g_107c0d28;

class c_GAM_idRef {
public:
    void Kill(int a);                               // 0x101575b0

    int m_id;
};

// FUNCTION: GAME 0x101575b0
void c_GAM_idRef::Kill(int a)
{
    int id = m_id;
    unsigned int i;
    for (i = 0; i < 64; i++) {
        if (g_107ae9c8[i] && *(int *)g_107ae9c8[i] == id)
            goto found;
    }
    return;
found:
    c_GAM_mpPl3 *p = (c_GAM_mpPl3 *)g_107ae9c8[i];
    if (p && p->m_f4) {
        p->Func_101631a0(999999.0f, id, 0, 0, 0);
        g_107c0d28.m_00 = 0x1c;
        g_107c0d28.m_01 = p->m_f4->m_2d0->m_08;
        GAM_1014b800(id, &g_107c0d28, 5, 1, 0);
    }
}

class c_GAM_mapRec {
public:
    void Read(FILE *f);                             // 0x101411e0
    void Write(FILE *f);                            // 0x101412c0

    char *m_00;
    int _04;
    char m_08[0x10];
    char *m_18;
    int m_1c;
};

// FUNCTION: GAME 0x101411e0
void c_GAM_mapRec::Read(FILE *f)
{
    unsigned int len = 0;
    fread(&len, 1, 1, f);
    if (len) {
        m_00 = (char *)HeapAlloc(g_heap, 0, len + 1);
        fread(m_00, len, 1, f);
        m_00[len] = 0;
    } else {
        m_00 = 0;
    }
    fread(&len, 1, 1, f);
    if (len) {
        m_18 = (char *)HeapAlloc(g_heap, 0, len + 1);
        fread(m_18, len, 1, f);
        m_18[len] = 0;
    } else {
        m_18 = 0;
    }
    fread(m_08, 1, 0x10, f);
    fread(&m_1c, 1, 4, f);
}

// FUNCTION: GAME 0x101412c0
void c_GAM_mapRec::Write(FILE *f)
{
    unsigned int len;
    if (m_00)
        len = strlen(m_00);
    else
        len = 0;
    fwrite(&len, 1, 1, f);
    if (len > 0)
        fwrite(m_00, 1, len, f);
    if (m_18)
        len = strlen(m_18);
    else
        len = 0;
    fwrite(&len, 1, 1, f);
    if (len > 0)
        fwrite(m_18, 1, len, f);
    fwrite(m_08, 1, 0x10, f);
    fwrite(&m_1c, 1, 4, f);
}

// FUNCTION: GAME 0x101414d0
void c_GAM_banList::Save()
{
    COM_CreateDirForFile("cfg\\ban2.dat");
    SetFileAttributesA("cfg\\ban2.dat", 0x80);
    FILE *f = fopen("cfg\\ban2.dat", "wb");
    if (f) {
        fwrite(&m_04, 1, 4, f);
        for (unsigned int i = 0; i < m_04; i++)
            m_08[i].Save(f);
        fclose(f);
    }
    m_04 = 0;
    if (m_08) {
        HeapFree(g_heap, 0, m_08);
        m_08 = 0;
    }
}

// FUNCTION: GAME 0x10141420
void c_GAM_banList::Clear(int save)
{
    m_04 = 0;
    if (m_08) {
        HeapFree(g_heap, 0, m_08);
        m_08 = 0;
    }
    if (!save)
        return;
    COM_CreateDirForFile("cfg\\ban2.dat");
    SetFileAttributesA("cfg\\ban2.dat", 0x80);
    FILE *f = fopen("cfg\\ban2.dat", "wb");
    if (f) {
        fwrite(&m_04, 1, 4, f);
        for (unsigned int i = 0; i < m_04; i++)
            m_08[i].Save(f);
        fclose(f);
    }
}

struct s_GAM_cbMsg {
    int m_type;
    int m_val;
    int _08[8];
};

class c_GAM_cbHook {
public:
    void Fire(int v);                               // 0x10111a20

    int _00;
    unsigned char m_04;
    unsigned char _05[7];
    void (*m_0c)(s_GAM_cbMsg *msg);
};

// STUB: GAME 0x10111a20 v is reloaded from the stack for each message; it matched only with an uninitialised local
void c_GAM_cbHook::Fire(int v)
{
    s_GAM_cbMsg msg;
    if (!m_0c)
        return;
    COM_EXCP_SetProc(0, 0x14c5c1b5);
    if (m_04 & 1) {
        msg.m_type = 2;
        msg.m_val = v;
        m_0c(&msg);
    }
    COM_EXCP_SetProc(0, 0x14c5c1b6);
    if (m_04 & 2) {
        msg.m_type = 3;
        msg.m_val = v;
        m_0c(&msg);
    }
    COM_EXCP_SetProc(0, 0x14c5c1b7);
}

struct s_GAM_rc16 {
    int l, t, r, b;
};

class c_GAM_surf1c {
public:
    void Set14(int v);                              // 0x100060f0
    int Func_10005b00(int a, int b, int c, int d);  // 0x10005b00
};

class c_GAM_panelF4 {
public:
    void Func_10001a20(s_GAM_rc16 *r);              // 0x10001a20
    void Func_1001c5f0();                           // 0x1001c5f0
    void Func_1001c690();                           // 0x1001c690
    void Layout();                                  // 0x1001c120

    unsigned char _00[0x14];
    int m_14;
    int m_18;
    c_GAM_surf1c *m_1c;
    unsigned char _20[0x30];
    int m_50;
    unsigned char _54[0xa0];
    int m_f4;
};

// FUNCTION: GAME 0x1001c120
void c_GAM_panelF4::Layout()
{
    m_1c->Set14(m_50);
    m_1c->Func_10005b00(0, 0, m_14, m_18);
    switch (m_f4) {
    case 1:
        Func_1001c5f0();
        break;
    case 2:
        Func_1001c690();
        break;
    }
    s_GAM_rc16 r;
    r.l = 0;
    r.t = 0;
    r.r = m_14;
    r.b = m_18;
    Func_10001a20(&r);
}

struct s_GAM_nodT {
    unsigned char _00[0x68];
    unsigned int m_68;
    s_GAM_nodT **m_6c;
    unsigned char _70[0xc];
    int m_7c;
};

struct s_GAM_nodLst {
    s_GAM_nodT *m_nod;
    int m_04;
    s_GAM_nodLst *m_next;
};

// FUNCTION: GAME 0x100399b0
s_GAM_nodLst *GAM_CollectNods13(s_GAM_nodT *n)
{
    if (!n)
        n = (s_GAM_nodT *)g_1022fc90;
    s_GAM_nodLst *l;
    if (n->m_7c == 0xd) {
        l = (s_GAM_nodLst *)HeapAlloc(g_heap, 0, 0xc);
        l->m_nod = n;
        l->m_04 = 0;
        l->m_next = 0;
    } else {
        l = 0;
    }
    for (unsigned int i = 0; i < n->m_68; i++) {
        if (n->m_6c[i]) {
            s_GAM_nodLst *c = GAM_CollectNods13(n->m_6c[i]);
            if (c) {
                s_GAM_nodLst *t = c;
                while (t->m_next)
                    t = t->m_next;
                t->m_next = l;
                l = c;
            }
        }
    }
    return l;
}

class c_GAM_wFlags {
public:
    void SetFlag(unsigned int f);                   // 0x100018f0
    void ClrFlag(unsigned int f);                   // 0x10001950
};

struct s_GAM_lbItem {
    int _00;
    int _04;
    c_GAM_wFlags *m_08;
};

class c_GAM_listBox {
public:
    int Select(unsigned int idx, int on);           // 0x100ea9b0
    s_GAM_lbItem *Get(unsigned int idx)
    {
        if (idx >= m_10)
            return 0;
        return m_08[idx];
    }

    int _00;
    int _04;
    s_GAM_lbItem **m_08;
    int _0c;
    unsigned int m_10;
};

// FUNCTION: GAME 0x100ea9b0
int c_GAM_listBox::Select(unsigned int idx, int on)
{
    if (idx >= m_10)
        return 0;

    if (on) {
        Get(idx)->m_08->SetFlag(0x20);
        Get(idx)->m_08->ClrFlag(0x400);
    } else {
        Get(idx)->m_08->ClrFlag(0x20);
        Get(idx)->m_08->ClrFlag(0x400);
    }
    return 1;
}

void GAM_MusicPause(int resume);                    // 0x100e3c60

struct s_GAM_rc4 {
    int a, b, c, d;
};

struct s_GAM_dlgDef {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    s_GAM_rc4 *m_10;
    int _14;
    int m_18;
};

class c_GAM_dlgRun;
void GAM_100ee1f0();                                // 0x100ee1f0

// GLOBAL: GAME 0x1071c120
c_GAM_dlgRun *g_1071c120;

class c_GAM_dlgRun {
public:
    c_GAM_dlgRun *Init(s_GAM_dlgDef *d);            // 0x100ee520

    int m_00, m_04, m_08, m_0c, m_10, m_14, m_18;
    s_GAM_rc4 m_1c;
    int m_2c, m_30, m_34, m_38, m_3c;
};

// FUNCTION: GAME 0x100ee520
c_GAM_dlgRun *c_GAM_dlgRun::Init(s_GAM_dlgDef *d)
{
    GAM_MusicPause(0);
    m_00 = d->m_08;
    m_04 = d->m_0c;
    m_2c = d->m_00;
    m_3c = d->m_04;
    m_1c = *d->m_10;
    m_38 = d->m_18;
    m_08 = 0;
    m_0c = 0;
    m_14 = 0;
    m_10 = 0;
    m_18 = 0;
    m_30 = 0;
    m_34 = 0;
    GAM_100ee1f0();
    g_1071c120 = this;
    return this;
}

class c_GAM_vobj80 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void Get(int what, float *out);
};

struct s_GAM_obj80 {
    unsigned char _00[0x80];
    c_GAM_vobj80 *m_80;
};

struct s_GAM_pair8 {
    int _00;
    s_GAM_obj80 *m_04;
};

class c_GAM_multiSel {
public:
    float CommonAxis(int axis);                     // 0x1004b370

    unsigned char _00[0x2c];
    s_GAM_pair8 *m_2c;
    unsigned int m_30;
};

// FUNCTION: GAME 0x1004b370
float c_GAM_multiSel::CommonAxis(int axis)
{
    float r;
    for (unsigned int i = 0; i < m_30; i++) {
        s_GAM_obj80 *o = m_2c[i].m_04;
        if (o) {
            float v[3];
            o->m_80->Get(6, v);
            if (i == 0)
                r = v[axis];
            else if (fabs(r - v[axis]) > 0.01)
                return 0.0f;
        }
    }
    return r;
}

struct s_GAM_selSt {
    int m_00;
    int m_04;
    int *m_08;
};

class c_GAM_selBox {
public:
    void Apply(s_GAM_selSt *s);                     // 0x1000bb80
    int Init(s_GAM_selSt *cnt, s_GAM_selSt *s);     // 0x1000b940

    unsigned char _00[0xf8];
    unsigned int m_f8;
    unsigned char _fc[8];
    int m_104;
    int m_108;
    int *m_10c;
    int *m_110;
};

// FUNCTION: GAME 0x1000b940
int c_GAM_selBox::Init(s_GAM_selSt *cnt, s_GAM_selSt *s)
{
    if (!cnt->m_00)
        return 0;
    m_10c = (int *)HeapAlloc(g_heap, 0, cnt->m_00 << 2);
    m_110 = (int *)HeapAlloc(g_heap, 0, cnt->m_00 << 2);
    GAM_ZeroMem(m_10c, cnt->m_00 << 2);
    GAM_ZeroMem(m_110, cnt->m_00 << 2);
    m_f8 = cnt->m_00;
    Apply(s);
    return 1;
}

void GAM_10004a40();                                // 0x10004a40
void GAM_100131e0();                                // 0x100131e0

class c_GAM_ref8b {
public:
    void Release();                                 // 0x100054f0
};
int GAM_100896b0(unsigned long magic);             // 0x100896b0

struct s_GAM_guiRoot {
    int m_00;
    void *m_04;
    unsigned char _08[0x8c];
    c_GAM_ref8b *m_94;
    c_GAM_ref8b *m_98;
    int _9c;
    int m_a0;
};

// GLOBAL: GAME 0x1021e8f0
s_GAM_guiRoot *g_1021e8f0;
// GLOBAL: GAME 0x1021e8f4
int g_1021e8f4;

// FUNCTION: GAME 0x100011b0
void GAM_GuiShutdown()
{
    if (!g_1021e8f4)
        return;
    s_GAM_guiRoot *p = g_1021e8f0;
    if (p) {
        GAM_10023cb0(p->m_00, 1, 0);
        GAM_10023cb0(p->m_a0, 1, 0);
        if (p->m_04) {
            HeapFree(g_heap, 0, p->m_04);
            p->m_04 = 0;
        }
        if (p->m_94)
            p->m_94->Release();
        if (p->m_98)
            p->m_98->Release();
        delete p;
        g_1021e8f0 = 0;
    }
    GAM_100896b0(0x88447373);
    GAM_10004a40();
    GAM_100131e0();
    g_1021e8f4 = 0;
}

int GAM_DecodeSigned7(unsigned long v);             // 0x100012b0

struct s_GAM_sl6v {
    int m_00;
    int m_04;
    float m_08;
    int m_0c, m_10, m_14;
};

class c_GAM_sl6b {
public:
    void Set(s_GAM_sl6v *o);                        // 0x10014760
    void Get(s_GAM_sl6v *o);                        // 0x10014830
};

class c_GAM_scrollWnd {
public:
    void MarkDirty();                               // 0x10003170
    void OnMsg(int code, int a, unsigned long b, int c); // 0x100040d0

    unsigned char _00[0xf4];
    c_GAM_sl6b *m_f4;
    int _f8;
    int m_fc;
    unsigned char _100[0x10];
    int m_110;
};

// FUNCTION: GAME 0x100040d0
void c_GAM_scrollWnd::OnMsg(int code, int a, unsigned long b, int c)
{
    if (code == 8 && m_f4) {
        s_GAM_sl6v o;
        m_f4->Get(&o);
        float old = o.m_08;
        int d = GAM_DecodeSigned7(b) * m_110;
        o.m_08 -= d;
        m_f4->Set(&o);
        m_f4->Get(&o);
        if (o.m_08 != old) {
            m_fc = (int)o.m_08;
            MarkDirty();
        }
    }
}

void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0

class c_GAM_wtextBuf {
public:
    int Resize(unsigned int n);                     // 0x1000c240

    unsigned char _00[0xf0];
    unsigned short *m_f0;
    unsigned int m_f4;
    unsigned char _f8[0xc];
    unsigned int m_104;
};

// FUNCTION: GAME 0x1000c240
int c_GAM_wtextBuf::Resize(unsigned int n)
{
    unsigned short *b = (unsigned short *)HeapAlloc(g_heap, 0, n * 2);
    if (!b)
        return 0;
    GAM_ZeroMem(b, n * 2);
    GAM_CopyMem(b, m_f0, m_104 > n ? n * 2 : m_104 * 2);
    if (m_f0) {
        HeapFree(g_heap, 0, m_f0);
        m_f0 = 0;
    }
    m_f0 = b;
    m_f4 = n;
    if (n < m_104)
        m_104 = n;
    return 1;
}

// FUNCTION: GAME 0x1000b260
unsigned int c_GAM_combo::AddItemA(int a)
{
    c_GAM_listInner *in = m_f8;
    unsigned int rows = in->Func_1000dc90() + 1;
    if (rows > m_104)
        rows = m_104;
    if (!rows)
        rows = 1;
    int w, h;
    in->GetSize(&w, &h);
    h = in->Func_1000e250() * rows + 1;
    in->SetSize(w, h);
    unsigned int r = m_f8->Func_1000e5b0(a);
    unsigned int i = m_108;
    if (i != 0xeeeeeeee && r <= i) {
        Func_1000b440(i, 0);
        Func_1000b440(i + 1, 1);
    }
    return r;
}

// FUNCTION: GAME 0x1000b300
unsigned int c_GAM_combo::AddItemB(int a)
{
    c_GAM_listInner *in = m_f8;
    unsigned int rows = in->Func_1000dc90() + 1;
    if (rows > m_104)
        rows = m_104;
    if (!rows)
        rows = 1;
    int w, h;
    in->GetSize(&w, &h);
    h = in->Func_1000e250() * rows + 1;
    in->SetSize(w, h);
    unsigned int r = m_f8->Func_1000e610(a);
    unsigned int i = m_108;
    if (i != 0xeeeeeeee && r <= i) {
        Func_1000b440(i, 0);
        Func_1000b440(i + 1, 1);
    }
    return r;
}

class c_GAM_ref8c {
public:
    void Release();                                 // 0x100054f0
};

struct s_GAM_gcell {
    unsigned char _00[0x14];
    c_GAM_ref8c **m_14;
    int _18;
    unsigned int m_1c;
};

struct s_GAM_grow {
    s_GAM_gcell **m_00;
};

class c_GAM_grid {
public:
    void MarkDirty();                               // 0x10003170
    int ClearCell(unsigned int r, unsigned int c, unsigned int k); // 0x10017d60

    unsigned char _00[0x110];
    s_GAM_grow **m_110;
    int _114;
    unsigned int m_118;
    unsigned char _11c[8];
    unsigned int m_124;
};

// FUNCTION: GAME 0x10017d60
int c_GAM_grid::ClearCell(unsigned int r, unsigned int c, unsigned int k)
{
    if (r >= m_118 || c >= m_124)
        return 0;
    s_GAM_gcell *cell = m_110[r]->m_00[c];
    if (k >= cell->m_1c)
        return 0;
    if (!cell->m_14[k])
        return 1;
    cell->m_14[k]->Release();
    m_110[r]->m_00[c]->m_14[k] = 0;
    MarkDirty();
    return 1;
}

class c_GAM_slWnd {
public:
    void MarkDirty();                               // 0x10003170
    void Send(int msg, int a, int b);               // 0x100027c0

    unsigned char _00[0x18];
    unsigned int m_18;
    unsigned char _1c[0xdc];
    int m_f8;
    unsigned int m_fc;
    unsigned int m_100;
};

// FUNCTION: GAME 0x100196d0
int GAM_SliderCb(int a, c_GAM_slWnd *w, int msg, int v)
{
    int r = 1;
    switch (msg) {
    case 0x401:
        w->m_f8 = v;
        w->MarkDirty();
        w->Send(0x604, w->m_f8, (w->m_18 - w->m_fc) / (w->m_100 + 2));
        break;
    case 0x402:
        w->m_f8 = v;
        w->MarkDirty();
        w->Send(0x604, w->m_f8, (w->m_18 - w->m_fc) / (w->m_100 + 2));
        break;
    default:
        r = 0;
    }
    return r;
}

class c_GAM_font {
public:
    int Func_10007680(int a, int b, int c);         // 0x10007680
    void Release();                                 // 0x100054f0
};

class c_GAM_res20 {
public:
    int Func_10003320(int id, c_GAM_font **out);    // 0x10003320
};

class c_GAM_editW {
public:
    int MeasureTo(unsigned int idx, int *out);      // 0x1000d4d0

    unsigned char _00[0x20];
    c_GAM_res20 *m_20;
    unsigned char _24[0xcc];
    unsigned short *m_f0;
    unsigned char _f4[0x10];
    unsigned int m_104;
};

// FUNCTION: GAME 0x1000d4d0
int c_GAM_editW::MeasureTo(unsigned int idx, int *out)
{
    if (!m_f0 || !out || idx > m_104)
        return 0;
    c_GAM_font *f;
    if (m_20->Func_10003320(0x11, &f))
        return 0;
    unsigned short save = m_f0[idx];
    m_f0[idx] = 0;
    out[0] = 0;
    out[1] = 0;
    f->Func_10007680((int)m_f0, (int)out, 0);
    m_f0[idx] = save;
    f->Release();
    return 1;
}

void GAM_MoveMemBack(void *dst, const void *src, unsigned int n); // 0x100231e0

class c_GAM_str8 {
public:
    c_GAM_str8 &Assign(const c_GAM_str8 *o);        // 0x10003ed0
    int m_00;
    int m_04;
};

struct s_GAM_el16 {
    int m_00;
    int m_04;
    c_GAM_str8 m_08;
};

class c_GAM_arr16 {
public:
    int Grow(unsigned int n, int keep);             // 0x10019800
    unsigned int Insert(s_GAM_el16 *e, unsigned int i); // 0x10019770

    s_GAM_el16 *m_00;
    unsigned int m_04;
    unsigned int m_08;
};

// FUNCTION: GAME 0x10019770
unsigned int c_GAM_arr16::Insert(s_GAM_el16 *e, unsigned int i)
{
    if (i > m_08)
        return 0;
    if (m_08 >= m_04 && !Grow(m_04 + 0x40, 1))
        return 0;
    GAM_MoveMemBack(&m_00[i + 1], &m_00[i], (m_08 - i) * sizeof(s_GAM_el16));
    s_GAM_el16 *d = &m_00[i];
    d->m_00 = e->m_00;
    d->m_04 = e->m_04;
    d->m_08.Assign(&e->m_08);
    return ++m_08;
}

class c_GAM_ptrArr {
public:
    int Resize(unsigned int n, int keep);           // 0x10019990

    int *m_00;
    unsigned int m_04;
    unsigned int m_08;
};

// FUNCTION: GAME 0x10019990
int c_GAM_ptrArr::Resize(unsigned int n, int keep)
{
    if (n == m_04) {
        if (!keep)
            m_08 = 0;
        return 1;
    }
    int *p;
    if (n) {
        p = (int *)operator new(n * 4 + 4);
        if (!p)
            return 0;
        if (keep) {
            int c = n < m_04 ? n : m_04;
            for (int i = 0; i < c; i++)
                p[i] = m_00[i];
            if (m_08 > n)
                m_08 = n;
        } else {
            m_08 = 0;
        }
    } else {
        p = 0;
    }
    operator delete(m_00);
    m_04 = n;
    m_00 = p;
    return 1;
}

struct s_GAM_fnt18 {
    unsigned char _00[0x18];
    int m_18;
};

class c_GAM_lbInner {
public:
    int SwapF0(int v);                              // 0x1000dc60
    int GetF0();                                    // 0x1000dc80
    s_GAM_fnt18 *Func_1000e120();                   // 0x1000e120
    void Set110(int v);                             // 0x1000ee40
    void Func_1000ee50(int a);                      // 0x1000ee50
    void Func_1000ee70(int a);                      // 0x1000ee70
};

struct s_GAM_lbCtl {
    unsigned char _00[0x18];
    c_GAM_lbInner *m_18;
};

struct s_GAM_dlgItem {
    int m_00;
    s_GAM_lbCtl *m_04;
};

class c_GAM_dlgItems {
public:
    int SetItemTextA(unsigned int i, int s);        // 0x1001bf80
    int SetItemTextB(unsigned int i, int s);        // 0x1001c020
    void RemoveItem(int i, int f);                  // 0x1001b320
    void RemoveByMask(int mask);                    // 0x1001b530

    unsigned char _00[0x12c];
    s_GAM_dlgItem **m_12c;
    int _130;
    unsigned int m_134;
};

// FUNCTION: GAME 0x1001bf80
int c_GAM_dlgItems::SetItemTextA(unsigned int i, int s)
{
    s_GAM_dlgItem *it = m_12c[i];
    if (!it || i >= m_134 || it->m_00 != 4)
        return 0;
    s_GAM_lbCtl *c = it->m_04;
    if (!s) {
        c->m_18->SwapF0(c->m_18->GetF0() & ~0x80000);
        c->m_18->Set110(0);
        return 1;
    }
    c->m_18->SwapF0(c->m_18->GetF0() | 0x80000);
    c->m_18->Set110(c->m_18->Func_1000e120()->m_18 + 2);
    c->m_18->Func_1000ee50(s);
    return 1;
}

// FUNCTION: GAME 0x1001c020
int c_GAM_dlgItems::SetItemTextB(unsigned int i, int s)
{
    s_GAM_dlgItem *it = m_12c[i];
    if (!it || i >= m_134 || it->m_00 != 4)
        return 0;
    s_GAM_lbCtl *c = it->m_04;
    if (!s) {
        c->m_18->SwapF0(c->m_18->GetF0() & ~0x80000);
        c->m_18->Set110(0);
        return 1;
    }
    c->m_18->SwapF0(c->m_18->GetF0() | 0x80000);
    c->m_18->Set110(c->m_18->Func_1000e120()->m_18 + 2);
    c->m_18->Func_1000ee70(s);
    return 1;
}

// FUNCTION: GAME 0x1001b530
void c_GAM_dlgItems::RemoveByMask(int mask)
{
    if (!m_134)
        return;
    for (int i = m_134 - 1; i >= 0; i--) {
        s_GAM_dlgItem *it = m_12c[i];
        if (!it)
            continue;
        switch (it->m_00) {
        case 1:
            if (mask & 2)
                RemoveItem(i, 0);
            break;
        case 2:
            if (mask & 1)
                RemoveItem(i, 0);
            break;
        case 3:
            if (mask & 0x10)
                RemoveItem(i, 0);
            break;
        case 5:
            if (mask & 8)
                RemoveItem(i, 0);
            break;
        case 6:
            if (mask & 4)
                RemoveItem(i, 0);
            break;
        case 4:
            if (mask & 0x20)
                RemoveItem(i, 0);
            break;
        }
    }
}

// FUNCTION: GAME 0x1001ab10
int GAM_ScrMouseHandler(int a, int x, int msg, int y)
{
    s_GAM_keyMsg m;
    memset(&m, 0, sizeof(m));
    m.m_00 = g_1071bbc0;
    switch (msg) {
    case 0x501:
        m.m_04 = 0x10000010;
        m.m_08 = x;
        m.m_0c = y;
        break;
    case 0x503:
        m.m_04 = 0x10000011;
        m.m_08 = x;
        m.m_0c = y;
        break;
    }
    if (m.m_04)
        SCR_ExecScript(g_1071bbc8, &m);
    return 0;
}

// GLOBAL: GAME 0x1022daf0
char g_1022daf0[0x40];

// FUNCTION: GAME 0x1004fac0
BOOL CALLBACK GAM_NameDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        SetWindowTextA(h, g_1022daf0);
        SetFocus(GetDlgItem(h, 0x41c));
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            GetDlgItemTextA(h, 0x41c, g_1022daf0, 0x3f);
            if (g_1022daf0[0]) {
                EndDialog(h, 1);
                return FALSE;
            }
            break;
        case IDCANCEL:
            EndDialog(h, 0);
            return FALSE;
        }
        break;
    }
    return FALSE;
}

extern HANDLE g_heap;

struct s_GAM_bufSet {
    void Clear();

    unsigned int m_count;           // +0x00
    unsigned char m_04;             // +0x04
    unsigned char _05[0x3f];
    int m_44[0xfa];                 // +0x44
    void *m_42c[1000];              // +0x42c
    void *m_13cc[1000];             // +0x13cc
};

// FUNCTION: GAME 0x10066fb0
void s_GAM_bufSet::Clear()
{
    unsigned int i;
    for (i = 0; i < m_count; i++) {
        if (m_42c[i]) {
            HeapFree(g_heap, 0, m_42c[i]);
            m_42c[i] = NULL;
        }
    }
    for (i = 0; i < m_count; i++) {
        if (m_13cc[i]) {
            HeapFree(g_heap, 0, m_13cc[i]);
            m_13cc[i] = NULL;
        }
    }
    m_count = 0;
    memset(m_44, 0, sizeof(m_44));
    m_04 = 0;
}

struct s_GAM_buf5 {
    void *m_p[5];
};

#define GAM_HFREE(x) if (x) { HeapFree(g_heap, 0, x); x = NULL; }

// FUNCTION: GAME 0x10097a40
void GAM_FreeBuf5(s_GAM_buf5 *b)
{
    GAM_HFREE(b->m_p[0]);
    GAM_HFREE(b->m_p[1]);
    GAM_HFREE(b->m_p[2]);
    GAM_HFREE(b->m_p[3]);
    GAM_HFREE(b->m_p[4]);
    if (b)
        HeapFree(g_heap, 0, b);
}

struct s_GAM_ldSub {
    unsigned char _00[0x5c];
    void *m_5c;                     // +0x5c
    unsigned char _60[4];
    unsigned int m_64;              // +0x64
};

struct s_GAM_ldRec {
    unsigned char _00[4];
    s_GAM_ldSub *m_04;              // +0x04
    char m_08[0x54];                // +0x08
    int m_5c;                       // +0x5c
};

// FUNCTION: GAME 0x1008fe20
int GAM_LoadRec(FILE *f, s_GAM_ldRec *r)
{
    unsigned int n;
    if (fread(&n, 1, 4, f) < 4)
        return 0;
    if (n > fread(r->m_08, 1, n, f))
        return 0;
    if (r->m_04) {
        if (fread(r->m_04->m_5c, 1, 0x24, f) < 0x24)
            return 0;
        r->m_04->m_64 |= 4;
    }
    return fread(&r->m_5c, 1, 4, f) >= 4;
}

struct s_GAM_wNode;

struct s_GAM_wSel {
    int m_idx;                      // +0x00
    s_GAM_wNode *m_node;            // +0x04
};

class c_GAM_selSetW {
public:
    void Add(s_GAM_wSel *e);                        // 0x1004ac10
};

struct s_GAM_wObj {
    unsigned char _00[4];
    unsigned char m_04;             // +0x04
    unsigned char _05[0xf];
    int m_14;                       // +0x14
};

struct s_GAM_wNode {
    unsigned char _00[0x58];
    unsigned int m_58;              // +0x58
    unsigned char _5c[0xc];
    unsigned int m_68;              // +0x68
    s_GAM_wNode **m_6c;             // +0x6c
    unsigned char _70[0xc];
    int m_7c;                       // +0x7c
    s_GAM_wObj *m_80;               // +0x80
    unsigned char _84[4];
    int m_88;                       // +0x88
};

// FUNCTION: GAME 0x1007b2c0
void GAM_SelectTree(s_GAM_wNode *n, int idx)
{
    if (n->m_58 & 0x200)
        return;
    if (n->m_7c == 1 && n->m_80) {
        switch (n->m_80->m_14) {
        case 2:
            break;
        default:
            if ((n->m_80->m_04 & 8) && !n->m_88) {
                s_GAM_wSel e;
                e.m_idx = idx;
                e.m_node = n;
                ((c_GAM_selSetW *)&g_1022fc70)->Add(&e);
            }
        }
    }
    for (unsigned int i = 0; i < n->m_68; i++) {
        s_GAM_wNode *c = n->m_6c[i];
        if (!(c->m_58 & 8))
            GAM_SelectTree(c, idx);
    }
}

struct s_GAM_scMsg8 {
    int m_00;
    int m_04;
    int _08[5];
    int m_1c;
};

struct s_GAM_hscrScene {
    unsigned char _00[8];
    char m_name[0x50];              // +0x08
    unsigned int m_58;              // +0x58
    unsigned char _5c[0x1c];
    int m_78;                       // +0x78
};

// FUNCTION: GAME 0x100cfb40
void GAM_PLAY_Scene_HSCR_JustLoaded(s_GAM_hscrScene *s)
{
    s_GAM_scMsg8 m;
    memset(&m, 0, sizeof(m));
    m.m_00 = 7;
    m.m_04 = (int)s;
    COM_EXCP_SetProc(0, 0x63d6c4);
    COM_EXCP_SetProc(7, 0x63d6c4);
    void *r = SCR_ExecScript(s->m_78, &m);
    COM_EXCP_SetProc(0, 0x63d6c5);
    COM_EXCP_SetProc(7, 0x63d6c5);
    if (!r)
        COM_message("GAM_PLAY_Scene_HSCR_JustLoaded() error\n\n%s", SCR_GetExecError(s->m_78));
}

struct s_GAM_ActiveDobj {
    void Used();

    s_GAM_hscrScene *m_00;          // +0x00
    float m_04;                     // +0x04
};

// FUNCTION: GAME 0x100d0d90
void s_GAM_ActiveDobj::Used()
{
    s_GAM_scMsg8 m;
    memset(&m, 0, sizeof(m));
    m.m_1c = 0;
    m.m_00 = 6;
    m.m_04 = (int)m_00;
    COM_EXCP_SetProc(0, 0x63d6c6);
    COM_EXCP_SetProc(7, 0x63d6c6);
    void *r = SCR_ExecScript(m_00->m_78, &m);
    COM_EXCP_SetProc(0, 0x63d6c7);
    COM_EXCP_SetProc(7, 0x63d6c7);
    if (!r)
        COM_message("s_GAM_ActiveDobj::Used() error\n\n%s", SCR_GetExecError(m_00->m_78));
    m_00 = NULL;
    m_04 = 3.4028235e38f;
}

// FUNCTION: GAME 0x1014f1e0
void c_GNET_script::RulesChanged(int rule, int v)
{
    if (m_00) {
        s_GNET_scrMsg m;
        switch (rule) {
        case 4:
            m.m_04 = 2;
            break;
        case 2:
            m.m_04 = 1;
            break;
        case 1:
            m.m_04 = 0;
            break;
        default:
            COM_message("c_GNET_script::RulesChanged: undefined rule: %d", g_10777f84);
            return;
        }
        m.m_00 = 0xb;
        m.m_08 = v;
        m.m_10 = 0;
        COM_EXCP_SetProc(0, 0x63d6ca);
        COM_EXCP_SetProc(7, 0x63d6ca);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6cb);
        COM_EXCP_SetProc(7, 0x63d6cb);
        if (!r)
            COM_message("c_GNET_script::RulesChanged : %s", SCR_GetExecError(m_00));
    }
}

// GLOBAL: GAME 0x106c2bec
unsigned int g_106c2bec;
// GLOBAL: GAME 0x106ad6ec
s_GAM_hscrScene *g_106ad6ec[1];

// FUNCTION: GAME 0x100cf910
void GAM_PLAY_Scene_DoTick(float dt, int all)
{
    for (unsigned int i = 0; i < g_106c2bec; i++) {
        COM_EXCP_SetProc(0, 0xb6ed6);
        s_GAM_hscrScene *s = g_106ad6ec[i];
        if (all || (s->m_58 & 0x200000)) {
            s_GAM_scMsg8 m;
            memset(&m, 0, sizeof(m));
            m.m_00 = 4;
            *(float *)&m.m_1c = dt;
            m.m_04 = (int)s;
            COM_EXCP_SetProc(0, 0xb6ed7);
            COM_EXCP_SetProc(1, (unsigned long)s);
            COM_EXCP_SetProc(0, 0xb6ed8);
            COM_EXCP_SetTxtProc(0, s->m_name);
            COM_EXCP_SetProc(0, 0x63d6c0);
            COM_EXCP_SetProc(7, 0x63d6c0);
            void *r = SCR_ExecScript(s->m_78, &m);
            COM_EXCP_SetProc(0, 0x63d6c1);
            COM_EXCP_SetProc(7, 0x63d6c1);
            if (!r)
                COM_message("GAM_PLAY_Scene_DoTick() error\n\n%s", SCR_GetExecError(s->m_78));
        }
    }
}

// FUNCTION: GAME 0x100cfa30
void GAM_PLAY_Scene_Restart()
{
    s_GAM_scMsg8 m;
    memset(&m, 0, sizeof(m));
    for (unsigned int i = 0; i < g_106c2bec; i++) {
        s_GAM_hscrScene *s = g_106ad6ec[i];
        m.m_00 = 5;
        m.m_04 = (int)s;
        COM_EXCP_SetProc(0, 0x63d6c2);
        COM_EXCP_SetProc(7, 0x63d6c2);
        void *r = SCR_ExecScript(s->m_78, &m);
        COM_EXCP_SetProc(0, 0x63d6c3);
        COM_EXCP_SetProc(7, 0x63d6c3);
        if (!r)
            COM_message("GAM_PLAY_Scene_Restart() error\n\n%s", SCR_GetExecError(s->m_78));
    }
    g_106c2bec = 0;
}

struct s_GAM_scrNod {
    unsigned char _00[8];
    char m_name[0x70];              // +0x08
    int m_78;                       // +0x78
};

// FUNCTION: GAME 0x101cbde0
void GAM_WEAP_SetDamageDO(s_NOD *n, int v)
{
    s_GAM_scrNod *s = (s_GAM_scrNod *)BES_NOD_FindParentScript(n);
    if (s && s->m_78) {
        s_GAM_scMsg8 m;
        m._08[0] = (int)n;
        m.m_04 = (int)s;
        m.m_00 = 2;
        m._08[1] = v;
        m._08[3] = 0;
        m._08[4] = 0;
        COM_EXCP_SetProc(0, 0x63d6fe);
        COM_EXCP_SetProc(7, 0x63d6fe);
        void *r = SCR_ExecScript(s->m_78, &m);
        COM_EXCP_SetProc(0, 0x63d6ff);
        COM_EXCP_SetProc(7, 0x63d6ff);
        if (!r)
            COM_message("GAM_WEAP_SetDamageDO [ %s ]\n%s", s->m_name, SCR_GetExecError(s->m_78));
    }
}

// GLOBAL: GAME 0x107ad074
int g_107ad074;

// FUNCTION: GAME 0x1014f050
void c_GNET_script::LevelPreInit()
{
    g_107ad074 = 0;
    if (m_00) {
        s_GNET_scrMsg m;
        m.m_00 = 9;
        if (g_1020da78[0]) {
            switch (g_10777f84) {
            case 4:
                m.m_04 = 2;
                break;
            case 2:
                m.m_04 = 1;
                break;
            case 1:
                m.m_04 = 0;
                break;
            default:
                COM_message("c_GNET_script::LevelPreInit: undefined mp_cur_end_rule: %d", g_10777f84);
                break;
            }
            m.m_08 = g_10777f88;
        } else {
            m.m_04 = 0xabcdef01;
            m.m_08 = 0xabcdef01;
        }
        m.m_10 = 0;
        COM_EXCP_SetProc(0, 0x63d6cc);
        COM_EXCP_SetProc(7, 0x63d6cc);
        void *r = SCR_ExecScript(m_00, &m);
        COM_EXCP_SetProc(0, 0x63d6cd);
        COM_EXCP_SetProc(7, 0x63d6cd);
        if (!r)
            COM_message("c_GNET_script::LevelPreInit : %s", SCR_GetExecError(m_00));
    }
}

struct s_GAM_relNod {
    unsigned char _00[8];
    char m_name[0x50];              // +0x08
    unsigned int m_58;              // +0x58
    unsigned char _5c[0xc];
    unsigned int m_68;              // +0x68
    s_GAM_relNod **m_6c;            // +0x6c
    int _70;
    s_GAM_relNod *m_74;             // +0x74  prototype
    int m_78;                       // +0x78
};

void GAM_101c0500(int h);                           // 0x101c0500

// FUNCTION: GAME 0x1008b9b0
void ED_BES_InitScripts(s_GAM_relNod *n)
{
    if ((n->m_74 && n->m_74->m_78) || n->m_78) {
        if (!n->m_78) {
            n->m_78 = SCR_LoadScript2(n->m_74->m_78);
            n->m_58 &= ~0x200000;
            char buf[0x100];
            sprintf(buf, "OBJ : %s", n->m_name);
            SCR_MakeException(0, 0xffff, n->m_78, (unsigned int)buf);
            GAM_101c0500(n->m_78);
        }
        s_GAM_scMsg8 m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 3;
        m.m_04 = (int)n;
        COM_EXCP_SetProc(0, 0x9fbdc);
        COM_EXCP_SetProc(7, 0x9fbdc);
        void *r = SCR_ExecScript(n->m_78, &m);
        COM_EXCP_SetProc(0, 0x9fbdd);
        COM_EXCP_SetProc(7, 0x9fbdd);
        if (!r)
            COM_message("ED_BES_InitScripts [ %s ]\n%s", n->m_name, SCR_GetExecError(n->m_78));
        if (g_106c2bec < 0x80)
            g_106ad6ec[g_106c2bec++] = (s_GAM_hscrScene *)n;
        else
            LG(2, "GAM_PLAY_hscr_nods limit");
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        ED_BES_InitScripts(n->m_6c[i]);
}

struct s_GAM_dmpEnt {
    unsigned char _00[8];
    char m_name[0x90];              // +0x08
    int m_98;                       // +0x98
};

// FUNCTION: GAME 0x1008c2b0
void ED_BES_ReloadScripts(s_GAM_relNod *n)
{
    char name[0x200];
    s_GAM_relNod *p = n->m_74;
    if (p && p->m_78) {
        strcpy(name, SCR_GetName(p->m_78));
        int old = p->m_78;
        p->m_78 = 0;
        BES_Load_Script((s_NOD *)p, name);
        if (!p->m_78) {
            COM_message("script reload failed: using old one");
            p->m_78 = old;
        } else {
            SCR_DeleteScript(old);
            SCR_MakeException(0, 0x10001, old, 0);
        }
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        ED_BES_ReloadScripts(n->m_6c[i]);
}

// FUNCTION: GAME 0x1008c380
void ED_BES_ReloadAllScripts()
{
    char name[0x200];
    s_GAM_relNod *n = (s_GAM_relNod *)g_1022fc90;
    if (!n)
        return;
    s_GAM_relNod *p = n->m_74;
    if (p && p->m_78) {
        strcpy(name, SCR_GetName(p->m_78));
        int old = p->m_78;
        p->m_78 = 0;
        BES_Load_Script((s_NOD *)p, name);
        if (!p->m_78) {
            COM_message("script reload failed: using old one");
            p->m_78 = old;
        } else {
            SCR_DeleteScript(old);
            SCR_MakeException(0, 0x10001, old, 0);
        }
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        ED_BES_ReloadScripts(n->m_6c[i]);
}

// FUNCTION: GAME 0x1008ce70
void ED_BES_FindObjects(s_GAM_relNod *n, int *cnt, FILE *out)
{
    if (n->m_name[0] == '*') {
        (*cnt)++;
        COM_EXCP_SetProc(0, 0x2c040900);
        s_GAM_dmpEnt *e = (s_GAM_dmpEnt *)BES_GetParentEntity((s_NOD *)n);
        COM_EXCP_SetProc(0, 0x2c040901);
        fprintf(out, "*object found:  %s     Entity: %s     BES: %s\n", n->m_name, e->m_name,
                *(char **)g_1022fc94[e->m_98]);
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        ED_BES_FindObjects(n->m_6c[i], cnt, out);
}

struct s_GAM_phsInit {
    int m_00;
    int _04[2];
    float m_0c;
    float m_10;
    int _14;
    int m_18;
};

struct s_GAM_dmpNod {
    unsigned char _00[8];
    char m_name[0x60];              // +0x08
    unsigned int m_68;              // +0x68
    s_GAM_dmpNod **m_6c;            // +0x6c
    unsigned char _70[0x18];
    s_GAM_phsInit *m_88;            // +0x88
    int m_8c;                       // +0x8c
};

// FUNCTION: GAME 0x100ca770
void GAM_DumpPhsTree(s_GAM_dmpNod *n, unsigned int depth)
{
    char ind[0x100];
    unsigned int k;
    for (k = 0; k < depth; k++)
        ind[k] = ' ';
    ind[k] = 0;
    COM_EXCP_SetProc(0, 0xc5c11);
    LG(3, "%snod: %s  phs_init:%d dobj:%d", ind, n->m_name, n->m_88, n->m_8c);
    COM_EXCP_SetProc(0, 0xc5c12);
    LG(3, "%phs_init m: %2.2f RefCount: %d colshp: %d J: %2.2f", ind, (double)n->m_88->m_0c,
       n->m_88->m_00, n->m_88->m_18, (double)n->m_88->m_10);
    COM_EXCP_SetProc(0, 0xc5c13);
    LG(3, "%schildren: %d", ind, n->m_68);
    COM_EXCP_SetProc(0, 0xc5c14);
    for (unsigned int i = 0; i < n->m_68; i++)
        GAM_DumpPhsTree(n->m_6c[i], depth + 1);
    COM_EXCP_SetProc(0, 0xc5c15);
}

// FUNCTION: GAME 0x1008bb20
void ED_BES_ReleaseScripts(s_GAM_relNod *n)
{
    if (n->m_78) {
        s_GAM_scMsg8 m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 5;
        m.m_04 = (int)n;
        COM_EXCP_SetProc(0, 0x9fc27);
        COM_EXCP_SetProc(7, 0x9fc27);
        void *r = SCR_ExecScript(n->m_78, &m);
        COM_EXCP_SetProc(0, 0x9fc28);
        COM_EXCP_SetProc(7, 0x9fc28);
        if (!r)
            COM_message("ED_BES_ReleaseScripts [ %s ]\n%s", n->m_name, SCR_GetExecError(n->m_78));
        SCR_DeleteScript(n->m_78);
        SCR_MakeException(0, 0x10001, n->m_78, 0);
        n->m_78 = 0;
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        ED_BES_ReleaseScripts(n->m_6c[i]);
}

// GLOBAL: GAME 0x107aecc0
int g_107aecc0;

// FUNCTION: GAME 0x1014f3f0
void c_GNET_script::DoTick(float a)
{
    if (m_00) {
        s_GNET_scrMsg m;
        if (g_1020da80) {
            m.m_00 = 3;
            *(float *)&m.m_10 = a;
            COM_EXCP_SetProc(0, 0x63d6d8);
            COM_EXCP_SetProc(7, 0x63d6d8);
            void *r = SCR_ExecScript(m_00, &m);
            COM_EXCP_SetProc(0, 0x63d6d9);
            COM_EXCP_SetProc(7, 0x63d6d9);
            if (!r)
                COM_message("c_GNET_script::DoTick : %s", SCR_GetExecError(m_00));
        }
        if (g_1020da84 || g_107aecc0 == 2) {
            m.m_00 = 4;
            *(float *)&m.m_10 = a;
            COM_EXCP_SetProc(0, 0x63d6da);
            COM_EXCP_SetProc(7, 0x63d6da);
            void *r = SCR_ExecScript(m_00, &m);
            COM_EXCP_SetProc(0, 0x63d6db);
            COM_EXCP_SetProc(7, 0x63d6db);
            if (!r)
                COM_message("c_GNET_script::DoTick : %s", SCR_GetExecError(m_00));
        }
    }
}

class c_GAM_spkTimer {
public:
    int Tick(float dt);

    unsigned char _00[0x80];
    int m_80;                       // +0x80
    unsigned char _84[8];
    int m_8c;                       // +0x8c
    unsigned char _90[4];
    float m_94;                     // +0x94
    float m_98;                     // +0x98
};

// FUNCTION: GAME 0x100cfd30
int c_GAM_spkTimer::Tick(float dt)
{
    if (!m_80)
        return 0;
    m_94 += dt;
    if (m_94 >= m_98) {
        m_80 = 0;
        if (g_106ad4b8.m_00) {
            s_GAM_lsMsg m;
            m.m_00 = 3;
            m._04[0] = m_8c;
            m._04[3] = 0;
            m._04[4] = 0;
            COM_EXCP_SetProc(0, 0x9fbe4);
            COM_EXCP_SetProc(7, 0x9fbe4);
            void *r = SCR_ExecScript(g_106ad4b8.m_00, &m);
            COM_EXCP_SetProc(0, 0x9fbe5);
            COM_EXCP_SetProc(7, 0x9fbe5);
            if (!r)
                COM_message("c_GAM_LevelScript::SpeachDone : %s", SCR_GetExecError(g_106ad4b8.m_00));
        }
        return m_80 != 0;
    }
    return 1;
}

class c_GAM_plState {
public:
    int Get_328State();                             // 0x1018c890
    short GetAmmo(short type);                      // 0x101883a0
    c_Vector3 *GetPos();                            // 0x1018b9d0
    c_Vector3 GetViewPos(int a);                    // 0x1018bba0
};

struct s_GAM_ammoSlot {
    short m_00;
    unsigned short m_02;
    unsigned char _04[0x30];
};

struct s_GAM_wpDesc {
    unsigned char _00[0x74];
    int m_74;                       // +0x74
    unsigned char _78[0x30];
    s_GAM_ammoSlot m_a8[1];         // +0xa8
    unsigned char _dc[0x94];
    int m_170;                      // +0x170
};

class c_weap {
public:
    void Scr3pv_SetBayonet(s_GAM_spk *who);
    void Scr3pv_Reload(s_GAM_spk *who);
    void Scr3pv_Shot(s_GAM_spk *who);
    void SCR_Set(int a1, int a2, int a3, int a4);

    s_GAM_wpDesc *m_00;             // +0x00
    c_GAM_plState *m_04;            // +0x04
    unsigned char _08[4];
    int m_0c;                       // +0x0c
    int m_10;                       // +0x10
    unsigned char _14[0xc];
    int m_20;                       // +0x20
    unsigned char _24[8];
    int m_2c;                       // +0x2c
    unsigned char _30[0xc];
    short m_3c[0x42];               // +0x3c
    unsigned int m_c0;              // +0xc0
    unsigned char _c4[0x20];
    int m_e4;                       // +0xe4
    int m_e8;                       // +0xe8
};

// FUNCTION: GAME 0x101c66d0
void c_weap::Scr3pv_SetBayonet(s_GAM_spk *who)
{
    if (m_20) {
        s_GAM_scMsg8 m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 3;
        m._08[0] = (int)m_00;
        m.m_04 = m_10;
        m._08[1] = m_2c;
        m._08[3] = m_04->Get_328State();
        m._08[4] = who->m_10c;
        int f;
        if (m_00->m_74 != 0xc)
            f = (-m_e4 << 31) + m_e8;
        else
            f = m_c0 < 2 ? 0 : 0x80000000;
        m.m_1c = f;
        COM_EXCP_SetProc(0, 0x3e82544);
        COM_EXCP_SetProc(7, 0x3e82544);
        void *r = SCR_ExecScript(m_20, &m);
        COM_EXCP_SetProc(0, 0x3e82545);
        COM_EXCP_SetProc(7, 0x3e82545);
        if (!r)
            COM_message("c_weap::Scr3pv_SetBayonet: %s", SCR_GetExecError(m_20));
    }
}

// FUNCTION: GAME 0x101c67d0
void c_weap::Scr3pv_Reload(s_GAM_spk *who)
{
    if (m_20) {
        s_GAM_scMsg8 m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 2;
        m._08[0] = (int)m_00;
        m.m_04 = m_10;
        m._08[1] = m_2c;
        m._08[3] = m_04->Get_328State();
        int f;
        if (m_00->m_74 != 0xc)
            f = (-m_e4 << 31) + m_e8;
        else
            f = m_c0 < 2 ? 0 : 0x80000000;
        m.m_1c = f;
        short id = ((c_GAM_weapM *)this)->GetCurBatchMagazineId();
        if (m_00->m_a8[id].m_00 > 0)
            m._08[2] = m_3c[id];
        else
            m._08[2] = m_04->GetAmmo(m_00->m_a8[id].m_02);
        m._08[4] = who->m_10c;
        COM_EXCP_SetProc(0, 0x63d6f2);
        COM_EXCP_SetProc(7, 0x63d6f2);
        void *r = SCR_ExecScript(m_20, &m);
        COM_EXCP_SetProc(0, 0x63d6f3);
        COM_EXCP_SetProc(7, 0x63d6f3);
        if (!r)
            COM_message("c_weap::Scr3pv_Reload: %s", SCR_GetExecError(m_20));
    }
}

struct s_REN_VideoOpt {
    unsigned char _00[0x14];
    float m_14;                     // +0x14
};

class c_GAM_ifaceW {
public:
    virtual void Vp0();
    virtual void Vp1();
    virtual void Vp2();
    virtual void Vp3();
    virtual void Vp4();
    virtual void Vp5();
    virtual void Vp6();
    virtual void Vp7();
    virtual void Vp8();
    virtual void Vp9();
    virtual void Vp10();
    virtual void Vp11();
    virtual void Vp12();
    virtual void Vp13();
    virtual void Vp14();
    virtual void Vp15();
    virtual void Vp16();
    virtual void Vp17();
    virtual void Vp18();
    virtual void Vp19();
    virtual void Vp20();
    virtual void Vp21();
    virtual void Vp22();
    virtual void Vp23();
    virtual void Vp24();
    virtual void Vp25();
    virtual void Vp26();
    virtual void Vp27();
    virtual c_Vector3 *V28();
};

extern c_GAM_ifaceW *g_1077748c;

// FUNCTION: GAME 0x101c64d0
void c_weap::Scr3pv_Shot(s_GAM_spk *who)
{
    if (m_20) {
        float r = REN_GetVideoOpt()->m_14 * 14.0f;
        c_Vector3 cam = *g_1077748c->V28();
        c_Vector3 d = *m_04->GetPos() - cam;
        if (d.x * d.x + d.y * d.y + d.z * d.z > r * r)
            return;
        s_GAM_scMsg8 m;
        memset(&m, 0, sizeof(m));
        m.m_00 = 1;
        m._08[0] = (int)m_00;
        m.m_04 = m_10;
        m._08[1] = m_2c;
        m._08[3] = m_04->Get_328State();
        m._08[4] = who->m_10c;
        int f;
        if (m_00->m_74 != 0xc)
            f = (-m_e4 << 31) + m_e8;
        else
            f = m_c0 < 2 ? 0 : 0x80000000;
        m.m_1c = f;
        short id = ((c_GAM_weapM *)this)->GetCurBatchMagazineId();
        if (m_00->m_a8[id].m_00 > 0)
            m._08[2] = m_3c[id];
        else
            m._08[2] = m_04->GetAmmo(m_00->m_a8[id].m_02);
        COM_EXCP_SetProc(0, 0x63d6f0);
        COM_EXCP_SetProc(0, 0x3e66561);
        COM_EXCP_SetProc(6, *(int *)m_00);
        COM_EXCP_SetProc(7, 0x63d6f0);
        void *r2 = SCR_ExecScript(m_20, &m);
        COM_EXCP_SetProc(0, 0x63d6f1);
        COM_EXCP_SetProc(7, 0x63d6f1);
        if (!r2)
            COM_message("c_weap::Scr3pv_Shot: %s", SCR_GetExecError(m_20));
    }
}

struct s_GAM_wsMsg {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    c_Vector3 m_18;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
};

static __forceinline int WEAP_IsSecondSet(c_weap *w)
{
    if (w->m_00->m_74 == 0xc && w->m_c0 >= 2)
        return 1;
    return 0;
}

// FUNCTION: GAME 0x101c7040
void c_weap::SCR_Set(int a1, int a2, int a3, int a4)
{
    if (m_00->m_170) {
        s_GAM_wsMsg m;
        m.m_00 = 1;
        m.m_08 = (int)m_00;
        m.m_04 = m_0c;
        m.m_0c = a1;
        m.m_10 = a2;
        m.m_14 = a3;
        m.m_18 = m_04->GetViewPos(0);
        m.m_24 = m_2c;
        m.m_2c = m_04->Get_328State();
        int f;
        if (m_00->m_74 != 0xc)
            f = (-m_e4 << 31) + m_e8;
        else
            f = m_c0 < 2 ? 0 : 0x80000000;
        m.m_34 = f;
        m.m_38 = WEAP_IsSecondSet(this);
        m.m_3c = a4;
        short id = ((c_GAM_weapM *)this)->GetCurBatchMagazineId();
        if (m_00->m_a8[id].m_00 > 0)
            m.m_28 = m_3c[id];
        else
            m.m_28 = m_04->GetAmmo(m_00->m_a8[id].m_02);
        COM_EXCP_SetProc(0, 0x63d6f4);
        COM_EXCP_SetProc(7, 0x63d6f4);
        void *r = SCR_ExecScript(m_00->m_170, &m);
        COM_EXCP_SetProc(0, 0x63d6f5);
        COM_EXCP_SetProc(7, 0x63d6f5);
        if (!r)
            COM_message("c_weap::SCR_Set: %s", SCR_GetExecError(m_00->m_170));
    }
}

struct s_GAM_fakeEnemy {
    void Release()
    {
        if (m_data) {
            HeapFree(g_heap, 0, m_data);
            m_data = NULL;
        }
    }

    c_Vector3 m_pos;                // +0x00
    unsigned int m_n;               // +0x0c
    void *m_data;                   // +0x10
};

class c_GAM_fakeEnemies {
public:
    void FakeEnemy_Add(const c_Vector3 *pos, unsigned int n, const void *data);
    void FakeEnemy_Remove(const c_Vector3 *pos);

    unsigned char _00[0x8cc];
    unsigned int m_8cc;             // +0x8cc
    s_GAM_fakeEnemy *m_8d0[16];     // +0x8d0
};

// FUNCTION: GAME 0x100c7df0
void c_GAM_fakeEnemies::FakeEnemy_Add(const c_Vector3 *pos, unsigned int n, const void *data)
{
    if (m_8cc == 16) {
        COM_message("FakeEnemy_Add() failed");
        return;
    }
    s_GAM_fakeEnemy *e = (s_GAM_fakeEnemy *)HeapAlloc(g_heap, 0, 0x14);
    if (n) {
        e->m_pos = *pos;
        e->m_n = n;
        e->m_data = HeapAlloc(g_heap, 0, n * 16);
        memcpy(e->m_data, data, n * 16);
    } else {
        memset(&e->m_pos, 0, sizeof(e->m_pos));
        e->m_n = 0;
        e->m_data = NULL;
    }
    m_8d0[m_8cc] = e;
    m_8cc++;
}

// GLOBAL: GAME 0x1080d5dc
char *g_1080d5dc;

// FUNCTION: GAME 0x100d0b70
void c_GAM_LevelScript::Save()
{
    long n = 0x4000;
    if (!SCR_SaveScriptGlobals(m_00, g_1080d5dc, &n)) {
        COM_message("c_GAM_LevelScript::Save() error 004");
        n = 0;
    }
    GAM_SAV_Extend(&m_04, 4);
    GAM_SAV_Extend(&m_08, 4);
    GAM_SAV_Extend(&m_0c, 4);
    for (unsigned int i = 0; i < (unsigned int)m_0c; i++) {
        GAM_SAV_Extend(&m_10[i], 4);
        GAM_SAV_Extend(&m_110[i], 4);
    }
    GAM_SAV_Extend(&n, 4);
    if (n)
        GAM_SAV_Extend(g_1080d5dc, n);
}

// FUNCTION: GAME 0x100d0c30
void c_GAM_LevelScript::Load(char *buf, unsigned long &pos)
{
    GAM_SAV_Get(&m_04, buf, pos, 4);
    GAM_SAV_Get(&m_08, buf, pos, 4);
    GAM_SAV_Get(&m_0c, buf, pos, 4);
    for (unsigned int i = 0; i < (unsigned int)m_0c; i++) {
        GAM_SAV_Get(&m_10[i], buf, pos, 4);
        GAM_SAV_Get(&m_110[i], buf, pos, 4);
    }
    long n;
    GAM_SAV_Get(&n, buf, pos, 4);
    if (n) {
        if (SCR_LoadScriptGlobals(g_106ad4b8.m_00, buf + pos) < 0)
            LG(2, "GAM_SAV_Load: GAM_SAV_BL_LEVELSCRIPT : failed");
        pos += n;
    }
    JustLoaded();
}

struct s_GAM_savNod {
    unsigned char _00[0x50];
    int m_50[2];                    // +0x50
    unsigned int m_58;              // +0x58
    unsigned char _5c[0xc];
    unsigned int m_68;              // +0x68
    s_GAM_savNod **m_6c;            // +0x6c
    unsigned char _70[8];
    int m_78;                       // +0x78
    unsigned char _7c[0x1c];
    int m_98;                       // +0x98
};

// FUNCTION: GAME 0x101b8800
void GAM_SAV_NOD_ScriptsSave(s_GAM_savNod *n, int id)
{
    if (n->m_58 & 8)
        id = n->m_98;
    if (n->m_78) {
        long len = 0x4000;
        if (SCR_SaveScriptGlobals(n->m_78, g_1080d5dc, &len)) {
            if (len) {
                GAM_SAV_Extend(&id, 4);
                GAM_SAV_Extend(n->m_50, 8);
                GAM_SAV_Extend(&len, 4);
                GAM_SAV_Extend(g_1080d5dc, len);
            }
        } else
            COM_message("GAM_SAV_NOD_ScriptsSave() error");
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        GAM_SAV_NOD_ScriptsSave(n->m_6c[i], id);
}

struct s_GAM_savLink {
    unsigned char _00[0x50];
    int m_50[2];                    // +0x50
    unsigned char _58[0x10];
    unsigned int m_68;              // +0x68
    s_GAM_savLink **m_6c;           // +0x6c
    s_GAM_savLink *m_70;            // +0x70
    unsigned char _74[0x24];
    int m_98;                       // +0x98
};

// FUNCTION: GAME 0x101b75d0
void GAM_SAV_NOD_LinksSave(s_GAM_savLink *n)
{
    unsigned int i;
    if (n->m_70 != n) {
        i = ((s_GAM_savLink *)BES_GetParentEntity((s_NOD *)n))->m_98;
        GAM_SAV_Extend(&i, 4);
        GAM_SAV_Extend(n->m_50, 8);
        if (n->m_70)
            GAM_SAV_Extend(n->m_70->m_50, 8);
        else {
            int z[2];
            memset(z, 0, sizeof(z));
            GAM_SAV_Extend(z, 8);
        }
    }
    for (i = 0; i < n->m_68; i++)
        GAM_SAV_NOD_LinksSave(n->m_6c[i]);
}

struct s_GAM_shNamed {
    unsigned char _00[8];
    char m_name[1];                 // +0x08
};

class c_GAM_ScriptHelper {
public:
    void Save();

    s_GAM_shNamed *m_00;            // +0x00
    int m_04;                       // +0x04  script handle
    int m_08;                       // +0x08
    int m_0c;                       // +0x0c
};

// FUNCTION: GAME 0x100d32c0
void c_GAM_ScriptHelper::Save()
{
    if (m_04) {
        long len = strlen(m_00->m_name);
        GAM_SAV_Extend(&len, 4);
        GAM_SAV_Extend(m_00->m_name, len);
        GAM_SAV_Extend(&m_08, 4);
        GAM_SAV_Extend(&m_0c, 4);
        if (m_04) {
            len = 0x4000;
            if (!SCR_SaveScriptGlobals(m_04, g_1080d5dc, &len)) {
                COM_message("c_GAM_ScriptHelper::Save() error 001");
                len = 0;
            }
        } else
            len = 0;
        GAM_SAV_Extend(&len, 4);
        if (len)
            GAM_SAV_Extend(g_1080d5dc, len);
    }
}

class c_GAM_ifaceV {
public:
    virtual void Vp0(); virtual void Vp1(); virtual void Vp2(); virtual void Vp3();
    virtual void Vp4(); virtual void Vp5(); virtual void Vp6(); virtual void Vp7();
    virtual void Vp8(); virtual void Vp9(); virtual void Vp10(); virtual void Vp11();
    virtual void Vp12(); virtual void Vp13(); virtual void Vp14(); virtual void Vp15();
    virtual void Vp16(); virtual void Vp17(); virtual void Vp18(); virtual void Vp19();
    virtual void Vp20(); virtual void Vp21(); virtual void Vp22(); virtual void Vp23();
    virtual void Vp24(); virtual void Vp25(); virtual void Vp26(); virtual void Vp27();
    virtual void Vp28(); virtual void Vp29(); virtual void Vp30(); virtual void Vp31();
    virtual void Vp32();
    virtual void GetScreen(float *a, float *b, float *c, float *d);   // +0x84
};

struct s_GAM_pgRect {
    int m_00, m_04, m_08, m_0c;
    int _10[2];
    int m_18, m_1c;
    int _20[2];
};

class c_GAM_uniPage {
public:
    virtual ~c_GAM_uniPage();
    unsigned char _04[0xec];
    int m_f0;
    int m_f4;
};

struct s_GAM_pgMsg {
    c_GAM_uniPage *m_00;
    int m_04;
    int m_08;
    int m_0c;
};

c_GAM_uniPage *GAM_UniPage_Create(s_GAM_pgRect *r, int type);   // 0x1001d2c0

static inline float GAM_ScrX(float x) { return x * 0.0009765625f; }
static inline float GAM_ScrY(float y) { return y * 0.0013020834f; }
void GAM_UniPage_Setup(int h);                                  // 0x1001e0e0

// FUNCTION: GAME 0x1001d960
int GAM_UniPage_Traps(int x, int y, int arg, int a4, int a5)
{
    int v = y;
    float d, h, c, w;
    s_GAM_pgRect r;
    ((c_GAM_ifaceV *)g_1077748c)->GetScreen(&c, &w, &d, &h);
    int q;
    GAM_ZeroMem(&r, sizeof(r));
    r.m_04 = 0;
    r.m_00 = 0;
    float v1 = GAM_ScrX(d);
    r.m_08 = (int)(v1 * 1024.0f);
    float k2 = GAM_ScrY(h);
    r.m_0c = (int)(768.0f * k2);
    r.m_1c = x;
    r.m_18 = v;
    if (g_1071bbc0) {
        delete (c_GAM_uniPage *)g_1071bbc0;
        g_1071bbc0 = 0;
    }
    c_GAM_uniPage *p = GAM_UniPage_Create(&r, 2);
    p->m_f0 = a4;
    p->m_f4 = a5;
    q = SCR_LoadScript("Dev\\UniPage_scripts\\traps.scr");
    GAM_UniPage_Setup(q);
    s_GAM_pgMsg m;
    m.m_00 = p;
    m.m_04 = 1;
    m.m_08 = 0;
    m.m_0c = arg;
    if (!SCR_ExecScript(q, &m)) {
        COM_message("ExecScript error");
        return -1;
    }
    g_1071bbc8 = q;
    g_1071bbc0 = (int)p;
    return 0;
}

class c_ED_lib {
public:
    void Save();

    unsigned int m_00;
    char m_04[0x428];
    char *m_42c[1];
};

// FUNCTION: GAME 0x10067320
void c_ED_lib::Save()
{
    char path[0x100];
    sprintf(path, "%s\\%s.ptl", "dev\\libs", m_04);
    SetFileAttributesA(path, 0x80);
    FILE *f = fopen(path, "wb");
    if (!f) {
        COM_message("c_ED_lib::Save : %s", path);
        return;
    }
    for (unsigned int i = 0; i < m_00; i++)
        fwrite(m_42c[i], 1, strlen(m_42c[i]) + 1, f);
    fclose(f);
}

struct s_GUI_upCtl {
    unsigned char _00[0x18];
    c_GAM_editBox *m_18;
};

struct s_GUI_upElem {
    int m_00;
    void *m_04;
};

class c_GUI_upView {
public:
    int RefreshElems();
    void Func_1001c1a0(void *e);                    // 0x1001c1a0

    unsigned char _00[0x12c];
    s_GUI_upElem **m_12c;
    int _130;
    unsigned int m_134;
};

// FUNCTION: GAME 0x1001c5f0
int c_GUI_upView::RefreshElems()
{
    for (unsigned int i = 0; i < m_134; i++) {
        s_GUI_upElem *e = m_12c[i];
        if (!e)
            continue;
        switch (e->m_00) {
        case 0:
            COM_message("c_GUI_UniPage: No totoook!");
            break;
        case 1:
            Func_1001c1a0(e->m_04);
            break;
        case 2:
            if (((s_GUI_upCtl *)e->m_04)->m_18)
                ((s_GUI_upCtl *)e->m_04)->m_18->MarkDirty();
            break;
        case 3:
        case 4:
            break;
        default:
            COM_message("c_GUI_UniPage: Unknown element!");
        }
    }
    return 1;
}

struct s_BES_LM_calc {
    unsigned char _00[0x40];
    unsigned long m_40;
    unsigned long m_44;
    unsigned char _48[8];
    s_lig_scene_lighting *m_50;
    unsigned char _54[0xc];
    unsigned long m_60;
    s_I3D_LM_block **m_64;
};

// GLOBAL: GAME 0x10779298
int g_10779298;
// GLOBAL: GAME 0x106a5290
unsigned long g_106a5290[2];

void GAM_100dc290(); // 0x100dc290

// FUNCTION: GAME 0x10067a30
void ED_UpdateGrow()
{
    s_BES_LM_calc c;
    int help = g_10779298;
    g_10779298 = 0;
    COM_REN_SetHelpLight(0);
    memset(&c, 0, sizeof(c));
    BES_NOD_LM_Add(g_1022fc90, &c.m_64, &c.m_60, 1, 4, 0, 0);
    c.m_50 = COM_REN_GetSceneLighting();
    c.m_40 = g_106a5290[0];
    c.m_44 = g_106a5290[1];
    if (!LMG_Initialize(&c))
        COM_message("Grow.dat update failed");
    else {
        g_106a5290[0] = c.m_40;
        g_106a5290[1] = c.m_44;
        GAM_100dc290();
        LMG_Release();
    }
    g_10779298 = help;
    COM_REN_SetHelpLight(help);
}

// STUB: GAME 0x10051b20 original keeps a dead char store and a redundant while(len) test that ours folds
void ED_HexTo64(char *s, unsigned __int64 *out)
{
    if (!out)
        return;
    *out = 0;
    if (!s || !*s)
        return;
    unsigned int len = strlen(s);
    if (!len)
        return;
    int shift = 0;
    char c = s[len];
    while (len) {
        c = s[--len];
        unsigned __int64 v = c;
        if (v >= 'a' && v <= 'f')
            v -= 0x20;
        if (v >= 'A' && v <= 'F')
            v -= 0x37;
        else if (v >= '0' && v <= '9')
            v -= 0x30;
        else
            return;
        *out |= v << shift;
        shift += 4;
    }
}

struct s_GAM_seHdr {
    int _00[2];
    float m_08;
    unsigned int m_0c;
};

// FUNCTION: GAME 0x101b6620
void GAM_LoadSeAnims()
{
    int ff[4];
    char buf[0x100];
    memset(g_1080c874, 0, sizeof(g_1080c874));
    for (char *name = BF_FindFirstFile("g\\characters\\anims\\se\\*.stg", 0, (s_BF_FindFile *)ff); name;
         name = BF_FindNextFile((s_BF_FindFile *)ff)) {
        int k;
        strcpy(buf, name);
        COM_TXT_leave_filename(buf);
        switch (buf[0]) {
        case '0':
            k = 0;
            break;
        case '1':
            k = 1;
            break;
        default:
            COM_message("wrong se stg: %s", name);
            continue;
        }
        if (g_1080c874[k] < 32) {
            c_ske_stream *a = SKE_LoadAnimData(name);
            g_1080bf58[k][g_1080c874[k]].m_anim = a;
            s_GAM_seHdr *h = *(s_GAM_seHdr **)a;
            *(float *)&g_1080bf58[k][g_1080c874[k]].m_04 = (h->m_0c - 1) / h->m_08;
            g_1080c874[k]++;
        }
    }
}

int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len); // 0x100238a0
// GLOBAL: GAME 0x1082cab0
int g_1082cab0;

// FUNCTION: GAME 0x101d22a0
void c_GAM_pgst::Load()
{
    char key[0x104];
    g_1082cab0 = 0;
    GAM_101c2b20("ini\\qf.txt", 0);
    if (g_1082cab0)
        COM_message("Compiling file 'ini\\qf.txt' errors: %d", g_1082cab0);
    g_1082cab0 = 0;
    GAM_101c2b20("ini\\qf2.txt", 0);
    if (g_1082cab0)
        COM_message("Compiling file 'ini\\qf2.txt' errors: %d", g_1082cab0);
    sprintf(key, "%s", LOG_GetRegistryRoot());
    HKEY h = GAM_RegCreate(key);
    if (h) {
        m_4d1c = 0;
        GAM_RegQuery(h, "Pgst", (BYTE *)&m_4d1c, 4);
        m_4d20 = 0;
        GAM_RegQuery(h, "Pgsti", (BYTE *)&m_4d20, 4);
        GAM_RegClose(h);
    }
}

int GAM_10023c90(int a, int b);                     // 0x10023c90
int GAM_10023af0(int a, int b, int c, int d);       // 0x10023af0
int GAM_100ec320(char *name, int *out, int a);      // 0x100ec320

// FUNCTION: GAME 0x100ed120
int GAM_LoadTx3Dir(char *dir)
{
    int id;
    int ff[4];
    char buf[0x104];
    int cnt = 0;
    int n = GAM_StrCpy(buf, dir);
    if (!n)
        return 0;
    if (buf[n - 1] != '\\') {
        buf[n] = '\\';
        n++;
    }
    GAM_StrCpy(buf + n, "*.tx3");
    int h = GAM_10023c90((int)GAM_FreeTri3, 0);
    if (!h)
        return 0;
    char *name = BF_FindFirstFile(buf, 0, (s_BF_FindFile *)ff);
    if (name) {
        do {
            if (GAM_100ec320(name, &id, 0))
                GAM_10023af0(h, ++cnt, id, -1);
        } while ((name = BF_FindNextFile((s_BF_FindFile *)ff)) != 0);
    } else
        COM_message("Vemte si novy data (ini\\multiplayer\\maps)");
    return h;
}

// FUNCTION: GAME 0x10126900
unsigned short *GAM_INV_GetItemText(int id)
{
    int t;
    switch (id) {
    case 0:
        t = 0x20f8;
        break;
    case 1:
        t = 0x20f9;
        break;
    case 2:
        t = 0x20fa;
        break;
    case 3:
        t = 0x20fb;
        break;
    case 4:
        t = 0x20fc;
        break;
    case 9:
        t = 0x2100;
        break;
    case 5:
        t = 0x20fd;
        break;
    case 6:
        t = 0x20fe;
        break;
    case 7:
        t = 0x20ff;
        break;
    case 8:
        t = 0x8bb;
        break;
    default:
        COM_message("GAM_INV_GetItemText: unknown id: %d", id);
        return 0;
    }
    return WTXT_Get(t);
}

struct s_HUD_menuItem {
    int m_00;
    unsigned short m_04[0x40];
    int m_84;
    int m_88;
    int m_8c;
};

class c_HUD_Menu {
public:
    int AddItem(int a, unsigned short *text, int b, int c, int d);

    int _00;
    unsigned int m_04;
    int _08[2];
    unsigned int m_10;
    s_HUD_menuItem *m_14;
};

// FUNCTION: GAME 0x10117420
int c_HUD_Menu::AddItem(int a, unsigned short *text, int b, int c, int d)
{
    if (m_10 < m_04) {
        m_14[m_10].m_84 = a;
        m_14[m_10].m_88 = b;
        m_14[m_10].m_00 = c;
        m_14[m_10].m_8c = d;
        if (wcslen(text) < 0x3f)
            wcscpy(m_14[m_10].m_04, text);
        else {
            memcpy(m_14[m_10].m_04, text, 0x80);
            m_14[m_10].m_04[0x3f] = 0;
        }
        m_10++;
        return m_10 - 1;
    }
    COM_message("c_HUD_Menu::AddItem() failed");
    return 0;
}

void GAM_10003180(const char *s);                   // 0x10003180

class c_GAM_dummyConn {
public:
    ~c_GAM_dummyConn();                             // 0x1016de20
    void Func_1016e190();                           // 0x1016e190
};

// GLOBAL: GAME 0x107c0f54
c_GAM_dummyConn *g_107c0f54;
// GLOBAL: GAME 0x107c0f50
int g_107c0f50;
// GLOBAL: GAME 0x107c0f48
int g_107c0f48;
// GLOBAL: GAME 0x107ae998
unsigned int g_107ae998;
extern int g_107c0f4c;
extern void *g_1020da84;

inline void GNET_CLN_ClearIds()
{
    g_107c0f50 = 0;
    g_107c0f4c = 0;
    g_107c0f48 = 0;
}

inline void GNET_CLN_DelConn()
{
    if (g_107c0f54) {
        g_107c0f54->Func_1016e190();
        delete g_107c0f54;
        g_107c0f54 = NULL;
    }
}

// FUNCTION: GAME 0x1014ccc0
void GNET_CLN_delete_dummy_player()
{
    c_GAM_dummyConn *p;
    GAM_10003180("gnet1.1");
    if (g_107c0f54) {
        g_107c0f54->Func_1016e190();
        p = g_107c0f54;
        if (p) {
            p->~c_GAM_dummyConn();
            operator delete(p);
            g_107c0f54 = 0;
        }
    }
    GAM_10003180("gnet1.2");
    if (g_107c0f4c) {
        GAM_10003180("gnet1.3");
        g_107ae998 = NET_DisconnectPlayer(g_1020da84, (void *)g_107c0f4c);
        GAM_10003180("gnet1.4");
        if (g_107ae998 && g_107ae998 != 0x10b && g_107ae998 != 0xa) {
            GAM_10003180("gnet1.5");
            COM_message("GNET_CLN_delete_dummy_player failed");
        }
    }
    GAM_10003180("gnet1.6");
    g_107c0f50 = 0;
    g_107c0f4c = 0;
    *(float *)&g_107c0f48 = 0.0f;
    GAM_10003180("gnet1.6");
}

class c_GAM_rplGamePl {
public:
    void Func_10181510(int a, int b, int c, int d); // 0x10181510

    int m_00;
};

struct s_GAM_rplPl {
    int m_00;
    unsigned char _04[0xf0];
    c_GAM_rplGamePl *m_f4;
    unsigned char _f8[0x20];
    int m_118;
    int m_11c;
    int m_120[0x28];
    int m_1c0[0x28];
};

struct s_GAM_rplItem {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10[0x28];
    int m_b0[0x28];
};

inline s_GAM_rplPl *GAM_RplFind(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && ((s_GAM_rplPl *)g_107ae9c8[i])->m_00 == id)
            return (s_GAM_rplPl *)g_107ae9c8[i];
    return 0;
}

class c_GNET_replay {
public:
    void ApplyPlayersStatus();

    unsigned char _00[0x24];
    unsigned int m_24;
    s_GAM_rplItem *m_28;
};

// FUNCTION: GAME 0x1016aee0
void c_GNET_replay::ApplyPlayersStatus()
{
    for (unsigned int i = 0; i < m_24; i++) {
        s_GAM_rplPl *p = GAM_RplFind(m_28[i].m_00);
        if (p) {
            memcpy(p->m_120, m_28[i].m_10, 0xa0);
            memcpy(p->m_1c0, m_28[i].m_b0, 0xa0);
            p->m_118 = m_28[i].m_08;
            p->m_11c = m_28[i].m_0c;
            if (p->m_f4) {
                p->m_f4->m_00 = m_28[i].m_04;
                p->m_f4->Func_10181510(0, 0, 0, 0);
            }
        } else
            COM_message("c_GNET_replay::ApplyPlayersStatus() failed");
    }
}

void GAM_101c5060();                                // 0x101c5060

struct s_GAM_colInit {
    int m_00;
    int m_04;
    int m_08;
};

// GLOBAL: GAME 0x10830020
s_COL_obj *g_10830020;
// GLOBAL: GAME 0x108302a4
int g_108302a4[0x28];
// GLOBAL: GAME 0x10830344
s_NOD *g_10830344;
// GLOBAL: GAME 0x10830348
s_NOD *g_10830348;

// FUNCTION: GAME 0x101c4f30
void GAM_WEAP_Init()
{
    GAM_101c5060();
    g_1082cab0 = 0;
    GAM_101c2b20("ini\\weap.txt", 0);
    if (g_1082cab0)
        COM_message("Compiling file 'ini\\weap.txt' errors: %d", g_1082cab0);
    g_1082cab0 = 0;
    GAM_101c2b20("ini\\weap2.txt", 0);
    if (g_1082cab0)
        COM_message("Compiling file 'ini\\weap2.txt' errors: %d", g_1082cab0);
    s_GAM_colInit ci;
    ci.m_00 = 0;
    ci.m_04 = 1;
    ci.m_08 = 0;
    g_10830020 = COL_OBJ_Create((s_COL_obj_init_info *)&ci);
    GAM_Tracks_Release();
    memset(g_108302a4, 0, sizeof(g_108302a4));
    g_10830344 = BES_Load("G\\Weapons\\vvh_btrap\\btrap_pin.bes", 0, 0);
    g_10830348 = BES_Load("G\\Weapons\\vvh_btrap\\btrap_wire2.bes", 0, 0);
}

struct s_GNET_mapInfo {
    char *m_00;
    char *m_04;
    unsigned char _08[0x20];
    char *m_28;
    int _2c;
    int m_30;
};

class c_GNET_mapList {
public:
    int Func_10102650(s_GNET_mapInfo **a, int *b, int *c); // 0x10102650
};

struct s_GNET_mission {
    char m_00[0x20];
    char m_20[0x40];
    char m_60[0x40];
    char m_a0[0x44];
    int m_e4;
};

// GLOBAL: GAME 0x107bdd0c
s_GNET_mission g_107bdd0c;

// FUNCTION: GAME 0x1014c090
void GNET_SRV_FillMissionName()
{
    s_GNET_mapInfo *mi;
    int a, b;
    if (((c_GNET_mapList *)g_10777f80)->Func_10102650(&mi, &b, &a)) {
        COM_message("GNET_SRV_FillMissionName() failed");
        return;
    }
    if (strlen(mi->m_04) > 0x1e) {
        COM_message("GNET_SRV_FillMissionName(): mission name too long: %s", mi->m_04);
        return;
    }
    strcpy(g_107bdd0c.m_00, mi->m_04);
    if (mi->m_28)
        strcpy(g_107bdd0c.m_20, mi->m_28);
    else
        g_107bdd0c.m_20[0] = 0;
    strcpy(g_107bdd0c.m_60, mi->m_04);
    strcpy(g_107bdd0c.m_a0, mi->m_00);
    g_107bdd0c.m_60[strlen(mi->m_04) - strlen(mi->m_00)] = 0;
    g_107bdd0c.m_e4 = mi->m_30;
}

static inline int GAM_VecSame(const c_Vector3 &a, c_Vector3 b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// FUNCTION: GAME 0x100c7eb0
void c_GAM_fakeEnemies::FakeEnemy_Remove(const c_Vector3 *pos)
{
    unsigned int i;
    if (pos) {
        for (i = 0; i < m_8cc; i++) {
            if (GAM_VecSame(m_8d0[i]->m_pos, *pos)) {
                if (m_8d0[i]) {
                    s_GAM_fakeEnemy *p = m_8d0[i];
                    p->Release();
                    if (p)
                        HeapFree(g_heap, 0, p);
                    m_8d0[i] = NULL;
                }
                m_8cc--;
                m_8d0[i] = m_8d0[m_8cc];
                return;
            }
        }
    } else {
        for (i = 0; i < m_8cc; i++) {
            if (!m_8d0[i]->m_n) {
                if (m_8d0[i]) {
                    s_GAM_fakeEnemy *p = m_8d0[i];
                    p->Release();
                    if (p)
                        HeapFree(g_heap, 0, p);
                    m_8d0[i] = NULL;
                }
                m_8cc--;
                m_8d0[i] = m_8d0[m_8cc];
                return;
            }
        }
    }
    COM_message("c_GAM_PLAY_group::FakeEnemy_Remove() failed");
}

struct s_GAM_addon {
    char *m_00;
    char *m_04;
    char *m_08;
};

class c_GAM_addons {
public:
    void Release();

    unsigned int m_00;
    s_GAM_addon *m_04;
    int m_08;
};

// FUNCTION: GAME 0x10036ad0
void c_GAM_addons::Release()
{
    if (!m_00)
        return;
    s_GAM_addon *cur = &m_04[m_08];
    if (cur->m_04) {
        char ff[0x10];
        char path[MAX_PATH];
        sprintf(path, "addons\\%s\\*.cbf", cur->m_04);
        char *f = BF_FindFirstFile(path, 0, (s_BF_FindFile *)ff);
        while (f) {
            int r = BF_UnloadBF(f);
            if (r)
                COM_message("BF_UnloadBF(%s) error %d", f, r);
            f = BF_FindNextFile((s_BF_FindFile *)ff);
        }
    }
    for (unsigned int i = 0; i < m_00; i++) {
        s_GAM_addon *a = &m_04[i];
        if (a->m_04) {
            HeapFree(g_heap, 0, a->m_04);
            a->m_04 = NULL;
        }
        if (a->m_00) {
            HeapFree(g_heap, 0, a->m_00);
            a->m_00 = NULL;
        }
        if (a->m_08) {
            HeapFree(g_heap, 0, a->m_08);
            a->m_08 = NULL;
        }
    }
    m_00 = 0;
    if (m_04) {
        HeapFree(g_heap, 0, m_04);
        m_04 = NULL;
    }
}

class c_GAM_eDirEnt {
public:
    void Func_100c8220();                           // 0x100c8220
    void Func_100c8350();                           // 0x100c8350

    int _00;
    unsigned char m_04;
    unsigned char _05[3];
    c_Vector3 m_08;
    c_Vector3 m_14;
    int m_20;
};

struct s_GAM_eDirGrp {
    unsigned char _00[0x20];
    c_GAM_eDirEnt m_20;
    unsigned char _44[0x8dc];
};

struct s_GAM_eDirSide {
    unsigned int m_00;
    s_GAM_eDirGrp *m_04;
    unsigned char _08[0x14];
};

struct s_GAM_eDirPl {
    unsigned char _00[8];
    unsigned int m_08;
    unsigned int m_0c;
};

class c_GAM_PLAY_infoD {
public:
    int GetEnemyDir(s_GAM_eDirPl *pl, c_Vector3 *dir);

    unsigned char _00[0x19c];
    s_GAM_eDirSide m_19c[10];
};

static inline void GAM_VecNormalize(c_Vector3 *v)
{
    float l = v->Length();
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

// FUNCTION: GAME 0x100c5920
int c_GAM_PLAY_infoD::GetEnemyDir(s_GAM_eDirPl *pl, c_Vector3 *dir)
{
    if (pl->m_08 >= 10) {
        COM_message("c_GAM_PLAY_info::GetEnemyDir() wrong side");
        return 0;
    }
    if (pl->m_0c >= m_19c[pl->m_08].m_00) {
        COM_message("c_GAM_PLAY_info::GetEnemyDir() undefined group");
        return 0;
    }
    c_GAM_eDirEnt *e = &m_19c[pl->m_08].m_04[pl->m_0c].m_20;
    if (!(e->m_04 & 1)) {
        e->Func_100c8220();
        if (!e->m_20)
            return 0;
        e->Func_100c8350();
    }
    *dir = e->m_14 - e->m_08;
    GAM_VecNormalize(dir);
    return 1;
}

struct s_GAM_grpDesc {
    int m_00;
    int _04;
    int m_08;
    float m_0c;
    float m_10;
};

class c_GAM_PLAY_groupI {
public:
    void Release();                                 // 0x100c7280
    void Func_100c7010();                           // 0x100c7010
    void Init(int id, s_GAM_grpDesc *d);            // 0x100c71c0

    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    void *m_10;
    int m_14;
    float m_18;
    float m_1c;
    c_GAM_PLAY_groupI *m_20;
    int m_24[7];
    int m_40;
    unsigned char _44[0x708];
    int m_74c;
    int m_750;
    unsigned char _754[0x178];
    int m_8cc;
    unsigned char _8d0[0x40];
    int m_910[4];
};

// STUB: GAME 0x100c71c0 store scheduling around the inlined memset
void c_GAM_PLAY_groupI::Init(int id, s_GAM_grpDesc *d)
{
    Release();
    m_00 = id;
    m_04 = 0;
    memset(m_910, 0, sizeof(m_910));
    m_08 = d->m_08;
    m_0c = 0;
    m_10 = HeapAlloc(g_heap, 0, m_08 * 4);
    m_14 = 0;
    m_18 = d->m_0c * d->m_0c;
    m_1c = d->m_10;
    if (m_1c < 10.0f)
        m_1c = 50.0f;
    m_20 = this;
    m_40 = 0;
    m_1c = m_1c * m_1c;
    memset(m_24, 0, sizeof(m_24));
    m_74c = 1;
    m_750 = 1;
    Func_100c7010();
    m_8cc = 0;
}

struct s_GAM_sideDesc {
    int m_00;
    unsigned int m_04;
};

class c_GAM_PLAY_side {
public:
    void Init(s_GAM_sideDesc *d);                   // 0x100c6dd0

    int m_00;
    int m_04;
    short *m_08;
    unsigned int m_0c;
    c_GAM_PLAY_groupI *m_10;
};

// FUNCTION: GAME 0x100c6dd0
void c_GAM_PLAY_side::Init(s_GAM_sideDesc *d)
{
    if (m_08) {
        HeapFree(g_heap, 0, m_08);
        m_08 = NULL;
    }
    m_04 = 0;
    m_00 = 0;
    for (unsigned int i = 0; i < m_0c; i++)
        m_10[i].Release();
    if (m_10) {
        HeapFree(g_heap, 0, m_10);
        m_10 = NULL;
    }
    m_0c = 0;
    m_04 = d->m_00;
    m_00 = 0;
    m_08 = (short *)HeapAlloc(g_heap, 0, m_04 * 2);
    m_0c = d->m_04;
    m_10 = (c_GAM_PLAY_groupI *)HeapAlloc(g_heap, 0, m_0c * sizeof(c_GAM_PLAY_groupI));
    memset(m_10, 0, m_0c * sizeof(c_GAM_PLAY_groupI));
}

struct s_GAM_hitEnt {
    unsigned char _00[4];
    s_GAM_hitEnt *m_04;
    unsigned char _08[0x54];
    int m_5c;
    unsigned char _60[8];
    unsigned int m_68;
    s_GAM_hitEnt **m_6c;
    unsigned char _70[0x18];
    int m_88;
};

struct s_GAM_hit24 {
    int m[9];
};

// FUNCTION: GAME 0x1008a7f0
void GAM_CollectHitPos(s_GAM_hitEnt *e)
{
    if (e->m_88) {
        if ((unsigned int)(g_1054cab8 + 0x28) > (unsigned int)g_1022db34) {
            g_1022db34 += 0x1000;
            char *p = (char *)HeapAlloc(g_heap, 0, g_1022db34);
            memcpy(p, g_106a2c4c, g_1054cab8);
            if (g_106a2c4c)
                HeapFree(g_heap, 0, g_106a2c4c);
            g_106a2c4c = p;
        }
        *(s_GAM_hit24 *)((char *)g_106a2c4c + g_1054cab8) = *(s_GAM_hit24 *)e->m_04->m_5c;
        g_1054cab8 += 0x24;
        *(int *)((char *)g_106a2c4c + g_1054cab8) = *(int *)e->m_04;
        g_1054cab8 += 4;
    }
    for (unsigned int i = 0; i < e->m_68; i++)
        GAM_CollectHitPos(e->m_6c[i]);
}

struct s_GAM_adbf0 {
    unsigned int *m_00;
    int m_04;
};

class c_GAM_itemA {
public:
    void Func_100cb820();                           // 0x100cb820
};

// GLOBAL: GAME 0x106adbf0
unsigned int g_106adbf0;
// GLOBAL: GAME 0x106ad6cc
s_GAM_adbf0 *g_106ad6cc;
// GLOBAL: GAME 0x106ae1ec
int g_106ae1ec;
extern c_GAM_itemA **g_106ad2a8;
extern unsigned int g_106aff10;

// FUNCTION: GAME 0x100cc910
void GAM_ITEMS_Release()
{
    unsigned int i;
    for (i = 0; i < g_106adbf0; i++)
        *g_106ad6cc[i].m_00 &= ~3;
    g_106adbf0 = 0;
    if (g_106ad6cc) {
        HeapFree(g_heap, 0, g_106ad6cc);
        g_106ad6cc = NULL;
    }
    for (i = 0; i < g_106aff10; i++) {
        if (g_106ad2a8[i]) {
            g_106ad2a8[i]->Func_100cb820();
            g_106ad2a8[i] = NULL;
        }
    }
    if (g_106ad2a8) {
        HeapFree(g_heap, 0, g_106ad2a8);
        g_106ad2a8 = NULL;
    }
    g_106ae1ec = 0;
    g_106aff10 = 0;
}

// FUNCTION: GAME 0x100cfc60
s_GAM_pe8 *GAM_LoadPe8(char *name)
{
    for (unsigned int i = 0; i < g_106c2be4; i++) {
        char *s = (char *)g_106ad2ac[i]->m_00;
        if (COM_TXT_strings_same(s, name))
            return g_106ad2ac[i];
    }
    s_GAM_pe8 *e = (s_GAM_pe8 *)HeapAlloc(g_heap, 0, sizeof(s_GAM_pe8));
    g_106ad2ac[g_106c2be4] = e;
    e->m_00 = HeapAlloc(g_heap, 0, strlen(name) + 1);
    strcpy((char *)e->m_00, name);
    e->m_04 = GAM_10031f40(name);
    g_106c2be4++;
    return g_106ad2ac[g_106c2be4 - 1];
}

struct s_GAM_ent0c {
    int _00[2];
    void *m_08;
};

class c_GAM_dabTab {
public:
    void Release();                                 // 0x100daab0

    void *m_00[0x80];
    unsigned int m_200;
    unsigned int m_204;
    s_GAM_ent0c *m_208;
    s_GAM_ent0c *m_20c;
};

// FUNCTION: GAME 0x100daab0
void c_GAM_dabTab::Release()
{
    unsigned int i;
    for (i = 0; i < 0x80; i++) {
        if (m_00[i]) {
            HeapFree(g_heap, 0, m_00[i]);
            m_00[i] = NULL;
        }
    }
    for (i = 0; i < m_200; i++) {
        if (m_208[i].m_08) {
            HeapFree(g_heap, 0, m_208[i].m_08);
            m_208[i].m_08 = NULL;
        }
    }
    if (m_208) {
        HeapFree(g_heap, 0, m_208);
        m_208 = NULL;
    }
    m_200 = 0;
    for (i = 0; i < m_204; i++) {
        if (m_20c[i].m_08) {
            HeapFree(g_heap, 0, m_20c[i].m_08);
            m_20c[i].m_08 = NULL;
        }
    }
    if (m_20c) {
        HeapFree(g_heap, 0, m_20c);
        m_20c = NULL;
    }
    m_204 = 0;
}

struct s_GAM_eba40 {
    void *m[12];
};

#define GAM_HFREE(p) \
    if (p) { \
        HeapFree(g_heap, 0, p); \
        p = NULL; \
    }

// FUNCTION: GAME 0x100eba40
int GAM_FreeMeshA(int a, s_GAM_eba40 *p)
{
    GAM_HFREE(p->m[3]);
    GAM_HFREE(p->m[5]);
    GAM_HFREE(p->m[7]);
    GAM_HFREE(p->m[0]);
    GAM_HFREE(p->m[1]);
    GAM_HFREE(p->m[2]);
    GAM_HFREE(p->m[11]);
    GAM_HFREE(p->m[8]);
    GAM_HFREE(p->m[9]);
    GAM_HFREE(p->m[10]);
    if (p)
        HeapFree(g_heap, 0, p);
    return 1;
}

struct s_GAM_eea00 {
    unsigned char _00[0x3c];
    void *m_3c;
    void *m_40;
    void *m_44;
    void *m_48;
    void *m_4c;
    void *m_50;
};

// FUNCTION: GAME 0x100eea00
int GAM_FreeMeshB(int a, s_GAM_eea00 *p)
{
    GAM_HFREE(p->m_3c);
    GAM_HFREE(p->m_44);
    GAM_HFREE(p->m_4c);
    GAM_HFREE(p->m_40);
    GAM_HFREE(p->m_48);
    GAM_HFREE(p->m_50);
    if (p)
        HeapFree(g_heap, 0, p);
    return 1;
}

struct s_GAM_edae0 {
    unsigned int m_00;
    void **m_04;
    void *m_08;
    unsigned int m_0c;
    void **m_10;
    void **m_14;
    void *m_18;
};

// FUNCTION: GAME 0x100edae0
void GAM_FreeNames(s_GAM_edae0 *p)
{
    unsigned int i;
    for (i = 0; i < p->m_00; i++) {
        GAM_HFREE(p->m_04[i]);
    }
    for (i = 0; i < p->m_0c; i++) {
        GAM_HFREE(p->m_10[i]);
        GAM_HFREE(p->m_14[i]);
    }
    GAM_HFREE(p->m_04);
    GAM_HFREE(p->m_10);
    GAM_HFREE(p->m_14);
    GAM_HFREE(p->m_08);
    GAM_HFREE(p->m_18);
}

struct s_GAM_col2 {
    unsigned char _00[0x18];
    float m_18;
    int _1c[2];
    float m_24;
    float m_28;
    float m_2c;
};

class c_GAM_colFile {
public:
    void Load(char *name);                          // 0x1011ba00

    unsigned char _00[0x94];
    char *m_94;
};

struct s_GAM_ref3 {
    int m_00;
    char *m_04;
    s_NOD *m_08;
};

class c_GAM_nodCache {
public:
    unsigned int AddRef(char *name);                // 0x101274b0

    int _00;
    s_GAM_ref3 _pad;
    s_GAM_ref3 m_items[0x40];
};

class c_GAM_txtRec {
public:
    void Set(char *a, char *b, int *rc, int v);     // 0x101410f0

    char *m_00;
    int _04;
    int m_08[4];
    char *m_18;
    int m_1c;
};

struct s_GAM_int4 {
    int m[4];
};

// FUNCTION: GAME 0x101410f0
void c_GAM_txtRec::Set(char *a, char *b, int *rc, int v)
{
    if (a) {
        m_00 = (char *)HeapAlloc(g_heap, 0, strlen(a) + 1);
        strcpy(m_00, a);
    } else
        m_00 = NULL;
    if (b) {
        m_18 = (char *)HeapAlloc(g_heap, 0, strlen(b) + 1);
        strcpy(m_18, b);
    } else
        m_18 = NULL;
    if (rc)
        *(s_GAM_int4 *)m_08 = *(s_GAM_int4 *)rc;
    else
        memset(m_08, 0, sizeof(m_08));
    m_1c = v;
}

struct s_GAM_ent20 {
    unsigned char _00[0x18];
    void *m_18;
    int _1c;
};

struct s_GAM_ent28 {
    void *m_00;
    unsigned char _04[0x24];
};

class c_GAM_147170 {
public:
    void Release();                                 // 0x10147170

    unsigned char _00[0xc];
    unsigned int m_0c;
    int m_10;
    s_GAM_ent20 *m_14;
    unsigned int m_18;
    int m_1c;
    s_GAM_ent28 *m_20;
    int m_24;
    unsigned char _28[0x504];
    int m_52c;
};

// FUNCTION: GAME 0x10147170
void c_GAM_147170::Release()
{
    unsigned int i;
    for (i = 0; i < m_0c; i++) {
        s_GAM_ent20 *e = &m_14[i];
        GAM_HFREE(e->m_18);
    }
    GAM_HFREE(m_14);
    m_0c = 0;
    m_10 = 0;
    for (i = 0; i < m_18; i++) {
        s_GAM_ent28 *e = &m_20[i];
        if (e->m_00) {
            GAM_10032ba0(e->m_00);
            e->m_00 = NULL;
        }
    }
    GAM_HFREE(m_20);
    m_18 = 0;
    m_1c = 0;
    m_24 = 0;
    m_52c = 0;
}

class c_GAM_bbox84 {
public:
    int Init(int *src, int ctx);                    // 0x1016bea0

    unsigned char _00[0xc];
    int m_0c;
    unsigned char _10[0x74];
};

class c_GAM_list84 {
public:
    int Add(int *src);                              // 0x1016d4b0

    int m_00;
    unsigned int m_04;
    c_GAM_bbox84 *m_08;
};

// FUNCTION: GAME 0x1016d4b0
int c_GAM_list84::Add(int *src)
{
    for (unsigned int i = 0; i < m_04; i++)
        if (m_08[i].m_0c == *src)
            return 0;
    c_GAM_bbox84 *p = (c_GAM_bbox84 *)HeapAlloc(g_heap, 0, (m_04 + 1) * sizeof(c_GAM_bbox84));
    if (m_04) {
        memcpy(p, m_08, m_04 * sizeof(c_GAM_bbox84));
        GAM_HFREE(m_08);
    }
    c_GAM_bbox84 *e = &p[m_04];
    m_08 = p;
    int r = e->Init(src, m_00);
    if (r)
        m_04++;
    return r;
}

class c_GAM_e6d50 {
public:
    int Parse(char *buf, unsigned int len);         // 0x100e7f90
    int LoadFile(char *name);                       // 0x100e6d50

    unsigned char _00[8];
    int m_08;
};

// FUNCTION: GAME 0x100e6d50
int c_GAM_e6d50::LoadFile(char *name)
{
    if (!m_08)
        return 0;
    void *f = BF_FileOpen(name, 0x80000000);
    if (!f)
        return 0;
    int n = (int)BF_FileSize(f);
    char *b = (char *)HeapAlloc(g_heap, 0, n + 4);
    if (!b) {
        BF_FileClose(f);
        return 0;
    }
    GAM_ZeroMem(b, n + 4);
    BF_FileRead(f, b, n);
    Parse(b, n);
    HeapFree(g_heap, 0, b);
    BF_FileClose(f);
    return 1;
}

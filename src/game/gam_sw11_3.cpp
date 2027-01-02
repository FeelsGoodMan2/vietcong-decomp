#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

class c_Vector3 {
public:
    float x, y, z;
};
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

struct s_NOD;
struct s_BF_BF;
class c_POS;
class c_Matrix;
class c_ISKE;
class c_ske_stream;
class c_SPO_Walker;
class c_PHS_do;
struct s_CNS_command;
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *t, unsigned long f);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) unsigned __int64 BF_FileSize(char *name);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *h);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long f);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long f, int a);
__declspec(dllimport) unsigned __int64 BF_FileSeek(void *h, unsigned __int64 p);
__declspec(dllimport) unsigned long BF_FileRead(void *h, void *buf, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *h);
__declspec(dllimport) int BF_GetFileInfo(void *h, s_BF_BF *i);
__declspec(dllimport) void CNS_AddCommand(s_CNS_command *c);
__declspec(dllimport) void CNS_DelCommand(s_CNS_command *c);
__declspec(dllimport) void CNS_AddTxtSysTime(char *t);
__declspec(dllimport) void CNS_AddTxt(char *t);
__declspec(dllimport) s_NOD *BES_NOD_GetSubEntity(s_NOD *n, char *name);
__declspec(dllimport) void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m);
__declspec(dllimport) void PHS_ObjectIsTeleported(c_PHS_do *o);
__declspec(dllimport) int PHS_SetObjectFrozenFlag(c_PHS_do *o, int f);
__declspec(dllimport) void PHS_MoveObjectToFreeSpace(c_PHS_do *o, int n, float f);
__declspec(dllimport) void PHS_StabilizeObject(c_PHS_do *o);
__declspec(dllimport) c_SPO_Walker *SPO_WALKER_Create();
__declspec(dllimport) void SPO_WALKER_Teleport(c_SPO_Walker *w, c_Vector3 *p, float r);
__declspec(dllimport) void SPO_UpdateNodSPOWalker(s_NOD *n, c_SPO_Walker *w);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long f, void *p);
__declspec(dllimport) unsigned long XBES_Add_Scene(s_NOD *n);
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *n);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) c_ISKE *BES_GetFirst_ISKE(s_NOD *n);
__declspec(dllimport) void BES_NOD_SetI3DobjFlags(s_NOD *n, unsigned long f);
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *name);
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);

int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src); // 0x10023950
int GAM_FtoI(float f);                              // 0x10023d80

struct s_GAM_mpRec {
    int m_0;
    unsigned short m_4, m_6, m_8, m_a, m_c, m_e, m_10, m_12;
    float m_14;
    unsigned int m_18, m_1c, m_20, m_24, m_28, m_2c, m_30;
    int _34[23];
    int m_90, m_94, m_98, m_9c, m_a0, m_a4, m_a8;
};
struct s_GAM_mpNam { int m_0; int m_4; unsigned short *m_8; };
struct s_GAM_mpMap { int m_0; int m_4; unsigned short *m_8; int _0c[2]; };
class c_GAM_mpList {
public:
    void GetText(unsigned short *out, int kind, unsigned int col); // 0x100e2460
    int _000[120];
    s_GAM_mpRec *m_1e0;
    int _1e4[2];
    s_GAM_mpNam *m_1ec; unsigned int m_1f0;
    s_GAM_mpNam *m_1f4; unsigned int m_1f8;
    s_GAM_mpNam *m_1fc; unsigned int m_200;
    s_GAM_mpNam *m_204; unsigned int m_208;
    s_GAM_mpNam *m_20c; unsigned int m_210;
    s_GAM_mpMap *m_214; unsigned int m_218;
};
inline void MP_Lookup(int id, s_GAM_mpNam *t, unsigned short *out, unsigned int n)
{
    *out = 0;
    for (unsigned int i = 0; i < n; i++)
        if (t[i].m_0 == id) {
            GAM_WSprintf(out, t[i].m_8);
            return;
        }
}

// FUNCTION: GAME 0x100e2460
void c_GAM_mpList::GetText(unsigned short *out, int kind, unsigned int col)
{
    s_GAM_mpRec *r = m_1e0;
    unsigned short *v = out;
    if (!(kind)) {
        switch (col) {
        case 0:
            GAM_WSprintf(v, L"%04d.%02d.%02d", r->m_4, r->m_6, r->m_a);
            break;
        case 1:
            GAM_WSprintf(v, L"%02d:%02d:%02d", r->m_c, r->m_e, r->m_10);
            break;
        case 2:
            GAM_WSprintf(v, L"%02d:%02d:%02d", GAM_FtoI(r->m_14 * 0.00027777778f), GAM_FtoI(r->m_14 * 0.016666668f) % 60, GAM_FtoI(r->m_14) % 60);
            break;
        case 3:
            GAM_WSprintf(v, L"%d", r->m_18);
            break;
        case 4:
            GAM_WSprintf(v, L"%d", r->m_1c);
            break;
        case 5:
            GAM_WSprintf(v, L"%d", r->m_20);
            break;
        case 6:
            GAM_WSprintf(v, L"%d", r->m_24);
            break;
        case 7:
            if (r->m_14 < 1.0f)
                r->m_14 = 1.0f;
            GAM_WSprintf(v, L"%2.2f", r->m_18 * 60.0f / r->m_14);
            break;
        case 8:
            if (r->m_28)
                GAM_WSprintf(v, L"%d %%", GAM_FtoI((float)r->m_2c / r->m_28 * 100.0f));
            else
                GAM_WSprintf(v, L"0 %%");
            break;
        case 9:
            if (r->m_30) {
                unsigned short *w = out;
                GAM_WcsCpy(v, WTXT_Get(r->m_30));
            }
            else
                GAM_WcsCpy(v, L"---");
            int q = kind;
            break;
        }
    }
    else if (kind == 2) {
        switch (col) {
        case 0:
            {
                s_GAM_mpMap *m = m_214;
                *v = 0;
                for (int i = 0; i < m_218; i++, m++) {
                    if (m->m_0 == r->m_90)
                        GAM_WcsCpy(v, m->m_8);
                }
                break;
            }
        case 1:
            GAM_WcsCpy(v, WTXT_Get(r->m_a8 + 0x20dd));
            break;
        case 2:
            MP_Lookup(r->m_94, m_1ec, v, m_1f0);
            break;
        case 3:
            MP_Lookup(r->m_98, m_1fc, v, m_200);
            break;
        case 4:
            MP_Lookup(r->m_9c, m_1f4, v, m_1f8);
            break;
        case 5:
            MP_Lookup(r->m_a0, m_204, v, m_208);
            break;
        case 6:
            MP_Lookup(r->m_a4, m_20c, v, m_210);
            break;
        }
    }
}

void *GAM_101d5acf(unsigned int size);              // 0x101d5acf
void GAM_101d59e6(void *p);                         // 0x101d59e6

struct s_GAM_iskeH { int _00[3]; void *m_c; };
class c_GAM_skeScene {
public:
    int Load(char *name, char **n);
    void Release();                                 // 0x100b1110
    s_NOD *m_nod;
    s_GAM_iskeH *m_4;
    c_ske_stream *m_anims[20];
};
inline void c_GAM_skeScene::Release()
{
    for (int i = 0; i < 20; i++) {
        if (m_anims[i]) {
            ISKE_Release_c_AnimData(m_anims[i]);
            m_anims[i] = NULL;
        }
    }
    if (m_nod) {
        XBES_Remove_Scene(m_nod);
        BES_ReleaseNOD(m_nod);
        m_nod = NULL;
        m_4 = 0;
    }
}
inline int c_GAM_skeScene::Load(char *name, char **n)
{
    memset(m_anims, 0, sizeof(m_anims));
    m_nod = NULL;
    if (!BF_FileExist(name))
        return -1;
    m_nod = BES_Load(name, 8, 0);
    XBES_Add_Scene(m_nod);
    m_4 = (s_GAM_iskeH *)BES_GetFirst_ISKE(m_nod);
    m_4->m_c = HeapAlloc(g_1077774c, 0, 0x3c);
    BES_NOD_SetI3DobjFlags(m_nod, 0xc00);
    m_anims[1] = SKE_LoadAnimData(n[0]);
    if (!m_anims[1]) { Release(); return -2; }
    m_anims[2] = SKE_LoadAnimData(n[1]);
    if (!m_anims[2]) { Release(); return -3; }
    m_anims[0] = SKE_LoadAnimData(n[2]);
    if (!m_anims[0]) { Release(); return -4; }
    m_anims[3] = SKE_LoadAnimData(n[3]);
    if (!m_anims[3]) { Release(); return -5; }
    m_anims[4] = SKE_LoadAnimData(n[4]);
    if (!m_anims[4]) { Release(); return -6; }
    m_anims[5] = SKE_LoadAnimData(n[5]);
    if (!m_anims[5]) { Release(); return -7; }
    return 0;
}

struct s_GAM_duck { int _00[38]; s_GAM_duck *m_98; };
struct s_GAM_duckG { c_Vector3 m_0; float m_c; s_GAM_duck *m_10; s_GAM_duckG *m_14; };
struct s_GAM_duckL { s_GAM_duckG *m_0; c_GAM_skeScene m_4; int m_5c; };
extern char *g_102031d8;
extern char *g_102031dc[6];
int GAM_DuckInit(s_GAM_duck *d, c_Vector3 *p, float r, c_GAM_skeScene *s, float a, float b, float c); // 0x100b6c90

static inline int GAM_SceneOpen(c_GAM_skeScene *s, char *name)
{
    memset(s->m_anims, 0, sizeof(s->m_anims));
    s->m_nod = NULL;
    if (BF_FileExist(name)) {
        s->m_nod = BES_Load(name, 8, 0);
        XBES_Add_Scene(s->m_nod);
        s->m_4 = (s_GAM_iskeH *)BES_GetFirst_ISKE(s->m_nod);
        s->m_4->m_c = HeapAlloc(g_1077774c, 0, 0x3c);
        BES_NOD_SetI3DobjFlags(s->m_nod, 0xc00);
        return 1;
    }
    return 0;
}

static inline int GAM_ScenePut(c_GAM_skeScene *s, int i, c_ske_stream *a)
{
    s->m_anims[i] = a;
    if (!s->m_anims[i])
        return 0;
    return 1;
}

// FUNCTION: GAME 0x100b8ea0
int GAM_DuckAdd(s_GAM_duckL *l, c_Vector3 *p, float r, unsigned int n, float t)
{
    if (n > 0) {
        if (!l->m_5c) {
            if (!GAM_SceneOpen(&l->m_4, g_102031d8))
                return -1;
            if (!GAM_ScenePut(&l->m_4, 1, SKE_LoadAnimData(g_102031dc[0]))) { l->m_4.Release(); return -2; }
            if (!GAM_ScenePut(&l->m_4, 2, SKE_LoadAnimData(g_102031dc[1]))) { l->m_4.Release(); return -3; }
            if (!GAM_ScenePut(&l->m_4, 0, SKE_LoadAnimData(g_102031dc[2]))) { l->m_4.Release(); return -4; }
            if (!GAM_ScenePut(&l->m_4, 3, SKE_LoadAnimData(g_102031dc[3]))) { l->m_4.Release(); return -5; }
            if (!GAM_ScenePut(&l->m_4, 4, SKE_LoadAnimData(g_102031dc[4]))) { l->m_4.Release(); return -6; }
            if (!GAM_ScenePut(&l->m_4, 5, SKE_LoadAnimData(g_102031dc[5]))) { l->m_4.Release(); return -7; }
            l->m_5c = 1;
        }
        s_GAM_duckG *g = (s_GAM_duckG *)GAM_101d5acf(sizeof(s_GAM_duckG));
        if (!g) {
            l->m_4.Release();
            l->m_5c = 0;
            return -10;
        }
        g->m_0 = *p;
        g->m_c = t < 0.001f ? 100000.0f : t;
        g->m_10 = NULL;
        g->m_14 = l->m_0;
        l->m_0 = g;
        for (unsigned int i = 0; i < n; i++) {
            s_GAM_duck *d = (s_GAM_duck *)GAM_101d5acf(sizeof(s_GAM_duck));
            if (!d)
                return -8;
            if (GAM_DuckInit(d, p, r, &l->m_4, 3.0f, 12.0f, 10.0f)) {
                GAM_101d59e6(d);
                return -9;
            }
            d->m_98 = g->m_10;
            g->m_10 = d;
        }
    }
    return 0;
}

struct s_GAM_matP;
struct s_GAM_mat { float m[4][4]; };
class c_GAM_pos {
public:
    s_GAM_mat *GetMat() { char m[64]; GetWorld((s_GAM_matP *)m); return &m_c; }
    void GetWorld(s_GAM_matP *m);                   // 0x10032ee0
    int _00[3];
    s_GAM_mat m_c;
};
struct s_GAM_nodP { int _00; c_GAM_pos *m_4; char m_8[0x74]; int m_7c; };
struct s_GAM_phsP { int _00; s_GAM_nodP *m_4; };
class c_GAM_item {
public:
    void Init(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11); // 0x100ca880
    int _00;
    void *m_4;
    int m_8;
    s_NOD *m_c;
    int _10[2];
    s_GAM_phsP *m_18;
    int _1c[3];
    c_SPO_Walker *m_28;
    int _2c[90];
};
inline char *IT_NodName(s_GAM_nodP *n) { return n->m_8; }
extern int g_106aff10, g_106ae1ec;
extern c_GAM_item **g_106ad2a8;
inline c_Vector3 IT_MatPos(const s_GAM_mat *m)
{
    c_Vector3 v;
    if (!m) {
        c_Vector3 z;
        memset(&z, 0, sizeof(z));
        return z;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}

static __forceinline c_Vector3 IT_ItemPos(const s_GAM_mat *m)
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

static __forceinline void IT_PlaceWalker(c_GAM_item *it)
{
    if (!it->m_28) {
        it->m_28 = SPO_WALKER_Create();
        c_Vector3 v = IT_ItemPos(it->m_18->m_4->m_4->GetMat());
        SPO_WALKER_Teleport(it->m_28, &v, 0.4f);
    }
}

// FUNCTION: GAME 0x100cc2c0
c_GAM_item *GAM_ItemCreate(int type, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int stab, s_GAM_nodP *from,
                           int a11, int a12, int a13, int flags)
{
    COM_EXCP_SetProc(0, 0xe3116);
    if (g_106aff10 == g_106ae1ec) {
        COM_EXCP_SetProc(0, 0xe3117);
        c_GAM_item **t = (c_GAM_item **)HeapAlloc(g_1077774c, 0, (g_106ae1ec + 100) * sizeof(c_GAM_item *));
        COM_EXCP_SetProc(0, 0xe3118);
        if (g_106ad2a8) {
            memcpy(t, g_106ad2a8, g_106aff10 * sizeof(c_GAM_item *));
            GFREE(g_106ad2a8);
        }
        COM_EXCP_SetProc(0, 0xe3119);
        g_106ae1ec += 100;
        g_106ad2a8 = t;
        COM_EXCP_SetProc(0, 0xe311a);
    }
    COM_EXCP_SetProc(0, 0xe311b);
    COM_EXCP_SetProc(0, 0xe311c);
    g_106ad2a8[g_106aff10] = (c_GAM_item *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_item));
    memset(g_106ad2a8[g_106aff10], 0, sizeof(c_GAM_item));
    COM_EXCP_SetProc(0, 0xe311d);
    g_106ad2a8[g_106aff10]->Init(type, a2, a3, a4, a5, a6, a7, a8, a11, a12, a13);
    COM_EXCP_SetProc(0, 0xe311e);
    if (from) {
        COM_EXCP_SetProc(0, 0xe311f);
        s_GAM_nodP *n;
        if (from->m_7c == 0x13)
            n = from;
        else {
            char *q = g_106ad2a8[g_106aff10]->m_18->m_4->m_8;
            n = (s_GAM_nodP *)BES_NOD_GetSubEntity((s_NOD *)from, q);
        }
        COM_EXCP_SetProc(0, 0xe3120);
        if (n) {
            COM_EXCP_SetProc(0, 0xe3121);
            BES_POS_FillMoveFromMatrix((c_POS *)g_106ad2a8[g_106aff10]->m_18->m_4->m_4, (c_Matrix *)n->m_4->GetMat());
            PHS_ObjectIsTeleported((c_PHS_do *)g_106ad2a8[g_106aff10]->m_18);
            PHS_SetObjectFrozenFlag((c_PHS_do *)g_106ad2a8[g_106aff10]->m_18, 1);
            COM_EXCP_SetProc(0, 0xe3122);
            c_GAM_item *it = g_106ad2a8[g_106aff10];
            IT_PlaceWalker(it);
            SPO_UpdateNodSPOWalker(it->m_c, it->m_28);
        } else
            COM_message("GAM_ITEM_Create() set_from failed [ %s ]", from->m_8);
        COM_EXCP_SetProc(0, 0xe3123);
    }
    COM_EXCP_SetProc(0, 0xe3124);
    if (a3 && (flags & 2)) {
        COM_EXCP_SetProc(0, 0x8deb72);
        PHS_MoveObjectToFreeSpace((c_PHS_do *)g_106ad2a8[g_106aff10]->m_18, 25, 0.1f);
        COM_EXCP_SetProc(0, 0x8deb7d);
    }
    if (stab) {
        COM_EXCP_SetProc(0, 0xe3125);
        PHS_StabilizeObject((c_PHS_do *)g_106ad2a8[g_106aff10]->m_18);
        COM_EXCP_SetProc(0, 0xe3126);
    }
    COM_EXCP_SetProc(0, 0xe3127);
    ++g_106aff10;
    switch (type) {
    case 0x8c:
    case 0x95: {
        void *o = g_106ad2a8[g_106aff10 - 1]->m_4;
        SNDS_PlaySound(0, 0x943, COM_SndCtrl_Create(o, 0x18, 0), 0x18, 0, 0x80000d00, 0, 0);
        break;
    }
    case 0x88:
    case 0x89:
    case 0x93: {
        void *o = g_106ad2a8[g_106aff10 - 1]->m_4;
        SNDS_PlaySound(0, 0x952, COM_SndCtrl_Create(o, 0x18, 0), 0x18, 0, 0x80000d00, 0, 0);
        break;
    }
    }
    COM_EXCP_SetProc(0, 0xe3128);
    return g_106ad2a8[g_106aff10 - 1];
}

struct s_GAM_dllReq {
    unsigned int m_0;
    int m_4;
    int m_8;
    unsigned int m_c;
    unsigned int m_10;
    unsigned int m_14;
};
struct s_GAM_bfInfo { void *m_0; int m_4; int m_8; int _0c[5]; int m_20; int m_24; int m_28; int _2c[7]; };
class c_GAM_plK { public: void Kill(int a); };      // 0x101575b0
class c_GAM_hits { public: void Add(int id, char c); }; // 0x1016bc50
class c_GAM_netA { public: void Send(int to, void *msg, unsigned char len, int flags); }; // 0x10149c80
class c_GAM_banList { public: int RemoveIp(char *ip); }; // 0x10141bd0
extern c_GAM_hits g_107c03b0;
extern c_GAM_netA g_107793b0;
extern c_GAM_banList g_107793a0;
void GAM_NetSendRaw(s_GAM_dllReq *r);               // 0x10111ab0
void GAM_HB_CB_MsgToSrv(s_GAM_dllReq *r);           // 0x10111b60
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
c_GAM_plK *GAM_MP_FindPlayer(int id);               // 0x1014b590
int GAM_101b7000(int *a, unsigned int *b);          // 0x101b7000
class c_GAM_drv12 {
public:
    V16(A) V16(B) V16(C) V16(D) V16(E) V16(F) V16(G) V16(H) V4(I) V4(J) V4(K) virtual void Z140();
    virtual int V234(int a, int b, int c, int d, int e); // 0x234
};
extern c_GAM_drv12 *g_1077748c;

// Host services requested by the anti-cheat library.
// FUNCTION: GAME 0x10111c30
void GAM_HB_Callback(s_GAM_dllReq *r)
{
    switch (r->m_0) {
    case 1:
        r->m_4 = BF_FileExist((char *)r->m_8);
        break;
    case 2:
        r->m_4 = (int)BF_FileSize((char *)r->m_8);
        break;
    case 3: {
        r->m_4 = 0;
        void *h = BF_FileOpen((char *)r->m_8, 0, 0);
        if (h) {
            unsigned int n = (unsigned int)BF_FileSize(h);
            if (r->m_10 + r->m_14 <= n) {
                BF_FileSeek(h, r->m_10);
                BF_FileRead(h, (void *)r->m_c, r->m_14);
                BF_FileClose(h);
                r->m_4 = 1;
            }
        }
        break;
    }
    case 4: {
        r->m_4 = 0;
        void *h = BF_FileOpen((char *)r->m_8, 0, 0);
        if (h) {
            s_GAM_bfInfo i;
            BF_GetFileInfo(h, (s_BF_BF *)&i);
            BF_FileClose(h);
            if (i.m_0 != h) {
                r->m_4 = 1;
                r->m_c = i.m_8;
                if (i.m_28)
                    r->m_10 = i.m_28;
                else
                    r->m_10 = i.m_20;
            }
        }
        break;
    }
    case 10:
        GAM_NetSendRaw(r);
        break;
    case 11:
        GAM_HB_CB_MsgToSrv(r);
        break;
    case 20: {
        char b[2];
        b[0] = 0x4d;
        b[1] = 8;
        GAM_NetSend(r->m_4, b, 2, 1, 0);
        g_107c03b0.Add(r->m_4, 8);
        break;
    }
    case 21: {
        c_GAM_plK *p = GAM_MP_FindPlayer(r->m_4);
        if (p)
            p->Kill(50);
        break;
    }
    case 30:
        CNS_AddCommand((s_CNS_command *)r->m_4);
        break;
    case 31:
        CNS_DelCommand((s_CNS_command *)r->m_4);
        break;
    case 32:
        if (r->m_8)
            CNS_AddTxtSysTime((char *)r->m_4);
        else
            CNS_AddTxt((char *)r->m_4);
        break;
    case 40: {
        unsigned char b[256];
        b[0] = (unsigned char)r->m_8;
        if (r->m_c > 254)
            r->m_c = 254;
        memcpy(b + 1, (void *)r->m_10, r->m_c);
        g_107793b0.Send(r->m_4, b, (unsigned char)(r->m_c + 1), 0);
        break;
    }
    case 41:
        if (g_1077748c)
            r->m_14 = g_1077748c->V234(r->m_4, r->m_8, r->m_c, 0, r->m_10);
        else
            r->m_14 = 0;
        break;
    case 42:
        r->m_4 = GAM_101b7000(&r->m_8, &r->m_c);
        break;
    case 50:
        r->m_4 = g_107793a0.RemoveIp((char *)r->m_8);
        break;
    }
}

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrUpr(char *s);                            // 0x10023580
class c_GAM_comboP {
public:
    unsigned int AddItemA(char *t);                 // 0x1000b260
    int Find(int a, char *t);                       // 0x1000b3a0
    void SetSel(int i, int f);                      // 0x1000b440
};
class c_GAM_dlgCtl {
public:
    int LoadFile(char *name, int def);              // 0x1010a290
    int LoadCfg(char *name, int f);                 // 0x10109e40
    void SetDefault(int f);                         // 0x1010a660
    int InitProfiles();                             // 0x1010a880
    int _000[184];
    c_GAM_comboP *m_2e0;
};
#define CTL_ADD() \
    if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) { \
        char up[260]; \
        GAM_ZeroMem(path, sizeof(path)); \
        GAM_CopyMem(path, fd.cFileName, GAM_StrLen(fd.cFileName) - GAM_StrLen(".ctr")); \
        GAM_StrCpy(up, path); \
        GAM_StrUpr(up); \
        if (GAM_StrCmpI(up, "PTEN_DEFAULT")) \
            m_2e0->AddItemA(path); \
    }

// FUNCTION: GAME 0x1010a880
int c_GAM_dlgCtl::InitProfiles()
{
    char path[260];
    WIN32_FIND_DATA fd;
    LoadFile("Ini\\Options\\pten_default.ctr", 1);
    GAM_ZeroMem(path, sizeof(path));
    sprintf(path, "%s*%s", "cfg\\", ".ctr");
    HANDLE h = FindFirstFile(path, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        CTL_ADD();
        while (FindNextFile(h, &fd)) {
            CTL_ADD();
        }
        FindClose(h);
        sprintf(path, "%s%s", "cfg\\", "pten_last.ctl");
        if (BF_FileExist(path)) {
            void *f = BF_FileOpen(path, 0x80000000);
            GAM_ZeroMem(path, sizeof(path));
            BF_FileRead(f, path, (unsigned long)BF_FileSize(f));
            if (!LoadCfg(path, 0)) {
                SetDefault(1);
                int i = m_2e0->Find(0, path);
                if (i != -1)
                    m_2e0->SetSel(i, 1);
            }
            BF_FileClose(f);
        } else {
            if (!LoadFile("Ini\\Options\\pten_default.ctr", 0))
                SetDefault(1);
        }
    } else {
        if (!LoadFile("Ini\\Options\\pten_default.ctr", 0))
            SetDefault(1);
    }
    return 0;
}

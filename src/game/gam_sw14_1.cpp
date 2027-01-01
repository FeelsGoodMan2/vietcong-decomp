// Swarm 14, part 1: effect sector touch tests, animated scene loading, command line, file loaders.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3;
class c_Vec3R;
class c_Vector3 {
public:
    c_Vec3R Sub(c_Vector3 b) const;                 // 0x100249b0
    float x, y, z;
    c_Vector3() {}
};
class c_Vec3R : public c_Vector3 {};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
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
inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline float V_Dot(c_Vector3 a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float V_LenSq(const c_Vector3 &a) { return V_Dot(a, a); }

struct s_NOD;
class c_ISKE;
class c_ske_stream;
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long fl, void *p);
__declspec(dllimport) unsigned long XBES_Add_Scene(s_NOD *n);
__declspec(dllimport) void XBES_Remove_Scene(s_NOD *n);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) c_ISKE *BES_GetFirst_ISKE(s_NOD *n);
__declspec(dllimport) void BES_NOD_SetI3DobjFlags(s_NOD *n, unsigned long f);
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *name);
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode, int a);
__declspec(dllimport) void *BF_FileCreate(char *name, int a);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) unsigned long BF_FileWrite(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }
void *GAM_101d5acf(unsigned int size);              // 0x101d5acf
void GAM_101d59e6(void *p);                         // 0x101d59e6
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
unsigned int GAM_StrLen(const char *s);             // 0x10023340
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_AToI(int *out, char *s);                    // 0x100233d0
int GAM_SPrintf(char *d, char *f, ...);             // 0x10023370
int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0

// ---- sector touch tests

struct s_GAM_fxNode { int _00[3]; c_Vector3 m_c; };
struct s_GAM_fxB { s_GAM_fxNode *m_0; int _04[37]; s_GAM_fxB *m_next; };
struct s_GAM_fxSecB { c_Vector3 m_0; float m_c; s_GAM_fxB *m_10; s_GAM_fxSecB *m_14; };
struct s_GAM_fxE { s_GAM_fxNode *m_0; int _04[41]; s_GAM_fxE *m_next; };
struct s_GAM_fxSecE { c_Vector3 m_0; float m_c; s_GAM_fxE *m_10; s_GAM_fxSecE *m_14; };
extern float g_102030f4, g_10203174, g_10203210, g_1020338c;
extern float g_10203158, g_102031f4, g_10203290, g_102033e8, g_10202f54, g_102033ec;
int GAM_FxRayB(s_GAM_fxB *o, c_Vector3 *p, c_Vector3 *d); // 0x100b4440
int GAM_FxRayC(s_GAM_fxB *o, c_Vector3 *p, c_Vector3 *d); // 0x100b7050
int GAM_FxRayD(s_GAM_fxB *o, c_Vector3 *p, c_Vector3 *d); // 0x100b9dc0
int GAM_FxRayE(s_GAM_fxE *o, c_Vector3 *p, c_Vector3 *d); // 0x100bf100

inline int V_Touch(const c_Vector3 &a, const c_Vector3 &b, float ra, float rb)
{
    c_Vector3 d = a.Sub(b);
    float r = ra + rb;
    return V_Dot(d, d) <= r * r;
}

#define FXTOUCH(SEC, OBJ, RAD, K1, K2, RAY) \
    for (SEC *s = *l; s; s = s->m_14) \
        for (OBJ *o = s->m_10; o; o = o->m_next) \
            if (V_Touch(*pos, o->m_0->m_c, RAD, r)) { \
                float len; \
                c_Vector3 d = V_Sub(*pos, o->m_0->m_c); \
                len = d.z * d.z + d.x * d.x + d.y * d.y; \
                if (len > 0.0f) { \
                    len = RAD / (float)sqrt(len); \
                    d.x *= len; \
                    d.y *= len; \
                    d.z *= len; \
                } \
                c_Vector3 p = V_Add(d, o->m_0->m_c); \
                d = V_Sub(o->m_0->m_c, *pos); \
                float rr = RAD + r; \
                d.z += (rr - len) / rr * K1; \
                len = d.z * d.z + d.x * d.x + d.y * d.y; \
                if (len > 0.0f) { \
                    len = (float)sqrt(len); \
                    len = (rr - len) / rr * K2 / len; \
                    d.x *= len; \
                    d.y *= len; \
                    d.z *= len; \
                } \
                RAY \
            } \
    return 0;

// FUNCTION: GAME 0x100b6490
int GAM_FxSecTouchB(s_GAM_fxSecB **l, c_Vector3 *pos, float r)
{
    FXTOUCH(s_GAM_fxSecB, s_GAM_fxB, g_102030f4, g_10203158, g_10202f54,
        c_Vector3 e = V_Mul(d, 0.75f); if (GAM_FxRayB(o, &p, &e)) return -1;)
}

// FUNCTION: GAME 0x100b9220
int GAM_FxSecTouchC(s_GAM_fxSecB **l, c_Vector3 *pos, float r)
{
    FXTOUCH(s_GAM_fxSecB, s_GAM_fxB, g_10203174, g_102031f4, g_10202f54, c_Vector3 e = d; if (GAM_FxRayC(o, &p, &e)) return -1;)
}

// FUNCTION: GAME 0x100bbf40
int GAM_FxSecTouchD(s_GAM_fxSecB **l, c_Vector3 *pos, float r)
{
    FXTOUCH(s_GAM_fxSecB, s_GAM_fxB, g_10203210, g_10203290, g_10202f54, c_Vector3 e = d; if (GAM_FxRayD(o, &p, &e)) return -1;)
}

// FUNCTION: GAME 0x100c2d40
int GAM_FxSecTouchE(s_GAM_fxSecE **l, c_Vector3 *pos, float r)
{
    FXTOUCH(s_GAM_fxSecE, s_GAM_fxE, g_1020338c, g_102033e8, g_102033ec, c_Vector3 e = d; if (GAM_FxRayE(o, &p, &e)) return -1;)
}

// ---- animated scenes

struct s_GAM_iskeH { int _00[3]; void *m_c; };
class c_GAM_skeScene {
public:
    int Set(int i, char *name);                     // 0x100b0fc0
    void Release();                                 // 0x100b1110
    __forceinline void Clear()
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
    __forceinline int Open(char *name)
    {
        memset(m_anims, 0, sizeof(m_anims));
        m_nod = NULL;
        if (BF_FileExist(name)) {
            m_nod = BES_Load(name, 8, 0);
            XBES_Add_Scene(m_nod);
            m_4 = (s_GAM_iskeH *)BES_GetFirst_ISKE(m_nod);
            m_4->m_c = HeapAlloc(g_1077774c, 0, 0x3c);
            BES_NOD_SetI3DobjFlags(m_nod, 0xc00);
            return 1;
        }
        return 0;
    }
    __forceinline int SetI(int i, char *name)
    {
        m_anims[i] = SKE_LoadAnimData(name);
        return m_anims[i] != 0;
    }
    __forceinline int Put(int i, c_ske_stream *s) { m_anims[i] = s; return m_anims[i] != 0; }
    s_NOD *m_nod;
    s_GAM_iskeH *m_4;
    c_ske_stream *m_anims[20];
};

struct s_GAM_spr { int _00[15]; s_GAM_spr *m_3c; };
struct s_GAM_sprL { s_GAM_spr *m_0; c_GAM_skeScene m_4; c_GAM_skeScene m_5c; int m_b4; int m_b8; };
extern char *g_1020335c, *g_10203360[1], *g_10203364, *g_10203368[1];
extern int g_106ad29c, g_1020336c;
int GAM_SprInit(s_GAM_spr *s, c_Vector3 *p, float r, unsigned int n, int t, c_GAM_skeScene *c, float a, float b, float d, float e); // 0x100bd630

// FUNCTION: GAME 0x100be930
int GAM_SprAdd(s_GAM_sprL *l, c_Vector3 *p, float r, unsigned int n1, unsigned int n2, float a, float b, float c, float d)
{
    if (n1 > 0) {
        if (!l->m_b4) {
            if (!l->m_4.Open(g_1020335c))
                return -1;
            l->m_4.m_anims[0] = SKE_LoadAnimData(g_10203360[0]);
            if (!l->m_4.m_anims[0]) { l->m_4.Clear(); return -2; }
            l->m_b4 = 1;
        }
        s_GAM_spr *s = (s_GAM_spr *)GAM_101d5acf(sizeof(s_GAM_spr));
        if (!s)
            return -3;
        if (GAM_SprInit(s, p, r, n1, g_106ad29c, &l->m_4, a, b, c, d)) {
            GAM_101d59e6(s);
            return -4;
        }
        s->m_3c = l->m_0;
        l->m_0 = s;
    }
    if (n2 > 0) {
        if (!l->m_b8) {
            if (!l->m_5c.Open(g_10203364))
                return -5;
            l->m_5c.m_anims[0] = SKE_LoadAnimData(g_10203368[0]);
            if (!l->m_5c.m_anims[0]) { l->m_5c.Clear(); return -6; }
            l->m_b8 = 1;
        }
        s_GAM_spr *s = (s_GAM_spr *)GAM_101d5acf(sizeof(s_GAM_spr));
        if (!s)
            return -7;
        if (GAM_SprInit(s, p, r, n2, g_1020336c, &l->m_5c, a, b, c, d)) {
            GAM_101d59e6(s);
            return -8;
        }
        s->m_3c = l->m_0;
        l->m_0 = s;
    }
    return 0;
}

struct s_GAM_duck { int _00[38]; s_GAM_duck *m_98; };
struct s_GAM_duckG { c_Vector3 m_0; float m_c; s_GAM_duck *m_10; s_GAM_duckG *m_14; };
struct s_GAM_duckL { s_GAM_duckG *m_0; c_GAM_skeScene m_4; int m_5c; };
extern char *g_10203140, *g_10203144[5];
extern char *g_10203270, *g_10203274[7];
int GAM_BatInit(s_GAM_duck *d, c_Vector3 *p, float r, c_GAM_skeScene *s, float a, float b, float c); // 0x100b4080
int GAM_FowlInit(s_GAM_duck *d, c_Vector3 *p, float r, c_GAM_skeScene *s, float a, float b, float c); // 0x100b9a00


// FUNCTION: GAME 0x100b6130
int GAM_BatAdd(s_GAM_duckL *l, c_Vector3 *p, float r, unsigned int n, float t, float a, float b, float c)
{
    if (n > 0) {
        if (!l->m_5c) {
            if (!l->m_4.Open(g_10203140))
                return -1;
            if (!l->m_4.Put(0, SKE_LoadAnimData(g_10203144[0]))) { l->m_4.Clear(); return -2; }
            if (!l->m_4.Put(1, SKE_LoadAnimData(g_10203144[1]))) { l->m_4.Clear(); return -3; }
            if (!l->m_4.Put(3, SKE_LoadAnimData(g_10203144[2]))) { l->m_4.Clear(); return -4; }
            if (!l->m_4.Put(2, SKE_LoadAnimData(g_10203144[3]))) { l->m_4.Clear(); return -5; }
            if (!l->m_4.Put(4, SKE_LoadAnimData(g_10203144[4]))) { l->m_4.Release(); return -6; }
            l->m_5c = 1;
        }
        s_GAM_duckG *g = (s_GAM_duckG *)GAM_101d5acf(sizeof(s_GAM_duckG));
        if (!g) {
            l->m_4.Release();
            l->m_5c = 0;
            return -9;
        }
        g->m_0 = *p;
        g->m_c = t < 0.001f ? 100000.0f : t;
        g->m_10 = NULL;
        g->m_14 = l->m_0;
        l->m_0 = g;
        for (unsigned int i = 0; i < n; i++) {
            s_GAM_duck *d = (s_GAM_duck *)GAM_101d5acf(sizeof(s_GAM_duck));
            if (!d)
                return -7;
            if (GAM_BatInit(d, p, r, &l->m_4, a, b, c)) {
                GAM_101d59e6(d);
                return -8;
            }
            d->m_98 = g->m_10;
            g->m_10 = d;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x100bbb50
int GAM_FowlAdd(s_GAM_duckL *l, c_Vector3 *p, float r, unsigned int n, float t)
{
    if (n > 0) {
        if (!l->m_5c) {
            if (!l->m_4.Open(g_10203270))
                return -1;
            if (!l->m_4.Put(0, SKE_LoadAnimData(g_10203274[0]))) { l->m_4.Clear(); return -2; }
            if (!l->m_4.Put(1, SKE_LoadAnimData(g_10203274[1]))) { l->m_4.Clear(); return -3; }
            if (!l->m_4.Put(2, SKE_LoadAnimData(g_10203274[2]))) { l->m_4.Clear(); return -4; }
            if (!l->m_4.Put(3, SKE_LoadAnimData(g_10203274[3]))) { l->m_4.Clear(); return -5; }
            if (!l->m_4.Put(4, SKE_LoadAnimData(g_10203274[4]))) { l->m_4.Clear(); return -8; }
            if (!l->m_4.Put(5, SKE_LoadAnimData(g_10203274[5]))) { l->m_4.Release(); return -9; }
            if (!l->m_4.Set(6, g_10203274[6])) { l->m_4.Release(); return -10; }
            l->m_5c = 1;
        }
        s_GAM_duckG *g = (s_GAM_duckG *)GAM_101d5acf(sizeof(s_GAM_duckG));
        if (!g) {
            l->m_4.Release();
            l->m_5c = 0;
            return -11;
        }
        g->m_0 = *p;
        g->m_c = t < 0.001f ? 100000.0f : t;
        g->m_10 = NULL;
        g->m_14 = l->m_0;
        l->m_0 = g;
        for (unsigned int i = 0; i < n; i++) {
            s_GAM_duck *d = (s_GAM_duck *)GAM_101d5acf(sizeof(s_GAM_duck));
            if (!d)
                return -6;
            if (GAM_FowlInit(d, p, r, &l->m_4, 3.0f, 15.0f, 10.0f)) {
                GAM_101d59e6(d);
                return -7;
            }
            d->m_98 = g->m_10;
            g->m_10 = d;
        }
    }
    return 0;
}

int GAM_AniInit(char *o, c_Vector3 *p, float r, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, int k, float t, int h); // 0x100b0890
int GAM_AniAdd1(char *o, c_Vector3 *p, float r, unsigned int n, float t, float a, float c); // 0x100b3530
int GAM_AniAdd2(char *o, c_Vector3 *p, float r, unsigned int n1, unsigned int n2, float a, float b, float c, float d); // 0x100be930
int GAM_AniAdd3(char *o, c_Vector3 *p, float r, unsigned int n, float t, float a, float b, float c); // 0x100b6130
int GAM_AniAdd4(char *o, c_Vector3 *p, float r, unsigned int n, float t, float a, float b, float c); // 0x100b8ea0
int GAM_AniAdd5(char *o, c_Vector3 *p, float r, unsigned int n, float t, float a, float b, float c); // 0x100bbb50
int GAM_AniAdd6(char *o, c_Vector3 *p, float r, unsigned int n, float t, float a, float b, float c); // 0x100c27a0

// STUB: GAME 0x100c3580 register allocation: the counter 7 and zero are cached differently and the flag test is hoisted
int GAM_AniCreate(char *o, c_Vector3 *p, float r, unsigned int kinds, unsigned int n, unsigned int k, float t, float a, float b, float c, float d, float e, int h)
{
    kinds &= 0x7ff;
    if (!kinds)
        return -1;
    k &= 3;
    unsigned int n0, n1, n2, n3, n4, n5, n6, n7, n8, n9, n10;
    n0 = n1 = n2 = n3 = n4 = n5 = n6 = n7 = n8 = n9 = n10 = 0;
    while (n > 0) {
        if (0 != (kinds & 1)) { n--; n0++; }
        if (!(n > 0)) break;
        if (0 != (kinds & 2)) { n--; n1++; }
        if (!(n > 0)) break;
        if (0 != (kinds & 4)) { n--; n2++; }
        if (!(n > 0)) break;
        if (0 != (kinds & 8)) { n--; n3++; }
        if (!(n > 0)) break;
        if (0 != (kinds & 0x10)) { n--; n4++; }
        if (!(n > 0)) break;
        if (0 != (kinds & 0x20)) { n--; n5++; }
        if (!(n > 0)) break;
        if (0 != (kinds & 0x40)) { n--; n6++; }
        if (!(n > 0)) break;
        if (0 != (kinds & 0x80)) { n--; n7++; }
        if (!(n > 0)) break;
        if (0 != (kinds & 0x100)) { n--; n8++; }
        if (!(n > 0)) break;
        if (0 != (kinds & 0x200)) { n--; n9++; }
        if (!(n > 0)) break;
        if (0 != (kinds & 0x400)) { n--; n10++; }
        if (!(n > 0)) break;
    }
    if (GAM_AniInit(o, p, r, n0, n1, n2, n3, k, t, h))
        return -2;
    if (GAM_AniAdd1(o + 0x10, p, r, n4, t, a, c))
        return -3;
    if (GAM_AniAdd2(o + 0x70, p, r, n5, n6, d, e, a, b))
        return -4;
    if (GAM_AniAdd3(o + 0x12c, p, r, n7, t, a, b, c))
        return -5;
    if (GAM_AniAdd4(o + 0x18c, p, r, n8, t, a, b, c))
        return -6;
    if (GAM_AniAdd5(o + 0x1ec, p, r, n9, t, a, b, c))
        return -7;
    if (GAM_AniAdd6(o + 0x24c, p, r, n10, t, a, b, c))
        return -7;
    return 0;
}

// ---- dedicated server command line

extern int g_1071c0d0, g_1071bbb8;
extern char g_1071c57c[], g_1071c124[], g_1071bc04[], g_1071c680[];

// FUNCTION: GAME 0x10104c10
int GAM_ParseCmdLine(char *s)
{
    char *key = NULL;
    char *val = NULL;
    char *str = NULL;
    unsigned int state = 0;
    unsigned int len = GAM_StrLen(s);
    if (len < 2)
        return 0;
    g_1071c0d0 = 0x1531;
    g_1071c57c[0] = 0;
    g_1071c124[0] = 0;
    g_1071bc04[0] = 0;
    g_1071c680[0] = 0;
    int have = 0;
    int kind = 0;
    for (unsigned int i = 0; i < len + 1; i++) {
        switch (state) {
        case 0:
            if (s[i] == '-') {
                while (s[i + 1] == '-')
                    i++;
                state = 1;
            } else if (s[i] == '"') {
                state = 3;
            } else if (s[i] != ' ' && s[i]) {
                i--;
                state = 2;
            }
            break;
        case 1: {
            if (!key)
                key = s + i;
            char c = s[i];
            if (c == ' ' || !c) {
                s[i] = 0;
                if (!GAM_StrCmpI(key, "pn")) kind = 4;
                if (!GAM_StrCmpI(key, "gn")) kind = 1;
                if (!GAM_StrCmpI(key, "ip")) kind = 2;
                if (!GAM_StrCmpI(key, "password")) kind = 8;
                if (!GAM_StrCmpI(key, "hostport")) kind = 0x10;
                state = 0;
                key = NULL;
                s[i] = c;
                have |= kind;
            }
            break;
        }
        case 2: {
            if (!val)
                val = s + i;
            char c = s[i];
            if (c == ' ' || !c) {
                s[i] = 0;
                if (kind == 2)
                    GAM_StrCpy(g_1071c680, val);
                kind = 0x10;
                GAM_AToI(&g_1071c0d0, val);
                state = 0;
                val = NULL;
                s[i] = c;
            }
            break;
        }
        case 3:
            if (!str)
                str = s + i;
            if (s[i] == '"') {
                s[i] = 0;
                if (kind == 4)
                    GAM_StrCpy(g_1071bc04, str);
                else if (kind == 1)
                    GAM_StrCpy(g_1071c124, str);
                else if (kind == 8)
                    GAM_StrCpy(g_1071c57c, str);
                str = NULL;
                s[i] = '"';
                state = 0;
            }
            break;
        }
    }
    if (!(have & 2)) {
        g_1071bbb8 = 0;
        return 0;
    }
    if (!g_1071c124[0])
        GAM_SPrintf(g_1071c124, "%s:%d", g_1071c680, g_1071c0d0);
    return g_1071bbb8 = 1;
}

// ---- keyed texts

struct s_GAM_keyTxt { int m_0; char *m_4; int m_8; int m_c; int m_10; };
class c_GAM_keyTxts {
public:
    int SetText(char *s);
    int m_0;
    int _04[0x100];
    int m_404;
    int _408[0x11f];
    int m_884;
    int m_888;
    s_GAM_keyTxt *m_88c;
};

// FUNCTION: GAME 0x100a4ba0
int c_GAM_keyTxts::SetText(char *s)
{
    for (int i = 0; i < m_884; i++) {
        if (m_88c[i].m_0 == m_404) {
            if (!s) {
                if (m_88c[i].m_4) {
                    GFREE(m_88c[i].m_4);
                    m_88c[i].m_4 = NULL;
                }
            } else {
                int l = strlen(s) + 1;
                if (l < 2)
                    return -1;
                char *p = (char *)HeapAlloc(g_1077774c, 0, l);
                if (!p)
                    return -2;
                strcpy(p, s);
                GFREE(m_88c[i].m_4);
                m_88c[i].m_4 = p;
            }
            m_0 = 1;
            return 0;
        }
    }
    if (s) {
        if (m_884 + 1 >= m_888) {
            int n = m_888 + 10;
            s_GAM_keyTxt *t = (s_GAM_keyTxt *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_keyTxt));
            if (!t)
                return -2;
            if (m_888 > 0) {
                for (int j = 0; j < m_884; j++)
                    t[j] = m_88c[j];
                GFREE(m_88c);
            }
            m_88c = t;
            m_888 = n;
        }
        int l = strlen(s) + 1;
        if (l < 2)
            return -1;
        char *p = (char *)HeapAlloc(g_1077774c, 0, l);
        if (!p)
            return -2;
        strcpy(p, s);
        m_88c[m_884].m_0 = m_404;
        m_88c[m_884].m_4 = p;
        m_88c[m_884].m_8 = 0;
        m_88c[m_884].m_c = 0;
        m_88c[m_884].m_10 = 0;
        m_884++;
        m_0 = 1;
    }
    return 0;
}

// ---- formation angle

struct s_GAM_pl238 { int _00[142]; int m_238; };
class c_GAM_ply14 {
public:
    c_Vector3 GetPos();                             // 0x1018b9a0
    float GetB();                                   // 0x1018ba30
    int _00[2];
    int m_8;
    int m_c;
    int m_10;
    int _14[0x199];
    s_GAM_pl238 *m_678;
};
extern c_GAM_ply14 *g_1080d458;
struct s_GAM_wayP { c_Vector3 m_0; int m_c; };
struct s_GAM_team14 { unsigned int m_0; int _04; int m_8; int *m_c; int m_10; };
class c_GAM_group14 {
public:
    float GetAngle(c_GAM_ply14 *p);
    int _00[3];
    unsigned int m_c;
    c_GAM_ply14 **m_10;
    int _14[0xcd];
    s_GAM_wayP m_348[0x3f];
    int _738[3];
    unsigned int m_744;
    unsigned int m_748;
    int _74c[0x56];
    s_GAM_team14 m_8a4[2];
    c_GAM_ply14 *Find(int id)
    {
        for (unsigned int i = 0; i < m_c; i++)
            if (m_10[i]->m_10 == id)
                return m_10[i];
        return NULL;
    }
};

// FUNCTION: GAME 0x100c79a0
float c_GAM_group14::GetAngle(c_GAM_ply14 *p)
{
    c_Vector3 d;
    if (g_1080d458 && p->m_8 == g_1080d458->m_8 && p->m_c == g_1080d458->m_c) {
        int id = p->m_10;
        int k = p->m_678->m_238 != 2;
        if (m_8a4[k].m_8) {
            if (id == m_8a4[k].m_c[0]) {
                if (m_748 < m_744) {
                    c_Vector3 w = m_348[m_748].m_0;
                    d = V_Sub(w, p->GetPos());
                } else
                    return 0.0f;
            } else {
                unsigned int i;
                for (i = 1; i < m_8a4[k].m_0; i++)
                    if (id == m_8a4[k].m_c[i])
                        break;
                if (i == m_8a4[k].m_0 - 1) {
                    c_GAM_ply14 *o = Find(m_8a4[k].m_c[i - 1]);
                    if (o) {
                                d = V_Sub(o->GetPos(), p->GetPos());
                        d.x = -d.x;
                        d.y = -d.y;
                    } else {
                        d.x = 1.0f;
                        d.y = 0.0f;
                    }
                } else {
                    c_GAM_ply14 *o = Find(m_8a4[k].m_c[i - 1]);
                    if (!o)
                        return p->GetB();
                    c_Vector3 e = V_Sub(o->GetPos(), p->GetPos());
                    if (i & 1) {
                        d.x = e.y;
                        d.y = -e.x;
                    } else {
                        d.x = -e.y;
                        d.y = e.x;
                    }
                }
            }
            float l = (float)sqrt(d.x * d.x + d.y * d.y);
            if (l > 0.0f) {
                l = 1.0f / l;
                d.x *= l;
                d.y *= l;
            }
            return (float)atan2(d.x, d.y);
        }
    }
    return p->GetB();
}

// ---- file loaders

struct s_GAM_resA {
    int m_0; void *m_4; int m_8, m_c, m_10, m_14, m_18;
    s_GAM_resA *m_1c, *m_20;
    void *m_24;
    int m_28, m_2c;
};
struct s_GAM_resB { int m_0; unsigned int m_4; int *m_8; s_GAM_resB *m_c, *m_10; void *m_14; int m_18; };
struct s_GAM_resAH { int m_0, m_4, m_8, m_c, m_10, m_14; unsigned int m_18, m_1c; };
struct s_GAM_resBH { int m_0; unsigned int m_4, m_8; };

// FUNCTION: GAME 0x10093850
int GAM_LoadRes(char *name, s_GAM_resA **la, s_GAM_resB **lb)
{
    unsigned int na, nb;
    s_GAM_resAH a;
    s_GAM_resBH b;
    s_GAM_resA *p;
    *la = NULL;
    *lb = NULL;
    void *f = BF_FileOpen(name, 0x80000000, 0);
    if (!f)
        return 0;
    if (BF_FileRead(f, &na, 4) != 4) {
        BF_FileClose(f);
        return 0;
    }
    if (BF_FileRead(f, &nb, 4) != 4) {
        BF_FileClose(f);
        return 0;
    }
    for (unsigned int i = 0; i < na; i++) {
        p = (s_GAM_resA *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_resA));
        if (!p)
            {
                BF_FileClose(f);
                return 0;
            }
        if (BF_FileRead(f, &a, sizeof(a)) != sizeof(a))
            {
                BF_FileClose(f);
                return 0;
            }
        p->m_0 = a.m_0;
        p->m_8 = a.m_4;
        p->m_c = a.m_8;
        p->m_10 = a.m_c;
        p->m_14 = a.m_10;
        p->m_18 = a.m_14;
        p->m_4 = HeapAlloc(g_1077774c, 0, a.m_18);
        if (!p->m_4)
            {
                BF_FileClose(f);
                return 0;
            }
        if (a.m_1c > 0) {
            p->m_24 = HeapAlloc(g_1077774c, 0, a.m_1c);
            if (!p->m_24)
                {
                BF_FileClose(f);
                return 0;
            }
        } else
            p->m_24 = NULL;
        if (a.m_18 != BF_FileRead(f, p->m_4, a.m_18))
            {
                BF_FileClose(f);
                return 0;
            }
        if (p->m_24)
            if (a.m_1c != BF_FileRead(f, p->m_24, a.m_1c))
                {
                BF_FileClose(f);
                return 0;
            }
        p->m_28 = -1;
        p->m_2c = -1;
        p->m_1c = *la;
        p->m_20 = NULL;
        if (*la)
            (*la)->m_20 = p;
        *la = p;
    }
    for (i = 0; i < nb; i++) {
        s_GAM_resB *q = (s_GAM_resB *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_resB));
        if (!q)
            {
                BF_FileClose(f);
                return 0;
            }
        if (BF_FileRead(f, &b, sizeof(b)) != sizeof(b))
            {
                BF_FileClose(f);
                return 0;
            }
        q->m_0 = b.m_0;
        q->m_4 = b.m_4;
        q->m_8 = (int *)HeapAlloc(g_1077774c, 0, b.m_4 * 4);
        if (!q->m_8)
            {
                BF_FileClose(f);
                return 0;
            }
        if (b.m_8 > 0) {
            q->m_14 = HeapAlloc(g_1077774c, 0, b.m_8);
            if (!q->m_14)
                {
                BF_FileClose(f);
                return 0;
            }
        } else
            p->m_24 = NULL;
        if (b.m_4 * 4 != BF_FileRead(f, q->m_8, b.m_4 * 4))
            {
                BF_FileClose(f);
                return 0;
            }
        if (p->m_24)
            if (b.m_8 != BF_FileRead(f, q->m_14, b.m_8))
                {
                BF_FileClose(f);
                return 0;
            }
        q->m_18 = -1;
        q->m_c = *lb;
        q->m_10 = NULL;
        if (*lb)
            (*lb)->m_10 = q;
        *lb = q;
    }
    BF_FileClose(f);
    return 1;
}

struct s_GAM_ctrOut { int m_0; union { int m_4; char m_4c[4]; }; };
struct s_GAM_ctrIn { int m_0; int m_4, m_8, m_c, m_10, m_14; };
struct s_GAM_ctrDef { int m_0; int m_4, m_8, m_c; };
extern s_GAM_ctrDef g_101e8a30[];
inline int CTR_Find(s_GAM_ctrIn *p, int id)
{
    for (unsigned int i = 0; i < 0x3c; i++)
        if (p[i].m_0 == id)
            return i;
    return -1;
}

// STUB: GAME 0x1010ac60 out parameter is kept in esi; original caches the BF_FileRead import instead
int GAM_LoadCtr(s_GAM_ctrOut *out, unsigned int *cnt)
{
    char last[0x104];
    char full[0x104];
    struct { int m_0, m_4; unsigned int m_8; } h;
    if (!out) {
        if (cnt)
            *cnt = 0x3b;
fail:
        return 0;
    }
    if (*cnt < 0x3b) {
        *cnt = 0x3b;
        return 0;
    }
    GAM_ZeroMem(out, *cnt * sizeof(s_GAM_ctrOut));
    sprintf(last, "%s%s", "cfg\\", "pten_last.ctl");
    void *f;
    if (BF_FileExist(last)) {
        f = BF_FileOpen(last, 0x80000000);
        if (!f)
            goto fail;
        GAM_ZeroMem(last, 0x104);
        BF_FileRead(f, last, (unsigned long)BF_FileSize(f));
        BF_FileClose(f);
        int l = GAM_StrLen(last);
        if (!l)
            goto fail;
        GAM_ZeroMem(full, 0x104);
        GAM_StrCpy(full, "cfg\\");
        int k = GAM_StrLen("cfg\\");
        GAM_StrCpy(full + k, last);
        k += l;
        GAM_StrCpy(full + k, ".ctr");
    } else
        GAM_StrCpy(full, "Ini\\Options\\pten_default.ctr");
    if (!BF_FileExist(full))
        goto fail;
    f = BF_FileOpen(full, 0x80000000);
    if (!f)
        goto fail;
    BF_FileRead(f, &h, 0xc);
    if (h.m_0 != 0x43545253)
        goto fail;
    if (h.m_4 != 0xc)
        goto fail;
    unsigned int n = h.m_8;
    if (n < 0x3c)
        n = 0x3c;
    n *= sizeof(s_GAM_ctrIn);
    s_GAM_ctrIn *in = (s_GAM_ctrIn *)HeapAlloc(g_1077774c, 0, n);
    GAM_ZeroMem(in, n);
    BF_FileRead(f, in, h.m_8 * sizeof(s_GAM_ctrIn));
    BF_FileClose(f);
    s_GAM_ctrOut *o = out;
    GAM_ZeroMem(o, *cnt * sizeof(s_GAM_ctrOut));
    for (s_GAM_ctrDef *d = g_101e8a30; d->m_0; d++) {
        int k = CTR_Find(in, d->m_0);
        if (k == -1) {
            Sleep(0);
            continue;
        }
        s_GAM_ctrIn *e = &in[k];
        switch (e->m_0) {
        case 0x28:
        case 0x29:
            o->m_0 = e->m_0;
            o->m_4 = e->m_14;
            o++;
            break;
        case 0x2a:
        case 0x2b:
            o->m_0 = e->m_0;
            o->m_4 = e->m_14;
            o++;
            break;
        default:
            o->m_0 = e->m_0;
            o->m_4c[2] = (char)e->m_8;
            o->m_4c[0] = (char)e->m_4;
            o->m_4c[3] = (char)e->m_10;
            o->m_4c[1] = (char)e->m_c;
            o++;
            break;
        }
    }
    GFREE(in);
    return 1;
}

// ---- dedicated server page

class c_GUI_wnd14 {
public:
    void Release();                                 // 0x100018a0
};
class c_GAM_text14 {
public:
    int GetText(char *b, unsigned int n);           // 0x1000c450
};
class c_GAM_maps14 {
public:
    void SaveFile(void *f);                         // 0x100ff520
};
extern c_GUI_wnd14 *g_1071bb28;
int GAM_MsgBox(c_GUI_wnd14 *w, unsigned short *text, unsigned short *cap, int a, int b); // 0x10012c70
class c_GAM_srvPage14 {
public:
    c_GUI_wnd14 *GetOwnerRef();                     // 0x10002710
    void SaveFile(void *f);                         // 0x10101410
    int Save();
    int _00[63];
    c_GAM_text14 *m_fc;
    int _100[45];
    c_GAM_maps14 *m_1b4;
};

// FUNCTION: GAME 0x10101540
int c_GAM_srvPage14::Save()
{
    char name[780];
    char dir[260];
    char full[260];
    unsigned short w1[260];
    unsigned short w2[520];
    GetCurrentDirectoryA(260, dir);
    unsigned int l = GAM_StrLen(dir);
    if (dir[l - 1] != '\\') {
        dir[l] = '\\';
        dir[l + 1] = 0;
    }
    m_fc->GetText(name, 260);
    l = GAM_StrLen(name);
    for (unsigned int i = 0; i < l; i++)
        if (name[i] == '.' || name[i] == '\\' || name[i] == ' ' || name[i] == '/')
            name[i] = '_';
    CreateDirectoryA("Dedicated", NULL);
    GAM_SPrintf(full, "%s%s\\%s.%s", dir, "Dedicated", name, "ded");
    void *f = BF_FileCreate(full, 1);
    if (!f) {
        c_GUI_wnd14 *w = GetOwnerRef();
        GAM_StrToWcs(w1, full);
        GAM_WSprintf(w2, L"%s (%s)", WTXT_Get(0x17a0), w1);
        GAM_MsgBox(w, WTXT_Get(0x17a1), w2, 1, 0);
        w->Release();
        return 0;
    }
    GAM_SPrintf(name, "%s = ", "Server name");
    unsigned int k = GAM_StrLen(name);
    m_fc->GetText(name + k, 260);
    for (; k < GAM_StrLen(name); k++)
        if (name[k] == '=')
            name[k] = '-';
    BF_FileWrite(f, name, GAM_StrLen(name));
    GAM_SPrintf(name, "\r\n\r\n//Server settings\r\n");
    BF_FileWrite(f, name, GAM_StrLen(name));
    SaveFile(f);
    GAM_SPrintf(name, "\r\n\r\n//List of missions\r\n");
    BF_FileWrite(f, name, GAM_StrLen(name));
    m_1b4->SaveFile(f);
    BF_FileClose(f);
    GAM_StrToWcs(w1, full);
    GAM_WSprintf(w2, L"%s (%s)", WTXT_Get(0x179f), w1);
    GAM_MsgBox(g_1071bb28, WTXT_Get(0x179e), w2, 1, 0);
    return 1;
}

// Animation editor: skeleton preview and event playback, scene chunk writer, track key translation.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
struct s_sphere { c_Vector3 m_c; float m_r; };
class c_Matrix {
public:
    float m[4][4];
};
inline c_Matrix M_Identity()
{
    c_Matrix r;
    memset(&r, 0, sizeof r);
    for (int i = 0; i < 4; i++)
        r.m[i][i] = 1.0f;
    return r;
}
struct s_NOD;
struct s_EFF;
class c_ske_skelet;
struct s_ISKE_item { void *m_0; float m_4; float m_8; };
class c_ISKE {
public:
    c_ske_skelet *m_0;
    int _4;
    int m_8;
    s_ISKE_item *m_c;
    c_Vector3 m_10;
    int _1c[32];
    int m_9c;
    int _a0;
    int m_a4;
    int _a8[3];
    int m_b4;
    int _b8[41];
    int m_15c;
};
__declspec(dllimport) void ISKE_SetForceLOD(c_ISKE *s, unsigned long l);
__declspec(dllimport) void ISKE_Skelet_Set(c_ISKE *s, float t);
__declspec(dllimport) void BES_RenderNOD_iske(s_NOD *n, c_ISKE *s);
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long b, c_Vector3 *p);
__declspec(dllimport) void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, unsigned long c, int f);
__declspec(dllimport) void *COM_SndCtrl_Create(void *p, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long s, void *c, unsigned long d, unsigned long e, unsigned long f, unsigned long g, unsigned long h);
__declspec(dllimport) s_EFF *PTC_Create_Static(unsigned long id, c_Vector3 *p, float a, float b);
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int s, unsigned int n, FILE *f);
__declspec(dllimport) void COM_message(char *fmt, ...);

struct s_ED_animEv { char m_0[0x10]; float m_10; int m_14; unsigned int m_18, m_1c, m_20, m_24; };
struct s_ED_strHdr { int _0[2]; float m_8; unsigned int m_c; };
struct s_ED_stream { s_ED_strHdr *m_0; };
struct s_ED_anim {
    char m_0[0x100];
    char m_100[0x40];
    s_ED_stream *m_140;
    float m_144;
    float m_148;
    unsigned int m_14c;
    s_ED_animEv *m_150;
    int m_154;
};
struct s_WPN_stepFx { unsigned int m_0, m_4, m_8; };
struct s_WPN_hitFx { int m_0; unsigned int m_4, m_8, m_c; int _10[7]; };
struct s_ED_fxTab {
    int _00[0x3b0];
    s_ED_fxTab *m_ec0;
};
struct s_ED_animWin {
    s_WPN_stepFx *GetStep(unsigned int k)
    {
        if (m_11c && m_114->m_ec0)
            return &((s_WPN_stepFx *)m_114->m_ec0)[m_118 * 32 + k + 0x2f];
        return &((s_WPN_stepFx *)m_114)[m_118 * 32 + k + 0x2f];
    }
    s_WPN_hitFx *GetHit(unsigned int k)
    {
        if (m_11c && m_114->m_ec0)
            return &((s_WPN_hitFx *)m_114->m_ec0)[k];
        return &((s_WPN_hitFx *)m_114)[k];
    }
    HWND m_0;
    int _04[0x40];
    s_NOD *m_104;
    c_ISKE *m_108;
    c_ske_skelet *m_10c;
    int _110;
    s_ED_fxTab *m_114;
    unsigned int m_118;
    int m_11c;
    void *m_120;
    unsigned int m_124;
    unsigned int m_128;
    s_ED_anim m_12c[0x400];
    int _5612c;
    int m_56130;
    float m_56134;
};
extern s_ED_animWin g_104f59b0;
struct s_ED_boneName { unsigned int m_0; char m_4[0x20]; };
extern s_ED_boneName g_101fc010[];
extern float g_10777714;

// FUNCTION: GAME 0x10086ef0
void ED_AnimRender(int pass)
{
    if (!g_104f59b0.m_104)
        return;
    if (pass) {
        ISKE_SetForceLOD(g_104f59b0.m_108, 0);
        if (g_104f59b0.m_124 >= 0x400) {
            g_104f59b0.m_108->m_c->m_0 = g_104f59b0.m_120;
            *(int *)&g_104f59b0.m_108->m_c->m_4 = 0;
            g_104f59b0.m_108->m_c->m_8 = 1.0f;
            g_104f59b0.m_108->m_8 = 1;
        } else {
            g_104f59b0.m_108->m_c->m_0 = g_104f59b0.m_12c[g_104f59b0.m_124].m_140;
            g_104f59b0.m_108->m_c->m_4 = g_104f59b0.m_56134;
            g_104f59b0.m_108->m_c->m_8 = 1.0f;
            g_104f59b0.m_108->m_8 = 1;
        }
        memset(&g_104f59b0.m_108->m_10, 0, sizeof(c_Vector3));
        g_104f59b0.m_108->m_9c = 0;
        g_104f59b0.m_108->m_a4 = 0;
        g_104f59b0.m_108->m_b4 = 0;
        g_104f59b0.m_108->m_15c = 0;
        ISKE_Skelet_Set(g_104f59b0.m_108, g_10777714);
        BES_RenderNOD_iske(g_104f59b0.m_104, g_104f59b0.m_108);
    } else if (g_104f59b0.m_124 < 0x400) {
        s_ED_anim *a = &g_104f59b0.m_12c[g_104f59b0.m_124];
        if (a->m_14c) {
            s_ED_animEv *ev = &a->m_150[a->m_154];
            if (ev) {
                s_sphere s;
                SKE_GetBoneEndLoc(g_104f59b0.m_108->m_0, g_101fc010[ev->m_14].m_0, &s.m_c);
                s.m_r = 0.08f;
                c_Matrix m = M_Identity();
                COM_RenderSphere(&s, 10, &m, 0xffffff, 0);
            }
        }
        float lo = g_104f59b0.m_56134 - 0.05f;
        float hi = g_104f59b0.m_56134 + 0.05f;
        for (unsigned int i = 0; i < a->m_14c; i++) {
            s_ED_animEv *e = &a->m_150[i];
            if (lo < a->m_150[i].m_10 && hi > a->m_150[i].m_10) {
                s_sphere s;
                SKE_GetBoneEndLoc(g_104f59b0.m_108->m_0, g_101fc010[e->m_14].m_0, &s.m_c);
                s.m_r = 0.1f;
                c_Matrix m = M_Identity();
                COM_RenderSphere(&s, 10, &m, 0xff0000, 0);
            }
        }
    }
}

// FUNCTION: GAME 0x100856f0
void ED_AnimEvents(float t, float dt)
{
    if (dt > 0.0f) {
        unsigned int n = g_104f59b0.m_124;
        s_ED_anim *a = &g_104f59b0.m_12c[n];
        int wrap;
        float t0, t1;
        s_ED_stream *q = g_104f59b0.m_12c[n].m_140;
        float dur = (float)q->m_0->m_c / q->m_0->m_8;
        float end = t + dt;
        if (end >= dur) {
            wrap = 1;
            t0 = t - dur;
            t1 = end - dur;
        } else
            wrap = 0;
        for (unsigned int i = 0; i < a->m_14c; i++) {
            s_ED_animEv *e = &a->m_150[i];
            float tm = e->m_10;
            if (tm > t && tm <= end || wrap && tm > t0 && tm <= t1) {
                c_Vector3 p;
                SKE_GetBoneEndLoc(g_104f59b0.m_10c, g_101fc010[e->m_14].m_0, &p);
                if (e->m_1c)
                    SNDS_PlaySound(0, e->m_1c, COM_SndCtrl_Create(&p, 1, 0), 1, (unsigned long)e, 0x80000500, 0, 0);
                if (e->m_18)
                    PTC_Create_Static(e->m_18, &p, 1.0f, 1.0f);
                unsigned int k = e->m_20;
                if (k && g_104f59b0.m_114) {
                    if (k < 100) {
                        s_WPN_stepFx *f = g_104f59b0.GetStep(k);
                        if (f) {
                            if (f->m_0)
                                SNDS_PlaySound(0, f->m_0, COM_SndCtrl_Create(&p, 1, 0), 1, (unsigned long)e, 0x80000500, 0, 0);
                            if (f->m_4)
                                PTC_Create_Static(f->m_4, &p, 1.0f, 1.0f);
                        }
                    } else {
                        unsigned int j = k - 100;
                        if (j < 12) {
                            s_WPN_hitFx *h = g_104f59b0.GetHit(j);
                            if (h) {
                                if (h->m_4)
                                    PTC_Create_Static(h->m_4, &p, 1.0f, 1.0f);
                                if (h->m_8)
                                    SNDS_PlaySound(0, h->m_8, COM_SndCtrl_Create(&p, 1, 0), 1, 0, 0x80000000, 0, 0);
                                if (h->m_c)
                                    SNDS_PlaySound(0, h->m_c, COM_SndCtrl_Create(&p, 1, 0), 1, 0, 0x80000000, 0, 0);
                            }
                        }
                    }
                }
            }
        }
    }
}

extern HANDLE g_1077774c;
extern char *g_1022fc68;
extern unsigned int g_102536e8;
extern unsigned int g_1039398c;
void GAM_WBuf_Append(const void *data, unsigned int len); // 0x1007c510
struct s_ED_idSet { int m_0; unsigned int m_4; int *m_8; int _c; int m_10; };

static __forceinline void ED_WBufAppendI(const void *data, unsigned int len)
{
    while (g_102536e8 + len > g_1039398c) {
        char *p = (char *)HeapAlloc(g_1077774c, 0, g_1039398c + 50000);
        memcpy(p, g_1022fc68, g_1039398c);
        g_1039398c += 50000;
        if (g_1022fc68)
            HeapFree(g_1077774c, 0, g_1022fc68);
        g_1022fc68 = p;
    }
    memcpy(&g_1022fc68[g_102536e8], data, len);
    g_102536e8 += len;
}

static __forceinline void ED_SCN2_BeginI(int t)
{
    int tag = t;
    if (g_102536e8) {
        COM_message("ED_SCN2_Save_BeginB error");
        g_102536e8 = 0;
    }
    ED_WBufAppendI(&tag, 4);
    GAM_WBuf_Append(&tag, 4);
}

static __forceinline void ED_SCN2_EndI(FILE *f)
{
    *(unsigned int *)(g_1022fc68 + 4) = g_102536e8;
    fwrite_safe(g_1022fc68, 1, g_102536e8, f);
    g_102536e8 = 0;
}

// FUNCTION: GAME 0x1007f860
void ED_SCN2_SaveIds(s_ED_idSet *s, FILE *f)
{
    ED_SCN2_BeginI(0x16);
    ED_WBufAppendI(&s->m_4, 4);
    for (unsigned int i = 0; i < s->m_4; i++)
        ED_WBufAppendI(&s->m_8[i], 4);
    ED_WBufAppendI(&s->m_10, 4);
    ED_SCN2_EndI(f);
}

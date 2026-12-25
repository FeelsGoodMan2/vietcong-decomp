// Graphics options dialog messages, tip frame, multiplayer column widths.
#include <windows.h>

struct s_GUI_slideInfo { int _00[2]; int m_8; int _0c[2]; };
class c_GUI_slide8 {
public:
    void Get(s_GUI_slideInfo *o);                   // 0x10014c60
};
struct s_GAM_gfxCfg { int m_0, m_4, m_8, m_c, m_10; };
class c_GAM_gfxDlg {
public:
    void SetValues(int def);                        // 0x101104e0
    int HandleMsg(void *ctl, unsigned int msg, int a, int b);
    int _00[0x3c];
    s_GAM_gfxCfg m_f0;
    int _104[5];
    int m_118;
    int _11c;
    c_GUI_slide8 *m_120, *m_124, *m_128, *m_12c;
    void *m_130;
};

extern s_GAM_gfxCfg g_1071cdc8;
extern int *g_1071bbb4;
extern char g_1071cf04[];
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
int GAM_RegSetDword(HKEY k, const char *name, DWORD v); // 0x10023820
LONG GAM_RegClose(HKEY h);                          // 0x10023940

__forceinline void GAM_GfxSave(s_GAM_gfxCfg *c)
{
    if (*g_1071bbb4 != 1)
        return;
    int diff = 0;
    for (int i = 0; i < 20; i++)
        if (((char *)c)[i] != ((char *)&g_1071cdc8)[i])
            diff = 1;
    if (!diff)
        return;
    GAM_GetRegistryPath(g_1071cf04, "Graphics settings");
    HKEY k = GAM_RegCreate(g_1071cf04);
    if (k) {
        GAM_RegSetDword(k, "Player details", c->m_4);
        GAM_RegSetDword(k, "Effect details", c->m_0);
        GAM_RegSetDword(k, "Graphics details", c->m_8);
        GAM_RegSetDword(k, "Grass grow", c->m_c);
        GAM_RegSetDword(k, "Gamma correction", c->m_10);
        GAM_RegClose(k);
    }
    g_1071cdc8 = *c;
    *g_1071bbb4 = 0x23;
}

// STUB: GAME 0x101106e0 block layout of the two save paths, logic complete
int c_GAM_gfxDlg::HandleMsg(void *ctl, unsigned int msg, int a, int b)
{
    int res = 0;
    switch (msg) {
    case 0x101:
        if (m_118) {
            SetValues(1);
            GAM_GfxSave(&m_f0);
            res = 1;
        }
        break;
    case 0x201:
        if (ctl == m_130) {
            m_f0.m_c = a == 1;
            return 1;
        }
        break;
    case 0x901:
    case 0x902: {
        s_GUI_slideInfo s;
        if (ctl == m_120) {
            m_120->Get(&s);
            m_f0.m_0 = s.m_8;
            res = 1;
        }
        if (ctl == m_124) {
            m_124->Get(&s);
            m_f0.m_4 = s.m_8;
            res = 1;
        }
        if (ctl == m_128) {
            m_128->Get(&s);
            m_f0.m_8 = s.m_8;
            res = 1;
        }
        if (ctl == m_12c) {
            m_12c->Get(&s);
            m_f0.m_10 = s.m_8;
            GAM_GfxSave(&m_f0);
            res = 1;
        }
        break;
    }
    }
    return res;
}

// ---- tip frame ------------------------------------------------------------
struct s_GAM_vtx {
    float x, y, z, rhw;
    unsigned int color;
    float u, v;
};
#define VS(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();
class c_GAM_drv7 {
public:
    VS(a) VS(b) VS(c) VS(d) VS(e)
    virtual void DrawPrim(void *v, int count, unsigned long fvf, int type, int tex, int a, int b, int c); // +0xc8
};
extern c_GAM_drv7 *g_1077748c;
extern int g_1077742c;
extern int g_10777388, g_1077738c, g_10777390, g_10777394;
extern float g_10777398;
extern unsigned int g_1077739c;
extern int g_107773a0, g_107773a4, g_107773a8, g_107773ac, g_107773b0, g_107773b4, g_107773b8, g_107773bc, g_107773c0;
extern int g_1075ca58[], g_10761dd0[], g_10768220[], g_10770a04[];
int GAM_DashPts(int x, int w, int y, int h, int d, int *px, int *py); // 0x1011bfd0

// STUB: GAME 0x1011c090 vertex store order, logic complete
void GAM_TipFrame()
{
    if (g_1077742c)
        return;
    int n = GAM_DashPts(g_10777388, g_10777390, g_107773a8, g_107773b0, g_107773b8, g_10770a04, g_1075ca58);
    int m = GAM_DashPts(g_1077738c, g_10777394, g_107773ac, g_107773b4, g_107773bc, g_10768220, g_10761dd0);
    int alpha = (int)(g_10777398 * 255.0f);
    unsigned int color = (alpha << 24) | (g_1077739c & 0xffffff);
    if (m > 1) {
        for (unsigned int j = 0; j < (unsigned int)m >> 1; j++) {
            if (n > 1) {
                for (unsigned int i = 0; i < (unsigned int)n >> 1; i++) {
                    s_GAM_vtx q[4];
                    q[0].z = 0.0f;
                    q[0].rhw = 1.0f;
                    q[0].color = color;
                    q[1].z = 0.0f;
                    q[1].rhw = 1.0f;
                    q[1].color = color;
                    q[2].z = 0.0f;
                    q[2].rhw = 1.0f;
                    q[2].color = color;
                    q[3].z = 0.0f;
                    q[3].rhw = 1.0f;
                    q[3].color = color;
                    float x0 = (float)g_10770a04[2 * i];
                    float y0 = (float)g_10768220[2 * j];
                    q[0].x = x0;
                    q[0].y = y0;
                    float u0 = ((float)g_1075ca58[2 * i] + 0.5f) / (float)g_107773a0;
                    q[0].u = u0;
                    float v0 = ((float)g_10761dd0[2 * j] + 0.5f) / (float)g_107773a4;
                    q[0].v = v0;
                    float x1 = (float)g_10770a04[2 * i + 1];
                    q[1].v = v0;
                    q[3].u = u0;
                    q[1].x = x1;
                    q[2].x = x1;
                    q[1].y = y0;
                    float u1 = ((float)g_1075ca58[2 * i + 1] + 0.5f) / (float)g_107773a0;
                    q[1].u = u1;
                    float y1 = (float)g_10768220[2 * j + 1];
                    q[2].y = y1;
                    q[3].y = y1;
                    q[2].u = u1;
                    float v1 = ((float)g_10761dd0[2 * j + 1] + 0.5f) / (float)g_107773a4;
                    q[2].v = v1;
                    q[3].v = v1;
                    q[3].x = x0;
                    g_1077748c->DrawPrim(q, 2, 0x144, 6, g_107773c0, 3, 0, 1);
                }
            }
        }
    }
}

// ---- server list columns --------------------------------------------------
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_100233d0(int *out, const char *s);          // 0x100233d0
class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};
class c_GAM_font2 {
public:
    int CalcRectA(const char *s, RECT *r, int f);   // 0x10007660
    int CalcRect(const unsigned short *s, RECT *r, int f); // 0x10007680
};
class c_GAM_mpWnd {
public:
    int ColWidth(int i);                            // 0x100f3f10
    int _0[8];
    c_GAM_styleR *m_20;
    int _24[(0x94 - 0x24) / 4];
    c_GAM_font2 *m_94;
    int _98[(0x2bc - 0x98) / 4];
    int m_2bc;
    int _2c0[3];
    int m_2cc;
    int _2d0[(0x490 - 0x2d0) / 4];
    int m_490;
    int _494[(0x4e0 - 0x494) / 4];
    int m_4e0;
    char **m_4e4;                                   // column names
    unsigned int *m_4e8;                            // widths
    int *m_4ec;                                     // text ids of the headers
    unsigned int m_4f0;                             // columns
    int _4f4[(0x548 - 0x4f4) / 4];
    int m_548;
};

// STUB: GAME 0x100f3f10 register choice, logic complete
int c_GAM_mpWnd::ColWidth(int idx)
{
    if (!m_4e8[0]) {
        unsigned int sum = 0;
        unsigned int star = 0;
        int metric;
        m_20->GetMetric(0x16, &metric);
        GAM_ZeroMem(m_4e8, m_4f0 * 4);
        m_4e8[0] = (m_548 + 2) * m_4e0 + 2;
        int total = m_490 ? m_2bc : m_2cc + m_2bc;
        total -= m_4e8[0];
        total -= metric;
        unsigned int i;
        for (i = 1; i < m_4f0; i++) {
            if (*m_4e4[i - 1] != '@') {
                RECT rc;
                GAM_ZeroMem(&rc, sizeof(rc));
                m_94->CalcRect(WTXT_Get(m_4ec[i - 1]), &rc, 0);
                m_4e8[i] = rc.right + metric + 2;
                GAM_ZeroMem(&rc, sizeof(rc));
                m_94->CalcRectA(m_4e4[i - 1], &rc, 0);
                if (m_4e8[i] < (unsigned int)rc.right)
                    m_4e8[i] = rc.right;
                sum += m_4e8[i];
            }
        }
        for (i = 1; i < m_4f0; i++) {
            if (*m_4e4[i - 1] == '@') {
                if (!star)
                    star = i;
                RECT rc;
                GAM_ZeroMem(&rc, sizeof(rc));
                m_94->CalcRect(WTXT_Get(m_4ec[i - 1]), &rc, 0);
                m_4e8[i] = rc.right + metric + 2;
                int pct;
                GAM_100233d0(&pct, m_4e4[i - 1] + 1);
                unsigned int w = (unsigned int)((total - sum) * pct) / 100;
                if (m_4e8[i] < w)
                    m_4e8[i] = w;
            }
        }
        if (star) {
            unsigned int s = 0;
            for (unsigned int k = 1; k < m_4f0; k++)
                s += m_4e8[k];
            m_4e8[star] += total - s;
        }
    }
    if ((unsigned int)idx > m_4f0)
        return 10;
    return m_4e8[idx];
}

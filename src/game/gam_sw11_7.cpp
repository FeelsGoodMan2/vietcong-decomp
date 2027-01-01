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
struct s_NOD;
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
__declspec(dllimport) void REN_RenderNOD(s_NOD *n, unsigned long f);

struct s_GAM_mat3 { float m[4][4]; };
struct s_GAM_xf { float x, y, z; };
class c_GAM_posN {
public:
    void Remove(unsigned int *kid);                 // 0x10042730
    void Release(unsigned int *kid);                // 0x10042730
    void Detach()
    {
        if (m_0)
            m_0->Release(&m_64);
        m_0 = NULL;
    }
    int IsChanged();                                // 0x100332c0
    void GetWorld(s_GAM_mat3 *m);                   // 0x10032ee0
    s_GAM_mat3 World()
    {
        s_GAM_mat3 r;
        GetWorld(&r);
        return r;
    }
    void SetParent(c_GAM_posN *p)
    {
        if (m_0)
            m_0->Remove(&m_64);
        m_0 = p;
        if (p)
            p->AddKid(&m_64);
    }
    void AddKid(unsigned int *kid)
    {
        if (kid) {
            unsigned int n = m_4;
            m_4 = n + 1;
            unsigned int **p = (unsigned int **)HeapAlloc(g_1077774c, 0, m_4 * 4);
            if (m_8) {
                memcpy(p, m_8, n * 4);
                if (m_8) {
                    HeapFree(g_1077774c, 0, m_8);
                    m_8 = NULL;
                }
            }
            m_8 = p;
            p[n] = kid;
        }
        m_60++;
    }
    c_GAM_posN *m_0;
    unsigned int m_4;
    unsigned int **m_8;
    s_GAM_mat3 m_c;
    int _4c[4];
    s_GAM_xf *m_5c;
    int m_60;
    unsigned int m_64;
    s_GAM_mat3 *m_68;
};


inline void c_GAM_posN::Release(unsigned int *kid)
{
    if (kid) {
        unsigned int i;
        for (i = 0; i < m_4; i++)
            if (m_8[i] == kid)
                break;
        m_4--;
        m_8[i] = m_8[m_4];
    }
    if (--m_60 == 0) {
        if (m_0)
            m_0->Remove(&m_64);
        if (m_8) {
            HeapFree(g_1077774c, 0, m_8);
            m_8 = NULL;
        }
        if (m_68) {
            HeapFree(g_1077774c, 0, m_68);
            m_68 = NULL;
        }
        if (m_5c) {
            HeapFree(g_1077774c, 0, m_5c);
            m_5c = NULL;
        }
        if (this)
            HeapFree(g_1077774c, 0, this);
    }
}

struct s_NOD {
    s_NOD *m_0;
    c_GAM_posN *m_4;
    void SetX(float v) { m_4->m_5c->x = v; m_4->m_64 |= 4; }
    void SetY(float v) { m_4->m_5c->y = v; m_4->m_64 |= 4; }
    void SetZ(float v) { m_4->m_5c->z = v; m_4->m_64 |= 4; }
};
struct s_GAM_v2f { float x, y; };
class c_GAM_map2 {
public:
    int Set(s_GAM_v2f *a1, s_GAM_v2f *a2, s_GAM_v2f *b1, s_GAM_v2f *b2, float ang); // 0x101279c0
    s_GAM_v2f Inv(float x, float y)
    {
        s_GAM_v2f r;
        r.x = m_10 * x + m_14 * y + m_28;
        r.y = m_18 * x + m_1c * y + m_2c;
        return r;
    }
    float m_0, m_4, m_8, m_c;
    float m_10, m_14, m_18, m_1c;
    float m_20, m_24;
    float m_28, m_2c;
};
struct s_GAM_mapIco { unsigned int m_0; int m_4, m_8; s_GAM_v2f m_c; int m_14; };
struct s_GAM_mapSym { int m_0; s_NOD *m_4; int m_8; };
struct s_GAM_mapPl { int m_0; s_NOD **m_4; };
extern float g_10770ed8;
extern s_GAM_v2f g_1071d814, g_1071d820, g_1071d844, g_1071d850;
extern float g_1071d828, g_1071d858;
class c_GAM_mapDraw {
public:
    void DrawIcons(s_GAM_mapPl *p, int a);          // 0x101276c0
    int m_0;
    s_GAM_mapSym m_4[63];
    int _2f8[2];
    unsigned int m_300;
    s_GAM_mapIco m_304[1];
};

static __forceinline void NodSetX(s_NOD *n, float v) { c_GAM_posN *c = n->m_4; c->m_5c->x = v; c->m_64 |= 4; }
static __forceinline void NodSetY(s_NOD *n, float v) { c_GAM_posN *c = n->m_4; c->m_5c->y = v; c->m_64 |= 4; }
static __forceinline void NodSetZ(s_NOD *n, float v) { c_GAM_posN *c = n->m_4; c->m_5c->z = v; c->m_64 |= 4; }
static __forceinline void PosSetParent(c_GAM_posN *c, c_GAM_posN *parent)
{
    if (c->m_0)
        c->m_0->Remove(&c->m_64);
    c->m_0 = parent;
    if (parent) {
        unsigned int *kid = &c->m_64;
        if (kid) {
            unsigned int n = parent->m_4++;
            unsigned int **kids = (unsigned int **)HeapAlloc(g_1077774c, 0, (n + 1) * 4);
            if (parent->m_8) {
                memcpy(kids, parent->m_8, n * 4);
                if (parent->m_8) {
                    HeapFree(g_1077774c, 0, parent->m_8);
                    parent->m_8 = NULL;
                }
            }
            parent->m_8 = kids;
            parent->m_8[n] = kid;
        }
        parent->m_60++;
    }
}

// FUNCTION: GAME 0x101276c0
void c_GAM_mapDraw::DrawIcons(s_GAM_mapPl *p, int f)
{
    if (m_300 && p->m_4) {
        s_NOD *par = *p->m_4;
        float ang = g_10770ed8;
        c_GAM_map2 m;
        s_GAM_v2f a[2], b[2];
        a[0] = g_1071d814;
        a[1] = g_1071d844;
        b[0].x = g_1071d820.x;
        b[0].y = g_1071d828;
        b[1].x = g_1071d850.x;
        b[1].y = g_1071d858;
        m.Set(&a[0], &a[1], &b[0], &b[1], ang);
        for (unsigned int i = 0; i < m_300; i++) {
            if (m_304[i].m_0 > 0 && m_304[i].m_0 < 64) {
                s_NOD *n = m_4[m_304[i].m_0].m_4;
                if (n) {
                    BES_NOD_SetParent(n, par);
                    PosSetParent(n->m_4, par->m_4);
                    float x = m_304[i].m_c.x;
                    float y = m_304[i].m_c.y;
                    s_GAM_v2f v = m.Inv(x, y);
                    NodSetX(n, v.x);
                    NodSetZ(n, v.y);
                    NodSetY(n, -0.012f);
                    REN_RenderNOD(n, 0);
                    BES_NOD_SetParent(n, 0);
                    n->m_4->Detach();
                }
            }
        }
    }
}

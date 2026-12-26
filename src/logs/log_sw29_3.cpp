// logs.dll: grass drawing, save game buffer, gt3 boxes and http answers (0x10054ae0-0x100564b0).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_CurveDesc {
    float m_min, m_max;
    int m_n;
    float *m_v;
};

struct s_Curve {
    float m_min;                // +0x00
    float m_max;                // +0x04
    int m_n;                    // +0x08
    float *m_v;                 // +0x0c
    float m_step;               // +0x10
};

struct s_Curve2 {
    s_Curve m_x, m_y;
};

struct s_GrassType {
    int m_mod;                  // +0x00
    s_Curve2 m_c;               // +0x04
    int m_nIds;                 // +0x2c
    unsigned int *m_ids;        // +0x30
    int m_type;                 // +0x34
};

struct s_NOD {
    int _00[26];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    int _70[3];
    int m_type;                 // +0x7c
    void *m_data;               // +0x80
};

struct s_GrassVtx {
    float x, y, z;              // +0x00
    unsigned int m_col;         // +0x0c
    float u, v;                 // +0x10
};

struct s_GrassOut {
    int m_max;                  // +0x00
    s_GrassVtx *m_buf;          // +0x04
    int m_start2, m_n2;         // +0x08
    int m_start1, m_n1;         // +0x10
    int m_start0, m_n0;         // +0x18
};

class c_Grass {
public:
    int m_n;                    // +0x00
    s_GrassType *m_t;           // +0x04
    s_Curve2 m_8;               // +0x08
    s_Curve2 m_30;              // +0x30
    s_Curve2 m_58;              // +0x58
    s_Curve2 m_80;              // +0x80
    s_Curve2 m_a8;              // +0xa8
    unsigned int m_nNod;        // +0xd0
    s_NOD **m_nod;              // +0xd4
    int m_d8;                   // +0xd8
    int m_tex;                  // +0xdc
    int _e0[7];
    void *M_10054ae0(s_NOD *n);
    int M_10053ec0(char *name); // 0x10053ec0
    int M_10054b30(float a, float b, float c, s_GrassOut *o); // 0x10054b30
};

#define V10(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();

class c_RenDev {
public:
    V10(v0) V10(v1) V10(v2) V10(v3) V10(v4)
    virtual void DrawPrims(s_GrassVtx *v, int n, int fmt, int type, int tex, int a, int b, int c); // +0xc8
    virtual void w1(); virtual void w2(); virtual void w3(); virtual void w4(); virtual void w5();
    virtual void w6(); virtual void w7(); virtual void w8(); virtual void w9();
    V10(v6)
    virtual void x0();
    virtual void SetCull(int a);  // +0x11c
    virtual void x2(); virtual void x3(); virtual void x4(); virtual void x5();
    virtual void SetLight(int a); // +0x130
    virtual void x7(); virtual void x8(); virtual void x9();
    V10(v8) V10(v9)
    virtual void y0(); virtual void y1(); virtual void y2();
    virtual void FreeTex(int a);  // +0x19c
    virtual void y4(); virtual void y5(); virtual void y6(); virtual void y7(); virtual void y8(); virtual void y9();
    V10(va) V10(vb)
    virtual void SetTex(int a, int b); // +0x208
};

extern HANDLE g_110cb9f0;
extern unsigned long g_110ce808;
extern int g_10176438;
extern s_GrassOut g_1036f808;
extern float g_1036f828[];
#define g_1036f85c (*(float *)((char *)&g_1036f828 + 0x34))
#define g_1036f860 (*(float *)((char *)&g_1036f828 + 0x38))
#define g_1036f864 (*(float *)((char *)&g_1036f828 + 0x3c))
extern float g_1036f868;
extern float g_1036f86c;
extern int g_1036f870;
extern float g_1036f874;
extern s_GrassVtx *g_1036f878;
extern c_Grass *g_1036f87c;
extern unsigned long g_1036f880;
extern char *g_1036f884;
extern unsigned long g_1036f888;
extern c_RenDev *g_1036f8a0;

void BES_ReleaseNOD(s_NOD *n); // 0x1000cb30
void COM_message(char *fmt, ...); // 0x101383a0
unsigned int fwrite_safe(void *buffer, unsigned int size, unsigned int count, FILE *stream); // 0x10138300

// FUNCTION: LOGS 0x10054ae0
void *c_Grass::M_10054ae0(s_NOD *n)
{
    if (n->m_type == 1)
        return n->m_data;
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        void *r = M_10054ae0(n->m_child[i]);
        if (r)
            return r;
    }
    return 0;
}

static inline void GRASS_FreeBuf()
{
    if (g_1036f878) {
        HeapFree(g_110cb9f0, 0, g_1036f878);
        g_1036f878 = 0;
    }
}

// FUNCTION: LOGS 0x10055990
void *COM_GRASS_Create(char *name, unsigned long n)
{
    c_Grass *g = (c_Grass *)HeapAlloc(g_110cb9f0, 0, sizeof(c_Grass));
    if (g->M_10053ec0(name)) {
        if (g)
            HeapFree(g_110cb9f0, 0, g);
        return 0;
    }
    g_1036f870 = 160000;
    GRASS_FreeBuf();
    g_1036f878 = (s_GrassVtx *)HeapAlloc(g_110cb9f0, 0, g_1036f870 * sizeof(s_GrassVtx));
    return g;
}

static __forceinline void GrassType_FreeR(s_GrassType *&p, int i)
{
    s_GrassType *t = &p[i];
    free(t->m_c.m_x.m_v);
    free(t->m_c.m_y.m_v);
    if (t->m_ids)
        free(t->m_ids);
}

static __forceinline void GrassType_Free(s_GrassType *t, int i)
{
    t += i;
    free(t->m_c.m_x.m_v);
    free(t->m_c.m_y.m_v);
    if (t->m_ids)
        free(t->m_ids);
}

static __forceinline void Curve2_Free(s_Curve2 *c)
{
    free(c->m_x.m_v);
    free(c->m_y.m_v);
}

// FUNCTION: LOGS 0x10055a20
void COM_GRASS_Release(void *p)
{
    c_Grass *g = (c_Grass *)p;
    g_1036f8a0->FreeTex(g->m_tex);
    for (unsigned int i = 0; i < g->m_nNod; i++)
        BES_ReleaseNOD(g->m_nod[i]);
    if (g->m_nod) {
        HeapFree(g_110cb9f0, 0, g->m_nod);
        g->m_nod = 0;
    }
    for (int j = 0; j < g->m_n; j++)
    {
        s_GrassType *&t = g->m_t;
        GrassType_Free(t, j);
    }
    free(g->m_t);
    Curve2_Free(&g->m_8);
    Curve2_Free(&g->m_30);
    Curve2_Free(&g->m_58);
    Curve2_Free(&g->m_80);
    if (g)
        HeapFree(g_110cb9f0, 0, g);
    if (g_1036f878) {
        HeapFree(g_110cb9f0, 0, g_1036f878);
        g_1036f878 = 0;
        g_1036f870 = 0;
    }
}

// FUNCTION: LOGS 0x10055b60
void COM_GRASS_SetParams(void *p, float a, float b, float c)
{
    g_1036f87c = (c_Grass *)p;
    g_1036f868 = g_1036f85c;
    g_1036f874 = g_1036f860;
    g_1036f86c = g_1036f864;
}

// FUNCTION: LOGS 0x10055b90
void LOG_10055b90()
{
    if (!g_1036f87c || !g_10176438)
        return;
    g_1036f808.m_buf = g_1036f878;
    g_1036f808.m_max = g_1036f870;
    if (!g_1036f87c->M_10054b30(g_1036f868, g_1036f874, g_1036f86c, &g_1036f808))
        return;
    g_1036f8a0->SetCull(3);
    g_1036f8a0->SetLight(0);
    if (g_1036f808.m_n0 > 2) {
        g_1036f8a0->SetTex(0, 0);
        g_1036f8a0->DrawPrims(&g_1036f808.m_buf[g_1036f808.m_start0], g_1036f808.m_n0 / 3, 0x142, 4, g_1036f87c->m_tex, 0, 1, 1);
    }
    if (g_1036f808.m_n1 > 2) {
        g_1036f8a0->SetTex(0, 0);
        g_1036f8a0->DrawPrims(&g_1036f808.m_buf[g_1036f808.m_start1], g_1036f808.m_n1 / 3, 0x142, 4, g_1036f87c->m_tex, 0, 1, 1);
    }
    if (g_1036f808.m_n2 > 2) {
        g_1036f8a0->SetTex(0, 0);
        g_1036f8a0->DrawPrims(&g_1036f808.m_buf[g_1036f808.m_start2], g_1036f808.m_n2 / 3, 0x142, 4, g_1036f87c->m_tex, 6, 1, 1);
    }
}

// FUNCTION: LOGS 0x10055d50
void COM_GRASS_SwitchShowState()
{
    g_10176438 = g_10176438 != 1;
}

// FUNCTION: LOGS 0x10055d70
void GAM_SAV_Get(void *p, char *buf, unsigned long &pos, unsigned long n)
{
    memcpy(p, buf + pos, n);
    pos += n;
}

static __forceinline void SAV_Put(void *p, unsigned long n)
{
    if (g_1036f880 + n > g_1036f888) {
        unsigned long add = n > 50000 ? n : 50000;
        char *b = (char *)HeapAlloc(g_110cb9f0, 0, g_1036f888 + add);
        memcpy(b, g_1036f884, g_1036f888);
        g_1036f888 += add;
        if (g_1036f884)
            HeapFree(g_110cb9f0, 0, g_1036f884);
        g_1036f884 = b;
    }
    memcpy(g_1036f884 + g_1036f880, p, n);
    if (g_110ce808 == 0x27)
        g_1036f880 += n;
}

// FUNCTION: LOGS 0x10055da0
void GAM_SAV_Extend(void *p, unsigned long n)
{
    SAV_Put(p, n);
}

// FUNCTION: LOGS 0x10055e60
void GAM_SAV_Begin(unsigned long id)
{
    if (g_1036f880) {
        COM_message("GAM_SAV_Begin error");
        g_1036f880 = 0;
    }
    SAV_Put(&id, 4);
    SAV_Put(&id, 4);
}

// FUNCTION: LOGS 0x10055fb0
void GAM_SAV_End(FILE *f)
{
    *(unsigned long *)(g_1036f884 + 4) = g_1036f880;
    fwrite_safe(g_1036f884, 1, g_1036f880, f);
    g_1036f880 = 0;
}

// FUNCTION: LOGS 0x10055ff0
void GAM_SAV_Release()
{
    if (g_1036f884) {
        HeapFree(g_110cb9f0, 0, g_1036f884);
        g_1036f884 = 0;
    }
    g_1036f880 = 0;
    g_1036f888 = 0;
}

struct st3box {
    int m_v[7];
};

struct s_gt3table {
    float m_size;               // +0x00
    int _04[2];
    float m_near;               // +0x0c
    float m_far;                // +0x10
    int _14[9];
    s_gt3table *m_next;         // +0x38
};

struct gt3 {
    st3box m_box;               // +0x00
    int m_n;                    // +0x1c
    s_gt3table *m_first;        // +0x20
};

s_gt3table *LOG_10121a20(gt3 *g, float size, float n, float f); // 0x10121a20
int LOG_10121aa0(s_gt3table *t, st3box *b, void *data); // 0x10121aa0
unsigned int LOG_10121b20(s_gt3table *t, st3box *b, void **out, unsigned int n); // 0x10121b20
int LOG_10121b70(s_gt3table *t, st3box *b, void *data); // 0x10121b70
int LOG_10121bc0(s_gt3table *t); // 0x10121bc0

// FUNCTION: LOGS 0x10056020
gt3 *gt3create(st3box *b)
{
    gt3 *g;
    if (!b)
        return 0;
    g = (gt3 *)malloc(sizeof(gt3));
    if (g) {
        g->m_box = *b;
        g->m_n = 0;
        g->m_first = 0;
    }
    return g;
}

static inline int gt3_Is(s_gt3table *t, float size, float n, float f)
{
    return t->m_size == size && t->m_near == n && t->m_far == f;
}

// FUNCTION: LOGS 0x10056060
unsigned int gt3newtable(gt3 *g, float size, float n, float f)
{
    s_gt3table *t;
    if (g && size > 0.0f && n >= 0.0f && f >= n) {
        for (t = g->m_first; t; t = t->m_next)
            if (t->m_size == size && t->m_near == n && t->m_far == f)
                break;
        if (!t) {
            t = LOG_10121a20(g, size, n, f);
            if (!t)
                return 1002;
            t->m_next = g->m_first;
            g->m_first = t;
            g->m_n++;
        }
        return 0;
    }
    return 1001;
}

// FUNCTION: LOGS 0x10056120
unsigned int gt3insert(gt3 *g, st3box *b, void *data)
{
    for (s_gt3table *t = g->m_first; t; t = t->m_next)
        if (!LOG_10121aa0(t, b, data))
            break;
    return 0;
}

// FUNCTION: LOGS 0x10056160
unsigned int gt3search(gt3 *g, st3box *b, void **out, unsigned int max)
{
    unsigned int n = 0;
    for (s_gt3table *t = g->m_first; t && n < max; t = t->m_next)
        n += LOG_10121b20(t, b, out + n, max - n);
    return n;
}

// FUNCTION: LOGS 0x100561b0
unsigned int gt3remove(gt3 *g, st3box *b, void *data)
{
    for (s_gt3table *t = g->m_first; t; t = t->m_next)
        LOG_10121b70(t, b, data);
    return 0;
}

// FUNCTION: LOGS 0x100561f0
unsigned int gt3freetable(gt3 *g, float size, float n, float f)
{
    s_gt3table *t, *p;
    if (g && size > 0.0f && n >= 0.0f && f >= n) {
        p = g->m_first;
        if (p) {
            if (p->m_size == size && p->m_near == n && p->m_far == f) {
                g->m_first = p->m_next;
                LOG_10121bc0(p);
                g->m_n--;
            } else {
                for (t = p->m_next; t; t = t->m_next) {
                    if (t->m_size == size && t->m_near == n && t->m_far == f)
                        break;
                    p = t;
                }
                if (t) {
                    p->m_next = t->m_next;
                    LOG_10121bc0(t);
                    g->m_n--;
                }
            }
        }
        return 0;
    }
    return 1001;
}

// FUNCTION: LOGS 0x100562e0
gt3 *gt3delete(gt3 *g)
{
    if (g) {
        while (g->m_first) {
            s_gt3table *t = g->m_first;
            g->m_first = t->m_next;
            LOG_10121bc0(t);
        }
        free(g);
    }
    return 0;
}

struct s_HttpItem {
    char *m_name;               // +0x00
    char *m_val;                // +0x04
};

struct s_HttpAnswer {
    int m_code;                 // +0x00
    char *m_text;               // +0x04
    unsigned int m_n;           // +0x08
    s_HttpItem *m_items;        // +0x0c
};

int LOG_1012efe0(char *s); // 0x1012efe0
int LOG_1012f910(char *s, char *what); // 0x1012f910
void *LOG_10130620(unsigned int size, char *name, unsigned int tag); // 0x10130620
void LOG_10130630(void *p); // 0x10130630
int LOG_10130810(int *v, char *s); // 0x10130810
unsigned int LOG_10130900(char *dst, char *src, char *delim); // 0x10130900

// splits an http answer header into its lines
// FUNCTION: LOGS 0x10056320
int LOG_10056320(char *buf, int len, s_HttpAnswer *a, int *used)
{
    s_HttpAnswer r;
    unsigned int i;
    int pos = 0;
    int k;
    char *s, *p;
    k = 1;
    while (k) {
        k = LOG_1012f910(buf + pos, "\r\n");
        if (k == -1)
            goto fail;
        pos += k + 2;
    }
    buf[pos - 1] = (char)k;
    r.m_n = LOG_10130900(buf, buf, "\r\n");
    if (!r.m_n)
        return 255;
    s = buf + LOG_1012efe0(buf) + 1;
    k = LOG_1012f910(buf, " ");
    if (k == -1)
        return 255;
    p = buf + k + 1;
    k = LOG_1012f910(p, " ");
    if (k == -1)
        return 255;
    p[k] = 0;
    if (LOG_10130810(&r.m_code, p))
        return 255;
    r.m_text = p + k + 1;
    r.m_n--;
    if (r.m_n) {
        r.m_items = (s_HttpItem *)LOG_10130620(r.m_n * sizeof(s_HttpItem), "HTTP AnswerItem", 0x77889900);
        for (i = 0; i < r.m_n; i++) {
            r.m_items[i].m_name = s;
            k = LOG_1012f910(s, " ");
            if (k == -1) {
                LOG_10130630(r.m_items);
            fail:
                return 255;
            }
            s += k;
            *s++ = 0;
            r.m_items[i].m_val = s;
            s += LOG_1012efe0(s) + 1;
        }
    } else
        r.m_items = 0;
    *used = pos;
    *a = r;
    return 0;
}

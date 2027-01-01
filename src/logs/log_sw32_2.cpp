// logs.dll: AI waypoints (COM_WP_*, COM_WAY_*): creation, links, path search.
#include <windows.h>
#include <string.h>
#include <math.h>

class c_Matrix {
public:
    float m[4][4];
};

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    inline void operator-=(c_Vector3 b)
    {
        x -= b.x;
        y -= b.y;
        z -= b.z;
    }
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    void *m_move;               // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
    void GetMatrix(c_Matrix *out); // 0x100087b0

    inline void AddRefI(unsigned long *link)
    {
        if (link) {
            unsigned int n = m_nLink++;
            unsigned long **p = (unsigned long **)HeapAlloc(g_110cb9f0, 0, m_nLink * 4);
            if (m_link) {
                memcpy(p, m_link, n * 4);
                BES_FREE(m_link);
            }
            m_link = p;
            p[n] = link;
        }
        m_refs++;
    }

    inline void ReleaseI(unsigned long *link)
    {
        if (link) {
            unsigned int i;
            for (i = 0; i < m_nLink; i++)
                if (m_link[i] == link)
                    break;
            m_link[i] = m_link[--m_nLink];
        }
        if (--m_refs == 0) {
            if (m_parent)
                m_parent->Release(&m_flags);
            BES_FREE(m_link);
            BES_FREE(m_68);
            BES_FREE(m_move);
            c_POS *t = this;
            if (t)
                HeapFree(g_110cb9f0, 0, t);
        }
    }
};

class c_BES_BarAnim;

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    int _48[4];
    unsigned long m_flags;      // +0x58
    int _5c[3];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    int _70[5];
    c_BES_BarAnim *m_84;        // +0x84
};

inline c_Vector3 MatPos(c_Matrix *m)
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

inline c_Vector3 PosWorld(c_POS *p)
{
    c_Matrix m;
    p->GetMatrix(&m);
    return MatPos(&p->m_mat);
}

inline float VDistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

inline float VDist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

#define WP_MAX 2500

// SIZE 0x38
class c_COM_WP {
public:
    c_Vector3 m_pos;            // +0x00
    unsigned long m_c;          // +0x0c
    int m_block;                // +0x10
    s_NOD *m_nod;               // +0x14
    short m_n;                  // +0x18
    char m_skip[6];             // +0x1a
    short m_link[6];            // +0x20
    short m_len[6];             // +0x2c

    inline c_Vector3 &GetPos()
    {
        if (m_c & 4) {
            m_pos = PosWorld(m_nod->m_pos);
            m_c &= ~4;
        }
        return m_pos;
    }

    inline void RemoveAt(short i)
    {
        m_n--;
        for (short j = i; j < m_n; j++) {
            m_link[j] = m_link[j + 1];
            m_len[j] = m_len[j + 1];
        }
    }

    inline void Remove(short id)
    {
        for (short i = 0; i < m_n; i++) {
            if (m_link[i] == id) {
                RemoveAt(i);
                break;
            }
        }
    }

    inline int Add(short id, short len)
    {
        if (m_n >= 6)
            return 0;
        m_link[m_n] = id;
        m_len[m_n] = len;
        m_n++;
        return 1;
    }

    int M_10131510(short a, short b, int one); // 0x10131510
};

struct s_WPHcell {
    int m_n;                    // +0x00
    short *m_id;                // +0x04
};

class c_WPH {
public:
    float m_minx, m_maxx;       // +0x00
    float m_miny, m_maxy;       // +0x08
    float m_size;               // +0x10
    float m_inv;                // +0x14
    int m_nx, m_ny;             // +0x18
    unsigned int m_n;           // +0x20
    s_WPHcell *m_cell;          // +0x24

    void Build(); // 0x101330f0
    void Release(); // 0x101335e0
    void FindNear(c_Vector3 *p, short *out, unsigned long *n); // 0x10133bc0
};

struct s_wpLink {
    unsigned short m_wp;
    unsigned short m_link;
};

// SIZE 0xf0
struct s_COM_wp_blocker {
    unsigned long m_type;       // +0x00
    void *m_p;                  // +0x04
    unsigned long m_flags;      // +0x08
    unsigned int m_n;           // +0x0c
    short m_id[30];             // +0x10
    unsigned int m_nLink;       // +0x4c
    s_wpLink m_link[40];        // +0x50

    void M_10134290(); // 0x10134290
    void M_101345d0(); // 0x101345d0

    inline void Clear();
};

extern c_COM_WP g_110a6508[];
extern int g_110a5138;
extern int g_110a15f0[];
extern short g_110a3d00[];
extern c_WPH g_110a5110;
extern s_COM_wp_blocker *g_110a513c[];
extern short g_110a517c[];
extern int g_10184628;
extern short g_110c8820[];
extern int g_110c9c3c[];
extern int g_110c9c8c;
extern int g_110c9c90;
extern int g_110c9c94;
extern int g_110c9c98;
extern unsigned int g_110c9c2c;
extern unsigned int g_110c9c38;
extern unsigned int g_110c9ca0;
extern s_COM_wp_blocker **g_110c9ca8;

inline void s_COM_wp_blocker::Clear()
{
    unsigned int i;
    for (i = 0; i < m_n; i++)
        g_110a6508[m_id[i]].m_block--;
    m_n = 0;
    for (i = 0; i < m_nLink; i++)
        g_110a6508[m_link[i].m_wp].m_skip[m_link[i].m_link]--;
    m_nLink = 0;
}

class c_PHS_do;

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
int COL_GetLineCollision(c_Vector3 *pos, c_Vector3 *dir, int vis, c_PHS_do *skip, int low); // 0x10034fd0

struct s_WPvert {
    c_Vector3 m_pos;            // +0x00
    unsigned long m_col;        // +0x0c
    inline void Set(const c_Vector3 &p, unsigned long col)
    {
        m_pos.x = p.x;
        m_pos.y = p.y;
        m_pos.z = p.z + 0.27214998f;
        m_col = col;
    }
};

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)

class c_RenDev {
public:
    V16(A) V16(B) V16(C)
    virtual void D0(); virtual void D1();
    virtual void Draw(void *v, int n, int fvf, int type, int a, int b, int c, int d); // +0xc8
    virtual void D3(); V4(E) V4(F) V4(G) V4(H) V4(I) V4(J)
    virtual void SetTex(int a);         // +0x130
};

extern c_RenDev *g_1036f8a0;

struct s_SndSw {
    int _00[4];
    unsigned long m_10;         // +0x10
};

s_SndSw *LOG_101097c0(c_Vector3 *p); // 0x101097c0

// FUNCTION: LOGS 0x10131140
short WAY_WP_Create(unsigned long id, s_NOD *n, unsigned long flags)
{
    c_COM_WP *w;
    if (id >= WP_MAX) {
        COM_message("Load : Wrong waypoint: %s", n->m_name);
        id = WP_MAX;
    } else if (!id) {
        w = &g_110a6508[1];
        for (id = 1; id < WP_MAX; w++, id++)
            if (!w->m_nod)
                break;
        if (id >= WP_MAX) {
            COM_message("Waypoint init failed : too many waypoints");
            return 0;
        }
        goto have;
    }
    w = &g_110a6508[id];
have:
    if (id >= g_110a5138)
        g_110a5138 = id + 1;
    memset(w, 0, sizeof(c_COM_WP));
    w->m_c = flags | 4;
    w->m_nod = n;
    w->m_block = 0;
    memset(w->m_skip, 0, sizeof(w->m_skip));
    w->m_nod->m_pos->AddRefI(&w->m_c);
    return (short)id;
}

// FUNCTION: LOGS 0x10131290
short LOG_10131290(short id, s_NOD *n)
{
    c_COM_WP *w = &g_110a6508[1];
    for (short i = 1; i < WP_MAX; w++, i++) {
        if (!w->m_nod) {
            memset(w, 0, sizeof(c_COM_WP));
            w->m_c = g_110a6508[id].m_c | 4;
            w->m_nod = n;
            n->m_pos->AddRefI(&w->m_c);
            if (i >= (short)g_110a5138)
                g_110a5138 = i + 1;
            return i;
        }
    }
    COM_message("WAY_WP_Duplicate failed");
    return 0;
}

// FUNCTION: LOGS 0x101313a0
void LOG_101313a0(short id)
{
    for (unsigned int i = 0; i < g_110a5138; i++)
        g_110a6508[i].Remove(id);
    c_COM_WP *w = &g_110a6508[id];
    w->m_nod->m_pos->ReleaseI(&w->m_c);
    w->m_nod = 0;
    if (id + 1 == (short)g_110a5138) {
        unsigned int k = id - 1;
        while (k > 0 && !g_110a6508[k].m_nod)
            k--;
        g_110a5138 = k + 1;
    }
}

// FUNCTION: LOGS 0x10131510
int c_COM_WP::M_10131510(short a, short b, int one)
{
    for (short i = 0; i < m_n; i++) {
        if (m_link[i] == b) {
            if (!one)
                g_110a6508[b].Remove(a);
            RemoveAt(i);
            return 1;
        }
    }
    if (m_n < 6) {
        if (!one) {
            if (!g_110a6508[b].Add(a, 10))
                return 0;
        }
        m_link[m_n] = b;
        m_len[m_n] = 10;
        m_n++;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x10131660
int COM_WP_AddRemoveWay(short a, short b, int one)
{
    return g_110a6508[a].M_10131510(a, b, one);
}

// FUNCTION: LOGS 0x10131690
void COM_WP_RenderWays(short id)
{
    s_WPvert v[12];
    if (!g_110a6508[id].m_n || g_110a6508[id].m_block)
        return;
    v[0].Set(g_110a6508[id].GetPos(), 0xff00ff88);
    short n = 0;
    for (short i = 0; i < g_110a6508[id].m_n; i++) {
        if (g_110a6508[id].m_skip[i])
            continue;
        if (g_110a6508[g_110a6508[id].m_link[i]].m_block)
            continue;
        v[n++] = v[0];
        c_Vector3 &p = g_110a6508[g_110a6508[id].m_link[i]].GetPos();
        v[n].m_pos.x = p.x;
        v[n].m_pos.y = p.y;
        v[n].m_pos.z = p.z + 0.27214998f;
        v[n].m_col = 0x2200ff88;
        n++;
    }
    if (n) {
        g_1036f8a0->SetTex(0);
        g_1036f8a0->Draw(v, g_110a6508[id].m_n, 0x42, 2, 0, 6, 1, 1);
    }
}

// FUNCTION: LOGS 0x101318d0
short COM_WAY_GetNearestVisible(c_Vector3 *p, int any)
{
    short id[4];
    unsigned long n = 4;
    g_110a5110.FindNear(p, id, &n);
    if (any)
        return n > 0 ? id[0] : (short)0;
    c_Vector3 a = *p;
    a.z += 0.2f;
    for (unsigned int i = 0; i < n; i++) {
        c_Vector3 d = g_110a6508[id[i]].GetPos();
        d -= *p;
        if (!COL_GetLineCollision(&a, &d, 0, 0, 1))
            return id[i];
    }
    if (n > 0)
        return id[0];
    LG(1, "COM_WAY_GetNearestVisible() failed, call Erik [%2.2f,%2.2f,%2.2f]", p->x, p->y, p->z);
    return 0;
}

// STUB: LOGS 0x10131ab0 register allocation: i is spilled, max in ebp
void LOG_10131ab0(short id, int max)
{
    c_COM_WP *w = &g_110a6508[id];
    int base = g_110a15f0[id];
    for (short i = 0; i < w->m_n; i++) {
        if (w->m_skip[i])
            continue;
        short k = w->m_link[i];
        if (g_110a6508[k].m_block)
            continue;
        if (w->m_len[i] + base < max && w->m_len[i] + base < g_110a15f0[k]) {
            if (g_10184628 < WP_MAX)
                g_110a517c[g_10184628++] = k;
            g_110a15f0[k] = w->m_len[i] + base;
            g_110a3d00[k] = id;
            LOG_10131ab0(k, max);
        }
    }
}

inline void WAY_ClearDist()
{
    int i;
    if (g_10184628 < g_110a5138) {
        for (i = 0; i < g_10184628; i++)
            g_110a15f0[g_110a517c[i]] = 0xfffffff;
    } else {
        g_110c9c98++;
        for (i = 0; i < g_110a5138; i++)
            g_110a15f0[i] = 0xfffffff;
    }
}

// STUB: LOGS 0x10131b90 register allocation
unsigned long COM_WAY_Search(c_Vector3 *from, c_Vector3 *to, short *path, int *n)
{
    short e = COM_WAY_GetNearestVisible(to, 0);
    if (!e)
        return 2;
    short s = COM_WAY_GetNearestVisible(from, 0);
    if (!s)
        return 1;
    if (e == s) {
        path[0] = e;
        path[1] = -1;
        *n = 2;
        g_110c9c3c[0]++;
        return 0;
    }
    int max;
    unsigned int pass = 0;
    for (;;) {
        WAY_ClearDist();
        g_110a15f0[s] = 0;
        g_110a517c[0] = s;
        g_10184628 = 1;
        float l;
        switch (pass) {
        case 0:
            l = VDist(*from, *to);
            if (l >= 10.0f)
                l *= 1.3f;
            max = (int)((l + 10.0f) * 10.0f);
            break;
        case 1:
            max = (int)((VDist(*from, *to) * 4.0f + 60.0f) * 10.0f);
            break;
        case 2:
            max = (int)((VDist(*from, *to) * 8.0f + 100.0f) * 10.0f);
            break;
        }
        LOG_10131ab0(s, max);
        if (g_110a15f0[e] < 0xfffffff)
            break;
        if (pass >= 2) {
            g_110c9c90++;
            *n = -1;
            return 3;
        }
        g_110c9c8c++;
        pass++;
    }
    g_110c8820[0] = -1;
    int k = 1;
    unsigned short c = e;
    do {
        g_110c8820[k] = c;
        c = g_110a3d00[(short)c];
        k++;
        if (k == WP_MAX - 1) {
            COM_message("wp search failed");
            break;
        }
    } while (c != (unsigned short)s);
    g_110c8820[k] = c;
    k++;
    int i = 0;
    while (k > 0 && i < *n) {
        *path++ = g_110c8820[--k];
        i++;
    }
    *n = i;
    g_110c9c94++;
    return 0;
}

// FUNCTION: LOGS 0x10131eb0
void COM_WP_GetPos(short id, c_Vector3 *out)
{
    *out = g_110a6508[id].GetPos();
}

// FUNCTION: LOGS 0x10131f50
void COM_WP_SetFlags(short id, unsigned long f)
{
    c_COM_WP *w = &g_110a6508[id];
    w->m_c = (w->m_c & 4) | (f & ~4);
}

// FUNCTION: LOGS 0x10131f80
unsigned long COM_WP_GetFlags(short id)
{
    return g_110a6508[id].m_c;
}

// FUNCTION: LOGS 0x10131fa0
void COM_WAY_RecalculateLengths()
{
    g_10184628 = 0xffffff;
    c_COM_WP *w = &g_110a6508[1];
    for (int i = 1; i < g_110a5138; w++, i++) {
        if (!w->m_nod)
            continue;
        c_Vector3 p = w->GetPos();
        for (int j = 0; j < w->m_n; j++)
            w->m_len[j] = (short)(VDist(p, g_110a6508[w->m_link[j]].GetPos()) * 10.0f);
    }
}

// STUB: LOGS 0x10132180 register allocation
void LOG_10132180(short id, int max)
{
    int base = g_110a15f0[id];
    c_COM_WP *w = &g_110a6508[id];
    for (int i = 0; i < w->m_n; i++) {
        if (w->m_skip[i])
            continue;
        short k = w->m_link[i];
        if (g_110a6508[k].m_block)
            continue;
        int d = w->m_len[i] + base;
        if (d < max && d < g_110a15f0[k]) {
            if (g_10184628 < WP_MAX)
                g_110a517c[g_10184628++] = k;
            g_110a15f0[k] = d;
            g_110a3d00[k] = id;
            LOG_10132180(k, max);
        }
    }
}

// FUNCTION: LOGS 0x10132940
void COM_WPs_RenderWays()
{
    for (short i = 0; i < g_110a5138; i++)
        if (g_110a6508[i].m_nod)
            COM_WP_RenderWays(i);
}

// FUNCTION: LOGS 0x10132980
c_COM_WP *COM_WP_Get(short id)
{
    return &g_110a6508[id];
}

// FUNCTION: LOGS 0x101329a0
unsigned long COM_WAY_FindSndSw(c_Vector3 *p)
{
    s_SndSw *s = LOG_101097c0(p);
    if (s)
        return s->m_10;
    return 0;
}

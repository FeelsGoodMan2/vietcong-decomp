// logs.dll: AI waypoints: grid (c_COM_wph), blockers, bar animation and ladder trees, exports.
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
    inline void operator-=(c_Vector3 b)
    {
        x -= b.x;
        y -= b.y;
        z -= b.z;
    }
 public: c_Vector3() {} };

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

#include <stdio.h>
#include <stdlib.h>
#include <float.h>

struct s_BarNode {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
    c_BES_BarAnim *m_bar;       // +0x10
};

class c_BES_Ladder {
public:
    s_NOD **m_data;             // +0x00
    inline s_NOD *GetNod() { return *m_data; }
};

struct s_LadNode {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
    c_BES_Ladder *m_lad;        // +0x10
};

struct s_NODphs {
    int _00[35];
    c_PHS_do *m_8c;             // +0x8c
};

struct s_wphOfs {
    int m_x, m_y;               // +0x00
    float m_d;                  // +0x08
};

class c_OctTree;

extern c_OctTree *g_110c9c30;
extern s_BarNode *g_110c9c9c;
extern unsigned int g_110c9ba8;
extern c_OctTree *g_110a510c;
extern s_LadNode *g_110c9c34;
extern unsigned int g_110a5088;
extern float g_110c9ca4;
extern int g_110cb8d4;
extern s_wphOfs g_10184630[21];

void COM_SphTree_Release(c_OctTree *t); // 0x1011f070
void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, unsigned long col, int flag); // 0x100e99a0
int COM_BURN_GetBurning(s_sphere *s); // 0x100260b0
int COM_TXT_strings_same(char *a, char *b); // 0x10138610
void PHS_GetObjects(s_sphere *s, s_NOD **out, unsigned long *n, unsigned long f); // 0x100a3770
void PHS_Object_GetBSphere(c_PHS_do *p, s_sphere *s); // 0x100a3a00
int PHS_IsObjectFrozen(c_PHS_do *p); // 0x100a3c80
int PHS_ObjectBboxSphereCollision(c_PHS_do *p, s_sphere *s); // 0x100a4050
int PHS_ObjectBboxLineCollision(c_PHS_do *p, c_Vector3 *a, c_Vector3 *b, float r); // 0x100a4080
int CALC_InterLineGlobe(c_Vector3 &o, c_Vector3 &d, s_sphere *s); // 0x10027e00
int CALC_InterLineGlobeOpt(c_Vector3 &o, c_Vector3 &d, float len, s_sphere *s, float *t); // 0x10027c00

class c_WPHx : public c_WPH {
public:
    void GetInRange(s_sphere *s, unsigned short *out, unsigned long *n); // 0x10133650
    void GetInRangeFree(s_sphere *s, unsigned short *out, unsigned long *n); // 0x10133910
    void GetNearest(c_Vector3 *p, unsigned short *out, unsigned long *n); // 0x10133bc0
    inline float CellDistSq(float d) { return m_size * m_size * d * d; }
};

#define WPH (*(c_WPHx *)&g_110a5110)

inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline c_Vector3 operator*(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

inline float VDist2Sq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    return x * x + y * y;
}

inline void BLK_Recalc(s_COM_wp_blocker *b)
{
    b->Clear();
    b->M_10134290();
    b->M_101345d0();
    b->m_flags &= ~4;
}

inline void BLK_Activate(s_COM_wp_blocker *b)
{
    if (g_110c9c38 == 16) {
        for (unsigned int i = 0; i < g_110c9c38; i++)
            BLK_Recalc(g_110a513c[i]);
        g_110c9c38 = 0;
    }
    g_110a513c[g_110c9c38++] = b;
    b->m_flags |= 4;
}

inline void BLK_Free(s_COM_wp_blocker *b)
{
    switch (b->m_type) {
    case 4:
        BES_FREE(b->m_p);
        break;
    case 2:
        BES_FREE(b->m_p);
        break;
    }
    if (b)
        HeapFree(g_110cb9f0, 0, b);
}

// FUNCTION: LOGS 0x101329c0
void LOG_101329c0(s_NOD *n, unsigned int *cnt)
{
    if (n->m_flags & 0x4000)
        (*cnt)++;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        LOG_101329c0(n->m_child[i], cnt);
}

// FUNCTION: LOGS 0x10132a00
void LOG_10132a00(s_NOD *n, s_BarNode *b, unsigned int *cnt)
{
    if (n->m_flags & 0x4000) {
        n->m_flags |= 1;
        b[*cnt].m_bar = n->m_84;
        (*cnt)++;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        LOG_10132a00(n->m_child[i], b, cnt);
}

// FUNCTION: LOGS 0x10132dd0
void LOG_10132dd0(s_NOD *n)
{
    if (n->m_flags & 0x4000)
        n->m_flags &= ~1;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        LOG_10132dd0(n->m_child[i]);
}

// FUNCTION: LOGS 0x10132e10
void COM_BARANIM_Tree_Release(s_NOD *n)
{
    if (g_110c9c30) {
        COM_SphTree_Release(g_110c9c30);
        g_110c9c30 = 0;
    }
    BES_FREE(g_110c9c9c);
    g_110c9ba8 = 0;
    if (n) {
        if (n->m_flags & 0x4000)
            n->m_flags &= ~1;
        for (unsigned int i = 0; i < n->m_nChild; i++)
            LOG_10132dd0(n->m_child[i]);
    }
}

// FUNCTION: LOGS 0x101335e0
void c_WPH::Release()
{
    for (unsigned int i = 0; i < m_n; i++)
        BES_FREE(m_cell[i].m_id);
    BES_FREE(m_cell);
    m_n = 0;
    m_maxy = 0;
    m_miny = 0;
    m_maxx = 0;
    m_minx = 0;
    m_size = 0;
    m_ny = 0;
    m_nx = 0;
}

// FUNCTION: LOGS 0x10133650
void c_WPHx::GetInRange(s_sphere *s, unsigned short *out, unsigned long *n)
{
    c_COM_WP *w;
    if (!g_110a5138) {
        *n = 0;
        return;
    }
    float rad = s->m_r;
    int r = (int)(rad * m_inv) + 1;
    float v = s->m_pos.x;
    float x = v - m_minx;
    float q = s->m_pos.y;
    float y = q - m_miny;
    if (x < 0.0f)
        x -= m_size;
    if (y < 0.0f)
        y -= m_size;
    int cx = (int)(x * m_inv);
    int cy = (int)(y * m_inv);
    int x0 = cx - r > 0 ? cx - r : 0;
    int y0 = 0 < cy - r ? cy - r : 0;
    int x1 = cx + r < m_nx - 1 ? cx + r : m_nx - 1;
    int y1 = cy + r < m_ny - 1 ? cy + r : m_ny - 1;
    float rr = s->m_r + 0.3f;
    rr *= rr;
    unsigned long cnt = 0;
    for (int i = x0; i <= x1; i++) {
        for (int j = y0; j <= y1; j++) {
            s_WPHcell *c = &m_cell[m_nx * j + i];
            for (unsigned int k = 0; k < c->m_n; k++) {
                w = &g_110a6508[(unsigned short)c->m_id[k]];
                if (VDistSq(w->GetPos(), s->m_pos) < rr) {
                    if (cnt == *n) {
                        if (*n) {
                            LG(2, "c_COM_wph::GetInRange reached limit");
                            return;
                        }
                        *n = 1;
                        return;
                    }
                    out[cnt++] = c->m_id[k];
                }
            }
        }
    }
    *n = cnt;
}

// FUNCTION: LOGS 0x10133910
void c_WPHx::GetInRangeFree(s_sphere *s, unsigned short *out, unsigned long *n)
{
    if (!g_110a5138) {
        *n = 0;
        return;
    }
    float rad = s->m_r;
    float q = s->m_pos.x;
    int r = (int)(rad * m_inv) + 1;
    float x = q - m_minx;
    float v = s->m_pos.y;
    float y = (v - m_miny);
    if (x < 0.0f)
        x -= m_size;
    if (y < 0.0f)
        y -= m_size;
    int cx = (int)(x * m_inv);
    int cy = (int)(y * m_inv);
    int x0 = cx - r > 0 ? cx - r : 0;
    int y0 = cy - r > 0 ? cy - r : 0;
    int x1 = r + cx < m_nx - 1 ? cx + r : m_nx - 1;
    int y1 = cy + r < m_ny - 1 ? cy + r : m_ny - 1;
    float rr = 0.3f + s->m_r;
    long cnt = 0;
    rr *= rr;
    for (int i = x0; i <= x1; i++) {
        for (int j = y0; j <= y1; j++) {
            s_WPHcell *c = &m_cell[m_nx * j + i];
            for (unsigned int k = 0; k < c->m_n; k++) {
                if (VDist2Sq((&g_110a6508[(unsigned short)c->m_id[k]])->GetPos(), s->m_pos) < rr) {
                    if (cnt == *n) {
                        if (*n) {
                            LG(2, "c_COM_wph::GetInRangeXY reached limit");
                            return;
                        }
                        *n = 1;
                        return;
                    }
                    out[cnt++] = c->m_id[k];
                }
            }
        }
    }
    *n = cnt;
}

// STUB: LOGS 0x10133bc0 register allocation
void c_WPHx::GetNearest(c_Vector3 *p, unsigned short *out, unsigned long *n)
{
    float best[4];
    if (!g_110a5138) {
        *n = 0;
        return;
    }
    int cnt = *n;
    if (cnt > 4) {
        LG(1, "c_COM_wph::GetNearest: size (%d) > 4", cnt);
        cnt = 4;
    }
    memset(out, 0, 8);
    best[3] = FLT_MAX;
    best[2] = FLT_MAX;
    best[1] = FLT_MAX;
    best[0] = FLT_MAX;
    float x = p->x - m_minx;
    float y = p->y - m_miny;
    if (x < 0.0f)
        x -= m_size;
    if (y < 0.0f)
        y -= m_size;
    int cx = (int)(x * m_inv);
    int cy = (int)(y * m_inv);
    int i;
    for (i = 0; i < 21 && best[cnt - 1] > CellDistSq(g_10184630[i].m_d); i++) {
        int gx = g_10184630[i].m_x + cx;
        int gy = g_10184630[i].m_y + cy;
        if (gx < 0 || gx >= m_nx || gy < 0 || gy >= m_ny)
            continue;
        s_WPHcell *c = &m_cell[gy * m_nx + gx];
        for (int k = 0; k < c->m_n; k++) {
            unsigned short id = c->m_id[k];
            c_COM_WP *w = &g_110a6508[id];
            if (w->m_block)
                continue;
            float q = VDistSq(w->GetPos(), *p);
            if (q < best[cnt - 1]) {
                for (int j = 0; j < cnt; j++) {
                    if (q < best[j]) {
                        for (int l = cnt - 2; l >= j; l--) {
                            best[l + 1] = best[l];
                            out[l + 1] = out[l];
                        }
                        best[j] = q;
                        out[j] = id;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < cnt; i++)
        if (*(int *)&best[i] == 0x7f7fffff)
            break;
    *n = i;
}

// FUNCTION: LOGS 0x10133ef0
void COM_WP_Build_WPH()
{
    g_110a5110.Build();
    memset(g_110c9c3c, 0, 0x4c);
    g_110c9c8c = 0;
    g_110c9c90 = 0;
    g_110c9c94 = 0;
    g_110c9c98 = 0;
}

// FUNCTION: LOGS 0x10133f20
void COM_WP_Release_WPH()
{
    g_110a5110.Release();
}

inline void *BES_AllocZ(unsigned int size)
{
    void *p = HeapAlloc(g_110cb9f0, 0, size);
    memset(p, 0, size);
    return p;
}

// FUNCTION: LOGS 0x10133f30
s_COM_wp_blocker *COM_WP_Blocker_Create(unsigned long t, void *p)
{
    s_COM_wp_blocker *b = (s_COM_wp_blocker *)HeapAlloc(g_110cb9f0, 0, sizeof(s_COM_wp_blocker));
    memset(b, 0, sizeof(s_COM_wp_blocker));
    b->m_type = t;
    switch (t) {
    case 4:
        b->m_p = HeapAlloc(g_110cb9f0, 0, sizeof(s_sphere));
        memset(b->m_p, 0, sizeof(s_sphere));
        ((s_sphere *)b->m_p)->m_pos = ((s_sphere *)p)->m_pos;
        ((s_sphere *)b->m_p)->m_r = ((s_sphere *)p)->m_r;
        break;
    case 2:
        b->m_p = HeapAlloc(g_110cb9f0, 0, 16);
        memset(b->m_p, 0, 16);
        break;
    case 1:
        b->m_p = p;
        break;
    }
    b->m_nLink = 0;
    b->m_n = 0;
    b->m_flags = 0;
    if (g_110c9c2c == g_110c9ca0) {
        g_110c9ca0 += 100;
        s_COM_wp_blocker **l = (s_COM_wp_blocker **)HeapAlloc(g_110cb9f0, 0, g_110c9ca0 * 4);
        if (g_110c9c2c > 0)
            memcpy(l, g_110c9ca8, g_110c9c2c * 4);
        if (g_110c9ca8)
            HeapFree(g_110cb9f0, 0, g_110c9ca8);
        g_110c9ca8 = l;
    }
    g_110c9ca8[g_110c9c2c] = b;
    g_110c9c2c++;
    BLK_Activate(g_110c9ca8[g_110c9c2c - 1]);
    return b;
}

inline void BLK_Remove(s_COM_wp_blocker *b)
{
    for (unsigned int i = 0; i < g_110c9c38; i++) {
        if (g_110a513c[i] == b) {
            g_110c9c38--;
            for (unsigned int j = i; j < g_110c9c38; j++)
                g_110a513c[j] = g_110a513c[j + 1];
            return;
        }
    }
    COM_message("COM_WP_Blockers_Update_Remove() failed");
}

// FUNCTION: LOGS 0x10134140
void COM_WP_Blocker_Release(s_COM_wp_blocker *b)
{
    for (unsigned int i = 0; i < g_110c9c2c; i++) {
        if (g_110c9ca8[i] == b) {
            g_110c9ca8[i] = g_110c9ca8[--g_110c9c2c];
            break;
        }
    }
    if (b->m_flags & 4)
        BLK_Remove(b);
    b->Clear();
    BLK_Free(b);
}

// FUNCTION: LOGS 0x10134290
void s_COM_wp_blocker::M_10134290()
{
    unsigned short id[100];
    s_sphere t;
    unsigned long n = 100;
    unsigned int i;
    unsigned short k;
    float rr;
    switch (m_type) {
    case 4: {
        WPH.GetInRange((s_sphere *)m_p, id, &n);
        t.m_r = 0.3f;
        rr = ((s_sphere *)m_p)->m_r;
        rr *= rr;
        for (i = 0; i < n; i++) {
            k = id[i];
            c_Vector3 p = g_110a6508[k].GetPos();
            p.z += 0.5f;
            if (VDistSq(p, ((s_sphere *)m_p)->m_pos) < rr) {
                if (m_n == 30)
                    COM_message("s_COM_wp_blocker::CalculateBlockedWps limit!");
                else {
                    g_110a6508[k].m_block++;
                    m_id[m_n] = k;
                    m_n++;
                }
            }
        }
        break;
    }
    case 1:
        PHS_Object_GetBSphere((c_PHS_do *)m_p, &t);
        WPH.GetInRange(&t, id, &n);
        t.m_r = 0.3f;
        for (i = 0; i < n; i++) {
            k = id[i];
            t.m_pos = g_110a6508[k].GetPos();
            t.m_pos.z += 0.6f;
            if (PHS_ObjectBboxSphereCollision((c_PHS_do *)m_p, &t)) {
                if (m_n == 30)
                    COM_message("s_COM_wp_blocker::CalculateBlockedWps limit!");
                else {
                    g_110a6508[k].m_block++;
                    m_id[m_n] = k;
                    m_n++;
                }
            }
        }
        break;
    }
}

// FUNCTION: LOGS 0x101345d0
void s_COM_wp_blocker::M_101345d0()
{
    unsigned short id[100];
    s_sphere t;
    unsigned long n = 100;
    unsigned int i;
    c_Vector3 a, b;
    switch (m_type) {
    case 4: {
        s_sphere *s = (s_sphere *)m_p;
        t = *s;
        t.m_r += 10.0f;
        WPH.GetInRange(&t, id, &n);
        for (i = 0; i < n; i++) {
            c_COM_WP *w = &g_110a6508[id[i]];
            a = w->GetPos();
            a.z += 0.6f;
            for (unsigned short j = 0; j < (unsigned int)w->m_n; j++) {
                b = g_110a6508[w->m_link[j]].GetPos();
                b.z += 0.6f;
                c_Vector3 d;
                d = b - a;
                if (CALC_InterLineGlobe(a, d, (s_sphere *)m_p)) {
                    if (m_nLink == 40)
                        COM_message("s_COM_wp_blocker::CalculateBlockedWays limit!");
                    else {
                        w->m_skip[j]++;
                        m_link[m_nLink].m_wp = id[i];
                        m_link[m_nLink].m_link = j;
                        m_nLink++;
                    }
                }
            }
        }
        break;
    }
    case 1:
        PHS_Object_GetBSphere((c_PHS_do *)m_p, &t);
        t.m_r += 10.0f;
        WPH.GetInRange(&t, id, &n);
        for (i = 0; i < n; i++) {
            c_COM_WP *w = &g_110a6508[id[i]];
            a = w->GetPos();
            a.z += 0.9f;
            for (unsigned short j = 0; j < (unsigned int)w->m_n; j++) {
                b = g_110a6508[w->m_link[j]].GetPos();
                b.z += 0.9f;
                if (PHS_ObjectBboxLineCollision((c_PHS_do *)m_p, &a, &b, 0)) {
                    if (m_nLink == 40)
                        COM_message("s_COM_wp_blocker::CalculateBlockedWays limit!");
                    else {
                        w->m_skip[j]++;
                        m_link[m_nLink].m_wp = id[i];
                        m_link[m_nLink].m_link = j;
                        m_nLink++;
                    }
                }
            }
        }
        break;
    }
}

// FUNCTION: LOGS 0x10134af0
void COM_WP_Blockers_DoTick(float dt)
{
    for (unsigned int i = 0; i < g_110c9c2c; i++) {
        s_COM_wp_blocker *b = g_110c9ca8[i];
        switch (b->m_type) {
        case 1:
            if (!(b->m_flags & 4) && !PHS_IsObjectFrozen((c_PHS_do *)b->m_p))
                BLK_Activate(g_110c9ca8[i]);
            break;
        }
    }
    if (g_110c9c38) {
        g_110c9ca4 -= dt;
        if (g_110c9ca4 <= 0.0f) {
            g_110c9ca4 += 0.2f;
            BLK_Recalc(g_110a513c[0]);
            g_110c9c38--;
            for (unsigned int j = 0; j < g_110c9c38; j++)
                g_110a513c[j] = g_110a513c[j + 1];
        }
    }
}

static __forceinline float BLK_Len(const c_Vector3 &v)
{
    return (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
}

static __forceinline void BLK_Scale(c_Vector3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __forceinline float BLK_Normalize(c_Vector3 *v)
{
    float len = (float)sqrt(v->z * v->z + v->y * v->y + v->x * v->x);
    BLK_Scale(v, 1.0f / len);
    return len;
}

// FUNCTION: LOGS 0x10134d10
int COM_WP_Blockers_CollideLine(c_Vector3 *p, c_Vector3 *d, unsigned long flags, s_COM_wp_blocker *skip)
{
    s_NOD *l[100];
    unsigned int i;
    s_sphere s;
    c_Vector3 e, r;
    unsigned long n;
    s.m_pos = *p + *d * 0.5f;
    s.m_r = BLK_Len(*d) * 0.5f;
    if (flags & 1) {
        n = 100;
        PHS_GetObjects(&s, l, &n, 2);
        e = *p + *d;
        for (i = 0; i < n; i++)
            if (PHS_ObjectBboxLineCollision(((s_NODphs *)l[i])->m_8c, p, &e, 0.3f))
                return 1;
        flags &= ~1;
    }
    if (flags) {
        r = *d;
        float len = BLK_Normalize(&r);
        for (i = 0; i < g_110c9c2c; i++) {
            s_COM_wp_blocker *b = g_110c9ca8[i];
            if (b != skip && (b->m_type & flags) && b->m_type == 4) {
                if (CALC_InterLineGlobeOpt(*p, r, len, (s_sphere *)b->m_p, 0))
                    return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10134f60
void COM_WP_GetInRange(s_sphere *s, unsigned short *out, unsigned long *n)
{
    WPH.GetInRange(s, out, n);
}

// FUNCTION: LOGS 0x10134f80
void COM_Blockers_Render()
{
    for (unsigned int i = 0; i < g_110c9c2c; i++) {
        s_COM_wp_blocker *b = g_110c9ca8[i];
        if (b->m_type == 4)
            COM_RenderSphere((s_sphere *)b->m_p, 12, 0, 0xffff00, 1);
    }
}

// FUNCTION: LOGS 0x10134fc0
void COM_Blockers_Release()
{
    for (unsigned int i = 0; i < g_110c9c2c; i++)
        BLK_Free(g_110c9ca8[i]);
    g_110c9ca0 = 0;
    g_110c9c2c = 0;
    BES_FREE(g_110c9ca8);
}

// FUNCTION: LOGS 0x10135060
int COM_WP_GetNearestWithoutFire(s_sphere *s, float r, c_Vector3 *out)
{
    unsigned short id[128];
    s_sphere t;
    unsigned long n = 128;
    WPH.GetInRange(s, id, &n);
    for (unsigned int i = 0; i < n; i++) {
        t.m_pos = g_110a6508[id[i]].GetPos();
        t.m_r = r;
        if (!COM_BURN_GetBurning(&t)) {
            *out = t.m_pos;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x101351b0
c_BES_BarAnim *COM_BarAnim_Get(unsigned long i)
{
    return g_110c9c9c[i].m_bar;
}

// STUB: LOGS 0x101351d0 xor/mov order of rep stosd
void COM_WpsClear()
{
    for (int i = 0; i < 2501 * 14; i++)
        ((int *)g_110a6508)[i] = 0;
    g_110a5138 = 0;
}

// FUNCTION: LOGS 0x101351f0
unsigned long COM_WP_CountNr()
{
    unsigned long n = 0;
    for (unsigned int i = 0; i < WP_MAX; i++)
        if (g_110a6508[i].m_nod)
            n++;
    return n;
}

// FUNCTION: LOGS 0x10135210
int COM_WPS_Export(char *name)
{
    short map[WP_MAX];
    short link[6];
    int n = 1;
    unsigned int i;
    for (i = 0; i < WP_MAX; i++) {
        if (g_110a6508[i].m_nod) {
            if (g_110a6508[i].m_nod->m_pos->m_parent) {
                COM_message("COM_WPS_Export : error : WP '%s' has a parent", g_110a6508[i].m_nod->m_name);
                return 0;
            }
            map[i] = n++;
        }
    }
    if (n == 1) {
        COM_message("COM_WPS_Export : No waypoint found");
        return 0;
    }
    FILE *f = fopen(name, "wb");
    i = 1;
    fwrite(&i, 1, 4, f);
    fwrite(&n, 1, 4, f);
    for (i = 0; i < WP_MAX; i++) {
        if (!g_110a6508[i].m_nod)
            continue;
        fwrite(&g_110a6508[i].m_c, 1, 4, f);
        fwrite(g_110a6508[i].m_nod->m_name, 1, 64, f);
        fwrite(g_110a6508[i].m_nod->m_pos->m_move, 1, 0x24, f);
        fwrite(&g_110a6508[i].m_n, 1, 2, f);
        memset(link, 0, sizeof(link));
        for (short j = 0; j < g_110a6508[i].m_n; j++)
            link[j] = map[g_110a6508[i].m_link[j]];
        fwrite(link, 1, 12, f);
    }
    fclose(f);
    return 1;
}

// FUNCTION: LOGS 0x10135410
void LOG_10135410(s_NOD *n, unsigned int *cnt)
{
    if (n->m_flags & 0x20000)
        (*cnt)++;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        LOG_10135410(n->m_child[i], cnt);
}

// FUNCTION: LOGS 0x10135450
void LOG_10135450(s_NOD *n, s_LadNode *l, unsigned int *cnt)
{
    if (n->m_flags & 0x20000) {
        l[*cnt].m_lad = (c_BES_Ladder *)n->m_84;
        (*cnt)++;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        LOG_10135450(n->m_child[i], l, cnt);
}

// FUNCTION: LOGS 0x10135780
void COM_LADDER_Tree_Release()
{
    if (g_110a510c) {
        COM_SphTree_Release(g_110a510c);
        g_110a510c = 0;
    }
    BES_FREE(g_110c9c34);
    g_110a5088 = 0;
}

// FUNCTION: LOGS 0x10135ca0
c_BES_Ladder *COM_FindLadder(char *name)
{
    for (unsigned int i = 0; i < g_110a5088; i++) {
        s_NOD **p = g_110c9c34[i].m_lad->m_data;
        if (COM_TXT_strings_same((*p)->m_name, name))
            return g_110c9c34[i].m_lad;
    }
    return 0;
}

// FUNCTION: LOGS 0x10135d00
int COM_WP_GetRnd(s_sphere *s, c_Vector3 *out, int free)
{
    unsigned short id[50];
    unsigned long n = 50;
    if (free)
        WPH.GetInRangeFree(s, id, &n);
    else
        WPH.GetInRange(s, id, &n);
    if (n) {
        *out = g_110a6508[id[rand() % n]].GetPos();
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x10135e00
int COM_WP_GetNearest(s_sphere *s, c_Vector3 *out, int free)
{
    unsigned short id[50];
    unsigned long n = 50;
    if (free)
        WPH.GetInRangeFree(s, id, &n);
    else
        WPH.GetInRange(s, id, &n);
    float best = FLT_MAX;
    unsigned int k = 0;
    for (unsigned int i = 0; i < n; i++) {
        c_COM_WP *w = &g_110a6508[id[i]];
        *out = w->GetPos();
        float d = VDist2Sq(s->m_pos, w->m_pos);
        if (d < best) {
            best = d;
            k = i;
        }
    }
    if (best != FLT_MAX) {
        *out = g_110a6508[id[k]].GetPos();
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x10137a60
void INP_UC_DisableMouse(int a)
{
    g_110cb8d4 = a;
}

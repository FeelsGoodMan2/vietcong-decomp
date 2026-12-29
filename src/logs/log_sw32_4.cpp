// logs.dll: ladder and bar animation trees (COM_LADDER_*, COM_BARANIM_*).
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

class c_PHS_do;

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
int COL_GetLineCollision(c_Vector3 *pos, c_Vector3 *dir, int vis, c_PHS_do *skip, int low); // 0x10034fd0

class c_BES_Ladder;

struct s_plane {
    c_Vector3 m_n;              // +0x00
    float m_d;                  // +0x0c
};

struct s_BarNode {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
    c_BES_BarAnim *m_bar;       // +0x10
};

struct s_LadNode {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
    c_BES_Ladder *m_lad;        // +0x10
};

class c_BES_BarAnim {
public:
    s_NOD *m_nod;               // +0x00
    int m_side[2];              // +0x04
    c_Vector3 m_loc[4];         // +0x0c
    c_Vector3 m_wld[4];         // +0x3c
    c_Vector3 m_dir[2];         // +0x6c
};

class c_BES_Ladder {
public:
    s_NOD *m_nod;               // +0x00
    c_Vector3 m_loc[4];         // +0x04
    c_Vector3 m_wld[4];         // +0x34
    int _64[12];
    c_Vector3 m_end[2];         // +0x94
    s_plane m_pl;               // +0xac

    void M_10017310(); // 0x10017310
};

class c_OctTree {
public:
    int Collide(s_sphere *s, unsigned long *out, unsigned long *n); // 0x1011e990
};

extern c_OctTree *g_110c9c30;
extern s_BarNode *g_110c9c9c;
extern unsigned int g_110c9ba8;
extern s_BarNode *g_110c9bac[];
extern c_OctTree *g_110a510c;
extern s_LadNode *g_110c9c34;
extern unsigned int g_110a5088;
extern s_LadNode *g_110a508c[];

c_OctTree *COM_SphTree_New(); // 0x1011f010
void *COM_SphTree_Build(c_OctTree *t, void *data, unsigned long stride, unsigned long ofs, unsigned long n); // 0x1011f050
void COM_SphTree_Release(c_OctTree *t); // 0x1011f070
void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out); // 0x10028430
int CALC_InterLinePlane(c_Vector3 *o, c_Vector3 *d, s_plane *p, float *t); // 0x100277e0
float CALC_DistPointPlane(c_Vector3 *p, c_Vector3 *q, c_Vector3 *n); // 0x100282b0
void LOG_101329c0(s_NOD *n, unsigned int *cnt); // 0x101329c0
void LOG_10132a00(s_NOD *n, s_BarNode *b, unsigned int *cnt); // 0x10132a00
void LOG_10135410(s_NOD *n, unsigned int *cnt); // 0x10135410
void LOG_10135450(s_NOD *n, s_LadNode *l, unsigned int *cnt); // 0x10135450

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

inline void VAdd(c_Vector3 &a, c_Vector3 b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

inline float VDist2Sq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    return x * x + y * y;
}

inline float Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float DotV(c_Vector3 a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline c_Vector3 Transform(c_Matrix *m, const c_Vector3 &v)
{
    c_Vector3 r;
    float w = 1.0f / (v.x * m->m[0][3] + v.y * m->m[1][3] + v.z * m->m[2][3] + m->m[3][3]);
    r.x = (v.x * m->m[0][0] + v.y * m->m[1][0] + v.z * m->m[2][0] + m->m[3][0]) * w;
    r.y = (v.x * m->m[0][1] + v.y * m->m[1][1] + v.z * m->m[2][1] + m->m[3][1]) * w;
    r.z = (v.x * m->m[0][2] + v.y * m->m[1][2] + v.z * m->m[2][2] + m->m[3][2]) * w;
    return r;
}

inline c_Matrix *PosMat(c_POS *p)
{
    c_Matrix m;
    p->GetMatrix(&m);
    return &p->m_mat;
}

// STUB: LOGS 0x10132a60 order of the matrix sums
void COM_BARANIM_Tree_Create(s_NOD *n)
{
    unsigned int i;
    if (g_110c9c30) {
        COM_SphTree_Release(g_110c9c30);
        g_110c9c30 = 0;
    }
    BES_FREE(g_110c9c9c);
    g_110c9ba8 = 0;
    if (n->m_flags & 0x4000)
        g_110c9ba8++;
    for (i = 0; i < n->m_nChild; i++)
        LOG_101329c0(n->m_child[i], &g_110c9ba8);
    if (!g_110c9ba8)
        return;
    g_110c9c9c = (s_BarNode *)HeapAlloc(g_110cb9f0, 0, g_110c9ba8 * sizeof(s_BarNode));
    s_BarNode *l = g_110c9c9c;
    unsigned int k = 0;
    if (n->m_flags & 0x4000) {
        n->m_flags |= 1;
        l[k].m_bar = n->m_84;
        k++;
    }
    for (i = 0; i < n->m_nChild; i++)
        LOG_10132a00(n->m_child[i], l, &k);
    s_BarNode *b = g_110c9c9c;
    for (k = 0; k < g_110c9ba8; b++, k++) {
        memset(&b->m_pos, 0, sizeof(b->m_pos));
        c_Matrix *m = PosMat(b->m_bar->m_nod->m_pos);
        for (unsigned int j = 0; j < 4; j++) {
            b->m_bar->m_wld[j] = Transform(m, b->m_bar->m_loc[j]);
            VAdd(b->m_pos, b->m_bar->m_wld[j]);
        }
        b->m_bar->m_dir[0] = b->m_bar->m_wld[1] - b->m_bar->m_wld[0];
        b->m_bar->m_dir[1] = b->m_bar->m_wld[3] - b->m_bar->m_wld[2];
        b->m_pos.x *= 0.25f;
        b->m_pos.y *= 0.25f;
        b->m_pos.z *= 0.25f;
        b->m_r = VDist(b->m_pos, b->m_bar->m_wld[0]);
    }
    g_110c9c30 = COM_SphTree_New();
    COM_SphTree_Build(g_110c9c30, g_110c9c9c, sizeof(s_BarNode), 0, g_110c9ba8);
}

// STUB: LOGS 0x10132e90 fld order
c_BES_BarAnim *COM_BARANIM_Get(s_sphere *s, int *side, c_Vector3 *out, c_Vector3 *dir, float c)
{
    if (!g_110c9ba8)
        return 0;
    unsigned long n = 32;
    if (!g_110c9c30->Collide(s, (unsigned long *)g_110c9bac, &n))
        return 0;
    float r = s->m_r;
    float best = r * r;
    c_BES_BarAnim *res = 0;
    for (unsigned int i = 0; i < n; i++) {
        c_BES_BarAnim *b = g_110c9bac[i]->m_bar;
        for (unsigned int j = 0; j < 2; j++) {
            if (!b->m_side[j])
                continue;
            c_Vector3 d;
            d = b->m_wld[2 - j * 2] - b->m_wld[j * 2];
            float l = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
            if (l > 0.0f) {
                l = 1.0f / l;
                d.x *= l;
                d.y *= l;
                d.z *= l;
            }
            if (Dot(d, *dir) > c) {
                CALC_NearestPointLineSegment(&s->m_pos, &b->m_wld[j * 2], &b->m_dir[j], &d);
                float q = VDistSq(d, s->m_pos);
                if (q < best) {
                    best = q;
                    *side = j;
                    *out = d;
                    res = b;
                }
            }
        }
    }
    return res;
}

static __forceinline void VScale(c_Vector3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __forceinline c_Vector3 PosTransform(c_POS *p, const c_Vector3 &v)
{
    c_Vector3 r;
    float w = 1.0f / (v.x * p->m_mat.m[0][3] + v.y * p->m_mat.m[1][3] + v.z * p->m_mat.m[2][3] + p->m_mat.m[3][3]);
    r.x = (v.x * p->m_mat.m[0][0] + v.y * p->m_mat.m[1][0] + v.z * p->m_mat.m[2][0] + p->m_mat.m[3][0]) * w;
    r.y = (v.x * p->m_mat.m[0][1] + v.y * p->m_mat.m[1][1] + v.z * p->m_mat.m[2][1] + p->m_mat.m[3][1]) * w;
    r.z = (v.x * p->m_mat.m[0][2] + v.y * p->m_mat.m[1][2] + v.z * p->m_mat.m[2][2] + p->m_mat.m[3][2]) * w;
    return r;
}

// STUB: LOGS 0x101354b0 order of the matrix sums
void COM_LADDER_Tree_Create(s_NOD *n)
{
    unsigned int i;
    if (g_110a510c) {
        COM_SphTree_Release(g_110a510c);
        g_110a510c = 0;
    }
    BES_FREE(g_110c9c34);
    g_110a5088 = 0;
    if (n->m_flags & 0x20000)
        g_110a5088++;
    for (i = 0; i < n->m_nChild; i++)
        LOG_10135410(n->m_child[i], &g_110a5088);
    if (!g_110a5088)
        return;
    g_110c9c34 = (s_LadNode *)HeapAlloc(g_110cb9f0, 0, g_110a5088 * sizeof(s_LadNode));
    unsigned int k = 0;
    s_LadNode *l = g_110c9c34;
    if (n->m_flags & 0x20000) {
        l[k].m_lad = (c_BES_Ladder *)n->m_84;
        k++;
    }
    for (i = 0; i < n->m_nChild; i++)
        LOG_10135450(n->m_child[i], l, &k);
    l = g_110c9c34;
    for (k = 0; k < g_110a5088; l++, k++) {
        memset(&l->m_pos, 0, sizeof(l->m_pos));
        c_POS *p = l->m_lad->m_nod->m_pos;
        c_Matrix m;
        p->GetMatrix(&m);
        for (unsigned int j = 0; j < 4; j++) {
            l->m_lad->m_wld[j] = PosTransform(p, l->m_lad->m_loc[j]);
            VAdd(l->m_pos, l->m_lad->m_wld[j]);
        }
        l->m_lad->M_10017310();
        VScale(&l->m_pos, 0.25f);
        l->m_r = VDist(l->m_pos, l->m_lad->m_wld[0]);
    }
    g_110a510c = COM_SphTree_New();
    COM_SphTree_Build(g_110a510c, g_110c9c34, sizeof(s_LadNode), 0, g_110a5088);
}

// FUNCTION: LOGS 0x101357c0
c_BES_Ladder *COM_LADDER_GetForAI(c_Vector3 *a, c_Vector3 *b, int *side)
{
    s_sphere s;
    if (!g_110a5088)
        return 0;
    unsigned long n = 32;
    s.m_pos = *a;
    s.m_r = 1.0f;
    if (!g_110a510c->Collide(&s, (unsigned long *)g_110a508c, &n))
        return 0;
    for (unsigned int i = 0; i < n; i++) {
        c_BES_Ladder *l = g_110a508c[i]->m_lad;
        int k;
        if (a->z < b->z)
            k = 0;
        else
            k = 1;
        if (VDistSq(l->m_end[k], *a) < 0.4f * 0.4f && VDistSq(l->m_end[1 - k], *b) < 0.4f * 0.4f) {
            *side = k == 0;
            return l;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10135950
c_BES_Ladder *COM_LADDER_Get(c_Vector3 *a, c_Vector3 *b, c_Vector3 *dir, int *side)
{
    s_sphere s;
    float t;
    if (!g_110a5088)
        return 0;
    unsigned long n = 32;
    s.m_pos = *a;
    s.m_r = 1.0f;
    if (!g_110a510c->Collide(&s, (unsigned long *)g_110a508c, &n))
        return 0;
    for (unsigned int i = 0; i < n; i++) {
        c_BES_Ladder *l = g_110a508c[i]->m_lad;
        if (dir && (float)fabs(l->m_end[0].z - a->z) < 0.2f && VDist2Sq(l->m_end[0], *a) < 0.2f * 0.2f
            && DotV(l->m_pl.m_n, *dir) > 0.6f && CALC_DistPointPlane(&l->m_wld[0], a, &l->m_pl.m_n) < 0.5f) {
            *side = 0;
            return l;
        }
        if ((float)fabs(l->m_wld[2].z - a->z) < 0.2f) {
            c_Vector3 d;
            d = *a - *b;
            if (CALC_InterLinePlane(b, &d, &l->m_pl, &t) && t >= 0.0f && t <= 1.0f
                && CALC_DistPointPlane(&l->m_wld[2], b, &l->m_pl.m_n) >= 0.0f) {
                c_Vector3 p = *b + d * t;
                c_Vector3 q = (l->m_wld[2] + l->m_wld[3]) * 0.5f;
                float x = p.x - q.x;
                float y = p.y - q.y;
                if ((float)sqrt(x * x + y * y) < 0.4f) {
                    *side = 1;
                    return l;
                }
            }
        }
    }
    return 0;
}

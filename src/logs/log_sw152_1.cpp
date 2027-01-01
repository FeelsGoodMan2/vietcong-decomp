// logs.dll: AI waypoints: hide-out search, path links.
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

extern c_COM_WP g_110a6508[];
extern int g_110a5138;
extern int g_110a15f0[];
extern short g_110a517c[];
extern int g_10184628;
extern int g_110c9c98;

short COM_WAY_GetNearestVisible(c_Vector3 *p, int any); // 0x101318d0
int COL_GetLineCollision(c_Vector3 *pos, c_Vector3 *dir, int vis, class c_PHS_do *skip, int low); // 0x10034fd0
void LOG_10132180(short id, int max); // 0x10132180

static inline void WAY_ClearDist()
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


struct s_wpCand {
    int m_i;
    int m_d;
};

static __forceinline c_Vector3 VSubHide(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline int WAY_NearAny(const c_Vector3 &pos, c_Vector3 *avoid, unsigned long nAvoid)
{
    for (unsigned long j = 0; j < nAvoid; j++)
        if (VDistSq(pos, avoid[j]) < 1.3f * 1.3f)
            return 1;
    return 0;
}

// FUNCTION: LOGS 0x10132250
int COM_WAY_SearchHideOut(c_Vector3 *p, c_Vector3 *enemy, unsigned long nEnemy, float maxDist, c_Vector3 *out, c_Vector3 *a6,
                          unsigned long a7, unsigned long nExcl, unsigned short *excl, unsigned long *outId, int any,
                          c_Vector3 *avoid, unsigned long nAvoid)
{
    short s = COM_WAY_GetNearestVisible(p, any);
    if (!s)
        return 0;
    WAY_ClearDist();
    g_110a15f0[s] = 0;
    g_110a517c[0] = s;
    g_10184628 = 1;
    LOG_10132180(s, (int)(maxDist * 10.0f));
    int i;
    for (i = 0; i < (int)nExcl; i++)
        g_110a15f0[excl[i]] = 0xfffffff;

    s_wpCand best[64];
    int n = 0;
    int k;
    int *dist = g_110a15f0;
    for (i = 0; i < g_110a5138; dist++, i++) {
        c_COM_WP *w = &g_110a6508[i];
        if (w->m_nod) {
            int d = *dist;
            if (d != 0xfffffff && (w->m_c & 2)) {
                int k;
                for (k = 0; k < n; k++)
                    if (best[k].m_d > d)
                        break;
                for (int j = n; j > k; j--)
                    best[j] = best[j - 1];
                best[k].m_i = i;
                best[k].m_d = d;
                n++;
                if (n == 64)
                    goto full;
            }
        }
    }
    if (!n)
        return 0;

full:
    for (k = 0; k < n; k++) {
        c_COM_WP *w = &g_110a6508[best[k].m_i];
        c_Vector3 &pos = w->GetPos();
        if (WAY_NearAny(pos, avoid, nAvoid))
            continue;
        c_Vector3 a = pos;
        a.z += 0.8f;
        unsigned long j = 0;
        while (1) {
            if (j >= nEnemy) {
                *out = pos;
                if (outId)
                    *outId = best[k].m_i;
                return 1;
            }
            c_Vector3 d = VSubHide(a, enemy[j]);
            if (!COL_GetLineCollision(&enemy[j], &d, 1, 0, 0))
                break;
            j++;
        }
    }
    return 0;
}

// STUB: LOGS 0x10132600 register allocation
void COM_WP_CalculatePaths(int a)
{
    int n = g_110a5138;
    short i;
    for (i = 0; i < (short)n; i++)
        g_110a6508[i].m_n = 0;
    for (i = 0; i < (short)n; i++) {
        c_COM_WP *w = &g_110a6508[i];
        c_Vector3 p = w->GetPos();
        for (short j = i + 1; j < (short)n; j++) {
            c_COM_WP *v = &g_110a6508[j];
            float d2 = VDistSq(p, v->GetPos());
            if (d2 < 900.0f) {
                short cnt = w->m_n;
                short k;
                for (k = 0; k < cnt; k++)
                    if (w->m_link[k] == j)
                        break;
                if (k == cnt) {
                    short len = (short)(int)((float)sqrt(d2) * 10.0f);
                    if (k == 6) {
                        float max = 0.0f;
                        short idx;
                        for (short m = 0; m < 6; m++) {
                            float l = (float)w->m_len[m];
                            if (max < l) {
                                max = l;
                                idx = m;
                            }
                        }
                        if (max > (float)len) {
                            g_110a6508[w->m_link[idx]].Remove(i);
                            v->Add(i, 10);
                            w->m_link[idx] = j;
                            w->m_len[idx] = len;
                        }
                    } else {
                        w->m_link[cnt] = j;
                        w->m_len[w->m_n] = len;
                        w->m_n++;
                    }
                }
            }
        }
    }
}

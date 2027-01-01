// logs.dll: viewer camera fit, portal face list and design collision.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
inline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
inline c_Vector3 operator*(const c_Vector3 &a, float f) { c_Vector3 r; r.x = a.x * f; r.y = a.y * f; r.z = a.z * f; return r; }

struct s_LMV_app {
    int _00[2];
    c_Vector3 m_pos;            // +0x08
    c_Vector3 m_dir;            // +0x14
    float m_dist;               // +0x20
};

extern s_LMV_app *g_10372930;

static __forceinline c_Vector3 LMV_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 LMV_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 LMV_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

static __forceinline float LMV_Len(float x, float y, float z)
{
    float l = (float)sqrt(x * x + y * y + z * z);
    return l;
}

static __forceinline void LMV_SetXY(c_Vector3 *v, float x, float y)
{
    v->x = x;
    v->y = y;
}

// FUNCTION: LOGS 0x10086bf0
void LOG_10086bf0(const c_Vector3 *pa, const c_Vector3 *pb)
{
    c_Vector3 a = *pa;
    c_Vector3 b = *pb;
    c_Vector3 *pos = &g_10372930->m_pos;
    LMV_SetXY(pos, (a.x + b.x) * 0.5f, a.y);
    pos->z = b.z;
    g_10372930->m_dir = LMV_Sub(LMV_Mul(LMV_Add(b, a), 0.5f), g_10372930->m_pos);
    g_10372930->m_pos = LMV_Sub(g_10372930->m_pos, LMV_Mul(g_10372930->m_dir, 0.5f));
    g_10372930->m_dir = LMV_Mul(g_10372930->m_dir, 1.5f);
    g_10372930->m_dist = LMV_Len(g_10372930->m_dir.x, g_10372930->m_dir.y, g_10372930->m_dir.z);
}

struct s_PFace {
    c_Vector3 m_v;              // +0x00
    int _0c[6];
    c_Vector3 m_n;              // +0x24
    int _30[7];
};

struct s_View {
    int _00[12];
    c_Vector3 m_pos;            // +0x30
};

struct s_PEntry {
    int m_0;
    int m_4;
    float m_x0, m_x1, m_y0, m_y1;
};

struct s_PList {
    int m_n;                    // +0x000
    s_PEntry m_e[100];          // +0x004
    float m_x0, m_x1, m_y0, m_y1; // +0x964
};

int LOG_100f7440(int a, int b); // 0x100f7440
int LOG_100f7f20(s_PFace *f, s_View *v, s_PEntry *e); // 0x100f7f20

// STUB: LOGS 0x100f8040 register allocation in the face loop
int LOG_100f8040(s_PFace *f, int n, s_View *view, s_PList *out)
{
    out->m_n = 0;
    for (int i = 0; i < n; i++) {
        s_PFace *p = &f[i];
        c_Vector3 v = p->m_v;
        c_Vector3 d(view->m_pos.x - v.x, view->m_pos.y - v.y, view->m_pos.z - v.z);
        if (p->m_n.z * d.z + p->m_n.x * d.x + p->m_n.y * d.y > 0.0f) {
            if (!LOG_100f7f20(p, view, &out->m_e[out->m_n])) {
                int k = out->m_n;
                if (!k) {
                    *(int *)&out->m_x0 = *(int *)&out->m_e[0].m_x0;
                    *(int *)&out->m_x1 = *(int *)&out->m_e[0].m_x1;
                    *(int *)&out->m_y0 = *(int *)&out->m_e[0].m_y0;
                    *(int *)&out->m_y1 = *(int *)&out->m_e[0].m_y1;
                } else {
                    s_PEntry *e = &out->m_e[k];
                    if (out->m_x0 > e->m_x0)
                        out->m_x0 = e->m_x0;
                    if (out->m_x1 < e->m_x1)
                        out->m_x1 = e->m_x1;
                    if (out->m_y0 > e->m_y0)
                        out->m_y0 = e->m_y0;
                    if (out->m_y1 < e->m_y1)
                        out->m_y1 = e->m_y1;
                }
                for (; k >= 1; k--) {
                    if (LOG_100f7440(out->m_e[k - 1].m_0, out->m_e[k].m_0) >= 0)
                        break;
                    s_PEntry t = out->m_e[k - 1];
                    out->m_e[k - 1] = out->m_e[k];
                    out->m_e[k] = t;
                }
                if (++out->m_n == 100)
                    break;
            }
        }
    }
    return 0;
}

struct s_SPOMesh {
    unsigned short m_n;         // +0x00
    unsigned short *m_idx;      // +0x04
};

struct s_SPO_design {
    s_SPOMesh *m_mesh;          // +0x00
    int _04;
    c_Vector3 *m_v;             // +0x08
    c_Vector3 m_c;              // +0x0c
    float m_r;                  // +0x18
};

void LOG_100f9f50(s_SPO_design *d); // 0x100f9f50
int LOG_100da690(c_Vector3 *tri, c_Vector3 *n, c_Vector3 *pos, float r, int c, int d); // 0x100da690

static inline c_Vector3 LOG_Cross(const c_Vector3 &a, const c_Vector3 &b)
{ c_Vector3 r; r.x = a.y * b.z - a.z * b.y; r.y = a.z * b.x - a.x * b.z; r.z = a.x * b.y - a.y * b.x; return r; }

static __forceinline c_Vector3 LOG_CrossV(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static __forceinline c_Vector3 LOG_SubV(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// FUNCTION: LOGS 0x100f9d90
int LOG_100f9d90(c_Vector3 *p, float r, s_SPO_design *d)
{
    LOG_100f9f50(d);
    float x = d->m_c.x - p->x;
    float y = d->m_c.y - p->y;
    float z = d->m_c.z - p->z;
    float rr = r + d->m_r;
    if (x * x + y * y + z * z > rr * rr)
        return 0;
    unsigned short i = 0;
    while (i < d->m_mesh->m_n) {
        c_Vector3 tri[3];
        tri[0] = d->m_v[d->m_mesh->m_idx[i++]];
        tri[1] = d->m_v[d->m_mesh->m_idx[i++]];
        tri[2] = d->m_v[d->m_mesh->m_idx[i++]];
        c_Vector3 e1 = LOG_SubV(tri[1], tri[0]);
        c_Vector3 e2 = LOG_SubV(tri[2], tri[0]);
        c_Vector3 n;
        n = LOG_CrossV(e2, e1);
        if (LOG_100da690(tri, &n, p, r, 0, 0))
            return 1;
    }
    return 0;
}

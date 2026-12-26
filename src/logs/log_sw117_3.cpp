// logs.dll: faces of the octree around a sphere, missile hits on collision spheres, visibility of a group of points.
#include <windows.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    c_Vector3 operator+(c_Vector3 b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
    float Length() const { return (float)sqrt(x * x + y * y + z * z); }
    float LengthSq() const { return x * x + y * y + z * z; }
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
    c_Vector3 Sub(c_Vector3 b); // 0x10010ec0
    c_Vector3 operator-() const; // 0x100298e0
    void Normalize(); // 0x10012990
    void Inc(c_Vector3 b); // 0x100298c0
    float Dot(c_Vector3 b); // 0x10029920
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_plane {
    c_Vector3 m_n;              // +0x00
    float m_d;                  // +0x0c
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    s_plane m_pl;               // +0x24
    int _34[3];
    unsigned short m_x0, m_x1;  // +0x40
    unsigned short m_y0, m_y1;  // +0x44
    unsigned short m_z0, m_z1;  // +0x48
};

int CALC_PointInsideFace(c_Vector3 *p, c_Vector3 *v, c_Vector3 *n); // 0x10028000
void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out); // 0x10028430
unsigned long CALC_InterLineSphere(c_Vector3 &o, c_Vector3 &d, s_sphere *s, float *t); // 0x10027aa0

inline c_Vector3 V_Mul(float k, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = k * a.x;
    r.y = k * a.y;
    r.z = k * a.z;
    return r;
}

// b by value
inline c_Vector3 V_Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline c_Vector3 V_CrossR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline float V_Dot(const c_Vector3 &a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float V_DotR(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

typedef unsigned long ulong;

struct s_OctNode;
struct c_COM_ColMat;

class c_COM_FaceOctTree {
public:
    s_OctNode *m_root;          // +0x00
    int _04;
    unsigned int m_n;           // +0x08
    int _0c[7];
    c_Vector3 m_cell;           // +0x28
    c_Vector3 m_min;            // +0x34
    c_Vector3 m_maxv;           // +0x40

    void GetSphere(c_Vector3 *pos, float r, c_cface **out, ulong *n);
    void SphereNode(s_OctNode *n); // 0x1003db30
};

class c_OctTree {
public:
    int Collide(c_Vector3 *a, c_Vector3 *b, ulong *out, ulong *n); // 0x1011eb80
};

struct s_colSph {
    s_sphere m_sph;             // +0x00
    int (*m_vis)[11];           // +0x10  chance to be stopped, by group
};

struct s_COM_COL_info_col {     // 0x20 bytes
    float m_t;                  // +0x00
    int _04;
    s_colSph *m_sph;            // +0x08
    int _0c[4];
    int m_through;              // +0x1c
};

extern c_OctTree *g_10338c90;
extern c_Vector3 g_10338c98;
extern ulong g_1034b588;
extern ulong g_1034b590;
extern c_cface **g_1035de78;
extern ulong g_1035de80;
extern ulong g_1035de84;
extern ulong g_1035de88;
extern ulong g_1035de8c;
extern int g_1035deac[];
extern float g_10367b10;

int CALC_InterLineGlobeOpt(c_Vector3 &o, c_Vector3 &d, float len, s_sphere *s, float *t); // 0x10027c00
int CALC_InterCFaceSphere(c_cface *f, s_sphere *s); // 0x10028710
int COL_GetLinesCollision(c_Vector3 *pos, c_Vector3 *dir, ulong cnt, float r, ulong *idx, int vis, int low); // 0x1003a3a0
float COL_ColMat_GetEnvVisibility(c_Vector3 *a, c_Vector3 *b, float limit); // 0x10040080

// FUNCTION: LOGS 0x1003a5d0
ulong COM_COL_IsVisible2(c_Vector3 *a, c_Vector3 *b, c_Vector3 *pts, ulong n, float *vis)
{
    c_Vector3 from[10], to[10];
    float max = 0.0f;
    ulong i;
    for (i = 1; i < n; i++) {
        float l = V_DistSq(pts[i], pts[0]);
        if (max < l)
            max = l;
    }
    max = (float)sqrt(max);
    c_Vector3 d = *b - *a;
    for (i = 0; i < n; i++) {
        from[i] = *a;
        to[i] = d + pts[i];
    }
    if (COL_GetLinesCollision(from, to, n, max, &i, 1, 0)
        || COL_ColMat_GetEnvVisibility(&from[i], &to[i], *vis) == 0.0f)
        return n;
    return i;
}

inline ulong I_SphLine(c_Vector3 *a, c_Vector3 *b, ulong *out, ulong n)
{
    if (!g_10338c90)
        return 0;
    g_10338c90->Collide(a, b, out, &n);
    return n;
}

// collision spheres hit by a missile, up to the first one that stops it
// FUNCTION: LOGS 0x1003af20
ulong COL_GetMissileSphCollisions(c_Vector3 *pos, c_Vector3 *dir, s_COM_COL_info_col *info, ulong max, float *t, ulong grp)
{
    s_colSph *list[32];
    ulong n = I_SphLine(pos, dir, (ulong *)list, 32);
    *t = 1.0f;
    if (!n)
        return 0;
    if (n > max)
        n = max;
    float len = dir->Length();
    c_Vector3 d;
    d = *dir * (1.0f / len);
    ulong i;
    for (i = 0; i < n; i++) {
        info[i].m_sph = list[i];
        if (CALC_InterLineGlobeOpt(*pos, d, len, &list[i]->m_sph, &info[i].m_t)) {
            int p = (*list[i]->m_vis)[grp * 11];
            switch (p) {
            default:
                info[i].m_through = rand() % 99 + 1 <= p;
                break;
            case 1:
                info[i].m_through = 0;  // falls through in the original
            case 100:
                info[i].m_through = 1;
                break;
            }
            if (!info[i].m_through && info[i].m_t < *t)
                *t = info[i].m_t;
        }
        else {
            info[i].m_t = 2.0f;
            info[i].m_through = 1;
        }
    }
    i = 0;
    while (i < n) {
        if (info[i].m_t > *t)
            info[i] = info[--n];
        else
            i++;
    }
    return n;
}

// FUNCTION: LOGS 0x1003c770
void c_COM_FaceOctTree::GetSphere(c_Vector3 *pos, float r, c_cface **out, ulong *n)
{
    if (!m_root) {
        *n = 0;
        return;
    }
    g_10338c98 = *pos;
    g_10367b10 = r;
    g_1035de78 = out;
    g_1034b588 = 0;
    g_1034b590 = *n;
    SphereNode(m_root);
    g_1035de80 = m_n;
    g_1035de84 = g_1034b588;
    int x0, x1, y0, y1, z0, z1;
    float f;
    s_sphere s;
    ulong cnt, i, k;
    f = pos->x - r;
    if (f < m_min.x)
        x0 = 0;
    else if (f > m_maxv.x)
        goto none;
    else
        x0 = (int)((f - m_min.x) / m_cell.x);
    f = r + pos->x;
    if (f > m_maxv.x)
        x1 = 0xfffe;
    else if (f < m_min.x)
        goto none;
    else
        x1 = (int)((f - m_min.x) / m_cell.x);
    f = pos->y - r;
    if (f < m_min.y)
        y0 = 0;
    else if (f > m_maxv.y)
        goto none;
    else
        y0 = (int)((f - m_min.y) / m_cell.y);
    f = r + pos->y;
    if (f > m_maxv.y)
        y1 = 0xfffe;
    else if (f < m_min.y)
        goto none;
    else
        y1 = (int)((f - m_min.y) / m_cell.y);
    f = pos->z - r;
    if (f < m_min.z)
        z0 = 0;
    else if (f > m_maxv.z)
        goto none;
    else
        z0 = (int)((f - m_min.z) / m_cell.z);
    f = r + pos->z;
    if (f > m_maxv.z)
        z1 = 0xfffe;
    else if (f < m_min.z)
    {
none:
        g_1035de88 = g_1035de8c = 0;
        *n = 0;
        return;
    }
    else
        z1 = (int)((f - m_min.z) / m_cell.z);
    x1++;
    y1++;
    z1++;
    s.m_pos = *pos;
    s.m_r = r;
    cnt = 0;
    for (i = 0; i < g_1034b588; i++) {
        c_cface *q = out[i];
        if (q->m_x0 <= (unsigned short)x1 && q->m_x1 >= (unsigned short)x0
            && q->m_y0 <= (unsigned short)y1 && q->m_y1 >= (unsigned short)y0
            && q->m_z0 <= (unsigned short)z1 && q->m_z1 >= (unsigned short)z0) {
            cnt++;
            g_1035deac[i] = CALC_InterCFaceSphere(q, &s);
        }
        else
            g_1035deac[i] = 0;
    }
    g_1035de88 = cnt;
    k = 0;
    for (i = 0; i < g_1034b588; i++) {
        if (g_1035deac[i])
            out[k++] = out[i];
    }
    g_1035de8c = k;
    *n = k;
}

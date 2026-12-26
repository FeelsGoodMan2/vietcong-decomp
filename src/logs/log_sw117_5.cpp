// logs.dll: movement of several connected spheres against faces and spheres, sliding along the planes they hit.
#include <windows.h>
#include <string.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    __forceinline c_Vector3() {}
    __forceinline c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    __forceinline c_Vector3 operator+(const c_Vector3 &b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    __forceinline c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
    __forceinline float Length() const { return (float)sqrt(x * x + y * y + z * z); }
    __forceinline float LengthSq() const { return x * x + y * y + z * z; }
    __forceinline void Normalize0() { float l = (float)sqrt(x * x + y * y + z * z); if (l > 0.0f) { l = 1.0f / l; x *= l; y *= l; z *= l; } }
    __forceinline c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    __forceinline void Scale(float k) { x *= k; y *= k; z *= k; }
    __forceinline void operator+=(c_Vector3 b) { x += b.x; y += b.y; z += b.z; }
};

typedef unsigned long ulong;

class c_PHS_do;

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
    int m_mat;                  // +0x34
    int _38;
    c_PHS_do *m_do;             // +0x3c  object of a dynamic face
    unsigned short m_x0, m_x1;  // +0x40
    unsigned short m_y0, m_y1;  // +0x44
    unsigned short m_z0, m_z1;  // +0x48
};

// contacts of one plane at the earliest time of impact
struct s_COL_hit {
    ulong m_sph;                // +0x00  sphere (COL_MovSpheresCollide only)
    s_plane m_pl;               // +0x04
    c_Vector3 m_pos;            // +0x14
    ulong m_nFace;              // +0x20
    ulong m_face[64];           // +0x24
    ulong m_nDyn;               // +0x124
    ulong m_dyn[16];            // +0x128
};

struct s_COL_past_info {
    ulong m_n;                  // +0x00
    c_cface *m_face[32];        // +0x04
    c_Vector3 m_pos[32];        // +0x84
    int m_dyn;                  // +0x204
};

float CALC_3D_AngleCos(c_Vector3 a, c_Vector3 b); // 0x100272e0
int CALC_InterLineSegmentSphereFirst(c_Vector3 &o, c_Vector3 &d, s_sphere *s, float *t); // 0x10027eb0
unsigned long CALC_InterLineSphere(c_Vector3 &o, c_Vector3 &d, s_sphere *s, float *t); // 0x10027aa0
void CALC_NearestPointPlane(c_Vector3 *p, s_plane *pl, c_Vector3 *out); // 0x100282e0
void CALC_NearestPointLine(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out); // 0x10028350
int CALC_InterSphereMovCface(c_Vector3 *a, c_Vector3 *b, float r, c_cface *f, float *t, c_Vector3 *v, int *k); // 0x10028d30
void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

__forceinline c_Vector3 V_Mul(float k, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = k * a.x;
    r.y = k * a.y;
    r.z = k * a.z;
    return r;
}

// b by value
__forceinline c_Vector3 V_Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

__forceinline c_Vector3 V_CrossR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

__forceinline float V_Dot(const c_Vector3 &a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

__forceinline float V_DotR(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

__forceinline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

#define FLT_BIG 3.40282347e+38f

__forceinline int V_Near(const c_Vector3 &a, c_Vector3 b, float eps)
{
    return (float)fabs(a.x - b.x) < eps && (float)fabs(a.y - b.y) < eps && (float)fabs(a.z - b.z) < eps;
}

__forceinline int I_SamePlane(const s_plane &a, const s_plane &b)
{
    return V_Near(a.m_n, b.m_n, 0.01f) && (float)fabs(a.m_d - b.m_d) < 0.01f;
}

// both by value
__forceinline int V_NearV(c_Vector3 a, c_Vector3 b, float eps)
{
    return (float)fabs(a.x - b.x) < eps && (float)fabs(a.y - b.y) < eps && (float)fabs(a.z - b.z) < eps;
}

__forceinline int I_SamePlaneV(const s_plane &a, const s_plane &b)
{
    return V_NearV(a.m_n, b.m_n, 0.01f) && (float)fabs(a.m_d - b.m_d) < 0.01f;
}

__forceinline float V_DotV(c_Vector3 a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

__forceinline c_Vector3 V_CrossV(c_Vector3 a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

__forceinline c_Vector3 V_Neg(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}

struct s_COL_multi {
    ulong m_n;                  // +0x00
    s_sphere m_sph[5];          // +0x04
    c_Vector3 m_dir;            // +0x54
    c_Vector3 m_pos;            // +0x60  result
    c_Vector3 m_speed;          // +0x6c  result: distance made
    ulong m_nFace;              // +0x78
    c_cface **m_face;           // +0x7c
    ulong m_first[5];           // +0x80  faces of each sphere
    ulong m_end[5];             // +0x94
    ulong m_nDyn;               // +0xa8
    s_sphere **m_dyn;           // +0xac
    c_PHS_do **m_dynObj;        // +0xb0
    float m_dt;                 // +0xb4
    float m_t;                  // +0xb8
};

extern c_Vector3 g_103324b8[2048]; // contact point of each face

void PHS_Object_AddMomentum(c_PHS_do *p, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float d, float e); // 0x100a3840

// the direction does not lead into any other plane
__forceinline int I_Free1(const c_Vector3 &nd, s_COL_hit *hit, ulong n, ulong i, s_COL_hit *h)
{
    for (ulong j = 0; j < n; j++) {
        if (j != i) {
            if (I_SamePlaneV(hit[j].m_pl, h->m_pl))
                return 0;
            if (CALC_3D_AngleCos(nd, hit[j].m_pl.m_n) < 0.0f)
                return 0;
        }
    }
    return 1;
}

__forceinline int I_Free2(const c_Vector3 &nd, s_COL_hit *hit, ulong n, ulong i, ulong k)
{
    for (ulong j = 0; j < n; j++) {
        if (j != i && j != k && CALC_3D_AngleCos(nd, hit[j].m_pl.m_n) < 0.0f)
            return 0;
    }
    return 1;
}

// STUB: LOGS 0x10036910 stack slots, frame size
void LOG_10036910(s_COL_multi *info, s_COL_past_info *past)
{
    char faceDone[2000];
    s_COL_hit hit[100];
    char dynDone[2000];
    s_COL_hit prev[100];
    ulong n, nPrev, i, j, k;
    float t, min;
    float tt[2];
    int inside;
    c_Vector3 dir, pos, v, q, nd, to, edge;
    s_plane pl;

    memset(&info->m_speed, 0, sizeof(info->m_speed));
    dir = info->m_dir;
    nPrev = 0;
    if (info->m_nFace > 2000) {
        COM_message("COL_MovSpheresCollide failed 001");
        info->m_nFace = 2000;
    }
    if (info->m_nDyn > 2000) {
        COM_message("COL_MovSpheresCollide failed 021");
        info->m_nDyn = 2000;
    }
    memset(faceDone, 0, info->m_nFace);
    memset(dynDone, 0, info->m_nDyn);
    if (past)
        past->m_dyn = 0;
    do {
        n = 0;
        min = FLT_BIG;
        for (i = 0; i < info->m_n; i++) {
            for (j = info->m_first[i]; j < info->m_end[i]; j++) {
                if (faceDone[j])
                    continue;
                c_cface *f = info->m_face[j];
                c_Vector3 *p = &info->m_sph[i].m_pos;
                if (!CALC_InterSphereMovCface(p, &info->m_dir, info->m_sph[i].m_r, f, &t, &v, &inside))
                    continue;
                pos = V_Mul(t, info->m_dir) + *p;
                if (inside)
                    pl = f->m_pl;
                else {
                    c_Vector3 d;
                    d = pos - v;
                    d.Scale(1.0f / d.Length());
                    pl.m_n = d;
                    pl.m_d = V_DotR(v, d);
                }
                if (CALC_3D_AngleCos(info->m_dir, V_Neg(pl.m_n)) < 0.0f)
                    continue;
                if (inside) {
                    CALC_NearestPointPlane(&pos, &pl, &q);
                    pos = q;
                }
                else
                    pos = v;
                if (t < 0.0f)
                    t = 0.0f;
                if (fabs(t - min) < 0.001) {
                    for (k = 0; k < n; k++) {
                        if (hit[k].m_sph == i && I_SamePlane(pl, hit[k].m_pl))
                            break;
                    }
                    if (k == n) {
                        hit[n].m_sph = i;
                        hit[n].m_pl = pl;
                        hit[n].m_pos = pos;
                        hit[n].m_nDyn = 0;
                        hit[n].m_nFace = 1;
                        hit[n].m_face[0] = j;
                        n++;
                    }
                    else {
                        hit[k].m_face[hit[k].m_nFace] = j;
                        hit[k].m_nFace++;
                    }
                }
                else if (t < min) {
                    min = t;
                    n = 1;
                    hit[0].m_sph = i;
                    hit[0].m_pl = pl;
                    hit[0].m_pos = pos;
                    hit[0].m_nDyn = 0;
                    hit[0].m_nFace = 1;
                    hit[0].m_face[0] = j;
                }
            }
        }
        for (i = 0; i < info->m_n; i++) {
            for (j = 0; j < info->m_nDyn; j++) {
                if (dynDone[j] || !info->m_dyn[j])
                    continue;
                s_sphere s;
                s.m_pos = info->m_dyn[j]->m_pos;
                s.m_r = info->m_dyn[j]->m_r + info->m_sph[i].m_r;
                c_Vector3 *p = &info->m_sph[i].m_pos;
                if (!(V_Dot(info->m_dyn[j]->m_pos - *p, info->m_dir) > 0.0f))
                    continue;
                switch (CALC_InterLineSphere(*p, info->m_dir, &s, tt)) {
                case 2:
                    if (tt[0] >= 1.0f) {
                        if (tt[1] < 0.0f || tt[1] >= 1.0f)
                            t = FLT_BIG;
                        else
                            t = tt[1];
                    }
                    else if (tt[1] < 1.0f) {
                        if (tt[0] < tt[1])
                            t = tt[0];
                        else
                            t = tt[1];
                    }
                    else
                        t = tt[0];
                    break;
                case 1:
                    if (tt[0] < 1.0f)
                        t = tt[0];
                    else
                        t = FLT_BIG;
                    break;
                case 0:
                    t = FLT_BIG;
                    break;
                }
                if (t == FLT_BIG)
                    continue;
                pos = V_Mul(t, info->m_dir) + *p;
                c_Vector3 d;
                d = s.m_pos - pos;
                d.Normalize0();
                v = V_Mul(info->m_sph[i].m_r, d) + pos;
                pl.m_n = pos - v;
                pl.m_n.Normalize0();
                pl.m_d = V_DotR(v, pl.m_n);
                if (t < 0.0f)
                    t = 0.0f;
                if ((float)fabs(t - min) < 0.001f) {
                    for (k = 0; k < n; k++) {
                        if (hit[k].m_sph == i && I_SamePlane(pl, hit[k].m_pl))
                            break;
                    }
                    if (k == n) {
                        hit[n].m_sph = i;
                        hit[n].m_pl = pl;
                        hit[n].m_pos = pos;
                        hit[n].m_nDyn = 1;
                        hit[n].m_nFace = 0;
                        hit[n].m_dyn[0] = j;
                        n++;
                    }
                    else {
                        hit[k].m_dyn[hit[k].m_nDyn] = j;
                        hit[k].m_nDyn++;
                    }
                }
                else if (t < min) {
                    min = t;
                    n = 1;
                    hit[0].m_sph = i;
                    hit[0].m_pl = pl;
                    hit[0].m_pos = pos;
                    hit[0].m_nDyn = 1;
                    hit[0].m_nFace = 0;
                    hit[0].m_dyn[0] = j;
                }
            }
        }
        for (i = 0; i < n; i++) {
            for (j = 0; j < hit[i].m_nFace; j++) {
                k = hit[i].m_face[j];
                if (k >= 2000) {
                    COM_message("COL_MovSpheresCollide: COM_COL_MOVESPHERES_FACES_MAX reached [ %d ], all faces: %d", k, info->m_nFace);
                    return;
                }
                faceDone[k] = 1;
                if (k >= 2048) {
                    COM_message("COL_MovSpheresCollide: COL_PROMOVSPHCOL_POS_MAX reached [ %d], all faces: %d", k, info->m_nFace);
                    return;
                }
                g_103324b8[k] = hit[i].m_pos;
            }
            ulong c = hit[i].m_nDyn;
            for (j = 0; j < c; j++) {
                dynDone[hit[i].m_dyn[j]] = 1;
                if (past)
                    past->m_dyn = 1;
            }
            // push the objects
            for (j = 0; j < hit[i].m_nFace; j++) {
                c_cface **f = &info->m_face[hit[i].m_face[j]];
                if ((*f)->m_mat == 1) {
                    c_Vector3 d;
                    d = info->m_dir;
                    d.Normalize0();
                    PHS_Object_AddMomentum((*f)->m_do, &hit[i].m_pos, &hit[i].m_pl.m_n, &d, 80.0f, info->m_dir.Length() / info->m_dt);
                }
            }
            for (j = 0; j < hit[i].m_nDyn; j++) {
                c_PHS_do **o = &info->m_dynObj[hit[i].m_dyn[j]];
                if (*o) {
                    c_Vector3 d;
                    d = info->m_dir;
                    d.Normalize0();
                    PHS_Object_AddMomentum(*o, &hit[i].m_pos, &hit[i].m_pl.m_n, &d, 80.0f, info->m_dir.Length() / info->m_dt);
                }
            }
        }
        // planes the spheres are sliding along already
        if (n > 0) {
            for (i = 0; i < nPrev; i++) {
                for (j = 0; j < n; j++) {
                    if (prev[i].m_sph == hit[j].m_sph && I_SamePlaneV(prev[i].m_pl, hit[j].m_pl))
                        break;
                }
                if (j == n) {
                    hit[n] = prev[i];
                    n++;
                }
            }
        }
        if (min < 1.0f) {
            dir.Scale(1.0f - min);
            for (j = 0; j < info->m_n; j++)
                info->m_sph[j].m_pos += V_Mul(min, info->m_dir);
            info->m_speed += V_Mul(min, info->m_dir);
            // one plane is enough
            for (i = 0; i < n; i++) {
                s_COL_hit *h = &hit[i];
                pl.m_n = h->m_pl.m_n;
                c_Vector3 *p = &info->m_sph[hit[i].m_sph].m_pos;
                pl.m_d = V_DotV(hit[i].m_pl.m_n, *p);
                to = dir + *p;
                CALC_NearestPointPlane(&to, &pl, &q);
                nd = q - info->m_sph[hit[i].m_sph].m_pos;
                if (I_Free1(nd, hit, n, i, h)) {
                    info->m_dir = nd;
                    nPrev = 1;
                    prev[0] = *h;
                    goto next;
                }
            }
            // along the edge of two planes
            for (i = 0; i < n - 1; i++) {
                for (k = i + 1; k < n; k++) {
                    if (hit[k].m_sph == hit[i].m_sph) {
                        edge = V_CrossV(hit[i].m_pl.m_n, hit[k].m_pl.m_n);
                        to = dir + info->m_sph[hit[i].m_sph].m_pos;
                        CALC_NearestPointLine(&to, &info->m_sph[hit[i].m_sph].m_pos, &edge, &q);
                        nd = q - info->m_sph[hit[i].m_sph].m_pos;
                    }
                    else {
                        if (V_NearV(hit[i].m_pl.m_n, hit[k].m_pl.m_n, 0.00001f))
                            continue;
                        edge = V_CrossV(hit[i].m_pl.m_n, hit[k].m_pl.m_n);
                        to = dir + info->m_sph[hit[i].m_sph].m_pos;
                        CALC_NearestPointLine(&to, &info->m_sph[hit[i].m_sph].m_pos, &edge, &q);
                        nd = q - info->m_sph[hit[i].m_sph].m_pos;
                    }
                    if (I_Free2(nd, hit, n, i, k)) {
                        info->m_dir = nd;
                        prev[0] = hit[i];
                        nPrev = 2;
                        prev[1] = hit[k];
                        goto next;
                    }
                }
            }
            break;
        }
        for (j = 0; j < info->m_n; j++)
            info->m_sph[j].m_pos += info->m_dir;
        info->m_speed += info->m_dir;
next:
        ;
    } while (min < 1.0f);

    info->m_pos = info->m_sph[0].m_pos;
    if (past) {
        past->m_n = 0;
        for (i = 0; i < info->m_nFace; i++) {
            if (faceDone[i]) {
                past->m_face[past->m_n] = info->m_face[i];
                if (i < 2048)
                    past->m_pos[past->m_n] = g_103324b8[i];
                past->m_n++;
                if (past->m_n == 32) {
                    LG(10, "COL_PAST_INFO_COLS limit used");
                    break;
                }
            }
        }
    }
}

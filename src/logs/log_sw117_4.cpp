// logs.dll: movement of a single sphere against faces and spheres, sliding along the planes it hits.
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

__forceinline c_Vector3 V_CrossV(c_Vector3 a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

struct s_COL_single {
    s_sphere m_sph;             // +0x00
    c_Vector3 m_dir;            // +0x10
    ulong m_nFace;              // +0x1c
    c_cface **m_face;           // +0x20
    ulong m_nDyn;               // +0x24
    s_sphere **m_dyn;           // +0x28
    int _2c;
    float m_t;                  // +0x30
    c_Vector3 m_pos;            // +0x34  result
    c_Vector3 m_speed;          // +0x40  result: distance made
};

void COM_EXCP_SetProc(unsigned long i, unsigned long v); // 0x1013c280

// the direction does not lead into any other plane
__forceinline int I_Free1(const c_Vector3 &nd, s_COL_hit *hit, ulong n, ulong i)
{
    for (ulong j = 0; j < n; j++) {
        if (j != i && CALC_3D_AngleCos(nd, hit[j].m_pl.m_n) < 0.0f)
            return 0;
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

// STUB: LOGS 0x10035450 stack slots, frame size
void LOG_10035450(s_COL_single *info, s_COL_past_info *past)
{
    char faceDone[2000];
    s_COL_hit hit[100];
    char dynDone[2000];
    s_COL_hit prev[100];
    ulong n, nPrev, i, j, k;
    float t, min;
    int inside;
    c_Vector3 dir, pos, v, q, nd, to;
    s_plane pl;

    memset(&info->m_speed, 0, sizeof(info->m_speed));
    dir = info->m_dir;
    nPrev = 0;
    if (info->m_nFace > 2000) {
        COM_message("COL_MovSphereCollide failed 001");
        info->m_nFace = 2000;
    }
    if (info->m_nDyn > 2000) {
        COM_message("COL_MovSphereCollide failed 021");
        info->m_nDyn = 2000;
    }
    COM_EXCP_SetProc(0, 491930);
    memset(faceDone, 0, info->m_nFace);
    memset(dynDone, 0, info->m_nDyn);
    if (past)
        past->m_dyn = 0;
    do {
        COM_EXCP_SetProc(0, 491931);
        n = 0;
        min = FLT_BIG;
        for (i = 0; i < info->m_nFace; i++) {
            if (!faceDone[i]) {
                c_cface *f = info->m_face[i];
                COM_EXCP_SetProc(0, 491932);
                if (CALC_InterSphereMovCface(&info->m_sph.m_pos, &info->m_dir, info->m_sph.m_r, f, &t, &v, &inside)) {
                    pos = V_Mul(t, info->m_dir) + info->m_sph.m_pos;
                    if (inside)
                        pl = f->m_pl;
                    else {
                        pl.m_n = pos - v;
                        pl.m_n.Normalize0();
                        pl.m_d = V_DotR(v, pl.m_n);
                    }
                    COM_EXCP_SetProc(0, 491933);
                    if (CALC_3D_AngleCos(info->m_dir, pl.m_n) < 0.0f) {
                        if (inside) {
                            CALC_NearestPointPlane(&pos, &pl, &q);
                            pos = q;
                        }
                        else
                            pos = v;
                        if (t < 0.0f)
                            t = 0.0f;
                        if (fabs(t - min) < 0.001) {
                            COM_EXCP_SetProc(0, 491934);
                            for (j = 0; j < n; j++) {
                                if (I_SamePlane(pl, hit[j].m_pl))
                                    break;
                            }
                            if (j == n) {
                                COM_EXCP_SetProc(0, 491935);
                                hit[n].m_pl = pl;
                                hit[n].m_pos = pos;
                                hit[n].m_nDyn = 0;
                                hit[n].m_nFace = 1;
                                hit[n].m_face[0] = i;
                                n++;
                            }
                            else {
                                COM_EXCP_SetProc(0, 491936);
                                hit[j].m_face[hit[j].m_nFace] = i;
                                hit[j].m_nFace++;
                            }
                        }
                        else if (t < min) {
                            COM_EXCP_SetProc(0, 491937);
                            min = t;
                            n = 1;
                            hit[0].m_pl = pl;
                            hit[0].m_pos = pos;
                            hit[0].m_nDyn = 0;
                            hit[0].m_nFace = 1;
                            hit[0].m_face[0] = i;
                        }
                    }
                }
            }
            COM_EXCP_SetProc(0, 491938);
        }
        for (i = 0; i < info->m_nDyn; i++) {
            if (!dynDone[i]) {
                COM_EXCP_SetProc(0, 491940);
                s_sphere s;
                s.m_pos = info->m_dyn[i]->m_pos;
                s.m_r = info->m_dyn[i]->m_r + info->m_sph.m_r;
                if (CALC_InterLineSegmentSphereFirst(info->m_sph.m_pos, info->m_dir, &s, &t)) {
                    pos = V_Mul(t, info->m_dir) + info->m_sph.m_pos;
                    c_Vector3 d;
                    d = s.m_pos - pos;
                    d.Normalize0();
                    v = V_Mul(info->m_sph.m_r, d) + pos;
                    pl.m_n = pos - v;
                    pl.m_n.Normalize0();
                    pl.m_d = V_DotR(v, pl.m_n);
                    if (t < 0.0f)
                        t = 0.0f;
                    COM_EXCP_SetProc(0, 491941);
                    if (fabs(t - min) < 0.001) {
                        for (j = 0; j < n; j++) {
                            if (I_SamePlane(pl, hit[j].m_pl))
                                break;
                        }
                        if (j == n) {
                            COM_EXCP_SetProc(0, 491942);
                            hit[n].m_pl = pl;
                            hit[n].m_pos = pos;
                            hit[n].m_nDyn = 1;
                            hit[n].m_nFace = 0;
                            hit[n].m_dyn[0] = i;
                            n++;
                        }
                        else {
                            COM_EXCP_SetProc(0, 491943);
                            hit[j].m_dyn[hit[j].m_nDyn] = i;
                            hit[j].m_nDyn++;
                        }
                    }
                    else if (t < min) {
                        COM_EXCP_SetProc(0, 491944);
                        min = t;
                        n = 1;
                        hit[0].m_pl = pl;
                        hit[0].m_pos = pos;
                        hit[0].m_nDyn = 1;
                        hit[0].m_nFace = 0;
                        hit[0].m_dyn[0] = i;
                    }
                }
                COM_EXCP_SetProc(0, 491945);
            }
        }
        COM_EXCP_SetProc(0, 491946);
        COM_EXCP_SetProc(1, n);
        for (i = 0; i < n; i++) {
            COM_EXCP_SetProc(0, 4919000 + i);
            ulong c = hit[i].m_nFace;
            COM_EXCP_SetProc(2, c);
            COM_EXCP_SetProc(3, hit[i].m_nDyn);
            COM_EXCP_SetProc(0, 4919100 + i);
            for (j = 0; j < c; j++)
                faceDone[hit[i].m_face[j]] = 1;
            COM_EXCP_SetProc(0, 4919200 + i);
            c = hit[i].m_nDyn;
            for (j = 0; j < c; j++) {
                dynDone[hit[i].m_dyn[j]] = 1;
                if (past)
                    past->m_dyn = 1;
            }
            COM_EXCP_SetProc(0, 4919300 + i);
        }
        COM_EXCP_SetProc(0, 491947);
        // planes the sphere is sliding along already
        if (n > 0) {
            for (i = 0; i < nPrev; i++) {
                for (j = 0; j < n; j++) {
                    if (I_SamePlaneV(prev[i].m_pl, hit[j].m_pl))
                        break;
                }
                if (j == n) {
                    COM_EXCP_SetProc(0, 491948);
                    hit[n] = prev[i];
                    n++;
                    COM_EXCP_SetProc(0, 491949);
                }
            }
        }
        COM_EXCP_SetProc(0, 491950);
        if (min < 1.0f) {
            dir.Scale(1.0f - min);
            info->m_sph.m_pos += V_Mul(min, info->m_dir);
            info->m_speed += V_Mul(min, info->m_dir);
            // one plane is enough
            for (i = 0; i < n; i++) {
                s_COL_hit *h = &hit[i];
                pl.m_n = h->m_pl.m_n;
                pl.m_d = V_Dot(pl.m_n, info->m_sph.m_pos);
                to = dir + info->m_sph.m_pos;
                CALC_NearestPointPlane(&to, &pl, &q);
                nd = q - info->m_sph.m_pos;
                if (I_Free1(nd, hit, n, i)) {
                    info->m_dir = nd;
                    nPrev = 1;
                    prev[0] = *h;
                    goto next;
                }
            }
            // along the edge of two planes
            for (i = 0; i < n - 1; i++) {
                for (k = i + 1; k < n; k++) {
                    c_Vector3 edge;
                    edge = V_CrossV(hit[i].m_pl.m_n, hit[k].m_pl.m_n);
                    to = dir + info->m_sph.m_pos;
                    CALC_NearestPointLine(&to, &info->m_sph.m_pos, &edge, &q);
                    nd = q - info->m_sph.m_pos;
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
        info->m_sph.m_pos += info->m_dir;
        info->m_speed += info->m_dir;
next:
        COM_EXCP_SetProc(0, 491952);
    } while (min < 1.0f);

    COM_EXCP_SetProc(0, 491953);
    info->m_pos = info->m_sph.m_pos;
    if (past) {
        COM_EXCP_SetProc(0, 491954);
        past->m_n = 0;
        for (i = 0; i < info->m_nFace; i++) {
            if (faceDone[i]) {
                COM_EXCP_SetProc(0, 491955);
                past->m_face[past->m_n] = info->m_face[i];
                past->m_n++;
                COM_EXCP_SetProc(0, 491956);
                if (past->m_n == 32) {
                    LG(10, "COL_PAST_INFO_COLS limit used");
                    break;
                }
            }
        }
    }
    COM_EXCP_SetProc(0, 491957);
}

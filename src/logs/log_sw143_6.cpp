// logs.dll: light at a set of vertices (vertex lighting on the CPU).
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

class c_Matrix {
public:
    float m[16];
};

struct s_lig_color {
    float r, g, b;
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
};

class c_POS {
public:
    int _00[23];
    s_POS_move *m_move;         // +0x5c
};

struct s_lig_light {
    s_lig_color m_color;        // +0x00
    float m_radius;             // +0x0c
    float m_cosTheta;           // +0x10
    float m_cosPhi;             // +0x14
    float m_constF;             // +0x18
    float m_linearF;            // +0x1c
    unsigned long m_flags;      // +0x20
    c_POS *m_pos;               // +0x24
    int _28[3];
    c_Vector3 m_dir;            // +0x34
};

class c_LIG {
public:
    s_lig_light *m_light[255];  // +0x00
};

struct s_lig_scene_lighting {
    s_lig_color m_ambient;      // +0x00
    c_Vector3 m_dir;            // +0x0c
    s_lig_color m_color;        // +0x18
};

struct s_lig_compute_info {
    unsigned int m_flags;       // +0x00 1: per vertex, 2: no sun, 4: lights in object space
    unsigned char m_alpha;      // +0x04
    c_Vector3 *m_08;            // +0x08
    s_lig_scene_lighting *m_0c; // +0x0c
    float m_10;                 // +0x10 strength of the sun
    float *m_mult;              // +0x14 one factor per light
    unsigned char *m_light;     // +0x18 light numbers
    unsigned int m_nLight;      // +0x1c
    c_Vector3 *m_pos;           // +0x20
    int m_posStride;            // +0x24
    c_Vector3 *m_nrm;           // +0x28
    int m_nrmStride;            // +0x2c
    unsigned char *m_out;       // +0x30
    int m_outStride;            // +0x34
    unsigned int m_n;           // +0x38
    c_Matrix *m_world;          // +0x3c
    c_Matrix *m_40;             // +0x40
};

// a light in object space
struct s_LigLocal {
    unsigned long m_flags;      // +0x00
    float m_constF;             // +0x04
    float m_linearF;            // +0x08
    float m_cosPhi;             // +0x0c
    float m_cosTheta;           // +0x10
    float m_radius;             // +0x14
    float m_radius2;            // +0x18
    float m_1c;                 // +0x1c
    float m_r, m_g, m_b;        // +0x20
    c_Vector3 m_lpos;           // +0x2c
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_tip;            // +0x44
    c_Vector3 m_ldir;           // +0x50
    s_lig_color m_color;        // +0x5c
};

extern HANDLE g_110cb9f0;
extern class c_LIG g_10fa6300;
extern float g_103728c4[15];

void LOG_1006d0c0(const float *m, float *sx, float *sy, float *sz); // 0x1006d0c0
void LOG_1008e730(float *a, float *b, float *r); // 0x1008e730
void LOG_100a3180(c_Matrix *m, int *idx, float *d); // 0x100a3180
void LOG_100250a0(c_Matrix *m, int *idx, float *b); // 0x100250a0
void LIG_ComputeLighting(s_lig_compute_info *info);

static __forceinline float Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static __forceinline float NegDot(const c_Vector3 &a, const c_Vector3 &b) { return -(a.x * b.x) - a.y * b.y - a.z * b.z; }

static __forceinline c_Vector3 Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 Trans(const c_Vector3 &v, const float *m)
{
    c_Vector3 r;
    float w = 1.0f / (m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15]);
    r.x = (m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12]) * w;
    r.y = (m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13]) * w;
    r.z = (m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]) * w;
    return r;
}

// v through the inverse of a rotation and translation matrix
static __forceinline c_Vector3 TransInv(const c_Vector3 &v, const float *m)
{
    c_Vector3 r;
    float w = 1.0f;
    float tx = -(m[14] * m[2] + m[13] * m[1] + m[12] * m[0]);
    float ty = -(m[14] * m[6] + m[13] * m[5] + m[12] * m[4]);
    float tz = -(m[13] * m[9] + m[12] * m[8] + m[14] * m[10]);
    r.x = (m[2] * v.z + m[1] * v.y + m[0] * v.x + tx) * w;
    r.y = (m[4] * v.x + m[6] * v.z + m[5] * v.y + ty) * w;
    r.z = (m[8] * v.x + m[10] * v.z + m[9] * v.y + tz) * w;
    return r;
}

static __forceinline void Scale(c_Vector3 *v, float f)
{
    v->x *= f;
    v->y *= f;
    v->z *= f;
}

// the original keeps ebp as frame pointer here
#pragma optimize("y", off)
// STUB: LOGS 0x1006d660 x87 stack use, registers
void LIG_ComputeLighting(s_lig_compute_info *info)
{
    unsigned int i, j;
    float r, g, b;
    if (!info->m_mult) {
        info->m_mult = g_103728c4;
        for (i = 0; i < 15; i++)
            g_103728c4[i] = 1.0f;
    }
    if (info->m_flags & 4) {
        unsigned char *out = info->m_out;
        c_Matrix m = *info->m_40;
        unsigned char alpha = info->m_alpha;
        c_Vector3 *pos = info->m_pos;
        c_Vector3 *nrm = info->m_nrm;
        c_Vector3 sun = TransInv(info->m_0c->m_dir, m.m);
        s_LigLocal *lights;
        if (info->m_nLight) {
            lights = (s_LigLocal *)HeapAlloc(g_110cb9f0, 0, info->m_nLight * sizeof(s_LigLocal));
            for (j = 0; j < info->m_nLight; j++) {
                s_LigLocal *l = &lights[j];
                s_lig_light *s = g_10fa6300.m_light[info->m_light[j]];
                l->m_constF = s->m_constF;
                l->m_linearF = s->m_linearF;
                l->m_cosPhi = s->m_cosPhi;
                l->m_cosTheta = s->m_cosTheta;
                l->m_radius = s->m_radius;
                l->m_color = s->m_color;
                l->m_r = s->m_color.r;
                l->m_g = s->m_color.r;
                l->m_b = s->m_color.r;
                l->m_pos = s->m_pos->m_move->m_pos;
                l->m_tip = Add(s->m_dir, l->m_pos);
                l->m_flags = s->m_flags;
                if (!(l->m_flags & 1)) {
                    l->m_radius2 = l->m_radius * l->m_radius;
                    l->m_1c = 1.0f / l->m_radius;
                }
            }
        } else
            lights = 0;
        // the inverse of the world matrix
        c_Matrix t = *info->m_world;
        int idx[4];
        float d;
        LOG_100a3180(&t, idx, &d);
        for (int c = 0; c < 4; c++) {
            float col[4];
            col[0] = 0;
            col[1] = 0;
            col[2] = 0;
            col[3] = 0;
            col[c] = 1.0f;
            LOG_100250a0(&t, idx, col);
            for (int k = 0; k < 4; k++)
                m.m[k * 4 + c] = col[k];
        }
        for (i = 0; i < info->m_n; i++) {
            s_lig_scene_lighting *sl = info->m_0c;
            r = sl->m_ambient.r;
            g = sl->m_ambient.g;
            b = sl->m_ambient.b;
            if (!(info->m_flags & 2)) {
                float k = NegDot(sun, *nrm);
                if (k > 0.0f) {
                    k *= info->m_10;
                    r += k * sl->m_color.r;
                    g += k * sl->m_color.g;
                    b += k * sl->m_color.b;
                }
            }
            s_LigLocal *l = lights; // the original does not advance it: the first light counts for all
            for (j = 0; j < info->m_nLight; j++) {
                c_Vector3 p = Trans(l->m_pos, m.m);
                c_Vector3 q = Trans(l->m_tip, m.m);
                l->m_ldir = Sub(q, p);
                l->m_lpos = p;
                c_Vector3 v = Sub(*pos, l->m_lpos);
                float len2 = v.z * v.z + v.y * v.y + v.x * v.x;
                float f;
                if (l->m_flags & 1) {
                    float len = (float)sqrt(len2);
                    Scale(&v, 1.0f / len);
                    float k = NegDot(v, *nrm);
                    if (!(k > 0.0f))
                        continue;
                    float a = v.z * l->m_ldir.z + v.y * l->m_ldir.y + v.x * l->m_ldir.x;
                    if (l->m_radius / a < len)
                        continue;
                    if (a > l->m_cosTheta)
                        f = 1.0f / (len * l->m_linearF + l->m_constF) * k * info->m_mult[j];
                    else if (a > l->m_cosPhi)
                        f = 1.0f / (len * l->m_linearF + l->m_constF)
                            * (1.0f - (l->m_cosTheta - a) / (l->m_cosTheta - l->m_cosPhi)) * k * info->m_mult[j];
                    else
                        continue;
                } else {
                    if (len2 > l->m_radius2)
                        continue;
                    float len = (float)sqrt(len2);
                    Scale(&v, 1.0f / len);
                    float k = NegDot(v, *nrm);
                    if (!(k > 0.0f))
                        continue;
                    f = 1.0f / (len * l->m_linearF + l->m_constF) * k * info->m_mult[j];
                }
                r += f * l->m_r;
                g += f * l->m_g;
                b += f * l->m_b;
            }
            if (r > 1.0f)
                r = 1.0f;
            if (g > 1.0f)
                g = 1.0f;
            if (b > 1.0f)
                b = 1.0f;
            out[0] = (unsigned char)(b * 255.0f);
            out[1] = (unsigned char)(g * 255.0f);
            out[2] = (unsigned char)(r * 255.0f);
            out[3] = alpha;
            out += info->m_outStride;
            pos = (c_Vector3 *)((char *)pos + info->m_posStride);
            nrm = (c_Vector3 *)((char *)nrm + info->m_nrmStride);
        }
        if (lights)
            HeapFree(g_110cb9f0, 0, lights);
        return;
    }
    // everything in world space
    float sx, sy, sz;
    c_Matrix m, sc;
    LOG_1006d0c0(info->m_40->m, &sx, &sy, &sz);
    sc.m[15] = 1.0f;
    sc.m[14] = 0;
    sc.m[13] = 0;
    sc.m[12] = 0;
    sc.m[11] = 0;
    sc.m[9] = 0;
    sc.m[8] = 0;
    sc.m[7] = 0;
    sc.m[6] = 0;
    sc.m[4] = 0;
    sc.m[3] = 0;
    sc.m[2] = 0;
    sc.m[1] = 0;
    sc.m[0] = 1.0f / sx;
    sc.m[5] = 1.0f / sy;
    sc.m[10] = 1.0f / sz;
    LOG_1008e730(sc.m, info->m_40->m, m.m);
    unsigned char alpha = info->m_alpha;
    s_lig_scene_lighting *sl = info->m_0c;
    unsigned char *out = info->m_out;
    c_Vector3 *pos = info->m_pos;
    c_Vector3 *nrm = info->m_nrm;
    s_lig_color *sunCol = &sl->m_color;
    c_Vector3 p, n; // n stays unset without a matrix, as in the original
    for (i = 0; i < info->m_n; i++) {
        if (info->m_world) {
            p = Trans(*pos, info->m_world->m);
            n = Trans(*nrm, m.m);
        } else
            p = *pos;
        r = sl->m_ambient.r;
        g = sl->m_ambient.g;
        b = sl->m_ambient.b;
        if (!(info->m_flags & 2)) {
            float k = NegDot(n, info->m_0c->m_dir);
            if (k < 0.0f)
                k = 0.0f;
            k *= info->m_10;
            r += k * sunCol->r;
            g += k * sunCol->g;
            b += k * sunCol->b;
        }
        for (j = 0; j < info->m_nLight; j++) {
            s_lig_light *s = g_10fa6300.m_light[info->m_light[j]];
            float radius = s->m_radius;
            c_Vector3 lp = s->m_pos->m_move->m_pos;
            c_Vector3 v = Sub(p, lp);
            float len = (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
            float f, k;
            if (s->m_flags & 1) {
                c_Vector3 dir = s->m_dir;
                Scale(&v, 1.0f / len);
                k = NegDot(v, n);
                if (!(k > 0.0f))
                    continue;
                float a = dir.x * v.x;
                if (radius / ((v.z + v.y) * dir.y + a) < len)
                    continue;
                a = dir.z * v.z + dir.y * v.y + a;
                if (s->m_cosTheta < a)
                    f = 1.0f / (s->m_linearF * len + s->m_constF);
                else if (s->m_cosPhi < a)
                    f = 1.0f / (s->m_linearF * len + s->m_constF) * (1.0f - (s->m_cosTheta - a) / (s->m_cosTheta - s->m_cosPhi));
                else
                    continue;
            } else {
                if (len > radius)
                    continue;
                k = -(v.x / len * n.x) - v.y / len * n.y - v.z / len * n.z;
                if (!(k > 0.0f))
                    continue;
                f = 1.0f / (s->m_linearF * len + s->m_constF);
            }
            f = f * k * info->m_mult[j];
            r += f * s->m_color.r;
            g += f * s->m_color.g;
            b += f * s->m_color.b;
        }
        if (r > 1.0f)
            r = 1.0f;
        else if (r < 0.0f)
            r = 0.0f;
        if (g > 1.0f)
            g = 1.0f;
        else if (g < 0.0f)
            g = 0.0f;
        if (b > 1.0f)
            b = 1.0f;
        else if (b < 0.0f)
            b = 0.0f;
        out[0] = (unsigned char)(b * 255.0f);
        out[1] = (unsigned char)(g * 255.0f);
        out[2] = (unsigned char)(r * 255.0f);
        out[3] = alpha;
        out += info->m_outStride;
        pos = (c_Vector3 *)((char *)pos + info->m_posStride);
        nrm = (c_Vector3 *)((char *)nrm + info->m_nrmStride);
    }
}

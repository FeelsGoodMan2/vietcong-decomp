// logs.dll: light map, per-light brightness of one point of a face (sun first, then point and spot lights).
#include <math.h>

typedef unsigned long ulong;

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
static inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b) { c_Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
static inline c_Vector3 operator/(const c_Vector3 &a, float s) { c_Vector3 r; r.x = a.x / s; r.y = a.y / s; r.z = a.z / s; return r; }
static inline float Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }

struct s_LM_lightDef {
    int _00[8];
    int m_flags;                // +0x20
};

struct s_LM_light {
    s_LM_lightDef *m_def;       // +0x00
    int m_used;                 // +0x04
    int _08[3];
    float m_range;              // +0x14
    float m_rangeSq;            // +0x18
    float m_att1;               // +0x1c
    float m_att0;               // +0x20
    float m_cosOuter;           // +0x24
    float m_cosInner;           // +0x28
    c_Vector3 m_min;            // +0x2c
    c_Vector3 m_max;            // +0x38
    c_Vector3 m_color;          // +0x44
    c_Vector3 m_pos;            // +0x50
    int _5c[3];
    c_Vector3 m_dir;            // +0x68
};

struct s_UWpatch {
    int _00[84];
    s_LM_light **m_150;         // +0x150
    unsigned int m_154;         // +0x154
    int _158[4];
};

struct s_LM_face;

struct s_LMG_app {
    int _00[19];
    ulong m_flags;              // +0x4c
    int _50[4];
    float m_60;                 // +0x60
    int _64[12];
    c_Vector3 m_sunDir;         // +0x94
    c_Vector3 m_a0;             // +0xa0
    c_Vector3 m_sunColor;       // +0xac
};
extern s_LMG_app *g_10372924;
extern int g_10373838;

int LOG_10075a80(s_LM_face *face, const c_Vector3 *pos, const c_Vector3 *normal, float *light, float dist); // 0x10075a80

static inline float LOG_AddAmbient(float light)
{
    if (*(int *)&g_10372924->m_60 != 0x7f7fffff && (g_10372924->m_flags & 0x10000000)) {
        g_10372924->m_60 *= 0.04f;
        float v = g_10372924->m_60 * g_10372924->m_60;
        if (v < 0.0f)
            v = 0.0f;
        light += v;
        if (light > 1.0f)
            light = 1.0f;
    }
    return light;
}

// STUB: LOGS 0x100760b0 smaller frame and fld scheduling of the vector temporaries
void LOG_100760b0(s_UWpatch *f, c_Vector3 *pos, c_Vector3 *normal, float *weights)
{
    float light;
    c_Vector3 sun = g_10372924->m_sunDir;
    float k = -Dot(sun, *normal);
    if (((g_10372924->m_flags & 0x40000000) && g_10373838) || k < 0.0f ||
        g_10372924->m_sunColor.z + g_10372924->m_sunColor.y + g_10372924->m_sunColor.x == 0.0f) {
        k = 0.0f;
        light = 0.0f;
    } else {
        LOG_10075a80((s_LM_face *)f, pos, &g_10372924->m_sunDir, &light, -1.0f);
        light = LOG_AddAmbient(light);
    }
    weights[0] = light * k;

    for (unsigned int i = 0; i < f->m_154; i++) {
        s_LM_light *l = f->m_150[i];
        float w = 0.0f;
        light = 1.0f;
        if (pos->x >= l->m_min.x && pos->x <= l->m_max.x && pos->y >= l->m_min.y && pos->y <= l->m_max.y &&
            pos->z >= l->m_min.z && pos->z <= l->m_max.z) {
            c_Vector3 dir = *pos - l->m_pos;
            float distSq = Dot(dir, dir);
            if (distSq <= l->m_rangeSq) {
                float dist = (float)sqrt(distSq);
                if (l->m_def->m_flags & 1) {
                    dir = dir / dist;
                    if (!(l->m_range / Dot(l->m_dir, dir) < dist)) {
                        c_Vector3 n = *normal;
                        float ndl = -Dot(n, dir);
                        if (ndl >= 0.0f) {
                            c_Vector3 axis = l->m_dir;
                            float inner = l->m_cosInner;
                            float outer = l->m_cosOuter;
                            float c = Dot(axis, dir);
                            if (c > inner) {
                                l->m_used |= 1;
                                LOG_10075a80((s_LM_face *)f, pos, &dir, &light, dist);
                                float v = 1.0f / (dist * l->m_att1 + l->m_att0) * ndl;
                                light = LOG_AddAmbient(light);
                                w = v * light;
                            } else if (c > outer) {
                                l->m_used |= 1;
                                LOG_10075a80((s_LM_face *)f, pos, &dir, &light, dist);
                                float v = (1.0f - (inner - c) / (inner - outer)) *
                                          (1.0f / (dist * l->m_att1 + l->m_att0)) * ndl;
                                light = LOG_AddAmbient(light);
                                w = v * light;
                            }
                        }
                    }
                } else if (dist <= l->m_range) {
                    dir = dir / dist;
                    c_Vector3 n = *normal;
                    float ndl = -Dot(n, dir);
                    float att = 1.0f / (dist * l->m_att1 + l->m_att0);
                    if (ndl >= 0.0f) {
                        l->m_used |= 1;
                        LOG_10075a80((s_LM_face *)f, pos, &dir, &light, dist);
                        float v = att * ndl;
                        light = LOG_AddAmbient(light);
                        w = v * light;
                    }
                }
            }
        }
        weights[i + 1] = w;
    }
}

// logs.dll: light map viewer, shade one screen pixel of a face.
#include <math.h>

typedef unsigned long ulong;

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    void Normalize()
    {
        float l = (float)sqrt(z * z + y * y + x * x);
        if (l > 0.0f) {
            x /= l;
            y /= l;
            z /= l;
        }
    }
};
static inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
static inline c_Vector3 operator*(const c_Vector3 &a, float s) { c_Vector3 r; r.x = a.x * s; r.y = a.y * s; r.z = a.z * s; return r; }
static inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{ c_Vector3 r; r.x = a.y * b.z - a.z * b.y; r.y = a.z * b.x - a.x * b.z; r.z = a.x * b.y - a.y * b.x; return r; }

struct s_Ray {
    c_Vector3 m_org, m_dir;
};

struct s_LM_light {
    int _00[17];
    c_Vector3 m_color;          // +0x44
};

struct s_UWpatch {
    int _00[84];
    s_LM_light **m_150;         // +0x150
    unsigned int m_154;         // +0x154
    int _158[4];
};

struct s_LMV_app {
    int _00[2];
    c_Vector3 m_pos;            // +0x08
    c_Vector3 m_dir;            // +0x14
    int _20[10];
    float m_48;                 // +0x48
    float m_4c;                 // +0x4c
    int _50[20];
    float *m_a0;                // +0xa0
    int _a4[23];
    float m_100;                // +0x100
};
extern s_LMV_app *g_10372930;

struct s_LMG_app {
    int _00[40];
    c_Vector3 m_a0;             // +0xa0
    c_Vector3 m_ac;             // +0xac
};
extern s_LMG_app *g_10372924;

int LOG_10089290(s_UWpatch *f, s_Ray *ray, c_Vector3 *hit, c_Vector3 *normal); // 0x10089290
void LOG_100760b0(s_UWpatch *f, c_Vector3 *pos, c_Vector3 *normal, float *weights); // 0x100760b0

// STUB: LOGS 0x10089b00 complete logic; vector temporaries give a larger frame
void LOG_10089b00(int x, int y, s_UWpatch *f, ulong *out)
{
    c_Vector3 d = g_10372930->m_dir;
    float px = (float)x - g_10372930->m_48;
    float py = (float)y - g_10372930->m_4c;
    d.Normalize();
    c_Vector3 r = c_Vector3(d.y, -d.x, 0.0f);
    r.Normalize();
    c_Vector3 u = Cross(r, d);
    u.Normalize();
    c_Vector3 v = d * g_10372930->m_100 + r * px + u * py;
    v.Normalize();
    s_Ray ray;
    ray.m_org = g_10372930->m_pos;
    ray.m_dir = v;
    c_Vector3 hit, normal;
    LOG_10089290(f, &ray, &hit, &normal);
    LOG_100760b0(f, &hit, &normal, g_10372930->m_a0);
    float *w = g_10372930->m_a0;
    unsigned int cr = (unsigned int)((g_10372924->m_ac.x * w[0] + g_10372924->m_a0.x) * 255.0f);
    unsigned int cg = (unsigned int)((g_10372924->m_ac.y * w[0] + g_10372924->m_a0.y) * 255.0f);
    unsigned int cb = (unsigned int)((g_10372924->m_ac.z * w[0] + g_10372924->m_a0.z) * 255.0f);
    for (unsigned int i = 0; i < f->m_154; i++) {
        s_LM_light *l = f->m_150[i];
        cr += (unsigned int)(l->m_color.x * w[i + 1] * 255.0f);
        cg += (unsigned int)(l->m_color.y * w[i + 1] * 255.0f);
        cb += (unsigned int)(l->m_color.z * w[i + 1] * 255.0f);
    }
    if (cr > 255)
        cr = 255;
    if (cg > 255)
        cg = 255;
    if (cb > 255)
        cb = 255;
    *out = (((cr << 8) | cg) << 8) | cb;
}

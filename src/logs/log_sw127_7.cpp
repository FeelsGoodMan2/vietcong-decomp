// logs.dll: light map generator, ray against one face (with its alpha texture).
#include <math.h>

struct c_Vector3 {
    float x, y, z;
};

struct s_Ray94 {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_dir;            // +0x0c
};

struct s_LM_obj3;

struct s_LM_tex {
    s_LM_tex *m_prev;           // +0x00
    s_LM_tex *m_next;           // +0x04
    float m_w;                  // +0x08
    float m_h;                  // +0x0c
    unsigned char m_10;         // +0x10
    int m_id;                   // +0x14
    unsigned char *m_data;      // +0x18
};

struct s_LM_mat {
    int _00[6];
    int m_18;                   // +0x18
    int _1c[3];
    float m_28;                 // +0x28
    s_LM_obj3 *m_2c;            // +0x2c
};

struct s_LM_face {
    unsigned char m_0;          // +0x00
    int _04[13];
    c_Vector3 m_v;              // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[42];
    float m_uv0x, m_uv0y;       // +0x104
    float m_uv1x, m_uv1y;       // +0x10c
    float m_uv2x, m_uv2y;       // +0x114
    int _11c[6];
    s_LM_tex *m_134;            // +0x134
    s_LM_mat *m_138;            // +0x138
};

struct s_LMG_app {
    int _00[1102];
    float m_1138;               // +0x1138
    s_LM_tex *LoadTex(s_LM_obj3 *o, int b); // 0x10071d80
};

extern s_LMG_app *g_10372924;

#define EPS 1e-4f

static inline int NotZero(float f)
{
    return f < -EPS || f > EPS;
}

// ray = v0 + s * e1 + r * e2, pivot axes i, j, k; det built from e1
static __forceinline void SolveE1(float v0i, float v0j, float v0k, float e1i, float e1k, float e2i, float e2j,
                                  float e2k, float oi, float oj, float ok, float di, float dj, float dk, float det,
                                  float &t, float &r, float &s)
{
    float a = v0i * dj;
    float b = oj * di;
    float p = e2j * di - e2i * dj;
    float n = ((b + a) * e1i + oi * det) * dk * det + (v0k * det * det * di - oi * dk * det * e1i * dj);
    n -= v0i * dk * det * det;
    n -= v0j * dk * det * e1i * di;
    n -= ok * det * det * di;
    n += v0j * e1k * det * di * di;
    n -= e1k * oj * det * di * di;
    n -= e1k * v0i * det * dj * di;
    n += e1k * oi * det * dj * di;
    float m = (p * e1i + e2i * det) * dk * det - p * e1k * det * di - e2k * det * det * di;
    r = n / m;
    s = (v0j * di + p * r - b - a + oi * dj) / det;
    t = (r * e2i + s * e1i + v0i - oi) / di;
}

// same, det built from e2
static __forceinline void SolveE2(float v0i, float v0j, float v0k, float e1i, float e1j, float e1k, float e2i,
                                  float e2k, float oi, float oj, float ok, float di, float dj, float dk, float det,
                                  float &t, float &r, float &s)
{
    float a = v0i * dj;
    float b = oj * di;
    float k = (v0j * e2k * di + v0k * det) * di - e2k * oj * di * di;
    k -= v0i * e2k * dj * di;
    k += e2k * oi * dj * di;
    k -= ok * det * di;
    k -= v0i * dk * det;
    k -= v0j * e2i * dk * di;
    k -= e2i * oi * dk * dj;
    k += ((b + a) * e2i + oi * det) * dk;
    float m = (e2i * e1j * di + det * e1i) * dk - e2i * dk * e1i * dj;
    m -= e1k * det * di;
    m -= e2k * e1j * di * di;
    m += e2k * e1i * dj * di;
    s = k / m;
    float se = s * e1i;
    r = (v0j * di - b - a - se * dj + s * e1j * di + oi * dj) / det;
    t = (r * e2i + v0i + se - oi) / di;
}

// STUB: LOGS 0x10073680 x87 scheduling of the two solvers
int LOG_10073680(s_LM_face *face, s_Ray94 *ray, c_Vector3 *hit, c_Vector3 *pos, float *res, float *dist,
                 float maxDist)
{
    float t, r, s;
    float det;
    const c_Vector3 &o = ray->m_pos;
    const c_Vector3 &d = ray->m_dir;
    const c_Vector3 &v = face->m_v;
    const c_Vector3 &a = face->m_e1;
    const c_Vector3 &b = face->m_e2;
    if (NotZero(d.x) && NotZero(det = a.x * d.y - a.y * d.x)) {
        SolveE1(v.x, v.y, v.z, a.x, a.z, b.x, b.y, b.z, o.x, o.y, o.z, d.x, d.y, d.z, det, t, r, s);
    } else if (NotZero(d.y) && NotZero(det = a.y * d.z - a.z * d.y)) {
        SolveE1(v.y, v.z, v.x, a.y, a.x, b.y, b.z, b.x, o.y, o.z, o.x, d.y, d.z, d.x, det, t, r, s);
    } else if (NotZero(d.z) && NotZero(det = a.z * d.x - a.x * d.z)) {
        SolveE1(v.z, v.x, v.y, a.z, a.y, b.z, b.x, b.y, o.z, o.x, o.y, d.z, d.x, d.y, det, t, r, s);
    } else if (NotZero(d.x) && NotZero(det = b.x * d.y - b.y * d.x)) {
        SolveE2(v.x, v.y, v.z, a.x, a.y, a.z, b.x, b.z, o.x, o.y, o.z, d.x, d.y, d.z, det, t, r, s);
    } else if (NotZero(d.y) && NotZero(det = b.y * d.z - b.z * d.y)) {
        SolveE2(v.y, v.z, v.x, a.y, a.z, a.x, b.y, b.x, o.y, o.z, o.x, d.y, d.z, d.x, det, t, r, s);
    } else if (NotZero(d.z) && NotZero(det = b.z * d.x - b.x * d.z)) {
        SolveE2(v.z, v.x, v.y, a.z, a.x, a.y, b.z, b.y, o.z, o.x, o.y, d.z, d.x, d.y, det, t, r, s);
    } else {
        return 0;
    }
    if (t < 0.0f || r < 0.0f || s < 0.0f || r > 1.0f || s > 1.0f || s + r > 1.0f)
        return 0;
    c_Vector3 p;
    p.x = t * d.x + o.x;
    p.y = t * d.y + o.y;
    p.z = t * d.z + o.z;
    float dx = p.x - pos->x;
    float dy = p.y - pos->y;
    float dz = p.z - pos->z;
    float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
    s_LMG_app *app = g_10372924;
    if (len < app->m_1138)
        return 0;
    if (maxDist > -1.0f && len > maxDist) {
        *hit = p;
        *dist = len;
        return 0;
    }
    if (face->m_134) {
        if (face->m_134 == (s_LM_tex *)-1) {
            face->m_134 = app->LoadTex(face->m_138->m_2c, face->m_138->m_18);
            if (!face->m_134)
                goto solid;
        }
        float tu = s * face->m_uv1x + face->m_uv0x + r * face->m_uv2x;
        float tv = s * face->m_uv1y + face->m_uv0y + r * face->m_uv2y;
        float u = tu;
        float w = tv;
        if (tu < 0.0f || tu > 1.0f) {
            if (face->m_134->m_10 & 1) {
                if (tu < 0.0f)
                    u = tu - (float)(int)tu + 1.0f;
                else
                    u = tu - (float)(int)tu;
            } else {
                u = tu < 0.0f ? 0.0f : 0.99609375f;
            }
        }
        if (tv < 0.0f || tv > 1.0f) {
            if (face->m_134->m_10 & 2) {
                if (tv < 0.0f)
                    w = tv - (float)(int)tv + 1.0f;
                else
                    w = tv - (float)(int)tv;
            } else {
                w = tv < 0.0f ? 0.0f : 0.99609375f;
            }
        }
        s_LM_tex *tex = face->m_134;
        int y = (int)((tex->m_h - 1.0f) * w);
        int row = y * (int)tex->m_w;
        int x = (int)((tex->m_w - 1.0f) * u);
        unsigned char c = tex->m_data[row + x];
        if (!c)
            return 0;
        *res = (1.0f - (float)(int)c * (1.0f / 255.0f) * face->m_138->m_28) * *res;
        return c == 0xff;
    }
    if (face->m_0 & 1) {
        *res = (1.0f - face->m_138->m_28) * *res;
        return 0;
    }
solid:
    *hit = p;
    *dist = len;
    return 1;
}

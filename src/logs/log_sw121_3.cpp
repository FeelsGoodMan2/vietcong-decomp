// logs.dll: depth buffer test of a bounding sphere.
#include <math.h>

typedef unsigned long ulong;
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

struct I3D_CameraProp {
    c_Vector3 m_pos;
};

struct s_ChkHdr;

class c_DepthBuf {
public:
    s_ChkHdr *m_0;
};

struct s_DBsphere {
    int x, y, r, z;
};

extern int g_10fa62c8;
extern int g_10fe6d64;
extern c_Vector3 g_10fa62e8;
extern c_Vector3 g_10fa6a48;
extern float g_10fa6988[16];
extern float g_10fa6928;
extern float g_10fe6d68;
extern uint g_1017ed38;
extern uint g_10fe6d60;
extern I3D_CameraProp g_10ff0a10;
extern c_DepthBuf *g_10fa62d8;

float CALC_DistPointPlane(c_Vector3 *p, c_Vector3 *q, c_Vector3 *n); // 0x100282b0
int LOG_10124670(s_ChkHdr *h, int type, char *p, uint n); // 0x10124670

static inline void Project(c_Vector3 *out, const c_Vector3 &v, const float *m)
{
    if (!m) {
        *out = v;
        return;
    }
    float w = 1.0f / (m[11] * v.z + m[7] * v.y + m[3] * v.x + m[15]);
    out->x = (m[8] * v.z + m[4] * v.y + m[0] * v.x + m[12]) * w;
    out->y = (m[9] * v.z + m[5] * v.y + m[1] * v.x + m[13]) * w;
    out->z = (m[10] * v.z + m[6] * v.y + m[2] * v.x + m[14]) * w;
}

// STUB: LOGS 0x100e86b0 x87 order
int LOG_100e86b0(s_sphere *s)
{
    if (!g_10fa62c8 || !g_10fe6d64)
        return 1;
    if (-CALC_DistPointPlane(&s->m_pos, &g_10fa6a48, &g_10fa62e8) < s->m_r)
        return 1;
    c_Vector3 d;
    c_Vector3 t = s->m_pos;
    d.x = g_10ff0a10.m_pos.x - t.x;
    d.y = g_10ff0a10.m_pos.y - t.y;
    d.z = g_10ff0a10.m_pos.z - t.z;
    float len = (float)sqrt(d.z * d.z + d.y * d.y + d.x * d.x);
    if (len > 0.0f) {
        float k = 1.0f / len;
        d.x *= k;
        d.y *= k;
        d.z *= k;
    }
    float r = s->m_r;
    c_Vector3 p;
    p.x = s->m_pos.x + r * d.x;
    p.y = s->m_pos.y + r * d.y;
    p.z = s->m_pos.z + r * d.z;
    c_Vector3 q;
    Project(&q, p, g_10fa6988);
    float scale = ((float)fabs(q.x) * 1.1f + (float)fabs(q.y) * 0.9f) * g_10fe6d68 + 1.0f;
    s_DBsphere sp;
    sp.x = (int)((float)(g_1017ed38 >> 1) + q.x);
    sp.y = (int)((float)(g_10fe6d60 >> 1) - q.y);
    float z = q.z;
    if (q.z < 0.0f)
        z = 0.0f;
    else if (q.z > 1.0f)
        z = 1.0f;
    sp.z = (int)(pow(z, 60.0) * 16383.0f);
    float dx = s->m_pos.x - g_10ff0a10.m_pos.x;
    float dy = s->m_pos.y - g_10ff0a10.m_pos.y;
    float dz = s->m_pos.z - g_10ff0a10.m_pos.z;
    float dist = (float)sqrt(dz * dz + dy * dy + dx * dx);
    sp.r = (int)((float)(g_1017ed38 >> 1) * scale / (dist * g_10fa6928) * s->m_r);
    return LOG_10124670(g_10fa62d8->m_0, 2, (char *)&sp, 1);
}

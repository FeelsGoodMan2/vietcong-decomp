// logs.dll: light map generator, ray trace through the cell (sector) graph.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_Ray94 {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_dir;            // +0x0c
};

struct s_LM_matData {
    unsigned char m_0;
};

struct s_LM_mat {
    int _00[11];
    s_LM_matData *m_2c;         // +0x2c
};

struct s_LM_face {
    int _00[32];
    c_Vector3 m_n0;             // +0x80
    c_Vector3 m_n1;             // +0x8c
    c_Vector3 m_n2;             // +0x98
    int _a4[37];
    s_LM_mat *m_138;            // +0x138
};

struct s_LM_cell;

struct s_LM_side {
    s_LM_cell **m_p;
    unsigned int m_n;
};

struct s_LM_cell {
    s_LM_side m_side[6];        // +0x00: -x, +x, +z, -z, -y, +y
    int _30[2];
    c_Vector3 m_min;            // +0x38
    c_Vector3 m_max;            // +0x44
    unsigned int m_n;           // +0x50
    int _54[2];
    s_LM_face **m_faces;        // +0x5c
};

struct s_LMG_app {
    int _00[19];
    unsigned long m_flags;      // +0x4c
    int _50[4];
    float m_60;                 // +0x60
};

struct s_Trace {                // 0x40 bytes
    int _00;
    s_LM_cell *m_sector;        // +0x04
    s_LM_cell *m_prev;          // +0x08
    float m_dist;               // +0x0c
    float m_10;                 // +0x10
    c_Vector3 m_pos;            // +0x14
    c_Vector3 m_dir;            // +0x20
    int _2c[4];
    int m_3c;                   // +0x3c
};

extern s_LMG_app *g_10372924;

int LOG_10073680(s_LM_face *face, s_Ray94 *ray, c_Vector3 *hit, c_Vector3 *pos, float *res, float *tmp,
                 float dist); // 0x10073680
int LOG_10074110(c_Vector3 *a, c_Vector3 *b, c_Vector3 *n, s_Ray94 *ray, c_Vector3 *hit); // 0x10074110

static inline float Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.z * b.z + a.y * b.y;
}

static inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline c_Vector3 Vec(float x, float y, float z)
{
    c_Vector3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}

static __forceinline s_LM_cell *FindYZ(s_LM_side *s, const c_Vector3 &p)
{
    for (unsigned int i = 0; i < s->m_n; i++) {
        s_LM_cell *c = s->m_p[i];
        if (p.y >= c->m_min.y && p.y <= c->m_max.y && p.z >= c->m_min.z && p.z <= c->m_max.z)
            return s->m_p[i];
    }
    return 0;
}

static __forceinline s_LM_cell *FindXY(s_LM_side *s, const c_Vector3 &p)
{
    for (unsigned int i = 0; i < s->m_n; i++) {
        s_LM_cell *c = s->m_p[i];
        if (p.x >= c->m_min.x && p.x <= c->m_max.x && p.y >= c->m_min.y && p.y <= c->m_max.y)
            return s->m_p[i];
    }
    return 0;
}

static __forceinline s_LM_cell *FindXZ(s_LM_side *s, const c_Vector3 &p)
{
    for (unsigned int i = 0; i < s->m_n; i++) {
        s_LM_cell *c = s->m_p[i];
        if (p.x >= c->m_min.x && p.x <= c->m_max.x && p.z >= c->m_min.z && p.z <= c->m_max.z)
            return s->m_p[i];
    }
    return 0;
}

// STUB: LOGS 0x10076730 register and stack slot allocation
int LOG_10076730(s_Trace *t, float *res)
{
    g_10372924->m_60 = 3.402823466e+38f;
    float dist = t->m_dist;
    s_LM_cell *prev = t->m_prev;
    t->m_10 = -1.0f;
    s_LM_cell *cur = t->m_sector;
    s_Ray94 ray;
    ray.m_pos = t->m_pos;
    ray.m_dir = t->m_dir;
    int from = 0;
    s_LM_cell *next;
    c_Vector3 n;
    c_Vector3 hit;
    for (;;) {
        if (dist > -1.0f) {
            float dx = t->m_pos.x - ray.m_pos.x;
            float dy = t->m_pos.y - ray.m_pos.y;
            float dz = t->m_pos.z - ray.m_pos.z;
            if ((float)sqrt(dz * dz + dy * dy + dx * dx) > dist)
                return 0;
        }
        for (unsigned int i = 0; i < cur->m_n; i++) {
            s_LM_face *f = cur->m_faces[i];
            if (!(f->m_138->m_2c->m_0 & 1) && !(dist > 0.0f) && !(g_10372924->m_flags & 0x80000000)) {
                c_Vector3 n0 = f->m_n0;
                if (Dot(n0, ray.m_dir) < 0.0f)
                    continue;
                if (Dot(f->m_n1 + f->m_n0, ray.m_dir) < 0.0f)
                    continue;
                if (Dot(f->m_n2 + f->m_n0, ray.m_dir) < 0.0f)
                    continue;
            }
            float tmp;
            if (LOG_10073680(f, &ray, &hit, &t->m_pos, res, &tmp, t->m_dist)) {
                float dx = t->m_pos.x - hit.x;
                float dy = t->m_pos.y - hit.y;
                float dz = t->m_pos.z - hit.z;
                if (dist < 0.0f)
                    return 1;
                if ((float)sqrt(dz * dz + dy * dy + dx * dx) <= dist)
                    return 1;
            }
        }
        if (from != 2 && ray.m_dir.x < 0.0f) {
            n = Vec(-1.0f, 0.0f, 0.0f);
            c_Vector3 b = Vec(cur->m_min.x, cur->m_max.y, cur->m_max.z);
            if (LOG_10074110(&cur->m_min, &b, &n, &ray, &hit)) {
                ray.m_pos = hit;
                next = FindYZ(&cur->m_side[0], hit);
                if (next != prev) {
                    prev = cur;
                    if (next) {
                        from = 1;
                        cur = next;
                        continue;
                    }
                }
            }
        }
        if (from != 1 && ray.m_dir.x > 0.0f) {
            n = Vec(-1.0f, 0.0f, 0.0f);
            c_Vector3 a = Vec(cur->m_max.x, cur->m_min.y, cur->m_min.z);
            if (LOG_10074110(&a, &cur->m_max, &n, &ray, &hit)) {
                ray.m_pos = hit;
                next = FindYZ(&cur->m_side[1], hit);
                if (next != prev) {
                    prev = cur;
                    if (next) {
                        from = 2;
                        cur = next;
                        continue;
                    }
                }
            }
        }
        if (from != 4 && ray.m_dir.z < 0.0f) {
            n = Vec(0.0f, 0.0f, -1.0f);
            c_Vector3 b = Vec(cur->m_max.x, cur->m_max.y, cur->m_min.z);
            if (LOG_10074110(&cur->m_min, &b, &n, &ray, &hit)) {
                ray.m_pos = hit;
                next = FindXY(&cur->m_side[3], hit);
                if (next != prev) {
                    prev = cur;
                    if (next) {
                        from = 8;
                        cur = next;
                        continue;
                    }
                }
            }
        }
        if (from != 8 && ray.m_dir.z > 0.0f) {
            n = Vec(0.0f, 0.0f, -1.0f);
            c_Vector3 a = Vec(cur->m_min.x, cur->m_min.y, cur->m_max.z);
            if (LOG_10074110(&a, &cur->m_max, &n, &ray, &hit)) {
                ray.m_pos = hit;
                next = FindXY(&cur->m_side[2], hit);
                if (next != prev) {
                    prev = cur;
                    if (next) {
                        from = 4;
                        cur = next;
                        continue;
                    }
                }
            }
        }
        if (from != 0x20 && ray.m_dir.y < 0.0f) {
            n = Vec(0.0f, -1.0f, 0.0f);
            c_Vector3 b = Vec(cur->m_max.x, cur->m_min.y, cur->m_max.z);
            if (LOG_10074110(&cur->m_min, &b, &n, &ray, &hit)) {
                ray.m_pos = hit;
                next = FindXZ(&cur->m_side[4], hit);
                if (next != prev) {
                    prev = cur;
                    if (next) {
                        from = 0x10;
                        cur = next;
                        continue;
                    }
                }
            }
        }
        if (from != 0x10 && ray.m_dir.y > 0.0f) {
            n = Vec(0.0f, -1.0f, 0.0f);
            c_Vector3 a = Vec(cur->m_min.x, cur->m_max.y, cur->m_min.z);
            if (LOG_10074110(&a, &cur->m_max, &n, &ray, &hit)) {
                ray.m_pos = hit;
                next = FindXZ(&cur->m_side[5], hit);
                if (next != prev) {
                    prev = cur;
                    if (next) {
                        from = 0x20;
                        cur = next;
                        continue;
                    }
                }
            }
        }
        break;
    }
    return t->m_10 >= 0.0f;
}

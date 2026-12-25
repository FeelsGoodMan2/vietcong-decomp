// logs.dll: light map generator, how much of a light reaches a point of a face.
#include <math.h>
#include <string.h>

typedef unsigned long ulong;

struct c_Vector3 {
    float x, y, z;
};

struct s_LM_cell {
    int _00[14];
    c_Vector3 m_min;            // +0x38
    c_Vector3 m_max;            // +0x44
};

struct s_LM_face {
    int _00[87];
    s_LM_cell **m_cells;        // +0x15c
    unsigned int m_nCells;      // +0x160
};

struct s_LM_ray {               // 0x40 bytes
    int m_0;
    s_LM_cell *m_cell;          // +0x04
    int m_8;
    float m_dist;               // +0x0c
    float m_10;
    c_Vector3 m_pos;            // +0x14
    c_Vector3 m_dir;            // +0x20
    int _2c[4];
    s_LM_face *m_face;          // +0x3c
};

struct s_LMG_app {
    int _00[19];
    ulong m_flags;              // +0x4c
    int _50[1081];
    s_LM_cell *m_cell;          // +0x1134
};

extern s_LMG_app *g_10372924;

int LOG_10074f60(s_LM_ray *ray, float *light); // 0x10074f60

static inline int Inside(const s_LM_cell *c, const c_Vector3 *p)
{
    return p->x >= c->m_min.x && p->x <= c->m_max.x && p->y >= c->m_min.y && p->y <= c->m_max.y && p->z >= c->m_min.z &&
           p->z <= c->m_max.z;
}

static inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static inline void Normalize(c_Vector3 &v)
{
    float l = (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
    if (l > 0.0f) {
        float s = 1.0f / l;
        v.x *= s;
        v.y *= s;
        v.z *= s;
    }
}

// STUB: LOGS 0x10075a80 original keeps a frame pointer, x87 order; emutest OK
int LOG_10075a80(s_LM_face *face, const c_Vector3 *pos, const c_Vector3 *normal, float *light, float dist)
{
    *light = 1.0f;
    s_LM_cell *cell = g_10372924->m_cell;
    if (!cell || !Inside(cell, pos)) {
        if (face->m_nCells == 1)
            cell = face->m_cells[0];
        else {
            unsigned int i;
            for (i = 0; i < face->m_nCells; i++) {
                cell = face->m_cells[i];
                if (cell && Inside(cell, pos))
                    break;
            }
            if (i >= face->m_nCells)
                return 0;
        }
        if (!cell)
            return 0;
    }
    g_10372924->m_cell = cell;
    s_LM_ray ray;
    memset(&ray, 0, sizeof(ray));
    ray.m_cell = cell;
    ray.m_dist = dist;
    ray.m_pos = *pos;
    ray.m_dir.x = -normal->x;
    ray.m_dir.y = -normal->y;
    ray.m_dir.z = -normal->z;
    ray.m_face = face;
    float res = 1.0f;
    int ret;
    if (LOG_10074f60(&ray, &res)) {
        res = 0.0f;
        ret = 1;
        if (g_10372924->m_flags & 0x20000000) {
            float weight = 1.0f;
            float sum = 0.0f;
            c_Vector3 k;
            k.x = 3.12412f;
            k.y = 8.23468876f;
            k.z = 0.0f;
            c_Vector3 u;
            u.x = -8.23468876f * normal->z;
            u.y = 3.12412f * normal->z;
            u.z = 8.23468876f * normal->x - 3.12412f * normal->y;
            c_Vector3 v = Cross(*normal, u);
            Normalize(v);
            Normalize(u);
            float angle = 0.0f;
            unsigned int i;
            for (i = 0; i < 4.0f; i++) {
                float s = (float)sin(angle) * 0.2f;
                float c = (float)cos(angle) * 0.2f;
                ray.m_dir.x = u.x * c + v.x * s - normal->x;
                ray.m_dir.y = u.y * c + v.y * s - normal->y;
                ray.m_dir.z = u.z * c + v.z * s - normal->z;
                Normalize(ray.m_dir);
                res = 1.0f;
                if (LOG_10074f60(&ray, &res))
                    res = 0.0f;
                sum += res;
                angle += 1.5707964f;
                weight += 1.0f;
            }
            if (sum != 0.0f) {
                angle = 0.0f;
                for (i = 0; i < 8.0f; i++) {
                    if (i != 0 && i != 2 && i != 4 && i != 6) {
                        float s = (float)sin(angle) * 0.1f;
                        float c = (float)cos(angle) * 0.1f;
                        ray.m_dir.x = u.x * c + v.x * s - normal->x;
                        ray.m_dir.y = u.y * c + v.y * s - normal->y;
                        ray.m_dir.z = u.z * c + v.z * s - normal->z;
                        Normalize(ray.m_dir);
                        res = 1.0f;
                        sum += LOG_10074f60(&ray, &res) ? 0.0f : res;
                        weight += 1.0f;
                    }
                    angle += 0.7853982f;
                }
                res = sum / weight;
            }
        }
    } else
        ret = 0;
    *light = res * *light;
    return ret;
}

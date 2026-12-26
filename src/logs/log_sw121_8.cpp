// logs.dll: light intensity at a point of the world.
#include <math.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_ListNode {
    void *m_v;                  // +0x00
    s_ListNode *m_next;         // +0x04
};

struct s_ListOwner40 {
    int _00[36];
    s_ListNode *m_90;           // +0x90
};

struct s_ListOwner {
    char _00[0x20];
    unsigned char m_20;         // +0x20 bit 0: spot light
    char _21[0x1f];
    s_ListOwner40 *m_40;        // +0x40
};

struct s_LM_obj {               // 0x74 bytes
    s_ListOwner *m_type;        // +0x00
    ulong m_flags;              // +0x04
    int _08[3];
    float m_range;              // +0x14
    float m_range2;             // +0x18
    int _1c[2];
    float m_cosOut;             // +0x24
    float m_cosIn;              // +0x28
    c_Vector3 m_min;            // +0x2c
    c_Vector3 m_max;            // +0x38
    int _44[3];
    c_Vector3 m_pos;            // +0x50
    int _5c[3];
    c_Vector3 m_dir;            // +0x68
};

struct s_LMG_app {
    int _00[19];
    ulong m_flags;              // +0x4c
    int _50[4];
    float m_60;                 // +0x60
    int _64;
    s_LM_obj *m_obj;            // +0x68
    int _6c[10];
    c_Vector3 m_sunDir;         // +0x94
    c_Vector3 m_a0;             // +0xa0
    c_Vector3 m_sunColor;       // +0xac
    int _b8[1060];
    void *m_sector;             // +0x1148
};

extern s_LMG_app *g_10372924;

void *COM_SPO_FindSectorFromPoint(c_Vector3 *p); // 0x100fe640
void *COM_SPO_FindSectorFromPoint(void *sec, c_Vector3 *p); // 0x100fe670
void LOG_10075fc0(void *sec, float *light); // 0x10075fc0
void LOG_10077060(c_Vector3 *pos, c_Vector3 *dir, float *light, float dist); // 0x10077060
int LOG_100771e0(s_ListOwner **o, int v); // 0x100771e0

static __forceinline void StoreLight(float *out, float light)
{
    if (*(int *)&g_10372924->m_60 != 0x7f7fffff && (g_10372924->m_flags & 0x10000000)) {
        g_10372924->m_60 *= 0.04f;
        float t = g_10372924->m_60 * g_10372924->m_60;
        if (t < 0.0f)
            t = 0.0f;
        t += light;
        if (t > 1.0f)
            t = 1.0f;
        *out = t;
        return;
    }
    *out = light;
}

static inline int InSector(s_LM_obj *o, c_Vector3 *pos)
{
    if (g_10372924->m_sector && COM_SPO_FindSectorFromPoint(g_10372924->m_sector, pos) &&
        o->m_type->m_40->m_90) {
        for (s_ListNode *n = o->m_type->m_40->m_90; n; n = n->m_next)
            if (n->m_v == g_10372924->m_sector)
                return 1;
    }
    g_10372924->m_sector = COM_SPO_FindSectorFromPoint(pos);
    if (!g_10372924->m_sector)
        return 0;
    return LOG_100771e0(&o->m_type, (int)g_10372924->m_sector);
}

// STUB: LOGS 0x10077210 register allocation
void LMG_GetLightingInSpace(c_Vector3 *pos, float *out, ulong index)
{
    float light;
    if (!index) {
        float *sun = &g_10372924->m_sunDir.x;
        memset(sun, 0, 9 * sizeof(float));
        void *s = COM_SPO_FindSectorFromPoint(pos);
        if (s)
            LOG_10075fc0(s, sun);
        LOG_10077060(pos, &g_10372924->m_sunDir, &light, -1.0f);
        StoreLight(out, light);
        return;
    }
    s_LM_obj *o = &g_10372924->m_obj[index - 1];
    light = 1.0f;
    float none = 0.0f;
    if (pos->x < o->m_min.x || pos->x > o->m_max.x || pos->y < o->m_min.y || pos->y > o->m_max.y ||
        pos->z < o->m_min.z || pos->z > o->m_max.z) {
        *out = 0.0f;
        return;
    }
    if (!InSector(o, pos)) {
        *out = none;
        return;
    }
    c_Vector3 d;
    c_Vector3 p = o->m_pos;
    d.x = pos->x - p.x;
    d.y = pos->y - p.y;
    d.z = pos->z - p.z;
    float len = d.z * d.z + d.y * d.y + d.x * d.x;
    if (len > o->m_range2) {
        *out = none;
        return;
    }
    len = (float)sqrt(len);
    c_Vector3 dir;
    if (o->m_type->m_20 & 1) {
        dir.x = d.x / len;
        dir.y = d.y / len;
        dir.z = d.z / len;
        if (o->m_range / (dir.z * o->m_dir.z + dir.y * o->m_dir.y + dir.x * o->m_dir.x) < len) {
            *out = none;
            return;
        }
        c_Vector3 axis = o->m_dir;
        float c = axis.z * dir.z + axis.y * dir.y + axis.x * dir.x;
        if (c > o->m_cosIn) {
            o->m_flags |= 1;
            LOG_10077060(pos, &dir, &light, len);
        } else if (c > o->m_cosOut) {
            o->m_flags |= 1;
            LOG_10077060(pos, &dir, &light, len);
        } else {
            *out = none;
            return;
        }
    } else {
        if (len > o->m_range) {
            *out = none;
            return;
        }
        dir.x = d.x / len;
        dir.y = d.y / len;
        dir.z = d.z / len;
        o->m_flags |= 1;
        LOG_10077060(pos, &dir, &light, len);
    }
    StoreLight(out, light);
}

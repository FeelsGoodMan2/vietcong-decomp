// logs.dll: sun light and shadow of a point (callees of LMG_GetLightingInSpace).
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_SecData {
    int _00[2];
    c_Vector3 m_08;             // +0x08
    int _14;
    c_Vector3 m_18;             // +0x18
    c_Vector3 m_24;             // +0x24
};

struct s_Sector {
    int _00[13];
    s_Sector *m_next;           // +0x34
    c_Vector3 m_min;            // +0x38
    c_Vector3 m_max;            // +0x44
};

struct s_LMG_app {
    int _00[1100];
    s_Sector **m_sectors;       // +0x1130
    s_Sector *m_lastSector;     // +0x1134
};

struct s_Trace {                // 0x40 bytes
    int _00;
    s_Sector *m_sector;         // +0x04
    int _08;
    float m_dist;               // +0x0c
    float m_10;
    c_Vector3 m_pos;            // +0x14
    c_Vector3 m_dir;            // +0x20
    int _2c[4];
    int m_3c;                   // +0x3c
};

extern s_LMG_app *g_10372924;

void *SPO_GetSectorUserData(void *sec); // 0x100ffdd0
int LOG_10076730(s_Trace *t, float *res); // 0x10076730

static inline void V_Add(float *a, const c_Vector3 &b)
{
    a[0] += b.x;
    a[1] += b.y;
    a[2] += b.z;
}

static inline void V_AddV(float *a, c_Vector3 b)
{
    a[0] += b.x;
    a[1] += b.y;
    a[2] += b.z;
}

// FUNCTION: LOGS 0x10075fc0
void LOG_10075fc0(void *sec, float *light)
{
    void *w = SPO_GetSectorUserData(sec);
    s_SecData *d = (s_SecData *)w;
    float *v = light + 3;
    V_Add(v, d->m_08);
    V_Add(light + 6, d->m_24);
    V_AddV(light, d->m_18);
}

static inline int InBox(s_Sector *s, c_Vector3 *p)
{
    return p->x >= s->m_min.x && p->x <= s->m_max.x && p->y >= s->m_min.y && p->y <= s->m_max.y &&
           p->z >= s->m_min.z && p->z <= s->m_max.z;
}

static inline s_Sector *FindSector(c_Vector3 *p)
{
    s_LMG_app *app = g_10372924;
    s_Sector *s = app->m_lastSector;
    if (s && InBox(s, p))
        return s;
    for (s = *app->m_sectors; s; s = s->m_next)
        if (InBox(s, p))
            break;
    app->m_lastSector = s;
    return s;
}

// STUB: LOGS 0x10077060 register allocation
void LOG_10077060(c_Vector3 *pos, c_Vector3 *dir, float *light, float dist)
{
    *light = 1.0f;
    s_Sector *s = FindSector(pos);
    if (s) {
        s_Trace t;
        memset(&t, 0, sizeof t);
        t.m_pos = *pos;
        t.m_dist = dist;
        t.m_sector = s;
        t.m_dir.x = -dir->x;
        t.m_dir.y = -dir->y;
        t.m_dir.z = -dir->z;
        t.m_3c = 0;
        float res = 1.0f;
        if (LOG_10076730(&t, &res))
            *light *= 0.0f;
        else
            *light *= res;
    }
}

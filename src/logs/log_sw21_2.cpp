// logs.dll: LIG_* exports, lights and light colours.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

class c_Matrix {
public:
    float m[16];
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
    void GetScale(c_Vector3 *out); // 0x10008670
    int IsFlag8(); // 0x10008770
    int IsFlag4(); // 0x10008790
    c_Matrix GetMatrix(); // 0x100087b0
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

inline void POS_ReleaseIn(c_POS *t, unsigned long *link)
{
    if (link) {
        unsigned int i;
        for (i = 0; i < t->m_nLink; i++)
            if (t->m_link[i] == link)
                break;
        t->m_link[i] = t->m_link[--t->m_nLink];
    }
    if (--t->m_refs == 0) {
        if (t->m_parent)
            t->m_parent->Release(&t->m_flags);
        BES_FREE(t->m_link);
        BES_FREE(t->m_68);
        BES_FREE(t->m_move);
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
}

inline c_Vector3 MulCoord(const c_Vector3 *v, const float *m)
{
    if (!m)
        return *v;
    float w = 1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v->x + m[4] * v->y + m[8] * v->z + m[12]) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13]) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14]) * w;
    return r;
}

inline c_Vector3 MulCoordB(const c_Vector3 *v, const float *m)
{
    if (!m)
        return *v; 
    float w =  1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    c_Vector3 r; 
    r.x = (m[0] * v->x + m[4] * v->y + m[8] * v->z + m[12]) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13]) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14]) * w;
    return r;
}

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

struct s_lig_color {
    float r, g, b;
};

struct I3D_obj_spec_lighting {
    float m_diff;               // +0x00
    float m_spec;               // +0x04
    s_lig_color m_add;          // +0x08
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

    void Init(); // 0x1006e6c0
    void Delete(); // 0x1006e5f0
};

struct s_I3D_objlights;

class c_BSphere {
public:
    c_Vector3 m_local;          // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_r;                  // +0x18
    c_POS *m_pos;               // +0x1c
    unsigned long m_flags;      // +0x20
};

class c_LIG {
public:
    s_lig_light *m_light[255];  // +0x00
    s_lig_color m_3fc;          // +0x3fc
    int _408[3];
    s_lig_color m_414;          // +0x414
    int _420[65];
    int m_n;                    // +0x524

    unsigned char GetLights(s_sphere *s, unsigned char *out, unsigned long max); // 0x100e9430
    int UpdateObjLighting(s_sphere *s, s_I3D_objlights *o, int force); // 0x100e9980
};

extern c_LIG g_10fa6300;

// FUNCTION: LOGS 0x1006e4b0
unsigned long LIG_Get_SpecDiff(I3D_obj_spec_lighting *l, float kSpec, float kDiff)
{
    float r, g, b;
    if (l->m_diff > 0.0f) {
        r = g_10fa6300.m_3fc.r * l->m_diff * kDiff;
        g = g_10fa6300.m_3fc.g * l->m_diff * kDiff;
        b = g_10fa6300.m_3fc.b * l->m_diff * kDiff;
    } else {
        r = g = b = 0.0f;
    }
    if (l->m_spec > 0.0f) {
        r += g_10fa6300.m_414.r * l->m_spec * kSpec;
        g += g_10fa6300.m_414.g * l->m_spec * kSpec;
        b += g_10fa6300.m_414.b * l->m_spec * kSpec;
    }
    r += l->m_add.r;
    g += l->m_add.g;
    b += l->m_add.b;
    r = r > 1.0f ? 255.0f : r * 255.0f;
    g = g > 1.0f ? 255.0f : g * 255.0f;
    b = b > 1.0f ? 255.0f : b * 255.0f;
    return ((((unsigned long)r << 8) + (unsigned long)g) << 8) + (unsigned long)b;
}

// FUNCTION: LOGS 0x1006e5f0
void s_lig_light::Delete()
{
    s_lig_light *t = this;
    if (m_pos)
        POS_ReleaseIn(m_pos, &m_flags);
    if (t)
        HeapFree(g_110cb9f0, 0, t);
}

// FUNCTION: LOGS 0x1006e6c0
void s_lig_light::Init()
{
    m_color.r = 1.0f;
    m_color.g = 1.0f;
    m_color.b = 0.8f;
    m_radius = 10.0f;
    m_cosTheta = (float)cos(3.14159274f / 8.0f);
    m_cosPhi = (float)cos(3.14159274f / 6.0f);
    m_constF = 0;
    m_linearF = 1.0f;
    m_dir.x = 1.0f;
    m_dir.y = 0;
    m_dir.z = 0;
}

inline unsigned long LIG_Byte(const float &f)
{
    if (f >= 1.0f)
        return 255;
    if (f < 0.0f)
        return 0;
    return (unsigned long)(f * 255.0f);
}

// FUNCTION: LOGS 0x1006e700
unsigned long LIG_GetDwColor(s_lig_color *c)
{
    unsigned long r = LIG_Byte(c->r);
    unsigned long g = LIG_Byte(c->g);
    unsigned long b = LIG_Byte(c->b);
    return (((r << 8) + g) << 8) + b;
}

// FUNCTION: LOGS 0x1006e7f0
unsigned char LIG_GetLights(s_sphere *s, unsigned char *out, unsigned long max)
{
    return g_10fa6300.GetLights(s, out, max);
}

#define FMAX(a, b) ((a) > (b) ? (a) : (b))

inline int POS_Is4(c_POS *p)
{
    if (p->m_flags & 4)
        return 1;
    c_POS *q = p->m_parent;
    if (q)
        return q->IsFlag4();
    return 0;
}

inline int POS_Is8(c_POS *p)
{
    if (p->m_flags & 8)
        return 1;
    c_POS *q = p->m_parent;
    if (q)
        return q->IsFlag8();
    return 0;
}

inline void POS_UpdateScale(c_POS *p)
{
    if (POS_Is8(p)) {
        for (unsigned int i = 0; i < p->m_nLink; i++)
            *p->m_link[i] |= 8;
        p->m_flags &= ~8;
        if (p->m_parent) {
            p->m_parent->GetScale(&p->m_scale);
            if (p->m_move) {
                p->m_scale.x *= p->m_move->m_scale.x;
                p->m_scale.y *= p->m_move->m_scale.y;
                p->m_scale.z *= p->m_move->m_scale.z;
            }
        } else if (p->m_move) {
            p->m_scale.x = p->m_move->m_scale.x;
            p->m_scale.y = p->m_move->m_scale.y;
            p->m_scale.z = p->m_move->m_scale.z;
        } else {
            p->m_scale.x = p->m_scale.y = p->m_scale.z = 1.0f;
        }
        p->m_maxScale = FMAX(p->m_scale.x, FMAX(p->m_scale.y, p->m_scale.z));
    }
}

// FUNCTION: LOGS 0x1006e810
int LIG_UpdateObjLighting(c_BSphere *b, s_I3D_objlights *o, int force)
{
    if ((b->m_flags & 4) || POS_Is4(b->m_pos)) {
        b->m_flags &= ~4;
        c_POS *p = b->m_pos;
        p->GetMatrix();
        const c_BSphere *cb = b;
        c_Vector3 k2 = MulCoordB((c_Vector3 *)&cb->m_local, p->m_mat.m);
        b->m_world = k2;
    }
    c_POS *v = b->m_pos;
    s_sphere s;
    s.m_pos = b->m_world;
    POS_UpdateScale(v);
    float w = v->m_maxScale;
    s.m_r = b->m_r * w;
    return g_10fa6300.UpdateObjLighting(&s, o, force);
}

// FUNCTION: LOGS 0x1006ea20
void LIG_LIGHT_SetColor(s_lig_light *l, s_lig_color *c)
{
    l->m_color = *c;
    l->m_flags |= 4;
}

// FUNCTION: LOGS 0x1006ea50
void LIG_LIGHT_SetRadius(s_lig_light *l, float v)
{
    l->m_radius = v;
    l->m_flags |= 4;
}

// FUNCTION: LOGS 0x1006ea70
void LIG_LIGHT_SetCosTheta(s_lig_light *l, float v)
{
    l->m_cosTheta = v;
    l->m_flags |= 4;
}

// FUNCTION: LOGS 0x1006ea90
void LIG_LIGHT_SetCosPhi(s_lig_light *l, float v)
{
    l->m_cosPhi = v;
    l->m_flags |= 4;
}

// FUNCTION: LOGS 0x1006eab0
void LIG_LIGHT_SetConstF(s_lig_light *l, float v)
{
    l->m_constF = v;
    l->m_flags |= 4;
}

// FUNCTION: LOGS 0x1006ead0
void LIG_LIGHT_SetLinearF(s_lig_light *l, float v)
{
    l->m_linearF = v;
    l->m_flags |= 4;
}

// FUNCTION: LOGS 0x1006eaf0
void LIG_LIGHT_SetDirection(s_lig_light *l, c_Vector3 *d)
{
    l->m_dir = *d;
}

// FUNCTION: LOGS 0x1006eba0
int COM_REN_LightsChange()
{
    return g_10fa6300.m_n != 0;
}

// FUNCTION: LOGS 0x1006ebb0
s_lig_light *COM_REN_GetLight(unsigned char i)
{
    return g_10fa6300.m_light[i];
}

// FUNCTION: LOGS 0x1006ebd0
float LOG_1006ebd0(c_Vector3 *a, c_Vector3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

// FUNCTION: LOGS 0x1006ebf0
c_Vector3 *LOG_1006ebf0(const c_Vector3 *a, const c_Vector3 *b, c_Vector3 *o)
{
    o->x = (a->y * b->z) - (a->z * b->y);
    o->y = (a->z * b->x) - (a->x * b->z);
    o->z = (a->x * b->y) - (a->y * b->x);
    return o;
}

// FUNCTION: LOGS 0x1006ec30
float *LOG_1006ec30(c_Vector3 *v, float *m, float *o)
{
    o[0] = m[0] * v->x + m[4] * v->y + m[8] * v->z + m[12];
    o[1] = m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13];
    o[2] = m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14];
    o[3] = m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15];
    return o;
}

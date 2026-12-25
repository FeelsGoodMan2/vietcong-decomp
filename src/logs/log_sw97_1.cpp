// logs.dll: lightmap generator (LMG), set-up of one face record.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

class c_Vector2 {
public:
    float x, y;
};

struct s_LM_mesh {
    int _00[4];
    int m_10;                   // +0x10
    int m_14;                   // +0x14
    int _18;
    int m_1c;                   // +0x1c
    int _20[2];
    float m_28;                 // +0x28
    int _2c[2];
    c_Vector3 *m_34;            // +0x34  three positions per face
    c_Vector3 *m_38;            // +0x38  three normals per face
    float *m_3c;                // +0x3c  six texture coordinates per face
};

struct s_LM_tri {
    unsigned long m_flags;      // +0x00
    int _04;
    int m_08;                   // +0x08
    int m_0c;                   // +0x0c
    int m_10;                   // +0x10
    c_Vector3 m_pos[3];         // +0x14
    c_Vector3 m_v;              // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[9];
    c_Vector3 m_n0;             // +0x80
    c_Vector3 m_n1;             // +0x8c  relative to m_n0
    c_Vector3 m_n2;             // +0x98  relative to m_n0
    c_Vector3 m_na;             // +0xa4  mean normal
    c_Vector3 m_nf;             // +0xb0  face normal
    int _bc[18];
    c_Vector2 m_uv;             // +0x104
    c_Vector2 m_uve1;           // +0x10c
    c_Vector2 m_uve2;           // +0x114
    int _11c[6];
    int m_134;                  // +0x134
    s_LM_mesh *m_138;           // +0x138
    float m_13c;                // +0x13c
    float m_140;                // +0x140
    float m_144;                // +0x144
    float m_148;                // +0x148
    int _14c[7];
};

class c_LM_70 {
public:
    unsigned int m_n;           // +0x00
    s_LM_tri *m_f;              // +0x04

    void M_10072180(unsigned int i, s_LM_mesh *mesh, unsigned int fi, unsigned long flags, int a5); // 0x10072180
};

void LOG_10071f70(c_Vector3 *v); // 0x10071f70
int LOG_10072090(s_LM_tri *t); // 0x10072090

static inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline c_Vector3 operator*(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static inline c_Vector3 Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static inline float Len(const c_Vector3 &v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline void Normalize(c_Vector3 &v)
{
    float l = Len(v);
    if (l > 0.0f) {
        float s = 1.0f / l;
        v.x *= s;
        v.y *= s;
        v.z *= s;
    }
}

// STUB: LOGS 0x10072180 12% frame 0x24 vs 0x2c, slot and register order (emutest OK 10/10)
void c_LM_70::M_10072180(unsigned int i, s_LM_mesh *mesh, unsigned int fi, unsigned long flags, int a5)
{
    if (i >= m_n)
        return;
    s_LM_tri *f = &m_f[i];
    f->m_08 = mesh->m_10;
    f->m_0c = mesh->m_14;
    f->m_10 = fi;
    memcpy(f->m_pos, &mesh->m_34[fi * 3], sizeof(f->m_pos));
    c_Vector3 *p = &mesh->m_34[fi * 3];
    f->m_v = p[0];
    f->m_e1 = mesh->m_34[fi * 3 + 1] - p[0];
    f->m_e2 = mesh->m_34[fi * 3 + 2] - f->m_v;
    c_Vector3 *n = &mesh->m_38[fi * 3];
    f->m_n0 = n[0];
    f->m_n1 = mesh->m_38[fi * 3 + 1] - n[0];
    f->m_n2 = mesh->m_38[fi * 3 + 2] - f->m_n0;
    f->m_134 = a5;
    LOG_10071f70(&mesh->m_34[fi * 3]);
    LOG_10071f70(&mesh->m_34[fi * 3 + 1]);
    LOG_10071f70(&mesh->m_34[fi * 3 + 2]);
    f->m_138 = mesh;
    f->m_uv.x = mesh->m_3c[fi * 6];
    f->m_uv.y = mesh->m_3c[fi * 6 + 1];
    f->m_uve1.x = mesh->m_3c[fi * 6 + 2] - f->m_uv.x;
    f->m_uve1.y = mesh->m_3c[fi * 6 + 3] - f->m_uv.y;
    f->m_uve2.x = mesh->m_3c[fi * 6 + 4] - f->m_uv.x;
    f->m_uve2.y = mesh->m_3c[fi * 6 + 5] - f->m_uv.y;
    f->m_na = (f->m_n0 + (f->m_n0 + f->m_n1) + (f->m_n0 + f->m_n2)) * (1.0f / 3.0f);
    f->m_nf = Cross(f->m_e2, f->m_e1);
    Normalize(f->m_nf);
    f->m_13c = Len(f->m_e1 - f->m_e2);
    f->m_140 = Len(f->m_e2);
    f->m_144 = Len(f->m_e1);
    f->m_148 = f->m_13c * f->m_140 * f->m_144 / (Len((f->m_e1 + f->m_e2) * (1.0f / 3.0f)) * 4.0f);
    if (mesh->m_28 != 1.0f)
        f->m_flags |= 1;
    f->m_flags |= flags;
    if (mesh->m_1c)
        f->m_flags |= 8;
    if (LOG_10072090(f))
        f->m_flags |= 0x2000;
    else
        f->m_flags &= ~0x2000;
}

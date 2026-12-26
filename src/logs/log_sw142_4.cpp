// logs.dll: projects a texture onto the level faces around a point (decals).
#include <math.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;

    c_Vector3() {}

    void Normalize(); // 0x10012990
    float Dot(c_Vector3 b); // 0x10029920
};

struct c_Vec3 {
    float x, y, z;

    c_Vec3 Cross(c_Vec3 b); // 0x10012930
};

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
};

struct s_TprVtx {
    float x, y, z;
    float u, v;
};

struct s_COM_TPR_info {
    c_Vector3 m_from;           // +0x00
    c_Vector3 m_to;             // +0x0c
    float m_size;               // +0x18
    float m_ang;                // +0x1c
    float m_20;                 // +0x20  largest cosine between view and face normal
    float m_24;                 // +0x24  distance from the face
    uint m_max;                 // +0x28
    uint m_num;                 // +0x2c  number of triangles
    s_TprVtx *m_vert;           // +0x30
};

extern c_cface *g_10fe6dd0[10000];

void COL_OCT_GetFaces_Hi(c_Vector3 *pos, float r, c_cface **out, ulong *n); // 0x10032f90
float CALC_3D_AngleCos(c_Vector3 a, c_Vector3 b); // 0x100272e0
c_Matrix LOG_1000ded0(float a); // 0x1000ded0
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920

inline c_Matrix MatIdentity()
{
    c_Matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        r.m[i * 5] = 1.0f;
    return r;
}

inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline float V_DotIn(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline c_Vec3 V_CrossUp(c_Vector3 a, const c_Vector3 &b)
{
    return ((c_Vec3 &)a).Cross((c_Vec3 &)b);
}

inline c_Matrix MatLookAt(const c_Vector3 &from, const c_Vector3 &to, const float &ang)
{
    c_Vector3 eye = from;
    c_Vector3 at = to;
    float roll = ang;
    c_Vector3 up;
    up.x = up.y = 0.0f;
    up.z = 1.0f;
    c_Matrix r = MatIdentity();
    c_Vector3 dir = V_Sub(at, eye);
    dir.Normalize();
    const c_Vec3 &c = V_CrossUp(up, dir);
    c_Vector3 right = (const c_Vector3 &)c;
    (c_Vec3 &)at = ((c_Vec3 &)dir).Cross(c);
    right.Normalize();
    at.Normalize();
    r.m[0] = right.x;
    r.m[4] = right.y;
    r.m[8] = right.z;
    r.m[1] = at.x;
    r.m[5] = at.y;
    r.m[9] = at.z;
    r.m[2] = dir.x;
    r.m[6] = dir.y;
    r.m[10] = dir.z;
    r.m[12] = -V_DotIn(right, eye);
    r.m[13] = -at.Dot(eye);
    r.m[14] = -dir.Dot(eye);
    if (roll != 0.0f)
        r = LOG_10005920(LOG_1000ded0(-roll), r);
    return r;
}

inline c_Vector3 V_Transform(const c_Vector3 &v, const c_Matrix *m)
{
    if (!m)
        return v;
    float w = 1.0f / (m->m[3] * v.x + m->m[7] * v.y + m->m[11] * v.z + m->m[15]);
    c_Vector3 r;
    r.x = (v.x * m->m[0] + v.y * m->m[4] + v.z * m->m[8] + m->m[12]) * w;
    r.y = (v.x * m->m[1] + v.y * m->m[5] + v.z * m->m[9] + m->m[13]) * w;
    r.z = (m->m[2] * v.x + m->m[6] * v.y + m->m[10] * v.z + m->m[14]) * w;
    return r;
}

// STUB: LOGS 0x100e6360 slot order of eye, right, dir and at
void COM_TPR_calculate(s_COM_TPR_info *p)
{
    if ((float)fabs(p->m_to.x - p->m_from.x) < 0.00001f && (float)fabs(p->m_to.y - p->m_from.y) < 0.00001f) {
        p->m_from.x += 0.00001f;
        p->m_from.y += 0.00001f;
    }
    ulong n = 10000;
    COL_OCT_GetFaces_Hi(&p->m_to, p->m_size * 1.5f, g_10fe6dd0, &n);
    if (!n) {
        p->m_num = 0;
        return;
    }
    c_Matrix m = MatLookAt(p->m_from, p->m_to, p->m_ang);
    float s = 0.5f / p->m_size;
    c_Matrix t = m;
    t.m[0] *= s;
    t.m[4] *= s;
    t.m[8] *= s;
    t.m[12] *= s;
    s = -s;
    t.m[1] *= s;
    t.m[5] *= s;
    t.m[9] *= s;
    t.m[13] *= s;
    c_Vector3 dir = V_Sub(p->m_to, p->m_from);
    float k = 1.0f / (float)sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    dir.x *= k;
    dir.y *= k;
    dir.z *= k;
    uint num = 0;
    for (uint i = 0; i < n; i++) {
        if (CALC_3D_AngleCos(dir, g_10fe6dd0[i]->m_n) <= p->m_20) {
            uint j;
            for (j = 0; j < 3; j++) {
                c_Vector3 v;
                p->m_vert[num].x = g_10fe6dd0[i]->m_v[j].x;
                v.x = p->m_vert[num].x;
                p->m_vert[num].y = g_10fe6dd0[i]->m_v[j].y;
                v.y = p->m_vert[num].y;
                p->m_vert[num].z = g_10fe6dd0[i]->m_v[j].z;
                v.z = p->m_vert[num].z;
                c_Vector3 r = V_Transform(v, &t);
                p->m_vert[num].u = r.x + 0.5f;
                p->m_vert[num].v = r.y + 0.5f;
                num++;
            }
            if (p->m_24 != 0.0f) {
                for (j = 0; j < 3; j++) {
                    p->m_vert[num - 3 + j].x += g_10fe6dd0[i]->m_n.x * p->m_24;
                    p->m_vert[num - 3 + j].y += g_10fe6dd0[i]->m_n.y * p->m_24;
                    p->m_vert[num - 3 + j].z += g_10fe6dd0[i]->m_n.z * p->m_24;
                }
            }
        }
    }
    p->m_num = num / 3;
}

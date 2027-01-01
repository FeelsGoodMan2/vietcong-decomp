// logs.dll: turning a bone's rotation by the angle between two directions.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    float Length() const { return (float)sqrt(x * x + y * y + z * z); }
};

struct s_quat {
    float w, x, y, z;
};

struct s_NODske {
    int _00[2];
    unsigned short _08;
    unsigned short m_ofs;       // +0x0a  offset of the bone rotation, in bytes
    s_quat m_rot;               // +0x0c  rotation in the model
    int _1c[27];
    s_NODske *m_88;             // +0x88
};

struct s_NOD {
    int _00[34];
    s_NODske *m_ske;            // +0x88
};

void LOG_1008d150(s_quat *a, s_quat *b, s_quat *r); // 0x1008d150
void LOG_1008d3f0(c_Vector3 *v, s_quat *q, c_Vector3 *r); // 0x1008d3f0

static inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static inline float Angle(c_Vector3 a, const c_Vector3 &b)
{
    return (float)acos(fabs((a.z * b.z + a.y * b.y + a.x * b.x) / (b.Length() * a.Length())));
}

class c_LOG_10059190 {
public:
    int _00[18];
    char *m_quats;              // +0x48

    void M_10059190(s_NOD *nod, c_Vector3 *from, c_Vector3 *to);
};

// STUB: LOGS 0x10059190 stack layout; acos is scheduled after the rotate call
void c_LOG_10059190::M_10059190(s_NOD *nod, c_Vector3 *from, c_Vector3 *to)
{
    s_quat inv = nod->m_ske->m_rot;
    inv = nod->m_ske->m_88->m_rot;
    inv.x = -inv.x;
    inv.y = -inv.y;
    inv.z = -inv.z;
    s_quat *rot = (s_quat *)(m_quats + nod->m_ske->m_ofs);
    s_quat base = *rot;
    c_Vector3 b = *to;
    c_Vector3 a = *from;
    c_Vector3 axis = Cross(b, a);
    if (axis.z * axis.z + axis.y * axis.y + axis.x * axis.x < 0.000001f)
        return;
    float ang = Angle(*from, b);
    c_Vector3 r;
    LOG_1008d3f0(&axis, &inv, &r);
    float half = ang * 0.5f;
    float il = 1.0f / r.Length();
    float s = (float)sin(half) * il;
    s_quat q;
    q.x = r.x * s;
    q.y = r.y * s;
    q.z = r.z * s;
    q.w = (float)cos(half);
    LOG_1008d150(&q, &base, rot);
}

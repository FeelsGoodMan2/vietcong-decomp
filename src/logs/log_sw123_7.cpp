// logs.dll: inverse kinematics, turning of a bone so that it points at a position (0x10057d50).
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

struct s_Quat {
    float w, x, y, z;

    __forceinline void SetAxis(float angle, float ax, float ay, float az)
    {
        float half = angle * 0.5f;
        float k = (float)sin(half) * (1.0f / (float)sqrt(ax * ax + ay * ay + az * az));
        x = k * ax;
        y = k * ay;
        z = k * az;
        w = (float)cos(half);
    }
};

struct s_IKNode;

struct s_IKBone {
    int _00[3];
    s_Quat m_c;                 // +0x0c
    int _1c[27];
    s_IKBone *m_88;             // +0x88  parent
    int _8c[5];
    s_IKNode *m_node;           // +0xa0
};

struct s_IKNode {
    int _00[4];
    c_Vector3 m_pos;            // +0x10
    int _1c[26];
    int m_84;                   // +0x84  byte offset of the angles in c_IK::m_v
};

class c_IK {
public:
    int _00[7];
    c_Vector3 *m_v;             // +0x1c
    void M_10057d50(s_IKBone *b, c_Vector3 *from, c_Vector3 *to);
};

void LOG_10057000(c_Vector3 *a, s_Quat *q); // 0x10057000
void LOG_100571b0(float *m, float *rx, float *ry, float *rz, float *sx, float *sy, float *sz, float *px, float *py, float *pz); // 0x100571b0
void LOG_1008cfd0(s_Quat *q, float *m); // 0x1008cfd0
void LOG_1008d150(s_Quat *a, s_Quat *b, s_Quat *r); // 0x1008d150
void LOG_1008d3f0(c_Vector3 *v, s_Quat *q, c_Vector3 *r); // 0x1008d3f0

static __forceinline c_Vector3 IK_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 IK_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = b.z * a.y - b.y * a.z;
    r.y = b.x * a.z - b.z * a.x;
    r.z = b.y * a.x - b.x * a.y;
    return r;
}

static __forceinline float IK_Len(const c_Vector3 &a)
{
    return (float)sqrt(a.z * a.z + a.y * a.y + a.x * a.x);
}

static __forceinline float IK_Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// FUNCTION: LOGS 0x10057d50
void c_IK::M_10057d50(s_IKBone *b, c_Vector3 *from, c_Vector3 *to)
{
    s_Quat inv = b->m_88->m_c;
    inv.x = -inv.x;
    inv.y = -inv.y;
    inv.z = -inv.z;
    c_Vector3 *ang = (c_Vector3 *)((char *)m_v + b->m_88->m_node->m_84);
    s_Quat old, turn, q;
    c_Vector3 axis, local;
    LOG_10057000(ang, &old);
    c_Vector3 want = IK_Sub(*to, *from);
    c_Vector3 is = IK_Sub(b->m_node->m_pos, b->m_88->m_node->m_pos);
    axis = IK_Cross(want, is);
    if (axis.x * axis.x + axis.y * axis.y + axis.z * axis.z < 1e-6f)
        return;
    float a = 0;
    if (1) // keeps a in memory over the next call
        a = (float)acos(fabs(IK_Dot(want, is) / (IK_Len(want) * IK_Len(is))));
    LOG_1008d3f0(&axis, &inv, &local);
    turn.SetAxis(a, local.x, local.y, local.z);
    LOG_1008d150(&turn, &old, &q);
    float m[16];
    float rx, ry, rz, sx, sy, sz, px, py, pz;
    LOG_1008cfd0(&q, m);
    LOG_100571b0(m, &rx, &ry, &rz, &sx, &sy, &sz, &px, &py, &pz);
    ang->x = rx;
    ang->y = ry;
    ang->z = rz;
}

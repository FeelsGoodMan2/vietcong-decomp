// Object hanging on a string, used by the vehicle cameras: setup, chase camera, reset from the model node.
#include <math.h>

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3 Add(c_Vector3 v) const;               // 0x10020a10
    c_Vector3 Sub(c_Vector3 v) const;               // 0x100249b0
    c_Vector3 Cross(c_Vector3 v) const;             // 0x10024fc0
    void Normalize();                               // 0x10025020
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
__forceinline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
__forceinline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline c_Vector3 V_Mul(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
__forceinline c_Vector3 V_Neg(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}
// b x a
__forceinline c_Vector3 V_CrossR(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.z * b.y - a.y * b.z;
    r.y = a.x * b.z - a.z * b.x;
    r.z = a.y * b.x - a.x * b.y;
    return r;
}
__forceinline void V_Norm(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

class c_Matrix {
public:
    c_Matrix() {}
    c_Vector3 Pos() const
    {
        c_Vector3 r;
        float w = m[15];
        w = 1.0f / w;
        r.x = m[12] * w;
        r.y = m[13] * w;
        r.z = m[14] * w;
        return r;
    }
    float m[16];
};
inline c_Vector3 V_Project(const c_Vector3 &v, const float *m)
{
    c_Vector3 r;
    float w = 1.0f / (v.x * m[3] + v.y * m[7] + v.z * m[11] + m[15]);
    r.x = (v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12]) * w;
    r.y = (v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13]) * w;
    r.z = (v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]) * w;
    return r;
}

inline c_Vector3 V_ProjectR(const c_Vector3 &v, const float *m)
{
    c_Vector3 r;
    float w = 1.0f / (m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15]);
    r.x = (m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12]) * w;
    r.y = (m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13]) * w;
    r.z = (m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]) * w;
    return r;
}

class c_GAM_wnode {
public:
    c_Matrix GetWorld();                            // 0x10032ee0
};
struct c_PHS_dynamo {
    c_Vector3 m_pos;                        // +0x0
};
struct s_GAM_hang {
    c_Vector3 m_pos;                        // +0x0
    c_Vector3 m_vel;                        // +0xc
    c_Vector3 m_dir;                        // +0x18
    c_Vector3 m_up;                         // +0x24
    c_Vector3 m_30;                         // +0x30, camera position (chase camera) or offset from the object
    c_Vector3 m_3c;                         // +0x3c, camera direction
    c_Vector3 m_48;                         // +0x48, camera up
    float m_54;                             // longest distance from the rest position
    float m_58;                             // spring
    float m_5c;                             // friction
    float m_60;                             // longest distance of the end point
    float m_64, m_68, m_6c;                 // swing: spring, damping, speed
    float m_70, m_74, m_78, m_7c;           // twist: angle, speed, spring, damping
    c_Vector3 m_last;                       // +0x80
    c_Vector3 m_8c;                         // +0x8c, last position of the object
    int m_98;                               // +0x98, 0 and 1: the model node supplies the rest position
    int m_9c;                               // +0x9c, the three vectors below are in the space of the node
    c_Vector3 m_a0;                         // +0xa0
    c_Vector3 m_ac;                         // +0xac
    c_Vector3 m_b8;                         // +0xb8
};

c_Vector3 GUI_Project(const c_Vector3 &v, const float *m); // 0x10025340
int GAM_MatFromDirUp(const c_Vector3 *a, const c_Vector3 *b, float *f); // 0x1012db90
int GAM_MatFromDirUpT(const c_Vector3 *a, const c_Vector3 *b, float *f); // 0x1012ce30

extern float g_1020a208;                            // height of the chase camera
extern float g_1020a210;                            // turn speed of the chase camera

// STUB: GAME 0x1012c930 float parameter copy and matrix position load order
int GAM_HangInit(s_GAM_hang *h, c_PHS_dynamo *k, c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *up, float maxPos, float spring,
    float friction, float maxEnd, float f64, float f68, float f78, float f7c, c_GAM_wnode *n)
{
    c_Matrix m;
    h->m_54 = maxPos;
    h->m_58 = spring;
    h->m_5c = friction;
    h->m_pos.x = h->m_pos.y = h->m_pos.z = 0.0f;
    h->m_vel.x = h->m_vel.y = h->m_vel.z = 0.0f;
    GAM_MatFromDirUpT(dir, up, m.m);
    h->m_dir = V_Project(*dir, m.m);
    h->m_up = V_Project(*up, m.m);
    h->m_60 = maxEnd;
    h->m_6c = 0.0f;
    h->m_70 = 0.0f;
    h->m_74 = 0.0f;
    h->m_78 = f78;
    h->m_64 = f64;
    h->m_7c = f7c;
    h->m_68 = f68;
    h->m_30 = V_Sub(k->m_pos, *dir);                // pos is never read in the original
    h->m_last.x = h->m_last.y = h->m_last.z = 0.0f;
    h->m_8c = k->m_pos;
    if ((h->m_98 == 0 || h->m_98 == 1) && h->m_9c == 0) {
        c_Vector3 d, u;
        d.Set(0.0f, 1.0f, 0.0f);
        u.Set(0.0f, 0.0f, 1.0f);
        m = n->GetWorld();
        c_Vector3 p = m.Pos();
        d = GUI_Project(d, m.m);
        u = GUI_Project(u, m.m);
        d = V_Sub(d, p);
        u = V_Sub(u, p);
        u = d.Cross(u).Cross(d);
        d.Normalize();
        u.Normalize();
        GAM_MatFromDirUpT(&d, &u, m.m);
        h->m_a0 = GUI_Project(h->m_a0.Sub(p), m.m);
        h->m_ac = GUI_Project(h->m_ac, m.m);
        h->m_b8 = GUI_Project(h->m_b8, m.m);
        h->m_9c = 1;
    }
    return 0;
}

// STUB: GAME 0x1012dd30 float load order, vector temporaries
int GAM_HangFollow(s_GAM_hang *h, c_PHS_dynamo *k, float dist)
{
    float dx = h->m_30.x - k->m_pos.x;
    float dy = h->m_30.y - k->m_pos.y;
    float l = (float)sqrt(dy * dy + dx * dx);
    if (l >= 0.001f) {
        c_Vector3 n, d, side;
        l = 1.0f / l;
        n.x = l * dx;
        n.y = l * dy;
        n.z = 0.0f;
        d = n;
        side.x = -n.y;
        side.y = n.x;
        side.z = 0.0f;
        dx = k->m_pos.x - h->m_8c.x;
        dy = k->m_pos.y - h->m_8c.y;
        l = (float)sqrt(dy * dy + dx * dx);
        if (l >= 0.001f) {
            if (n.x * dy + dx * side.x > 0.0f)
                side = V_Neg(side);
            float f = ((n.x * dx + n.y * dy) / l + 1.0f) * g_1020a210;
            d.x = side.x * f + n.x;
            d.y = side.y * f + d.y;
        }
        d.z = g_1020a208;
        l = 1.0f / (float)sqrt(d.y * d.y + d.z * d.z + d.x * d.x);
        d.x *= l;
        d.y *= l;
        d.z *= l;
        h->m_30 = V_Add(V_Mul(d, dist), k->m_pos);
        h->m_3c = V_Neg(d);
        h->m_48.z = 0.0f;
        h->m_48.x = -h->m_3c.y;
        h->m_48.y = h->m_3c.x;
        h->m_48 = V_CrossR(h->m_48, h->m_3c);
        V_Norm(&h->m_48);
    }
    h->m_8c = k->m_pos;
    return 0;
}

// STUB: GAME 0x1012e030 load order of the matrix position
int GAM_HangFromNode(s_GAM_hang *h, c_GAM_wnode *n)
{
    c_Matrix m;
    c_Vector3 p, d, u;
    d.Set(0.0f, 1.0f, 0.0f);
    u.Set(0.0f, 0.0f, 1.0f);
    m = n->GetWorld();
    p = m.Pos();
    d = V_ProjectR(d, m.m);
    u = V_ProjectR(u, m.m);
    d = V_Sub(d, p);
    u = d.Cross(u = u.Sub(p)).Cross(d);
    d.Normalize();
    u.Normalize();
    GAM_MatFromDirUp(&d, &u, m.m);
    h->m_pos = GUI_Project(h->m_a0, m.m).Add(p);
    h->m_dir = GUI_Project(h->m_ac, m.m);
    h->m_up = GUI_Project(h->m_b8, m.m);
    return 0;
}

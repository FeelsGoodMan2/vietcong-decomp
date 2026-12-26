// logs.dll: inverse kinematics: movement of the skeleton against the world with bending of a leg (0x100581b0).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void Inc(c_Vector3 b); // 0x100298c0
    c_Vector3 Minus(c_Vector3 b); // 0x10010ec0
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    __forceinline void Mul(float k) { x *= k; y *= k; z *= k; }
    __forceinline void Mul2(float k) { x = k * x; y = k * y; z = k * z; }
    __forceinline void Normalize2()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f)
            Mul2(1.0f / l);
    }

    __forceinline void Normalize()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f) {
            l = 1.0f / l;
            x *= l;
            y *= l;
            z *= l;
        }
    }
};

struct s_Quat {
    float w, x, y, z;
    s_Quat() {}
    void SetAxis(float angle, float ax, float ay, float az); // 0x1005c120
};

struct c_cface;

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_IKHit {
    int m_n;                    // +0x00
    c_cface **m_f;              // +0x04
    c_Vector3 m_dir;            // +0x08
    float m_t;                  // +0x14
    c_Vector3 m_pos;            // +0x18
    c_Vector3 m_normal;         // +0x24
};

struct s_ColSphere {            // 0x10 bytes
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_IKParent {
    int _00;
    char *m_4;                  // +0x04
    int _08;
    int m_type;                 // +0x0c
};

struct s_IKNode;

struct s_IKBone {
    int m_0;                    // +0x00
    s_IKParent *m_4;            // +0x04
    int _08[32];
    s_IKBone *m_88;             // +0x88
    int _8c[5];
    s_IKNode *m_node;           // +0xa0
};

struct s_IKNode {
    int m_flags;                // +0x00
    int _04[3];
    c_Vector3 m_pos;            // +0x10
    int _1c[37];
    float m_len;                // +0xb0
    s_IKBone *m_bone;           // +0xb4
    s_IKNode *m_parent;         // +0xb8
    s_IKNode **m_child;         // +0xbc
};

struct s_ColQuery {
    int m_n;                    // +0x00
    c_cface **m_f;              // +0x04
    c_Vector3 m_dir;            // +0x08
    float m_t;                  // +0x14
    c_Vector3 m_pos;            // +0x18
    c_Vector3 m_normal;         // +0x24
    s_IKNode *m_bone;           // +0x30
    s_ColSphere *m_sph;         // +0x34
    c_Vector3 m_centre;         // +0x38
};

struct s_ColSkelet {
    int _00[3];
    s_ColSphere *m_c;           // +0x0c
};

class c_ISKE {
public:
    int _00[16];
    s_ColSkelet *m_40;          // +0x40
};

struct s_IKSke {
    int _00[7];
    s_IKBone **m_1c;            // +0x1c
};

class c_RenDev {
public:
#define V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f)
    virtual HWND GetWnd();      // +0x60
};

extern c_RenDev *g_1036f8a0;
extern c_cface *g_1036f8a8[];
extern s_ColSphere *g_103728b0;

int CALC_InterCFaceSphere(c_cface *f, s_sphere *s); // 0x10028710
int LOG_100579c0(c_Vector3 *a, float r, s_IKHit *h); // 0x100579c0
void LOG_1008d3f0(c_Vector3 *v, s_Quat *q, c_Vector3 *r); // 0x1008d3f0
int LOG_100a33c0(c_Vector3 *pos, float r, unsigned int max, c_cface **out); // 0x100a33c0

static __forceinline c_Vector3 IK_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 IK_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 IK_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 IK_Mul(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

static __forceinline void IK_Scale(c_Vector3 &a, float k)
{
    a.x *= k;
    a.y *= k;
    a.z *= k;
}

static __forceinline c_Vector3 IK_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static __forceinline float IK_Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static __forceinline float IK_Len(const c_Vector3 &a)
{
    return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

static __forceinline float IK_LenV(c_Vector3 a)
{
    return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

class c_IK {
public:
    int m_0;                    // +0x00
    float m_time;               // +0x04
    c_ISKE *m_iske;             // +0x08
    s_IKSke *m_ske;             // +0x0c
    s_IKNode *m_root;           // +0x10
    int m_nFix;                 // +0x14
    int m_size;                 // +0x18
    c_Vector3 *m_v;             // +0x1c

    void M_100576a0(s_IKNode *n); // 0x100576a0
    void M_10057900(s_IKNode *n); // 0x10057900
    void M_10057a70(s_ColQuery *q); // 0x10057a70
    void M_10057d50(s_IKBone *b, c_Vector3 *from, c_Vector3 *to); // 0x10057d50
    float M_100581b0(c_Vector3 *v, int a, int b);
};

// moves the figure by *v, returns the part of the way that is free; *v becomes what is left of it
// STUB: LOGS 0x100581b0 complete; registers and stack slots; real-data differential run OK
float c_IK::M_100581b0(c_Vector3 *v, int a, int b)
{
    if ((unsigned int)b > 1)
        return 1.0f;
    float res = 1.0f;
    c_Vector3 *p = m_v;
    c_Vector3 half = IK_Mul(*v, 0.5f);
    c_Vector3 mid;
    mid.z = half.z + p->z;
    mid.y = half.y + p->y;
    mid.x = half.x + p->x;
    int n = LOG_100a33c0(&mid, IK_Len(half) + m_iske->m_40->m_c->m_r, 0x400, g_1036f8a8);
    s_IKHit h;
    h.m_n = n;
    h.m_f = g_1036f8a8;
    h.m_dir = *v;
    h.m_t = 1.0f;
    g_103728b0 = 0;
    {
        s_sphere s;
        s.m_pos = *p;
        s.m_r = m_iske->m_40->m_c->m_r;
        for (int i = 0; i < h.m_n; i++)
            if (CALC_InterCFaceSphere(h.m_f[i], &s))
                goto found;
    }
    if (!LOG_100579c0(p, m_iske->m_40->m_c->m_r, &h))
        return res;
found:
    s_ColQuery q;
    memset(&q, 0, sizeof(q));
    q.m_n = n;
    q.m_f = g_1036f8a8;
    q.m_dir = h.m_dir;
    q.m_t = 1.0f;
    M_10057a70(&q);
    if (q.m_t < 1.0f && q.m_bone) {
        if (q.m_t < 0.0f)
            q.m_t = 0.0f;
        c_Vector3 dir = q.m_dir;
        dir.Normalize();
        s_IKBone *bone;
        switch (q.m_bone->m_bone->m_4->m_type) {
        case 2:
        case 7:
        case 15:
        case 16:
        case 20:
        case 21:
            return res;
        case 8:
        case 9:
        case 10:
            bone = m_ske->m_1c[8];
            break;
        case 3:
        case 4:
        case 5:
            bone = m_ske->m_1c[3];
            break;
        default:
            return res;
        }
        if (a & 1)
            return q.m_t;
        c_Vector3 slide;
        float slideLen, k;
        if (b == 0) {
            // direction along the face that was hit
            slide = IK_Cross(IK_Cross(q.m_normal, dir), q.m_normal);
            slide.Normalize();
            slideLen = IK_Dot(slide, slide);
            k = 1.0f - (float)fabs(IK_Dot(q.m_dir, q.m_normal) / IK_Len(q.m_dir));
        } else {
            slideLen = 0.0f;
            k = 0.0f;
        }
        c_Vector3 knee = bone->m_node->m_parent->m_pos;
        res = IK_Len(IK_SubV(q.m_pos, bone->m_node->m_parent->m_pos)) / bone->m_node->m_len;
        if (res > 1.0f)
            res = 1.0f;
        else if (res < 0.0f)
            res = 0.0f;
        char text[128];
        sprintf(text, "%3.5f", res);
        SetWindowTextA(g_1036f8a0->GetWnd(), text);

        IK_Scale(slide, IK_Len(IK_Mul(q.m_dir, k)));
        IK_Scale(q.m_dir, 1.0f - k);
        c_Vector3 foot = bone->m_node->m_pos;
        c_Vector3 way = IK_Mul(q.m_dir, q.m_t);
        c_Vector3 knee1 = IK_Add(knee, way);
        c_Vector3 foot1 = IK_Add(foot, way);
        c_Vector3 centre = IK_Add(q.m_centre, way);
        c_Vector3 hip = bone->m_node->m_parent->m_parent->m_pos;
        res = (IK_LenV(q.m_dir) - IK_LenV(way)) * res / IK_Len(IK_Sub(knee, q.m_centre));
        c_Vector3 g = IK_Sub(hip, knee);
        c_Vector3 axis = IK_Cross(g, IK_Sub(foot, knee));
        s_Quat rot;
        c_Vector3 t, knee2, foot2;
        rot.SetAxis(res, axis.x, axis.y, axis.z);
        t = IK_Sub(knee1, centre);
        LOG_1008d3f0(&t, &rot, &knee2);
        knee2.Inc(centre);
        rot.SetAxis(res, axis.x, axis.y, axis.z);
        t = foot1.Minus(centre);
        LOG_1008d3f0(&t, &rot, &foot2);
        foot2.x += centre.x;
        foot2.y += centre.y;
        foot2.z += centre.z;

        // the hip keeps the length of the thigh
        c_Vector3 w = IK_Sub(IK_Add(hip, q.m_dir), knee2);
        w.Normalize();
        w.Mul(bone->m_node->m_parent->m_len);
        c_Vector3 hip2 = IK_Add(knee2, w);
        c_Vector3 left = IK_Sub(hip2, hip);
        M_10057d50(bone->m_88, &hip2, &knee2);
        M_100576a0(bone->m_88->m_88->m_node);
        M_10057900(bone->m_88->m_88->m_node);
        M_10057d50(bone, &knee2, &foot2);
        M_100576a0(bone->m_88->m_node);
        M_10057900(bone->m_88->m_node);
        res = M_100581b0(&left, 0, b + 1);
        *v = left;
        if (b == 0 && slideLen > 0.0f) {
            M_100576a0(m_root);
            M_10057900(m_root);
            float f = M_100581b0(&slide, 1, 1);
            if (f != 0.0f || k != 1.0f) {
                c_Vector3 e = IK_Mul(slide, f);
                v->x += e.x;
                v->y += e.y;
                v->z += e.z;
                return 1.0f;
            }
        }
    }
    return res;
}

// Swarm 60, part 3: barrel positions of a mounted weapon.
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    c_Vector3 operator-(c_Vector3 v) const;         // 0x100249b0
};
struct s_ED_mat { float m[4][4]; };
struct s_GAM_matrix { float m[4][4]; };
struct s_GAM_hvec { float x, y, z, w; };
c_Vector3 GAM_Dehomogenize(const s_GAM_hvec *h);    // 0x100499d0
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0

struct s_GAM_part60 {
    int _00[3];
    float m_c;
};
class c_GAM_nodW {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    c_Vector3 GetWorldPos()
    {
        s_GAM_matrix m;
        GetWorld(&m);
        return GAM_Dehomogenize((s_GAM_hvec *)&m_c);
    }
    c_Vector3 Transform(c_Vector3 *v)
    {
        s_GAM_matrix m;
        GetWorld(&m);
        return ED_TransformPoint(v, &m_c);
    }
    int _00[3];
    s_ED_mat m_c;                   // +0x0c
    int _4c[4];
    s_GAM_part60 *m_5c;             // +0x5c
    int _60;
    unsigned int m_64;              // +0x64
    void SetC(float v)
    {
        m_5c->m_c = v;
        m_64 |= 4;
    }
};
struct s_GAM_ref60 { int _00; c_GAM_nodW *m_4; };
struct s_GAM_timedVec {
    int Get(c_Vector3 *out);                        // 0x1017f240
    int _00[5];
};
class c_GAM_player {
public:
    int _00[0x2a2];
    s_GAM_timedVec m_a88;           // +0xa88
};

inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    return c_Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline c_Vector3 V_Xform(const c_Vector3 &v, const s_ED_mat &m)
{
    float w = 1.0f / (v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + m.m[3][3]);
    return c_Vector3((v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0]) * w,
                     (v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1]) * w,
                     (v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2]) * w);
}
inline void V_RotMat(s_ED_mat &m, const c_Vector3 &a)
{
    float cx = (float)cos(a.x);
    float cy = (float)cos(a.y);
    float cz = (float)cos(a.z);
    float sx = (float)sin(a.x);
    float sy = (float)sin(a.y);
    float sz = (float)sin(a.z);
    m.m[0][0] = cz * cy;
    m.m[0][1] = -sz * cy;
    m.m[0][2] = sy;
    m.m[0][3] = 0;
    m.m[1][0] = sx * sy * cz + sz * cx;
    m.m[1][1] = cz * cx - sy * sz * sx;
    m.m[1][2] = -sx * cy;
    m.m[1][3] = 0;
    m.m[2][0] = sz * sx - cz * sy * cx;
    m.m[2][1] = sy * sz * cx + sx * cz;
    m.m[2][2] = cy * cx;
    m.m[2][3] = 0;
    m.m[3][0] = 0;
    m.m[3][1] = 0;
    m.m[3][2] = 0;
    m.m[3][3] = 1.0f;
}

class c_GAM_mwp {
public:
    void GetBarrel(c_GAM_player *p, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, int d);
    int _00[0x13];
    s_GAM_ref60 *m_4c;              // +0x4c
    int _50;
    s_GAM_ref60 *m_54;              // +0x54
    s_GAM_ref60 *m_58;              // +0x58
    int _5c[0x10];
    float m_9c;                     // +0x9c
};

// STUB: GAME 0x101d03d0 local slot order (angles) and vector copy registers
void c_GAM_mwp::GetBarrel(c_GAM_player *p, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, int d)
{
    if (a) {
        m_4c->m_4->SetC(m_9c * 0.7f);
        *a = m_58->m_4->GetWorldPos();
        m_4c->m_4->SetC(m_9c);
    }
    c_Vector3 pos;
    if (b || c)
        pos = m_54->m_4->GetWorldPos();
    {
    c_Vector3 ang;
    s_ED_mat rot;
    if (d && p && p->m_a88.Get(&ang))
        V_RotMat(rot, ang);
    else
        d = 0;
    if (b) {
        c_Vector3 v(0.0f, 1.0f, 0.0f);
        if (d)
            v = V_Xform(v, rot);
        *b = V_Sub(m_54->m_4->Transform(&v), pos);
    }
    if (c) {
        c_Vector3 v(0.0f, 0.0f, 1.0f);
        if (d)
            v = V_Xform(v, rot);
        *c = m_54->m_4->Transform(&v) - pos;
    }
    }
}

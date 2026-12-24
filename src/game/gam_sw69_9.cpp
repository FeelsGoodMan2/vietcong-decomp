// Swarm 69, part 9: helicopter or gun position pieces (lights).
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    void Scale(float f)
    {
        x *= f;
        y *= f;
        z *= f;
    }
    void Normalize()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f)
            Scale(1.0f / l);
    }
    c_Vector3 &operator+=(const c_Vector3 &b)
    {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    c_Vector3 &operator-=(const c_Vector3 &b)
    {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }
};
inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

struct s_ED_mat { float m[4][4]; };
struct s_GAM_mat4 { float m[16]; };
struct s_GAM_mat16 { float m[16]; };
s_GAM_mat4 GAM_Identity();                          // 0x101313b0
s_GAM_mat4 GAM_RotZ(float a);                       // 0x100d6f60
s_GAM_mat4 GAM_MatMul(s_GAM_mat4 a, s_GAM_mat4 b);  // 0x10033250
class c_ske_skelet;
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *out);

static __forceinline s_GAM_mat4 RotXi(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    s_GAM_mat4 m = GAM_Identity();
    m.m[5] = c;
    m.m[10] = c;
    m.m[6] = -s;
    m.m[9] = s;
    return m;
}

static __forceinline c_Vector3 TransformI(c_Vector3 *p, s_ED_mat *m)
{
    if (!m) {
        return *p;
    }
    c_Vector3 r;
    c_Vector3 *q = p;
    float w = 1.0f / (q->x * m->m[0][3] + q->z * m->m[2][3] + q->y * m->m[1][3] + m->m[3][3]);
    float v = (q->x * m->m[0][0] + q->z * m->m[2][0] + q->y * m->m[1][0] + m->m[3][0]) * w;
    r.x = v;
    r.y = (q->x * m->m[0][1] + q->z * m->m[2][1] + q->y * m->m[1][1] + m->m[3][1]) * w;
    r.z = (q->x * m->m[0][2] + q->z * m->m[2][2] + q->y * m->m[1][2] + m->m[3][2]) * w;
    return r;
}
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0

struct s_GAM_pieceM {
    float m_0, m_4, m_8, m_c;
    float m_10, m_14;
    float m_18, m_1c;
    int m_20;
    int m_24;
    c_Vector3 m_28;
    c_Vector3 m_34;
};

class c_GAM_plyA {
public:
    void GetPiece(s_GAM_pieceM *m, int i);          // 0x101b5e90
    int _00[0xde];
    c_ske_skelet **m_378;                           // +0x378
    int _37c[0x18d];
    float m_9b0, m_9b4;                             // +0x9b0
};

// STUB: GAME 0x101b5e90 matrix argument temporaries, frame 0x80 bytes larger; logic complete
void c_GAM_plyA::GetPiece(s_GAM_pieceM *m, int i)
{
    s_GAM_mat4 mat;
    switch ((unsigned int)i) {
    case 0: {
        m->m_0 = 0.968627453f;
        m->m_4 = 0.921568632f;
        m->m_8 = 0.650980413f;
        m->m_c = 10.0f;
        m->m_18 = 0.2f;
        m->m_1c = 1.0f;
        m->m_20 = 0x81;
        m->m_34.x = 0;
        m->m_34.y = 1.0f;
        m->m_34.z = 0;
        m->m_10 = (float)cos(0.1745329238474369);
        m->m_14 = (float)cos(0.69813169538974762);
        mat = GAM_MatMul(GAM_RotZ(m_9b4), RotXi(m_9b0));
        m->m_34 = TransformI(&m->m_34, (s_ED_mat *)&mat);
        m->m_24 = 0;
        SKE_GetBoneEndLoc(*m_378, 0xd, &m->m_28);
        m->m_28 -= V_Mul(m->m_34, 1.5f);
        break;
    }
    case 1:
    case 2: {
        m->m_0 = 0.5f;
        m->m_4 = 0.5f;
        m->m_8 = 0.5f;
        m->m_c = 7.0f;
        m->m_18 = 0;
        m->m_1c = 1.0f;
        m->m_20 = 0x81;
        m->m_10 = (float)cos(0.52359877154231071);
        m->m_14 = (float)cos(1.5707963146269321);
        c_Vector3 ofs;
        if (i == 2) {
            ofs.x = 2.0f;
            m->m_34.x = -0.8f;
        } else {
            ofs.x = -2.0f;
            m->m_34.x = 0.8f;
        }
        m->m_34.y = 1.0f;
        m->m_34.z = 0;
        ofs.y = 0;
        ofs.z = 0;
        m->m_34.Normalize();
        mat = GAM_MatMul(GAM_RotZ(m_9b4), RotXi(m_9b0));
        m->m_34 = TransformI(&m->m_34, (s_ED_mat *)&mat);
        m->m_24 = 0;
        SKE_GetBoneEndLoc(*m_378, 0xd, &m->m_28);
        m->m_28 -= V_Mul(m->m_34, 1.5f);
        m->m_28 += ED_TransformPoint(&ofs, (s_ED_mat *)&mat);
        break;
    }
    }
}

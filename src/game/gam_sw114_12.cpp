// Camera track: sample the two key tracks and rebuild the camera basis.
#include <math.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
struct s_GAM_mtl30 {
    int m_t;
    c_Vector3 m_4;                  // position
    c_Vector3 m_10;                 // direction
    c_Vector3 m_1c;                 // up
    float m_28, m_2c;
};
struct s_GAM_key5 {
    int m_t;
    c_Vector3 m_4;                  // target position
    int m_10;
};
class c_ED_tracks {
public:
    int SampleKey(int t, s_GAM_mtl30 *out, s_GAM_key5 *k);
    int Near(int frame, s_GAM_mtl30 *out, int dir); // 0x10026090
    int Near5(int frame, s_GAM_key5 *out, int dir); // 0x100262a0
    int Mix(s_GAM_mtl30 *a, s_GAM_mtl30 *b, int t, s_GAM_mtl30 *out, c_Vector3 *vel); // 0x10026f40
    int Interp(s_GAM_key5 *a, s_GAM_key5 *b, int t, s_GAM_key5 *out, c_Vector3 *dir);  // 0x10027280
    void Def(s_GAM_mtl30 *out)
    {
        if (out)
            *out = m_100;
    }
    void Base(s_GAM_key5 *out)
    {
        if (out && m_1a4 == 2)
            *out = m_160;
    }

    int _00[0x40];
    s_GAM_mtl30 m_100;              // +0x100
    int _130[0xc];
    s_GAM_key5 m_160;               // +0x160
    int _174[0xc];
    int m_1a4;
};

__forceinline c_Vector3 GAM_Cross114(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static __forceinline c_Vector3 GAM_Sub114(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline void GAM_Norm114(c_Vector3 &v)
{
    float len = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len > 0.0f) {
        len = 1.0f / len;
        v.x = v.x * len;
        v.y = v.y * len;
        v.z = v.z * len;
    }
}

// FUNCTION: GAME 0x10026b40
int c_ED_tracks::SampleKey(int t, s_GAM_mtl30 *out, s_GAM_key5 *k)
{
    int mixA = 1, mixB = 1;
    s_GAM_mtl30 a1, a2, r;
    s_GAM_key5 b1, b2, s;
    int i = Near(t, &a1, 1);
    if (i == 0x80000001)
        return 0x80000001;
    int j = Near(t, &a2, 2);
    if (j == 0x80000001)
        return 0x80000001;
    if (i == 0x80000002 && j == i)
        mixA = 0;
    else {
        if (i == 0x80000002)
            a1 = a2;
        if (j == 0x80000002)
            a2 = a1;
    }
    i = Near5(t, &b1, 1);
    if (i == 0x80000001)
        return 0x80000001;
    j = Near5(t, &b2, 2);
    if (j == 0x80000001)
        return 0x80000001;
    if (i == 0x80000002 && j == i)
        mixB = 0;
    else {
        if (i == 0x80000002)
            b1 = b2;
        if (j == 0x80000002)
            b2 = b1;
    }
    if (mixA)
        Mix(&a1, &a2, t, &r, 0);
    else {
        s_GAM_mtl30 tmp;
        Def(&tmp);
        r = tmp;
    }
    if (mixB)
        Interp(&b1, &b2, t, &s, 0);
    else {
        Base(&b2);
        s = b2;
    }
    c_Vector3 side;
    side = GAM_Cross114(r.m_10, r.m_1c);
    GAM_Norm114(side);
    r.m_10 = GAM_Sub114(s.m_4, r.m_4);
    GAM_Norm114(r.m_10);
    r.m_1c = GAM_Cross114(side, r.m_10);
    GAM_Norm114(r.m_1c);
    *out = r;
    *k = s;
    out->m_t = t;
    k->m_t = t;
    return 0;
}

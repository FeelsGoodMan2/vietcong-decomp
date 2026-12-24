// AI: find a way to throw a grenade at the target point and prepare the throw.
#include <math.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Mul(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}
inline float V_Len(const c_Vector3 &v) { return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

class c_PHS_do;
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *a, c_Vector3 *b, int n, c_PHS_do *o, int m);
__declspec(dllimport) int PHS_CountThrowingPower(c_Vector3 *from, float angle, c_Vector3 *to, c_Vector3 *power, float *t, int *n, c_Vector3 *path, float time);

class c_GAM_player {
public:
    c_Vector3 GetViewPos(int a);                    // 0x1018bba0
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
};
struct s_GAM_pos {
    c_Vector3 m_p;
    float Dist2(c_Vector3 v);                       // 0x10193cb0
};

class c_GAM_ai7 {
public:
    int Func_10198cb0(float *a);                    // 0x10198cb0

    c_GAM_player *m_0;
    int _004[0x2de];
    float m_b7c;                    // +0xb7c
    float m_b80;                    // +0xb80
    int _b84[0x20];
    int m_c04;                      // +0xc04
    int _c08[2];
    c_Vector3 m_c10;                // +0xc10
    c_Vector3 m_c1c;                // +0xc1c
    float m_c28;                    // +0xc28
    float m_c2c;                    // +0xc2c
};

// STUB: GAME 0x10198cb0 frame size and stack slots
int c_GAM_ai7::Func_10198cb0(float *a)
{
    float angles[2] = { 0.785398185f, 1.04719758f };
    c_Vector3 dirs[4][5] = {
        { { 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f } },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } },
        { { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } }
    };
    int r = rand() % 4;
    c_Vector3 from = m_0->GetViewPos(0);
    from.z += 0.2f;
    float time = (float)sqrt(((s_GAM_pos *)&from)->Dist2(m_c10)) * 0.222222224f;
    if (time < 2.0f)
        time = 2.0f;
    c_Vector3 path[32];
    c_Vector3 prev;
    c_Vector3 d;
    for (unsigned int i = 0; i < 5; i++) {
        int n = 32;
        float ang = angles[rand() % 2];
        float k = rand() * 3.05185094e-05f * 2.0f + 1.0f;
        c_Vector3 p = V_Add(m_c10, V_Mul(dirs[r][i], k));
        if (!PHS_CountThrowingPower(&from, ang, &p, &m_c1c, &m_c2c, &n, path, time))
            continue;
        if (V_Len(m_c1c) > 20.0f)
            continue;
        prev = from;
        unsigned int j;
        for (j = 0; j < (unsigned int)n; j++) {
            d = V_Sub(path[j], prev);
            if (COL_GetLineCollision(&prev, &d, 0, 0, 1))
                break;
            prev = path[j];
        }
        if (j < (unsigned int)n)
            continue;
        d = V_Sub(m_c10, prev);
        if (COL_GetLineCollision(&prev, &d, 0, 0, 1))
            continue;
        m_c2c = 5.0f - m_c2c;
        if (a)
            m_c2c -= *a;
        else
            m_c2c -= rand() * 3.05185094e-05f * m_b7c;
        if (m_c2c < 1.5f)
            m_c2c = 1.5f;
        if (m_c2c > 5.0f)
            m_c2c = 5.0f;
        if (!a && m_b80 > 0.0f) {
            m_c1c.x *= GAM_Rnd1() * m_b80 * 0.1f + 1.0f;
            m_c1c.y *= GAM_Rnd1() * m_b80 * 0.1f + 1.0f;
        }
        m_0->SelectWeapon(4);
        prev = m_c1c;
        m_c04 = 2;
        float l = (float)sqrt(prev.x * prev.x + prev.y * prev.y);
        if (l > 0.0f) {
            float s = 1.0f / l;
            prev.x *= s;
            prev.y *= s;
        }
        m_c28 = (float)atan2(prev.x, prev.y);
        return 1;
    }
    return 0;
}

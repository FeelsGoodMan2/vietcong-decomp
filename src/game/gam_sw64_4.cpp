// Camera and sound after the end of a mission: flight to the dead player, to his killer and back.
#include <windows.h>
#include <math.h>

__declspec(dllimport) void COM_SndExt_PlayerFade_All(float t, float v);
__declspec(dllimport) int SNDS_Music_Play(unsigned long id, unsigned long t, void *p);
__declspec(dllimport) int SNDS_SetEnvironment(unsigned long a, unsigned long b, float k);
__declspec(dllimport) void COM_SPO_CameraTeleported();
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);

class c_Vector3 { public: float x, y, z; c_Vector3() {} };

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual c_Vector3 *GetCamPos();                 // +0x70
};
class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    c_Vector3 *GetPos();                            // 0x1018b9d0
    float Get_fc();                                 // 0x1018ba30
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
};
class c_GAM_endCam {
public:
    void Start(float dt);                           // 0x10132500
    c_Vector3 Get(c_GAM_player *pl, float a, c_Vector3 *look); // 0x10132360
    void BeginFly(const c_Vector3 &d);
    int Fly(c_GAM_player *pl, float dt, c_Vector3 &p, c_Vector3 &look, c_Vector3 &half);
    void LookAround(c_GAM_player *pl, c_GAM_player *next, c_Vector3 &look, c_Vector3 &d);

    int m_0;                        // state
    c_GAM_player *m_4;
    c_GAM_player *m_8;              // killer
    float m_c;                      // time from the start
    float m_10;                     // time in the state
    float m_14;                     // angle
    float m_18;                     // wanted angle
    float m_1c;                     // turning speed
    float m_20;
    int m_24;
    c_Vector3 m_28;                 // start of the flight
    c_Vector3 m_34;
    c_Vector3 m_40;                 // side direction of the flight
    float m_4c;
    float m_50;                     // half time of the flight
    float m_54;
    float m_58;
    float m_5c;
    float m_60;
    int m_64;
    c_Vector3 m_68;                 // position
    c_Vector3 m_74;                 // direction
    c_Vector3 m_80;                 // position in the last step
    c_Vector3 m_8c;                 // direction in the last step
    unsigned long m_98;             // sound environment
    float m_9c;
};

extern c_GAM_drv7 *g_1077748c;
extern int g_10777fcc;
extern int g_10777fd8;
extern int g_10778124;
extern int g_1077812c;
extern c_GAM_player *g_1080d458;
void GAM_1011e020(float a, float b);                // 0x1011e020

__forceinline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
__forceinline c_Vector3 V_Mul(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}
__forceinline c_Vector3 V_Div(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x / k;
    r.y = a.y / k;
    r.z = a.z / k;
    return r;
}
__forceinline void V_AddTo(c_Vector3 *a, c_Vector3 b)
{
    a->x += b.x;
    a->y += b.y;
    a->z += b.z;
}
__forceinline float V_Len(const c_Vector3 &v) { return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }
__forceinline void V_Norm(c_Vector3 *v)
{
    float l = V_Len(*v);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}
inline void CAM_SetMode5()
{
    if (g_10778124 != 5) {
        COM_SPO_CameraTeleported();
        g_10778124 = 5;
    }
}

// Starts an accelerated flight that leaves the camera sideways to d.
__forceinline void c_GAM_endCam::BeginFly(const c_Vector3 &d)
{
    m_60 = m_54 / m_50;
    m_5c = m_60 * m_50 * m_50 * 0.5f;
    m_40.x = -d.y;
    m_40.y = d.x;
    m_40.z = 0.0f;
    V_Norm(&m_40);
}

// One step of the flight behind the given player; 0 at its end.
__forceinline int c_GAM_endCam::Fly(c_GAM_player *pl, float dt, c_Vector3 &p, c_Vector3 &look, c_Vector3 &half)
{
    m_10 += dt;
    p = Get(pl, m_18, &look);
    m_64 = 2;
    half = V_Sub(p, m_28);
    half.x *= 0.5f;
    half.y *= 0.5f;
    half.z *= 0.5f;
    float len = V_Len(half);
    if (m_10 < m_50) {
        if (m_50 < 0.0001f) {
            m_68 = m_28;
        } else {
            float t = m_10 / m_50;
            float tt = m_50 * m_50;
            float acc = (len + len) / tt;
            float s = tt * t * t * acc * 0.5f;
            m_68 = V_Div(V_Mul(half, s), len);
            float u = m_50 - m_10;
            V_AddTo(&m_68, V_Mul(m_40, m_5c - u * m_60 * u * 0.5f));
            V_AddTo(&m_68, m_28);
        }
    } else if (m_50 + m_50 > m_10) {
        float t = 2.0f - m_10 / m_50;
        float tt = m_50 * m_50;
        float acc = (len + len) / tt;
            float s = tt * t * t * acc * 0.5f;
        m_68 = V_Sub(p, V_Div(V_Mul(half, s), len));
        float u = m_10 - m_50;
        V_AddTo(&m_68, V_Mul(m_40, m_5c - u * m_60 * u * 0.5f));
    } else {
        return 0;
    }
    m_74 = V_Sub(look, m_68);
    V_Norm(&m_74);
    return 1;
}

// Turns around one player and, in the last quarter, looks over to the next one.
__forceinline void c_GAM_endCam::LookAround(c_GAM_player *pl, c_GAM_player *next, c_Vector3 &look, c_Vector3 &d)
{
    m_64 = 2;
    m_68 = Get(pl, m_14, &look);
    d = V_Sub(look, m_68);
    V_Norm(&d);
    if (m_14 + 1.5707964f >= m_18) {
        float k = 1.0f - (m_18 - m_14) * 0.63661975f;
        if (k >= 1.0f)
            k = 1.0f;
        else if (k <= 0.0f)
            k = 0.0f;
        Get(next, 0.0f, &look);
        c_Vector3 e = V_Sub(look, m_68);
        V_Norm(&e);
        float s = ((float)sin(k * 3.1415927f - 1.5707964f) + 1.0f) * 0.5f;
        m_74 = V_Add(V_Mul(e, s), V_Mul(d, 1.0f - s));
        V_Norm(&m_74);
    } else {
        m_74 = d;
    }
}

// STUB: GAME 0x10132500 vector temporaries (frame 0x54 smaller) and placement of the two look around blocks
void c_GAM_endCam::Start(float dt)
{
    c_Vector3 look, d, a, p;
    float old, now, k;

    old = m_c;
    m_c = dt + m_c;
    now = m_c;
    if (m_4) {
        if (now > 7.0f && old <= 7.0f)
            SNDS_Music_Play(0x2d, 100, (void *)3);
        if (now > 15.0f && old <= 15.0f)
            COM_SndExt_PlayerFade_All(10.0f, 0.5f);
    }
    m_9c = dt + m_9c;
    k = m_9c * 0.1f;
    if (k > 1.0f)
        k = 1.0f;
    SNDS_SetEnvironment(m_98, m_98 + 1000, 1.0f - k);

    switch (m_0) {
    case 1:
        if (!m_4) {
            m_10 = 0.0f;
            m_0 = 9;
        case 9:
            old = m_10;
            m_10 = dt + m_10;
            now = m_10;
            if (now > 3.0f && old <= 3.0f)
                GAM_1011e020(1.0f, 5.0f);
            if (now > 5.0f && old <= 5.0f)
                m_20 = 0.01f;
            if (m_20 > 0.0f)
                m_20 = dt + m_20;
            if (now > 8.0f && old <= 8.0f)
                g_10777fd8 = 1;
            if (now > 4.0f && old <= 4.0f)
                COM_SndExt_PlayerFade_All(5.0f, 0.0f);
            break;
        }
        if (g_10777fcc) {
            m_10 = 0.0f;
            m_0 = 8;
            m_14 = g_1080d458->Get_fc();
            CAM_SetMode5();
        case 8:
            old = m_10;
            m_10 = dt + m_10;
            now = m_10;
            if (now > 5.0f && old <= 5.0f)
                GAM_1011e020(0.5f, 10.0f);
            if (now > 12.0f && old <= 12.0f)
                m_20 = 0.01f;
            if (m_20 > 0.0f)
                m_20 = dt + m_20;
            m_64 = 2;
            m_68 = Get(m_4, m_14, &look);
            d = V_Sub(look, m_68);
            V_Norm(&d);
            m_74 = d;
            break;
        }
        if (m_4 == g_1080d458) {
            m_14 = g_1080d458->Get_fc();
            m_14 = COM_hlp_SetZero2Pi(m_14);
            m_1c = 1.0f;
            m_10 = 0.0f;
            CAM_SetMode5();
            if (m_8 && m_8 != m_4) {
                m_0 = 3;
                goto around;
            }
            m_0 = 7;
            goto stay;
        }
        m_10 = dt + m_10;
        if (m_10 <= 3.0f && g_1080d458 && !g_1080d458->Is_2d0_08_NotPositive())
            break;
        {
            m_0 = 2;
            m_1c = 1.0f;
            a = g_1080d458->Get_d0();
            d = V_Sub(m_4->Get_d0(), a);
            m_18 = (float)atan2(d.x, d.y);
            m_18 = COM_hlp_SetZero2Pi(m_18) + 6.2831855f;
            m_50 = V_Len(d) * 0.033333335f;
            if (m_50 > 4.0f)
                m_50 = 4.0f;
            if (m_50 < 0.6f)
                m_50 = 0.6f;
            m_10 = 0.0f;
            m_18 += 3.1415927f;
            m_28 = *g_1077748c->GetCamPos();
            m_54 = 1.0f;
            BeginFly(d);
            dt = 0.0f;
            CAM_SetMode5();
            g_1077812c = 0;
        }
    case 2:
        if (Fly(m_4, dt, p, look, d))
            break;
        if (m_8 && m_8 != m_4)
            m_0 = 3;
        else
            m_0 = 7;
        m_14 = m_18;
        m_14 = COM_hlp_SetZero2Pi(m_14);
        dt = 0.0f;
    case 3:
    around:
        if (m_8) {
            a = m_4->Get_d0();
            d = V_Sub(m_8->Get_d0(), a);
            m_18 = (float)atan2(d.x, d.y);
            m_18 = COM_hlp_SetZero2Pi(m_18) + 6.2831855f;
            Get(m_8, m_18, &look);
        } else {
            m_18 = 3.402823466e+38f;
        }
        m_1c = dt * 0.2f + m_1c;
        m_14 = m_1c * dt + m_14;
        if (m_14 < m_18)
            goto look4;
        {
            m_0 = 4;
            a = m_8->Get_d0();
            m_50 = V_Len(V_Sub(*m_4->GetPos(), a)) * 0.033333335f;
            if (m_50 > 4.0f)
                m_50 = 4.0f;
            if (m_50 < 0.6f)
                m_50 = 0.6f;
            m_10 = 0.0f;
            m_18 += 3.1415927f;
            m_28 = *g_1077748c->GetCamPos();
            m_54 = 12.566371f / (6.2831855f / m_1c);
            BeginFly(d);
            dt = 0.0f;
        case 4:
            if (Fly(m_8, dt, p, look, d))
                break;
            m_0 = 5;
            m_14 = m_18;
            m_14 = COM_hlp_SetZero2Pi(m_14);
            dt = 0.0f;
        case 5:
            m_1c = m_1c - dt * 0.4f;
            if (m_1c < 1.0f)
                m_1c = 1.0f;
            a = m_8->Get_d0();
            d = V_Sub(m_4->Get_d0(), a);
            m_18 = (float)atan2(d.x, d.y);
            m_18 = COM_hlp_SetZero2Pi(m_18) + 6.2831855f;
            Get(m_4, m_18, &look);
            m_14 = dt * m_1c + m_14;
            if (m_14 < m_18)
                goto look8;
            {
                m_0 = 6;
                a = m_8->Get_d0();
                m_50 = V_Len(V_Sub(*m_4->GetPos(), a)) * 0.06666667f;
                if (m_50 > 6.0f)
                    m_50 = 6.0f;
                if (m_50 < 1.0f)
                    m_50 = 1.0f;
                m_10 = 0.0f;
                m_18 += 3.1415927f;
                m_28 = *g_1077748c->GetCamPos();
                m_54 = 12.566371f / (6.2831855f / m_1c);
                BeginFly(d);
                dt = 0.0f;
            case 6:
                if (Fly(m_4, dt, p, look, d))
                    break;
                m_0 = 7;
                m_14 = m_18;
                m_14 = COM_hlp_SetZero2Pi(m_14);
                dt = 0.0f;
                m_10 = 0.0f;
            case 7:
            stay:
                old = m_10;
                m_10 = dt + m_10;
                now = m_10;
                if (now > 5.0f && old <= 5.0f)
                    GAM_1011e020(0.5f, 10.0f);
                if (now > 12.0f && old <= 12.0f)
                    m_20 = 0.01f;
                if (m_20 > 0.0f)
                    m_20 = dt + m_20;
                m_1c = m_1c - dt * 0.2f;
                if (m_1c < 0.4f)
                    m_1c = 0.4f;
                m_64 = 2;
                m_14 = dt * m_1c + m_14;
                m_68 = Get(m_4, m_14, &look);
                d = V_Sub(look, m_68);
                V_Norm(&d);
                m_74 = d;
                break;
            }
        }
    look8:
        LookAround(m_8, m_4, look, d);
        break;
    look4:
        LookAround(m_4, m_8, look, d);
        break;
    }

    // smooth
    if (m_80.x == 0.0f && m_80.y == 0.0f && m_80.z == 0.0f) {
        k = 1.0f;
    } else {
        k = dt * 3.0f;
        if (k > 1.0f)
            k = 1.0f;
    }
    float r = 1.0f - k;
    m_68 = V_Add(V_Mul(m_68, k), V_Mul(m_80, r));
    m_74 = V_Add(V_Mul(m_74, k), V_Mul(m_8c, r));
    V_Norm(&m_74);
    m_80 = m_68;
    m_8c = m_74;
}

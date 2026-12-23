// logs.dll: physics object, adding a wheel.
#include "log_phs.h"

extern int g_1017cb04;

inline c_Vector3 Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

inline c_Vector3 Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// grows one wheel array by an element, SET stores it
#define WHEEL_ARR(T, arr, SET) \
    { \
        T *old = arr; \
        arr = new T[m_nWheel + 1]; \
        for (i = 0; i < m_nWheel; i++) \
            arr[i] = old[i]; \
        SET; \
        if (old) \
            delete[] old; \
    }

// returns the number of the wheel
// STUB: LOGS 0x100abe20 scratch registers in the m_244 block, shifts the rest by two bytes
int c_PHS_obj::AddWheel(c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float d, float e, float f, float g, float h, float i9, float j, float k, float l,
                        float m, float n, float o, float p, unsigned char q, float r, float s, float t, float u)
{
    int i;
    WHEEL_ARR(c_Vector3, m_23c, m_23c[i] = *a);
    WHEEL_ARR(c_Vector3, m_240, m_240[i] = *b);
    WHEEL_ARR(c_Vector3, m_248, m_248[i] = *c);
    WHEEL_ARR(c_Vector3, m_24c, ;);
    WHEEL_ARR(c_Vector3, m_250, ;);
    WHEEL_ARR(float, m_254, m_254[i] = d);
    WHEEL_ARR(float, m_258, m_258[i] = e);
    WHEEL_ARR(float, m_25c, m_25c[i] = m_258[i]);
    WHEEL_ARR(float, m_264, m_264[i] = g);
    WHEEL_ARR(float, m_268, m_268[i] = h);
    WHEEL_ARR(float, m_26c, m_26c[i] = i9);
    WHEEL_ARR(float, m_270, m_270[i] = j);
    WHEEL_ARR(float, m_280, m_280[i] = k);
    WHEEL_ARR(float, m_284, m_284[i] = l);
    WHEEL_ARR(float, m_288, m_288[i] = m);
    WHEEL_ARR(float, m_294, m_294[i] = 5.0f);
    WHEEL_ARR(float, m_278, m_278[i] = n);
    WHEEL_ARR(float, m_27c, m_27c[i] = o);
    WHEEL_ARR(float, m_274, m_274[i] = p);
    WHEEL_ARR(c_Vector3, m_244, m_244[i] = Add(m_23c[i], Mul(m_240[i], m_25c[i])));
    WHEEL_ARR(float, m_260, m_260[i] = 0);
    WHEEL_ARR(unsigned char, m_2a4, m_2a4[i] = q);
    WHEEL_ARR(float, m_28c, m_28c[i] = r);
    WHEEL_ARR(float, m_290, m_290[i] = s);
    WHEEL_ARR(int, m_29c, m_29c[i] = 0);
    WHEEL_ARR(s_PHS_wheelx, m_298, m_298[i].m_18 = t; m_298[i].m_1c = u);
    WHEEL_ARR(int, m_wheelId, m_wheelId[i] = g_1017cb04);
    m_nWheel++;
    return g_1017cb04++;
}

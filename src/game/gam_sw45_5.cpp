// Swarm 45, part 5: ambient insects, first position and target of each kind.
#include <windows.h>
#include <math.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
__declspec(dllimport) int COM_MAI_Get(float x, float y, float *h);
__declspec(dllimport) float COM_MAI_line_collision(c_Vector3 *a, c_Vector3 *b);

inline float V_Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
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
inline c_Vector3 V_Scale(float s, const c_Vector3 &v)
{
    c_Vector3 r;
    r.x = s * v.x;
    r.y = s * v.y;
    r.z = s * v.z;
    return r;
}
inline c_Vector3 V_Cross(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.z * b.y - a.y * b.z;
    r.y = a.x * b.z - a.z * b.x;
    r.z = a.y * b.x - a.x * b.y;
    return r;
}
inline float V_Len(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline void V_Normalize(c_Vector3 &v)
{
    float l = V_Len(v.x, v.y, v.z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v.x *= l;
        v.y *= l;
        v.z *= l;
    }
}
inline int V_InRange(const c_Vector3 &a, c_Vector3 b, float r)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    float q = r;
    return z * z + y * y + x * x <= q * q;
}

// Random numbers: 0..1, lo..hi, +-(lo..hi), 0..f.
inline double Rnd1() { return (rand() % 1001) * 0.001f; }
inline float Rnd(const float &lo, const float &hi)
{
    float a = lo, b = hi;
    float t = Rnd1() * (b - a) + a;
    return t;
}
inline float RndSign(float &lo, float &hi)
{
    float a = lo, b = hi;
    if ((float)Rnd1() < 0.5f)
        return Rnd(-b, -a);
    return Rnd(a, b);
}
inline float RndTo(float f) { return f * Rnd1(); }
inline int Ground(float x, float y, float *h) { return COM_MAI_Get(x, y, h); }

// Kind A.
struct s_GAM_insA {
    c_Vector3 m_0;                                  // position
    c_Vector3 m_c;                                  // up
    c_Vector3 m_18;                                 // flight direction
    c_Vector3 m_24;                                 // last target
    c_Vector3 m_30;                                 // target
    c_Vector3 m_3c;                                 // home
    float m_48;                                     // wing beats per second
    float m_4c;                                     // speed
    float m_50;                                     // time since the last change
    float m_54;                                     // time to the next change
    float m_58;                                     // radius around home
    float m_5c;                                     // wing phase
    float m_60;                                     // height above home
    unsigned char m_64;                             // variant
};
// Kinds B, C and D.
struct s_GAM_insB {
    c_Vector3 m_0;                                  // position
    c_Vector3 m_c;                                  // flight direction
    c_Vector3 m_18;                                 // up
    c_Vector3 m_24;                                 // last target
    c_Vector3 m_30;                                 // target
    c_Vector3 m_3c;                                 // home
    float m_48;                                     // speed
    float m_4c;                                     // time since the last change
    float m_50;                                     // time to the next change
    float m_54;                                     // radius around home
    float m_58;                                     // wing phase
    float m_5c;                                     // height above home
    unsigned int m_60;                              // 1: not below home, 2: ignore the ground
    unsigned char m_64;                             // variant (B only)
};

extern float g_10202f68;                            // A: height above the ground
extern float g_10202f80;                            // A: number of tries
extern float g_106ad27c, g_106ad1b8;                // A: length of one step
extern int g_10202f8c;                              // B: number of tries
extern float g_10202fa0, g_10202fa4, g_10202fa8, g_10202fac, g_10202fb0; // B: step x/y, step z, above ground
extern int g_10202fd4;                              // C
extern float g_10202ff0, g_10202ff4, g_10202ff8, g_10202ffc, g_10203000;
extern int g_1020301c;                              // D
extern float g_10203038, g_1020303c, g_10203040, g_10203044, g_10203048;

// STUB: GAME 0x100a8270 order of one load and one store
int GAM_InsInitA(s_GAM_insA *g, c_Vector3 *p, float r, unsigned char type, float height)
{
    float h;
    int i;
    if (type >= 7)
        return -1;
    g->m_3c = *p;
    g->m_64 = type;
    g->m_58 = r;
    g->m_60 = height;
    for (i = 0; i < g_10202f80; i++) {
        g->m_0.x = Rnd(-g->m_58, g->m_58) + g->m_3c.x;
        g->m_0.y = Rnd(-g->m_58, g->m_58) + g->m_3c.y;
        g->m_0.z = Rnd(-g->m_58, g->m_60) + g->m_3c.z;
        if (Ground(g->m_0.x, g->m_0.y, &h) && g_10202f68 + h < g->m_0.z && g->m_60 + g->m_3c.z > g->m_30.z &&
            V_InRange(g->m_0, g->m_3c, g->m_58))
            break;
    }
    if (i == g_10202f80) {
        if (!Ground(g->m_3c.x, g->m_3c.y, &h))
            return -2;
        g->m_0.x = g->m_3c.x;
        g->m_0.y = g->m_3c.y;
        g->m_0.z = g_10202f68 + h;
    }
    g->m_24 = g->m_0;
    for (i = 0; i < g_10202f80; i++) {
        g->m_30.x = RndSign(g_106ad27c, g_106ad1b8) + g->m_24.x;
        g->m_30.y = RndSign(g_106ad27c, g_106ad1b8) + g->m_24.y;
        g->m_30.z = RndSign(g_106ad27c, g_106ad1b8) + g->m_24.z;
        if (Ground(g->m_30.x, g->m_30.y, &h) && g_10202f68 + h < g->m_30.z && g->m_3c.z + g->m_60 > g->m_30.z &&
            V_InRange(g->m_30, g->m_3c, g->m_58) && COM_MAI_line_collision(&g->m_24, &g->m_30) >= 1.0f)
            break;
    }
    if (i == g_10202f80) {
        g->m_30 = g->m_24;
        g->m_30.z = g_106ad27c + g->m_30.z;
    }
    g->m_18 = V_Sub(g->m_30, g->m_24);
    V_Normalize(g->m_18);
    g->m_c.x = -g->m_18.y;
    g->m_c.y = g->m_18.x;
    g->m_c.z = 0.0f;
    g->m_48 = 0.0f;
    g->m_4c = 0.0f;
    g->m_50 = 0.0f;
    g->m_54 = 0.0f;
    g->m_c = V_Cross(g->m_18, g->m_c);
    V_Normalize(g->m_c);
    g->m_5c = 0.0f;
    return 0;
}

// Body shared by the kinds B, C and D. ZRND gives the height of the first step.
#define INS_INIT(TYPE, TOP, TRIES, ABOVE, LO, HI, ZLO, ZHI, ZRND) \
    float h; \
    int i; \
    int j; \
    int k; \
    g->m_3c = *p; \
    TYPE \
    g->m_54 = r; \
    g->m_60 = flags; \
    g->m_5c = height; \
    for (i = 0; i < TRIES; i++) { \
        g->m_0.x = Rnd(-g->m_54, g->m_54) + g->m_3c.x; \
        g->m_0.y = Rnd(-g->m_54, g->m_54) + g->m_3c.y; \
        if (0 == (g->m_60 & 1)) \
            g->m_0.z = Rnd(-g->m_54, g->m_5c) + g->m_3c.z; \
        else \
            g->m_0.z = RndTo(g->m_5c) + g->m_3c.z; \
        if (0 == (g->m_60 & 2)) { \
            if (Ground(g->m_0.x, g->m_0.y, &h) && ABOVE + h < g->m_0.z && TOP > g->m_30.z && \
                V_InRange(g->m_0, g->m_3c, g->m_54)) \
                break; \
        } else if (V_InRange(g->m_0, g->m_3c, g->m_54)) \
            break; \
    } \
    if (i == TRIES) { \
        if (0 == (g->m_60 & 2)) { \
            if (!Ground(g->m_3c.x, g->m_3c.y, &h)) \
                return -2; \
            g->m_0.x = g->m_3c.x; \
            g->m_0.y = g->m_3c.y; \
            g->m_0.z = ABOVE + h; \
        } else { \
            g->m_0.x = g->m_3c.x; \
            g->m_0.y = g->m_3c.y; \
            g->m_0.z = Rnd(-g->m_54, g->m_5c) + g->m_3c.z; \
        } \
        if (0 != (g->m_60 & 1) && g->m_0.z < g->m_3c.z) \
            g->m_0.z = RndTo(g->m_5c) + g->m_3c.z; \
    } \
    g->m_24 = g->m_0; \
    for (j = 0; j < TRIES; j++) { \
        g->m_30.x = RndSign(LO, HI) + g->m_24.x; \
        g->m_30.y = RndSign(LO, HI) + g->m_24.y; \
        g->m_30.z = ZRND(ZLO, ZHI) + g->m_24.z; \
        if (0 != (g->m_60 & 1) && g->m_30.z < g->m_3c.z) \
            g->m_30.z = Rnd(ZLO, ZHI) + g->m_3c.z; \
        if (0 == (g->m_60 & 2)) { \
            if (Ground(g->m_30.x, g->m_30.y, &h) && ABOVE + h < g->m_30.z && g->m_3c.z + g->m_5c > g->m_30.z && \
                V_InRange(g->m_30, g->m_3c, g->m_54) && COM_MAI_line_collision(&g->m_24, &g->m_30) >= 1.0f) \
                break; \
        } else if (V_InRange(g->m_30, g->m_3c, g->m_54)) \
            break; \
    } \
    if (j == TRIES) { \
        if (0 == (g->m_60 & 2)) { \
            for (k = 0; k < TRIES; k++) { \
                g->m_30.x = Rnd(-g->m_54, g->m_54) + g->m_3c.x; \
                g->m_30.y = Rnd(-g->m_54, g->m_54) + g->m_3c.y; \
                g->m_30.z = Rnd(-g->m_54, g->m_5c) + g->m_3c.z; \
                if (Ground(g->m_30.x, g->m_30.y, &h) && ABOVE + h < g->m_30.z && TOP > g->m_30.z && \
                    V_InRange(g->m_30, g->m_3c, g->m_54) && COM_MAI_line_collision(&g->m_24, &g->m_30) >= 1.0f) \
                    break; \
            } \
            if (k == TRIES) { \
                g->m_30.x = g->m_3c.x; \
                g->m_30.y = g->m_3c.y; \
                if (!Ground(g->m_30.x, g->m_30.y, &h)) \
                    return -2; \
                g->m_30.z = ABOVE + h; \
            } \
        } else { \
            for (k = 0; k < TRIES; k++) { \
                g->m_30.x = Rnd(-g->m_54, g->m_54) + g->m_3c.x; \
                g->m_30.y = Rnd(-g->m_54, g->m_54) + g->m_3c.y; \
                g->m_30.z = Rnd(-g->m_54, g->m_5c) + g->m_3c.z; \
                if (V_InRange(g->m_30, g->m_3c, g->m_54)) \
                    break; \
            } \
        } \
        if (0 != (g->m_60 & 1) && g->m_30.z < g->m_3c.z) \
            g->m_30.z = RndTo(g->m_5c) + g->m_3c.z; \
    } \
    g->m_c = V_Sub(g->m_30, g->m_24); \
    V_Normalize(g->m_c); \
    g->m_18.x = -g->m_c.y; \
    g->m_18.y = g->m_c.x; \
    g->m_18.z = 0.0f; \
    g->m_18 = V_Cross(g->m_18, g->m_c); \
    V_Normalize(g->m_18);

// STUB: GAME 0x100a9a80 stack slots of the step limits
int GAM_InsInitB(s_GAM_insB *g, c_Vector3 *p, float r, unsigned char type, unsigned int flags, float height)
{
    if (type > 3)
        return -1;
    INS_INIT(g->m_64 = type;, g->m_3c.z + g->m_5c, g_10202f8c, g_10202fb0, g_10202fa0, g_10202fa4, g_10202fa8, g_10202fac, Rnd)
    g->m_4c = 0.0f;
    g->m_50 = 0.0f;
    g->m_48 = 0.0f;
    g->m_58 = 0.0f;
    return 0;
}

// STUB: GAME 0x100abb20 stack slots of the step limits
int GAM_InsInitC(s_GAM_insB *g, c_Vector3 *p, float r, unsigned int flags, float height)
{
    INS_INIT(;, g->m_5c + g->m_3c.z, g_10202fd4, g_10202ff0, g_10202ff4, g_10202ff8, g_10202ffc, g_10203000, RndSign)
    g->m_48 = 0.0f;
    g->m_4c = 0.0f;
    g->m_50 = 0.0f;
    g->m_58 = 0.0f;
    return 0;
}

// STUB: GAME 0x100adcd0 stack slots of the step limits
int GAM_InsInitD(s_GAM_insB *g, c_Vector3 *p, float r, unsigned int flags, float height)
{
    INS_INIT(;, g->m_5c + g->m_3c.z, g_1020301c, g_10203038, g_1020303c, g_10203040, g_10203044, g_10203048, RndSign)
    g->m_48 = 0.0f;
    g->m_4c = 0.0f;
    g->m_50 = 0.0f;
    g->m_58 = 0.0f;
    return 0;
}

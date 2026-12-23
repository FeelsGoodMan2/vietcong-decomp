// Swarm 45, part 6: ambient insects, movement (one call per insect and frame).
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
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long snd, void *pos, unsigned long c,
                                         unsigned long d, unsigned long flags, unsigned long f, unsigned long g);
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

inline float Abs(float f)
{
    if (f < 0.0f)
        f = -f;
    return f;
}
inline int V_Near(const c_Vector3 &a, c_Vector3 b, const float &r)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return z * z + y * y + x * x <= r * r;
}

// Random numbers: 0..1, lo..hi, +-(lo..hi), 0..f.
inline double Rnd1() { return (rand() % 1001) * 0.001f; }
inline float Rnd(float lo, float hi)
{
    float t = Rnd1() * (hi - lo) + lo;
    return t;
}
inline float RndSign(const float &lo, const float &hi)
{
    if (Rnd1() < 0.5f)
        return Rnd(-hi, -lo);
    return Rnd(lo, hi);
}
// Same with the limits read once.
inline float RndStep(const float &lo, const float &hi)
{
    float a = lo, b = hi;
    if (Rnd1() < 0.5f)
        return Rnd(-b, -a);
    return Rnd(a, b);
}
inline float RndTo(float f) { return f * Rnd1(); }
// Of n (nlo..nhi) values +-(lo..hi) the one nearest to want.
float GAM_RandSigned(float a, float b);             // 0x100ab420
inline float RndNear(float lo, float hi, float want, float nlo, float nhi)
{
    int n = (int)(Rnd(nlo, nhi) + 0.5f);
    float v = RndSign(lo, hi);
    for (; n > 1; n--) {
        float w = GAM_RandSigned(lo, hi);
        if (Abs(want - w) < Abs(want - v))
            v = w;
    }
    return v;
}
// Of n values lo..hi the one nearest to want.
inline float RndNearPos(float lo, float hi, float want, int n)
{
    float v = Rnd(lo, hi);
    for (; n > 1; n--) {
        float w = Rnd(lo, hi);
        if (Abs(want - w) < Abs(want - v))
            v = w;
    }
    return v;
}
inline int Ground(float x, float y, float *h) { return COM_MAI_Get(x, y, h); }

struct s_GAM_cam {
    c_Vector3 m_0;                                  // eye position
};
class c_GAM_drv {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual s_GAM_cam *GetCam();                    // +0x70
};
extern c_GAM_drv *g_1077748c;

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

extern float g_10202f5c, g_10202f60;                // A: seconds between two changes
extern float g_10202f64;                            // A: spread, as a part of the way
extern float g_10202f68;                            // A: height above the ground
extern float g_10202f6c, g_10202f70;                // A: wing beats per second
extern float g_10202f74, g_10202f78;                // A: speed
extern float g_10202f80;                            // A: number of tries
extern float g_106ad27c, g_106ad1b8;                // A: length of one step
extern int g_10202f8c;                              // B: number of tries
extern float g_10202f90, g_10202f94;                // B: seconds between two changes
extern float g_106ad290, g_10202f98;                // B: speed
extern float g_10202f9c;                            // B: below this speed it stands still
extern float g_10202fa0, g_10202fa4, g_10202fa8, g_10202fac, g_10202fb0; // B: step x/y, step z, above ground
extern float g_10202fb4, g_10202fb8;                // B: tries for the direction
extern float g_10202fbc, g_10202fc0;                // B: tries for the speed
extern float g_10202fc8;                            // B: range of the sound
extern float g_101e8600[];                          // B: wing beats per second and variant
extern int g_10202fd4;                              // C
extern float g_10202fd8, g_10202fdc, g_10202fe0, g_10202fe4, g_10202fe8, g_10202fec;
extern float g_10202ff0, g_10202ff4, g_10202ff8, g_10202ffc, g_10203000, g_10203004, g_10203008, g_1020300c;
extern int g_1020301c;                              // D
extern float g_10203020, g_10203024, g_10203028, g_1020302c, g_10203030, g_10203034;
extern float g_10203038, g_1020303c, g_10203040, g_10203044, g_10203048, g_1020304c, g_10203050, g_10203054;

#define PI2 6.2831855f

// STUB: GAME 0x100a8930 stack slots, one copied value
int GAM_InsTickA(s_GAM_insA *g, float dt)
{
    float h;
    int hit;
    int i;
    if (dt <= 0.0f)
        return 0;
    hit = 0;
    c_Vector3 np = V_Add(V_Scale(dt * g->m_4c, g->m_18), g->m_0);
    c_Vector3 q = np;
    if (Ground(np.x, np.y, &h)) {
        float t = g_10202f68 + h;
        if (t > np.z)
            q.z = t;
        if ((float)fabs((g->m_0.z - q.z) / dt) > 1.0f)
            hit = 1;
        else
            g->m_0 = q;
    }
    c_Vector3 a = V_Sub(g->m_30, g->m_24);
    c_Vector3 b = V_Sub(g->m_0, g->m_24);
    if (hit == 1 || V_Dot(b, a) >= V_Dot(a, a)) {
        c_Vector3 save = g->m_24;
        g->m_24 = g->m_30;
        for (i = 0; i < g_10202f80; i++) {
            g->m_30.x = RndStep(g_106ad27c, g_106ad1b8) + g->m_24.x;
            g->m_30.y = RndStep(g_106ad27c, g_106ad1b8) + g->m_24.y;
            g->m_30.z = RndStep(g_106ad27c, g_106ad1b8) + g->m_24.z;
            if (Ground(g->m_30.x, g->m_30.y, &h) && g_10202f68 + h < g->m_30.z &&
                g->m_3c.z + g->m_60 > g->m_30.z && V_InRange(g->m_30, g->m_3c, g->m_58) &&
                COM_MAI_line_collision(&g->m_24, &g->m_30) >= 1.0f)
                break;
        }
        if (i == g_10202f80)
            g->m_30 = save;
    }
    g->m_50 += dt;
    if (hit == 1 || g->m_50 >= g->m_54) {
        g->m_5c = g->m_50 * g->m_48 * PI2 + g->m_5c;
        while (g->m_5c > PI2)
            g->m_5c -= PI2;
        g->m_50 = 0.0f;
        g->m_54 = Rnd(g_10202f5c, g_10202f60);
        g->m_48 = Rnd(g_10202f6c, g_10202f70);
        g->m_4c = (g_10202f78 - g_10202f74) * (g->m_48 / g_10202f70) + g_10202f74;
        // Aim at a random point of the line from-to, moved aside by at most r.
        c_Vector3 d = V_Sub(g->m_30, g->m_24);
        float ls = V_Dot(d, d);
        float r = (float)sqrt(ls) * g_10202f64;
        c_Vector3 c;
        c.x = Rnd(-r, r) + g->m_24.x;
        c.y = Rnd(-r, r) + g->m_24.y;
        c.z = Rnd(-r, r) + g->m_24.z;
        c_Vector3 e = V_Sub(c, g->m_0);
        float qb = V_Dot(V_Scale(2.0f, d), e);
        float dd = qb * qb - (V_Dot(e, e) - r * r) * ls * 4.0f;
        float t;
        if (dd <= 0.0f)
            t = -(qb / (ls * 2.0f));
        else {
            dd = (float)sqrt(dd);
            float a2 = ls * 2.0f;
            float t1 = (dd - qb) / a2;
            float t2 = (-qb - dd) / a2;
            float t0 = -(qb / a2);
            if (t1 < t0)
                t1 = t0;
            if (t2 < t0)
                t2 = t0;
            if (t1 < t2)
                t = t1;
            else
                t = t2;
        }
        t = Rnd(t, t + 1.0f);
        g->m_18 = V_Sub(V_Add(c, V_Scale(t, d)), g->m_0);
        V_Normalize(g->m_18);
        c_Vector3 s;
        s.x = -g->m_18.y;
        s.y = g->m_18.x;
        s.z = 0.0f;
        g->m_c = V_Cross(g->m_18, s);
        V_Normalize(g->m_c);
    }
    return 0;
}

// Pieces shared by the kinds B, C and D.
// One step along the flight direction; the ground pushes it up.
#define INS_MOVE(ABOVE, DIST, SOUND) \
    float h; \
    int j; \
    int k; \
    c_Vector3 np = V_Add(V_Scale(dt * g->m_48, g->m_c), g->m_0); \
    if (0 == (g->m_60 & 2)) { \
        if (Ground(np.x, np.y, &h)) { \
            if (ABOVE + h > np.z) \
                np.z = ABOVE + h; \
            g->m_0 = np; \
        } \
    } else \
        g->m_0 = np; \
    if (0 != (g->m_60 & 1) && g->m_0.z < g->m_3c.z) \
        g->m_0.z = g->m_3c.z; \
    c_Vector3 eye = g_1077748c->GetCam()->m_0; \
    if (V_Near(eye, g->m_0, DIST)) \
        SNDS_PlaySound(0, SOUND, 0, 5, 0, 0xf00, 0, 0); \
    c_Vector3 a = V_Sub(g->m_30, g->m_24);

// The next target. WANT is the direction it should roughly keep.
#define INS_TARGET(TOP, TRIES, ABOVE, LO, HI, ZLO, ZHI, NLO, NHI, WANT, ZEXPR) \
    g->m_0 = g->m_30; \
    g->m_24 = g->m_30; \
    for (j = 0; j < TRIES; j++) { \
        g->m_30.x = RndNear(LO, HI, WANT.x, NLO, NHI) + g->m_24.x; \
        g->m_30.y = RndNear(LO, HI, WANT.y, NLO, NHI) + g->m_24.y; \
        g->m_30.z = ZEXPR + g->m_24.z; \
        if (0 != (g->m_60 & 1) && g->m_30.z < g->m_3c.z) \
            g->m_30.z = Rnd(ZLO, ZHI) + g->m_3c.z; \
        if (0 == (g->m_60 & 2)) { \
            if (Ground(g->m_30.x, g->m_30.y, &h) && ABOVE + h < g->m_30.z && TOP > g->m_30.z && \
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
                float low = g->m_3c.z - g->m_54; \
                if (g->m_30.z < low) \
                    g->m_30.z = low; \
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

// Wing phase up to now; the time starts again.
#define INS_PHASE(BEATS) \
    g->m_58 = g->m_4c * BEATS * PI2 + g->m_58; \
    while (g->m_58 > PI2) \
        g->m_58 -= PI2; \
    g->m_4c = 0.0f;

// Slower when the radius is small.
#define INS_SLOW \
    if (g->m_54 < 1.0f) { \
        if (g->m_54 < 0.1f) \
            g->m_48 *= 0.1f; \
        else \
            g->m_48 *= g->m_54; \
    }

// STUB: GAME 0x100aa600 stack slots only
int GAM_InsTickB(s_GAM_insB *g, float dt)
{
    INS_MOVE(g_10202fb0, g_10202fc8, 0xbb2)
    if (V_Dot(V_Sub(g->m_0, g->m_24), a) >= V_Dot(a, a)) {
        INS_TARGET(g->m_3c.z + g->m_5c, g_10202f8c, g_10202fb0, g_10202fa0, g_10202fa4, g_10202fa8, g_10202fac,
                   g_10202fb4, g_10202fb8, a, Rnd(g_10202fa8, g_10202fac))
    }
    g->m_4c += dt;
    if (g->m_4c >= g->m_50) {
        INS_PHASE(g_101e8600[g->m_64])
        g->m_50 = Rnd(g_10202f90, g_10202f94);
        g->m_48 = RndNearPos(g_106ad290, g_10202f98, g->m_48, (int)(Rnd(g_10202fbc, g_10202fc0) + 0.5f));
        if (g->m_48 <= g_10202f9c)
            g->m_48 = 0.0f;
        INS_SLOW
    }
    return 0;
}

// Direction for the next step of C and D: a quarter turn to one side or the other.
#define INS_TURN \
        c_Vector3 w; /* the height stays that of a */ \
        if (Rnd1() < 0.5f) { \
            w.x = -a.y; \
            w.y = a.x; \
        } else { \
            w.x = a.y; \
            w.y = -a.x; \
        }

static const float s_rangeC = 0.5f;
static const float s_rangeD = 0.5f;

// STUB: GAME 0x100ac6e0 stack slots only
int GAM_InsTickC(s_GAM_insB *g, float dt)
{
    INS_MOVE(g_10202ff0, s_rangeC, 0xbb3)
    if (V_Dot(V_Sub(g->m_0, g->m_24), a) >= V_Dot(a, a)) {
        INS_TURN
        INS_TARGET(g->m_5c + g->m_3c.z, g_10202fd4, g_10202ff0, g_10202ff4, g_10202ff8, g_10202ffc, g_10203000,
                   g_10203004, g_10203008, w,
                   RndNear(g_10202ffc, g_10203000, a.z, g_10203004, g_10203008))
    }
    g->m_4c += dt;
    if (g->m_4c >= g->m_50) {
        INS_PHASE(g_1020300c)
        g->m_50 = RndNearPos(g_10202fd8, g_10202fdc, g->m_50, (int)(Rnd(g_10202fe0, g_10202fe4) + 0.5f));
        g->m_48 = g->m_50 / g_10202fdc * (g_10202fec - g_10202fe8) + g_10202fe8;
        INS_SLOW
    }
    return 0;
}

// STUB: GAME 0x100ae890 stack slots only
int GAM_InsTickD(s_GAM_insB *g, float dt)
{
    INS_MOVE(g_10203038, s_rangeD, 0xb5c)
    if (V_Dot(V_Sub(g->m_0, g->m_24), a) >= V_Dot(a, a)) {
        INS_TURN
        INS_TARGET(g->m_5c + g->m_3c.z, g_1020301c, g_10203038, g_1020303c, g_10203040, g_10203044, g_10203048,
                   g_1020304c, g_10203050, w,
                   RndNear(g_10203044, g_10203048, a.z, g_1020304c, g_10203050))
    }
    g->m_4c += dt;
    if (g->m_4c >= g->m_50) {
        INS_PHASE(g_10203054)
        g->m_50 = RndNearPos(g_10203020, g_10203024, g->m_50, (int)(Rnd(g_10203028, g_1020302c) + 0.5f));
        g->m_48 = g->m_50 / g_10203024 * (g_10203034 - g_10203030) + g_10203030;
        INS_SLOW
    }
    return 0;
}

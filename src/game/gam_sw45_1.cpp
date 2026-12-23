// Swarm 45, part 1: butterflies and other ambient insects (four kinds): vertex output and tables.
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    c_Vector3 Add(c_Vector3 b) const;               // 0x10020a10
    c_Vector3 Cross(c_Vector3 b) const;             // 0x10024fc0
};
c_Vector3 GAM_VecScale(float s, const c_Vector3 &v); // 0x10020f80
c_Vector3 GUI_Project(const c_Vector3 &v, const float *m); // 0x10025340
float *GAM_MatFromAxesF(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, float *f); // 0x100a97f0

struct s_GAM_cam { c_Vector3 m_0; };
class c_GAM_drv {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_cam *GetCam(); // +0x70
};
extern c_GAM_drv *g_1077748c;

struct s_GAM_uv { float u, v; };
struct s_GAM_insVtx { c_Vector3 m_0; unsigned int m_c; s_GAM_uv m_10; };
// kinds A and B
struct s_GAM_insA {
    c_Vector3 m_0;                                  // position
    c_Vector3 m_c;                                  // side axis (A), body axis (B)
    c_Vector3 m_18;                                 // body axis (A), side axis (B)
    int _24[9];
    float m_48;                                     // time
    float m_4c;
    float m_50;                                     // wing beats per second (A)
    int _54;
    float m_58;                                     // wing phase (B)
    float m_5c;                                     // wing phase (A)
    int _60;
    unsigned char m_64;                             // variant
};
// kinds C and D
struct s_GAM_insC {
    c_Vector3 m_0;
    c_Vector3 m_c;
    c_Vector3 m_18;
    int _24[10];
    float m_4c;                                     // time
    int _50[2];
    float m_58;                                     // wing phase
};

extern c_Vector3 g_106ad170[6];                     // wing shape A
extern c_Vector3 g_106acc50[6];                     // wing shape B
extern c_Vector3 g_106acd28[6];                     // wing shape C
extern c_Vector3 g_106ad1f8[6];                     // wing shape D
extern s_GAM_uv g_106acd70[7][6];                   // texture coordinates A
extern s_GAM_uv g_106acc98[3][6];                   // texture coordinates B
extern s_GAM_uv g_106ad248[6];                      // texture coordinates C
extern s_GAM_uv g_106ad1c0[6];                      // texture coordinates D
extern float g_10202f7c, g_10202f84, g_10202f88;    // A: wing angle, fade start, fade end
extern float g_10202fc4, g_10202fcc, g_10202fd0;    // B
extern float g_1020300c, g_10203010, g_10203014, g_10203018; // C: beats per second first
extern float g_10203054, g_10203058, g_1020305c, g_10203060; // D
extern const float g_101e8600[3];                   // beats per second B

inline c_Vector3 V_Cross(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.z * b.y - a.y * b.z;
    r.y = a.x * b.z - a.z * b.x;
    r.z = a.y * b.x - a.x * b.y;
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
inline c_Vector3 V_Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return (float)sqrt(dz * dz + dy * dy + dx * dx);
}
inline float *MatFromAxes(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, float *f)
{
    f[0] = x->x;
    f[1] = x->y;
    f[2] = x->z;
    f[3] = 0.0f;
    f[4] = y->x;
    f[5] = y->y;
    f[6] = y->z;
    f[7] = 0.0f;
    f[8] = z->x;
    f[9] = z->y;
    f[10] = z->z;
    f[11] = 0.0f;
    f[12] = 0.0f;
    f[13] = 0.0f;
    f[14] = 0.0f;
    f[15] = 1.0f;
    return f;
}

#define FILL(TYPE, SIDE, BODY, ANGLE, WING, TAB, UV, NEARD, FARD) \
    float m[16]; \
    c_Vector3 z, x, y; \
    unsigned int col, i, j; \
    x = g_1077748c->GetCam()->m_0; \
    float d = V_Dist(x, g->m_0); \
    if (d <= NEARD) \
        col = 0xffffffff; \
    else if (d >= FARD) \
        col = 0xffffff; \
    else \
        col = ((int)((FARD - d) * 255.0f / (FARD - NEARD)) << 24) | 0xffffff; \
    float a = (float)sin(ANGLE) * WING; \
    float c = (float)cos(a); \
    d = (float)sin(a); \
    c_Vector3 up = V_Cross(g->SIDE, g->BODY); \
    y = V_Add(V_Scale(-c, up), V_Scale(d, g->SIDE)); \
    x = V_Add(V_Scale(c, up), V_Scale(d, g->SIDE)); \
    z = V_Cross(g->BODY, y); \
    MatFromAxes(&y, &g->BODY, &z, m); \
    for (i = 0; i < 6; i++) { \
        v[i].m_0 = V_Add(GUI_Project(V_Scale(1.0f, TAB[i]), m), g->m_0); \
        v[i].m_c = col; \
        v[i].m_10 = UV[i]; \
    } \
    z = x.Cross(g->BODY); \
    GAM_MatFromAxesF(&x, &g->BODY, &z, m); \
    for (j = 0; j < 6; j++, i++) { \
        v[i].m_0 = GUI_Project(GAM_VecScale(1.0f, TAB[j]), m).Add(g->m_0); \
        v[i].m_c = col; \
        v[i].m_10 = UV[j]; \
    } \
    return 0;

// STUB: GAME 0x100a92d0 scheduling around the first V_Add
int GAM_GrsFillA(s_GAM_insA *g, s_GAM_insVtx *v)
{
    FILL(s_GAM_insA, m_c, m_18, g->m_50 * g->m_48 * 6.2831855f + g->m_5c, g_10202f7c, g_106ad170, g_106acd70[g->m_64], g_10202f84, g_10202f88)
}

// STUB: GAME 0x100ab4b0 scheduling around the first V_Add
int GAM_GrsFillB(s_GAM_insA *g, s_GAM_insVtx *v)
{
    FILL(s_GAM_insA, m_18, m_c, g_101e8600[g->m_64] * g->m_4c * 6.2831855f + g->m_58, g_10202fc4, g_106acc50, g_106acc98[g->m_64], g_10202fcc, g_10202fd0)
}

// STUB: GAME 0x100ad690 scheduling around the first V_Add
int GAM_GrsFillC(s_GAM_insC *g, s_GAM_insVtx *v)
{
    FILL(s_GAM_insC, m_18, m_c, g_1020300c * g->m_4c * 6.2831855f + g->m_58, g_10203010, g_106acd28, g_106ad248, g_10203014, g_10203018)
}

// STUB: GAME 0x100af840 scheduling around the first V_Add
int GAM_GrsFillD(s_GAM_insC *g, s_GAM_insVtx *v)
{
    FILL(s_GAM_insC, m_18, m_c, g_10203054 * g->m_4c * 6.2831855f + g->m_58, g_10203058, g_106ad1f8, g_106ad1c0, g_1020305c, g_10203060)
}

static const float s_wB = 0.03f;
static const float s_hB = 0.03f;
static const float s_wC = 0.005f;
static const float s_hC = 0.005f;
static const float s_wD = 0.005f;
static const float s_hD = 0.005f;
#define SHAPE(T, W, H) \
    T[0].Set(W, -H, 0.0f); \
    T[1].Set(W, H, 0.0f); \
    T[2].Set(0.0f, H, 0.0f); \
    T[3].Set(W, -H, 0.0f); \
    T[4].Set(0.0f, H, 0.0f); \
    T[5].Set(0.0f, -H, 0.0f);

// FUNCTION: GAME 0x100a9850
void GAM_InitWingB()
{
    SHAPE(g_106acc50, s_wB, s_hB)
}

// FUNCTION: GAME 0x100ab9e0
void GAM_InitWingC()
{
    SHAPE(g_106acd28, s_wC, s_hC)
}

// FUNCTION: GAME 0x100adb90
void GAM_InitWingD()
{
    SHAPE(g_106ad1f8, s_wD, s_hD)
}

// FUNCTION: GAME 0x100a9910
void GAM_InitUvB()
{
    g_106acc98[0][0].u = 0.5529f;
    g_106acc98[0][0].v = 0.6774f;
    g_106acc98[0][1].u = 0.5529f;
    g_106acc98[0][1].v = 0.0f;
    g_106acc98[0][2].u = 0.6235f;
    g_106acc98[0][2].v = 0.0f;
    g_106acc98[0][3].u = 0.5529f;
    g_106acc98[0][3].v = 0.6774f;
    g_106acc98[0][4].u = 0.6235f;
    g_106acc98[0][4].v = 0.0f;
    g_106acc98[0][5].u = 0.6235f;
    g_106acc98[0][5].v = 0.6774f;
    g_106acc98[1][0].u = 0.6313f;
    g_106acc98[1][0].v = 0.6774f;
    g_106acc98[1][1].u = 0.6313f;
    g_106acc98[1][1].v = 0.0f;
    g_106acc98[1][2].u = 0.7019f;
    g_106acc98[1][2].v = 0.0f;
    g_106acc98[1][3].u = 0.6313f;
    g_106acc98[1][3].v = 0.6774f;
    g_106acc98[1][4].u = 0.7019f;
    g_106acc98[1][4].v = 0.0f;
    g_106acc98[1][5].u = 0.7019f;
    g_106acc98[1][5].v = 0.6774f;
    g_106acc98[2][0].u = 0.7098f;
    g_106acc98[2][0].v = 0.6774f;
    g_106acc98[2][1].u = 0.7098f;
    g_106acc98[2][1].v = 0.0f;
    g_106acc98[2][2].u = 0.7803f;
    g_106acc98[2][2].v = 0.0f;
    g_106acc98[2][3].u = 0.7098f;
    g_106acc98[2][3].v = 0.6774f;
    g_106acc98[2][4].u = 0.7803f;
    g_106acc98[2][4].v = 0.0f;
    g_106acc98[2][5].u = 0.7803f;
    g_106acc98[2][5].v = 0.6774f;
}

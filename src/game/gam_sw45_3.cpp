// Swarm 45, part 3: editor grid (settings, picking a grid point) and the point marker.
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
struct s_GAM_cam {
    c_Vector3 m_0;                                  // position
    float m_c;                                      // field of view
    float m_10;                                     // near distance
    float m_14;
    float m_18;                                     // aspect ratio
    int _1c[2];
    c_Vector3 m_24;                                 // forward
    c_Vector3 m_30;                                 // up
};
class c_GAM_drv {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06();
    virtual void Begin2D();        // +0x1c
    virtual void End2D();          // +0x20
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual unsigned int GetW();   // +0x3c
    virtual unsigned int GetH();   // +0x40
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_cam *GetCam();   // +0x70
    virtual void V29(); virtual void V30(); virtual void V31();
    virtual int GetViewH();        // +0x80
    virtual void V33(); virtual void V34();
    virtual int GetViewMode();     // +0x8c
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49();
    virtual void Draw(void *vb, int n, int fvf, int prim, int tex, int a, int b, int c); // +0xc8
};
extern c_GAM_drv *g_1077748c;
__declspec(dllimport) int COM_REG_GetDword(char *name, unsigned long *v, unsigned long def);
int ED_WorldToScreen(c_Vector3 *p, c_Vector3 *out); // 0x100a0ce0

struct s_ED_vtx2 {
    float x, y, z, w;
    unsigned int c;
    void Set(float a, float b, unsigned int col) { x = a; y = b; z = 0.0f; w = 1.0f; c = col; }
};
struct s_ED_gridBuf { void *m_0; int m_4, m_8; };
class c_ED_grid {
public:
    float m_0;                                      // distance of two lines
    short m_4;                                      // lines per block
    short m_6;                                      // blocks per field
    unsigned int m_8;                               // colour of the lines (made from m_c)
    unsigned int m_c;                               // colour of the block borders
    unsigned int m_10, m_14, m_18;                  // axis colours
    unsigned int m_1c;                              // planes
    short m_20, m_22;                               // mouse, from the middle of the view
    short m_24, m_26;                               // half? view size
    c_Vector3 m_28;                                 // eye
    c_Vector3 m_34;                                 // forward
    c_Vector3 m_40;                                 // up
    float m_4c, m_50;                               // near, far
    float m_54, m_58;                               // size of the near plane
    short m_5c;                                     // height level
    s_ED_gridBuf m_60;
    c_Vector3 m_6c;                                 // right
    float m_78;                                     // block size
    float m_7c;                                     // field size
    int _80[25];
    int m_e4;                                       // needs a rebuild
    void Update();
    int Pick(float eps, c_Vector3 *out, int *snapped);
    int PickHeight(float eps, c_Vector3 *from, c_Vector3 *out, int *snapped);
};

inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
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
inline c_Vector3 V_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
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
inline float V_Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }

// FUNCTION: GAME 0x100a2330
void ED_DrawMark(c_Vector3 *p, unsigned int col, float size)
{
    c_Vector3 s;
    s_ED_vtx2 v[5];
    if (!ED_WorldToScreen(p, &s))
        return;
    s.x += g_1077748c->GetW() / 2;
    s.y = (g_1077748c->GetH() / 2) - s.y;
    v[0].Set(s.x - size, s.y - size, col);
    v[1].Set(s.x + size, s.y - size, col);
    v[2].Set(s.x + size, s.y + size, col);
    v[3].Set(s.x - size, s.y + size, col);
    v[4].Set(s.x - size, s.y - size, col);
    g_1077748c->Begin2D();
    g_1077748c->Draw(v, 4, 0x44, 3, 0, 6, 0, 1);
    g_1077748c->End2D();
}

// FUNCTION: GAME 0x100a1960
void c_ED_grid::Update()
{
    unsigned long v;
    COM_REG_GetDword("PTE_ED_PROP_GRID_CONST", &v, 1);
    m_0 = (float)v;
    COM_REG_GetDword("PTE_ED_PROP_GRID_BLOCK", &v, 10);
    m_4 = (short)v;
    COM_REG_GetDword("PTE_ED_PROP_GRID_FIELD", &v, 5);
    m_6 = (short)v;
    m_78 = m_4 * m_0;
    m_7c = m_6 * m_78;
    COM_REG_GetDword("PTE_ED_PROP_GRID_COLORB", &v, 0xffa0a0a0);
    float r = (float)((v >> 16) & 0xff);
    float g = (float)((v >> 8) & 0xff);
    m_c = v;
    float b = (float)(v & 0xff);
    if ((r > g ? (r > b ? r : b) : (g > b ? g : b)) > 127.0f) {
        r *= 0.8f;
        g *= 0.8f;
        b *= 0.8f;
    } else {
        r *= 1.25f;
        g *= 1.25f;
        b *= 1.25f;
    }
    m_8 = ((((0xffffff00 | (int)r) << 8) | (int)g) << 8) | (int)b;
    COM_REG_GetDword("PTE_ED_PROP_GRID_PLANES", &v, 9);
    m_1c = v;
    COM_REG_GetDword("PTE_ED_PROP_GRID_LEVEL", &v, 0);
    m_5c = (short)v;
    m_e4 = 1;
}

// Point of the grid plane under the mouse. Snaps to the nearest crossing when that is at most eps away on the screen.
// FUNCTION: GAME 0x100a1b40
int c_ED_grid::Pick(float eps, c_Vector3 *out, int *snapped)
{
    c_Vector3 ray, s, e;
    s = ray = V_Add(V_Add(V_Scale((float)m_20 / (float)m_24 * m_54, m_6c), V_Scale(m_4c, m_34)), V_Scale((float)m_22 / (float)m_26 * m_58, m_40));
    if (ray.z == 0.0f)
        return 0;
    float t = (m_5c * m_0 - m_28.z) / ray.z;
    if (!(t * m_4c - (m_7c * 0.5f + m_78) * 1.41421f < m_50))
        return 0;
    if (out) {
        ray = V_Add(V_Scale(t, ray), m_28);
        s.x = (ray.x >= 0.0f ? (float)(int)(ray.x / m_0 + 0.5f) : (float)(int)(ray.x / m_0 - 0.5f)) * m_0;
        s.y = (ray.y >= 0.0f ? (float)(int)(ray.y / m_0 + 0.5f) : (float)(int)(ray.y / m_0 - 0.5f)) * m_0;
        s.z = ray.z;
        e.z = V_Dot(V_Sub(m_28, s), m_34);
        if (e.z == 0.0f) {
            *out = ray;
            return 1;
        }
        e.x = V_Dot(V_Sub(m_28, s), m_6c) * ((float)m_24 / m_54) * m_4c / e.z - (float)m_20;
        e.y = V_Dot(V_Sub(m_28, s), m_40) * ((float)m_26 / m_58) * m_4c / e.z - (float)m_22;
        if ((float)max(fabs(e.x), fabs(e.y)) > eps) {
            *out = ray;
            if (snapped) {
                *snapped = 0;
                return 1;
            }
        } else {
            *out = s;
            if (snapped)
                *snapped = 1;
        }
    }
    return 1;
}

// Height above (from->x, from->y) that the mouse points at. Snaps to a multiple of the line distance within eps.
static __forceinline c_Vector3 V_ScaleA(float s, const c_Vector3 &v)
{
    float x = s * v.x;
    float y = s * v.y;
    float z = s * v.z;
    c_Vector3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}

// FUNCTION: GAME 0x100a1ec0
int c_ED_grid::PickHeight(float eps, c_Vector3 *from, c_Vector3 *out, int *snapped)
{
    c_Vector3 ray, s, e, f;
    s = ray = V_Add(V_Add(V_ScaleA((float)m_20 / (float)m_24 * m_54, m_6c), V_ScaleA(m_4c, m_34)), V_ScaleA((float)m_22 / (float)m_26 * m_58, m_40));
    ray = V_Cross(m_6c, ray);
    if (ray.z == 0.0f)
        return 0;
    if (out) {
        e.x = from->x;
        e.y = from->y;
        e.z = 0.0f;
        float d = -(V_Dot(V_SubV(e, m_28), ray) / ray.z);
        ray.x = e.x;
        ray.y = e.y;
        ray.z = d;
        s.x = e.x;
        s.y = e.y;
        s.z = (ray.z >= 0.0f ? (float)(int)(ray.z / m_0 + 0.5f) : (float)(int)(ray.z / m_0 - 0.5f)) * m_0;
        e.z = V_Dot(V_Sub(m_28, s), m_34);
        if (e.z == 0.0f) {
            *out = ray;
            return 1;
        }
        e.x = V_Dot(V_Sub(m_28, s), m_6c) * ((float)m_24 / m_54) * m_4c / e.z;
        e.y = V_Dot(V_Sub(m_28, s), m_40) * ((float)m_26 / m_58) * m_4c / e.z;
        f.z = V_Dot(V_Sub(m_28, ray), m_34);
        if (f.z == 0.0f) {
            *out = ray;
            return 1;
        }
        f.x = V_Dot(V_Sub(m_28, ray), m_6c) * ((float)m_24 / m_54) * m_4c / f.z;
        f.y = V_Dot(V_Sub(m_28, ray), m_40) * ((float)m_26 / m_58) * m_4c / f.z;
        e.x -= f.x;
        e.y -= f.y;
        if ((float)max(fabs(e.x), fabs(e.y)) > eps) {
            *out = ray;
            if (snapped) {
                *snapped = 0;
                return 1;
            }
        } else {
            *out = s;
            if (snapped)
                *snapped = 1;
        }
    }
    return 1;
}

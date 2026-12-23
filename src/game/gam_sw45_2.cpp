// Swarm 45, part 2: editor view helpers (point to screen and back, line against sphere).
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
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
inline c_Vector3 V_Cross(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.z * b.y - a.y * b.z;
    r.y = a.x * b.z - a.z * b.x;
    r.z = a.y * b.x - a.x * b.y;
    return r;
}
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
inline float V_Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }
// Projects a world point; out is relative to the middle of the screen, y up. Returns 0 when the point is in the eye plane.
// FUNCTION: GAME 0x100a0ce0
int ED_WorldToScreen(c_Vector3 *p, c_Vector3 *out)
{
    c_Vector3 d = V_Sub(g_1077748c->GetCam()->m_0, *p);
    out->z = V_Dot(d, g_1077748c->GetCam()->m_24);
    if (out->z == 0.0f)
        return 0;
    float f = g_1077748c->GetCam()->m_c * 0.79786f;
    float h = (float)tan(f * 0.5f);
    h = h * g_1077748c->GetCam()->m_10;
    float w;
    if (g_1077748c->GetViewMode() == 1)
        w = (float)g_1077748c->GetViewH() * h * 1.333333f;
    else
        w = h * g_1077748c->GetCam()->m_18;
    c_Vector3 right = V_Cross(g_1077748c->GetCam()->m_30, g_1077748c->GetCam()->m_24);
    w = (float)g_1077748c->GetW() / (w * 2.0f);
    out->x = V_Dot(right, d) * (w * g_1077748c->GetCam()->m_10) / out->z;
    w = V_Dot(d, g_1077748c->GetCam()->m_30);
    h = (float)g_1077748c->GetH() / (h * 2.0f);
    out->y = w * (h * g_1077748c->GetCam()->m_10) / out->z;
    out->z = 0.0f;
    return 1;
}

// Direction from the eye through a screen point (same coordinates as above).
// STUB: GAME 0x100a0f30 stack slot of the tan result and one load order
int ED_ScreenToRay(c_Vector3 *p, c_Vector3 *out)
{
    float f = g_1077748c->GetCam()->m_c * 0.79786f;
    float h = (float)tan(f * 0.5f);
    h = h * g_1077748c->GetCam()->m_10;
    float w;
    if (g_1077748c->GetViewMode() == 1)
        w = (float)g_1077748c->GetViewH() * h * 1.333333f;
    else
        w = h * g_1077748c->GetCam()->m_18;
    c_Vector3 *up = &g_1077748c->GetCam()->m_30;
    float py = p->y;
    c_Vector3 vy = V_Scale(py / g_1077748c->GetH() * (h * 2.0f), *up);
    float n = g_1077748c->GetCam()->m_10;
    c_Vector3 vz = V_Scale(n, g_1077748c->GetCam()->m_24);
    c_Vector3 r = V_Cross(g_1077748c->GetCam()->m_30, g_1077748c->GetCam()->m_24);
    float px = p->x;
    c_Vector3 vx = V_Scale(px / g_1077748c->GetW() * (w * 2.0f), r);
    *out = V_Add(V_Add(vx, vz), vy);
    return 1;
}

// Segment a-b against a sphere; t receives the nearer hit as a fraction of the segment.
// FUNCTION: GAME 0x100a7c20
int GAM_HitSphere(c_Vector3 *a, c_Vector3 *b, c_Vector3 *p, float r, float *t)
{
    c_Vector3 d = V_Sub(*b, *a);
    c_Vector3 e = V_Sub(*a, *p);
    float qa = V_Dot(d, d);
    float qb = V_Dot(V_Scale(2.0f, d), e);
    float dd = qb * qb - (V_Dot(e, e) - r * r) * qa * 4.0f;
    if (dd < 0.0f)
        return 0;
    dd = (float)sqrt(dd);
    float a2 = qa * 2.0f;
    float t1 = (dd - qb) / a2;
    float t2 = (-qb - dd) / a2;
    if ((t1 < 0.0f && t2 < 0.0f) || (t1 > 1.0f && t2 > 1.0f))
        return 0;
    if (t) {
        if (t1 < 0.0f || t1 > 1.0f)
            t1 = 1.0f;
        if (t2 < 0.0f || t2 > 1.0f)
            t2 = 1.0f;
        if (t1 < t2) {
            *t = t1;
            return 1;
        }
        *t = t2;
    }
    return 1;
}

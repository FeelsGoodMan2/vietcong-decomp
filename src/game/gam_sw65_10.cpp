// Pick the player under the crosshair: under the mouse cursor, or screen centre in camera mode 3.
#include <windows.h>
#include <math.h>
#include <float.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_GAM_cam {
    c_Vector3 m_pos;
    float m_fov;                    // +0x0c
    float m_10;
    float m_range;                  // +0x14
    int _18[3];
    c_Vector3 m_dir;                // +0x24
    c_Vector3 m_up;                 // +0x30
};
class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual int GetTop(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual HWND GetWnd();          // +0x60
    virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_cam *GetCam();    // +0x70
};
extern c_GAM_drv7 *g_1077748c;
extern float g_10777488, g_10777484;
extern int g_1077812c;
extern float g_1080bdb4;
struct s_GAM_teamPl { int _00[0x33]; unsigned int m_cc; };
extern s_GAM_teamPl *g_1080d458;
struct s_GAM_camState {
    int m_0;
    unsigned int m_04;
    unsigned int Get04();                           // 0x10102d30
};
extern s_GAM_camState g_10778120;

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);

struct s_GAM_hit65 {
    float m_t;
    unsigned char m_type;
    s_GAM_teamPl *m_obj;            // +8
    int _0c[5];
};
struct s_GAM_ray {
    int m_flags;
    c_Vector3 *m_from;
    c_Vector3 *m_dir;
    void *m_skip;
    int m_piercing;
    void *m_missile;
    int m_mode;
    unsigned int m_max;
    s_GAM_hit65 *m_hits;
    unsigned int m_num;
};
int GAM_RayTest(s_GAM_ray *r);                      // 0x101ccbb0
void GAM_10112e20(s_GAM_teamPl *a, s_GAM_teamPl *b); // 0x10112e20

struct s_GAM_mat65 {
    float m[16];
};
inline c_Vector3 V_Transform(const c_Vector3 &v, const s_GAM_mat65 *m)
{
    c_Vector3 r;
    if (!m) {
        r = v;
        return r;
    }
    float w = 1.0f / m->m[15];
    r.x = (m->m[0] * v.x + m->m[4] * v.y + m->m[8] * v.z + m->m[12]) * w;
    r.y = (m->m[1] * v.x + m->m[5] * v.y + m->m[9] * v.z + m->m[13]) * w;
    r.z = (m->m[2] * v.x + m->m[6] * v.y + m->m[10] * v.z + m->m[14]) * w;
    return r;
}

// STUB: GAME 0x101ab820 frame smaller, matrix temporaries in other slots
void GAM_101ab820(float dt)
{
    COM_EXCP_SetProc(0, 0xf55c9);
    if (!g_1077812c)
        return;
    COM_EXCP_SetProc(0, 0xf55ca);
    if (!g_1080d458 || (g_1080d458->m_cc & 2))
        return;
    COM_EXCP_SetProc(0, 0xf55cb);
    s_GAM_teamPl *own;
    float x, y;
    if (g_10778120.Get04() == 3) {
        g_1080bdb4 -= dt;
        if (g_1080bdb4 > 0.0f)
            return;
        own = g_1080d458;
        g_1080bdb4 = 0.2f;
        x = 0.0f;
        y = 0.0f;
    } else {
        POINT pt;
        own = 0;
        GetCursorPos(&pt);
        ScreenToClient(g_1077748c->GetWnd(), &pt);
        pt.y -= g_1077748c->GetTop();
        x = pt.x - g_10777488 * 0.5f;
        y = pt.y - g_10777484 * 0.5f;
    }
    COM_EXCP_SetProc(0, 0xf55cc);
    c_Vector3 v;
    v.y = 1.0f;
    float tx = (float)tan(g_1077748c->GetCam()->m_fov * 0.5f);
    v.x = -(x / (g_10777488 * 0.5f) * tx);
    float ty = (float)tan(g_1077748c->GetCam()->m_fov * 0.5f);
    v.z = -(y / (g_10777488 * 0.5f) * ty);
    v.x = -v.x;
    c_Vector3 up = g_1077748c->GetCam()->m_up;
    c_Vector3 dir = g_1077748c->GetCam()->m_dir;
    s_GAM_mat65 m;
    m.m[0] = up.z * dir.y - up.y * dir.z;
    m.m[1] = up.x * dir.z - up.z * dir.x;
    m.m[2] = up.y * dir.x - up.x * dir.y;
    m.m[3] = 0.0f;
    m.m[4] = dir.x;
    m.m[5] = dir.y;
    m.m[6] = dir.z;
    m.m[7] = 0.0f;
    m.m[8] = up.x;
    m.m[9] = up.y;
    m.m[10] = up.z;
    m.m[11] = 0.0f;
    m.m[12] = 0.0f;
    m.m[13] = 0.0f;
    m.m[14] = 0.0f;
    m.m[15] = 1.0f;
    v = V_Transform(v, &m);
    c_Vector3 from = g_1077748c->GetCam()->m_pos;
    float range = g_1077748c->GetCam()->m_range > 50.0f ? 50.0f : g_1077748c->GetCam()->m_range;
    v.x *= range;
    v.y *= range;
    v.z *= range;
    s_GAM_hit65 hits[32];
    s_GAM_ray ray;
    ray.m_from = &from;
    ray.m_dir = &v;
    ray.m_skip = 0;
    ray.m_missile = 0;
    ray.m_mode = 0;
    ray.m_max = 32;
    ray.m_hits = hits;
    ray.m_flags = 0x1f;
    s_GAM_teamPl *found = 0;
    COM_EXCP_SetProc(0, 0xf55cd);
    if (GAM_RayTest(&ray)) {
        COM_EXCP_SetProc(0, 0xf55ce);
        float best = FLT_MAX;
        for (unsigned int i = 0; i < ray.m_num; i++) {
            if (hits[i].m_type == 1) {
                COM_EXCP_SetProc(0, 0xf55cf);
                if (hits[i].m_t < best && hits[i].m_obj != own) {
                    best = hits[i].m_t;
                    found = hits[i].m_obj;
                }
                COM_EXCP_SetProc(0, 0xf55d0);
            }
        }
    }
    COM_EXCP_SetProc(0, 0xf55d1);
    if (g_10778120.Get04() == 3) {
        COM_EXCP_SetProc(0, 0xf55d2);
        if (found)
            GAM_10112e20(g_1080d458, found);
        COM_EXCP_SetProc(0, 0xf55d3);
    }
}

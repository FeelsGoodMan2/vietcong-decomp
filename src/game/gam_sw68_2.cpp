// Camera sources of the camera tick: free top view, network spectator cameras.
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
struct I3D_CameraProp {
    c_Vector3 m_pos;                        // +0x0
    float m_fov;                            // +0xc
    float m_near;                           // +0x10
    float m_far;                            // +0x14
    float m_18;                             // +0x18
    float m_1c;                             // +0x1c
    float m_20;                             // +0x20
    c_Vector3 m_dir;                        // +0x24
    c_Vector3 m_up;                         // +0x30
    void *m_water;                          // +0x3c
};

__declspec(dllimport) int INP_GetKey(unsigned long k);
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_I3DCamera_DirUp_From_RXYZ(I3D_CameraProp *c, float x, float y, float z);

#define V10(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();
class c_GAM_drv7 {
public:
    V10(a) V10(b) V10(c) V10(d) V10(e) V10(f) V10(g) V10(h) V10(i) V10(j) V10(k) V10(l) V10(m)
    virtual void n0(); virtual void n1(); virtual void n2(); virtual void n3();
    virtual void n4(); virtual void n5(); virtual void n6(); virtual void n7();
    virtual int Project(int n, c_Vector3 *in, c_Vector3 *out, int a, int b); // +0x228
};
extern c_GAM_drv7 *g_1077748c;

extern float g_10777928, g_1077792c;                // map limits in x, y and z
extern float g_10777930, g_10777934;
extern float g_10777938, g_1077793c;
extern float g_107790e0, g_107790e4;                // shift of the free camera
extern float g_10779268;                            // its rotation
extern float g_10209f78;                            // its field of view

struct s_GAM_matF {
    s_GAM_matF() {}
    void RotZ(float a)
    {
        float c = (float)cos(a);
        float s = (float)sin(a);
        memset(m, 0, sizeof(m));
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[0] = c;
        m[1] = -s;
        m[4] = s;
        m[5] = c;
    }
    float m[16];
};
inline c_Vector3 V_Project(const c_Vector3 &v, const float *m)
{
    c_Vector3 r;
    float w = 1.0f / (v.x * m[3] + v.y * m[7] + v.z * m[11] + m[15]);
    r.x = (v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12]) * w;
    r.y = (v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13]) * w;
    r.z = (v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]) * w;
    return r;
}

// STUB: GAME 0x1012c5d0 float load order, x kept in memory
void GAM_FreeCamTick(I3D_CameraProp *c, float dt)
{
    s_GAM_matF m;
    m.RotZ(g_10779268);
    int fast = INP_GetKey(0x9d) | INP_GetKey(0x1d);
    int slow = INP_GetKey(0x36) | INP_GetKey(0x2a);
    float x, y;
    x = (INP_GetKey(0xcd) - INP_GetKey(0xcb)) * dt * 60.0f;
    if (fast)
        x *= 7.0f;
    if (slow)
        x *= 0.15f;
    y = (-INP_GetKey(0xd0) + INP_GetKey(0xc8)) * dt * 60.0f;
    if (fast)
        y *= 7.0f;
    if (slow)
        y *= 0.15f;
    c_Vector3 v;
    v.x = x;
    v.y = y;
    v.z = 0.0f;
    v = V_Project(v, m.m);
    g_107790e0 += v.x;
    g_107790e4 += v.y;
    c->m_pos.x = (g_1077792c + g_10777928) * 0.5f;
    c->m_pos.y = (g_10777934 + g_10777930) * 0.5f;
    c->m_pos.z = g_10777938 + 9900.0f;
    c->m_pos.x += g_107790e0;
    c->m_pos.y += g_107790e4;
    c_Vector3 t;
    t.Set(0.0f, 0.0f, -1.0f);
    c->m_dir = t;
    t.Set(0.0f, 1.0f, 0.0f);
    c->m_up = t;
    c->m_up = V_Project(c->m_up, m.m);
    c->m_far = 12000.0f;
    c->m_near = 5000.0f;
    c->m_pos.z = g_1077793c + 9900.0f;
    c->m_fov = g_10209f78;
    c->m_20 = c->m_fov * 0.71428573f;
    c_Vector3 in[2], out[2];
    memset(in, 0, sizeof(in));
    in[1].x = 10.0f;
    g_1077748c->Project(2, in, out, 0, 0);
    OSI_Set("time: %2.2f zero: %2.3f %2.3f  meters per pixel: %2.4f", dt, out[0].x, out[0].y, 10.0f / (out[1].x - out[0].x));
}

struct s_GAM_range;
int GAM_RangeSample(s_GAM_range *r, float t, float *out, int f); // 0x10032460

struct s_GAM_repKey {
    float m_t;
    unsigned short m_type;                  // +0x4, 1 fixed camera, 2 camera on a path, 3 player
    unsigned short m_6;                     // pitch, 16 bits
    unsigned short m_8;                     // id of the camera or player
    unsigned short m_a;                     // zoom or distance, 16 bits
    float m_c;                              // time on the path
    float m_10;                             // yaw
};
class c_GNET_replayTrk {
public:
    void GetKey(s_GAM_repKey *out);                 // 0x1016a690
    int _00;
};
class c_GAM_player;
struct s_GAM_mpPl {
    unsigned char _0[0xf4];
    c_GAM_player *m_ply;                    // +0xf4
};
struct s_GAM_mat4 { float m[16]; };
s_GAM_mpPl *GAM_MP_FindPlayer(int id);              // 0x1014b590
void GAM_Get3pvCamera(c_GAM_player *pl, s_GAM_mat4 *m, c_Vector3 *pos, c_Vector3 *look, float dist); // 0x1012e570

extern c_GNET_replayTrk g_107aecc0;
extern float g_10778334;
extern float g_10777488, g_10777484;
extern int g_10778140;

struct s_GAM_specCam {
    c_Vector3 m_pos;                        // +0x0
    float m_rx;                             // +0xc
    float m_rz;                             // +0x10
    int m_id;                               // +0x14
    int m_18;                               // +0x18
    float m_zoom;                           // +0x1c
};
struct s_GAM_specPath {
    s_GAM_range *m_anim;                    // +0x0
    float m_4;                              // +0x4, time offset
    int m_8;                                // +0x8
    float m_len;                            // +0xc
    int m_10;                               // +0x10
    float m_time;                           // +0x14
    float m_rx;                             // +0x18
    float m_rz;                             // +0x1c
    int m_id;                               // +0x20
    float m_zoom;                           // +0x24
};
struct s_GAM_specPl {
    int m_id;                               // +0x0
    int m_4;                                // +0x4
    float m_rx;                             // +0x8
    float m_rz;                             // +0xc
    float m_dist;                           // +0x10
};

inline float KEY_ANGLE(unsigned short v)
{
    float f = v * (1.0f / 65535.0f);
    return f * 3.2f - 1.6f;
}
#define KEY_DIST(v) ((v) * (20.0f / 65535.0f))

inline float V_LenR(const c_Vector3 &a) { return (float)sqrt(a.z * a.z + a.y * a.y + a.x * a.x); }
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
inline c_Vector3 V_Mul(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
inline void GAM_MatFromAngles(s_GAM_mat4 *m, float x, float y, float z)
{
    float cx = (float)cos(x);
    float cy = (float)cos(y);
    float cz = (float)cos(z);
    float sx = (float)sin(x);
    float sy = (float)sin(y);
    float sz = (float)sin(z);
    m->m[0] = cz * cy;
    m->m[1] = -(sz * cy);
    m->m[2] = sy;
    m->m[3] = 0.0f;
    m->m[4] = sy * sx * cz + sz * cx;
    m->m[5] = cz * cx - sz * sy * sx;
    m->m[6] = -(sx * cy);
    m->m[7] = 0.0f;
    m->m[8] = sz * sx - sy * cz * cx;
    m->m[9] = sx * cz + sz * sy * cx;
    m->m[10] = cy * cx;
    m->m[11] = 0.0f;
    m->m[12] = 0.0f;
    m->m[13] = 0.0f;
    m->m[14] = 0.0f;
    m->m[15] = 1.0f;
}

class c_GNET_SpectatorCtrl {
public:
    int FillCamera(I3D_CameraProp *c);              // 0x10147650
    s_GAM_specCam *FindCam(int id)
    {
        for (unsigned int i = 0; i < m_nCam; i++)
            if (m_cam[i].m_id == id)
                return &m_cam[i];
        return 0;
    }
    s_GAM_specPath *FindPath(int id)
    {
        for (unsigned int i = 0; i < m_nPath; i++)
            if (m_path[i].m_id == id)
                return &m_path[i];
        return 0;
    }

    unsigned int m_mode;                    // +0x0
    float m_4;                              // +0x4
    int m_8;                                // +0x8
    unsigned int m_nCam;                    // +0xc
    unsigned int m_iCam;                    // +0x10
    s_GAM_specCam *m_cam;                   // +0x14
    unsigned int m_nPath;                   // +0x18
    unsigned int m_iPath;                   // +0x1c
    s_GAM_specPath *m_path;                 // +0x20
    unsigned int m_nPl;                     // +0x24
    unsigned int m_iPl;                     // +0x28
    s_GAM_specPl m_pl[0x40];                // +0x2c
    s_GAM_mpPl *m_last;                     // +0x52c, player shown in the last frame, for smoothing
    c_Vector3 m_lastPos;                    // +0x530
    c_Vector3 m_lastLook;                   // +0x53c
};

// STUB: GAME 0x10147650 smaller frame (block locals share slots), load order after the smoothing
int c_GNET_SpectatorCtrl::FillCamera(I3D_CameraProp *c)
{
    float rx, rz;
    s_GAM_specCam *cam;
    s_GAM_specPath *path;
    s_GAM_specPl *sp;
    s_GAM_specCam tCam;
    s_GAM_specPath tPath;
    s_GAM_specPl tPl;

    c->m_fov = 1.30899692f;
    c->m_20 = 1.0f;
    c->m_1c = 1.0f;
    switch (m_mode) {
    case 0:
        if (!m_nCam)
            return 0;
        cam = &m_cam[m_iCam];
        goto fixed;
    case 1:
        if (!m_nPath)
            return 0;
        path = &m_path[m_iPath];
        goto onPath;
    case 2:
        if (!m_nPl)
            return 0;
        if (m_4 > 0.0f)
            return 0;
        sp = &m_pl[m_iPl];
        goto player;
    case 3: {
        s_GAM_repKey key;
        g_107aecc0.GetKey(&key);
        switch (key.m_type) {
        case 3:
            tPl.m_id = key.m_8;
            tPl.m_rz = key.m_10;
            tPl.m_4 = 0;
            tPl.m_rx = KEY_ANGLE(key.m_6);
            tPl.m_dist = KEY_DIST(key.m_a);
            sp = &tPl;
        player: {
            s_GAM_mpPl *pl = GAM_MP_FindPlayer(sp->m_id);
            if (!pl)
                return 0;
            if (!pl->m_ply)
                return 0;
            s_GAM_mat4 rot;
            c_Vector3 pos, look;
            GAM_MatFromAngles(&rot, sp->m_rx, 0.0f, sp->m_rz);
            GAM_Get3pvCamera(pl->m_ply, &rot, &pos, &look, sp->m_dist);
            if (m_last == pl) {
                float k = g_10778334 * 10.0f;
                if (k > 1.0f)
                    k = 1.0f;
                float k1 = 1.0f - k;
                if (V_LenR(V_Sub(pos, m_lastPos)) < 5.0f) {
                    pos = V_Add(V_Mul(pos, k), V_Mul(m_lastPos, k1));
                    look = V_Add(V_Mul(look, k), V_Mul(m_lastLook, k1));
                }
            }
            m_lastPos = pos;
            m_lastLook = look;
            m_last = pl;
            c->m_pos = pos;
            look = V_Sub(look, pos);
            rx = -(float)atan2(look.z, sqrt(look.y * look.y + look.x * look.x));
            rz = (float)atan2(-look.x, look.y);
            break;
        }
        case 2:
            path = FindPath(key.m_8);
            if (!path)
                return 0;
            tPath = *path;
            tPath.m_rz = key.m_10;
            tPath.m_rx = KEY_ANGLE(key.m_6);
            tPath.m_zoom = KEY_DIST(key.m_a);
            tPath.m_time = key.m_c + path->m_4;
            path = &tPath;
        onPath: {
            float s[10];
            float t = path->m_time;
            while (t < 0.0f)
                t += path->m_len;
            t = (float)fmod(t, path->m_len);
            if (!GAM_RangeSample(path->m_anim, t, s, 0))
                return 0;
            c->m_pos = *(c_Vector3 *)s;
            rx = path->m_rx;
            rz = path->m_rz;
            c->m_fov = c->m_fov / path->m_zoom;
            c->m_1c = c->m_1c / path->m_zoom;
            c->m_20 = c->m_1c * c->m_1c;
            m_last = 0;
            break;
        }
        case 1:
            cam = FindCam(key.m_8);
            if (!cam)
                return 0;
            tCam = *cam;
            tCam.m_rz = key.m_10;
            tCam.m_rx = KEY_ANGLE(key.m_6);
            tCam.m_zoom = KEY_DIST(key.m_a);
            cam = &tCam;
        fixed:
            rx = cam->m_rx;
            rz = cam->m_rz;
            c->m_pos = cam->m_pos;
            c->m_fov = c->m_fov / cam->m_zoom;
            c->m_1c = c->m_1c / cam->m_zoom;
            c->m_20 = c->m_1c * c->m_1c;
            m_last = 0;
            c->m_far = 80.0f;
            c->m_water = 0;
            c->m_near = 0.1f;
            c->m_18 = g_10777488 / g_10777484;
            break;
        }
        break;
    }
    default:
        COM_message("c_GNET_SpectatorCtrl::FillCamera() failed");
        return 0;
    }
    COM_I3DCamera_DirUp_From_RXYZ(c, rx, 0.0f, rz);
    g_10778140 = 2;
    return 1;
}

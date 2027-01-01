// Swarm 60, part 4: test whether a player can move from one point to another.
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};
struct s_sphere { c_Vector3 m_pos; float m_r; };
struct s_COL_obj;
struct s_COL_past_info;
struct s_COM_COL_sphdo;
__declspec(dllimport) void COL_OBJ_DoTick(s_COL_obj *o, float t, s_COL_past_info *p, float b, s_COM_COL_sphdo *s, char *name);
__declspec(dllimport) c_Vector3 COL_OBJ_GetPos(s_COL_obj *o);
__declspec(dllimport) void COL_OBJ_SetDir(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) void COL_OBJ_SetSphPtr(s_COL_obj *o, s_sphere *s);
__declspec(dllimport) int COL_OBJ_NoCollideStatic(s_COL_obj *o, unsigned long f);
__declspec(dllimport) int PHS_IsObjectCollidingWithPlayer(s_sphere *s);

class c_GAM_ply8 {
public:
    int Func_1018cd10(c_Vector3 *from, c_Vector3 *to, float t, float tol, c_Vector3 *out);
    s_sphere *GetBaseSpheres(unsigned int set);     // 0x10187a30
    int m_0;
    int _04[0x33];
    c_Vector3 m_d0;                 // +0xd0
    int _dc[0x8a];
    s_COM_COL_sphdo *m_304;         // +0x304
    int _308[8];
    float m_328;                    // +0x328
    int _32c[0x5b];
    s_COL_obj *m_498;               // +0x498
    void SetSpheres()
    {
        if (m_328 < 1.0f)
            COL_OBJ_SetSphPtr(m_498, GetBaseSpheres(0));
        else
            COL_OBJ_SetSphPtr(m_498, GetBaseSpheres(1));
    }
};
extern unsigned int g_1080c770;
extern c_GAM_ply8 *g_1080c774[];

inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline c_Vector3 V_Add(c_Vector3 a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
inline c_Vector3 V_Mul(const c_Vector3 &a, float f) { c_Vector3 r; r.x = a.x * f; r.y = a.y * f; r.z = a.z * f; return r; }

// STUB: GAME 0x1018cd10 vector temporaries and frame size, registers
int c_GAM_ply8::Func_1018cd10(c_Vector3 *from, c_Vector3 *to, float t, float tol, c_Vector3 *out)
{
    float dist = V_Dist(*from, *to);
    if (dist < tol) {
        if (out)
            *out = *from;
        return 1;
    }
    if (dist <= 1.2f) {
        s_sphere sph;
        sph.m_pos = V_Mul(V_Add(*to, *from), 0.5f);
        sph.m_r = dist + 0.5f + 1.0f;
        float rr = sph.m_r * sph.m_r;
        unsigned int i;
        for (i = 0; i < g_1080c770; i++) {
            c_GAM_ply8 *p = g_1080c774[i];
            if (p != this && p->m_0 == 1 && V_DistSq(sph.m_pos, p->m_d0) < rr)
                goto test;
        }
        if (PHS_IsObjectCollidingWithPlayer(&sph))
            goto test;
    }
    goto accept;
test:
    COL_OBJ_SetPos(m_498, from);
    SetSpheres();
    if (!COL_OBJ_NoCollideStatic(m_498, 0)) {
accept:
        if (out)
            *out = *to;
        return 1;
    }
    {
        c_Vector3 pos = *from;
        int res = 0;
        for (unsigned int k = 0; k < 1; k++) {
            c_Vector3 dir = V_Sub(*to, pos);
            COL_OBJ_SetPos(m_498, &pos);
            SetSpheres();
            dir.x /= t;
            dir.y /= t;
            dir.z /= t;
            COL_OBJ_SetDir(m_498, &dir);
            COL_OBJ_DoTick(m_498, t, 0, 0.0f, m_304, 0);
            pos = COL_OBJ_GetPos(m_498);
            if ((float)fabs(pos.x - to->x) < tol && (float)fabs(pos.y - to->y) < tol &&
                (float)fabs(pos.z - to->z) < tol) {
                res = 1;
                break;
            }
        }
        if (out)
            *out = pos;
        COL_OBJ_SetPos(m_498, &m_d0);
        return res;
    }
}

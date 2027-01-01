// Swarm 69, part 7: AI steps aside when a player disturbs it.
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    void Scale(float f)
    {
        x *= f;
        y *= f;
        z *= f;
    }
    void Normalize()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f)
            Scale(1.0f / l);
    }
};

struct s_COL_obj;
struct s_sphere;
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) void COL_OBJ_SetSphPtr(s_COL_obj *o, s_sphere *s);
__declspec(dllimport) int COL_OBJ_NoCollideStatic(s_COL_obj *o, unsigned long f);
__declspec(dllimport) void COM_message(char *fmt, ...);

class c_GAM_player {
public:
    s_sphere *GetBaseSpheres(unsigned int set);     // 0x10187a30
};
class c_GAM_ply8 {
public:
    int _00[0x32];
    unsigned int m_c8;              // +0xc8
    int _cc;
    c_Vector3 m_d0;                 // +0xd0
    int _dc[0xef];
    s_COL_obj *m_498;               // +0x498
    int _49c[0x187];
    float m_ab8;                    // +0xab8
    int _abc[0x1f];
    float m_b38;                    // +0xb38
};

class c_GAM_ai7 {
public:
    void Disturb(c_GAM_ply8 *p, int a);             // 0x101a3b20
    __forceinline void L0Go(c_Vector3 q)
    {
        if (m_c70) {
            COM_message("L0_Go() static");
            return;
        }
        if (q.x == 0.0f && q.y == 0.0f) {
            COM_message("L0 go at 0");
            return;
        }
        m_24 = q;
        m_20 = 1;
        m_30 = 0;
        c_Vector3 &pos = m_0->m_d0;
        float x = pos.x - q.x;
        float y = pos.y - q.y;
        float z = pos.z - q.z;
        m_38 = 0.3f;
        m_34 = (float)sqrt(z * z + y * y + x * x) * 1.5f + 3.0f;
    }

    c_GAM_ply8 *m_0;
    int _04[7];
    int m_20;                       // +0x20
    c_Vector3 m_24;                 // +0x24
    int m_30;
    float m_34, m_38;
    int _3c[0x6b];
    int m_1e8;                      // +0x1e8
    int m_1ec;
    c_GAM_ply8 *m_1f0;              // +0x1f0
    c_Vector3 m_1f4;                // +0x1f4
    c_Vector3 m_200;                // +0x200
    int _20c[0x1c];
    int m_27c;                      // +0x27c
    int _280[0x27c];
    int m_c70;                      // +0xc70
};

static __forceinline int GAM_SpotFree(c_GAM_ply8 *pl, c_Vector3 *q)
{
    COL_OBJ_SetPos(pl->m_498, q);
    COL_OBJ_SetSphPtr(pl->m_498, ((c_GAM_player *)pl)->GetBaseSpheres(0));
    int r = COL_OBJ_NoCollideStatic(pl->m_498, 1);
    COL_OBJ_SetPos(pl->m_498, &pl->m_d0);
    return r;
}

static __forceinline void V_Norm(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

static __forceinline c_Vector3 V_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 V_AddV(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline void V_MoveXY(c_Vector3 &q, c_Vector3 p)
{
    q.x = p.x + q.x;
    q.y = p.y + q.y;
    q.z = p.z;
}

// FUNCTION: GAME 0x101a3b20
void c_GAM_ai7::Disturb(c_GAM_ply8 *p, int a)
{
    if (!m_27c || m_c70 || m_0->m_ab8 > 0.0f || m_0->m_b38 > 0.0f || (m_0->m_c8 & 0x400000) || m_1e8)
        return;
    c_Vector3 q;
    c_Vector3 n = m_0->m_d0;
    n = V_SubV(n, p->m_d0);
    V_Norm(&n);
    q.x = -n.y;
    q.y = n.x;
    q.z = 0;
    V_MoveXY(q, m_0->m_d0);
    if (!GAM_SpotFree(m_0, &q)) {
        q.x = n.y;
        q.y = -n.x;
        q.z = 0;
        V_MoveXY(q, m_0->m_d0);
        if (!GAM_SpotFree(m_0, &q)) {
            q.x = n.y;
            q.y = -n.x;
            q.z = 0;
            V_MoveXY(q, m_0->m_d0);
            if (!GAM_SpotFree(m_0, &q)) {
                q = V_AddV(m_0->m_d0, n);
                if (!GAM_SpotFree(m_0, &q))
                    return;
            }
        }
    }
    if (a)
        m_200 = m_0->m_d0;
    else
        m_200.x = 3.402823466e+38f;
    m_1f4 = q;
    m_1f0 = p;
    m_1e8 = 1;
    m_1ec = 0;
    L0Go(q);
}

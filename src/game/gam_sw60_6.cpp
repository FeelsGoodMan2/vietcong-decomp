// Swarm 60, part 6: AI flee / level 0 movement order.
#include <windows.h>
#include <math.h>
#include <stdlib.h>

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
class c_Vector2;
struct s_sphere { c_Vector3 m_pos; float m_r; };
struct s_GAM_matrix { float m[4][4]; };
struct s_GAM_hvec { float x, y, z, w; };
c_Vector3 GAM_Dehomogenize(const s_GAM_hvec *h);    // 0x100499d0
class c_GAM_nodW {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    c_Vector3 GetWorldPos()
    {
        s_GAM_matrix m;
        GetWorld(&m);
        return GAM_Dehomogenize((s_GAM_hvec *)_0c);
    }
    int _00[3];
    int _0c[16];
};
struct s_GAM_ref606 { int _00; c_GAM_nodW *m_4; };
class c_COM_WP {
public:
    c_Vector3 m_0;
    unsigned int m_c;               // +0x0c
    int _10;
    s_GAM_ref606 *m_14;             // +0x14
    void Refresh()
    {
        if (m_c & 4) {
            m_0 = m_14->m_4->GetWorldPos();
            m_c &= ~4;
        }
    }
};
__declspec(dllimport) int COM_MAI_CanWalk(c_Vector2 *a, c_Vector2 *b, float r);
__declspec(dllimport) void COM_WP_GetInRange(s_sphere *s, unsigned short *ids, unsigned long *num);
__declspec(dllimport) c_COM_WP *COM_WP_Get(short id);
__declspec(dllimport) void COM_message(char *fmt, ...);
extern c_Vector3 g_1080bee8[9];

struct s_GAM_pos {
    c_Vector3 m_0;
    float Dist2(c_Vector3 v);                       // 0x10193cb0
};
struct s_GAM_ply606 {
    int _00[0x34];
    s_GAM_pos m_d0;                 // +0xd0
};
struct s_GAM_aiS {
    void UpdateOcc();                               // 0x101a4040
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    void Func_101a3360(c_Vector3 *target, float dist, int go);
    s_GAM_ply606 *m_0;
    int _04[7];
    int m_20;                       // +0x20
    c_Vector3 m_24;                 // +0x24
    int m_30;
    float m_34, m_38;
    int _3c[5];
    int m_50;                       // +0x50
    int _54[3];
    int m_60;                       // +0x60
    int _64[0x43];
    int m_170;                      // +0x170
    int _174[0x26];
    int m_20c;                      // +0x20c
    int _210[10];
    int m_238;                      // +0x238
    int _23c[0x28d];
    int m_c70;                      // +0xc70
    int _c74[0x14];
    int m_cc4;                      // +0xcc4
};

inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b) { c_Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
inline c_Vector3 V_Mul(const c_Vector3 &a, float f) { c_Vector3 r; r.x = a.x * f; r.y = a.y * f; r.z = a.z * f; return r; }

// STUB: GAME 0x101a3360 vector temporaries, frame size
void s_GAM_aiS::Func_101a3360(c_Vector3 *target, float dist, int go)
{
    m_cc4 = 0;
    m_238 = 0;
    m_20c = 1;
    m_20 = 0;
    m_50 = 0;
    m_60 = 0;
    m_170 = 0;
    UpdateOcc();
    if (!go)
        return;
    c_Vector3 pos = m_0->m_d0.m_0;
    c_Vector3 n = V_Sub(pos, *target);
    n.Normalize();
    n.Scale(dist);
    c_Vector3 q;
    for (unsigned int j = 0; j < 2; j++) {
        for (c_Vector3 *o = g_1080bee8; o < g_1080bee8 + 9; o++) {
            c_Vector3 off = *o;
            q = V_Add(V_Add(pos, n), off);
            if (COM_MAI_CanWalk((c_Vector2 *)&pos, (c_Vector2 *)&q, 0.5f))
                goto found;
        }
    }
    {
        s_sphere sph;
        sph.m_pos = V_Add(pos, V_Mul(n, 1.5f));
        sph.m_r = dist;
        unsigned short ids[16];
        unsigned long num = 16;
        COM_WP_GetInRange(&sph, ids, &num);
        if (!num) {
            sph.m_r = sph.m_r + sph.m_r;
            num = 16;
            COM_WP_GetInRange(&sph, ids, &num);
            if (!num)
                return;
        }
        unsigned int i = rand() % num;
        c_COM_WP *wp = COM_WP_Get(ids[i]);
        wp->Refresh();
        c_Vector3 w = wp->m_0;
        MoveTo(&w, ids[i], 0.0f);
        return;
    }
found:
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
    float f = (float)sqrt(m_0->m_d0.Dist2(q));
    m_38 = 0.5f;
    m_34 = f * 1.5f + 3.0f;
}

// AI vision: add enemies that are in range, in the view cone and not hidden to the seen list.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline float V_DistSqR(c_Vector3 a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline c_Vector3 V_Sub(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Add(c_Vector3 a, c_Vector3 b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return a;
}

class c_PHS_do;
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *a, c_Vector3 *b, int n, c_PHS_do *o, int m);

struct s_GAM_hp7 { int _00[2]; float m_8; };

class c_GAM_ply8 {
public:
    c_Vector3 BonePos(float ph, int a);             // 0x1018be50
    int m_0;                        // +0x00
    int _04;
    int m_8;                        // +0x08
    int _0c[2];
    int m_14;                       // +0x14
    int _18[7];
    c_Vector3 m_34;                 // +0x34
    int _40[0x22];
    unsigned int m_c8;              // +0xc8
    unsigned int m_cc;              // +0xcc
    c_Vector3 m_d0;                 // +0xd0
    int _dc[8];
    float m_fc;                     // +0xfc
    int _100[0x74];
    s_GAM_hp7 *m_2d0;               // +0x2d0
    int _2d4[0x15];
    float m_328;                    // +0x328
};

class c_GAM_seen {
public:
    int Add(c_Vector3 *pos, c_GAM_ply8 *who, float a, float b, int c, int d, int e); // 0x10192980
};

extern unsigned int g_1080c770;
extern c_GAM_ply8 *g_1080c774[];
extern float g_106adef0[10][10];

class c_GAM_ai7 {
public:
    void Look();                                    // 0x101a5f30
    void Func_10196120(c_GAM_ply8 *p, int a);       // 0x10196120

    c_GAM_ply8 *m_0;
    int _04[0xc5];
    c_GAM_seen m_318;               // +0x318
    char _319[0x84f];
    float m_b68;                    // +0xb68
};

// STUB: GAME 0x101a5f30 vector temporaries get other stack slots
void c_GAM_ai7::Look()
{
    c_GAM_ply8 *self = m_0;
    c_Vector3 pos = self->m_d0;
    float fov = self->m_14 ? 10.0f : m_b68 * 0.5f;
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_ply8 *q = g_1080c774[i];
        if (q->m_0 == 1 && q->m_2d0->m_8 > 0.0f && (~q->m_c8 & 0x2000) && !(q->m_cc & 1)
            && V_DistSqR(q->m_d0, pos) < 100.0f) {
            float rel = g_106adef0[q->m_8][self->m_8];
            if (rel < 0.0f) {
                c_Vector3 d = V_Sub(q->m_d0, pos);
                float dir = (float)atan2(d.x, d.y);
                float yaw = self->m_fc;
                dir = COM_hlp_SetZero2Pi(dir);
                yaw = COM_hlp_SetZero2Pi(yaw);
                float diff = (float)fabs(COM_hlp_GetAnglesDiff(yaw, dir));
                if (q->m_c8 & 0x200)
                    diff *= 0.5f;
                if (diff < fov) {
                    c_Vector3 eye;
                    if (self->m_14)
                        eye = self->m_34;
                    else
                        eye = V_Add(self->m_d0, self->BonePos(self->m_328, 1));
                    c_Vector3 at;
                    if (q->m_14)
                        at = q->m_34;
                    else
                        at = V_Add(q->m_d0, q->BonePos(q->m_328, 1));
                    c_Vector3 v = V_Sub(at, eye);
                    if (!COL_GetLineCollision(&eye, &v, 1, 0, 0)) {
                        if (m_318.Add(&at, q, rel, 2.0f, 0, 0, 1))
                            Func_10196120(q, 0);
                    }
                }
            }
        }
    }
}

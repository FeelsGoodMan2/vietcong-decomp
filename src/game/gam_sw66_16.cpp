#include <stdlib.h>
#include <math.h>

struct c_Vector3 {
    float x, y, z;
};
struct s_sphere {
    c_Vector3 c;
    float r;
};
class c_PHS_do;
class c_BES_BarAnim {
public:
    int _00;
    int m_4[14];
    c_Vector3 m_3c;
    int _48[3];
    c_Vector3 m_54;
};
__declspec(dllimport) c_BES_BarAnim *COM_BARANIM_Get(s_sphere *s, int *idx, c_Vector3 *pos, c_Vector3 *dir, float f);
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *p, c_Vector3 *d, int a, c_PHS_do *o, int b);

struct s_GAM_barInfo { int _00[3]; int m_c; };
struct s_GAM_barEnt { s_GAM_barInfo *m_0; int _04[3]; };
extern s_GAM_barEnt g_10802a20[];

struct s_GAM_actor66 {
    int _00[24];
    int m_60;
    int _64[27];
    c_Vector3 m_d0;                 // position
};

class c_GAM_vault66 {
public:
    void Update(float dt);                          // 0x101996c0

    s_GAM_actor66 *m_0;
    int _04[8];
    c_Vector3 m_24;                 // wanted position
    int _30[(0x328 - 0x30) / 4];
    unsigned int m_328;
    int _32c[(0xbe8 - 0x32c) / 4];
    float m_be8;                    // check timer
    float m_bec;                    // cooldown
    c_Vector3 m_bf0;                // last direction
    int m_bfc;
    int m_c00;
};

// STUB: GAME 0x101996c0 vector temps and frame layout, logic complete
void c_GAM_vault66::Update(float dt)
{
    m_bfc = 0;
    if (m_0->m_60 == 0) {
        s_sphere sph;
        sph.c = m_0->m_d0;
        sph.r = 0.5f;
        int idx = 0;
        c_Vector3 pos = m_0->m_d0;
        c_Vector3 dir;
        dir.x = m_24.x - pos.x;
        dir.y = m_24.y - pos.y;
        dir.z = m_24.z - pos.z;
        dir.z = 0.0f;
        float len = (float)sqrt(dir.y * dir.y + dir.x * dir.x);
        if (len > 0.0f) {
            float k = 1.0f / len;
            dir.z = 0.0f;
            dir.x *= k;
            dir.y *= k;
        }
        c_BES_BarAnim *anim = COM_BARANIM_Get(&sph, &idx, &pos, &dir, 0.0f);
        if (anim && (!(m_328 > 0) || !g_10802a20[anim->m_4[idx]].m_0->m_c)) {
            c_Vector3 v;
            v.x = anim->m_3c.x - anim->m_54.x;
            v.y = anim->m_3c.y - anim->m_54.y;
            v.z = anim->m_3c.z - anim->m_54.z;
            if (idx == 0) {
                v.x = -v.x;
                v.y = -v.y;
                v.z = -v.z;
            }
            c_Vector3 end;
            end.x = v.x + pos.x;
            end.y = v.y + pos.y;
            float l = (float)sqrt(v.y * v.y + v.x * v.x + v.z * v.z);
            if (l > 0.0f) {
                float k = 1.0f / l;
                v.x *= k;
                v.y *= k;
                v.z *= k;
            }
            if (!(m_bec > 0.0f) || v.y * m_bf0.y + v.z * m_bf0.z + v.x * m_bf0.x > 0.0f) {
                float dx = m_24.x - pos.x;
                float dy = m_24.y - pos.y;
                float ex = m_24.x - end.x;
                float ey = m_24.y - end.y;
                if (ey * ey + ex * ex < dy * dy + dx * dx) {
                    m_bf0 = v;
                    m_bfc = 1;
                    m_c00 = 0;
                    m_bec = 4.0f;
                }
            }
        }
        if (!m_bfc) {
            m_be8 -= dt;
            if (m_be8 <= 0.0f) {
                m_c00 = 0;
                m_be8 = ((float)rand() * (2.0f / 32767.0f) - 1.0f) * 0.02f + 0.15f;
                c_Vector3 d;
                d.x = m_24.x - m_0->m_d0.x;
                d.y = m_24.y - m_0->m_d0.y;
                d.z = m_24.z - m_0->m_d0.z;
                float n = (float)sqrt(d.z * d.z + d.y * d.y + d.x * d.x);
                if (n > 2.0f) {
                    float k = 2.0f / n;
                    d.x = k * d.x;
                    d.y *= k;
                    d.z *= k;
                }
                c_Vector3 p[3];
                p[0] = m_0->m_d0;
                p[0].z += 1.1f;
                p[1] = m_0->m_d0;
                p[1].z += 1.5f;
                p[2] = m_0->m_d0;
                p[2].z += 1.8f;
                int i;
                for (i = 0; i < 3; i++)
                    if (COL_GetLineCollision(&p[i], &d, 0, 0, 1))
                        break;
                if (i < 3) {
                    c_Vector3 q = m_0->m_d0;
                    q.z += 0.95f;
                    if (!COL_GetLineCollision(&q, &d, 0, 0, 1))
                        m_c00 = 1;
                }
            }
        }
    }
}

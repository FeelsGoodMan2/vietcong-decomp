// Swarm worker 81: is a friend in the line of fire.
#include <math.h>
#include <string.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
inline c_Vector3 SW81_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 SW81_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline float SW81_Len(const c_Vector3 &a)
{
    return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}
class c_Matrix {
public:
    float m[4][4];
};
inline c_Matrix SW81_Identity()
{
    c_Matrix r;
    memset(&r, 0, sizeof r);
    for (int i = 0; i < 4; i++)
        r.m[i][i] = 1.0f;
    return r;
}
inline c_Vector3 SW81_Xform(const c_Vector3 &v, const c_Matrix *m)
{
    if (!m)
        return v;
    c_Vector3 r;
    float w = 1.0f / (v.x * m->m[0][3] + v.y * m->m[1][3] + v.z * m->m[2][3] + m->m[3][3]);
    r.x = (v.x * m->m[0][0] + v.y * m->m[1][0] + v.z * m->m[2][0] + m->m[3][0]) * w;
    r.y = (v.x * m->m[0][1] + v.y * m->m[1][1] + v.z * m->m[2][1] + m->m[3][1]) * w;
    r.z = (v.x * m->m[0][2] + v.y * m->m[1][2] + v.z * m->m[2][2] + m->m[3][2]) * w;
    return r;
}
class c_ske_skelet;
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *v);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out);

struct s_GAM_iske81 { c_ske_skelet *m_skelet; };
class c_GAM_ply8 {
public:
    int m_0;
    int m_4;
    int m_8;
    int m_c[2];
    int m_14;
    int _18[0x2c];
    unsigned int m_c8;
    int _cc;
    c_Vector3 m_d0;
    int _dc[8];
    float m_fc;
    int _100[(0x324 - 0x100) / 4];
    float m_324;
    float m_328;
    int _32c[(0x378 - 0x32c) / 4];
    s_GAM_iske81 *m_378;
};
extern unsigned int g_1080c770;
extern c_GAM_ply8 *g_1080c774[];
extern float g_106adef0[10][10];

struct s_GAM_sph81 {
    c_Vector3 m_c;
    float m_r;
};

// STUB: GAME 0x1019e030 matrix and vector temporaries (frame 0x164 vs 0x144)
int GAM_1019e030(c_Vector3 *from, c_Vector3 *to, c_GAM_ply8 *p)
{
    c_Vector3 dir = SW81_Sub(*to, *from);
    int team = p->m_8;
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_ply8 *e = g_1080c774[i];
        if (e == p || e->m_0 != 1)
            continue;
        if (!((g_106adef0[team][e->m_8] >= 0.0f) & ((~e->m_c8 >> 13) & 1)))
            continue;
        s_GAM_sph81 pts[3];
        unsigned int n;
        switch (e->m_14) {
        case 0: {
            c_Vector3 d = SW81_Sub(e->m_d0, *to);
            if (d.x * d.x + d.y * d.y + d.z * d.z < 9.0f)
                continue;
            int k;
            if (*(int *)&e->m_328 == 0x40000000)
                k = 2;
            else
                k = e->m_328 >= 1.0f;
            switch (k) {
            case 0:
                pts[2].m_c = e->m_d0;
                pts[0].m_c = e->m_d0;
                pts[0].m_c.z += 0.3f;
                n = 3;
                pts[1].m_c = e->m_d0;
                pts[1].m_c.z += 0.9f;
                pts[0].m_r = 0.5f;
                pts[1].m_r = 0.5f;
                pts[2].m_r = 0.5f;
                pts[2].m_c.z += 1.5f;
                break;
            case 1:
                pts[1].m_c = e->m_d0;
                pts[0].m_c = e->m_d0;
                pts[0].m_c.z += 0.3f;
                n = 2;
                if (e->m_324 > 0.0f)
                    pts[1].m_c.z += 0.9f;
                else
                    pts[1].m_c.z += 0.7f;
                pts[0].m_r = 0.5f;
                pts[1].m_r = 0.5f;
                break;
            case 2: {
                float a = e->m_fc;
                float c = (float)cos(a);
                float s = (float)sin(a);
                c_Matrix m = SW81_Identity();
                m.m[0][0] = c;
                m.m[0][1] = -s;
                m.m[1][0] = s;
                m.m[1][1] = c;
                c_Vector3 v1;
                v1.x = 0.0f;
                v1.y = 0.6f;
                v1.z = 0.0f;
                c_Vector3 v2;
                v2.x = 0.0f;
                v2.y = -0.6f;
                v2.z = 0.0f;
                n = 3;
                pts[0].m_c = SW81_Add(SW81_Xform(v1, &m), e->m_d0);
                pts[2].m_c = SW81_Add(SW81_Xform(v2, &m), e->m_d0);
                pts[1].m_c = e->m_d0;
                pts[0].m_r = 0.7f;
                pts[1].m_r = 0.7f;
                pts[2].m_r = 0.7f;
                break;
            }
            }
            break;
        }
        case 1:
            if (!SKE_GetBoneEndLoc(e->m_378->m_skelet, 0x16, &pts[0].m_c))
                COM_message("SKE_GetBoneEndLoc() 1");
            pts[0].m_r = 0.45f;
            if (!SKE_GetBoneEndLoc(e->m_378->m_skelet, 0xb, &pts[1].m_c))
                COM_message("SKE_GetBoneEndLoc() 2");
            pts[1].m_r = 0.6f;
            n = 2;
            pts[1].m_c.x = pts[1].m_c.x + pts[0].m_c.x;
            pts[1].m_c.y = pts[0].m_c.y + pts[1].m_c.y;
            pts[1].m_c.z = pts[1].m_c.z + pts[0].m_c.z;
            pts[1].m_c.x *= 0.5f;
            pts[1].m_c.y *= 0.5f;
            pts[1].m_c.z *= 0.5f;
            break;
        case 2:
            if (!SKE_GetBoneEndLoc(e->m_378->m_skelet, 0x16, &pts[0].m_c))
                COM_message("SKE_GetBoneEndLoc() 1");
            pts[0].m_r = 0.5f;
            if (!SKE_GetBoneEndLoc(e->m_378->m_skelet, 0xb, &pts[1].m_c))
                COM_message("SKE_GetBoneEndLoc() 2");
            pts[1].m_r = 0.7f;
            n = 2;
            pts[1].m_c.x = pts[1].m_c.x + pts[0].m_c.x;
            pts[1].m_c.y = pts[0].m_c.y + pts[1].m_c.y;
            pts[1].m_c.z = pts[1].m_c.z + pts[0].m_c.z;
            pts[1].m_c.x *= 0.5f;
            pts[1].m_c.y *= 0.5f;
            pts[1].m_c.z *= 0.5f;
            break;
        default:
            n = 0;
            break;
        }
        for (unsigned int j = 0; j < n; j++) {
            c_Vector3 near_;
            CALC_NearestPointLineSegment(&pts[j].m_c, from, &dir, &near_);
            c_Vector3 a = SW81_Sub(near_, pts[j].m_c);
            c_Vector3 b = SW81_Sub(near_, *from);
            if (SW81_Len(a) < SW81_Len(b) * 0.1f + pts[j].m_r)
                return 0;
        }
    }
    return 1;
}

// Player: debug spheres of the local player and the shadow under a soldier.
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_Matrix {
public:
    float m[4][4];
};
struct s_sphere {
    c_Vector3 m_c;
    float m_r;
};
struct s_REN_VideoOpt {
    int _00[3];
    int m_c;
};
struct I3D_CameraProp {
    c_Vector3 m_pos;
    int _0c[4];
    float m_1c;
};
struct s_Vert_xyzdifuv;
class c_ske_bone;
class c_ske_skelet;
class c_ISKE_COL;

__declspec(dllimport) void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, unsigned long c, int f);
__declspec(dllimport) void COM_WP_GetPos(short wp, c_Vector3 *out);
__declspec(dllimport) int ISKE_COL_IsVisible(c_ISKE_COL *c);
__declspec(dllimport) void SKE_CBONE_FillSphereMatrix(c_ske_bone *b, c_Matrix *m);
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();
__declspec(dllimport) I3D_CameraProp *REN_Get_REN_camera();
__declspec(dllimport) int REN_sphere_visible(c_Vector3 *pos, float r);
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *out);
__declspec(dllimport) void COM_SDW_Compute(s_sphere *a, s_sphere *b, float alpha);
__declspec(dllimport) void COM_SDW_ComputeCircle(s_sphere *s, float r, float alpha);
__declspec(dllimport) int COM_SDW_GetShadowsNr();
__declspec(dllimport) int COM_SDW_GetShadowVerts(unsigned long i);
__declspec(dllimport) s_Vert_xyzdifuv *COM_SDW_GetShadowData(unsigned long i);

#define V8(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7();
struct s_GAM_fog {
    int m_0;
    float m_start;
    float m_end;
};
class c_GAM_drv7 {
public:
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5)
    virtual void W48(); virtual void W49();
    virtual void DrawPrim(s_Vert_xyzdifuv *v, int n, int fvf, int a, int tex, int b, int c, int d); // +0xc8
    V8(6) V8(7)
    virtual void W67(); virtual void W68(); virtual void W69(); virtual void W70(); virtual void W71(); virtual void W72();
    virtual void SetState(int a, int b);            // +0x124
    virtual void W74(); virtual void W75();
    virtual void SetTex(int a);                     // +0x130
    virtual void W77(); virtual void W78(); virtual void W79(); virtual void W80(); virtual void W81();
    virtual void GetFog(s_GAM_fog *f);              // +0x148
    virtual int IsFog();                            // +0x14c
};
extern c_GAM_drv7 *g_1077748c;

struct s_GAM_spot80 {
    c_Vector3 m_pos;
    int m_c;
    float m_w;
    int _14;
    float m_18;
    float m_1c;
};
struct c_GAM_seen {
    int _00[3];
    unsigned int m_num;             // +0x0c
    int _10[2];
    s_GAM_spot80 m_spot[1];         // +0x18
};
class c_GAM_aiS {
public:
    void DrawWay();                                 // 0x101a24b0
    int _00[0x6d];
    int m_1b4;                      // +0x1b4
    int _1b8[0x58];
    c_GAM_seen m_318;               // +0x318
};
struct s_GAM_skelBone {
    unsigned int m_n;
    s_sphere *m_sph;
    int _08;
    c_ske_bone *m_c;
    int _10;
};
class c_ISKE_COL {
public:
    unsigned int m_n;
    int _04;
    s_GAM_skelBone *m_bones;        // +0x08
};
struct s_GAM_model {
    c_ske_skelet *m_0;
    int _04[0xf];
    c_ISKE_COL *m_40;               // +0x40
};
struct s_GAM_hp80 {
    int _00[2];
    float m_8;
};
class c_GAM_player {
public:
    void Func_10189b40(int a);                      // 0x10189b40
    int _00[5];
    int m_14;                       // +0x14
    int _18[0x2c];
    unsigned int m_c8;              // +0xc8
    int _cc;
    c_Vector3 m_d0;                 // +0xd0
    int _dc[0x7d];
    s_GAM_hp80 *m_2d0;              // +0x2d0
    int _2d4[0xd];
    int m_308;                      // +0x308
    int _30c[7];
    float m_328;                    // +0x328
    int _32c[0x13];
    s_GAM_model *m_378;             // +0x378
    int _37c[0xbf];
    c_GAM_aiS *m_678;               // +0x678
    int _67c[0x16];
    int m_6d4;                      // +0x6d4
    int _6d8[0x10d];
    int m_b0c;                      // +0xb0c
};
extern c_GAM_player *g_1080d45c;
extern int g_10778fdc;
extern unsigned int g_10802a08;
extern float g_10802a0c;
extern int g_1080bdb8;
extern int g_1080bdbc;

inline c_Vector3 GAM_Transform(const c_Matrix *m, const c_Vector3 &v)
{
    c_Vector3 r;
    if (!m) {
        r = v;
        return r;
    }
    float w = 1.0f / (m->m[2][3] * v.z + m->m[1][3] * v.y + m->m[0][3] * v.x + m->m[3][3]);
    r.x = (m->m[2][0] * v.z + m->m[1][0] * v.y + m->m[0][0] * v.x + m->m[3][0]) * w;
    r.y = (m->m[2][1] * v.z + m->m[1][1] * v.y + m->m[0][1] * v.x + m->m[3][1]) * w;
    r.z = (m->m[2][2] * v.z + m->m[1][2] * v.y + m->m[0][2] * v.x + m->m[3][2]) * w;
    return r;
}
inline c_Matrix GAM_Identity()
{
    c_Matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        r.m[i][i] = 1.0f;
    return r;
}

// STUB: GAME 0x10189b40 frame 0x1c bytes smaller, register choice
void c_GAM_player::Func_10189b40(int a)
{
    if (!(~m_c8 & 0x2000))
        return;
    if (this == g_1080d45c) {
        if (m_678) {
            m_678->DrawWay();
            int wp = m_678->m_1b4;
            if (wp >= 0) {
                s_sphere s;
                COM_WP_GetPos(wp, &s.m_c);
                s.m_r = 0.2f;
                COM_RenderSphere(&s, 10, 0, 0xff00, 0);
            }
            c_GAM_seen *seen = &m_678->m_318;
            for (unsigned int i = 0; i < seen->m_num; i++) {
                if (seen->m_spot[i].m_w < 0.0f) {
                    s_sphere s;
                    s.m_c = seen->m_spot[i].m_pos;
                    s.m_r = seen->m_spot[i].m_18 / seen->m_spot[i].m_1c * 0.3f;
                    if (seen->m_spot[i].m_c)
                        COM_RenderSphere(&s, 8, 0, 0xffff00, 0);
                    else
                        COM_RenderSphere(&s, 8, 0, 0x555500, 0);
                }
            }
        } else if (m_6d4 >= 0) {
            s_sphere s;
            COM_WP_GetPos((unsigned short)m_6d4, &s.m_c);
            s.m_r = 0.2f;
            COM_RenderSphere(&s, 10, 0, 0xff00, 0);
        }
    }
    int off = a & 1;
    if (!off && g_10778fdc && m_378) {
        c_ISKE_COL *col = m_378->m_40;
        if (col && ISKE_COL_IsVisible(col)) {
            for (unsigned int i = 0; i < col->m_n; i++) {
                s_GAM_skelBone *bone = &col->m_bones[i];
                c_Matrix m;
                SKE_CBONE_FillSphereMatrix(bone->m_c, &m);
                c_Matrix mat = GAM_Identity();
                for (unsigned int j = 0; j < bone->m_n; j++) {
                    s_sphere s;
                    s.m_c = GAM_Transform(&m, bone->m_sph[j].m_c);
                    s.m_r = bone->m_sph[j].m_r;
                    COM_RenderSphere(&s, 10, &mat, 0xffffff, 0);
                }
            }
        }
    }
    if (g_10802a0c < 0.05f)
        return;
    if (m_d0.x == 0.0f && m_d0.y == 0.0f)
        return;
    int q = off;
    switch (REN_GetVideoOpt()->m_c) {
    case 0:
        return;
    case 1:
        if (g_10802a08 < 2)
            return;
        q = 1;
        break;
    case 2:
        q = g_10802a08;
        break;
    }
    if (off)
        return;
    if (!(m_2d0->m_8 > 0.0f))
        return;
    if (m_b0c)
        return;
    if (m_14 && m_14 != 4)
        return;
    c_Vector3 p = m_d0;
    I3D_CameraProp *cam = REN_Get_REN_camera();
    float x = cam->m_pos.x - p.x;
    float y = cam->m_pos.y - p.y;
    float z = cam->m_pos.z - p.z;
    float e = (float)sqrt(x * x + y * y + z * z);
    float dist = e;
    e *= REN_Get_REN_camera()->m_1c;
    float h = (REN_Get_REN_camera()->m_pos.z - m_d0.z) * 1.5f;
    if (h < 0.0f)
        h = 0.0f;
    if (h + 20.0f < e)
        return;
    if (!REN_sphere_visible(&m_d0, 3.0f))
        return;
    if (m_308)
        return;
    float fade;
    if (g_1077748c->IsFog()) {
        s_GAM_fog f;
        g_1077748c->GetFog(&f);
        if (dist < f.m_start)
            fade = 1.0f;
        else {
            if (!(dist < f.m_end))
                return;
            fade = 1.0f - (dist - f.m_start) / (f.m_end - f.m_start);
        }
    } else
        fade = 1.0f;
    float alpha = g_10802a0c * fade;
    switch (q) {
    case 2: {
        for (unsigned int k = 0; k < 2; k++) {
            s_sphere s1;
            if (k)
                SKE_GetBoneEndLoc(m_378->m_0, 2, &s1.m_c);
            else
                SKE_GetBoneEndLoc(m_378->m_0, 7, &s1.m_c);
            s1.m_c.z += 0.1f;
            s1.m_r = 0.5f;
            s_sphere s2 = s1;
            s2.m_c.z = (2.0f - m_328) * 0.75f + s1.m_c.z;
            COM_SDW_Compute(&s1, &s2, alpha);
            for (unsigned int n = 0; n < (unsigned int)COM_SDW_GetShadowsNr(); n++) {
                g_1077748c->SetTex(0);
                g_1077748c->SetState(0, 3);
                g_1077748c->DrawPrim(COM_SDW_GetShadowData(n), COM_SDW_GetShadowVerts(n) / 3, 0x142, 4,
                                     g_1080bdb8, 4, 1, 1);
            }
        }
        break;
    }
    case 1: {
        s_sphere s;
        s.m_c = m_d0;
        s.m_r = 0.4f;
        COM_SDW_ComputeCircle(&s, 1.0f, alpha);
        for (unsigned int n = 0; n < (unsigned int)COM_SDW_GetShadowsNr(); n++) {
            g_1077748c->SetTex(0);
            g_1077748c->SetState(0, 3);
            g_1077748c->DrawPrim(COM_SDW_GetShadowData(n), COM_SDW_GetShadowVerts(n) / 3, 0x142, 4,
                                 g_1080bdbc, 4, 1, 1);
        }
        break;
    }
    }
}

// Explosion: light, particles, sound, burning, script damage, ear ringing, view shake, physics objects.
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_lig_light {
    float m_r, m_g, m_b;
    float m_radius;
    float m_10, m_14;
    float m_const;
    float m_linear;
    int m_type;                     // +0x20
    int m_24;
    c_Vector3 m_pos;
    float m_34[3];
    int m_40;
};
struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};
struct s_EFF;
struct s_GAM_spk;
class c_PHS_do;
class c_COM_BURN_obj;
struct s_NOD;

__declspec(dllimport) void COM_ExLight_Add(s_lig_light *l, float time, unsigned long flags);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b,
                                         unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) s_EFF *PTC_Create_Static(unsigned long id, c_Vector3 *p, float a, float b);
__declspec(dllimport) void COM_BURN_List_TryToIgnite(s_sphere *s, int a);
__declspec(dllimport) void COM_BURNOBJ_TryToIgnite(c_COM_BURN_obj *o, s_sphere *s, float *h);
__declspec(dllimport) void COM_SndExt_MakeEarWheeze(float a, float b, int c);
__declspec(dllimport) void PHS_GetObjects(s_sphere *s, s_NOD **l, unsigned long *n, unsigned long f);
__declspec(dllimport) int PHS_GetObjectGhostFlag(c_PHS_do *o);
__declspec(dllimport) int PHS_IsObjectWithZeroWeight(c_PHS_do *o);
__declspec(dllimport) void PHS_Object_AddMomentum(c_PHS_do *o, c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *n, float w,
                                                  float v);

class c_GAM_6ad4b8 {
public:
    void LoudShot(s_GAM_spk *s, const c_Vector3 *pos); // 0x100c4f60
    int m_00;
};
extern c_GAM_6ad4b8 g_106ad4b8;
extern int g_1082f940;
extern s_sphere g_1082f944;
extern int g_106b4560;
extern int g_10777d28;
extern int g_1020da78[0x47];
extern s_NOD *g_1082f170[500];

class s_GAM_1017f1d0 { public: void Set2(c_Vector3 *v, float a, int b); }; // 0x1017f200
class c_GAM_player {
public:
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
    int m_0;
    int _04[0x2a1];
    s_GAM_1017f1d0 m_a88;           // +0xa88
};
extern c_GAM_player *g_1080d458;

struct s_GAM_mat44 {
    float m[4][4];
    s_GAM_mat44() {}
    s_GAM_mat44(const s_GAM_mat44 &o) { memcpy(m, o.m, sizeof(m)); }
};
struct s_GAM_xform {
    float m_pos[3];
    float m_rot[3];
    float m_scale[3];
};
void ED_MatFromAngles(struct s_ED_mat *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx,
                      float ty, float tz);              // 0x1003a520
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);   // 0x10033250

inline c_Vector3 GAM_MatPos83(const s_GAM_mat44 *m)
{
    c_Vector3 r;
    if (!m) {
        r.x = r.y = r.z = 0;
        return r;
    }
    float w = 1.0f / m->m[3][3];
    r.x = m->m[3][0] * w;
    r.y = m->m[3][1] * w;
    r.z = m->m[3][2] * w;
    return r;
}

class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();                             // 0x10032ee0
    int IsChanged();                                    // 0x100332c0

    void Update()
    {
        if (!(m_64 & 2) && ((m_64 & 4) || (m_parent && m_parent->IsChanged()))) {
            for (unsigned int i = 0; i < m_4; i++)
                *m_8[i] |= 4;
            m_64 &= ~4;
            if (m_parent) {
                if (m_xf) {
                    s_GAM_mat44 local;
                    ED_MatFromAngles((s_ED_mat *)&local, m_xf->m_rot[0], m_xf->m_rot[1], m_xf->m_rot[2],
                                     m_xf->m_scale[0], m_xf->m_scale[1], m_xf->m_scale[2], m_xf->m_pos[0],
                                     m_xf->m_pos[1], m_xf->m_pos[2]);
                    m_c = GAM_MatMul(m_parent->GetWorld(), local);
                } else {
                    m_c = GAM_MatMul(m_parent->GetWorld(), *m_68);
                }
            } else {
                if (m_xf)
                    ED_MatFromAngles((s_ED_mat *)&m_c, m_xf->m_rot[0], m_xf->m_rot[1], m_xf->m_rot[2],
                                     m_xf->m_scale[0], m_xf->m_scale[1], m_xf->m_scale[2], m_xf->m_pos[0],
                                     m_xf->m_pos[1], m_xf->m_pos[2]);
                else
                    m_c = *m_68;
            }
        }
    }
    c_Vector3 WorldPos()
    {
        GetWorld();
        return GAM_MatPos83(&m_c);
    }
    c_Vector3 Pos()
    {
        Update();
        return GAM_MatPos83(&m_c);
    }

    c_GAM_wnode *m_parent;          // +0x00
    unsigned int m_4;
    unsigned int **m_8;
    s_GAM_mat44 m_c;                // +0x0c
    int _4c[4];
    s_GAM_xform *m_xf;              // +0x5c
    int _60;
    unsigned int m_64;
    s_GAM_mat44 *m_68;
};

struct s_GAM_phsRef {
    int _00[0x23];
    c_PHS_do *m_8c;
    c_COM_BURN_obj *m_90;
};
struct s_NOD {
    int _00;
    c_GAM_wnode *m_4;
    int _08[26];
    s_GAM_phsRef *m_70;
};

unsigned int GAM_WEAP_BlastFx(c_Vector3 *pos, float r);             // 0x101ce560
void GAM_101b0820(s_sphere *s, float pw, int own, int type, c_Vector3 *dir, int b, int c); // 0x101b0820
int GAM_100c4430(void *p, float r);                                 // 0x100c4430
int GAM_100c4490(void *p);                                          // 0x100c4490
void GAM_WEAP_DamageDO(c_PHS_do *o, c_Vector3 *pos, c_Vector3 *dir, float dmg, int who); // 0x101cbea0

inline float V_Dist2(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// STUB: GAME 0x101ce9c0 frame larger (matrix temporaries not shared), registers
void GAM_101ce9c0(float *pos, int id, float r, float pw, int own, int type)
{
    c_Vector3 *p0 = (c_Vector3 *)pos;
    if (p0->x > 50000.0f || p0->x < -50000.0f || p0->y > 50000.0f || p0->y < -50000.0f
        || p0->z > 50000.0f || p0->z < -50000.0f)
        return;
    if (g_1082f940 && V_Dist2(*p0, g_1082f944.m_pos) < g_1082f944.m_r) {
        g_1082f940 = 0;
        g_106ad4b8.LoudShot(0, p0);
    }
    s_lig_light li;
    li.m_r = 1.0f;
    li.m_g = 1.0f;
    li.m_b = 1.0f;
    li.m_radius = ((rand() * (2.0f / 32767.0f) - 1.0f) * 0.5f + 2.0f) * r;
    li.m_const = 0;
    li.m_linear = 1.0f;
    li.m_type = 0;
    li.m_pos = *p0;
    li.m_40 = 0;
    COM_ExLight_Add(&li, 0.6f, 1);

    unsigned int k = 0;
    if (id) {
        k = GAM_WEAP_BlastFx(p0, r);
        if (k < 2)
            PTC_Create_Static(id, p0, 1.0f, 1.0f);
        if (!k)
            SNDS_PlaySound(0, 0x275b, COM_SndCtrl_Create(p0, 1, 0), 1, 0, 0x80007500, 0, 0);
    }

    s_sphere sph;
    sph.m_pos = *p0;
    sph.m_r = r * 0.7f;
    if (!g_10777d28)
        COM_BURN_List_TryToIgnite(&sph, 1);
    sph.m_r = r;
    if (g_1020da78[0])
        GAM_101b0820(&sph, pw, own, type, 0, 0, 0);

    if (g_1080d458 && g_1080d458->m_0 == 1 && !g_1080d458->Is_2d0_08_NotPositive()) {
        c_Vector3 p = *p0;
        float d = V_Dist(*g_1080d458->GetPos(), p);
        float f;
        if (d < r)
            f = 1.0f;
        else
            f = 1.0f - (d - r) / (r * 4.0f);
        if (f > 0.5f) {
            switch (k) {
            case 2:
                COM_SndExt_MakeEarWheeze(f * 3.0f, f - 0.5f, g_106b4560);
                break;
            case 1:
                COM_SndExt_MakeEarWheeze(f * 6.0f, (f - 0.5f) * 1.5f, g_106b4560);
                break;
            case 0:
                COM_SndExt_MakeEarWheeze(f * 8.0f, (f - 0.5f) * 2.0f, g_106b4560);
                break;
            }
        }
        if (f > 0.0f) {
            c_Vector3 v;
            v.x = f * 0.15f;
            v.y = f * 0.15f;
            v.z = f * 0.15f;
            g_1080d458->m_a88.Set2(&v, (f + 1.0f) * 0.2f, 0x3ca3d70a);
        }
    }

    GAM_100c4430(p0, r);
    GAM_100c4490(p0);

    unsigned long n = 500;
    PHS_GetObjects(&sph, g_1082f170, &n, 0);
    for (unsigned long i = 0; i < n; i++) {
        s_NOD *o = g_1082f170[i];
        if (!o->m_70 || !o->m_70->m_8c || PHS_GetObjectGhostFlag(o->m_70->m_8c))
            continue;
        c_Vector3 q = g_1082f170[i]->m_4->WorldPos();
        float dist = V_Dist(q, *p0);
        float h;
        if (!PHS_IsObjectWithZeroWeight(g_1082f170[i]->m_70->m_8c)) {
            c_Vector3 v = V_Sub(q, *p0);
            float len = (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
            if (len > 0.0f) {
                float s = 1.0f / len;
                v.x *= s;
                v.y *= s;
                v.z *= s;
            }
            PHS_Object_AddMomentum(g_1082f170[i]->m_70->m_8c, &q, &v, &v, 10.0f, 10.0f);
        }
        c_COM_BURN_obj *burn = g_1082f170[i]->m_70->m_90;
        if (burn && !g_10777d28) {
            COM_BURNOBJ_TryToIgnite(burn, &sph, &h);
            if (h > 0.0f)
                GAM_WEAP_DamageDO(g_1082f170[i]->m_70->m_8c, &q, 0, h * pw, 2);
        } else {
            q = g_1082f170[i]->m_4->Pos();
            h = 1.0f - dist / r;
            if (h > 0.0f)
                GAM_WEAP_DamageDO(g_1082f170[i]->m_70->m_8c, &q, 0, h * pw, 2);
        }
    }
}

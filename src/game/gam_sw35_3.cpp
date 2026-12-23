// Swarm 35, part 3: effects of a hit: bullet marks, particles and sounds, blast near the ground or water.
#include <windows.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "gam_weapdef.h"

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    float x, y, z;
    void Normalize()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f) {
            l = 1.0f / l;
            x *= l;
            y *= l;
            z *= l;
        }
    }
    void operator+=(c_Vector3 b) { x += b.x; y += b.y; z += b.z; }
};
inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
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
inline float V_LenSq(float x, float y, float z) { return x * x + y * y + z * z; }
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

struct s_EFF;
struct s_sphere { c_Vector3 m_pos; float m_r; };
struct s_COM_ColMat_MissileGroup {
    int m_0;                        // percent that go through, 1 = none
    unsigned long m_ptc;
    unsigned long m_snd;
    unsigned long m_sndDebris;
    float m_size;                   // of the mark
    float m_u, m_v;
    float m_su, m_sv;
    int m_rotate;                   // +0x24
    float m_dist;
};
class c_COM_ColMat {
public:
    int _00[0x39f];
    float m_dropSx[2];              // +0xe7c, by missile drop type
    float m_dropSy[8];
    int m_blastEff[2];              // +0xea4, ground, ceiling
    float m_blastEffSize[2];
    unsigned long m_blastPtc[2];
    float m_ebc;
};
struct c_cface { int _00[14]; c_COM_ColMat *m_mat; };
struct s_uvVert { float x, y, z, u, v; };
struct s_CALC_CLIP_UV2D {
    s_uvVert m_in[3];
    unsigned int m_num;             // triangles
    s_uvVert *m_out;
};
struct s_REN_VideoOpt { int _00[9]; float m_24; float m_28; };
struct s_COM_TPR_info {
    c_Vector3 m_from;
    c_Vector3 m_to;
    float m_size;
    float m_ang;
    float m_20;
    float m_24;
    unsigned int m_max;
    unsigned int m_num;
    void *m_vert;
};
__declspec(dllimport) void CALC_CLIP_UV2D(s_CALC_CLIP_UV2D *c);
__declspec(dllimport) int CALC_InterLineCface(c_Vector3 *a, c_Vector3 *b, c_cface *f, float *t, float *u);
__declspec(dllimport) void WAT_OCT_GetFaces(c_Vector3 *pos, float r, c_cface **l, unsigned long *n);
__declspec(dllimport) void COL_OCT_GetFaces_Low(c_Vector3 *pos, float r, c_cface **l, unsigned long *n);
__declspec(dllimport) void COM_TPR_calculate(s_COM_TPR_info *i);
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();
__declspec(dllimport) int REN_sphere_visible(s_sphere *s);
__declspec(dllimport) s_COM_ColMat_MissileGroup *COM_ColMat_Get_MissileGroup(unsigned long grp, c_COM_ColMat *m);
__declspec(dllimport) s_EFF *PTC_Create_Static(unsigned long id, c_Vector3 *pos, float a, float b);
__declspec(dllimport) s_EFF *PTC_Create_RotatedZ(unsigned long id, c_Vector3 *pos, float ang, float a, float b);
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b,
                                         unsigned long c, unsigned long d, unsigned long e, unsigned long f);

struct s_GAM_trackSrc { unsigned int m_num; s_uvVert *m_vert; int _08[2]; };
class c_GAM_trackA {
public:
    int Init(s_GAM_trackSrc *a, s_COM_ColMat_MissileGroup *b);
    unsigned int m_num;
    s_uvVert *m_vert;
    float m_time;
    int m_c;
};
struct s_GAM_hitInfo {
    int _00[9];
    c_Vector3 m_normal;             // +0x24
    int _30[2];
    c_COM_ColMat *m_mat;            // +0x38
};
class c_GAM_pk5 {
public:
    void Pack(s_GAM_hitInfo *p, int i);             // 0x10087ff0
};
class c_GAM_geff {
public:
    void Add(c_Vector3 *pos, int a, c_Vector3 *size); // 0x100dc9b0
    int _00[7];
};
class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual c_Vector3 *GetCam();    // +0x70
};
void GAM_AddTrack(s_GAM_trackSrc *a, s_COM_ColMat_MissileGroup *b, int temp); // 0x101cda30

extern HANDLE g_1077774c;
extern float g_1082cebc;
extern float g_1082cec0;
extern c_GAM_pk5 g_1054dab8;
extern c_GAM_drv7 *g_1077748c;
extern int g_106c4e34;
extern int g_106c90f0;
extern unsigned int g_1082baa4;
extern void *g_108029e0;
extern c_GAM_geff g_10718570[32];

// FUNCTION: GAME 0x101cdf10
int c_GAM_trackA::Init(s_GAM_trackSrc *a, s_COM_ColMat_MissileGroup *b)
{
    s_CALC_CLIP_UV2D c;
    s_uvVert buf[64];
    s_uvVert all[1000];
    memset(this, 0, sizeof(*this));
    unsigned int n = 0;
    for (unsigned int i = 0; i < a->m_num; i++) {
        for (int k = 0; k < 3; k++) {
            c.m_in[k].x = a->m_vert[i * 3 + k].x;
            c.m_in[k].y = a->m_vert[i * 3 + k].y;
            c.m_in[k].z = a->m_vert[i * 3 + k].z;
            c.m_in[k].u = a->m_vert[i * 3 + k].u;
            c.m_in[k].v = a->m_vert[i * 3 + k].v;
        }
        c.m_out = buf;
        CALC_CLIP_UV2D(&c);
        if (c.m_num) {
            unsigned int j = 0;
            for (unsigned int l = n * 3; l < (n + c.m_num) * 3; j++, l++) {
                all[l].x = buf[j].x;
                all[l].y = buf[j].y;
                all[l].z = buf[j].z;
                all[l].u = (buf[j].u * b->m_su + b->m_u) / g_1082cebc;
                all[l].v = (buf[j].v * b->m_sv + b->m_v) / g_1082cec0;
            }
            n += c.m_num;
        }
    }
    if (!n)
        return 0;
    m_num = n;
    m_vert = (s_uvVert *)HeapAlloc(g_1077774c, 0, n * 3 * sizeof(s_uvVert));
    memcpy(m_vert, all, n * 3 * sizeof(s_uvVert));
    m_time = 40.0f - m_num * 4;
    if (m_time < 10.0f)
        m_time = 10.0f;
    m_time *= REN_GetVideoOpt()->m_28;
    return 1;
}

// STUB: GAME 0x101cd5e0 push order around the third random offset
void GAM_WEAP_HitFx(c_Vector3 *pos, int a, s_WEAP_missile *mis, s_GAM_hitInfo *hit)
{
    s_COM_ColMat_MissileGroup *g = COM_ColMat_Get_MissileGroup(mis->m_group, hit->m_mat);
    g_1054dab8.Pack(hit, 0);
    if (!g)
        return;
    c_Vector3 p;
    s_sphere s;
    s_COM_TPR_info t;
    s_GAM_trackSrc src;
    if (g->m_ptc) {
        c_Vector3 d;
        float sx, sy;
        d = hit->m_normal;
        d.z = 0.001f;
        d.Normalize();
        if (mis->m_dropExt) {
            sx = hit->m_mat->m_dropSx[mis->m_dropExt];
            sy = hit->m_mat->m_dropSy[mis->m_dropExt];
        } else {
            sx = 1.0f;
            sy = 1.0f;
        }
        PTC_Create_RotatedZ(g->m_ptc, pos, (float)atan2(d.x, d.y), sx, sy);
    }
    if (g->m_snd)
        SNDS_PlaySound(0, g->m_snd, COM_SndCtrl_Create(pos, 1, 0), 1, 0, 0x80000800, 0, 0);
    if (g->m_sndDebris) {
        p = *pos;
        p.x += GAM_Rnd1() * 5.0f;
        p.y += GAM_Rnd1() * 5.0f;
        p.z += GAM_Rnd1() * 5.0f;
        SNDS_PlaySound(0, g->m_sndDebris, COM_SndCtrl_Create(&p, 1, 0), 1, 0, 0x80000700, 0, 0);
    }
    if (g->m_size < 1e-06f)
        return;
    if (!(mis->m_group == 5 && g_106c4e34) && g_1082baa4 >= 400)
        return;
    if (V_DistSq(*pos, *g_1077748c->GetCam()) > REN_GetVideoOpt()->m_24 * REN_GetVideoOpt()->m_24 * g->m_dist)
        return;
    if (rand() % 2) {
        s.m_pos = *pos;
        s.m_r = 0.1f;
        if (!REN_sphere_visible(&s))
            return;
    }
    int chance = g_106c90f0;
    if (rand() % 100 > chance)
        return;
    t.m_from = hit->m_normal;
    t.m_from += *pos;
    t.m_to = *pos;
    t.m_size = (GAM_Rnd1() * 0.1f + 1.0f) * g->m_size;
    if (g->m_rotate)
        t.m_ang = GAM_Rnd1() * 3.14159274f;
    else
        t.m_ang = 0;
    t.m_max = 4000;
    t.m_20 = -0.392699093f;
    t.m_num = 0;
    t.m_vert = g_108029e0;
    t.m_24 = 0.003f;
    COM_TPR_calculate(&t);
    if (t.m_num > 0) {
        src.m_num = t.m_num;
        src.m_vert = (s_uvVert *)t.m_vert;
        GAM_AddTrack(&src, g, mis->m_group == 5 && g_106c4e34);
    }
}

// STUB: GAME 0x101ce560 scheduling of the z offsets, material pointer reloaded
unsigned int GAM_WEAP_BlastFx(c_Vector3 *pos, float r)
{
    c_cface *faces[500];
    unsigned long n;
    c_Vector3 p;
    c_Vector3 dir;
    float t;
    float h;
    float rad = r * 0.52f;
    unsigned int ret = 0;
    for (unsigned int i = 0; i < 2; i++) {
        n = 500;
        p = *pos;
        if (!i)
            p.z += (h = r * 0.5f);
        else {
            h = r * 0.5f;
            p.z -= h;
        }
        WAT_OCT_GetFaces(&p, rad, faces, &n);
        c_cface *best = 0;
        float bt = FLT_MAX;
        unsigned int k;
        if (n) {
            dir.x = 0.001f;
            dir.y = 0;
            if (!i)
                dir.z = r;
            else
                dir.z = -r;
            p = *pos;
            for (k = 0; k < n; k++)
                if (CALC_InterLineCface(&p, &dir, faces[k], &t, 0) && bt > t) {
                    bt = t;
                    best = faces[k];
                }
        }
        n = 500;
        p = *pos;
        if (!i)
            p.z += h;
        else
            p.z -= h;
        COL_OCT_GetFaces_Low(&p, rad, faces, &n);
        if (n) {
            dir.x = 0.001f;
            dir.y = 0;
            p = *pos;
            if (!i) {
                dir.z = r;
                p.z -= 0.05f;
            } else {
                dir.z = -r;
                p.z += 0.05f;
            }
            for (k = 0; k < n; k++)
                if (CALC_InterLineCface(&p, &dir, faces[k], &t, 0) && bt > t && (i || t > 0.01)) {
                    bt = t;
                    best = faces[k];
                }
        }
        if (best) {
            p = V_Add(V_Mul(dir, bt), *pos);
            if (best->m_mat->m_blastEff[i]) {
                g_10718570[best->m_mat->m_blastEff[i]].Add(&p, 0,
                    &c_Vector3(best->m_mat->m_blastEffSize[i], best->m_mat->m_blastEffSize[i], best->m_mat->m_blastEffSize[i]));
            }
            if (!i && best->m_mat->m_ebc > 0.0f) {
                PTC_Create_Static(0xb2, &p, 1.0f, 1.0f);
                if (bt * r > best->m_mat->m_ebc) {
                    ret = 2;
                    SNDS_PlaySound(0, 0x8c7, COM_SndCtrl_Create(&p, 1, 0), 1, 0, 0x80007500, 0, 0);
                } else {
                    ret = 1;
                    SNDS_PlaySound(0, 0x8c6, COM_SndCtrl_Create(&p, 1, 0), 1, 0, 0x80007500, 0, 0);
                }
            } else if (bt < 0.6f && ret < 2)
                PTC_Create_Static(0xb3, &p, 1.0f, 1.0f);
            if (best->m_mat->m_blastPtc[i])
                PTC_Create_Static(best->m_mat->m_blastPtc[i], &p, 1.0f, 1.0f);
        }
    }
    return ret;
}

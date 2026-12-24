// Swarm 78: starting a barrier (vault) animation of a player.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline float V_Len(const c_Vector3 &a) { return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }

struct s_sphere { c_Vector3 m_pos; float m_r; };
struct s_COM_COL_sphdo {
    int _00[9];
    s_sphere m_24;
    int _34;
    s_sphere *m_38;
};
struct s_GAM_animInfo { int m_0; int m_4; float m_fps; unsigned int m_frames; int _10[4]; char *m_20; };
class c_ske_stream {
public:
    s_GAM_animInfo *m_0;
};
class c_ED_ANM_stg {
public:
    int m_0;
    int m_4;
    void LoadEvents(char *name);                    // 0x10085ff0
};
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *name);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) int COM_COL_SphDO_CollideStatic(s_COM_COL_sphdo *s, unsigned long f);

extern HANDLE g_1077774c;
extern c_Vector3 g_1080d430[];

struct s_GAM_barAnim {
    char *m_0;                  // file name
    c_ske_stream *m_4;
    c_ED_ANM_stg *m_8;
    int m_c;
    int m_10;
    unsigned int m_14;
};
struct s_GAM_barSet {
    int m_0[2];                 // counts
    s_GAM_barAnim *m_8[2];
};
extern s_GAM_barSet g_10802a18[];

struct s_GAM_barPt { c_Vector3 m_0; int _0c[3]; };
class c_BES_BarAnim {
public:
    int m_0;
    int m_4[14];
    s_GAM_barPt m_3c[2];
    c_Vector3 m_6c[2];
};

class c_GAM_mat {
public:
    float m[16];
    void Identity()
    {
        memset(m, 0, sizeof m);
        for (int i = 0; i < 4; i++)
            m[i * 5] = 1.0f;
    }
};
static inline c_GAM_mat GAM_RotZ(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    c_GAM_mat r;
    r.Identity();
    r.m[0] = c;
    r.m[1] = -s;
    r.m[4] = s;
    r.m[5] = c;
    return r;
}
static inline c_Vector3 GAM_Xform(const c_GAM_mat &m, const c_Vector3 &v)
{
    float w = 1.0f / (m.m[11] * v.z + m.m[3] * v.x + m.m[7] * v.y + m.m[15]);
    c_Vector3 r;
    r.x = (m.m[8] * v.z + m.m[0] * v.x + m.m[4] * v.y + m.m[12]) * w;
    r.y = (m.m[9] * v.z + m.m[1] * v.x + m.m[5] * v.y + m.m[13]) * w;
    r.z = (m.m[2] * v.x + m.m[6] * v.y + m.m[14] + m.m[10] * v.z) * w;
    return r;
}

struct s_GAM_scaleDef { int _00[5]; float m_14; };

class c_GAM_player {
public:
    int m_00[0x18];
    c_BES_BarAnim *m_60;
    int m_64;
    int m_68;
    float m_6c;
    float m_70;
    float m_74, m_78, m_7c, m_80;
    c_ske_stream *m_84;
    c_ED_ANM_stg *m_88;
    float m_8c;
    int m_90;
    unsigned int m_94;
    c_Vector3 m_98;
    c_Vector3 m_a4;
    c_Vector3 m_b0;
    c_Vector3 m_bc;
    int m_c8[2];
    c_Vector3 m_d0;
    int m_dc[6];
    float m_f4;
    int m_f8;
    float m_fc;
    int m_100[0x46];
    s_sphere m_218[4];
    int m_258[0x2b];
    s_COM_COL_sphdo *m_304;
    int m_308[0x1c];
    s_GAM_scaleDef **m_378;

    s_sphere *GetSphere(unsigned int set, unsigned int i); // 0x10187780
    int StartBarAnim(c_BES_BarAnim *a, int idx, c_Vector3 *pos); // 0x101894d0
};

// STUB: GAME 0x101894d0 frame and x87 layout, emutest only 1 ulp float rounding
int c_GAM_player::StartBarAnim(c_BES_BarAnim *a, int idx, c_Vector3 *pos)
{
    m_7c = m_78 = m_f4;
    m_60 = a;
    m_64 = 0;
    m_68 = 0;
    m_80 = m_74 = m_fc;

    int type = a->m_4[idx];
    s_GAM_barSet *set = &g_10802a18[type];
    int k = 0;
    if (set->m_0[0] == 0)
        k = 1;
    int r = (unsigned int)rand() % (unsigned int)set->m_0[k];
    s_GAM_barAnim *e = &set->m_8[k][r];
    if (!e->m_4) {
        char name[256];
        sprintf(name, "g\\characters\\anims\\baranim\\%s.stg", e->m_0);
        e->m_4 = SKE_LoadAnimData(name);
        COM_TXT_CutFilenameExtension(name);
        strcat(name, ".sto");
        if (BF_FileExist(name)) {
            e->m_8 = (c_ED_ANM_stg *)HeapAlloc(g_1077774c, 8, 8);
            e->m_8->m_0 = 0;
            e->m_8->m_4 = 0;
            e->m_8->LoadEvents(name);
        }
    }
    m_84 = e->m_4;
    m_88 = set->m_8[k][r].m_8;
    m_8c = (float)(m_84->m_0->m_frames - 1) / m_84->m_0->m_fps;
    m_90 = set->m_8[k][r].m_10;
    m_94 = set->m_8[k][r].m_14;
    m_6c = m_fc;
    m_98 = m_d0;
    m_a4 = *pos;

    c_Vector3 d = V_Sub(*pos, a->m_3c[idx].m_0);
    float wl = V_Len(a->m_6c[idx]);
    float f = (float)sqrt(d.z * d.z + d.y * d.y + d.x * d.x) / wl;
    m_b0 = a->m_3c[1 - idx].m_0;
    const c_Vector3 *w = &a->m_6c[1 - idx];
    float sx = f * w->x;
    float sy = f * w->y;
    m_b0.x += sx;
    m_b0.y += sy;
    m_b0.z += f * w->z;

    unsigned int pose = m_94;
    if (m_304) {
        for (int i = 0; i < 3; i++) {
            m_304->m_38[i] = *GetSphere(pose, i);
            c_Vector3 p = m_b0;
            m_304->m_38[i].m_pos.x += p.x;
            m_304->m_38[i].m_pos.y += p.y;
            m_304->m_38[i].m_pos.z += p.z;
        }
        m_304->m_24 = m_218[pose];
        c_Vector3 p = m_b0;
        m_304->m_24.m_pos.x += p.x;
        m_304->m_24.m_pos.y += p.y;
        m_304->m_24.m_pos.z += p.z;
    }

    if (COM_COL_SphDO_CollideStatic(m_304, 6)) {
        m_60 = 0;
        return 0;
    }

    c_Vector3 from = m_a4;
    m_70 = (float)atan2(m_b0.x - from.x, m_b0.y - from.y);

    s_GAM_animInfo *info = m_84->m_0;
    c_Vector3 first = *(c_Vector3 *)info->m_20;
    c_Vector3 last = *(c_Vector3 *)(info->m_20 + (info->m_frames - 1) * info->m_4);
    c_Vector3 delta = V_Sub(last, first);
    c_Vector3 q = V_Sub(V_Add(g_1080d430[m_90], delta), g_1080d430[m_94]);
    float scale = (*m_378)->m_14;
    c_Vector3 v;
    v.x = q.x * scale;
    v.y = -(q.z * scale);
    v.z = q.y * scale;

    c_GAM_mat m = GAM_RotZ(m_70);
    c_Vector3 moved = GAM_Xform(m, v);
    c_Vector3 to = V_Sub(m_b0, from);
    m_bc = V_Sub(to, moved);
    return 1;
}

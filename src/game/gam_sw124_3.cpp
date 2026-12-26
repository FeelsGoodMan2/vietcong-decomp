// Swarm 124, part 3: player script init, explosion damage, aimed push of physics objects.
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return z * z + y * y + x * x;
}
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) int SCR_LoadScript(char *name);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *name);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
void GAM_GetLevelSubDir(char *out);                 // 0x10139370
void GAM_101c0500(int h);                           // 0x101c0500
extern HANDLE g_1077774c;

struct s_GAM_ref124 { int _00[0x18]; int m_60; };
class c_GAM_plScr {
public:
    int Init(char *name, int id);                   // 0x101aa4b0
    int m_0;
    char *m_4;
    s_GAM_ref124 *m_8;
    int m_c;
    int m_10;
    int _14[0x24];
};

// FUNCTION: GAME 0x101aa4b0
int c_GAM_plScr::Init(char *name, int id)
{
    memset(this, 0, sizeof *this);
    m_4 = (char *)HeapAlloc(g_1077774c, 0, strlen(name) + 1);
    strcpy(m_4, name);
    m_8 = (s_GAM_ref124 *)id;
    if (m_8)
        m_8->m_60++;
    char buf[256];
    GAM_GetLevelSubDir(buf);
    strcat(buf, "\\scripts\\");
    strcat(buf, name);
    COM_TXT_CutFilenameExtension(buf);
    char src[256];
    strcpy(src, buf);
    strcat(src, ".c");
    strcat(buf, ".scr");
    COM_INFW_SetText("Compiling script: %s", src);
    m_c = SCR_LoadScript(buf);
    if (!m_c)
        return 0;
    sprintf(buf, "PL: %s", m_4);
    SCR_MakeException(0, 0xffff, m_c, (unsigned int)buf);
    GAM_101c0500(m_c);
    COM_INFW_SetText("Init players");
    m_10 = 0;
    return 1;
}

struct s_SC_sph { c_Vector3 m_pos; float m_r; };
struct s_GAM_10c124 { int _00[0xbc8]; float m_2f20; };
class c_GAM_aiS { public: void BurstTick(); };      // 0x101927f0
class c_GAM_player {
public:
    void EXPL_DoDamage(s_SC_sph *e, float dmg, int by, int how, c_Vector3 *dir, float maxV, float maxH); // 0x101b09e0
    int m_0;
    int _04[0x31];
    unsigned int m_c8, m_cc;
    c_Vector3 m_d0;
    int _dc[0xc];
    s_GAM_10c124 *m_10c;
    int _110[0x15a];
    c_GAM_aiS *m_678;
};
extern c_GAM_player *g_1080c774[];
extern unsigned int g_1080c770;

void GAM_101b0820(s_SC_sph *s, float pw, int own, int type, c_Vector3 *dir, int b, int c); // 0x101b0820

// FUNCTION: GAME 0x101b0820
void GAM_101b0820(s_SC_sph *s, float pw, int own, int type, c_Vector3 *dir, int b, int c)
{
    float r2 = s->m_r * s->m_r;
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_player *p = g_1080c774[i];
        if (!(~p->m_c8 & 0x2000))
            continue;
        if (p->m_0 != 1)
            continue;
        if (p->m_10c->m_2f20 > 0.0f)
            continue;
        float d = V_DistSq(p->m_d0, s->m_pos);
        if (d < r2) {
            s_SC_sph s1 = *s;
            s1.m_pos.z += 0.05f;
            float half = pw * 0.5f;
            p->EXPL_DoDamage(&s1, half, own, type, dir, *(float *)&b, *(float *)&c);
            s1 = *s;
            s1.m_pos.z += 0.3f;
            g_1080c774[i]->EXPL_DoDamage(&s1, half, own, type, dir, *(float *)&b, *(float *)&c);
        }
        c_GAM_aiS *ai = g_1080c774[i]->m_678;
        if (ai && d < 1600.0f)
            ai->BurstTick();
    }
}

class c_PHS_do;
struct s_GAM_cam124 { c_Vector3 m_pos; int _0c[6]; c_Vector3 m_24; };
class c_GAM_drv124 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_cam124 *GetCam();     // +0x70
};
extern c_GAM_drv124 *g_1077748c;
struct s_GAM_obj124 {
    int _00[0x16];
    unsigned char m_58;
    char _59[0xf];
    unsigned int m_68;
    s_GAM_obj124 **m_6c;
    int _70[7];
    c_PHS_do *m_8c;
};
struct s_PHS_colliding_info {
    int m_0;
    int m_4;
    c_PHS_do *m_do;
    c_Vector3 *m_from;
    c_Vector3 *m_dir;
    float m_14;
    float m_t;
    void *m_mat;
    c_Vector3 m_normal;
    int m_item;
};
__declspec(dllimport) void PHS_Object_GetBSphere(c_PHS_do *o, s_SC_sph *s);
__declspec(dllimport) int PHS_Object_GetCollision(s_PHS_colliding_info *i);
struct s_GAM_ray {
    int m_flags;
    c_Vector3 *m_from;
    c_Vector3 *m_dir;
    void *m_skip;
    int m_piercing;
    void *m_missile;
    int m_mode;
    int m_max;
    void *m_hits;
    int m_num;
};
int GAM_RayTest(s_GAM_ray *r);                      // 0x101ccbb0

int SC_101bed30(int a, int b, float *out);          // 0x101bed30

// STUB: GAME 0x101bed30 frame slots
int SC_101bed30(int a, int b, float *out)
{
    s_GAM_obj124 *o = (s_GAM_obj124 *)a;
    float len = *(float *)&b;
    if (o->m_8c) {
        s_PHS_colliding_info ci;
        ci.m_do = o->m_8c;
        ci.m_from = (c_Vector3 *)g_1077748c->GetCam();
        c_Vector3 v = ((s_GAM_cam124 *)ci.m_from)->m_24;
        float l = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        if (l > 0.0f) {
            l = 1.0f / l;
            v.x *= l;
            v.y *= l;
            v.z *= l;
        }
        v.x *= len;
        v.y *= len;
        v.z *= len;
        ci.m_dir = &v;
        ci.m_0 = 1;
        ci.m_4 = 0;
        ci.m_14 = 0.0f;
        s_SC_sph sph;
        PHS_Object_GetBSphere(ci.m_do, &sph);
        if (V_DistSq(*ci.m_from, sph.m_pos) < len * len) {
            ci.m_item = -1;
            if (PHS_Object_GetCollision(&ci)) {
                v.x *= ci.m_t;
                v.y *= ci.m_t;
                v.z *= ci.m_t;
                s_GAM_ray ray;
                memset(&ray, 0, sizeof ray);
                char hits[0x200];
                ray.m_flags = 0xd;
                ray.m_from = ci.m_from;
                ray.m_dir = &v;
                ray.m_max = 0x10;
                ray.m_hits = hits;
                if (!GAM_RayTest(&ray)) {
                    if (*out > ci.m_t)
                        *out = ci.m_t;
                }
            }
        }
    }
    for (unsigned int i = 0; i < o->m_68; i++) {
        s_GAM_obj124 *c = o->m_6c[i];
        if (!(c->m_58 & 8))
            SC_101bed30((int)c, b, out);
    }
    return (int)o->m_68;   // the callers do not use it
}

// Swarm worker 86: AI shooting from a mounted weapon.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

struct c_Vector3 {
    float x, y, z;
};
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }
struct s_GAM_86mat { float m[4][4]; };
struct s_GAM_hvec { float x, y, z, w; };
struct s_ED_mat { float m[4][4]; };
c_Vector3 GAM_Dehomogenize(const s_GAM_hvec *h);    // 0x100499d0
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0

class c_ske_skelet;
class c_PHS_do;
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *v);
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *p, c_Vector3 *d, int a, c_PHS_do *o, int b);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);
__declspec(dllimport) void COM_message(char *fmt, ...);

class c_GAM_wnode {
public:
    void GetWorld(s_GAM_86mat *m);                  // 0x10032ee0
    int _00[3];
    s_GAM_hvec m_c;
};
struct s_GAM_86node {
    int _00;
    c_GAM_wnode *m_4;
};
class c_GAM_mwp {
public:
    int SetAtTarget(c_Vector3 *target, float step, c_Vector3 *ang); // 0x101cf810
    int _00[0x12];
    s_GAM_86node *m_48;                             // +0x48
    int _4c[9];
    float m_70;                                     // +0x70
    float m_74;                                     // +0x74
};
struct s_GAM_86hp {
    int _00[2];
    float m_8;
};
struct s_GAM_86iske {
    c_ske_skelet *m_0;
};
class c_GAM_player {
public:
    c_Vector3 GetViewOffset(float ph, int flags);   // 0x1018be50

    int m_0;
    int _04;
    int m_8;                                        // side
    int m_c;
    int _10;
    int m_14;                                       // +0x14
    int _18[7];
    c_Vector3 m_34;                                 // +0x34
    int _40[0x22];
    unsigned int m_c8;                              // +0xc8
    unsigned char m_cc;                             // +0xcc
    c_Vector3 m_d0;                                 // +0xd0
    c_Vector3 m_dc;                                 // +0xdc
    int _e8[(0x2d0 - 0xe8) / 4];
    s_GAM_86hp *m_2d0;                              // +0x2d0
    int _2d4[0x15];
    float m_328;                                    // +0x328
    int _32c[0x13];
    s_GAM_86iske *m_378;                            // +0x378
};
class c_GAM_seen {
public:
    void Add(c_Vector3 *pos, c_GAM_player *who, float a, float b, int c, int d, int e); // 0x10192980
};
class c_GAM_ai7 {
public:
    int ShootMounted(c_GAM_mwp *wpn, float step);
    void SetSpread(float amp, float dist, int none); // 0x10196800

    c_GAM_player *m_0;
    int _04[(0x2cc - 4) / 4];
    c_Vector3 m_2cc;                                // +0x2cc
    int _2d8[(0x318 - 0x2d8) / 4];
    int m_318[4];                                   // +0x318 (c_GAM_seen)
    int m_328;                                      // +0x328
    int _32c[(0xb44 - 0x32c) / 4];
    float m_b44;                                    // +0xb44
    float m_b48;                                    // +0xb48
    float m_b4c;                                    // +0xb4c
    int _b50[2];
    float m_b58;                                    // +0xb58
    int _b5c[(0xbd0 - 0xb5c) / 4];
    float m_bd0;                                    // +0xbd0
};
struct s_GAM_86cam {
    int _00[5];
    float m_14;
};
class c_GAM_86drv {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual s_GAM_86cam *V28();                     // +0x70
};
struct s_GAM_ent920 {
    char _00[0x74c];
    int m_74c;
};
class c_GAM_teamTab {
public:
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
    int _00[1];
};
extern c_GAM_86drv *g_1077748c;
extern c_GAM_player *g_1080d458;
extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];
extern float g_106adef0[10][10];

static __forceinline int GAM_Stance86(float ph)
{
    if (*(int *)&ph == 0x40000000)
        return 2;
    if (ph >= 1.0f)
        return 1;
    return 0;
}
static __forceinline c_Vector3 GAM_Rot86(const c_Vector3 &v, const s_GAM_86mat &m)
{
    float w = 1.0f / (m.m[0][3] * v.x + m.m[1][3] * v.y + m.m[2][3] * v.z + m.m[3][3]);
    c_Vector3 r;
    r.x = (m.m[0][0] * v.x + m.m[1][0] * v.y + m.m[2][0] * v.z + m.m[3][0]) * w;
    r.y = (m.m[0][1] * v.x + m.m[1][1] * v.y + m.m[2][1] * v.z + m.m[3][1]) * w;
    r.z = (m.m[0][2] * v.x + m.m[1][2] * v.y + m.m[2][2] * v.z + m.m[3][2]) * w;
    return r;
}

// STUB: GAME 0x101a0270 frame and x87 order differ; logic reread block by block (emutest WEAK)
int c_GAM_ai7::ShootMounted(c_GAM_mwp *wpn, float step)
{
    if (!m_328 && m_0->m_8)
        return 0;
    if (g_1080d458 && g_1080d458->m_8 == m_0->m_8 && g_1080d458->m_c == m_0->m_c
        && ((c_GAM_teamTab *)g_106adef0)->Func_100c5e00()->m_74c)
        return 0;
    float range = (m_b44 > g_1077748c->V28()->m_14) ? g_1077748c->V28()->m_14 : m_b44;
    c_GAM_player *me = m_0;
    c_Vector3 pos = me->m_d0;
    float r2 = range * range;
    float a = (wpn->m_74 + wpn->m_70) * 0.5f;
    float center = COM_hlp_SetZero2Pi(a);
    float half = (float)fabs(COM_hlp_GetAnglesDiff(COM_hlp_SetZero2Pi(a), COM_hlp_SetZero2Pi(wpn->m_70)));
    s_GAM_86mat m;
    memset(&m, 0, sizeof(m));
    m.m[3][3] = 1.0f;
    m.m[2][2] = 1.0f;
    float cs = (float)cos(a);
    float sn = (float)sin(a);
    m.m[0][0] = cs;
    m.m[1][1] = cs;
    m.m[1][0] = sn;
    m.m[0][1] = -sn;
    c_Vector3 fwd;
    fwd.x = 0.0f;
    fwd.y = 1.0f;
    fwd.z = 0.0f;
    c_GAM_wnode *node = wpn->m_48->m_4;
    s_GAM_86mat world;
    node->GetWorld(&world);
    c_Vector3 src = GAM_Dehomogenize(&node->m_c);
    c_Vector3 dir = GAM_Rot86(fwd, m);
    node = wpn->m_48->m_4;
    node->GetWorld(&m);
    c_Vector3 end = ED_TransformPoint(&dir, (s_ED_mat *)&node->m_c);
    float heading = COM_hlp_SetZero2Pi((float)atan2(end.x - src.x, end.y - src.y));
    unsigned int count = 0;
    c_GAM_player *who[64];
    float dists[64];
    float angs[64];
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_player *p = g_1080c774[i];
        if (p->m_0 == 1 && p->m_2d0->m_8 > 0.0f && (~p->m_c8 & 0x2000) && !(p->m_cc & 1)) {
            c_Vector3 d = p->m_d0;
            d.x -= pos.x;
            d.y -= pos.y;
            d.z -= pos.z;
            float dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist < r2 && g_106adef0[p->m_8][me->m_8] < 0.0f) {
                dist = (float)sqrt(dist);
                float k;
                if (p->m_c8 & 0x200) {
                    k = 1.0f;
                } else {
                    k = ((m_b4c - m_b48) * (dist / m_b44) + m_b48) * m_bd0;
                    switch (GAM_Stance86(p->m_328)) {
                    case 1:
                        k *= 0.7f;
                        break;
                    case 2:
                        k *= 0.4f;
                        break;
                    }
                    c_Vector3 vel = p->m_dc;
                    c_Vector3 vel2 = p->m_dc;
                    float speed = (float)sqrt(vel.x * vel2.x + vel.y * vel2.y + vel.z * vel2.z) * 0.5f;
                    if (speed > 1.0f)
                        k *= speed;
                }
                if ((GAM_Rnd1() + 1.0f) * 0.5f < k) {
                    c_Vector3 to = p->m_d0;
                    to.x -= pos.x;
                    to.y -= pos.y;
                    to.z -= pos.z;
                    float diff = COM_hlp_GetAnglesDiff(heading, COM_hlp_SetZero2Pi((float)atan2(to.x, to.y)));
                    if ((float)fabs(diff) < half) {
                        who[count] = p;
                        dists[count] = dist;
                        count++;
                        angs[count - 1] = diff + center;
                    }
                }
            }
        }
    }
    if (!count)
        return 0;
    for (unsigned int n = count; n; n--) {
        for (unsigned int j = 1; j < count; j++) {
            if (dists[j - 1] > dists[j]) {
                c_GAM_player *tw = who[j];
                who[j] = who[j - 1];
                who[j - 1] = tw;
                float td = dists[j];
                dists[j] = dists[j - 1];
                dists[j - 1] = td;
                float ta = angs[j];
                angs[j] = angs[j - 1];
                angs[j - 1] = ta;
            }
        }
    }
    c_Vector3 eye;
    if (m_0->m_14) {
        eye = m_0->m_34;
    } else {
        pos = m_0->m_d0;
        c_Vector3 v = m_0->GetViewOffset(m_0->m_328, 1);
        pos.x += v.x;
        pos.y += v.y;
        pos.z += v.z;
        eye = pos;
    }
    for (unsigned int t = 0; t < count; t++) {
        c_GAM_player *p = who[t];
        c_Vector3 head;
        if (!SKE_GetBoneEndLoc(p->m_378->m_0, 0xb, &head))
            COM_message("c_GAM_player::GetWorldNeckPos() failed");
        c_Vector3 ray;
        ray.x = head.x - eye.x;
        ray.y = head.y - eye.y;
        ray.z = head.z - eye.z;
        c_Vector3 tgt = head;
        if (COL_GetLineCollision(&eye, &ray, 1, 0, 0))
            continue;
        ((c_GAM_seen *)m_318)->Add(&tgt, p, -1.0f, 2.0f, 0, 0, 1);
        if (rand() % 10 == 4 || (float)sqrt(m_2cc.x * m_2cc.x + m_2cc.y * m_2cc.y + m_2cc.z * m_2cc.z) < 0.1f) {
            c_Vector3 me2 = m_0->m_d0;
            c_Vector3 dd;
            dd.x = tgt.x - me2.x;
            dd.y = tgt.y - me2.y;
            dd.z = tgt.z - me2.z;
            SetSpread(m_b58, (float)sqrt(dd.x * dd.x + dd.y * dd.y + dd.z * dd.z), 0);
        }
        c_Vector3 sp = m_2cc;
        tgt.x = sp.x + tgt.x;
        tgt.y = tgt.y + sp.y;
        tgt.z = sp.z + tgt.z - 0.2f;
        if (wpn->SetAtTarget(&tgt, step, 0))
            return 1;
    }
    return 0;
}

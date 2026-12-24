// Swarm 69, part 15: effects and sound of a shot that came from the network.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
__declspec(dllimport) void *COM_SndCtrl_Create(void *pos, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);
__declspec(dllimport) void COM_message(char *fmt, ...);
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

struct s_GAM_anim;
class c_GAM_player {
public:
    int Get_328State();                             // 0x1018c890
    void AddAnim(s_GAM_anim *anim);                 // 0x10172ca0
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int _00[0x43];
    int *m_10c;                     // +0x10c
};
class c_GAM_flash {
public:
    void Start(float t, float ang);                 // 0x101ce370
};

struct s_GAM_n78 {
    s_GAM_n78 *m_parent;
    int _04[0x15];
    unsigned int m_58;
    int _5c[7];
    int m_78;
};
s_GAM_n78 *GAM_FindN78(s_GAM_n78 *p);               // 0x101d07f0
inline s_GAM_n78 *GAM_FindScr(s_GAM_n78 *p)
{
    if (!p->m_78) {
        if (p->m_58 & 8)
            return 0;
        p = GAM_FindN78(p->m_parent);
    }
    return p;
}
struct s_SCR_nodMsg {
    int m_0;
    s_GAM_n78 *m_4;
    int _08[6];
};

struct s_GAM_shotE {
    int _00;
    int m_4;                        // missile
    int _08;
    int m_c;                        // sound
    int _10;
    float m_14;
    int _18[0x23];
};
struct s_GAM_batch {
    int _00[0x2d];
    unsigned int m_b4;
    s_GAM_shotE *m_b8;
    int _bc[2];
};
struct s_GAM_extra {
    int _00[0x31];
    unsigned int m_c4;
    s_GAM_shotE *m_c8;
};
struct s_WEAP_def {
    int _00[0x44];
    unsigned int m_110;             // +0x110
    s_GAM_batch *m_114;             // +0x114
    int _118[0x39];
    s_GAM_anim *m_1fc[0x10];        // +0x1fc
    int _23c;
    float m_240;                    // +0x240
    int _244[6];
    s_GAM_extra *m_25c;             // +0x25c
};
struct s_GAM_mwp {
    int _00[0x12];
    s_GAM_n78 *m_48;                // +0x48
    int _4c[0xf];
    float m_88, m_8c, m_90;
    int _94;
    float m_98;
};

#pragma pack(push, 1)
struct s_GAM_netShot {
    char m_msg;
    int m_missile;                  // +1
    int _05;
    c_Vector3 m_from;               // +0x09
    c_Vector3 m_dir;                // +0x15
    int m_who;                      // +0x21
};
#pragma pack(pop)

class c_weap {
public:
    s_WEAP_def *NetShot(s_GAM_netShot *m);          // 0x101c9ef0
    s_WEAP_def *m_def;
    c_GAM_player *m_4;
    s_GAM_mwp *m_8;
    int _0c[0x16];
    c_GAM_flash m_64;
};

// STUB: GAME 0x101c9ef0 unused jitter vector is optimised away here, frame differs; logic complete
s_WEAP_def *c_weap::NetShot(s_GAM_netShot *m)
{
    int done = 0;
    int snd = 0;
    unsigned int i, j;
    if (m) {
        for (i = 0; i < m_def->m_110; i++) {
            for (j = 0; j < m_def->m_114[i].m_b4; j++) {
                s_GAM_shotE *e = &m_def->m_114[i].m_b8[j];
                if (e->m_4 != m->m_missile)
                    continue;
                if (!done) {
                    s_GAM_mwp *p = m_8;
                    if (!p) {
                        m_64.Start(e->m_14, m_def->m_240);
                    } else {
                        p->m_8c = p->m_88 = e->m_14;
                        if (p->m_98 == 0.0f)
                            p->m_90 = GAM_Rnd1() * 3.14159274f;
                        else if (p->m_98 > 3.14159274f)
                            p->m_90 = 0.0f;
                        else
                            p->m_90 = (float)(rand() % 100) * p->m_98;
                        float ra = GAM_Rnd1();
                        float rb = GAM_Rnd1();
                        float rc = GAM_Rnd1();
                        s_GAM_n78 *n = m_8->m_48;
                        c_Vector3 jit;
                        jit.z = rc * 0.01f;
                        jit.y = rb * 0.01f;
                        jit.x = ra * 0.01f;
                        n = GAM_FindScr(n);
                        if (n) {
                            s_SCR_nodMsg msg;
                            memset(&msg, 0, sizeof(msg));
                            msg.m_0 = 8;
                            msg.m_4 = n;
                            COM_EXCP_SetProc(0, 0x63e804);
                            COM_EXCP_SetProc(7, 0x63e804);
                            void *r = SCR_ExecScript(n->m_78, &msg);
                            COM_EXCP_SetProc(0, 0x63e805);
                            COM_EXCP_SetProc(7, 0x63e805);
                            if (!r)
                                COM_message("c_GAM_mwp::MakeShotScript error\n\n%s", SCR_GetExecError(n->m_78));
                        }
                    }
                    done = 1;
                }
                if (!snd) {
                    if (!m_def->m_114[i].m_b8[j].m_c)
                        continue;
                    snd = 1;
                    SNDS_PlaySound(0, m_def->m_114[i].m_b8[j].m_c, COM_SndCtrl_Create(&m->m_from, 1, 0), 1,
                                   m->m_who, 0x80000d00, 0, 0);
                }
                if (done)
                    return (s_WEAP_def *)1;
            }
        }
        if (m_def->m_25c) {
            for (j = 0; j < m_def->m_25c->m_c4; j++) {
                if (m_def->m_25c->m_c8[j].m_4 != m->m_missile)
                    continue;
                if (!done) {
                    if (m->m_missile == 0x19) {
                        int a;
                        switch (m_4->Get_328State()) {
                        case 0:
                            a = 8;
                            goto anim;
                        case 1:
                            a = 9;
                        anim:
                            if (m_def->m_1fc[a])
                                m_4->AddAnim(m_def->m_1fc[a]);
                            break;
                        }
                    }
                    done = 1;
                }
                if (!snd) {
                    if (!m_def->m_25c->m_c8[j].m_c)
                        continue;
                    snd = 1;
                    SNDS_PlaySound(0, m_def->m_25c->m_c8[j].m_c, COM_SndCtrl_Create(&m->m_from, 1, 0), 1,
                                   m->m_who, 0x80000d00, 0, 0);
                }
                if (done)
                    return (s_WEAP_def *)1;
            }
        }
        return (s_WEAP_def *)done;
    }
    for (i = 0; i < m_def->m_110; i++) {
        for (j = 0; j < m_def->m_114[i].m_b4; j++) {
            if (!done) {
                m_64.Start(m_def->m_114[i].m_b8[j].m_14, m_def->m_240);
                done = 1;
            }
            if (!snd) {
                if (!m_def->m_114[i].m_b8[j].m_c)
                    continue;
                snd = 1;
                SNDS_PlaySound(0, m_def->m_114[i].m_b8[j].m_c, COM_SndCtrl_Create(m_4->GetPos(), 1, 0), 1,
                               *m_4->m_10c, 0x80000d00, 0, 0);
            }
            if (done)
                goto out;
        }
    }
out:
    return 0;
}

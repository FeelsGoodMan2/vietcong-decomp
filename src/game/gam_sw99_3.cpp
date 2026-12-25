// Swarm worker 99: sound and particle events of a player animation.
#include <windows.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct c_ske_skelet;
struct s_EFF;
struct s_COM_sarea { int m_0; };
struct s_COM_ColMat_CharEvent { unsigned long m_0, m_4; float m_8; };
class c_ISKE { public: c_ske_skelet *m_0; };

__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long id, c_Vector3 *v);
__declspec(dllimport) void *COM_SndCtrl_Create(void *p, unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *c, unsigned long d, unsigned long e, unsigned long f, unsigned long g, unsigned long h);
__declspec(dllimport) s_EFF *PTC_Create_Static(unsigned long id, c_Vector3 *v, float a, float b);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long id);
__declspec(dllimport) s_COM_ColMat_CharEvent *COM_ColMat_GetCharEvent(unsigned long a, unsigned long b, c_Vector3 *c, c_Vector3 *d, int e);

class c_GAM_cam {
public:
    unsigned int Get04();                           // 0x10102d30
};
class c_GAM_player {
public:
    int _00[0xb2];
    unsigned long m_2c8;                            // +0x2c8
    int _2cc[0x2b];
    c_ISKE *m_378;                                  // +0x378
    int _37c[0xbc];
    unsigned long m_66c;                            // +0x66c
};
void GAM_AiNoise(c_GAM_player *p, c_Vector3 *pos, float r); // 0x1018f5d0

extern c_GAM_player *g_1080d458;
extern c_GAM_cam g_10778120;

struct s_GAM_animEv {
    int _00[4];
    float m_10;                                     // time
    unsigned long m_14;                             // bone
    unsigned long m_18;                             // particle
    unsigned long m_1c;                             // sound
    unsigned long m_20;                             // ground event
    int _24;
};

class c_GAM_animSnd {
public:
    void Play(c_GAM_player *p, float a, float b, float len, int once); // 0x10177250
    unsigned int m_0;
    s_GAM_animEv *m_4;
};

// STUB: GAME 0x10177250 register allocation
void c_GAM_animSnd::Play(c_GAM_player *p, float a, float b, float len, int once)
{
    float a2, b2;
    if (b >= len && !once) {
        once = 1;
        a2 = a - len;
        b2 = b - len;
    } else
        once = 0;
    for (unsigned int i = 0; i < m_0; i++) {
        s_GAM_animEv *e = &m_4[i];
        float t = e->m_10;
        if ((t > a && t <= b) || (once && t > a2 && t <= b2)) {
            c_Vector3 pos;
            SKE_GetBoneEndLoc(p->m_378->m_0, e->m_14, &pos);
            if (e->m_1c) {
                void *c = COM_SndCtrl_Create(&pos, 1, 0);
                SNDS_PlaySound(0, e->m_1c, c, 1, (unsigned long)this, 0x80000500, 0, 0);
            }
            if (e->m_18)
                PTC_Create_Static(e->m_18, &pos, 1.0f, 1.0f);
            if (e->m_20) {
                pos.z += 0.2f;
                c_Vector3 d;
                d.x = 0;
                d.y = 0;
                d.z = -0.7f;
                s_COM_ColMat_CharEvent *ev = COM_ColMat_GetCharEvent(p->m_2c8, e->m_20, &pos, &d, COM_SAREA_Get(p->m_66c)->m_0 & 1);
                if (ev) {
                    pos.x += d.x;
                    pos.y += d.y;
                    pos.z += d.z;
                    if (ev->m_0) {
                        void *c = COM_SndCtrl_Create(&pos, 1, 0);
                        SNDS_PlaySound(0, ev->m_0, c, 1, (unsigned long)this, 0x80000500, 0, 0);
                        float r = ev->m_8;
                        if (r > 0.0f)
                            GAM_AiNoise(p, &pos, r);
                    }
                    if (ev->m_4) {
                        if (p != g_1080d458 || g_10778120.Get04() != 3)
                            PTC_Create_Static(ev->m_4, &pos, 1.0f, 1.0f);
                    }
                }
            }
        }
    }
}

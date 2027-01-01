// logs.dll: the light of the burning fires placed on a burning point near the camera.
#include <windows.h>
#include <stdlib.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    float LengthSq() const { return x * x + y * y + z * z; }
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_BurnPos {              // 0x18 bytes
    c_Vector3 m_pos;            // +0x00
    float m_life;               // +0x0c
    int _10;
    int m_type;                 // +0x14
};

struct s_BurnLight {            // 0x18 bytes
    c_Vector3 m_pos;            // +0x00
    float m_life;               // +0x0c
    float m_age;                // +0x10
    float m_int;                // +0x14
};

class c_COM_BURN_obj {
public:
    void GetBurnPos(s_sphere *s, s_BurnPos *out, ulong *n, ulong max); // 0x10022230
};

class c_RenDev {
public:
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f) V4(g)
    virtual c_Vector3 *GetCamPos(); // +0x70
};

extern c_RenDev *g_1036f8a0;
extern struct s_BurnLights g_10245f68;
#define g_10245fd8 ((c_COM_BURN_obj **)((char *)&g_10245f68 + 0x70))
extern struct s_BurnLights g_10249fe0;
#define g_1024a018 (*(unsigned int *)((char *)&g_10249fe0 + 0x38))

void *COM_SndCtrl_Create(void *p, ulong type, ulong x); // 0x10108f70
int SNDS_PlaySound(ulong id, ulong snd, void *a, ulong b, ulong c, ulong d, ulong e, ulong f); // 0x1011b280

struct s_BurnLights {
public:
    float m_radius;             // +0x00
    float m_timer;              // +0x04
    s_BurnLight m_l[4];         // +0x08

    void M_10026200();
};

// STUB: LOGS 0x10026200 register choice and stack layout
void s_BurnLights::M_10026200()
{
    s_BurnPos pts[2000];
    s_sphere s;
    s.m_pos = *g_1036f8a0->GetCamPos();
    s.m_r = m_radius;
    ulong n = 0;
    for (unsigned int i = 0; i < g_1024a018; i++) {
        g_10245fd8[i]->GetBurnPos(&s, pts, &n, 2000);
        if (n == 2000)
            break;
    }
    if (!n)
        return;
    int lit = 0;
    for (int j = 0; j < 4; j++)
        if (m_l[j].m_life > 0.0f)
            lit++;
    int sel;
    if (!lit) {
        sel = rand() % n;
    } else {
        int pick[10];
        int k;
        for (k = 0; k < 10; k++)
            pick[k] = rand() % n;
        float best = 2.0f;
        sel = -1;
        for (k = 0; k < 10; k++) {
            int p = pick[k];
            c_Vector3 pos = pts[p].m_pos;
            float dmin = 3.402823466e+38f;
            for (int l = 0; l < 4; l++) {
                if (m_l[l].m_life > 0.0f) {
                    float d = (pos - m_l[l].m_pos).LengthSq();
                    if (d < dmin)
                        dmin = d;
                }
            }
            if (best < dmin) {
                best = dmin;
                sel = p;
            }
        }
        if (sel == -1)
            return;
    }
    unsigned int f;
    for (f = 0; f < 4; f++)
        if (m_l[f].m_life == 0.0f)
            break;
    if (f >= 4)
        return;
    s_BurnPos *p = &pts[sel];
    s_BurnLight *l = &m_l[f];
    l->m_pos = p->m_pos;
    l->m_life = p->m_life < 10.0f ? p->m_life : 10.0f;
    l->m_age = 0;
    l->m_int = 0.1f;
    SNDS_PlaySound(0, f + p->m_type * 4 + 0x578, COM_SndCtrl_Create(&l->m_pos, 0xf, 0), 0xf, 0, 0x82000a00, 0, 0);
}

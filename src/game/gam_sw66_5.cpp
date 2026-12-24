#include <windows.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

class c_GAM_drv66c {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual c_Vector3 *GetCam();        // +0x70
};
extern c_GAM_drv66c *g_1077748c;

struct s_REN_VideoOpt {
    int _00[8];
    float m_20;
};
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();

struct s_GAM_grassType {
    int m_00;
    float m_04;
    float m_08;
    float m_0c;                 // wind x
    float m_10;                 // wind y
    float m_14;                 // wind spread
    float m_18;
    int _1c;
    unsigned char m_20;         // base life
    unsigned char _21[3];
    int m_24;                   // life range
    float m_28;
    float m_2c;
    int m_30;
};

struct s_GAM_grass {
    int *m_00;
    float m_04, m_08, m_0c;
    float m_10, m_14, m_18;
};

class c_GAM_grassV {
public:
    int Get(s_GAM_grass *g, int i, float *out);     // 0x100d6e80

    unsigned short m_00;
    unsigned char m_02;
    unsigned char m_03;
    unsigned char m_04;
    unsigned char m_05;         // life
    unsigned char m_06;
    unsigned char m_07;
    unsigned short m_08;
};

struct s_GAM_debris {
    c_Vector3 m_pos;                // +0x00
    c_Vector3 m_dir;                // +0x0c
    c_Vector3 m_side;               // +0x18
    float m_time;                   // +0x24
    float m_28;
    float m_life;                   // +0x2c
    float m_ground;                 // +0x30
    float m_vel;                    // +0x34
    float m_slack;                  // +0x38
    float m_y;                      // +0x3c
    int m_40;
    float m_44;
    unsigned char m_48;
    unsigned char m_49;
    unsigned char m_4a;
    unsigned char _4b;
};

extern s_GAM_debris g_106cb1e8[];
extern int g_10718a58;
extern float g_106c77b0;

class c_GAM_cellI {
public:
    void Tick(float dt);                            // 0x100d78b0

    s_GAM_grassType *m_00;
    float m_04, m_08, m_0c;
    float m_10, m_14, m_18;
    unsigned int m_1c;
    c_GAM_grassV *m_20;
};

#define GAM_RND() ((float)rand() * (2.0f / 32767.0f) - 1.0f)

// STUB: GAME 0x100d78b0 frame 8 bytes short (vector temps), logic complete
void c_GAM_cellI::Tick(float dt)
{
    c_Vector3 cam = *g_1077748c->GetCam();
    if (m_1c > 0) {
        float step = dt * 100.0f;
        for (unsigned int i = 0; i < m_1c; i++) {
            float life = (float)(int)m_20[i].m_05 - step;
            if (life <= 0.0f) {
            m_20[i].m_05 = (unsigned char)(rand() % m_00->m_24) + m_00->m_20;
            if (REN_GetVideoOpt()->m_20 != 1.0f) {
                float v = (float)(int)m_20[i].m_05;
                float t = v / REN_GetVideoOpt()->m_20;
                if (t > 255.0f)
                    t = 255.0f;
                m_20[i].m_05 = (unsigned char)t;
            }

            c_Vector3 p;
            m_20[i].Get((s_GAM_grass *)this, rand() % 9 - 1, &p.x);
            p.x += GAM_RND() * 0.02f;
            p.y += GAM_RND() * 0.02f;
            float dx = p.x - cam.x;
            float dy = p.y - cam.y;
            if (!(dx * dx + dy * dy < g_106c77b0))
                continue;

            unsigned char flag;
            if (p.z - cam.z < -m_00->m_04) {
                p.z = cam.z - m_00->m_04;
                flag = 0;
            } else if (m_20[i].m_06) {
                flag = (unsigned char)(rand() % 3) + 1;
            } else
                flag = 0;

            s_GAM_debris d;
            d.m_48 = flag;
            d.m_pos.x = p.x;
            d.m_pos.y = p.y;
            d.m_pos.z = p.z;
            d.m_pos.z = cam.z + m_00->m_04;
            float h = d.m_pos.z - p.z;
            if (!(h > 0.1))
                continue;
            d.m_pos.x += (GAM_RND() * m_00->m_14 + m_00->m_0c) * h;
            d.m_pos.y += (GAM_RND() * m_00->m_14 + m_00->m_10) * h;

            c_Vector3 t = p - d.m_pos;
            d.m_dir = t;
            d.m_ground = (float)sqrt(t.z * t.z + t.y * t.y + t.x * t.x);
            float k = 1.0f / d.m_ground;
            d.m_dir.x = k * t.x;
            d.m_dir.y *= k;
            d.m_dir.z *= k;

            float a = GAM_RND();
            float b = GAM_RND();
            d.m_side.z = 0.0f;
            float len = (float)sqrt(a * a + b * b);
            if (len > 0.0f) {
                float n = 1.0f / len;
                d.m_side.z = 0.0f;
                a *= n;
                b *= n;
            }
            d.m_side.x = a * m_00->m_2c;
            d.m_side.y = b * m_00->m_2c;

            d.m_vel = m_00->m_18;
            d.m_40 = m_00->m_30;
            d.m_y = 0.0f;
            d.m_slack = m_00->m_28;
            d.m_time = 0.0f;
            if (flag) {
                d.m_28 = 0.2f;
                d.m_life = 0.4f;
                d.m_44 = GAM_RND() * 0.3f + 0.9f;
                d.m_49 = (unsigned char)(rand() % 4);
                d.m_4a = m_20[i].m_06;
            } else {
                d.m_28 = 1e-05f;
                d.m_life = 1e-05f;
            }
            if (g_10718a58 != 0x1000)
                g_106cb1e8[g_10718a58++] = d;
            } else
                m_20[i].m_05 = (unsigned char)life;
        }
    }
}

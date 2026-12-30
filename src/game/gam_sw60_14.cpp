// Swarm 60, part 14: a player drops his weapons and ammunition.
#include <windows.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};
struct s_GAM_wdef60 { int m_0; int _04[0x1c]; int m_74; int _78; unsigned char m_7c; };
struct s_GAM_weap60 {
    s_GAM_wdef60 *m_0;
    int _04[10];
    char m_2c;
    char _2d[15];
    char m_3c;
    char _3d;
    char m_3e;
    char _3f[0x85];
    int m_c4;                       // +0xc4
    int _c8[5];
    float m_dc;                     // +0xdc
};
struct s_GAM_drop { int m_id; int m_count; char a, b, c; };
struct s_GAM_mpPl;
struct s_GAM_ammoInf { int m_ammo; unsigned int m_mag; int m_kind; int _0c[8]; };
extern s_GAM_ammoInf g_106bf1c4[];
extern int g_10777d28;
int GAM_100cd610(int a, int b);                     // 0x100cd610
void GAM_SendHit(s_GAM_mpPl *p, int a, void *data, int len, c_Vector3 *pos, int e, c_Vector3 *v1, c_Vector3 *v2,
                 c_Vector3 *v3, int f, int loc, int fl); // 0x10161300

inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

class c_GAM_ply60 {
public:
    void DropAll();
    int _00[0x34];
    c_Vector3 m_d0;                 // +0xd0
    int _dc[0xc];
    int *m_10c;                     // +0x10c
    int _110[0xba];
    s_GAM_weap60 *m_3f8[20];        // +0x3f8
    s_GAM_weap60 *m_448;            // +0x448
    int _44c[2];
    short m_454[0x12c];             // +0x454
    int m_6ac;                      // +0x6ac
    int _6b0[0x72];
    int m_878;                      // +0x878
    s_GAM_drop m_87c[40];           // +0x87c
    void AddDrop(int id, int count, char a, char b, char c)
    {
        m_87c[m_878].m_id = id;
        m_87c[m_878].m_count = count;
        m_87c[m_878].a = a;
        m_87c[m_878].b = b;
        m_87c[m_878].c = c;
        m_878++;
    }
    c_Vector3 DropPos()
    {
        c_Vector3 p = m_d0;
        p.z += 0.5f;
        p.x += GAM_Rnd1() * 0.2f;
        p.y += GAM_Rnd1() * 0.2f;
        return p;
    }
};

// FUNCTION: GAME 0x10188440
void c_GAM_ply60::DropAll()
{
    m_878 = 0;
    for (int i = 0; i < 20; i++) {
        s_GAM_weap60 *w = m_3f8[i];
        if (!w || w->m_dc > 0.0f)
            continue;
        if (g_10777d28 && (w->m_0->m_7c & 8))
            continue;
        int id = GAM_100cd610(w->m_0->m_0, 0);
        if (id) {
            if (m_3f8[i] == m_448 || g_106bf1c4[id].m_kind == 1) {
                c_Vector3 pos = m_d0;
                pos.z += 0.5f;
                pos.x += GAM_Rnd1() * 0.2f;
                pos.y += GAM_Rnd1() * 0.2f;
                int kind = m_3f8[i]->m_0->m_74;
                if (kind != 5 && kind != 0xb) {
                    char b[3];
                    b[0] = m_3f8[i]->m_3c;
                    b[1] = m_3f8[i]->m_3e;
                    b[2] = m_3f8[i]->m_2c;
                    GAM_SendHit((s_GAM_mpPl *)m_10c, id, b, 3, &pos, m_6ac, 0, 0, 0, 0, 0, 2);
                    if (g_10777d28 == 1) {
                        id = GAM_100cd610(m_3f8[i]->m_0->m_0, 1);
                        if (id) {
                            unsigned int n = m_454[g_106bf1c4[id].m_ammo] / g_106bf1c4[id].m_mag;
                            if (n > 0) {
                                if (n > 3)
                                    n = (n - 3) / 2 + 3;
                                for (; n > 0; n--) {
                                    pos = m_d0;
                                    pos.z += 0.5f;
                                    pos.x += GAM_Rnd1() * 0.2f;
                                    pos.y += GAM_Rnd1() * 0.2f;
                                    b[2] = 0;
                                    b[1] = 0;
                                    b[0] = 0;
                                    c_Vector3 rot;
                                    float r = (float)rand();
                                    r = r * 6.103701889514923e-05f;
                                    float yaw = r - 1.0f;
                                    rot.x = yaw * 3.14159274f;
                                    rot.z = 1.57079637f;
                                    rot.y = 0.0f;
                                    GAM_SendHit((s_GAM_mpPl *)m_10c, id, b, 3, &pos, -1, 0, 0, &rot, 1, 0, 0);
                                }
                            }
                            m_454[g_106bf1c4[id].m_ammo] = 0;
                        }
                    }
                } else {
                    int d[2];
                    d[0] = m_3f8[i]->m_c4;
                    d[1] = *m_10c;
                    GAM_SendHit((s_GAM_mpPl *)m_10c, id, d, 8, &pos, m_6ac, 0, 0, 0, 0, 0, 0);
                }
            } else if (!g_106bf1c4[id].m_kind) {
                m_87c[m_878].m_id = id;
                m_87c[m_878].m_count = 1;
                m_87c[m_878].a = m_3f8[i]->m_3c;
                m_87c[m_878].b = m_3f8[i]->m_3e;
                m_87c[m_878].c = m_3f8[i]->m_2c;
                m_878++;
            }
        }
        id = GAM_100cd610(m_3f8[i]->m_0->m_0, 1);
        if (id) {
            unsigned int n = m_454[g_106bf1c4[id].m_ammo] / g_106bf1c4[id].m_mag;
            if (n > 0) {
                if (n > 3)
                    n = (n - 3) / 2 + 3;
                AddDrop(id, n, 0, 0, 0);
            }
        }
    }
}

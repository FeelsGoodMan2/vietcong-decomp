// Part A (large): rain streaks, splashes, and water ripples renderer (0x100d62c0).
#include <windows.h>
#include <math.h>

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

inline c_Vector3 V_Add(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline c_Vector3 V_Scale(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = s * a.x;
    r.y = s * a.y;
    r.z = s * a.z;
    return r;
}

inline c_Vector3 V_AddR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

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
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48();
    virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int type, int tex, int a, int b, int c); // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual void V59(); virtual void V60(); virtual void V61(); virtual void V62();
    virtual void V63(); virtual void V64(); virtual void V65(); virtual void V66();
    virtual void V67(); virtual void V68();
    virtual void Set114(int v);     // +0x114
    virtual void Set118(int v);     // +0x118
    virtual void Set11c(int v);     // +0x11c
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void Set130(int v);     // +0x130
    virtual void V77();
    virtual void Set138(int v);     // +0x138
};

struct s_GAM_debris {
    c_Vector3 m_pos;                // +0x00
    c_Vector3 m_dir;                // +0x0c
    c_Vector3 m_side;               // +0x18
    float m_time;                   // +0x24
    float m_28;                     // +0x28
    float m_life;                   // +0x2c
    float m_ground;                 // +0x30
    float m_vel;                    // +0x34
    float m_slack;                  // +0x38
    float m_y;                      // +0x3c
    int m_40;                       // +0x40
    float m_44;                     // +0x44
    unsigned char m_48;             // +0x48
    unsigned char m_49;             // +0x49
    unsigned char m_4a;             // +0x4a
    unsigned char _4b;
};

struct s_GAM_splashTri {
    float x0, y0;
    float x1, y1;
    float x2, y2;
};

struct c_GAM_cells8 {
    int m_0;
};

struct s_GAM_vtx {
    c_Vector3 m_pos;
    int m_col;
    float m_u;
    float m_v;
};

extern c_GAM_drv7 *g_1077748c;
extern c_GAM_cells8 g_106c7768;
extern int g_10718a58;
extern s_GAM_debris g_106cb1e8[0x1000];
extern s_GAM_splashTri g_10204c58[4];

static inline void GAM_RainFlush(s_GAM_vtx *v, unsigned int n)
{
    g_1077748c->Set130(0);
    g_1077748c->Set11c(1);
    g_1077748c->Set114(1);
    g_1077748c->Set138(3);
    g_1077748c->Set118(1);
    g_1077748c->Draw(v, n / 3, 0x142, 4, g_106c7768.m_0, 6, 1, 1);
    g_1077748c->Set11c(3);
}

// STUB: GAME 0x100d62c0 stack frame/register allocation and splash temp layout differ, logic complete
void GAM_100d62c0()
{
    s_GAM_vtx v[1000];
    s_GAM_vtx *cur = v;
    unsigned int n = 0;
    c_Vector3 cam = *g_1077748c->GetCam();

    int i;
    for (i = 0; i < g_10718a58; i++) {
        s_GAM_debris *d = &g_106cb1e8[i];
        if (d->m_slack + d->m_ground > d->m_y) {
            int col = d->m_40;
            c_Vector3 p0, p1;
            float v_tex;
            if (d->m_y < d->m_ground) {
                p0 = V_AddR(V_Scale(d->m_dir, d->m_y), d->m_pos);
                p1 = V_AddR(V_Scale(d->m_dir, d->m_y - d->m_slack), d->m_pos);
                v_tex = 1.0f;
            } else {
                p0 = V_AddR(V_Scale(d->m_dir, d->m_ground), d->m_pos);
                p1 = V_AddR(V_Scale(d->m_dir, d->m_y - d->m_slack), d->m_pos);
                v_tex = 1.0f - (d->m_y - d->m_ground) / d->m_slack;
            }
            if ((float)fabs(p0.x - cam.x) > 0.5f || (float)fabs(p0.y - cam.y) > 0.5f) {
                float vv = v_tex * 0.25f;
                cur[0].m_pos = V_Sub(p0, d->m_side);
                cur[0].m_col = col;
                cur[0].m_u = 0.0f;
                cur[0].m_v = vv;

                cur[1].m_pos = V_Add(d->m_side, p0);
                cur[1].m_col = col;
                cur[1].m_u = 0.25f;
                cur[1].m_v = vv;

                cur[2].m_pos = V_Sub(p1, d->m_side);
                cur[2].m_col = col;
                cur[2].m_u = 0.0f;
                cur[2].m_v = 0.0f;

                cur[5].m_pos = V_Add(d->m_side, p1);
                cur[5].m_col = col;
                cur[5].m_u = 0.25f;
                cur[5].m_v = 0.0f;

                cur[3] = cur[2];
                cur[4] = cur[1];

                n += 6;
                cur += 6;
                if (n > 0x3b6) {
                    GAM_RainFlush(v, n);
                    cur = v;
                    n = 0;
                }
            }
        }
    }

    for (i = 0; i < g_10718a58; i++) {
        s_GAM_debris *d = &g_106cb1e8[i];
        if (d->m_time > 0.0f && d->m_48 != 0) {
            c_Vector3 p = V_AddR(V_Scale(d->m_dir, d->m_ground), d->m_pos);
            float dx = p.x - cam.x;
            if ((float)fabs(dx) > 0.5f || (float)fabs(p.y - cam.y) > 0.5f) {
                float t = d->m_time / d->m_28;
                if (t < 1.0f) {
                    int col = 0xffffff - ((int)((1.0f - t) * -128.0f) << 24);
                    float s = t * 0.15f;
                    s_GAM_splashTri *tri = &g_10204c58[d->m_49];
                    float dx0 = s * tri->x0;
                    float dy0 = s * tri->y0;
                    float dx1 = s * tri->x1;
                    float dy1 = s * tri->y1;
                    float dx2 = s * tri->x2;
                    float dy2 = s * tri->y2;
                    float dz = s * d->m_44;

                    float x0 = p.x + dx0;
                    float y0 = p.y + dy0;
                    float z0 = p.z + dz;
                    float x1 = p.x + dx1;
                    float y1 = p.y + dy1;

                    cur[0].m_pos = p;
                    cur[0].m_u = 0.734375f;
                    cur[0].m_v = 0.53125f;

                    cur[1].m_pos.x = x0;
                    cur[1].m_pos.y = y0;
                    cur[1].m_pos.z = z0;
                    cur[1].m_u = 0.3828125f;
                    cur[1].m_v = 0.03125f;

                    cur[2].m_pos.x = x1;
                    cur[2].m_pos.y = y1;
                    cur[2].m_pos.z = z0;
                    cur[2].m_u = 1.09375f;
                    cur[2].m_v = 0.03125f;

                    if (d->m_48 != 1) {
                        float x2 = p.x + dx2;
                        float y2 = p.y + dy2;

                        cur[3] = cur[0];
                        cur[4].m_pos.x = x0;
                        cur[4].m_pos.y = y0;
                        cur[4].m_pos.z = z0;
                        cur[4].m_u = 1.09375f;
                        cur[4].m_v = 0.03125f;

                        cur[5].m_pos.x = x2;
                        cur[5].m_pos.y = y2;
                        cur[5].m_pos.z = z0;
                        cur[5].m_u = 0.3828125f;
                        cur[5].m_v = 0.03125f;

                        if (d->m_48 != 2) {
                            cur[6] = cur[0];
                            cur[7].m_pos.x = x2;
                            cur[7].m_pos.y = y2;
                            cur[7].m_pos.z = z0;
                            cur[7].m_u = 1.09375f;
                            cur[7].m_v = 0.03125f;

                            cur[8].m_pos.x = x1;
                            cur[8].m_pos.y = y1;
                            cur[8].m_pos.z = z0;
                            cur[8].m_u = 0.3828125f;
                            cur[8].m_v = 0.03125f;
                        }
                    }

                    for (int j = 0; j < d->m_48 * 3; j++)
                        cur[j].m_col = col;
                    cur += d->m_48 * 3;
                    n += d->m_48 * 3;
                }

                if (d->m_4a == 2) {
                    float t2 = d->m_time / d->m_life;
                    float dy = p.y - cam.y;
                    float dz = p.z - cam.z;
                    float dist = (float)sqrt(dz * dz + dy * dy + dx * dx);
                    int col;
                    if (dist > 5.0f)
                        col = 0xffffff - ((int)((1.0f - t2) * -128.0f) << 24);
                    else
                        col = 0xffffff - ((int)((1.0f - t2) * dist * -25.6f) << 24);
                    float r = t2 * 0.15f;

                    cur[0].m_pos = p;
                    cur[0].m_pos.x -= r;
                    cur[0].m_pos.y += r;
                    cur[0].m_u = 0.0f;
                    cur[0].m_v = 0.5f;

                    cur[1].m_pos = p;
                    cur[1].m_pos.x -= r;
                    cur[1].m_pos.y -= r;
                    cur[1].m_u = 0.0f;
                    cur[1].m_v = 1.0f;

                    cur[2].m_pos = p;
                    cur[2].m_pos.x += r;
                    cur[2].m_pos.y += r;
                    cur[2].m_u = 0.5f;
                    cur[2].m_v = 0.5f;

                    cur[5].m_pos = p;
                    cur[5].m_pos.x += r;
                    cur[5].m_pos.y -= r;
                    cur[5].m_u = 0.5f;
                    cur[5].m_v = 1.0f;

                    cur[3] = cur[1];
                    cur[4] = cur[2];

                    for (int j = 0; j < 6; j++)
                        cur[j].m_col = col;
                    cur += 6;
                    n += 6;
                }

                if (n > 0x3b6) {
                    GAM_RainFlush(v, n);
                    cur = v;
                    n = 0;
                }
            }
        }
    }

    if (n > 0)
        GAM_RainFlush(v, n);
}

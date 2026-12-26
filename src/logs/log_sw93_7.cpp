// logs.dll: burning objects, joining dense groups of small flames into big ones.
#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_BurnState {
    float m_time;               // +0x00
    float m_rnd;                // +0x04
    int m_flags;                // +0x08
};

struct s_BurnPoint {
    c_Vector3 m_pos;            // +0x00
    void *m_mat;                // +0x0c
};

struct s_BurnPart {             // 0x28 bytes
    int _00[3];
    float m_r;                  // +0x0c
    int m_nx, m_ny, m_nz;       // +0x10
    unsigned char *m_grid;      // +0x1c  point of each cell, 0xff = none
    unsigned int m_n;           // +0x20
    s_BurnPoint *m_p;           // +0x24
};

class c_BurnFx {
public:
    int m_refs;                 // +0x00
    unsigned int m_n;           // +0x04
    s_BurnPart *m_part;         // +0x08
};

struct s_BurnQueued {           // 0x18 bytes
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
    float m_b;                  // +0x10
    float m_time;               // +0x14
};

struct s_BurnFlame {            // 0x28 bytes, one size of the big flames
    int m_x0, m_x1;             // +0x00  cells around the centre
    int m_y0, m_y1;             // +0x08
    int m_z0, m_z1;             // +0x10
    unsigned int m_min;         // +0x18  burning points needed
    unsigned int m_max;         // +0x1c
    float m_base;               // +0x20
    float m_step;               // +0x24
};

struct s_LogEventPtc {          // 0x30 bytes
    float m_time;
    int _04[11];
};

extern s_BurnFlame g_10174830[3];
extern s_BurnQueued g_10241908[512];
extern float g_10244f5c;
extern struct s_PtcDef g_10fa3ce0[];
#define g_10fa3cf4 ((s_LogEventPtc *)((char *)&g_10fa3ce0 + 0x14))
extern HANDLE g_110cb9f0;

void COM_message(char *fmt, ...); // 0x101383a0

class c_COM_BURN_obj {
public:
    ulong m_flags;              // +0x00
    void *m_nod;                // +0x04
    c_BurnFx *m_fx;             // +0x08
    s_BurnState **m_state;      // +0x0c
    float m_timer;              // +0x10
    unsigned int m_nQueue;      // +0x14
    s_BurnQueued *m_queue;      // +0x18

    void M_10021150(); // 0x10021150
};

// STUB: LOGS 0x10021150 stack slots and registers; emutest OK
void c_COM_BURN_obj::M_10021150()
{
    if (m_queue) {
        HeapFree(g_110cb9f0, 0, m_queue);
        m_queue = 0;
    }
    m_nQueue = 0;
    unsigned int num = 0;
    for (unsigned int i = 0; i < m_fx->m_n; i++) {
        s_BurnPart *part = &m_fx->m_part[i];
        for (unsigned int j = 0; j < part->m_n; j++)
            m_state[i][j].m_flags &= ~1;
        int nx = part->m_nx;
        int ny = part->m_ny;
        int nz = part->m_nz;
        for (s_BurnFlame *fl = g_10174830; fl < g_10174830 + 3; fl++) {
            for (int x = 0; x < nx; x++) {
                for (int y = 0; y < ny; y++) {
                    for (int z = 0; z < nz; z++) {
                        int p = part->m_grid[(z * ny + y) * nx + x];
                        if (p >= 0xff)
                            continue;
                        s_BurnState *st = m_state[i];
                        if (!(st[p].m_time > 0.0f) || (st[p].m_flags & 1))
                            continue;
                        int x0 = x + fl->m_x0 < 0 ? 0 : x + fl->m_x0;
                        int x1 = nx < x + fl->m_x1 ? nx : x + fl->m_x1;
                        int y0 = y + fl->m_y0 < 0 ? 0 : y + fl->m_y0;
                        int y1 = ny < y + fl->m_y1 ? ny : y + fl->m_y1;
                        int z0 = z + fl->m_z0 < 0 ? 0 : z + fl->m_z0;
                        int z1 = nz < z + fl->m_z1 ? nz : z + fl->m_z1;
                        int list[64];
                        unsigned int count = 0;
                        for (int u = x0; u < x1; u++) {
                            for (int v = y0; v < y1; v++) {
                                for (int w = z0; w < z1; w++) {
                                    int q = part->m_grid[(w * ny + v) * nx + u];
                                    if (q < 0xff && st[q].m_time > 0.0f && !(st[q].m_flags & 1))
                                        list[count++] = q;
                                }
                            }
                        }
                        if (count > fl->m_min) {
                            float sx = 0, sy = 0, sz = 0;
                            for (unsigned int t = 0; t < count; t++) {
                                int q = list[t];
                                c_Vector3 pt = part->m_p[q].m_pos;
                                sx += pt.x;
                                sy += pt.y;
                                sz += pt.z;
                                m_state[i][q].m_flags |= 1;
                            }
                            float cnt = (float)count;
                            c_Vector3 c;
                            c.x = sx / cnt;
                            c.y = sy / cnt;
                            c.z = sz / cnt;
                            g_10241908[num].m_pos = c;
                            if (count > fl->m_max)
                                count = fl->m_max;
                            g_10241908[num].m_r = (float)(count - fl->m_min) * fl->m_step + fl->m_base;
                            g_10241908[num].m_r *= part->m_r;
                            g_10241908[num].m_b = (float)sqrt(1.0f / g_10241908[num].m_r);
                            g_10241908[num].m_time = g_10244f5c * g_10fa3cf4[3].m_time;
                            g_10241908[num].m_time *= (((float)rand() * 6.10370189e-05f - 1.0f) + 1.0f) * 0.5f;
                            num++;
                            if (num == 512) {
                                COM_message("c_COM_BURN_obj::_CalculateBigFlames() error");
                                goto copy;
                            }
                        }
                    }
                }
            }
        }
    }
    if (!num)
        return;
copy:
    m_nQueue = num;
    m_queue = (s_BurnQueued *)HeapAlloc(g_110cb9f0, 0, num * sizeof(s_BurnQueued));
    memcpy(m_queue, g_10241908, num * sizeof(s_BurnQueued));
}

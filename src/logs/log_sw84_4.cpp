// logs.dll: face octree, builds the grid of height map cells used for fast ground tests.
#include <windows.h>

struct c_Vector3 {
    float x, y, z;
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_bound {
    float m_minX, m_maxX;       // +0x00
    float m_minY, m_maxY;       // +0x08
    float m_minZ, m_maxZ;       // +0x10
};

struct s_ZCell {
    float m_min;                // +0x00
    float m_max;                // +0x04
    unsigned char *m_data;      // +0x08
};

struct s_Zmap {
    s_bound m_b;                // +0x00
    float m_cell;               // +0x18
    float m_step;               // +0x1c
    int m_w;                    // +0x20
    int m_h;                    // +0x24
    int m_n;                    // +0x28
    s_ZCell **m_cells;          // +0x2c
};

class c_WPHx {
public:
    void GetInRangeFree(s_sphere *s, unsigned short *out, unsigned long *n); // 0x10133910
};
extern class c_WPH g_110a5110;
#define g_110a5110 (*(c_WPHx *)&g_110a5110)

class c_COM_FaceOctTree {
public:
    int MakeZ(s_Zmap *z, s_bound *b, float cell, int n, char *name, c_COM_FaceOctTree *other);
    int MoveSphere(s_sphere *s, c_Vector3 *dir, float *out); // 0x1003e370
};

extern HANDLE g_110cb9f0;

void COM_INFW_SetText(char *fmt, ...); // 0x10138850
void LOG_100e8a60(); // 0x100e8a60

static inline int Floor(float f)
{
    if (f < 0.0f)
        f -= 1.0f;
    return (int)f;
}

// STUB: LOGS 0x1003de90 complete logic; frame and stack slot allocation
int c_COM_FaceOctTree::MakeZ(s_Zmap *z, s_bound *b, float cell, int n, char *name, c_COM_FaceOctTree *other)
{
    if (cell < 0.0f)
        return -1;
    if (n < 1)
        return -2;
    LOG_100e8a60();
    z->m_b = *b;
    z->m_cell = cell;
    z->m_w = Floor((z->m_b.m_maxX - z->m_b.m_minX) / cell) + 1;
    z->m_h = Floor((z->m_b.m_maxY - z->m_b.m_minY) / cell) + 1;
    z->m_step = cell / (float)n;
    z->m_n = n;
    z->m_cells = (s_ZCell **)HeapAlloc(g_110cb9f0, 0, z->m_h * z->m_w * 4);
    float *tmp = (float *)HeapAlloc(g_110cb9f0, 0, z->m_n * z->m_n * 4);
    for (int iy = 0; iy < z->m_h; iy++) {
        for (int ix = 0; ix < z->m_w; ix++) {
            s_ZCell *c;
            float x = ((float)ix + 0.5f) * z->m_cell + z->m_b.m_minX;
            float y = ((float)iy + 0.5f) * z->m_cell + z->m_b.m_minY;
            int found = 1;
            if (!name) {
                s_sphere s;
                s.m_pos.x = x;
                s.m_pos.y = y;
                s.m_pos.z = 1.11111f;
                s.m_r = 8.0f;
                unsigned long cnt = 0;
                g_110a5110.GetInRangeFree(&s, 0, &cnt);
                if (!cnt)
                    found = 0;
            }
            if (found) {
                found = 0;
                for (int jy = 0; jy < z->m_n; jy++) {
                    for (int jx = 0; jx < z->m_n; jx++) {
                        float t;
                        s_sphere s;
                        c_Vector3 dir;
                        s.m_r = 0.34f;
                        dir.x = 0.0f;
                        dir.y = 0.0f;
                        s.m_pos.x = (float)jx * z->m_step + (float)ix * z->m_cell + z->m_b.m_minX;
                        s.m_pos.y = (float)iy * z->m_cell + (float)jy * z->m_step + z->m_b.m_minY;
                        s.m_pos.z = z->m_b.m_maxZ + 0.34f;
                        dir.z = z->m_b.m_minZ - z->m_b.m_maxZ - 1.0f;
                        if (!MoveSphere(&s, &dir, &t)) {
                            tmp[jy * z->m_n + jx] = z->m_b.m_minZ;
                        } else {
                            tmp[z->m_n * jy + jx] = s.m_pos.z - s.m_r + t * dir.z;
                            found = 1;
                        }
                        if (other && other->MoveSphere(&s, &dir, &t) == 1) {
                            float *p = &tmp[z->m_n * jy + jx];
                            t = s.m_pos.z - s.m_r + t * dir.z;
                            if (t > *p) {
                                *p = t;
                                found = 1;
                            }
                        }
                    }
                }
            }
            if (!found) {
                c = 0;
            } else {
                c = (s_ZCell *)HeapAlloc(g_110cb9f0, 0, sizeof(s_ZCell));
                c->m_data = (unsigned char *)HeapAlloc(g_110cb9f0, 0, z->m_n * z->m_n);
                int total = z->m_n * z->m_n;
                c->m_min = tmp[0];
                c->m_max = tmp[0];
                for (int i = 1; i < total; i++) {
                    if (tmp[i] < c->m_min)
                        c->m_min = tmp[i];
                    else if (tmp[i] > c->m_max)
                        c->m_max = tmp[i];
                }
                if (c->m_min == c->m_max) {
                    for (int k = 0; k < total; k++)
                        c->m_data[k] = 0;
                } else {
                    for (int k = 0; k < total; k++)
                        c->m_data[k] = (unsigned char)(int)((tmp[k] - c->m_min) * 255.0f / (c->m_max - c->m_min));
                }
            }
            z->m_cells[z->m_w * iy + ix] = c;
            COM_INFW_SetText("COM_MAI_Zscene_initialize(): (%d/%d , %d/%d)", iy, z->m_h, ix, z->m_w);
        }
    }
    if (tmp)
        HeapFree(g_110cb9f0, 0, tmp);
    LOG_100e8a60();
    return 0;
}

// Rain: finds the points where drops can fall and packs them per map cell.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
struct s_GAM_cfMat { unsigned char _00[0x230]; unsigned char m_230; };
struct c_cface { int _00[0xe]; s_GAM_cfMat *m_38; };
struct s_bound { float x0, x1, y0, y1, z0, z1; };

__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) int COL_CFaces_GetSceneBound(s_bound *b);
__declspec(dllimport) c_cface *COL_GetLineFirstCollision(c_Vector3 *pos, c_Vector3 *dir, float *t, int a);
__declspec(dllimport) c_cface *WAT_GetLineFirstCollision(c_Vector3 *pos, c_Vector3 *dir, float *t);

struct s_GAM_rel12 {
    int m_0;                        // +0x0 flags
    int m_4;                        // +0x4 width
    int m_8;                        // +0x8 height
    int m_c;                        // +0xc origin x
    int m_10;                       // +0x10 origin y
    int _14[6];
    unsigned char *m_2c;            // +0x2c map
};
struct s_GAM_rainType {
    int m_0;                        // map value
    int m_4;
    float m_8;                      // +0x8 height range
    int _0c[5];
    int m_20;
    int m_24;
    int _28[3];
};
struct s_GAM_rainPt {
    c_Vector3 m_pos;
    unsigned char m_mask;           // +0xc
    float m_h[8];                   // +0x10
    c_cface *m_face;                // +0x30
};
struct s_GAM_rainDrop {
    unsigned short m_z;
    unsigned char m_x;              // +0x2
    unsigned char m_y;              // +0x3
    unsigned char m_mask;           // +0x4
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_7;
    unsigned short m_8;
};
struct s_GAM_rainCell {
    s_GAM_rainType *m_0;
    float m_4, m_8, m_c;            // +0x4 origin
    float m_10, m_14, m_18;         // +0x10 scale
    unsigned int m_1c;              // +0x1c number of points
    s_GAM_rainDrop *m_20;
};

extern HANDLE g_1077774c;
extern float g_106aa31c;
extern s_GAM_rel12 g_106c4e10;
extern unsigned int g_106c776c;
extern s_GAM_rainType *g_106c7770;
extern s_GAM_rainType g_106c7774;
extern float g_106c77a8, g_106c77ac, g_106c77b4;
extern float g_106c77b8, g_106c77bc, g_106c77c0, g_106c77c4;
extern unsigned int g_106c77c8, g_106c77cc;
extern s_GAM_rainCell *g_106c77d0;
extern float g_10204bf8[8][2];
extern float g_10204c38[8];

#define RNDF() ((float)rand() * 6.10370189e-05f - 1.0f)

inline unsigned char RainMap(float x, float y)
{
    if (!(g_106c4e10.m_0 & 1))
        return 0;
    int px = (int)(x * g_106aa31c) + g_106c4e10.m_c;
    int py = g_106c4e10.m_10 - (int)(y * g_106aa31c);
    if (px >= 0 && px < g_106c4e10.m_4 && py >= 0 && py < g_106c4e10.m_8)
        return g_106c4e10.m_2c[py * g_106c4e10.m_4 + px];
    return 0;
}

// STUB: GAME 0x100d7d60 registers and stack slots
int GAM_100d7d60()
{
    s_bound bb;
    float maxz;                     // never reset, as in the original

    COM_INFW_SetText("GAM_RAIN_InitData 1");
    if (!(g_106c4e10.m_0 & 1))
        return 0;
    COM_INFW_SetText("GAM_RAIN_InitData 2");
    if (!COL_CFaces_GetSceneBound(&bb))
        return 0;
    COM_INFW_SetText("GAM_RAIN_InitData 3");
    g_106c77b8 = bb.x0;
    g_106c77bc = bb.y0;
    g_106c77c0 = bb.x1;
    g_106c77c4 = bb.y1;
    g_106c77c8 = (int)((bb.x1 - bb.x0) / g_106c77ac) + 1;
    g_106c77cc = (int)((bb.y1 - bb.y0) / g_106c77ac) + 1;
    g_106c77d0 = (s_GAM_rainCell *)HeapAlloc(g_1077774c, 0, g_106c77cc * g_106c77c8 * sizeof(s_GAM_rainCell));
    memset(g_106c77d0, 0, g_106c77cc * g_106c77c8 * sizeof(s_GAM_rainCell));

    c_Vector3 dir;
    dir.x = 0;
    dir.y = 0;
    dir.z = bb.z0 - bb.z1 - 2.0f;
    float sp = g_106c77a8;
    float size = g_106c77ac;
    g_106c77b4 = sp * 0.333f;
    int per = (int)(size / sp) + 1;
    float jitter = sp * 0.15f;
    COM_INFW_SetText("GAM_RAIN_InitData 4");
    s_GAM_rainPt *buf = (s_GAM_rainPt *)HeapAlloc(g_1077774c, 0, per * per * sizeof(s_GAM_rainPt));

    unsigned int ix, iy;
    for (ix = 0; ix < g_106c77c8; ix++) {
        for (iy = 0; iy < g_106c77cc; iy++) {
            float fx = ix * size;
            COM_INFW_SetText("GAM_RAIN_InitData [%d / %d]  [%d / %d]", ix, g_106c77c8, iy, g_106c77cc);
            s_GAM_rainCell *cell = &g_106c77d0[iy * g_106c77c8 + ix];
            cell->m_4 = fx + bb.x0;
            cell->m_8 = iy * size + bb.y0;
            unsigned int val;
            if (g_106c4e10.m_0 & 1) {
                float h = size * 0.5f;
                val = RainMap(cell->m_4 + h, cell->m_8 + h);
            } else {
                val = 0;
            }
            if (!val) {
                cell->m_1c = 0;
                cell->m_0 = 0;
                continue;
            }
            s_GAM_rainType *type;
            unsigned int k;
            for (k = 0; k < g_106c776c; k++) {
                if (g_106c7770[k].m_0 == val) {
                    type = &g_106c7770[k];
                    goto found;
                }
            }
            type = &g_106c7774;
        found:
            cell->m_0 = type;

            unsigned int n = 0;
            float half = sp * 0.5f;
            float x, y;
            for (x = half + cell->m_4; x < size + cell->m_4; x += sp) {
                for (y = half + cell->m_8; y < size + cell->m_8; y += sp) {
                    c_Vector3 p;
                    float t, t2;
                    p.x = RNDF() * jitter + x;
                    p.y = RNDF() * jitter + y;
                    p.z = bb.z1 + 1.0f;
                    c_cface *face = COL_GetLineFirstCollision(&p, &dir, &t, 0);
                    c_cface *water = WAT_GetLineFirstCollision(&p, &dir, &t2);
                    if (water && t2 < t) {
                        t = t2;
                        face = water;
                    }
                    if (!face)
                        continue;
                    s_GAM_rainPt *pt = &buf[n];
                    c_Vector3 hit;
                    hit.x = dir.x * t + p.x;
                    hit.y = dir.y * t + p.y;
                    hit.z = dir.z * t + p.z;
                    pt->m_pos = hit;
                    pt->m_face = face;
                    pt->m_mask = 0;
                    for (k = 0; k < 8; k++) {
                        p.x = g_106c77b4 * g_10204bf8[k][0] + x;
                        p.y = g_106c77b4 * g_10204bf8[k][1] + y;
                        p.z = bb.z1 + 1.0f;
                        c_cface *f = COL_GetLineFirstCollision(&p, &dir, &t, 0);
                        c_cface *w = WAT_GetLineFirstCollision(&p, &dir, &t2);
                        if (w && t2 < t) {
                            t = t2;
                            f = w;
                        }
                        if (f) {
                            p.z = t * dir.z + p.z;
                            p.z = p.z - pt->m_pos.z;
                            if (fabs(p.z) < cell->m_0->m_8) {
                                pt->m_mask += (unsigned char)(1 << k);
                                pt->m_h[k] = p.z;
                            }
                        }
                    }
                    n++;
                }
            }

            cell->m_1c = n;
            cell->m_20 = (s_GAM_rainDrop *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_rainDrop));
            float maxx = -3.402823466e38f;
            float maxy = -3.402823466e38f;
            cell->m_c = 3.402823466e38f;
            cell->m_8 = 3.402823466e38f;
            cell->m_4 = 3.402823466e38f;
            for (k = 0; k < cell->m_1c; k++) {
                if (cell->m_4 > buf[k].m_pos.x)
                    cell->m_4 = buf[k].m_pos.x;
                if (maxx < buf[k].m_pos.x)
                    maxx = buf[k].m_pos.x;
                if (cell->m_8 > buf[k].m_pos.y)
                    cell->m_8 = buf[k].m_pos.y;
                if (maxy < buf[k].m_pos.y)
                    maxy = buf[k].m_pos.y;
                if (cell->m_c > buf[k].m_pos.z)
                    cell->m_c = buf[k].m_pos.z;
                if (maxz < buf[k].m_pos.z)
                    maxz = buf[k].m_pos.z;
            }
            if (fabs(maxz - cell->m_c) < 0.1)
                maxz += 1.0f;
            cell->m_10 = (maxx - cell->m_4) * 0.00392156886f;
            cell->m_14 = (maxy - cell->m_8) * 0.00392156886f;
            cell->m_18 = (maxz - cell->m_c) * 1.52590219e-05f;

            for (k = 0; k < cell->m_1c; k++) {
                s_GAM_rainPt *pt = &buf[k];
                cell->m_20[k].m_x = (unsigned char)(int)((pt->m_pos.x - cell->m_4) / cell->m_10);
                cell->m_20[k].m_y = (unsigned char)(int)((pt->m_pos.y - cell->m_8) / cell->m_14);
                cell->m_20[k].m_z = (unsigned short)(int)((pt->m_pos.z - cell->m_c) / cell->m_18);
                s_GAM_cfMat *mat = pt->m_face->m_38;
                if (mat)
                    cell->m_20[k].m_6 = mat->m_230;
                else
                    cell->m_20[k].m_6 = 0;
                cell->m_20[k].m_mask = pt->m_mask;
                cell->m_20[k].m_7 = 0;
                cell->m_20[k].m_8 = 0;
                s_GAM_rainType *d = cell->m_0;
                cell->m_20[k].m_5 = (unsigned char)(rand() % (d->m_24 / 2 + d->m_20));
                unsigned int b, sh;
                for (b = 0, sh = 0; sh < 16; b++, sh += 2) {
                    if (pt->m_mask & (1 << b)) {
                        float best = 3.402823466e38f;
                        float h = pt->m_h[b];
                        h /= cell->m_0->m_8;
                        unsigned int idx;
                        for (unsigned int j = 0; j < 8; j++) {
                            float diff = (float)fabs(h - g_10204c38[j]);
                            if (diff < best) {
                                best = diff;
                                idx = j;
                            }
                        }
                        cell->m_20[k].m_7 |= (unsigned char)((idx & 1) << b);
                        cell->m_20[k].m_8 |= (unsigned short)((idx >> 1) << sh);
                    }
                }
            }
        }
    }
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    return 1;
}

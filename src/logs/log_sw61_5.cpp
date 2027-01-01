// logs.dll: missile collisions with the terrain and the water faces.
#include <windows.h>
#include <stdlib.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
};

struct s_MatGroup {             // 0x2c bytes, one per missile group
    int m_on;                   // +0x00
    int _04[10];
};

class c_COM_ColMat {
public:
    s_MatGroup m_group[12];     // +0x00
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    float m_plane[4];           // +0x24
    ulong m_mat;                // +0x34
    c_COM_ColMat *m_col;        // +0x38
};

struct s_COM_COL_info_col {     // 0x20 bytes
    float m_t;                  // +0x00
    int _04;
    c_cface *m_face;            // +0x08
    int _0c[4];
    int m_1c;                   // +0x1c
};

class c_COM_FaceOctTree {
public:
    void GetLine(c_Vector3 *pos, c_Vector3 *dir, c_cface **out, ulong *n, ulong flags, ulong group, float r); // 0x1003e560
};

extern HANDLE g_110cb9f0;
extern c_COM_FaceOctTree g_10269e58;
extern c_COM_FaceOctTree g_102699d0;
extern c_COM_FaceOctTree g_10269948;
extern c_cface *g_1025fd08[10000];
extern c_cface *g_10273350[];
extern float g_103300b4[];

int CALC_InterLineCface(c_Vector3 *o, c_Vector3 *d, c_cface *f, float *t, float *max); // 0x10029e10
void LG(ulong level, char *fmt, ...); // 0x10138220

// FUNCTION: LOGS 0x1003ac90
ulong COL_GetMissileCollisions(c_Vector3 *pos, c_Vector3 *dir, s_COM_COL_info_col *info, ulong max,
                             float *tmax, ulong group)
{
    ulong n = 10000;
    g_10269e58.GetLine(pos, dir, g_1025fd08, &n, group != 0, group, 0.0f);
    float best;
    ulong n1 = n;
    c_cface **face;
    n = 10000 - n1;
    g_102699d0.GetLine(pos, dir, g_1025fd08 + n1, &n, group != 0, group, 0.0f);
    n += n1;
    if (!n)
        return 0;
    float *dist;
    ulong i;
    if (n <= 0x800) {
        face = g_10273350;
        dist = g_103300b4;
    }
    else {
        LG(2, "COL_GetMissileCollisions: performance : %d", n);
        face = (c_cface **)HeapAlloc(g_110cb9f0, 0, n * 4);
        dist = ((float *)HeapAlloc(g_110cb9f0, 0, n * 4));
    }
    ulong v = group;
    float t;
    best = 1.0f;
    ulong cnt = 0;
    for (i = 0; i < n; i++) {
        if (CALC_InterLineCface(pos, dir, g_1025fd08[i], &t, &best)) {
            int on = g_1025fd08[i]->m_col->m_group[v].m_on;
            switch (on) {
            case 1:
                best = t;
                break;
                break;
            default:
                if (rand() % 99 + 1 > on)
                    best = t;
            case 100:
                break;
            }
            dist[cnt] = t;
            face[cnt] = g_1025fd08[i];
            cnt++;
        }
    }
    n = 0;
    for (ulong j = 0; j < cnt; j++) {
        if (dist[j] <= best) {
            info[n].m_t = dist[j];
            info[n].m_1c = (best > dist[j] ? 1 : 0);
            (*(info + n)).m_face = face[j];
            if (++n == max)
                break;
        }
    }
    if (face != g_10273350) {
        if (face) {
            HeapFree(g_110cb9f0, 0, face);
            ulong w = group;
        }
        if (dist)
            HeapFree(g_110cb9f0, 0, dist);
    }
    *tmax = best;
    return n;
}

// STUB: LOGS 0x1003b120 register and stack slot choice
ulong WAT_GetMissileCollisions(c_Vector3 *pos, c_Vector3 *dir, s_COM_COL_info_col *info, ulong max,
                             float *tmax, ulong group)
{
    c_Vector3 d = *dir * *tmax;
    ulong n = 10000;
    g_10269948.GetLine(pos, &d, g_1025fd08, &n, group != 0, group, 0.0f);
    if (!n)
        return 0;
    c_cface **face;
    float *dist;
    if (n <= 0x800) {
        face = g_10273350;
        dist = g_103300b4;
    } else {
        LG(2, "WAT_GetMissileCollisions: performance : %d", n);
        face = (c_cface **)HeapAlloc(g_110cb9f0, 0, n * 4);
        dist = (float *)HeapAlloc(g_110cb9f0, 0, n * 4);
    }
    float t;
    float best = 1.0f;
    ulong cnt = 0;
    ulong i;
    for (i = 0; i < n; i++) {
        if (CALC_InterLineCface(pos, &d, g_1025fd08[i], &t, &best)) {
            int on = g_1025fd08[i]->m_col->m_group[group].m_on;
            switch (on) {
            case 1:
                best = t;
                break;
            case 100:
                break;
            default:
                if (rand() % 99 + 1 > on)
                    best = t;
                break;
            }
            dist[cnt] = t;
            face[cnt] = g_1025fd08[i];
            cnt++;
        }
    }
    ulong k = 0;
    for (ulong j = 0; j < cnt; j++) {
        if (dist[j] <= best) {
            info[k].m_t = dist[j] * *tmax;
            info[k].m_1c = dist[j] < best ? 1 : 0;
            info[k].m_face = face[j];
            if (++k == max)
                break;
        }
    }
    if (face != g_10273350) {
        if (face)
            HeapFree(g_110cb9f0, 0, face);
        if (dist)
            HeapFree(g_110cb9f0, 0, dist);
    }
    if (best < 1.0f)
        *tmax = best * *tmax;
    return k;
}

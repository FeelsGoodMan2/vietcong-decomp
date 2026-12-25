// logs.dll: physics engine, faces of one object near a line.
#include <math.h>
#include <string.h>
#include "log_phs.h"

extern int g_10f239d8;
extern int g_10f30e30[];

void LOG_100d4be0(c_Vector3 *a, c_Vector3 *b, c_Matrix *m, c_Vector3 *mn, c_Vector3 *mx); // 0x100d4be0
bool LOG_100dcae0(c_Vector3 *min1, c_Vector3 *max1, c_Vector3 *min2, c_Vector3 *max2); // 0x100dcae0
int LOG_1013e170(s_Grid *g, s_LogBox *b, void *cb); // 0x1013e170
int LOG_100bcb00(int n); // 0x100bcb00

// solves m * x = b with the LU decomposition of m (inline copy of 0x100250a0)
__forceinline void LuSolve94(c_Matrix *m, int *idx, float *b)
{
    int i, j, k = -1;
    float s;

    for (i = 0; i < 4; i++) {
        s = b[idx[i]];
        b[idx[i]] = b[i];
        if (k >= 0) {
            for (j = k; j <= i - 1; j++)
                s -= m->m[i * 4 + j] * b[j];
        } else if (s != 0.0) {
            k = i;
        }
        b[i] = s;
    }
    for (i = 3; i >= 0; i--) {
        s = b[i];
        for (j = i + 1; j < 4; j++)
            s -= m->m[i * 4 + j] * b[j];
        b[i] = s / m->m[i * 4 + i];
    }
}

__forceinline c_Matrix Inverse94(const c_Matrix &src)
{
    c_Matrix m = src;
    c_Matrix r;
    int idx[4];
    float col[4];
    float d;
    LOG_100a3180(&m, idx, &d);
    for (int i = 0; i < 4; i++) {
        memset(col, 0, sizeof(col));
        col[i] = 1.0f;
        LuSolve94(&m, idx, col);
        for (int j = 0; j < 4; j++)
            r.m[j * 4 + i] = col[j];
    }
    return r;
}

// Faces of o (from its grid) inside the box of the line a-b; returns their number.
// STUB: LOGS 0x100d4e10 frame 0x1a0 instead of 0x120 (matrix temporaries do not overlap)
ulong fs_world::M_100d4e10(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, s_PHS_face *f, ulong n)
{
    if (o->m_nFace > 0) {
    c_Matrix inv = Inverse94(o->m_do->m_nod->RefMat());
    c_Vector3 mn, mx;
    LOG_100d4be0(a, b, &inv, &mn, &mx);
    if (!LOG_100dcae0(&mn, &mx, &o->m_min, &o->m_max))
        return 0;
    s_LogBox box;
    box.x0 = mn.x;
    box.x1 = mx.x;
    box.y0 = mn.y;
    box.y1 = mx.y;
    box.z0 = mn.z;
    box.z1 = mx.z;
    if (mn.x < o->m_min.x)
        box.x0 = o->m_min.x;
    if (mx.x > o->m_max.x)
        box.x1 = o->m_max.x;
    if (mn.y < o->m_min.y)
        box.y0 = o->m_min.y;
    if (mx.y > o->m_max.y)
        box.y1 = o->m_max.y;
    if (mn.z < o->m_min.z)
        box.z0 = o->m_min.z;
    if (mx.z > o->m_max.z)
        box.z1 = o->m_max.z;
    g_10f239d8 = 0;
    LOG_1013e170(o->m_grid, &box, LOG_100bcb00);

    ulong k = 0;
    for (int i = 0; i < g_10f239d8; i++) {
        f[k].m_v[0] = o->m_vertW[o->m_tri[g_10f30e30[i]].m_v[0]];
        f[k].m_v[1] = o->m_vertW[o->m_tri[g_10f30e30[i]].m_v[1]];
        f[k].m_v[2] = o->m_vertW[o->m_tri[g_10f30e30[i]].m_v[2]];
        float ax = f[k].m_v[1].x - f[k].m_v[0].x;
        float ay = f[k].m_v[1].y - f[k].m_v[0].y;
        float az = f[k].m_v[1].z - f[k].m_v[0].z;
        float bx = f[k].m_v[0].x - f[k].m_v[2].x;
        float by = f[k].m_v[0].y - f[k].m_v[2].y;
        float bz = f[k].m_v[0].z - f[k].m_v[2].z;
        f[k].m_n.x = bz * ay - by * az;
        f[k].m_n.y = bx * az - bz * ax;
        f[k].m_n.z = by * ax - bx * ay;
        f[k].m_n.Normalize();
        f[k].m_30 = f[k].m_v[0].x * f[k].m_n.x + f[k].m_v[0].y * f[k].m_n.y + f[k].m_v[0].z * f[k].m_n.z;
        if (k < n) {
            if (o->m_faceMat)
                f[k].m_mat = o->m_faceMat[g_10f30e30[i]];
            else
                f[k].m_mat = o->m_mat;
            f[k].m_34 = 1;
            f[k].m_obj = (c_PHS_obj *)o->m_do;
            k++;
        }
    }
    return k;
    }
    return 0;
}

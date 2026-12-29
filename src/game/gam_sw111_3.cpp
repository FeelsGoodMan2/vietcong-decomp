// Inverse of a 4x4 matrix (LU decomposition).
#include <string.h>
#include <math.h>

struct s_GAM_mat44 { float m[4][4]; };

inline void LuDecomp(s_GAM_mat44 *m, int *idx, float *d)
{
    int i, imax, j, k;
    float big, dum, sum, temp;
    float vv[4];
    *d = 1.0f;
    for (i = 0; i < 4; i++) {
        big = 0;
        for (j = 0; j < 4; j++)
            if ((temp = (float)fabs(m->m[i][j])) > big)
                big = temp;
        vv[i] = 1.0f / big;
    }
    for (j = 0; j < 4; j++) {
        for (i = 0; i < j; i++) {
            sum = m->m[i][j];
            for (k = 0; k < i; k++)
                sum -= m->m[i][k] * m->m[k][j];
            m->m[i][j] = sum;
        }
        big = 0;
        for (i = j; i < 4; i++) {
            sum = m->m[i][j];
            for (k = 0; k < j; k++)
                sum -= m->m[i][k] * m->m[k][j];
            m->m[i][j] = sum;
            if ((dum = vv[i] * (float)fabs(sum)) >= big) {
                big = dum;
                imax = i;
            }
        }
        if (j != imax) {
            for (k = 0; k < 4; k++) {
                dum = m->m[imax][k];
                m->m[imax][k] = m->m[j][k];
                m->m[j][k] = dum;
            }
            *d = -(*d);
            vv[imax] = vv[j];
        }
        idx[j] = imax;
        if (m->m[j][j] == 0.0f)
            m->m[j][j] = 1e-20f;
        if (j != 3) {
            dum = 1.0f / m->m[j][j];
            for (i = j + 1; i < 4; i++)
                m->m[i][j] *= dum;
        }
    }
}

static __forceinline void LuSolve(s_GAM_mat44 *m, int *idx, float *b)
{
    int i, ii = -1, ip, j;
    float sum;
    for (i = 0; i < 4; i++) {
        ip = idx[i];
        sum = b[ip];
        b[ip] = b[i];
        if (ii >= 0) {
            for (j = ii; j <= i - 1; j++) {
                float bj = b[j];
                sum -= bj * m->m[i][j];
            }
        } else if (sum != 0.0)
            ii = i;
        b[i] = sum;
    }
    for (i = 3; i >= 0; i--) {
        sum = b[i];
        for (j = i + 1; j < 4; j++) {
            float mij = m->m[i][j];
            sum -= mij * b[j];
        }
        b[i] = sum / m->m[i][i];
    }
}

// FUNCTION: GAME 0x1003a7d0
s_GAM_mat44 ED_MatInv(const s_GAM_mat44 &m)
{
    s_GAM_mat44 t = m;
    s_GAM_mat44 r;
    int idx[4];
    float col[4];
    float d;
    LuDecomp(&t, idx, &d);
    for (int j = 0; j < 4; j++) {
        memset(col, 0, sizeof(col));
        col[j] = 1.0f;
        LuSolve(&t, idx, col);
        for (int i = 0; i < 4; i++)
            r.m[i][j] = col[i];
    }
    return r;
}

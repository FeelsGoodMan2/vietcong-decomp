// logs.dll: physics engine, matrix helpers: LU decomposition and translation.
#include <math.h>
#include <string.h>

class c_Matrix {
public:
    float m[16];
};

class c_LogMat4 : public c_Matrix {
public:
    c_LogMat4() {}
    void M_100a3090(float x, float y, float z); // 0x100a3090
};

static inline void Unit4(c_LogMat4 *t)
{
    memset(t, 0, sizeof(*t));
    t->m[0] = t->m[5] = t->m[10] = t->m[15] = 1.0f;
}

static inline c_LogMat4 Mul4(const c_Matrix &a, const c_Matrix &b)
{
    c_LogMat4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i * 4 + j] += a.m[i * 4 + k] * b.m[k * 4 + j];
    return r;
}

// FUNCTION: LOGS 0x100a3090
void c_LogMat4::M_100a3090(float x, float y, float z)
{
    c_LogMat4 t;
    c_LogMat4 r;
    memset(&t, 0, sizeof(t));
    Unit4(&t);
    t.m[12] = x;
    t.m[13] = y;
    t.m[14] = z;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++) {
                float p = t.m[k * 4 + j];
                r.m[i * 4 + j] += p * m[i * 4 + k];
            }
    *this = r;
}

// FUNCTION: LOGS 0x100a3180
void LOG_100a3180(c_Matrix *m, int *idx, float *d)
{
    int i, imax, j, k;
    float big, dum, sum, temp;
    float vv[4];

    *d = 1.0f;
    for (i = 0; i < 4; i++) {
        big = 0.0f;
        for (j = 0; j < 4; j++)
            if ((temp = (float)fabs(m->m[i * 4 + j])) > big)
                big = temp;
        vv[i] = 1.0f / big;
    }
    for (j = 0; j < 4; j++) {
        for (i = 0; i < j; i++) {
            sum = m->m[i * 4 + j];
            for (k = 0; k < i; k++)
                sum -= m->m[i * 4 + k] * m->m[k * 4 + j];
            m->m[i * 4 + j] = sum;
        }
        big = 0.0f;
        for (i = j; i < 4; i++) {
            sum = m->m[i * 4 + j];
            for (k = 0; k < j; k++)
                sum -= m->m[i * 4 + k] * m->m[k * 4 + j];
            m->m[i * 4 + j] = sum;
            if ((dum = vv[i] * (float)fabs(sum)) >= big) {
                big = dum;
                imax = i;
            }
        }
        if (j != imax) {
            for (k = 0; k < 4; k++) {
                dum = m->m[imax * 4 + k];
                m->m[imax * 4 + k] = m->m[j * 4 + k];
                m->m[j * 4 + k] = dum;
            }
            *d = -*d;
            vv[imax] = vv[j];
        }
        idx[j] = imax;
        if (m->m[j * 4 + j] == 0.0f)
            m->m[j * 4 + j] = 1.0e-20f;
        if (j != 3) {
            dum = 1.0f / m->m[j * 4 + j];
            for (i = j + 1; i < 4; i++)
                m->m[i * 4 + j] *= dum;
        }
    }
}

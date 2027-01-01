// logs.dll: LU solve and matrix inverse, clustering of spheres, burning lights.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

// FUNCTION: LOGS 0x100250a0
void LOG_100250a0(c_Matrix *m, int *idx, float *b)
{
    int i, ii = -1, ip, j;
    float sum;

    for (i = 0; i < 4; i++) {
        ip = idx[i];
        sum = b[ip];
        b[ip] = b[i];
        if (ii >= 0) {
            for (j = ii; j <= i - 1; j++)
                sum -= m->m[i * 4 + j] * b[j];
        } else if (sum != 0.0) {
            ii = i;
        }
        b[i] = sum;
    }
    for (i = 3; i >= 0; i--) {
        sum = b[i];
        for (j = i + 1; j < 4; j++)
            sum -= m->m[i * 4 + j] * b[j];
        b[i] = sum / m->m[i * 4 + i];
    }
}

// LU decomposition (inline copy of 0x100a3180)
static __forceinline void LuDecomp(c_Matrix *m, int *idx, float *d)
{
    int i, imax, j, k;
    float big, dum, sum, temp;
    float vv[4];
    *d = 1.0f;
    for (i = 0; i < 4; i++) {
        big = 0;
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
        big = 0;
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
            *d = -(*d);
            vv[imax] = vv[j];
        }
        idx[j] = imax;
        if (m->m[j * 4 + j] == 0.0f)
            m->m[j * 4 + j] = 1e-20f;
        if (j != 3) {
            dum = 1.0f / m->m[j * 4 + j];
            for (i = j + 1; i < 4; i++)
                m->m[i * 4 + j] *= dum;
        }
    }
}

// solves m * x = b with the LU decomposition of m
static __forceinline void LuSolve(c_Matrix *m, int *idx, float *b)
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
                sum -= bj * m->m[i * 4 + j];
            }
        } else if (sum != 0.0)
            ii = i;
        b[i] = sum;
    }
    for (i = 3; i >= 0; i--) {
        sum = b[i];
        for (j = i + 1; j < 4; j++) {
            float mij = m->m[i * 4 + j];
            sum -= mij * b[j];
        }
        b[i] = sum / m->m[i * 4 + i];
    }
}

// FUNCTION: LOGS 0x10025690
c_Matrix LOG_10025690(const c_Matrix &src)
{
    c_Matrix m = src;
    c_Matrix r;
    int idx[4];
    float col[4];
    float d;
    LuDecomp(&m, idx, &d);
    for (int j = 0; j < 4; j++) {
        memset(col, 0, sizeof(col));
        col[j] = 1.0f;
        LuSolve(&m, idx, col);
        for (int i = 0; i < 4; i++)
            r.m[i * 4 + j] = col[i];
    }
    return r;
}

// joins spheres that touch into at most max bounding spheres of radius + add
// STUB: LOGS 0x100264a0 registers and stack slots
int LOG_100264a0(s_sphere *pts, int n, int max, float r, float add, s_sphere *out)
{
    int *idx = (int *)malloc(n * 4);
    for (int i = 0; i < n; i++)
        idx[i] = i;
    r *= r;
    int cnt = 0;
    if (n > 0) {
        s_sphere *cur = out;
        int left = n;
        do {
            int t = idx[0];
            idx[0] = idx[left - 1];
            idx[left - 1] = t;
            left--;
            // idx[left .. last] are the members of the new cluster
            int last = left;
            for (int j = 0; j < left; j++) {
                for (int k = left; k <= last; k++) {
                    int a = idx[j];
                    s_sphere *pa = &pts[a];
                    s_sphere *pb = &pts[idx[k]];
                    c_Vector3 q = pb->m_pos;
                    float dx = pa->m_pos.x - q.x;
                    float dy = pa->m_pos.y - q.y;
                    float dz = pa->m_pos.z - q.z;
                    float rr = pb->m_r + pa->m_r;
                    if (dz * dz + dy * dy + dx * dx - rr * rr < r) {
                        idx[j] = idx[left - 1];
                        left--;
                        idx[left] = a;
                        j--;
                        break;
                    }
                }
            }
            cur->m_pos = pts[idx[left]].m_pos;
            cur->m_r = pts[idx[left]].m_r;
            for (int k = left + 1; k <= last; k++) {
                c_Vector3 c = cur->m_pos;
                s_sphere *p = &pts[idx[k]];
                float dx = p->m_pos.x - c.x;
                float dy = p->m_pos.y - c.y;
                float dz = p->m_pos.z - c.z;
                float inv = 1.0f / (float)sqrt(dz * dz + dy * dy + dx * dx);
                float a = inv * cur->m_r;
                float b = inv * p->m_r;
                float t0 = -a;
                float lo = 1.0f - b;
                float hi = b + 1.0f;
                t0 = t0 < lo ? t0 : lo;
                float t1 = a > hi ? a : hi;
                float ext = t1 - t0;
                float mid = ext * 0.5f + t0;
                c_Vector3 o;
                o.x = mid * dx;
                o.y = mid * dy;
                o.z = mid * dz;
                c_Vector3 nc;
                nc.x = o.x + cur->m_pos.x;
                nc.y = o.y + cur->m_pos.y;
                nc.z = o.z + cur->m_pos.z;
                cur->m_pos = nc;
                cur->m_r = (float)fabs(ext / (inv + inv));
            }
            float nr = add + cur->m_r;
            cur->m_r = nr;
            int j2;
            for (j2 = 0; j2 < cnt; j2++) {
                if (out[j2].m_r > nr) {
                    c_Vector3 c = cur->m_pos;
                    float dx = out[j2].m_pos.x - c.x;
                    float dy = out[j2].m_pos.y - c.y;
                    float dz = out[j2].m_pos.z - c.z;
                    float dr = out[j2].m_r - nr;
                    if (dr * dr > dz * dz + dy * dy + dx * dx)
                        break;
                }
            }
            if (j2 == cnt) {
                cnt++;
                cur++;
            }
        } while (cnt < max && left > 0);
    }
    free(idx);
    return cnt;
}

// light handed to the renderer
struct s_BurnLightDesc {
    c_Vector3 m_col;            // +0x00
    float m_r;                  // +0x0c
    int _10[2];
    int m_18;                   // +0x18
    float m_1c;                 // +0x1c
    int m_20;                   // +0x20
    int _24;
    c_Vector3 m_pos;            // +0x28
    int _34[3];
    int m_40;                   // +0x40
};

class c_RenDev {
public:
#define V5(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4();
#define V25(a) V5(a##0) V5(a##1) V5(a##2) V5(a##3) V5(a##4)
    V25(a) V25(b) V25(c) V25(d) V25(e) V25(f) V25(g)
    virtual void *CreateLight(s_BurnLightDesc *d);                  // +0x2bc
    virtual void SetLightColor(void *l, float r, float g, float b); // +0x2c0
    V5(h) virtual void h5();
    virtual void DeleteLight(void *l);                              // +0x2dc
};

extern c_RenDev *g_1036f8a0;

static __forceinline float Rnd01()
{
    return (rand() % 100) * 0.01f;
}

static inline float Rnd(float lo, float hi)
{
    return Rnd01() * (double)(hi - lo) + lo;
}

struct s_BurnLights {
    int m_count;                // +0x00
    s_sphere *m_sph;            // +0x04
    float *m_int;               // +0x08
    float *m_time;              // +0x0c
    void **m_obj;               // +0x10
    float m_intMin, m_intMax;   // +0x14
    float m_timeMin, m_timeMax; // +0x1c
    int m_24;                   // +0x24  really float: join distance
    int m_28;                   // +0x28  really float: added radius
    float m_r, m_g, m_b;        // +0x2c

    int M_100268b0(s_sphere *s, unsigned int n); // 0x100268b0
    int M_10026bd0(float dt); // 0x10026bd0
};

int LOG_100264a0(s_sphere *pts, int n, int max, float r, float add, s_sphere *out); // 0x100264a0

// FUNCTION: LOGS 0x100268b0
int s_BurnLights::M_100268b0(s_sphere *s, unsigned int n)
{
    if (m_count > 0) {
        free(m_sph);
        free(m_int);
        free(m_time);
        for (int i = 0; i < m_count; i++)
            g_1036f8a0->DeleteLight(m_obj[i]);
        free(m_obj);
        m_count = 0;
    }
    if ((int)n < 1)
        return -1;
    if (!s)
        return -2;
    m_sph = (s_sphere *)malloc(n * 16);
    if (!m_sph)
        return -7;
    m_count = LOG_100264a0(s, n, n, *(float *)&m_24, *(float *)&m_28, m_sph);
    if (m_count < 1) {
        free(m_sph);
        m_count = 0;
        return -8;
    }
    m_int = (float *)malloc(m_count * 4);
    if (!m_int) {
        free(m_sph);
        m_count = 0;
        return -3;
    }
    m_time = (float *)malloc(m_count * 4);
    if (!m_time) {
        free(m_sph);
        free(m_int);
        m_count = 0;
        return -4;
    }
    m_obj = (void **)malloc(m_count * 4);
    if (!m_obj) {
        free(m_sph);
        free(m_int);
        free(m_time);
        m_count = 0;
        return -5;
    }
    for (int i = 0; i < m_count; i++) {
        m_time[i] = Rnd(m_timeMin, m_timeMax);
        m_int[i] = Rnd(m_intMin, m_intMax);
        s_BurnLightDesc d;
        d.m_col.x = m_r;
        d.m_col.y = m_g;
        d.m_col.z = m_b;
        s_sphere *sp = &m_sph[i];
        d.m_20 = 0x80;
        d.m_pos = sp->m_pos;
        d.m_r = sp->m_r;
        *(float *)&d.m_18 = 0.0f;
        d.m_1c = 1.0f;
        *(float *)&d.m_40 = 0.0f;
        m_obj[i] = g_1036f8a0->CreateLight(&d);
        if (!m_obj[i]) {
            free(m_sph);
            free(m_int);
            free(m_time);
            for (i--; i >= 0; i--)
                g_1036f8a0->DeleteLight(m_obj[i]);
            free(m_obj);
            m_count = 0;
            return -6;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10026bd0
int s_BurnLights::M_10026bd0(float dt)
{
    if (m_count > 0) {
        for (int i = 0; i < m_count; i++) {
            m_time[i] -= dt;
            if (!(m_time[i] > 0.0f)) {
                (*(i + m_time)) = Rnd(m_timeMin, m_timeMax);
                m_int[i] = (Rnd(m_intMin, m_intMax));
                g_1036f8a0->SetLightColor(m_obj[i], m_int[i] * m_r, m_g * m_int[i], m_b * m_int[i]);
            }
        }
        return 0;
    }
    return -1;
}

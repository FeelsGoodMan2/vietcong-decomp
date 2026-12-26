// logs.dll: debug drawing of a sphere.
#include <windows.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix;

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

struct s_SphVert {
    float x, y, z;
    ulong col;
};

class c_RenDev {
public:
#define V4(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
    V16(a) V16(b) V16(c)
    virtual void d0(); virtual void d1();
    virtual void Draw(void *verts, int count, int fvf, int type, int a, int b, int c, int d);  // +0xc8
    V16(e) V4(f) V4(g)
    virtual void h0();
    virtual void SetWorld(c_Matrix *m);             // +0x130
};

extern c_RenDev *g_1036f8a0;
extern HANDLE g_110cb9f0;

// STUB: LOGS 0x100e99a0 loop register allocation
void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, ulong col, int flag)
{
    if (!s || n < 4)
        return;
    int rings = n / 2 - 1;
    int nv = rings * n;
    s_SphVert *pts = (s_SphVert *)HeapAlloc(g_110cb9f0, 0, (nv + 2) * sizeof(s_SphVert));
    if (!pts)
        return;
    int nTri = nv * 2;
    pts[0].x = s->m_pos.x;
    pts[0].y = s->m_pos.y;
    pts[0].z = s->m_pos.z + s->m_r;
    float step = 6.2831855f / n;
    float theta = step;
    int k = 1;
    int i, j;
    for (i = 0; i < rings; i++) {
        float zc = (float)cos(theta) * s->m_r;
        float rs = (float)sin(theta) * s->m_r;
        float phi = 0;
        for (j = 0; j < n; j++) {
            pts[k].x = (float)cos(phi) * rs + s->m_pos.x;
            pts[k].y = (float)sin(phi) * rs + s->m_pos.y;
            pts[k].z = zc + s->m_pos.z;
            k++;
            phi += step;
        }
        theta += step;
    }
    pts[k].x = s->m_pos.x;
    pts[k].y = s->m_pos.y;
    pts[k].z = s->m_pos.z - s->m_r;
    s_SphVert *v = (s_SphVert *)HeapAlloc(g_110cb9f0, 0, nTri * 3 * sizeof(s_SphVert));
    if (!v) {
        HeapFree(g_110cb9f0, 0, pts);
        return;
    }
    int t = 0;
    for (j = 1; j <= n; j++) {
        int next = j == n ? 1 : j + 1;
        v[t * 3] = pts[next];
        v[t * 3 + 1] = pts[j];
        v[t * 3 + 2] = pts[0];
        t++;
    }
    for (i = 0; i < rings - 1; i++) {
        int row = i * n + 1;
        for (j = 0; j < n; j++) {
            int nb = j == n - 1 ? row + n : row + j + 1 + n;
            int na = j == n - 1 ? row : row + j + 1;
            v[t * 3] = pts[nb];
            v[t * 3 + 1] = pts[row + n + j];
            v[t * 3 + 2] = pts[row + j];
            t++;
            v[t * 3] = pts[na];
            v[t * 3 + 1] = pts[nb];
            v[t * 3 + 2] = pts[row + j];
            t++;
        }
    }
    int base = (rings - 1) * n + 1;
    for (j = 0; j < n; j++) {
        int next = j == n - 1 ? base : base + j + 1;
        v[t * 3] = pts[base + j];
        v[t * 3 + 1] = pts[next];
        v[t * 3 + 2] = pts[nv + 1];
        t++;
    }
    int nVert = nTri * 3;
    for (i = 0; i < nVert; i++)
        v[i].col = col | 0x88000000;
    g_1036f8a0->SetWorld(m);
    if (!flag) {
        g_1036f8a0->Draw(v, nTri, 0x42, 4, 0, 6, 1, 1);
        goto opaque;
    }
    if (col & 0xff000000) {
        for (i = 0; i < nVert; i++)
            v[i].col = col;
    } else {
    opaque:
        for (i = 0; i < nVert; i++)
            v[i].col = col | 0xff000000;
    }
    for (i = 0; i < nTri; i++)
        g_1036f8a0->Draw(&v[i * 3], 2, 0x42, 3, 0, 0, 1, 1);
    HeapFree(g_110cb9f0, 0, pts);
    HeapFree(g_110cb9f0, 0, v);
}

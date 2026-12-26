// logs.dll: blob shadows (COM_SDW_*) and shadow volumes on objects (COM_SDWO_*).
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

class c_COM_ColMat {
public:
    int _00[0x84];
    unsigned long m_flags;      // +0x210
};

struct c_cface {
public:
    c_Vector3 m_v0;             // +0x00
    int _0c[6];
    c_Vector3 m_n;              // +0x24
    int _30[2];
    c_COM_ColMat *m_mat;        // +0x38
};

struct s_Vert_xyzdifuv {
    float x, y, z;
    unsigned long c;
    float u, v;
};

struct s_Vert_xyzdif {
    float x, y, z;
    unsigned long c;
};

struct s_lig_scene_lighting {
    float m_r, m_g, m_b;        // +0x00
};

struct s_SDWpoly {              // 0x194
    int m_n;                    // +0x00
    c_Vector3 m_v[20];          // +0x04
    float m_a[20];              // +0xf4
    float m_b[20];              // +0x144
};

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

// SIZE 0x5794
class c_COM_SDW {
public:
    int _00[2];
    float m_8, m_c, m_10;       // +0x08
    int _14;
    s_SDWpoly m_poly[50];       // +0x18
    c_cface *m_face[500];       // +0x4f00
    int m_head;                 // +0x56d0
    int m_tail;                 // +0x56d4
    int m_faceCur;              // +0x56d8
    int m_nFace;                // +0x56dc
    int _56e0[34];
    float m_5768;               // +0x5768
    int *m_576c;                // +0x576c
    int m_max;                  // +0x5770
    int m_n;                    // +0x5774
    int m_nVert;                // +0x5778
    int *m_cnt;                 // +0x577c
    s_Vert_xyzdifuv **m_vert;   // +0x5780
    float m_5784, m_5788, m_578c, m_5790; // +0x5784

    bool M_100f52e0(int n, c_Vector3 *v, float *a, float *b);
    c_cface *M_100f62d0();
    int M_100f6300(int n, int verts);
    void M_100f6480(s_sphere *s, c_Vector3 *p, float r); // 0x100f6480
    void M_100f6830(s_sphere *s, float a, float b); // 0x100f6830
    void M_100f7240();

    inline void SetDefaults(float a, float b, float c, float d)
    {
        m_5784 = a;
        m_5788 = b;
        m_578c = c;
        m_5790 = d;
    }
    inline void SetCurrent(float a, float b, float c, float d)
    {
        m_8 = a;
        m_c = b;
        m_10 = c;
        m_5768 = d;
    }
    inline void Free()
    {
        m_n = 0;
        if (m_vert) {
            for (int i = 0; i < m_max; i++) {
                if (m_vert[i]) {
                    BES_FREE(m_vert[i]);
                    m_vert[i] = 0;
                }
            }
            BES_FREE(m_vert);
            m_vert = 0;
        }
        BES_FREE(m_cnt);
        BES_FREE(m_576c);
    }
};

struct s_SDWO {
    s_Vert_xyzdif *m_buf;       // +0x00
    int m_max;                  // +0x04
    int m_n;                    // +0x08

    inline void FreeBuf()
    {
        if (m_buf)
            free(m_buf);
        m_max = 0;
        m_n = 0;
    }
    inline void Alloc(int n)
    {
        FreeBuf();
        m_buf = (s_Vert_xyzdif *)malloc(n * 16);
        if (m_buf)
            m_max = n;
    }
};

extern c_COM_SDW *g_10ff3bd0;
extern s_SDWO *g_10ff7664;

void LOG_1004f500(); // 0x1004f500
void LOG_1004f510(); // 0x1004f510
void LOG_100500c0(); // 0x100500c0
void LOG_100500d0(); // 0x100500d0
int LOG_100f95f0(c_cface *f, int n, s_sphere *s, float a, float b, float c, int k, s_Vert_xyzdif *out, int max); // 0x100f95f0
void COL_OCT_GetFaces_Hi(c_Vector3 *pos, float r, c_cface **out, unsigned long *n); // 0x10032f90
void WAT_OCT_GetFaces(c_Vector3 *pos, float r, c_cface **out, unsigned long *n); // 0x10033310
s_lig_scene_lighting *COM_REN_GetSceneLighting(); // 0x100e9600

// FUNCTION: LOGS 0x100f52e0
bool c_COM_SDW::M_100f52e0(int n, c_Vector3 *v, float *a, float *b)
{
    if ((m_tail + 1) % 50 == m_head || n < 3 || n > 20)
        return false;
    m_poly[m_tail].m_n = n;
    for (int i = 0; i < n; i++) {
        m_poly[m_tail].m_v[i] = v[i];
        m_poly[m_tail].m_a[i] = a[i];
        m_poly[m_tail].m_b[i] = b[i];
    }
    m_tail = (m_tail + 1) % 50;
    return true;
}

// FUNCTION: LOGS 0x100f62d0
c_cface *c_COM_SDW::M_100f62d0()
{
    if (m_nFace == m_faceCur)
        return 0;
    int i = m_faceCur;
    m_faceCur = i + 1;
    return m_face[i];
}

// FUNCTION: LOGS 0x100f6300
int c_COM_SDW::M_100f6300(int n, int verts)
{
    if (n != m_max || verts != m_nVert) {
    Free();
    m_max = n;
    m_nVert = verts;
    m_vert = (s_Vert_xyzdifuv **)HeapAlloc(g_110cb9f0, 0, n * 4);
    for (int i = 0; i < m_max; i++)
        m_vert[i] = (s_Vert_xyzdifuv *)HeapAlloc(g_110cb9f0, 0, m_nVert * sizeof(s_Vert_xyzdifuv));
    m_cnt = (int *)HeapAlloc(g_110cb9f0, 0, m_max * 4);
    m_576c = (int *)HeapAlloc(g_110cb9f0, 0, m_max * 4);
    }
    return 0;
}

// FUNCTION: LOGS 0x100f7240
void c_COM_SDW::M_100f7240()
{
    Free();
    c_COM_SDW *t = this;
    if (t)
        HeapFree(g_110cb9f0, 0, t);
}

// FUNCTION: LOGS 0x100f7310
void COM_SDW_Init()
{
    g_10ff3bd0 = (c_COM_SDW *)HeapAlloc(g_110cb9f0, 0, sizeof(c_COM_SDW));
    memset(g_10ff3bd0, 0, sizeof(c_COM_SDW));
    g_10ff3bd0->M_100f6300(1, 300);
    c_COM_SDW *s = g_10ff3bd0;
    s->SetDefaults(0.5f, 5.0f, 0.01f, 127.0f);
    s->SetCurrent(0.5f, 5.0f, 0.01f, 127.0f);
}

// FUNCTION: LOGS 0x100f7390
void COM_SDW_Release()
{
    if (g_10ff3bd0) {
        g_10ff3bd0->M_100f7240();
        g_10ff3bd0 = 0;
    }
}

// FUNCTION: LOGS 0x100f73b0
void COM_SDW_Compute(s_sphere *s, s_sphere *p, float r)
{
    g_10ff3bd0->M_100f6480(s, (c_Vector3 *)p, r);
}

// FUNCTION: LOGS 0x100f73d0
void COM_SDW_ComputeCircle(s_sphere *s, float a, float b)
{
    g_10ff3bd0->M_100f6830(s, a, b);
}

// FUNCTION: LOGS 0x100f73f0
int COM_SDW_GetShadowsNr()
{
    return g_10ff3bd0->m_n;
}

// FUNCTION: LOGS 0x100f7400
int COM_SDW_GetShadowVerts(unsigned long i)
{
    return g_10ff3bd0->m_cnt[i];
}

// FUNCTION: LOGS 0x100f7420
s_Vert_xyzdifuv *COM_SDW_GetShadowData(unsigned long i)
{
    return g_10ff3bd0->m_vert[i];
}

inline float DotRef(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// FUNCTION: LOGS 0x100f76f0
int LOG_100f76f0(s_sphere *s, c_Vector3 *p, int a, c_cface **out, int max)
{
    unsigned long n = max;
    int i;
    COL_OCT_GetFaces_Hi(&s->m_pos, s->m_r, out, &n);
    for (i = 0; i < (int)n; i++) {
        if (0 != (out[i]->m_mat->m_flags & 1)) {
            out[i] = out[n - 1];
            n--;
            i--;
        }
    }
    i = max - n;
    WAT_OCT_GetFaces(&s->m_pos, s->m_r, out + n, (unsigned long *)&i);
    n += i;
    for (i = 0; i < (int)n; i++) {
        if (DotRef(*p - out[i]->m_v0, out[i]->m_n) <= 0.0f) {
            out[i] = out[n - 1];
            n--;
            i--;
        }
    }
    return n;
}

struct s_SDWlight {
    int _00;
    int m_type;                 // +0x04
    int _08[12];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_dir;            // +0x44
    int _50[10];
    float m_range;              // +0x78
};

struct s_SDWlights {
    int m_n;                    // +0x00
    c_Vector3 m_pos[20];        // +0x04
    float m_r[20];              // +0xf4
    float m_k[20];              // +0x144
};

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)

class c_RenDev {
public:
    V16(A) V16(B) V16(C) V16(D) V16(E) V16(F) V16(G) V16(H) V16(I) V16(J) V16(K)
    V4(L) V4(M) virtual void N0(); virtual void N1();
    virtual int GetLights(c_Vector3 *p, s_SDWlight **out, int max); // +0x2e8
};

extern c_RenDev *g_1036f8a0;
extern s_SDWlight *g_10ff4b74[];

// FUNCTION: LOGS 0x100f7810
int LOG_100f7810(c_Vector3 *p, int max, s_SDWlights *o)
{
    s_lig_scene_lighting *l = COM_REN_GetSceneLighting();
    float avg = (l->m_r + l->m_g + l->m_b) * 0.33333334f;
    if (avg < 0.0001f)
        avg = 0.0001f;
    if (max > 20)
        max = 20;
    o->m_n = g_1036f8a0->GetLights(p, g_10ff4b74, max);
    for (int i = 0; i < o->m_n; i++) {
        switch (g_10ff4b74[i]->m_type) {
        case 3:
            o->m_pos[i].x = p->x - g_10ff4b74[i]->m_dir.x * 1000.0f;
            o->m_pos[i].y = p->y - g_10ff4b74[i]->m_dir.y * 1000.0f;
            o->m_pos[i].z = p->z - g_10ff4b74[i]->m_dir.z * 1000.0f;
            o->m_r[i] = 2000.0f;
            o->m_k[i] = 1.0f - avg;
            break;
        case 1:
        case 2:
            o->m_pos[i].x = g_10ff4b74[i]->m_pos.x;
            o->m_pos[i].y = g_10ff4b74[i]->m_pos.y;
            o->m_pos[i].z = g_10ff4b74[i]->m_pos.z;
            o->m_r[i] = g_10ff4b74[i]->m_range;
            o->m_k[i] = 1.0f - avg;
            break;
        }
    }
    return 0;
}

struct s_SDWOvert {
    c_Vector3 *m_p;             // +0x00
    int _04;
    s_SDWOvert *m_next;         // +0x08
};

int LOG_1004f890(c_Vector3 *o, c_Vector3 *d, s_SDWOvert *a, s_SDWOvert *b, float *t, float *u, float *v); // 0x1004f890

// FUNCTION: LOGS 0x100f84d0
int LOG_100f84d0(c_Vector3 *o, c_Vector3 *d, s_SDWOvert *list)
{
    int cnt = 0;
    s_SDWOvert *b = list;
    do {
        float t, u, v;
        s_SDWOvert *a = b;
        b = b->m_next;
        if (LOG_1004f890(o, d, a, b, &t, &u, &v)) {
            if (t >= 0.0f && t <= 1.0f && u >= 0.0f && u <= 1.0f)
                return 1;
            if (v < 0.0f) {
                if (u > 0.0f && u <= 1.0f)
                    cnt++;
            } else {
                if (u >= 0.0f && u < 1.0f)
                    cnt++;
            }
        }
    } while (b != list);
    return cnt & 1;
}

inline void SDWO_Free()
{
    if (g_10ff7664) {
        g_10ff7664->FreeBuf();
        LOG_1004f510();
        LOG_100500d0();
        BES_FREE(g_10ff7664);
    }
}

// FUNCTION: LOGS 0x100f96f0
void COM_SDWO_Init()
{
    SDWO_Free();
    g_10ff7664 = (s_SDWO *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SDWO));
    memset(g_10ff7664, 0, sizeof(s_SDWO));
    s_SDWO *s = g_10ff7664;
    LOG_1004f500();
    LOG_100500c0();
    s->Alloc(3000);
}

// FUNCTION: LOGS 0x100f97a0
void COM_SDWO_Release()
{
    SDWO_Free();
}

// FUNCTION: LOGS 0x100f9800
void COM_SDWO_Compute(c_cface *f, int n, s_sphere *s, float a, float b, float c)
{
    s_SDWO *o = g_10ff7664;
    o->m_n = LOG_100f95f0(f, n, s, a, b, c, 1, o->m_buf, o->m_max);
}

// FUNCTION: LOGS 0x100f9840
s_Vert_xyzdif *COM_SDWO_GetShadowData(unsigned long *n)
{
    *n = g_10ff7664->m_n / 3;
    return g_10ff7664->m_buf;
}

// FUNCTION: LOGS 0x100fa770
void LOG_100fa770(c_Vector3 *v, unsigned short n, c_Vector3 *c, float *r)
{
    unsigned short i;
    if (n <= 0)
        return;
    c->x = 0;
    c->y = 0;
    c->z = 0;
    for (i = 0; i < n; i++) {
        c->x += v[i].x;
        c->y += v[i].y;
        c->z += v[i].z;
    }
    float f = n;
    c->x /= f;
    c->y /= f;
    c->z /= f;
    *r = -1.0f;
    for (i = 0; i < n; i++) {
        float x = v[i].x - c->x;
        float y = v[i].y - c->y;
        float z = v[i].z - c->z;
        float d = x * x + y * y + z * z;
        if (d > *r)
            *r = d;
    }
    if (*r > 0.0f)
        *r = (float)sqrt(*r);
}

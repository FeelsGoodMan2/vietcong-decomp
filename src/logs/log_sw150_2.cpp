// logs.dll: developer view of the collision faces.
#include <windows.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};

inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b) { c_Vector3 r; r.x = b.x + a.x; r.y = b.y + a.y; r.z = b.z + a.z; return r; }
inline c_Vector3 operator*(const c_Vector3 &a, float k) { c_Vector3 r; r.x = a.x * k; r.y = a.y * k; r.z = a.z * k; return r; }

struct s_sphere {
    c_Vector3 m_c;              // +0x00
    float m_r;                  // +0x0c
};

struct c_cface {
    c_Vector3 m_v0;             // +0x00
    c_Vector3 m_v1;             // +0x0c
    c_Vector3 m_v2;             // +0x18
    c_Vector3 m_n;              // +0x24
};

class c_COM_FaceOctTree {
public:
    int m_00[2];                // +0x00
    ulong m_n;                  // +0x08
    int m_0c[31];               // +0x0c
    c_cface *GetFace(ulong i); // 0x1003eda0
};

struct s_DevVtx {
    c_Vector3 m_pos;            // +0x00
    ulong m_color;              // +0x0c
};

class c_RenDev {
public:
#define V10(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();
    V10(a) V10(b) V10(c) V10(d) V10(e)
    virtual void DrawPrim(void *v, ulong n, ulong fvf, int type, int a, int b, int c, int d);  // +0xc8
    V10(f) V10(g)

    virtual void SetShade(int a);       // +0x11c
    virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void SetTex(int a);         // +0x130
};

extern c_RenDev *g_1036f8a0;
extern HANDLE g_110cb9f0;
extern c_COM_FaceOctTree g_10269e58;
extern c_COM_FaceOctTree g_10275350;

int REN_sphere_visible(s_sphere *s); // 0x100e4610

#define DEVMAX 0xfde6

static inline float DEV_Light(c_Vector3 n)
{
    float f = (n.x + n.y + n.z) * 0.57735056f;
    f = (f + 1.0f) * 0.5f;
    if (f < 0.0f)
        f = 0.0f;
    return f;
}

static __forceinline c_Vector3 DEV_Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = b.x + a.x;
    r.y = b.y + a.y;
    r.z = b.z + a.z;
    return r;
}

static __forceinline c_Vector3 DEV_Scale(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

// FUNCTION: LOGS 0x10039960
void COL_DEV_Render_cfaces()
{
    if (g_10269e58.m_n > 0) {
        s_DevVtx *v = (s_DevVtx *)HeapAlloc(g_110cb9f0, 0, DEVMAX * sizeof(s_DevVtx));
        if (!v)
            return;
        g_1036f8a0->SetTex(0);
        g_1036f8a0->SetShade(3);
        ulong i, n;
        for (i = 0, n = 0; i < g_10269e58.m_n; i++) {
            c_cface *f = g_10269e58.GetFace(i);
            s_sphere s;
            s.m_c = DEV_Scale(DEV_Add(DEV_Add(f->m_v0, f->m_v1), f->m_v2), 0.333333333f);
            s.m_r = 10.0f;
            if (REN_sphere_visible(&s)) {
                ulong c = (ulong)(DEV_Light(f->m_n) * 255.0f) & 0xff;
                c |= 0xff000000 | (c << 16) | (c << 8);
                v[n].m_pos.x = f->m_v0.x;
                v[n].m_pos.y = f->m_v0.y;
                v[n].m_pos.z = f->m_v0.z;
                v[n].m_color = c;
                n++;
                v[n].m_pos.x = f->m_v1.x;
                v[n].m_pos.y = f->m_v1.y;
                v[n].m_pos.z = f->m_v1.z;
                v[n].m_color = c;
                n++;
                v[n].m_pos.x = f->m_v2.x;
                v[n].m_pos.y = f->m_v2.y;
                v[n].m_pos.z = f->m_v2.z;
                v[n].m_color = c;
                n++;
                if (n == DEVMAX) {
                    g_1036f8a0->DrawPrim(v, DEVMAX / 3, 0x42, 4, 0, 0, 0, 1);
                    n = 0;
                }
            }
        }
        g_1036f8a0->DrawPrim(v, n / 3, 0x42, 4, 0, 0, 0, 1);
        HeapFree(g_110cb9f0, 0, v);
    }
    if (g_10275350.m_n > 0) {
        s_DevVtx *v = (s_DevVtx *)HeapAlloc(g_110cb9f0, 0, DEVMAX * sizeof(s_DevVtx));
        if (!v)
            return;
        g_1036f8a0->SetTex(0);
        g_1036f8a0->SetShade(3);
        ulong i, n;
        for (i = 0, n = 0; i < g_10275350.m_n; i++) {
            c_cface *f = g_10275350.GetFace(i);
            s_sphere s;
            s.m_c = DEV_Scale(DEV_Add(DEV_Add(f->m_v0, f->m_v1), f->m_v2), 0.333333333f);
            s.m_r = 10.0f;
            if (REN_sphere_visible(&s)) {
                ulong c = (ulong)(DEV_Light(f->m_n) * 255.0f) & 0xff;
                ulong col = 0xff000000 | ((c >> 1) << 16) | (c << 8) | (c >> 1);
                v[n].m_pos.x = f->m_v0.x;
                v[n].m_pos.y = f->m_v0.y;
                v[n].m_pos.z = f->m_v0.z;
                v[n].m_color = col;
                n++;
                v[n].m_pos.x = f->m_v1.x;
                v[n].m_pos.y = f->m_v1.y;
                v[n].m_pos.z = f->m_v1.z;
                v[n].m_color = col;
                n++;
                v[n].m_pos.x = f->m_v2.x;
                v[n].m_pos.y = f->m_v2.y;
                v[n].m_pos.z = f->m_v2.z;
                v[n].m_color = col;
                n++;
                if (n == DEVMAX) {
                    g_1036f8a0->DrawPrim(v, DEVMAX / 3, 0x42, 4, 0, 0, 0, 1);
                    n = 0;
                }
            }
        }
        g_1036f8a0->DrawPrim(v, n / 3, 0x42, 4, 0, 0, 0, 1);
        HeapFree(g_110cb9f0, 0, v);
    }
}

// logs.dll: debug drawing of the water collision faces.
#include <windows.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator+(c_Vector3 b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
};

struct s_vert {
    c_Vector3 pos;              // +0x00
    ulong color;                // +0x0c
};

class c_RenDev {
public:
#define V5(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4();
#define V10(a) V5(a##0) V5(a##1)
    V10(a) V10(b) V10(c) V10(d) V10(e)
    virtual void DrawPrim(s_vert *v, ulong n, ulong fvf, int type, int a, int b, int c, int d); // +0xc8
    V10(f) V10(g)
    virtual void SetState(int mode); // +0x11c
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3();
    virtual void SetTexture(int n); // +0x130
};

extern HANDLE g_110cb9f0;
extern c_RenDev *g_1036f8a0;

class c_COM_FaceOctTree {
public:
    void *m_root;               // +0x00
    c_cface *m_face;            // +0x04
    unsigned int m_n;           // +0x08

    c_cface *GetFace(ulong i); // 0x1003eda0
};

extern c_COM_FaceOctTree g_10269948;

int REN_sphere_visible(s_sphere *s); // 0x100e4610

static __forceinline float WAT_Light(c_Vector3 n)
{
    return ((n.x + n.y + n.z) * 0.57735056f + 1.0f) * 0.5f;
}

// FUNCTION: LOGS 0x10039e50
void WAT_DEV_Render_cfaces()
{
    if (g_10269948.m_n > 0) {
        s_vert *buf = (s_vert *)HeapAlloc(g_110cb9f0, 0, 0xfde6 * sizeof(s_vert));
        if (!buf)
            return;
        g_1036f8a0->SetTexture(0);
        g_1036f8a0->SetState(3);
        ulong k = 0;
        for (unsigned int i = 0; i < g_10269948.m_n; i++) {
            c_cface *f = g_10269948.GetFace(i);
            s_sphere s;
            s.m_pos = (f->m_v[0] + f->m_v[1] + f->m_v[2]) * 0.33333334f;
            s.m_r = 10.0f;
            if (REN_sphere_visible(&s)) {
                float l = WAT_Light(f->m_n);
                if (l < 0.0f)
                    l = 0.0f;
                ulong color = (unsigned char)(l * 255.0f);
                color |= 0xff000000 | ((color >> 1) << 16) | ((color >> 1) << 8);
                buf[k].pos.x = f->m_v[0].x;
                buf[k].pos.y = f->m_v[0].y;
                buf[k].pos.z = f->m_v[0].z;
                buf[k].color = color;
                k++;
                buf[k].pos.x = f->m_v[1].x;
                buf[k].pos.y = f->m_v[1].y;
                buf[k].pos.z = f->m_v[1].z;
                buf[k].color = color;
                k++;
                buf[k].pos.x = f->m_v[2].x;
                buf[k].pos.y = f->m_v[2].y;
                buf[k].pos.z = f->m_v[2].z;
                buf[k].color = color;
                k++;
                if (k == 0xfde6) {
                    g_1036f8a0->DrawPrim(buf, 0xfde6 / 3, 0x42, 4, 0, 0, 0, 1);
                    k = 0;
                }
            }
        }
        g_1036f8a0->DrawPrim(buf, k / 3, 0x42, 4, 0, 0, 0, 1);
        HeapFree(g_110cb9f0, 0, buf);
    }
}

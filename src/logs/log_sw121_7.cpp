// logs.dll: rendering of lens flares.
#include <math.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];
};

class c_POS {
public:
    int _00[3];
    c_Matrix m_mat;             // +0x0c

    void GetMatrix(c_Matrix *out); // 0x100087b0
};

struct s_FlareType {
    uint m_tex;                 // +0x00
    float m_04;                 // +0x04 u0
    float m_08;                 // +0x08 v0
    float m_0c;                 // +0x0c u1
    float m_10;                 // +0x10 v1
    ulong m_color;              // +0x14
    float m_18;                 // +0x18
    float m_1c;                 // +0x1c
};

struct s_COM_Flare {
    c_POS *m_pos;               // +0x00
    c_Vector3 m_vec;            // +0x04
    s_FlareType *m_type;        // +0x10
    ulong m_color;              // +0x14
    float m_18;                 // +0x18 size
    float m_1c;                 // +0x1c visible distance
    float m_time;               // +0x20
};

struct s_FlrVertex {            // 0x1c bytes
    float x, y, z, rhw;
    ulong color;
    float u, v;
};

class c_RenDev {
public:
#define V4(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
#define V64(n) V16(n##a) V16(n##b) V16(n##c) V16(n##d)
    V4(a) V4(b) V4(c) virtual void c0(); virtual void c1(); virtual void c2();
    virtual ulong GetHeight();                      // +0x3c
    V4(d) V4(e) V4(f)
    virtual c_Vector3 *GetCamPos();                 // +0x70
    V16(g) V4(h) virtual void h0(); virtual void h1();
    virtual void Draw(void *v, int n, ulong fvf, int prim, void *tex, int a, int b, int c); // +0xc8
    V64(i) V16(j) V4(k) virtual void k0(); virtual void k1(); virtual void k2();
    virtual void Project(uint n, c_Vector3 *pos, c_Vector3 *screen, float *vis, int a);      // +0x228
};

extern c_RenDev *g_1036f8a0;
extern s_COM_Flare *g_10f9b690[64];
extern void *g_10fa6260[8];
extern uint g_10fa6280;

static inline void Xform(c_Vector3 *out, c_Vector3 v, const c_Matrix *m)
{
    if (!m) {
        out->x = v.x;
        out->y = v.y;
        return;
    }
    float w = 1.0f / (m->m[11] * v.z + m->m[3] * v.x + m->m[7] * v.y + m->m[15]);
    out->x = (m->m[8] * v.z + m->m[0] * v.x + m->m[4] * v.y + m->m[12]) * w;
    out->y = (m->m[9] * v.z + m->m[1] * v.x + m->m[5] * v.y + m->m[13]) * w;
    out->z = (m->m[2] * v.x + m->m[6] * v.y + m->m[14] + m->m[10] * v.z) * w;
}

// STUB: LOGS 0x100e0b80 x87 order
void COM_FLRs_Render()
{
    c_Vector3 pos[64];
    c_Vector3 screen[64];
    float vis[64];
    float dist[64];
    s_COM_Flare *flares[64];
    s_FlrVertex verts[1000];
    if (!g_10fa6280)
        return;
    c_Vector3 cam = *g_1036f8a0->GetCamPos();
    uint n = 0;
    uint i;
    for (i = 0; i < g_10fa6280; i++) {
        c_POS *p = g_10f9b690[i]->m_pos;
        if (p) {
            c_Matrix tmp;
            p->GetMatrix(&tmp);
            const c_Matrix *m = &p->m_mat;
            if (m) {
                float w = 1.0f / m->m[15];
                pos[n].x = w * m->m[12];
                pos[n].y = w * m->m[13];
                pos[n].z = w * m->m[14];
            } else
                pos[n].x = pos[n].y = pos[n].z = 0.0f;
        } else
            pos[n] = g_10f9b690[i]->m_vec;
        s_COM_Flare *f = g_10f9b690[i];
        float dx = pos[n].x - cam.x;
        float dy = pos[n].y - cam.y;
        float dz = pos[n].z - cam.z;
        float d = (float)sqrt(dz * dz + dy * dy + dx * dx);
        if (d < f->m_1c) {
            dist[n] = d;
            flares[n] = f;
            n++;
        }
    }
    if (!n)
        return;
    g_1036f8a0->Project(n, pos, screen, vis, 0);
    float scale = (float)g_1036f8a0->GetHeight();
    for (i = 0; i < n; i++) {
        s_COM_Flare *f = flares[i];
        float size = scale * f->m_18;
        verts[0].x = 0.0f;
        verts[0].y = 0.0f;
        verts[0].z = screen[i].z;
        verts[0].rhw = vis[i];
        ulong c = f->m_color;
        ulong a = (ulong)(int)((1.0f - dist[i] / f->m_1c) * (int)(c >> 24));
        verts[0].color = (a << 24) + (c & 0xffffff);
        verts[5] = verts[0];
        verts[2] = verts[0];
        verts[1] = verts[0];
        verts[0].u = f->m_type->m_04;
        verts[0].v = f->m_type->m_08;
        verts[0].x = -size;
        verts[0].y = -size;
        verts[1].x += size;
        verts[1].y -= size;
        verts[1].u = f->m_type->m_0c;
        verts[2].x -= size;
        verts[1].v = f->m_type->m_08;
        verts[2].y += size;
        verts[2].u = f->m_type->m_04;
        verts[2].v = f->m_type->m_10;
        verts[3] = verts[2];
        verts[4] = verts[1];
        verts[5].x += size;
        verts[5].y += size;
        verts[5].u = f->m_type->m_0c;
        verts[5].v = f->m_type->m_10;
        c_Vector3 dir;
        dir.x = pos[i].x - cam.x;
        dir.y = pos[i].y - cam.y;
        dir.z = pos[i].z - cam.z;
        float ang = (float)atan2(dir.x, dir.y);
        c_Matrix rot;
        memset(&rot, 0, sizeof(rot));
        float co = (float)cos(ang);
        float si = (float)sin(ang);
        rot.m[0] = co;
        rot.m[1] = -si;
        rot.m[4] = si;
        rot.m[5] = co;
        rot.m[10] = 1.0f;
        rot.m[15] = 1.0f;
        for (int k = 0; k < 6; k++) {
            c_Vector3 v, r;
            v.x = verts[k].x;
            v.y = verts[k].y;
            v.z = 0.0f;
            Xform(&r, v, &rot);
            verts[k].x = r.x + screen[i].x;
            verts[k].y = r.y + screen[i].y;
        }
        g_1036f8a0->Draw(verts, 2, 0x144, 4, g_10fa6260[f->m_type->m_tex], 7, 1, 1);
    }
}

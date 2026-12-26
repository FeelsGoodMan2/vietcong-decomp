// logs.dll: drawing the render buffer.
#include <math.h>

typedef unsigned long ulong;

struct s_NOD;
struct s_RenDummy;
struct s_RenderBuffer_nod_iske { int _00[2]; };

struct s_Fog {
    ulong m_color;
    float m_start;
    float m_end;
};

struct I3D_CameraProp {
    float _00[5];
    float m_near;               // +0x14
};

#define V(n) virtual void v##n();
#define V4(n) V(n##0) V(n##1) V(n##2) V(n##3)
#define V16(n) V4(n##0) V4(n##1) V4(n##2) V4(n##3)
class c_RenDev {
public:
    V16(a)                                              // 0x00
    V4(b) V4(c) V(d0) V(d1) V(d2)                       // 0x40
    virtual void SetCamera(I3D_CameraProp *p);          // +0x6c
    virtual I3D_CameraProp *GetCamera();                // +0x70
    V(e0) V(e1) V(e2) V4(f) V4(g) V4(h) V4(i) V(j0) V(j1) V(j2) // 0x74
    virtual int IsReady();                              // +0xcc
    V16(k) V4(l) V4(m) V4(n)                            // 0xd0
    virtual void SetFog(int on);                        // +0x140
    virtual void SetFogParams(s_Fog *f);                // +0x144
};

class c_RenObj {
public:
    virtual void V0();
    virtual void Draw(int sub, int pass);
};

struct s_RenNode {
    s_RenNode *m_parent;        // +0x00
    int _04[21];
    int m_58;                   // +0x58
};

class c_RenNodObj : public c_RenObj {
public:
    int m_04;                   // +0x04
    s_RenNode *m_node;          // +0x08
};

struct s_RenEntry {
    int _00;
    c_RenObj *m_obj;            // +0x04
    float m_dist;               // +0x08
    int m_sub;                  // +0x0c
};

struct s_RenSpecial { int _00[9]; };

struct s_RenCam {
    char _00[0xe58];
    ulong m_color;              // +0xe58
    float m_s0, m_e0;           // +0xe5c
    float m_s1, m_e1;           // +0xe64
};

void COM_EXCP_SetProc(ulong i, ulong v);
void COM_PROF2_Begin(ulong i);
void COM_PROF2_End(ulong i);
void REN_Render_Nod_Iske(s_RenderBuffer_nod_iske *buf, ulong mode);
void LOG_100e59a0(s_RenDummy *d); // 0x100e59a0
void LOG_10055b90(); // 0x10055b90

extern c_RenDev *g_1036f8a0;
extern struct I3D_CameraProp g_10ff0a10;
#define g_10ff0a4c (*(s_RenCam **)((char *)&g_10ff0a10 + 0x3c))
extern ulong g_10fa6a10;
extern struct s_COM_SceneLightFog g_10fa6a18;
#define g_10fa6a18 (*(int *)&g_10fa6a18)
#define g_10fa6a1c (*(int *)((char *)&g_10fa6a18 + 0x4))
#define g_10fa6a20 (*(ulong *)((char *)&g_10fa6a18 + 0x8))
#define g_10fa6a24 (*(float *)((char *)&g_10fa6a18 + 0xc))
#define g_10fa6a28 (*(float *)((char *)&g_10fa6a18 + 0x10))
#define g_10fa6a2c (*(float *)((char *)&g_10fa6a18 + 0x14))
#define g_10fa6a30 (*(float *)((char *)&g_10fa6a18 + 0x18))
#define g_10fa6a3c (*(float *)((char *)&g_10fa6a18 + 0x24))
#define g_10fa6a40 (*(float *)((char *)&g_10fa6a18 + 0x28))
extern int g_10fe6dc8;
extern float g_10ff3488;
extern float g_10ff34a4;
extern unsigned long g_110ce808;
extern void (*g_1018f094)(s_NOD *, int, void *);

class c_RenBuffer {
public:
    int _00[3];
    int m_0c;                   // +0x0c
    unsigned int m_10;          // +0x10
    int m_14;
    s_RenEntry *m_18;           // +0x18
    int m_1c;
    unsigned int m_20;          // +0x20
    int m_24;
    unsigned int m_28;          // +0x28
    s_RenEntry *m_2c;           // +0x2c
    s_RenEntry **m_30;          // +0x30
    unsigned int m_34;          // +0x34
    int m_38;
    s_RenderBuffer_nod_iske *m_3c; // +0x3c
    int m_40[2];
    s_RenSpecial *m_48;         // +0x48
    int _4c[12];
    int m_7c;                   // +0x7c

    void Render();
};

static inline s_RenNode *RenFlagged(s_RenNode *p)
{
    if (!(p->m_58 & 0x8000000)) {
        do
            p = p->m_parent;
        while (p && !(p->m_58 & 0x8000000));
    }
    return p;
}

// STUB: LOGS 0x100e5480 complete logic; registers and stack slots
void c_RenBuffer::Render()
{
    COM_EXCP_SetProc(0, 0x465b);
    if (!g_1036f8a0->IsReady())
        return;

    s_Fog f;
    unsigned int i;
    if (m_20 > 0) {
        int fog = 0;
        if (g_10ff0a4c) {
            g_1036f8a0->SetFog(1);
            f.m_color = g_10ff0a4c->m_color;
            f.m_start = g_10ff0a4c->m_s1;
            f.m_end = g_10ff0a4c->m_e1;
            g_1036f8a0->SetFogParams(&f);
            fog = 1;
        } else {
            COM_EXCP_SetProc(0, 0x465c);
            if (g_10fa6a1c) {
                g_1036f8a0->SetFog(1);
                f.m_color = g_10fa6a10;
                f.m_start = g_10fa6a2c;
                f.m_end = g_10fa6a30;
                f.m_start *= g_10fa6a40;
                f.m_end *= g_10fa6a40;
                g_1036f8a0->SetFogParams(&f);
                fog = 1;
            } else {
                g_1036f8a0->SetFog(0);
            }
            COM_EXCP_SetProc(0, 0x465d);
        }
        COM_EXCP_SetProc(0, 0x465e);
        if (fog == 1) {
            for (i = 0; i < m_20; i++) {
                if (!RenFlagged(((c_RenNodObj *)m_18[i].m_obj)->m_node)) {
                    if (!fog) {
                        g_1036f8a0->SetFog(1);
                        fog = 1;
                    }
                } else if (fog == 1) {
                    g_1036f8a0->SetFog(0);
                    fog = 0;
                }
                m_18[i].m_obj->Draw(m_18[i].m_sub, 3);
            }
        } else {
            for (i = 0; i < m_20; i++)
                m_18[i].m_obj->Draw(m_18[i].m_sub, 3);
        }
        COM_EXCP_SetProc(0, 0x2bfb8);
    }

    COM_EXCP_SetProc(0, 0x465c);
    if (g_10ff0a4c) {
        g_1036f8a0->SetFog(1);
        f.m_color = g_10ff0a4c->m_color;
        f.m_start = g_10ff0a4c->m_s0;
        f.m_end = g_10ff0a4c->m_e0;
        g_1036f8a0->SetFogParams(&f);
    } else if (g_10fa6a18) {
        g_1036f8a0->SetFog(1);
        f.m_color = g_10fa6a20;
        f.m_start = g_10fa6a24;
        f.m_end = g_10fa6a28;
        f.m_start *= g_10fa6a3c;
        f.m_end *= g_10fa6a3c;
        g_1036f8a0->SetFogParams(&f);
    } else {
        g_1036f8a0->SetFog(0);
    }
    COM_EXCP_SetProc(0, 0x465d);

    for (i = 0; i < m_10; i++) {
        s_RenEntry *it = m_30[i];
        if (it->m_obj)
            it->m_obj->Draw(it->m_sub, 0);
        else
            LOG_100e59a0((s_RenDummy *)&m_48[it->m_sub]);
    }

    if (m_28) {
        g_1036f8a0->SetFog(0);
        I3D_CameraProp *cam = g_1036f8a0->GetCamera();
        float z = m_2c->m_dist + 10.0f;
        if (z > cam->m_near) {
            float old = cam->m_near;
            cam->m_near = z;
            g_1036f8a0->SetCamera(cam);
            for (i = 0; i < m_28; i++)
                m_2c[i].m_obj->Draw(m_2c[i].m_sub, 0);
            cam->m_near = old;
            g_1036f8a0->SetCamera(cam);
        } else {
            for (i = 0; i < m_28; i++)
                m_2c[i].m_obj->Draw(m_2c[i].m_sub, 0);
        }
    }

    g_1018f094(0, 0xb, 0);
    COM_EXCP_SetProc(0, 0x2bfad);
    COM_PROF2_Begin(8);
    for (i = 0; i < m_34; i++)
        REN_Render_Nod_Iske(&m_3c[i], 0);
    COM_EXCP_SetProc(0, 0x465f);
    COM_PROF2_End(8);
    g_1018f094(0, 7, 0);
    if (g_10fe6dc8)
        LOG_10055b90();
    if (g_110ce808 == 0x27 || fmod(g_10ff34a4, 0.9) < 0.4 || g_10ff34a4 < g_10ff3488)
        g_1018f094(0, 9, 0);
    COM_EXCP_SetProc(0, 0x4660);

    for (i = m_10; i < (unsigned int)(m_0c - m_7c); i++) {
        s_RenEntry *it = m_30[i];
        if (it->m_obj)
            it->m_obj->Draw(it->m_sub, 0);
        else
            LOG_100e59a0((s_RenDummy *)&m_48[it->m_sub]);
    }
    g_1018f094(0, 0xa, 0);
    COM_EXCP_SetProc(0, 0x4663);
}

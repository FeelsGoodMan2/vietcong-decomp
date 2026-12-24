// Swarm 78: editor gizmo of a camera: view pyramid and local axes.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_GAM_mtx4 {
public:
    float m[16];
    void SetTranslate(const c_Vector3 *v);          // 0x10031f00
    c_GAM_mtx4 &operator*=(const c_GAM_mtx4 &b);    // 0x10031e70
};

struct s_GAM_camObj {
    int m_0;
    c_Vector3 m_4;              // position
    c_Vector3 m_10;             // direction
    c_Vector3 m_1c;             // up
    float m_28;                 // field of view
};

struct s_GAM_vtxC {
    float x, y, z;
    unsigned long col;
    void Set(float px, float py, float pz, unsigned long c)
    {
        x = px;
        y = py;
        z = pz;
        col = c;
    }
};

class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int type, int tex, int a, int b, int c); // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual void V59(); virtual void V60(); virtual void V61(); virtual void V62();
    virtual void V63(); virtual void V64(); virtual void V65(); virtual void V66();
    virtual void V67(); virtual void V68(); virtual void V69(); virtual void V70();
    virtual void Set11c(int v);     // +0x11c
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void SetWorld(c_GAM_mtx4 *m); // +0x130
};
extern c_GAM_drv7 *g_1077748c;

// STUB: GAME 0x100317f0 vertex store scheduling, logic verified symbolically
void GAM_DrawCamGizmo(float size, s_GAM_camObj *cam, unsigned long color)
{
    c_GAM_mtx4 m;
    memset(&m, 0, sizeof m);
    s_GAM_camObj c = *cam;
    c_Vector3 side;
    side.x = c.m_1c.z * c.m_10.y - c.m_1c.y * c.m_10.z;
    side.y = c.m_1c.x * c.m_10.z - c.m_10.x * c.m_1c.z;
    side.z = c.m_10.x * c.m_1c.y - c.m_1c.x * c.m_10.y;
    float d = size / (float)tan((3.14159274f - c.m_28 * 0.5f) * 0.5f);
    m.m[0] = side.x;
    m.m[1] = side.y;
    m.m[2] = side.z;
    m.m[4] = c.m_10.x;
    m.m[5] = c.m_10.y;
    m.m[6] = c.m_10.z;
    m.m[8] = c.m_1c.x;
    m.m[9] = c.m_1c.y;
    m.m[10] = c.m_1c.z;
    m.m[15] = 1.0f;
    c_GAM_mtx4 t;
    t.SetTranslate(&c.m_4);
    m *= t;

    g_1077748c->SetWorld(&m);
    g_1077748c->Set11c(1);

    s_GAM_vtxC v[16];
    v[0].Set(0.0f, 0.0f, 0.0f, color);
    v[1].Set(d, size, d, color);
    v[2].Set(-d, size, d, color);
    v[3].Set(-d, size, -d, color);
    v[4].Set(d, size, -d, color);
    v[5].Set(d, size, d, color);
    g_1077748c->Draw(v, 4, 0x42, 6, 0, 6, 1, 1);

    v[0].Set(d, size, d, color);
    v[1].Set(-d, size, d, color);
    v[2].Set(-d, size, -d, color);
    v[3].Set(-d, size, -d, color);
    v[4].Set(d, size, -d, color);
    v[5].Set(d, size, d, color);
    g_1077748c->Draw(v, 2, 0x42, 4, 0, 6, 1, 1);

    color |= 0xff000000;
    v[0].Set(0.0f, 0.0f, 0.0f, color);
    v[1].Set(d, size, d, color);
    v[2].Set(0.0f, 0.0f, 0.0f, color);
    v[3].Set(-d, size, d, color);
    v[4].Set(0.0f, 0.0f, 0.0f, color);
    v[5].Set(-d, size, -d, color);
    v[6].Set(0.0f, 0.0f, 0.0f, color);
    v[7].Set(d, size, -d, color);
    v[8].Set(d, size, -d, color);
    v[9].Set(-d, size, -d, color);
    v[10].Set(-d, size, -d, color);
    v[11].Set(-d, size, d, color);
    v[12].Set(-d, size, d, color);
    v[13].Set(d, size, d, color);
    v[14].Set(d, size, d, color);
    v[15].Set(d, size, -d, color);
    g_1077748c->Draw(v, 8, 0x42, 2, 0, 6, 1, 1);

    v[0].Set(0.0f, 0.0f, 0.0f, 0xff00ff00);
    v[1].Set(0.0f, 0.5f, 0.0f, 0xff00ff00);
    v[2].Set(0.0f, 0.0f, 0.0f, 0xff0000ff);
    v[3].Set(0.0f, 0.0f, 0.5f, 0xff0000ff);
    v[4].Set(0.0f, 0.0f, 0.0f, 0xffff0000);
    v[5].Set(0.5f, 0.0f, 0.0f, 0xffff0000);
    g_1077748c->Draw(v, 3, 0x42, 2, 0, 6, 1, 1);
}

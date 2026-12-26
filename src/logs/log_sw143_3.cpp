// logs.dll: debug drawing of the node hierarchy.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};

class c_Matrix {
public:
    float m[4][4];
    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

class c_POS {
public:
    int _00[3];
    c_Matrix m_mat;             // +0x0c
    c_Matrix GetMatrix(); // 0x100087b0

    c_Matrix *Update()
    {
        GetMatrix();
        return &m_mat;
    }
};

class c_RenDev {
public:
#define V8(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7();
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5)
    virtual void a0(); virtual void a1();
    virtual void Draw(void *verts, int count, int fvf, int type, int a, int b, int c, int d);  // +0xc8
    V8(6) V8(7) V8(8)
    virtual void b0();
    virtual void SetWorld(c_Matrix *m);     // +0x130
};

struct s_DrawVert {
    c_Vector3 m_pos;
    unsigned long col;
};

extern c_RenDev *g_1036f8a0;

c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0
c_Matrix LOG_1000ded0(float a); // 0x1000ded0

static __forceinline c_Matrix MatIdentity()
{
    c_Matrix m;
    memset(&m, 0, sizeof(c_Matrix));
    for (int i = 0; i < 4; i++)
        m.m[i][i] = 1.0f;
    return m;
}

// rotation about x (0x1000ded0 is the one about z)
static __forceinline c_Matrix RotX(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    c_Matrix r = MatIdentity();
    r.m[1][1] = c;
    r.m[2][2] = c;
    r.m[1][2] = -s;
    r.m[2][1] = s;
    return r;
}

static __forceinline c_Vector3 MatPos(c_Matrix *m)
{
    c_Vector3 r;
    if (!m) {
        r.x = 0;
        r.y = 0;
        r.z = 0;
    } else {
        float w = 1.0f / m->m[3][3];
        r.x = m->m[3][0] * w;
        r.y = m->m[3][1] * w;
        r.z = m->m[3][2] * w;
    }
    return r;
}

static __forceinline c_Vector3 PosOf(c_POS *p)
{
    c_Vector3 r;
    if (p)
        r = MatPos(p->Update());
    else {
        r.x = 0;
        r.y = 0;
        r.z = 0;
    }
    return r;
}

// inlined copy of 0x10005de0
static __forceinline c_Vector3 Trans(const c_Vector3 &v, c_Matrix *m)
{
    c_Vector3 r;
    if (!m) {
        r = v;
        return r;
    }
    float w = 1.0f / (m->m[2][3] * v.z + m->m[0][3] * v.x + m->m[1][3] * v.y + m->m[3][3]);
    r.x = (m->m[2][0] * v.z + m->m[0][0] * v.x + m->m[1][0] * v.y + m->m[3][0]) * w;
    r.y = (m->m[2][1] * v.z + m->m[0][1] * v.x + m->m[1][1] * v.y + m->m[3][1]) * w;
    r.z = (m->m[2][2] * v.z + m->m[0][2] * v.x + m->m[1][2] * v.y + m->m[3][2]) * w;
    return r;
}

static __forceinline c_Vector3 Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// pyramid with its base at a and its tip at b
// STUB: LOGS 0x1000d650 vector temporaries
void LOG_1000d650(void *a, void *b, float size)
{
    c_Vector3 p0 = PosOf((c_POS *)a);
    c_Vector3 p1 = PosOf((c_POS *)b);
    float dx = p1.x - p0.x;
    float dy = p1.y - p0.y;
    float az = (float)atan2(dx, dy);
    float dz = p1.z - p0.z;
    c_Matrix m;
    m = LOG_10005920(LOG_1000ded0(az), RotX(-(float)atan2(dz, sqrt(dy * dy + dx * dx))));
    c_Vector3 v(0, 0, 0);
    v.x = size;
    v.z = size;
    c_Vector3 q0 = Add(Trans(v, &m), p0);
    v = c_Vector3(0, 0, 0);
    v.z = size;
    v.x = -size;
    c_Vector3 q1 = Add(Trans(v, &m), p0);
    v = c_Vector3(0, 0, 0);
    v.x = size;
    v.z = -size;
    c_Vector3 q2 = Add(Trans(v, &m), p0);
    v = c_Vector3(0, 0, 0);
    v.x = -size;
    v.z = -size;
    c_Vector3 q3 = Add(LOG_10005de0(&v, &m.m[0][0]), p0);
    s_DrawVert t[18];
    t[0].m_pos = p1;
    t[1].m_pos = q0;
    t[2].m_pos = q1;
    t[3].m_pos = p1;
    t[4].m_pos = q1;
    t[5].m_pos = q3;
    t[6].m_pos = p1;
    t[7].m_pos = q3;
    t[8].m_pos = q2;
    t[9].m_pos = p1;
    t[10].m_pos = q2;
    t[11].m_pos = q0;
    t[12].m_pos = q1;
    t[13].m_pos = q0;
    t[14].m_pos = q2;
    t[15].m_pos = q3;
    t[16].m_pos = q1;
    t[17].m_pos = q2;
    for (int i = 0; i < 18; i++)
        t[i].col = 0xffff0000;
    g_1036f8a0->SetWorld(0);
    g_1036f8a0->Draw(t, 6, 0x42, 4, 0, 0, 1, 1);
}

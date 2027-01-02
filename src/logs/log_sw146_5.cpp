// logs.dll: debug drawing of the collision design areas (portal system, called back from the renderer)

typedef unsigned long ulong;

class c_Matrix;

struct s_SPO_vtx {
    float x, y, z, rhw;
    ulong c;
};

// point of an area outline, ring
struct s_SPO_pt {
    float x, z;
    int _8;
    s_SPO_pt *m_next;           // +0x0c
};

// area: bounds, outline, next
struct s_SPO_area {
    float m_r[4];
    int _10[2];
    s_SPO_pt *m_pts;            // +0x18
    s_SPO_area *m_next;         // +0x1c
};

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6();
    virtual void Begin();                   // +0x1c
    virtual void End();                     // +0x20
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual ulong GetWidth(); // +0x3c
    virtual ulong GetHeight(); // +0x40
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void Print(void *s, int n, int a, int b, int c, int d, int e, int f); // +0xc8
    virtual void w51(); virtual void w52(); virtual void w53(); virtual void w54(); virtual void w55(); virtual void w56();
    virtual void w57(); virtual void w58(); virtual void w59(); virtual void w60(); virtual void w61(); virtual void w62();
    virtual void w63(); virtual void w64(); virtual void w65(); virtual void w66(); virtual void w67(); virtual void w68();
    virtual void w69(); virtual void w70();
    virtual void SetA(int a);               // +0x11c
    virtual int GetA();
    virtual void w73(); virtual void w74(); virtual void w75();
    virtual void SetWorld(c_Matrix *m);     // +0x130
    virtual void w77();
    virtual void SetCull(int a);            // +0x138
};

extern c_RenDev *g_1036f8a0;

void LOG_100fee60(float *r, ulong c); // 0x100fee60

static __forceinline void Screen(s_SPO_vtx &v, const s_SPO_pt *p, ulong c)
{
    v.x = (p->x + 1.0f) * (g_1036f8a0->GetWidth() >> 1);
    v.y = (1.0f - p->z) * (g_1036f8a0->GetHeight() >> 1);
    v.z = 0;
    v.rhw = 1.0f;
    v.c = c;
}

// outline filled as a fan, its edges in white, then the box around it
static __forceinline void DrawArea(s_SPO_area *a, ulong fill)
{
    s_SPO_pt *first = a->m_pts;
    g_1036f8a0->SetWorld(0);
    g_1036f8a0->SetCull(3);
    g_1036f8a0->SetA(1);
    g_1036f8a0->Begin();
    s_SPO_vtx v[3];
    Screen(v[0], first, fill);
    s_SPO_pt *p = first->m_next;
    Screen(v[1], p, fill);
    p = p->m_next;
    do {
        Screen(v[2], p, fill);
        g_1036f8a0->Print(v, 1, 0x44, 4, 0, 6, 0, 1);
        v[1] = v[2];
        p = p->m_next;
    } while (p != first);
    Screen(v[0], first, 0xffffff);
    do {
        p = p->m_next;
        Screen(v[1], p, 0xffffff);
        g_1036f8a0->Print(v, 1, 0x44, 2, 0, 6, 0, 1);
        v[0] = v[1];
    } while (p != first);
    g_1036f8a0->End();
}

// outline filled as a fan, its edges in white
static __forceinline void DrawOutline(s_SPO_pt *first, ulong fill)
{
    s_SPO_vtx v[3];
    s_SPO_pt *p;
    g_1036f8a0->SetWorld(0);
    g_1036f8a0->SetCull(3);
    g_1036f8a0->SetA(1);
    g_1036f8a0->Begin();
    p = first;
    Screen(v[0], p, fill);
    p = p->m_next;
    Screen(v[1], p, fill);
    p = p->m_next;
    do {
        Screen(v[2], p, fill);
        g_1036f8a0->Print(v, 1, 0x44, 4, 0, 6, 0, 1);
        v[1] = v[2];
        p = p->m_next;
    } while (p != first);
    Screen(v[0], first, 0xffffff);
    do {
        p = p->m_next;
        Screen(v[1], p, 0xffffff);
        g_1036f8a0->Print(v, 1, 0x44, 2, 0, 6, 0, 1);
        v[0] = v[1];
    } while (p != first);
    g_1036f8a0->End();
}

// FUNCTION: LOGS 0x100feb20
void LOG_100feb20(s_SPO_area *a)
{
    s_SPO_area *r = a;
    while (r) {
        DrawOutline(r->m_pts, 0x5500ff00);
        LOG_100fee60(r->m_r, 0xff);
        r = r->m_next;
    }
}

// FUNCTION: LOGS 0x100ff090
void LOG_100ff090(s_SPO_area *a)
{
    s_SPO_area *r = a;
    while (r) {
        DrawOutline(r->m_pts, 0x554b4b96);
        LOG_100fee60(r->m_r, 0xffffff);
        r = r->m_next;
    }
}

// FUNCTION: LOGS 0x100ff3d0
void LOG_100ff3d0(s_SPO_area *a)
{
    s_SPO_area *r = a;
    while (r) {
        DrawOutline(r->m_pts, 0x55ffff00);
        LOG_100fee60(r->m_r, 0xff);
        r = r->m_next;
    }
}

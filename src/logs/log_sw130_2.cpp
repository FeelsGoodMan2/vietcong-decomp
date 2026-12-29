// logs.dll: light map viewer, wire frame of the view, lights, face picking and keyboard control of the camera.
#include <windows.h>
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

static inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline c_Vector3 operator*(c_Vector3 a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

class c_Matrix {
public:
    float m[16];
    c_Matrix() {}
};

struct s_LineBmp {
    int _00[2];
    unsigned char *m_bits;      // +0x08
    unsigned int m_size;        // +0x0c
};

struct s_Item {
    ulong m_flags;              // +0x00
    int _04[13];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[9];
    c_Vector3 m_n0;             // +0x80  normal in the first corner
    c_Vector3 m_n1;             // +0x8c  relative to m_n0
    c_Vector3 m_n2;             // +0x98  relative to m_n0
    c_Vector3 m_na;             // +0xa4  mean normal
    c_Vector3 m_nf;             // +0xb0  face normal
    c_Vector3 m_v[3];           // +0xbc  screen place of the corners
};

struct s_ItemIter {
    int m_state;                // +0x00
    unsigned int m_idx;         // +0x04
    unsigned int m_flags;       // +0x08
};

struct s_LMV_cam {
    int m_0;                    // +0x00
    c_Vector3 m_pos;            // +0x04
    c_Vector3 m_dir;            // +0x10  length m_dist
    float m_dist;               // +0x1c
};

struct s_LMV_app {
    HWND m_hwnd;                // +0x00
    s_LMV_cam m_cam;            // +0x04
    int _24[2];
    ulong m_flags;              // +0x2c
    int _30[6];
    float m_48;                 // +0x48  half of the width
    float m_4c;                 // +0x4c  half of the height
    float m_near;               // +0x50
    float m_54;                 // +0x54  speed of the camera
    float m_58;                 // +0x58  length of the drawn normals
    c_Matrix m_5c;              // +0x5c  world to screen
    s_LineBmp *m_9c;            // +0x9c
    int _a0;
    float m_zMin;               // +0xa4
    float m_zMax;               // +0xa8
    int m_first;                // +0xac
    int _b0[4];
    c_Matrix m_c0;              // +0xc0  projection
};

struct s_LM_light {
    int _00[20];
    c_Vector3 m_pos;            // +0x50
    int _5c[6];
};

struct s_LMG_app {
    int _00[25];
    unsigned int m_nObj;        // +0x64
    s_LM_light *m_obj;          // +0x68
    int _6c[10];
    c_Vector3 m_94;             // +0x94
};

extern s_LMG_app *g_10372924;
extern s_LMV_app *g_10372930;

void LOG_10085ec0(s_LineBmp *bm, const float *a, const float *c, unsigned int color); // 0x10085ec0
s_Item *LOG_10086880(s_ItemIter *it, unsigned int flags); // 0x10086880
s_Item *LOG_10086980(s_ItemIter *it); // 0x10086980
void LOG_1008e730(c_Matrix *a, c_Matrix *b, c_Matrix *r); // 0x1008e730

static __forceinline void Project(c_Vector3 *o, const c_Matrix *m, const c_Vector3 &v)
{
    float w = 1.0f / (v.x * m->m[3] + v.y * m->m[7] + v.z * m->m[11] + m->m[15]);
    o->x = (v.x * m->m[0] + v.z * m->m[8] + v.y * m->m[4] + m->m[12]) * w;
    o->y = (v.x * m->m[1] + v.z * m->m[9] + v.y * m->m[5] + m->m[13]) * w;
    o->z = (v.z * m->m[10] + v.y * m->m[6] + v.x * m->m[2] + m->m[14]) * w;
}

static __forceinline void Line(const c_Vector3 &a, const c_Vector3 &b, unsigned int color)
{
    LOG_10085ec0(g_10372930->m_9c, &a.x, &b.x, color);
}

// Draws one triangle and, as chosen in the window, its normals.
// STUB: LOGS 0x1008a4b0 x87 scheduling of the projections
void LOG_1008a4b0(s_Item *f, unsigned int color, const c_Matrix *m)
{
    float zNear = g_10372930->m_near;
    c_Vector3 p1 = f->m_pos + f->m_e1;
    c_Vector3 p2 = f->m_pos + f->m_e2;
    c_Vector3 *v0 = &f->m_v[0];
    c_Vector3 *v1 = &f->m_v[1];
    c_Vector3 *v2 = &f->m_v[2];
    Project(v0, m, f->m_pos);
    Project(v1, m, p1);
    Project(v2, m, p2);
    float right = g_10372930->m_48;
    float left = -g_10372930->m_48;
    float top = -g_10372930->m_4c;
    float bottom = g_10372930->m_4c;
    f->m_flags &= ~0x20;
    if (v0->x < left || v1->x < left || v2->x < left)
        return;
    if (v0->y < top || v1->y < top || v2->y < top)
        return;
    if (v0->x > right || v1->x > right || v2->x > right)
        return;
    if (v0->y > bottom || v1->y > bottom || v2->y > bottom)
        return;
    if (v0->z <= zNear || v1->z <= zNear || v2->z <= zNear)
        return;
    if (v0->z >= 1.5f || v1->z >= 1.5f || v2->z >= 1.5f)
        return;
    if ((g_10372930->m_flags & 0x100) &&
        (v2->y - v0->y) * (v1->x - v0->x) - (v1->y - v0->y) * (v2->x - v0->x) >= 0.0f)
        return;
    if (g_10372930->m_first) {
        g_10372930->m_zMax = v0->z;
        g_10372930->m_zMin = g_10372930->m_zMax;
        g_10372930->m_first = 0;
    }
    if (v0->z > g_10372930->m_zMax)
        g_10372930->m_zMax = v0->z;
    if (v1->z > g_10372930->m_zMax)
        g_10372930->m_zMax = v1->z;
    if (v2->z > g_10372930->m_zMax)
        g_10372930->m_zMax = v2->z;
    if (v0->z < g_10372930->m_zMin)
        g_10372930->m_zMin = v0->z;
    if (v1->z < g_10372930->m_zMin)
        g_10372930->m_zMin = v1->z;
    if (v2->z < g_10372930->m_zMin)
        g_10372930->m_zMin = v2->z;
    f->m_flags |= 0x20;
    Line(*v0, *v1, color);
    Line(*v1, *v2, color);
    Line(*v2, *v0, color);
    if (!(f->m_flags & 0x10))
        return;
    c_Vector3 mid;              // middle of the triangle
    c_Vector3 smid;             // and its place on the screen
    c_Vector3 e;
    if ((g_10372930->m_flags & 0x14) || (f->m_flags & 8)) {
        mid = (p1 + f->m_pos + p2) * 0.33333334f;
        Project(&smid, m, mid);
    }
    if (g_10372930->m_flags & 4) {
        Project(&e, m, mid + f->m_na * g_10372930->m_58);
        Line(smid, e, 0xffff00);
        Project(&e, m, mid + f->m_nf * g_10372930->m_58);
        Line(smid, e, 0xffffff);
    }
    if (g_10372930->m_flags & 0x10) {
        c_Vector3 d = g_10372924->m_94;
        float l = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (l > 0.0f) {
            float s = 1.0f / l;
            d.x *= s;
            d.y *= s;
            d.z *= s;
        }
        Project(&e, m, mid - d * g_10372930->m_58);
        Line(smid, e, 0xffff);
    }
    if (g_10372930->m_flags & 8) {
        Project(&e, m, f->m_pos + f->m_n0 * g_10372930->m_58);
        Line(*v0, e, 0xff00ff);
        Project(&e, m, p1 + (f->m_n0 + f->m_n1) * g_10372930->m_58);
        Line(*v1, e, 0xff00ff);
        Project(&e, m, p2 + (f->m_n0 + f->m_n2) * g_10372930->m_58);
        Line(*v2, e, 0xff00ff);
    }
}

static __forceinline float Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static __forceinline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.z * b.y - a.y * b.z;
    r.y = a.x * b.z - a.z * b.x;
    r.z = a.y * b.x - a.x * b.y;
    return r;
}

// Is the point p inside the triangle as it was drawn?
// STUB: LOGS 0x1008b220 x87 scheduling of the projections
int LOG_1008b220(s_Item *f, const c_Matrix *m, POINT *p)
{
    if (!(f->m_flags & 0x20))
        return 0;
    c_Vector3 pt;
    pt.x = (float)p->x;
    pt.y = (float)p->y;
    pt.z = 0.0f;
    c_Vector3 p1 = f->m_pos + f->m_e1;
    c_Vector3 p2 = f->m_pos + f->m_e2;
    c_Vector3 v0, v1, v2;
    Project(&v0, m, f->m_pos);
    Project(&v1, m, p1);
    Project(&v2, m, p2);
    v0.z = 0.0f;
    v1.z = 0.0f;
    v2.z = 0.0f;
    c_Vector3 c0 = Cross(v1 - v0, pt - v0);
    c_Vector3 c1 = Cross(v2 - v1, pt - v1);
    c_Vector3 c2 = Cross(v0 - v2, pt - v2);
    if (Dot(c1, c0) < 0.0f)
        return 0;
    if (Dot(c2, c1) < 0.0f)
        return 0;
    if (Dot(c2, c0) < 0.0f)
        return 0;
    return 1;
}

// Draws a cross in the place of every light.
// STUB: LOGS 0x1008b520 x87 scheduling of the projection
void LOG_1008b520(const c_Matrix *m)
{
    float right = g_10372930->m_48;
    float left = -g_10372930->m_48;
    float bottom = g_10372930->m_4c;
    float top = -g_10372930->m_4c;
    float zNear = g_10372930->m_near;
    for (unsigned int i = 0; i < g_10372924->m_nObj; i++) {
        s_LM_light *l = &g_10372924->m_obj[i];
        c_Vector3 p;
        Project(&p, m, l->m_pos);
        if (p.x < left || p.y < top || p.z >= 1.5f || p.x > right || p.y > bottom || p.z <= zNear)
            continue;
        c_Vector3 a, b;
        a = p;
        a.x = p.x - 6.0f;
        b = p;
        b.x = p.x + 6.0f;
        Line(a, b, 0xffff);
        a = p;
        a.y = p.y - 6.0f;
        b = p;
        b.y = p.y + 6.0f;
        Line(a, b, 0xffff);
    }
}

static __forceinline void RotZ(c_Matrix *m, float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    memset(m, 0, sizeof(*m));
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[0] = c;
    m->m[4] = s;
    m->m[5] = c;
    m->m[1] = -s;
}

static __forceinline void RotZ(c_Matrix *m, double a)
{
    float s = (float)sin(a);
    float c = (float)cos(a);
    memset(m, 0, sizeof(*m));
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[0] = c;
    m->m[4] = s;
    m->m[5] = c;
    m->m[1] = -s;
}

static __forceinline void RotX(c_Matrix *m, double a)
{
    float s = (float)sin(a);
    float c = (float)cos(a);
    memset(m, 0, sizeof(*m));
    m->m[15] = 1.0f;
    m->m[0] = 1.0f;
    m->m[5] = c;
    m->m[9] = s;
    m->m[10] = c;
    m->m[6] = -s;
}

// Computes the matrix of the view and redraws the wire frame.
// STUB: LOGS 0x1008b760 x87 scheduling and stack slots
void LOG_1008b760()
{
    g_10372930->m_zMax = 0.0f;
    g_10372930->m_zMin = 0.0f;
    g_10372930->m_first = 1;
    s_LineBmp *bm = g_10372930->m_9c;
    memset(bm->m_bits, 0, bm->m_size);
    s_LMV_app *app = g_10372930;
    c_Matrix rz, rx, move, t, view, proj;
    RotZ(&rz, -atan2(app->m_cam.m_dir.x, app->m_cam.m_dir.y));
    RotX(&rx, atan2(app->m_cam.m_dir.z, sqrt(app->m_cam.m_dir.x * app->m_cam.m_dir.x +
                                             app->m_cam.m_dir.y * app->m_cam.m_dir.y)) + 1.57079637f);
    memset(&move, 0, sizeof(move));
    move.m[15] = 1.0f;
    move.m[10] = 1.0f;
    move.m[5] = 1.0f;
    move.m[0] = 1.0f;
    move.m[12] = -app->m_cam.m_pos.x;
    move.m[13] = -app->m_cam.m_pos.y;
    move.m[14] = -app->m_cam.m_pos.z;
    LOG_1008e730(&rz, &rx, &t);
    LOG_1008e730(&move, &t, &view);
    LOG_1008e730(&view, &g_10372930->m_c0, &g_10372930->m_5c);
    proj = g_10372930->m_5c;
    // first the faces that are not selected, then the selected ones over them
    for (unsigned int pass = 0; pass < 2; pass++) {
        s_ItemIter it;
        for (s_Item *f = LOG_10086880(&it, 3); f; f = LOG_10086980(&it)) {
            if (f->m_flags & 0x10) {
                if (pass == 1)
                    LOG_1008a4b0(f, 0x8080ff, &proj);
            } else if (pass == 0) {
                if (it.m_state == 0)
                    LOG_1008a4b0(f, 0x9f9f9f, &proj);
                else
                    LOG_1008a4b0(f, 0xff7f7f, &proj);
            }
        }
    }
    LOG_1008b520(&proj);
    SendMessageA(g_10372930->m_hwnd, WM_PAINT, 0, 0);
}

static __forceinline bool Key(int k)
{
    return (GetKeyState(k) & 0x8000) != 0;
}

static __forceinline void SetLength(c_Vector3 *v, float len)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l != 0.0f) {
        v->x = v->x / l * len;
        v->y = v->y / l * len;
        v->z = v->z / l * len;
    }
}

// Moves the camera around the point it looks at: arrows or, with drag set, the mouse (dx, dy); shift and up/down
// change the distance, control makes everything slower, 0 and 1 of the numeric block move up and down.
// STUB: LOGS 0x1008b9f0 x87 scheduling and stack slots
void LOG_1008b9f0(float dt, int drag, float dx, float dy)
{
    if (!drag && !Key(VK_LEFT) && !Key(VK_RIGHT) && !Key(VK_UP) && !Key(VK_DOWN) && !Key(VK_NUMPAD0) && !Key(VK_NUMPAD1))
        return;
    s_LMV_cam *cam = &g_10372930->m_cam;
    int changed = 0;
    float speed = 1.0f;
    if (Key(VK_CONTROL))
        speed = 0.05f;
    if (Key(VK_SHIFT) && !drag) {
        if (!Key(VK_DOWN) && !Key(VK_UP))
            return;
        float dist = cam->m_dist;
        if (Key(VK_DOWN))
            dist = speed * g_10372930->m_54 * dt * 20.0f + dist;
        else
            dist = dist - speed * g_10372930->m_54 * dt * 20.0f;
        float step = cam->m_dist - dist;
        dist = cam->m_dist - step;
        if (dist <= 0.0001f)
            return;
        c_Vector3 d = cam->m_dir;
        float l = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (l > 0.0f) {
            d.x /= l;
            d.y /= l;
            d.z /= l;
        }
        cam->m_pos = cam->m_pos + d * step;
        if (dist < 0.000001f)
            dist = 0.000001f;
        cam->m_dist = dist;
        SetLength(&cam->m_dir, dist);
        LOG_1008b760();
        return;
    }
    float k = 0.2f;
    if (!Key(VK_CONTROL))
        k = 1.0f;
    if (Key(VK_LEFT) || Key(VK_RIGHT) || drag) {
        if (dt < 0.02f)
            dt = 0.02f;
        float a = dt * 2.0f;
        if (Key(VK_LEFT))
            a = -a;
        if (drag)
            a = dx;
        a *= k;
        c_Vector3 pos = cam->m_pos;
        c_Vector3 at = pos + cam->m_dir;
        c_Vector3 r = pos - at;
        float c = (float)cos(a);
        float s = (float)sin(a);
        float y = r.x * s + r.y * c;
        float x = r.x * c - r.y * s;
        pos.x = at.x + x;
        pos.y = at.y + y;
        pos.z = r.z + at.z;
        cam->m_dir = at - pos;
        cam->m_pos = pos;
        changed = 1;
    }
    if (Key(VK_NUMPAD0) || Key(VK_NUMPAD1)) {
        c_Vector3 pos = cam->m_pos;
        if (Key(VK_NUMPAD0))
            pos.z = pos.z - dt * cam->m_dist * 0.1f;
        else
            pos.z = dt * cam->m_dist * 0.1f + pos.z;
        cam->m_pos = pos;
        changed = 1;
    }
    if (Key(VK_UP) || Key(VK_DOWN) || drag) {
        if (dt < 0.02f)
            dt = 0.02f;
        float a = dt * 2.0f;
        if (Key(VK_DOWN))
            a = -a;
        if (drag)
            a = dy;
        a *= k;
        c_Vector3 pos = cam->m_pos;
        c_Vector3 at = pos + cam->m_dir;
        c_Vector3 r = pos - at;
        // turn the view into the xz plane, change the slope there and turn it back
        float yaw = (float)atan2(r.y, r.x);
        c_Matrix m;
        RotZ(&m, yaw);
        c_Vector3 q;
        Project(&q, &m, r);
        float c = (float)cos(a);
        float s = (float)sin(a);
        float x = q.x * c - q.z * s;
        float z = q.z * c + q.x * s;
        if ((x < 0.0f) == (q.x < 0.0f)) {
            q.x = x;
            q.z = z;
        }
        RotZ(&m, -yaw);
        Project(&r, &m, q);
        pos = at + r;
        cam->m_dir = at - pos;
        cam->m_pos = pos;
        changed = 1;
    }
    if (changed)
        LOG_1008b760();
}

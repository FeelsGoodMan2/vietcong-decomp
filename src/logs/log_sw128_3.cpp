// logs.dll: light map triangle setup, scan line lighting and the obstacle receiver files.
#include <windows.h>
#include <math.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

struct s_v2 {
    float x, y;
};

// 2D triangle as first corner and two edges, with an unused header
struct s_tri2 {
    int m_0;
    s_v2 m_p;                   // +0x04
    s_v2 m_e1;                  // +0x0c
    s_v2 m_e2;                  // +0x14
};

struct s_triInfo {
    int m_0;
    s_v2 m_p;                   // +0x04
    s_v2 m_e1;                  // +0x0c
    s_v2 m_e2;                  // +0x14
    int _1c[8];
    float m_ang0;               // +0x3c
    float m_ang1;               // +0x40
    float m_ang2;               // +0x44
    float m_len0;               // +0x48
    float m_len2;               // +0x4c
    float m_len1;               // +0x50
    int _54[2];
};

struct s_UWpatch {
    int _00[23];
    c_Vector3 m_org;            // +0x5c
    c_Vector3 m_du;             // +0x68
    c_Vector3 m_dv;             // +0x74
    c_Vector3 m_n;              // +0x80
    c_Vector3 m_ndu;            // +0x8c
    c_Vector3 m_ndv;            // +0x98
    int _a4[30];
    s_v2 m_uv[3];               // +0x11c
};

struct s_LMscan {
    int _00[2];
    float m_y;                  // +0x08
    int m_x;                    // +0x0c
    int _10;
    int m_left;                 // +0x14
    int m_x0;                   // +0x18
    int m_y0;                   // +0x1c
    float m_20;                 // +0x20
    float m_24;                 // +0x24
    float m_28;                 // +0x28
    float m_2c;                 // +0x2c
    s_UWpatch *m_face;          // +0x30
    float *m_weights;           // +0x34
    int _38[2];
    unsigned int m_nLights;     // +0x40
    unsigned char *m_out;       // +0x44
};

struct s_LMrec {
    float m_0;
    int _04;
    char m_8[8];
};

struct s_BES_LM_calc {
    int _00[24];
    unsigned int m_n2;          // +0x60
    s_LMrec **m_2;              // +0x64
};

struct s_obsBlock {
    int m_0;
    int _04;
    char m_8[8];
};

struct s_LMG_app {
    HWND m_0;                   // +0x00
    int _04[0x44f];
    float m_1140;               // +0x1140
    float m_1144;               // +0x1144
};

class c_RenDev {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual HWND GetWnd();      // +0x60
};

extern s_LMG_app *g_10372924;
extern c_RenDev *g_1036f8a0;
extern HINSTANCE g_110cb8ec;
extern HANDLE g_110cb9f0;
extern float g_10372904;
extern float g_10372908;
extern float g_1037291c;
extern float g_10372920;

void LOG_10072a80(s_tri2 *t, s_v2 *center, float angle); // 0x10072a80
void LOG_100760b0(s_UWpatch *f, c_Vector3 *pos, c_Vector3 *normal, float *weights); // 0x100760b0
int LOG_1007dc90(HINSTANCE inst, HWND owner, char *file, char *dir, char *filter); // 0x1007dc90
int LOG_1007ddb0(HINSTANCE inst, HWND owner, char *file, char *dir, char *filter); // 0x1007ddb0
void LOG_1007ded0(char *path); // 0x1007ded0

// STUB: LOGS 0x10072c80 vector temporaries and stack slots
float LOG_10072c80(s_v2 *a, s_v2 *b, s_v2 *c)
{
    s_v2 o = *b;
    s_tri2 t;
    t.m_p = o;
    t.m_e1.x = c->x - o.x;
    t.m_e1.y = c->y - o.y;
    t.m_e2.x = a->x - o.x;
    t.m_e2.y = a->y - o.y;
    s_v2 m;
    m.x = (t.m_e2.x + t.m_e1.x) * 0.33333334f + o.x;
    m.y = (t.m_e2.y + t.m_e1.y) * 0.33333334f + o.y;
    LOG_10072a80(&t, &m, -(float)atan2(t.m_e1.y, t.m_e1.x));
    float x = t.m_e2.x;
    if (t.m_e1.x < 0.0f)
        x = -x;
    float y = t.m_e2.y;
    if (y < 0.0f)
        y = -y;
    return (float)atan2(y, x);
}

// STUB: LOGS 0x10078390 vector temporaries and stack slots
int LOG_10078390(s_UWpatch *f, float k)
{
    s_triInfo *r = (s_triInfo *)operator new(sizeof(s_triInfo));
    memset(r, 0, sizeof(s_triInfo));
    r->m_p.x = (float)floor(f->m_uv[0].x + 0.5f);
    r->m_p.y = (float)floor(f->m_uv[0].y + 0.5f);
    r->m_e1.x = (float)floor(f->m_uv[1].x + 0.5f);
    r->m_e1.y = (float)floor(f->m_uv[1].y + 0.5f);
    r->m_e2.x = (float)floor(f->m_uv[2].x + 0.5f);
    r->m_e2.y = (float)floor(f->m_uv[2].y + 0.5f);
    f->m_uv[0] = r->m_p;
    f->m_uv[1] = r->m_e1;
    f->m_uv[2] = r->m_e2;
    s_v2 p = r->m_p;
    s_v2 a, b, d;
    a.x = r->m_e1.x + r->m_p.x;
    a.y = r->m_e1.y + r->m_p.y;
    b.x = r->m_e2.x + r->m_p.x;
    b.y = r->m_e2.y + r->m_p.y;
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    r->m_ang0 = LOG_10072c80(&b, &p, &a);
    r->m_ang1 = LOG_10072c80(&p, &a, &b);
    r->m_ang2 = LOG_10072c80(&a, &b, &p);
    r->m_len0 = (float)sqrt(d.y * d.y + d.x * d.x);
    r->m_len2 = (float)sqrt(r->m_e2.x * r->m_e2.x + r->m_e2.y * r->m_e2.y);
    r->m_len1 = (float)sqrt(r->m_e1.x * r->m_e1.x + r->m_e1.y * r->m_e1.y);
    return (int)r;
}

struct s_LMpoint {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_sum;            // +0x0c
    c_Vector3 m_n;              // +0x18
};

static __forceinline c_Vector3 VecAdd(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 VecMul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

// FUNCTION: LOGS 0x10077930
void LOG_10077930(s_LMscan *s)
{
    s_LMpoint p;
    while (s->m_left) {
        float u, v;
        float x = (float)s->m_x;
        if (s->m_20 < 1e-4f && s->m_20 > -1e-4f) {
            float dx = x - s->m_x0;
            float dy = s->m_y - (float)s->m_y0;
            v = (dy * s->m_28 - dx * s->m_2c) / (s->m_24 * s->m_28 - s->m_2c * s->m_20);
            u = (dx - v * s->m_20) / s->m_28;
        }
        else {
            float dx = x - (float)s->m_x0;
            float dy = s->m_y - (float)s->m_y0;
            u = (dy * s->m_20 - dx * s->m_24) / (s->m_2c * s->m_20 - s->m_28 * s->m_24);
            v = (dx - u * s->m_28) / s->m_20;
        }
        if (v < g_1037291c)
            g_1037291c = v;
        if (v > g_10372904)
            g_10372904 = v;
        if (u < g_10372920)
            g_10372920 = u;
        if (u > g_10372908)
            g_10372908 = u;
        g_10372924->m_1140 = v;
        g_10372924->m_1144 = u;
        s_UWpatch *f = s->m_face;
        p.m_pos.x = u * f->m_dv.x + v * f->m_du.x + f->m_org.x;
        p.m_pos.y = u * f->m_dv.y + v * f->m_du.y + f->m_org.y;
        p.m_pos.z = u * f->m_dv.z + v * f->m_du.z + f->m_org.z;
        p.m_n = VecAdd(VecAdd(VecMul(f->m_ndu, v), f->m_n), VecMul(f->m_ndv, u));
        LOG_100760b0(f, &p.m_pos, &p.m_n, s->m_weights);
        unsigned int i;
        for (i = 0; i < s->m_nLights; i++) {
            float w = s->m_weights[i];
            unsigned char c;
            if (w > 1.0f)
                c = 0xff;
            else if (w < 0.0f)
                c = 0;
            else
                c = (unsigned char)(int)(w * 255.0f);
            *s->m_out = c;
            s->m_out++;
        }
        p.m_sum.x = 0.0f;
        for (i = 0; i < s->m_nLights; i++)
            p.m_sum.x += s->m_weights[i];
        s->m_x++;
        s->m_left--;
    }
}

static __forceinline void LOG_LoadObsPath(char *path)
{
    if (path) {
        path[0] = 0;
        HANDLE h = CreateFileA("C:\\lmgobspth.edt", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0,
                               OPEN_EXISTING, 0, 0);
        if (h != INVALID_HANDLE_VALUE) {
            ulong len;
            ulong rd = 0;
            ReadFile(h, &len, 4, &rd, 0);
            if (len) {
                rd = 0;
                ReadFile(h, path, len, &rd, 0);
            }
            CloseHandle(h);
        }
    }
}

static __forceinline void LOG_DefaultExt(char *file, const char *ext)
{
    int i;
    for (i = strlen(file); i > 0; i--)
        if (file[i] == '\\' || file[i] == '.')
            break;
    if (file[i] != '.') {
        i = strlen(file);
        if (i < 260)
            file[i] = '.';
        if (++i < 260)
            file[i] = ext[0];
        if (++i < 260)
            file[i] = ext[1];
        if (++i < 260)
            file[i] = ext[2];
        if (++i < 260)
            file[i] = 0;
    }
}

static __forceinline void LOG_ObsExt(char *file)
{
    int i;
    for (i = strlen(file); i > 0; i--)
        if (file[i] == '\\' || file[i] == '.')
            break;
    if (file[i] != '.') {
        i = strlen(file);
        if (i < 260)
            file[i] = '.';
        if (++i < 260)
            file[i] = 'o';
        if (++i < 260)
            file[i] = 'b';
        if (++i < 260)
            file[i] = 's';
        if (++i < 260)
            file[i] = 0;
    }
}

// FUNCTION: LOGS 0x1007dff0
void LOG_1007dff0(s_BES_LM_calc *c)
{
    ulong val;
    ulong wr;
    if (!c->m_n2)
        MessageBoxA(g_1036f8a0->GetWnd(), "No objects selected or no obstacles in selection.", "Error", 0);
    char dir[260];
    char file[260];
    LOG_LoadObsPath(dir);
    if (!LOG_1007ddb0(g_110cb8ec, g_1036f8a0->GetWnd(), file, dir[0] ? dir : 0,
                      "Receivers Files (*.obs)|*.obs|All Files (*.*)|*.*|"))
        return;
    LOG_1007ded0(file);
    LOG_ObsExt(file);
    HANDLE h = CreateFileA(file, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, 0);
    if (h != INVALID_HANDLE_VALUE) {
        val = 0x56435253;
        wr = 0;
        WriteFile(h, &val, 4, &wr, 0);
        val = 1;
        wr = 0;
        WriteFile(h, &val, 4, &wr, 0);
        wr = 0;
        WriteFile(h, &c->m_n2, 4, &wr, 0);
        for (unsigned int i = 0; i < c->m_n2; i++) {
            wr = 0;
            WriteFile(h, &c->m_2[i]->m_0, 4, &wr, 0);
            wr = 0;
            WriteFile(h, c->m_2[i]->m_8, 8, &wr, 0);
        }
        CloseHandle(h);
    } else {
        MessageBoxA(g_1036f8a0->GetWnd(), "Can't create file", "Error", 0);
    }
}

// FUNCTION: LOGS 0x1007e280
s_obsBlock *LOG_1007e280(s_BES_LM_calc *c, unsigned int *num)
{
    char dir[260];
    char file[260];
    ulong magic;
    ulong ver;
    ulong rd;
    unsigned int n;
    s_obsBlock *p;
    LOG_LoadObsPath(dir);
    char *start = dir[0] ? dir : 0;
    if (LOG_1007dc90(g_110cb8ec, g_10372924->m_0, file, start,
                     "Receivers Files (*.obs)|*.obs|All Files (*.*)|*.*|")) {
        LOG_1007ded0(file);
        HANDLE h = CreateFileA(file, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
        if (h != INVALID_HANDLE_VALUE) {
            rd = 0;
            ReadFile(h, &magic, 4, &rd, 0);
            rd = 0;
            ReadFile(h, &ver, 4, &rd, 0);
            if (magic == 0x56435253 && ver == 1) {
                rd = 0;
                ReadFile(h, &n, 4, &rd, 0);
                if (!n) {
                    MessageBoxA(g_10372924->m_0, "File does'n contain blocks", "Error", 0);
                    CloseHandle(h);
                    return 0;
                }
                *num = n;
                p = (s_obsBlock *)HeapAlloc(g_110cb9f0, 0, n * sizeof(s_obsBlock));
                for (unsigned int i = 0; i < n; i++) {
                    rd = 0;
                    ReadFile(h, &p[i].m_0, 4, &rd, 0);
                    rd = 0;
                    ReadFile(h, p[i].m_8, 8, &rd, 0);
                }
                CloseHandle(h);
                return p;
            }
            MessageBoxA(g_10372924->m_0, "Bad File", "Error", 0);
            CloseHandle(h);
            return 0;
        }
        MessageBoxA(g_10372924->m_0, "Can't open file", "Error", 0);
    }
    return 0;
}

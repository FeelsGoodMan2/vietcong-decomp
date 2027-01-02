// logs.dll renderer: occluders, sector portals, light update, download screen
#include "log_phs.h"
#include <wchar.h>

typedef unsigned long ulong_t;

class c_RenDev {
public:
#define V8(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7();
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5)
    virtual void a0(); virtual void a1();
    virtual void Draw(void *verts, int count, int fvf, int type, int a, int b, int c, int d);  // +0xc8
    V8(6)
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5();
    virtual void b6();
    virtual void Text(float x, float y, int font, float sx, float sy, ulong col, const void *text); // +0x108
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void SetA(int a);               // +0x11c
};

extern c_RenDev *g_1036f8a0;
extern float g_1036f898;
extern float g_1036f89c;
extern void *g_10fa6934;
extern void *g_10fa6938;
extern void *g_10fa693c;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void LOG_100ea280(int txt, float perc, unsigned int alpha, int a, int b); // 0x100ea280
void COM_RenderFacesOverScreen(ulong col); // 0x100eac10
unsigned short *WTXT_Get(ulong id); // 0x10127f30
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0

struct s_RenPoly {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    float m_d;                  // +0x30
};

class c_REN_Ocluder {
public:
    c_REN_Ocluder *m_orig;      // +0x00
    int m_4;                    // +0x04
    unsigned int m_n;           // +0x08
    s_RenPoly *m_poly;          // +0x0c
    c_Vector3 m_center;         // +0x10
    float m_r;                  // +0x1c
    int m_refs;                 // +0x20

    void Compute(); // 0x100e8e10
    void Render(); // 0x100e8a70
};

struct s_POS_ls52;

struct c_ISKE_ls52 {
    void SetPos2(s_POS_ls52 *p); // 0x100e8b60
    void SetPos4(s_POS_ls52 *p); // 0x100e8230
};

struct s_Portal {
    int m_0;
    unsigned int m_n;           // +0x04
    int m_8;
    s_RenPoly *m_poly;          // +0x0c
    int _10[7];
    void Compute(); // 0x100e72e0
};

class c_SEC {
public:
    int m_0;
    c_SEC *m_orig;              // +0x04
    unsigned int m_n;           // +0x08
    s_RenPoly *m_poly;          // +0x0c
    int _10[4];
    unsigned int m_nPortal;     // +0x20
    s_Portal *m_portal;         // +0x24
    void M_100e7710(); // 0x100e7710
};

struct s_REN_vert {
    c_Vector3 m_pos;
    ulong m_col;
    ulong m_spec;
    float m_u, m_v;
};

static __forceinline c_Vector3 TrV(const c_Vector3 *v, const float *m)
{
    c_Vector3 r;
    if (!m) {
        r = *v;
    } else {
        float w = 1.0f / (v->z * m[11] + v->y * m[7] + v->x * m[3] + m[15]);
        r.x = (v->z * m[8] + v->y * m[4] + v->x * m[0] + m[12]) * w;
        r.y = (v->z * m[9] + v->y * m[5] + v->x * m[1] + m[13]) * w;
        r.z = (v->z * m[10] + v->y * m[6] + v->x * m[2] + m[14]) * w;
    }
    return r;
}

static __forceinline c_Vector3 SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 t;
    t.x = a.x - b.x;
    t.y = a.y - b.y;
    t.z = a.z - b.z;
    return t;
}

static __forceinline c_Vector3 CrossV(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 t;
    t.x = a.y * b.z - a.z * b.y;
    t.y = a.z * b.x - a.x * b.z;
    t.z = a.x * b.y - a.y * b.x;
    return t;
}

static __forceinline float DotV(const c_Vector3 &a, c_Vector3 b)
{
    return b.z * a.z + b.y * a.y + b.x * a.x;
}

// occluder moved to the node p
// STUB: LOGS 0x100e8b60 complete; registers and scheduling
void c_ISKE_ls52::SetPos2(s_POS_ls52 *p)
{
    c_REN_Ocluder *o = (c_REN_Ocluder *)this;
    c_LogNode *nod = (c_LogNode *)p;
    if (nod && o->m_orig) {
        nod->M_100087b0();
        s_RenPoly *src = o->m_orig->m_poly;
        const float *m = nod->m_mat.m;
        s_RenPoly *dst = o->m_poly;
        for (unsigned int i = 0; i < o->m_n; i++, src++, dst++) {
            for (int k = 0; k < 3; k++)
                dst->m_v[k] = TrV(&src->m_v[k], m);
            c_Vector3 a = SubV(dst->m_v[1], dst->m_v[0]);
            c_Vector3 b = SubV(dst->m_v[2], dst->m_v[0]);
            dst->m_n = CrossV(a, b);
            dst->m_d = DotV(dst->m_n, dst->m_v[0]);
        }
        o->Compute();
    }
}

// sector moved to the node p: faces and portals
static __forceinline c_Vector3 TrW(const c_Vector3 &v, const float *m)
{
    if (!m)
        return v;
    float w = 1.0f / (v.x * m[3] + v.y * m[7] + v.z * m[11] + m[15]);
    c_Vector3 r;
    r.x = (v.x * *m + v.y * m[4] + v.z * m[8] + m[12]) * w;
    r.y = (v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13]) * w;
    r.z = (v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]) * w;
    return r;
}

// FUNCTION: LOGS 0x100e8230
void c_ISKE_ls52::SetPos4(s_POS_ls52 *p)
{
    c_SEC *o = (c_SEC *)this;
    c_LogNode *nod = (c_LogNode *)p;
    if (nod && o->m_orig) {
        nod->M_100087b0();
        s_RenPoly *dst = o->m_poly;
        s_RenPoly *src = o->m_orig->m_poly;
        unsigned int i;
        const float *m = nod->m_mat.m;
        for (i = 0; i < o->m_n; dst++, src++, i++) {
            for (int k = 0; k < 3; k++)
                dst->m_v[k] = TrW(src->m_v[k], m);
            c_Vector3 a = SubV(dst->m_v[1], dst->m_v[0]);
            c_Vector3 b = SubV(dst->m_v[2], dst->m_v[0]);
            dst->m_n = CrossV(a, b);
            dst->m_d = dst->m_n.Dot(dst->m_v[0]);
        }
        for (i = 0; i < o->m_nPortal; i++) {
            s_Portal *orig = &o->m_orig->m_portal[i];
            s_Portal *q = &o->m_portal[i];
            s_RenPoly *s = orig->m_poly;
            s_RenPoly *d = q->m_poly;
            for (unsigned int j = 0; j < q->m_n; d++, s++, j++) {
                for (int k = 0; k < 3; k++)
                    d->m_v[k] = LOG_10005de0(&s->m_v[k], (float *)m);
                c_Vector3 a;
                a = d->m_v[1].Sub(d->m_v[0]);
                d->m_n = a.Cross(d->m_v[2].Sub(d->m_v[0]));
                d->m_d = d->m_n.Dot(d->m_v[0]);
            }
            q->Compute();
        }
        o->M_100e7710();
    }
}

// FUNCTION: LOGS 0x100e8a60
void LOG_100e8a60(char *fmt, ...)
{
}

// draws the occluder faces
// FUNCTION: LOGS 0x100e8a70
void c_REN_Ocluder::Render()
{
    s_REN_vert v[900];
    if (m_n > 300) {
        LG(3, "c_REN_Ocluder::DEV_Render: too many faces");
        return;
    }
    s_REN_vert *out = v;
    for (unsigned int i = 0; i < m_n; i++) {
        for (int k = 0; k < 3; k++) {
            out->m_pos.x = m_poly[i].m_v[k].x;
            out->m_pos.y = m_poly[i].m_v[k].y;
            out->m_pos.z = m_poly[i].m_v[k].z;
            out->m_col = 0x80ffff00;
            out->m_spec = 0;
            out++;
        }
    }
    if (m_4 & 1)
        g_1036f8a0->SetA(2);
    else
        g_1036f8a0->SetA(1);
    g_1036f8a0->Draw(v, m_n, 0x1c2, 4, 0, 6, 1, 1);
    g_1036f8a0->SetA(3);
}

struct s_LIG_ls146 {
    int _00[8];
    unsigned int m_flags;       // +0x20  4 = moved
    c_LogNode *m_pos;           // +0x24
};

class c_REN_lights {
public:
    int m_0;
    s_LIG_ls146 *m_lig[0xfd];   // +0x004
    int m_3f8;                  // +0x3f8
    int _3fc[9];
    unsigned int m_420;         // +0x420
    unsigned char m_424[0x100]; // +0x424
    int m_524;                  // +0x524
    unsigned char m_528[0x200]; // +0x528

    void Update(int a); // 0x100e9650
};

// list of the lights which moved since the last call
static __forceinline void Euler(c_Matrix *t, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
{
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    t->m[0] = cz * cy * sx;
    t->m[1] = -(nz * cy * sx);
    t->m[2] = ny * sx;
    t->m[3] = 0;
    t->m[4] = (ny * nx * cz + nz * cx) * sy;
    float k = nz * ny;
    t->m[5] = cz * cx * sy - k * nx * sy;
    t->m[6] = -(nx * cy * sy);
    t->m[7] = 0;
    t->m[8] = nz * nx * sz - ny * cz * cx * sz;
    t->m[9] = (nx * cz + k * cx) * sz;
    t->m[10] = cy * cx * sz;
    t->m[11] = 0;
    t->m[12] = px;
    t->m[13] = py;
    t->m[14] = pz;
    t->m[15] = 1.0f;
}

static __forceinline void RebuildL(c_LogNode *n)
{
    for (unsigned int i = 0; i < n->m_num; i++)
        *n->m_childFlags[i] |= 4;
    n->m_flags &= ~4;
    if (n->m_parent) {
        if (n->m_trs) {
            c_Matrix t;
            s_NODtrs *p = n->m_trs;
            Euler(&t, p->m_rot.x, p->m_rot.y, p->m_rot.z, p->m_scale.x, p->m_scale.y, p->m_scale.z, p->m_pos.x, p->m_pos.y, p->m_pos.z);
            n->m_mat = LOG_10005920(n->m_parent->M_100087b0(), t);
        } else {
            n->m_mat = LOG_10005920(n->m_parent->M_100087b0(), *n->m_local);
        }
    } else {
        s_NODtrs *p = n->m_trs;
        if (p)
            LOG_10006b60(&n->m_mat, p->m_rot.x, p->m_rot.y, p->m_rot.z, p->m_scale.x, p->m_scale.y, p->m_scale.z, p->m_pos.x, p->m_pos.y, p->m_pos.z);
        else
            n->m_mat = *n->m_local;
    }
}

// Euler angles, scale and position to matrix, inline copy of LOG_10006b60
// STUB: LOGS 0x100e9650 complete; frame and layout of the inline matrix rebuild
void c_REN_lights::Update(int a)
{
    if (!m_3f8) {
        m_524 = 0;
    } else {
        m_3f8 = 0;
        m_528[0] = 0xfe;
        m_524 = 1;
    }
    for (unsigned int i = 0; i < m_420; i++) {
        m_528[m_524] = m_424[i];
        m_524++;
    }
    for (unsigned int id = 1; id < 0xfe; id++) {
        s_LIG_ls146 *l = m_lig[id - 1];
        if (l) {
            c_LogNode *n = l->m_pos;
            if (!(n->m_flags & 2) && ((n->m_flags & 4) || (n->m_parent && n->m_parent->M_10008790())))
                RebuildL(n);
            if (l->m_flags & 4) {
                m_528[m_524] = (unsigned char)id;
                m_524++;
                l->m_flags &= ~4;
            }
        }
    }
}

struct s_COM_LDR_DownloadInfo {
    ulong m_got;                // +0x00
    ulong m_start;              // +0x04
    ulong m_total;              // +0x08
    float m_time;               // +0x0c
    float m_timeTotal;          // +0x10
    char *m_text;               // +0x14
    int m_18;                   // +0x18
    ulong m_1c;                 // +0x1c
    ulong m_20;                 // +0x20
    ulong m_24;                 // +0x24
};

// progress screen of a file download
// FUNCTION: LOGS 0x100ea8f0
void COM_LDR_RenderDownload(s_COM_LDR_DownloadInfo *i)
{
    wchar_t buf[1024];
    COM_RenderFacesOverScreen(0xff000000);
    float perc = (i->m_got + i->m_start) * 100.0f / i->m_total;
    void *b = g_10fa6934;
    void *a = g_10fa6938;
    g_10fa6934 = g_10fa693c;
    g_10fa6938 = 0;
    LOG_100ea280(i->m_18, perc, 0xff, 0, 1);
    g_10fa6938 = a;
    g_10fa6934 = b;
    float x = g_1036f89c * 0.5f;
    x = x - 256.0f + 1.0f;
    float y = g_1036f898 - 125.0f;
    x += 2.0f;
    y += 10.0f;
    float x2 = x + 12.0f;
    g_1036f8a0->Text(x2, y, 6, 1.0f, 1.0f, 0xff00c05c, i->m_text);
    swprintf(buf, L"%s %d / %d %s", WTXT_Get(0x461), (i->m_got + i->m_start) >> 10, i->m_total >> 10, WTXT_Get(0x462));
    g_1036f8a0->Text(x2, y + 22.0f, 6, 1.0f, 1.0f, 0xff00c05c, buf);
    float t = (i->m_time >= i->m_timeTotal && i->m_timeTotal >= 1.0f) ? i->m_timeTotal : i->m_time;
    if (i->m_got > 0x2710) {
        ulong tt = (ulong)i->m_timeTotal;
        swprintf(buf, L"%s %02d:%02d / %02d:%02d", WTXT_Get(0x463), (ulong)t / 60, (ulong)t % 60, tt / 60, tt % 60);
        g_1036f8a0->Text(x + 261.0f, y + 22.0f, 6, 1.0f, 1.0f, 0xff00c05c, buf);
    }
    swprintf(buf, L"%S [ %d / %d %s ]", i->m_18, (i->m_24 + i->m_1c) >> 10, i->m_20 >> 10, WTXT_Get(0x462));
    g_1036f8a0->Text(x2, y + 44.0f, 6, 1.0f, 1.0f, 0xff00c05c, buf);
}

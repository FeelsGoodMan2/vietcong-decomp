// Editor, swarm part 2/1: selection list, undo records, node visibility, small maths.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_NOD;
class c_REN_Bbox;
class c_POS;
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) s_NOD *COM_BES_GetLodDummyLOD(s_NOD *n);
__declspec(dllimport) int REN_Bbox_IsIn2DRect(c_REN_Bbox *b, c_POS *p, int x, int y, int x2, int y2);
__declspec(dllimport) int BES_NOD_IsNoLowDstr(s_NOD *n);
__declspec(dllimport) float BES_NOD_LineIntersectCfaces(s_NOD *n, c_Vector3 *a, c_Vector3 *b, c_Vector3 *out);
__declspec(dllimport) void COM_SPO_RemoveItem(void *a, void *b);

#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();

struct s_ED_vtx { float x, y, z, w; unsigned int c; };
class c_ED_drv {
public:
    VT10(0) VT10(1) VT10(2) VT10(3) VT10(4)
    virtual void Draw(void *v, unsigned int n, int fvf, int c, int tex, int e, int f, int g); // +0xc8
    virtual void W1(); virtual void W2(); virtual void W3(); virtual void W4(); virtual void W5(); virtual void W6(); virtual void W7(); virtual void W8(); virtual void W9();
    VT10(6) VT10(7) VT10(8) VT10(9) VT10(10) VT10(11) VT10(12) VT10(13) VT10(14) VT10(15) VT10(16) VT10(17)
    virtual void V180(); virtual void V181(); virtual void V182(); virtual void V183(); virtual void V184();
    virtual void V185(); virtual void V186(); virtual void V187();
    virtual void ItemRemove(void *o, void *it);     // +0x2f0
    virtual void ItemFlag(void *o, int a);          // +0x2f4
};
extern c_ED_drv *g_1077748c;
extern HANDLE g_1077774c;

struct s_ED_mat { float m[4][4]; };

struct s_ED_link { void *m_0; s_ED_link *m_4; };
struct s_ED_mtl { int _00[16]; unsigned int m_40, m_44, m_48; int _4c; unsigned int m_50, m_54; };
struct s_ED_d18 { unsigned int m_0; unsigned int m_4; int _08[5]; int m_1c; };
class c_ED_data {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual unsigned int GetMtls(s_ED_mtl ***out, int a); // +0x1c
    int _04[3];
    int m_10;
    int m_14;
    s_ED_d18 *m_18;
    int _1c;
    unsigned int m_20;
    int _24[6];
    s_ED_link *m_3c;
    int m_40;
};
struct s_ED_area { unsigned int m_0; int _04[9]; unsigned int m_28; };
struct s_ED_s48 { int _00[3]; c_REN_Bbox *m_c; };
struct s_ED_nodId { int m_0, m_4; };
struct s_NOD {
    s_NOD *m_0;
    c_POS *m_4;
    unsigned char m_8;
    int _0c[15];
    s_ED_s48 *m_48;
    int _4c;
    s_ED_nodId m_50;
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    unsigned int m_7c;
    c_ED_data *m_80;
};
struct s_ED_slot { int _00[2]; s_NOD *m_8; };
struct s_ED_sel { int m_0; s_NOD *m_4; };

struct s_ED_cmd {
    int m_size;
    s_ED_cmd *m_next;
    s_ED_cmd *m_prev;
    int m_type;
    int m_time;
    int m_14;
    s_ED_nodId m_18;
};
extern int g_1054dac4;
extern s_ED_cmd *g_1054ef00;
extern int g_1025324c;
extern s_ED_cmd *g_1054eef8;
extern s_ED_cmd *g_1054eefc;
extern unsigned int g_1054eee8;
extern int g_101fc400;

inline void ED_CmdFreeList(s_ED_cmd *p)
{
    while (p) {
        s_ED_cmd *n = p->m_next;
        if (p)
            HeapFree(g_1077774c, 0, p);
        p = n;
    }
}
inline void ED_CmdAdd(s_ED_cmd *c)
{
    if (g_1054ef00) {
        ED_CmdFreeList(g_1054ef00);
        g_1054ef00 = NULL;
    }
    c->m_time = g_1025324c;
    if (g_1054eef8) {
        g_1054eefc->m_next = c;
        c->m_prev = g_1054eefc;
        c->m_next = NULL;
        g_1054eefc = c;
    } else {
        g_1054eefc = c;
        g_1054eef8 = c;
        c->m_next = NULL;
        c->m_prev = NULL;
    }
    g_1054eee8 |= 3;
}

class c_ED_entListS {
public:
    void SetBesFlags(unsigned int f);               // 0x10047760
    void Add(s_ED_sel *s);                          // 0x1004ac10
    void Remove(s_ED_sel *s);                       // 0x1004aea0
    int GetAreaFlags(unsigned int *all, unsigned int *diff); // 0x1004ba70
    s_NOD *First()
    {
        if (!m_30)
            return 0;
        if (m_2c[0].m_4)
            return m_2c[0].m_4;
        return m_24[m_2c[0].m_0]->m_8;
    }
    void GrowSel(unsigned int n)
    {
        s_ED_sel *p = (s_ED_sel *)HeapAlloc(g_1077774c, 0, (m_10 + n) * sizeof(s_ED_sel));
        memset(p + m_10, 0, n * sizeof(s_ED_sel));
        if (m_2c) {
            memcpy(p, m_2c, m_10 * sizeof(s_ED_sel));
            if (m_2c)
                HeapFree(g_1077774c, 0, m_2c);
        }
        m_2c = p;
        m_10 += n;
    }
    int _00[4];
    unsigned int m_10;
    int _14[3];
    s_NOD *m_20;
    s_ED_slot **m_24;
    unsigned int m_28;
    s_ED_sel *m_2c;
    unsigned int m_30;
};
extern c_ED_entListS g_1022fc70;
extern s_ED_slot **g_1022fc94;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;

// FUNCTION: GAME 0x1003a520
void ED_MatFromAngles(s_ED_mat *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz)
{
    float cx = (float)cos(rx);
    m->m[0][3] = 0;
    m->m[1][3] = 0;
    m->m[2][3] = 0;
    m->m[3][0] = tx;
    m->m[3][1] = ty;
    m->m[3][2] = tz;
    m->m[3][3] = 1.0f;
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m->m[0][0] = cz * cy * sx;
    m->m[0][1] = -(nz * cy * sx);
    m->m[0][2] = ny * sx;
    m->m[1][0] = (ny * nx * cz + nz * cx) * sy;
    m->m[1][1] = cz * cx * sy - nz * ny * nx * sy;
    m->m[1][2] = -(nx * cy * sy);
    m->m[2][0] = nz * nx * sz - ny * cz * cx * sz;
    m->m[2][1] = (nz * ny * cx + nx * cz) * sz;
    m->m[2][2] = cy * cx * sz;
}

class c_ED_matC {
public:
    void Zero() { memset(this, 0, sizeof(*this)); }
    void Translate(float x, float y, float z);      // 0x10041dc0
    float m[4][4];
};
inline c_ED_matC ED_MatMul(const c_ED_matC &a, const c_ED_matC &b)
{
    c_ED_matC r;
    r.Zero();
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += b.m[k][j] * a.m[i][k];
    return r;
}

// FUNCTION: GAME 0x10041dc0
void c_ED_matC::Translate(float x, float y, float z)
{
    c_ED_matC t;
    t.Zero();
    t.Zero();
    t.m[0][0] = t.m[1][1] = t.m[2][2] = t.m[3][3] = 1.0f;
    t.m[3][0] = x;
    t.m[3][1] = y;
    t.m[3][2] = z;
    c_ED_matC r;
    r.Zero();
    const c_ED_matC *a = this;
    const c_ED_matC *b = &t;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += b->m[k][j] * a->m[i][k];
    *this = r;
}

extern int g_1022cb18, g_1022cb1c, g_1022cb20, g_1022cb24, g_1022cb28, g_1022cb2c, g_1022cb30, g_1022cb34, g_1022cb3c, g_1022cb40;
extern int g_1022cb44, g_1022cb48, g_1022cb4c, g_1022cb50, g_1022cb54, g_1022cb58, g_1022cb5c, g_1022cb60, g_1022cb64, g_1022cb68;
extern int g_1022cb6c, g_1022cb70;

// STUB: GAME 0x100430b0 tail merging of the repeated flag tests
int ED_NodeIsHidden(s_NOD *n)
{
    switch (n->m_7c) {
    case 1:
        if (n->m_58 & 2) {
            if (!g_1022cb3c)
                return 1;
        } else if (n->m_58 & 4) {
            if (!g_1022cb34)
                return 1;
        } else if (n->m_58 & 0x4000) {
            if (!g_1022cb50)
                return 1;
        } else if (n->m_58 & 0x20000) {
            if (!g_1022cb58)
                return 1;
        } else if (!g_1022cb18)
            return 1;
        break;
    case 7:
        if (!g_1022cb20)
            return 1;
        break;
    case 6:
        if (n->m_8 == 0x40) {
            if (!g_1022cb40)
                return 1;
        } else if (!g_1022cb1c)
            return 1;
        break;
    case 3:
        if (!g_1022cb24)
            return 1;
        break;
    case 8:
        if (!g_1022cb28)
            return 1;
        break;
    case 9:
        if (!g_1022cb2c)
            return 1;
        break;
    case 10:
        if (!g_1022cb44)
            return 1;
        break;
    case 11:
        if (!g_1022cb48)
            return 1;
        break;
    case 12:
        if (!g_1022cb4c)
            return 1;
        break;
    case 5:
    case 13:
    case 14:
        if (!g_1022cb34)
            return 1;
        break;
    case 15:
        if (!g_1022cb3c)
            return 1;
        break;
    case 16:
        if (!g_1022cb5c)
            return 1;
        break;
    case 19:
        if (!g_1022cb68)
            return 1;
        break;
    case 0x101:
        if (!g_1022cb30)
            return 1;
        break;
    case 0x102:
        if (!g_1022cb54)
            return 1;
        break;
    case 0x103:
        if (!g_1022cb60)
            return 1;
        break;
    case 0x104:
        if (!g_1022cb64)
            return 1;
        break;
    case 0x105:
        if (!g_1022cb6c)
            return 1;
        break;
    case 0x106:
        if (!g_1022cb70)
            return 1;
        break;
    }
    return 0;
}

// FUNCTION: GAME 0x10047760
void c_ED_entListS::SetBesFlags(unsigned int f)
{
    if (!m_30)
        return;
    if (!g_1054dac4) {
        s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, 0x1c);
        c->m_type = 0x44;
        c->m_size = 0x1c;
        c->m_14 = First()->m_58;
        c->m_18.m_0 = f;
        ED_CmdAdd(c);
    }
    for (unsigned int i = 0; i < m_30; i++) {
        s_ED_sel *s = &m_2c[i];
        if (s->m_4)
            COM_message("c_ED_ent_list::ComSel_ChangeBesFlags() error");
        else
            m_24[s->m_0]->m_8->m_58 = f;
    }
}

// FUNCTION: GAME 0x10048090
int ED_GetNodeTypeRights(unsigned int type)
{
    switch (type) {
    case 6:
        return 11;
    case 8:
        return 5;
    case 10:
        return 4;
    case 0:
    case 1:
    case 7:
    case 13:
    case 14:
    case 15:
    case 0x11:
    case 0x102:
        return 1;
    case 9:
    case 0x13:
    case 0x101:
    case 0x103:
    case 0x104:
    case 0x105:
    case 0x106:
        return 10;
    case 0x10:
        return 8;
    }
    LG(1, "ED_GetNodeTypeRights() - unknown node type: %d", type);
    return 0;
}

// FUNCTION: GAME 0x1004ac10
void c_ED_entListS::Add(s_ED_sel *s)
{
    s_ED_slot *o = m_24[s->m_0];
    if (!o)
        return;
    s_ED_sel *p = m_2c;
    for (unsigned int i = 0; i < m_30; p++, i++)
        if (p->m_0 == s->m_0 && p->m_4 == s->m_4)
            return;
    if (s->m_4 && s->m_4->m_58 & 0x400000)
        return;
    if (s->m_0 && o->m_8->m_58 & 0x400000)
        return;
    if (s->m_4 && s->m_4->m_7c == 1 && !s->m_4->m_80)
        return;
    if (m_30 == m_10)
        GrowSel(100);
    m_2c[m_30] = *s;
    m_30++;
    if (!g_1054dac4) {
        if (s->m_4) {
            s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, 0x20);
            c->m_size = 0x20;
            c->m_type = 6;
            c->m_14 = s->m_0;
            c->m_18 = s->m_4->m_50;
            ED_CmdAdd(c);
        } else {
            s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, 0x18);
            c->m_size = 0x18;
            c->m_type = 4;
            c->m_14 = s->m_0;
            ED_CmdAdd(c);
        }
    }
    g_101fc400 = 1;
}

// FUNCTION: GAME 0x1004aea0
void c_ED_entListS::Remove(s_ED_sel *s)
{
    s_ED_sel *p = m_2c;
    for (unsigned int i = 0; i < m_30; p++, i++)
        if (p->m_0 == s->m_0 && p->m_4 == s->m_4) {
            m_30--;
            for (; i < m_30; i++)
                m_2c[i] = m_2c[i + 1];
            if (g_1054dac4)
                return;
            if (s->m_4) {
                s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, 0x20);
                c->m_size = 0x20;
                c->m_type = 7;
                c->m_14 = s->m_0;
                c->m_18 = s->m_4->m_50;
                ED_CmdAdd(c);
            } else {
                s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, 0x18);
                c->m_size = 0x18;
                c->m_type = 5;
                c->m_14 = s->m_0;
                ED_CmdAdd(c);
            }
            return;
        }
    g_101fc400 = 1;
}

// FUNCTION: GAME 0x1004b290
void ED_MarkTextures(s_NOD *n, unsigned char *used, unsigned int max, int kids)
{
    if (n->m_7c == 1 && n->m_80) {
        s_ED_mtl **a;
        unsigned int c = n->m_80->GetMtls(&a, 0);
        for (unsigned int i = 0; i < c; i++) {
            if (a[i]) {
                if (a[i]->m_40 < max)
                    used[a[i]->m_40] = 1;
                if (a[i]->m_48 < max)
                    used[a[i]->m_48] = 1;
                if (a[i]->m_44 < max)
                    used[a[i]->m_44] = 1;
                if (a[i]->m_50 < max)
                    used[a[i]->m_50] = 1;
                if (a[i]->m_54 < max)
                    used[a[i]->m_54] = 1;
            }
        }
    }
    if (kids)
        for (unsigned int j = 0; j < n->m_68; j++)
            if (!(n->m_6c[j]->m_58 & 8))
                ED_MarkTextures(n->m_6c[j], used, max, 1);
}

// FUNCTION: GAME 0x1004b650
void ED_UnlinkItem(s_NOD *n, void *it)
{
    if (n->m_7c == 1) {
        c_ED_data *d = n->m_80;
        if (d) {
            if (d->m_3c) {
                s_ED_link *l = d->m_3c;
                if (l->m_0 == it) {
                    d->m_3c = l->m_4;
                    if (d->m_40)
                        COM_SPO_RemoveItem(l->m_0, d);
                    if (l)
                        HeapFree(g_1077774c, 0, l);
                } else {
                    while (l->m_4) {
                        if (l->m_4->m_0 == it) {
                            s_ED_link *t = l->m_4;
                            l->m_4 = t->m_4;
                            if (d->m_40)
                                COM_SPO_RemoveItem(t->m_0, d);
                            if (t)
                                HeapFree(g_1077774c, 0, t);
                            break;
                        }
                        l = l->m_4;
                    }
                }
            }
        }
    } else if (n->m_7c == 7 && n->m_80) {
        g_1077748c->ItemFlag(n->m_80, 1);
        g_1077748c->ItemRemove(n->m_80, it);
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        ED_UnlinkItem(n->m_6c[i], it);
}

// FUNCTION: GAME 0x1004ba70
int c_ED_entListS::GetAreaFlags(unsigned int *all, unsigned int *diff)
{
    unsigned int a = 0xffffffff;
    unsigned int o = 0;
    for (unsigned int i = 0; i < m_30; i++) {
        s_ED_area *e = (s_ED_area *)m_24[m_2c[i].m_0]->m_8->m_80;
        a &= e->m_0;
        o |= e->m_0;
        e->m_28 = 0xffffffff;
        if (0 != (e->m_0 & 0x1))
            e->m_28 &= 0xffffff8e;
        if (0 != (e->m_0 & 0x2))
            e->m_28 &= 0xffffff0e;
        if (0 != (e->m_0 & 0x4))
            e->m_28 &= 0xffffff0e;
        if (0 != (e->m_0 & 0x8))
            e->m_28 &= 0xffffff0e;
        if (0 != (e->m_0 & 0x10))
            e->m_28 &= 0xffffffd0;
        if (0 != (e->m_0 & 0x20))
            e->m_28 &= 0xfffffcd8;
        if (0 != (e->m_0 & 0x40))
            e->m_28 &= 0xfffffcd8;
        if (0 != (e->m_0 & 0x80))
            e->m_28 &= 0xffffffd0;
        if (0 != (e->m_0 & 0x100))
            e->m_28 &= 0xffffffd0;
        if (0 != (e->m_0 & 0x200))
            e->m_28 &= 0xffffffd0;
        if (0 != (e->m_0 & 0x400))
            e->m_28 &= 0xffffffd0;
    }
    *all = a;
    if (diff)
        *diff = ~a & o;
    return 1;
}

class c_ED_rubber {
public:
    void Draw(unsigned int col);                    // 0x1004c170
    int m_0;
    int m_4, m_8, m_c, m_10;
};

// FUNCTION: GAME 0x1004c170
void c_ED_rubber::Draw(unsigned int col)
{
    s_ED_vtx v[5];
    if (abs(m_4 - m_c) > 20 || abs(m_8 - m_10) > 20) {
        v[0].x = (float)m_4;
        v[0].y = (float)m_8;
        v[1].x = (float)m_c;
        v[1].y = (float)m_8;
        v[2].x = (float)m_c;
        v[2].y = (float)m_10;
        v[3].x = (float)m_4;
        v[3].y = (float)m_10;
        for (int i = 0; i < 4; i++) {
            v[i].c = col;
            v[i].z = 0;
            v[i].w = 1.0f;
        }
        v[4] = v[0];
        g_1077748c->Draw(v, 4, 0x44, 3, 0, 0, 1, 1);
    }
}

// FUNCTION: GAME 0x1004e0f0
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m)
{
    if (!m) {
        return *p;
    }
    c_Vector3 r;
    c_Vector3 *q = p;
    float w = 1.0f / (q->x * m->m[0][3] + q->z * m->m[2][3] + q->y * m->m[1][3] + m->m[3][3]);
    float v = (q->x * m->m[0][0] + q->z * m->m[2][0] + q->y * m->m[1][0] + m->m[3][0]) * w;
    r.x = v;
    r.y = (q->x * m->m[0][1] + q->z * m->m[2][1] + q->y * m->m[1][1] + m->m[3][1]) * w;
    r.z = (q->x * m->m[0][2] + q->z * m->m[2][2] + q->y * m->m[1][2] + m->m[3][2]) * w;
    return r;
}

// FUNCTION: GAME 0x1004e380
unsigned int ED_NodeProps(s_NOD *n)
{
    unsigned int f = 0;
    switch (n->m_7c) {
    case 7:
        f = 2;
        if (n->m_80->m_20 & 1)
            f = 6;
        break;
    case 1: {
        c_ED_data *d = n->m_80;
        f = 0x40;
        if (d && d->m_18 && d->m_18->m_4 > 0)
            f = 0x48;
        break;
    }
    case 8:
        f = 0x20;
        break;
    case 9:
        f = 0x80;
        break;
    case 10:
        f = 0x800;
        break;
    case 13:
        f = 0x4000;
        break;
    case 14:
        f = 0x2000;
        break;
    case 15:
        return 0;
    case 16:
        f = 0x8000;
        break;
    case 17:
        f = 0x10000;
        break;
    case 0x101:
        f = 0x400;
        break;
    case 0x102:
        f = 0x1000;
        break;
    case 0x103:
        f = 0x20000;
        break;
    case 0x104:
        f = 0x40000;
        break;
    case 0x105:
        f = 0x80000;
        break;
    case 0x12:
        f = 0x100000;
        break;
    case 0x13:
        f = 0x200000;
        break;
    case 0x106:
        f = 0x400000;
        break;
    }
    if (n->m_58 & 8) {
        f |= 1;
        if (!n->m_7c)
            f |= 0x100;
    }
    if (!(f & 0xdec80))
        f |= 0x200;
    return f;
}

extern int g_1054d330;
extern int g_1054d8b0;
extern int g_1054d8b4;
extern int g_1054d8b8;
unsigned int ED_SelProps();                         // 0x1004e610

// FUNCTION: GAME 0x1004e690
void ED_ApplySelView(int on)
{
    if (on) {
        if (!g_1054d330)
            return;
        s_NOD *n = g_1022fc70.First();
        unsigned int f = ED_SelProps();
        if (f & 8) {
            if (g_1054d8b0)
                n->m_80->m_18->m_1c = g_1054d8b8;
            else
                n->m_80->m_18->m_1c = -1;
            if (!g_1054d8b4)
                n->m_80->m_18->m_0 &= ~1;
            else
                n->m_80->m_18->m_0 |= 1;
        } else if (f & 0x100000)
            n->m_80->m_10 = g_1054d8b4;
    } else {
        s_NOD *n = g_1022fc70.First();
        if (ED_SelProps() & 8)
            n->m_80->m_18->m_1c = -1;
    }
}

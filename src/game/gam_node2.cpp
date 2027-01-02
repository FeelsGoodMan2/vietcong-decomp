// game.dll - c_GAM_node users that must not see MarkDirty or the ref8 bodies inline.
#include <windows.h>
#include <stdlib.h>
#include <logs.h>
#include <math.h>
#include "gam_obj.h"

class c_GAM_ref8 {
public:
    int Acquire();                                  // 0x100054e0
    void Release();                                 // 0x100054f0
};

class c_GAM_resNode : public c_GAM_node {
public:
    int SetRes(c_GAM_ref8 *r, unsigned int i);      // 0x1000a000

    unsigned char _e4[0x30];
    c_GAM_ref8 *m_res2[9];          // +0x114
};

// FUNCTION: GAME 0x1000a000
int c_GAM_resNode::SetRes(c_GAM_ref8 *r, unsigned int i)
{
    if (i >= 9)
        return 7;
    if (m_res2[i])
        m_res2[i]->Release();
    if (r)
        r->Acquire();
    m_res2[i] = r;
    MarkDirty();
    return 0;
}

class c_GAM_styleNode : public c_GAM_node {
public:
    void SetStyle(unsigned char f);                 // 0x10015c20

    unsigned char _e4[0xc];
    unsigned int m_style;           // +0xf0
};

// FUNCTION: GAME 0x10015c20
void c_GAM_styleNode::SetStyle(unsigned char f)
{
    unsigned int old = m_style;
    unsigned int v = old;
    if (f & 1)
        v = (v & ~2) | 1;
    if (f & 2)
        v = (v & ~1) | 2;
    if (f & 4)
        v = (v & ~8) | 4;
    if (f & 8)
        v = (v & ~4) | 8;
    if (f & 0x10)
        v |= 0x10;
    if (v != old) {
        m_style = v;
        MarkDirty();
    }
}

struct s_GAM_cell {
    int m_00;                       // +0x00
    int m_04;                       // +0x04
    c_GAM_flag01 m_08;              // +0x08
    int m_10;                       // +0x10
};

struct s_GAM_cellRow {
    s_GAM_cell **m_cells;           // +0x00
};

struct s_GAM_colHdr {
    unsigned char _00[8];
    c_GAM_flag01 m_name;            // +0x08
};

class c_GAM_grid {
public:
    int GetCell(unsigned int row, unsigned int col, s_GAM_cell *out); // 0x10017ad0
    int GetMetric(int which);                       // 0x100184c0
    int SetColName(unsigned int col, const c_GAM_flag01 &s); // 0x10017aa0

    unsigned char _00[0x110];
    s_GAM_cellRow **m_rows;         // +0x110
    unsigned char _114[0x4];
    unsigned int m_numRows;         // +0x118
    s_GAM_colHdr *m_cols;           // +0x11c
    unsigned char _120[0x4];
    unsigned int m_numCols;         // +0x124
    unsigned char _128[0x10];
    int m_138;                      // +0x138
    int m_13c;                      // +0x13c
    int m_140;                      // +0x140
    int m_144;                      // +0x144
    int m_148;                      // +0x148
};

// FUNCTION: GAME 0x10017ad0
int c_GAM_grid::GetCell(unsigned int row, unsigned int col, s_GAM_cell *out)
{
    if (row < m_numRows && col < m_numCols) {
        s_GAM_cell *c = m_rows[row]->m_cells[col];
        if (c) {
            out->m_00 = c->m_00;
            out->m_10 = c->m_10;
            out->m_04 = c->m_04;
            out->m_08 = c->m_08;
            return 0;
        }
    }
    return -1;
}

// FUNCTION: GAME 0x100184c0
int c_GAM_grid::GetMetric(int which)
{
    switch (which) {
    case 1:
        return m_13c;
    case 2:
        return m_138;
    case 3:
        return m_140;
    case 4:
        return m_148;
    case 5:
        return m_144;
    }
    return -1;
}

struct c_GAM_vec3f {
    c_GAM_vec3f() {}
    c_GAM_vec3f(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
    c_GAM_vec3f Add(float a, float b, float c) const; // 0x10020a10
    c_GAM_vec3f Sub(float a, float b, float c) const; // 0x100249b0
    c_GAM_vec3f Cross(float a, float b, float c) const; // 0x10024fc0
    void Normalize();                               // 0x10025020
    c_GAM_vec3f Div(float s) const;                 // 0x10041cd0

    float x, y, z;
};

// FUNCTION: GAME 0x10020a10
c_GAM_vec3f c_GAM_vec3f::Add(float a, float b, float c) const
{
    c_GAM_vec3f r;
    r.x = a + x;
    r.y = b + y;
    r.z = c + z;
    return r;
}

// FUNCTION: GAME 0x10020f80
c_GAM_vec3f GAM_VecScale(float s, const c_GAM_vec3f &v)
{
    c_GAM_vec3f r;
    r.x = s * v.x;
    r.y = s * v.y;
    r.z = s * v.z;
    return r;
}

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0

struct s_GAM_ptrArr {
    unsigned int RemoveAt(unsigned int i);          // 0x1001ef20

    int *m_data;                    // +0x00
    unsigned int m_cap;             // +0x04
    unsigned int m_count;           // +0x08
};

// FUNCTION: GAME 0x1001ef20
unsigned int s_GAM_ptrArr::RemoveAt(unsigned int i)
{
    if (i >= m_count)
        return 0;
    GAM_CopyMem(&m_data[i], &m_data[i + 1], (m_count - i) * 4);
    m_count--;
    GAM_ZeroMem(&m_data[m_count], 4);
    return m_count;
}

class c_GAM_escInner {
public:
    unsigned char _00[0xf0];
    int *m_f0;                      // +0xf0
    int *m_f4;                      // +0xf4
};

class c_GAM_escNode2 : public c_GAM_node {
public:
    int Func_10001b70(int a, int b, int c);         // 0x10001b70
    int Handle(unsigned int a, int b, int c);       // 0x1001c0c0

    unsigned char _e4[0xc];
    c_GAM_escInner *m_f0;           // +0xf0
};

// FUNCTION: GAME 0x1001c0c0
int c_GAM_escNode2::Handle(unsigned int a, int b, int c)
{
    if (a >= 0x10 && a <= 0x11 && a == 0x10) {
        if ((short)b == 0x1b) {
            c_GAM_escInner *p = m_f0;
            *p->m_f0 = 0x1e;
            *p->m_f4 = 0;
        }
        return 1;
    }
    return Func_10001b70(a, b, c);
}

// FUNCTION: GAME 0x100249b0
c_GAM_vec3f c_GAM_vec3f::Sub(float a, float b, float c) const
{
    c_GAM_vec3f r;
    r.x = x - a;
    r.y = y - b;
    r.z = z - c;
    return r;
}

// FUNCTION: GAME 0x10024fc0
c_GAM_vec3f c_GAM_vec3f::Cross(float a, float b, float c) const
{
    c_GAM_vec3f r;
    r.x = c * y - b * z;
    r.y = a * z - c * x;
    r.z = b * x - a * y;
    return r;
}

// FUNCTION: GAME 0x10025020
void c_GAM_vec3f::Normalize()
{
    float l = (float)sqrt(x * x + y * y + z * z);
    if (l > 0.0f) {
        float inv = 1.0f / l;
        x *= inv;
        y *= inv;
        z *= inv;
    }
}

// FUNCTION: GAME 0x1002f040
c_GAM_vec3f GAM_VecScaleR(const c_GAM_vec3f &v, float s)
{
    c_GAM_vec3f r;
    r.x = s * v.x;
    r.y = s * v.y;
    r.z = s * v.z;
    return r;
}

struct s_GAM_blk30 {
    int m[12];
};

class c_GAM_blkList {
public:
    int SetBlock(unsigned int i, const s_GAM_blk30 *src, int unused); // 0x10024ef0
    unsigned int GetNum() const { return m_num; }

    unsigned char _00[0x1b0];
    s_GAM_blk30 **m_blocks;         // +0x1b0
    unsigned char _1b4[0x4];
    unsigned int m_num;             // +0x1b8
};

// Number of keys of one kind; the same switch as c_GAM_par2::Count, for the keys that this class knows.
static __forceinline unsigned int CountKeys(const c_GAM_blkList *l, int type)
{
    switch (type) {
    case 1:
        return l->GetNum();
    }
    return 0;
}

// FUNCTION: GAME 0x10024ef0
int c_GAM_blkList::SetBlock(unsigned int i, const s_GAM_blk30 *src, int unused)
{
    if (!src)
        return -7;
    if (i >= CountKeys(this, 1))
        return -6;
    *m_blocks[i] = *src;
    return 0;
}

// FUNCTION: GAME 0x1002aa20
int GAM_ListSelData(HWND h, int *outIdx)
{
    int i = SendDlgItemMessageA(h, 0x493, 0x19f, 0, 0);
    if (i == -1)
        return 0;
    if (outIdx)
        *outIdx = i;
    int r = SendDlgItemMessageA(h, 0x493, 0x199, i, 0);
    return r == -1 ? 0 : r;
}

struct s_GAM_arr8 {
    unsigned int RemoveAt(unsigned int i);          // 0x10034880

    double *m_data;                 // +0x00
    unsigned int m_cap;             // +0x04
    unsigned int m_count;           // +0x08
};

// FUNCTION: GAME 0x10034880
unsigned int s_GAM_arr8::RemoveAt(unsigned int i)
{
    if (i >= m_count)
        return 0;
    GAM_CopyMem(&m_data[i], &m_data[i + 1], (m_count - i) * 8);
    m_count--;
    GAM_ZeroMem(&m_data[m_count], 8);
    return m_count;
}

int GAM_StrCmpI(const char *a, const char *b);     // 0x10023250
int GAM_StrLen(const char *s);                      // 0x10023340

struct s_GAM_namedDef {
    unsigned char _00[0x20];
    char m_name[1];                 // +0x20
};

struct s_GAM_namedRef {
    s_GAM_namedDef *m_def;          // +0x00
};

struct s_GAM_namedList {
    s_GAM_namedRef *Get(unsigned int i) { return i >= m_count ? NULL : m_items[i]; }
    int Find(const char *name);                     // 0x100338e0

    s_GAM_namedRef **m_items;       // +0x00
    unsigned int m_cap;             // +0x04
    unsigned int m_count;           // +0x08
};

// FUNCTION: GAME 0x100338e0
int s_GAM_namedList::Find(const char *name)
{
    if (name && GAM_StrLen(name)) {
        for (unsigned int i = 0; i < m_count; i++)
            if (!GAM_StrCmpI(name, Get(i)->m_def->m_name))
                return i;
    }
    return -1;
}

// FUNCTION: GAME 0x10041cd0
c_GAM_vec3f c_GAM_vec3f::Div(float s) const
{
    c_GAM_vec3f r;
    r.x = x / s;
    r.y = y / s;
    r.z = z / s;
    return r;
}

struct s_GAM_tnode {
    unsigned char _00[0x50];
    int m_50;                       // +0x50
    int m_54;                       // +0x54
    unsigned int m_58;              // +0x58
    unsigned char _5c[0xc];
    unsigned int m_num;             // +0x68
    s_GAM_tnode **m_kids;           // +0x6c
};

int GAM_100430b0(s_GAM_tnode *n);                   // 0x100430b0

// FUNCTION: GAME 0x10043280
int GAM_TreeAny(s_GAM_tnode *n)
{
    if (!GAM_100430b0(n))
        return 1;
    for (unsigned int i = 0; i < n->m_num; i++)
        if (GAM_TreeAny(n->m_kids[i]))
            return 1;
    return 0;
}

// FUNCTION: GAME 0x100432d0
s_GAM_tnode *GAM_TreeFind(s_GAM_tnode *n, unsigned __int64 id)
{
    if (id == *(unsigned __int64 *)&n->m_50)
        return n;
    for (unsigned int i = 0; i < n->m_num; i++) {
        if (n->m_kids[i]) {
            s_GAM_tnode *r = GAM_TreeFind(n->m_kids[i], id);
            if (r)
                return r;
        }
    }
    return NULL;
}

// FUNCTION: GAME 0x100469d0
void GAM_TreeMark(s_GAM_tnode *n, int self)
{
    n->m_58 |= 0x10;
    if (!self) {
        for (unsigned int i = 0; i < n->m_num; i++)
            if (!(n->m_kids[i]->m_58 & 8))
                GAM_TreeMark(n->m_kids[i], 0);
    }
}

// FUNCTION: GAME 0x10038a30
HMENU GAM_FindMenu(HMENU m, UINT id)
{
    int n = GetMenuItemCount(m);
    for (int i = 0; i < n; i++) {
        if (id == GetMenuItemID(m, i))
            return m;
        HMENU s = GetSubMenu(m, i);
        if (s) {
            HMENU r = GAM_FindMenu(s, id);
            if (r)
                return r;
        }
    }
    return NULL;
}

// FUNCTION: GAME 0x10046990
void GAM_TreeUnmark(s_GAM_tnode *n)
{
    n->m_58 &= ~0x10;
    for (unsigned int i = 0; i < n->m_num; i++)
        GAM_TreeUnmark(n->m_kids[i]);
}

struct s_GAM_hvec {
    unsigned char _00[0x30];
    float m_30, m_34, m_38, m_3c;   // +0x30
};

static const c_GAM_vec3f g_vecZero(0.0f, 0.0f, 0.0f);

// FUNCTION: GAME 0x100499d0
c_GAM_vec3f GAM_Dehomogenize(const s_GAM_hvec *h)
{
    if (!h) {
        c_GAM_vec3f z;
        memset(&z, 0, sizeof(z));
        return z;
    }
    c_GAM_vec3f r;
    float inv = 1.0f / h->m_3c;
    r.x = inv * h->m_30;
    r.y = inv * h->m_34;
    r.z = inv * h->m_38;
    return r;
}

extern HANDLE g_heap;

struct s_GAM_lnode {
    void *m_data;                   // +0x00
    int m_04;                       // +0x04
    s_GAM_lnode *m_next;            // +0x08
    s_GAM_lnode *m_child;           // +0x0c
};

// FUNCTION: GAME 0x10052e10
s_GAM_lnode *GAM_FreeLNodes(s_GAM_lnode *n)
{
    while (n) {
        s_GAM_lnode *cur = n;
        n = n->m_next;
        if (cur->m_child)
            GAM_FreeLNodes(cur->m_child);
        if (cur->m_data) {
            HeapFree(g_heap, 0, cur->m_data);
            cur->m_data = NULL;
        }
        if (cur)
            HeapFree(g_heap, 0, cur);
    }
    return n;
}

struct s_GAM_ent40 {
    int m[10];
};

class c_GAM_stack40 {
public:
    void Pop();                                     // 0x10085f30

    unsigned char _00[0x14c];
    unsigned int m_count;           // +0x14c
    s_GAM_ent40 *m_items;           // +0x150
    unsigned int m_cur;             // +0x154
};

// FUNCTION: GAME 0x10085f30
void c_GAM_stack40::Pop()
{
    if (m_count) {
        m_count--;
        m_items[m_cur] = m_items[m_count];
        if (m_cur == m_count)
            m_cur = m_count - 1;
    }
}

struct s_GAM_selfFree {
    void Free(int self);                            // 0x10085f80

    int m_00;                       // +0x00
    void *m_04;                     // +0x04
};

// FUNCTION: GAME 0x10085f80
void s_GAM_selfFree::Free(int self)
{
    if (m_04) {
        HeapFree(g_heap, 0, m_04);
        m_04 = NULL;
    }
    if (self && this)
        HeapFree(g_heap, 0, this);
}

// FUNCTION: GAME 0x100ea210
unsigned int GAM_TokenLen(const char *s)
{
    unsigned int i = 0;
    unsigned int n = GAM_StrLen(s);
    while ((i < n && (s[i] == ' ' || s[i] == '=' || s[i] == '"')) || s[i] == '(' || s[i] == ')' || s[i] == ',')
        i++;
    return i;
}

struct s_GAM_twoBufs {
    unsigned char _00[0x20];
    void *m_20;                     // +0x20
    void *m_24;                     // +0x24
};

// FUNCTION: GAME 0x100eeab0
int GAM_FreeTwoBufs(int unused, s_GAM_twoBufs *p)
{
    if (p->m_24) {
        HeapFree(g_heap, 0, p->m_24);
        p->m_24 = NULL;
    }
    if (p->m_20) {
        HeapFree(g_heap, 0, p->m_20);
        p->m_20 = NULL;
    }
    if (p)
        HeapFree(g_heap, 0, p);
    return 1;
}

struct s_GAM_v16arr {
    s_GAM_v16arr(int tag, const void *src, unsigned int n); // 0x101025c0

    void *m_data;                   // +0x00
    unsigned int m_cap;             // +0x04
    unsigned int m_num;             // +0x08
    int m_0c;                       // +0x0c
    int m_tag;                      // +0x10
};

// FUNCTION: GAME 0x101025c0
s_GAM_v16arr::s_GAM_v16arr(int tag, const void *src, unsigned int n)
{
    m_tag = tag;
    m_cap = n;
    m_num = n;
    m_0c = 0;
    m_data = HeapAlloc(g_heap, 0, n * 16);
    GAM_CopyMem(m_data, src, n * 16);
}

class c_GAM_refObj {
public:
    c_GAM_refObj(struct s_GAM_rcInit *p);           // 0x100012f0
    virtual ~c_GAM_refObj();
    void Release();                                 // 0x100018a0
};

struct s_GAM_quad16 {
    int m[4];
};

struct s_GAM_rec5Src {
    int m_00, m_04, m_08, m_0c;
    s_GAM_quad16 *m_10;             // +0x10
};

struct s_GAM_rec5 {
    s_GAM_rec5(const s_GAM_rec5Src &s);             // 0x10105260
    void ReleaseAll();                              // 0x101052b0

    int m_00;                       // +0x00
    int m_04, m_08, m_0c, m_10;     // +0x04
    s_GAM_quad16 m_14;              // +0x14
    c_GAM_refObj *m_refs[5];        // +0x24
};

// FUNCTION: GAME 0x10105260
s_GAM_rec5::s_GAM_rec5(const s_GAM_rec5Src &s)
{
    m_04 = s.m_08;
    m_08 = s.m_0c;
    m_0c = s.m_00;
    m_10 = s.m_04;
    m_14 = *s.m_10;
    m_refs[0] = NULL;
    m_refs[1] = NULL;
    m_refs[2] = NULL;
    m_refs[3] = NULL;
    m_refs[4] = NULL;
}

// FUNCTION: GAME 0x101052b0
void s_GAM_rec5::ReleaseAll()
{
    if (m_refs[0])
        m_refs[0]->Release();
    if (m_refs[1])
        m_refs[1]->Release();
    if (m_refs[2])
        m_refs[2]->Release();
    if (m_refs[3])
        m_refs[3]->Release();
    if (m_refs[4])
        m_refs[4]->Release();
}

struct s_GAM_plugin {
    void Unload();                                  // 0x101112b0

    int m_00;                       // +0x00
    int m_04;                       // +0x04
    HMODULE m_dll;                  // +0x08
    void (*m_proc)(int *msg);       // +0x0c
};

// FUNCTION: GAME 0x101112b0
void s_GAM_plugin::Unload()
{
    int msg[2];
    msg[0] = 13;
    if (m_proc)
        m_proc(msg);
    if (m_dll) {
        m_proc = NULL;
        FreeLibrary(m_dll);
        m_dll = NULL;
    }
    m_00 = 0;
}

// GLOBAL: GAME 0x1071d050
int g_1071d050;
// GLOBAL: GAME 0x1071d058
HMODULE g_1071d058;
// GLOBAL: GAME 0x1071d05c
void (*g_1071d05c)(int *msg);

// FUNCTION: GAME 0x10111250
void GAM_UnloadPlugin()
{
    int msg[2];
    msg[0] = 13;
    if (g_1071d05c)
        g_1071d05c(msg);
    if (g_1071d058) {
        g_1071d05c = NULL;
        FreeLibrary(g_1071d058);
        g_1071d058 = NULL;
    }
    g_1071d050 = 0;
}

struct s_GAM_snode {
    unsigned char _00[0x68];
    unsigned int m_num;             // +0x68
    s_GAM_snode **m_kids;           // +0x6c
    unsigned char _70[0xc];
    int m_type;                     // +0x7c
};

// FUNCTION: GAME 0x10043b80
int GAM_CollectSectorSpheres(s_GAM_snode *n, c_Vector3 *pos, float *rad)
{
    int r = 0;
    if (n->m_type == 0xd)
        r = COM_SPO_GetSectorBoundingSphere((s_NOD *)n, pos, rad);
    for (unsigned int i = 0; i < n->m_num; i++)
        r += GAM_CollectSectorSpheres(n->m_kids[i], &pos[r], &rad[r]);
    return r;
}

struct s_GAM_rayQ {
    unsigned char _00[0xc];
    c_Vector3 m_0c;                 // +0x0c
    float m_18;                     // +0x18
    int m_1c;                       // +0x1c
    c_Vector3 m_20;                 // +0x20
    int m_2c;                       // +0x2c
    int m_30;                       // +0x30
};

int GAM_100435d0(s_GAM_tnode *n, s_GAM_rayQ *q, c_Vector3 *a, float *d, int *hit, c_Vector3 *b, int c, int e); // 0x100435d0

class c_GAM_rayTree {
public:
    void Query(s_GAM_rayQ *q);                      // 0x10043b10

    unsigned char _00[8];
    s_GAM_tnode *m_08;
};

// FUNCTION: GAME 0x10043b10
void c_GAM_rayTree::Query(s_GAM_rayQ *q)
{
    if (m_08->m_58 & 0x200) {
        q->m_18 = 3.402823466e+38f;
        q->m_1c = 0;
        return;
    }
    float d = 3.402823466e+38f;
    int hit;
    GAM_100435d0(m_08, q, &q->m_0c, &d, &hit, &q->m_20, q->m_2c, q->m_30);
    q->m_18 = d;
    q->m_1c = hit;
}

struct s_GAM_par20 {
    int m_00;
    c_Vector3 m_04;
    int m_10;
};

struct s_GAM_parArr {
    void Get(unsigned int idx, void *out, int n);   // 0x10020fd0
    unsigned char _00[0x10];
};

class c_GAM_par2 {
public:
    int SetA(const s_GAM_par20 *p, int mask);       // 0x10025f80
    int GetA(s_GAM_par20 *out);                     // 0x10025f50
    int GetB(s_GAM_par20 *out);                     // 0x10025ff0
    int SetB(const s_GAM_par20 *p, int mask);       // 0x10026020

    unsigned char _00[0x160];
    s_GAM_par20 m_160;              // +0x160
    s_GAM_par20 m_174;              // +0x174
    int m_188;                      // +0x188
    unsigned char _18c[0x10];
    float m_19c;                    // +0x19c
    unsigned long _1a0;
    int m_1a4;                      // +0x1a4
    unsigned char _1a8[8];
    int **m_1b0;                    // +0x1b0
    unsigned long _1b4;
    unsigned int m_1b8;             // +0x1b8
    int **m_1bc;                    // +0x1bc
    unsigned long _1c0;
    unsigned int m_1c4;             // +0x1c4
    s_GAM_parArr m_1c8;             // +0x1c8
    s_GAM_parArr m_1d8;             // +0x1d8

    unsigned int Count(int type)
    {
        switch (type) {
        case 1:
            return m_1b8;
        case 2:
            if (m_1a4 == 2)
                return m_1c4;
        }
        return 0;
    }
    int GetId(unsigned int idx, int type);          // 0x10025d50
    int Find(int id, int type);                     // 0x10025dc0
    int GetItem(unsigned int idx, void *out, int type); // 0x10024f40
};

// FUNCTION: GAME 0x10025d50
int c_GAM_par2::GetId(unsigned int idx, int type)
{
    if (idx >= Count(type))
        return -6;
    switch (type) {
    case 1:
        return *m_1b0[idx];
    case 2:
        return *m_1bc[idx];
    }
    return -1;
}

// FUNCTION: GAME 0x10025dc0
int c_GAM_par2::Find(int id, int type)
{
    for (unsigned int i = 0; i < Count(type); i++) {
        switch (type) {
        case 1:
            if (*m_1b0[i] == id)
                return i;
            break;
        case 2:
            if (*m_1bc[i] == id)
                return i;
            break;
        }
    }
    return 0x80000001;
}

// FUNCTION: GAME 0x10025f80
int c_GAM_par2::SetA(const s_GAM_par20 *p, int mask)
{
    if (p && m_1a4 == 2) {
        if (mask == 0xf) {
            m_160 = *p;
            return 1;
        }
        if (mask & 1)
            m_160.m_00 = p->m_00;
        if (mask & 2)
            m_160.m_04 = p->m_04;
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10026020
int c_GAM_par2::SetB(const s_GAM_par20 *p, int mask)
{
    if (p && m_1a4 == 2) {
        if (mask == 0xf) {
            m_174 = *p;
            return 1;
        }
        if (mask & 1)
            m_174.m_00 = p->m_00;
        if (mask & 2)
            m_174.m_04 = p->m_04;
        return 1;
    }
    return 0;
}

struct s_GAM_lnk {
    unsigned long _00;
    s_GAM_lnk *m_next;
};

struct s_GAM_lnkOwner {
    unsigned char _00[0x3c];
    s_GAM_lnk *m_3c;
};

struct s_GAM_fnode {
    unsigned char _00[0x68];
    unsigned int m_num;             // +0x68
    s_GAM_fnode **m_kids;           // +0x6c
    unsigned char _70[0xc];
    int m_type;                     // +0x7c
    s_GAM_lnkOwner *m_80;           // +0x80
};

// FUNCTION: GAME 0x10039780
void GAM_FreeNodeLinks(s_GAM_fnode *n)
{
    if (n->m_type == 1) {
        s_GAM_lnkOwner *o = n->m_80;
        if (o && o->m_3c) {
            do {
                s_GAM_lnk *p = o->m_3c;
                o->m_3c = p->m_next;
                if (p)
                    HeapFree(g_heap, 0, p);
            } while (o->m_3c);
        }
    }
    for (unsigned int i = 0; i < n->m_num; i++)
        GAM_FreeNodeLinks(n->m_kids[i]);
}

struct s_GAM_mat44 {
    float m[4][4];
};

// FUNCTION: GAME 0x10033250
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b)
{
    s_GAM_mat44 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; 4 > k; k++)
                r.m[i][j] += a.m[k][j] * b.m[i][k];
        }
    }
    return r;
}

struct s_GAM_cnode;

struct s_GAM_cnodeObj {
    unsigned long _00;
    char *m_04;
};

struct s_GAM_cnode {
    unsigned char _00[0x58];
    unsigned int m_58;              // +0x58
    unsigned char _5c[0xc];
    unsigned int m_num;             // +0x68
    s_GAM_cnode **m_kids;           // +0x6c
    unsigned char _70[0xc];
    int m_type;                     // +0x7c
    s_GAM_cnodeObj *m_80;           // +0x80
};

struct s_GAM_cent {
    int Set(s_GAM_cnode *n);                        // 0x100d2fe0
    unsigned char _00[0x10];
};

class c_GAM_ccoll {
public:
    void Collect(s_GAM_cnode *n);                   // 0x100d3250

    unsigned int m_count;
    s_GAM_cent *m_ents;
};

// FUNCTION: GAME 0x100d3250
void c_GAM_ccoll::Collect(s_GAM_cnode *n)
{
    if (n->m_type == 0x10) {
        s_GAM_cnodeObj *o = n->m_80;
        if (o && o->m_04 && o->m_04[0] != 0) {
            if (!m_ents)
                m_count++;
            else if (m_ents[m_count].Set(n))
                m_count++;
        }
    }
    for (int i = 0; (unsigned int)i < n->m_num; i++) {
        if (n->m_kids[i]->m_58 & 8)
            Collect(n->m_kids[i]);
    }
}

struct s_GAM_m16 {
    float m[16];
};

class c_GAM_posObj {
public:
    void Func_10032ee0(s_GAM_m16 *m);               // 0x10032ee0
    c_Vector3 GetPos();                             // 0x100427e0

    unsigned char _00[0xc];
    s_GAM_m16 m_0c;
};

// FUNCTION: GAME 0x100427e0
c_Vector3 c_GAM_posObj::GetPos()
{
    s_GAM_m16 tmp;
    Func_10032ee0(&tmp);
    const s_GAM_m16 *m = &m_0c;
    if (!m) {
        c_Vector3 z;
        memset(&z, 0, sizeof(z));
        return z;
    }
    float w = 1.0f / m->m[15];
    c_Vector3 r;
    r.x = w * m->m[12];
    r.y = w * m->m[13];
    r.z = w * m->m[14];
    return r;
}

// FUNCTION: GAME 0x10032be0
float GAM_ParRange(c_GAM_par2 *p, float *a, float *b)
{
    float f0 = (float)(p->GetId(0, 1) - p->m_188) / p->m_19c;
    float f1 = (float)(p->GetId(p->m_1b8 - 1, 1) - p->m_188) / p->m_19c;
    if (a)
        *a = f0;
    if (b)
        *b = f1;
    return f1 - f0;
}

// FUNCTION: GAME 0x10024f40
int c_GAM_par2::GetItem(unsigned int idx, void *out, int type)
{
    if (!out)
        return 0;
    if (idx >= Count(type))
        return 0;
    switch (type) {
    case 1:
        m_1c8.Get(idx, out, 5);
        return 1;
    case 2:
        m_1d8.Get(idx, out, 5);
        return 1;
    }
    return 1;
}

struct s_GAM_ent40c {
    void Clear();                                   // 0x100d5a30
    unsigned char _00[0x40];
};

// GLOBAL: GAME 0x1071ba88
unsigned int g_1071ba88;
// GLOBAL: GAME 0x106c91e8
s_GAM_ent40c g_106c91e8[1];

// FUNCTION: GAME 0x100d4d10
void GAM_ClearEnt40()
{
    for (unsigned int i = 0; i < g_1071ba88; i++)
        g_106c91e8[i].Clear();
    g_1071ba88 = 0;
}

// GLOBAL: GAME 0x1071bbe4
int g_1071bbe4;
// GLOBAL: GAME 0x1071bbe0
int g_1071bbe0;
// GLOBAL: GAME 0x1071bad4
c_GAM_refObj *g_1071bad4;
// GLOBAL: GAME 0x1071bbdc
struct s_GAM_free4 *g_1071bbdc;

void GAM_100011b0();                                // 0x100011b0
void GAM_FreeFree4(struct s_GAM_free4 *p);          // 0x100f9cd0

// FUNCTION: GAME 0x100e5d60
void GAM_100e5d60()
{
    if (g_1071bbe4) {
        if (g_1071bbe0) {
            g_1071bad4->Release();
            GAM_100011b0();
        }
        if (g_1071bbdc) {
            GAM_FreeFree4(g_1071bbdc);
            g_1071bbdc = NULL;
        }
    }
}

class c_GAM_mat44 {
public:
    void SetTranslate(const c_Vector3 *v);          // 0x10031f00
    c_GAM_mat44 *Init(int ident);                   // 0x10041d40
    void SetRotZ(float a);                          // 0x100b31e0
    void SetTranslate(float x, float y, float z);   // 0x10041d80

    float m[16];
};

// FUNCTION: GAME 0x10031f00
void c_GAM_mat44::SetTranslate(const c_Vector3 *v)
{
    memset(this, 0, sizeof(*this));
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
    m[12] = v->x;
    m[13] = v->y;
    m[14] = v->z;
}

struct s_GAM_manmSeg {
    unsigned char _00[0x14];
    int m_14;
    int m_18;
    int m_1c;
};

class c_GAM_manm2 {
public:
    float GetDur(unsigned int i);                   // 0x10033940

    s_GAM_manmSeg ***m_00;
    unsigned long _04;
    unsigned int m_08;
};

// FUNCTION: GAME 0x10033940
float c_GAM_manm2::GetDur(unsigned int i)
{
    if (i >= m_08)
        return 0.0f;
    s_GAM_manmSeg **p = m_00[i];
    int n = (*p)->m_18 - (*p)->m_14 + 1;
    return (float)n / (*p)->m_1c;
}

struct s_GAM_out5 {
    int m_00, m_04, m_08, m_0c, m_10;
};

class c_GAM_sl5 {
public:
    void Get(s_GAM_out5 *o);                        // 0x10014c60

    unsigned char _00[0xfc];
    int m_fc, m_100, m_104;
    unsigned char _108[8];
    int m_110;
    unsigned char _114[0x1c];
    int m_130;
};

// FUNCTION: GAME 0x10014c60
void c_GAM_sl5::Get(s_GAM_out5 *o)
{
    o->m_00 = m_fc;
    o->m_04 = m_100;
    o->m_08 = m_104;
    o->m_0c = m_110;
    o->m_10 = m_130;
}

// FUNCTION: GAME 0x10017aa0
int c_GAM_grid::SetColName(unsigned int col, const c_GAM_flag01 &s)
{
    if (col >= m_numCols)
        return -1;
    m_cols[col].m_name = s;
    return 0;
}

// FUNCTION: GAME 0x10025f50
int c_GAM_par2::GetA(s_GAM_par20 *out)
{
    if (out && m_1a4 == 2) {
        *out = m_160;
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10025ff0
int c_GAM_par2::GetB(s_GAM_par20 *out)
{
    if (out && m_1a4 == 2) {
        *out = m_174;
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10041d40
c_GAM_mat44 *c_GAM_mat44::Init(int ident)
{
    if (ident) {
        memset(this, 0, sizeof(*this));
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
    }
    return this;
}

// FUNCTION: GAME 0x10041d80
void c_GAM_mat44::SetTranslate(float x, float y, float z)
{
    memset(this, 0, sizeof(*this));
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
    m[12] = x;
    m[13] = y;
    m[14] = z;
}

// FUNCTION: GAME 0x100b31e0
void c_GAM_mat44::SetRotZ(float a)
{
    float c = (float)cos(a);
    memset(this, 0, sizeof(*this));
    m[15] = 1.0f;
    m[10] = 1.0f;
    float s = (float)sin(a);
    m[0] = c;
    m[1] = -s;
    m[4] = s;
    m[5] = c;
}

struct s_GAM_evt8 {
    int m_type;
    int m_val;
};

class c_GAM_evtQ {
public:
    void Push(s_GAM_evt8 *e);                       // 0x10112070
};

// FUNCTION: GAME 0x101314d0
int GAM_PushEvt9(int v)
{
    s_GAM_evt8 e;
    e.m_type = 9;
    e.m_val = v;
    ((c_GAM_evtQ *)&g_1071d050)->Push(&e);
    return 1;
}

class c_GAM_wtext {
public:
    unsigned int Copy(unsigned short *out, unsigned int n); // 0x1000c410

    unsigned char _00[0xf0];
    unsigned short *m_f0;
    unsigned int m_f4;
};

// FUNCTION: GAME 0x1000c410
unsigned int c_GAM_wtext::Copy(unsigned short *out, unsigned int n)
{
    GAM_CopyMem(out, m_f0, n < m_f4 ? n * 2 : m_f4 * 2);
    return n < m_f4 ? n : m_f4;
}

class c_GAM_sl6 {
public:
    void Get(int *o);                               // 0x10014830

    unsigned char _00[0xfc];
    int m_fc, m_100, m_104, m_108, m_10c;
    unsigned char _110[0x20];
    int m_130;
};

// FUNCTION: GAME 0x10014830
void c_GAM_sl6::Get(int *o)
{
    o[0] = m_fc;
    o[1] = m_100;
    o[3] = m_10c;
    o[2] = m_104;
    o[5] = m_130;
    o[4] = m_108;
}

class c_GAM_hnode2 : public c_GAM_node {
public:
    int Func_10001b70(int a, int b, int c);         // 0x10001b70
    int Func_100185e0(unsigned int code, int a, int b); // 0x100185e0
    int Handle(unsigned int code, int a, int b);    // 0x10018590
};

// FUNCTION: GAME 0x10018590
int c_GAM_hnode2::Handle(unsigned int code, int a, int b)
{
    if (code < 0x10)
        goto base;
    if (code > 0x11)
        goto base;
    if (0 == Func_100185e0(code, a, b)) {
base:
        return Func_10001b70(code, a, b);
    } else {
        return 1;
    }
}

struct s_GAM_stamp {
    int y, mo, d, h, mi, s;
};

// FUNCTION: GAME 0x10023ab0
int GAM_StampToSec(s_GAM_stamp *t)
{
    return ((((t->y * 12 + t->mo) * 31 + t->d) * 24 + t->h) * 60 + t->mi + 0x1bc5500) * 60 + t->s;
}

// FUNCTION: GAME 0x10028c80
c_GAM_mat44 *GAM_MatFromAxes(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, c_GAM_mat44 *m)
{
    float *f = (float *)m;
    f[0] = x->x;
    f[1] = x->y;
    f[2] = x->z;
    f[3] = 0.0f;
    f[4] = y->x;
    f[5] = y->y;
    f[6] = y->z;
    f[7] = 0.0f;
    f[8] = z->x;
    f[9] = z->y;
    f[10] = z->z;
    f[11] = 0.0f;
    f[12] = 0.0f;
    f[13] = 0.0f;
    f[14] = 0.0f;
    f[15] = 1.0f;
    return m;
}

class c_GAM_escNode : public c_GAM_node {
public:
    int Func_10001b70(int a, int b, int c);         // 0x10001b70
    int Handle(unsigned int code, int a, int b);    // 0x1001afc0

    unsigned char _e4[0xc];
    int *m_f0;
    int *m_f4;
};

// FUNCTION: GAME 0x1001afc0
int c_GAM_escNode::Handle(unsigned int code, int a, int b)
{
    if (code >= 0x10 && code <= 0x11) {
        switch (code) {
        case 0x10:
            if ((short)a == 0x1b) {
                Sleep(0);
                *m_f0 = 0x1e;
                *m_f4 = 0;
            }
            return 1;
        }
    }
    return Func_10001b70(code, a, b);
}

// GLOBAL: GAME 0x106c91b8
float g_106c91b8[12];

// FUNCTION: GAME 0x100db610
void GAM_InitAxes()
{
    g_106c91b8[0] = -1.0f;
    g_106c91b8[1] = 0.0f;
    g_106c91b8[2] = 0.0f;
    g_106c91b8[3] = 1.0f;
    g_106c91b8[4] = 0.0f;
    g_106c91b8[5] = 0.0f;
    g_106c91b8[6] = 0.0f;
    g_106c91b8[7] = -1.0f;
    g_106c91b8[8] = 0.0f;
    g_106c91b8[9] = 0.0f;
    g_106c91b8[10] = 1.0f;
    g_106c91b8[11] = 0.0f;
}

class c_GAM_bb60 {
public:
    void Func_10002c40(int a);                      // 0x10002c40
};

// GLOBAL: GAME 0x1071bb60
c_GAM_bb60 *g_1071bb60;
extern unsigned long g_1071bb64;

class c_GAM_menuSnd : public c_GAM_node {
public:
    int Func_10001b70(int a, int b, int c);         // 0x10001b70
    int Handle(int code, int a, int b);             // 0x100e4290
};

// FUNCTION: GAME 0x100e4290
int c_GAM_menuSnd::Handle(int code, int a, int b)
{
    switch (code) {
    case 0x2a:
        if (g_1071bb60) {
            g_1071bb60->Func_10002c40(b);
        ret1:
            return 1;
        }
        break;
    case 0x2b:
        if (g_1071bb60) {
            g_1071bb60->Func_10002c40(0);
            return 1;
        }
        break;
    case 0x2c:
        if (g_1071bb64 == (unsigned long)-1)
            goto ret1;
        SNDS_PlaySound(g_1071bb64, a, 0, 0, 1, 0x80000040, 0, 0);
        return 1;
    }
    return Func_10001b70(code, a, b);
}

class c_GAM_outer {
public:
    int Func_1000b300(int a);                       // 0x1000b300
    int Func_1000b3e0(int a, int b);                // 0x1000b3e0
    int Func_1000b440(int a, int b);                // 0x1000b440
    int Func_1000b580(int a, int b);                // 0x1000b580
    int Get108();                                   // 0x1000b430
    int Func_1000b5a0(int a);                       // 0x1000b5a0
    int Func_1000b400(int a);                       // 0x1000b400
};

struct s_GAM_lbItem {
    int m_id;
    int m_disabled;
    int m_text;
};

// FUNCTION: GAME 0x100e0370
void __stdcall GAM_FillList(c_GAM_outer *l, s_GAM_lbItem *it, unsigned int n, int sel)
{
    int cur = 0xeeeeeeee;
    for (unsigned int i = 0; i < n; i++) {
        int idx = l->Func_1000b300(it[i].m_text);
        l->Func_1000b3e0(idx, it[i].m_id);
        if (it[i].m_disabled)
            l->Func_1000b580(idx, 0);
        else if (cur == 0xeeeeeeee)
            cur = idx;
        if (it[i].m_id == sel)
            cur = idx;
    }
    if (cur != 0xeeeeeeee)
        l->Func_1000b440(cur, 1);
}

class c_GAM_misc {
public:
    int GetF4();                                    // 0x10017ee0
};

class c_GAM_okDlg {
public:
    void Validate();                                // 0x100e0d70

    unsigned char _00[0xf0];
    c_GAM_misc *m_f0;
    unsigned char _f4[0x18];
    c_GAM_node *m_10c;
    c_GAM_outer *m_110[5];
    c_GAM_outer *m_124[5];
    unsigned char _138[0x134];
    int m_26c;
};

// 0 when one of the five lists has no valid selection, else ok
static __forceinline int CheckLists(c_GAM_outer **l, int ok)
{
    for (int i = 0; i < 5; i++, l++) {
        int k = (*l)->Get108();
        if (k == 0xeeeeeeee || !(*l)->Func_1000b5a0(k))
            ok = 0;
    }
    return ok;
}

// FUNCTION: GAME 0x100e0d70
void c_GAM_okDlg::Validate()
{
    int ok = 1;
    int k = m_f0->GetF4();
    if (k == 0xeeeeeeee || !((c_GAM_inner *)m_f0)->Func_1000dff0(k))
        ok = 0;
    c_GAM_outer **l = m_110;
    if (m_26c)
        l = m_124;
    m_10c->Func_10002940(CheckLists(l, ok));
}


class c_GAM_optDlg {
public:
    void Func_1010f7d0(int a);                      // 0x1010f7d0

    unsigned char _00[0xf0];
    unsigned int m_f0;
    int *m_f4;
    unsigned char _f8[0x18];
    c_GAM_outer *m_110;
    unsigned char _114[4];
    c_GAM_outer **m_118;
};

// FUNCTION: GAME 0x1010efe0
int GAM_OptDlgCb(c_GAM_outer *ctl, c_GAM_optDlg *d, int code, int v)
{
    int r = 0;
    switch (code) {
    case 0x701:
        {
            for (unsigned int i = 0; i < d->m_f0; i++) {
                if (d->m_118[i] == ctl) {
                    d->m_f4[i] = d->m_118[i]->Func_1000b400(v);
                    r = 1;
                    break;
                }
            }
        }
        break;
    case 0x101:
        if (ctl == d->m_110) {
            d->Func_1010f7d0(1);
            r = 1;
        }
        break;
    }
    return r;
}

class c_GAM_res20c {
public:
    int Func_10003320(int id, unsigned int *out);   // 0x10003320
};

class c_GAM_scrollTxt : public c_GAM_node {
public:
    int Func_10001b70(int a, int b, int c);         // 0x10001b70
    int Handle(unsigned int code, unsigned int a, int b);

    unsigned char _e4[0x58];
    unsigned char m_13c;            // +0x13c
    unsigned char _13d[3];
    unsigned int m_140;             // +0x140
};

// FUNCTION: GAME 0x10009eb0
int c_GAM_scrollTxt::Handle(unsigned int code, unsigned int a, int b)
{
    if (code == 0x25 && (m_13c & 1) && (m_flags & 0x400) && m_140 < a) {
        Func_100027c0(0x102, 0, 0);
        ((c_GAM_res20c *)m_20)->Func_10003320(0x25, &code);
        m_140 = code + a;
        return 1;
    }
    return Func_10001b70(code, a, b);
}

int GAM_10004a60(const RECT *r, int x, int y);      // 0x10004a60

class c_GAM_bmpPix {
public:
    unsigned int GetPixel(int x, int y);            // 0x10006850
};

class c_GAM_hitNode {
public:
    int HitTest(int x, int y);

    unsigned char _00[0xc];
    RECT m_0c;                      // +0x0c
    unsigned char _1c[0x11c];
    c_GAM_bmpPix *m_138;            // +0x138
};

// FUNCTION: GAME 0x1000a0c0
int c_GAM_hitNode::HitTest(int x, int y)
{
    if (!GAM_10004a60(&m_0c, x, y))
        return 0;
    if (m_138) {
        unsigned char c[8];
        *(unsigned int *)c = m_138->GetPixel(x, y);
        if ((unsigned int)(c[2] + c[1] + c[0]) < 0x20)
            return 0;
    }
    return 1;
}

extern HANDLE g_heap;

struct s_GAM_b5Node {
    unsigned char _00[0x48];
    s_GAM_b5Node *m_next;           // +0x48
};

void GAM_FreeBuf5(s_GAM_b5Node *b);                 // 0x10097a40

struct s_GAM_b5List {
    void *m_00;                     // +0x00
    void *m_04;                     // +0x04
    void *m_08;                     // +0x08
    s_GAM_b5Node *m_head;           // +0x0c
};

// FUNCTION: GAME 0x100988d0
void GAM_FreeB5List(s_GAM_b5List *l)
{
    while (l->m_head) {
        s_GAM_b5Node *n = l->m_head;
        l->m_head = n->m_next;
        GAM_FreeBuf5(n);
    }
    if (l->m_00) {
        HeapFree(g_heap, 0, l->m_00);
        l->m_00 = NULL;
    }
    if (l->m_04) {
        HeapFree(g_heap, 0, l->m_04);
        l->m_04 = NULL;
    }
    if (l->m_08) {
        HeapFree(g_heap, 0, l->m_08);
        l->m_08 = NULL;
    }
    if (l)
        HeapFree(g_heap, 0, l);
}

// FUNCTION: GAME 0x100ab420
float GAM_RandSigned(float a, float b)
{
    if ((rand() % 1001) * 0.001f < 0.5f) {
        b = -b;
        float t = (rand() % 1001) * 0.001f;
        return t * (-a - b) + b;
    }
    float t = (rand() % 1001) * 0.001f;
    return t * (b - a) + a;
}

class c_GAM_nodeF0 : public c_GAM_refObj {
public:
    virtual ~c_GAM_nodeF0();

    unsigned char _04[0x188];
    void *m_18c;                    // +0x18c
    unsigned char _190[0x260];
    void *m_3f0;                    // +0x3f0
    void *m_3f4;                    // +0x3f4
};

// FUNCTION: GAME 0x100fb830
c_GAM_nodeF0::~c_GAM_nodeF0()
{
    if (m_3f0) {
        HeapFree(g_heap, 0, m_3f0);
        m_3f0 = NULL;
    }
    if (m_18c) {
        HeapFree(g_heap, 0, m_18c);
        m_18c = NULL;
    }
    if (m_3f4) {
        HeapFree(g_heap, 0, m_3f4);
        m_3f4 = NULL;
    }
}

#define GAM_HFREE2(x) if (x) { HeapFree(g_heap, 0, x); x = NULL; }

class c_GAM_node948 : public c_GAM_refObj {
public:
    virtual ~c_GAM_node948();

    unsigned char _04[0x118];
    void *m_11c;                    // +0x11c
    void *m_120;                    // +0x120
    unsigned char _124[8];
    void *m_12c;                    // +0x12c
    void *m_130;                    // +0x130
};

// FUNCTION: GAME 0x101001c0
c_GAM_node948::~c_GAM_node948()
{
    GAM_HFREE2(m_12c);
    GAM_HFREE2(m_130);
    GAM_HFREE2(m_11c);
    GAM_HFREE2(m_120);
}

struct s_GAM_n974Sub {
    unsigned char _00[0x14];
    void *m_14;                     // +0x14
};

class c_GAM_node974 : public c_GAM_refObj {
public:
    virtual ~c_GAM_node974();

    unsigned char _04[0x1c8];
    s_GAM_n974Sub *m_1cc;           // +0x1cc
};

// FUNCTION: GAME 0x10100f70
c_GAM_node974::~c_GAM_node974()
{
    if (m_1cc) {
        GAM_HFREE2(m_1cc->m_14);
        GAM_HFREE2(m_1cc);
    }
}

class c_GAM_node198 : public c_GAM_refObj {
public:
    virtual ~c_GAM_node198();

    unsigned char _04[0xec];
    void *m_f0;                     // +0xf0
    unsigned char _f4[8];
    void *m_fc;                     // +0xfc
};

// FUNCTION: GAME 0x1000c1b0
c_GAM_node198::~c_GAM_node198()
{
    GAM_HFREE2(m_f0);
    GAM_HFREE2(m_fc);
}

class c_GAM_node360 : public c_GAM_refObj {
public:
    virtual ~c_GAM_node360();
};

// FUNCTION: GAME 0x100157d0
c_GAM_node360::~c_GAM_node360() {}

struct s_GAM_rcInit {
    unsigned char _00[8];
    int m_08;                       // +0x08
    int m_0c;                       // +0x0c
};

class c_GAM_node2a8 : public c_GAM_refObj {
public:
    c_GAM_node2a8(s_GAM_rcInit *p);

    unsigned char _04[0xec];
    int m_f0, m_f4, m_f8, m_fc;     // +0xf0
    float m_100;                    // +0x100
    int m_104;                      // +0x104
    float m_108;                    // +0x108
    int m_10c;                      // +0x10c
    int m_110;                      // +0x110
    unsigned char _114[0x1c];
    int m_130;                      // +0x130
    int m_134;                      // +0x134
    int m_138;                      // +0x138
    int m_13c;                      // +0x13c
};

// FUNCTION: GAME 0x10013950
c_GAM_node2a8::c_GAM_node2a8(s_GAM_rcInit *p) : c_GAM_refObj(p)
{
    m_f0 = 0;
    m_f4 = 0;
    m_f8 = 0;
    m_fc = 0;
    m_100 = 99.0f;
    m_108 = 1.0f;
    m_104 = 0;
    m_10c = 0;
    m_110 = 0;
    m_13c = 1;
    m_134 = 0;
    m_138 = 0;
    if (p->m_08 > p->m_0c)
        m_130 = 5;
    else
        m_130 = 6;
}

class c_GAM_ptrVecT {
public:
    void Free();                                    // 0x100ea380

    unsigned long _00[2];
    void **m_items;                 // +0x08
    unsigned long _0c;
    unsigned int m_count;           // +0x10
};

class c_GAM_e6d40T {
public:
    void Func_100e6d40();                           // 0x100e6d40
};

struct s_GAM_e6cItem {
    unsigned char _00[0xc];
    c_GAM_ptrVecT *m_0c;
};

class c_GAM_e6cTree {
public:
    int FreeTree(c_GAM_ptrVecT *v);                  // 0x100e6cb0
};

inline void *GAM_PtrVecGet(c_GAM_ptrVecT *v, unsigned int i)
{
    if (i >= v->m_count)
        return NULL;
    return v->m_items[i];
}

// FUNCTION: GAME 0x100e6cb0
int c_GAM_e6cTree::FreeTree(c_GAM_ptrVecT *v)
{
    if (!v)
        return 0;
    for (unsigned int i = 0; i < v->m_count; i++) {
        s_GAM_e6cItem *it = (s_GAM_e6cItem *)GAM_PtrVecGet(v, i);
        if (it->m_0c) {
            FreeTree(it->m_0c);
            c_GAM_ptrVecT *k = it->m_0c;
            if (k) {
                k->Free();
                operator delete(k);
                it->m_0c = NULL;
            }
        }
        if (it) {
            ((c_GAM_e6d40T *)it)->Func_100e6d40();
            operator delete(it);
        }
    }
    return 1;
}

struct s_GAM_res4 {
    void *m_00;
    void *m_04;
    void *m_08;
    void *m_0c;
};

class c_GAM_res4Arr {
public:
    int RemoveAt(unsigned int i);                   // 0x10033800

    s_GAM_res4 **m_data;            // +0x00
    unsigned int m_cap;             // +0x04
    unsigned int m_count;           // +0x08
};

// FUNCTION: GAME 0x10033800
int c_GAM_res4Arr::RemoveAt(unsigned int i)
{
    if (i >= m_count)
        return 0;
    s_GAM_res4 *p = m_data[i];
    if (p->m_00) {
        HeapFree(g_heap, 0, p->m_00);
        p->m_00 = NULL;
    }
    if (p->m_04) {
        HeapFree(g_heap, 0, p->m_04);
        p->m_04 = NULL;
    }
    if (p->m_08) {
        HeapFree(g_heap, 0, p->m_08);
        p->m_08 = NULL;
    }
    if (p->m_0c) {
        HeapFree(g_heap, 0, p->m_0c);
        p->m_0c = NULL;
    }
    if (p)
        HeapFree(g_heap, 0, p);
    if (i < m_count) {
        GAM_CopyMem(&m_data[i], &m_data[i + 1], (m_count - i) * 4);
        m_count--;
        GAM_ZeroMem(&m_data[m_count], 4);
    }
    return 1;
}

int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
int GAM_10012c70(HWND w, unsigned short *text, unsigned short *cap, int a, int b); // 0x10012c70

// FUNCTION: GAME 0x10012f30
int GAM_MsgBoxA(HWND w, const char *text, const char *cap, int a, int b)
{
    unsigned short *wc;
    unsigned short *wt;
    if (cap) {
        wc = (unsigned short *)HeapAlloc(g_heap, 0, GAM_StrLen(cap) * 2 + 2);
        GAM_StrToWcs(wc, cap);
    } else
        wc = NULL;
    if (text) {
        wt = (unsigned short *)HeapAlloc(g_heap, 0, GAM_StrLen(text) * 2 + 2);
        GAM_StrToWcs(wt, text);
    } else
        wt = NULL;
    int r = GAM_10012c70(w, wt, wc, a, b);
    if (wc)
        HeapFree(g_heap, 0, wc);
    if (wt)
        HeapFree(g_heap, 0, wt);
    return r;
}

struct s_GAM_uiStr {
    char *m_00;
    unsigned short *m_04;
    int m_08;
};

int GAM_StrCpy(char *dst, const char *src);         // 0x10023210

// GLOBAL: GAME 0x1021e908
s_GAM_uiStr g_1021e908[0x3ea];

// FUNCTION: GAME 0x10013020
void GAM_SetUiStr(unsigned int id, const char *s)
{
    if (id > 0x3e9)
        return;
    s_GAM_uiStr *e = &g_1021e908[id];
    if (e->m_00) {
        HeapFree(g_heap, 0, e->m_00);
        e->m_00 = NULL;
    }
    if (e->m_04) {
        HeapFree(g_heap, 0, e->m_04);
        e->m_04 = NULL;
    }
    if (!s) {
        e->m_08 = 0;
        return;
    }
    e->m_08 = GAM_StrLen(s);
    e->m_00 = (char *)HeapAlloc(g_heap, 0, e->m_08 + 1);
    GAM_StrCpy(e->m_00, s);
    e->m_04 = (unsigned short *)HeapAlloc(g_heap, 0, e->m_08 * 2 + 2);
    GAM_StrToWcs(e->m_04, s);
}

class c_GAM_editA {
public:
    void MarkDirty();                               // 0x10003170
    int SetTextA(const char *s);                    // 0x1000c2e0

    unsigned char _00[0xf0];
    unsigned short *m_f0;           // +0xf0
    unsigned int m_f4;              // +0xf4
    unsigned char _f8[0xc];
    unsigned int m_104;             // +0x104
    unsigned int m_108;             // +0x108
};

// FUNCTION: GAME 0x1000c2e0
int c_GAM_editA::SetTextA(const char *s)
{
    unsigned int n = strlen(s);
    GAM_ZeroMem(m_f0, m_104 * 2);
    unsigned short *w = (unsigned short *)HeapAlloc(g_heap, 0, n * 2 + 2);
    if (!w)
        return 0;
    GAM_StrToWcs(w, s);
    GAM_CopyMem(m_f0, w, n > m_f4 ? m_f4 * 2 : n * 2);
    m_104 = n;
    if (m_108 > n)
        m_108 = n;
    m_f0[n] = 0;
    HeapFree(g_heap, 0, w);
    MarkDirty();
    return 1;
}

struct s_GAM_tnodeR {
    void Remove(s_GAM_tnodeR **child);               // 0x10042730

    s_GAM_tnodeR *m_00;
    unsigned int m_04;
    s_GAM_tnodeR ***m_08;
    unsigned char _0c[0x50];
    void *m_5c;
    int m_60;
    s_GAM_tnodeR *m_64;
    void *m_68;
};

// FUNCTION: GAME 0x10042730
void s_GAM_tnodeR::Remove(s_GAM_tnodeR **child)
{
    if (child) {
        unsigned int i;
        for (i = 0; i < m_04; i++)
            if (m_08[i] == child)
                break;
        m_04--;
        m_08[i] = m_08[m_04];
    }
    if (--m_60 == 0) {
        if (m_00)
            m_00->Remove(&m_64);
        if (m_08) {
            HeapFree(g_heap, 0, m_08);
            m_08 = NULL;
        }
        if (m_68) {
            HeapFree(g_heap, 0, m_68);
            m_68 = NULL;
        }
        if (m_5c) {
            HeapFree(g_heap, 0, m_5c);
            m_5c = NULL;
        }
        if (this)
            HeapFree(g_heap, 0, this);
    }
}

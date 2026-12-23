// logs.dll: lightmap generator (LMG), pages, texture cache, growing arrays and release of the whole state.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

class c_Vector2 {
public:
    float x, y;
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

class c_Matrix {
public:
    float m[16];
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

struct s_LM_vert {
    float m_0;
    c_Vector2 m_uv;             // +0x04
    c_Vector2 m_e1;             // +0x0c
    c_Vector2 m_e2;             // +0x14
};

struct s_LM_arr {
    void **m_p;                 // +0x00
    unsigned int m_n;           // +0x04
    void Free()
    {
        BES_FREE(m_p);
        m_p = 0;
        m_n = 0;
    }
    void AddUnique(void *e); // 0x10071b00
    void Clear(); // 0x10071ba0
};

struct s_LM_arr2 {
    void **m_p;                 // +0x00
    unsigned int m_n;           // +0x04
    void Free()
    {
        BES_FREE(m_p);
        m_n = 0;
    }
    void Add(void *e); // 0x10072800
    void Remove(void *e); // 0x10072870
    void Clear(); // 0x10072950
};

struct s_LM_mat {
    int m_0;
    s_LM_mat *m_next;           // +0x04
    int _08[4];
    int m_18;                   // +0x18
};

struct s_LM_face {
    int _00[56];
    int m_id[3];                // +0xe0
    int m_group;                // +0xec
    int _f0[11];
    c_Vector2 m_uv[3];          // +0x11c
    int _134;
    s_LM_mat *m_138;            // +0x138
    int _13c[4];
    s_LM_vert *m_14c;           // +0x14c
    s_LM_arr m_150;             // +0x150
    class c_LM_page *m_page;    // +0x158
    s_LM_arr2 m_15c;            // +0x15c
    int m_164;

    void Release(); // 0x10072980
};

class c_LM_page {
public:
    int m_0;
    int m_refs;                 // +0x04
    int m_w;                    // +0x08
    int m_h;                    // +0x0c
    unsigned int m_n;           // +0x10
    s_LM_vert **m_arr;          // +0x14
    c_LM_page *m_prev;          // +0x18
    c_LM_page *m_next;          // +0x1c

    ~c_LM_page(); // 0x10071890
    int CalcSize(); // 0x100718f0
    int Add(s_LM_face *f); // 0x10071a40
};

struct s_LM_tex {
    s_LM_tex *m_prev;           // +0x00
    s_LM_tex *m_next;           // +0x04
    float m_w;                  // +0x08
    float m_h;                  // +0x0c
    int m_10;                   // +0x10
    int m_id;                   // +0x14
    void *m_data;               // +0x18
    s_LM_tex() throw();
    ~s_LM_tex(); // 0x100848b0
};

struct s_LM_obj3 {
    int _00[16];
    struct s_LM_i3d *m_40;      // +0x40
    int _44[6];
    int m_5c;                   // +0x5c
};

struct s_LM_link {
    int m_0;                    // +0x00
    s_LM_link *m_next;          // +0x04
};

struct s_LM_i3d {
    int _00[36];
    s_LM_link *m_90;            // +0x90
};

struct s_LM_obj {
    s_LM_obj3 *m_0;             // +0x00
    int _04[2];
    unsigned int m_n;           // +0x0c
    s_LM_face **m_p;            // +0x10
    int _14[24];

    void Free()
    {
        BES_FREE(m_p);
        m_p = 0;
        m_n = 0;
    }
};

class c_LM_70 {
public:
    unsigned int m_n;           // +0x00
    s_LM_face *m_f;             // +0x04

    ~c_LM_70(); // 0x10072750
};

struct s_LM_faces {
    unsigned int m_n;           // +0x00
    s_LM_face *m_f;             // +0x04

    ~s_LM_faces()
    {
        if (m_f) {
            for (unsigned int i = 0; i < m_n; i++) {
                s_LM_face *e = &m_f[i];
                e->m_15c.Clear();
                e->m_150.Clear();
            }
            BES_FREE(m_f);
            m_n = 0;
        }
    }
};

struct s_LM_cell {
    int _00[12];
    s_LM_cell *m_prev;          // +0x30
    s_LM_cell *m_next;          // +0x34
    c_Vector3 m_min;            // +0x38
    c_Vector3 m_max;            // +0x44
    unsigned int m_n;           // +0x50
    unsigned char *m_buf;       // +0x54
    unsigned int m_size;        // +0x58
    int m_5c;
    int m_60;
    void Delete(); // 0x1006f9c0
    void Resize(unsigned int n); // 0x100729e0
};

struct s_LM_list {
    s_LM_cell *m_first;         // +0x00
    s_LM_cell *m_last;          // +0x04
    int m_n;                    // +0x08

    ~s_LM_list()
    {
        while (m_first) {
            s_LM_cell *c = m_first;
            s_LM_cell *n = c->m_next;
            c->Delete();
            m_first = n;
        }
        m_n = 0;
        m_last = 0;
    }
};

struct s_LMG_app {
    int _00[2];
    c_LM_page *m_page;          // +0x08
    c_LM_page *m_pageLast;      // +0x0c
    s_LM_tex *m_tex;            // +0x10
    s_LM_tex *m_texLast;        // +0x14
    int _18[13];
    unsigned long m_flags;      // +0x4c
    int _50[5];
    unsigned int m_nObj;        // +0x64
    struct s_LM_obj *m_obj;     // +0x68
    struct s_LM_faces *m_6c;    // +0x6c
    class c_LM_70 *m_70;        // +0x70
    int _74[2];
    float m_prog1;              // +0x7c
    float m_prog2;              // +0x80
    unsigned int m_pos1;        // +0x84
    unsigned int m_pos2;        // +0x88
    int m_8c;                   // +0x8c
    int _90[16];
    c_Vector3 m_min;            // +0xd0
    c_Vector3 m_max;            // +0xdc
    int _e8[6];
    HWND m_dlg;                 // +0x100
    int _104[1035];
    s_LM_list *m_1130;          // +0x1130
    s_LM_cell *m_cell;          // +0x1134

    void Release(); // 0x10071bd0
    s_LM_tex *FindTex(int id); // 0x10071d60
    s_LM_tex *LoadTex(s_LM_obj3 *o, int b); // 0x10071d80
};

extern s_LMG_app *g_10372924;

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual int GetTexSize(void *tex, unsigned int *w, unsigned int *h); // +0x1a4
    virtual int ReadTex(s_LM_obj3 *o, void *out); // +0x1a8
    virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116();
    virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120(); virtual void v121();
    virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126();
    virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136();
    virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140(); virtual void v141();
    virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145(); virtual void v146();
    virtual void v147(); virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156();
    virtual void v157(); virtual void v158(); virtual void v159(); virtual void v160(); virtual void v161();
    virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166();
    virtual void v167(); virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171();
    virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175(); virtual void v176();
    virtual void v177(); virtual void v178(); virtual void v179(); virtual void v180(); virtual void v181();
    virtual void v182(); virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186();
    virtual void v187(); virtual void v188(); virtual void v189();
    virtual int Is2f8(s_LM_obj3 *o); // +0x2f8
    virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void Get310(void *a, void *out); // +0x310
    virtual int First(int id, int *out, int *it); // +0x314
    virtual int Next(int id, int *out, int *it); // +0x318
};

extern c_RenDev *g_1036f8a0;

struct s_LM_refs {
    s_LM_arr2 m_a[6];
};

// FUNCTION: LOGS 0x10070550
void LOG_10070550(s_LM_refs *r, unsigned char what)
{
    unsigned int i;
    if (what & 1)
        for (i = 0; i < r->m_a[0].m_n; i++)
            ((s_LM_arr2 *)((char *)r->m_a[0].m_p[i] + 8))->Remove(r);
    if (what & 2)
        for (i = 0; i < r->m_a[1].m_n; i++)
            ((s_LM_arr2 *)r->m_a[1].m_p[i])->Remove(r);
    if (what & 4)
        for (i = 0; i < r->m_a[2].m_n; i++)
            ((s_LM_arr2 *)((char *)r->m_a[2].m_p[i] + 0x18))->Remove(r);
    if (what & 8)
        for (i = 0; i < r->m_a[3].m_n; i++)
            ((s_LM_arr2 *)((char *)r->m_a[3].m_p[i] + 0x10))->Remove(r);
    if (what & 0x10)
        for (i = 0; i < r->m_a[4].m_n; i++)
            ((s_LM_arr2 *)((char *)r->m_a[4].m_p[i] + 0x28))->Remove(r);
    if (what & 0x20)
        for (i = 0; i < r->m_a[5].m_n; i++)
            ((s_LM_arr2 *)((char *)r->m_a[5].m_p[i] + 0x20))->Remove(r);
}

// FUNCTION: LOGS 0x10071890
c_LM_page::~c_LM_page()
{
    BES_FREE(m_arr);
    if (m_next)
        m_next->m_prev = m_prev;
    else
        g_10372924->m_pageLast = m_prev;
    if (m_prev)
        m_prev->m_next = m_next;
    else
        g_10372924->m_page = m_next;
}

// FUNCTION: LOGS 0x10071a40
int c_LM_page::Add(s_LM_face *f)
{
    s_LM_vert *v = f->m_14c;
    if (!m_arr) {
        m_arr = (s_LM_vert **)BES_Alloc(4);
    } else {
        s_LM_vert **a = (s_LM_vert **)BES_Alloc((m_n + 1) * 4);
        memcpy(a, m_arr, m_n * 4);
        BES_FREE(m_arr);
        m_arr = a;
    }
    m_arr[m_n] = v;
    m_n++;
    CalcSize();
    f->m_page = this;
    return 1;
}

// FUNCTION: LOGS 0x10071b00
void s_LM_arr::AddUnique(void *e)
{
    if (!m_p) {
        m_p = (void **)BES_Alloc(4);
    } else {
        for (unsigned int i = 0; i < m_n; i++)
            if (m_p[i] == e)
                return;
        void **a = (void **)BES_Alloc((m_n + 1) * 4);
        memcpy(a, m_p, m_n * 4);
        BES_FREE(m_p);
        m_p = a;
    }
    m_p[m_n] = e;
    m_n++;
}

// FUNCTION: LOGS 0x10071ba0
void s_LM_arr::Clear()
{
    Free();
}

inline void PageRelease(c_LM_page *p)
{
    if (--p->m_refs == 0)
        delete p;
}

// STUB: LOGS 0x10071bd0 one jump target: original also zeroes m_nObj/m_obj when m_obj is null
void s_LMG_app::Release()
{
    while (m_page)
        PageRelease(m_page);
    while (m_tex)
        delete m_tex;
    if (m_1130)
        delete m_1130;
    if (m_dlg)
        DestroyWindow(m_dlg);
    if (m_obj) {
        for (unsigned int i = 0; i < m_nObj; i++)
            m_obj[i].Free();
        BES_FREE(m_obj);
        m_nObj = 0;
        m_obj = 0;
    }
    delete m_6c;
    delete m_70;
}

// FUNCTION: LOGS 0x10071d60
s_LM_tex *s_LMG_app::FindTex(int id)
{
    for (s_LM_tex *t = m_tex; t; t = t->m_next)
        if (t->m_id == id)
            return t;
    return 0;
}

inline s_LM_tex::s_LM_tex() throw()
{
    memset(this, 0, sizeof(*this));
    if (g_10372924->m_tex) {
        g_10372924->m_texLast->m_next = this;
        m_prev = g_10372924->m_texLast;
    } else {
        g_10372924->m_tex = this;
    }
    g_10372924->m_texLast = this;
}

inline s_LM_tex *TexNew()
{
    return new s_LM_tex;
}

inline void TexDtor(s_LM_tex *t)
{
    if (t->m_next)
        t->m_next->m_prev = t->m_prev;
    else
        g_10372924->m_texLast = t->m_prev;
    if (t->m_prev)
        t->m_prev->m_next = t->m_next;
    else
        g_10372924->m_tex = t->m_next;
    BES_FREE(t->m_data);
}

// FUNCTION: LOGS 0x10071d80
s_LM_tex *s_LMG_app::LoadTex(s_LM_obj3 *o, int b)
{
    if (!o)
        return 0;
    if (!o->m_40)
        return 0;
    if (!g_1036f8a0->ReadTex(o, 0))
        return 0;
    s_LM_tex *t;
    for (t = m_tex; t; t = t->m_next)
        if (t->m_id == (int)o->m_40)
            break;
    if (t)
        return t;
    unsigned int w, h;
    if (!g_1036f8a0->GetTexSize(o->m_40, &w, &h))
        return 0;
    t = TexNew();
    t->m_w = (float)w;
    t->m_h = (float)h;
    t->m_data = BES_Alloc(w * h);
    t->m_10 = o->m_5c;
    t->m_id = (int)o->m_40;
    if (!g_1036f8a0->ReadTex(o, t->m_data)) {
        if (t) {
            TexDtor(t);
            operator delete(t);
        }
        return 0;
    }
    return t;
}

class c_LM_1f40 {
public:
    int _00[3];
    int m_n;                    // +0x0c
    void *m_p;                  // +0x10
    void Release(); // 0x10071f40
};

// FUNCTION: LOGS 0x10071f40
void c_LM_1f40::Release()
{
    BES_FREE(m_p);
    m_p = 0;
    m_n = 0;
}

// FUNCTION: LOGS 0x10071f70
void LOG_10071f70(c_Vector3 *v)
{
    if (g_10372924->m_flags & 4) {
        g_10372924->m_max = *v;
        g_10372924->m_min = g_10372924->m_max;
    } else {
    if (v->x > g_10372924->m_max.x)
        g_10372924->m_max.x = v->x;
    if (v->x < g_10372924->m_min.x)
        g_10372924->m_min.x = v->x;
    if (v->y > g_10372924->m_max.y)
        g_10372924->m_max.y = v->y;
    if (v->y < g_10372924->m_min.y)
        g_10372924->m_min.y = v->y;
    if (v->z > g_10372924->m_max.z)
        g_10372924->m_max.z = v->z;
    if (v->z < g_10372924->m_min.z)
        g_10372924->m_min.z = v->z;
    }
end:
    g_10372924->m_flags &= ~4;
}

struct s_LM_tri {
    int _00[14];
    c_Vector3 m_v;              // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
};

inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline float LenSq(float x, float y, float z)
{
    return x * x + y * y + z * z;
}

// FUNCTION: LOGS 0x10072090
int LOG_10072090(s_LM_tri *t)
{
    c_Vector3 d = t->m_e1 - t->m_e2;
    if (LenSq(t->m_e1.x, t->m_e1.y, t->m_e1.z) == 0.0f)
        return 1;
    if (LenSq(t->m_e2.x, t->m_e2.y, t->m_e2.z) == 0.0f)
        return 1;
    if (d.x * d.x + d.y * d.y + d.z * d.z == 0.0f)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x10072750
c_LM_70::~c_LM_70()
{
    if (m_f) {
        for (unsigned int i = 0; i < m_n; i++) {
            s_LM_face *f = &m_f[i];
            f->m_15c.Free();
            f->m_150.Free();
        }
        BES_FREE(m_f);
        m_n = 0;
    }
}

// FUNCTION: LOGS 0x10072800
void s_LM_arr2::Add(void *e)
{
    unsigned int n = m_n + 1;
    void **a = (void **)BES_Alloc(n * 4);
    if (m_n) {
        memcpy(a, m_p, m_n * 4);
        BES_FREE(m_p);
    }
    a[m_n] = e;
    m_n = n;
    m_p = a;
}

inline int ArrFind(s_LM_arr2 *a, void *e)
{
    for (unsigned int k = 0; k < a->m_n; k++)
        if (a->m_p[k] == e)
            return k;
    return -1;
}

// FUNCTION: LOGS 0x10072870
void s_LM_arr2::Remove(void *e)
{
    unsigned int k = ArrFind(this, e);
    if (k == -1)
        return;
    unsigned int n = m_n - 1;
    void **a;
    if (n)
        a = (void **)BES_Alloc(n * 4);
    else
        a = 0;
    if (k > 0)
        memcpy(a, m_p, k * 4);
    if (k < n)
        memcpy(a + k, m_p + k + 1, (n - k) * 4);
    BES_FREE(m_p);
    m_p = a;
    m_n = n;
}

// FUNCTION: LOGS 0x10072950
void s_LM_arr2::Clear()
{
    Free();
}

// FUNCTION: LOGS 0x10072980
void s_LM_face::Release()
{
    m_15c.Free();
    m_150.Free();
}

// FUNCTION: LOGS 0x100729e0
void s_LM_cell::Resize(unsigned int n)
{
    unsigned int o = m_size;
    if (n == o)
        return;
    if (n == 0) {
        m_size = 0;
        BES_FREE(m_buf);
        return;
    }
    if (n <= o)
        o = n;
    unsigned char *a = (unsigned char *)BES_Alloc(n);
    if (o)
        memcpy(a, m_buf, o);
    BES_FREE(m_buf);
    m_buf = a;
    m_size = n;
}

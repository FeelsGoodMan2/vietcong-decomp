// logs.dll: lightmap generator, which objects (lights) reach which faces, and uv triangle rotation.
#include <windows.h>
#include <string.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    float Dot(c_Vector3 b); // 0x10029920
};

class c_Vector2 {
public:
    float x, y;
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct s_LM_vert {
    float m_0;
    c_Vector2 m_uv;             // +0x04
    c_Vector2 m_e1;             // +0x0c
    c_Vector2 m_e2;             // +0x14
};

struct s_LM_link {
    int m_0;                    // +0x00
    s_LM_link *m_next;          // +0x04
};

struct s_LM_i3d {
    int _00[36];
    s_LM_link *m_90;            // +0x90
};

struct s_LM_obj3 {
    int _00[8];
    unsigned char m_20;         // +0x20
    int _24[7];
    s_LM_i3d *m_40;             // +0x40
};

struct s_LM_face;

struct s_LM_obj {
    s_LM_obj3 *m_0;             // +0x00
    int _04[2];
    unsigned int m_n;           // +0x0c
    s_LM_face **m_p;            // +0x10
    float m_14;                 // +0x14
    float m_18;                 // +0x18
    int _1c[2];
    float m_24;                 // +0x24
    int _28[10];
    c_Vector3 m_pos;            // +0x50
    int _5c[6];

    void Add(s_LM_face *f)
    {
        if (!m_n) {
            unsigned int n = 1;
            m_p = (s_LM_face **)BES_Alloc(4);
            m_n = n;
            m_p[n - 1] = f;
        } else {
            unsigned int n = m_n + 1;
            s_LM_face **a = (s_LM_face **)BES_Alloc(n * 4);
            memcpy(a, m_p, m_n * 4);
            BES_FREE(m_p);
            m_n = n;
            m_p = a;
            a[n - 1] = f;
        }
    }
};

struct s_LM_arr {
    void **m_p;                 // +0x00
    unsigned int m_n;           // +0x04
    void AddUnique(void *e); // 0x10071b00
};

struct s_LM_mat {
    int _00[6];
    int m_18;                   // +0x18
};

struct s_LM_face {
    int _00[14];
    c_Vector3 m_v;              // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[9];
    c_Vector3 m_n0;             // +0x80
    c_Vector3 m_n1;             // +0x8c
    c_Vector3 m_n2;             // +0x98
    c_Vector3 m_normal;         // +0xa4
    int _b0[34];
    s_LM_mat *m_138;            // +0x138
    int _13c[5];
    s_LM_arr m_150;             // +0x150
    int _158[4];
};

struct s_LM_faces {
    unsigned int m_n;           // +0x00
    s_LM_face *m_f;             // +0x04
};

struct s_LMG_app {
    int _00[25];
    unsigned int m_nObj;        // +0x64
    s_LM_obj *m_obj;            // +0x68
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
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154();
    virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164();
    virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174();
    virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184();
    virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189();
    virtual int Is2f8(s_LM_obj3 *o); // +0x2f8
    virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void v196();
    virtual void First(int id, int *out, int *it); // +0x314
    virtual void Next(int id, int *out, int *it); // +0x318
};

extern c_RenDev *g_1036f8a0;

static inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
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

static inline c_Vector3 operator*(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static inline float Dot3(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.z * b.z + a.y * b.y;
}

static inline float Abs(float x)
{
    return x < 0.0f ? -x : x;
}

int LOG_10073010(s_LM_face *f, s_LM_obj *o); // 0x10073010
int LOG_100730d0(s_LM_face *f, s_LM_obj *o); // 0x100730d0

// STUB: LOGS 0x100734d0 register allocation; logic complete
void LOG_100734d0(s_LM_faces *faces, int byObj)
{
    int ok;
    for (unsigned int i = 0; i < g_10372924->m_nObj; i++) {
        s_LM_mat *last = 0;
        for (unsigned int j = 0; j < faces->m_n; j++) {
            s_LM_face *f = &faces->m_f[j];
            if (f->m_138 != last) {
                ok = LOG_10073010(f, &g_10372924->m_obj[i]);
                last = f->m_138;
            }
            if (ok && LOG_100730d0(f, &g_10372924->m_obj[i])) {
                if (byObj)
                    g_10372924->m_obj[i].Add(f);
                else
                    f->m_150.AddUnique(&g_10372924->m_obj[i]);
            }
        }
    }
}

static __forceinline c_Vector2 Add2(c_Vector2 a, const c_Vector2 &b)
{
    c_Vector2 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    return r;
}

static __forceinline c_Vector2 Sub2(const c_Vector2 &a, c_Vector2 b)
{
    c_Vector2 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    return r;
}

static __forceinline c_Vector2 Rot2(const c_Vector2 &a, float sn, float cs)
{
    c_Vector2 r;
    r.x = a.x * cs - a.y * sn;
    r.y = a.y * cs + a.x * sn;
    return r;
}

// FUNCTION: LOGS 0x10072a80
void LOG_10072a80(s_LM_vert *v, c_Vector2 *c, float angle)
{
    c_Vector2 p0 = v->m_uv;
    c_Vector2 p1 = Add2(v->m_e1, v->m_uv);
    c_Vector2 p2 = Add2(v->m_e2, v->m_uv);
    p0 = Sub2(p0, *c);
    p1 = Sub2(p1, *c);
    p2 = Sub2(p2, *c);
    float sn = (float)sin(angle);
    float cs = (float)cos(angle);
    c_Vector2 r0 = Rot2(p0, sn, cs);
    c_Vector2 r1 = Rot2(p1, sn, cs);
    c_Vector2 r2 = Rot2(p2, sn, cs);
    p0 = Add2(*c, r0);
    p1 = Add2(*c, r1);
    p2 = Add2(*c, r2);
    v->m_uv = p0;
    c_Vector2 e1 = Sub2(p1, p0);
    v->m_e1.x = e1.x;
    v->m_e1.y = e1.y;
    c_Vector2 e2 = Sub2(p2, p0);
    v->m_e2.x = e2.x;
    v->m_e2.y = e2.y;
}

static __forceinline c_Vector3 CrossN(const c_Vector3 &a, const c_Vector3 &e)
{
    c_Vector3 c;
    c.x = a.z * e.y - a.y * e.z;
    c.y = a.x * e.z - a.z * e.x;
    c.z = a.y * e.x - a.x * e.y;
    return c;
}

static __forceinline float LenN(const c_Vector3 &c)
{
    return (float)sqrt(c.z * c.z + c.y * c.y + c.x * c.x);
}

static __forceinline void NormalizeV(c_Vector3 &v)
{
    float s = LenN(v);
    if (s > 0.0f) {
        s = 1.0f / s;
        v.x *= s;
        v.y *= s;
        v.z *= s;
    }
}

static __forceinline c_Vector3 SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 AddV(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline float PlaneDist(const c_Vector3 &n, const c_Vector3 *o, const c_Vector3 *p)
{
    float d = (p->x - o->x) * n.x + (p->z - o->z) * n.z;
    d += (p->y - o->y) * n.y;
    return d;
}

// FUNCTION: LOGS 0x10072d60
int LOG_10072d60(const c_Vector3 *p0, const c_Vector3 *e, const c_Vector3 *n, const c_Vector3 *pt, float r)
{
    c_Vector3 a = *n;
    a = CrossN(a, *e);
    NormalizeV(a);
    float dist = Abs(PlaneDist(a, p0, pt));
    c_Vector3 q = *pt + a * dist;
    if (Abs(PlaneDist(a, p0, pt)) > dist)
        q = *pt - a * dist;
    c_Vector3 u = SubV(q, *p0);
    c_Vector3 end = AddV(*e, *p0);
    if (!(u.Dot(SubV(q, end)) < 0.0f))
        return 0;
    return 1;
}

// STUB: LOGS 0x100730d0 x87 order, stack slots
int LOG_100730d0(s_LM_face *f, s_LM_obj *o)
{
    float dist = (o->m_pos.z - f->m_v.z) * f->m_normal.z + (o->m_pos.y - f->m_v.y) * f->m_normal.y +
                 (o->m_pos.x - f->m_v.x) * f->m_normal.x;
    if (dist > o->m_14)
        return 0;
    c_Vector3 n1 = f->m_n1 + f->m_n0;
    float d1 = Dot3(o->m_pos - f->m_v, n1);
    c_Vector3 n2 = f->m_n2 + f->m_n0;
    c_Vector3 pts[3];
    pts[0] = f->m_v;
    pts[1] = f->m_e1 + f->m_v;
    pts[2] = f->m_e2 + f->m_v;
    if (Dot3(o->m_pos - f->m_v, f->m_n0) < 0.0f && d1 < 0.0f && Dot3(o->m_pos - f->m_v, n2) < 0.0f && dist < 0.0f)
        return 0;
    c_Vector3 p = o->m_pos - f->m_normal * dist;
    float range = o->m_14;
    if (o->m_0->m_20 & 1)
        range /= o->m_24;
    for (int i = 0; i < 3; i++) {
        float dx = pts[i].x - o->m_pos.x;
        float dy = pts[i].y - o->m_pos.y;
        float dz = pts[i].z - o->m_pos.z;
        if ((float)sqrt(dz * dz + dy * dy + dx * dx) <= range)
            return 1;
    }
    float r = (float)sqrt(o->m_18 - dist * dist);
    if (LOG_10072d60(&f->m_v, &f->m_e1, &f->m_normal, &p, r))
        return 1;
    if (LOG_10072d60(&f->m_v, &f->m_e2, &f->m_normal, &p, r))
        return 1;
    c_Vector3 a = f->m_e2 + f->m_v;
    c_Vector3 b = f->m_e1 - f->m_e2;
    if (LOG_10072d60(&a, &b, &f->m_normal, &p, r))
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x10073010
int LOG_10073010(s_LM_face *f, s_LM_obj *o)
{
    if (!o->m_0->m_40->m_90)
        return g_1036f8a0->Is2f8(o->m_0) == 0;
    int it;
    int v;
    g_1036f8a0->First(f->m_138->m_18, &v, &it);
    if (v) {
        do {
            for (s_LM_link *l = o->m_0->m_40->m_90; l; l = l->m_next)
                if (l->m_0 && v == l->m_0)
                    return 1;
            g_1036f8a0->Next(f->m_138->m_18, &v, &it);
        } while (v);
        return 0;
    }
    return 1;
}

// logs.dll: light map generator, shadow ray from a face through the cell graph.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_Ray94 {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_dir;            // +0x0c
};

struct s_LM_mat {
    int _00[6];
    int m_18;                   // +0x18
    int m_1c;                   // +0x1c
    int m_20;                   // +0x20
    int _24[2];
    unsigned char *m_2c;        // +0x2c
};

struct s_LM_face {
    unsigned long m_0;          // +0x00
    int _04;
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
    int m_10;                   // +0x10
    int _14[9];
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
};

struct s_Box94 {
    int _00[20];
    unsigned int m_n;           // +0x50
    int _54[2];
    s_LM_face **m_faces;        // +0x5c
};

struct s_LM_ray {               // 0x40 bytes
    int m_0;
    s_Box94 *m_cell;            // +0x04
    s_Box94 *m_prev;            // +0x08
    float m_dist;               // +0x0c
    float m_10;                 // +0x10
    c_Vector3 m_pos;            // +0x14
    c_Vector3 m_dir;            // +0x20
    c_Vector3 m_hit;            // +0x2c
    s_LM_face *m_hitFace;       // +0x38
    s_LM_face *m_face;          // +0x3c
};

struct s_LMG_app {
    int _00[9];
    float m_24;                 // +0x24
    float m_28;                 // +0x28
    int _2c[8];
    unsigned long m_flags;      // +0x4c
    int _50[4];
    float m_60;                 // +0x60
    int _64[1077];
    float m_1138;               // +0x1138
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
    virtual void v190(); virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194();
    virtual void v195(); virtual void v196();
    virtual void First(int id, int *out, int *it); // +0x314
    virtual void Next(int id, int *out, int *it); // +0x318
};

extern c_RenDev *g_1036f8a0;

int LOG_10073680(s_LM_face *face, s_Ray94 *ray, c_Vector3 *hit, c_Vector3 *pos, float *res, float *dist,
                 float maxDist); // 0x10073680
int LOG_10074880(c_Vector3 *a, c_Vector3 *b, float r); // 0x10074880
s_Box94 *LOG_100748d0(s_Box94 *box, s_Ray94 *ray, int *from); // 0x100748d0
int LOG_10074e50(s_LM_face *a, s_LM_face *b); // 0x10074e50

struct s_PN {
    c_Vector3 p;
    c_Vector3 n;
};

static inline float Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

static inline void Add(c_Vector3 &a, c_Vector3 b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

static inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline float DistSq(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

static inline void Corners(s_PN *c, const s_LM_face *f)
{
    c[0].p = f->m_v;
    c[0].n = f->m_n0;
    c[1] = c[0];
    c[2] = c[0];
    Add(c[1].p, f->m_e1);
    Add(c[1].n, f->m_n1);
    Add(c[2].p, f->m_e2);
    Add(c[2].n, f->m_n2);
}

// FUNCTION: LOGS 0x10074e50
int LOG_10074e50(s_LM_face *a, s_LM_face *b)
{
    int sa, ia, sb, ib;
    g_1036f8a0->First(a->m_138->m_18, &sa, &ia);
    g_1036f8a0->First(b->m_138->m_18, &sb, &ib);
    if (sa && sb) {
        do {
            g_1036f8a0->First(b->m_138->m_18, &sb, &ib);
            do {
                if (sa == sb)
                    return 1;
                g_1036f8a0->Next(b->m_138->m_18, &sb, &ib);
            } while (sb);
            g_1036f8a0->Next(a->m_138->m_18, &sa, &ia);
        } while (sa);
    }
    return 0;
}

// STUB: LOGS 0x10074f60 register and stack slot allocation
int LOG_10074f60(s_LM_ray *ray, float *light)
{
    g_10372924->m_60 = 3.402823466e+38f;
    float dist = ray->m_dist;
    s_Box94 *prev = ray->m_prev;
    s_Box94 *cell = ray->m_cell;
    s_Ray94 r;
    r.m_pos = ray->m_pos;
    r.m_dir = ray->m_dir;
    int from = 0;
    ray->m_10 = -1.0f;
    for (;;) {
        if (dist > -1.0f) {
            float dx = ray->m_pos.x - r.m_pos.x;
            float dy = ray->m_pos.y - r.m_pos.y;
            float dz = ray->m_pos.z - r.m_pos.z;
            if ((float)sqrt(dx * dx + dy * dy + dz * dz) > dist)
                break;
        }
        for (unsigned int i = 0; i < cell->m_n; i++) {
            s_LM_face **pf = &cell->m_faces[i];
            s_LM_face *self = ray->m_face;
            if (self->m_10 == (*pf)->m_10 && self->m_8 == (*pf)->m_8 && self->m_c == (*pf)->m_c)
                continue;
            if (!LOG_10074e50(self, *pf))
                continue;
            s_LM_face *f;
            s_LM_mat *fm;
            int m = ray->m_face->m_138->m_1c;
            if (m) {
                f = *pf;
                fm = f->m_138;
                if (m == fm->m_1c) {
                    if (ray->m_face->m_138->m_20 != fm->m_20)
                        continue;
                    goto same;
                }
                if (m == fm->m_18)
                    continue;
            }
            f = *pf;
            fm = f->m_138;
            if (fm->m_1c)
                continue;
        same:
            if (!(*fm->m_2c & 1)) {
                if (!(dist > 0.0f) && !(g_10372924->m_flags & 0x80000000)) {
                    c_Vector3 n0 = f->m_n0;
                    if (Dot(n0, r.m_dir) < 0.0f)
                        continue;
                    if (Dot(f->m_n1 + f->m_n0, r.m_dir) < 0.0f)
                        continue;
                    if (Dot(f->m_n2 + f->m_n0, r.m_dir) < 0.0f)
                        continue;
                }
                c_Vector3 sn = ray->m_face->m_normal;
                if (Dot(sn, f->m_normal) < 0.0f) {
                    g_10372924->m_1138 = 0.0f;
                } else {
                    if (f->m_0 & 0x40)
                        continue;
                    if (f->m_0 & 0x80) {
                        g_10372924->m_1138 = 0.0f;
                    } else {
                        s_PN p[3], s[3];
                        Corners(p, *pf);
                        Corners(s, ray->m_face);
                        int touch = 0;
                        for (int a = 0; a < 3; a++) {
                            for (int b = 0; b < 3; b++) {
                                if (DistSq(p[a].p, s[b].p) <= g_10372924->m_24) {
                                    if (LOG_10074880(&p[a].n, &s[b].n, g_10372924->m_28)) {
                                        if (a || b)
                                            touch |= 2;
                                        (*pf)->m_0 |= 0x40;
                                        goto marked;
                                    }
                                    touch |= 1;
                                }
                            }
                        }
                        (*pf)->m_0 |= 0x80;
                        if (touch == 1) {
                            (*pf)->m_0 |= 0x80;
                            (*pf)->m_0 &= ~0x40;
                            g_10372924->m_1138 = 0.02f;
                        } else {
                        marked:
                            g_10372924->m_1138 = 0.0f;
                        }
                    }
                }
            } else {
                g_10372924->m_1138 = 0.02f;
            }
            if ((*pf)->m_0 & 0x40)
                continue;
            c_Vector3 hit;
            float tmp;
            if (!LOG_10073680(*pf, &r, &hit, &ray->m_pos, light, &tmp, ray->m_dist))
                continue;
            if (g_10372924->m_flags & 0x40000000)
                (*pf)->m_0 |= 0x10;
            float dx = ray->m_pos.x - hit.x;
            float dy = ray->m_pos.y - hit.y;
            float dz = ray->m_pos.z - hit.z;
            float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
            if (!(dist < 0.0f) && len > dist)
                continue;
            ray->m_hit = hit;
            ray->m_10 = len;
            ray->m_hitFace = *pf;
            if (!(g_10372924->m_flags & 0x10000000))
                goto done;
            if (tmp < g_10372924->m_60)
                g_10372924->m_60 = tmp;
        }
        if ((g_10372924->m_flags & 0x10000000) && *(int *)&g_10372924->m_60 != 0x7f7fffff)
            break;
        cell = LOG_100748d0(cell, &r, &from);
        if (!cell)
            break;
        if (cell == prev)
            cell = 0;
    }
done:
    return ray->m_10 < 0.0f ? 0 : 1;
}

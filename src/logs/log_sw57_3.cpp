// logs.dll: physics engine, collision shapes for a new physics object from the meshes of a scene object.
#include <windows.h>
#include "log_phs.h"

struct I3D_Material { unsigned int m_flags; };  // 4 = has a collision material

struct s_NodMesh {
    int m_0, m_4;
    unsigned int m_n;           // +0x08  triangles
    c_Vector3 *m_v;             // +0x0c  three corners each
    unsigned long *m_mat;       // +0x10
};

struct s_NodPhs {
    int _00[6];
    unsigned int m_shape;       // +0x18  0 = linked object ^K, 1 = box, 2 = mesh, 3-6 = sphere
    unsigned int m_shape2;      // +0x1c  the same for missiles: 0 = ^SK, ^S, 1 = box, 2 = mesh, 3 = sphere
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_LogNode *m_pos;           // +0x04
    char m_name[80];            // +0x08
    unsigned int m_flags;       // +0x58
    int _5c[2];
    float m_r;                  // +0x64
    int _68[5];
    int m_type;                 // +0x7c
    s_NodMesh *m_mesh;          // +0x80
    int m_84;
    s_NodPhs *m_phs;            // +0x88
};

// faces of an object, filled by I3D_obj::Get(0x19): first only the number, then with the buffers
struct s_ObjFaces {
    int m_err;                  // +0x00
    int m_4;                    // +0x04
    unsigned int m_n;           // +0x08
    c_Vector3 *m_v;             // +0x0c
    I3D_Material **m_mat;       // +0x10
};

struct I3D_obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void va();
    virtual int Get(int what, void *out); // +0x2c
    int m_4;
    s_NOD *m_n;                 // +0x08
};

struct s_PHS_CreateDO {
    c_PHS_do *m_0, *m_4;
    s_NOD *m_8, *m_c;
    int m_10, m_14;
    c_Vector3 m_18;             // +0x18  centre
    float m_24;
    int m_28;
    float m_2c;
    unsigned int m_nFace;       // +0x30
    c_Vector3 *m_face;          // +0x34
    unsigned long *m_faceMat;   // +0x38
    s_sphere *m_sph;            // +0x3c
    unsigned int m_nTri3;       // +0x40  the same for missiles
    c_Vector3 *m_tri3;          // +0x44
    unsigned long *m_tri3Mat;   // +0x48
    unsigned int m_nSph;        // +0x4c
    s_sphere *m_sphs;           // +0x50
    int m_54;
    void *m_mem[16];            // +0x58  freed by PHS_ReleasePHSInfo
    unsigned int m_nMem;        // +0x98

    __forceinline void Mem(void *p) { m_mem[m_nMem++] = p; }
};

struct s_CalcBSphData {
    c_Vector3 *m_p;
    unsigned int m_stride;
    unsigned int m_n;
};

struct s_bound { float m_x0, m_x1, m_y0, m_y1, m_z0, m_z1; };

extern HANDLE g_110cb9f0;
extern unsigned int g_1017c834[12][3];  // corners of the triangles of a box

void COM_EXCP_SetProc(unsigned long i, unsigned long v); // 0x1013c280
void COM_message(char *fmt, ...); // 0x101383a0
void LG(unsigned long level, char *fmt, ...); // 0x10138220
s_NOD *BES_FindNodNameBegin(s_NOD *n, char *name, unsigned long len, int one, int stop); // 0x100167f0
void BES_FindNodNameBegin(s_NOD *n, char *name, unsigned long len, s_NOD **out, unsigned long *cnt, unsigned long max, int a, int b); // 0x10016870
s_NOD *BES_GetParentEntity(s_NOD *n); // 0x10017fd0
unsigned long COM_I3DMaterialGetColMatSflags(I3D_Material *m); // 0x1003be50
void Calculate_BSphere_points(s_CalcBSphData **d, unsigned long n, unsigned long iter, c_Vector3 *c, float *r); // 0x10027450
void COM_CalculateBound(s_bound *b, c_Vector3 *v, unsigned long n); // 0x10139510

#define EX(n) COM_EXCP_SetProc(0, 0x752000 + n) /* place of a crash */
#define ALLOC(n) HeapAlloc(g_110cb9f0, 0, n)

// solves m * x = b with the LU decomposition of m (inline copy of 0x100250a0)
__forceinline void LuSolve(c_Matrix *m, int *idx, float *b)
{
    int i, j, k = -1;
    float s;

    for (i = 0; i < 4; i++) {
        s = b[idx[i]];
        b[idx[i]] = b[i];
        if (k >= 0) {
            for (j = k; j <= i - 1; j++)
                s -= m->m[i * 4 + j] * b[j];
        } else if (s != 0.0) {
            k = i;
        }
        b[i] = s;
    }
    for (i = 3; i >= 0; i--) {
        s = b[i];
        for (j = i + 1; j < 4; j++)
            s -= m->m[i * 4 + j] * b[j];
        b[i] = s / m->m[i * 4 + i];
    }
}

// LU decomposition (inline copy of 0x100a3180)
__forceinline void LuDecomp(c_Matrix *m, int *idx, float *d)
{
    int i, j, k, best;
    float big, s, t;
    float vv[4];

    *d = 1.0f;
    for (i = 0; i < 4; i++) {
        big = 0;
        for (j = 0; j < 4; j++)
            if ((t = (float)fabs(m->m[i * 4 + j])) > big)
                big = t;
        vv[i] = 1.0f / big;
    }
    for (j = 0; j < 4; j++) {
        for (i = 0; i < j; i++) {
            s = m->m[i * 4 + j];
            for (k = 0; k < i; k++)
                s -= m->m[i * 4 + k] * m->m[k * 4 + j];
            m->m[i * 4 + j] = s;
        }
        big = 0;
        for (i = j; i < 4; i++) {
            s = m->m[i * 4 + j];
            for (k = 0; k < j; k++)
                s -= m->m[i * 4 + k] * m->m[k * 4 + j];
            m->m[i * 4 + j] = s;
            if ((t = vv[i] * (float)fabs(s)) >= big) {
                big = t;
                best = i;
            }
        }
        if (j != best) {
            for (k = 0; k < 4; k++) {
                t = m->m[best * 4 + k];
                m->m[best * 4 + k] = m->m[j * 4 + k];
                m->m[j * 4 + k] = t;
            }
            *d = -*d;
            vv[best] = vv[j];
        }
        idx[j] = best;
        if (m->m[j * 4 + j] == 0.0f)
            m->m[j * 4 + j] = 1.0e-20f;
        if (j != 3) {
            t = 1.0f / m->m[j * 4 + j];
            for (i = j + 1; i < 4; i++)
                m->m[i * 4 + j] *= t;
        }
    }
}

#define INVERSE(name, DECOMP, SOLVE) \
__forceinline c_Matrix name(const c_Matrix &src) \
{ \
    c_Matrix m = src; \
    c_Matrix r; \
    int idx[4]; \
    float col[4]; \
    float d; \
    DECOMP(&m, idx, &d); \
    for (int i = 0; i < 4; i++) { \
        memset(col, 0, sizeof(col)); \
        col[i] = 1.0f; \
        SOLVE(&m, idx, col); \
        for (int j = 0; j < 4; j++) \
            r.m[j * 4 + i] = col[j]; \
    } \
    return r; \
}
INVERSE(InverseA, LOG_100a3180, LuSolve)
INVERSE(InverseB, LuDecomp, LOG_100250a0)

// matrix of a node; the old way to bring it up to date
__forceinline c_Matrix *Mtx(c_LogNode *n) { n->M_100087b0(); return &n->m_mat; }

// inline copy of LOG_10005de0
__forceinline c_Vector3 Trans(c_Vector3 v, const c_Matrix *m)
{
    if (!m)
        return v;
    return V_Point(v, *m);
}

// faces of the object with their materials; the buffers go into the list of p
__forceinline void GetObjFaces(I3D_obj *o, s_ObjFaces *f, s_PHS_CreateDO *p, int ex)
{
    if (!f->m_n) {
        EX(ex);
        f->m_4 = -1;
        f->m_n = 0;
        f->m_v = 0;
        f->m_mat = 0;
        f->m_err = 0;
        o->Get(0x19, f);
        if (!f->m_err) {
            f->m_v = (c_Vector3 *)ALLOC(f->m_n * 36);
            f->m_mat = (I3D_Material **)ALLOC(f->m_n * 4);
            o->Get(0x19, f);
        }
        EX(ex + 1);
        if (f->m_v)
            p->Mem(f->m_v);
        if (f->m_mat)
            p->Mem(f->m_mat);
    }
}

// corners of the bounding box of the faces
__forceinline void BoxCorners(c_Vector3 *v, const s_bound &b)
{
    v[0].x = b.m_x0;
    v[0].y = b.m_y0;
    v[1].x = b.m_x1;
    v[1].y = b.m_y0;
    v[2].x = b.m_x1;
    v[2].y = b.m_y1;
    v[3].x = b.m_x0;
    v[3].y = b.m_y1;
}

// Fills the shapes of p (m_face or m_sph for collisions with the world, m_tri3 or m_sphs for missiles) as the object is set up.
// Returns 1 if the object is a sphere for the world. *same: the missiles use the same shape.
// STUB: LOGS 0x100a4a30 complete; registers, stack layout and scheduling; kind and shape stay undefined on some paths, as in the original
int PHS_FillPHSInfoCollisions(I3D_obj *o, s_PHS_CreateDO *p, int *same)
{
    int res;
    s_ObjFaces f;
    unsigned long i, j;
    int kind;                   // made by the first part: 1 = box, 2 = from ^K (not set for the others, as in the original)
    int shape;                  // the same: 0 = ^K, 1 = box, 2 = mesh
    int eq;
    s_NOD *lk;
    c_Vector3 v[8];
    s_bound b;
    s_CalcBSphData d, *pd;
    c_Vector3 c;
    float r;

    EX(0x7e);
    s_NOD *n = o->m_n;
    res = 0;
    f.m_v = 0;
    f.m_n = 0;
    p->m_nMem = 0;
    shape = -1;
    EX(0x7f);
    if (!n->m_phs) {
        EX(0x80);
        if (!BES_FindNodNameBegin(n, "^K", 2, 1, 0) && (n->m_flags & 0x4000000))
            goto mesh;
        goto link;
    }
    EX(0x81);
    switch (n->m_phs->m_shape) {
    case 3:
    case 4:
    case 5:
    case 6:
        EX(0x82);
        GetObjFaces(o, &f, p, 0x83);
        EX(0x85);
        if (f.m_n) {
            EX(0x86);
            d.m_p = f.m_v;
            d.m_stride = sizeof(c_Vector3);
            d.m_n = f.m_n * 3;
            pd = &d;
            Calculate_BSphere_points(&pd, 1, 11, &c, &r);
            s_sphere *s = (s_sphere *)ALLOC(sizeof(s_sphere));
            p->m_sph = s;
            s->m_pos = c;
            s->m_r = r;
            p->Mem(p->m_sph);
            p->m_18 = c;
            res = 1;
            if (n->m_phs->m_shape >= 5 && n->m_phs->m_shape <= 6)
                p->m_sph->m_r = 0;
            EX(0x87);
        } else {
            LG(1, "BES_PHS_INIT_SHAPE_BSPHERE: no vertices");
        }
        EX(0x88);
        break;
    case 1:
        EX(0x89);
        GetObjFaces(o, &f, p, 0x8a);
        EX(0x8c);
        shape = 1;
        if (f.m_n) {
            EX(0x8d);
            COM_CalculateBound(&b, f.m_v, f.m_n * 3);
            EX(0x8e);
            kind = 1;
            BoxCorners(v, b);
            for (i = 0; i < 4; i++) {
                v[i + 4] = v[i];
                v[i].z = b.m_z0;
                v[i + 4].z = b.m_z1;
            }
            p->m_nFace = 12;
            EX(0x8f);
            p->m_face = (c_Vector3 *)ALLOC(p->m_nFace * 36);
            EX(0x90);
            p->Mem(p->m_face);
            for (i = 0; i < 12; i++)
                for (j = 0; j < 3; j++)
                    p->m_face[i * 3 + j] = v[g_1017c834[i][j]];
            EX(0x91);
        } else {
            EX(0x92);
            LG(1, "ED_BES_AddObjToPHS, BES_PHS_INIT_SHAPE_BBOX, no faces: %s", n->m_name);
        }
        break;
    case 0:
    link:
        EX(0x93);
        lk = BES_FindNodNameBegin(n, "^K", 2, 1, 0);
        EX(0x94);
        if (lk) {
            EX(0x95);
            if (lk->m_type == 0xb) {
                EX(0x96);
                s_NodMesh *me = lk->m_mesh;
                shape = 0;
                EX(0x97);
                p->m_face = (c_Vector3 *)ALLOC(me->m_n * 36);
                EX(0x98);
                p->m_faceMat = me->m_mat;
                p->m_nFace = me->m_n;
                p->Mem(p->m_face);
                EX(0x99);
                c_Matrix inv = InverseA(*Mtx(n->m_pos));
                EX(0x9a);
                // the corners in the other order
                for (i = 0; i < me->m_n; i++) {
                    p->m_face[i * 3] = Trans(Trans(me->m_v[i * 3], Mtx(lk->m_pos)), &inv);
                    p->m_face[i * 3 + 2] = Trans(Trans(me->m_v[i * 3 + 1], Mtx(lk->m_pos)), &inv);
                    p->m_face[i * 3 + 1] = Trans(Trans(me->m_v[i * 3 + 2], Mtx(lk->m_pos)), &inv);
                }
                kind = 2;
                EX(0x9b);
            } else {
                COM_message("^K wrong type");
            }
            EX(0x9c);
        } else {
            COM_message("No linked object found, collisions, obj: %s  entity: %s", o->m_n->m_name, BES_GetParentEntity(o->m_n)->m_name);
        }
        EX(0x9d);
        break;
    case 2:
    mesh:
        EX(0x9e);
        GetObjFaces(o, &f, p, 0x9f);
        EX(0xa1);
        shape = 2;
        p->m_face = f.m_v;
        p->m_nFace = f.m_n;
        EX(0xa2);
        EX(0xa3);
        for (i = 0; i < f.m_n; i++)
            if (f.m_mat[i] && (f.m_mat[i]->m_flags & 4))
                break;
        EX(0xa4);
        if (i < f.m_n) {
            EX(0xa5);
            p->m_faceMat = (unsigned long *)ALLOC(p->m_nFace * 4);
            EX(0xa6);
            p->Mem(p->m_faceMat);
            for (unsigned int k = 0; k < p->m_nFace; k++) {
                unsigned long m = 0;
                if (f.m_mat[k] && (f.m_mat[k]->m_flags & 4)) {
                    EX(0xa7);
                    m = COM_I3DMaterialGetColMatSflags(f.m_mat[k]);
                    EX(0xa8);
                }
                p->m_faceMat[k] = m;
            }
            EX(0xa9);
        }
        EX(0xaa);
        break;
    }

    // shape for the missiles
    EX(0xab);
    eq = 0;
    if (!n->m_phs) {
        EX(0xac);
        i = 0;
        BES_FindNodNameBegin(n, "^SK", 3, 0, &i, 0, 1, 0);
        EX(0xad);
        if (i <= 0 && !BES_FindNodNameBegin(n, "^S", 2, 1, 0) && (n->m_flags & 0x4000000))
            goto mesh2;
        goto link2;
    }
    EX(0xae);
    switch (n->m_phs->m_shape2) {
    case 1:
        EX(0xaf);
        if (kind == 1) {
            eq = 1;
            p->m_nTri3 = p->m_nFace;
            p->m_tri3 = p->m_face;
            EX(0xb0);
        } else {
            EX(0xb1);
            GetObjFaces(o, &f, p, 0xb2);
            EX(0xb4);
            if (f.m_n) {
                EX(0xb5);
                COM_CalculateBound(&b, f.m_v, f.m_n * 3);
                BoxCorners(v, b);
                for (i = 0; i < 4; i++) {
                    v[i + 4] = v[i];
                    v[i].z = b.m_z0;
                    v[i + 4].z = b.m_z1;
                }
                p->m_nTri3 = 12;
                EX(0xb6);
                p->m_tri3 = (c_Vector3 *)ALLOC(p->m_nTri3 * 36);
                EX(0xb7);
                p->Mem(p->m_tri3);
                for (i = 0; i < 12; i++)
                    for (j = 0; j < 3; j++)
                        p->m_tri3[i * 3 + j] = v[g_1017c834[i][j]];
                EX(0xb8);
            } else {
                EX(0xb9);
                LG(1, "ED_BES_AddObjToPHS, BES_PHS_INIT_SHAPE_BBOX, no faces: %s", n->m_name);
            }
            EX(0xba);
        }
        break;
    case 0:
    link2:
        EX(0xbb);
        i = 0;
        BES_FindNodNameBegin(n, "^SK", 3, 0, &i, 0, 1, 0);
        EX(0xbc);
        if (i) {
            // spheres
            EX(0xbd);
            s_NOD **list = (s_NOD **)ALLOC(i * 4);
            EX(0xbe);
            j = 0;
            EX(0xbf);
            BES_FindNodNameBegin(n, "^SK", 3, list, &j, i, 1, 0);
            EX(0xc0);
            p->m_sphs = (s_sphere *)ALLOC(i * sizeof(s_sphere));
            EX(0xc1);
            p->Mem(p->m_sphs);
            unsigned int num = 0;
            EX(0xc2);
            c_Matrix inv = InverseA(n->m_pos->RefMat());
            EX(0xc3);
            for (j = 0; j < i; j++) {
                if (list[j]->m_type == 0xc) {
                    p->m_sphs[num].m_pos = Trans(V_MatPos(Mtx(list[j]->m_pos)), &inv);
                    p->m_sphs[num].m_r = list[j]->m_r;
                    num++;
                } else {
                    LG(1, "^SK object is no col %s", list[j]->m_name);
                }
            }
            EX(0xc4);
            p->m_nSph = num;
            if (list)
                HeapFree(g_110cb9f0, 0, list);
            EX(0xc5);
        } else {
            EX(0xc6);
            lk = BES_FindNodNameBegin(n, "^S", 2, 1, 0);
            EX(0xc7);
            if (lk) {
                EX(0xc8);
                if (lk->m_type == 0xc) {
                    EX(0xc9);
                    s_NodMesh *me = lk->m_mesh;
                    EX(0xca);
                    p->m_tri3 = (c_Vector3 *)ALLOC(me->m_n * 36);
                    EX(0xcb);
                    p->m_tri3Mat = me->m_mat;
                    p->m_nTri3 = me->m_n;
                    p->Mem(p->m_tri3);
                    EX(0xcc);
                    c_Matrix inv = InverseB(n->m_pos->RefMat());
                    for (i = 0; i < me->m_n * 3; i++)
                        p->m_tri3[i] = Trans(Trans(me->m_v[i], Mtx(lk->m_pos)), &inv);
                    EX(0xcd);
                } else {
                    COM_message("^S wrong type");
                }
                EX(0xce);
            } else {
                EX(0xcf);
                if (kind == 2) {
                    EX(0xd0);
                    eq = 1;
                    p->m_tri3 = p->m_face;
                    p->m_nTri3 = p->m_nFace;
                    p->m_tri3Mat = p->m_faceMat;
                } else {
                    EX(0xd1);
                    COM_message("No linked object found, missiles collisions, obj: %s, entity: %s", o->m_n->m_name, BES_GetParentEntity(o->m_n)->m_name);
                }
            }
        }
        break;
    case 2:
    mesh2:
        EX(0xd2);
        GetObjFaces(o, &f, p, 0xd3);
        EX(0xd5);
        p->m_tri3 = f.m_v;
        p->m_nTri3 = f.m_n;
        if (shape == 2) {
            EX(0xd6);
            p->m_tri3Mat = p->m_faceMat;
            eq = 1;
        } else {
            EX(0xd7);
            for (i = 0; i < f.m_n; i++)
                if (f.m_mat[i] && (f.m_mat[i]->m_flags & 4))
                    break;
            EX(0xd8);
            if (i < f.m_n) {
                EX(0xd9);
                p->m_tri3Mat = (unsigned long *)ALLOC(p->m_nTri3 * 4);
                EX(0xda);
                p->Mem(p->m_tri3Mat);
                for (unsigned int k = 0; k < p->m_nTri3; k++) {
                    unsigned long m = 0;
                    if (f.m_mat[k] && (f.m_mat[k]->m_flags & 4)) {
                        EX(0xdb);
                        m = COM_I3DMaterialGetColMatSflags(f.m_mat[k]);
                        EX(0xdc);
                    }
                    p->m_tri3Mat[k] = m;
                }
            }
        }
        EX(0xdd);
        break;
    case 3:
        EX(0xde);
        GetObjFaces(o, &f, p, 0xdf);
        EX(0xe1);
        if (f.m_n) {
            EX(0xe2);
            d.m_p = f.m_v;
            d.m_stride = sizeof(c_Vector3);
            d.m_n = f.m_n * 3;
            pd = &d;
            EX(0xe3);
            Calculate_BSphere_points(&pd, 1, 11, &c, &r);
            p->m_nSph = 1;
            EX(0xe4);
            p->m_sphs = (s_sphere *)ALLOC(sizeof(s_sphere));
            EX(0xe5);
            p->m_sphs->m_pos = c;
            p->m_sphs->m_r = r;
            p->Mem(p->m_sphs);
        } else {
            LG(1, "BES_PHS_INIT_SHAPE_BSPHERE: no vertices");
        }
        EX(0xe6);
        break;
    }
    EX(0xe7);
    if (same)
        *same = eq;
    EX(0xe8);
    return res;
}

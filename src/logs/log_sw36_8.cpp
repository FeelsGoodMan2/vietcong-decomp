// logs.dll: copying of a node with everything below it.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
c_Matrix LOG_10025690(const c_Matrix &m); // 0x10025690

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    c_Matrix *m_68;             // +0x68

    void Release(unsigned long *link); // 0x10008250
    int IsFlag4(); // 0x10008790
    c_Matrix GetMatrix(); // 0x100087b0

    void SetPos(float x, float y, float z) { m_move->m_pos.x = x; m_move->m_pos.y = y; m_move->m_pos.z = z; m_flags |= 4; }
    void SetRot(float x, float y, float z) { m_move->m_rot.x = x; m_move->m_rot.y = y; m_move->m_rot.z = z; m_flags |= 4; }
    void SetScale(float x, float y, float z) { m_move->m_scale.x = x; m_move->m_scale.y = y; m_move->m_scale.z = z; m_flags |= 0xc; }

    void AddRef(unsigned long *link)
    {
        if (link) {
            unsigned int n = m_nLink++;
            unsigned long **p = (unsigned long **)BES_Alloc(m_nLink * 4);
            if (m_link) {
                memcpy(p, m_link, n * 4);
                BES_FREE(m_link);
            }
            m_link = p;
            p[n] = link;
        }
        m_refs++;
    }

    void Init()
    {
        memset(this, 0, sizeof(c_POS));
        m_parent = 0;
        m_refs = 1;
        m_nLink = 0;
        m_link = 0;
        m_move = 0;
        m_flags = 0;
        m_68 = 0;
        m_move = (s_POS_move *)BES_Alloc(sizeof(s_POS_move));
        memset(m_move, 0, sizeof(s_POS_move));
        m_move->m_scale.z = 1.0f;
        m_move->m_scale.y = 1.0f;
        m_move->m_scale.x = 1.0f;
        memset(&m_mat, 0, 64);
        m_mat.m[0] = 1.0f;
        m_mat.m[5] = 1.0f;
        m_mat.m[10] = 1.0f;
        m_mat.m[15] = 1.0f;
        m_flags |= 0xc;
    }

    void SetParent(c_POS *p)
    {
        if (m_parent)
            m_parent->Release(&m_flags);
        m_parent = p;
        if (p)
            p->AddRef(&m_flags);
    }

    void SetIdentity()
    {
        if (m_move) {
            SetPos0();
            m_move->m_rot.z = 0;
            m_move->m_rot.y = 0;
            m_move->m_rot.x = 0;
            m_move->m_scale.z = 1.0f;
            m_move->m_scale.y = 1.0f;
            m_move->m_scale.x = 1.0f;
        } else {
            c_Matrix t;
            memset(&t, 0, sizeof(t));
            for (int i = 0; i < 4; i++)
                t.m[i * 5] = 1.0f;
            *m_68 = t;
        }
    }

    void SetPos0()
    {
        c_Vector3 v;
        v.x = v.y = v.z = 0;
        m_move->m_pos = v;
    }

    float RotX() { return m_move->m_rot.x; }
    float RotY() { return m_move->m_rot.y; }
    float RotZ() { return m_move->m_rot.z; }
    void SetRotX(float f) { m_move->m_rot.x = f; m_flags |= 4; }
    void SetRotY(float f) { m_move->m_rot.y = f; m_flags |= 4; }
    void SetRotZ(float f) { m_move->m_rot.z = f; m_flags |= 4; }
};

struct s_NOD;

struct s_NodFaces {
    int _00[2];
    int m_refs;                 // +0x08
};

struct s_NodRes {
    int m_refs;                 // +0x00
    int _04[2];
    float m_c;                  // +0x0c
    int _10[2];
    int m_18;                   // +0x18
};

struct s_I3D_bound {
    int _00[5];
    float m_scale2;             // +0x14  1 / square of the largest scale
};

struct UI3D_obj {
    int _00[5];
    int m_kind;                 // +0x14
    s_I3D_bound *m_18;          // +0x18
};

struct s_lig_color {
    float r, g, b;
};

struct s_lig_light {
    s_lig_color m_color;        // +0x00
    float m_radius;             // +0x0c
    float m_cosTheta;           // +0x10
    float m_cosPhi;             // +0x14
    float m_constF;             // +0x18
    float m_linearF;            // +0x1c
    unsigned long m_flags;      // +0x20
    c_POS *m_pos;               // +0x24
    int _28[3];
    c_Vector3 m_dir;            // +0x34
    int _40;

    void Init(); // 0x1006e6c0

    void SetColor(const s_lig_color &c) { m_color = c; m_flags |= 4; }
    void SetConst(float f) { m_flags |= 4; m_constF = f; }
    void SetPhi(float f) { m_flags |= 4; m_cosPhi = f; }
    void SetTheta(float f) { m_flags |= 4; m_cosTheta = f; }
    void SetLinear(float f) { m_flags |= 4; m_linearF = f; }
    void SetRadius(float f) { m_flags |= 4; m_radius = f; }
};

struct s_CfacePlane {
    c_Vector3 m_v[3];           // +0x00
    int _24[10];

    void CalcPlane(); // 0x1000c550
};

// planes that move with a node
struct s_PlaneSet {
    unsigned long m_flags;      // +0x00
    c_POS *m_pos;               // +0x04
    unsigned int m_n;           // +0x08
    s_CfacePlane *m_local;      // +0x0c
    s_CfacePlane *m_world;      // +0x10

    s_PlaneSet() { m_flags = 0; m_pos = 0; m_n = 0; m_local = 0; m_world = 0; }
};

struct s_BarAnim {
    s_NOD *m_nod;               // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    c_Vector3 m_dot[4];         // +0x0c
    int _3c[18];
};

struct s_Ladder {
    s_NOD *m_nod;               // +0x00
    c_Vector3 m_dummy[4];       // +0x04
    int _34[37];
};

struct s_Text {
    int m_0;                    // +0x00
    char *m_name;               // +0x04
};

struct s_Shared {
    int _00;
    int m_refs;                 // +0x04
};

struct _collision_design_template {
    int _00[3];
    int m_refs;                 // +0x0c
};

struct s_SPO_sector;
struct s_SPO_portal;
struct s_SPO_occluder;

struct s_BES_Sector {
    s_SPO_sector *m_sector;     // +0x00
    int _04[2];
    _collision_design_template *m_tmpl; // +0x0c
};

struct s_BES_Portal {
    s_SPO_portal *m_portal;     // +0x00
    s_BES_Portal *m_other;      // +0x04
    int m_8;                    // +0x08
    float m_c;                  // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    unsigned char m_18, m_19, m_1a; // +0x18
    int m_1c;                   // +0x1c
    _collision_design_template *m_tmpl; // +0x20
};

struct s_BES_Occluder {
    s_SPO_occluder *m_occl;     // +0x00
    int m_4;                    // +0x04
    _collision_design_template *m_tmpl; // +0x08
};

class c_COM_event {
public:
    void *Clone(s_NOD *n); // 0x10049b60
};

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77();
    virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101();
    virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113();
    virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125();
    virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137();
    virtual void v138(); virtual void v139(); virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159(); virtual void v160(); virtual void v161();
    virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167();
    virtual void v168(); virtual void v169();
    virtual void AddLight(unsigned long group, s_lig_light *l); // +0x2a8
};

class c_REN_Ocluder;
class c_COM_sndsw;

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    s_NodFaces *m_faces;        // +0x48
    int _4c;
    unsigned __int64 m_hash;    // +0x50
    unsigned long m_flags;      // +0x58
    float m_clip2;              // +0x5c
    float m_60;                 // +0x60
    float m_radius;             // +0x64
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    s_NOD *m_entity;            // +0x70
    s_NOD *m_src;               // +0x74  node this one was copied from
    int m_script;               // +0x78
    unsigned long m_type;       // +0x7c
    void *m_data;               // +0x80
    void *m_84;                 // +0x84
    s_NodRes *m_88;             // +0x88
    int m_8c;                   // +0x8c
    int _90;
    void *m_bounds;             // +0x94
    int _98[2];

    int IsFlag(unsigned long f) { return (m_flags & f) != 0; }
};

#define CTYPE_SECTOR 13

extern s_NOD *g_10240f28;       // world
extern c_RenDev *g_1036f8a0;
extern void (*g_1018f094)(s_NOD *, int, void *); // game's callback for its own node types

void COM_EXCP_SetProc(unsigned long i, unsigned long v); // 0x1013c280
void BES_NOD_DUM_Fill_nod_cface(s_NOD *n, float size); // 0x10002490
void LOG_1000f570(c_Matrix *m, float *rx, float *ry, float *rz, float *sx, float *sy, float *sz,
    float *px, float *py, float *pz); // 0x1000f570
UI3D_obj *BES_CreateI3DObject_Instance(UI3D_obj *o, s_NOD *n); // 0x10011b20
void LOG_10012c90(void *p); // 0x10012c90
int LOG_10012da0(s_NOD *n, s_NOD *src); // 0x10012da0
c_Vector3 LOG_100146b0(const c_Matrix &m, const c_Vector3 &v); // 0x100146b0
c_REN_Ocluder *REN_OCL_Duplicate(c_REN_Ocluder *src); // 0x100e9100
s_SPO_sector *LOG_100fe3d0(s_BES_Sector *d, s_NOD *n); // 0x100fe3d0
s_SPO_portal *LOG_100fe3f0(void *a, void *b, s_BES_Portal *d, s_NOD *n); // 0x100fe3f0
s_SPO_occluder *LOG_100fe4f0(void *sec, s_BES_Occluder *d, s_NOD *n); // 0x100fe4f0
c_COM_sndsw *LOG_10108e30(s_NOD *n, c_COM_sndsw *src); // 0x10108e30
short LOG_10131290(unsigned short id, s_NOD *n); // 0x10131290

class c_POSr : public c_POS {
public:
    void AddRefOut(unsigned long *link); // 0x10010880
};

class c_ScrObj {
public:
    void Ref(); // 0x10034a90
};

#define EPS 0.000001f
#define Fabs(val) ((float)fabs(val))

// scale part of matrix a
static inline void MatScale(const c_Matrix &a, float &sx, float &sy, float &sz)
{
    if (Fabs(a.m[1]) < EPS) {
        if (a.m[0] == 0.0f)
            goto zero;
        float ry = (float)atan2(a.m[2], a.m[0]);
        if (Fabs(ry) > EPS) {
            float sb = (float)sin(ry);
            float cb = (float)cos(ry);
            if (Fabs(cb) > EPS)
                sx = a.m[0] / cb;
            else
                sx = a.m[2] / sb;
            float rx = (float)atan2(a.m[4], sb * a.m[5]);
            float c = (float)cos(rx);
            float s = (float)sin(rx);
            if (Fabs(c) > EPS) {
                sy = a.m[5] / c;
                if (Fabs(a.m[8]) > EPS && Fabs(sb) > EPS)
                    sz = -(a.m[8] / (c * sb));
                else
                    sz = a.m[10] / (c * cb);
            } else {
                sz = a.m[9] / s;
                if (Fabs(a.m[4]) > EPS && Fabs(sb) > EPS)
                    sy = a.m[4] / (s * sb);
                else
                    sy = -(a.m[6] / (s * cb));
            }
        } else {
            sx = a.m[0];
            float rx = (float)atan2(-a.m[6], a.m[5]);
            float c = (float)cos(rx);
            float s = (float)sin(rx);
            if (Fabs(c) < EPS) {
                sy = -(a.m[6] / s);
                sz = a.m[9] / s;
            } else {
                sy = a.m[5] / c;
                sz = a.m[10] / c;
            }
        }
    } else if (Fabs(a.m[0]) < EPS) {
    zero:
        float rz = (float)atan2(-a.m[2], a.m[1]);
        float cb = (float)cos(rz);
        float sb;
        float rx;
        if (Fabs(cb) < EPS) {
            sb = (float)sin(rz);
            sx = a.m[2] / sb;
            rx = (float)atan2(a.m[5], a.m[4] * sb);
        } else {
            sx = -(a.m[1] / cb);
            rx = (float)atan2(-a.m[6], a.m[4] * cb);
        }
        float s = (float)sin(rx);
        float c = (float)cos(rx);
        if (Fabs(a.m[0]) < EPS)
            sb = (float)sin(rz);
        if (Fabs(c) < EPS) {
            if (Fabs(a.m[5]) > EPS && Fabs(sb) > EPS)
                sy = -(a.m[5] / (s * sb));
            else
                sy = -(a.m[6] / (s * cb));
        } else
            sy = a.m[4] / c;
        if (Fabs(s) > EPS)
            sz = a.m[8] / s;
        else if (Fabs(sb) > EPS)
            sz = a.m[9] / (c * sb);
        else
            sz = a.m[10] / (c * cb);
    } else {
        float rz = (float)atan2(-a.m[1], a.m[0]);
        float ca = (float)cos(rz);
        float sa = (float)sin(rz);
        float t = -(a.m[2] * sa / a.m[1]);
        float ry = (float)atan(t);
        float cb = (float)cos(ry);
        float sb = (float)sin(ry);
        float rx = (float)atan2(t * a.m[10] * ca + a.m[8], a.m[10] * sa / cb);
        float c = (float)cos(rx);
        float s = (float)sin(rx);
        if (Fabs(sb) > EPS)
            sx = a.m[2] / sb;
        else {
            float d = ca * cb;
            if (Fabs(d) > EPS)
                sx = a.m[0] / d;
            else {
                float e = -(sa * cb);
                if (Fabs(e) > EPS)
                    sx = a.m[1] / e;
                else
                    sx = 1.0f;
            }
        }
        float d1 = s * cb;
        if (Fabs(d1) > EPS)
            sy = -(a.m[6] / d1);
        else {
            float d = ca * s * sb + sa * c;
            if (Fabs(d) > EPS)
                sy = a.m[4] / d;
            else {
                float e = ca * c - sa * s * sb;
                if (Fabs(e) > EPS)
                    sy = a.m[5] / e;
                else
                    sy = 1.0f;
            }
        }
        float d2 = c * cb;
        if (Fabs(d2) > EPS)
            sz = a.m[10] / d2;
        else {
            float d = sa * s - ca * c * sb;
            if (Fabs(d) > EPS)
                sz = a.m[8] / d;
            else {
                float e = sa * c * sb + ca * s;
                if (Fabs(e) > EPS)
                    sz = a.m[9] / e;
                else
                    sz = 1.0f;
            }
        }
    }
    if (sx < 0.0f) {
        if (sy < 0.0f) {
            sx = -sx;
            sy = -sy;
        } else if (sz < 0.0f) {
            sx = -sx;
            sz = -sz;
        }
    }
    if (sy < 0.0f && sz < 0.0f) {
        sy = -sy;
        sz = -sz;
    }
}

#define FMAX(a, b) ((a) > (b) ? (a) : (b))
#define NZ(val) if (Fabs(val) < 0.0000001f) val = 1.0f
#define FIXROT(get, set) { \
        float r = src->m_pos->get(); \
        if (Fabs(r - 3.14159274f) < 0.0174532924f) \
            src->m_pos->set(r - 0.0174532924f); }

#define NewPos(n, e) { \
        n->m_pos = (c_POS *)BES_Alloc(sizeof(c_POS)); \
        COM_EXCP_SetProc(0, e); \
        memset(n->m_pos, 0, sizeof(c_POS)); \
        COM_EXCP_SetProc(0, e + 1); \
        n->m_pos->Init(); }

// STUB: LOGS 0x10012e60 complete logic, not matched yet (inlined matrix code, x87 order)
s_NOD *BES_NOD_Duplicate(s_NOD *src, s_NOD *parent, c_POS *pos, unsigned long flags)
{
    float sx, sy, sz;
    unsigned int i;
    COM_EXCP_SetProc(0, 0xd6d81);
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    COM_EXCP_SetProc(0, 0xd6d82);
    memset(n, 0, sizeof(s_NOD));
    COM_EXCP_SetProc(0, 0xd6d83);
    n->m_parent = parent;
    n->m_entity = n;
    n->m_src = src;
    COM_EXCP_SetProc(0, 0xd6d84);
    strcpy(n->m_name, src->m_name);
    n->m_hash = src->m_hash;
    n->m_clip2 = src->m_clip2;
    n->m_60 = src->m_60;
    n->m_radius = src->m_radius;
    COM_EXCP_SetProc(0, 0xd6d85);
    if (src->m_faces) {
        COM_EXCP_SetProc(0, 0x864732);
        n->m_faces = src->m_faces;
        COM_EXCP_SetProc(0, 0x864733);
        COM_EXCP_SetProc(1, n->m_faces->m_refs);
        COM_EXCP_SetProc(0, 0x864734);
        src->m_faces->m_refs++;
        COM_EXCP_SetProc(0, 0x864735);
    }
    COM_EXCP_SetProc(0, 0xd6d86);
    n->m_flags = src->m_flags;
    if (src->m_name[0] == '&')
        n->m_flags |= 0x2000;
    COM_EXCP_SetProc(0, 0xd6d87);
    if (src->m_88) {
        COM_EXCP_SetProc(0, 0xd6de4);
        n->m_88 = src->m_88;
        COM_EXCP_SetProc(0, 0xd6de5);
        COM_EXCP_SetProc(1, n->m_88->m_18);
        COM_EXCP_SetProc(2, (unsigned long)(n->m_88->m_c * 1000.0f));
        COM_EXCP_SetProc(0, 0xd6de6);
        src->m_88->m_refs++;
        COM_EXCP_SetProc(0, 0xd6de7);
    }
    COM_EXCP_SetProc(0, 0xd6d88);
    n->m_nChild = src->m_nChild;
    if (n->m_nChild)
        n->m_child = (s_NOD **)BES_Alloc(n->m_nChild * 4);
    COM_EXCP_SetProc(0, 0xd6d89);
    if (src->m_pos) {
        NewPos(n, 0xd6d8a)
        COM_EXCP_SetProc(0, 0xd6d8c);
        if (parent && parent->m_pos)
            n->m_pos->SetParent(parent->m_pos);
        else
            n->m_pos->SetParent(pos);
        COM_EXCP_SetProc(0, 0xd6d8d);
        if (src->m_pos->m_move) {
            // the angles are kept away from 180 degrees
            FIXROT(RotX, SetRotX)
            FIXROT(RotY, SetRotY)
            FIXROT(RotZ, SetRotZ)
        }
        c_Matrix m;
        m = src->m_pos->GetMatrix();
        COM_EXCP_SetProc(0, 0xd6d8e);
        MatScale(m, sx, sy, sz);
        COM_EXCP_SetProc(0, 0xd6d8f);
        NZ(sx);
        NZ(sy);
        NZ(sz);
        COM_EXCP_SetProc(0, 0xd6d90);
        if (parent && parent->m_pos)
            m = LOG_10005920(LOG_10025690(parent->m_pos->GetMatrix()), m);
        COM_EXCP_SetProc(0, 0xd6d91);
        c_POS *p = n->m_pos;
        c_Vector3 mp, mr, ms;
        LOG_1000f570(&m, &mr.x, &mr.y, &mr.z, &ms.x, &ms.y, &ms.z, &mp.x, &mp.y, &mp.z);
        NZ(ms.x);
        NZ(ms.y);
        NZ(ms.z);
        p->SetPos(mp.x, mp.y, mp.z);
        p->SetScale(ms.x, ms.y, ms.z);
        p->SetRot(mr.x, mr.y, mr.z);
    }
    COM_EXCP_SetProc(0, 0xd6d92);
    if (!pos) {
        COM_EXCP_SetProc(0, 0xd6d93);
        if (!n->m_pos)
            NewPos(n, 0xd6d94)
        COM_EXCP_SetProc(0, 0xd6d96);
        pos = n->m_pos;
    }
    COM_EXCP_SetProc(0, 0xd6d97);
    COM_EXCP_SetProc(3, src->m_type);
    n->m_type = src->m_type;
    switch (n->m_type) {
    case 0:
    case 2:
        n->m_type = 0;
        break;
    case 1:
        COM_EXCP_SetProc(0, 0xd6d98);
        if (!(flags & 2) && !(n->m_flags & 0x2000)) {
            COM_EXCP_SetProc(0, 0xd6d9a);
            UI3D_obj *o = BES_CreateI3DObject_Instance((UI3D_obj *)src->m_data, n);
            n->m_data = o;
            if (o->m_kind == 1) {
                s_I3D_bound *b = o->m_18;
                sx = Fabs(sx);
                sy = Fabs(sy);
                sz = Fabs(sz);
                float f = FMAX(FMAX(sx, sy), sz);
                b->m_scale2 = 1.0f / (f * f);
            }
        } else {
            COM_EXCP_SetProc(0, 0xd6d99);
            n->m_data = 0;
            n->m_pos->SetIdentity();
            flags |= 2;
        }
        break;
    case 5:
        n->m_type = 5;
        break;
    case 6:
        COM_EXCP_SetProc(0, 0xd6d9b);
        if (!n->m_pos) {
            n->m_type = 0;
            break;
        }
        n->m_type = 6;
        n->m_data = 0;
        if (!n->m_faces)
            BES_NOD_DUM_Fill_nod_cface(n, 1.0f);
        break;
    case 16: {
        s_Text *s = (s_Text *)src->m_data;
        n->m_type = 16;
        s_Text *d = (s_Text *)BES_Alloc(sizeof(s_Text));
        n->m_data = d;
        d->m_0 = s->m_0;
        if (s->m_name) {
            d->m_name = (char *)BES_Alloc(strlen(s->m_name) + 1);
            strcpy(d->m_name, s->m_name);
        } else
            d->m_name = 0;
        if (!n->m_faces)
            BES_NOD_DUM_Fill_nod_cface(n, 0.1f);
        break;
    }
    case 19:
        n->m_type = 19;
        n->m_data = BES_Alloc(4);
        *(int *)n->m_data = *(int *)src->m_data;
        if (!n->m_faces)
            BES_NOD_DUM_Fill_nod_cface(n, 0.3f);
        break;
    case 3:
        COM_EXCP_SetProc(0, 0xd6d9c);
        ((c_ScrObj *)src->m_data)->Ref();
        n->m_data = src->m_data;
        break;
    case 7: {
        s_lig_light *s = (s_lig_light *)src->m_data;
        c_POS *p = n->m_pos;
        unsigned long f = s->m_flags;
        s_lig_light *l = (s_lig_light *)BES_Alloc(sizeof(s_lig_light));
        l->m_pos = p;
        l->m_flags = f | 0x10;
        l->Init();
        g_1036f8a0->AddLight(0, l);
        if (p)
            ((c_POSr *)p)->AddRefOut(&l->m_flags);
        l->SetColor(s->m_color);
        l->SetConst(s->m_constF);
        l->SetPhi(s->m_cosPhi);
        l->SetTheta(s->m_cosTheta);
        l->SetLinear(s->m_linearF);
        l->SetRadius(s->m_radius);
        l->m_dir = s->m_dir;
        l->m_flags = s->m_flags;
        n->m_data = l;
        break;
    }
    case 8:
        n->m_data = ((c_COM_event *)src->m_data)->Clone(n);
        break;
    case 9:
        n->m_data = (void *)(int)LOG_10131290((unsigned short)src->m_data, n);
        break;
    case 10:
        n->m_data = LOG_10108e30(n, (c_COM_sndsw *)src->m_data);
        break;
    case 11:
    case 12:
        COM_EXCP_SetProc(0, 0xd6d9d);
        n->m_data = src->m_data;
        ((s_Shared *)src->m_data)->m_refs++;
        break;
    case 4:
        n->m_84 = 0;
        break;
    case CTYPE_SECTOR: {
        COM_EXCP_SetProc(0, 0xd6d9e);
        s_BES_Sector *s = (s_BES_Sector *)src->m_data;
        s_BES_Sector *d = (s_BES_Sector *)BES_Alloc(sizeof(s_BES_Sector));
        *d = *s;
        d->m_tmpl->m_refs++;
        n->m_data = d;
        ((s_BES_Sector *)n->m_data)->m_sector = LOG_100fe3d0(d, n);
        break;
    }
    case 14: {
        COM_EXCP_SetProc(0, 0xd6d9f);
        s_BES_Portal *s = (s_BES_Portal *)src->m_data;
        s_BES_Portal *d = (s_BES_Portal *)BES_Alloc(sizeof(s_BES_Portal));
        d->m_portal = s->m_portal;
        d->m_other = 0;
        d->m_8 = 0;
        d->m_c = s->m_c;
        d->m_10 = s->m_10;
        d->m_14 = s->m_14;
        d->m_18 = s->m_18;
        d->m_19 = s->m_19;
        d->m_1a = s->m_1a;
        d->m_1c = s->m_1c;
        d->m_c = s->m_c;
        d->m_tmpl = s->m_tmpl;
        d->m_tmpl->m_refs++;
        n->m_data = d;
        ((s_BES_Portal *)n->m_data)->m_portal = LOG_100fe3f0(((s_BES_Sector *)n->m_parent->m_data)->m_sector,
            ((s_BES_Sector *)g_10240f28->m_data)->m_sector, d, n);
        break;
    }
    case 15: {
        COM_EXCP_SetProc(0, 0xd6da0);
        s_BES_Occluder *s = (s_BES_Occluder *)src->m_data;
        s_BES_Occluder *d = (s_BES_Occluder *)BES_Alloc(sizeof(s_BES_Occluder));
        *d = *s;
        d->m_tmpl->m_refs++;
        n->m_data = d;
        if (n->m_parent->m_type == CTYPE_SECTOR)
            ((s_BES_Occluder *)n->m_data)->m_occl = LOG_100fe4f0(((s_BES_Sector *)n->m_parent->m_data)->m_sector, d, n);
        else
            ((s_BES_Occluder *)n->m_data)->m_occl = LOG_100fe4f0(((s_BES_Sector *)g_10240f28->m_data)->m_sector, d, n);
        break;
    }
    case 17:
        break;
    case 18:
        LOG_10012da0(n, src);
        break;
    default:
        COM_EXCP_SetProc(0, 0xd6da1);
        if (n->m_type >= 0x100 && n->m_type <= 0xffff)
            g_1018f094(n, 6, src);
        else {
            LG(2, "BES_NOD_Duplicate: Unresolved nod type: %d", n->m_type);
            COM_message("BES_NOD_Duplicate: Unresolved nod type: %d", n->m_type);
        }
        break;
    }
    COM_EXCP_SetProc(0, 0xd6da2);
    if (n->m_flags & 2)
        n->m_84 = REN_OCL_Duplicate((c_REN_Ocluder *)src->m_84);
    if (n->m_flags & 0x4000) {
        s_BarAnim *s = (s_BarAnim *)src->m_84;
        s_BarAnim *d = (s_BarAnim *)BES_Alloc(sizeof(s_BarAnim));
        memset(d, 0, sizeof(s_BarAnim));
        d->m_nod = n;
        d->m_4 = s->m_4;
        d->m_8 = s->m_8;
        memcpy(d->m_dot, s->m_dot, sizeof(d->m_dot));
        n->m_84 = d;
    }
    if (n->m_flags & 0x20000) {
        s_Ladder *s = (s_Ladder *)src->m_84;
        s_Ladder *d = (s_Ladder *)BES_Alloc(sizeof(s_Ladder));
        memset(d, 0, sizeof(s_Ladder));
        d->m_nod = n;
        memcpy(d->m_dummy, s->m_dummy, sizeof(d->m_dummy));
        n->m_84 = d;
    }
    if (n->m_flags & 0x40000) {
        s_PlaneSet *s = (s_PlaneSet *)src->m_84;
        s_PlaneSet *d = (s_PlaneSet *)BES_Alloc(sizeof(s_PlaneSet));
        d->m_flags = 0;
        d->m_pos = 0;
        d->m_n = 0;
        d->m_local = 0;
        d->m_world = 0;
        n->m_flags |= 0x40000;
        d->m_pos = n->m_pos;
        d->m_pos->AddRef(&d->m_flags);
        d->m_n = s->m_n;
        d->m_local = (s_CfacePlane *)BES_Alloc(d->m_n * sizeof(s_CfacePlane));
        d->m_world = (s_CfacePlane *)BES_Alloc(d->m_n * sizeof(s_CfacePlane));
        memcpy(d->m_local, s->m_local, d->m_n * sizeof(s_CfacePlane));
        d->m_flags &= ~4;
        d->m_pos->GetMatrix();
        const c_Matrix &m = d->m_pos->m_mat;
        for (i = 0; i < d->m_n; i++) {
            for (int j = 0; j < 3; j++)
                d->m_world[i].m_v[j] = LOG_100146b0(m, d->m_local[i].m_v[j]);
            d->m_world[i].CalcPlane();
        }
        n->m_84 = d;
    }
    COM_EXCP_SetProc(0, 0xd6da3);
    n->m_nChild = 0;
    for (i = 0; i < src->m_nChild; i++) {
        s_NOD *c = src->m_child[i];
        if (!(c->m_flags & 8) || !(flags & 1)) {
            n->m_child[n->m_nChild] = BES_NOD_Duplicate(c, n, pos, flags);
            n->m_nChild++;
        }
    }
    COM_EXCP_SetProc(0, 0xd6da4);
    if (n->m_nChild != src->m_nChild) {
        s_NOD **old = n->m_child; // never freed
        n->m_child = (s_NOD **)BES_Alloc(n->m_nChild * 4);
        for (i = 0; i < n->m_nChild; i++)
            n->m_child[i] = old[i];
    }
    COM_EXCP_SetProc(0, 0xd6da5);
    if (n->m_type == 18)
        LOG_10012c90(n->m_data);
    COM_EXCP_SetProc(0, 0xd6da6);
    return n;
}

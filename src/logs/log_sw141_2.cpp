// logs.dll: face mesh of a loaded node, object script detection and instance linking.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_CfacePlane {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    float m_d;                  // +0x30
    int _34[3];
    unsigned short m_uv[6];     // +0x40
};

struct s_NodFaces {
    int m_n;                    // +0x00
    s_CfacePlane *m_f;          // +0x04
    int m_8;                    // +0x08
    float *m_box;               // +0x0c
};

struct s_MeshPart {
    void *m_mat;                // +0x00
    unsigned int m_nVtx;        // +0x04
    unsigned int m_fvf;         // +0x08
    unsigned int m_stride;      // +0x0c
    unsigned int m_nTri;        // +0x10
    char *m_vtx;                // +0x14
    unsigned int *m_tri;        // +0x18
};

struct s_Mesh {
    unsigned int m_n;           // +0x00
    int m_36;                   // +0x04
    char *m_prop;               // +0x08
    s_MeshPart *m_part;         // +0x0c
};

struct s_NOD {
    int _00[18];
    s_NodFaces *m_faces;        // +0x48

    void M_10005ac0(s_Mesh *m);
};

class c_Matrix;

void *INI_read(char *buf, unsigned long len, char *sect, char *fmt, unsigned long *n, int hex);
void INI_release(void *p);
void LG(unsigned long level, char *fmt, ...);
void COM_message(char *fmt, ...);

extern HANDLE g_110cb9f0;

static __forceinline float V_Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static __forceinline void V_Cross(c_Vector3 *o, float ax, float ay, float az, float bx, float by, float bz)
{
    o->x = bz * ay - by * az;
    o->y = bx * az - bz * ax;
    o->z = by * ax - bx * ay;
}

static __forceinline void V_Norm(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

static __forceinline void F_Plane(s_CfacePlane *f)
{
    float ax = f->m_v[1].x - f->m_v[0].x;
    float ay = f->m_v[1].y - f->m_v[0].y;
    float az = f->m_v[1].z - f->m_v[0].z;
    float bx = f->m_v[0].x - f->m_v[2].x;
    float by = f->m_v[0].y - f->m_v[2].y;
    float bz = f->m_v[0].z - f->m_v[2].z;
    V_Cross(&f->m_n, ax, ay, az, bx, by, bz);
    V_Norm(&f->m_n);
    f->m_d = V_Dot(f->m_v[0], f->m_n);
}

// STUB: LOGS 0x10005ac0 register allocation, frame 4 bytes larger
void s_NOD::M_10005ac0(s_Mesh *m)
{
    float minz = 3.402823466e+38F, miny = 3.402823466e+38F, minx = 3.402823466e+38F;
    float maxz = -3.402823466e+38F, maxy = -3.402823466e+38F, maxx = -3.402823466e+38F;
    unsigned int nTri = 0;
    unsigned int i;
    for (i = 0; i < m->m_n; i++)
        nTri += m->m_part[i].m_nTri;
    if (nTri > 0) {
        m_faces = (s_NodFaces *)HeapAlloc(g_110cb9f0, 0, sizeof(s_NodFaces));
        m_faces->m_8 = 1;
        m_faces->m_n = nTri;
        m_faces->m_f = (s_CfacePlane *)HeapAlloc(g_110cb9f0, 0, m_faces->m_n * sizeof(s_CfacePlane));
        s_CfacePlane *f = m_faces->m_f;
        for (i = 0; i < m->m_n; i++) {
            unsigned int stride = m->m_part[i].m_stride;
            char *vtx = m->m_part[i].m_vtx;
            unsigned int j = 0;
            for (unsigned int t = 0; t < m->m_part[i].m_nTri; t++) {
                for (int k = 0; k < 3; k++) {
                    f->m_v[k] = *(c_Vector3 *)(vtx + m->m_part[i].m_tri[j] * stride);
                    j++;
                    if (f->m_v[k].x > maxx)
                        maxx = f->m_v[k].x;
                    if (f->m_v[k].x < minx)
                        minx = f->m_v[k].x;
                    if (f->m_v[k].y > maxy)
                        maxy = f->m_v[k].y;
                    if (f->m_v[k].y < miny)
                        miny = f->m_v[k].y;
                    if (f->m_v[k].z > maxz)
                        maxz = f->m_v[k].z;
                    if (minz > f->m_v[k].z)
                        minz = f->m_v[k].z;
                }
                F_Plane(f);
                f++;
            }
        }
        m_faces->m_box = (float *)HeapAlloc(g_110cb9f0, 0, 24);
        m_faces->m_box[0] = minx;
        m_faces->m_box[1] = maxx;
        m_faces->m_box[2] = miny;
        m_faces->m_box[3] = maxy;
        m_faces->m_box[4] = minz;
        m_faces->m_box[5] = maxz;
    }
}

struct s_ObjInfo {
    int m_type;                 // +0x00  1 sector, 2 portal, 3 occluder
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    int m_c[3];                 // +0x0c
    char m_18, m_19, m_1a;      // +0x18
};

// FUNCTION: LOGS 0x10006c50
int LOG_10006c50(char *prop, c_Matrix *out)
{
    char buf[2048];
    if (prop) {
        if (strlen(prop) > 2045) {
            COM_message("ERROR: BES_read_obj_script_detect_SPO(): local buffer overflow %d [max. 2045]", strlen(prop));
            return 0;
        }
        s_ObjInfo *info = (s_ObjInfo *)out;
        strcpy(buf, prop);
        strcat(buf, "\nE");
        unsigned long len = strlen(buf);
        unsigned long n;
        int *v = (int *)INI_read(buf, len, "Sector", "i", &n, 0);
        if (n > 0) {
            info->m_type = 1;
            info->m_8 = v[0];
            info->m_4 = 1;
            INI_release(v);
            return 1;
        }
        INI_release(v);
        v = (int *)INI_read(buf, len, "Portal", "fffiii", &n, 0);
        if (n > 0) {
            info->m_type = 2;
            info->m_c[0] = v[0];
            info->m_c[1] = v[1];
            info->m_c[2] = v[2];
            info->m_18 = (char)v[3];
            info->m_19 = (char)v[4];
            info->m_1a = (char)v[5];
            INI_release(v);
            return 1;
        }
        INI_release(v);
        v = (int *)INI_read(buf, len, "Ocluder", "i", &n, 0);
        if (n > 0) {
            info->m_type = 3;
            info->m_4 = v[0];
            INI_release(v);
            return 1;
        }
        INI_release(v);
        info->m_type = 0;
    }
    return 0;
}

struct s_InstFaces;

class c_InstFacesOwner {
public:
    int _00[18];
    s_InstFaces *m_48;          // +0x48
    void Copy(s_InstFaces *src); // 0x10005eb0
};

struct s_InstMesh {
    c_Vector3 m_0;              // +0x00
    int _0c[3];
    int m_18;                   // +0x18
    int _1c;
    unsigned long m_flags;      // +0x20
};

struct s_InstBlk {
    int m_0[24];                // +0x00
    int _60[25];
    unsigned long m_c4;         // +0xc4
};

struct s_InstObj {
    int _00[2];
    c_InstFacesOwner *m_8;      // +0x08
    s_InstMesh *m_mesh;         // +0x0c
    s_InstBlk *m_10;            // +0x10
    int _14[2];
    void *m_1c;                 // +0x1c
    int _20[4];
    int m_30;                   // +0x30
};

struct s_InstList {
    s_InstList *m_next;         // +0x00
    int m_id;                   // +0x04
    unsigned int m_n;           // +0x08
    unsigned int m_cap;         // +0x0c
    s_InstObj **m_obj;          // +0x10
};

extern s_InstList *g_1018fe48;

class c_RenDev {
public:
#define V8(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7();
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(a)
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void Attach(void *mesh, int *a, s_InstObj *o); // +0x170
};

extern c_RenDev *g_1036f8a0;

// FUNCTION: LOGS 0x100072c0
void LOG_100072c0()
{
    s_InstList *p = g_1018fe48;
    g_1018fe48 = 0;
    while (p) {
        void *mesh = 0;
        c_Vector3 pos;
        int m18;
        c_InstFacesOwner *owner;
        s_InstBlk *blk;
        for (unsigned int i = 0; i < p->m_n; i++) {
            if (p->m_obj[i]->m_1c) {
                s_InstObj *e = p->m_obj[i];
                mesh = e->m_1c;
                pos = e->m_mesh->m_0;
                m18 = e->m_mesh->m_18;
                owner = (c_InstFacesOwner *)e->m_8->m_48;
                blk = e->m_10;
                break;
            }
        }
        if (!mesh) {
            LG(0xb, "Bes loader: instance id %d : mesh not found", p->m_id);
        } else {
            for (unsigned int j = 0; j < p->m_n; j++) {
                if (!p->m_obj[j]->m_1c) {
                    p->m_obj[j]->m_1c = mesh;
                    g_1036f8a0->Attach(mesh, &p->m_obj[j]->m_30, p->m_obj[j]);
                    s_InstMesh *a = p->m_obj[j]->m_mesh;
                    a->m_0 = pos;
                    a->m_18 = m18;
                    a->m_flags |= 4;
                    p->m_obj[j]->m_8->Copy((s_InstFaces *)owner);
                    s_InstBlk *d = p->m_obj[j]->m_10;
                    memcpy(d->m_0, blk->m_0, sizeof(d->m_0));
                    d->m_c4 |= 4;
                }
            }
        }
        if (p->m_obj) {
            HeapFree(g_110cb9f0, 0, p->m_obj);
            p->m_obj = 0;
        }
        s_InstList *q = p;
        p = p->m_next;
        if (q)
            HeapFree(g_110cb9f0, 0, q);
    }
}

// logs.dll: faces and spheres of a physics object go into the collision oct trees.
#include <windows.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

class c_Matrix {
public:
    float m[16];
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    float m_mat[16];            // +0x0c

    void GetMatrix(c_Matrix *out); // 0x100087b0
};

struct s_plane {
    c_Vector3 m_n;
    float m_d;
};

class c_COM_ColMat {
public:
    int _00[0xe54 / 4];
    int m_e54;                  // +0xe54  water
};

class s_COM_GROW_type;

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    s_plane m_plane;            // +0x24
    ulong m_mat;                // +0x34
    c_COM_ColMat *m_col;        // +0x38
    s_COM_GROW_type *m_grow;    // +0x3c
    short m_bb[6];              // +0x40
};

class c_COM_FaceOctTree {
public:
    void AddFace(c_cface *f); // 0x1003be90
};

extern c_COM_FaceOctTree g_10269948;
extern c_COM_FaceOctTree g_102699d0;
extern c_COM_FaceOctTree g_10269e58;
extern c_COM_FaceOctTree g_10275350;

struct s_OctSph94 {             // 0x14 bytes
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
    c_COM_ColMat *m_col;        // +0x10
};
extern void *g_102767e8;
extern int g_103300b0;
extern int g_1024d420;
extern HANDLE g_110cb9f0;

struct s_Sph94 {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
};

struct s_PHS_CreateDO {
    int _00[5];
    ulong m_14;                 // +0x14  material
    int _18[6];
    unsigned int m_n0;          // +0x30
    c_Vector3 *m_v0;            // +0x34  three corners per face
    ulong *m_m0;                // +0x38
    int _3c;
    unsigned int m_n1;          // +0x40
    c_Vector3 *m_v1;            // +0x44
    ulong *m_m1;                // +0x48
    unsigned int m_nSph;        // +0x4c
    s_Sph94 *m_sph;             // +0x50
    int _54[18];
};

c_COM_ColMat *COM_COLMAT_GetFromName(ulong name, int any); // 0x10034810
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0
void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

#define SPH ((s_OctSph94 *)g_102767e8)

static __forceinline c_Vector3 ToWorld94(c_Vector3 *v, c_POS *pos)
{
    c_Matrix tmp;
    pos->GetMatrix(&tmp);
    return LOG_10005de0(v, pos->m_mat);
}

// Adds both face sets of p (and the spheres with the second one) to the collision trees; returns 1.
// STUB: LOGS 0x1003b3c0 frame 0x174 instead of 0x180, register allocation; emutest WEAK, reread
int LOG_1003b3c0(s_PHS_CreateDO *p, s_NOD *n, int same)
{
    unsigned int num;
    c_Vector3 *verts;
    ulong *mats;

    for (unsigned int j = 0; j < 2; j++) {
        switch (j) {
        case 0:
            num = p->m_n0;
            verts = p->m_v0;
            mats = p->m_m0;
            break;
        case 1:
            num = p->m_n1;
            verts = p->m_v1;
            mats = p->m_m1;
            break;
        }
        for (unsigned int i = 0; i < num; i++) {
            c_cface f;
            for (int k = 0; k < 3; k++) {
                c_Vector3 v = *verts++;
                f.m_v[k] = ToWorld94(&v, n->m_pos);
            }
            float ax = f.m_v[1].x - f.m_v[0].x;
            float ay = f.m_v[1].y - f.m_v[0].y;
            float az = f.m_v[1].z - f.m_v[0].z;
            float bx = f.m_v[0].x - f.m_v[2].x;
            float by = f.m_v[0].y - f.m_v[2].y;
            float bz = f.m_v[0].z - f.m_v[2].z;
            f.m_plane.m_n.x = bz * ay - by * az;
            f.m_plane.m_n.y = bx * az - bz * ax;
            f.m_plane.m_n.z = by * ax - bx * ay;
            float l = (float)sqrt(f.m_plane.m_n.z * f.m_plane.m_n.z + f.m_plane.m_n.y * f.m_plane.m_n.y
                                  + f.m_plane.m_n.x * f.m_plane.m_n.x);
            if (l > 0.0f) {
                float s = 1.0f / l;
                f.m_plane.m_n.x = f.m_plane.m_n.x * s;
                f.m_plane.m_n.y = f.m_plane.m_n.y * s;
                f.m_plane.m_n.z = f.m_plane.m_n.z * s;
            }
            f.m_plane.m_d = f.m_plane.m_n.z * f.m_v[0].z + f.m_plane.m_n.y * f.m_v[0].y
                            + f.m_plane.m_n.x * f.m_v[0].x;
            f.m_mat = mats ? mats[i] : p->m_14;
            switch (j) {
            case 0:
                if (COM_COLMAT_GetFromName(f.m_mat, 0)->m_e54)
                    g_10269948.AddFace(&f);
                else if (same)
                    g_10269e58.AddFace(&f);
                else
                    g_10275350.AddFace(&f);
                break;
            case 1:
                if (COM_COLMAT_GetFromName(f.m_mat, 0)->m_e54)
                    LG(1, "OCT_AddPhsInfoToTrees(), high face cannot have water material!(%s)", n->m_name);
                else
                    g_102699d0.AddFace(&f);
                break;
            }
        }

        if (j == 1 && p->m_nSph > 0 && (unsigned int)g_103300b0 < (unsigned int)g_1024d420) {
            for (unsigned int i = 0; i < p->m_nSph; i++) {
                c_Vector3 c = p->m_sph[i].m_pos;
                SPH[g_103300b0].m_pos = ToWorld94(&c, n->m_pos);
                c_Vector3 e;
                e.x = p->m_sph[i].m_pos.x + p->m_sph[i].m_r;
                e.y = p->m_sph[i].m_pos.y + p->m_sph[i].m_r;
                e.z = p->m_sph[i].m_pos.z + p->m_sph[i].m_r;
                c_Vector3 d = ToWorld94(&e, n->m_pos);
                d.x -= SPH[g_103300b0].m_pos.x;
                d.y -= SPH[g_103300b0].m_pos.y;
                d.z -= SPH[g_103300b0].m_pos.z;
                float x = (float)fabs(d.x);
                float y = (float)fabs(d.y);
                float z = (float)fabs(d.z);
                if (x > y)
                    SPH[g_103300b0].m_r = x > z ? x : z;
                else
                    SPH[g_103300b0].m_r = y > z ? y : z;
                SPH[g_103300b0].m_col = COM_COLMAT_GetFromName(p->m_14, 0);
                g_103300b0++;
                if (g_103300b0 == g_1024d420) {
                    g_1024d420 += 500;
                    s_OctSph94 *q = (s_OctSph94 *)HeapAlloc(g_110cb9f0, 0, g_1024d420 * sizeof(s_OctSph94));
                    if (!q) {
                        g_1024d420 -= 500;
                        COM_message("Out of memory#$^^(&%!%@%^^!%");
                        break;
                    }
                    for (unsigned int m = 0; m < (unsigned int)g_103300b0; m++)
                        q[m] = SPH[m];
                    if (g_102767e8)
                        HeapFree(g_110cb9f0, 0, g_102767e8);
                    g_102767e8 = q;
                }
            }
        }
        if (same)
            break;
    }
    return 1;
}

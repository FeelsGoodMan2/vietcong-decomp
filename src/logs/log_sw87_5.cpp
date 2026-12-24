// logs.dll: collision faces and physics objects from a NOD tree.
#include <string.h>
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

class c_COM_ColMat;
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
extern c_COM_FaceOctTree g_10269e58;

class c_LOG_10034aa0 {
public:
    int M_10034aa0(c_POS *pos); // 0x10034aa0
};

struct s_NodFace {
    c_Vector3 m_v[3];           // +0x00
    int _24[10];
};

struct s_NodFaces {
    unsigned int m_n;           // +0x00
    s_NodFace *m_p;             // +0x04
};

struct s_Model {
    int _00[2];
    int m_8;                    // +0x08
};

struct I3D_obj {
    int _00;
    unsigned char m_4;          // +0x04
};

struct s_PHS_CreateDO {
    int _00[5];
    int m_14;                   // +0x14
    int _18[33];
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    s_NodFaces *m_faces;        // +0x48
    int _4c[3];
    ulong m_flags;              // +0x58
    int _5c[3];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    int _70[3];
    int m_type;                 // +0x7c
    void *m_data;               // +0x80
    int _84;
    s_Model *m_88;              // +0x88
};

void COM_EXCP_SetProc(unsigned long i, unsigned long v); // 0x1013c280
void COM_message(char *fmt, ...); // 0x101383a0
int PHS_FillPHSInfoCollisions(I3D_obj *o, s_PHS_CreateDO *p, int *same); // 0x100a4a30
void PHS_ReleasePHSInfo(s_PHS_CreateDO *p); // 0x100a70f0
int LOG_1003b3c0(s_PHS_CreateDO *p, s_NOD *n, int same); // 0x1003b3c0
int LOG_1003b970(s_NOD *n); // 0x1003b970

static __inline c_Vector3 ToWorld(const c_Vector3 &v, const float *m)
{
    if (!m)
        return v;
    const c_Vector3 *p = &v;
    float w = 1.0f / (m[3] * p->x + m[7] * p->y + m[11] * p->z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * p->x + m[4] * p->y + m[8] * p->z + m[12]) * w;
    r.y = (m[1] * p->x + m[5] * p->y + m[9] * p->z + m[13]) * w;
    r.z = (m[2] * p->x + m[6] * p->y + m[10] * p->z + m[14]) * w;
    return r;
}

// STUB: LOGS 0x1003b970 complete; inner loop counters and one stack slot differ; emutest OK
int LOG_1003b970(s_NOD *n)
{
    COM_EXCP_SetProc(0, 0x752061);
    switch (n->m_type) {
    case 3:
        COM_EXCP_SetProc(0, 0x752062);
        ((c_LOG_10034aa0 *)n->m_data)->M_10034aa0(n->m_pos);
        COM_EXCP_SetProc(0, 0x752063);
        break;
    case 1:
        COM_EXCP_SetProc(0, 0x752064);
        if ((n->m_flags & 0x80) && n->m_faces) {
            COM_EXCP_SetProc(0, 0x752065);
            for (unsigned int i = 0; i < n->m_faces->m_n; i++) {
                COM_EXCP_SetProc(0, 0x752066);
                c_cface f;
                for (int k = 0; k < 3; k++) {
                    COM_EXCP_SetProc(0, 0x752067);
                    c_POS *pos = n->m_pos;
                    c_Vector3 v = n->m_faces->m_p[i].m_v[2 - k];
                    c_Matrix tmp;
                    pos->GetMatrix(&tmp);
                    f.m_v[k] = ToWorld(v, pos->m_mat);
                    COM_EXCP_SetProc(0, 0x752068);
                }
                COM_EXCP_SetProc(0, 0x75206a);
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
                strcpy((char *)&f.m_mat, "C-");
                COM_EXCP_SetProc(0, 0x75206b);
                g_10269e58.AddFace(&f);
                COM_EXCP_SetProc(0, 0x75206c);
            }
        } else if ((n->m_flags & 0x2000000) && !(n->m_flags & 0x800020) && n->m_data
                   && !(((I3D_obj *)n->m_data)->m_4 & 8)) {
            COM_EXCP_SetProc(0, 0x75206d);
            s_PHS_CreateDO info;
            memset(&info, 0, sizeof(info));
            COM_EXCP_SetProc(0, 0x75206e);
            int same;
            PHS_FillPHSInfoCollisions((I3D_obj *)n->m_data, &info, &same);
            COM_EXCP_SetProc(0, 0x75206f);
            if (!n->m_88)
                info.m_14 = 0;
            else
                info.m_14 = n->m_88->m_8;
            COM_EXCP_SetProc(0, 0x752070);
            if (!LOG_1003b3c0(&info, n, same)) {
                COM_EXCP_SetProc(0, 0x752071);
                COM_message("Failed to add object: %s - transformations error", n->m_name);
            }
            COM_EXCP_SetProc(0, 0x752072);
            PHS_ReleasePHSInfo(&info);
            COM_EXCP_SetProc(0, 0x752073);
        }
        COM_EXCP_SetProc(0, 0x752074);
        break;
    }
    COM_EXCP_SetProc(0, 0x752075);
    for (unsigned int c = 0; c < n->m_nChild; c++) {
        COM_EXCP_SetProc(0, 0x752076);
        int r = LOG_1003b970(n->m_child[c]);
        COM_EXCP_SetProc(0, 0x752077);
        if (!r)
            return 0;
    }
    COM_EXCP_SetProc(0, 0x752078);
    return 1;
}

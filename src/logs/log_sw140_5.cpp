// logs.dll: burning object: creation from a node and the spheres of the burning points.
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

class c_Matrix {
public:
    float m[16];
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

extern HANDLE g_110cb9f0;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    void *m_move;               // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    c_Matrix GetMatrix(); // 0x100087b0

    // inline copy of 0x10010880
    __forceinline void AddLink(unsigned long *link)
    {
        if (link) {
            unsigned int n = m_nLink;
            m_nLink = n + 1;
            unsigned long **p = (unsigned long **)NEW((n + 1) * 4);
            if (m_link) {
                memcpy(p, m_link, n * 4);
                BES_FREE(m_link);
            }
            m_link = p;
            p[n] = link;
        }
    }
};

class c_PHS_do;
class c_COM_BURN_obj;
class c_COM_ColMat;

struct s_NOD {
    int _00;
    c_POS *m_pos;               // +0x04
    int _08[33];
    c_PHS_do *m_ent;            // +0x8c
    c_COM_BURN_obj *m_burn;     // +0x90
};

class c_BurnSph {
public:
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_r;                  // +0x18
    c_POS *m_node;              // +0x1c
    unsigned long m_flags;      // +0x20

    __forceinline void Init(c_POS *pos)
    {
        pos->AddLink(&m_flags);
        pos->m_refs++;
        m_node = pos;
        m_world.x = 0;
        m_world.y = 0;
        m_world.z = 0;
        m_flags |= 4;
        m_pos.x = m_pos.y = m_pos.z = 0;
    }
    void Set(c_Vector3 p, float r) { m_r = r; m_pos = p; m_flags |= 4; }
};

struct s_BurnPoint {
    c_Vector3 m_pos;            // +0x00
    void *m_mat;                // +0x0c
};

struct s_BurnPart {             // 0x28 bytes
    c_Vector3 m_org;            // +0x00
    float m_r;                  // +0x0c
    unsigned int m_nx, m_ny, m_nz; // +0x10
    unsigned char *m_grid;      // +0x1c
    unsigned int m_n;           // +0x20
    s_BurnPoint *m_p;           // +0x24
};

struct s_BurnTri {
    c_Vector3 m_v[3];
};

struct s_BurnMat;

class c_BurnFx {
public:
    int m_refs;                 // +0x00
    unsigned int m_n;           // +0x04
    s_BurnPart *m_part;         // +0x08

    int Init(s_BurnTri *tri, s_BurnMat **mat, unsigned int n, float x); // 0x10024180
};

struct s_BurnState {
    float m_time;               // +0x00  > 0 burning
    float m_rnd;                // +0x04
    int m_08;                   // +0x08  flags
};

struct s_BurnQueue {            // 0x18 bytes
    s_sphere m_s;               // +0x00
    int _10[2];
};

struct s_CalcBSphData {
    c_Vector3 *m_v;             // +0x00
    unsigned long m_stride;     // +0x04
    unsigned long m_n;          // +0x08
};

int PHS_GetObjectFaces(c_PHS_do *p, c_Vector3 *v, unsigned long *mat, unsigned long *n);
void Calculate_BSphere_points(s_CalcBSphData **d, unsigned long n, unsigned long iter, c_Vector3 *c, float *r);
void COM_message(char *fmt, ...); // 0x101383a0

class c_COM_BURN_obj {
public:
    unsigned long m_flags;      // +0x00
    s_NOD *m_nod;               // +0x04
    c_BurnFx *m_fx;             // +0x08
    s_BurnState **m_state;      // +0x0c
    float m_timer;              // +0x10
    unsigned int m_nQ;          // +0x14
    s_BurnQueue *m_q;           // +0x18
    c_BurnSph *m_sph;           // +0x1c
    unsigned int m_nBlock;      // +0x20
    void *m_block;              // +0x24

    int Init(s_NOD *nod); // 0x10020850
    int GetSpheres(s_sphere *s, unsigned int *n, unsigned int max); // 0x100217e0
};

// STUB: LOGS 0x10020850 registers and stack slots
int c_COM_BURN_obj::Init(s_NOD *nod)
{
    memset(this, 0, sizeof(*this));
    m_nod = nod;
    m_flags = 4;
    m_state = 0;
    m_block = 0;
    m_nBlock = 0;
    s_BurnTri *tri = 0;
    unsigned long *mat = 0;
    unsigned long num = 0;
    int ok = 1;
    if (nod->m_ent) {
        PHS_GetObjectFaces(nod->m_ent, 0, 0, &num);
        tri = (s_BurnTri *)NEW(num * sizeof(s_BurnTri));
        mat = (unsigned long *)NEW(num * 4);
        if (PHS_GetObjectFaces(nod->m_ent, (c_Vector3 *)tri, mat, &num)) {
            if (num) {
                m_fx = (c_BurnFx *)NEW(sizeof(c_BurnFx));
                if (!m_fx->Init(tri, (s_BurnMat **)mat, num, 2.0f)) {
                    BES_FREE(m_fx);
                    ok = 0;
                }
            } else
                ok = 0;
        } else {
            COM_message("c_COM_BURN_obj::Init() failed");
            ok = 0;
        }
    } else
        ok = 0;
    if (tri)
        HeapFree(g_110cb9f0, 0, tri);
    if (mat)
        HeapFree(g_110cb9f0, 0, mat);
    if (ok) {
        m_sph = (c_BurnSph *)NEW(sizeof(c_BurnSph));
        m_sph->Init(m_nod->m_pos);
        s_CalcBSphData **d = (s_CalcBSphData **)NEW(m_fx->m_n * 4);
        unsigned int i;
        for (i = 0; i < m_fx->m_n; i++) {
            d[i] = (s_CalcBSphData *)NEW(sizeof(s_CalcBSphData));
            d[i]->m_v = (c_Vector3 *)m_fx->m_part[i].m_p;
            d[i]->m_stride = 0x10;
            d[i]->m_n = m_fx->m_part[i].m_n;
        }
        c_Vector3 center;
        float r;
        Calculate_BSphere_points(d, m_fx->m_n, 11, &center, &r);
        for (i = 0; i < m_fx->m_n; i++)
            BES_FREE(d[i]);
        if (d)
            HeapFree(g_110cb9f0, 0, d);
        m_sph->Set(center, r);
    }
    return ok;
}

static __forceinline c_Vector3 XForm(const c_Vector3 *v, const float *m)
{
    if (!m)
        return *v;
    c_Vector3 r;
    float w = 1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    r.x = (m[4] * v->y + m[8] * v->z + v->x * m[0] + m[12]) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13]) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14]) * w;
    return r;
}

// STUB: LOGS 0x100217e0 x87 sum order in point*matrix, loop induction variables
int c_COM_BURN_obj::GetSpheres(s_sphere *s, unsigned int *n, unsigned int max)
{
    if (!(m_flags & 1))
        return 1;
    c_POS *pos = m_nod->m_pos;
    unsigned int num = *n;
    pos->GetMatrix();
    float *m = pos->m_mat.m;
    unsigned int i;
    for (i = 0; i < m_fx->m_n; i++) {
        s_BurnPart *part = &m_fx->m_part[i];
        for (unsigned int j = 0; j < part->m_n; j++) {
            if (m_state[i][j].m_time > 0.0f && !(m_state[i][j].m_08 & 1)) {
                s[num].m_pos = XForm(&part->m_p[j].m_pos, m);
                s[num].m_r = part->m_r;
                num++;
                if (num == max) {
                    *n = max;
                    return 0;
                }
            }
        }
    }
    for (i = 0; i < m_nQ; i++) {
        s[num].m_pos = XForm(&m_q[i].m_s.m_pos, m);
        s[num].m_r = m_q[i].m_s.m_r;
        num++;
        if (num == max) {
            *n = max;
            return 0;
        }
    }
    *n = num;
    return 1;
}

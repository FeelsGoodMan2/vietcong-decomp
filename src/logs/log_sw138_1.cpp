// logs.dll: burning object, igniting and putting out a point, burning points in a sphere.
#define EULER LOG_10006b60
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    float LengthSq() const { return x * x + y * y + z * z; }
};

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

extern HANDLE g_110cb9f0;

#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)

void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x10006b60
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
c_Matrix LOG_10025690(const c_Matrix &m); // 0x10025690
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0
void LOG_100a3180(c_Matrix *m, int *idx, float *d); // 0x100a3180
void LOG_100250a0(c_Matrix *m, int *idx, float *b); // 0x100250a0
void LOG_10025e60(unsigned int obj, unsigned int part, unsigned int point); // 0x10025e60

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

    int IsFlag4(); // 0x10008790
    c_Matrix GetMatrix(); // 0x100087b0

    // inlined copy of GetMatrix (0x100087b0)
    __forceinline c_Matrix *Update()
    {
        if (!(m_flags & 2) && ((m_flags & 4) || (m_parent && m_parent->IsFlag4()))) {
            for (unsigned int i = 0; i < m_nLink; i++)
                *m_link[i] |= 4;
            m_flags &= ~4;
            if (m_parent) {
                if (m_move) {
                    c_Matrix t;
                    EULER(&t, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
                    m_mat = LOG_10005920(m_parent->GetMatrix(), t);
                } else
                    m_mat = LOG_10005920(m_parent->GetMatrix(), *m_68);
            } else if (m_move)
                LOG_10006b60(&m_mat, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
                        m_move->m_scale.x, m_move->m_scale.y, m_move->m_scale.z, m_move->m_pos.x, m_move->m_pos.y, m_move->m_pos.z);
            else
                m_mat = *m_68;
        }
        return &m_mat;
    }
};

class c_PHS_do {                // physical object of a node
public:
    int _00[3];
    unsigned int *m_net;        // +0x0c  network object, first field is its id
    int m_flags;                // +0x10
};

class c_COM_BURN_obj;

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

    c_Vector3 GetWorld(); // 0x10027060
};

struct s_BurnMat {
    int _00[909];
    int m_burns;                // +0xe34
    int m_type;                 // +0xe38
    float m_r;                  // +0xe3c  size of one flame
    float m_heat;               // +0xe40  heat that ignites a neighbour
    float m_time;               // +0xe44  burning time
};

struct s_BurnPoint {
    c_Vector3 m_pos;            // +0x00
    s_BurnMat *m_mat;           // +0x0c
};

struct s_BurnPart {             // 0x28 bytes
    c_Vector3 m_org;            // +0x00  centre of the first cell
    float m_r;                  // +0x0c
    unsigned int m_nx, m_ny, m_nz; // +0x10
    unsigned char *m_grid;      // +0x1c  point of each cell, 0xff = none
    unsigned int m_n;           // +0x20
    s_BurnPoint *m_p;           // +0x24
};

struct s_BurnTri {
    c_Vector3 m_v[3];
};

class c_BurnFx {                // c_COM_BURN_data
public:
    int m_refs;                 // +0x00
    unsigned int m_n;           // +0x04
    s_BurnPart *m_part;         // +0x08

    int Init(s_BurnTri *tri, s_BurnMat **mat, unsigned int n, float x); // 0x10024180
    void Render(c_POS *pos, c_COM_BURN_obj *o); // 0x10024d30
};

struct s_BurnState {
    float m_time;               // +0x00  > 0 burning, < 0 burnt out
    float m_rnd;                // +0x04  time to the next flame, or heat taken up
    float m_08;                 // +0x08
};

struct s_BurnPos {              // 0x18 bytes
    c_Vector3 m_pos;            // +0x00
    float m_life;               // +0x0c
    int _10;
    int m_type;                 // +0x14
};

struct s_COM_wp_blocker;

struct s_BurnBlock {            // 0x18 bytes
    s_sphere m_s;               // +0x00
    int m_n;                    // +0x10  burning points inside
    s_COM_wp_blocker *m_wp;     // +0x14
};

class c_COM_BURN_obj {
public:
    unsigned long m_flags;      // +0x00
    s_NOD *m_nod;               // +0x04
    c_BurnFx *m_fx;             // +0x08
    s_BurnState **m_state;      // +0x0c
    float m_timer;              // +0x10
    unsigned int m_nQ;          // +0x14
    void *m_q;                  // +0x18
    c_BurnSph *m_sph;           // +0x1c
    unsigned int m_nBlock;      // +0x20
    s_BurnBlock *m_block;       // +0x24

    void GetBurnPos(s_sphere *s, s_BurnPos *out, ulong *n, ulong max); // 0x10022230
    void Ignite(s_BurnPoint *p); // 0x10022740
    void PutOut(s_BurnPoint *p); // 0x100228e0
    void SetFromOther(c_COM_BURN_obj *o); // 0x10022a80
    void TryToIgnite(s_sphere *s, float *t, int flag); // 0x10022e50
    void M_100238b0(c_COM_BURN_obj *o, float t); // 0x100238b0
};

// inverse by LU decomposition
__forceinline c_Matrix Inverse(const c_Matrix &src)
{
    c_Matrix m = src;
    c_Matrix r;
    int idx[4];
    float col[4];
    float d;
    LOG_100a3180(&m, idx, &d);
    for (int i = 0; i < 4; i++) {
        memset(col, 0, sizeof(col));
        col[i] = 1.0f;
        LOG_100250a0(&m, idx, col);
        for (int j = 0; j < 4; j++)
            r.m[j * 4 + i] = col[j];
    }
    return r;
}

// point times matrix with the division by w
__forceinline c_Vector3 XForm(const c_Vector3 *v, const float *m)
{
    if (!m)
        return *v;
    c_Vector3 r;
    float w = 1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    r.x = (m[0] * v->x + m[4] * v->y + m[8] * v->z + m[12]) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13]) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14]) * w;
    return r;
}

inline float Sq(float a) { return a * a; }

s_COM_wp_blocker *COM_WP_Blocker_Create(ulong t, void *p); // 0x10133f30
void COM_WP_Blocker_Release(s_COM_wp_blocker *b); // 0x10134140

// FUNCTION: LOGS 0x10022740
void c_COM_BURN_obj::Ignite(s_BurnPoint *p)
{
    c_Vector3 v = p->m_pos;
    c_POS *pos = m_nod->m_pos;
    pos->GetMatrix();
    c_Vector3 w = XForm(&v, pos->m_mat.m);
    for (unsigned int i = 0; i < m_nBlock; i++) {
        s_BurnBlock *&q = m_block;
        s_BurnBlock *b = &q[i];
        if ((w - b->m_s.m_pos).LengthSq() < Sq(b->m_s.m_r)) {
            (m_block + i)->m_n++;
            if (!(m_block + i)->m_wp)
                (m_block + i)->m_wp = COM_WP_Blocker_Create(4, m_block + i);
        }
    }
}

// FUNCTION: LOGS 0x100228e0
void c_COM_BURN_obj::PutOut(s_BurnPoint *p)
{
    c_Vector3 v = p->m_pos;
    c_POS *pos = m_nod->m_pos;
    pos->GetMatrix();
    c_Vector3 w = XForm(&v, pos->m_mat.m);
    for (unsigned int i = 0; i < m_nBlock; i++) {
        s_BurnBlock *&q = m_block;
        s_BurnBlock *b = &q[i];
        if ((w - b->m_s.m_pos).LengthSq() < Sq(b->m_s.m_r)) {
            (m_block + i)->m_n--;
            if (!(m_block + i)->m_n) {
                COM_WP_Blocker_Release((m_block + i)->m_wp);
                (m_block + i)->m_wp = 0;
            }
        }
    }
}

// STUB: LOGS 0x10022230 fld order of the squared length, scheduling of the point copy
void c_COM_BURN_obj::GetBurnPos(s_sphere *s, s_BurnPos *out, ulong *n, ulong max)
{
    if (m_flags & 1) {
        c_Matrix inv = Inverse(*m_nod->m_pos->Update());
        c_Vector3 local;
        local = LOG_10005de0(&s->m_pos, inv.m);
        for (unsigned int i = 0; i < m_fx->m_n; i++) {
            s_BurnPart *part = &m_fx->m_part[i];
            float r = part->m_r + s->m_r;
            float r2 = r * r;
            for (unsigned int j = 0; j < part->m_n; j++) {
                if (m_state[i][j].m_time > 1.5f) {
                    s_BurnPoint *pt = &part->m_p[j];
                    if ((pt->m_pos - local).LengthSq() < r2) {
                        c_Vector3 p = pt->m_pos;
                        c_POS *pos = m_nod->m_pos;
                        pos->GetMatrix();
                        const c_Vector3 &w = LOG_10005de0(&p, pos->m_mat.m);
                        out[*n].m_pos = w;
                        out[*n].m_life = m_state[i][j].m_time;
                        out[*n].m_type = part->m_p[j].m_mat->m_type;
                        (*n)++;
                        if (*n == max)
                            return;
                    }
                }
            }
        }
    }
}

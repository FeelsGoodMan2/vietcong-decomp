// logs.dll: burning object, spreading of the fire and copy of the state from another object.
#define EULER LOG_10006b60
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    c_Vector3 operator+(c_Vector3 b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
    void Scale(float f) { x = x * f; y = y * f; z = z * f; }
    void operator*=(float f) { x *= f; y *= f; z *= f; }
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
    const c_Matrix &Mat() { GetMatrix(); return m_mat; }
    c_Matrix *MatP() { GetMatrix(); return &m_mat; }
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

    const c_Vector3 &World() { GetWorld(); return m_world; }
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

inline float Rnd1()
{
    return rand() * (2.0f / 32767.0f) - 1.0f;
}

#define ALLOC_STATE \
    { \
        m_state = (s_BurnState **)NEW(m_fx->m_n * sizeof(s_BurnState *)); \
        for (unsigned int i = 0; i < m_fx->m_n; i++) { \
            m_state[i] = (s_BurnState *)NEW(m_fx->m_part[i].m_n * sizeof(s_BurnState)); \
            memset(m_state[i], 0, m_fx->m_part[i].m_n * sizeof(s_BurnState)); \
        } \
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

#define NET_BURN(i, j) \
    { \
        c_PHS_do *ent = m_nod->m_ent; \
        if (ent->m_net && (ent->m_flags & 4)) \
            LOG_10025e60(*ent->m_net, i, j); \
    }

// STUB: LOGS 0x100238b0 fld order of the inlined transform, two stack slots
void c_COM_BURN_obj::M_100238b0(c_COM_BURN_obj *o, float t)
{
    if (!(m_flags & 2) || !(o->m_flags & 1))
        return;
    if (this == o) {
        for (unsigned int i = 0; i < m_fx->m_n; i++) {
            s_BurnPart *part = &m_fx->m_part[i];
            for (unsigned int j = 0; j < part->m_n; j++) {
                if (m_state[i][j].m_time == 0.0f) {
                    s_BurnState *st = &m_state[i][j];
                    c_Vector3 p = part->m_p[j].m_pos;
                    int hot = 0;
                    for (unsigned int a = 0; a < m_fx->m_n; a++) {
                        s_BurnPart *src = &m_fx->m_part[a];
                        for (unsigned int b = 0; b < src->m_n; b++) {
                            if (m_state[a][b].m_time > 0.0f) {
                                float r = (src->m_r + part->m_r) * 0.9f;
                                if ((p - src->m_p[b].m_pos).LengthSq() < r * r) {
                                    float heat = (Rnd1() * 0.1f + 0.5f) * t;
                                    if (p.z - part->m_r * 0.3f > src->m_p[b].m_pos.z)
                                        heat += heat;
                                    else if (p.z + part->m_r * 0.3f < src->m_p[b].m_pos.z)
                                        heat *= 0.3f;
                                    hot = 1;
                                    st->m_rnd += heat * 0.5f;
                                }
                            }
                        }
                    }
                    if (hot) {
                        s_BurnPoint *pt = &part->m_p[j];
                        if (st->m_rnd > pt->m_mat->m_heat) {
                            st->m_time = pt->m_mat->m_time;
                            st->m_rnd = 0;
                            Ignite(pt);
                            NET_BURN(i, j)
                        }
                    }
                }
            }
        }
    } else {
        if (!m_state)
            ALLOC_STATE
        c_POS *pa = m_nod->m_pos;
        pa->GetMatrix();
        c_POS *pb = o->m_nod->m_pos;
        pb->GetMatrix();
        const c_Matrix &mb = pb->m_mat;
        c_Matrix m;
        m = LOG_10005920(LOG_10025690(mb), pa->m_mat);
        float r2 = o->m_sph->m_r * o->m_sph->m_r;
        for (unsigned int i = 0; i < m_fx->m_n; i++) {
            s_BurnPart *part = &m_fx->m_part[i];
            for (unsigned int j = 0; j < part->m_n; j++) {
                if (m_state[i][j].m_time == 0.0f) {
                    s_BurnPoint *z = &part->m_p[j];
                    c_Vector3 p = XForm(&z->m_pos, m.m);
                    if ((p - o->m_sph->m_pos).LengthSq() < r2) {
                        s_BurnState *st = &m_state[i][j];
                        int hot = 0;
                        float best = 3.402823466e+38F;
                        for (unsigned int a = 0; a < o->m_fx->m_n; a++) {
                            s_BurnPart *src = &o->m_fx->m_part[a];
                            for (unsigned int b = 0; b < src->m_n; b++) {
                                if (o->m_state[a][b].m_time > 0.0f) {
                                    float r = src->m_r + part->m_r;
                                    if ((p - src->m_p[b].m_pos).LengthSq() < r * r) {
                                        float heat = (Rnd1() * 0.1f + 0.5f) * t;
                                        if (p.z > src->m_p[b].m_pos.z)
                                            heat *= 1.5f;
                                        hot = 1;
                                        st->m_rnd += heat;
                                    }
                                    if ((p - src->m_p[b].m_pos).LengthSq() < best)
                                        best = (p - src->m_p[b].m_pos).LengthSq();
                                }
                            }
                        }
                        if (hot) {
                            s_BurnPoint *pt = &part->m_p[j];
                            if (st->m_rnd > pt->m_mat->m_heat) {
                                st->m_time = pt->m_mat->m_time;
                                st->m_rnd = 0;
                                m_flags |= 1;
                                Ignite(pt);
                                NET_BURN(i, j)
                            }
                        }
                    }
                }
            }
        }
    }
}

// STUB: LOGS 0x10022a80 register reuse in the random number and Ignite blocks
void c_COM_BURN_obj::SetFromOther(c_COM_BURN_obj *o)
{
    if (!(o->m_flags & 2)) {
        m_flags &= ~2;
        return;
    }
    if (o->m_state) {
        ALLOC_STATE
        c_POS *a = m_nod->m_pos;
        a->GetMatrix();
        c_POS *b = o->m_nod->m_pos;
        b->GetMatrix();
        c_Matrix m;
        const c_Matrix &mb = b->m_mat;
        m = LOG_10005920(LOG_10025690(mb), a->m_mat);
        c_BurnFx *fx = o->m_fx;
        float k; // the original leaves it undefined too when the other object has no points
        for (unsigned int i = 0; i < m_fx->m_n; i++) {
            s_BurnPart *part = &m_fx->m_part[i];
            for (unsigned int j = 0; j < part->m_n; j++) {
                float best = 3.402823466e+38F;
                c_Vector3 *v = &part->m_p[j].m_pos;
                const float *mm = m.m;
                float w = 1.0f / (mm[3] * v->x + mm[7] * v->y + mm[11] * v->z + mm[15]);
                c_Vector3 p;
                p.x = (mm[0] * v->x + mm[4] * v->y + mm[8] * v->z + mm[12]) * w;
                p.y = (mm[1] * v->x + mm[5] * v->y + mm[9] * v->z + mm[13]) * w;
                p.z = (mm[2] * v->x + mm[6] * v->y + mm[10] * v->z + mm[14]) * w;
                for (unsigned int c = 0; c < fx->m_n; c++) {
                    for (unsigned int e = 0; e < fx->m_part[c].m_n; e++) {
                        float dx = fx->m_part[c].m_p[e].m_pos.x - p.x;
                        float dy = fx->m_part[c].m_p[e].m_pos.y - p.y;
                        float dz = fx->m_part[c].m_p[e].m_pos.z - p.z;
                        float d = dx * dx + dy * dy + dz * dz;
                        if (d < best) {
                            best = d;
                            k = o->m_state[c][e].m_time;
                            if (k > 0.0f)
                                k /= fx->m_part[c].m_p[e].m_mat->m_time;
                        }
                    }
                }
                if (k < 0.0f)
                    m_state[i][j].m_time = k;
                else if (k > 0.0f) {
                    m_state[i][j].m_time = part->m_p[j].m_mat->m_time * k;
                    m_state[i][j].m_rnd = (Rnd1() + 1.0f) * 0.2f;
                    m_flags |= 1;
                    Ignite(&part->m_p[j]);
                }
            }
        }
    }
}

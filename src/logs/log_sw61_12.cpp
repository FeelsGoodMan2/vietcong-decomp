// logs.dll: whether a sphere touches a burning point of an object.
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    float LengthSq() const { return y * y + z * z + x * x; }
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

void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x10006b60
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0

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
                    LOG_10006b60(&t, m_move->m_rot.x, m_move->m_rot.y, m_move->m_rot.z,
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

void LOG_100a3180(c_Matrix *m, int *idx, float *d); // 0x100a3180
void LOG_100250a0(c_Matrix *m, int *idx, float *b); // 0x100250a0

struct s_NOD {
    int _00;
    c_POS *m_pos;               // +0x04
};

struct s_BurnState {
    float m_time;               // +0x00
    float m_rnd;                // +0x04
    float m_08;                 // +0x08
};

struct s_BurnPoint {
    c_Vector3 m_pos;            // +0x00
    void *m_mat;                // +0x0c
};

struct s_BurnPart {             // 0x28 bytes
    int _00[3];
    float m_r;                  // +0x0c
    int _10[3];
    void *m_1c;                 // +0x1c
    unsigned int m_n;           // +0x20
    s_BurnPoint *m_p;           // +0x24
};

class c_BurnFx {
public:
    int m_refs;                 // +0x00
    unsigned int m_n;           // +0x04
    s_BurnPart *m_part;         // +0x08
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

class c_COM_BURN_obj {
public:
    unsigned long m_flags;      // +0x00
    s_NOD *m_nod;               // +0x04
    c_BurnFx *m_fx;             // +0x08
    s_BurnState **m_state;      // +0x0c

    int GetBurning(s_sphere *s);
};

// FUNCTION: LOGS 0x10021f60
int c_COM_BURN_obj::GetBurning(s_sphere *s)
{
    if (m_flags & 1) {
        c_Matrix inv = Inverse(*m_nod->m_pos->Update());
        c_Vector3 local = LOG_10005de0(&s->m_pos, inv.m);
        for (unsigned int i = 0; i < m_fx->m_n; i++) {
            s_BurnPart *part = &m_fx->m_part[i];
            float r = part->m_r + s->m_r;
            float r2 = r * r;
            for (unsigned int j = 0; j < part->m_n; j++) {
                if (m_state[i][j].m_time > 0.0f) {
                    c_Vector3 d = part->m_p[j].m_pos - local;
                    float l = d.x * d.x + d.z * d.z;
                    l += d.y * d.y;
                    if (l < r2)
                        return 1;
                }
            }
        }
    }
    return 0;
}

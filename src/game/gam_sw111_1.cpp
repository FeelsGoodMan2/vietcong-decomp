// World matrix of a position node.
#include <windows.h>
#include <math.h>
#include <string.h>

struct s_GAM_mat44 {
    s_GAM_mat44() {}
    s_GAM_mat44(const s_GAM_mat44 &o) { memcpy(m, o.m, sizeof(m)); }
    float m[4][4];
};
struct s_GAM_xform {
    float m_pos[3];
    float m_rot[3];
    float m_scale[3];
};
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);      // 0x10033250

// inline copy of ED_MatFromAngles (0x1003a520)
__forceinline void MatFromAngles(s_GAM_mat44 *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz)
{
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m->m[0][0] = cz * cy * sx;
    m->m[0][1] = -nz * cy * sx;
    m->m[0][2] = ny * sx;
    m->m[0][3] = 0;
    m->m[1][0] = (ny * nx * cz + nz * cx) * sy;
    m->m[1][1] = cz * cx * sy - nz * ny * nx * sy;
    m->m[1][2] = -nx * cy * sy;
    m->m[1][3] = 0;
    m->m[2][0] = nz * nx * sz - ny * cz * cx * sz;
    m->m[2][1] = (nz * ny * cx + nx * cz) * sz;
    m->m[2][2] = cy * cx * sz;
    m->m[2][3] = 0;
    m->m[3][0] = tx;
    m->m[3][1] = ty;
    m->m[3][2] = tz;
    m->m[3][3] = 1.0f;
}
#define MATFROM(m, x) MatFromAngles(m, x->m_rot[0], x->m_rot[1], x->m_rot[2], x->m_scale[0], x->m_scale[1], x->m_scale[2], \
                                    x->m_pos[0], x->m_pos[1], x->m_pos[2])

class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();
    int IsHidden();                                 // 0x100332c0
    int Changed() { return (m_64 & 4) ? 1 : m_0 ? m_0->IsHidden() : 0; }
    c_GAM_wnode *m_0;                               // parent
    unsigned int m_4;
    unsigned int **m_8;                             // flags of the children
    s_GAM_mat44 m_c;
    int _4c[4];
    s_GAM_xform *m_5c;
    int m_60;
    unsigned int m_64;                              // 2: fixed matrix, 4: m_c is out of date
    s_GAM_mat44 *m_68;
};

static __forceinline float Cos(float a) { return (float)cos(a); }
static __forceinline float Sin(float a) { return (float)sin(a); }

static __forceinline void SetPos(s_GAM_mat44 *m, float x, float y, float z)
{
    m->m[3][0] = x;
    m->m[3][1] = y;
    m->m[3][2] = z;
}

static __forceinline void SetMat(s_GAM_mat44 *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz)
{
    float cx = Cos(rx);
    float cy = Cos(ry);
    float cz = Cos(rz);
    float nx = Sin(rx);
    float ny = Sin(ry);
    float nz = Sin(rz);
    m->m[0][0] = cz * cy * sx;
    m->m[0][1] = -nz * cy * sx;
    m->m[0][2] = ny * sx;
    m->m[0][3] = 0;
    m->m[1][0] = ny * nx * cz * sy + nz * cx * sy;
    m->m[1][1] = cz * cx * sy - nz * ny * nx * sy;
    m->m[1][2] = -nx * cy * sy;
    m->m[1][3] = 0;
    m->m[2][0] = nz * nx * sz - ny * cz * cx * sz;
    m->m[2][1] = nz * ny * cx * sz + nx * cz * sz;
    m->m[2][2] = cy * cx * sz;
    m->m[2][3] = 0;
    SetPos(m, tx, ty, tz);
    m->m[3][3] = 1.0f;
}

static __forceinline void XformToMat(s_GAM_mat44 *m, const s_GAM_xform *x)
{
    SetMat(m, x->m_rot[0], x->m_rot[1], x->m_rot[2], x->m_scale[0], x->m_scale[1], x->m_scale[2],
           x->m_pos[0], x->m_pos[1], x->m_pos[2]);
}

// FUNCTION: GAME 0x10032ee0
s_GAM_mat44 c_GAM_wnode::GetWorld()
{
    if (!(m_64 & 2) && Changed()) {
        for (unsigned int i = 0; i < m_4; i++)
            *m_8[i] |= 4;
        m_64 &= ~4;
        s_GAM_mat44 l;
        if (m_0) {
            if (m_5c) {
                XformToMat(&l, m_5c);
                m_c = GAM_MatMul(m_0->GetWorld(), l);
            } else {
                m_c = GAM_MatMul(m_0->GetWorld(), *m_68);
            }
        } else {
            s_GAM_xform *x = m_5c;
            if (x)
                XformToMat(&m_c, x);
            else
                m_c = *m_68;
        }
    }
    return m_c;
}

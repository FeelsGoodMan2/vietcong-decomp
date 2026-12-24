// Swarm worker 81: mounted weapon aiming.
#include <math.h>
#include <string.h>

struct c_Vector3 {
    float x, y, z;
};
struct s_GAM_mat44 {
    float m[4][4];
};
struct s_GAM_xform {
    float m_pos[3];
    float m_rot[3];
    float m_scale[3];
};
class c_GAM_tree {
public:
    int IsHidden();                                 // 0x100332c0
};
struct s_ED_mat;
void ED_MatFromAngles(s_ED_mat *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx,
                      float ty, float tz);          // 0x1003a520
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);      // 0x10033250
c_Vector3 GUI_Project(const c_Vector3 &v, const float *m); // 0x10025340
c_Vector3 GAM_Dehomogenize(const s_GAM_mat44 *m);   // 0x100499d0
void GAM_LU_Solve(float *a, int *indx, float *b);   // 0x101d0000
void GAM_101d00d0(float *a, int *indx, float *d);   // 0x101d00d0, LU decomposition
class c_GAM_mat44 {
public:
    void SetRotZ(float a);                          // 0x100b31e0
};
struct s_GAM_mat16 {
    void RotX(float a);                             // 0x101cffc0
};
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) void COM_message(char *fmt, ...);

class c_GAM_wnode {
public:
    void GetWorld(s_GAM_mat44 *m);                  // 0x10032ee0
    s_GAM_mat44 World();                            // 0x10032ee0
    s_GAM_mat44 *WorldRef()
    {
        s_GAM_mat44 t;
        GetWorld(&t);
        return &m_c;
    }
    void Update()
    {
        if (!(m_64 & 2) && ((m_64 & 4) || (m_parent && ((c_GAM_tree *)m_parent)->IsHidden()))) {
            for (unsigned int i = 0; i < m_4; i++)
                *m_8[i] |= 4;
            m_64 &= ~4;
            if (m_parent) {
                if (m_xf) {
                    s_GAM_mat44 local;
                    ED_MatFromAngles((s_ED_mat *)&local, m_xf->m_rot[0], m_xf->m_rot[1], m_xf->m_rot[2],
                                     m_xf->m_scale[0], m_xf->m_scale[1], m_xf->m_scale[2], m_xf->m_pos[0],
                                     m_xf->m_pos[1], m_xf->m_pos[2]);
                    m_c = GAM_MatMul(m_parent->World(), local);
                } else {
                    m_c = GAM_MatMul(m_parent->World(), *m_68);
                }
            } else {
                if (m_xf)
                    ED_MatFromAngles((s_ED_mat *)&m_c, m_xf->m_rot[0], m_xf->m_rot[1], m_xf->m_rot[2],
                                     m_xf->m_scale[0], m_xf->m_scale[1], m_xf->m_scale[2], m_xf->m_pos[0],
                                     m_xf->m_pos[1], m_xf->m_pos[2]);
                else
                    m_c = *m_68;
            }
        }
    }
    void SetRotX(float v) { m_xf->m_rot[0] = v; m_64 |= 4; }
    void SetRotZ(float v) { m_xf->m_rot[2] = v; m_64 |= 4; }

    c_GAM_wnode *m_parent;          // +0x00
    unsigned int m_4;               // children
    unsigned int **m_8;
    s_GAM_mat44 m_c;                // +0x0c
    int _4c[4];
    s_GAM_xform *m_xf;              // +0x5c
    int _60;
    unsigned int m_64;              // +0x64
    s_GAM_mat44 *m_68;
};
struct s_NOD {
    int _00;
    c_GAM_wnode *m_4;
};

// Back substitution of the LU decomposed matrix.
inline s_GAM_mat44 GAM_MatInverse81(s_GAM_mat44 *src)
{
    s_GAM_mat44 out;
    s_GAM_mat44 a = *src;
    int indx[4];
    float d;
    GAM_101d00d0(&a.m[0][0], indx, &d);
    for (int j = 0; j < 4; j++) {
        float col[4];
        col[0] = 0.0f;
        col[1] = 0.0f;
        col[2] = 0.0f;
        col[3] = 0.0f;
        col[j] = 1.0f;
        GAM_LU_Solve(&a.m[0][0], indx, col);
        for (int i = 0; i < 4; i++)
            out.m[i][j] = col[i];
    }
    return out;
}
inline c_Vector3 GAM_MatMul81(const c_Vector3 &v, const s_GAM_mat44 *m)
{
    c_Vector3 r;
    float w = 1.0f / (v.x * m->m[0][3] + v.z * m->m[2][3] + v.y * m->m[1][3] + m->m[3][3]);
    r.x = (v.z * m->m[2][0] + v.y * m->m[1][0] + v.x * m->m[0][0] + m->m[3][0]) * w;
    r.y = (v.z * m->m[2][1] + v.y * m->m[1][1] + v.x * m->m[0][1] + m->m[3][1]) * w;
    r.z = (v.z * m->m[2][2] + v.y * m->m[1][2] + v.x * m->m[0][2] + m->m[3][2]) * w;
    return r;
}
inline float GAM_WrapPi81(float a)
{
    a = COM_hlp_SetZero2Pi(a);
    if (a > 3.14159274f)
        a -= 6.28318548f;
    return a;
}

class c_GAM_mwp {
public:
    int SetAtTarget(c_Vector3 *target, float step, c_Vector3 *ang);
    int _00[0x12];
    s_NOD *m_48;
    s_NOD *m_4c;
    s_NOD *m_50;
    int _54[3];
    s_NOD *m_60;
    int _64[3];
    float m_70, m_74, m_78, m_7c;
    int _80[7];
    float m_9c;
    float m_a0;
    int _a4[2];
    int m_ac;
};

// STUB: GAME 0x101cf810 matrix slots not shared as in the original (frame 0x1d4 vs 0x144), logic complete
int c_GAM_mwp::SetAtTarget(c_Vector3 *target, float step, c_Vector3 *ang)
{
    float yaw;
    float pitch;
    if (target) {
        m_ac = 0;
        c_GAM_wnode *base = m_48->m_4;
        base->Update();
        s_GAM_mat44 inv = GAM_MatInverse81(&base->m_c);
        c_Vector3 t = GAM_MatMul81(*target, &inv);
        c_Vector3 p = GAM_Dehomogenize(m_60->m_4->WorldRef());
        s_GAM_mat44 rot = GAM_MatInverse81(m_50->m_4->WorldRef());
        p = GAM_MatMul81(p, &rot);
        ((c_GAM_mat44 *)&rot)->SetRotZ((float)atan2(t.x, t.y));
        p = GUI_Project(p, &rot.m[0][0]);
        ((s_GAM_mat16 *)&rot)->RotX(-(float)atan2(t.z, sqrt(t.y * t.y + t.x * t.x)));
        p = GUI_Project(p, &rot.m[0][0]);
        c_Vector3 d;
        d.x = t.x - p.x;
        d.y = t.y - p.y;
        d.z = t.z - p.z;
        float e = -(float)atan2(d.z, sqrt(d.x * d.x + d.y * d.y));
        yaw = GAM_WrapPi81((float)atan2(d.x, d.y));
        pitch = GAM_WrapPi81(e);
    } else if (ang) {
        yaw = GAM_WrapPi81(ang->z);
        pitch = GAM_WrapPi81(ang->x);
    } else
        COM_message("c_GAM_mwp::SetAtTarget() failed");

    if (yaw < m_70 || yaw > m_74 || pitch < m_78 || pitch > m_7c)
        return 0;
    float dy = yaw - m_a0;
    float ystep = step + step;
    if ((float)fabs(dy) < ystep)
        m_a0 = yaw;
    else if (dy > 0.0f)
        m_a0 = ystep + m_a0;
    else
        m_a0 = m_a0 - ystep;
    float dp = pitch - m_9c;
    if ((float)fabs(dp) < step)
        m_9c = pitch;
    else if (dp > 0.0f)
        m_9c = step + m_9c;
    else
        m_9c = m_9c - step;
    m_4c->m_4->SetRotX(m_9c);
    m_50->m_4->SetRotZ(m_a0);
    if ((float)fabs(m_9c - pitch) > 0.0698131695f)
        return 1;
    if ((float)fabs(m_a0 - yaw) > 0.0698131695f)
        return 1;
    return 2;
}

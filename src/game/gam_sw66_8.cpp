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

void ED_MatFromAngles(struct s_ED_mat *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx,
                      float ty, float tz);          // 0x1003a520
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);      // 0x10033250
struct s_GUI_vec { float x, y, z; };
s_GUI_vec GUI_Project(const s_GUI_vec &v, const float *m);  // 0x10025340

class c_GAM_wnode {
public:
    void GetWorld(s_GAM_mat44 *m);                  // 0x10032ee0

    void Update()
    {
        if (!(m_64 & 2) && ((m_64 & 4) || (m_parent && ((c_GAM_tree *)m_parent)->IsHidden()))) {
            for (unsigned int i = 0; i < m_4; i++)
                *m_8[i] |= 4;
            m_64 &= ~4;
            s_GAM_mat44 w;
            if (m_parent) {
                if (m_xf) {
                    s_GAM_mat44 local;
                    ED_MatFromAngles((s_ED_mat *)&local, m_xf->m_rot[0], m_xf->m_rot[1], m_xf->m_rot[2],
                                     m_xf->m_scale[0], m_xf->m_scale[1], m_xf->m_scale[2], m_xf->m_pos[0],
                                     m_xf->m_pos[1], m_xf->m_pos[2]);
                    m_parent->GetWorld(&w);
                    m_c = GAM_MatMul(w, local);
                } else {
                    m_parent->GetWorld(&w);
                    m_c = GAM_MatMul(w, *m_68);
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

struct s_GAM_face66 {
    s_GUI_vec m_v[3];
    int _24[10];
};
struct s_GAM_faces66 {
    unsigned int m_count;
    s_GAM_face66 *m_f;
};
struct s_GAM_sphere66 {
    int _00[2];
    float m_c, m_r;
};

struct s_ED_nod {
    int _00;
    c_GAM_wnode *m_4;
    int _08[16];
    s_GAM_faces66 *m_48;
    int _4c[7];
    unsigned int m_68;
    s_ED_nod **m_6c;
    int _70[3];
    int m_7c;
    int _80[5];
    s_GAM_sphere66 *m_94;
};

struct s_ED_box {
    int _00[4];
    float m_min, m_max;
};

inline float GAM_ProjZ66(const s_GUI_vec &v, const float *m)
{
    float w = 1.0f / (v.x * m[3] + v.y * m[7] + v.z * m[11] + m[15]);
    return (v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]) * w;
}

#define MIN3(a, b, c) ((a) < (b) ? ((a) < (c) ? (a) : (c)) : ((b) < (c) ? (b) : (c)))
#define MAX3(a, b, c) ((a) > (b) ? ((a) > (c) ? (a) : (c)) : ((b) > (c) ? (b) : (c)))

// STUB: GAME 0x1008d120 frame slots of the matrices not shared, logic complete
s_ED_box *ED_NodBox(s_ED_nod *n, s_ED_box *b)
{
    for (unsigned int i = 0; i < n->m_68; i++)
        ED_NodBox(n->m_6c[i], b);
    if (n->m_7c == 1 && n->m_48 && n->m_48->m_count > 0) {
        c_GAM_wnode *t = n->m_4;
        t->Update();
        s_GAM_mat44 mat = t->m_c;
        unsigned int count = n->m_48->m_count;
        s_GAM_face66 *f = n->m_48->m_f;
        float lo;
        float hi;
        if (n->m_94) {
            lo = n->m_94->m_c - n->m_94->m_r;
            hi = n->m_94->m_c + n->m_94->m_r;
        } else {
            float z0 = GAM_ProjZ66(f[0].m_v[0], &mat.m[0][0]);
            float z1 = GAM_ProjZ66(f[0].m_v[1], &mat.m[0][0]);
            float z2 = GAM_ProjZ66(f[0].m_v[2], &mat.m[0][0]);
            lo = MIN3(z0, z1, z2);
            hi = MAX3(z0, z1, z2);
            for (unsigned int k = 1; k < count; k++) {
                s_GUI_vec a0 = GUI_Project(f[k].m_v[0], &mat.m[0][0]);
                s_GUI_vec a1 = GUI_Project(f[k].m_v[1], &mat.m[0][0]);
                s_GUI_vec a2 = GUI_Project(f[k].m_v[2], &mat.m[0][0]);
                float v = MIN3(a0.z, a1.z, a2.z);
                if (v < lo)
                    lo = v;
                v = MAX3(a0.z, a1.z, a2.z);
                if (v > hi)
                    hi = v;
            }
        }
        if (b->m_min > lo)
            b->m_min = lo;
        if (b->m_max < hi)
            b->m_max = hi;
    }
    return b;
}

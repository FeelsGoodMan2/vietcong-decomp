// Editor: the eight corners of a node's bounding box in world space.

class c_Vector3 {
public:
    float x, y, z;
};
struct s_ED_mat { float m[16]; };
struct s_GAM_matrix { float m[16]; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    int _00[3];
    s_ED_mat m_c;                   // +0x0c
};
struct s_ED_ref { int _00; c_GAM_wnode *m_4; };
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0
// called through the hidden-result form so that the result is read back from its own slot
typedef void (*t_ED_XfOut)(c_Vector3 *r, c_Vector3 *p, s_ED_mat *m);

inline c_Vector3 ED_XfI(const c_Vector3 &v, const s_ED_mat *m)
{
    c_Vector3 r;
    if (!m) {
        r = v;
        return r;
    }
    float w = 1.0f / (v.y * m->m[7] + v.z * m->m[11] + v.x * m->m[3] + m->m[15]);
    r.x = (v.y * m->m[4] + v.z * m->m[8] + v.x * m->m[0] + m->m[12]) * w;
    r.y = (v.y * m->m[5] + v.z * m->m[9] + v.x * m->m[1] + m->m[13]) * w;
    r.z = (v.y * m->m[6] + v.z * m->m[10] + v.x * m->m[2] + m->m[14]) * w;
    return r;
}

#define XF(i) \
    { \
        c_Vector3 p = out[i]; \
        c_GAM_wnode *nd = ref->m_4; \
        s_GAM_matrix m; \
        nd->GetWorld(&m); \
        c_Vector3 r; \
        ((t_ED_XfOut)ED_TransformPoint)(&r, &p, &nd->m_c); \
        out[i] = r; \
    }
#define XFI(i) \
    { \
        c_Vector3 p = out[i]; \
        c_GAM_wnode *nd = ref->m_4; \
        s_GAM_matrix m; \
        nd->GetWorld(&m); \
        out[i] = ED_XfI(p, &nd->m_c); \
    }

// FUNCTION: GAME 0x1009c780
void GAM_1009c780(float *b, s_ED_ref *ref, c_Vector3 *out)
{
    out[0].x = b[0];
    out[0].y = b[2];
    out[0].z = b[4];
    out[1].x = b[1];
    out[1].y = b[2];
    out[1].z = b[4];
    out[2].x = b[1];
    out[2].y = b[3];
    out[2].z = b[4];
    out[3].x = b[0];
    out[3].y = b[3];
    out[3].z = b[4];
    out[4].x = b[0];
    out[4].y = b[2];
    out[4].z = b[5];
    out[5].x = b[1];
    out[5].y = b[2];
    out[5].z = b[5];
    out[6].x = b[1];
    out[6].y = b[3];
    out[6].z = b[5];
    out[7].x = b[0];
    out[7].y = b[3];
    out[7].z = b[5];
    XF(0)
    XF(1)
    XF(2)
    XF(3)
    XF(4)
    XFI(5)
    XF(6)
    XFI(7)
}

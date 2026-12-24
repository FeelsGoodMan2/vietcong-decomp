// Worker 71: ray against the faces of a node tree.
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_GAM_mtx71 { float m[4][4]; };
__declspec(dllimport) float COM_COL_RayFace(c_Vector3 *a, c_Vector3 *b, c_Vector3 *tri, c_Vector3 *n, c_Vector3 *out);

class c_GAM_pos71 {
public:
    s_GAM_mtx71 *GetWorld(s_GAM_mtx71 *m);          // 0x10032ee0
};
struct s_GAM_face71 {
    c_Vector3 m_v[3];
    int _24[10];
};
struct s_GAM_mesh71 {
    unsigned int m_num;
    s_GAM_face71 *m_faces;
};
struct s_GAM_nod71 {
    s_GAM_nod71 *m_0;               // parent
    c_GAM_pos71 *m_4;
    int _08[16];
    s_GAM_mesh71 *m_48;
    int _4c[3];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;              // children
    s_GAM_nod71 **m_6c;
};

struct s_GAM_stMtx71 { s_GAM_mtx71 m; ~s_GAM_stMtx71() {} };
struct s_GAM_stTri71 { c_Vector3 v[3]; ~s_GAM_stTri71() {} };
struct s_GAM_stVec71 { c_Vector3 v; ~s_GAM_stVec71() {} };

inline c_Vector3 GAM_MatMul71b(const c_Vector3 &v, s_GAM_mtx71 *m)
{
    c_Vector3 r;
    float w = 1.0f / (v.x * m->m[0][3] + v.y * m->m[1][3] + v.z * m->m[2][3] + m->m[3][3]);
    r.x = (v.x * m->m[0][0] + v.y * m->m[1][0] + v.z * m->m[2][0] + m->m[3][0]) * w;
    r.y = (v.x * m->m[0][1] + v.y * m->m[1][1] + v.z * m->m[2][1] + m->m[3][1]) * w;
    r.z = (v.x * m->m[0][2] + v.y * m->m[1][2] + v.z * m->m[2][2] + m->m[3][2]) * w;
    return r;
}
inline c_Vector3 GAM_Sub71(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 GAM_Cross71(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

// STUB: GAME 0x10038b30 register allocation and fld order of the inlined point transform
int GAM_10038b30(c_Vector3 *from, s_GAM_nod71 **list, unsigned int num, s_GAM_nod71 **skip, c_Vector3 *to, float *best)
{
    static s_GAM_stMtx71 mat;
    static s_GAM_stTri71 tri;
    static s_GAM_stVec71 nrm;
    static s_GAM_stVec71 unused;

    s_GAM_nod71 *node = *list;
    int res = 0;
    if (!node)
        return 0;
    if (node->m_58 & 0x200)
        return 0;

    int k;
    for (k = 0; skip[k]; k++) {
        s_GAM_nod71 *p;
        for (p = node; p; p = p->m_0)
            if (p == skip[k])
                break;
        if (p)
            break;
    }
    if (!skip[k] && node->m_48) {
        s_GAM_mtx71 tmp;
        mat.m = *node->m_4->GetWorld(&tmp);
        for (unsigned int i = 0; i < (*list)->m_48->m_num; i++) {
            c_Vector3 a = GAM_MatMul71b((*list)->m_48->m_faces[i].m_v[0], &mat.m);
            tri.v[0] = a;
            c_Vector3 b = GAM_MatMul71b((*list)->m_48->m_faces[i].m_v[1], &mat.m);
            tri.v[1] = b;
            c_Vector3 c = GAM_MatMul71b((*list)->m_48->m_faces[i].m_v[2], &mat.m);
            tri.v[2] = c;
            c_Vector3 e1 = GAM_Sub71(b, a);
            c_Vector3 e2 = GAM_Sub71(c, a);
            nrm.v = GAM_Cross71(e2, e1);
            float len = (float)sqrt(nrm.v.z * nrm.v.z + nrm.v.y * nrm.v.y + nrm.v.x * nrm.v.x);
            if (len > 0.0f) {
                float inv = 1.0f / len;
                nrm.v.x *= inv;
                nrm.v.y *= inv;
                nrm.v.z *= inv;
            }
            float t = COM_COL_RayFace(from, to, tri.v, &nrm.v, 0);
            if (t < *best) {
                *best = t;
                res = 1;
            }
        }
    }
    for (unsigned int i = 0; i < (*list)->m_68; i++)
        if (GAM_10038b30(from, &(*list)->m_6c[i], 1, skip, to, best) == 1)
            res = 1;
    if (num > 1)
        if (GAM_10038b30(from, list + 1, num - 1, skip, to, best) == 1)
            res = 1;
    return res;
}

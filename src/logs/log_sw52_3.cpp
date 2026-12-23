// logs.dll: physics engine, constructors of c_PHS_obj.
#include <math.h>
#include <stdlib.h>
#include "log_phs.h"

void LOG_100a7210(float *a, float *b, float *c, s_LogBox *r); // 0x100a7210
int LOG_1013dfc0(s_Grid *g, int n, float *sizes, float *limits); // 0x1013dfc0
int LOG_1013e0d0(s_Grid *g, s_LogBox *b, void *v); // 0x1013e0d0

extern float g_1017cae4[4]; // cell sizes of the face grids
extern float g_1017caf4[4]; // largest box for each cell size

// bounding box grid, same as in log_sw23_1.cpp
struct s_Grid { int m_n; float *m_limits; void *m_levels; };

inline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline float Len(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }

inline void Normalize(c_Vector3 *v)
{
    float l = Len(v->x, v->y, v->z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

inline bool Equal(const c_Vector3 &a, c_Vector3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

inline float PHS_Radius(float mass, float dens)
{
    return (float)pow(mass * 3.0f / (dens * 12.566371f), 1.0 / 3.0);
}

// rotation (euler angles), scale and position as a matrix, inline copy of LOG_10006b60
__forceinline void PHS_Euler(float *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
{
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m[0] = cz * cy * sx;
    m[1] = -nz * cy * sx;
    m[2] = ny * sx;
    m[3] = 0;
    m[4] = (ny * nx * cz + nz * cx) * sy;
    float t = nz * ny;
    m[5] = cz * cx * sy - nx * sy * t;
    m[6] = -nx * cy * sy;
    m[7] = 0;
    m[8] = nz * nx * sz - ny * cz * cx * sz;
    m[9] = (cx * t + nx * cz) * sz;
    m[10] = cy * cx * sz;
    m[11] = 0;
    m[12] = px;
    m[13] = py;
    m[14] = pz;
    m[15] = 1.0f;
}


#define TRS_ARGS(n) n->m_trs->m_rot.x, n->m_trs->m_rot.y, n->m_trs->m_rot.z, n->m_trs->m_scale.x, n->m_trs->m_scale.y, n->m_trs->m_scale.z, \
                    n->m_trs->m_pos.x, n->m_trs->m_pos.y, n->m_trs->m_pos.z

// c_LogNode::Update; the matrix is built inline only for a node with a parent (A) or always (B)
#define PHS_UPDATE(name, ROOT) \
__forceinline void name(c_LogNode *n) \
{ \
    if (n->IsOld()) { \
        for (unsigned int i = 0; i < n->m_num; i++) \
            *n->m_childFlags[i] |= 4; \
        n->m_flags &= ~4; \
        if (n->m_parent) { \
            c_Matrix t; \
            if (n->m_trs) { \
                PHS_Euler(t.m, TRS_ARGS(n)); \
                n->m_mat = LOG_10005920(n->m_parent->M_100087b0(), t); \
            } else { \
                n->m_mat = LOG_10005920(n->m_parent->M_100087b0(), *n->m_local); \
            } \
        } else { \
            if (n->m_trs) \
                ROOT; \
            else \
                n->m_mat = *n->m_local; \
        } \
    } \
}

PHS_UPDATE(UpdateA, LOG_10006b60(&n->m_mat, TRS_ARGS(n)))
PHS_UPDATE(UpdateB, PHS_Euler(n->m_mat.m, TRS_ARGS(n)))

__forceinline c_Matrix GetMatA(c_LogNode *n) { UpdateA(n); return n->m_mat; }
__forceinline c_Matrix GetMatB(c_LogNode *n) { UpdateB(n); return n->m_mat; }

inline c_Vector3 MulCoordZ(const c_Vector3 &v, const c_Matrix &m)
{
    c_Vector3 r;
    float w = 1.0f / (m.m[11] * v.z + m.m[7] * v.y + m.m[3] * v.x + m.m[15]);
    r.x = (m.m[8] * v.z + m.m[4] * v.y + m.m[0] * v.x + m.m[12]) * w;
    r.y = (m.m[9] * v.z + m.m[5] * v.y + m.m[1] * v.x + m.m[13]) * w;
    r.z = (m.m[10] * v.z + m.m[6] * v.y + m.m[2] * v.x + m.m[14]) * w;
    return r;
}

#define Coord1 PHS_MulCoordP
#define Coord2 PHS_MulCoordP
#define Coord3 PHS_MulCoord
#define Coord4 PHS_MulCoordP

// default values of all fields that do not depend on the arguments
#define PHS_OBJ_INIT \
    m_do = 0; \
    m_4 = 0; \
    m_5 = 0; \
    m_6 = 1; \
    m_nVert = 0; \
    m_nEdge = 0; \
    m_nFace = 0; \
    m_vert = 0; \
    m_vertW = 0; \
    m_edge = 0; \
    m_tri = 0; \
    m_nExtFace = 0; \
    m_extFace = 0; \
    m_face = 0; \
    m_center.x = 0; \
    m_center.y = 0; \
    m_center.z = 0; \
    m_centerAll.x = 0; \
    m_centerAll.y = 0; \
    m_centerAll.z = 0; \
    m_radius = 1.0f; \
    m_radiusAll = 1.0f; \
    m_min.x = m_min.y = m_min.z = 0; \
    m_max.x = m_max.y = m_max.z = 0; \
    m_mass = 1.0f; \
    m_massAll = 1.0f; \
    m_8c = 1.0f; \
    m_90.x = 0; \
    m_90.y = 0; \
    m_90.z = 0; \
    m_nForce = 0; \
    m_1e0 = 1.0f; \
    m_centerW.x = 0; \
    m_centerW.y = 0; \
    m_centerW.z = 0; \
    m_1f0 = 0.1f; \
    m_234 = 0; \
    m_nWheel = 0; \
    m_23c = 0; \
    m_240 = 0; \
    m_244 = 0; \
    m_248 = 0; \
    m_24c = 0; \
    m_250 = 0; \
    m_254 = 0; \
    m_258 = 0; \
    m_25c = 0; \
    m_260 = 0; \
    m_264 = 0; \
    m_268 = 0; \
    m_26c = 0; \
    m_270 = 0; \
    m_274 = 0; \
    m_280 = 0; \
    m_284 = 0; \
    m_288 = 0; \
    m_294 = 0; \
    m_278 = 0; \
    m_27c = 0; \
    m_2a0 = true; \
    m_2a4 = 0; \
    m_wheelId = 0; \
    m_2ac.x = m_2ac.y = m_2ac.z = 0; \
    m_28c = 0; \
    m_290 = 0; \
    m_29c = 0; \
    m_298 = 0; \
    m_2b8 = 2.5f; \
    m_2bc = 1.0f; \
    m_2c0 = 19.444445f; \
    m_334 = 0; \
    m_2d4 = 0; \
    m_2f4 = 0; \
    m_314 = 0; \
    m_354 = 0; \
    m_364 = 0; \
    m_flags = 0; \
    m_mat = 0; \
    m_faceMat = 0; \
    m_nTri3 = 0; \
    m_tri3 = 0; \
    m_tri3Mat = 0; \
    m_nSph = 0; \
    m_sphs = 0; \
    m_ref = 0; \
    m_38c = 0; \
    m_390 = 0; \
    m_dens = 2000.0f; \
    m_398 = (float)pow((float)(m_mass * 3.0f) / (m_dens * 12.566371f), 1.0 / 3.0); \
    m_39c = 0; \
    m_3a0 = m_radiusAll * 2.0f; \
    m_3a8.x = m_3a8.y = m_3a8.z = 0; \
    m_3a4 = 0.00025f; \
    m_3b4 = 0; \
    m_rot[0] = 1.0f; \
    m_rot[1] = 0; \
    m_rot[2] = 0; \
    m_rot[3] = 0; \
    m_rot[4] = 1.0f; \
    m_rot[5] = 0; \
    m_rot[6] = 0; \
    m_rot[7] = 0; \
    m_rot[8] = 1.0f; \
    m_3b8.x = 0; \
    m_3b8.y = 0; \
    m_3b8.z = 1.0f; \
    m_3e8.x = 0; \
    m_3e8.y = 0; \
    m_3e8.z = 0; \
    m_3f4.x = 0; \
    m_3f4.y = 0; \
    m_3f4.z = 0; \
    m_400 = 0; \
    m_404 = 0; \
    m_next = 0; \
    m_prev = 0; \
    m_allNext = 0; \
    m_allPrev = 0; \
    m_cell = 0; \
    m_nChild = 0; \
    m_parent = 0; \
    m_child = 0;

// world space faces with normal, material and owner
#define PHS_MAKE_FACES \
    m_face = new s_PHS_face[m_nFace]; \
    c_Matrix m = GetMatB(m_do->m_nod); \
    for (i = 0; i < m_nVert; i++) \
        m_vertW[i] = Coord3(m_vert[i], m); \
    for (i = 0; i < m_nFace; i++) { \
        m_face[i].m_v[0] = m_vertW[m_tri[i].m_v[0]]; \
        m_face[i].m_v[1] = m_vertW[m_tri[i].m_v[1]]; \
        m_face[i].m_v[2] = m_vertW[m_tri[i].m_v[2]]; \
        m_face[i].m_34 = -1; \
        m_face[i].m_n = Cross(Sub(m_face[i].m_v[2], m_face[i].m_v[0]), Sub(m_face[i].m_v[1], m_face[i].m_v[0])); \
        Normalize(&m_face[i].m_n); \
        m_face[i].m_obj = this; \
        if (m_faceMat) \
            m_face[i].m_mat = m_faceMat[i]; \
        else \
            m_face[i].m_mat = m_mat; \
    }

// copy of from: shares its mesh arrays, has own world space data
// STUB: LOGS 0x100a8f30 esi and edi swapped in the whole function, fld order in the point * matrix sums
c_PHS_obj::c_PHS_obj(c_PHS_do *d, c_PHS_obj *from, int flags, int a)
{
    int i;
    PHS_OBJ_INIT
    m_428 = a;
    m_do = d;
    if (m_do) {
        m_6 = from->m_6;
        m_nVert = from->m_nVert;
        m_nEdge = from->m_nEdge;
        m_nFace = from->m_nFace;
        m_vert = from->m_vert;
        if (m_nFace > 0)
            m_vertW = new c_Vector3[m_nVert];
        else
            m_sph = from->m_sph;
        m_edge = from->m_edge;
        m_tri = from->m_tri;
        m_center = from->m_center;
        m_centerAll = from->m_center;
        m_min = from->m_min;
        m_max = from->m_max;
        if (m_nFace > 0) {
            m_radius = 0;
            c_Matrix m = GetMatA(m_do->m_nod);
            c_Vector3 c = Coord1(m_center, m);
            for (i = 0; i < m_nVert; i++) {
                c_Vector3 d = Sub(Coord2(m_vert[i], m), c);
                float l = Len(d.x, d.y, d.z);
                if (l > m_radius)
                    m_radius = l;
            }
        } else {
            m_radius = m_sph.m_r;
        }
        m_radiusAll = m_radius;
        m_mass = from->m_mass;
        m_massAll = from->m_mass;
        m_8c = from->m_8c;
        m_90 = from->m_90;
        m_nForce = from->m_nForce; // the force points themselves are not copied
        m_1e0 = from->m_1e0;
        m_centerW = from->m_centerW;
        m_1f0 = from->m_1f0;
        m_flags = flags;
        m_mat = from->m_mat;
        m_faceMat = from->m_faceMat;
        m_nTri3 = from->m_nTri3;
        m_tri3 = from->m_tri3;
        m_tri3Mat = from->m_tri3Mat;
        m_nSph = from->m_nSph;
        m_sphs = from->m_sphs;
        m_ref = from->m_ref;
        (*m_ref)++;
        if (from->m_nWheel > 0) {
            m_nWheel = from->m_nWheel;
            m_23c = new c_Vector3[m_nWheel];
            m_240 = new c_Vector3[m_nWheel];
            m_244 = new c_Vector3[m_nWheel];
            m_254 = new float[m_nWheel];
            m_258 = new float[m_nWheel];
            m_25c = new float[m_nWheel];
            m_264 = new float[m_nWheel];
            m_268 = new float[m_nWheel];
            m_26c = new float[m_nWheel];
            m_260 = new float[m_nWheel];
            m_248 = new c_Vector3[m_nWheel];
            m_24c = new c_Vector3[m_nWheel];
            m_250 = new c_Vector3[m_nWheel];
            m_270 = new float[m_nWheel];
            m_280 = new float[m_nWheel];
            m_284 = new float[m_nWheel];
            m_288 = new float[m_nWheel];
            m_278 = new float[m_nWheel];
            m_27c = new float[m_nWheel];
            m_274 = new float[m_nWheel];
            m_2a4 = new unsigned char[m_nWheel];
            m_294 = new float[m_nWheel];
            m_28c = new float[m_nWheel];
            m_290 = new float[m_nWheel];
            m_29c = new int[m_nWheel];
            m_298 = new s_PHS_wheelx[m_nWheel];
            m_wheelId = new int[m_nWheel];
            // m_24c and m_250 start as the axle; m_280 and m_29c are left out in the original
            for (i = 0; i < m_nWheel; i++) {
                m_23c[i] = from->m_23c[i];
                m_240[i] = from->m_240[i];
                m_244[i] = from->m_244[i];
                m_254[i] = from->m_254[i];
                m_258[i] = from->m_258[i];
                m_25c[i] = from->m_25c[i];
                m_264[i] = from->m_264[i];
                m_268[i] = from->m_268[i];
                m_26c[i] = from->m_26c[i];
                m_260[i] = from->m_260[i];
                m_248[i] = from->m_248[i];
                m_24c[i] = from->m_248[i];
                m_250[i] = from->m_248[i];
                m_270[i] = from->m_270[i];
                m_284[i] = from->m_284[i];
                m_288[i] = from->m_288[i];
                m_278[i] = from->m_278[i];
                m_27c[i] = from->m_27c[i];
                m_274[i] = from->m_274[i];
                m_2a4[i] = from->m_2a4[i];
                m_294[i] = from->m_294[i];
                m_28c[i] = from->m_28c[i];
                m_290[i] = from->m_290[i];
                m_298[i] = from->m_298[i];
                m_wheelId[i] = from->m_wheelId[i];
            }
            m_2ac.x = from->m_2ac.x;
            m_2ac.y = from->m_2ac.y;
            m_2ac.z = from->m_2ac.z;
        }
        m_2b8 = from->m_2b8;
        m_2bc = from->m_2bc;
        m_2c0 = from->m_2c0;
        if (!(m_flags & 2)) {
            PHS_MAKE_FACES
        }
        m_390 = from->m_390;
        m_38c = from->m_38c;
        m_dens = from->m_dens;
        m_398 = from->m_398;
        m_39c = from->m_39c;
        m_3a0 = from->m_3a0;
        m_3a8 = from->m_3a8;
        m_3a4 = from->m_3a4;
        m_3b4 = from->m_3b4;
        *(c_Vector3 *)&m_rot[0] = *(c_Vector3 *)&from->m_rot[0];
        *(c_Vector3 *)&m_rot[3] = *(c_Vector3 *)&from->m_rot[3];
        *(c_Vector3 *)&m_rot[6] = *(c_Vector3 *)&from->m_rot[6];
        m_3b8 = from->m_3b8;
        m_3e8.x = from->m_3e8.x;
        m_3e8.y = from->m_3e8.y;
        m_3e8.z = from->m_3e8.z;
        m_3f4.x = from->m_3f4.x;
        m_3f4.y = from->m_3f4.y;
        m_3f4.z = from->m_3f4.z;
        m_400 = from->m_400;
        m_404 = from->m_404;
        m_grid = from->m_grid;
        m_grid3 = from->m_grid3;
        m_434 = 0;
    }
    m_1f4 = 0;
    m_1f8.x = -1e20f;
    m_1f8.y = -1e20f;
    m_1f8.z = -1e20f;
}

// From a mesh (nFace > 0, three corners per face) or a sphere (own); without d a dummy object that holds nExt world faces.
// STUB: LOGS 0x100a73a0 stack slots of a few scalars, fld order in the point * matrix sums and the Euler matrix
c_PHS_obj::c_PHS_obj(c_PHS_do *d, int nExt, s_PHS_face **ext, int, int, int, float mass, float f, c_Vector3 *center, int flags, c_COM_ColMat *mat,
                     int nFace, c_Vector3 *corners, c_COM_ColMat **faceMat, int nTri3, c_Vector3 *tri3, c_COM_ColMat **tri3Mat, int nSph, s_sphere *sph,
                     int *ref, s_sphere *own, float dens, int q, float r, float t, c_Vector3 *u, bool s)
{
    int i, j, k;
    PHS_OBJ_INIT
    m_grid = 0;
    m_grid3 = 0;
    m_428 = 0;
    m_do = d;
    if (m_do) {
        unsigned int n;
        m_6 = s;
        if ((unsigned int)nFace > 0) {
            m_nVert = 0;
            m_vert = new c_Vector3[nFace * 3];
            m_nEdge = 0;
            m_edge = new s_PHS_edge[nFace * 3];
            m_nFace = nFace;
            m_tri = new s_PHS_tri[nFace];
            for (i = 0; i < m_nFace; i++) {
                int v[3];
                // the vertex number of each corner, new vertices are added
                for (k = 0; k < 3; k++) {
                    for (j = 0; j < m_nVert; j++)
                        if (Equal(m_vert[j], corners[i * 3 + k]))
                            break;
                    if (j == m_nVert) {
                        m_vert[m_nVert] = corners[i * 3 + k];
                        m_nVert++;
                    }
                    m_tri[i].m_v[k] = j;
                    v[k] = j;
                }
                // the same for the edges
                int l = 2;
                for (k = 0; k < 3; k++) {
                    for (j = 0; j < m_nEdge; j++)
                        if ((m_edge[j].m_a == v[l] && m_edge[j].m_b == v[k]) || (m_edge[j].m_a == v[k] && m_edge[j].m_b == v[l]))
                            break;
                    if (j == m_nEdge) {
                        m_edge[m_nEdge].m_a = v[l];
                        m_edge[m_nEdge].m_b = v[k];
                        m_nEdge++;
                    }
                    l = k;
                }
            }
            // the arrays in their real size
            c_Vector3 *nv = new c_Vector3[m_nVert];
            memcpy(nv, m_vert, m_nVert * sizeof(c_Vector3));
            delete[] m_vert;
            m_vert = nv;
            m_vertW = new c_Vector3[m_nVert];
            s_PHS_edge *ne = new s_PHS_edge[m_nEdge];
            memcpy(ne, m_edge, m_nEdge * sizeof(s_PHS_edge));
            delete[] m_edge;
            m_edge = ne;
            m_min = m_vert[0];
            m_max = m_vert[0];
            for (i = 1; i < m_nVert; i++) {
                if (m_min.x > m_vert[i].x)
                    m_min.x = m_vert[i].x;
                else if (m_max.x < m_vert[i].x)
                    m_max.x = m_vert[i].x;
                if (m_min.y > m_vert[i].y)
                    m_min.y = m_vert[i].y;
                else if (m_max.y < m_vert[i].y)
                    m_max.y = m_vert[i].y;
                if (m_min.z > m_vert[i].z)
                    m_min.z = m_vert[i].z;
                else if (m_max.z < m_vert[i].z)
                    m_max.z = m_vert[i].z;
            }
        } else {
            m_sph = *own;
        }
        m_center = *center;
        m_centerAll = *center;
        {
            c_Matrix m = GetMatA(m_do->m_nod);
            c_Vector3 c = Coord1(m_center, m);
            m_centerW = c;
            if (m_nFace > 0) {
                m_radius = 0;
                for (i = 0; i < m_nVert; i++) {
                    c_Vector3 d = Sub(Coord2(m_vert[i], m), c);
                    float l = Len(d.x, d.y, d.z);
                    if (l > m_radius)
                        m_radius = l;
                }
                m_radiusAll = m_radius;
            } else {
                m_radiusAll = m_radius = m_sph.m_r;
            }
        }
        m_mass = mass;
        m_massAll = mass;
        m_8c = f;
        m_flags = flags;
        m_mat = mat;
        if (faceMat) {
            m_faceMat = new c_COM_ColMat *[nFace];
            for (n = 0; n < (unsigned int)nFace; n++)
                m_faceMat[n] = faceMat[n];
        }
        m_nTri3 = nTri3;
        if (tri3) {
            m_tri3 = (s_PHS_tri3 *)new c_Vector3[m_nTri3 * 3];
            for (n = 0; n < (unsigned int)m_nTri3 * 3; n++)
                ((c_Vector3 *)m_tri3)[n] = tri3[n];
        }
        if (tri3Mat) {
            m_tri3Mat = new c_COM_ColMat *[m_nTri3];
            for (n = 0; n < (unsigned int)m_nTri3; n++)
                m_tri3Mat[n] = tri3Mat[n];
        }
        m_nSph = nSph;
        if (sph) {
            m_sphs = new s_sphere[m_nSph];
            for (n = 0; n < (unsigned int)m_nSph; n++)
                m_sphs[n] = sph[n];
        }
        m_ref = ref;
        *m_ref = 1;
        if (!(m_flags & 2)) {
            PHS_MAKE_FACES
        }
        m_dens = dens;
        m_398 = PHS_Radius(m_mass, dens);
        m_39c = q;
        m_3a0 = r;
        m_3a4 = t;
        if (u)
            m_3a8 = *u;
        if (m_nFace > 0) {
            c_Matrix m = GetMatB(m_do->m_nod);
            for (i = 0; i < m_nVert; i++)
                m_vertW[i] = Coord4(m_vert[i], m);
            m_grid = (s_Grid *)malloc(sizeof(s_Grid));
            if (m_grid) {
                LOG_1013dfc0(m_grid, 4, g_1017cae4, g_1017caf4);
                for (i = 0; i < m_nFace; i++) {
                    s_LogBox b;
                    LOG_100a7210(&m_vert[m_tri[i].m_v[0]].x, &m_vert[m_tri[i].m_v[1]].x, &m_vert[m_tri[i].m_v[2]].x, &b);
                    LOG_1013e0d0(m_grid, &b, (void *)i);
                }
            }
        }
        if (m_tri3) {
            m_grid3 = (s_Grid *)malloc(sizeof(s_Grid));
            if (m_grid3) {
                LOG_1013dfc0(m_grid3, 4, g_1017cae4, g_1017caf4);
                for (i = 0; i < m_nTri3; i++) {
                    s_LogBox b;
                    LOG_100a7210(&m_tri3[i].m_v[0].x, &m_tri3[i].m_v[1].x, &m_tri3[i].m_v[2].x, &b);
                    LOG_1013e0d0(m_grid3, &b, (void *)i);
                }
            }
        }
        m_434 = 0;
    } else if (nExt > 0) {
        m_nExtFace = nExt;
        m_extFace = new s_PHS_face *[nExt];
        s_PHS_face *p = new s_PHS_face[nExt];
        for (i = 0; i < m_nExtFace; i++) {
            m_extFace[i] = &p[i];
            m_extFace[i]->m_v[0] = ext[i]->m_v[0];
            m_extFace[i]->m_v[1] = ext[i]->m_v[1];
            m_extFace[i]->m_v[2] = ext[i]->m_v[2];
            m_extFace[i]->m_mat = ext[i]->m_mat;
        }
    }
    m_1f4 = 0;
    m_1f8.x = -1e20f;
    m_1f8.y = -1e20f;
    m_1f8.z = -1e20f;
}

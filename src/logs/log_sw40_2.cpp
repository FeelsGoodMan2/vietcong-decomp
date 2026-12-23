// logs.dll: physics object, bounding sphere of an object tree, contact forces, destructor.
#include <math.h>
#include <stdlib.h>
#include "log_phs.h"

void COM_EXCP_SetProc(ulong i, ulong v); // 0x1013c280
int LOG_1013e1c0(s_Grid *g); // 0x1013e1c0

class c_SPO_Walker {
public:
    void Release(); // 0x100fe330
};

// c_Vector3 of the original has an empty destructor, which registers the static array below with atexit
class c_Vector3S : public c_Vector3 {
public:
    c_Vector3S() {}
    ~c_Vector3S() {}
};

inline c_Vector3 Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

inline c_Vector3 Div(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x / f;
    r.y = a.y / f;
    r.z = a.z / f;
    return r;
}

inline c_Vector3 Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline float Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

// n == -1: sphere of the whole tree this object belongs to, relative to the common centre of mass.
// Otherwise: appends centre, mass and radius of this object and its children at index n, returns the new count.
// FUNCTION: LOGS 0x100ab720
int c_PHS_obj::GetSphere(c_Vector3 *c, float *mass, float *r, int n)
{
    if (!m_do)
        return -1;
    int i;
    if (n == -1) {
        c_PHS_obj *root = this;
        while (root->m_parent)
            root = root->m_parent;
        static c_Vector3S s_pos[500];
        static float s_mass[500];
        static float s_rad[500];
        int num = root->GetSphere(s_pos, s_mass, s_rad, 0);
        if (num == -1)
            return -1;
        c->x = 0;
        c->y = 0;
        c->z = 0;
        *mass = 0;
        for (i = 0; i < num; i++) {
            *c = Add(*c, Mul(s_pos[i], s_mass[i]));
            *mass += s_mass[i];
        }
        if (*mass != 0.0f)
            *c = Div(*c, *mass);
        *r = 0;
        for (i = 0; i < num; i++) {
            float d = Dist(s_pos[i], *c) + s_rad[i];
            if (d > *r)
                *r = d;
        }
    } else {
        c[n] = LOG_10012a70(m_center, m_do->m_nod->GetMatC());
        mass[n] = m_mass;
        r[n] = m_radius;
        n++;
        for (i = 0; i < m_nChild; i++)
            n = m_child[i]->GetSphere(c, mass, r, n);
    }
    return n;
}

// n == 0: starts at the root of the tree, else sets this object and its children.
// FUNCTION: LOGS 0x100abb10
void c_PHS_obj::SetSphere(c_Vector3 *c, float mass, float r, int n)
{
    if (!m_do)
        return;
    if (n == 0) {
        c_PHS_obj *root = this;
        while (root->m_parent)
            root = root->m_parent;
        root->SetSphere(c, mass, r, 1);
        return;
    }
    m_centerAll = PHS_MulCoord(*c, PHS_Inverse(m_do->m_nod->GetMat()));
    m_massAll = mass;
    m_radiusAll = r;
    for (int i = 0; i < m_nChild; i++)
        m_child[i]->SetSphere(c, mass, r, 1);
}

// FUNCTION: LOGS 0x100aad70
int c_PHS_obj::AddForceW(c_Vector3 p, float f)
{
    COM_EXCP_SetProc(0, 0x5459819);
    if (m_nForce < 20) {
        COM_EXCP_SetProc(0, 0x545981a);
        c_Matrix m;
        m = m_do->m_nod->RefMatC();
        COM_EXCP_SetProc(0, 0x545981b);
        c_Matrix inv = PHS_Inverse(m);
        COM_EXCP_SetProc(0, 0x545981c);
        c_Vector3 v = LOG_10012a70(PHS_MulCoord(m_centerAll, m).Add(p), inv);
        COM_EXCP_SetProc(0, 0x545981d);
        c_Vector3 d = LOG_10012a70(v, m).Sub(LOG_10012a70(m_centerAll, m));
        COM_EXCP_SetProc(0, 0x545981e);
        c_Vector3 t = v;
        COM_EXCP_SetProc(0, 0x545981f);
        return AddForce(t, f);
    }
    COM_EXCP_SetProc(0, 0x5459820);
    return 0;
}

// FUNCTION: LOGS 0x100ab150
int c_PHS_obj::SetForceW(c_Vector3 p, float f, int i)
{
    if (i >= 0 && i < m_nForce) {
        const c_Matrix &m = m_do->m_nod->GetMat();
        c_Matrix inv;
        inv = PHS_Inverse(m);
        c_Vector3 v = LOG_10012a70(PHS_MulCoord(m_centerAll, m).Add(p), inv);
        c_Vector3 d = LOG_10012a70(v, m).Sub(LOG_10012a70(m_centerAll, m));
        m_force[i] = v;
        m_forceVal[i] = f;
        return 1;
    }
    return 0;
}

// radius of a ball
inline float PHS_Radius(float mass, float k)
{
    float m3 = mass * 3.0f;
    return (float)pow(m3 * k, 1.0 / 3.0);
}

#define DEL(p) if (p) delete[] p
#define DEL0(p) if (p) delete[] p; p = 0

// STUB: LOGS 0x100aa660 order of the stores around m_270 and m_nWheel
c_PHS_obj::~c_PHS_obj()
{
    if (m_do) {
        DEL(m_vertW);
        if (*m_ref == 1) {
            DEL(m_vert);
            DEL(m_edge);
            DEL(m_tri);
            DEL(m_faceMat);
            DEL(m_tri3);
            DEL(m_tri3Mat);
            DEL(m_sphs);
            if (m_grid) {
                LOG_1013e1c0(m_grid);
                free(m_grid);
                m_grid = 0;
            }
            if (m_grid3) {
                LOG_1013e1c0(m_grid3);
                free(m_grid3);
                m_grid3 = 0;
            }
        }
        (*m_ref)--;
        if (!(m_flags & 2)) {
            delete[] m_face;
            m_face = 0;
        }
        if (m_434) {
            m_434->Release();
            m_434 = 0;
        }
    } else if (m_extFace) {
        DEL(m_extFace[0]);
        delete[] m_extFace;
    }
    m_do = 0;
    m_4 = 0;
    m_5 = 0;
    m_6 = 1;
    m_nVert = 0;
    m_nEdge = 0;
    m_nFace = 0;
    m_vert = 0;
    m_vertW = 0;
    m_edge = 0;
    m_tri = 0;
    m_nExtFace = 0;
    m_extFace = 0;
    m_center.x = 0;
    m_center.y = 0;
    m_center.z = 0;
    m_centerAll.x = 0;
    m_centerAll.y = 0;
    m_centerAll.z = 0;
    m_radius = 1.0f;
    m_radiusAll = 1.0f;
    m_min.x = m_min.y = m_min.z = 0;
    m_max.x = m_max.y = m_max.z = 0;
    m_mass = 1.0f;
    m_massAll = 1.0f;
    m_8c = 1.0f;
    m_90.x = 0;
    m_90.y = 0;
    m_90.z = 0;
    m_nForce = 0;
    m_1e0 = 1.0f;
    m_centerW.x = 0;
    m_centerW.y = 0;
    m_centerW.z = 0;
    m_1f0 = 0.1f;
    m_234 = 0;
    DEL0(m_23c);
    DEL0(m_240);
    DEL0(m_244);
    DEL0(m_248);
    DEL0(m_24c);
    DEL0(m_250);
    DEL0(m_254);
    DEL0(m_258);
    DEL0(m_25c);
    DEL0(m_260);
    DEL0(m_264);
    DEL0(m_268);
    DEL0(m_26c);
    DEL0(m_270);
    DEL0(m_274);
    DEL0(m_280);
    DEL0(m_284);
    DEL0(m_288);
    DEL0(m_294);
    DEL0(m_278);
    DEL0(m_27c);
    m_2a0 = true;
    DEL0(m_2a4);
    DEL0(m_wheelId);
    m_2ac.x = m_2ac.y = m_2ac.z = 0;
    DEL0(m_28c);
    DEL0(m_290);
    DEL0(m_29c);
    DEL(m_298);
    m_nWheel = 0;
    m_298 = 0;
    m_2b8 = 2.5f;
    m_2bc = 1.0f;
    m_2c0 = 19.444445f;
    m_334 = 0;
    m_2d4 = 0;
    m_2f4 = 0;
    m_314 = 0;
    m_354 = 0;
    m_364 = 0;
    m_flags = 0;
    m_mat = 0;
    m_faceMat = 0;
    m_nTri3 = 0;
    m_tri3 = 0;
    m_tri3Mat = 0;
    m_nSph = 0;
    m_sphs = 0;
    m_next = 0;
    m_prev = 0;
    m_allNext = 0;
    m_allPrev = 0;
    m_cell = 0;
    if (m_parent)
        m_parent->RemoveChild(this);
    m_parent = 0;
    while (m_nChild > 0)
        RemoveChild(m_child[m_nChild - 1]);
    DEL0(m_child);
    m_38c = 0;
    m_390 = 0;
    m_dens = 2000.0f;
    // 1 / (4 pi 2000)
    m_398 = PHS_Radius(m_mass, 3.9788734e-05f);
    m_39c = 0;
    m_3a0 = m_radiusAll * 2.0f;
    m_3a8.x = m_3a8.y = m_3a8.z = 0;
    m_3a4 = 0.00025f;
    m_3b4 = 0;
    m_rot[0] = 1.0f;
    m_rot[1] = 0;
    m_rot[2] = 0;
    m_rot[3] = 0;
    m_rot[4] = 1.0f;
    m_rot[5] = 0;
    m_rot[6] = 0;
    m_rot[7] = 0;
    m_rot[8] = 1.0f;
    m_3b8.x = 0;
    m_3b8.y = 0;
    m_3b8.z = 1.0f;
    m_3e8.x = 0;
    m_3e8.y = 0;
    m_3e8.z = 0;
    m_3f4.x = 0;
    m_3f4.y = 0;
    m_3f4.z = 0;
    m_400 = 0;
    m_404 = 0;
    m_1f4 = 0;
    m_1f8.x = -1e20f;
    m_1f8.y = -1e20f;
    m_1f8.z = -1e20f;
}

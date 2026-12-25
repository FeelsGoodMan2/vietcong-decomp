// logs.dll: physics engine, move an object to free space (com_phs.cpp area).
#include <math.h>
#include "log_phs.h"

class c_Matrix;
c_Matrix *SetRotationMatrix(c_Vector3 *axis, float angle, c_Matrix *m); // 0x1013c940

class c_LogMat4 : public c_Matrix {
public:
    c_LogMat4() {}
    void Identity(); // 0x1002e4c0
    c_LogMat4 Mult(const c_Matrix &b); // 0x100129e0
    void Translate(float x, float y, float z); // 0x1004da30
    void SetUnit()
    {
        memset(this, 0, sizeof(*this));
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }
};

struct s_LogNodeF { void M_100a33a0(); }; // 0x100a33a0

void LOG_100a2ca0(c_PHS_do *d, c_Vector3 *v); // 0x100a2ca0
void LOG_100a33f0(c_PHS_do *d, c_Matrix *m); // 0x100a33f0
int LOG_100d76a0(s_PHS_face *f, c_Vector3 *n, s_PHS_face *g, c_Vector3 *gn, c_Vector3 *hit, c_Vector3 *hitN); // 0x100d76a0

// ways out of a wall that are tried one after the other
struct s_PHS_way {
    c_Vector3 m_dir;            // +0x00  shift
    c_Vector3 m_axis;           // +0x0c  turn
    float m_angle;              // +0x18
};

extern s_PHS_way g_1017cb08[90];
extern s_PHS_face *g_10f35c50[];    // faces of the object
extern s_PHS_face *g_10f12b30[];    // faces around it

class c_PHS_engine : public fs_world {
public:
    void M_100d6a20(c_PHS_obj *o, float b);
};

static __forceinline c_Vector3 WayXform(const c_Vector3 &v, const c_Matrix &m)
{
    float w = 1.0f / (m.m[3] * v.x + m.m[7] * v.y + m.m[11] * v.z + m.m[15]);
    c_Vector3 r;
    r.x = (m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z + m.m[12]) * w;
    r.y = (m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z + m.m[13]) * w;
    r.z = (m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z + m.m[14]) * w;
    return r;
}

// no face of g_10f35c50 cuts one of g_10f12b30
static __forceinline bool WayFree(int n1, int n2)
{
    bool ok = true;
    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < n2; j++) {
            if (LOG_100d76a0(g_10f35c50[i], &g_10f35c50[i]->m_n, g_10f12b30[j], &g_10f12b30[j]->m_n, 0, 0)) {
                j = n2 - 1;
                i = n1 - 1;
                ok = false;
            }
        }
    }
    return ok;
}

// If o (with its children) cuts the world, tries the 90 shifts and turns of the table until it is free.
// STUB: LOGS 0x100d6a20 complete; registers and stack slots
void c_PHS_engine::M_100d6a20(c_PHS_obj *o, float b)
{
    int n1 = GetFaces(o, g_10f35c50, 1);
    if (n1 < 1)
        return;
    c_Vector3 c;
    {
        c_Matrix m = o->m_do->m_nod->GetMat();
        c = WayXform(o->m_centerAll, m);
    }
    int n2 = GetCollFaces(o, &c, b + o->m_radiusAll, g_10f12b30);
    if (n2 < 1)
        return;
    if (WayFree(n1, n2))
        return;

    for (int k = 0; k < 90; k++) {
        const s_PHS_way &e = g_1017cb08[k];
        c_Vector3 pos;
        pos.x = b * e.m_dir.x + c.x;
        pos.y = b * e.m_dir.y + c.y;
        pos.z = b * e.m_dir.z + c.z;
        {
            c_Matrix m = o->m_do->m_nod->GetMatC();
            c_Vector3 c2 = WayXform(o->m_centerAll, m);
            c_Vector3 d;
            d.x = pos.x - c2.x;
            d.y = pos.y - c2.y;
            d.z = pos.z - c2.z;
            LOG_100a2ca0(o->m_do, &d);
        }
        {
            c_LogNode *nod = o->m_do->m_nod;
            nod->m_trs->m_rot.x = 0;
            nod->m_trs->m_rot.y = 0;
            nod->m_trs->m_rot.z = 0;
            nod->m_flags |= 4;
            nod = o->m_do->m_nod;
            for (unsigned int u = 0; u < nod->m_num; u++)
                *nod->m_childFlags[u] |= 4;
        }

        // turn around pos
        c_LogMat4 back;
        back.SetUnit();
        back.Translate(-pos.x, -pos.y, -pos.z);
        c_LogMat4 forth;
        forth.Identity();
        forth.Translate(pos.x, pos.y, pos.z);
        c_Vector3 axis = e.m_axis;
        axis.Normalize();
        c_LogMat4 rot;
        rot.Identity();
        SetRotationMatrix(&axis, e.m_angle, &rot);
        c_Matrix move = back.Mult(rot).Mult(forth);
        LOG_100a33f0(o->m_do, &move);
        ((s_LogNodeF *)o->m_do->m_nod)->M_100a33a0();

        Relist(o);
        UpdateFaces(o, 1);
        n1 = GetFaces(o, g_10f35c50, 1);
        if (n1 < 1)
            return;
        if (WayFree(n1, n2))
            return;
    }
}

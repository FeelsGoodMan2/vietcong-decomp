// logs.dll: physics engine, collision faces around a point, objects in a sphere.
#include "log_phs.h"

int LOG_100a33c0(c_Vector3 *pos, float r, unsigned int max, s_PHS_face **out); // 0x100a33c0
int PHS_CellOf(c_Vector3 *a, c_Vector3 *b, c_Vector3 *lo, c_Vector3 *hi); // 0x100acd30

extern c_LogNode *g_10f14a70[1000];

struct c_COM_ColMat {
    int _00[11];
    int m_2c;                   // +0x2c
};

inline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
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

inline c_Vector3 Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

inline float Dot(c_Vector3 a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float LenSq(const c_Vector3 &a) { return a.x * a.x + a.y * a.y + a.z * a.z; }

inline float LenSqV(const c_Vector3 &a) { return Dot(a, a); }

// squared relative velocity
inline float RelSpeedSq(c_PHS_obj *o, c_PHS_obj *x)
{
    c_Vector3 a = PHS_MulCoord(o->m_centerAll, o->m_do->m_nod->GetMat());
    c_Vector3 b;
    b = PHS_MulCoord(x->m_centerAll, x->m_do->m_nod->M_100087b0());
    b.Sub(a);                   // distance vector, not used
    return LenSqV(x->m_90.Sub(o->m_90));
}

// World faces and faces of other objects around a point.
// STUB: LOGS 0x100b4010 operand order of one product in the second point * matrix sum (4 bytes)
int fs_world::GetCollFaces(c_PHS_obj *o, c_Vector3 *pos, float r, s_PHS_face **out)
{
    int v = LOG_100a33c0(pos, r, 1000, out);
    int n = v;
    s_sphere s;
    if (!o->m_nFace || (o->m_flags & 0x800)) {
        for (int i = 0; i < n; i++) {
            if (!out[i]->m_mat->m_2c) {
                out[i] = out[n - 1];
                n--;
                i--;
            }
        }
    }
    s.m_pos = *pos;
    s.m_r = r;
    int k = ObjectsInSphere(&s, g_10f14a70, 1000, 0);
    for (unsigned int j = 0; j < k; j++) {
        if (RelSpeedSq(o, g_10f14a70[j]->m_phs->m_obj) >= 0.001f && g_10f14a70[j]->m_phs->m_obj->m_nFace > 0
            && NotRelated(o, g_10f14a70[j]->m_phs->m_obj, 0) == true
            && (!(o->m_flags & 1) || !(g_10f14a70[j]->m_phs->m_obj->m_flags & 1))) {
            if (o->m_nWheel > 0)
                n += GetFacesSphere(g_10f14a70[j]->m_phs->m_obj, pos, r, out + n, 1);
            else
                n += GetFacesSphere(g_10f14a70[j]->m_phs->m_obj, pos, r, out + n, 3);
        }
    }
    return n;
}

inline float Sqr(float a) { return a * a; }

// flags as in CellInSphere
// FUNCTION: LOGS 0x100b9ab0
int fs_world::ObjectsInSphere(s_sphere *s, c_LogNode **out, unsigned int max, int flags)
{
    if (m_depth > 0) {
    c_Vector3 lo, hi, a, b;
    lo.x = m_box.x0;
    lo.y = m_box.y0;
    lo.z = m_box.z0;
    hi.x = m_box.x1;
    hi.y = m_box.y1;
    hi.z = m_box.z1;
    c_PHS_cell *cell = m_root;
    a.x = s->m_pos.x - s->m_r;
    a.y = s->m_pos.y - s->m_r;
    a.z = s->m_pos.z - s->m_r;
    b.x = s->m_pos.x + s->m_r;
    b.y = s->m_pos.y + s->m_r;
    b.z = s->m_pos.z + s->m_r;
    for (unsigned int i = 1; i < m_depth; i++) {
        int k = PHS_CellOf(&a, &b, &lo, &hi);
        c_Vector3 mid = Mul(Add(hi, lo), 0.5f);
        switch (k) {
        case 0:
            hi = mid;
            break;
        case 1:
            lo.x = mid.x;
            hi.y = mid.y;
            hi.z = mid.z;
            break;
        case 2:
            lo.x = mid.x;
            lo.y = mid.y;
            hi.z = mid.z;
            break;
        case 3:
            lo.y = mid.y;
            hi.x = mid.x;
            hi.z = mid.z;
            break;
        case 4:
            lo.z = mid.z;
            hi.x = mid.x;
            hi.y = mid.y;
            break;
        case 5:
            lo.x = mid.x;
            lo.z = mid.z;
            hi.y = mid.y;
            break;
        case 6:
            lo = mid;
            break;
        case 7:
            lo.y = mid.y;
            lo.z = mid.z;
            hi.x = mid.x;
            break;
        default:
            goto found;
        }
        c_PHS_cell *c = cell->ChildM(k);
        if (!c)
            break;
        cell = c;
    }
found:
    unsigned int n = CellInSphere(cell, s, out, max, flags);
    if (n >= max)
        return n;
    for (c_PHS_cell **pp = &cell->m_parent; *pp; pp = &(*pp)->m_parent) {
        for (c_PHS_obj *o = (*pp)->m_first; o; o = o->m_next) {
            if (flags & 2) {
                if (!(o->m_flags & 0x10))
                    continue;
            } else if (!(o->m_mass > 0.0001f) && (flags & 1))
                continue;
            if (LenSq(Sub(PHS_MulCoordP(o->m_center, o->m_do->m_nod->GetMat()), s->m_pos)) <= Sqr(s->m_r) + (s->m_r + s->m_r + o->m_radius) * o->m_radius) {
                out[n++] = (c_LogNode *)o->m_do->m_4;
                if (n >= max)
                    return n;
            }
        }
    }
    return n;
    }
    return 0;
}

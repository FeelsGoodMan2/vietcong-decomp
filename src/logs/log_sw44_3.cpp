// logs.dll: physics engine, objects hit by a line, line against one object.
#include <math.h>
#include "log_phs.h"

float LOG_100d8170(c_Vector3 *p, c_Vector3 *d, c_Vector3 *c, float r); // 0x100d8170
int PHS_CellOf(c_Vector3 *a, c_Vector3 *b, c_Vector3 *lo, c_Vector3 *hi); // 0x100acd30
c_Vector3 LOG_1002e470(float k, const c_Vector3 &a); // 0x1002e470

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

inline c_Vector3 AddV(const c_Vector3 &a, c_Vector3 b)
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

// point times matrix, variants of PHS_MulCoord with other term orders
inline c_Vector3 MulVP(const c_Vector3 &v, const c_Matrix &mm)
{
    const c_Matrix *m = &mm;
    float w = 1.0f / (m->m[3] * v.x + m->m[7] * v.y + m->m[11] * v.z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v.x + m->m[4] * v.y + m->m[8] * v.z + m->m[12]) * w;
    r.y = (m->m[1] * v.x + m->m[5] * v.y + m->m[9] * v.z + m->m[13]) * w;
    r.z = (m->m[2] * v.x + m->m[6] * v.y + m->m[10] * v.z + m->m[14]) * w;
    return r;
}


inline c_Vector3 MulPP(const c_Vector3 &vv, const c_Matrix &mm)
{
    const c_Matrix *m = &mm;
    const c_Vector3 *v = &vv;
    float w = 1.0f / (m->m[3] * v->x + m->m[7] * v->y + m->m[11] * v->z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v->x + m->m[4] * v->y + m->m[8] * v->z + m->m[12]) * w;
    r.y = (m->m[1] * v->x + m->m[5] * v->y + m->m[9] * v->z + m->m[13]) * w;
    r.z = (m->m[2] * v->x + m->m[6] * v->y + m->m[10] * v->z + m->m[14]) * w;
    return r;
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

// c_LogNode::GetMat with the matrix of a node that has a parent built inline
__forceinline c_Matrix GetMatE(c_LogNode *n)
{
    if (!(n->m_flags & 2) && ((n->m_flags & 4) || (n->m_parent && n->m_parent->M_10008790()))) {
        for (unsigned int i = 0; i < n->m_num; i++)
            *n->m_childFlags[i] |= 4;
        n->m_flags &= ~4;
        if (n->m_parent) {
            c_Matrix t;
            if (n->m_trs) {
                PHS_Euler(t.m, n->m_trs->m_rot.x, n->m_trs->m_rot.y, n->m_trs->m_rot.z, n->m_trs->m_scale.x, n->m_trs->m_scale.y, n->m_trs->m_scale.z, n->m_trs->m_pos.x, n->m_trs->m_pos.y, n->m_trs->m_pos.z);
                n->m_mat = LOG_10005920(n->m_parent->M_100087b0(), t);
            } else {
                n->m_mat = LOG_10005920(n->m_parent->M_100087b0(), *n->m_local);
            }
        } else {
            if (n->m_trs)
                LOG_10006b60(&n->m_mat, n->m_trs->m_rot.x, n->m_trs->m_rot.y, n->m_trs->m_rot.z, n->m_trs->m_scale.x, n->m_trs->m_scale.y, n->m_trs->m_scale.z, n->m_trs->m_pos.x, n->m_trs->m_pos.y, n->m_trs->m_pos.z);
            else
                n->m_mat = *n->m_local;
        }
    }
    return n->m_mat;
}

// Objects whose sphere is hit by the line p + d * t; flags: 1 = only objects with a mass, 2 = only objects with flag 0x10.
// STUB: LOGS 0x100ba460 case 0 of the switch shares its tail with case 1, scheduling at the end of the inlined Euler matrix
ulong fs_world::ObjectsHitLine(c_Vector3 *p, c_Vector3 *d, c_LogNode **out, ulong max, ulong flags)
{
    if (m_depth > 0) {
        c_Vector3 lo, hi, a, b, e;
        e = AddV(*p, *d);
        if (e.x > p->x) {
            a.x = p->x;
            b.x = e.x;
        } else {
            a.x = e.x;
            b.x = p->x;
        }
        if (e.y > p->y) {
            a.y = p->y;
            b.y = e.y;
        } else {
            a.y = e.y;
            b.y = p->y;
        }
        if (e.z > p->z) {
            a.z = p->z;
            b.z = e.z;
        } else {
            a.z = e.z;
            b.z = p->z;
        }
        lo.x = m_box.x0;
        lo.y = m_box.y0;
        lo.z = m_box.z0;
        hi.x = m_box.x1;
        hi.y = m_box.y1;
        hi.z = m_box.z1;
        if (a.x > hi.x || b.x < lo.x || a.y > hi.y || b.y < lo.y || a.z > hi.z || b.z < lo.z)
            return 0;
        c_PHS_cell *cell = m_root;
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
        unsigned int n = CellHitLine(cell, p, d, out, max, flags);
        if (n >= max)
            return n;
        for (c_PHS_cell **pp = &cell->m_parent; *pp; pp = &(*pp)->m_parent) {
            for (c_PHS_obj *o = (*pp)->m_first; o; o = o->m_next) {
                if (flags & 2) {
                    if (!(o->m_flags & 0x10))
                        continue;
                } else if (!(o->m_mass > 0.0001f) && (flags & 1))
                    continue;
                s_sphere s;
                c_Matrix m = GetMatE(o->m_do->m_nod);
                s.m_pos = PHS_MulCoordP(o->m_center, m);
                s.m_r = o->m_radius;
                float t = LOG_100d8170(p, d, &s.m_pos, s.m_r);
                if (t >= 0.0f && t <= 1.0f) {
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

// Line p + d * t against one object. second: use the second face set or the spheres (widened by r) if there are any.
// *t, *mat, *n (world space normal) and *item (kind << 24 | number) describe the hit.
// FUNCTION: LOGS 0x100bb000
int fs_world::HitObject(c_PHS_obj *o, int second, c_Vector3 *p, c_Vector3 *d, float *t, c_COM_ColMat **mat, c_Vector3 *n, int *item, float r, int flags)
{
    int res = 0;
    c_Vector3 a;
    a = *p;
    c_Vector3 b = AddV(*p, *d);
    const c_Matrix &inv = PHS_Inverse(o->m_do->m_nod->GetMatC());
    c_Vector3 dir;
    a = MulVP(a, inv);
    b = MulVP(b, inv);
    dir = Sub(b, a);
    if (second && ((unsigned int)o->m_nTri3 <= 0 || o->m_tri3)) {
        if (o->m_tri3) {
            int idx;
            res = HitTris(o->m_tri3, o->m_nTri3, &a, &dir, &idx, t, n);
            if (res) {
                if (o->m_tri3Mat)
                    *mat = o->m_tri3Mat[idx];
                else
                    *mat = o->m_mat;
                *n = LOG_10012a70(*n, o->m_do->m_nod->M_100087b0()).Sub(LOG_10012a70(o->m_center, o->m_do->m_nod->M_100087b0()));
                *item = idx + 0x1000000;
            }
        } else if (o->m_sphs) {
            unsigned int i;
            if (r > 0.0f)
                for (i = 0; i < (unsigned int)o->m_nSph; i++)
                    o->m_sphs[i].m_r += r;
            res = HitSpheres(o->m_sphs, o->m_nSph, &a, &dir, t, n, item);
            if (res) {
                *mat = o->m_mat;
                *n = LOG_10012a70(*n, o->m_do->m_nod->M_100087b0()).Sub(LOG_10012a70(o->m_center, o->m_do->m_nod->M_100087b0()));
                *item += 0x2000000;
            }
            if (r > 0.0f)
                for (i = 0; i < (unsigned int)o->m_nSph; i++)
                    o->m_sphs[i].m_r -= r;
        }
    } else if (!o->m_nFace) {
        c_Vector3 c = LOG_10012a70(o->m_centerAll, o->m_do->m_nod->GetMatC());
        float f = LOG_100d8170(p, d, &c, o->m_radiusAll);
        if (f >= 0.0f && f <= 1.0f) {
            *t = f;
            *mat = o->m_mat;
            *n = c.Sub(p->Add(LOG_1002e470(f, *d)));
            *item = 0x3;
            res = 1;
        }
    } else {
        int idx;
        res = HitFaces(o, &a, &dir, &idx, t, n, flags);
        if (res) {
            if (o->m_faceMat)
                *mat = o->m_faceMat[idx];
            else
                *mat = o->m_mat;
            *n = LOG_10012a70(*n, o->m_do->m_nod->M_100087b0()).Sub(LOG_10012a70(o->m_center, o->m_do->m_nod->M_100087b0()));
            *item = 0;
        }
    }
    return res;
}

// Same for the single face or sphere *item of an earlier hit.
// STUB: LOGS 0x100c4ea0 fld order in two of the three point * matrix sums (44 bytes)
int fs_world::HitItem(c_PHS_obj *o, int second, c_Vector3 *p, c_Vector3 *d, float *t, c_COM_ColMat **mat, c_Vector3 *n, int *item, float r)
{
    int res = 0;
    c_Vector3 a = *p;
    c_Vector3 b = AddV(*p, *d);
    c_Vector3 dir;
    dir = Sub(b, *p);
    c_Matrix m = o->m_do->m_nod->GetMatC();
    switch (*item & 0xff000000) {
    case 0x1000000: {
        int idx = *item & 0xffffff;
        s_PHS_tri3 tri[1];
        tri[0].m_v[0] = LOG_10012a70(o->m_tri3[idx].m_v[0], m);
        tri[0].m_v[1] = LOG_10012a70(o->m_tri3[idx].m_v[1], m);
        tri[0].m_v[2] = LOG_10012a70(o->m_tri3[idx].m_v[2], m);
        res = HitTris(tri, 1, &a, &dir, &idx, t, n);
        if (res) {
            if (o->m_tri3Mat)
                *mat = o->m_tri3Mat[idx];
            else
                *mat = o->m_mat;
            *n = LOG_10012a70(*n, o->m_do->m_nod->M_100087b0()).Sub(LOG_10012a70(o->m_center, o->m_do->m_nod->M_100087b0()));
            *item = idx | 0x1000000;
        }
        break;
    }
    case 0: {
        int idx = *item & 0xffffff;
        c_Vector3 v[3];
        v[0] = MulPP(o->m_vert[o->m_tri[idx].m_v[0]], m);
        v[1] = PHS_MulCoord(o->m_vert[o->m_tri[idx].m_v[1]], m);
        v[2] = PHS_MulCoord(o->m_vert[o->m_tri[idx].m_v[2]], m);
        res = HitTris((s_PHS_tri3 *)v, 1, &a, &dir, &idx, t, n);
        if (res) {
            if (o->m_faceMat)
                *mat = o->m_faceMat[idx];
            else
                *mat = o->m_mat;
            *n = Sub(LOG_10012a70(*n, o->m_do->m_nod->M_100087b0()), LOG_10012a70(o->m_center, o->m_do->m_nod->GetMatC()));
            *item = idx;
        }
        break;
    }
    case 0x2000000: {
        int idx = *item & 0xffffff;
        s_sphere s = o->m_sphs[idx];
        s.m_pos = LOG_10012a70(s.m_pos, m);
        s.m_r += r;
        res = HitSpheres(&s, 1, &a, &dir, t, n, item);
        if (res) {
            *mat = o->m_mat;
            *n = LOG_10012a70(*n, o->m_do->m_nod->M_100087b0()).Sub(LOG_10012a70(o->m_center, o->m_do->m_nod->M_100087b0()));
            *item |= 0x2000000;
        }
        break;
    }
    case 0x3000000: {
        c_Vector3 c = LOG_10012a70(o->m_centerAll, o->m_do->m_nod->M_100087b0());
        float f = LOG_100d8170(p, d, &c, o->m_radiusAll);
        if (f >= 0.0f && f <= 1.0f) {
            *t = f;
            *mat = o->m_mat;
            *n = c.Sub(p->Add(LOG_1002e470(f, *d)));
            *item = 0x3000000;
            res = 1;
        }
        break;
    }
    }
    return res;
}

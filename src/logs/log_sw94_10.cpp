// logs.dll: physics engine, does a sphere touch anything.
#include "log_phs.h"

int PHS_CellOf(c_Vector3 *a, c_Vector3 *b, c_Vector3 *lo, c_Vector3 *hi); // 0x100acd30

inline c_Vector3 Add94(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline c_Vector3 Mul94(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

// 1 if the sphere s touches the faces of its cell or the bounding sphere of an object in a cell above.
// STUB: LOGS 0x100d5d10 operand order of the box sums, switch block layout; emutest OK
int fs_world::M_100d5d10(s_sphere *s)
{
    if ((unsigned int)m_depth > 0) {
        c_Vector3 lo, hi, a, b;
        lo.x = m_box.x0;
        lo.y = m_box.y0;
        lo.z = m_box.z0;
        hi.x = m_box.x1;
        hi.y = m_box.y1;
        hi.z = m_box.z1;
        a.x = s->m_pos.x - s->m_r;
        a.y = s->m_pos.y - s->m_r;
        a.z = s->m_pos.z - s->m_r;
        b.x = s->m_pos.x + s->m_r;
        b.y = s->m_pos.y + s->m_r;
        b.z = s->m_pos.z + s->m_r;
        if (a.x > hi.x || b.x < lo.x || a.y > hi.y || b.y < lo.y || a.z > hi.z || b.z < lo.z)
            return 0;
        c_PHS_cell *cell = m_root;
        for (unsigned int i = 1; i < m_depth; i++) {
            int k = PHS_CellOf(&a, &b, &lo, &hi);
            c_Vector3 mid = Mul94(Add94(hi, lo), 0.5f);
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
            c_PHS_cell *c = cell->Child(k);
            if (!c)
                break;
            cell = c;
        }
    found:
        if (M_100d62b0(cell, s) == 1)
            return 1;
        for (c_PHS_cell **pp = &cell->m_parent; *pp; pp = &(*pp)->m_parent) {
            for (c_PHS_obj *o = (*pp)->m_first; o; o = o->m_next) {
                if (o->m_flags & 1)
                    continue;
                if (o->m_5 && o->m_mass > 0.0001f)
                    continue;
                c_Matrix m = o->m_do->m_nod->GetMat();
                c_Vector3 p = s->m_pos;
                c_Vector3 w = PHS_MulCoord(o->m_center, m);
                c_Vector3 d;
                d.x = w.x - p.x;
                d.y = w.y - p.y;
                d.z = w.z - p.z;
                if (d.z * d.z + d.y * d.y + d.x * d.x <= s->m_r * s->m_r + (s->m_r * 2.0f + o->m_radius) * o->m_radius)
                    return 1;
            }
        }
    }
    return 0;
}

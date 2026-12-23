// logs.dll: physics engine, octree cell of an object after it was moved.
#include "log_phs.h"

int PHS_CellOf(c_Vector3 *a, c_Vector3 *b, c_Vector3 *lo, c_Vector3 *hi); // 0x100acd30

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

inline void Link(c_PHS_cell *c, c_PHS_obj *o)
{
    o->m_prev = 0;
    o->m_next = c->m_first;
    if (c->m_first)
        c->m_first->m_prev = o;
    c->m_first = o;
    o->m_cell = c;
}

// Puts an object (and its children) into the list of the cell it is in now and removes cells that became empty.
// STUB: LOGS 0x100b3130 register and spill of the old cell in the pruning loop; tail merge of two switch cases
void fs_world::Relist(c_PHS_obj *o)
{
    int i;
    if (m_depth <= 0)
        return;
    for (i = 0; i < o->m_nChild; i++)
        Relist(o->m_child[i]);
    c_Vector3 lo, hi, a, b;
    c_Vector3 c = PHS_MulCoordP(o->m_center, o->m_do->m_nod->GetMat());
    lo.x = m_box.x0;
    lo.y = m_box.y0;
    lo.z = m_box.z0;
    hi.x = m_box.x1;
    hi.y = m_box.y1;
    hi.z = m_box.z1;
    a.x = c.x - o->m_radius;
    a.y = c.y - o->m_radius;
    a.z = c.z - o->m_radius;
    b.x = c.x + o->m_radius;
    b.y = c.y + o->m_radius;
    b.z = c.z + o->m_radius;
    if (a.x <= hi.x && b.x >= lo.x && a.y <= hi.y && b.y >= lo.y && a.z <= hi.z && b.z >= lo.z) {
        c_PHS_cell *cell = m_root;
        for (unsigned int j = 1; j < m_depth; j++) {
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
            cell = cell->Add(k);
        }
    found:
        if (!o->m_cell) {
            if (m_outside == o)
                m_outside = o->m_next;
            if (o->m_prev)
                o->m_prev->m_next = o->m_next;
            if (o->m_next)
                o->m_next->m_prev = o->m_prev;
            Link(cell, o);
        } else if (cell != o->m_cell) {
            c_PHS_cell *old = o->m_cell;
            o->m_cell->Unlink(o);
            Link(cell, o);
            c_PHS_cell *p = old->m_parent;
            while (p) {
                if (old->m_first)
                    break;
                for (i = 0; i < 8; i++)
                    if (old->ChildM(i))
                        break;
                if (i < 8)
                    break;
                for (i = 0; i < 8; i++)
                    if (p->ChildM(i) == old)
                        break;
                old = p;
                old->Remove(i);
                p = old->m_parent;
            }
        }
    } else if (o->m_cell) {
        o->m_cell->Unlink(o);
        o->m_prev = 0;
        o->m_next = m_outside;
        if (m_outside)
            m_outside->m_prev = o;
        m_outside = o;
        o->m_cell = 0;
    }
}

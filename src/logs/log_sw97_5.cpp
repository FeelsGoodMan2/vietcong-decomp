// logs.dll: physics engine, is any face of the world or of a heavy object within a sphere.
#include "log_phs.h"

int PHS_CellOf(c_Vector3 *a, c_Vector3 *b, c_Vector3 *lo, c_Vector3 *hi); // 0x100acd30

// the world object; the name is the one the callers in log_sw17_1.cpp use
class c_PHS_engine : public fs_world {
public:
    int M_100d53a0(s_sphere *s, float r); // 0x100d53a0
    int M_100d5990(c_PHS_cell *c, s_sphere *s, float r); // 0x100d5990
};

static inline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline c_Vector3 Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline c_Vector3 Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

static inline float LenSq(const c_Vector3 &a) { return a.x * a.x + a.y * a.y + a.z * a.z; }

// STUB: LOGS 0x100d53a0 x87 sum order and switch tail (emutest WEAK, reread)
int c_PHS_engine::M_100d53a0(s_sphere *s, float r)
{
    if (m_depth > 0) {
        c_Vector3 lo, hi, a, b;
        lo.x = m_box.x0;
        lo.y = m_box.y0;
        lo.z = m_box.z0;
        hi.x = m_box.x1;
        hi.y = m_box.y1;
        hi.z = m_box.z1;
        a.x = s->m_pos.x - r;
        a.y = s->m_pos.y - r;
        a.z = s->m_pos.z - r;
        b.x = s->m_pos.x + r;
        b.y = s->m_pos.y + r;
        b.z = s->m_pos.z + r;
        if (a.x <= hi.x && b.x >= lo.x && a.y <= hi.y && b.y >= lo.y && a.z <= hi.z && b.z >= lo.z) {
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
                c_PHS_cell *next = cell->Child(k);
                if (!next)
                    break;
                cell = next;
            }
found:
            if (M_100d5990(cell, s, r))
                return 1;
            for (c_PHS_cell **p = &cell->m_parent; *p; p = &(*p)->m_parent) {
                for (c_PHS_obj *o = (*p)->m_first; o; o = o->m_next) {
                    if (!(o->m_flags & 1) && !o->m_5 && o->m_mass < 0.00001f) {
                        c_Matrix m = o->m_do->m_nod->GetMat();
                        c_Vector3 c = PHS_MulCoord(o->m_center, m);
                        c_Vector3 d = Sub(c, s->m_pos);
                        if (LenSq(d) <= (r + r + o->m_radius) * o->m_radius + r * r
                            && SphereHitsFaces(o, s, r) == true)
                            return 1;
                    }
                }
            }
        }
    }
    return 0;
}

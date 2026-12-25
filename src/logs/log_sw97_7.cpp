// logs.dll: physics engine, objects within a box (given by two corners).
#include "log_phs.h"

typedef unsigned long ulong;

int PHS_CellOf(c_Vector3 *a, c_Vector3 *b, c_Vector3 *lo, c_Vector3 *hi); // 0x100acd30

struct s_NOD;
bool LOG_100dcae0(c_Vector3 *min1, c_Vector3 *max1, c_Vector3 *min2, c_Vector3 *max2); // 0x100dcae0

// the world object; the name is the one the callers in log_sw17_1.cpp use
class c_PHS_engine : public fs_world {
public:
    ulong M_100d4210(c_Vector3 *a, c_Vector3 *b, s_NOD **out, ulong n, ulong f); // 0x100d4210
    ulong M_100d4820(c_PHS_cell *c, c_Vector3 *a, c_Vector3 *b, s_NOD **out, ulong n, ulong f); // 0x100d4820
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

// STUB: LOGS 0x100d4210 x87 sum order in point*matrix (aligned diff otherwise equal; emutest WEAK)
ulong c_PHS_engine::M_100d4210(c_Vector3 *pa, c_Vector3 *pb, s_NOD **out, ulong n, ulong f)
{
    if (m_depth > 0) {
        c_Vector3 lo, hi, a, b;
        a = *pa;
        b = *pb;
        lo.x = m_box.x0;
        lo.y = m_box.y0;
        lo.z = m_box.z0;
        hi.x = m_box.x1;
        hi.y = m_box.y1;
        hi.z = m_box.z1;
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
            ulong num = M_100d4820(cell, pa, pb, out, n, f);
            if (num >= n)
                return num;
            for (c_PHS_cell **p = &cell->m_parent; *p; p = &(*p)->m_parent) {
                for (c_PHS_obj *o = (*p)->m_first; o; o = o->m_next) {
                    c_Matrix m = o->m_do->m_nod->GetMat();
                    c_Vector3 c = PHS_MulCoord(o->m_centerAll, m);
                    c_Vector3 mn, mx;
                    mn.x = c.x - o->m_radiusAll;
                    mn.y = c.y - o->m_radiusAll;
                    mn.z = c.z - o->m_radiusAll;
                    mx.x = c.x + o->m_radiusAll;
                    mx.y = c.y + o->m_radiusAll;
                    mx.z = c.z + o->m_radiusAll;
                    if (f & 4) {
                        if (o->m_mass > 0.0001f)
                            continue;
                    } else if (f & 2) {
                        if (!(o->m_flags & 0x10))
                            continue;
                    } else {
                        if (!(o->m_mass > 0.0001f) && (f & 1))
                            continue;
                    }
                    if (LOG_100dcae0(pa, pb, &mn, &mx) == true) {
                        out[num] = (s_NOD *)o->m_do->m_4;
                        num++;
                        if (num >= n)
                            return num;
                    }
                }
            }
            return num;
        }
    }
    return 0;
}

// Swarm 55: spline point insert.
#include <windows.h>

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};

class c_SPL_curve {
public:
    c_SPL_curve(unsigned int n);                    // 0x1001fee0

    c_Vector3 m_00, m_0c, m_18, m_24;
    int m_30;
    int _34[3];
};

void GAM_MoveMemBack(void *dst, const void *src, unsigned int n);  // 0x100231e0

struct s_SPL_arrA {
    c_SPL_curve **m_00;
    unsigned int m_04;
    unsigned int m_08;

    int Resize(unsigned int n, int keep);           // 0x10019990
    int Insert(unsigned int i, c_SPL_curve *const &e)
    {
        if (i > m_08)
            return 0;
        if (m_08 >= m_04)
            if (!Resize(m_04 + 0x40, 1))
                return 0;
        GAM_MoveMemBack(m_00 + i + 1, m_00 + i, (m_08 - i) * 4);
        m_00[i] = e;
        return ++m_08;
    }
    __forceinline int InsertI(unsigned int i, c_SPL_curve *const &e)
    {
        if (i > m_08)
            return 0;
        if (m_08 >= m_04) {
            unsigned int n = m_04 + 0x40;
            if (n != m_04) {
                c_SPL_curve **p;
                if (n) {
                    p = (c_SPL_curve **)operator new(n * 4 + 4);
                    if (!p)
                        return 0;
                    int c = n < m_04 ? n : m_04;
                    for (int k = 0; k < c; k++)
                        p[k] = m_00[k];
                    if (m_08 > n)
                        m_08 = n;
                } else {
                    p = 0;
                }
                operator delete(m_00);
                m_04 = n;
                m_00 = p;
            }
        }
        GAM_MoveMemBack(m_00 + i + 1, m_00 + i, (m_08 - i) * 4);
        m_00[i] = e;
        return ++m_08;
    }
};

class c_ED_idList {
public:
    int Insert(unsigned int i, c_Vector3 *p, c_Vector3 *tan);
    int AddPoint(c_Vector3 *p, c_Vector3 *tan);     // 0x100215b0

    unsigned int m_00;              // +0x00
    s_SPL_arrA m_04;                // +0x04
};

// STUB: GAME 0x10021090 block layout of the head cases
int c_ED_idList::Insert(unsigned int i, c_Vector3 *p, c_Vector3 *tan)
{
    if (i > m_00)
        return 0;
    int res;
    if (i == 0) {
        if (m_04.m_08 == 0) {
            c_SPL_curve *s = new c_SPL_curve(0x40);
            s->m_00 = *p;
            s->m_0c = tan ? *tan : c_Vector3(0.0f, 0.0f, 0.0f);
            res = m_04.Insert(0, s) != 0;
        } else if (m_04.m_08 == 1 && m_00 == 1) {
            m_04.m_00[0]->m_18 = m_04.m_00[0]->m_00;
            m_04.m_00[0]->m_24 = m_04.m_00[0]->m_0c;
            m_04.m_00[0]->m_00 = *p;
            m_04.m_00[0]->m_0c = tan ? *tan : c_Vector3(0.0f, 0.0f, 0.0f);
            m_04.m_00[0]->m_30 = 0;
            res = 1;
        } else {
            c_SPL_curve *s = new c_SPL_curve(0x40);
            s->m_00 = *p;
            s->m_0c = tan ? *tan : c_Vector3(0.0f, 0.0f, 0.0f);
            s->m_18 = m_04.m_00[0]->m_00;
            s->m_24 = m_04.m_00[0]->m_0c;
            res = m_04.Insert(0, s) != 0;
        }
    } else {
        if (i == m_00) {
            AddPoint(p, tan);
            return 1;
        }
        c_SPL_curve *s = new c_SPL_curve(0x40);
        s->m_00 = m_04.m_00[i - 1]->m_00;
        s->m_0c = m_04.m_00[i - 1]->m_0c;
        s->m_18 = *p;
        s->m_24 = tan ? *tan : c_Vector3(0.0f, 0.0f, 0.0f);
        m_04.m_00[i - 1]->m_00 = *p;
        m_04.m_00[i - 1]->m_0c = *tan;
        m_04.m_00[i - 1]->m_30 = 0;
        res = m_04.InsertI(i - 1, s) != 0;
    }
    m_00++;
    return res;
}

// Swarm 7, part 5: undo of instance matrices.
#include <windows.h>
#include <string.h>

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

class c_ED_inst7 {
public:
    c_ED_inst7 *m_0;
    unsigned int m_4;
    int **m_8;
    int _c[20];
    void *m_5c;
    int m_60;
    int m_64;
    void *m_68;
    void Release(int *c);                           // 0x10042730
    void Touch()
    {
        for (unsigned int i = 0; i < m_4; i++)
            *m_8[i] |= 4;
    }
    void Add(int *c);                               // 0x10083e30
    void ReleaseI(int *c)
    {
        if (c) {
            unsigned int i;
            for (i = 0; i < m_4; i++)
                if (m_8[i] == c)
                    break;
            m_4--;
            m_8[i] = m_8[m_4];
        }
        if (--m_60 == 0) {
            if (m_0)
                m_0->Release(&m_64);
            GFREE(m_8);
            GFREE(m_68);
            GFREE(m_5c);
            c_ED_inst7 *t = this;
            if (t)
                HeapFree(g_1077774c, 0, t);
        }
    }
};
struct s_ED_nod7 { int _0; c_ED_inst7 *m_4; int _8[24]; unsigned int m_68; s_ED_nod7 **m_6c; s_ED_nod7 *m_70; int _74[5]; int m_88; void *m_8c; void *m_90; };
extern char *g_106a2c4c;
extern int g_10253270;

// FUNCTION: GAME 0x1008a8d0
void ED_InstRestore(s_ED_nod7 *e)
{
    if (e->m_88) {
        memcpy(e->m_4->m_5c, g_106a2c4c + g_10253270, 0x24);
        g_10253270 += 0x24;
        c_ED_inst7 *h = *(c_ED_inst7 **)(g_106a2c4c + g_10253270);
        c_ED_inst7 *t = e->m_4;
        if (t->m_0)
            t->m_0->ReleaseI(&t->m_64);
        t->m_0 = h;
        if (h)
            h->Add(&t->m_64);
        g_10253270 += 4;
        e->m_4->m_64 |= 0xc;
        e->m_4->Touch();
    }
    for (unsigned int j = 0; j < e->m_68; j++)
        ED_InstRestore(e->m_6c[j]);
}

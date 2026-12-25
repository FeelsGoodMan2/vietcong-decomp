// logs.dll: lightmap generator (LMG), neighbour lists of the cells.
#include <windows.h>
#include <string.h>

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct s_LM_arr2 {
    void **m_p;                 // +0x00
    unsigned int m_n;           // +0x04
    void Add(void *e); // 0x10072800
    __forceinline void AddI(void *e)
    {
        unsigned int n = m_n + 1;
        void **a = (void **)BES_Alloc(n * 4);
        if (m_n) {
            memcpy(a, m_p, m_n * 4);
            BES_FREE(m_p);
        }
        a[m_n] = e;
        m_n = n;
        m_p = a;
    }
};

struct s_LM_cell {
    s_LM_arr2 m_arr[6];         // +0x00  neighbours: -x, +x, -y, +y, -z, +z (in pairs)
};

int LOG_1006fe70(s_LM_cell *a, s_LM_cell *b, unsigned char axis); // 0x1006fe70

#define CELL(k, i) ((s_LM_cell *)p->m_arr[k].m_p[i])

// FUNCTION: LOGS 0x1006ff20
void LOG_1006ff20(s_LM_cell *a, s_LM_cell *p, unsigned char axis)
{
    unsigned int i;
    if (axis & 1) {
        for (i = 0; i < p->m_arr[0].m_n; i++) {
            if (LOG_1006fe70(a, CELL(0, i), axis)) {
                CELL(0, i)->m_arr[1].AddI(a);
                a->m_arr[0].AddI(CELL(0, i));
            }
        }
    }
    if (axis & 2) {
        for (i = 0; i < p->m_arr[1].m_n; i++) {
            if (LOG_1006fe70(a, CELL(1, i), axis)) {
                CELL(1, i)->m_arr[0].AddI(a);
                a->m_arr[1].AddI(CELL(1, i));
            }
        }
    }
    if (axis & 4) {
        for (i = 0; i < p->m_arr[2].m_n; i++) {
            if (LOG_1006fe70(a, CELL(2, i), axis)) {
                CELL(2, i)->m_arr[3].AddI(a);
                a->m_arr[2].AddI(CELL(2, i));
            }
        }
    }
    if (axis & 8) {
        for (i = 0; i < p->m_arr[3].m_n; i++) {
            if (LOG_1006fe70(a, CELL(3, i), axis)) {
                CELL(3, i)->m_arr[2].AddI(a);
                a->m_arr[3].AddI(CELL(3, i));
            }
        }
    }
    if (axis & 0x10) {
        for (i = 0; i < p->m_arr[4].m_n; i++) {
            if (LOG_1006fe70(a, CELL(4, i), axis)) {
                CELL(4, i)->m_arr[5].AddI(a);
                a->m_arr[4].Add(CELL(4, i));
            }
        }
    }
    if (axis & 0x20) {
        for (i = 0; i < p->m_arr[5].m_n; i++) {
            if (LOG_1006fe70(a, CELL(5, i), axis)) {
                CELL(5, i)->m_arr[4].Add(a);
                a->m_arr[5].Add(CELL(5, i));
            }
        }
    }
}

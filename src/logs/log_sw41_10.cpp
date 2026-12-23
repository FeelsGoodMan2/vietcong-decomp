// logs.dll: freeing of the two texture / animation pointer tables.
#include <windows.h>

typedef unsigned int uint;
typedef unsigned long ulong;

extern HANDLE g_110cb9f0;
extern ulong g_10ff8784;

struct s_AnimData {
    int _00[0x48 / 4];
    ulong m_48;                 // +0x48
    int _4c[6];
    void *m_64;                 // +0x64
};

struct s_AnimRec {
    void *m_0;                  // +0x00
    int _04[19];
    s_AnimData *m_50;           // +0x50
};

struct s_SndRec {
    int _00[10];
    void *m_28;                 // +0x28
    void Release()
    {
        if (m_28) {
            HeapFree(g_110cb9f0, 0, m_28);
            m_28 = 0;
        }
        s_SndRec *t = this;
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
};


#define LOG_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

// FUNCTION: LOGS 0x101116e0
void LOG_101116e0(s_AnimRec **a, uint na, s_SndRec **b, uint nb)
{
    if (b) {
        s_SndRec **q = b;
        uint n = nb + 1;
        do {
            if (*q) {
                s_SndRec *s = *q;
                s->Release();
            }
            q++;
        } while (--n);
        HeapFree(g_110cb9f0, 0, b);
    }
    if (a) {
        s_AnimRec **q = a;
        uint n = na + 1;
        do {
            if (*q) {
                s_AnimRec *s = *q;
                if (s->m_50) {
                    LOG_FREE(s->m_50->m_64);
                    g_10ff8784 -= s->m_50->m_48;
                    LOG_FREE(s->m_50);
                    s->m_50 = 0;
                }
                LOG_FREE(s->m_0);
                if (s)
                    HeapFree(g_110cb9f0, 0, s);
            }
            q++;
        } while (--n);
        HeapFree(g_110cb9f0, 0, a);
    }
}

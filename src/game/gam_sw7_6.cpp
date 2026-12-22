// Swarm 7, part 6: scene reset after instance undo.
#include <windows.h>
#include <string.h>

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }
__declspec(dllimport) void COM_message(char *fmt, ...);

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
    
};
struct s_ED_nod7 { int _0; c_ED_inst7 *m_4; int _8[24]; unsigned int m_68; s_ED_nod7 **m_6c; s_ED_nod7 *m_70; int _74[5]; int m_88; void *m_8c; void *m_90; };
extern char *g_106a2c4c;
extern int g_10253270;
extern s_ED_nod7 *g_1022fc90;
extern int g_1054cab8;
extern int g_1022db34;
class c_PHS_do;
class c_COM_BURN_obj;
__declspec(dllimport) void PHS_DO_Release(c_PHS_do *p, int a);
__declspec(dllimport) void COM_BURNOBJ_Release(c_COM_BURN_obj *p);
void ED_1008be50(s_ED_nod7 *a, s_ED_nod7 *b, int c); // 0x1008be50
void ED_1008abb0(s_ED_nod7 *e);                     // 0x1008abb0
void ED_1008ab50(s_ED_nod7 *e);                     // 0x1008ab50
void ED_InstRestore(s_ED_nod7 *e);                  // 0x1008a8d0
inline void ED_InstRestoreI(s_ED_nod7 *e)
{
    if (e->m_88) {
        memcpy(e->m_4->m_5c, g_106a2c4c + g_10253270, 0x24);
        g_10253270 += 0x24;
        c_ED_inst7 *h = *(c_ED_inst7 **)(g_106a2c4c + g_10253270);
        c_ED_inst7 *t = e->m_4;
        if (t->m_0)
            t->m_0->Release(&t->m_64);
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

// FUNCTION: GAME 0x1008abf0
void ED_SceneUndoEnd()
{
    s_ED_nod7 *n = g_1022fc90;
    if (n) {
        unsigned int i;
        if (n->m_70 != n)
            ED_1008be50(n, n, 0);
        for (i = 0; i < n->m_68; i++)
            ED_1008abb0(n->m_6c[i]);
        n = g_1022fc90;
        if (n->m_8c) {
            PHS_DO_Release((c_PHS_do *)n->m_8c, 0);
            n->m_8c = 0;
        }
        if (n->m_90) {
            COM_BURNOBJ_Release((c_COM_BURN_obj *)n->m_90);
            n->m_90 = 0;
        }
        for (i = 0; i < n->m_68; i++)
            ED_1008ab50(n->m_6c[i]);
    }
    if (g_106a2c4c) {
        if (g_1022fc90) {
            ED_InstRestoreI(g_1022fc90);
            if (g_1054cab8 != g_10253270)
                COM_message("ED_BES_PHS_restore failed [ %d / %d ]", g_10253270, g_1054cab8);
        }
        GFREE(g_106a2c4c);
    }
    g_1054cab8 = 0;
    g_1022db34 = 0;
    g_10253270 = 0;
}

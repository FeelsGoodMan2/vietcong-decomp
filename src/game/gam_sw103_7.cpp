// Editor/scene: the commands of an entity slot that the game itself sends.
#include <windows.h>

struct s_NOD;
struct s_GAM_mat44 { float m[4][4]; };
struct s_GAM_rayQ;
class c_Matrix;
class c_POS;
class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();                         // 0x10032ee0
    void SetParent(c_GAM_wnode *p);                 // 0x10042600
};
struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode *m_4;
    int _08[0x14];
    unsigned int m_58;
    int _5c[8];
    int m_7c;                                       // type
};

s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);      // 0x10033250
s_GAM_mat44 ED_MatInv(const s_GAM_mat44 &m);        // 0x1003a7d0
int ED_NodeIsHidden(s_NOD *n);                      // 0x100430b0
int GAM_TreeAny(s_NOD *n);                          // 0x10043280

__declspec(dllimport) int BES_NOD_Is_Child(s_NOD *a, s_NOD *b);
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m);

extern HANDLE g_1077774c;
extern int g_106abb84;

struct s_ED_slot {
    char *m_0;                                      // name
    void *m_4;                                      // bounding box
    s_NOD *m_8;

    ~s_ED_slot()
    {
        if (m_4) {
            HeapFree(g_1077774c, 0, m_4);
            m_4 = 0;
        }
        if (m_0) {
            HeapFree(g_1077774c, 0, m_0);
            m_0 = 0;
        }
        if (m_8) {
            BES_NOD_SetParent(m_8, 0);
            BES_ReleaseNOD(m_8);
        }
    }
    void Init();                                    // 0x100428d0
    void Query(s_GAM_rayQ *q);                      // 0x10043b10
    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
};

// The original handles more ids. All of them come from the editor only, so they do nothing here:
//   3..0xa, 0xc, 0xf..0x11   move, turn and scale of the selection
//   0x32, 0x33, 0x35, 0x66   drawing of the node, of its bounding box, and the marking by a rectangle
// Any id it does not know prints "c_ED_entity::Command: unknown type".
// Before the command it also calls 0x1003ac70 while g_1054dac4 == 0. That only records the undo step.
// STUB: GAME 0x1003ba50 game commands only: 0x0b 0x34 0x63 0x65
void s_ED_slot::Prop(int a, s_NOD *e, void *data)
{
    if (a != 0x63 && !g_106abb84 && m_8) {
        if (m_8->m_58 & 0x10)
            return;
        if (e) {
            if (ED_NodeIsHidden(e))
                return;
            if (e->m_58 & 0x10)
                return;
        }
        if (!GAM_TreeAny(m_8))
            return;
    }
    if (m_8->m_7c == 0x11 && a != 0x63)
        return;

    switch (a) {
    case 0xb: {                                     // set the position: data is float[3]
        s_NOD *n = e ? e : m_8;
        struct s_pos { int _00[0x17]; float *m_5c; int _60; int m_64; } *p = (s_pos *)n->m_4;
        float *v = (float *)data;
        p->m_5c[0] = v[0];
        p->m_5c[1] = v[1];
        p->m_5c[2] = v[2];
        p->m_64 |= 4;
        Init();
        return;
    }
    case 0x34: {                                    // hang under the node data, the place in the world stays
        s_NOD *par = (s_NOD *)data;
        s_GAM_mat44 m;
        if (m_8 == par)
            return;
        if (m_8->m_4 == par->m_4)
            return;
        if (BES_NOD_Is_Child(m_8, par))
            return;
        if (par->m_4) {
            s_GAM_mat44 c = m_8->m_4->GetWorld();
            m = GAM_MatMul(ED_MatInv(par->m_4->GetWorld()), c);
        } else
            m = m_8->m_4->GetWorld();
        BES_NOD_SetParent(m_8, par);
        m_8->m_4->SetParent(par->m_4);
        BES_POS_FillMoveFromMatrix((c_POS *)m_8->m_4, (c_Matrix *)&m);
        return;
    }
    case 0x63:                                      // delete the slot
        if (data)
            return;
        delete this;
        return;
    case 0x65:                                      // ray test
        Query((s_GAM_rayQ *)data);
        return;
    default:
        return;
    }
}

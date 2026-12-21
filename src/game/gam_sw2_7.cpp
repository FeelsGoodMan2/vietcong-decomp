// Swarm part 2/7: object instances of a duplicated node.
#include <windows.h>

struct s_NOD;
class c_PHS_do;
class c_COM_BURN_obj;
struct I3D_obj;
__declspec(dllimport) I3D_obj *BES_CreateI3DObject_Instance(I3D_obj *o, s_NOD *n);
__declspec(dllimport) c_COM_BURN_obj *COM_BURNOBJ_Duplicate(c_COM_BURN_obj *o, s_NOD *n);
__declspec(dllimport) void COM_BURNOBJ_SetFromOther(c_COM_BURN_obj *a, c_COM_BURN_obj *b);

struct I3D_list { int m_0; int m_4; int m_8; I3D_obj **m_c; int m_10; float m_14; };
struct I3D_obj { int m_0; unsigned char m_4; char _5[15]; int m_14; I3D_list *m_18; };
struct s_NOD {
    int _00[22];
    unsigned char m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70;
    s_NOD *m_74;
    int _78;
    int m_7c;
    I3D_obj *m_80;
    int _84[3];
    c_COM_BURN_obj *m_90;
};
void ED_InitDyn(s_NOD *n, s_NOD *parent, c_PHS_do *owner, int stat, int e, int noCol); // 0x1008a4d0
void ED_InstanceLods(s_NOD *n, I3D_obj **list, int *num); // 0x1008bc20

// FUNCTION: GAME 0x1008bc80
void ED_InstanceObj(s_NOD *n, s_NOD *src, int dyn, c_PHS_do *owner)
{
    if (n->m_7c == 1) {
        I3D_obj *o = BES_CreateI3DObject_Instance(n->m_74->m_80, n);
        n->m_80 = o;
        if (o->m_14 == 1) {
            I3D_list *l = o->m_18;
            l->m_14 = 1.0f;
            if (l->m_4) {
                I3D_obj **list = l->m_c;
                int num = 1;
                for (unsigned int i = 0; i < n->m_68; i++) {
                    if (n->m_6c[i]->m_58 & 0x20) {
                        s_NOD *k = n->m_6c[i];
                        k->m_80 = BES_CreateI3DObject_Instance(k->m_74->m_80, k);
                        list[num] = k->m_80;
                        num++;
                        ED_InstanceLods(k, list, &num);
                        break;
                    }
                }
            }
        }
        if (dyn && (o->m_4 & 8))
            ED_InitDyn(n, src, owner, 0, 0, 0);
        if (n->m_74->m_90) {
            n->m_90 = COM_BURNOBJ_Duplicate(n->m_74->m_90, n);
            if (src->m_90)
                COM_BURNOBJ_SetFromOther(n->m_90, src->m_90);
        }
    }
}

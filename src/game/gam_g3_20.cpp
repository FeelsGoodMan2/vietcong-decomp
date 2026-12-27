// Group 20 (TODO_3): final function of TODO_3.txt — c_ED_undo::Undo (0x10062d70, 3463 B).
#include <windows.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};

struct s_ED_rotPair20 {
    c_Vector3 center;
    c_Vector3 angles;
};

struct s_NOD {
    char _00[0x50];
    int m_50;
    int m_54;
    char _58[0x10];
    unsigned int m_68;
    s_NOD **m_6c;
    char _70[0x10];
    unsigned short m_80;
};

struct s_ED_slot {
    int _00[2];
    s_NOD *m_8;

    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
};

struct s_ED_sel {
    int m_0;
    s_NOD *m_4;
};

class c_ED_ent_list {
public:
    void PropV06(const c_Vector3 *v);               // 0x10044b10
    void PropV10(const c_Vector3 *v);               // 0x10044ea0
    void PropV11(const c_Vector3 *v);               // 0x10045230
    void PropV08(const c_Vector3 *a, const c_Vector3 *b); // 0x100455c0
    void PropV09(const c_Vector3 *a, const c_Vector3 *b); // 0x10045960
    void PropV0a(c_Vector3 v);                      // 0x10045d00
    void PropV0f(const c_Vector3 *v);               // 0x10046110
    void SetBesFlags(unsigned int f);               // 0x10047760
    void Detach(s_NOD *n);                          // 0x10047890
    void Add(s_ED_sel *s);                          // 0x1004ac10
    void Remove(s_ED_sel *s);                       // 0x1004aea0
};

struct s_ED_cmd {
    unsigned int m_size;
    s_ED_cmd *m_next;
    s_ED_cmd *m_prev;
    unsigned int m_type;
    int m_groupId;
    int m_data[8];
};

class c_ED_undo {
public:
    unsigned int m_flags;
    int _04[3];
    s_ED_cmd *m_undoHead;
    s_ED_cmd *m_undoTail;
    s_ED_cmd *m_redoHead;

    void Append(s_ED_cmd *e);                       // 0x1005fe50
    void Undo();
};

__declspec(dllimport) int COM_WP_AddRemoveWay(short, short, int);

s_NOD *GAM_TreeFind(s_NOD *n, int a, int b);        // 0x100432d0
unsigned long ED_OBJ_Insert(char *name, unsigned long f, int placeAhead); // 0x1004e1c0

extern int g_1022cb18[2][23];
extern c_ED_ent_list g_1022fc70;
extern s_ED_slot **g_1022fc94;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern int g_1054dac4;
extern c_ED_undo g_1054eee8;
extern HANDLE g_1077774c;

static inline s_NOD *ED_FindSub20(unsigned int slotId, int a, int b)
{
    s_ED_slot *sl = g_1022fc94[slotId];
    if (!sl || !sl->m_8)
        return 0;
    s_NOD *r = sl->m_8;
    if (r->m_50 == a && r->m_54 == b)
        return r;
    for (unsigned int i = 0; i < r->m_68; i++) {
        if (r->m_6c[i]) {
            s_NOD *f = GAM_TreeFind(r->m_6c[i], a, b);
            if (f)
                return f;
        }
    }
    return 0;
}

static inline void ED_DeleteSlot20(unsigned int slotId)
{
    if (g_1022fc94[slotId]->m_8)
        g_1022fc70.Detach(g_1022fc94[slotId]->m_8);
    g_1022fc94[slotId]->Prop(0x63, 0, 0);
    g_1022fc94[slotId] = 0;
}

// STUB: GAME 0x10062d70 20.3% frame 0x94 vs 0x114 (inlined vector neg temps and register choice)
void c_ED_undo::Undo()
{
    if (!m_undoTail)
        return;

    g_1054dac4++;
    int gid = m_undoTail->m_groupId;
    int canExec = 1;
    c_Vector3 v;
    s_ED_rotPair20 rp;
    s_ED_sel sel;
    s_ED_cmd *lastSingle;

    while (1) {
        s_ED_cmd *c = m_undoTail;
        if (c->m_type == 1 || c->m_type == 8)
            break;

        if (canExec) {
            switch (c->m_type) {
            case 0x02:
            case 0x28:
            case 0x29:
            case 0x2a:
            case 0x2b:
            case 0x2c:
            case 0x2d:
            case 0x2e:
            case 0x30:
                ED_DeleteSlot20(c->m_data[0]);
                break;
            case 0x6c:
                ED_OBJ_Insert((char *)&c->m_data[1], c->m_data[0], 0);
                g_1022fca0 = 0;
                break;
            case 0x32:
                {
                    unsigned int mask = (unsigned int)c->m_data[0];
                    for (int k = 0; k < 23; k++)
                        g_1022cb18[1][k] = g_1022cb18[0][k] = (1 << k) & mask;
                }
                break;
            case 0x44:
                g_1022fc70.SetBesFlags(c->m_data[0]);
                break;
            case 0x14:
                {
                    c_Vector3 *p = (c_Vector3 *)&c->m_data[0];
                    c_Vector3 neg;
                    neg.x = -p->x;
                    neg.y = -p->y;
                    neg.z = -p->z;
                    g_1022fc70.PropV0a(neg);
                }
                break;
            case 0x15:
                {
                    c_Vector3 *p = (c_Vector3 *)&c->m_data[0];
                    c_Vector3 neg;
                    neg.x = -p->x;
                    neg.y = -p->y;
                    neg.z = -p->z;
                    g_1022fc70.PropV06(&neg);
                }
                break;
            case 0x13:
                {
                    c_Vector3 *cen = (c_Vector3 *)&c->m_data[0];
                    c_Vector3 *ang = (c_Vector3 *)&c->m_data[3];
                    c_Vector3 neg;
                    neg.x = -ang->x;
                    neg.y = -ang->y;
                    neg.z = -ang->z;
                    g_1022fc70.PropV08(cen, &neg);
                }
                break;
            case 0x6b:
                {
                    c_Vector3 *cen = (c_Vector3 *)&c->m_data[0];
                    c_Vector3 *ang = (c_Vector3 *)&c->m_data[3];
                    c_Vector3 neg;
                    neg.x = -ang->x;
                    neg.y = -ang->y;
                    neg.z = -ang->z;
                    g_1022fc70.PropV09(cen, &neg);
                }
                break;
            case 0x16:
                {
                    c_Vector3 *p = (c_Vector3 *)&c->m_data[0];
                    c_Vector3 inv;
                    inv.x = 1.0f / p->x;
                    inv.y = 1.0f / p->y;
                    inv.z = 1.0f / p->z;
                    g_1022fc70.PropV0f(&inv);
                }
                break;
            case 0x1d:
                if (g_1022fca0) {
                    unsigned int slotId = c->m_data[0];
                    s_NOD *a = g_1022fc9c[0].m_4 ? g_1022fc9c[0].m_4 : g_1022fc94[g_1022fc9c[0].m_0]->m_8;
                    s_NOD *b = g_1022fc94[slotId]->m_8;
                    if (COM_WP_AddRemoveWay(a->m_80, b->m_80, 1) && !g_1054dac4) {
                        s_ED_cmd *nc = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, 0x1c);
                        nc->m_size = 0x1c;
                        nc->m_type = 0x2f;
                        nc->m_data[0] = slotId;
                        nc->m_data[1] = 1;
                        g_1054eee8.Append(nc);
                    }
                }
                break;
            case 0x2f:
                if (g_1022fca0) {
                    unsigned int slotId = c->m_data[0];
                    int dir = c->m_data[1];
                    s_NOD *a = g_1022fc9c[0].m_4 ? g_1022fc9c[0].m_4 : g_1022fc94[g_1022fc9c[0].m_0]->m_8;
                    s_NOD *b = g_1022fc94[slotId]->m_8;
                    if (COM_WP_AddRemoveWay(a->m_80, b->m_80, dir) && !g_1054dac4) {
                        s_ED_cmd *nc = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, 0x1c);
                        nc->m_size = 0x1c;
                        nc->m_type = 0x2f;
                        nc->m_data[0] = slotId;
                        nc->m_data[1] = dir;
                        g_1054eee8.Append(nc);
                    }
                }
                break;
            case 0x0c:
                lastSingle = c;
                {
                    c_Vector3 *p = (c_Vector3 *)&c->m_data[1];
                    v.x = -p->x;
                    v.y = -p->y;
                    v.z = -p->z;
                    g_1022fc94[c->m_data[0]]->Prop(0xa, 0, &v);
                }
                break;
            case 0x0d:
                {
                    s_ED_slot *sl = g_1022fc94[c->m_data[0]];
                    s_NOD *sub = (sl && sl->m_8) ? GAM_TreeFind(sl->m_8, c->m_data[1], c->m_data[2]) : 0;
                    c_Vector3 *p = (c_Vector3 *)&c->m_data[3];
                    v.x = -p->x;
                    v.y = -p->y;
                    v.z = -p->z;
                    g_1022fc94[lastSingle->m_data[0]]->Prop(0xa, sub, &v);
                }
                break;
            case 0x20:
                lastSingle = c;
                {
                    c_Vector3 *p = (c_Vector3 *)&c->m_data[1];
                    v.x = -p->x;
                    v.y = -p->y;
                    v.z = -p->z;
                    g_1022fc94[c->m_data[0]]->Prop(6, 0, &v);
                }
                break;
            case 0x55:
                {
                    c_Vector3 *p = (c_Vector3 *)&c->m_data[0];
                    c_Vector3 neg;
                    neg.x = -p->x;
                    neg.y = -p->y;
                    neg.z = -p->z;
                    g_1022fc70.PropV10(&neg);
                }
                break;
            case 0x56:
                {
                    c_Vector3 *p = (c_Vector3 *)&c->m_data[0];
                    c_Vector3 neg;
                    neg.x = -p->x;
                    neg.y = -p->y;
                    neg.z = -p->z;
                    g_1022fc70.PropV11(&neg);
                }
                break;
            case 0x21:
                {
                    s_NOD *sub = ED_FindSub20(c->m_data[0], c->m_data[1], c->m_data[2]);
                    c_Vector3 *p = (c_Vector3 *)&c->m_data[3];
                    v.x = -p->x;
                    v.y = -p->y;
                    v.z = -p->z;
                    g_1022fc94[lastSingle->m_data[0]]->Prop(6, sub, &v);
                }
                break;
            case 0x22:
                {
                    s_ED_slot *sl = g_1022fc94[c->m_data[0]];
                    if (!sl) {
                        canExec = 0;
                    } else {
                        rp.center = *(c_Vector3 *)&c->m_data[1];
                        c_Vector3 *ang = (c_Vector3 *)&c->m_data[4];
                        rp.angles.x = -ang->x;
                        rp.angles.y = -ang->y;
                        rp.angles.z = -ang->z;
                        sl->Prop(8, 0, &rp);
                        canExec = 0;
                    }
                }
                break;
            case 0x23:
                {
                    s_ED_slot *sl = g_1022fc94[c->m_data[0]];
                    s_NOD *sub = sl ? ED_FindSub20(c->m_data[0], c->m_data[1], c->m_data[2]) : 0;
                    if (!sl || !sub) {
                        canExec = 0;
                    } else {
                        rp.center = *(c_Vector3 *)&c->m_data[3];
                        c_Vector3 *ang = (c_Vector3 *)&c->m_data[6];
                        rp.angles.x = -ang->x;
                        rp.angles.y = -ang->y;
                        rp.angles.z = -ang->z;
                        sl->Prop(8, sub, &rp);
                        canExec = 0;
                    }
                }
                break;
            case 0x24:
                {
                    s_ED_slot *sl = g_1022fc94[c->m_data[0]];
                    if (!sl) {
                        canExec = 0;
                    } else {
                        rp.center = *(c_Vector3 *)&c->m_data[1];
                        c_Vector3 *ang = (c_Vector3 *)&c->m_data[4];
                        rp.angles.x = -ang->x;
                        rp.angles.y = -ang->y;
                        rp.angles.z = -ang->z;
                        sl->Prop(9, 0, &rp);
                        canExec = 0;
                    }
                }
                break;
            case 0x25:
                {
                    s_ED_slot *sl = g_1022fc94[c->m_data[0]];
                    s_NOD *sub = sl ? ED_FindSub20(c->m_data[0], c->m_data[1], c->m_data[2]) : 0;
                    if (!sl || !sub) {
                        canExec = 0;
                    } else {
                        rp.center = *(c_Vector3 *)&c->m_data[3];
                        c_Vector3 *ang = (c_Vector3 *)&c->m_data[6];
                        rp.angles.x = -ang->x;
                        rp.angles.y = -ang->y;
                        rp.angles.z = -ang->z;
                        sl->Prop(9, sub, &rp);
                        canExec = 0;
                    }
                }
                break;
            case 0x10:
                lastSingle = c;
                v.x = 1.0f / v.x;
                v.y = 1.0f / v.y;
                v.z = 1.0f / v.z;
                g_1022fc94[c->m_data[0]]->Prop(0xf, 0, &v);
                break;
            case 0x11:
                {
                    s_NOD *sub = ED_FindSub20(c->m_data[0], c->m_data[1], c->m_data[2]);
                    v.x = 1.0f / v.x;
                    v.y = 1.0f / v.y;
                    v.z = 1.0f / v.z;
                    g_1022fc94[lastSingle->m_data[0]]->Prop(0xf, sub, &v);
                }
                break;
            case 0x04:
                sel.m_0 = c->m_data[0];
                sel.m_4 = 0;
                g_1022fc70.Remove(&sel);
                break;
            case 0x05:
                sel.m_0 = c->m_data[0];
                sel.m_4 = 0;
                g_1022fc70.Add(&sel);
                break;
            case 0x06:
                sel.m_0 = c->m_data[0];
                sel.m_4 = ED_FindSub20(c->m_data[0], c->m_data[1], c->m_data[2]);
                g_1022fc70.Remove(&sel);
                break;
            case 0x07:
                sel.m_0 = c->m_data[0];
                sel.m_4 = ED_FindSub20(c->m_data[0], c->m_data[1], c->m_data[2]);
                if (sel.m_4)
                    g_1022fc70.Add(&sel);
                break;
            case 0x0a:
                break;
            default:
                canExec = 0;
                break;
            }
        }

        m_undoTail->m_next = m_redoHead;
        m_redoHead = m_undoTail;
        m_undoTail = m_undoTail->m_prev;
        m_undoTail->m_next = 0;
        if (m_undoTail->m_groupId != gid)
            break;
    }

    g_1054dac4--;
    m_flags |= 3;
}

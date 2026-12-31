// Editor selection: operations on all selected entities the user may edit.
#include <windows.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct parsed_buffer_t { int _00[0x86]; };

struct s_NOD {
    int _00[0x16];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    int *m_80;
};

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) int COM_SPO_GetSectorBoundingSphere(s_NOD *n, c_Vector3 *c, float *r);
__declspec(dllimport) void COM_SPO_UpdateSectorItemsDependences(s_NOD *n, c_Vector3 *c, float *r, unsigned int num);
__declspec(dllimport) int COM_IFB_Init(parsed_buffer_t *b, char *name);
__declspec(dllimport) void COM_IFB_Release(parsed_buffer_t *b);

struct s_ED_v2 { c_Vector3 m_0, m_c; };
struct s_ED_slot {
    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
    int Clone(int a);                               // 0x1003aae0
    int _00[2];
    s_NOD *m_8;
};
struct s_ED_sel { int m_0; s_NOD *m_4; };

struct s_ED_cmd {
    int m_size;
    s_ED_cmd *m_next;
    s_ED_cmd *m_prev;
    int m_type;
    int m_time;
    int m_14;
};
extern HANDLE g_1077774c;
extern int g_1054dac4;
extern s_ED_cmd *g_1054ef00;
extern int g_1025324c;
extern s_ED_cmd *g_1054eef8;
extern s_ED_cmd *g_1054eefc;
class c_ED_cmds {
public:
    void FreeChain(s_ED_cmd *p);                    // 0x1005fe20
    void Append(s_ED_cmd *c);                       // 0x1005fe50
    unsigned int m_0;
};
extern c_ED_cmds g_1054eee8;

inline void ED_CmdFreeList(s_ED_cmd *p)
{
    if (p) {
        do {
            s_ED_cmd *n = p->m_next;
            if (p)
                HeapFree(g_1077774c, 0, p);
            p = n;
        } while (p);
    }
}
inline void ED_CmdLink(s_ED_cmd *c)
{
    c->m_time = g_1025324c;
    if (g_1054eef8) {
        g_1054eefc->m_next = c;
        c->m_prev = g_1054eefc;
        c->m_next = NULL;
        g_1054eefc = c;
    } else {
        g_1054eefc = c;
        g_1054eef8 = c;
        c->m_next = NULL;
        c->m_prev = NULL;
    }
    g_1054eee8.m_0 |= 3;
}

void ED_DeselectRootType0d();                       // 0x1003a070
void ED_DeselectLocked();                           // 0x10039fe0
void ED_SetKidFlags(s_NOD *n, int a);               // 0x100469d0
int ED_LoadSpecCam(int id, parsed_buffer_t *b, int a); // 0x10069410
int ED_LoadRespawn(int *id, parsed_buffer_t *b, int a); // 0x10068e20
int ED_LoadHelper(int a, int b, parsed_buffer_t *p, int c, int d); // 0x100689c0
void ED_RefreshA();                                 // 0x1005d420
void ED_RefreshB();                                 // 0x1005d770
void ED_RefreshC();                                 // 0x1005e560
void ED_RefreshD();                                 // 0x10070da0
void ED_RefreshE();                                 // 0x1005f2e0

extern int g_106a2bf8[4];
extern c_Vector3 g_102256e8[];
extern float g_1022c110[];
extern int g_106a1fd8;
extern HWND g_106a1e84;
extern int g_106a1e70;
extern int g_1022db38[];
extern int g_101fc400;

inline unsigned int ED_GetNodeTypeRights(unsigned int t)
{
    switch (t) {
    case 6:
        return 0xb;
    case 8:
        return 5;
    case 0xa:
        return 4;
    case 0:
    case 1:
    case 7:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x11:
    case 0x102:
        return 1;
    case 9:
    case 0x13:
    case 0x101:
    case 0x103:
    case 0x104:
    case 0x105:
    case 0x106:
        return 0xa;
    case 0x10:
        return 8;
    default:
        LG(1, "ED_GetNodeTypeRights() - unknown node type: %d", t);
        return 0;
    }
}
inline int ED_HasRights(s_NOD *n)
{
    unsigned int r = ED_GetNodeTypeRights(n->m_7c);
    return (r & 1) && g_106a2bf8[0] || (r & 2) && g_106a2bf8[1] || (r & 4) && g_106a2bf8[2] || (r & 8) && g_106a2bf8[3];
}

class c_ED_ent_list {
public:
    void Remove(s_ED_sel *s);                       // 0x1004aea0
    void PropV06(const c_Vector3 *v);               // 0x10044b10
    void PropV10(const c_Vector3 *v);               // 0x10044ea0
    void PropV11(const c_Vector3 *v);               // 0x10045230
    void PropV08(const c_Vector3 *a, const c_Vector3 *b); // 0x100455c0
    void PropV09(const c_Vector3 *a, const c_Vector3 *b); // 0x10045960
    void PropV0a(c_Vector3 v);                      // 0x10045d00
    void PropV0f(const c_Vector3 *v);               // 0x10046110
    void LinkTo(int id);                            // 0x100464a0
    void MarkSel();                                 // 0x10046a20
    void Detach(s_NOD *n);                          // 0x10047890
    void DeleteSel();                               // 0x10047b40
    void CloneSel();                                // 0x10046d10
    void RemoveId(int id)
    {
    again:
        s_ED_sel *s = m_2c;
        for (unsigned int k = 0; k < m_30; s++, k++) {
            if (s->m_0 == id) {
                m_30--;
                for (; k < m_30; k++)
                    m_2c[k] = m_2c[k + 1];
                goto again;
            }
        }
    }
    int _00[7];
    float m_1c;
    s_NOD *m_20;
    s_ED_slot **m_24;
    unsigned int m_28;
    s_ED_sel *m_2c;
    unsigned int m_30;
};
extern c_ED_ent_list g_1022fc70;

inline void ED_DeselectSectors()
{
    unsigned int i;
    do {
        for (i = 0; i < g_1022fc70.m_30; i++) {
            if (g_1022fc70.m_2c[i].m_4 && (g_1022fc70.m_2c[i].m_4->m_7c == 0xe || g_1022fc70.m_2c[i].m_4->m_7c == 0xf)) {
                s_ED_sel s = g_1022fc70.m_2c[i];
                g_1022fc70.Remove(&s);
                break;
            }
        }
    } while (i != g_1022fc70.m_30);
}

#define ED_ADD_SPHERES() \
            if (m_2c[i].m_0) \
                n += COM_SPO_GetSectorBoundingSphere(m_24[m_2c[i].m_0]->m_8, &g_102256e8[n], &g_1022c110[n]); \
            if (m_2c[i].m_4) \
                n += COM_SPO_GetSectorBoundingSphere(m_2c[i].m_4, &g_102256e8[n], &g_1022c110[n]);

#define ED_PROP_LOOP(kind, setup) \
    for (i = 0; i < m_30; i++) { \
        if (ED_HasRights(m_24[m_2c[i].m_0]->m_8)) { \
            ED_ADD_SPHERES() \
            setup; \
            m_24[m_2c[i].m_0]->Prop(kind, m_2c[i].m_4, &t); \
            ED_ADD_SPHERES() \
        } \
    } \
    if (n > 0) \
        COM_SPO_UpdateSectorItemsDependences(m_20, g_102256e8, g_1022c110, n);

// FUNCTION: GAME 0x10044b10
void c_ED_ent_list::PropV06(const c_Vector3 *v)
{
    unsigned int n, i;
    c_Vector3 t;
    ED_DeselectRootType0d();
    ED_DeselectSectors();
    n = 0;
    ED_PROP_LOOP(6, t = *v)
}

// FUNCTION: GAME 0x10044ea0
void c_ED_ent_list::PropV10(const c_Vector3 *v)
{
    unsigned int n, i;
    c_Vector3 t;
    ED_DeselectRootType0d();
    ED_DeselectSectors();
    n = 0;
    ED_PROP_LOOP(0x10, t = *v)
}

// FUNCTION: GAME 0x10045230
void c_ED_ent_list::PropV11(const c_Vector3 *v)
{
    unsigned int n, i;
    c_Vector3 t;
    ED_DeselectRootType0d();
    ED_DeselectSectors();
    n = 0;
    ED_PROP_LOOP(0x11, t = *v)
}

// FUNCTION: GAME 0x100455c0
void c_ED_ent_list::PropV08(const c_Vector3 *a, const c_Vector3 *b)
{
    unsigned int n, i;
    s_ED_v2 t;
    ED_DeselectRootType0d();
    ED_DeselectSectors();
    n = 0;
    ED_PROP_LOOP(8, t.m_0 = *a; t.m_c = *b)
}

// FUNCTION: GAME 0x10045960
void c_ED_ent_list::PropV09(const c_Vector3 *a, const c_Vector3 *b)
{
    unsigned int n, i;
    s_ED_v2 t;
    ED_DeselectRootType0d();
    ED_DeselectSectors();
    n = 0;
    ED_PROP_LOOP(9, t.m_0 = *a; t.m_c = *b)
}

// FUNCTION: GAME 0x10045d00
void c_ED_ent_list::PropV0a(c_Vector3 v)
{
    unsigned int n, i;
    c_Vector3 t;
    ED_DeselectRootType0d();
    ED_DeselectSectors();
    t = v;
    n = 0;
    ED_PROP_LOOP(0xa, ;)
    ED_RefreshA();
    switch (g_106a1fd8) {
    case 1:
        ED_RefreshB();
        break;
    case 2:
        ED_RefreshC();
        break;
    case 5:
        ED_RefreshD();
        break;
    case 7:
        ED_RefreshE();
        break;
    case 0xb:
        SendMessageA(g_106a1e84, 0x46f, 0, 0);
        break;
    }
}

// FUNCTION: GAME 0x10046110
void c_ED_ent_list::PropV0f(const c_Vector3 *v)
{
    unsigned int n, i;
    c_Vector3 t;
    ED_DeselectRootType0d();
    ED_DeselectSectors();
    t = *v;
    n = 0;
    ED_PROP_LOOP(0xf, ;)
}

// FUNCTION: GAME 0x100464a0
void c_ED_ent_list::LinkTo(int id)
{
    s_NOD *e;
    if (!g_1054dac4) {
        s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, 0x18);
        c->m_size = 0x18;
        c->m_type = 0x17;
        c->m_14 = id;
        if (g_1054ef00) {
            ED_CmdFreeList(g_1054ef00);
            g_1054ef00 = NULL;
        }
        ED_CmdLink(c);
    }
    if (id == -1)
        e = g_1022fc70.m_20;
    else
        e = g_1022fc70.m_24[id]->m_8;
    if (ED_HasRights(e)) {
        for (unsigned int i = 0; i < m_30; i++) {
            if (ED_HasRights(m_24[m_2c[i].m_0]->m_8)) {
                if (!m_2c[i].m_4)
                    m_24[m_2c[i].m_0]->Prop(0x34, 0, e);
            }
        }
        m_1c = 1.0f;
    }
}

// FUNCTION: GAME 0x10046a20
void c_ED_ent_list::MarkSel()
{
    if (!g_1054dac4) {
        s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, 0x14);
        c->m_size = 0x14;
        c->m_type = 0x18;
        if (g_1054ef00) {
            g_1054eee8.FreeChain(g_1054ef00);
            g_1054ef00 = NULL;
        }
        ED_CmdLink(c);
    }
    for (unsigned int i = 0; i < m_30; i++) {
        if (ED_HasRights(m_24[m_2c[i].m_0]->m_8)) {
            if (m_2c[i].m_4) {
                m_2c[i].m_4->m_58 |= 0x10;
            } else {
                s_NOD *e = m_24[m_2c[i].m_0]->m_8;
                e->m_58 |= 0x10;
                for (unsigned int k = 0; k < e->m_68; k++) {
                    if (!(e->m_6c[k]->m_58 & 8))
                        ED_SetKidFlags(e->m_6c[k], 0);
                }
            }
        }
    }
}

static __forceinline void ED_IfbDone(parsed_buffer_t *b)
{
    COM_IFB_Release(b);
}

// FUNCTION: GAME 0x10046d10
void c_ED_ent_list::CloneSel()
{
    int id, ok;
    ED_DeselectRootType0d();
    g_106a1e70 = 0;
    for (unsigned int i = 0; i < m_30; i++) {
        if (ED_HasRights(m_24[m_2c[i].m_0]->m_8) && !m_2c[i].m_4) {
            id = m_24[m_2c[i].m_0]->Clone(0);
            g_1022db38[g_106a1e70] = id;
            if (m_24[id] && m_24[id]->m_8 && m_24[id]->m_8->m_80) {
                switch (m_24[id]->m_8->m_7c) {
                case 0x105: {
                    parsed_buffer_t b;
                    if (COM_IFB_Init(&b, "dev\\editor\\spec_camera.ini") == 1) {
                        int *p = g_1022fc70.m_24[id]->m_8->m_80;
                        ok = ED_LoadSpecCam(*p, &b, 0);
                        ED_IfbDone(&b);
                        if (ok)
                            break;
                    }
                    *m_24[g_1022db38[g_106a1e70]]->m_8->m_80 = -1;
                    break;
                }
                case 0x104: {
                    parsed_buffer_t b;
                    if (COM_IFB_Init(&b, "dev\\editor\\respawn_points.ini") == 1) {
                        int *p = g_1022fc70.m_24[id]->m_8->m_80;
                        ok = ED_LoadRespawn(p, &b, 0);
                        ED_IfbDone(&b);
                        if (ok)
                            break;
                    }
                    m_24[g_1022db38[g_106a1e70]]->m_8->m_80 = (int *)-1;
                    break;
                }
                case 0x103: {
                    parsed_buffer_t b;
                    if (COM_IFB_Init(&b, "dev\\editor\\mp_helpers.ini") == 1) {
                        int *p = g_1022fc70.m_24[id]->m_8->m_80;
                        ok = ED_LoadHelper(p[0] - 1, p[1] - 1, &b, 0, 0);
                        ED_IfbDone(&b);
                        if (ok)
                            break;
                    }
                    m_24[g_1022db38[g_106a1e70]]->m_8->m_80[1] = -1;
                    m_24[g_1022db38[g_106a1e70]]->m_8->m_80[2] = -1;
                    break;
                }
                }
            }
            g_106a1e70++;
            if (g_106a1e70 == 1000)
                break;
        }
    }
}

// FUNCTION: GAME 0x10047b40
void c_ED_ent_list::DeleteSel()
{
    unsigned int n, i;
    int id;
    ED_DeselectRootType0d();
    ED_DeselectLocked();
    n = 0;
    for (i = 0; i < m_30; i++) {
        if (ED_HasRights(m_24[m_2c[i].m_0]->m_8)) {
            if (m_2c[i].m_0)
                n += COM_SPO_GetSectorBoundingSphere(m_24[m_2c[i].m_0]->m_8, &g_102256e8[n], &g_1022c110[n]);
        }
    }
    if (!g_1054dac4) {
        s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, 0x14);
        c->m_size = 0x14;
        c->m_type = 3;
        g_1054eee8.Append(c);
    }
restart:
    for (i = 0; i < m_30; i++) {
        if (ED_HasRights(m_24[m_2c[i].m_0]->m_8)) {
            s_ED_sel s = m_2c[i];
            id = s.m_0;
            if (!s.m_4 && m_24[id]->m_8->m_7c != 0x11) {
                RemoveId(id);
                g_101fc400 = 1;
                if (m_24[id]->m_8)
                    Detach(m_24[id]->m_8);
                m_24[id]->Prop(0x63, 0, 0);
                m_24[id] = 0;
                goto restart;
            }
        }
    }
    if (n > 0)
        COM_SPO_UpdateSectorItemsDependences(m_20, g_102256e8, g_1022c110, n);
}

// Editor/scene: commands of the user defined node types (player, fauna, MP helper, recovery point, camera, north star).
#include <windows.h>
#include <string.h>

class c_Matrix;
struct s_sphere;
class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
struct s_ED_mat { float m[16]; };
class c_GAM_wnode {
public:
    void GetWorld(s_ED_mat *m);                     // 0x10032ee0
    s_ED_mat *World()
    {
        s_ED_mat w;
        GetWorld(&w);
        return &m_c;
    }
    int _00[3];
    s_ED_mat m_c;
};
struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode *m_4;
    char m_8[0x48];
    int m_50, m_54;
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    void *m_80;
    int _84[5];
    int m_98;
};
struct s_ED_slot { char *m_0; void *m_4; s_NOD *m_8; };
struct s_ED_sel { int m_0; s_NOD *m_4; };
class c_ED_ent_list {
public:
    int _00[9];
    s_ED_slot **m_24;
    unsigned int m_28;
    s_ED_sel *m_2c;
    unsigned int m_30;
};
extern c_ED_ent_list g_1022fc70;

class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21();
    virtual int IsEditor();                         // +0x58
    virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int c, int tex, int e, int f, int g); // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73(); virtual void V74();
    virtual void V75();
    virtual void V76(int a);                        // +0x130
};
extern c_GAM_drv7 *g_1077748c;
extern HWND g_106ab764;
extern unsigned int g_106ab768;
extern unsigned int g_101fc3c8;
extern HCURSOR g_1077928c;
extern int g_101fc400;

__declspec(dllimport) void COM_PROF2_Begin(unsigned long id);
__declspec(dllimport) void COM_PROF2_End(unsigned long id);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, unsigned long c, int f);
__declspec(dllimport) void BES_NOD_DUM_Fill_nod_cface(s_NOD *n, float size);
__declspec(dllimport) int BES_NOD_LvlCamera_Fill_nod_cface(s_NOD *n, float size);
__declspec(dllimport) int BES_NOD_Northstar_Fill_nod_cface(s_NOD *n, float size);

class c_GAM_animIt {
public:
    void Render(int idx);                           // 0x100dcb80
};
class c_GAM_obj {
public:
    char *GetName();                                // 0x10181500
};
struct s_SC_trip5 {
    void Set(unsigned int i, int a, int b, int c);  // 0x100d35d0
};
extern int g_106b4378;
struct s_GAM_growIt;
struct s_ED_dummy7;
struct s_ED_ent;
struct s_GAM_tree58;
void GAM_DrawGrow(s_GAM_growIt *g);                 // 0x100d5da0
void ED_DrawDummy(s_ED_dummy7 *e);                  // 0x1007a070
void GAM_100da5d0();                                // 0x100da5d0
void GAM_101aeba0(int menu, int shadow);            // 0x101aeba0
void ED_NodeNewParams(s_NOD *n);                    // 0x1007a230
void ED_NodeCopyParams(s_NOD *n, s_NOD *src);       // 0x1007a400
void ED_FreeEntData(s_ED_ent *e);                   // 0x1007a350
s_NOD *GAM_TreeFind(s_NOD *n, int a, int b);        // 0x100432d0
int GAM_FxDraw(int grass, int fx);                  // 0x100c44f0
int GAM_Tree58Find(s_GAM_tree58 *p);                // 0x1004a260
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0

struct s_ED_nodRef { unsigned int m_0; int m_4; int m_8, m_c; };
struct s_ED_objInfo {
    char *m_0;                                      // object
    char m_4[0x100];
    int m_104;
    c_Vector3 m_108;
};
struct s_ED_lineV {
    c_Vector3 m_0;
    int m_c;
    void Set(c_Vector3 p, int c) { m_0 = p; m_c = c; }
};
struct s_ED_sph { c_Vector3 m_0; float m_c; };

inline c_Vector3 ED_MulPoint(c_Vector3 v, const s_ED_mat *m)
{
    if (!m)
        return v;
    c_Vector3 r;
    float w = 1.0f / (v.x * m->m[3] + v.z * m->m[11] + v.y * m->m[7] + m->m[15]);
    r.x = (v.z * m->m[8] + v.y * m->m[4] + v.x * m->m[0] + m->m[12]) * w;
    r.y = (v.z * m->m[9] + v.y * m->m[5] + v.x * m->m[1] + m->m[13]) * w;
    r.z = (v.z * m->m[10] + v.y * m->m[6] + v.x * m->m[2] + m->m[14]) * w;
    return r;
}
inline c_Vector3 ED_Tr(c_Vector3 v, s_ED_mat *m)
{
    return ED_TransformPoint(&v, m);
}
inline c_Vector3 ED_MatPos(const s_ED_mat *m)
{
    if (!m)
        return c_Vector3(0.0f, 0.0f, 0.0f);
    float w = 1.0f / m->m[15];
    return c_Vector3(m->m[12] * w, m->m[13] * w, m->m[14] * w);
}
__forceinline s_NOD *ED_FindNod(s_NOD *n, int a, int b)
{
    if (a == n->m_50 && b == n->m_54)
        return n;
    for (unsigned int i = 0; i < n->m_68; i++) {
        if (n->m_6c[i]) {
            s_NOD *r = GAM_TreeFind(n->m_6c[i], a, b);
            if (r)
                return r;
        }
    }
    return 0;
}
__forceinline s_NOD *ED_FindRef(s_ED_nodRef *r)
{
    if (r->m_0 < g_1022fc70.m_28) {
        s_ED_slot *s = g_1022fc70.m_24[r->m_0];
        if (s && s->m_8)
            return ED_FindNod(s->m_8, r->m_8, r->m_c);
    }
    return 0;
}
inline int ED_FindSlot(s_NOD *n)
{
    for (unsigned int i = 0; i < g_1022fc70.m_28; i++)
        if (g_1022fc70.m_24[i] && g_1022fc70.m_24[i]->m_8 == n)
            return i;
    return -1;
}
inline int ED_NodSlot(s_NOD *n)
{
    if (n->m_58 & 8)
        return n->m_98;
    if (n->m_0)
        return GAM_Tree58Find((s_GAM_tree58 *)n->m_0);
    return -1;
}

// STUB: GAME 0x1007a580 point temporaries of the selection axes, logic complete
void *ED_UserDef(s_NOD *n, int cmd, void *data)
{
    switch (cmd) {
    case 0xd:
        ((c_GAM_animIt *)n)->Render((int)data);
        return 0;
    case 5:
        if (!n) {
            GAM_DrawGrow((s_GAM_growIt *)data);
            return 0;
        }
        ED_DrawDummy((s_ED_dummy7 *)n);
        return 0;
    case 7:
        GAM_100da5d0();
        return 0;
    case 9:
        GAM_101aeba0(0, 0);
        return 0;
    case 1:
        ED_NodeNewParams(n);
        return 0;
    case 6:
        ED_NodeCopyParams(n, (s_NOD *)data);
        return 0;
    case 2:
        switch (n->m_7c) {
        case 0x101:
            return "Player";
        case 0x102:
            return "Fauna";
        case 0x103:
            return "MP helper";
        case 0x104:
            return "Recovery point";
        case 0x105:
            return "Spectator camera";
        case 0x106:
            return "Northstar";
        default:
            return "UD unknown";
        }
    case 3:
        switch (n->m_7c) {
        case 0x101:
            BES_NOD_DUM_Fill_nod_cface(n, 0.25f);
            return 0;
        case 0x102:
        case 0x103:
        case 0x104:
            BES_NOD_DUM_Fill_nod_cface(n, 0.4f);
            return 0;
        case 0x105:
            BES_NOD_LvlCamera_Fill_nod_cface(n, 0.8f);
            return 0;
        case 0x106:
            BES_NOD_Northstar_Fill_nod_cface(n, 1.0f);
            return 0;
        }
        break;
    case 4:
        ED_FreeEntData((s_ED_ent *)n);
        return 0;
    case 8:
        return ED_FindRef((s_ED_nodRef *)data);
    case 0xb:
        COM_PROF2_Begin(0x1f);
        COM_EXCP_SetProc(0, 0x70b);
        GAM_FxDraw(1, 0);
        COM_EXCP_SetProc(0, 0x70c);
        COM_PROF2_End(0x1f);
        return 0;
    case 0xf:
        if (g_106ab764) {
            if (g_106ab768 != -1) {
                g_1077928c = LoadCursorA(0, IDC_WAIT);
                SetCursor(g_1077928c);
                g_101fc3c8 = g_106ab768;
                g_106ab768 = -1;
            }
            if (g_1077748c && g_1077748c->IsEditor() == 1) {
                SendMessageA(g_106ab764, 0x401, 2, (LPARAM)data);
                return 0;
            }
        }
        break;
    case 0xc: {
        s_ED_objInfo *d = (s_ED_objInfo *)data;
        char *o = d->m_0;
        d->m_108 = *(c_Vector3 *)(o + 0xdc);
        strcpy(d->m_4, ((c_GAM_obj *)o)->GetName());
        d->m_104 = *(int *)(o + 4);
        return 0;
    }
    case 0xe: {
        // selected recovery point: three axes and the radius
        unsigned int i;
        for (i = 0; i < g_1022fc70.m_30; i++)
            if (g_1022fc70.m_24[g_1022fc70.m_2c[i].m_0]->m_8 == n)
                break;
        if (i < g_1022fc70.m_30) {
            s_ED_lineV v[2];
            s_ED_sph sph;
            g_1077748c->V76(0);
            v[0].Set(ED_Tr(c_Vector3(-1.0f, 0.0f, 0.0f), n->m_4->World()), -1);
            v[1].Set(ED_Tr(c_Vector3(1.0f, 0.0f, 0.0f), n->m_4->World()), -1);
            g_1077748c->Draw(v, 1, 0x42, 2, 0, 0, 0, 1);
            v[0].Set(ED_MulPoint(c_Vector3(0.0f, -1.0f, 0.0f), n->m_4->World()), -1);
            v[1].Set(ED_Tr(c_Vector3(0.0f, 1.0f, 0.0f), n->m_4->World()), -1);
            g_1077748c->Draw(v, 1, 0x42, 2, 0, 0, 0, 1);
            v[0].Set(ED_MulPoint(c_Vector3(0.0f, 0.0f, -1.0f), n->m_4->World()), -1);
            v[1].Set(ED_MulPoint(c_Vector3(0.0f, 0.0f, 1.0f), n->m_4->World()), -1);
            g_1077748c->Draw(v, 1, 0x42, 2, 0, 0, 0, 1);
            sph.m_0 = ED_MatPos(n->m_4->World());
            sph.m_c = *(float *)n->m_80;
            COM_RenderSphere((s_sphere *)&sph, 0x14, 0, 0x88ff8888, 0);
            return 0;
        }
        break;
    }
    case 0x10:
        *(int *)data = g_101fc400;
        return 0;
    case 0x64: {
        int *d = (int *)data;
        ((s_SC_trip5 *)&g_106b4378)->Set(0, d[0], d[1], d[2]);
        return 0;
    }
    case 0x12: {
        char **out = (char **)data;
        int id = ED_FindSlot(n);
        if (id == -1)
            id = ED_NodSlot(n);
        // the original goes on after storing 0 and then reads a missing slot
        if (id == -1 || !g_1022fc70.m_24[id] || !g_1022fc70.m_24[id]->m_8)
            *out = 0;
        *out = g_1022fc70.m_24[id]->m_8->m_8;
        break;
    }
    }
    return 0;
}

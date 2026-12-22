// logs.dll: small BES_*, COM_* and BF_* exports (scene graph helpers).
#include <stdlib.h>

struct s_sphere;

struct s_NODdata {
    unsigned int m_portalId;    // +0x00
    int _04[4];
    int m_14;                   // +0x14
};

struct s_NOD {
    int **m_scene;              // +0x00
    int _04[21];
    unsigned int m_58;          // +0x58
    int _5c[8];
    int m_type;                 // +0x7c
    s_NODdata *m_data;          // +0x80
};

struct I3D_CameraProp {
    int _00[3];
    int m_cam;                  // +0x0c
};

struct s_BES_Cam {
    char *m_name;               // +0x00
    int _04[6];
    int m_1c;                   // +0x1c
};

extern s_NOD *g_10240f28;
extern unsigned long g_1018c9ac;
extern s_BES_Cam **g_1018c9b8;
extern void (*g_1018f094)(s_NOD *, int, void *);
extern int (*g_10241088)(int, char *, int);

void COM_message(char *fmt, ...); // 0x101383a0
unsigned int LOG_100fe3d0(s_NODdata *d, s_NOD *n); // 0x100fe3d0
unsigned int LOG_100fe3f0(unsigned int a, unsigned int b, s_NODdata *d, s_NOD *n); // 0x100fe3f0

// FUNCTION: LOGS 0x10005270
void BES_NOD_CreateWorldSectorNodData(s_NOD *n)
{
    s_NODdata *d = n->m_data;
    d->m_portalId = LOG_100fe3d0(d, n);
    if (*n->m_scene == 0)
        g_10240f28 = n;
}

// FUNCTION: LOGS 0x100052a0
void BES_NOD_CreateWorldSectorPortalNodData(s_NOD *n)
{
    s_NODdata *d = n->m_data;
    d->m_portalId = LOG_100fe3f0(((s_NOD *)n->m_scene)->m_data->m_portalId, g_10240f28->m_data->m_portalId, d, n);
}

// FUNCTION: LOGS 0x100080f0
unsigned long BES_CAM_GetNumber()
{
    return g_1018c9ac;
}

// FUNCTION: LOGS 0x10008100
char *BES_CAM_GetName(unsigned long i)
{
    if (i >= g_1018c9ac) {
        COM_message("BES_CAM_GetName() %d / %d", i, g_1018c9ac);
        return 0;
    }
    return g_1018c9b8[i]->m_name;
}

// FUNCTION: LOGS 0x10008130
void BES_CAM_SetI3D_cam(unsigned long i, I3D_CameraProp *p)
{
    if (i >= g_1018c9ac) {
        COM_message("BES_CAM_SetI3D_cam() failed");
        return;
    }
    p->m_cam = g_1018c9b8[i]->m_1c;
}

class c_LogFlagNode {
public:
    c_LogFlagNode *m_parent;    // +0x00
    int _04[24];
    unsigned char m_flags;      // +0x64
    int IsFlag8();
};

// FUNCTION: LOGS 0x10008770
int c_LogFlagNode::IsFlag8()
{
    c_LogFlagNode *p = this;
    while (!(p->m_flags & 8)) {
        p = p->m_parent;
        if (!p)
            return 0;
    }
    return 1;
}

class c_POS;

class c_REN_Bbox {
public:
    int IsIn2DRect(c_POS *pos, int a, int b, int c, int d); // 0x10014790
};

// FUNCTION: LOGS 0x10014760
int REN_Bbox_IsIn2DRect(c_REN_Bbox *box, c_POS *pos, int a, int b, int c, int d)
{
    return box->IsIn2DRect(pos, a, b, c, d);
}

// FUNCTION: LOGS 0x10015170
int BES_NOD_IsNoLowDstr(s_NOD *n)
{
    if (n->m_58 & 0x2000)
        return 0;
    switch (n->m_type) {
    case 1:
        switch (n->m_data->m_14) {
        case 2:
            return 0;
        }
        return 1;
    }
    return 1;
}

// FUNCTION: LOGS 0x10018f20
char *COM_GetEntityNameByNod(s_NOD *n)
{
    char *name;
    g_1018f094(n, 0x12, &name);
    return name;
}

void *LOG_10019ce0(char *name, unsigned long mode, int flag); // 0x10019ce0
void BF_FileClose(void *f); // 0x1001a2c0

// FUNCTION: LOGS 0x1001a0f0
void *BF_FileOpen(char *name, unsigned long mode)
{
    if (g_10241088)
        g_10241088(1, name, 0);
    return LOG_10019ce0(name, mode, 1);
}

// FUNCTION: LOGS 0x1001c750
int BF_FileExist(char *name)
{
    void *f = LOG_10019ce0(name, 0, 0);
    if (!f)
        return 0;
    BF_FileClose(f);
    return 1;
}

class c_BurnFx {
public:
    void Render(c_POS *pos, class c_COM_BURN_obj *o); // 0x10024d30
};

class c_COM_BURN_obj {
public:
    int _00[2];
    c_BurnFx *m_08;             // +0x08
    void SetFromOther(c_COM_BURN_obj *o); // 0x10022a80
};

// FUNCTION: LOGS 0x10025410
void COM_BURNOBJ_Render(c_COM_BURN_obj *o, c_POS *pos)
{
    o->m_08->Render(pos, o);
}

// FUNCTION: LOGS 0x10025f90
void COM_BURNOBJ_SetFromOther(c_COM_BURN_obj *o, c_COM_BURN_obj *src)
{
    o->SetFromOther(src);
}

// List with a free chain; used by the vertex cache (100012a0).
struct s_LogLink {
    int m_value;                // +0x00
    s_LogLink *m_next;          // +0x04
};

struct s_LogLinkPool {
    int _00[13];
    int m_nFree;                // +0x34
    int m_38;                   // +0x38
    s_LogLink *m_free;          // +0x3c
};

extern s_LogLinkPool *g_1018c968;

inline s_LogLink *LinkAlloc()
{
    s_LogLink *l;
    if (g_1018c968->m_nFree > 0) {
        l = g_1018c968->m_free;
        g_1018c968->m_free = l->m_next;
        g_1018c968->m_nFree--;
    } else
        l = (s_LogLink *)malloc(8);
    return l;
}

// FUNCTION: LOGS 0x10001060
s_LogLink *LOG_LinkAdd(s_LogLink *list, int value)
{
    s_LogLink *l;
    if (!list) {
        l = LinkAlloc();
        if (!l)
            return l;
        l->m_value = value;
        l->m_next = 0;
        return l;
    }
    for (l = list; l; l = l->m_next)
        if (value == l->m_value)
            return list;
    l = LinkAlloc();
    if (!l)
        return list;
    l->m_next = list;
    l->m_value = value;
    return l;
}

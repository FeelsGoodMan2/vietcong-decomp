#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_NOD;

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    float m_mat[16];            // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
    void GetScale(c_Vector3 *out); // 0x10008670
    int IsFlag8(); // 0x10008770
};

extern HANDLE g_110cb9f0;

inline void *BES_Alloc(unsigned int size)
{
    return HeapAlloc(g_110cb9f0, 0, size);
}

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

// logs.dll: creation of the s_NOD helper nodes (BES_NOD_Create*).

struct s_NODcam;

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    void *m_faces;              // +0x48
    int _4c[3];
    unsigned long m_flags;      // +0x58
    int _5c[3];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    s_NOD *m_entity;            // +0x70
    int _74;
    int m_script;               // +0x78
    unsigned long m_type;       // +0x7c
    void **m_data;              // +0x80
    int _84[7];

    inline void RemoveChild(s_NOD *c);
    inline void AddChild(s_NOD *c);
    void RemoveChildFar(s_NOD *c); // 0x10005a60
};

extern s_NOD *g_10240f28;

int SCR_LoadScript(char *name); // 0x10129210
void COM_TXT_CutFilenameExtension(char *name); // 0x101384c0
int BF_FileExist(char *name); // 0x1001c750
void BES_NOD_DUM_Fill_nod_cface(s_NOD *n, float size); // 0x10002490
int BES_NOD_SetWorldSectorDefaultUserData(); // 0x10004f10
void *LOG_100fe3d0(void *d, s_NOD *n); // 0x100fe3d0
void *LOG_100fe4f0(void *sector, void *d, s_NOD *n); // 0x100fe4f0

class c_NodFaces {
public:
    float LineIntersect(c_POS *pos, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, int flag); // 0x10005480
};

inline void POS_ReleaseIn(c_POS *t, unsigned long *link)
{
    if (link) {
        unsigned int i;
        for (i = 0; i < t->m_nLink; i++)
            if (t->m_link[i] == link)
                break;
        t->m_link[i] = t->m_link[--t->m_nLink];
    }
    if (--t->m_refs == 0) {
        if (t->m_parent)
            t->m_parent->Release(&t->m_flags);
        BES_FREE(t->m_link);
        BES_FREE(t->m_68);
        BES_FREE(t->m_move);
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
}

inline void POS_Unlink(c_POS *p)
{
    if (p->m_parent) {
        POS_ReleaseIn(p->m_parent, &p->m_flags);
    }
    p->m_parent = 0;
}

inline void POS_Init(c_POS *p)
{
    memset(p, 0, sizeof(c_POS));
    p->m_parent = 0;
    p->m_refs = 1;
    p->m_nLink = 0;
    p->m_link = 0;
    p->m_move = 0;
    p->m_flags = 0;
    p->m_68 = 0;
    p->m_move = (s_POS_move *)BES_Alloc(sizeof(s_POS_move));
    memset(p->m_move, 0, sizeof(s_POS_move));
    p->m_move->m_scale.z = 1.0f;
    p->m_move->m_scale.y = 1.0f;
    p->m_move->m_scale.x = 1.0f;
    memset(p->m_mat, 0, 64);
    p->m_mat[0] = 1.0f;
    p->m_mat[5] = 1.0f;
    p->m_mat[10] = 1.0f;
    p->m_mat[15] = 1.0f;
    p->m_flags |= 0xc;
}

inline void NOD_AllocPos(s_NOD *n)
{
    n->m_pos = (c_POS *)BES_Alloc(sizeof(c_POS));
    memset(n->m_pos, 0, sizeof(c_POS));
    POS_Init(n->m_pos);
}

// FUNCTION: LOGS 0x10004800
s_NOD *BES_NOD_CreateDummy()
{
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    strcpy(n->m_name, "Dummy");
    n->m_entity = n;
    n->m_flags = 8;
    n->m_type = 6;
    NOD_AllocPos(n);
    BES_NOD_DUM_Fill_nod_cface(n, 1.0f);
    return n;
}

struct s_NODscrHelper {
    float m_size;               // +0x00
    int m_4;                    // +0x04
};

// FUNCTION: LOGS 0x10004900
s_NOD *BES_NOD_CreateScrHelper()
{
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    strcpy(n->m_name, "Script helper");
    n->m_entity = n;
    n->m_flags = 8;
    n->m_type = 0x10;
    NOD_AllocPos(n);
    n->m_data = (void **)BES_Alloc(sizeof(s_NODscrHelper));
    ((s_NODscrHelper *)n->m_data)->m_size = 1.0f;
    ((s_NODscrHelper *)n->m_data)->m_4 = 0;
    BES_NOD_DUM_Fill_nod_cface(n, 0.1f);
    return n;
}

// FUNCTION: LOGS 0x10004a30
s_NOD *BES_NOD_CreateLevelItem()
{
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    strcpy(n->m_name, "Level item");
    n->m_entity = n;
    n->m_flags = 8;
    n->m_type = 0x13;
    NOD_AllocPos(n);
    n->m_data = (void **)BES_Alloc(4);
    n->m_data[0] = 0;
    BES_NOD_DUM_Fill_nod_cface(n, 0.3f);
    return n;
}

struct s_NODsector {
    void *m_sector;             // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
};

// FUNCTION: LOGS 0x10005080
s_NOD *BES_NOD_CreateWorldSector()
{
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    strcpy(n->m_name, "! World sector !");
    NOD_AllocPos(n);
    POS_Unlink(n->m_pos);
    n->m_entity = n;
    n->m_flags = 0x80008;
    n->m_type = 0xd;
    s_NODsector *d = (s_NODsector *)BES_Alloc(sizeof(s_NODsector));
    n->m_data = (void **)d;
    d->m_4 = 0;
    d->m_8 = 0;
    d->m_c = 0;
    d->m_sector = LOG_100fe3d0(d, n);
    g_10240f28 = n;
    BES_NOD_SetWorldSectorDefaultUserData();
    return n;
}

// FUNCTION: LOGS 0x100052e0
void BES_NOD_CreateWorldSectorOccluderNodData(s_NOD *n)
{
    s_NODsector *d = (s_NODsector *)n->m_data;
    d->m_sector = LOG_100fe4f0(((s_NODsector *)n->m_parent->m_data)->m_sector, d, n);
}

// FUNCTION: LOGS 0x10005310
s_NOD *BES_NOD_CreateEmptyBES()
{
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    n->m_entity = n;
    strcpy(n->m_name, "EmptyBES");
    n->m_flags = 8;
    n->m_type = 0;
    n->m_data = 0;
    n->m_pos = (c_POS *)BES_Alloc(sizeof(c_POS));
    POS_Init(n->m_pos);
    BES_NOD_DUM_Fill_nod_cface(n, 1.0f);
    return n;
}

// FUNCTION: LOGS 0x10005410
float BES_NOD_LineIntersectCfaces(s_NOD *n, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c)
{
    if (n->m_faces)
    {
        int f = n->m_type == 1 && ((unsigned long)n->m_data[1] & 0xf000000) == 0x3000000;
        return ((c_NodFaces *)n->m_faces)->LineIntersect(n->m_pos, a, b, c, f);
    }
    return 3.402823466e+38F;
}

inline void s_NOD::RemoveChild(s_NOD *c)
{
    for (unsigned int i = 0; i < m_nChild; i++) {
        if (m_child[i] == c) {
            m_nChild--;
            for (; i < m_nChild; i++)
                m_child[i] = m_child[i + 1];
            return;
        }
    }
    LG(1, "s_NOD::RemoveChild: ichild not found");
}

inline void s_NOD::AddChild(s_NOD *c)
{
    s_NOD **p = (s_NOD **)HeapAlloc(g_110cb9f0, 0, m_nChild * 4 + 4);
    if (m_child) {
        memcpy(p, m_child, m_nChild * 4);
        BES_FREE(m_child);
    }
    m_child = p;
    m_child[m_nChild++] = c;
}

// FUNCTION: LOGS 0x10005990
void BES_NOD_SetParent(s_NOD *n, s_NOD *parent)
{
    if (n->m_parent)
        n->m_parent->RemoveChild(n);
    n->m_parent = parent;
    if (parent)
        parent->AddChild(n);
}

// FUNCTION: LOGS 0x10005a60
void s_NOD::RemoveChildFar(s_NOD *c)
{
    for (unsigned int i = 0; i < m_nChild; i++) {
        if (m_child[i] == c) {
            m_nChild--;
            for (; i < m_nChild; i++)
                m_child[i] = m_child[i + 1];
            return;
        }
    }
    LG(1, "s_NOD::RemoveChild: ichild not found");
}

// FUNCTION: LOGS 0x1000c620
void BES_Load_Script(s_NOD *n, char *name)
{
    char buf[256];
    strcpy(buf, name);
    COM_TXT_CutFilenameExtension(buf);
    strcat(buf, ".scr");
    if (BF_FileExist(buf))
        n->m_script = SCR_LoadScript(buf);
}

// Scene loading: BES file list, bounding box of an entity, hide groups of an .sco file.
#include <windows.h>
#include <string.h>

extern HANDLE g_1077774c;
#define GALLOC(n) HeapAlloc(g_1077774c, 0, n)
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

struct s_GAM_mat44 {
    s_GAM_mat44() {}
    s_GAM_mat44(s_GAM_mat44 *o);                    // 0x10043af0 (copies)
    float m[4][4];
};
class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();                         // 0x10032ee0
};
struct s_ED_bound { float m_0, m_4, m_8, m_c, m_10, m_14; }; // min x, max x, min y, max y, min z, max z
struct s_ED_faces { int _00[3]; s_ED_bound *m_c; };
struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode *m_4;
    char m_8[0x40];
    s_ED_faces *m_48;
    int _4c;
    unsigned __int64 m_50;                          // id
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;                              // children
    s_NOD **m_6c;
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long flags, void *p);
__declspec(dllimport) unsigned long XBES_Add_Scene(s_NOD *n);
__declspec(dllimport) void BES_Fill_FL_UNDERSECTOR(s_NOD *n);
__declspec(dllimport) int BES_NOD_IsNoLowDstr(s_NOD *n);

struct s_ED_file { char *m_0; s_NOD *m_4; };
struct s_ED_slot { char *m_0; void *m_4; s_NOD *m_8; };
class c_ED_ent_list {
public:
    s_NOD *LoadBES(char *name);                     // 0x10049fb0
    void GrowFiles(unsigned int n)
    {
        s_ED_file *p = (s_ED_file *)GALLOC((m_8 + n) * sizeof(s_ED_file));
        memset(p + m_8, 0, n * sizeof(s_ED_file));
        if (m_4) {
            memcpy(p, m_4, m_8 * sizeof(s_ED_file));
            if (m_4)
                HeapFree(g_1077774c, 0, m_4);
        }
        m_4 = p;
        m_8 += n;
    }
    int m_0;
    s_ED_file *m_4;
    unsigned int m_8;
    unsigned int m_c;
};

// FUNCTION: GAME 0x10049fb0
s_NOD *c_ED_ent_list::LoadBES(char *name)
{
    char s[256];
    if (!BF_FileExist(name)) {
        COM_message("File not found: %s", name);
        return 0;
    }
    strcpy(s, name);
    COM_TXT_ConvertToSmallCaseString(s);
    s_NOD *n = BES_Load(s, 0x304, 0);
    if (!n)
        return 0;
    unsigned int i;
    for (i = 0; i < m_c; i++)
        if (!m_4[i].m_4)
            break;
    if (i == m_8)
        GrowFiles(100);
    if (i == m_c)
        m_c++;
    m_4[i].m_0 = (char *)GALLOC(strlen(s) + 1);
    strcpy(m_4[i].m_0, s);
    m_4[i].m_4 = n;
    COM_TXT_leave_filename(s);
    COM_TXT_CutFilenameExtension(s);
    strcpy(m_4[i].m_4->m_8, s);
    XBES_Add_Scene(m_4[i].m_4);
    BES_Fill_FL_UNDERSECTOR(m_4[i].m_4);
    return m_4[i].m_4;
}

s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b); // 0x10033250

struct s_ED_V3 { float x, y, z; };
inline s_GAM_mat44 ED_Identity()
{
    s_GAM_mat44 m;
    memset(&m, 0, sizeof(m));
    for (int i = 0; i < 4; i++)
        m.m[i][i] = 1.0f;
    return m;
}
inline s_ED_V3 ED_MatMul(s_ED_V3 v, const s_GAM_mat44 *m)
{
    if (!m)
        return v;
    s_ED_V3 r;
    float w = 1.0f / (v.x * m->m[0][3] + v.y * m->m[1][3] + v.z * m->m[2][3] + m->m[3][3]);
    r.x = (v.x * m->m[0][0] + v.y * m->m[1][0] + v.z * m->m[2][0] + m->m[3][0]) * w;
    r.y = (v.x * m->m[0][1] + v.y * m->m[1][1] + v.z * m->m[2][1] + m->m[3][1]) * w;
    r.z = (v.x * m->m[0][2] + v.y * m->m[1][2] + v.z * m->m[2][2] + m->m[3][2]) * w;
    return r;
}

// Grows the box by the bounding boxes of the node and everything under it. inv: world to entity matrix.
// STUB: GAME 0x10043780 one matrix copy less than the original, logic complete
void ED_AddBound(s_NOD *n, s_ED_bound *b, s_GAM_mat44 *inv)
{
    if (n->m_48) {
        s_ED_V3 p;
        s_ED_bound *o = n->m_48->m_c;
        p.x = o->m_0;
        p.y = o->m_8;
        p.z = o->m_10;
        s_GAM_mat44 m;
        m = n->m_4 ? GAM_MatMul(inv, m = n->m_4->GetWorld()) : ED_Identity();
        p = ED_MatMul(p, &m);
        if (b->m_0 > p.x)
            b->m_0 = p.x;
        if (b->m_8 > p.y)
            b->m_8 = p.y;
        if (b->m_10 > p.z)
            b->m_10 = p.z;
        o = n->m_48->m_c;
        p.x = o->m_4;
        p.y = o->m_c;
        p.z = o->m_14;
        p = ED_MatMul(p, &m);
        if (b->m_4 < p.x)
            b->m_4 = p.x;
        if (b->m_c < p.y)
            b->m_c = p.y;
        if (b->m_14 < p.z)
            b->m_14 = p.z;
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        if (BES_NOD_IsNoLowDstr(n->m_6c[i]) && !(n->m_6c[i]->m_58 & 8))
            ED_AddBound(n->m_6c[i], b, inv);
}

extern s_ED_slot **g_1022fc94;
s_NOD *GAM_TreeFind(s_NOD *n, unsigned __int64 id); // 0x100432d0

inline s_NOD *ED_FindNod(s_NOD *n, unsigned __int64 id)
{
    if (id == n->m_50)
        return n;
    for (unsigned int i = 0; i < n->m_68; i++) {
        if (n->m_6c[i]) {
            s_NOD *r = GAM_TreeFind(n->m_6c[i], id);
            if (r)
                return r;
        }
    }
    return 0;
}
inline s_NOD *ED_SlotNod(int slot, unsigned __int64 id)
{
    if (g_1022fc94[slot] && g_1022fc94[slot]->m_8)
        return ED_FindNod(g_1022fc94[slot]->m_8, id);
    return 0;
}

struct s_GAM_hent { int m_0; s_NOD *m_4; };
struct s_GAM_hgrp {
    char m_0[0x20];                                 // name
    unsigned int m_count;
    s_GAM_hent *m_ents;
    int m_level;
};
class c_GAM_hgrps {
public:
    void Load(char *buf, unsigned int *pos);        // 0x10088650
    void Free()
    {
        for (unsigned int i = 0; i < m_num; i++)
            GFREE(m_grps[i].m_ents)
        m_num = 0;
    }
    unsigned int m_num;
    s_GAM_hgrp m_grps[1];
};

#define RD(dst, type) \
    dst = *(type *)(buf + *pos); \
    *pos += sizeof(type);

// FUNCTION: GAME 0x10088650
void c_GAM_hgrps::Load(char *buf, unsigned int *pos)
{
    int ver;
    unsigned int i, j;
    Free();
    RD(ver, int)
    if (ver >= 0) {
        m_num = ver;                                // old files start with the number of groups
    } else {
        RD(m_num, unsigned int)
    }
    for (i = 0; i < m_num; i++) {
        s_GAM_hgrp *g = &m_grps[i];
        memcpy(g->m_0, buf + *pos, 0x20);
        *pos += 0x20;
        RD(g->m_count, unsigned int)
        g->m_ents = (s_GAM_hent *)GALLOC(g->m_count * sizeof(s_GAM_hent));
        for (j = 0; j < g->m_count; j++) {
            unsigned __int64 id;
            RD(g->m_ents[j].m_0, int)
            RD(id, unsigned __int64)
            if (!id)
                g->m_ents[j].m_4 = 0;
            else
                g->m_ents[j].m_4 = ED_SlotNod(g->m_ents[j].m_0, id);
        }
        if (ver == -1) {
            RD(g->m_level, int)
        }
        if (ver != -1 || g->m_level > 2)
            g->m_level = 2;
    }
}

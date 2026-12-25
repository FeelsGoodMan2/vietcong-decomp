// Entity list of the scene: takes a model file out of use, checks the light map files of the level.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned __int64 u64;
extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

struct s_GAM_mat44 {
    s_GAM_mat44() {}
    s_GAM_mat44(const s_GAM_mat44 &o) { memcpy(m, o.m, sizeof(m)); }
    float m[4][4];
};
struct s_GAM_xform {
    float m_pos[3];
    float m_rot[3];
    float m_scale[3];
};
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);      // 0x10033250
void ED_MatFromAngles(s_GAM_mat44 *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz); // 0x1003a520
#define MATFROM(m, x) ED_MatFromAngles(m, x->m_rot[0], x->m_rot[1], x->m_rot[2], x->m_scale[0], x->m_scale[1], x->m_scale[2], \
                                    x->m_pos[0], x->m_pos[1], x->m_pos[2])

class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();                         // 0x10032ee0
    int IsHidden();                                 // 0x100332c0
    void Remove(unsigned int *kid);                 // 0x10042730
    __forceinline void Update()
    {
        if (!(m_64 & 2) && ((m_64 & 4) || (m_0 && m_0->IsHidden()))) {
            for (unsigned int j = 0; j < m_4; j++)
                *m_8[j] |= 4;
            m_64 &= ~4;
            if (m_0) {
                if (m_5c) {
                    s_GAM_mat44 l;
                    MATFROM(&l, m_5c);
                    m_c = GAM_MatMul(m_0->GetWorld(), l);
                } else {
                    m_c = GAM_MatMul(m_0->GetWorld(), *m_68);
                }
            } else {
                if (m_5c)
                    MATFROM(&m_c, m_5c);
                else
                    m_c = *m_68;
            }
        }
    }
    const s_GAM_mat44 &World() { Update(); return m_c; }
    void Release(unsigned int *kid)
    {
        if (kid) {
            unsigned int i;
            for (i = 0; i < m_4; i++)
                if (m_8[i] == kid)
                    break;
            m_4--;
            m_8[i] = m_8[m_4];
        }
        if (--m_60 == 0) {
            if (m_0)
                m_0->Remove(&m_64);
            GFREE(m_8);
            GFREE(m_68);
            GFREE(m_5c);
            if (this)
                HeapFree(g_1077774c, 0, this);
        }
    }
    void Unlink()
    {
        if (m_0)
            m_0->Release(&m_64);
        m_0 = 0;
    }
    c_GAM_wnode *m_0;                               // parent
    unsigned int m_4;
    unsigned int **m_8;                             // flags of the children
    s_GAM_mat44 m_c;
    int _4c[4];
    s_GAM_xform *m_5c;
    int m_60;                                       // references
    unsigned int m_64;                              // 2: fixed matrix, 4: m_c is out of date
    s_GAM_mat44 *m_68;
};

struct s_GAM_lmQuery { char *m_0; unsigned long m_4; int m_8; };
class c_GAM_visual {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual int Prop(int id, void *data);           // +0x2c
};
struct s_NOD {
    s_NOD *m_0;                                     // parent
    c_GAM_wnode *m_4;
    int _08[0x12];
    u64 m_50;                                       // id
    int _58[4];
    unsigned int m_68;                              // children
    s_NOD **m_6c;
    int _70[3];
    int m_7c;                                       // type
    c_GAM_visual *m_80;
};
class c_Matrix;
class c_POS;
struct s_BF_FindFile { int _00[4]; };
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) char *BF_FindFirstFile(char *mask, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) void LDT_TranslateFileName(char *name, unsigned long *slot, u64 *id);
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
__declspec(dllimport) void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m);
char *GAM_GetLevelSubDir();                         // 0x10139390
s_NOD *GAM_TreeFind(s_NOD *n, u64 id);              // 0x100432d0

struct s_ED_slot {
    char *m_0;                                      // BES file
    void *m_4;                                      // bounding box
    s_NOD *m_8;
};
class c_ED_ent_list {
public:
    void Detach(s_NOD *n);                          // 0x10047890
    void Rebuild();                                 // 0x10049e20
    unsigned int m_0;                               // capacity
    int _04[7];
    s_NOD *m_20;                                    // root
    s_ED_slot **m_24;
    unsigned int m_28;                              // used
};

// Moves the entities that hang below n to the root of the scene, at the same place.
// FUNCTION: GAME 0x10047890
void c_ED_ent_list::Detach(s_NOD *n)
{
    for (unsigned int i = 0; i < m_28; i++) {
        s_ED_slot *s = m_24[i];
        if (s && s->m_8 && s->m_8->m_0 == n) {
            s_GAM_mat44 w = s->m_8->m_4->World();
            BES_NOD_SetParent(m_24[i]->m_8, m_20);
            m_24[i]->m_8->m_4->Unlink();
            BES_POS_FillMoveFromMatrix((c_POS *)m_24[i]->m_8->m_4, (c_Matrix *)&w);
        }
    }
}

// inline copy of 0x100432d0
inline s_NOD *TreeFind(s_NOD *n, u64 id)
{
    if (!n)
        return 0;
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

// Deletes the light map files (*.ldt) whose object is not in the scene or does not use them.
// FUNCTION: GAME 0x10049e20
void c_ED_ent_list::Rebuild()
{
    char dir[256], mask[256];
    s_BF_FindFile ff;
    unsigned long slot;
    u64 id;
    s_GAM_lmQuery q;                                // m_0: directory, m_8: set by the object if it has loaded the map
    sprintf(dir, "%s\\ldt", GAM_GetLevelSubDir());
    q.m_0 = dir;
    LG(3, "c_ED_ent_list::LoadAllLM(%s)", dir);
    sprintf(mask, "%s\\*.ldt", dir);
    char *f = BF_FindFirstFile(mask, 0, &ff);
    while (f && *f) {
        LG(3, f);
        LDT_TranslateFileName(f, &slot, &id);
        s_ED_slot *s = m_24[slot];
        if (s) {
            s_NOD *n = TreeFind(s->m_8, id);
            if (n && n->m_7c == 1) {
                q.m_4 = slot;
                n->m_80->Prop(10, &q);
                if (q.m_8)
                    goto next;
            }
        }
        LG(3, "Deleting incorrect file: %s", f);
        SetFileAttributesA(f, FILE_ATTRIBUTE_NORMAL);
        DeleteFileA(f);
    next:
        f = BF_FindNextFile(&ff);
    }
    LG(3, "c_ED_ent_list::LoadAllLM end");
}

// game.dll - c_ED_ent_list: the editor's multi-selection of entities.
#include <windows.h>
#include <logs.h>

class c_ED_obj {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual int Prop(int id, void *data);           // +0x2c

    unsigned char _04[0x4];
    int m_08;                       // +0x08
    unsigned char _0c[0xc];
    char m_18;                      // +0x18
    char m_19;                      // +0x19
    char m_1a;                      // +0x1a
    unsigned char _1b[0x5];
    unsigned int m_20;              // +0x20
};

struct s_ED_ent {
    unsigned char _00[0x4];
    int m_04;                       // +0x04
    int m_08;                       // +0x08
    unsigned char _0c[0x44];
    int m_50;                       // +0x50
    int m_54;                       // +0x54
    unsigned int m_58;              // +0x58
    unsigned char _5c[0xc];
    unsigned int m_numKids;         // +0x68
    s_ED_ent **m_kids;              // +0x6c
    unsigned char _70[0xc];
    int m_7c;                       // +0x7c
    c_ED_obj *m_80;                 // +0x80
    unsigned char _84[0x4];
    float *m_88;                    // +0x88
    c_PHS_do *m_8c;                 // +0x8c
    c_COM_BURN_obj *m_90;           // +0x90
};

struct s_ED_objF {
    unsigned char _00[0x8];
    float m_08;                     // +0x08
    float m_0c;                     // +0x0c
    unsigned char _10[0x8];
    float m_18;                     // +0x18
    float m_1c;                     // +0x1c
};

struct s_ED_entSlot {
    unsigned char _00[0x8];
    s_ED_ent *m_ent;                // +0x08
};

struct s_ED_sel {
    int m_idx;                      // +0x00
    s_ED_ent *m_ent;                // +0x04
};

class c_ED_ent_list {
public:
    int GetEntityID(s_ED_entSlot *p);               // 0x1004a1b0
    s_ED_ent *GetFirstSel();                        // 0x1004ab80
    int *GetFirstSel08();                           // 0x1004aba0
    void Remove(s_ED_sel *s);                       // 0x1004aea0
    void ClearSel();                                // 0x1004abd0
    s_ED_objF *FirstObjF() { return (s_ED_objF *)m_slots[m_sel[0].m_idx]->m_ent->m_80; }
    float GetF08();                                 // 0x1004b840
    float GetF0c();                                 // 0x1004b860
    float GetF18();                                 // 0x1004b880
    float GetF1c();                                 // 0x1004b8a0
    unsigned int ComSel_SetFlags(unsigned int f);   // 0x1004be70
    void ComSel_SetObj_ReflType(int v);             // 0x1004b530
    void ComSel_SetObj_DBType(int v);               // 0x1004b590
    int ComSel_GetObj_14();                         // 0x1004b5f0
    int ComSel_GetObj_0b();                         // 0x1004b3f0
    s_ED_ent *FindInSlot(unsigned int idx, int a, int b); // 0x1004a1f0
    float ComSel_GetObjF_10();                      // 0x1004b450
    float ComSel_GetObjF_1e();                      // 0x1004b4c0
    int ComSel_GetF04(float *out);                 // 0x1004bb70
    int ComSel_GetF10(float *out);                 // 0x1004bc40
    int ComSel_GetF14(float *out);                 // 0x1004bcb0
    int ComSel_GetF18(float *out);                 // 0x1004bd20
    int ComSel_GetF1c(float *out);                 // 0x1004bd90
    int ComSel_GetF20(float *out);                 // 0x1004be00
    float ComSel_GetObjF0c(float *out);             // 0x1004bf00
    float ComSel_GetObjF10(float *out);             // 0x1004bf70
    float ComSel_GetObjF14(float *out);             // 0x1004bfe0
    int ComSel_GetId(int *out);                     // 0x1004bbe0
    unsigned int ComSel_ClearFlags(unsigned int f); // 0x1004beb0
    int ComSel_GetByte18(char *out);                // 0x1004c050
    int ComSel_GetByte19(char *out);                // 0x1004c0b0
    int ComSel_GetByte1a(char *out);                // 0x1004c110

    unsigned char _00[0x24];
    s_ED_entSlot **m_slots;         // +0x24
    unsigned int m_numSlots;        // +0x28
    s_ED_sel *m_sel;                // +0x2c
    unsigned int m_numSel;          // +0x30
};

// FUNCTION: GAME 0x1004b530
void c_ED_ent_list::ComSel_SetObj_ReflType(int v)
{
    for (unsigned int i = 0; i < m_numSel; i++) {
        s_ED_ent *e = m_sel[i].m_ent;
        if (e) {
            if (e->m_7c == 1)
                e->m_80->Prop(0x13, &v);
            else
                COM_message("c_ED_ent_list::ComSel_SetObj_ReflType() failed");
        }
    }
}

// FUNCTION: GAME 0x1004b590
void c_ED_ent_list::ComSel_SetObj_DBType(int v)
{
    for (unsigned int i = 0; i < m_numSel; i++) {
        s_ED_ent *e = m_sel[i].m_ent;
        if (e) {
            if (e->m_7c == 1)
                e->m_80->Prop(0x17, &v);
            else
                COM_message("c_ED_ent_list::ComSel_SetObj_DBType() failed");
        }
    }
}

// FUNCTION: GAME 0x1004b5f0
int c_ED_ent_list::ComSel_GetObj_14()
{
    int v;
    int r = v; // the original also starts from the uninitialised value
    for (unsigned int i = 0; i < m_numSel; i++) {
        s_ED_ent *e = m_sel[i].m_ent;
        if (e) {
            e->m_80->Prop(0x14, &v);
            if (i == 0)
                r = v;
            else if (r != v)
                return -1;
        }
    }
    return r;
}

// FUNCTION: GAME 0x1004bbe0
int c_ED_ent_list::ComSel_GetId(int *out)
{
    int r = -1;
    for (unsigned int i = 0; i < m_numSel; i++) {
        c_ED_obj *o = m_slots[m_sel[i].m_idx]->m_ent->m_80;
        if (r < 0)
            r = o->m_08;
        else if (o->m_08 != r)
            return 0;
    }
    *out = r;
    return 1;
}

// FUNCTION: GAME 0x1004beb0
unsigned int c_ED_ent_list::ComSel_ClearFlags(unsigned int f)
{
    for (unsigned int i = 0; i < m_numSel; i++)
        m_slots[m_sel[i].m_idx]->m_ent->m_80->m_20 &= ~f;
    return f;
}

// FUNCTION: GAME 0x1004c050
int c_ED_ent_list::ComSel_GetByte18(char *out)
{
    char c = m_sel[0].m_ent->m_80->m_18;
    for (unsigned int i = 1; i < m_numSel; i++) {
        if (m_sel[i].m_ent->m_80->m_18 != c) {
            if (out)
                *out = 0;
            return 0;
        }
    }
    if (out)
        *out = c;
    return 1;
}

// FUNCTION: GAME 0x1004a1b0
int c_ED_ent_list::GetEntityID(s_ED_entSlot *p)
{
    for (unsigned int i = 0; i < m_numSlots; i++)
        if (m_slots[i] == p)
            return i;
    LG(1, "c_ED_ent_list::GetEntityID");
    return 0;
}

// FUNCTION: GAME 0x1004a350
void ED_UpdateSectorDeps(s_ED_ent *e)
{
    if (e->m_7c == 13)
        COM_SPO_UpdateSectorDependances((struct s_BES_Sector *)e->m_80);
    for (unsigned int i = 0; i < e->m_numKids; i++)
        ED_UpdateSectorDeps(e->m_kids[i]);
}

// FUNCTION: GAME 0x1004ab80
s_ED_ent *c_ED_ent_list::GetFirstSel()
{
    if (!m_numSel)
        return NULL;
    if (m_sel[0].m_ent)
        return m_sel[0].m_ent;
    return m_slots[m_sel[0].m_idx]->m_ent;
}

// FUNCTION: GAME 0x1004aba0
int *c_ED_ent_list::GetFirstSel08()
{
    if (!m_numSel)
        return NULL;
    if (m_sel[0].m_ent)
        return &m_sel[0].m_ent->m_08;
    return &m_slots[m_sel[0].m_idx]->m_ent->m_08;
}

// GLOBAL: GAME 0x101fc400
int g_101fc400;

// FUNCTION: GAME 0x1004abd0
void c_ED_ent_list::ClearSel()
{
    while (m_numSel > 0) {
        s_ED_sel s = m_sel[0];
        Remove(&s);
    }
    g_101fc400 = 1;
}

// FUNCTION: GAME 0x1004b840
float c_ED_ent_list::GetF08() { return FirstObjF()->m_08; }

// FUNCTION: GAME 0x1004b860
float c_ED_ent_list::GetF0c() { return FirstObjF()->m_0c; }

// FUNCTION: GAME 0x1004b880
float c_ED_ent_list::GetF18() { return FirstObjF()->m_18; }

// FUNCTION: GAME 0x1004b8a0
float c_ED_ent_list::GetF1c() { return FirstObjF()->m_1c; }

// FUNCTION: GAME 0x1004b9d0
void ED_SetLodProp18(I3D_obj *o, int v)
{
    if (o) {
        unsigned long lod;
        I3D_obj *d = BES_OBJ_GetCurLodDstr(o, &lod);
        if (d)
            ((c_ED_obj *)d)->Prop(0x18, (void *)v);
    }
}

// FUNCTION: GAME 0x1004be70
unsigned int c_ED_ent_list::ComSel_SetFlags(unsigned int f)
{
    for (unsigned int i = 0; i < m_numSel; i++)
        m_slots[m_sel[i].m_idx]->m_ent->m_80->m_20 |= f;
    return f;
}

// FUNCTION: GAME 0x1004c0b0
int c_ED_ent_list::ComSel_GetByte19(char *out)
{
    char c = m_sel[0].m_ent->m_80->m_19;
    for (unsigned int i = 1; i < m_numSel; i++) {
        if (m_sel[i].m_ent->m_80->m_19 != c) {
            if (out)
                *out = 0;
            return 0;
        }
    }
    if (out)
        *out = c;
    return 1;
}

// FUNCTION: GAME 0x1004c110
int c_ED_ent_list::ComSel_GetByte1a(char *out)
{
    char c = m_sel[0].m_ent->m_80->m_1a;
    for (unsigned int i = 1; i < m_numSel; i++) {
        if (m_sel[i].m_ent->m_80->m_1a != c) {
            if (out)
                *out = 0;
            return 0;
        }
    }
    if (out)
        *out = c;
    return 1;
}

// FUNCTION: GAME 0x1004ba00
void ED_SetLodProp18Tree(s_ED_ent *e, int v)
{
    if (e->m_7c == 1 && e->m_80) {
        unsigned long lod;
        I3D_obj *d = BES_OBJ_GetCurLodDstr((I3D_obj *)e->m_80, &lod);
        if (d)
            ((c_ED_obj *)d)->Prop(0x18, (void *)v);
    }
    for (unsigned int i = 0; i < e->m_numKids; i++)
        if (!(e->m_kids[i]->m_58 & 8))
            ED_SetLodProp18Tree(e->m_kids[i], v);
}

void GAM_101aa1d0(const char *name, int id);        // 0x101aa1d0

// FUNCTION: GAME 0x1007b010
void ED_RegisterNames(s_ED_ent *e)
{
    if (e->m_7c == 0x101) {
        char *name = (char *)e->m_80 + 4;
        if (*name)
            GAM_101aa1d0(name, e->m_04);
    }
    for (unsigned int i = 0; i < e->m_numKids; i++)
        ED_RegisterNames(e->m_kids[i]);
}

// FUNCTION: GAME 0x1007b350
int ED_AnyPositive0c(s_ED_ent *e)
{
    if (e->m_88 && e->m_88[3] > 0.0f)
        return 1;
    for (unsigned int i = 0; i < e->m_numKids; i++)
        if (ED_AnyPositive0c(e->m_kids[i]))
            return 1;
    return 0;
}

// FUNCTION: GAME 0x10088040
c_ED_obj *ED_FindType1(s_ED_ent *e)
{
    if (e->m_7c == 1)
        return e->m_80;
    for (unsigned int i = 0; i < e->m_numKids; i++) {
        if (!(e->m_kids[i]->m_58 & 8)) {
            c_ED_obj *r = ED_FindType1(e->m_kids[i]);
            if (r)
                return r;
        }
    }
    return NULL;
}

// FUNCTION: GAME 0x1008c210
void ED_RenderBurn(s_ED_ent *e)
{
    if (e->m_90)
        COM_BURNOBJ_Render(e->m_90, (c_POS *)e->m_04);
    for (unsigned int i = 0; i < e->m_numKids; i++)
        ED_RenderBurn(e->m_kids[i]);
}

// GLOBAL: GAME 0x1022fc90
s_ED_ent *g_edRoot;

// FUNCTION: GAME 0x1008c260
void ED_RenderBurnAll()
{
    if (g_edRoot)
        ED_RenderBurn(g_edRoot);
}

struct s_ED_group {
    unsigned char _00[0x20];
    unsigned int m_numSel;          // +0x20
    s_ED_sel *m_sel;                // +0x24
    unsigned char _28[0x4];
};

// GLOBAL: GAME 0x1022fc94
s_ED_entSlot **g_edSlots;

inline s_ED_ent *ED_Resolve(s_ED_sel *s)
{
    if (s->m_ent)
        return s->m_ent;
    s_ED_entSlot *slot = g_edSlots[s->m_idx];
    if (!slot)
        return NULL;
    return slot->m_ent;
}

class c_ED_groups {
public:
    void RemoveAt(unsigned int i);                  // 0x100884a0
    void ClearMark8000();                           // 0x100888a0

    unsigned int m_count;           // +0x00
    s_ED_group m_groups[1];         // +0x04
};

extern HANDLE g_heap;

// STUB: GAME 0x100884a0 register allocation differs
void c_ED_groups::RemoveAt(unsigned int i)
{
    s_ED_group *g = &m_groups[i];
    if (g->m_sel) {
        HeapFree(g_heap, 0, g->m_sel);
        g->m_sel = NULL;
    }
    if (i < --m_count) {
        unsigned int j = i;
        do {
            g[0] = g[1];
            j++;
            g++;
        } while (j < m_count);
    }
}

// FUNCTION: GAME 0x100888a0
void c_ED_groups::ClearMark8000()
{
    unsigned int i = 0;
    if (i >= m_count)
        return;

    s_ED_sel **p = &m_groups[0].m_sel;
    do {
        for (unsigned int j = 0; j < ((unsigned int *)p)[-1]; j++) {
            s_ED_sel *sel = &p[0][j];
            s_ED_ent *e = sel->m_ent;
            if (!e) {
                s_ED_entSlot *slot = g_edSlots[sel->m_idx];
                if (!slot)
                    continue;
                e = slot->m_ent;
                if (!e)
                    continue;
            }
            e->m_58 &= ~0x8000;
        }
        i++;
        p += 11;
    } while (i < m_count);
}

// FUNCTION: GAME 0x1008ab50
void ED_ReleasePhys(s_ED_ent *e)
{
    if (e->m_8c) {
        PHS_DO_Release(e->m_8c, 0);
        e->m_8c = NULL;
    }
    if (e->m_90) {
        COM_BURNOBJ_Release(e->m_90);
        e->m_90 = NULL;
    }
    for (unsigned int i = 0; i < e->m_numKids; i++)
        ED_ReleasePhys(e->m_kids[i]);
}

// GLOBAL: GAME 0x1022fc98
unsigned int g_edNumSlots;

// FUNCTION: GAME 0x100a0b20
s_ED_ent *ED_FindByType(unsigned int start, int type)
{
    if (start <= 1) {
        start = 1;
        int v = type;
        int vb = v;
    }
    for (; start < g_edNumSlots; start++) {
        if (g_edSlots[start] && g_edSlots[start]->m_ent && g_edSlots[start]->m_ent->m_7c == type)
            return g_edSlots[start]->m_ent;
    }
    start = start;
    return NULL;
}

struct s_ED_flags4 {
    int AnySet(unsigned char f);                    // 0x1008e760

    int m_00, m_04, m_08, m_0c;
};

// FUNCTION: GAME 0x1008e760
int s_ED_flags4::AnySet(unsigned char f)
{
    if ((f & 1) && m_00)
        return 1;
    if ((f & 2) && m_04)
        return 1;
    if ((f & 4) && m_08)
        return 1;
    if ((f & 8) && m_0c)
        return 1;
    return 0;
}

// GLOBAL: GAME 0x1054ef08
int g_1054ef08;
// GLOBAL: GAME 0x1054ef0c
int g_1054ef0c;
// GLOBAL: GAME 0x1054ef10
int g_1054ef10;
// GLOBAL: GAME 0x1054ef14
int g_1054ef14;
// GLOBAL: GAME 0x1054ef18
int g_1054ef18;
// GLOBAL: GAME 0x1054ef1c
float g_1054ef1c;
// GLOBAL: GAME 0x1054ef20
int g_1054ef20;
// GLOBAL: GAME 0x1054ef30
int g_1054ef30;
// GLOBAL: GAME 0x1054ef4c
int g_1054ef4c;
// GLOBAL: GAME 0x1054ef50
int g_1054ef50;
// GLOBAL: GAME 0x1054ef64
int g_1054ef64;
// GLOBAL: GAME 0x1054ef68
int g_1054ef68;
// GLOBAL: GAME 0x1054ef6c
int g_1054ef6c;

// FUNCTION: GAME 0x100a47d0
void ED_ResetView()
{
    g_1054ef08 = 1;
    g_1054ef0c = 0;
    g_1054ef10 = 0;
    g_1054ef14 = 0;
    g_1054ef18 = 0;
    g_1054ef1c = 10.0f;
    g_1054ef20 = 0;
    g_1054ef30 = 0;
    g_1054ef4c = 0;
    g_1054ef50 = -1;
    g_1054ef64 = 0;
    g_1054ef68 = 0;
    g_1054ef6c = 0;
}

void GAM_10089f50(c_ED_obj *o, int a, int b, int c, int d); // 0x10089f50

// FUNCTION: GAME 0x100d9f30
c_PHS_do *ED_FindPhys(s_ED_ent *e)
{
    if (e->m_88) {
        GAM_10089f50(e->m_80, 0, 1, 0, 0);
        return e->m_8c;
    }
    for (unsigned int i = 0; i < e->m_numKids; i++) {
        c_PHS_do *r = ED_FindPhys(e->m_kids[i]);
        if (r)
            return r;
    }
    return NULL;
}

// FUNCTION: GAME 0x1004b3f0
int c_ED_ent_list::ComSel_GetObj_0b()
{
    int v;
    int r = v; // the original also starts from the uninitialised value
    for (unsigned int i = 0; i < m_numSel; i++) {
        s_ED_ent *e = m_sel[i].m_ent;
        if (e) {
            e->m_80->Prop(0xb, &v);
            if (i == 0)
                r = v;
            else if (r != v)
                return 0;
        }
    }
    return r;
}

// FUNCTION: GAME 0x1004bb70
int c_ED_ent_list::ComSel_GetF04(float *out)
{
    float r = -1.0f;
    for (unsigned int i = 0; i < m_numSel; i++) {
        float *f = (float *)m_slots[m_sel[i].m_idx]->m_ent->m_80;
        if (r < 0.0f)
            r = f[1];
        else if (f[1] != r)
            return 0;
    }
    *out = r;
    return 1;
}

// FUNCTION: GAME 0x1004bc40
int c_ED_ent_list::ComSel_GetF10(float *out)
{
    float r = -1.0f;
    for (unsigned int i = 0; i < m_numSel; i++) {
        float *f = (float *)m_slots[m_sel[i].m_idx]->m_ent->m_80;
        if (r < 0.0f)
            r = f[4];
        else if (f[4] != r)
            return 0;
    }
    *out = r;
    return 1;
}

// FUNCTION: GAME 0x1004bcb0
int c_ED_ent_list::ComSel_GetF14(float *out)
{
    float r = -1.0f;
    for (unsigned int i = 0; i < m_numSel; i++) {
        float *f = (float *)m_slots[m_sel[i].m_idx]->m_ent->m_80;
        if (r < 0.0f)
            r = f[5];
        else if (f[5] != r)
            return 0;
    }
    *out = r;
    return 1;
}

// FUNCTION: GAME 0x1004bd20
int c_ED_ent_list::ComSel_GetF18(float *out)
{
    float r = -1.0f;
    for (unsigned int i = 0; i < m_numSel; i++) {
        float *f = (float *)m_slots[m_sel[i].m_idx]->m_ent->m_80;
        if (r < 0.0f)
            r = f[6];
        else if (f[6] != r)
            return 0;
    }
    *out = r;
    return 1;
}

// FUNCTION: GAME 0x1004bd90
int c_ED_ent_list::ComSel_GetF1c(float *out)
{
    float r = -1.0f;
    for (unsigned int i = 0; i < m_numSel; i++) {
        float *f = (float *)m_slots[m_sel[i].m_idx]->m_ent->m_80;
        if (r < 0.0f)
            r = f[7];
        else if (f[7] != r)
            return 0;
    }
    *out = r;
    return 1;
}

// FUNCTION: GAME 0x1004be00
int c_ED_ent_list::ComSel_GetF20(float *out)
{
    float r = -1.0f;
    for (unsigned int i = 0; i < m_numSel; i++) {
        float *f = (float *)m_slots[m_sel[i].m_idx]->m_ent->m_80;
        if (r < 0.0f)
            r = f[8];
        else if (f[8] != r)
            return 0;
    }
    *out = r;
    return 1;
}

// FUNCTION: GAME 0x1004bf00
float c_ED_ent_list::ComSel_GetObjF0c(float *out)
{
    float r = -1.0f;
    for (unsigned int i = 0; i < m_numSel; i++) {
        float *f = (float *)m_sel[i].m_ent->m_80;
        if (r < 0.0f) {
            r = f[3];
        } else if (f[3] != r) {
            if (out)
                *out = -1.0f;
            return -1.0f;
        }
    }
    if (out)
        *out = r;
    return r;
}

// FUNCTION: GAME 0x1004bf70
float c_ED_ent_list::ComSel_GetObjF10(float *out)
{
    float r = -1.0f;
    for (unsigned int i = 0; i < m_numSel; i++) {
        float *f = (float *)m_sel[i].m_ent->m_80;
        if (r < 0.0f) {
            r = f[4];
        } else if (f[4] != r) {
            if (out)
                *out = -1.0f;
            return -1.0f;
        }
    }
    if (out)
        *out = r;
    return r;
}

// FUNCTION: GAME 0x1004bfe0
float c_ED_ent_list::ComSel_GetObjF14(float *out)
{
    float r = -1.0f;
    for (unsigned int i = 0; i < m_numSel; i++) {
        float *f = (float *)m_sel[i].m_ent->m_80;
        if (r < 0.0f) {
            r = f[5];
        } else if (f[5] != r) {
            if (out)
                *out = -1.0f;
            return -1.0f;
        }
    }
    if (out)
        *out = r;
    return r;
}

// FUNCTION: GAME 0x1004b450
float c_ED_ent_list::ComSel_GetObjF_10()
{
    float v;
    float r;
    for (unsigned int i = 0; i < m_numSel; i++) {
        s_ED_ent *e = m_sel[i].m_ent;
        if (e) {
            e->m_80->Prop(0x10, &v);
            if (i == 0)
                r = v;
            else if (r != v)
                return -0.1f;
        }
    }
    return r;
}

// FUNCTION: GAME 0x1004b4c0
float c_ED_ent_list::ComSel_GetObjF_1e()
{
    float v;
    float r;
    for (unsigned int i = 0; i < m_numSel; i++) {
        s_ED_ent *e = m_sel[i].m_ent;
        if (e && e->m_80) {
            e->m_80->Prop(0x1e, &v);
            if (i == 0)
                r = v;
            else if (r != v)
                return -0.1f;
        }
    }
    return r;
}

s_ED_ent *ED_FindEnt(s_ED_ent *e, int a, int b);     // 0x100432d0

// STUB: GAME 0x1004a1f0 callee-save pushes placed after null checks in original
s_ED_ent *c_ED_ent_list::FindInSlot(unsigned int idx, int a, int b)
{
    s_ED_entSlot *slot = m_slots[idx];
    if (slot) {
        s_ED_ent *e = slot->m_ent;
        if (e) {
            if (a == e->m_50 && b == e->m_54)
                return e;
            for (unsigned int i = 0; i < e->m_numKids; i++) {
                if (e->m_kids[i]) {
                    s_ED_ent *r = ED_FindEnt(e->m_kids[i], a, b);
                    if (r)
                        return r;
                }
            }
            return NULL;
        }
    }
    return NULL;
}

// GLOBAL: GAME 0x106a2c24
int g_106a2c24;
extern int g_1020da78[0x47];

// FUNCTION: GAME 0x1007b060
void ED_RegisterAllNames(int force)
{
    if (!force && !g_106a2c24 || !g_1020da78[0])
        return;
    ED_RegisterNames(g_edRoot);
}

extern c_ED_ent_list g_1022fc70;

inline int ED_IsType(s_ED_ent *e, int t) { return e->m_7c == t; }

// STUB: GAME 0x10039fe0 original keeps the count and list in edx/edi, slots pointer reloaded in the loop
void ED_DeselectType11()
{
    unsigned int i;
    do {
        for (i = 0; i < g_1022fc70.m_numSel; i++) {
            if (!g_1022fc70.m_sel[i].m_ent
                    ? ED_IsType(g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_idx]->m_ent, 0x11)
                    : ED_IsType(g_1022fc70.m_sel[i].m_ent, 0x11)) {
                s_ED_sel s = g_1022fc70.m_sel[i];
                g_1022fc70.Remove(&s);
                break;
            }
        }
    } while (i != g_1022fc70.m_numSel);
}

struct s_ED_entP {
    int *m_00;
};

inline int ED_IsRoot0d(s_ED_ent *e) { return e->m_7c == 0xd && !*((s_ED_entP *)e)->m_00; }

// STUB: GAME 0x1003a070 original keeps the count and list in edx/edi, slots pointer reloaded in the loop
void ED_DeselectRootType0d()
{
    unsigned int i;
    do {
        for (i = 0; i < g_1022fc70.m_numSel; i++) {
            if (!g_1022fc70.m_sel[i].m_ent
                    ? ED_IsRoot0d(g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_idx]->m_ent)
                    : ED_IsRoot0d(g_1022fc70.m_sel[i].m_ent)) {
                s_ED_sel s = g_1022fc70.m_sel[i];
                g_1022fc70.Remove(&s);
                break;
            }
        }
    } while (i != g_1022fc70.m_numSel);
}

class c_ED_selAdd {
public:
    void Add(s_ED_sel *s);                          // 0x1004ac10
};

struct s_ED_lmO {
    int _00;
    unsigned int m_04;
    unsigned char _08[0xc];
    int m_14;
    int _18;
    int m_1c;
    int m_20;
    int m_24;
};

// FUNCTION: GAME 0x1007b1a0
void ED_SelectNoLm(s_ED_ent *e, int idx)
{
    if (e->m_58 & 0x200)
        return;
    if (e->m_7c == 1) {
        s_ED_lmO *o = (s_ED_lmO *)e->m_80;
        if (o) {
            switch (o->m_14) {
            case 2:
                break;
            default:
                if (!o->m_24 && o->m_04 & 2 && !o->m_20 && o->m_1c) {
                    s_ED_sel s;
                    s.m_idx = idx;
                    s.m_ent = e;
                    ((c_ED_selAdd *)&g_1022fc70)->Add(&s);
                }
            }
        }
    }
    for (unsigned int i = 0; i < e->m_numKids; i++)
        if (!(e->m_kids[i]->m_58 & 8))
            ED_SelectNoLm(e->m_kids[i], idx);
}

// FUNCTION: GAME 0x1007b230
void ED_SelectLm(s_ED_ent *e, int idx)
{
    if (e->m_58 & 0x200)
        return;
    if (e->m_7c == 1) {
        s_ED_lmO *o = (s_ED_lmO *)e->m_80;
        if (o) {
            switch (o->m_14) {
            case 2:
                break;
            default:
                if (!o->m_24 && o->m_04 & 2 && o->m_20 && o->m_1c) {
                    s_ED_sel s;
                    s.m_idx = idx;
                    s.m_ent = e;
                    ((c_ED_selAdd *)&g_1022fc70)->Add(&s);
                }
            }
        }
    }
    for (unsigned int i = 0; i < e->m_numKids; i++)
        if (!(e->m_kids[i]->m_58 & 8))
            ED_SelectLm(e->m_kids[i], idx);
}

struct s_GAM_tree58;
int GAM_Tree58Find(s_GAM_tree58 *p);                // 0x1004a260

struct s_ED_entR {
    s_GAM_tree58 *m_00;
    unsigned char _04[0x54];
    unsigned int m_58;
    unsigned char _5c[0x3c];
    int m_98;
};

inline int ED_RootIdx(s_ED_entR *e)
{
    if (e->m_58 & 8)
        return e->m_98;
    if (e->m_00)
        return GAM_Tree58Find(e->m_00);
    return -1;
}

// GLOBAL: GAME 0x104f59ac
short g_104f59ac;
// GLOBAL: GAME 0x1054eff0
s_ED_ent *g_1054eff0[1];

// FUNCTION: GAME 0x1008e7c0
void ED_CollectType9()
{
    g_104f59ac = 0;
    for (unsigned int i = 0; i < g_1022fc70.m_numSel; i++) {
        int idx;
        if (g_1022fc70.m_sel[i].m_ent)
            idx = ED_RootIdx((s_ED_entR *)g_1022fc70.m_sel[i].m_ent);
        else
            idx = g_1022fc70.m_sel[i].m_idx;
        s_ED_entSlot *sl = g_1022fc70.m_slots[idx];
        if (sl && sl->m_ent && sl->m_ent->m_7c == 9)
            g_1054eff0[g_104f59ac++] = sl->m_ent;
    }
}

struct s_ED_slotN {
    s_ED_slotN()
    {
        m_00 = 0;
        m_08 = 0;
        m_04 = 0;
    }

    int m_00;
    int m_04;
    int m_08;
};

class c_ED_slotTab {
public:
    void GrowSlots(unsigned int n);                 // 0x1004a960
    unsigned int AddSlot(unsigned int idx);         // 0x1004a860
    void GrowSel(unsigned int n);                   // 0x1004aac0

    unsigned int m_cap;             // +0x00
    unsigned char _04[0xc];
    unsigned int m_capSel;          // +0x10
    unsigned char _14[0x10];
    s_ED_slotN **m_slots;           // +0x24
    unsigned int m_numSlots;        // +0x28
    s_ED_sel *m_sel;                // +0x2c
    unsigned int m_numSel;          // +0x30
};

extern HANDLE g_heap;

// FUNCTION: GAME 0x1004a960
void c_ED_slotTab::GrowSlots(unsigned int n)
{
    s_ED_slotN **p = (s_ED_slotN **)HeapAlloc(g_heap, 0, (m_cap + n) * 4);
    memset(p + m_cap, 0, n * 4);
    if (m_slots) {
        memcpy(p, m_slots, m_cap * 4);
        if (m_slots)
            HeapFree(g_heap, 0, m_slots);
    }
    m_slots = p;
    m_cap += n;
}

// FUNCTION: GAME 0x1004aac0
void c_ED_slotTab::GrowSel(unsigned int n)
{
    s_ED_sel *p = (s_ED_sel *)HeapAlloc(g_heap, 0, (m_capSel + n) * 8);
    memset(p + m_capSel, 0, n * 8);
    if (m_sel) {
        memcpy(p, m_sel, m_capSel * 8);
        if (m_sel)
            HeapFree(g_heap, 0, m_sel);
    }
    m_sel = p;
    m_capSel += n;
}

class c_ED_selTab {
public:
    void Grow(unsigned int n);                      // 0x1004aa00

    int _00;
    s_ED_sel *m_sel;                // +0x04
    unsigned int m_cap;             // +0x08
};

// FUNCTION: GAME 0x1004aa00
void c_ED_selTab::Grow(unsigned int n)
{
    s_ED_sel *p = (s_ED_sel *)HeapAlloc(g_heap, 0, (m_cap + n) * 8);
    memset(p + m_cap, 0, n * 8);
    if (m_sel) {
        memcpy(p, m_sel, m_cap * 8);
        if (m_sel)
            HeapFree(g_heap, 0, m_sel);
    }
    m_sel = p;
    m_cap += n;
}

// FUNCTION: GAME 0x1004a860
unsigned int c_ED_slotTab::AddSlot(unsigned int idx)
{
    unsigned int i;
    if (!idx) {
        for (i = 1; i < m_cap; i++)
            if (!m_slots[i])
                break;
    } else
        i = idx;
    while (i >= m_cap)
        GrowSlots(1000);
    if (i >= m_numSlots)
        m_numSlots = i + 1;
    m_slots[i] = new s_ED_slotN;
    return i;
}

struct s_ED_lmSrc {
    unsigned char _00[0xc];
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
};

struct s_ED_lmObj2 {
    int _00;
    int m_04;
    unsigned char _08[0x20];
    s_ED_lmSrc *m_28;
    unsigned char _2c[0x10];
    int m_3c;
};

struct s_ED_lmRec {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    s_ED_lmRec *m_next;             // +0x20
    int _24;
};

// FUNCTION: GAME 0x1004a290
s_ED_lmRec *ED_CollectLm(s_ED_ent *e)
{
    s_ED_lmRec *r;
    s_ED_lmObj2 *o;
    if (e->m_7c == 1 && (o = (s_ED_lmObj2 *)e->m_80) != NULL) {
            r = (s_ED_lmRec *)HeapAlloc(g_heap, 0, 0x28);
            r->m_00 = e->m_50;
            r->m_04 = e->m_54;
            r->m_08 = o->m_28->m_18;
            r->m_0c = o->m_28->m_14;
            r->m_10 = o->m_28->m_0c;
            r->m_14 = o->m_04;
            r->m_18 = o->m_28->m_10;
            r->m_1c = o->m_3c;
            o->m_3c = 0;
            r->m_next = NULL;
    } else
        r = NULL;
    for (unsigned int i = 0; i < e->m_numKids; i++) {
        s_ED_lmRec *k = ED_CollectLm(e->m_kids[i]);
        if (k) {
            if (r) {
                s_ED_lmRec *t = k;
                while (t->m_next)
                    t = t->m_next;
                t->m_next = r;
            }
            r = k;
        }
    }
    return r;
}

struct s_ED_cmd {
    int m_size;                     // +0x00
    s_ED_cmd *m_next;               // +0x04
    s_ED_cmd *m_prev;               // +0x08
    int m_type;                     // +0x0c
    int m_time;                     // +0x10
    int m_14;                       // +0x14
};

// GLOBAL: GAME 0x1054dac4
int g_1054dac4;
// GLOBAL: GAME 0x1054ef00
s_ED_cmd *g_1054ef00;
extern int g_1025324c;
// GLOBAL: GAME 0x1054eef8
s_ED_cmd *g_1054eef8;
// GLOBAL: GAME 0x1054eefc
s_ED_cmd *g_1054eefc;
// GLOBAL: GAME 0x1054eee8
unsigned int g_1054eee8;

inline void ED_CmdFreeList(s_ED_cmd *p)
{
    while (p) {
        s_ED_cmd *n = p->m_next;
        if (p)
            HeapFree(g_heap, 0, p);
        p = n;
    }
}

inline void ED_CmdAdd(s_ED_cmd *c)
{
    if (g_1054ef00) {
        ED_CmdFreeList(g_1054ef00);
        g_1054ef00 = NULL;
    }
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
    g_1054eee8 |= 3;
}

class c_ED_selWp {
public:
    void SetWpFlags(unsigned long f);               // 0x1004b8c0

    unsigned char _00[0x24];
    s_ED_entSlot **m_slots;         // +0x24
    unsigned int m_numSlots;        // +0x28
    s_ED_sel *m_sel;                // +0x2c
    unsigned int m_numSel;          // +0x30
};

// FUNCTION: GAME 0x1004b8c0
void c_ED_selWp::SetWpFlags(unsigned long f)
{
    if (!m_numSel)
        return;
    if (!g_1054dac4) {
        s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_heap, 0, sizeof(s_ED_cmd));
        c->m_type = 0x43;
        c->m_size = 0x18;
        c->m_14 = f;
        ED_CmdAdd(c);
    }
    for (unsigned int i = 0; i < m_numSel; i++)
        if (!m_sel[i].m_ent)
            COM_WP_SetFlags(*(unsigned short *)&m_slots[m_sel[i].m_idx]->m_ent->m_80, f);
}

class c_ED_cmdRun {
public:
    void Run(s_ED_cmd *c);                          // 0x10047660
};

// STUB: GAME 0x100747c0 ebx-as-zero register choice in the flag store
void ED_CmdFlags(int a, int b, int d, int e, int f, int g, int h)
{
    s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_heap, 0, sizeof(s_ED_cmd));
    c->m_14 = 0;
    c->m_type = 0x40;
    c->m_size = 0x18;
    c->m_14 = a ? 1 : 0;
    if (b)
        c->m_14 += 2;
    if (d)
        c->m_14 += 4;
    if (e)
        c->m_14 += 0x10;
    if (f)
        c->m_14 += 0x20;
    if (g)
        c->m_14 += 0x40;
    if (h)
        c->m_14 += 0x80;
    ED_CmdAdd(c);
    ((c_ED_cmdRun *)&g_1022fc70)->Run(c);
}

// FUNCTION: GAME 0x1007a350
void ED_FreeEntData(s_ED_ent *e)
{
    switch (e->m_7c) {
    case 0x101:
        if (e->m_80) {
            HeapFree(g_heap, 0, e->m_80);
            e->m_80 = NULL;
        }
        break;
    case 0x102:
        if (e->m_80) {
            HeapFree(g_heap, 0, e->m_80);
            e->m_80 = NULL;
        }
        break;
    case 0x103:
        if (e->m_80) {
            HeapFree(g_heap, 0, e->m_80);
            e->m_80 = NULL;
        }
        break;
    case 0x105:
        if (e->m_80) {
            HeapFree(g_heap, 0, e->m_80);
            e->m_80 = NULL;
        }
        break;
    }
}

struct s_ED_selGroup {
    char m_name[0x20];
    unsigned int m_num;             // +0x20
    s_ED_sel *m_sel;                // +0x24
    int m_28;
};

class c_ED_selGroups {
public:
    int AddGroup(char *name);                       // 0x10088380

    int m_num;
    s_ED_selGroup m_groups[1];
};

// FUNCTION: GAME 0x10088380
int c_ED_selGroups::AddGroup(char *name)
{
    s_ED_selGroup *g = &m_groups[m_num++];
    if (strlen(name) >= 0x20)
        name[0x1f] = 0;
    strcpy(g->m_name, name);
    g->m_num = g_1022fc70.m_numSel;
    g->m_sel = (s_ED_sel *)HeapAlloc(g_heap, 0, g->m_num * 8);
    memcpy(g->m_sel, g_1022fc70.m_sel, g->m_num * 8);
    g->m_28 = 10;
    return m_num - 1;
}

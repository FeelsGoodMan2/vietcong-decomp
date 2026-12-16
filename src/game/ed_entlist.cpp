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
    unsigned char _19[0x7];
    unsigned int m_20;              // +0x20
};

struct s_ED_ent {
    unsigned char _00[0x7c];
    int m_7c;                       // +0x7c
    c_ED_obj *m_80;                 // +0x80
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
    void ComSel_SetObj_ReflType(int v);             // 0x1004b530
    void ComSel_SetObj_DBType(int v);               // 0x1004b590
    int ComSel_GetObj_14();                         // 0x1004b5f0
    int ComSel_GetId(int *out);                     // 0x1004bbe0
    unsigned int ComSel_ClearFlags(unsigned int f); // 0x1004beb0
    int ComSel_GetByte18(char *out);                // 0x1004c050

    unsigned char _00[0x24];
    s_ED_entSlot **m_slots;         // +0x24
    unsigned char _28[0x4];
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

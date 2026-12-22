// Editor: status bar text, replacing an entity's BES file, collecting used files.
#include <windows.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_BES_Sector;
class I3D_obj;
struct s_ED_cnt { int *m_0, *m_4; };
struct s_ED_mesh { int _00[3]; float m_c; int m_10; float m_14, m_18; };
struct s_ED_link { int m_0; s_ED_link *m_4; };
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
    unsigned int m_4;
    int _08[8];
    s_ED_mesh *m_28;
    int _2c[4];
    s_ED_link *m_3c;
};
struct s_ED_pos { int m[9]; };
struct s_ED_node { int _00[0x17]; s_ED_pos *m_5c; int m_60; int m_64; };
struct s_NOD {
    s_NOD *m_0;
    s_ED_node *m_4;
    char m_8[0x48];
    int m_50, m_54;
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    c_ED_obj *m_80;
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) I3D_obj *BES_OBJ_GetCurLodDstr(I3D_obj *o, unsigned long *n);
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void COM_CreateDirectory(char *s);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) void COM_TXT_CutFilename(char *s);
__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long fl);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long len);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) int COM_SPO_GetSectorBoundingSphere(s_NOD *n, c_Vector3 *c, float *r);
__declspec(dllimport) void COM_SPO_UpdateSectorItemsDependences(s_NOD *n, c_Vector3 *c, float *r, unsigned int num);
__declspec(dllimport) void COM_SPO_ClearLightsSectors(s_NOD *n, c_Vector3 *c, float *r, unsigned int num);
__declspec(dllimport) void COM_SPO_UpdateSectorDependances(s_BES_Sector *s);
__declspec(dllimport) void BES_UpdateSecList(s_NOD *n);

struct s_ED_nodId { int m_0, m_4; };
struct s_ED_lmRec {
    s_ED_nodId m_0;
    float m_8, m_c;
    float m_10;
    unsigned int m_14;
    int m_18;
    s_ED_link *m_1c;
    s_ED_lmRec *m_20;
    int _24;
};
s_ED_lmRec *ED_CollectLm(s_NOD *e);                 // 0x1004a290
s_NOD *ED_FindEnt(s_NOD *e, int a, int b);          // 0x100432d0
void ED_UpdateSectorDeps(s_NOD *e);                 // 0x1004a350
void ED_CountTree(s_NOD *e, s_ED_cnt *c);           // 0x1004ba00

struct s_ED_slot {
    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
    int Load(unsigned int id, int a, char *name, int b); // 0x10043bf0
    char *m_0;
    int _04;
    s_NOD *m_8;
};
struct s_ED_sel { int m_0; s_NOD *m_4; };
struct s_ED_file { char *m_0; int m_4; };

extern HANDLE g_1077774c;
extern c_Vector3 g_102256e8[];
extern float g_1022c110[];

class c_ED_ent_listB {
public:
    void ChangeBES_File(unsigned int id, char *name, int noLm, int keepName); // 0x1004a390
    void Collect(int onlySel, int cut, int max);    // 0x10049a40
    void Detach(s_NOD *n);                          // 0x10047890
    void UniqueName(unsigned int id, int a);        // 0x10044710
    unsigned int AddSlot(unsigned int id);          // 0x1004a860
    int FindEntSlot(s_NOD *e)
    {
        for (unsigned int i = 0; i < m_28; i++) {
            if (m_24[i] && m_24[i]->m_8 == e)
                return i;
        }
        return -1;
    }
    s_NOD *FindInSlot(unsigned int idx, s_ED_nodId t)
    {
        s_ED_slot *slot = m_24[idx];
        if (slot) {
            s_NOD *e = slot->m_8;
            if (e) {
                if (t.m_0 == e->m_50 && t.m_4 == e->m_54)
                    return e;
                for (unsigned int i = 0; i < e->m_68; i++) {
                    if (e->m_6c[i]) {
                        s_NOD *r = ED_FindEnt(e->m_6c[i], t.m_0, t.m_4);
                        if (r)
                            return r;
                    }
                }
                return NULL;
            }
        }
        return NULL;
    }
    void Free(unsigned int id)
    {
        if (m_24[id]->m_8)
            Detach(m_24[id]->m_8);
        m_24[id]->Prop(0x63, 0, 0);
        m_24[id] = 0;
    }
    char *FirstName()
    {
        s_NOD *e;
        if (!m_30)
            return 0;
        e = m_2c[0].m_4;
        if (!e)
            e = m_24[m_2c[0].m_0]->m_8;
        return e->m_8;
    }
    int m_0;
    s_ED_file *m_4;
    unsigned int m_8;
    unsigned int m_c;
    int _10[4];
    s_NOD *m_20;
    s_ED_slot **m_24;
    unsigned int m_28;
    s_ED_sel *m_2c;
    unsigned int m_30;
};
extern c_ED_ent_listB g_1022fc70;

class c_GAM_drvB {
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
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual int IsEditor();                         // +0x58
};
extern c_GAM_drvB *g_1077748c;
extern HWND g_106ab764;
extern unsigned int g_106ab768;
extern int g_106ab774;
extern unsigned int g_106ab778;
extern unsigned int g_101fc3cc;

inline void ED_SetStatus(int part, char *s)
{
    SendMessageA(g_106ab764, 0x401, part, (LPARAM)s);
}

// FUNCTION: GAME 0x1004ce20
int ED_StatusMode()
{
    if (g_106ab764 && g_1077748c && g_1077748c->IsEditor() == 1) {
        switch (g_106ab768) {
        case 0:
            if (!g_106ab774)
                ED_SetStatus(0, "Select");
            else
                ED_SetStatus(0, "SubSelect");
            break;
        case 1:
            ED_SetStatus(0, "Move");
            break;
        case 6:
            ED_SetStatus(0, "Duplicate");
            break;
        case 2:
            switch (g_101fc3cc) {
            case 0:
                ED_SetStatus(0, "RotateX");
                break;
            case 1:
                ED_SetStatus(0, "RotateY");
                break;
            case 2:
                ED_SetStatus(0, "RotateZ");
                break;
            case 3:
                ED_SetStatus(0, "RotateLX");
                break;
            case 4:
                ED_SetStatus(0, "RotateLY");
                break;
            case 5:
                ED_SetStatus(0, "RotateLZ");
                break;
            }
            break;
        case 3:
            switch (g_106ab778) {
            case 0:
                ED_SetStatus(0, "ScaleU");
                break;
            case 1:
                ED_SetStatus(0, "ScaleX");
                break;
            case 2:
                ED_SetStatus(0, "ScaleY");
                break;
            case 3:
                ED_SetStatus(0, "ScaleZ");
                break;
            }
            break;
        case 4:
            ED_SetStatus(0, "Set parent");
            break;
        case 8:
            ED_SetStatus(0, "Select sector");
            break;
        case 7:
            ED_SetStatus(0, "Ruler");
            break;
        case 5:
            ED_SetStatus(0, "Placeator");
            break;
        case 9:
            ED_SetStatus(0, "Pipeta");
            break;
        case 0xa:
            ED_SetStatus(0, "Align");
            break;
        case 0xb:
            ED_SetStatus(0, "Snap");
            break;
        default:
            ED_SetStatus(0, "Unknown!!!");
            break;
        }
    }
    return 1;
}

#define ED_COUNT_NODE(n) \
    if (e->m_7c == 1 && e->m_80) { \
        c_ED_obj *o = (c_ED_obj *)BES_OBJ_GetCurLodDstr((I3D_obj *)e->m_80, &n); \
        if (o) \
            o->Prop(0x18, &c); \
    }
inline void ED_CountSel(int *a, int *b)
{
    s_ED_cnt c;
    unsigned long n1, n2;
    c.m_4 = b;
    c.m_0 = a;
    for (unsigned int i = 0; i < g_1022fc70.m_30; i++) {
        s_NOD *e = g_1022fc70.m_2c[i].m_4;
        if (e) {
            ED_COUNT_NODE(n1)
        } else {
            e = g_1022fc70.m_24[g_1022fc70.m_2c[i].m_0]->m_8;
            ED_COUNT_NODE(n2)
            for (unsigned int k = 0; k < e->m_68; k++) {
                if (!(e->m_6c[k]->m_58 & 8))
                    ED_CountTree(e->m_6c[k], &c);
            }
        }
    }
}

// FUNCTION: GAME 0x1004d100
int ED_StatusSel()
{
    char s[100];
    int a, b;
    if (g_106ab764 && g_1077748c && g_1077748c->IsEditor() == 1) {
        int n = g_1022fc70.m_30;
        switch (n) {
        default:
            a = 0;
            b = 0;
            ED_CountSel(&a, &b);
            sprintf(s, "%d [%d/%d]", n, a, b);
            ED_SetStatus(1, s);
            break;
        case 1:
            a = 0;
            b = 0;
            ED_CountSel(&a, &b);
            sprintf(s, "%s [%d/%d]", g_1022fc70.FirstName(), a, b);
            ED_SetStatus(1, s);
            break;
        case 0:
            ED_SetStatus(1, "None");
            break;
        }
    }
    return 1;
}

// STUB: GAME 0x1004a390 register allocation (this in ebp, record in ebx in the original)
void c_ED_ent_listB::ChangeBES_File(unsigned int id, char *name, int noLm, int keepName)
{
    char old[256];
    int kids[16000];
    s_ED_pos pos;
    s_ED_lmRec *rec;
    unsigned int n, i;
    s_NOD *e = m_24[id]->m_8;
    strcpy(old, e->m_8);
    s_NOD *parent = e->m_0;
    n = 0;
    for (i = 0; i < e->m_68; i++) {
        s_NOD *k = e->m_6c[i];
        if (k->m_58 & 8) {
            kids[n++] = FindEntSlot(k);
            if (n == 16000)
                COM_message("c_ED_ent_list::ChangeBES_File() - mala chybka");
        }
    }
    m_24[id]->Prop(0x34, 0, m_20);
    pos = *e->m_4->m_5c;
    if (!noLm)
        rec = ED_CollectLm(e);
    Free(id);
    id = g_1022fc70.AddSlot(id);
    if (!g_1022fc70.m_24[id]->Load(id, 0, name, 0)) {
        COM_message("c_ED_ent_list::ChangeBES_File failed");
        g_1022fc70.Free(id);
        return;
    }
    e = m_24[id]->m_8;
    *e->m_4->m_5c = pos;
    e->m_4->m_64 |= 4;
    if (parent)
        m_24[id]->Prop(0x34, 0, parent);
    for (i = 0; i < n; i++)
        m_24[kids[i]]->Prop(0x34, 0, e);
    if (keepName == 1) {
        if (m_24[id]->m_8)
            strcpy(m_24[id]->m_8->m_8, old);
    } else {
        g_1022fc70.UniqueName(id, 0);
    }
    if (!noLm) {
        while (rec) {
            s_NOD *f = FindInSlot(id, rec->m_0);
            if (f) {
                c_ED_obj *o = f->m_80;
                o->m_28->m_18 = rec->m_8;
                o->m_28->m_18 = o->m_28->m_18 > 0.0f ? o->m_28->m_18 : 0.0f;
                o->m_28->m_14 = rec->m_c;
                o->m_28->m_14 = o->m_28->m_14 > 0.0f ? o->m_28->m_14 : 0.0f;
                o->m_28->m_c = rec->m_10;
                o->m_4 = (rec->m_14 & ~0x70) | (o->m_4 & 0x70);
                o->m_28->m_10 = rec->m_18;
                while (o->m_3c) {
                    s_ED_link *l = o->m_3c;
                    o->m_3c = l->m_4;
                    if (l)
                        HeapFree(g_1077774c, 0, l);
                }
                o->m_3c = rec->m_1c;
            }
            s_ED_lmRec *r = rec;
            rec = rec->m_20;
            if (r)
                HeapFree(g_1077774c, 0, r);
        }
    }
    unsigned int cnt, j;
    s_NOD *q = m_24[id]->m_8;
    cnt = COM_SPO_GetSectorBoundingSphere(q, g_102256e8, g_1022c110);
    if (q->m_7c == 0xd)
        COM_SPO_UpdateSectorDependances((s_BES_Sector *)q->m_80);
    for (j = 0; j < q->m_68; j++)
        ED_UpdateSectorDeps(q->m_6c[j]);
    cnt += COM_SPO_GetSectorBoundingSphere(q, &g_102256e8[cnt], &g_1022c110[cnt]);
    if (cnt) {
        COM_SPO_UpdateSectorItemsDependences(g_1022fc70.m_20, g_102256e8, g_1022c110, cnt);
        COM_SPO_ClearLightsSectors(g_1022fc70.m_20, g_102256e8, g_1022c110, cnt);
    }
    BES_UpdateSecList(q);
}

// FUNCTION: GAME 0x10049a40
void c_ED_ent_listB::Collect(int onlySel, int cut, int max)
{
    char name[512], out[512], dir[512];
    char *used;
    void *buf;
    unsigned int cap, size, i, k;
    FILE *f, *w;
    void *h;
    cap = 0;
    buf = 0;
    COM_INFW_Create();
    if (onlySel) {
        used = (char *)HeapAlloc(g_1077774c, 0, m_c);
        memset(used, 0, m_c);
        for (i = 0; i < m_30; i++) {
            if (m_24[m_2c[i].m_0]->m_0) {
                for (k = 0; k < m_c; k++) {
                    if (COM_TXT_strings_same(m_24[m_2c[i].m_0]->m_0, m_4[k].m_0)) {
                        used[k] = 1;
                        break;
                    }
                }
            }
        }
    } else {
        used = 0;
    }
    COM_CreateDirectory("Collect");
    if (max)
        f = fopen("Collect\\max_collect_info.txt", "wt");
    else
        f = fopen("Collect\\bes_collect_info.txt", "wt");
    for (i = 0; i < m_c; i++) {
        if (used && !used[i])
            continue;
        if (max) {
            strcpy(name, m_4[i].m_0);
            COM_TXT_CutFilenameExtension(name);
            strcat(name, ".max");
            if (!BF_FileExist(name)) {
                fprintf(f, "Not found: %s\n", name);
                continue;
            }
        } else {
            strcpy(name, m_4[i].m_0);
        }
        h = BF_FileOpen(name, 0);
        size = (unsigned int)BF_FileSize(h);
        if (size > cap) {
            if (buf)
                HeapFree(g_1077774c, 0, buf);
            buf = HeapAlloc(g_1077774c, 0, size);
            cap = size;
        }
        BF_FileRead(h, buf, size);
        BF_FileClose(h);
        if (cut) {
            sprintf(out, "Collect\\%s", name);
            strcpy(dir, out);
            COM_TXT_CutFilename(dir);
            COM_CreateDirectory(dir);
        } else {
            strcpy(dir, name);
            COM_TXT_leave_filename(dir);
            sprintf(out, "Collect\\%s", dir);
        }
        fprintf(f, "%s   ->  %s\n", name, out);
        COM_INFW_SetText(out);
        SetFileAttributesA(out, FILE_ATTRIBUTE_NORMAL);
        w = fopen(out, "wb");
        if (w) {
            fwrite(buf, 1, size, w);
            fclose(w);
        } else {
            COM_message("Cannot save: %s", out);
        }
    }
    COM_INFW_Release();
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    fclose(f);
}

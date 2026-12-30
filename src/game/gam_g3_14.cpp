// Group 14 (TODO_3): 10 small/medium functions (602 B - 883 B).
#include <windows.h>
#include <commctrl.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};

struct s_GAM_mat44 {
    s_GAM_mat44() {}
    s_GAM_mat44(const s_GAM_mat44 &o) { memcpy(this, &o, sizeof(*this)); }
    float m[16];
};

struct s_ED_trs {
    c_Vector3 pos;
    c_Vector3 rot;
    c_Vector3 scale;
};

struct s_ED_gizmoVtx {
    float x, y, z;
    unsigned int col;
};

struct s_lig_light;
struct s_lig_color {
    float r, g, b;
};

struct s_ED_lightApply14 {
    int _00[5];
    float r;
    float g;
    float b;
    float rad;
    float constF;
    float linearF;
    float cosTheta;
    float cosPhi;
};

struct s_GAM_desc14 {
    char *m_00;
    char *m_04;
    char *m_08;
    char *m_0c;
    char *m_10;
    int _14[13];
    s_GAM_desc14 *m_next;
    s_GAM_desc14 *m_prev;
    int _50;
};

struct s_GAM_b5List {
    char *m_00;
    char *m_04;
    char *m_08;
    s_GAM_desc14 *m_head;
};

struct s_ED_key14 {
    int m_id;
    c_Vector3 m_pos;
    int _10[8];
    s_ED_key14();                                   // 0x100256e0
};

struct s_ED_ang14 {
    int m_id;
    int _04[2];
};

class c_GUI_curve14 {
public:
    int _00[4];
    int SetTan(unsigned int i, c_Vector3 *v, int mode); // 0x10020e00
    int GetTan(unsigned int i, c_Vector3 *v, int mode); // 0x10020fd0
    int Remove(unsigned int i);                     // 0x100217e0
};

struct s_GAM_ptrArr14 {
    s_ED_key14 **m_data;
    int m_04;
    unsigned int m_count;
    unsigned int RemoveAt(unsigned int i);          // 0x1001ef20
};

class c_ED_tracks {
public:
    char _000[0x100];
    s_ED_key14 m_base;                              // +0x100 (0x30 bytes)
    char _130[0x58];
    int m_minFrame;                                 // +0x188
    int m_maxFrame;                                 // +0x18c
    char _190[0x14];
    int m_1a4;                                      // +0x1a4
    int m_mode;                                     // +0x1a8
    int _1ac;
    s_GAM_ptrArr14 m_keys1;                         // +0x1b0 (m_data=+0x1b0, m_count=+0x1b8)
    s_ED_ang14 **m_keys2;                           // +0x1bc
    int _1c0;
    unsigned int m_cnt2;                            // +0x1c4
    c_GUI_curve14 m_curve1;                         // +0x1c8 (0x10 bytes)
    c_GUI_curve14 m_curve2;                         // +0x1d8 (0x10 bytes)

    int Get(int id, s_ED_ang14 *out, int rel);      // 0x10024a00
    int GetItem(unsigned int idx, c_Vector3 *out, int type); // 0x10024f40
    int AddKey(s_ED_key14 *in, c_Vector3 *tan);     // 0x10025110
    int AddAng(s_ED_ang14 *in, c_Vector3 *tan);     // 0x10025b10
    unsigned int Count(int type);                   // 0x10025d20
    int Find(int id, int type);                     // 0x10025dc0
    int Remove(unsigned int idx, int type);         // 0x100273b0

    int Center(c_Vector3 *out);
    int Func_100253f0(int type, int a, int b, void *out);
};

class c_GAM_wnode14 {
public:
    c_GAM_wnode14 *m_parent;
    unsigned int m_numDeps;
    unsigned int **m_deps;
    s_GAM_mat44 m_world;
    char _4c[0x10];
    s_ED_trs *m_trs;
    int _60;
    unsigned int m_flags;
    s_GAM_mat44 *m_68;

    s_GAM_mat44 GetWorld();                         // 0x10032ee0
    int IsHidden();                                 // 0x100332c0
};

struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode14 *m_4;
    char _08[0x74];
    int m_7c;
    void *m_80;
};

struct s_ED_slot {
    int _00[2];
    s_NOD *m_8;

    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
    int Load(unsigned int id, int a, char *name, int b); // 0x10043bf0
};

struct s_ED_sel {
    int m_0;
    s_NOD *m_4;
};

class c_ED_ent_list {
public:
    int _00[9];
    s_ED_slot **m_slots;
    int _28;
    s_ED_sel *m_sel;
    unsigned int m_numSel;

    void UniqueName(unsigned int id, int a);        // 0x10044710
    void Detach(s_NOD *n);                          // 0x10047890
    unsigned int AddSlot(unsigned int idx);         // 0x1004a860
    void Add(s_ED_sel *s);                          // 0x1004ac10

    void Func_10047370(s_ED_lightApply14 *p);
};

struct s_ED_win14 {
    HWND m_hwnd;
    HWND m_tab;
    int m_08;
    HWND m_0c;
    char _10[0x120];
    int m_tabs[12];
    char _160[0x24];
};

struct s_ED_group14 {
    char m_name[0x20];
    unsigned int m_count;
    s_ED_sel *m_sel;
    int m_28;
};

struct s_ED_para14 {
    int m_groupIdx;
    float m_offset;
    c_Vector3 m_dir;
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv14 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7(); virtual void C8(); virtual void C9();
    V10(D) V10(E)
    virtual void DrawPrim(void *v, int cnt, int fvf, int type, int a, int b, int c, int d); // +0xc8 (50)
    virtual void F1(); virtual void F2(); virtual void F3(); virtual void F4();
    virtual void F5(); virtual void F6(); virtual void F7(); virtual void F8(); virtual void F9();
    V10(G)
    virtual void H0(); virtual void H1(); virtual void H2(); virtual void H3(); virtual void H4(); virtual void H5();
    virtual void SetTex(int t);                     // +0x130 (76)
};

__declspec(dllimport) s_lig_color *LIG_LIGHT_GetColor(s_lig_light *);
__declspec(dllimport) void LIG_LIGHT_SetRadius(s_lig_light *, float);
__declspec(dllimport) void LIG_LIGHT_SetConstF(s_lig_light *, float);
__declspec(dllimport) void LIG_LIGHT_SetLinearF(s_lig_light *, float);
__declspec(dllimport) void LIG_LIGHT_SetCosTheta(s_lig_light *, float);
__declspec(dllimport) void LIG_LIGHT_SetCosPhi(s_lig_light *, float);
__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) void INP_Clear(int);
__declspec(dllimport) int INP_GetKey(unsigned long);
__declspec(dllimport) void COM_WPOS_Get(unsigned long, RECT *, unsigned long *);
__declspec(dllimport) void COM_WPOS_Set(unsigned long, RECT *, unsigned long);

int GAM_StrLen(const char *s);                      // 0x10023340
int GUI_ParseFloat(float *out, char *s);            // 0x10023470
int ED_KeyAdd(s_ED_key14 *a, s_ED_key14 *b, s_ED_key14 *out); // 0x1002a650
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b); // 0x10033250
HMENU GAM_FindMenu(HMENU m, UINT id);               // 0x10038a30
int GAM_10038b30(c_Vector3 *from, s_NOD **list, unsigned int num, s_NOD **skip, c_Vector3 *dir, float *best); // 0x10038b30
void ED_MatFromAngles(s_GAM_mat44 *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz); // 0x1003a520
int ED_StatusMode();                                // 0x1004ce20
void ED_WIN_OnSelChanged(int force);                // 0x1004f110
void ED_WIN_Layout();                               // 0x1004f260
void ED_WIN_Init(HWND w);                           // 0x1004f380
void GAM_1005baf0(int a, LPARAM b);                 // 0x1005baf0
int GAM_10090940(FILE *f, s_NOD *n);                // 0x10090940
s_GAM_desc14 *GAM_DescCopy(s_GAM_desc14 *s);        // 0x100976c0
void GAM_FreeBuf5(s_GAM_desc14 *b);                 // 0x10097a40

extern unsigned int g_101fc3cc;
extern s_ED_gizmoVtx g_101fda70[6];
extern HWND g_10224328;
extern c_ED_ent_list g_1022fc70;
extern s_NOD *g_1022fc90;
extern s_ED_slot **g_1022fc94;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern s_NOD **g_10393758;
extern s_NOD **g_103952bc;
extern HWND g_1039570c;
extern char g_1054cbbc[];
extern int g_1054dac4;
extern s_ED_win14 g_106a1e78;
extern s_ED_group14 g_106a2cb4[];
extern unsigned int g_106ab768;
extern unsigned int g_106ab778;
extern c_GAM_drv14 *g_1077748c;
extern HANDLE g_1077774c;

// STUB: GAME 0x10039d70 26.6% orthonormal basis x87/stack layout
void GAM_10039d70(c_Vector3 *origin, c_Vector3 *axis)
{
    c_Vector3 u, v;
    s_ED_gizmoVtx out[6];

    if (axis->x == 0.0f && axis->y == 0.0f) {
        u.x = 0.0f;
        u.y = 1.0f;
        u.z = 0.0f;
        v.x = -axis->z;
        v.y = 0.0f;
        v.z = 0.0f;
    } else {
        c_Vector3 a = *axis;
        u.x = 0.0f - a.y;
        u.y = a.x - 0.0f;
        u.z = 0.0f;
        v.x = u.z * axis->y - u.y * axis->z;
        v.y = u.x * axis->z - u.z * axis->x;
        v.z = u.y * axis->x - u.x * axis->y;
    }

    float lu = (float)sqrt(u.z * u.z + u.y * u.y + u.x * u.x);
    if (lu > 0.0f) {
        float inv = 1.0f / lu;
        u.x *= inv;
        u.y *= inv;
        u.z *= inv;
    }

    float lv = (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
    if (lv > 0.0f) {
        float inv = 1.0f / lv;
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }

    for (int i = 0; i < 6; i++) {
        out[i].x = u.x * g_101fda70[i].y + v.x * g_101fda70[i].z + g_101fda70[i].x * axis->x + origin->x;
        out[i].y = u.y * g_101fda70[i].y + v.y * g_101fda70[i].z + g_101fda70[i].x * axis->y + origin->y;
        out[i].z = u.z * g_101fda70[i].y + v.z * g_101fda70[i].z + g_101fda70[i].x * axis->z + origin->z;
        out[i].col = g_101fda70[i].col;
    }

    g_1077748c->SetTex(0);
    g_1077748c->DrawPrim(out, 3, 0x42, 2, 0, 0, 1, 1);
}

static __forceinline s_lig_light *SelLight(c_ED_ent_list *l, unsigned int i)
{
    return (s_lig_light *)l->m_slots[l->m_sel[i].m_0]->m_8->m_80;
}

static __forceinline void SetRed(c_ED_ent_list *l, float v)
{
    for (unsigned int i = 0; i < l->m_numSel; i++)
        LIG_LIGHT_GetColor(SelLight(l, i))->r = v;
}

static __forceinline void SetGreen(c_ED_ent_list *l, float v)
{
    for (unsigned int i = 0; i < l->m_numSel; i++)
        LIG_LIGHT_GetColor(SelLight(l, i))->g = v;
}

static __forceinline void SetBlue(c_ED_ent_list *l, float v)
{
    for (unsigned int i = 0; i < l->m_numSel; i++)
        LIG_LIGHT_GetColor(SelLight(l, i))->b = v;
}

// FUNCTION: GAME 0x10047370
void c_ED_ent_list::Func_10047370(s_ED_lightApply14 *p)
{
    unsigned int i;

    if (p->r >= 0.0f)
        SetRed(this, p->r);
    if (p->g >= 0.0f)
        SetGreen(this, p->g);
    if (p->b >= 0.0f)
        SetBlue(this, p->b);
    if (p->rad >= 0.0f) {
        float v = p->rad;
        for (i = 0; i < m_numSel; i++)
            LIG_LIGHT_SetRadius((s_lig_light *)m_slots[m_sel[i].m_0]->m_8->m_80, v);
    }
    if (*(unsigned int *)&p->constF != 0xe0ad78ec) {
        float v = p->constF;
        for (i = 0; i < m_numSel; i++)
            LIG_LIGHT_SetConstF((s_lig_light *)m_slots[m_sel[i].m_0]->m_8->m_80, v);
    }
    if (*(unsigned int *)&p->linearF != 0xe0ad78ec) {
        float v = p->linearF;
        for (i = 0; i < m_numSel; i++)
            LIG_LIGHT_SetLinearF((s_lig_light *)m_slots[m_sel[i].m_0]->m_8->m_80, v);
    }
    if (p->cosTheta < 2.0f) {
        float v = p->cosTheta;
        for (i = 0; i < m_numSel; i++)
            LIG_LIGHT_SetCosTheta((s_lig_light *)m_slots[m_sel[i].m_0]->m_8->m_80, v);
    }
    if (p->cosPhi < 2.0f) {
        float v = p->cosPhi;
        for (i = 0; i < m_numSel; i++)
            LIG_LIGHT_SetCosPhi((s_lig_light *)m_slots[m_sel[i].m_0]->m_8->m_80, v);
    }
}

// FUNCTION: GAME 0x10097d90
s_GAM_b5List *ED_CloneB5List(s_GAM_b5List *src)
{
    s_GAM_b5List *dst = (s_GAM_b5List *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_b5List));
    if (!dst)
        return 0;

    if (src->m_00) {
        dst->m_00 = (char *)HeapAlloc(g_1077774c, 0, strlen(src->m_00) + 1);
        if (!dst->m_00) {
            HeapFree(g_1077774c, 0, dst);
            return 0;
        }
        strcpy(dst->m_00, src->m_00);
    } else {
        dst->m_00 = 0;
    }

    if (src->m_04) {
        dst->m_04 = (char *)HeapAlloc(g_1077774c, 0, strlen(src->m_04) + 1);
        if (!dst->m_04) {
            if (dst->m_00) {
                HeapFree(g_1077774c, 0, dst->m_00);
                dst->m_00 = 0;
            }
            HeapFree(g_1077774c, 0, dst);
            return 0;
        }
        strcpy(dst->m_04, src->m_04);
    } else {
        dst->m_04 = 0;
    }

    if (src->m_08) {
        dst->m_08 = (char *)HeapAlloc(g_1077774c, 0, strlen(src->m_08) + 1);
        if (!dst->m_08) {
            if (dst->m_00) {
                HeapFree(g_1077774c, 0, dst->m_00);
                dst->m_00 = 0;
            }
            if (dst->m_04) {
                HeapFree(g_1077774c, 0, dst->m_04);
                dst->m_04 = 0;
            }
            HeapFree(g_1077774c, 0, dst);
            return 0;
        }
        strcpy(dst->m_08, src->m_08);
    } else {
        dst->m_08 = 0;
    }

    dst->m_head = 0;
    if (src->m_head) {
        s_GAM_desc14 *it = src->m_head;
        while (it->m_next)
            it = it->m_next;
        while (it) {
            s_GAM_desc14 *cp = GAM_DescCopy(it);
            if (!cp) {
                while (dst->m_head) {
                    s_GAM_desc14 *tmp = dst->m_head;
                    dst->m_head = tmp->m_next;
                    GAM_FreeBuf5(tmp);
                }
                if (dst->m_08) {
                    HeapFree(g_1077774c, 0, dst->m_08);
                    dst->m_08 = 0;
                }
                if (dst->m_00) {
                    HeapFree(g_1077774c, 0, dst->m_00);
                    dst->m_00 = 0;
                }
                if (dst->m_04) {
                    HeapFree(g_1077774c, 0, dst->m_04);
                    dst->m_04 = 0;
                }
                HeapFree(g_1077774c, 0, dst);
                return 0;
            }
            cp->m_next = dst->m_head;
            cp->m_prev = 0;
            if (dst->m_head)
                dst->m_head->m_prev = cp;
            dst->m_head = cp;
            it = it->m_prev;
        }
    }

    return dst;
}

// STUB: GAME 0x100256f0 9.7% frame size 0x80 vs 0x98 and register allocation
int c_ED_tracks::Center(c_Vector3 *out)
{
    c_Vector3 mn, mx;
    mn.x = mn.y = mn.z = 100000000.0f;
    mx.x = mx.y = mx.z = -100000000.0f;

    if (!out)
        return 0;

    int mode = m_mode;
    unsigned int cnt = 0;
    if (mode == 1) {
        cnt = m_keys1.m_count;
    } else if (mode == 2 && m_1a4 == 2) {
        cnt = m_cnt2;
    }

    if (!cnt) {
        mx.x = 0.0f;
        out->x = mx.x;
        mx.y = 0.0f;
        out->y = mx.y;
        mx.z = 0.0f;
        out->z = mx.z;
        return mode;
    }

    if (mode == 1) {
        for (unsigned int i = 0; i < cnt; i++) {
            int id;
            if (i >= m_keys1.m_count)
                id = -6;
            else
                id = m_keys1.m_data[i]->m_id;

            s_ED_key14 key, base;
            int idx = Find(id, 1);
            if (idx != (int)0x80000001) {
                key = *m_keys1.m_data[idx];
                base = m_base;
                ED_KeyAdd(&key, &base, &key);
            }

            if (key.m_pos.x < mn.x) mn.x = key.m_pos.x;
            if (key.m_pos.x > mx.x) mx.x = key.m_pos.x;
            if (key.m_pos.y < mn.y) mn.y = key.m_pos.y;
            if (key.m_pos.y > mx.y) mx.y = key.m_pos.y;
            if (key.m_pos.z < mn.z) mn.z = key.m_pos.z;
            if (key.m_pos.z > mx.z) mx.z = key.m_pos.z;
        }
        float dx = (mx.x - mn.x) * 0.5f;
        float dy = (mx.y - mn.y) * 0.5f;
        float dz = (mx.z - mn.z) * 0.5f;
        mx.x = mn.x + dx;
        out->x = mx.x;
        mx.y = mn.y + dy;
        out->y = mx.y;
        mx.z = mn.z + dz;
        out->z = mx.z;
    }

    return mode;
}

// STUB: GAME 0x1002c6f0 16.2% inline GUI_ParseFloat wrapper and register choice
int GAM_1002c6f0(HWND dlg)
{
    int sel = SendDlgItemMessageA(dlg, 0x493, LB_GETCARETINDEX, 0, 0);
    if (sel == -1)
        return 0;

    int itemData = SendDlgItemMessageA(dlg, 0x493, LB_GETITEMDATA, sel, 0);
    c_ED_tracks *tr = (itemData == -1) ? 0 : (c_ED_tracks *)itemData;
    if (!tr)
        return 0;

    int frameId = SendDlgItemMessageA(dlg, 0x495, 0x8007, 0, 0);
    unsigned int idx = 0;
    while (idx < tr->m_keys1.m_count) {
        if (tr->m_keys1.m_data[idx]->m_id == frameId)
            break;
        idx++;
    }
    if (idx >= tr->m_keys1.m_count || idx == 0x80000001)
        return 0;

    char buf[256] = "";
    GetDlgItemTextA(g_10224328, 0x462, buf, sizeof(buf));

    float val = 0.0f;
    int ok = 0;
    if (GAM_StrLen(buf)) {
        if (!GUI_ParseFloat(&val, buf))
            ok = 1;
        else
            val = 0.0f;
    }
    if (!ok)
        return 0;

    if (val < 0.1f)
        val = 0.1f;

    c_Vector3 tan;
    int mode = tr->m_mode;
    unsigned int cnt = 0;
    if (mode == 1)
        cnt = tr->m_keys1.m_count;
    else if (mode == 2 && tr->m_1a4 == 2)
        cnt = tr->m_cnt2;

    if (idx < cnt) {
        if (mode == 1)
            tr->m_curve1.GetTan(idx, &tan, 5);
        else if (mode == 2)
            tr->m_curve2.GetTan(idx, &tan, 5);
    }

    float len = (float)sqrt(tan.z * tan.z + tan.x * tan.x + tan.y * tan.y);
    if (len > 0.0f) {
        float inv = 1.0f / len;
        tan.x *= inv;
        tan.y *= inv;
        tan.z *= inv;
    }
    tan.x *= val;
    tan.y *= val;
    tan.z *= val;

    mode = tr->m_mode;
    cnt = 0;
    if (mode == 1)
        cnt = tr->m_keys1.m_count;
    else if (mode == 2 && tr->m_1a4 == 2)
        cnt = tr->m_cnt2;

    if (idx < cnt) {
        if (mode == 1)
            tr->m_curve1.SetTan(idx, &tan, 4);
        else if (mode == 2)
            tr->m_curve2.SetTan(idx, &tan, 4);
    }

    return 1;
}

static __forceinline void ED_SlotRemove(unsigned int i)
{
    if (g_1022fc94[i]->m_8)
        g_1022fc70.Detach(g_1022fc94[i]->m_8);
    g_1022fc94[i]->Prop(0x63, 0, 0);
    g_1022fc94[i] = 0;
}

// FUNCTION: GAME 0x10090de0
int GAM_10090de0(FILE *f)
{
    unsigned int num;
    unsigned int id;                            // length of the name first, then the slot
    unsigned int parentIdx;
    int type;
    s_ED_sel sel;

    if (fread(&num, 1, 4, f) < 4)
        return 0;

    unsigned int *map = (unsigned int *)HeapAlloc(g_1077774c, 0, num * 4);
    unsigned int n = 0;

    while (fread(&id, 1, 4, f) >= 4) {
        if (id > 0) {
            if (id > fread(g_1054cbbc, 1, id, f)) {
                if (map)
                    HeapFree(g_1077774c, 0, map);
                return 0;
            }
        } else {
            g_1054cbbc[0] = 0;
        }

        if (fread(&type, 1, 4, f) < 4) {
            if (map)
                HeapFree(g_1077774c, 0, map);
            return 0;
        }

        id = g_1022fc70.AddSlot(0);
        if (!id) {
            if (map)
                HeapFree(g_1077774c, 0, map);
            return 0;
        }

        int oldFlag = g_1054dac4;
        g_1054dac4 = 1;
        s_ED_slot *slot = g_1022fc94[id];
        if (!slot->Load(id, type, g_1054cbbc, 0)) {
            g_1054dac4 = oldFlag;
            ED_SlotRemove(id);
            if (map)
                HeapFree(g_1077774c, 0, map);
            return 0;
        }

        slot = g_1022fc94[id];
        if (!GAM_10090940(f, slot->m_8)) {
            ED_SlotRemove(id);
            if (map)
                HeapFree(g_1077774c, 0, map);
            return 0;
        }

        map[n] = id;
        n++;
        if (fread(&parentIdx, 1, 4, f) < 4) {
            if (map)
                HeapFree(g_1077774c, 0, map);
            return 0;
        }

        parentIdx--;
        if (parentIdx < num)
            g_1022fc94[id]->Prop(0x34, 0, g_1022fc94[map[parentIdx]]->m_8);

        g_1054dac4 = oldFlag;
        g_1022fc70.UniqueName(id, 0);
        sel.m_0 = id;
        sel.m_4 = 0;
        g_1022fc70.Add(&sel);
    }

    if (map)
        HeapFree(g_1077774c, 0, map);
    return 1;
}

static inline void TB_SetBtn14(int id, int state)
{
    if (state == -1) {
        if (g_1039570c)
            SendMessageA(g_1039570c, TB_CHECKBUTTON, id, 0);
        if (g_1039570c)
            SendMessageA(g_1039570c, TB_ENABLEBUTTON, id, 0);
    } else {
        if (g_1039570c)
            SendMessageA(g_1039570c, TB_ENABLEBUTTON, id, 1);
        if (g_1039570c)
            SendMessageA(g_1039570c, TB_CHECKBUTTON, id, state);
    }
}

// FUNCTION: GAME 0x1005bb20
void GAM_1005bb20()
{
    if (!g_1039570c)
        return;

    int bw = -1;
    int bz = -1;
    int by = -1;
    int bx = -1;

    switch (g_106ab768) {
    case 1:
    case 6:
    case 11:
        {
            int ctrl = INP_GetKey(0x9d) | INP_GetKey(0x1d);
            int shift = INP_GetKey(0x36) | INP_GetKey(0x2a);
            if (ctrl & shift) {
                bz = 1;
            } else if (ctrl) {
                by = 1;
            } else if (shift) {
                bx = 1;
            } else {
                bx = 1;
                by = 1;
            }
        }
        break;
    case 2:
        bz = 0;
        by = 0;
        bx = 0;
        switch (g_101fc3cc) {
        case 0:
        case 3:
            bx = 1;
            break;
        case 1:
        case 4:
            by = 1;
            break;
        case 2:
        case 5:
            bz = 1;
            break;
        }
        break;
    case 3:
        bx = 0;
        bw = 0;
        bz = 0;
        by = 0;
        switch (g_106ab778) {
        case 0:
            bw = 1;
            break;
        case 1:
            bx = 1;
            break;
        case 2:
            by = 1;
            break;
        case 3:
            bz = 1;
            break;
        }
        break;
    }

    TB_SetBtn14(0x9d18, bx);
    TB_SetBtn14(0x9d19, by);
    TB_SetBtn14(0x9d1a, bz);

    if (bw == -1) {
        if (g_1039570c)
            SendMessageA(g_1039570c, TB_CHECKBUTTON, 0x9d1b, 0);
        if (g_1039570c)
            SendMessageA(g_1039570c, TB_ENABLEBUTTON, 0x9d1b, 0);
    } else {
        if (g_1039570c)
            SendMessageA(g_1039570c, TB_ENABLEBUTTON, 0x9d1b, 1);
        GAM_1005baf0(0x13, bw);
    }

    ED_StatusMode();
}

static inline HMENU ED_FindMenuOwner14(HMENU m, UINT id)
{
    int n = GetMenuItemCount(m);
    for (int i = 0; i < n; i++) {
        if (GetMenuItemID(m, i) == id)
            return m;
        HMENU sub = GetSubMenu(m, i);
        if (sub) {
            HMENU r = GAM_FindMenu(sub, id);
            if (r)
                return r;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x1005b220
BOOL CALLBACK GAM_1005b220(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    RECT rc;
    TCHITTESTINFO hti;
    MENUITEMINFOA mii;

    switch (msg) {
    case WM_SIZE:
        ED_WIN_Layout();
        break;
    case WM_NOTIFY:
        switch (((NMHDR *)lp)->code) {
        case TCN_SELCHANGE:
            ED_WIN_OnSelChanged(0);
            break;
        case NM_RCLICK:
            GetCursorPos(&hti.pt);
            ScreenToClient(g_106a1e78.m_tab, &hti.pt);
            hti.flags = 0;
            {
                int hit = SendMessageA(g_106a1e78.m_tab, TCM_HITTEST, 0, (LPARAM)&hti);
                if (hit >= 0) {
                    int tabId = g_106a1e78.m_tabs[hit];
                    unsigned int idx;
                    for (idx = 0; idx < 12; idx++) {
                        if (g_106a1e78.m_tabs[idx] == tabId)
                            break;
                    }
                    if (idx == 12) {
                        COM_message("ED_TAB_RemoveTab: failed 001");
                        return 0;
                    }
                    for (unsigned int j = idx; j < 11; j++)
                        g_106a1e78.m_tabs[j] = g_106a1e78.m_tabs[j + 1];
                    SendMessageA(g_106a1e78.m_tab, TCM_DELETEITEM, idx, 0);
                    ED_WIN_OnSelChanged(g_106a1e78.m_tabs[0]);
                }
            }
            break;
        }
        break;
    case WM_INITDIALOG:
        COM_WPOS_Get(3, &rc, 0);
        SetWindowPos(hwnd, 0, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, 0);
        ED_WIN_Init(hwnd);
        SetFocus(hwnd);
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL: {
            GetWindowRect(hwnd, &rc);
            unsigned long mask = 0;
            for (unsigned int id = 1; id < 12; id++) {
                for (unsigned int k = 0; k < 12; k++) {
                    if (g_106a1e78.m_tabs[k] == id) {
                        mask |= (1 << (id - 1));
                        break;
                    }
                }
            }
            COM_WPOS_Set(3, &rc, mask);
            if (g_106a1e78.m_0c)
                DestroyWindow(g_106a1e78.m_0c);
            DestroyWindow(hwnd);
            HMENU owner = ED_FindMenuOwner14(GetMenu(g_1077748c->GetWnd()), 0x9d86);
            mii.cbSize = sizeof(mii);
            mii.fMask = MIIM_STATE;
            mii.fState = 0;
            SetMenuItemInfoA(owner, 0x9d86, FALSE, &mii);
            memset(&g_106a1e78, 0, sizeof(g_106a1e78));
            INP_Clear(1);
        }
        }
        break;
    }
    return 0;
}

struct s_ED_key14_raw {
    int m_id;
    c_Vector3 m_pos;
    int _10[8];
};

static __forceinline int ED_Find14(c_ED_tracks *self, int id, int type)
{
    for (unsigned int i = 0; i < self->Count(type); i++) {
        switch (type) {
        case 1:
            if (self->m_keys1.m_data[i]->m_id == id)
                return i;
            break;
        case 2:
            if (self->m_keys2[i]->m_id == id)
                return i;
            break;
        }
    }
    return 0x80000001;
}

static __forceinline void ED_GetBase14(c_ED_tracks *self, s_ED_key14 *out)
{
    if (out)
        *out = self->m_base;
}

static __forceinline void ED_GetKey14(c_ED_tracks *self, int id, s_ED_key14 *out, int rel)
{
    s_ED_key14 base;
    if (!out)
        return;
    int f = self->Find(id, 1);
    if (f == (int)0x80000001)
        return;
    *out = *self->m_keys1.m_data[f];
    if (rel) {
        ED_GetBase14(self, &base);
        ED_KeyAdd(out, &base, out);
    }
}

// STUB: GAME 0x100253f0 22.0% frame size 0xac vs 0x84 and switch/register choice
int c_ED_tracks::Func_100253f0(int type, int a, int b, void *out)
{
    if (ED_Find14(this, a, type) == (int)0x80000001)
        return -1;

    if (b < m_minFrame || b > m_maxFrame)
        return -1;

    int overwritten = 0;
    switch (type) {
    case 1: {
        unsigned int dstIdx = ED_Find14(this, b, 1);
        if (dstIdx != 0x80000001) {
            ED_GetKey14(this, b, (s_ED_key14 *)out, 1);
            if (dstIdx < Count(1)) {
                m_curve1.Remove(dstIdx);
                delete m_keys1.m_data[dstIdx];
                m_keys1.RemoveAt(dstIdx);
            }
            overwritten = 1;
        }

        s_ED_key14_raw key;
        ED_GetKey14(this, a, (s_ED_key14 *)&key, 0);

        unsigned int srcIdx = ED_Find14(this, a, 1);
        c_Vector3 tan;
        GetItem(srcIdx, &tan, 1);
        Remove(srcIdx, 1);
        key.m_id = b;
        AddKey((s_ED_key14 *)&key, &tan);
        break;
    }
    case 2: {
        int dstIdx = Find(b, 2);
        if (dstIdx != (int)0x80000001) {
            Get(b, (s_ED_ang14 *)out, 1);
            Remove(dstIdx, 2);
            overwritten = 1;
        }

        s_ED_ang14 ang;
        Get(a, &ang, 0);
        int srcIdx = Find(a, 2);
        c_Vector3 tan;
        GetItem(srcIdx, &tan, 2);
        Remove(srcIdx, 2);
        ang.m_id = b;
        AddAng(&ang, &tan);
        break;
    }
    }

    return overwritten;
}

static inline c_Vector3 ED_MatPos14(const s_GAM_mat44 *m)
{
    c_Vector3 v;
    if (!m) {
        v.x = v.y = v.z = 0.0f;
        return v;
    }
    float inv = 1.0f / m->m[15];
    v.x = m->m[12] * inv;
    v.y = m->m[13] * inv;
    v.z = m->m[14] * inv;
    return v;
}

static __forceinline c_Vector3 ED_NodePos14(const s_GAM_mat44 *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
    } else {
        float inv = 1.0f / m->m[15];
        v.x = m->m[12] * inv;
        v.y = m->m[13] * inv;
        v.z = m->m[14] * inv;
    }
    return v;
}

// FUNCTION: GAME 0x100390f0
void GAM_100390f0(s_ED_para14 *data)
{
    g_10393758 = (s_NOD **)HeapAlloc(g_1077774c, 0, (g_1022fca0 + 1) * 4);
    unsigned int i;
    for (i = 0; i < g_1022fca0; i++) {
        if (g_1022fc9c[i].m_4)
            g_10393758[i] = g_1022fc9c[i].m_4;
        else
            g_10393758[i] = g_1022fc94[g_1022fc9c[i].m_0]->m_8;
    }
    g_10393758[i] = 0;

    unsigned int numTargets;
    if (data->m_groupIdx == -1) {
        g_103952bc = (s_NOD **)HeapAlloc(g_1077774c, 0, 8);
        g_103952bc[0] = g_1022fc90;
        g_103952bc[1] = 0;
        numTargets = 1;
    } else {
        s_ED_group14 *grp = &g_106a2cb4[data->m_groupIdx];
        g_103952bc = (s_NOD **)HeapAlloc(g_1077774c, 0, (grp->m_count + 1) * 4);
        unsigned int j;
        for (j = 0; j < grp->m_count; j++) {
            s_NOD *n = grp->m_sel[j].m_4;
            if (n)
                g_103952bc[j] = n;
            else
                g_103952bc[j] = g_1022fc94[grp->m_sel[j].m_0]->m_8;
        }
        g_103952bc[j] = 0;
        numTargets = grp->m_count;
    }

    for (unsigned int k = 0; k < g_1022fca0; k++) {
        c_GAM_wnode14 *wn = g_10393758[k]->m_4;
        if (!(wn->m_flags & 2)) {
            if ((wn->m_flags & 4) || (wn->m_parent && wn->m_parent->IsHidden())) {
                for (unsigned int d = 0; d < wn->m_numDeps; d++)
                    *wn->m_deps[d] |= 4;
                wn->m_flags &= ~4;
                if (wn->m_parent) {
                    if (wn->m_trs) {
                        s_GAM_mat44 loc;
                        ED_MatFromAngles(&loc,
                            wn->m_trs->rot.x, wn->m_trs->rot.y, wn->m_trs->rot.z,
                            wn->m_trs->scale.x, wn->m_trs->scale.y, wn->m_trs->scale.z,
                            wn->m_trs->pos.x, wn->m_trs->pos.y, wn->m_trs->pos.z);
                        wn->m_world = GAM_MatMul(wn->m_parent->GetWorld(), loc);
                    } else {
                        wn->m_world = GAM_MatMul(wn->m_parent->GetWorld(), *wn->m_68);
                    }
                } else {
                    if (wn->m_trs) {
                        ED_MatFromAngles(&wn->m_world,
                            wn->m_trs->rot.x, wn->m_trs->rot.y, wn->m_trs->rot.z,
                            wn->m_trs->scale.x, wn->m_trs->scale.y, wn->m_trs->scale.z,
                            wn->m_trs->pos.x, wn->m_trs->pos.y, wn->m_trs->pos.z);
                    } else {
                        wn->m_world = *wn->m_68;
                    }
                }
            }
        }

        c_Vector3 pos;
        pos = ED_NodePos14(&wn->m_world);
        float best = 1e20f;
        if (GAM_10038b30(&pos, g_103952bc, numTargets, g_10393758, &data->m_dir, &best) == 1) {
            best += data->m_offset;
            c_Vector3 move;
            move.x = best * data->m_dir.x;
            move.y = best * data->m_dir.y;
            move.z = best * data->m_dir.z;
            g_1022fc94[g_1022fc9c[k].m_0]->Prop(0xa, g_1022fc9c[k].m_4, &move);
        }
    }

    if (g_10393758) {
        HeapFree(g_1077774c, 0, g_10393758);
        g_10393758 = 0;
    }
    if (g_103952bc) {
        HeapFree(g_1077774c, 0, g_103952bc);
        g_103952bc = 0;
    }
}

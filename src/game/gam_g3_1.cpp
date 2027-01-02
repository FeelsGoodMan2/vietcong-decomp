// Group 1 (TODO_1): 10 smaller functions called from game/editor paths.
#include <windows.h>
#include <commctrl.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
    c_Vector3 Cross(c_Vector3 v) const;             // 0x10024fc0
    void Normalize();                               // 0x10025020
    c_Vector3 operator+(const c_Vector3 &b) const
    {
        c_Vector3 r;
        r.x = x + b.x;
        r.y = y + b.y;
        r.z = z + b.z;
        return r;
    }
    c_Vector3 operator-(c_Vector3 b) const
    {
        c_Vector3 r;
        r.x = x - b.x;
        r.y = y - b.y;
        r.z = z - b.z;
        return r;
    }
    c_Vector3 operator*(float s) const
    {
        c_Vector3 r;
        r.x = x * s;
        r.y = y * s;
        r.z = z * s;
        return r;
    }
};

struct s_NOD;
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) unsigned int COM_SPO_GetSectorBoundingSphere(s_NOD *n, c_Vector3 *pos, float *rad);
__declspec(dllimport) void COM_SPO_UpdateSectorItemsDependences(s_NOD *root, c_Vector3 *pos, float *rad, unsigned int n);
__declspec(dllimport) void BES_RenderNOD(s_NOD *n, unsigned long f);

// ---- 10089680 ED_SceneProps_SetIML -----------------------------------------
extern unsigned long g_106aa310;
extern float g_106aa314;

// FUNCTION: GAME 0x10089680
void ED_SceneProps_SetIML(unsigned long col, float val)
{
    g_106aa310 = col;
    g_106aa314 = val;
}

// ---- 10067e70 ED_BESDIR_Set ------------------------------------------------
extern char g_1022cd40[0x100];

// FUNCTION: GAME 0x10067e70
void ED_BESDIR_Set(char *name)
{
    strcpy(g_1022cd40, name);
    int i = strlen(g_1022cd40);
    while (i && g_1022cd40[i] != '\\')
        i--;
    g_1022cd40[i] = 0;
}

// ---- 10023470 GUI_ParseFloat -----------------------------------------------
// FUNCTION: GAME 0x10023470
int GUI_ParseFloat(float *dest, char *s)
{
    int neg = 0, tmp, res;
    float val;
    __asm {
        xor eax, eax
        xor ebx, ebx
        mov ecx, 10
        mov edi, s
        cmp byte ptr [edi], '-'
        jne digits
        inc edi
        mov neg, 1
    digits:
        mov bl, [edi]
        cmp bl, '.'
        je point
        cmp bl, ','
        je point
        or ebx, ebx
        je whole
        mul ecx
        sub bl, '0'
        jb bad
        cmp bl, 9
        ja bad
        add eax, ebx
        inc edi
        jmp digits
    point:
        mov tmp, eax
        fild tmp
        fstp val
        mov esi, 1
        xor eax, eax
        inc edi
    fraction:
        mov bl, [edi]
        or ebx, ebx
        je last
        mul ecx
        xchg esi, eax
        mul ecx
        xchg esi, eax
        sub bl, '0'
        jb bad
        cmp bl, 9
        ja bad
        add eax, ebx
        inc edi
        jmp fraction
    bad:
        mov eax, 5
        jmp done
    whole:
        mov tmp, eax
        fild tmp
        fstp val
        jmp store
    last:
        or eax, eax
        je store
        mov tmp, eax
        fild tmp
        mov tmp, esi
        fild tmp
        fdivp st(1), st(0)
        fld val
        faddp st(1), st(0)
        fstp val
    store:
        mov eax, val
        test neg, 1
        je positive
        or eax, 0x80000000
    positive:
        mov edi, dest
        mov [edi], eax
        mov eax, 0
    done:
        mov res, eax
    }
    return res;
}

// ---- 1004e1c0 ED_OBJ_Insert ------------------------------------------------
struct s_POS_trs {
    c_Vector3 pos;
    c_Vector3 rot;
    c_Vector3 scl;
};

struct s_MAT44 {
    float m[4][4];
};

struct s_POS_dep {
    unsigned int m_0;
};

class c_POS {
public:
    void SetPos(float x, float y, float z)
    {
        m_5c->pos.x = x;
        m_5c->pos.y = y;
        m_5c->pos.z = z;
        m_64 |= 4;
    }
    void SetRot(float x, float y, float z)
    {
        m_5c->rot.x = x;
        m_5c->rot.y = y;
        m_5c->rot.z = z;
        m_64 |= 4;
    }
    void SetScale(float x, float y, float z)
    {
        m_5c->scl.x = x;
        m_5c->scl.y = y;
        m_5c->scl.z = z;
        m_64 |= 0xc;
    }
    s_MAT44 GetWorld();                             // 0x10032ee0
    void SetMat(const s_MAT44 &m)
    {
        GetWorld();
        m_c = m;
    }
    int m_0;
    unsigned int m_4;
    s_POS_dep **m_8;
    s_MAT44 m_c;
    int _4c[4];
    s_POS_trs *m_5c;
    int _60;
    unsigned int m_64;
};

struct s_NOD {
    s_NOD *m_0;
    c_POS *m_4;
    char m_8[0x40];
    int _48[4];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    void *m_80;
};

struct s_ED_slot {
    int _00[2];
    s_NOD *m_8;
    int Load(unsigned int id, int a, char *name, int b); // 0x10043bf0
    void Prop(int a, s_NOD *e, void *data);              // 0x1003ba50
};

struct s_ED_sel {
    unsigned int m_0;
    s_NOD *m_4;
};

class c_ED_ent_list {
public:
    unsigned int AddSlot(unsigned int idx);         // 0x1004a860
    void Detach(s_NOD *n);                          // 0x10047890
    void Remove(s_ED_sel *s);                       // 0x1004aea0
    void Add(s_ED_sel *s);                          // 0x1004ac10
    void UniqueName(unsigned int id, int a);        // 0x10044710
};

extern c_ED_ent_list g_1022fc70;
extern s_NOD *g_1022fc90;
extern s_ED_slot **g_1022fc94;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern int g_1054dac4;
extern int g_101fc400;
extern c_Vector3 g_102256e8[2264];
extern float g_1022c110[2264];

void ED_ENT_PlaceAheadOfCamera(s_ED_slot *s);       // 0x1004dc60
int GAM_CollectSectorSpheres(s_NOD *n, c_Vector3 *pos, float *rad); // 0x10043b80

// FUNCTION: GAME 0x1004e1c0
unsigned long ED_OBJ_Insert(char *name, unsigned long f, int placeAhead)
{
    if (name[0] != 0 && !BF_FileExist(name)) {
        COM_message("ED_OBJ_Insert: %s not found", name);
        LG(1, "ED_OBJ_Insert: %s not found", name);
        return 0;
    }
    unsigned long id = g_1022fc70.AddSlot(f);
    s_ED_slot *slot = g_1022fc94[id];
    if (!slot->Load(id, 0, name, 0)) {
        if (g_1022fc94[id]->m_8)
            g_1022fc70.Detach(g_1022fc94[id]->m_8);
        g_1022fc94[id]->Prop(0x63, 0, 0);
        g_1022fc94[id] = 0;
        return 0;
    }
    if (!g_1054dac4) {
        if (placeAhead)
            ED_ENT_PlaceAheadOfCamera(slot);
        s_ED_sel sel;
        sel.m_0 = id;
        sel.m_4 = 0;
        while (g_1022fca0 > 0) {
            s_ED_sel cur = g_1022fc9c[0];
            g_1022fc70.Remove(&cur);
        }
        g_101fc400 = 1;
        g_1022fc70.Add(&sel);
        g_101fc400 = 1;
        g_1022fc70.UniqueName(id, 0);
    }
    s_NOD *nod = g_1022fc94[id]->m_8;
    unsigned int count = 0;
    if (nod->m_7c == 0xd)
        count = COM_SPO_GetSectorBoundingSphere(nod, g_102256e8, g_1022c110);
    for (unsigned int i = 0; i < nod->m_68; i++)
        count += GAM_CollectSectorSpheres(nod->m_6c[i], &g_102256e8[count], &g_1022c110[count]);
    if (count > 0)
        COM_SPO_UpdateSectorItemsDependences(g_1022fc90, g_102256e8, g_1022c110, count);
    return id;
}

// ---- 100894c0 ED_Menu_Pressed ----------------------------------------------
struct s_ED_viewMode {
    unsigned int m_0;
    int m_4;
    char m_8[0x20];
};
struct s_GAM_drvCfg {
    int m_0;
    int m_4;
    int m_8;
    int m_c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28;
    int _2c[3];
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drvE {
public:
    V10(A)
    virtual void B0();
    virtual void SetCfg(s_GAM_drvCfg *c);           // +0x2c
    virtual void GetCfg(s_GAM_drvCfg *c);           // +0x30
    virtual void B3(); virtual void B4(); virtual void B5(); virtual void B6(); virtual void B7(); virtual void B8(); virtual void B9();
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
    virtual void C6(); virtual void C7(); virtual void C8(); virtual void C9();
    V10(D) V10(E) V10(F) V10(G) V10(H) V10(I)
    virtual void K0(); virtual void K1(); virtual void K2(); virtual void K3();
    virtual void V178(int a);                       // +0x178
};

extern c_GAM_drvE *g_1077748c;
extern s_ED_viewMode g_1054cfc0[22];
extern s_ED_viewMode g_1054c340[15];
extern HWND g_1039570c;
void ED_ChangeMode(unsigned long mode, int update); // 0x1004e910

// FUNCTION: GAME 0x100894c0
void ED_Menu_Pressed(unsigned long id)
{
    s_GAM_drvCfg c;
    unsigned int i;
    for (i = 0; i < 22; i++) {
        if (g_1054cfc0[i].m_0 == id) {
            g_1054cfc0[i].m_4 = !g_1054cfc0[i].m_4;
            g_1077748c->GetCfg(&c);
            c.m_4 = g_1054cfc0[0].m_4;
            c.m_10 = !g_1054cfc0[4].m_4;
            c.m_c = !g_1054cfc0[1].m_4;
            c.m_14 = !g_1054cfc0[5].m_4;
            c.m_18 = !g_1054cfc0[6].m_4;
            c.m_1c = !g_1054cfc0[14].m_4;
            c.m_20 = !g_1054cfc0[7].m_4;
            c.m_24 = !g_1054cfc0[8].m_4;
            c.m_28 = !g_1054cfc0[3].m_4;
            g_1077748c->SetCfg(&c);
            g_1077748c->V178(g_1054cfc0[2].m_4);
            break;
        }
    }
    for (i = 0; i < 15; i++) {
        if (g_1054c340[i].m_0 == id) {
            if (i == 1) {
                g_1054c340[1].m_4++;
                if (g_1054c340[1].m_4 == 3)
                    g_1054c340[1].m_4 = 0;
            } else if (i == 12) {
                ED_ChangeMode(8, 0);
            } else {
                g_1054c340[i].m_4 = !g_1054c340[i].m_4;
            }
            g_1077748c->GetCfg(&c);
            c.m_0 = g_1054c340[1].m_4;
            g_1077748c->SetCfg(&c);
            break;
        }
    }
    if (g_1039570c)
        SendMessageA(g_1039570c, TB_CHECKBUTTON, 0x9d1d, !g_1054cfc0[4].m_4);
}

// ---- 10039470 ED_InitD -----------------------------------------------------
extern unsigned int g_1022ced4;
HMENU GAM_MenuOwnerR(HMENU m, UINT id);             // 0x10038a30

inline HMENU ED_MenuOwner(HMENU m, UINT id)
{
    int n = GetMenuItemCount(m);
    for (int i = 0; i < n; i++) {
        if (GetMenuItemID(m, i) == id)
            return m;
        HMENU s = GetSubMenu(m, i);
        if (s) {
            HMENU r = GAM_MenuOwnerR(s, id);
            if (r)
                return r;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10039470
void ED_InitD()
{
    unsigned int v = g_1022ced4;
    CheckMenuItem(ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), 0x9e46), 0x9e46, (v & 1) ? 8 : 0);
    CheckMenuItem(ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), 0x9e47), 0x9e47, (v & 2) ? 8 : 0);
    CheckMenuItem(ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), 0x9e48), 0x9e48, (v & 4) ? 8 : 0);
    CheckMenuItem(ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), 0x9e49), 0x9e49, (v & 8) ? 8 : 0);
}

// ---- 10037d40 ED_PipLoadPlayers & 10037f70 ED_PipLoadSpots -----------------
int ED_NewEntity(int type, unsigned int idx, int b); // 0x1005c8c0

// FUNCTION: GAME 0x10037d40
void ED_PipLoadPlayers(FILE *f)
{
    int id;
    float x, y, z;
    while (1) {
        if (fread(&id, 1, 4, f) < 4) {
            LG(1, "GAM_ED_SCN2_Inport_All_Events(): File is corrupt!");
            return;
        }
        if (id == -1)
            return;
        id = ED_NewEntity(3, 0, 0);
        fread(&x, 1, 4, f);
        fread(&y, 1, 4, f);
        fread(&z, 1, 4, f);
        g_1022fc94[id]->m_8->m_4->SetPos(x, y, z);
        fread(&x, 1, 4, f);
        fread(&y, 1, 4, f);
        fread(&z, 1, 4, f);
        g_1022fc94[id]->m_8->m_4->SetRot(x, y, z);
        fread(&x, 1, 4, f);
        fread(&y, 1, 4, f);
        fread(&z, 1, 4, f);
        g_1022fc94[id]->m_8->m_4->SetScale(x, y, z);
        fread(g_1022fc94[id]->m_8->m_8, 1, 0x40, f);
        fread(&g_1022fc94[id]->m_8->m_58, 1, 4, f);
        fread(&g_1022fc94[id]->m_8->m_7c, 1, 4, f);
        fread(g_1022fc94[id]->m_8->m_80, 1, 0x24, f);
        ((s_NOD **)g_1022fc94[id]->m_8->m_80)[7] = g_1022fc94[id]->m_8;
    }
}

// FUNCTION: GAME 0x10037f70
void ED_PipLoadSpots(FILE *f)
{
    int id;
    float x, y, z;
    while (1) {
        if (fread(&id, 1, 4, f) < 4) {
            LG(1, "GAM_ED_SCN2_Inport_All_SndSwitchs(): File is corrupt!");
            return;
        }
        if (id == -1)
            return;
        id = ED_NewEntity(6, 0, 0);
        fread(&x, 1, 4, f);
        fread(&y, 1, 4, f);
        fread(&z, 1, 4, f);
        g_1022fc94[id]->m_8->m_4->SetPos(x, y, z);
        fread(&x, 1, 4, f);
        fread(&y, 1, 4, f);
        fread(&z, 1, 4, f);
        g_1022fc94[id]->m_8->m_4->SetRot(x, y, z);
        fread(&x, 1, 4, f);
        fread(&y, 1, 4, f);
        fread(&z, 1, 4, f);
        g_1022fc94[id]->m_8->m_4->SetScale(x, y, z);
        fread(g_1022fc94[id]->m_8->m_8, 1, 0x40, f);
        fread(&g_1022fc94[id]->m_8->m_58, 1, 4, f);
        fread(&g_1022fc94[id]->m_8->m_7c, 1, 4, f);
        fread(g_1022fc94[id]->m_8->m_80, 1, 0x44, f);
        ((s_NOD **)g_1022fc94[id]->m_8->m_80)[0] = g_1022fc94[id]->m_8;
    }
}

// ---- 10032c60 GAM_10032c60 & 10026710 c_ED_tracks::Lerp --------------------
extern HWND g_10224320;
extern HANDLE g_1077774c;

struct s_GAM_objSlot {
    s_NOD *m_0;
    int m_4;
};
extern s_GAM_objSlot *g_1022456c;

struct s_ED_key {
    int m_0;
    c_Vector3 pos;
    c_Vector3 dir;
    c_Vector3 up;
    float fov;
    float m_2c;
};

struct s_ED_keyArr {
    s_ED_key **m_0;
    unsigned int m_4;
    unsigned int m_8;
};

class c_SPL_curveS {
public:
    int Eval(float t, c_Vector3 *out, int norm);    // 0x10020700
    int _00[4];
};

class c_ED_tracks {
public:
    unsigned int Count(int type);                   // 0x10025d20
    unsigned int Find(int id, int type)
    {
        for (unsigned int i = 0; i < Count(type); i++) {
            if (m_1b0.m_0[i]->m_0 == id)
                return i;
        }
        return 0x80000001;
    }
    int Lerp(s_ED_key *a, s_ED_key *b, float t, s_ED_key *out);
    void GetCur(s_ED_key *out)
    {
        if (out)
            *out = m_130;
    }
    unsigned char _000[0x100];
    s_ED_key m_100;
    s_ED_key m_130;
    unsigned char _160[0x1b0 - 0x160];
    s_ED_keyArr m_1b0;
    unsigned char _1bc[0x1c8 - 0x1bc];
    c_SPL_curveS m_1c8;
};

static inline c_ED_tracks *ED_GetSelTrack(unsigned int i, int *outIdx)
{
    HWND w = g_10224320;
    int n = SendDlgItemMessageA(w, 0x493, LB_GETSELCOUNT, 0, 0);
    if (n == -1 || i >= (unsigned int)n)
        return 0;
    int *b = (int *)HeapAlloc(g_1077774c, 0, n * 4);
    SendDlgItemMessageA(w, 0x493, LB_GETSELITEMS, n, (LPARAM)b);
    c_ED_tracks *r = (c_ED_tracks *)SendDlgItemMessageA(w, 0x493, LB_GETITEMDATA, b[i], 0);
    if (outIdx)
        *outIdx = b[i];
    if (b)
        HeapFree(g_1077774c, 0, b);
    return r;
}

static inline c_Vector3 CrossInline(c_Vector3 a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

// STUB: GAME 0x10032c60 frame 4 bytes smaller and register choice
void GAM_10032c60()
{
    if (!IsWindow(g_10224320))
        return;
    unsigned int n = SendDlgItemMessageA(g_10224320, 0x493, LB_GETSELCOUNT, 0, 0);
    int idx;
    for (unsigned int i = 0; i < n; i++) {
        c_ED_tracks *tr = ED_GetSelTrack(i, &idx);
        if (tr && g_1022456c[idx].m_0 && !g_1022456c[idx].m_4) {
            s_ED_key k;
            tr->GetCur(&k);
            c_Vector3 right = CrossInline(k.dir, k.up);
            s_MAT44 m;
            m.m[0][0] = right.x;
            m.m[0][1] = right.y;
            m.m[0][2] = right.z;
            m.m[0][3] = 0.0f;
            m.m[1][0] = k.dir.x;
            m.m[1][1] = k.dir.y;
            m.m[1][2] = k.dir.z;
            m.m[1][3] = 0.0f;
            m.m[2][0] = k.up.x;
            m.m[2][1] = k.up.y;
            m.m[2][2] = k.up.z;
            m.m[2][3] = 0.0f;
            m.m[3][0] = k.pos.x;
            m.m[3][1] = k.pos.y;
            m.m[3][2] = k.pos.z;
            m.m[3][3] = 1.0f;
            g_1022456c[idx].m_0->m_4->SetMat(m);
            c_POS *p2 = g_1022456c[idx].m_0->m_4;
            for (unsigned int j = 0; j < p2->m_4; j++)
                p2->m_8[j]->m_0 |= 4;
            BES_RenderNOD(g_1022456c[idx].m_0, 0xcffadc);
        }
    }
}

static __forceinline void V_Set(c_Vector3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __forceinline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 V_Scale(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

static __forceinline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static __forceinline float V_Len(float x, float y, float z)
{
    return (float)sqrt(x * x + y * y + z * z);
}

static __forceinline void V_Normalize(c_Vector3 *v)
{
    float len = V_Len(v->x, v->y, v->z);
    if (len > 0.0f) {
        float k = 1.0f / len;
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

// FUNCTION: GAME 0x10026710
int c_ED_tracks::Lerp(s_ED_key *a, s_ED_key *b, float t, s_ED_key *out)
{
    if (b->m_0 == a->m_0) {
        *out = *a;
        return 1;
    }
    float ft = (float)Find(a->m_0, 1);
    ft += t;
    c_Vector3 v;
    V_Set(&v, 0.0f, 0.0f, 0.0f);
    m_1c8.Eval(ft, &v, 1);
    out->pos = V_Add(v, m_100.pos);
    out->dir = V_Add(a->dir, V_Scale(V_Sub(b->dir, a->dir), t));
    c_Vector3 u = V_Add(a->up, V_Scale(V_Sub(b->up, a->up), t));
    out->up = u;
    c_Vector3 c;
    c = V_Cross(out->dir, u);
    out->up = c.Cross(out->dir);
    V_Normalize(&out->dir);
    out->up.Normalize();
    out->fov = a->fov + (b->fov - a->fov) * t;
    out->m_2c = 1.0f;
    return 1;
}

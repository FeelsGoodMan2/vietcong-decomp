// Editor view modes, PE export lookup, bitmap set saving, light creation, key translation, list box keys.
#include <windows.h>
#include <math.h>
#include <string.h>

struct c_Vector3 {
    c_Vector3() {}
    float x, y, z;
};
extern HANDLE g_1077774c;

struct s_ED_viewMode { int m_0; int m_4; char m_8[0x20]; };
extern s_ED_viewMode g_1054c340[15];
struct s_GAM_drvCfg { int m_0; int _4[13]; };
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
};
extern c_GAM_drvE *g_1077748c;

// FUNCTION: GAME 0x10088f80
void ED_InitViewModes()
{
    s_GAM_drvCfg c;
    g_1054c340[0].m_0 = 0x9db4;
    g_1054c340[1].m_0 = 0x9db5;
    g_1054c340[2].m_0 = 0x9db6;
    g_1054c340[3].m_0 = 0x9dc4;
    g_1054c340[4].m_0 = 0x9dc6;
    g_1054c340[5].m_0 = 0x9dce;
    g_1054c340[6].m_0 = 0x9dd1;
    g_1054c340[7].m_0 = 0x9dd6;
    g_1054c340[8].m_0 = 0x9dde;
    g_1054c340[9].m_0 = 0x9de5;
    g_1054c340[10].m_0 = 0x9de6;
    g_1054c340[11].m_0 = 0x9de7;
    g_1054c340[12].m_0 = 0x9de9;
    g_1054c340[13].m_0 = 0x9e22;
    strcpy(g_1054c340[0].m_8, "ED_MVD_HIEARCHY");
    strcpy(g_1054c340[1].m_8, "ED_MVD_WIREFRAME");
    strcpy(g_1054c340[2].m_8, "ED_MVD_WPPATHS");
    strcpy(g_1054c340[3].m_8, "ED_MVD_DEBUGTEXTS");
    strcpy(g_1054c340[4].m_8, "ED_MVD_PHYSICS");
    strcpy(g_1054c340[5].m_8, "ED_MVD_AIBLOCKERS");
    strcpy(g_1054c340[6].m_8, "ED_MVD_PROFILEINFO");
    strcpy(g_1054c340[7].m_8, "ED_MVD_CURVESOUNDS");
    strcpy(g_1054c340[8].m_8, "ED_MVD_TEXTSNUMBERS");
    strcpy(g_1054c340[9].m_8, "ED_MVD_PORTALDESIGN");
    strcpy(g_1054c340[10].m_8, "ED_MVD_OCCLUDERDESIGN");
    strcpy(g_1054c340[11].m_8, "ED_MVD_ITEMDESIGN");
    strcpy(g_1054c340[12].m_8, "ED_MVD_SELECTSECTOR");
    strcpy(g_1054c340[13].m_8, "ED_MVD_LEVELITEM");
    for (unsigned int i = 0; i < 15; i++)
        g_1054c340[i].m_4 = 0;
    g_1077748c->GetCfg(&c);
    c.m_0 = g_1054c340[1].m_4;
    g_1077748c->SetCfg(&c);
}

extern char g_102217f8[];
int GAM_isalnum(int c);                             // 0x101d5ec2
inline int PE_NotImage(WORD f) { return f == 0; }

// FUNCTION: GAME 0x1001f2a0
int GAM_GetExport(char *base, char *name, void **out, int undec)
{
    char buf[0x200];
    if (((IMAGE_DOS_HEADER *)base)->e_magic != IMAGE_DOS_SIGNATURE) {
        strcpy(g_102217f8, "get_export_symbol_address_of_loaded_image(): Incorrect MS-DOS signature.");
        return -2;
    }
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) {
        strcpy(g_102217f8, "get_export_symbol_address_of_loaded_image(): Not Win32 application.");
        return -3;
    }
    short ch = nt->FileHeader.Characteristics & 0x2002;
    if (ch == 0) {
        strcpy(g_102217f8, "get_export_symbol_address_of_loaded_image(): Not EXE nor DLL.");
        return -4;
    }
    if (nt->OptionalHeader.Magic != 0x10b) {
        strcpy(g_102217f8, "get_export_symbol_address_of_loaded_image(): Incorrect 'magic'.");
        return -5;
    }
    DWORD rva = nt->OptionalHeader.DataDirectory[0].VirtualAddress;
    if (!rva) {
        strcpy(g_102217f8, "get_export_symbol_address_of_loaded_image(): Image does not import any sumbol.");
        return -12;
    }
#define EXPDIR ((IMAGE_EXPORT_DIRECTORY *)(base + rva))
    DWORD *names = (DWORD *)(base + (DWORD)EXPDIR->AddressOfNames);
    int i;
    for (i = 0; i < (int)EXPDIR->NumberOfNames; i++) {
        if (undec == 1) {
            char *s = base + names[i];
            while (*s != '_' && !GAM_isalnum(*s))
                s++;
            int k = 0;
            while ((*s == '_' || GAM_isalnum(*s)) && k < 0x1ff)
                buf[k++] = *s++;
            buf[k] = 0;
            if (!strcmp(name, buf))
                break;
        } else if (!strcmp(name, base + names[i]))
            break;
    }
    if (i == (int)EXPDIR->NumberOfNames) {
        strcpy(g_102217f8, "get_export_symbol_address_of_loaded_image(): Symbol not found.");
        return -11;
    }
    if (out) {
        WORD ord = ((WORD *)(base + (DWORD)EXPDIR->AddressOfNameOrdinals))[i];
        *out = base + ((DWORD *)(base + (DWORD)EXPDIR->AddressOfFunctions))[ord];
    }
    return 0;
}

int GUI_HashList(void *h, int **list, unsigned int *n); // 0x10023c40
int GUI_HashGet(void *h, int k, void *out);         // 0x10023b60
int GUI_HashDel(void *h, int k);                    // 0x10023ba0
void GUI_HashListFree(int *list);                   // 0x10023c60
int GUI_HashAt(void *h, int i, void *key, int out); // 0x10023b80
int GUI_HashEnd(void *h, void *k, int c);           // 0x10023bc0
struct s_REC_hdrV { unsigned int m_magic, m_04, m_08, m_size, m_pos, m_type; int m_data[4]; };
struct s_REC_keyV { int m_00, m_04; char *m_08; };
class c_REC_fileV {
public:
    int BeginRaw(int *id);                          // 0x10009870
    int Begin(s_REC_keyV *k);                       // 0x100095f0
    int EndRaw();                                   // 0x10009a00
    char *Put(void *p, unsigned int n);             // 0x10009b50
    int WriteRaw(int *id, void *p, unsigned int n); // 0x10009a40
    int EndX();                                     // 0x10009800
    int WriteRawI(int *id, void *p, unsigned int n)
    {
        int r = BeginRaw(id);
        if (r)
            return r;
        if (!m_24)
            r = 9;
        else if (!Put(p, n))
            r = 6;
        else
            return EndRaw();
        EndRaw();
        return r;
    }
    int End()
    {
        if (!m_28)
            return 9;
        if (m_20 & 0x10000000)
            m_28->m_pos = m_14 - m_28->m_size - m_28->m_pos;
        int r = GUI_HashAt(m_1c, -2, &m_28, 0);
        if (r)
            return r;
        r = GUI_HashEnd(m_1c, m_28, 0);
        if (!m_28)
            m_20 &= ~0x10000000;
        return r;
    }
    int _00[4];
    char *m_10;
    unsigned int m_14;
    unsigned int m_18;
    void *m_1c;
    unsigned int m_20;
    s_REC_hdrV *m_24;
    s_REC_hdrV *m_28;
};
class c_GUI_bitmapV {
public:
    int Save(c_REC_fileV *f, int key);              // 0x100068a0
};
struct s_GUI_glyph { int m_0; int m_4; int m_8; int m_c; c_GUI_bitmapV *m_10; };
struct s_GUI_fontHdr { int m_0, m_4, m_8, m_c, m_10; };
class c_GUI_fontV {
public:
    void Render(int key, void *a, int b);           // 0x10006cc0
    int Save(c_REC_fileV *f, int key);
    int GetGlyph(int key, s_GUI_glyph **out)
    {
        if (GUI_HashGet(m_20, key, out)) {
            if (!(m_10 & 2))
                return 1;
            s_GUI_glyph *g;
            Render(key, m_2c, m_3c);
            if (GUI_HashGet(m_20, key, &g))
                return 1;
            if (g->m_4 > m_18)
                m_18 = g->m_4;
            *out = g;
        }
        return 0;
    }
    int _00[4];
    int m_10;
    int _14;
    int m_18;
    int m_1c;
    void *m_20;
    int _24[2];
    int m_2c[4];
    int m_3c;
};

// FUNCTION: GAME 0x10008d40
int c_GUI_fontV::Save(c_REC_fileV *f, int key)
{
    s_REC_keyV k;
    s_GUI_fontHdr h;
    int *list;
    unsigned int n;
    s_GUI_glyph *g;
    int id;
    int r;
    k.m_00 = 0x1002;
    k.m_04 = key;
    k.m_08 = 0;
    r = f->Begin(&k);
    if (r)
        return r;
    id = 1;
    h.m_0 = 0x50;
    h.m_4 = 0;
    h.m_8 = m_10;
    h.m_10 = m_1c;
    h.m_c = m_18;
    f->WriteRawI(&id, &h, sizeof h);
    r = GUI_HashList(m_20, &list, &n);
    if (r || !n) {
        f->End();
        return r;
    }
    id = 2;
    int e = f->WriteRawI(&id, list, n * 4);
    if (e) {
        f->End();
        return e;
    }
    for (unsigned int i = 0; i < n; i++) {
        if (!GetGlyph(list[i], &g)) {
            k.m_00 = 0x1003;
            k.m_04 = list[i];
            k.m_08 = 0;
            if (!f->Begin(&k)) {
                id = 1;
                f->WriteRaw(&id, g, 0x14);
                g->m_10->Save(f, 0);
                f->EndX();
            }
            GUI_HashDel(m_20, list[i]);
        }
    }
    GUI_HashListFree(list);
    f->EndX();
    return 0;
}

struct s_GAM_hvec { float x, y, z, w; };
struct s_GAM_matrix { float m[4][4]; };
c_Vector3 GAM_Dehomogenize(const s_GAM_hvec *h);    // 0x100499d0
class c_GAM_nodW {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    c_Vector3 GetWorldPos()
    {
        s_GAM_matrix m;
        GetWorld(&m);
        return GAM_Dehomogenize(&m_c);
    }
    int _00[3];
    s_GAM_hvec m_c;
};
struct s_ED_light {
    c_Vector3 m_0;
    float m_c, m_10, m_14, m_18, m_1c;
    unsigned int m_20;
    int _24[4];
    c_Vector3 m_34;
    void SetPos(const c_Vector3 &v) { m_0 = v; m_20 |= 4; }
    void SetC(float v) { m_c = v; m_20 |= 4; }
    void Set10(float v) { m_10 = v; m_20 |= 4; }
    void Set14(float v) { m_14 = v; m_20 |= 4; }
    void Set18(float v) { m_18 = v; m_20 |= 4; }
    void Set1c(float v) { m_1c = v; m_20 |= 4; }
};
struct s_NOD {
    int _00;
    c_GAM_nodW *m_4;
    int _08[29];
    int m_7c;
    s_ED_light *m_80;
};
class c_ED_slotW {
public:
    int Prop(int a, int b, void *data);             // 0x1003ba50
    char *m_0;
    void *m_4;
    s_NOD *m_8;
};
struct s_ED_sel { unsigned int m_0; s_NOD *m_4; };
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern c_ED_slotW **g_1022fc94;
extern unsigned int g_1022fc98;
extern int g_1054d9a0;
extern s_ED_light g_10226ec8;
int ED_NewEntity(int type, unsigned int idx, int b); // 0x1005c8c0
BOOL CALLBACK ED_ModeDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x1005cba0
BOOL CALLBACK ED_AskFloatDlg(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x1005cc70
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

// FUNCTION: GAME 0x1005cd40
void ED_CreateCmd(int cmd)
{
    int b = 0;
    switch (cmd) {
    case 7:
        if (!g_1022fca0)
            return;
        if (g_1022fca0 == 1 && g_1022fc9c[0].m_0) {
            s_NOD *e = g_1022fc94[g_1022fc9c[0].m_0]->m_8;
            if (e && e->m_7c == 6) {
                float f;
                if (!DialogBoxParamA(g_1077748c->GetInst(), (char *)0xe4, g_1077748c->GetWnd(), ED_AskFloatDlg, (LPARAM)&f))
                    return;
                if (f < 0.001f)
                    return;
                f *= f;
                c_Vector3 p;
                p = g_1022fc94[g_1022fc9c[0].m_0]->m_8->m_4->GetWorldPos();
                for (unsigned int i = 1; i < g_1022fc98; i++) {
                    if (g_1022fc94[i]) {
                        s_NOD *n = g_1022fc94[i]->m_8;
                        if (n && (n->m_7c == 1 || n->m_7c == 0)) {
                            if (V_DistSq(n->m_4->GetWorldPos(), p) <= f)
                                g_1022fc94[i]->Prop(0x34, 0, g_1022fc94[g_1022fc9c[0].m_0]->m_8);
                        }
                    }
                }
                return;
            }
        }
        break;
    case 2:
        switch (DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_CREATELIGHT", g_1077748c->GetWnd(), ED_ModeDlgProc, 0)) {
        case 0:
            return;
        case 2:
            b = 1;
            break;
        }
        break;
    }
    int idx = ED_NewEntity(cmd, 0, b);
    if (g_1054d9a0 && g_10226ec8.m_c > 1e-6f) {
        s_ED_light *l = g_1022fc94[idx]->m_8->m_80;
        l->SetPos(g_10226ec8.m_0);
        l->Set18(g_10226ec8.m_18);
        l->Set14(g_10226ec8.m_14);
        l->Set10(g_10226ec8.m_10);
        l->Set1c(g_10226ec8.m_1c);
        l->SetC(g_10226ec8.m_c);
        l->m_34 = g_10226ec8.m_34;
        l->m_20 = g_10226ec8.m_20;
    }
}

// FUNCTION: GAME 0x10011890
unsigned int __stdcall GUI_TranslateKey(unsigned int k, int lp)
{
    switch (k) {
    case 0x8: k = 0x8; break;
    case 0x9: k = 0x9; break;
    case 0xd: k = 0xd; break;
    case 0x1b: k = 0x1b; break;
    case 0x20: k = 0x20; break;
    case 0x21: k = 0x21; break;
    case 0x22: k = 0x22; break;
    case 0x23: k = 0x23; break;
    case 0x24: k = 0x24; break;
    case 0x25: k = 0x25; break;
    case 0x26: k = 0x26; break;
    case 0x27: k = 0x27; break;
    case 0x28: k = 0x28; break;
    case 0x2d: k = 0x2d; break;
    case 0x2e: k = 0x2e; break;
    case 0x60: k = 0x60; break;
    case 0x61: k = 0x61; break;
    case 0x62: k = 0x62; break;
    case 0x63: k = 0x63; break;
    case 0x64: k = 0x64; break;
    case 0x65: k = 0x65; break;
    case 0x66: k = 0x66; break;
    case 0x67: k = 0x67; break;
    case 0x68: k = 0x68; break;
    case 0x69: k = 0x69; break;
    case 0x6a: k = 0x6a; break;
    case 0x6b: k = 0x6b; break;
    case 0x6d: k = 0x6d; break;
    case 0x6f: k = 0x6f; break;
    case 0x6e: k = 0x6e; break;
    case 0x70: k = 0x70; break;
    case 0x71: k = 0x71; break;
    case 0x72: k = 0x72; break;
    case 0x73: k = 0x73; break;
    case 0x74: k = 0x74; break;
    case 0x75: k = 0x75; break;
    case 0x76: k = 0x76; break;
    case 0x77: k = 0x77; break;
    case 0x78: k = 0x78; break;
    case 0x79: k = 0x79; break;
    case 0x7a: k = 0x7a; break;
    case 0x7b: k = 0x7b; break;
    case 0x90: k = 0x90; break;
    case 0x91: k = 0x91; break;
    case 0x14: k = 0x14; break;
    case 0xbd: k = 0xbd; break;
    case 0xbb: k = 0xbb; break;
    case 0xdc: k = 0xdc; break;
    case 0xdb: k = 0xdb; break;
    case 0xdd: k = 0xdd; break;
    case 0xba: k = 0xba; break;
    case 0xde: k = 0xde; break;
    case 0xbc: k = 0xbc; break;
    case 0xbe: k = 0xbe; break;
    case 0xbf: k = 0xbf; break;
    case 0xc0: k = 0xc0; break;
    }
    if (GetKeyState(VK_LSHIFT) & 0x8000)
        k |= 0x80000000;
    if (GetKeyState(VK_RSHIFT) & 0x8000)
        k |= 0x40000000;
    if (GetKeyState(VK_LCONTROL) & 0x8000)
        k |= 0x20000000;
    if (GetKeyState(VK_RCONTROL) & 0x8000)
        k |= 0x10000000;
    if (GetKeyState(VK_LMENU) & 0x8000)
        k |= VK_LMENU;
    if (GetKeyState(VK_RMENU) & 0x8000)
        k |= VK_RMENU;
    if (GetKeyState(VK_CAPITAL) & 1)
        k |= 0x800000;
    if (GetKeyState(VK_NUMLOCK) & 1)
        k |= 0x400000;
    if (GetKeyState(VK_SCROLL) & 1)
        k |= 0x200000;
    if (k & 0xc0000000)
        k |= 0x80000;
    if (k & 0x30000000)
        k |= 0x40000;
    if (k & 0xc000000)
        k |= 0x20000;
    return k;
}

struct s_GUI_barInfo { float m_min, m_max, m_pos, m_page, m_step; unsigned int m_flags; };
class c_GUI_barV {
public:
    void GetInfo(s_GUI_barInfo *s);                 // 0x10014830
};
class c_GUI_listV {
public:
    int Send(int msg, int a, int b);                // 0x100027c0
    int Mark(unsigned int i, int on);               // 0x1000dde0
    int SetRange(int a, int b, int on);             // 0x1000de80
    int Select(unsigned int i, int on);             // 0x1000dca0
    int OnKey(int msg, unsigned int key, int c);
    int _00[61];
    int m_f4;
    int m_f8;
    int _fc[11];
    unsigned int m_128;
    c_GUI_barV *m_12c;
};

// FUNCTION: GAME 0x1000fa70
int c_GUI_listV::OnKey(int msg, unsigned int key, int c)
{
    int v = msg;
    s_GUI_barInfo s;
    int n = m_128;
    int pg;
    unsigned int cur = m_f4;
    if (v == 0x10) {
        switch (key & 0xffff) {
        case VK_RIGHT:
            if (n && !Send(0x502, cur, 2)) {
                Mark(-1, 0);
                if (key & 0x80000) {
                    if (cur + 1 < n)
                        cur++;
                    SetRange(m_f8, cur, 1);
                    Select(cur, 1);
                }
                else {
                    if (cur + 1 < n)
                        cur++;
                    m_f8 = cur;
                    Select(cur, 1);
                }
                Send(0x501, cur, 2);
            }
            break;
        case VK_DOWN:
        case VK_LEFT:
        case VK_UP:
            if (n && !Send(0x502, cur, 2)) {
                Mark(-1, 0);
                if (key & 0x80000) {
                    if (0 <= (int)(cur - 1))
                        cur--;
                    SetRange(m_f8, cur, 1);
                    Select(cur, 1);
                }
                else {
                    if ((int)(cur - 1) >= 0)
                        cur--;
                    m_f8 = cur;
                    Select(cur, 1);
                }
                Send(0x501, cur, 2);
            }
            break;
        case VK_HOME:
            if (n && !Send(0x502, cur, 2)) {
                Mark(-1, 0);
                if (key & 0x80000) {
                    SetRange(m_f8, 0, 1);
                    Select(0, 1);
                }
                else
                    Select(0, 1);
                Send(0x501, 0, 2);
            }
            break;
        case VK_END:
            if (n && !Send(0x502, cur, 2)) {
                Mark(-1, 0);
                if (key & 0x80000)
                    SetRange(m_f8, n - 1, 1);
                cur = n - 1;
                Select(cur, 1);
                Send(0x501, cur, 2);
            }
            break;
        case VK_PRIOR:
            if (n && !Send(0x502, cur, 2)) {
                m_12c->GetInfo(&s);
                Mark(-1, 0);
                pg = (int)s.m_page;
                if (pg)
                    cur = m_f4 - pg + 1;
                else
                    cur = 0;
                if (0 > (int)cur)
                    cur = 0;
                if (key & 0x80000) {
                    SetRange(m_f8, cur, 1);
                    Select(cur, 1);
                }
                else {
                    Select(cur, 1);
                    m_f8 = cur;
                }
                Send(0x501, cur, 2);
            }
            break;
        case VK_NEXT:
            if (n && !Send(0x502, cur, 2)) {
                m_12c->GetInfo(&s);
                Mark(-1, 0);
                pg = (int)s.m_page;
                if (pg)
                    cur = m_f4 - 1 + pg;
                else
                    cur = n;
                if (cur > n - 1)
                    cur = n - 1;
                if (0x80000 & key) {
                    SetRange(m_f8, cur, 1);
                    Select(cur, 1);
                }
                else {
                    Select(cur, 1);
                    m_f8 = cur;
                }
                Send(0x501, cur, 2);
            }
            break;
        }
    }
    return 0;
}

// Scene saving, waypoint saving, credits init, tab strip drawing, import table reader.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern HANDLE g_1077774c;
#define GFREE0(p) if (p) HeapFree(g_1077774c, 0, p);
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int size, unsigned int n, FILE *f);
__declspec(dllimport) FILE *fopen_safe(const char *n, const char *m);
__declspec(dllimport) int fclose_safe(FILE *f);
__declspec(dllimport) int COM_REG_GetDword(char *n, unsigned long *v, unsigned long def);
__declspec(dllimport) void *BF_FileOpen(char *n, unsigned long f);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
class c_COM_WP {
public:
    int _0[3];
    int m_c;
    int _10[2];
    short m_18;
    short _1a[3];
    short m_20[1];
};
__declspec(dllimport) c_COM_WP *COM_WP_Get(short id);

struct c_Vector3 { float x, y, z; };
struct s_CAM { float x, y, z; float _c[6]; float m_24, m_28, m_2c; };
class c_GAM_drv8 {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual s_CAM *GetCam();                        // +0x70
    virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9c();
    virtual void Va0(); virtual void Va4(); virtual void Va8(); virtual void Vac();
    virtual void Vb0(); virtual void Vb4(); virtual void Vb8(); virtual void Vbc();
    virtual void Vc0(); virtual void Vc4(); virtual void Vc8(); virtual void Vcc();
    virtual void Vd0(); virtual void Vd4(); virtual void Vd8(); virtual void Vdc();
    virtual void Ve0(); virtual void Ve4(); virtual void Ve8();
    virtual unsigned int GetVal(int id);            // +0xec
};
extern c_GAM_drv8 *g_1077748c;

extern char *g_1022fc68;
extern unsigned int g_102536e8;
extern unsigned int g_1039398c;
void GAM_WBuf_Append(const void *data, unsigned int len); // 0x1007c510
inline void WBufAppendI(const void *data, unsigned int len)
{
    while (g_102536e8 + len > g_1039398c) {
        char *p = (char *)HeapAlloc(g_1077774c, 0, g_1039398c + 50000);
        memcpy(p, g_1022fc68, g_1039398c);
        g_1039398c += 50000;
        if (g_1022fc68)
            HeapFree(g_1077774c, 0, g_1022fc68);
        g_1022fc68 = p;
    }
    memcpy(g_1022fc68 + g_102536e8, data, len);
    g_102536e8 += len;
}
inline void WBufBeginI(int t)
{
    int tag = t;
    if (g_102536e8) {
        COM_message("ED_SCN2_Save_BeginB error");
        g_102536e8 = 0;
    }
    WBufAppendI(&tag, 4);
    GAM_WBuf_Append(&tag, 4);
}
inline void WBufEndI(FILE *f)
{
    *(unsigned int *)(g_1022fc68 + 4) = g_102536e8;
    fwrite_safe(g_1022fc68, 1, g_102536e8, f);
    g_102536e8 = 0;
}

// FUNCTION: GAME 0x1007e370
void ED_SCN2_SaveWP(short id, FILE *f)
{
    WBufBeginI(6);
    c_COM_WP *w = COM_WP_Get(id);
    WBufAppendI(&id, 2);
    WBufAppendI(&w->m_c, 4);
    WBufAppendI(&w->m_18, 1);
    for (int i = 0; i < w->m_18; i++)
        WBufAppendI(&w->m_20[i], 2);
    WBufEndI(f);
}

extern char g_102217f8[];
int ED_StrICmp(const char *a, const char *b);       // 0x101d6700
void *GAM_101d5acf(unsigned int size);              // 0x101d5acf
void GAM_101d59e6(void *p);                         // 0x101d59e6

// STUB: GAME 0x1001f580 total kept in ecx instead of the stack, zero register
int GAM_GetImports(char *base, char *name, DWORD **out, int *outn)
{
    if (((IMAGE_DOS_HEADER *)base)->e_magic != IMAGE_DOS_SIGNATURE) {
        strcpy(g_102217f8, "get_image_import_address_table(): Incorrect MS-DOS signature.");
        return -2;
    }
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) {
        strcpy(g_102217f8, "get_image_import_address_table(): Not Win32 application.");
        return -3;
    }
    short ch = nt->FileHeader.Characteristics & 0x2002;
    if (ch == 0) {
        strcpy(g_102217f8, "get_image_import_address_table(): Not EXE nor DLL.");
        return -4;
    }
    if (nt->OptionalHeader.Magic != 0x10b) {
        strcpy(g_102217f8, "get_image_import_address_table(): Incorrect 'magic'.");
        return -5;
    }
    IMAGE_IMPORT_DESCRIPTOR *imp = (IMAGE_IMPORT_DESCRIPTOR *)(base + nt->OptionalHeader.DataDirectory[1].VirtualAddress);
    DWORD *res = 0;
    int total = 0;
    while (imp->FirstThunk) {
        if (name) {
            if (!ED_StrICmp(name, base + imp->Name)) {
                DWORD *t = (DWORD *)(base + imp->FirstThunk);
                int n = 0;
                for (DWORD *q = t; *q; q++)
                    n++;
                res = (DWORD *)GAM_101d5acf(n * 4 + 8);
                if (!res) {
                    strcpy(g_102217f8, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(res, t, n * 4);
                res[n] = -1;
                res[n + 1] = -1;
                break;
            }
        } else {
            DWORD *t = (DWORD *)(base + imp->FirstThunk);
            int n = 0;
            for (DWORD *q = t; *q; q++)
                n++;
            if (!total) {
                int nt = n + 2;
                res = (DWORD *)GAM_101d5acf(nt * 4);
                if (!res) {
                    strcpy(g_102217f8, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(res, t, n * 4);
                res[n] = -1;
                res[n + 1] = -1;
                total = nt;
            } else {
                int nt = total + n + 1;
                DWORD *p = (DWORD *)GAM_101d5acf(nt * 4);
                if (!p) {
                    if (res)
                        GAM_101d59e6(res);
                    strcpy(g_102217f8, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(p, res, (total - 1) * 4);
                memcpy(p + total - 1, t, n * 4);
                GAM_101d59e6(res);
                p[nt - 2] = -1;
                p[nt - 1] = -1;
                res = p;
                total = nt;
            }
        }
        imp++;
    }
    if (!res) {
        strcpy(g_102217f8, "get_image_import_address_table(): Symbol not found.");
        return -11;
    }
    if (out)
        *out = res;
    else
        GAM_101d59e6(res);
    if (outn)
        *outn = total;
    return 0;
}

class c_GAM_str8 {
public:
    char *Get();                                    // 0x10003df0
};
struct s_GUI_tab { c_GAM_str8 *m_0; int m_4; unsigned int m_8; };
int GUI_HashGet(void *h, void *k, s_GUI_tab **out); // 0x10023b60
int GUI_HashDel(void *h, void *k);                  // 0x10023ba0
int GUI_HashList(void *h, void ***list, unsigned int *n); // 0x10023c40
void GUI_HashListFree(void *list);                  // 0x10023c60
class c_GUI_bmp8 {
public:
    void Clear(RECT *r);                            // 0x10005a60
    void Fill(int x0, int y0, int x1, int y1);      // 0x10005b00
    void Frame(RECT *r, int c);                     // 0x10005ba0
    void SetColor(int c);                           // 0x100060f0
    void Line(int x0, int y0, int x1, int y1);      // 0x10006400
    int TextOut(c_GUI_bmp8 *dst, int col, int x, int y, char *s); // 0x10007470
    int CalcRect(char *s, RECT *r, int f);          // 0x10007680
    void Draw(c_GUI_bmp8 *c, int col, char *text, RECT *r); // 0x10008400
};
class c_GUI_tabs8 {
public:
    void Flush(RECT *r);                            // 0x10001a20
    void Draw();
    int _00[3];
    RECT m_c;
    c_GUI_bmp8 *m_1c;
    int _20[2];
    unsigned int m_28;
    unsigned int m_2c;
    int _30[7];
    int m_4c;
    int m_50;
    int _54;
    int m_58;
    int m_5c;
    int _60;
    int m_64;
    int _68[2];
    int m_70;
    int _74[3];
    int m_80;
    int _84;
    int m_88;
    int _8c[2];
    c_GUI_bmp8 *m_94;
    int _98[22];
    unsigned int m_f0;
    int _f4[3];
    void *m_100;
};

// FUNCTION: GAME 0x10016110
void c_GUI_tabs8::Draw()
{
    unsigned int n;
    void **list;
    int limit;
    unsigned int i;
    s_GUI_tab *t;
    RECT r;
    int pos = 0;
    int bg, fg;
    if (!GUI_HashList(m_100, &list, &n) && n) {
        i = 0;
        limit = (m_f0 & 1) ? m_c.right : m_c.bottom;
        for (; i < n && (unsigned int)pos < (unsigned int)limit; i++) {
            if (!GUI_HashGet(m_100, list[i], &t)) {
                char *s = t->m_0->Get();
                m_1c->SetColor(0xff000000);
                if (m_f0 & 1) {
                    r.left = pos + 1;
                    r.top = 1;
                    r.right = t->m_4 + pos;
                    r.bottom = m_c.bottom - 1;
                    m_1c->Line(pos, 0, pos, m_c.bottom);
                } else {
                    r.top = pos + 1;
                    r.right = m_c.right - 1;
                    r.left = 1;
                    r.bottom = t->m_4 + pos;
                    m_1c->Line(0, pos, m_c.right, pos);
                }
                if ((t->m_8 & 1) && !(m_28 & 0x40)) {
                    if (t->m_8 & 2) {
                        bg = m_5c;
                        fg = m_80;
                    } else {
                        bg = m_4c;
                        fg = m_70;
                    }
                } else {
                    bg = m_64;
                    fg = m_88;
                }
                m_1c->SetColor(bg);
                m_1c->Clear(&r);
                c_GUI_bmp8 *font = m_94;
                RECT q = r;
                q.left++;
                q.right--;
                q.bottom--;
                font->CalcRect(s, &q, 0x30);
                if (q.left < r.left + 1) {
                    q.left = r.left + 1;
                    q.right = r.right - 1;
                    font->Draw(m_1c, fg, s, &q);
                } else
                    font->TextOut(m_1c, fg, q.left, q.top, s);
                pos += t->m_4;
                GUI_HashDel(m_100, list[i]);
            }
        }
        GUI_HashListFree(list);
    }
    if (!pos) {
        m_1c->SetColor(m_50);
        m_1c->Clear(&m_c);
        if (m_2c & 0x80000000)
            m_1c->Frame(&m_c, m_58);
    } else {
        int e = (m_2c & 0x80000000) ? limit - 1 : pos;
        if (m_f0 & 1) {
            if (pos + 1 < m_c.right) {
                m_1c->SetColor(m_50);
                m_1c->Fill(pos + 1, 0, m_c.right, m_c.bottom);
            }
            m_1c->SetColor(0xff000000);
            m_1c->Line(pos, 0, pos, m_c.bottom);
            m_1c->Line(0, 0, e, 0);
            m_1c->Line(0, m_c.bottom - 1, e, m_c.bottom - 1);
            if (e != pos)
                m_1c->Line(e, 0, e, m_c.bottom);
        } else {
            m_1c->SetColor(0xff000000);
            m_1c->Line(0, pos, m_c.right, pos);
            m_1c->Line(0, 0, 0, pos);
            m_1c->Line(m_c.right - 1, 0, m_c.right - 1, pos);
            pos++;
            if (pos < m_c.bottom) {
                m_1c->SetColor(m_50);
                m_1c->Fill(0, pos, m_c.right, m_c.bottom);
            }
        }
    }
    Flush(&m_c);
}

struct s_GAM_credOpt { float m_0, m_4, m_8, m_c; unsigned char m_10, m_11; };
extern int g_10224db4, g_102245a4, g_10224dc0, g_10224fe4, g_102245a0, g_10224db8, g_102253fc, g_1022458c;
extern int g_10224fe8, g_10224590, g_10224578, g_10224dac, g_10224ff4, g_102253f8, g_10224fec;
extern unsigned int g_1022457c;
extern void *g_10224584;
extern void *g_10224dbc;
extern void *g_10224588, *g_10224dcc, *g_10224580;
extern float g_10224dd0, g_10224db0, g_10225404, g_10224598, g_1022459c, g_10224dc4, g_10224dc8, g_10225400, g_10224594, g_10224ff0, g_10224dd4;
extern char g_102249ac[];

// STUB: GAME 0x10034a80 constant 3 and strcpy count registers swapped
int GAM_CreditsInit(char *name, s_GAM_credOpt *o)
{
    g_10224db4 = 0;
    void *f = BF_FileOpen(name, 0x80000000);
    if (!f)
        return -1;
    unsigned int size = (unsigned int)BF_FileSize(f);
    g_10224dbc = HeapAlloc(g_1077774c, 0, size);
    if (!g_10224dbc) {
        BF_FileClose(f);
        return -3;
    }
    if (size != BF_FileRead(f, g_10224dbc, size)) {
        GFREE(g_10224dbc);
        BF_FileClose(f);
        return -2;
    }
    BF_FileClose(f);
    g_102245a4 = 0;
    g_10224dc0 = 0;
    g_10224dd0 = 0.0f;
    g_10224db0 = 0.1f;
    g_10224fe4 = -1;
    g_10225404 = 0.0f;
    g_102245a0 = 0x28cb;
    g_10224db8 = 0x28cc;
    g_102253fc = 0x28cd;
    g_1022458c = 2;
    g_10224598 = 1.0f;
    g_1022459c = 1.0f;
    if (o) {
        g_10224dc4 = o->m_0;
        g_10224dc8 = o->m_4;
        g_10225400 = o->m_8;
        g_10224594 = o->m_c;
        if (o->m_10 > 0) {
            g_10224fe8 = o->m_10;
            g_1022459c = g_10224594 / (float)(g_1077748c->GetVal(2) * g_10224fe8);
            if (o->m_11)
                g_10224598 = g_1022459c;
        } else
            g_10224fe8 = (int)(g_10224594 / ((float)g_1077748c->GetVal(2) * g_1022459c));
    } else {
        g_10224dc4 = 0.0f;
        g_10224dc8 = 0.0f;
        g_10225400 = 800.0f;
        g_10224594 = 600.0f;
        g_10224fe8 = (int)(g_10224594 / ((float)g_1077748c->GetVal(2) * g_1022459c));
    }
    g_1022457c = 100;
    g_10224590 = 0;
    g_10224588 = HeapAlloc(g_1077774c, 0, g_1022457c * 4);
    if (!g_10224588) {
        GFREE(g_10224dbc);
        return -3;
    }
    g_10224dcc = HeapAlloc(g_1077774c, 0, g_1022457c * 4);
    if (!g_10224dcc) {
        GFREE(g_10224dbc);
        GFREE(g_10224588);
        return -3;
    }
    g_10224580 = HeapAlloc(g_1077774c, 0, g_1022457c * 4);
    if (!g_10224580) {
        GFREE(g_10224dbc);
        GFREE(g_10224588);
        GFREE(g_10224dcc);
        return -3;
    }
    g_10224578 = -1;
    strcpy(g_102249ac, "g\\textures\\credits");
    g_10224dac = 0;
    g_10224ff4 = 0;
    g_10224584 = 0;
    g_102253f8 = 1;
    g_10224fec = 3;
    g_10224ff0 = 1.0f;
    g_10224dd4 = 1.0f;
    g_10224db4 = 3;
    return 0;
}

struct s_NOD {
    int _00[22];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[10];
    int m_98;
};
struct s_ED_cmd8 { unsigned int m_0; s_ED_cmd8 *m_4; s_ED_cmd8 *m_8; int m_c; int m_10; char m_14[4]; };
extern unsigned int g_1054eee8;
extern unsigned __int64 g_1054eef0;
extern s_ED_cmd8 *g_1054eef8, *g_1054eefc, *g_1054ef00;
extern int g_1025324c;
extern s_NOD *g_1022fc90;
extern char g_106aa2d0[];
extern float g_106aa31c;
extern int g_106aa320;
extern int g_1022cb18[23];
extern void *g_106abb80;
class c_ED_groups8 {
public:
    void Save(FILE *f, int old);                    // 0x10088540
};
extern c_ED_groups8 g_106a2cb0;
unsigned __int64 GAM_Ticks();                       // 0x10059360
void ED_SaveSlots(FILE *f);                         // 0x10059c00
void ED_AfterSave();                                // 0x10068090
void ED_FreeAttached();                             // 0x10068750
void GAM_1007c4d0(s_NOD *n);                        // 0x1007c4d0
void ED_SaveNodes(s_NOD *n, FILE *f);               // 0x1007fb90
void ED_SaveSlotNames(FILE *f);                     // 0x10080c00
void ED_SaveScs(char *name);                        // 0x10081560
void ED_SaveTail(FILE *f);                          // 0x1008b690
void ED_Save98000(void *p, FILE *f);                // 0x10098000
int GAM_IsGameMode();                               // 0x1013bea0

struct s_ED_scnHead {
    unsigned int m_0;
    SYSTEMTIME m_4;
    c_Vector3 m_14;
    float m_20, m_24;
    unsigned int m_28;
    int _2c[24];
};

inline void ED_CmdFree(s_ED_cmd8 *p)
{
    while (p) {
        s_ED_cmd8 *next = p->m_4;
        GFREE0(p);
        p = next;
    }
}
inline void ED_CmdTouch()
{
    g_1054eee8 = (g_1054eee8 & ~2) | 1;
    g_1054eef0 = GAM_Ticks();
}

inline int ED_ViewMask()
{
    int m = 0;
    for (unsigned int i = 0; i < 23; i++)
        if (g_1022cb18[i])
            m += 1 << i;
    return m;
}
inline float ED_DirYaw(float x, float y, float z) { return (float)atan2(x, y); }
inline float ED_DirPitch(float x, float y, float z) { double yy = y * y; return (float)atan2(z, sqrt(yy + x * x)); }

// FUNCTION: GAME 0x100811a0
void ED_SCN_Save(char *name, int old)
{
    s_ED_scnHead h;
    unsigned long opt;
    unsigned int i;
    memset(&h, 0, sizeof(h));
    h.m_0 = 0xff000006;
    h.m_28 |= 1;
    COM_REG_GetDword("PTE_ED_PROP_SAVELOAD_OPT", &opt, 0);
    if (opt)
        h.m_28 |= 2;
    GetSystemTime(&h.m_4);
    s_CAM *cam = g_1077748c->GetCam();
    h.m_14 = *(c_Vector3 *)cam;
    h.m_20 = (float)-atan2(cam->m_24, cam->m_28);
    h.m_24 = -ED_DirPitch(cam->m_24, cam->m_28, cam->m_2c);
    SetFileAttributesA(name, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen_safe(name, "wb");
    if (!f) {
        COM_message("Cannot save scene");
        return;
    }
    if (GAM_IsGameMode() == 1)
        ED_FreeAttached();
    fwrite_safe(&h, 1, 0x64, f);
    s_NOD *root = g_1022fc90;
    root->m_98 = 0;
    root->m_58 &= ~8;
    for (i = 0; i < root->m_68; i++)
        GAM_1007c4d0(root->m_6c[i]);
    ED_SaveSlotNames(f);
    ED_SaveNodes(g_1022fc90, f);
    int v = 0xff;
    fwrite_safe(&v, 1, 4, f);
    ED_SaveSlots(f);
    opt = 0xd;
    fwrite_safe(&opt, 1, 4, f);
    fwrite_safe(g_106aa2d0, 1, 0x40, f);
    fwrite_safe(&g_106aa31c, 1, 4, f);
    fwrite_safe(&g_106aa320, 1, 4, f);
    opt = ED_ViewMask();
    fwrite_safe(&opt, 1, 4, f);
    g_106a2cb0.Save(f, old);
    ED_SaveTail(f);
    ED_Save98000(g_106abb80, f);
    fclose_safe(f);
    if (GAM_IsGameMode() == 1)
        ED_AfterSave();
    GFREE(g_1022fc68);
    g_102536e8 = 0;
    g_1039398c = 0;
    ED_CmdTouch();
    ED_CmdFree(g_1054ef00);
    ED_CmdFree(g_1054eef8);
    g_1054eef8 = 0;
    g_1054eefc = 0;
    g_1054ef00 = 0;
    ED_SaveScs(name);
    int len = strlen(name);
    s_ED_cmd8 *n = (s_ED_cmd8 *)HeapAlloc(g_1077774c, 0, len + 0x18);
    n->m_0 = len + 0x18;
    n->m_c = 8;
    strcpy(n->m_14, name);
    if (g_1054ef00) {
        ED_CmdFree(g_1054ef00);
        g_1054ef00 = 0;
    }
    n->m_10 = g_1025324c;
    if (g_1054eef8) {
        g_1054eefc->m_4 = n;
        n->m_8 = g_1054eefc;
        n->m_4 = 0;
        g_1054eefc = n;
    } else {
        g_1054eefc = n;
        g_1054eef8 = n;
        n->m_4 = 0;
        n->m_8 = 0;
    }
    ED_CmdTouch();
}

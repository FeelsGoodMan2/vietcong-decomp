// Editor scene open, selection info panel, node id table saving, animation event dialog, GUI table drawing.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct c_Vector3 {
    c_Vector3() {}
    float x, y, z;
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline float V_Len(const c_Vector3 &d) { return (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z); }
struct s_NOD {
    int _00[22];
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[10];
    unsigned int m_98;
};

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *a, char *b);
__declspec(dllimport) void COM_TXT_CutFilename(char *a);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *a);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void COM_EXCP_SetTxtProc(unsigned long a, char *b);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_SndExt_ResetPlayers();
__declspec(dllimport) int SNDS_Music_StopAll();
__declspec(dllimport) void *COM_SHM_Load(char *a);
__declspec(dllimport) void COM_SHM_Release();
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_SetText(char *f, ...);
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int s, unsigned int n, FILE *f);

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drvD {
public:
    V10(A) V10(B) V10(C) V10(D) V10(E) V10(F) V10(G) V10(H) V10(I) V10(J) V10(K)
    virtual void L0(); virtual void L1(); virtual void L2(); virtual void L3();
    virtual void SetLevelDir(char *d);              // +0x1c8
};
extern c_GAM_drvD *g_1077748c;
extern HANDLE g_1077774c;
extern char g_10778474[];
extern char g_102535dc[];

struct s_ED_cmd {
    int m_0;
    s_ED_cmd *m_4;
};
class c_ED_cmds {
public:
    int Check(char *name);                          // 0x10060670
    int Load(char *name);                           // 0x10060320
    void DropSel(int check);                        // 0x10062410
    void Reset()
    {
        m_0 = (m_0 & ~2) | 1;
        m_8 = GAM_Ticks();
        s_ED_cmd *c, *n;
        for (c = m_18; c; c = n) {
            n = c->m_4;
            if (c)
                HeapFree(g_1077774c, 0, c);
        }
        for (c = m_10; c; c = n) {
            n = c->m_4;
            if (c)
                HeapFree(g_1077774c, 0, c);
        }
        m_10 = 0;
        m_14 = 0;
        m_18 = 0;
    }
    static unsigned __int64 GAM_Ticks();            // 0x10059360
    unsigned int m_0;
    int _4;
    unsigned __int64 m_8;
    s_ED_cmd *m_10;
    s_ED_cmd *m_14;
    s_ED_cmd *m_18;
};
extern c_ED_cmds g_1054eee8;
class c_ED_entListS {
public:
    void Rebuild();                                 // 0x10049e20
};
extern c_ED_entListS g_1022fc70;
extern s_NOD *g_1022fc90;

void GAM_1013bd30();                                // 0x1013bd30
void GAM_LF_Add(char *s);                           // 0x10138500
void GAM_SetRelPath(const char *s);                 // 0x101b73f0
void GAM_Set_LoadedFilename(char *s);               // 0x10139850
void ED_SCN_New(int a);                             // 0x10064cf0
void GAM_10079fb0(s_NOD *n);                        // 0x10079fb0
char *GAM_GetLevelSubDir();                         // 0x10139390
int ED_SCN2_Open(char *s);                          // 0x10083f80

inline int ED_FileType(char *ext)
{
    if (COM_TXT_strings_same(ext, "scn"))
        return 1;
    return COM_TXT_strings_same(ext, "sco") ? 2 : 3;
}
inline void ED_ClearVis(s_NOD *n)
{
    n->m_58 &= ~0x8000;
    for (unsigned int i = 0; i < n->m_68; i++)
        GAM_10079fb0(n->m_6c[i]);
}

// FUNCTION: GAME 0x10065850
int ED_SCN_Open(char *name)
{
    int ext;
    char buf[0x200];
    GAM_1013bd30();
    GAM_LF_Add(name);
    strcpy(g_10778474, name);
    COM_TXT_ReleativeToDir(g_10778474, g_102535dc);
    COM_TXT_CutFilename(g_10778474);
    g_1077748c->SetLevelDir(g_10778474);
    LG(3, "New level directory set: %s", g_10778474);
    GAM_SetRelPath(name);
    GAM_Set_LoadedFilename(name);
    COM_EXCP_SetTxtProc(3, name);
    COM_EXCP_SetProc(9, timeGetTime());
    COM_SndExt_ResetPlayers();
    SNDS_Music_StopAll();
    ext = *(int *)(name + strlen(name) - 3);
    COM_TXT_ConvertToSmallCaseString((char *)&ext);
    switch (ED_FileType((char *)&ext)) {
    default:
        ED_SCN_New(0);
        g_1054eee8.Reset();
        COM_SHM_Release();
        if (!g_1054eee8.Check(name)) {
            COM_message("Cannot open scene '%s' : some included BESes are missing, look at 'c:\\pten_log.txt'", name);
            return 0;
        }
        GAM_Set_LoadedFilename(name);
        COM_INFW_Create();
        COM_INFW_SetText("Loading scene");
        if (!g_1054eee8.Load(name))
            return 0;
        COM_INFW_SetText("Executing History");
        g_1054eee8.DropSel(0);
        ED_ClearVis(g_1022fc90);
        g_1022fc70.Rebuild();
        sprintf(buf, "%s\\ldt", GAM_GetLevelSubDir());
        COM_SHM_Load(buf);
        COM_INFW_Release();
        return 1;
    case 3:
        COM_message("ED_SCN_Open: Unknown filename extension: %s", name);
        return 0;
    case 2:
        return ED_SCN2_Open(name);
    }
}

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};
class c_GUI_scroll {
public:
    int SetInfo(s_GUI_scrollInfo *s);               // 0x10014760
    void GetInfo(s_GUI_scrollInfo *s);              // 0x10014830
};
class c_GAM_gcell {
public:
    ~c_GAM_gcell();                                 // 0x10016f80
    int _00[7];
    unsigned int m_1c;
};
struct s_GAM_grow { c_GAM_gcell **m_00; };
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
struct s_GAM_ptrArr {
    void Del(unsigned int i)
    {
        if (i < m_8) {
            GAM_CopyMem(&m_0[i], &m_0[i + 1], (m_8 - i) * 4);
            m_8--;
            GAM_ZeroMem(&m_0[m_8], 4);
        }
    }
    s_GAM_grow **m_0;
    int m_4;
    unsigned int m_8;
};
class c_GAM_grid {
public:
    void Redraw();                                  // 0x10003170
    int ClearCell(unsigned int r, unsigned int c, unsigned int k); // 0x10017d60
    int DelRow(unsigned int r);
    unsigned int Vis() { return (m_18 - m_fc) / (m_100 + 2); }

    int _00[6];
    unsigned int m_18;
    int _1c[54];
    int m_f4;
    unsigned int m_f8;
    unsigned int m_fc;
    unsigned int m_100;
    int _104;
    unsigned int m_108;
    int _10c;
    s_GAM_ptrArr m_110;
    int _11c[2];
    unsigned int m_124;
    s_GAM_ptrArr m_128;
    c_GUI_scroll *m_134;
};

// FUNCTION: GAME 0x10016cb0
int c_GAM_grid::DelRow(unsigned int r)
{
    if (r >= m_110.m_8)
        return -1;
    unsigned int nc = m_124;
    for (unsigned int c = 0; c < nc; c++) {
        c_GAM_gcell *cell = m_110.m_0[r]->m_00[c];
        if (cell) {
            unsigned int n = cell->m_1c;
            for (unsigned int k = 0; k < n; k++)
                ClearCell(r, c, k);
            delete cell;
        }
    }
    s_GAM_grow *row = m_110.m_0[r];
    if (row) {
        operator delete(row->m_00);
        operator delete(row);
        m_110.m_0[r] = 0;
    }
    m_110.Del(r);
    m_128.Del(r);
    unsigned int num = m_110.m_8;
    if (num == 0)
        m_f4 = -1;
    s_GUI_scrollInfo s;
    if ((int)(num - Vis()) >= 0) {
        m_134->GetInfo(&s);
        int v = Vis();
        s.m_page = (float)v;
        s.m_max = (float)num;
        if (s.m_pos != 0.0f)
            s.m_pos -= 1.0f;
        s.m_step = 1.0f;
        m_134->SetInfo(&s);
        if (m_110.m_8 - m_f8 < Vis())
            m_f8 = m_110.m_8 - Vis();
    } else {
        m_134->GetInfo(&s);
        int v = Vis();
        s.m_min = 0.0f;
        s.m_max = 0.0f;
        s.m_pos = 0.0f;
        s.m_flags = 2;
        s.m_step = 1.0f;
        s.m_page = (float)v;
        m_134->SetInfo(&s);
    }
    if (r <= m_108)
        m_108--;
    Redraw();
    return m_110.m_8;
}

struct s_ED_meas { c_Vector3 m_0; c_Vector3 m_c; float m_18; };
extern s_ED_meas g_1022cc24;
struct s_ED_measOut { float m_0; c_Vector3 m_4; c_Vector3 m_10; float m_1c; };
struct s_ED_measShown { int m_0; float m_4[8]; };
extern s_ED_measShown g_10551e58;
extern char g_101fdb08[8][0x20];
extern int g_101fdc08[8];
extern unsigned int g_106ab768;
extern HWND g_106a1e84;
struct s_ED_sel { unsigned int m_0; s_NOD *m_4; };
struct s_ED_slot { char *m_0; void *m_4; s_NOD *m_8; };
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern s_ED_slot **g_1022fc94;
extern unsigned int g_1022fc98;
struct s_ED_lastSel { unsigned int m_0; s_NOD *m_4; };
extern s_ED_lastSel g_106abbc8;
void ED_SelMaxCounts(int *a, int *b);               // 0x1005a740

// STUB: GAME 0x1005f2e0 scratch register rotation
void ED_ShowSelInfo()
{
    int b, a;
    char buf[0x40];
    char buf2[0x64];
    unsigned int i;
    if (g_106ab768 == 7 && g_1022cc24.m_c.x < 3.4028234663852886e+38f) {
        c_Vector3 d;
        s_ED_measOut o;
        float *v = &o.m_0;
        if (g_1022cc24.m_0.x != 3.4028234663852886e+38f) {
            d = V_Sub(g_1022cc24.m_0, g_1022cc24.m_c);
            o.m_0 = V_Len(d);
        } else
            o.m_0 = 3.4028234663852886e+38f;
        o.m_4 = d;
        o.m_10 = g_1022cc24.m_c;
        o.m_1c = g_1022cc24.m_18;
        if (o.m_0 != 3.4028234663852886e+38f)
            o.m_1c += o.m_0;
        for (i = 0; i < 8; i++) {
            if (*(int *)&v[i] != 0x7f7fffff && ((float)fabs(v[i] - g_10551e58.m_4[i]) > 0.0009f || !g_10551e58.m_0)) {
                g_10551e58.m_4[i] = v[i];
                sprintf(buf, "%s %2.3f", g_101fdb08[i], v[i]);
                SetDlgItemTextA(g_106a1e84, g_101fdc08[i], buf);
            }
        }
        g_10551e58.m_0 = 1;
    } else if (g_10551e58.m_0) {
        g_10551e58.m_0 = 0;
        for (i = 0; i < 8; i++) {
            sprintf(buf, "%s", g_101fdb08[i]);
            SetDlgItemTextA(g_106a1e84, g_101fdc08[i], buf);
        }
    }
    unsigned int n = g_1022fca0;
    if (n > 0) {
        s_NOD *e = g_1022fc9c[n - 1].m_4;
        if (!e) {
            unsigned int id = g_1022fc9c[n - 1].m_0;
            if (!id || !g_1022fc94[id])
                return;
            e = g_1022fc94[id]->m_8;
        }
        if (e && (n != g_106abbc8.m_0 || e != g_106abbc8.m_4)) {
            g_106abbc8.m_0 = n;
            g_106abbc8.m_4 = e;
            ED_SelMaxCounts(&a, &b);
            sprintf(buf2, "Static: %d", a);
            SetDlgItemTextA(g_106a1e84, 0x4e2, buf2);
            sprintf(buf2, "Dynamic: %d", b);
            SetDlgItemTextA(g_106a1e84, 0x4e3, buf2);
        }
    }
}

// FUNCTION: GAME 0x10080c00
void ED_SaveSlotNames(FILE *f)
{
    unsigned int i, num, cnt;
    char **names = (char **)HeapAlloc(g_1077774c, 0, g_1022fc98 * 4);
    memset(names, 0, g_1022fc98 * 4);
    num = 0;
    unsigned int *map = (unsigned int *)HeapAlloc(g_1077774c, 0, g_1022fc98 * 4 + 4);
    for (i = 0; i < g_1022fc98; i++) {
        if (g_1022fc94[i] && g_1022fc94[i]->m_0) {
            unsigned int k;
            for (k = 0; k < num; k++)
                if (COM_TXT_strings_same(g_1022fc94[i]->m_0, names[k]))
                    break;
            if (k == num) {
                names[num] = (char *)HeapAlloc(g_1077774c, 0, strlen(g_1022fc94[i]->m_0) + 1);
                strcpy(names[num], g_1022fc94[i]->m_0);
                num++;
            }
            map[i] = k;
        } else
            map[i] = -1;
    }
    fwrite_safe(&num, 1, 4, f);
    for (i = 0; i < num; i++) {
        cnt = strlen(names[i]);
        fwrite_safe(&cnt, 1, 4, f);
        fwrite_safe(names[i], 1, cnt, f);
        if (names[i]) {
            HeapFree(g_1077774c, 0, names[i]);
            names[i] = 0;
        }
    }
    if (names)
        HeapFree(g_1077774c, 0, names);
    cnt = 0;
    for (i = 0; i < g_1022fc98; i++) {
        if (g_1022fc94[i]) {
            g_1022fc94[i]->m_8->m_98 = i;
            g_1022fc94[i]->m_8->m_58 |= 8;
            cnt++;
        }
    }
    fwrite_safe(&cnt, 1, 4, f);
    for (i = 0; i < g_1022fc98; i++) {
        if (g_1022fc94[i]) {
            fwrite_safe(&i, 1, 4, f);
            fwrite_safe(&map[i], 1, 4, f);
        }
    }
    if (map)
        HeapFree(g_1077774c, 0, map);
}

class c_GUI_bmpD {
public:
    void SetColor(int c);                           // 0x100060f0
    void FillRect(RECT *r);                         // 0x10005a60
    int SetClip(int a, int b, int c, int d);        // 0x10005b00
    void Frame(RECT *r, int c);                     // 0x10005ba0
};
class c_GUI_nodeD {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Move(int x, int y);                // +0x10
    virtual void Resize(int w, int h);              // +0x14
};
int TAB_GetAt(void *t, int i, int *id, void *item); // 0x10023b80
void TAB_Release(void *t, int id);                  // 0x10023ba0
int TAB_GetNum(void *t, unsigned int *n);           // 0x10023be0
struct s_GUI_cellD { c_GUI_nodeD *m_0; int m_4; };
struct s_GUI_rowD { int m_0; int m_4; int m_8; int _c[2]; s_GUI_cellD *m_14; };
class c_GUI_tableD {
public:
    int _00[3];
    RECT m_c;
    c_GUI_bmpD *m_1c;
    int _20[3];
    unsigned int m_2c;
    int _30[8];
    int m_50;
    int _54;
    int m_58;
    int _5c[37];
    void *m_f0;
    unsigned int m_f4;
    unsigned int m_f8;
    int m_fc;
    int m_100;
    int m_104;
    int m_108;
    int *m_10c;
    int *m_110;
    void Flush(RECT *r);                            // 0x10001a20
    void Draw();
};

// FUNCTION: GAME 0x1000bde0
void c_GUI_tableD::Draw()
{
    unsigned int n;
    int id;
    s_GUI_rowD *it;
    RECT r;
    int lastRow = 0;
    if (TAB_GetNum(m_f0, &n))
        return;
    int y = m_100;
    for (unsigned int row = 0; row < n; row++) {
        if (row == n - 1)
            lastRow = 1;
        int x = m_fc;
        int lastCol = 0;
        if (!TAB_GetAt(m_f0, row, &id, &it)) {
            for (unsigned int i = 0; i < m_f8; i++) {
                if (i == m_f8 - 1)
                    lastCol = 1;
                if (it->m_14[i].m_0) {
                    m_1c->SetColor(0);
                    m_1c->SetClip(x, y, x + m_110[i], y + it->m_8);
                    it->m_14[i].m_0->Move(x, y);
                    it->m_14[i].m_0->Resize(m_110[i], it->m_8);
                    if (x < m_c.right && (lastCol || m_104 > 0)) {
                        r.left = x + m_110[i];
                        r.top = y;
                        r.bottom = y + it->m_8;
                        if (lastCol)
                            r.right = m_c.right;
                        else
                            r.right = r.left + m_104;
                        m_1c->SetColor(m_50);
                        m_1c->FillRect(&r);
                    }
                } else if (x < m_c.right) {
                    r.left = x;
                    r.top = y;
                    r.bottom += y + it->m_8;
                    if (lastCol)
                        r.right = m_c.right;
                    else
                        r.right = x + m_110[i] + m_104;
                    m_1c->SetColor(m_50);
                    m_1c->FillRect(&r);
                }
                x += m_10c[i] + m_104;
            }
            if (y < m_c.bottom && (m_108 > 0 || lastRow)) {
                r.left = 0;
                r.top = y + it->m_8;
                r.right = m_c.right;
                if (lastRow)
                    r.bottom = m_c.bottom;
                else
                    r.bottom = r.top + m_108;
                if (m_2c & 0x80000000) {
                    r.top--;
                    m_1c->SetColor(m_58);
                    m_1c->Frame(&r, m_50);
                } else {
                    m_1c->SetColor(m_50);
                    m_1c->FillRect(&r);
                }
            }
            y += m_108 + it->m_4;
            TAB_Release(m_f0, id);
        }
    }
    Flush(&m_c);
}

struct s_ED_animEv { char m_0[0x10]; float m_10; int m_14, m_18, m_1c, m_20, m_24; };
struct s_ED_anim {
    char m_0[0x100];
    char m_100[0x40];
    void *m_140;
    float m_144;
    float m_148;
    unsigned int m_14c;
    s_ED_animEv *m_150;
    int m_154;
};
struct s_ED_animWin {
    float End()
    {
        if (m_124 < 0x400)
            return m_12c[m_124].m_148;
        return 1.0f;
    }
    HWND m_0;
    int _04[0x48];
    unsigned int m_124;
    unsigned int m_128;
    s_ED_anim m_12c[0x400];
    int _5612c;
    int m_56130;
    float m_56134;
    float m_56138;
};
extern s_ED_animWin g_104f59b0;
extern s_ED_animEv g_1022cfa0;
extern char g_101fc014[0x18][0x24];
double ED_atof(const char *s);                      // 0x101d669b

// FUNCTION: GAME 0x10085b30
BOOL CALLBACK ED_AnimEventProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    char buf[0x40];
    BOOL ok;
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 3:
            g_1022cfa0.m_10 = g_104f59b0.m_56134;
            sprintf(buf, "%2.4f", g_104f59b0.m_56134);
            SetDlgItemTextA(h, 0x41d, buf);
            return 0;
        case 2:
            EndDialog(h, 0);
            return 0;
        case 1:
            GetDlgItemTextA(h, 0x41c, g_1022cfa0.m_0, 0xf);
            GetDlgItemTextA(h, 0x41d, buf, 0x3f);
            g_1022cfa0.m_10 = (float)ED_atof(buf);
            if (g_1022cfa0.m_10 < 0.0f)
                g_1022cfa0.m_10 = 0.0f;
            else if (g_1022cfa0.m_10 > g_104f59b0.End())
                g_1022cfa0.m_10 = g_104f59b0.End();
            g_1022cfa0.m_14 = SendMessageA(GetDlgItem(h, 0x46d), CB_GETCURSEL, 0, 0);
            g_1022cfa0.m_18 = GetDlgItemInt(h, 0x41e, &ok, 0);
            g_1022cfa0.m_1c = GetDlgItemInt(h, 0x41f, &ok, 0);
            g_1022cfa0.m_20 = GetDlgItemInt(h, 0x420, &ok, 0);
            g_1022cfa0.m_24 = GetDlgItemInt(h, 0x421, &ok, 0);
            EndDialog(h, 1);
            break;
        }
        break;
    case WM_INITDIALOG: {
        SetDlgItemTextA(h, 0x41c, g_1022cfa0.m_0);
        sprintf(buf, "%2.4f", g_1022cfa0.m_10);
        SetDlgItemTextA(h, 0x41d, buf);
        SetDlgItemInt(h, 0x41e, g_1022cfa0.m_18, 0);
        SetDlgItemInt(h, 0x41f, g_1022cfa0.m_1c, 0);
        SetDlgItemInt(h, 0x420, g_1022cfa0.m_20, 0);
        SetDlgItemInt(h, 0x421, g_1022cfa0.m_24, 0);
        HWND c = GetDlgItem(h, 0x46d);
        for (ok = 0; ok < 0x18; ok++)
            SendMessageA(c, CB_ADDSTRING, 0, (LPARAM)g_101fc014[ok]);
        SendMessageA(c, CB_SETCURSEL, g_1022cfa0.m_14, 0);
        SetFocus(GetDlgItem(h, 0x41c));
        return 0;
    }
    }
    return 0;
}

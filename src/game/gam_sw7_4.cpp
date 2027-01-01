// Swarm 7, part 4: GUI controls (button, window drag, scroll range, list selection), entity copy.
#include <windows.h>
#include <string.h>

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

class c_GUI_edit7 {
public:
    int IsTextKey(unsigned int vk);
};

// FUNCTION: GAME 0x10011710
int c_GUI_edit7::IsTextKey(unsigned int vk)
{
    char state;
    if ((GetKeyState(0xa2) & 0x8000) || (GetKeyState(0xa3) & 0x8000) || (GetKeyState(0xa4) & 0x8000) || (GetKeyState(0xa5) & 0x8000))
        return 0;
    switch (vk) {
    case 0x8:
    case 0x9:
    case 0xd:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
    case 0x1b:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2b:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x5b:
    case 0x5c:
    case 0x5d:
    case 0x6c:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7a:
    case 0x7b:
    case 0x90:
    case 0x91:
    case 0xa0:
    case 0xa1:
    case 0xa2:
    case 0xa3:
    case 0xa4:
    case 0xa5:
    case 0xf6:
    case 0xf7:
    case 0xf8:
    case 0xf9:
    case 0xfa:
    case 0xfb:
    case 0xfc:
    case 0xfd:
        return 0;
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
        state = (char)GetKeyState(0x90);
        if (state & 1)
            return 1;
        return 0;
    }
    return 1;
}

struct s_GUI_pos { int x, y; };
int GAM_GetTimeMs();                                // 0x10023a30
class c_GUI_theme7 {
public:
    int GetMetric(int id, int *out);                // 0x10003320
};
class c_GUI_node7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void Move(int x, int y);                // +0x10
    virtual void Resize(int w, int h);              // +0x14
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual int HitTest(int x, int y);              // +0x28
    void Press();                                   // 0x10002650
    void Unpress();                                 // 0x10002680
    void Redraw();                                  // 0x10003170
    void SetFocus();                                // 0x100028c0
    void SetImg(int i);                             // 0x10002620
    int Send(int msg, int a, int b);                // 0x100027c0
    c_GUI_node7 *GetOwner();                        // 0x100026f0
    void ToScreen(s_GUI_pos *p);                    // 0x100026d0
    void GetPos(int *x, int *y);                    // 0x10003030
    void GetSize(int *w, int *h);                   // 0x10003010
    void BringTop();                                // 0x100018a0
    int _4[2];
    int m_c;
    int m_10;
    int m_14;
    int m_18;
    int _1c;
    c_GUI_theme7 *m_20;
    c_GUI_node7 *m_24;
    int _28[4];
    int m_38;
    int _3c;
    int m_40;
    int _44[43];
};
class c_GUI_button7 : public c_GUI_node7 {
public:
    int _f0[19];
    int m_13c;
    int m_140;
    int m_144;
    void OnMouse(unsigned int msg, s_GUI_pos *p, int a, int b);
};

// FUNCTION: GAME 0x10009d20
void c_GUI_button7::OnMouse(unsigned int msg, s_GUI_pos *p, int a, int b)
{
    switch (msg) {
    case 1:
    case 2: {
        int t;
        Press();
        m_13c |= 3;
        Redraw();
        m_20->GetMetric(0x24, &t);
        m_140 = GAM_GetTimeMs() + t;
        if (m_144 & 4) {
            SetFocus();
            SetImg(m_40);
            Send(0x101, 0, 0);
        }
        break;
    }
    case 3:
        if (m_13c & 2) {
            Unpress();
            if ((m_13c & 1) && !(m_144 & 4)) {
                SetFocus();
                SetImg(m_40);
                Send(0x101, 0, 0);
            }
            m_13c &= ~3;
            Redraw();
        }
        break;
    case 0:
        if (m_13c & 2) {
            if (HitTest(p->x, p->y))
                m_13c |= 1;
            else
                m_13c &= ~1;
            Redraw();
        }
        break;
    case 9:
        if (m_13c & 2)
            m_13c |= 1;
        SetImg(m_38);
        Redraw();
        break;
    case 10:
        if (m_13c & 2)
            m_13c &= ~1;
        Redraw();
        break;
    }
}

class c_GUI_caption7 : public c_GUI_node7 {
public:
    s_GUI_pos m_f0;
    int m_f8;
    int m_fc;
    int m_100;
    int m_104;
    int m_108;
    int _10c;
    int m_110;
    int m_114;
    void OnMouse(unsigned int msg, s_GUI_pos *p, int a, int b);
};

// FUNCTION: GAME 0x10012450
void c_GUI_caption7::OnMouse(unsigned int msg, s_GUI_pos *p, int a, int b)
{
    c_GUI_node7 *w;
    s_GUI_pos q;
    switch (msg) {
    case 1:
        w = GetOwner();
        if (w) {
            Press();
            m_100 = 1;
            m_f0 = *p;
            ToScreen(&m_f0);
            w->GetPos(&m_f8, &m_fc);
            w->BringTop();
        }
        break;
    case 3:
        m_100 = 0;
        Unpress();
        break;
    case 2:
        if (m_114 && !m_10 && !m_c) {
            if (m_110)
                m_24->Resize(m_104, m_108);
            else {
                m_24->GetSize(&m_104, &m_108);
                m_24->Resize(m_14, m_18);
            }
            m_110 = !m_110;
        }
        break;
    case 0:
        if (m_100) {
            w = GetOwner();
            if (w) {
                q = *p;
                ToScreen(&q);
                q.x -= m_f0.x;
                q.y -= m_f0.y;
                w->Move(q.x + m_f8, q.y + m_fc);
                w->BringTop();
            }
        }
        break;
    }
}

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GUI_Sprintf(char *out, const char *f, ...);     // 0x10023370
struct s_GUI_range { int m_0, m_4, m_8, m_c, m_10, m_14, m_18; };
struct s_GUI_rangeCfg { int m_0, m_4, m_8, m_c, m_10, m_14; };
class c_GUI_slider7 {
public:
    int SetCfg(const s_GUI_rangeCfg *p);            // 0x10015090
};
class c_GUI_text7 {
public:
    void SetText(const char *s);                    // 0x10002ba0
};
class c_GUI_spin7 {
public:
    int _00[60];
    c_GUI_text7 *m_f0;
    c_GUI_slider7 *m_f4;
    s_GUI_range m_f8;
    int SetRange(s_GUI_range *p);
    void Layout(RECT *a, RECT *b);                  // 0x10013660
    void Place(RECT *a, RECT *b);                   // 0x10013750
};

// FUNCTION: GAME 0x10013430
int c_GUI_spin7::SetRange(s_GUI_range *p)
{
    if (!p)
        return 5;
    if (p->m_8 > p->m_c)
        return 5;
    s_GUI_range old = m_f8;
    m_f8 = *p;
    if (m_f8.m_10 < m_f8.m_8)
        m_f8.m_10 = m_f8.m_8;
    if (m_f8.m_10 > m_f8.m_c)
        m_f8.m_10 = m_f8.m_c;
    if (m_f8.m_4 != old.m_4) {
        RECT a, b;
        Layout(&a, &b);
        Place(&a, &b);
    }
    if (m_f4) {
        s_GUI_rangeCfg c;
        GAM_ZeroMem(&c, sizeof(c));
        c.m_0 = 1;
        c.m_10 = m_f8.m_14;
        c.m_8 = m_f8.m_c;
        c.m_4 = m_f8.m_8;
        c.m_14 = m_f8.m_18;
        c.m_c = m_f8.m_10;
        m_f4->SetCfg(&c);
    }
    if (m_f8.m_10 != old.m_10 && m_f0) {
        char buf[0x18];
        GUI_Sprintf(buf, "%d", m_f8.m_10);
        m_f0->SetText(buf);
    }
    return 0;
}

int TAB_GetAt(void *t, int i, int *id, void *item); // 0x10023b80
int TAB_Get(void *t, int id, void *item);           // 0x10023b60
void TAB_Release(void *t, int id);                  // 0x10023ba0
int TAB_GetAll(void *t, int **ids, unsigned int *n); // 0x10023c40
void TAB_FreeIds(int *ids);                         // 0x10023c60

struct s_GUI_li7 { int _0[2]; unsigned int m_8; };
class c_GUI_list7 : public c_GUI_node7 {
public:
    int m_f0;
    int _f4[2];
    int m_fc;
    void *m_100;
    int Select(int idx, int on, int notify);
};

// FUNCTION: GAME 0x10015f00
int c_GUI_list7::Select(int idx, int on, int notify)
{
    int *ids;
    s_GUI_li7 *it;
    int id;
    unsigned int n;
    s_GUI_li7 *o;
    if (!TAB_GetAt(m_100, idx, &id, &it)) {
        if ((it->m_8 & 1) && !((it->m_8 & 2) && on) && !(!(it->m_8 & 2) && !on)) {
            if ((m_f0 & 4) && on) {
                if (!TAB_GetAll(m_100, &ids, &n) && n) {
                    for (unsigned int i = 0; i < n; i++) {
                        if (ids[i] != id) {
                            if (!TAB_Get(m_100, ids[i], &o)) {
                                if ((o->m_8 & 3) == 3) {
                                    o->m_8 &= ~2;
                                    if (notify)
                                        Send(0x302, i, 0);
                                }
                                TAB_Release(m_100, ids[i]);
                            }
                        }
                    }
                    TAB_FreeIds(ids);
                }
            }
            if (on) {
                m_fc = idx;
                it->m_8 |= 2;
                if (notify)
                    Send(0x301, idx, 0);
            } else {
                if (m_fc == idx)
                    m_fc = -1;
                it->m_8 &= ~2;
                if (notify)
                    Send(0x302, idx, 0);
            }
            Redraw();
            TAB_Release(m_100, id);
            return 1;
        }
        TAB_Release(m_100, id);
    }
    return 0;
}

struct s_GUI_cell7 { c_GUI_node7 *m_0; int m_4; };
struct s_GUI_row7 { int m_0; unsigned int m_4; unsigned int m_8; int _c[2]; s_GUI_cell7 *m_14; };
class c_GUI_table7 {
public:
    int _00[60];
    void *m_f0;
    unsigned int m_f4;
    unsigned int m_f8;
    int _fc[4];
    unsigned int *m_10c;
    unsigned int *m_110;
    int CalcSizes();
};

// FUNCTION: GAME 0x1000bc10
int c_GUI_table7::CalcSizes()
{
    int id;
    s_GUI_row7 *it;
    unsigned int a, b;
    unsigned int i, row, h;
    unsigned int *w;
    int changed = 0;
    w = (unsigned int *)HeapAlloc(g_1077774c, 0, m_f8 * 4);
    for (i = 0; i < m_f8; i++)
        w[i] = m_10c[i];
    for (row = 0; row < m_f4; row++) {
        if (!TAB_GetAt(m_f0, row, &id, &it)) {
            h = 0;
            for (i = 0; i < m_f8; i++) {
                if (it->m_14[i].m_0)
                    it->m_14[i].m_0->GetSize((int *)&a, (int *)&b);
                else {
                    a = 0;
                    b = 0;
                }
                if (!m_10c[i]) {
                    if (w[i] < a)
                        w[i] = a;
                }
                if (h < b)
                    h = b;
            }
            if (!it->m_4) {
                if (it->m_8 != h) {
                    it->m_8 = h;
                    changed = 1;
                }
            } else if (it->m_8 != it->m_4) {
                it->m_8 = it->m_4;
                changed = 1;
            }
            TAB_Release(m_f0, id);
        }
    }
    for (i = 0; i < m_f8; i++) {
        if (m_110[i] != w[i]) {
            changed = 1;
            break;
        }
    }
    if (changed) {
        GFREE(m_110);
        m_110 = w;
    } else if (w)
        HeapFree(g_1077774c, 0, w);
    return changed;
}

struct s_NOD;
struct s_NODx { int _0[31]; int m_7c; };
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
class c_POS;
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *p, c_POS *q, unsigned long f);
struct s_ED_named { char *m_0; s_NOD *m_4; };
class c_ED_sel7 {
public:
    int NewSlot(int a);                             // 0x1004a860
    void Select(int idx, int a);                    // 0x10044710
    s_NOD *Find(char *name)
    {
        for (unsigned int i = 0; i < m_c; i++)
            if (COM_TXT_strings_same(name, m_4[i].m_0))
                return m_4[i].m_4;
        return 0;
    }
    int m_0;
    s_ED_named *m_4;
    int _8;
    unsigned int m_c;
};
extern c_ED_sel7 g_1022fc70;
extern s_NOD *g_1022fc90;
void ED_CopyNodProps(s_NOD *dst, s_NOD *src);       // 0x1003a610
class c_ED_slotC {
public:
    char *m_0;
    void *m_4;
    s_NOD *m_8;
    void Init();                                    // 0x100428d0
    int Clone(int a);
};
extern c_ED_slotC **g_1022fc94;

// FUNCTION: GAME 0x1003aae0
int c_ED_slotC::Clone(int a)
{
    a = g_1022fc70.NewSlot(a);
    c_ED_slotC *s = g_1022fc94[a];
    if (m_0) {
        s->m_0 = (char *)HeapAlloc(g_1077774c, 0, strlen(m_0) + 1);
        strcpy(s->m_0, m_0);
    }
    if (m_8) {
        if (!((s_NODx *)m_8)->m_7c) {
            char tmp[0x100];
            strcpy(tmp, m_0);
            COM_TXT_ConvertToSmallCaseString(tmp);
            s_NOD *n = g_1022fc70.Find(tmp);
            if (n) {
                s->m_8 = BES_NOD_Duplicate(n, 0, 0, 1);
                ED_CopyNodProps(s->m_8, m_8);
            } else
                s->m_8 = BES_NOD_Duplicate(m_8, 0, 0, 1);
        } else
            s->m_8 = BES_NOD_Duplicate(m_8, 0, 0, 1);
        BES_NOD_SetParent(s->m_8, g_1022fc90);
    }
    s->m_4 = HeapAlloc(g_1077774c, 0, 0x18);
    s->Init();
    g_1022fc70.Select(a, 0);
    return a;
}

class c_POS;
__declspec(dllimport) void BES_DoRenderDummy(c_POS *p, unsigned long s, unsigned long col, float w, int f);
__declspec(dllimport) void BES_DoRenderLvlCamera(c_POS *p, unsigned long col, float w);
__declspec(dllimport) void BES_DoRenderNorthstar(c_POS *p, unsigned long col, float w);
struct s_ED_dummy7 { int _0; c_POS *m_4; int _8[29]; int m_7c; int *m_80; };
extern int g_1022cb30, g_1022cb54, g_1022cb60, g_1022cb64, g_1022cb6c, g_1022cb70;
extern int g_10230270;
extern int *g_10230274;
extern unsigned long *g_10230278;
extern int g_1022eae8;
extern int *g_1022eaec;
extern unsigned long *g_1022eaf0;
void ED_LoadRespawnColors();                        // 0x10068b80
void ED_LoadSpecColors();                           // 0x10069170

// FUNCTION: GAME 0x1007a070
void ED_DrawDummy(s_ED_dummy7 *e)
{
    switch (e->m_7c) {
    case 0x101:
        if (g_1022cb30)
            BES_DoRenderDummy(e->m_4, 9, 0xaaff00, 0.25f, 1);
        break;
    case 0x102:
        if (g_1022cb54)
            BES_DoRenderDummy(e->m_4, 9, 0x88aa88, 0.4f, 0);
        break;
    case 0x103:
        if (g_1022cb60 && e->m_80)
            BES_DoRenderDummy(e->m_4, 9, 0xccaaff, 0.4f, 0);
        break;
    case 0x104:
        if (g_1022cb64) {
            if (!g_10230270)
                ED_LoadRespawnColors();
            int id = (int)e->m_80;
            unsigned long c = 0x44000000;
            for (int i = 0; i < g_10230270; i++) {
                if (id == g_10230274[i]) {
                    c = g_10230278[i];
                    break;
                }
            }
            BES_DoRenderDummy(e->m_4, 9, c, 0.4f, 1);
        }
        break;
    case 0x105:
        if (g_1022cb6c) {
            if (!g_1022eae8)
                ED_LoadSpecColors();
            int id = *e->m_80;
            unsigned long c = 0x44000000;
            for (int i = 0; i < g_1022eae8; i++) {
                if (id == g_1022eaec[i]) {
                    c = g_1022eaf0[i];
                    break;
                }
            }
            BES_DoRenderLvlCamera(e->m_4, c, 0.8f);
        }
        break;
    case 0x106:
        if (g_1022cb70)
            BES_DoRenderNorthstar(e->m_4, 0x44ff0000, 1.0f);
        break;
    }
}

struct s_ED_libItem { char m_0[0x28]; };
struct s_ED_libEnt {
    char m_0[0x100];
    char m_100[0x40];
    void *m_140;
    int _144[2];
    unsigned int m_14c;
    s_ED_libItem *m_150;
    int m_154;
};
extern s_ED_libEnt g_104f5adc[0x400];
extern unsigned int g_104f5ad8;
extern unsigned int g_104f5ad4;
extern HWND g_104f59b0;
class c_ske_stream;
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);
unsigned int LIB_FindSel(unsigned int i);           // 0x10084d40
void LIB_UpdateInfo();                              // 0x10084c30

struct s_ED_lib {
    unsigned int m_sel;             // selected entry
    unsigned int m_num;             // number of entries
    s_ED_libEnt m_ent[0x400];
};

// FUNCTION: GAME 0x10085160
void LIB_Remove(unsigned int idx)
{
    s_ED_lib &lib = *(s_ED_lib *)&g_104f5ad4;
    s_ED_libEnt *p = &lib.m_ent[idx];
    GFREE(p->m_150);
    if (p->m_140)
        ISKE_Release_c_AnimData((c_ske_stream *)p->m_140);
    p->m_100[0] = 0;
    p->m_0[0] = 0;
    lib.m_num--;
    unsigned int j;
    for (j = idx; j < lib.m_num; j++)
        lib.m_ent[j] = lib.m_ent[j + 1];
    memset(&lib.m_ent[j], 0, sizeof(s_ED_libEnt));
    if (idx == lib.m_num)
        idx = lib.m_num - 1;
    idx = LIB_FindSel(idx);
    if (idx == 0xeeeeeeee && lib.m_num > 0)
        idx = 0;
    lib.m_sel = idx;
    HWND lb = GetDlgItem(g_104f59b0, 0x464);
    SendMessageA(lb, LB_RESETCONTENT, 0, 0);
    for (unsigned int m = 0; m < lib.m_num; m++)
        SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)lib.m_ent[m].m_100);
    SendMessageA(lb, LB_SETCURSEL, idx, 0);
    LIB_UpdateInfo();
    HWND lb2 = GetDlgItem(g_104f59b0, 0x466);
    SendMessageA(lb2, LB_RESETCONTENT, 0, 0);
    if (lib.m_sel < 0x400) {
        s_ED_libEnt *q = &lib.m_ent[lib.m_sel];
        for (unsigned int k = 0; k < q->m_14c; k++)
            SendMessageA(lb2, LB_ADDSTRING, 0, (LPARAM)&q->m_150[k]);
        SendMessageA(lb2, LB_SETCURSEL, q->m_154, 0);
    }
}

// GUI list / button / rich page, outline text file, SCN sector loading, lightmap computing.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }
#define GFREE0(p) if (p) HeapFree(g_1077774c, 0, p);

__declspec(dllimport) void COM_message(char *fmt, ...);

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
int GAM_DecodeSigned7(unsigned long v);             // 0x100012b0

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
class c_GUI_styleT {
public:
    int GetMetric(int id, void *out);               // 0x10003320
};
class c_GUI_rowT {
public:
    ~c_GUI_rowT();                                  // 0x1000e110
    unsigned int m_0;
    int _4[3];
    int m_10;
};

class c_GUI_listT {
public:
    int Forward(int code, void *a, int b, int c);   // 0x10002520
    void Invalidate();                              // 0x10002650
    void Revalidate();                              // 0x10002680
    int Send(int msg, int a, int b);                // 0x100027c0
    void Focus();                                   // 0x100028c0
    void Redraw();                                  // 0x10003170
    int SetCur(unsigned int i, int on);             // 0x1000dca0
    int Select(unsigned int i, int on);             // 0x1000dde0
    int SetRangeFlag(int a, int b, int on);         // 0x1000de80
    int HitTest(int p);                             // 0x1000ee90
    void OnMouse(int msg, int pt, int keys, int d);
    int Delete(unsigned int i);

    int GetSel(unsigned int i)
    {
        if (i >= m_128)
            return -1;
        return m_120[i]->m_0 & 1;
    }
    unsigned int VisRows()
    {
        if (m_f0 & 0x80000) {
            int h;
            m_20->GetMetric(0x16, &h);
            return (unsigned int)(m_18 - m_110) / (h - 1);
        } else {
            int h;
            m_20->GetMetric(0x16, &h);
            return (unsigned int)m_18 / (h - 1);
        }
    }
    void NoScroll()
    {
        s_GUI_scrollInfo si;
        m_12c->GetInfo(&si);
        si.m_page = (float)VisRows();
        si.m_min = 0;
        si.m_max = 0;
        si.m_pos = 0;
        si.m_flags = 2;
        si.m_step = 1.0f;
        m_12c->SetInfo(&si);
    }

    int _00[5];
    int m_14;
    int m_18;
    int m_1c;
    c_GUI_styleT *m_20;
    int _24;
    unsigned int m_28;
    int _2c[49];
    unsigned int m_f0;
    unsigned int m_f4;
    unsigned int m_f8;
    int m_fc;
    int m_100;
    int _104[3];
    int m_110;
    int _114[3];
    c_GUI_rowT **m_120;
    int _124;
    unsigned int m_128;
    c_GUI_scroll *m_12c;
};

// STUB: GAME 0x1000f580 scratch register rotation, one store/cmp swapped
void c_GUI_listT::OnMouse(int msg, int pt, int keys, int d)
{
    unsigned int flags;
    int i;
    Forward(0x14, &flags, 0, 0);
    switch (msg) {
    case 1:
        Focus();
        Invalidate();
        i = HitTest(pt);
        if (i == 0xeeeeeeee)
            break;
        if (Send(0x502, m_f4, 1))
            break;
        m_fc = 1;
        if (flags & 0x80000) {
            Select(-1, 0);
            SetRangeFlag(m_f8, i, 1);
        } else if (flags & 0x40000) {
            unsigned int st = m_f0;
            if ((short)st == 2 || (short)st == 1)
                Select(-1, 0);
            m_f8 = i;
            m_fc = !GetSel(i);
            if (SetCur(i, m_fc) == -1)
                break;
            Send(0x501, m_f4, 1);
            break;
        } else {
            Select(-1, 0);
            m_f8 = i;
        }
        if (SetCur(i, 1) == -1)
            break;
        Send(0x501, m_f4, 1);
        break;
    case 3:
        if (m_28 & 2)
            Revalidate();
        break;
    case 0:
        if ((keys & 1) && (m_28 & 2)) {
            i = HitTest(pt);
            if (i == 0xeeeeeeee || i == m_f4)
                break;
            if (Send(0x502, m_f4, 1))
                break;
            if (!(flags & 0x40000))
                Select(-1, 0);
            if (!(m_f0 & 0x100000))
                SetRangeFlag(m_f8, i, m_fc);
            else
                m_f8 = i;
            if (SetCur(i, 1) == -1)
                break;
            Send(0x501, i, 1);
        } else if (m_f0 & 0x20000) {
            if (Send(0x502, m_f4, 1))
                break;
            i = HitTest(pt);
            if (i == 0xeeeeeeee || i == m_f4)
                break;
            Select(-1, 0);
            SetCur(i, 1);
        }
        break;
    case 2:
        i = HitTest(pt);
        if (i != -1 && i == m_f4)
            Send(0x503, i, 0);
        break;
    case 11:
        Send(0xb, pt, keys);
        break;
    case 8:
        i = m_f4 - GAM_DecodeSigned7(keys);
        if (i < 0)
            i = 0;
        else if (i >= m_128)
            i = m_128 - 1;
        Select(-1, 0);
        SetCur(i, 1);
        Send(0x501, i, 1);
        break;
    }
}

// STUB: GAME 0x1000e9b0 style constant not cached in ebp
int c_GUI_listT::Delete(unsigned int i)
{
    if (i >= m_128)
        return -1;
    if (m_f4 == i)
        SetCur(i, 0);
    delete m_120[i];
    if (i < m_128) {
        GAM_CopyMem(&m_120[i], &m_120[i + 1], (m_128 - i) * 4);
        m_128--;
        GAM_ZeroMem(&m_120[m_128], 4);
    }
    Redraw();
    int n = m_128;
    int h;
    if (m_128 > 0 && (h = m_120[0]->m_10) != -1) {
        if (VisRows() < (unsigned int)n) {
            s_GUI_scrollInfo si;
            m_12c->GetInfo(&si);
            si.m_page = (float)VisRows();
            si.m_max = (float)n;
            if (si.m_pos != 0.0f)
                si.m_pos -= 1.0f;
            m_12c->SetInfo(&si);
            if (m_128 - m_100 < (unsigned int)m_18 / h)
                m_100 = m_128 - m_18 / h;
        } else
            NoScroll();
    } else
        NoScroll();
    return m_128;
}

class c_GUI_bmpT {
public:
    void Blit(c_GUI_bmpT *dst, int x, int y, int sx, int sy, int w, int h); // 0x10005770
    void BlitMasked(c_GUI_bmpT *dst, int x, int y, int sx, int sy, int w, int h); // 0x100057c0
    void Clear(RECT *r);                            // 0x10005a60
    void SetColor(int c);                           // 0x100060f0
    void Line(int x0, int y0, int x1, int y1);      // 0x10006400
    void GetRange(int *a, int *b);                  // 0x10006500
    void SetPixel(int x, int y, unsigned int v);    // 0x10006820
    int TextOut(c_GUI_bmpT *dst, int col, int x, int y, void *s); // 0x10007470
    int CalcRect(void *s, RECT *r, int f);          // 0x10007680
};
class c_GUI_btnT {
public:
    void Flush(RECT *r);                            // 0x10001a20
    void Draw();
    void Frame()
    {
        m_1c->SetColor(m_58);
        m_1c->Line(0, 0, m_c.right - 1, 0);
        m_1c->Line(m_c.right - 1, 1, m_c.right - 1, m_c.bottom - 2);
        m_1c->Line(m_c.right - 1, m_c.bottom - 1, 0, m_c.bottom - 1);
        m_1c->Line(0, m_c.bottom - 2, 0, 1);
    }
    int _00[3];
    RECT m_c;
    c_GUI_bmpT *m_1c;
    int _20[2];
    unsigned int m_28;
    unsigned int m_2c;
    int _30[7];
    int m_4c;
    int _50[2];
    int m_58;
    int m_5c;
    int _60;
    int m_64;
    int m_68;
    int _6c;
    int m_70;
    int _74[3];
    int m_80;
    int _84;
    int m_88;
    int m_8c;
    int _90;
    c_GUI_bmpT *m_94;
    int _98[8];
    void *m_b8;
    int _bc[13];
    c_GUI_bmpT *m_f0;
    int _f4[3];
    c_GUI_bmpT *m_100;
    int _104;
    c_GUI_bmpT *m_108;
    c_GUI_bmpT *m_10c;
    int _110;
    c_GUI_bmpT *m_114;
    int _118[3];
    c_GUI_bmpT *m_124;
    int _128;
    c_GUI_bmpT *m_12c;
    c_GUI_bmpT *m_130;
    int _134[2];
    unsigned int m_13c;
    int _140;
    unsigned int m_144;
};

// FUNCTION: GAME 0x1000a160
void c_GUI_btnT::Draw()
{
    int col, bg, x;
    c_GUI_bmpT *bmp, *ico;
    c_GUI_bmpT *font = m_94;
    if (m_28 & 0x40) {
        col = m_88;
        bg = m_64;
        bmp = m_108;
        ico = m_12c;
    } else if (m_13c & 1) {
        if (m_28 & 0x400) {
            col = m_8c;
            bg = m_68;
            bmp = m_10c;
            ico = m_130;
        } else {
            col = m_80;
            bmp = m_f0;
            ico = m_114;
            bg = m_4c;
        }
    } else if (m_28 & 0x400) {
        col = m_80;
        bg = m_5c;
        bmp = m_100;
        ico = m_124;
    } else {
        col = m_70;
        bg = m_4c;
        bmp = m_f0;
        ico = m_114;
    }
    if (bmp) {
        int bw, bh;
        bmp->GetRange(&bw, &bh);
        bmp->Blit(m_1c, (m_c.right - bw) / 2, (m_c.bottom - bh) / 2, 0, 0, bw, bh);
        if (m_2c & 0x80000000)
            Frame();
        } else {
        if (m_2c & 0x80000000) {
        RECT r = m_c;
        r.left++;
        r.top++;
        r.right--;
        r.bottom--;
        m_1c->SetColor(bg);
        m_1c->Clear(&r);
        Frame();
        } else {
        m_1c->SetColor(bg);
        m_1c->Clear(&m_c);
        }
        if (m_144 & 2) {
            m_1c->SetPixel(0, 0, 0);
            m_1c->SetPixel(0, m_c.bottom - 1, 0);
            m_1c->SetPixel(m_c.right - 1, 0, 0);
            m_1c->SetPixel(m_c.right - 1, m_c.bottom - 1, 0);
        }
    }
    int w = 0, h = 0;
    if (ico)
        ico->GetRange(&w, &h);
    if (m_b8 && font) {
        RECT r = m_c;
        r.right += w;
        font->CalcRect(m_b8, &r, 0x30);
        x = r.left;
        font->TextOut(m_1c, col, x, r.top, m_b8);
    } else
        x = (m_c.right + w) / 2;
    if (ico)
        ico->BlitMasked(m_1c, x - w, (m_c.bottom - h) / 2, 0, 0, w, h);
    Flush(&m_c);
}

struct s_GAM_lnode {
    char *m_data;
    int m_04;
    s_GAM_lnode *m_next;
    s_GAM_lnode *m_child;
};
FILE *GAM_FOpen(const char *name, const char *mode); // 0x101d5e87
int GAM_FGetC(FILE *f);                             // 0x101d6cf4
int GAM_FClose(FILE *f);                            // 0x101d5cc2
int ED_StrICmp(const char *a, const char *b);       // 0x101d6700
s_GAM_lnode *GAM_FreeLNodes(s_GAM_lnode *n);        // 0x10052e10
extern char g_105517a0[];
extern s_GAM_lnode *g_106aa134[100];

inline s_GAM_lnode *GAM_FreeLNodesI(s_GAM_lnode *n)
{
    while (n) {
        s_GAM_lnode *cur = n;
        n = n->m_next;
        if (cur->m_child)
            GAM_FreeLNodes(cur->m_child);
        if (cur->m_data) {
            HeapFree(g_1077774c, 0, cur->m_data);
            cur->m_data = NULL;
        }
        if (cur)
            HeapFree(g_1077774c, 0, cur);
    }
    return n;
}
inline s_GAM_lnode *GAM_NewLNode(char *s, int open)
{
    s_GAM_lnode *n = (s_GAM_lnode *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_lnode));
    n->m_data = (char *)HeapAlloc(g_1077774c, 0, strlen(s) + 1);
    strcpy(n->m_data, s);
    n->m_04 = open;
    n->m_next = 0;
    n->m_child = 0;
    return n;
}

inline int GAM_ReadLine(FILE *f, char *buf)
{
    int i = 0;
    int c;
    while (1) {
        c = GAM_FGetC(f);
        if (c == -1 || c == '\n')
            break;
        buf[i++] = c;
    }
    buf[i] = 0;
    if (!i && c == -1)
        return 0;
    return 1;
}
inline int GAM_SkipSpace(char *s)
{
    int i = 0;
    while (s[i] == ' ' || s[i] == '\t')
        i++;
    return i;
}

// FUNCTION: GAME 0x10052e70
s_GAM_lnode *GAM_LoadLNodes(char *name)
{
    s_GAM_lnode *root, *cur, *n;
    int i, c, lv;
    FILE *f = GAM_FOpen(name, "rt");
    if (f) {
    root = 0;
    lv = 0;
    g_106aa134[lv] = 0;
    cur = 0;
    while (GAM_ReadLine(f, g_105517a0)) {
        i = GAM_SkipSpace(g_105517a0);
        if (!ED_StrICmp(&g_105517a0[i], "<begin>")) {
            lv++;
            if (lv == 100) {
                GAM_FClose(f);
                root = GAM_FreeLNodesI(root);
                return 0;
            }
            g_106aa134[lv] = cur;
            cur = 0;
        } else if (!ED_StrICmp(&g_105517a0[i], "<end>")) {
            cur = g_106aa134[lv];
            lv--;
            if (lv < 0) {
                GAM_FClose(f);
                root = GAM_FreeLNodesI(root);
                return 0;
            }
        } else {
            if (g_105517a0[i] != '+' && g_105517a0[i] != '-') {
                GAM_FClose(f);
                root = GAM_FreeLNodesI(root);
                return 0;
            }
            n = GAM_NewLNode(&g_105517a0[i + 1], g_105517a0[i] == '+');
            if (!n) {
                root = GAM_FreeLNodesI(root);
                return 0;
            }
            if (!cur) {
                if (!g_106aa134[lv])
                    root = n;
                else
                    g_106aa134[lv]->m_child = n;
            } else
                cur->m_next = n;
            cur = n;
        }
    }
    GAM_FClose(f);
    return root;
    }
    return 0;
}

struct s_GUI_cur { unsigned int m_0; int m_4; unsigned int m_8; };
struct s_GUI_rcEl { int x, y, w, h; };
struct s_GUI_rcS { int l, t, r, b; };
struct s_GUI_flowS { s_GUI_rcS m_rc; int m_x; int m_y; };
struct s_GUI_ctlT { int _0[6]; c_GUI_listT *m_18; };
struct s_GUI_elem { unsigned int m_type; void *m_p; };
class c_GUI_uniPage {
public:
    int DrawTextEl(void *e);                        // 0x1001c1a0
    int DrawWrapEl(void *t, int f, s_GUI_flowS *o); // 0x1001c2f0
    int PlaceCtl(void *e, s_GUI_flowS *s);          // 0x1001c510
    int Render();
    s_GUI_cur Last()
    {
        s_GUI_cur c;
        if (m_108)
            c = m_100[m_108 - 1];
        return c;
    }
    s_GUI_rcEl GetRect(unsigned int i)
    {
        s_GUI_rcEl r;
        if (i < m_140)
            r = *m_138[i];
        return r;
    }
    int _00[0x3e];
    int m_f8;
    int m_fc;
    s_GUI_cur *m_100;
    int _104;
    unsigned int m_108;
    int _10c[8];
    s_GUI_elem **m_12c;
    int _130;
    unsigned int m_134;
    s_GUI_rcEl **m_138;
    int _13c;
    unsigned int m_140;
};

// STUB: GAME 0x1001c690 loop register assignment and zero store order
int c_GUI_uniPage::Render()
{
    unsigned int i, j;
    s_GUI_cur c;
    s_GUI_rcEl r;
    s_GUI_flowS fl;
    m_fc = 0;
    m_f8 = 0;
    if (!m_134 || !m_108)
        return 0;
    for (i = 0; i < m_108 - 1; i++) {
        if (i && m_100[i].m_8 != m_100[i - 1].m_8)
            m_fc = 0;
        unsigned int last = i + 1 < m_108 ? m_100[i + 1].m_0 : m_100[i].m_0;
        for (j = m_100[i].m_0; j <= last; j++) {
            s_GUI_elem *e = m_12c[j];
            if (!e)
                continue;
            switch (e->m_type) {
            case 0:
                COM_message("c_GUI_UniPage: No totoook!");
                break;
            case 5: {
                if (m_108)
                    c = m_100[m_108 - 1];
                if (j == c.m_0 && !c.m_4)
                    break;
                int f = j == m_100[i].m_0 ? m_100[i].m_4 : 0;
                if (m_100[i].m_8 < m_140)
                    r = *m_138[m_100[i].m_8];
                fl.m_rc.l = r.x;
                fl.m_rc.t = r.y;
                fl.m_rc.r = r.w + r.x;
                fl.m_rc.b = r.h + r.y;
                fl.m_x = m_f8;
                fl.m_y = m_fc;
                DrawWrapEl(m_12c[j]->m_p, f, &fl);
                m_f8 = fl.m_x;
                m_fc = fl.m_y;
                break;
            }
            case 6: {
                if (m_108)
                    c = m_100[m_108 - 1];
                if (j == c.m_0 && !c.m_4)
                    break;
                if (m_100[i].m_8 < m_140)
                    r = *m_138[m_100[i].m_8];
                fl.m_rc.l = r.x;
                fl.m_rc.t = r.y;
                fl.m_rc.r = r.w + r.x;
                fl.m_rc.b = r.h + r.y;
                fl.m_x = m_f8;
                fl.m_y = m_fc;
                PlaceCtl(m_12c[j]->m_p, &fl);
                m_f8 = fl.m_x;
                m_fc = fl.m_y;
                break;
            }
            case 1:
                DrawTextEl(e->m_p);
                break;
            case 3:
            case 4:
                break;
            default:
                COM_message("c_GUI_UniPage: Unknown element!");
                break;
            }
        }
    }
    for (i = 0; i < m_134; i++) {
        s_GUI_elem *e = m_12c[i];
        if (!e)
            continue;
        switch (e->m_type) {
        case 2:
            if (((s_GUI_ctlT *)e->m_p)->m_18)
                ((s_GUI_ctlT *)e->m_p)->m_18->Redraw();
            break;
        case 1:
            DrawTextEl(e->m_p);
            break;
        case 0:
            COM_message("c_GUI_UniPage: No totoook!");
            break;
        }
    }
    return 1;
}

struct c_Vector3 { float x, y, z; };
struct s_COM_sarea { int m_0; char m_4; };
__declspec(dllimport) int BF_FileExist(char *n);
__declspec(dllimport) void *BF_FileOpen(char *n, unsigned long f);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *a);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long i);
int ED_SCS_Load(void *f, char *p, void *l);         // 0x10059880
void GAM_LoadSceneProps(char *buf, unsigned int *pos); // 0x10083eb0
void ED_SAREA_Load(char *buf, unsigned int *pos);   // 0x1008b780
unsigned __int64 GAM_Ticks();                       // 0x10059360
struct s_ED_ren { char *m_0; char *m_4; };
extern s_ED_ren g_1054bb24[];
extern unsigned int g_10551ba4;
extern c_Vector3 g_10778178;
extern float g_10777648, g_107781bc;
extern int g_1025324c;
extern int g_10226ec0;
extern unsigned int g_1054eee8;
extern unsigned __int64 g_1054eef0;

inline int ED_FindRen(char *s)
{
    for (unsigned int i = 0; i < g_10551ba4; i++)
        if (COM_TXT_strings_same(s, g_1054bb24[i].m_0))
            return i;
    return -1;
}

struct s_ED_scsRec {
    unsigned int m_0;
    s_ED_scsRec *m_4;
    s_ED_scsRec *m_8;
    int m_c;
    int m_10;
    int m_14;
    char m_18[4];
};
class c_ED_scsList {
public:
    int Load(char *name);
    void Clear()
    {
        if (m_18) {
            s_ED_scsRec *p = m_18;
            do {
                s_ED_scsRec *next = p->m_4;
                GFREE0(p);
                p = next;
            } while (p);
            m_18 = 0;
        }
    }
    void Add(s_ED_scsRec *n)
    {
        g_1025324c = n->m_10;
        Clear();
        n->m_10 = g_1025324c;
        if (m_10) {
            m_14->m_4 = n;
            n->m_8 = m_14;
            n->m_4 = 0;
            m_14 = n;
        } else {
            m_14 = n;
            m_10 = n;
            n->m_4 = 0;
            n->m_8 = 0;
        }
        m_0 |= 3;
    }
    unsigned int m_0;
    int _4[3];
    s_ED_scsRec *m_10;
    s_ED_scsRec *m_14;
    s_ED_scsRec *m_18;
};

// STUB: GAME 0x10060320 list-clear loop compares with a zero register
int c_ED_scsList::Load(char *name)
{
    unsigned int pos, i;
    if (!BF_FileExist(name))
        return 0;
    void *f = BF_FileOpen(name, 0);
    unsigned int size = (unsigned int)BF_FileSize(f);
    char *buf = (char *)HeapAlloc(g_1077774c, 0, size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    if (*(int *)buf != 2)
        COM_message("Old version of SCN format but trying to load...");
    g_10778178 = *(c_Vector3 *)(buf + 0x14);
    g_10777648 = *(float *)(buf + 0x24);
    g_107781bc = *(float *)(buf + 0x20);
    pos = 0x64;
    while (pos < size) {
        s_ED_scsRec *src = (s_ED_scsRec *)(buf + pos);
        pos += src->m_0;
        s_ED_scsRec *n = (s_ED_scsRec *)HeapAlloc(g_1077774c, 0, src->m_0);
        memcpy(n, src, src->m_0);
        if (n->m_c == 2) {
            COM_TXT_ConvertToSmallCaseString(n->m_18);
            int k = ED_FindRen(n->m_18);
            if (k != -1) {
                int len = strlen(g_1054bb24[k].m_4);
                s_ED_scsRec *m = (s_ED_scsRec *)HeapAlloc(g_1077774c, 0, len + 0x1c);
                m->m_c = 2;
                m->m_0 = len + 0x1c;
                m->m_14 = n->m_14;
                memcpy(m->m_18, g_1054bb24[k].m_4, len + 1);
                GFREE0(n);
                n = m;
            }
        }
        Add(n);
        if (!src->m_4) {
            if (pos < size) {
                pos += ED_SCS_Load(0, buf + pos, 0);
                if (pos < size) {
                    GAM_LoadSceneProps(buf, &pos);
                    if (pos < size) {
                        ED_SAREA_Load(buf, &pos);
                        continue;
                    }
                }
            }
            for (i = 1; i < 0x40; i++)
                COM_SAREA_Get(i)->m_4 = 0;
        }
    }
    GFREE0(buf);
    g_1054eee8 &= ~3;
    g_1054eef0 = GAM_Ticks();
    g_10226ec0 = 1;
    if (g_10551ba4) {
        g_1054eee8 |= 3;
        for (i = 0; i < g_10551ba4; i++) {
            GFREE(g_1054bb24[i].m_0);
            GFREE(g_1054bb24[i].m_4);
        }
        g_10551ba4 = 0;
    }
    return 1;
}

struct s_NOD;
struct s_I3D_LM_block;
struct s_lig_scene_lighting;
struct s_BES_LM_calc {
    char m_0[0x40];
    int m_40;
    int m_44;
    unsigned long m_48;
    s_I3D_LM_block **m_4c;
    s_lig_scene_lighting *m_50;
    int m_54;
    void *m_58;
    void *m_5c;
    unsigned long m_60;
    s_I3D_LM_block **m_64;
};
class c_GAM_drvT {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
    V16(A) V16(B) V16(C) V16(D) V16(E) V16(F) V16(G) V16(H) V16(I)
    V4(J) V4(K) V4(L) virtual void L0a(); virtual void L1a();
    virtual int V2e0(void *a, void *b, int n);      // +0x2e0
};
struct s_ED_slot { int m_0; void *m_4; s_NOD *m_8; };
struct s_ED_sel { unsigned int m_0; s_NOD *m_4; };
__declspec(dllimport) void LMG_ComputeLightData(s_BES_LM_calc *c, int f);
__declspec(dllimport) void BES_NOD_LM_Load(char *dir, s_NOD *n, unsigned long id, int a, unsigned long b);
__declspec(dllimport) void *COM_SHM_Load(char *n);
__declspec(dllimport) s_lig_scene_lighting *COM_REN_GetSceneLighting();
__declspec(dllimport) void COM_REN_SetHelpLight(int f);
__declspec(dllimport) void BES_NOD_LM_Add(s_NOD *n, s_I3D_LM_block ***b, unsigned long *num, int a, unsigned long c, int d, unsigned long id);
__declspec(dllimport) void BES_LM_calc_Release(s_BES_LM_calc *c);
__declspec(dllimport) void COM_CreateDirectory(char *n);
__declspec(dllimport) void INP_Clear(int f);
BOOL CALLBACK ED_ScenePropsDlg(HWND w, UINT m, WPARAM wp, LPARAM lp); // 0x10079cd0
char *GAM_GetLevelSubDir();                         // 0x10139390
extern c_GAM_drvT *g_1077748c;
extern char g_106aa2d0[];
extern s_ED_slot **g_1022fc94;
extern unsigned int g_1022fc98;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern s_NOD *g_1022fc90;
extern int g_10779298;
extern int g_106a5290, g_106a5294;

// FUNCTION: GAME 0x10067b10
void ED_ComputeLM(int, int all, int preview)
{
    s_BES_LM_calc c;
    unsigned int i;
    int help;
    if (!g_106aa2d0[0]) {
        COM_message("Please select Lightmap directory first");
        DialogBoxParamA(g_1077748c->GetInst(), "IDD_ED_SCENEPROPS", g_1077748c->GetWnd(), ED_ScenePropsDlg, 0);
        INP_Clear(1);
        if (!g_106aa2d0[0])
            return;
    }
    memset(&c, 0, sizeof(c));
    if (all) {
        for (i = 0; i < g_1022fc98; i++)
            if (g_1022fc94[i])
                BES_NOD_LM_Add(g_1022fc94[i]->m_8, &c.m_4c, &c.m_48, 1, 2, 1, i);
    } else {
        for (i = 0; i < g_1022fca0; i++) {
            if (g_1022fc9c[i].m_4)
                BES_NOD_LM_Add(g_1022fc9c[i].m_4, &c.m_4c, &c.m_48, 0, 2, 1, g_1022fc9c[i].m_0);
            else
                BES_NOD_LM_Add(g_1022fc94[g_1022fc9c[i].m_0]->m_8, &c.m_4c, &c.m_48, 1, 2, 1, g_1022fc9c[i].m_0);
        }
    }
    help = g_10779298;
    g_10779298 = 0;
    COM_REN_SetHelpLight(0);
    if (c.m_48 > 0) {
        BES_NOD_LM_Add(g_1022fc90, &c.m_64, &c.m_60, 1, 4, 0, 0);
        c.m_50 = COM_REN_GetSceneLighting();
        c.m_5c = HeapAlloc(g_1077774c, 0, 0x3fc);
        c.m_58 = HeapAlloc(g_1077774c, 0, 0xff);
        c.m_54 = g_1077748c->V2e0(c.m_5c, c.m_58, 0xff);
        c.m_40 = g_106a5290;
        c.m_44 = g_106a5294;
        sprintf(c.m_0, "%s\\ldt", GAM_GetLevelSubDir());
        COM_CreateDirectory(c.m_0);
        LMG_ComputeLightData(&c, preview);
        GFREE(c.m_5c);
        GFREE(c.m_58);
        BES_LM_calc_Release(&c);
        if (!preview) {
            if (all) {
                for (i = 0; i < g_1022fc98; i++)
                    if (g_1022fc94[i])
                        BES_NOD_LM_Load(c.m_0, g_1022fc94[i]->m_8, i, 1, 2);
            } else {
                for (i = 0; i < g_1022fca0; i++) {
                    if (g_1022fc9c[i].m_4)
                        BES_NOD_LM_Load(c.m_0, g_1022fc9c[i].m_4, g_1022fc9c[i].m_0, 0, 2);
                    else
                        BES_NOD_LM_Load(c.m_0, g_1022fc94[g_1022fc9c[i].m_0]->m_8, g_1022fc9c[i].m_0, 1, 2);
                }
            }
        } else
            COM_SHM_Load(c.m_0);
        g_106a5290 = c.m_40;
        g_106a5294 = c.m_44;
    } else
        COM_message("No valid object selected");
    g_10779298 = help;
    COM_REN_SetHelpLight(help);
}

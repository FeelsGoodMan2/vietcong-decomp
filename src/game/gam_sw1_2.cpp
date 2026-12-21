// GUI bitmaps, UniPage elements, small GUI windows.
#include <windows.h>
#include <string.h>

struct st_img_imageinfo {
    int m_00;
    int m_w;
    int m_h;
    int m_flags;
    int _10;
    int m_bpp;
    int _18[2];
    unsigned char *m_data;
};
__declspec(dllimport) int IMG_LoadImage(char *name, st_img_imageinfo *i);
__declspec(dllimport) void IMG_Free(void *p);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void *GAM_AllocDbg(unsigned int n, const char *where, int tag); // 0x10023130
void GAM_FreeDbg(void *p);                          // 0x10023140
int GUI_RectClip(int *a, int *b);                   // 0x10004a90
int GAM_WStrLen(const unsigned short *s);           // 0x10023990
int GAM_WStrCpy(unsigned short *d, const unsigned short *s); // 0x10023950
int GAM_WParseInt(int *out, unsigned short *ws);    // 0x100233f0
int GUI_Unescape(unsigned short *src, unsigned short *dst, unsigned int max); // 0x1001d1f0
extern HANDLE g_1077774c;
extern char g_1021e8fc[];

class c_GAM_ifaceP {
public:
    virtual void Vp0(); virtual void Vp1(); virtual void Vp2(); virtual void Vp3();
    virtual void Vp4(); virtual void Vp5(); virtual void Vp6(); virtual void Vp7();
    virtual void Vp8(); virtual void Vp9(); virtual void Vp10(); virtual void Vp11();
    virtual void Vp12(); virtual void Vp13(); virtual void Vp14(); virtual void Vp15();
    virtual void Vp16(); virtual void Vp17(); virtual void Vp18(); virtual void Vp19();
    virtual void Vp20(); virtual void Vp21(); virtual void Vp22(); virtual void Vp23();
    virtual void Vp24(); virtual void Vp25(); virtual void Vp26(); virtual void Vp27();
    virtual void Vp28(); virtual void Vp29(); virtual void Vp30(); virtual void Vp31();
    virtual void Vp32();
    virtual void GetScreen(float *x, float *y, float *w, float *h);   // +0x84
};
extern c_GAM_ifaceP *g_1077748c;

class c_GUI_bitmap {
public:
    void Fill(int x0, int y0, int x1, int y1, unsigned int c);
    void SetAlpha(int x0, int y0, int x1, int y1, unsigned char a);
    void MulAlpha(int x0, int y0, int x1, int y1, unsigned char a);
    int ClipLine(int *x0, int *y0, int *x1, int *y1); // 0x10006100
    void DrawLine(int x0, int y0, int x1, int y1);
    int Load(char *name);
    int _00[4];
    unsigned int *m_10;
    unsigned int m_14;
    int m_w;
    int m_h;
};

// FUNCTION: GAME 0x10005ce0
void c_GUI_bitmap::Fill(int x0, int y0, int x1, int y1, unsigned int c)
{
    int a[4];
    int b[4];
    a[0] = 0;
    a[1] = 0;
    a[2] = m_w;
    a[3] = m_h;
    b[0] = x0;
    b[1] = y0;
    b[2] = x1;
    b[3] = y1;
    if (GUI_RectClip(a, b)) {
        unsigned int *p = m_10 + a[1] * m_w + a[0];
        for (int y = 0; y < a[3] - a[1]; y++) {
            for (int x = 0; x < a[2] - a[0]; x++) {
                ((unsigned char *)&c)[3] = ((unsigned char *)&p[x])[3];
                p[x] = c;
            }
            p += m_w;
        }
    }
}

// FUNCTION: GAME 0x10005dc0
void c_GUI_bitmap::SetAlpha(int x0, int y0, int x1, int y1, unsigned char al)
{
    int a[4];
    int b[4];
    a[0] = 0;
    a[1] = 0;
    a[2] = m_w;
    a[3] = m_h;
    b[0] = x0;
    b[1] = y0;
    b[2] = x1;
    b[3] = y1;
    if (GUI_RectClip(a, b)) {
        unsigned int *p = m_10 + a[1] * m_w + a[0];
        for (int y = 0; y < a[3] - a[1]; y++) {
            for (int x = 0; x < a[2] - a[0]; x++)
                ((unsigned char *)&p[x])[3] = al;
            p += m_w;
        }
    }
}

// FUNCTION: GAME 0x10005ea0
void c_GUI_bitmap::MulAlpha(int x0, int y0, int x1, int y1, unsigned char al)
{
    int a[4];
    int b[4];
    a[0] = 0;
    a[1] = 0;
    a[2] = m_w;
    a[3] = m_h;
    b[0] = x0;
    b[1] = y0;
    b[2] = x1;
    b[3] = y1;
    if (GUI_RectClip(a, b)) {
        unsigned int k = al + 1;
        unsigned int *p = m_10 + a[1] * m_w + a[0];
        for (int y = 0; y < a[3] - a[1]; y++) {
            for (int x = 0; x < a[2] - a[0]; x++)
                ((unsigned char *)&p[x])[3] = (unsigned char)(((unsigned char *)&p[x])[3] * k >> 8);
            p += m_w;
        }
    }
}

// STUB: GAME 0x10006400 error term and step swap register and stack slot
void c_GUI_bitmap::DrawLine(int x0, int y0, int x1, int y1)
{
    int t;
    if (!ClipLine(&x0, &y0, &x1, &y1))
        return;
    int dx = x0 - x1;
    if (dx < 0)
        dx = -dx;
    int dy = y0 - y1;
    if (dy < 0)
        dy = -dy;
    int i;
    int e;
    if (dx > dy) {
        if (x0 > x1) {
            t = x0;
            x0 = x1;
            x1 = t;
            t = y0;
            y0 = y1;
            y1 = t;
        }
        int step;
        if (y0 < y1)
            step = m_w;
        else
            step = -m_w;
        unsigned int *p = m_10 + m_w * y0 + x0;
        e = 0;
        for (i = dx + 1; i > 0; i--) {
            *p = m_14;
            e += dy;
            if (e >= dx) {
                p += step;
                e -= dx;
            }
            p++;
        }
    } else {
        if (y0 > y1) {
            t = x0;
            x0 = x1;
            x1 = t;
            t = y0;
            y0 = y1;
            y1 = t;
        }
        int step = x0 < x1 ? 1 : -1;
        unsigned int *p = m_10 + m_w * y0 + x0;
        e = 0;
        for (i = dy + 1; i > 0; i--) {
            *p = m_14;
            e += dx;
            if (e >= dy) {
                e -= dy;
                p += step;
            }
            p += m_w;
        }
    }
}

// FUNCTION: GAME 0x10006720
int c_GUI_bitmap::Load(char *name)
{
    st_img_imageinfo inf;
    GAM_ZeroMem(&inf, sizeof(inf));
    if (!IMG_LoadImage(name, &inf))
        return 0;
    if (inf.m_bpp != 3 && inf.m_bpp != 4)
        return 0;
    int h = inf.m_h;
    int w = inf.m_w;
    if (m_10)
        GAM_FreeDbg(m_10);
    unsigned char *d = (unsigned char *)GAM_AllocDbg(h * w * 4, "Bitmap data", 0x12341234);
    m_10 = (unsigned int *)d;
    m_w = w;
    m_h = h;
    unsigned char *s = inf.m_data;
    int bpp = inf.m_bpp;
    for (unsigned int i = 0; i < (unsigned int)(inf.m_h * inf.m_w); i++) {
        if (inf.m_bpp == 4 && inf.m_flags & 1)
            d[3] = s[3];
        else
            d[3] = 0xff;
        d[2] = s[0];
        d[1] = s[1];
        d[0] = s[2];
        s += bpp;
        d += 4;
    }
    IMG_Free(inf.m_data);
    return 1;
}

class c_GUI_canvasP {
public:
    void SetColor(int c);                           // 0x100060f0
    void Line(int x0, int y0, int x1, int y1);      // 0x10006400
    void Clear(RECT *r);                            // 0x10005a60
    void Frame(RECT *r, int c);                     // 0x10005ba0
};
class c_GUI_fontP {
public:
    int Release();                                  // 0x100054f0
    int Draw(c_GUI_canvasP *c, int col, int x, int y, unsigned short *s); // 0x10007470
    int DrawIn(c_GUI_canvasP *c, int col, unsigned short *s, RECT *r); // 0x10008400
    int Measure(char *s, RECT *r, int f);           // 0x10007680
    int _00[6];
    unsigned int m_18;
};
class c_GUI_styleP {
public:
    c_GUI_styleP *Init();                           // 0x100031b0
    int GetMetric(int id, void *out);               // 0x10003320
    int m_00;
    int m_04, m_08, m_0c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28;
    int m_2c, m_30, m_34, m_38, m_3c, m_40, m_44, m_48, m_4c, m_50, m_54, m_58, m_5c;
    int m_60, m_64, m_68, m_6c, m_70, m_74, m_78, m_7c, m_80, m_84, m_88, m_8c;
    int m_90, m_94, m_98, m_9c, m_a0;
};

template <class T> class c_GUI_arrP {
public:
    int Resize(unsigned int n)
    {
        if (n == m_max)
            return 1;
        T *p;
        if (n) {
            p = (T *)operator new((n + 1) * sizeof(T));
            if (!p)
                return 0;
            int k = n < m_max ? n : m_max;
            for (int i = 0; i < k; i++)
                p[i] = m_data[i];
            if (m_num > n)
                m_num = n;
        } else
            p = 0;
        operator delete(m_data);
        m_max = n;
        m_data = p;
        return 1;
    }
    int Add(T v)
    {
        if (m_num >= m_max)
            if (!Resize(m_max + 0x40))
                return 0;
        m_data[m_num] = v;
        m_num++;
        return m_num;
    }

    T *m_data;
    unsigned int m_max;
    unsigned int m_num;
};

struct s_GUI_txtEl {
    int m_x, m_y, m_x1, m_y1;
    int m_flags;                    // +0x10
    int m_col;
    unsigned int m_font;            // +0x18
    unsigned short *m_text;
};
struct s_GUI_butEl { unsigned short *m_text; int _04[7]; };
struct s_GUI_upEl { int m_type; void *m_ptr; };
struct s_GUI_fontRef { int _00[5]; c_GUI_fontP *m_14; };
class c_GUI_objD { public: virtual ~c_GUI_objD(); };
struct s_GUI_el2 { int _00[5]; unsigned short *m_14; c_GUI_objD *m_18; };
struct s_GUI_el3 { int _00[5]; void *m_14; void *m_18; int _1c; c_GUI_objD *m_20; };
struct s_GUI_el4 { int _00[6]; c_GUI_objD *m_18; };
struct s_GUI_el6 { void *m_00; int _04[2]; c_GUI_objD *m_0c; };
struct s_GUI_rcP { int m_00, m_04, m_08, m_0c; };

class c_GUI_upInner {
public:
    int DrawTextEl(s_GUI_txtEl *t);
    int RemoveEl(unsigned int i, int shift);
    int SetTextParams(unsigned int i, s_GUI_txtEl *s, unsigned char mask);
    void Redraw();                                  // 0x10003170

    int _00[7];
    c_GUI_canvasP *m_canvas;        // +0x1c
    c_GUI_styleP *m_style;
    int _24[13];
    int m_58;
    int _5c[0x31];
    s_GUI_fontRef **m_fonts;        // +0x120
    int _124;
    unsigned int m_numFonts;        // +0x128
    c_GUI_arrP<s_GUI_upEl *> m_els; // +0x12c
    c_GUI_arrP<s_GUI_rcP *> m_rects; // +0x138
};
class c_GUI_uniPageP {
public:
    int CreateText(s_GUI_txtEl *s);
    int CreateButton(s_GUI_butEl *s, int unused);
    int _00[0x3e];
    c_GUI_upInner *m_f8;
};

// FUNCTION: GAME 0x1001c1a0
int c_GUI_upInner::DrawTextEl(s_GUI_txtEl *t)
{
    c_GUI_fontP *f;
    if (!m_style->GetMetric(0x11, &f)) {
        if (t->m_x1 && t->m_y1) {
            RECT r;
            r.left = t->m_x;
            r.top = t->m_y;
            r.right = t->m_x1;
            r.bottom = t->m_y1;
            if (t->m_font + 1 <= m_numFonts)
                m_fonts[t->m_font]->m_14->DrawIn(m_canvas, t->m_col, t->m_text, &r);
            else
                f->DrawIn(m_canvas, t->m_col, t->m_text, &r);
        } else {
            if (t->m_font + 1 <= m_numFonts)
                m_fonts[t->m_font]->m_14->Draw(m_canvas, t->m_col, t->m_x, t->m_y, t->m_text);
            else
                f->Draw(m_canvas, t->m_col, t->m_x, t->m_y, t->m_text);
        }
        f->Release();
    }
    if (t->m_flags & 1) {
        m_canvas->SetColor(m_58);
        m_canvas->Line(t->m_x, t->m_y, t->m_x1, t->m_y);
        m_canvas->Line(t->m_x, t->m_y, t->m_x, t->m_y1);
        m_canvas->Line(t->m_x, t->m_y1, t->m_x1, t->m_y1);
        m_canvas->Line(t->m_x1, t->m_y, t->m_x1, t->m_y1);
    }
    return 0;
}

#define HFREE(p) if (p) HeapFree(g_1077774c, 0, p)

// FUNCTION: GAME 0x1001b320
int c_GUI_upInner::RemoveEl(unsigned int i, int shift)
{
    if (i >= m_els.m_num)
        return 0;
    if (m_els.m_data[i]) {
        switch (m_els.m_data[i]->m_type) {
        case 1:
            HFREE(((s_GUI_txtEl *)m_els.m_data[i]->m_ptr)->m_text);
            break;
        case 2:
            HFREE(((s_GUI_el2 *)m_els.m_data[i]->m_ptr)->m_14);
            delete ((s_GUI_el2 *)m_els.m_data[i]->m_ptr)->m_18;
            break;
        case 3:
            HFREE(((s_GUI_el3 *)m_els.m_data[i]->m_ptr)->m_14);
            HFREE(((s_GUI_el3 *)m_els.m_data[i]->m_ptr)->m_18);
            delete ((s_GUI_el3 *)m_els.m_data[i]->m_ptr)->m_20;
            break;
        case 5:
            HFREE(((s_GUI_butEl *)m_els.m_data[i]->m_ptr)->m_text);
            break;
        case 6:
            HFREE(((s_GUI_el6 *)m_els.m_data[i]->m_ptr)->m_00);
            delete ((s_GUI_el6 *)m_els.m_data[i]->m_ptr)->m_0c;
            break;
        case 4:
            delete ((s_GUI_el4 *)m_els.m_data[i]->m_ptr)->m_18;
            break;
        case 7:
            Sleep(0);
            break;
        default:
            Sleep(0);
            break;
        }
        if (m_els.m_data[i]) {
            if (m_els.m_data[i]->m_ptr)
                operator delete(m_els.m_data[i]->m_ptr);
            if (m_els.m_data[i])
                operator delete(m_els.m_data[i]);
            m_els.m_data[i] = 0;
        }
        if (shift && i < m_els.m_num) {
            GAM_CopyMem(&m_els.m_data[i], &m_els.m_data[i + 1], m_els.m_num * 4 - i * 4);
            m_els.m_num--;
            GAM_ZeroMem(&m_els.m_data[m_els.m_num], 4);
        }
    }
    return 1;
}

// FUNCTION: GAME 0x1001b680
int c_GUI_upInner::SetTextParams(unsigned int i, s_GUI_txtEl *s, unsigned char mask)
{
    int id;
    if (m_els.m_data[i] && i < m_els.m_num && m_els.m_data[i]->m_type == 1) {
        Redraw();
        s_GUI_txtEl *t = (s_GUI_txtEl *)m_els.m_data[i]->m_ptr;
        float d, c, w, h;
        g_1077748c->GetScreen(&d, &c, &w, &h);
        float sx = w * 0.0009765625f;
        float sy = h * 0.0013020834f;
        if (mask & 1) {
            t->m_x = (int)(s->m_x * sx);
            t->m_y = (int)(s->m_y * sy);
        }
        if (mask & 2)
            t->m_col = s->m_col;
        if (mask & 4) {
            if (t->m_text)
                HeapFree(g_1077774c, 0, t->m_text);
            if (s->m_text && *s->m_text == '#') {
                if (!GAM_WParseInt(&id, s->m_text + 1)) {
                    unsigned short *ws = WTXT_Get(id);
                    int n = GAM_WStrLen(ws) + 1;
                    t->m_text = (unsigned short *)HeapAlloc(g_1077774c, 0, n * 2);
                    GUI_Unescape(ws, t->m_text, n);
                } else {
                    COM_message("c_GUI_UniPage::SetTextParams(): bad text number!");
                    t->m_text = 0;
                }
            } else {
                t->m_text = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_WStrLen(s->m_text) * 2 + 2);
                GAM_WStrCpy(t->m_text, s->m_text);
            }
        }
        if (mask & 8) {
            t->m_x1 = (int)(s->m_x1 * sx);
            t->m_x = (int)(s->m_x * sy);
        }
        if (mask & 0x10)
            t->m_flags = s->m_flags;
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10019c90
int c_GUI_uniPageP::CreateText(s_GUI_txtEl *s)
{
    int id;
    s_GUI_upEl *e = new s_GUI_upEl;
    s_GUI_txtEl *t = new s_GUI_txtEl;
    *t = *s;
    if (s->m_text && *s->m_text == '#') {
        if (!GAM_WParseInt(&id, s->m_text + 1)) {
            t->m_text = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_WStrLen(WTXT_Get(id)) * 2 + 2);
            GAM_WStrCpy(t->m_text, WTXT_Get(id));
        } else {
            COM_message("c_GUI_UniPage::CreateText(): bad text number!");
            t->m_text = 0;
        }
    } else {
        t->m_text = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_WStrLen(s->m_text) * 2 + 2);
        GAM_WStrCpy(t->m_text, s->m_text);
    }
    e->m_type = 1;
    e->m_ptr = t;
    return m_f8->m_els.Add(e) - 1;
}

// FUNCTION: GAME 0x10019e20
int c_GUI_uniPageP::CreateButton(s_GUI_butEl *s, int unused)
{
    int id;
    s_GUI_upEl *e = new s_GUI_upEl;
    s_GUI_butEl *t = new s_GUI_butEl;
    *t = *s;
    if (s->m_text && *s->m_text == '#') {
        if (!GAM_WParseInt(&id, s->m_text + 1)) {
            t->m_text = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_WStrLen(WTXT_Get(id)) * 2 + 2);
            GAM_WStrCpy(t->m_text, WTXT_Get(id));
        } else {
            COM_message("c_GUI_UniPage::CreateText(): bad text number!");
            t->m_text = 0;
        }
    } else {
        t->m_text = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_WStrLen(s->m_text) * 2 + 2);
        GAM_WStrCpy(t->m_text, s->m_text);
    }
    e->m_type = 5;
    e->m_ptr = t;
    return m_f8->m_els.Add(e) - 1;
}

inline int GUI_AddRect(c_GUI_upInner *u, s_GUI_rcP *r)
{
    if (!r)
        return 0;
    s_GUI_rcP *n = new s_GUI_rcP;
    *n = *r;
    return u->m_rects.Add(n);
}
inline void GUI_SetRect0(c_GUI_upInner *u, s_GUI_rcP *r)
{
    if (!r)
        return;
    s_GUI_rcP q;
    q.m_00 = r->m_00;
    q.m_04 = r->m_04;
    q.m_08 = r->m_08 - r->m_00;
    q.m_0c = r->m_0c - r->m_04;
    if (!u->m_rects.m_num)
        GUI_AddRect(u, &q);
    else if (u->m_rects.m_num > 0)
        *u->m_rects.m_data[0] = q;
}

// FUNCTION: GAME 0x1001e920
void GAM_PageSetFlow(c_GUI_uniPageP *p, s_GUI_rcP *s)
{
    float d, c, w, h;
    g_1077748c->GetScreen(&d, &c, &w, &h);
    float sx = w * 0.0009765625f;
    float sy = h * 0.0013020834f;
    s_GUI_rcP r;
    r.m_00 = (int)(s->m_00 * sx);
    r.m_04 = (int)(s->m_04 * sy);
    r.m_08 = (int)(s->m_08 * sx);
    r.m_0c = (int)(s->m_0c * sy);
    GUI_SetRect0(p->m_f8, &r);
}

// FUNCTION: GAME 0x1001ec90
int GAM_PageAddFlow(c_GUI_uniPageP *p, s_GUI_rcP *s)
{
    float d, c, w, h;
    g_1077748c->GetScreen(&d, &c, &w, &h);
    float sx = w * 0.0009765625f;
    float sy = h * 0.0013020834f;
    s_GUI_rcP r;
    r.m_00 = (int)(s->m_00 * sx);
    r.m_04 = (int)(s->m_04 * sy);
    r.m_08 = (int)(s->m_08 * sx);
    r.m_0c = (int)(s->m_0c * sy);
    return GUI_AddRect(p->m_f8, &r);
}

int GAM_10023c90(void *fn, int b);                  // 0x10023c90
void GUI_10003190();                                // 0x10003190
void GUI_100031a0();                                // 0x100031a0

// FUNCTION: GAME 0x100031b0
c_GUI_styleP *c_GUI_styleP::Init()
{
    m_00 = GAM_10023c90(GUI_10003190, 0);
    m_2c = 0xd8a3ba69;
    m_38 = 0xd8434f25;
    m_3c = 0xd8a3ba69;
    m_30 = 0xd8c1e0a5;
    m_34 = 0xd8434f25;
    m_40 = 0xd8434f25;
    m_44 = 0xd8004000;
    m_48 = 0xff000000;
    m_4c = 0xffffffc0;
    m_50 = 0xff000000;
    m_54 = 0xff000000;
    m_58 = 0xff738447;
    m_5c = 0xffe0e0e0;
    m_60 = 0xffffffc0;
    m_64 = 0xffffffff;
    m_68 = 0xff000000;
    m_6c = 0x14;
    m_70 = 0xfa;
    m_74 = 0x32;
    m_80 = 0xa;
    m_84 = 0x10;
    m_88 = 0x18;
    m_90 = 0x12;
    m_8c = 0x46;
    m_78 = 5;
    m_7c = 0x80000000;
    m_0c = 0;
    m_10 = 0;
    m_14 = 0;
    m_18 = 0;
    m_20 = 0;
    m_24 = 0;
    m_08 = 0x80000000;
    m_04 = 0;
    m_98 = 0;
    m_9c = 0;
    m_94 = 0;
    m_a0 = GAM_10023c90(GUI_100031a0, 0);
    return this;
}

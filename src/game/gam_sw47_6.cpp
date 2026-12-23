// Swarm 47: factories that make bitmaps and fonts.
#include <windows.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_10023c90(void *a, int b);                   // 0x10023c90
void GAM_Free(void *p);                             // 0x10023140
void GAM_10003180(int a, int b, const char *s);     // 0x10003180
void GUI_10003190();                                // 0x10003190
struct s_GAM_holder;
int GAM_ReleaseHolder(int a, s_GAM_holder *h);      // 0x10006a70
int GAM_10023b60(int a, int b, void *c);            // 0x10023b60
int GAM_10023ba0(int a, int b);                     // 0x10023ba0
int GAM_10023af0(int a, int b, void *c, int d);     // 0x10023af0

class c_GAM_guib {
public:
    c_GAM_guib()
    {
        m_04 = 0;
        m_0c = 0;
        m_08 = 1;
    }
    virtual ~c_GAM_guib()
    {
        if (m_0c)
            GAM_Free(m_0c);
        if (m_08)
            GAM_10003180(0x12341234, 0, "c_GUIB_BasicObject error: Reference count is not 0!");
    }
    void ReleaseRef()
    {
        if (--m_08 == 0)
            delete this;
    }
    void Release();                                 // 0x100054f0

    void *m_04;                     // +0x04
    int m_08;                       // +0x08
    void *m_0c;                     // +0x0c
};

class c_GAM_bitmap : public c_GAM_guib {
public:
    c_GAM_bitmap(char *name);                       // 0x100055c0
    c_GAM_bitmap(int w, int h);                     // 0x10005500
    c_GAM_bitmap(c_GAM_bitmap *src);                // 0x10005630
    virtual ~c_GAM_bitmap();                        // 0x100056f0
    void Func_100059c0(int a);                      // 0x100059c0

    int m_10[4];
};

class c_GAM_font;

class c_GAM_sprite : public c_GAM_guib {
public:
    c_GAM_sprite(char *name);
    virtual ~c_GAM_sprite();                        // 0x10006c00
    void Add(c_GAM_font *f, int key);               // 0x10009030

    int m_10, m_14, m_18, m_1c;     // +0x10
    int m_20;                       // +0x20
    int m_24[5];                    // +0x24
};

class c_GAM_font : public c_GAM_guib {
public:
    c_GAM_font()
    {
        m_20 = 0;
        m_14 = 0;
        m_18 = 0;
        m_24 = 0;
        m_28 = 0;
        m_1c = GAM_10023c90(GUI_10003190, 0);
        m_10 = VirtualAlloc(0, 0x1000000, MEM_RESERVE, PAGE_READWRITE);
    }
    c_GAM_font(char *name);                         // 0x10009430
    virtual ~c_GAM_font();                          // 0x10009540

    void *m_10;                     // +0x10
    int m_14, m_18;                 // +0x14
    int m_1c;                       // +0x1c
    int m_20, m_24, m_28;           // +0x20
};

class c_GAM_loader {
public:
    int Load(c_GAM_font *f, int key);               // 0x10008d40
};

class c_GAM_fontList {
public:
    int Load(c_GAM_loader *l);
    int Add(c_GAM_font *f, int key);                // 0x10009030
};

// FUNCTION: GAME 0x10006b40
c_GAM_sprite::c_GAM_sprite(char *name)
{
    m_14 = 0xff000000;
    m_10 = 0;
    m_18 = 0;
    m_1c = 0;
    m_20 = GAM_10023c90(GAM_ReleaseHolder, 0);
    GAM_ZeroMem(&m_24, 0x14);
    c_GAM_font *f = new c_GAM_font(name);
    Add(f, 0);
    f->ReleaseRef();
}

// FUNCTION: GAME 0x10007290
int c_GAM_fontList::Load(c_GAM_loader *l)
{
    c_GAM_font *f = new c_GAM_font;
    int r = l->Load(f, 1);
    if (r) {
        f->ReleaseRef();
        return r;
    }
    r = Add(f, 1);
    f->ReleaseRef();
    return r;
}

class c_GAM_wnd {
public:
    void MarkDirty();                               // 0x10003170
};

class c_GAM_bmpWnd : public c_GAM_wnd {
public:
    int SetBitmapA(c_GAM_bitmap *src);
    int SetBitmapN(c_GAM_bitmap *src, unsigned int i);

    int _00[60];
    c_GAM_bitmap *m_f0[9];          // +0xf0
    int _114[9];
    c_GAM_bitmap *m_138;            // +0x138
};

// FUNCTION: GAME 0x1000a050
int c_GAM_bmpWnd::SetBitmapA(c_GAM_bitmap *src)
{
    if (m_138)
        m_138->Release();
    m_138 = new c_GAM_bitmap(src);
    return 0;
}

// FUNCTION: GAME 0x10009f30
int c_GAM_bmpWnd::SetBitmapN(c_GAM_bitmap *src, unsigned int i)
{
    if (i >= 9)
        return 7;
    if (m_f0[i])
        m_f0[i]->Release();
    if (src)
        m_f0[i] = new c_GAM_bitmap(src);
    else
        m_f0[i] = 0;
    MarkDirty();
    return 0;
}

class c_GAM_bmpTab {
public:
    int Set(int key, c_GAM_bitmap *src);

    int _00[40];
    int m_a0;                       // +0xa0
};

// FUNCTION: GAME 0x10003bc0
int c_GAM_bmpTab::Set(int key, c_GAM_bitmap *src)
{
    c_GAM_bitmap *b;
    if (!GAM_10023b60(m_a0, key, &b)) {
        GAM_10023ba0(m_a0, key);
        GAM_10023ba0(m_a0, key);
    }
    b = new c_GAM_bitmap(src);
    int r = GAM_10023af0(m_a0, key, b, -1);
    if (r) {
        b->Release();
        return r;
    }
    return 0;
}

class c_GAM_nodeOwner {
public:
    int Notify(int code, void *n, int a, int b);    // 0x10001dd0
};

class c_GAM_sized {
public:
    void Resize(int w, int h);

    int _00;
    int m_04, m_08, m_0c, m_10;     // +0x04
    int m_14, m_18;                 // +0x14
    c_GAM_bitmap *m_1c;             // +0x1c
    int _20;
    c_GAM_nodeOwner *m_24;          // +0x24
    unsigned int m_28;              // +0x28
};

// STUB: GAME 0x100030a0 register allocation around the RECT
void c_GAM_sized::Resize(int w, int h)
{
    if (w < m_14 || h < m_18) {
        RECT r;
        r.left = m_0c + m_04;
        r.top = m_10 + m_08;
        r.right = m_14 + m_04;
        r.bottom = m_18 + m_08;
        if (m_24)
            m_24->Notify(0x21, 0, (int)&r, 4);
    }
    m_14 = w;
    m_18 = h;
    if (m_1c) {
        m_1c->Release();
        m_1c = new c_GAM_bitmap(w, h);
    }
    m_28 |= 0x10;
}

struct s_GUI_bmpSet {
    int m_00;                       // +0x00
    c_GAM_bitmap *m_04;             // +0x04
    int m_08;                       // +0x08
    int m_0c, m_10;
};

class c_GUI_picS {
public:
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

extern c_GUI_picS *g_1071bb28;
extern c_GAM_styleR *g_1071babc;

class c_GAM_mapDlg {
public:
    void SetMap(char *name, int b);

    int _00[20];
    int m_50;                       // +0x50
    int m_54;                       // +0x54
    int _58[39];
    c_GUI_picS *m_f4;               // +0xf4
};

// FUNCTION: GAME 0x100e02c0
void c_GAM_mapDlg::SetMap(char *name, int b)
{
    c_GAM_bitmap *bmp = new c_GAM_bitmap(name);
    if (b)
        bmp->Func_100059c0(m_54);
    s_GUI_bmpSet s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_00 = m_50;
    s.m_04 = bmp;
    s.m_08 = 4;
    m_f4->SetBitmap(&s);
    bmp->Release();
}

// FUNCTION: GAME 0x100e6980
void GAM_100e6980(char *name)
{
    if (g_1071bb28) {
        c_GAM_bitmap *bmp = new c_GAM_bitmap(name);
        s_GUI_bmpSet s;
        g_1071babc->GetMetric(9, &s);
        s.m_04 = bmp;
        s.m_08 = 4;
        g_1071bb28->SetBitmap(&s);
        bmp->Release();
    }
}

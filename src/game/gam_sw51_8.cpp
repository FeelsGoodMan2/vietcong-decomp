// Swarm 51: combo box constructor and font character rendering.
#include <windows.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void *GAM_Alloc(unsigned int n, const char *what, unsigned int tag); // 0x10023130
void GAM_Free(void *p);                             // 0x10023140
void GAM_FillMem(void *p, int elsz, unsigned int count, int value); // 0x10023150
int GAM_10023af0(int a, int b, void *c, int d);     // 0x10023af0
int GAM_1000afe0(void *p, int a, int msg, int b, int c); // 0x1000afe0
int GUI_ComboDrop(void *w, void *c, int msg, int a, int b); // 0x1000ae50
int GAM_ComboMsg(int id, void *n, int msg, int a, int b); // 0x1000b030

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_refObj {
public:
    void Release();                                 // 0x100018a0
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
    int Get(int key, c_GAM_ref8 **out);             // 0x10003ca0
};

struct s_GAM_box {
    int x, y, w, h;
};

struct s_GAM_rcInit {
    s_GAM_box m_rc;                 // +0x00
    int m_10;
    int m_14;
    void *m_18;                     // +0x18
    c_GAM_styleR *m_1c;
    int m_20, m_24;
};

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();                           // 0x10001660
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void SetSize(int w, int h);             // +0x14
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    unsigned long GetDc();                          // 0x10001a10
    void ToScreen(void *pt);                        // 0x100026d0
    c_GAM_refObj *GetOwnerRef();                    // 0x10002710
    int AddPair(int a, int b);                      // 0x10002750
    int SetSlot(unsigned int i, int v);             // 0x10002b20
    int SetSlot2(unsigned int i, int v);            // 0x10002b40
    int GetSlot2(unsigned int i, int *out);         // 0x10002ff0
    void GetSize(int *a, int *b);                   // 0x10003010

    int _04[6];
    c_GAM_ref8 *m_1c;               // +0x1c
    c_GAM_styleR *m_20;             // +0x20
    int _24;
    unsigned int m_28;              // +0x28
    int _2c[49];
};

class c_GAM_w8198 : public c_GAM_wnd {
public:
    c_GAM_w8198(s_GAM_rcInit *p);                   // 0x1000c0b0
    int Set118(int v);                              // 0x1000c210

    int _f0[15];
};

class c_GAM_w80e8 : public c_GAM_wnd {
public:
    c_GAM_w80e8(s_GAM_rcInit *p);                   // 0x10009bc0
    int SetRes(c_GAM_ref8 *r, unsigned int i);      // 0x1000a000

    int _f0[22];
};

class c_GAM_w81c4 : public c_GAM_wnd {
public:
    c_GAM_w81c4(s_GAM_rcInit *p);                   // 0x1000d950
    int SwapF0(int v);                              // 0x1000dc60
    unsigned int Count();                           // 0x1000dc90
    int RowH();                                     // 0x1000e250

    int _f0[16];
};

class c_GAM_w8140 : public c_GAM_wnd {
public:
    c_GAM_w8140(s_GAM_rcInit *p);
    virtual ~c_GAM_w8140();
    void SetVisRows(unsigned int n)
    {
        m_104 = n;
        c_GAM_w81c4 *in = m_f8;
        unsigned int rows = in->Count();
        if (rows > m_104)
            rows = m_104;
        if (!rows)
            rows = 1;
        int w, h;
        in->GetSize(&w, &h);
        h = in->RowH() * rows + 1;
        in->SetSize(w, h);
    }

    int m_f0;                       // +0xf0
    c_GAM_w8198 *m_f4;              // +0xf4
    c_GAM_w81c4 *m_f8;              // +0xf8
    c_GAM_w80e8 *m_fc;              // +0xfc
    int m_100;
    unsigned int m_104;
    unsigned int m_108;
    unsigned long m_10c;            // +0x10c
};

inline void GAM_SetAlpha(c_GAM_wnd *w, int slot)
{
    int v;
    w->GetSlot2(slot, &v);
    ((unsigned char *)&v)[3] = 0xff;
    w->SetSlot2(slot, v);
}

// FUNCTION: GAME 0x1000aa10
c_GAM_w8140::c_GAM_w8140(s_GAM_rcInit *p) : c_GAM_wnd(p)
{
    m_28 |= 0x800;
    if (m_1c) {
        m_1c->Release();
        m_1c = 0;
    }
    s_GAM_rcInit s;
    int font;
    int bw;
    GAM_ZeroMem(&s, sizeof s);
    s.m_rc.y = 0;
    s.m_rc.x = 0;
    s.m_rc.w = p->m_rc.w - p->m_rc.h + 1;
    s.m_rc.h = p->m_rc.h;
    s.m_18 = this;
    s.m_10 = 0;
    s.m_1c = p->m_1c;
    m_f4 = new c_GAM_w8198(&s);
    m_f4->AddPair((int)GAM_1000afe0, (int)this);
    m_20->GetMetric(0x16, &bw);
    s.m_rc.x = s.m_rc.w - 1;
    s.m_rc.y = 0;
    s.m_rc.w = bw;
    s.m_rc.h = p->m_rc.h;
    s.m_18 = this;
    s.m_10 = 0;
    s.m_1c = p->m_1c;
    m_fc = new c_GAM_w80e8(&s);
    m_fc->AddPair((int)GUI_ComboDrop, (int)this);
    m_20->GetMetric(0x1f, &font);
    m_fc->SetSlot(2, font);
    c_GAM_ref8 *bmp;
    if (!m_20->Get(9, &bmp)) {
        m_fc->SetRes(bmp, 0);
        m_fc->SetRes(bmp, 6);
        bmp->Release();
    }
    int err = m_20->Get(0xa, &bmp);
    if (!err) {
        m_fc->SetRes(bmp, 4);
        m_fc->SetRes(bmp, 7);
        bmp->Release();
    }
    m_f0 = 0;
    s.m_rc.y = p->m_rc.h - 1;
    s.m_rc.x = 0;
    ToScreen(&s);
    s.m_rc.w = p->m_rc.w;
    s.m_rc.h = 0x14;
    s.m_14 = 0x200;
    c_GAM_refObj *o = GetOwnerRef();
    s.m_18 = o;
    if (o)
        o->Release();
    s.m_10 = 0;
    s.m_1c = p->m_1c;
    m_f8 = new c_GAM_w81c4(&s);
    m_10c = m_f8->GetDc();
    m_f8->AddPair((int)GAM_ComboMsg, (int)this);
    m_f8->SwapF0(0x20002);
    m_f8->ClrFlagBits(0x20);
    SetVisRows(5);
    int v;
    m_f8->GetSlot2(2, &v);
    ((unsigned char *)&v)[3] = 0xff;
    m_f8->SetSlot2(2, v);
    m_f8->GetSlot2(4, &v);
    ((unsigned char *)&v)[3] = 0xff;
    m_f8->SetSlot2(4, v);
    m_f4->Set118(2);
    m_100 = 1;
    m_108 = 0xeeeeeeee;
}

class c_GAM_guib {
public:
    c_GAM_guib()
    {
        m_04 = 0;
        m_0c = 0;
        m_08 = 1;
    }
    virtual ~c_GAM_guib();
    void Unref()
    {
        if (--m_08 == 0) {
            c_GAM_guib *t = this;
            delete t;
        }
    }

    int m_04;
    int m_08;
    int m_0c;
};

class c_GAM_bitmapR : public c_GAM_guib {
public:
    c_GAM_bitmapR(int w, int h)
    {
        m_14 = 0xff000000;
        m_10 = 0;
        m_18 = 0;
        m_1c = 0;
        m_10 = (int *)GAM_Alloc(w * h * 4, "Bitmap data", 0x12341234);
        m_18 = w;
        m_1c = h;
    }
    virtual ~c_GAM_bitmapR();
    void SetPixel(int x, int y, int c)
    {
        if (x < m_18 && x >= 0 && y < m_1c && y >= 0)
            m_10[y * m_18 + x] = c;
    }

    int *m_10;                      // +0x10
    int m_14;
    int m_18;                       // +0x18
    int m_1c;
};

struct s_GAM_ch {
    int m_00, m_04, m_08;
    int m_0c;
    c_GAM_bitmapR *m_10;
};

struct s_GAM_fontOpt {
    int m_00;
    int m_04;
    int m_08;
};

class c_GUI_measure {
public:
    void Load(unsigned int c, s_GAM_fontOpt *a, HDC dc);

    int _00[5];
    int m_14;                       // +0x14
    int _18[2];
    int m_20;                       // +0x20
};

// FUNCTION: GAME 0x10006cc0
void c_GUI_measure::Load(unsigned int c, s_GAM_fontOpt *a, HDC dc)
{
    wchar_t text[2];
    text[0] = (wchar_t)c;
    text[1] = 0;
    int color = m_14;
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 0x63;
    rc.bottom = 0x63;
    Rectangle(dc, -1, -1, 100, 100);
    rc.top += a->m_00;
    ABC abc;
    BOOL ok;
    if (a->m_04) {
        DrawTextA(dc, (char *)text, 1, &rc, DT_NOPREFIX);
        rc.top -= a->m_00;
        DrawTextA(dc, (char *)text, 1, &rc, DT_CALCRECT | DT_NOPREFIX);
        ok = GetCharABCWidthsA(dc, c, c, &abc);
    } else {
        if (a->m_08) {
            char mb[16];
            int n = WideCharToMultiByte(CP_OEMCP, 0, text, 2, mb, 16, 0, 0) - 1;
            DrawTextA(dc, mb, n, &rc, DT_NOPREFIX);
            rc.top -= a->m_00;
            DrawTextA(dc, mb, n, &rc, DT_CALCRECT | DT_NOPREFIX);
        } else {
            DrawTextW(dc, text, 1, &rc, DT_NOPREFIX);
            rc.top -= a->m_00;
            DrawTextW(dc, text, 1, &rc, DT_CALCRECT | DT_NOPREFIX);
        }
        ok = GetCharABCWidthsW(dc, c, c, &abc);
    }
    int left = 0;
    int width;
    if (ok) {
        width = abc.abcB;
        if (abc.abcA >= 0)
            width += abc.abcA;
        else
            left = -abc.abcA;
        if (abc.abcC >= 0)
            width += abc.abcC;
        else
            left -= abc.abcC;
    } else
        width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    if (width > 0 && height > 0 && rc.right != 0) {
        s_GAM_ch *ch = (s_GAM_ch *)GAM_Alloc(0x14, "character", 0x12341234);
        GAM_ZeroMem(ch, 0x14);
        ch->m_0c = 0xff000000;
        ch->m_08 = left;
        ch->m_00 = width;
        ch->m_04 = height;
        ch->m_10 = new c_GAM_bitmapR(width, height);
        GAM_FillMem(ch->m_10->m_10, 4, ch->m_00 * ch->m_04, 0);
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                COLORREF px = GetPixel(dc, x, y);
                if ((unsigned char)px != 0xff) {
                    ((unsigned char *)&color)[3] = 0xff - (unsigned char)px;
                    ch->m_10->SetPixel(x, y, color);
                }
            }
        }
        if (GAM_10023af0(m_20, c, ch, -2)) {
            ch->m_10->Unref();
            GAM_Free(ch);
        }
    }
}

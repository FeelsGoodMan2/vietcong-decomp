// Swarm 48: menu page elements (picture, font, button and picture with caption).
#include <windows.h>

__declspec(dllimport) void SNDS_DoTick();
__declspec(dllimport) void COM_SndExt_RenderFramePlayers(float t);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
extern HANDLE g_1077774c;
int GAM_ScrMouseHandler(int a, int x, int msg, int y); // 0x1001ab10

class c_GAM_drv7 {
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
    virtual void GetScreen(float *a, float *b, float *c, float *d);   // +0x84
};
extern c_GAM_drv7 *g_1077748c;

class c_GAM_guib {
public:
    virtual ~c_GAM_guib();
    void Release();                                 // 0x100054f0

    int _04[3];
};

class c_GAM_bitmap : public c_GAM_guib {
public:
    c_GAM_bitmap(char *name);                       // 0x100055c0
    void GetRange(int *a, int *b);                  // 0x10006500

    int _10[4];
};

class c_GAM_sprite : public c_GAM_guib {
public:
    c_GAM_sprite();                                 // 0x10006aa0
    c_GAM_sprite(char *name);                       // 0x10006b40
    int CreateRange(LOGFONTA *lf, int first, unsigned int n, void *d); // 0x10007210

    int _10[13];
};

struct s_GAM_rcInit {
    int m_00, m_04, m_08, m_0c, m_10, m_14;
    void *m_18;                     // +0x18
    void *m_1c;
    void *m_20;
    void *m_24;
};

struct s_GUI_bmpSet {
    int m_00;
    c_GAM_bitmap *m_04;
    int m_08, m_0c, m_10;
};

class c_GAM_wnd {
public:
    c_GAM_wnd(s_GAM_rcInit *p);                     // 0x100012f0
    virtual ~c_GAM_wnd();
    void MarkDirty();                               // 0x10003170
    void Notify27();                                // 0x100026b0
    int Id();                                       // 0x100019e0
    void SetId(int id);                             // 0x100019c0
    int AddPair(int a, int b);                      // 0x10002750

    int _04[7];
    void *m_20;                     // +0x20
    int _24[51];
};

class c_GAM_w80ac : public c_GAM_wnd {
public:
    c_GAM_w80ac(s_GAM_rcInit *p);                   // 0x10003fb0
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170

    int _f0[9];
};

class c_GAM_w81c4 : public c_GAM_wnd {
public:
    c_GAM_w81c4(s_GAM_rcInit *p);                   // 0x1000d950
    int SwapF0(int v);                              // 0x1000dc60

    int _f0[16];
};

struct s_GAM_itemArr {
    int **m_00;
    unsigned int m_04;
    unsigned int m_08;

    int Resize(unsigned int n, int keep)
    {
        if (n == m_04) {
            if (!keep)
                m_08 = 0;
            return 1;
        }
        int **p;
        if (n) {
            p = (int **)operator new(n * 4 + 4);
            if (!p)
                return 0;
            if (keep) {
                int c = n < m_04 ? n : m_04;
                for (int i = 0; i < c; i++)
                    p[i] = m_00[i];
                if (m_08 > n)
                    m_08 = n;
            } else {
                m_08 = 0;
            }
        } else {
            p = 0;
        }
        operator delete(m_00);
        m_04 = n;
        m_00 = p;
        return 1;
    }
    int Add(void *e)
    {
        if (m_08 >= m_04)
            if (!Resize(m_04 + 0x40, 1))
                return 0;
        m_00[m_08++] = (int *)e;
        return m_08;
    }
};

struct s_GAM_items {
    char _00[0x120];
    s_GAM_itemArr m_120;            // +0x120
    s_GAM_itemArr m_12c;            // +0x12c
    void MarkDirty();               // 0x10003170
    void Notify27();                // 0x100026b0
};

struct s_GAM_fontDef {
    char *m_00;                     // name
    int m_04;                       // height
    int m_08;                       // weight
    int m_0c;                       // file font
    int m_10;                       // italic
    c_GAM_sprite *m_14;
};

struct s_GAM_elem {
    int m_00;
    void *m_04;
};

struct s_GAM_el7 {
    int m_00, m_04, m_08, m_0c;
    int m_10;
    char *m_14;
    c_GAM_w80ac *m_18;
};

struct s_GAM_el8 {
    int m_00, m_04, m_08, m_0c;
    int _10;
    int m_14;
    c_GAM_w81c4 *m_18;
};

class c_GAM_api {
public:
    int Func_1001adb0(char *name, int b);
    int Func_1001aba0(s_GAM_fontDef *src);
    int Func_1001a890(s_GAM_el8 *src, int type);
    void MarkDirty();                               // 0x10003170

    int _00[8];
    void *m_20;                     // +0x20
    int _24[53];
    s_GAM_items *m_f8;              // +0xf8
    c_GAM_w80ac *m_fc;              // +0xfc
};

// FUNCTION: GAME 0x1001adb0
int c_GAM_api::Func_1001adb0(char *name, int b)
{
    if (!name && m_fc) {
        delete m_fc;
        m_fc = 0;
    } else {
        if (!GAM_StrLen(name))
            return 0;
        float x, y, w, h;
        g_1077748c->GetScreen(&x, &y, &w, &h);
        float sx = w * 0.0009765625f;
        float sy = h * 0.0013020834f;
        SNDS_DoTick();
        COM_SndExt_RenderFramePlayers(0.0f);
        if (m_fc) {
            delete m_fc;
            m_fc = 0;
        }
        c_GAM_bitmap *bmp = new c_GAM_bitmap(name);
        if (bmp) {
            s_GAM_rcInit s;
            GAM_ZeroMem(&s, sizeof s);
            bmp->GetRange(&s.m_08, &s.m_0c);
            s.m_08 = (int)(s.m_08 * sx);
            s.m_0c = (int)(s.m_0c * sy);
            s.m_00 = 0;
            s.m_04 = 0;
            s.m_10 = 0;
            s.m_18 = this;
            s.m_1c = m_20;
            m_fc = new c_GAM_w80ac(&s);
            s_GUI_bmpSet t;
            t.m_00 = 0;
            t.m_04 = bmp;
            t.m_08 = 4;
            m_fc->SetBitmap(&t);
            m_fc->SetId(m_fc->Id() & 0x7fffffff);
            bmp->Release();
        }
        m_f8->Notify27();
    }
    MarkDirty();
    m_f8->MarkDirty();
    return 1;
}

// STUB: GAME 0x1001aba0 store order around the face name copy
int c_GAM_api::Func_1001aba0(s_GAM_fontDef *src)
{
    s_GAM_fontDef *p = (s_GAM_fontDef *)operator new(sizeof(s_GAM_fontDef));
    if (!GAM_StrLen(src->m_00))
        return -1;
    *p = *src;
    p->m_00 = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(src->m_00) + 1);
    GAM_StrCpy(p->m_00, src->m_00);
    if (p->m_0c) {
        p->m_14 = new c_GAM_sprite(p->m_00);
        if (!p->m_14)
            return -1;
    } else {
        p->m_14 = new c_GAM_sprite;
        if (!p->m_14)
            return -1;
        LOGFONTA lf;
        GAM_ZeroMem(&lf, sizeof lf);
        lf.lfCharSet = 1;
        lf.lfOutPrecision = 3;
        lf.lfClipPrecision = 2;
        lf.lfQuality = 2;
        lf.lfPitchAndFamily = 0x22;
        GAM_StrCpy(lf.lfFaceName, p->m_00);
        lf.lfHeight = -p->m_04;
        lf.lfWeight = p->m_08;
        lf.lfItalic = (BYTE)p->m_10;
        p->m_14->CreateRange(&lf, 0x20, 0x60, 0);
    }
    return m_f8->m_120.Add(p) - 1;
}

// FUNCTION: GAME 0x1001a890
int c_GAM_api::Func_1001a890(s_GAM_el8 *src, int type)
{
    s_GAM_elem *q = (s_GAM_elem *)operator new(sizeof(s_GAM_elem));
    s_GAM_el8 *e = (s_GAM_el8 *)operator new(sizeof(s_GAM_el8));
    *e = *src;
    float x, y, w, h;
    g_1077748c->GetScreen(&x, &y, &w, &h);
    float sx = w * 0.0009765625f;
    float sy = h * 0.0013020834f;
    e->m_00 = (int)(src->m_00 * sx);
    e->m_04 = (int)(src->m_04 * sy);
    e->m_08 = (int)(src->m_08 * sx);
    e->m_0c = (int)(src->m_0c * sy);
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_00 = e->m_00;
    s.m_04 = e->m_04;
    s.m_08 = e->m_08;
    s.m_0c = e->m_0c;
    s.m_10 = 0;
    s.m_18 = m_f8;
    s.m_1c = m_20;
    e->m_18 = new c_GAM_w81c4(&s);
    switch (type) {
    case 2:
        e->m_18->SwapF0(2);
        break;
    case 3:
        e->m_18->SwapF0(3);
        break;
    }
    e->m_18->AddPair((int)GAM_ScrMouseHandler, e->m_14);
    e->m_18->SetId(e->m_18->Id() | 0x40000000);
    q->m_00 = 4;
    q->m_04 = e;
    return m_f8->m_12c.Add(q) - 1;
}

struct s_GAM_elSrc7 {
    int m_00, m_04, m_08, m_0c;
    int m_10;
    char *m_14;
    int m_18;
};

class c_GUI_pageEl {
public:
    int AddEl7(s_GAM_elSrc7 *src);
    void MarkDirty();                               // 0x10003170

    int _00[8];
    void *m_20;                     // +0x20
    int _24[53];
    s_GAM_items *m_f8;              // +0xf8
};

// STUB: GAME 0x10019fb0 original reloads the new child pointer before SetBitmap
int c_GUI_pageEl::AddEl7(s_GAM_elSrc7 *src)
{
    s_GAM_elem *q = (s_GAM_elem *)operator new(sizeof(s_GAM_elem));
    s_GAM_el7 *e = (s_GAM_el7 *)operator new(sizeof(s_GAM_el7));
    *e = *(s_GAM_el7 *)src;
    SNDS_DoTick();
    COM_SndExt_RenderFramePlayers(0.0f);
    if (GAM_StrLen(src->m_14)) {
        c_GAM_bitmap *bmp = new c_GAM_bitmap(src->m_14);
        if (bmp) {
            s_GAM_rcInit s;
            s_GUI_bmpSet t;
            GAM_ZeroMem(&s, sizeof s);
            bmp->GetRange(&s.m_08, &s.m_0c);
            s.m_00 = src->m_00;
            s.m_04 = src->m_04;
            s.m_10 = 0;
            s.m_18 = m_f8;
            s.m_1c = m_20;
            e->m_18 = new c_GAM_w80ac(&s);
            t.m_00 = 0;
            t.m_04 = bmp;
            t.m_08 = 4;
            e->m_18->SetBitmap(&t);
            if (!(e->m_10 & 1))
                e->m_18->SetId(e->m_18->Id() & 0x7fffffff);
            e->m_14 = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(src->m_14) + 1);
            GAM_StrCpy(e->m_14, src->m_14);
            bmp->Release();
        } else {
            e->m_18 = 0;
            e->m_14 = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(src->m_14) + 1);
            GAM_StrCpy(e->m_14, src->m_14);
        }
    } else {
        e->m_14 = 0;
        e->m_18 = 0;
    }
    q->m_00 = 2;
    q->m_04 = e;
    return m_f8->m_12c.Add(q) - 1;
}

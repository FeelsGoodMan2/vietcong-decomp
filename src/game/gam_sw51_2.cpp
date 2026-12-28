// Swarm 51: menu page elements added by the interface API (picture, button, picture update).
#include <windows.h>

__declspec(dllimport) void SNDS_DoTick();
__declspec(dllimport) void COM_SndExt_RenderFramePlayers(float t);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src); // 0x10023950
extern HANDLE g_1077774c;
int GAM_ScrKeyHandler(int a, int key, int msg);     // 0x1001aab0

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
    void Resize(int w, int h);                      // 0x10005870

    int _10[4];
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
    void ClrFlagBits(unsigned int f);               // 0x10001950
    int Id();                                       // 0x100019e0
    void SetId(int id);                             // 0x100019c0
    int AddPair(int a, int b);                      // 0x10002750
    void SetTextW(const unsigned short *s);         // 0x10002c40
    int SetSlot2(unsigned int i, int v);            // 0x10002b40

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

class c_GAM_w80e8 : public c_GAM_wnd {
public:
    c_GAM_w80e8(s_GAM_rcInit *p);                   // 0x10009bc0
    int SetBitmapN(c_GAM_bitmap *src, unsigned int i); // 0x10009f30

    int _f0[22];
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
};

struct s_GAM_elem {
    int m_00;
    void *m_04;
};

struct s_GAM_el6 {
    char *m_00;                     // picture name
    int m_04;                       // flags
    int m_08;
    c_GAM_w80ac *m_0c;
};

struct s_GAM_el3 {
    int m_00, m_04, m_08, m_0c;
    int m_10;                       // flags
    unsigned short *m_14;           // caption
    char *m_18;                     // picture name
    int m_1c;
    c_GAM_w80e8 *m_20;
};

struct s_GAM_el7 {
    int m_00, m_04, m_08, m_0c;
    int m_10;
    char *m_14;
    c_GAM_w80ac *m_18;
};

inline void GAM_SetPic(c_GAM_w80ac *&w, c_GAM_bitmap *bmp)
{
    s_GUI_bmpSet t;
    t.m_00 = 0;
    t.m_04 = bmp;
    t.m_08 = 4;
    w->SetBitmap(&t);
}

class c_GAM_api {
public:
    int Func_1001a230(s_GAM_el6 *src, int b);
    int Func_1001a550(s_GAM_el3 *src);

    int _00[8];
    void *m_20;                     // +0x20
    int _24[53];
    s_GAM_items *m_f8;              // +0xf8
};

// STUB: GAME 0x1001a230 new child pointer reloaded before SetBitmap
int c_GAM_api::Func_1001a230(s_GAM_el6 *src, int b)
{
    s_GAM_elem *q = (s_GAM_elem *)operator new(sizeof(s_GAM_elem));
    s_GAM_el6 *e = (s_GAM_el6 *)operator new(sizeof(s_GAM_el6));
    float x, y, w, h;
    g_1077748c->GetScreen(&x, &y, &w, &h);
    float sx = w * 0.0009765625f;
    float sy = h * 0.0013020834f;
    SNDS_DoTick();
    COM_SndExt_RenderFramePlayers(0.0f);
    if (GAM_StrLen(src->m_00)) {
        c_GAM_bitmap *bmp = new c_GAM_bitmap(src->m_00);
        if (bmp) {
            *e = *src;
            s_GAM_rcInit s;
            GAM_ZeroMem(&s, sizeof s);
            bmp->GetRange(&s.m_08, &s.m_0c);
            s.m_08 = (int)(s.m_08 * sx);
            s.m_0c = (int)(s.m_0c * sy);
            s.m_00 = 0;
            s.m_04 = 0;
            s.m_10 = 0;
            s.m_18 = m_f8;
            s.m_1c = m_20;
            e->m_0c = new c_GAM_w80ac(&s);
            GAM_SetPic(e->m_0c, bmp);
            if (!(e->m_04 & 1))
                e->m_0c->SetId(e->m_0c->Id() & 0x7fffffff);
            bmp->Release();
            e->m_0c->ClrFlagBits(0x20);
            e->m_00 = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(src->m_00) + 1);
            GAM_StrCpy(e->m_00, src->m_00);
        } else {
            *e = *src;
            e->m_0c = 0;
            e->m_00 = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(src->m_00) + 1);
            GAM_StrCpy(e->m_00, src->m_00);
        }
    } else {
        *e = *src;
        e->m_00 = 0;
        e->m_0c = 0;
    }
    q->m_00 = 6;
    q->m_04 = e;
    return m_f8->m_12c.Add(q) - 1;
}

// FUNCTION: GAME 0x1001a550
int c_GAM_api::Func_1001a550(s_GAM_el3 *src)
{
    s_GAM_el3 *v = src;
    s_GAM_elem *q = (s_GAM_elem *)operator new(sizeof(s_GAM_elem));
    s_GAM_el3 *e = (s_GAM_el3 *)operator new(sizeof(s_GAM_el3));
    SNDS_DoTick();
    COM_SndExt_RenderFramePlayers(0.0f);
    *e = *v;
    float x, y, w, h;
    g_1077748c->GetScreen(&x, &y, &w, &h);
    float sx = (w * 0.0009765625f);
    float sy = h * 0.0013020834f;
    e->m_00 = (int)(v->m_00 * sx);
    e->m_04 = (int)(v->m_04 * sy);
    e->m_08 = (int)(v->m_08 * sx);
    e->m_0c = (int)(v->m_0c * sy);
    e->m_14 = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_wcslen(v->m_14) * 2 + 2);
    GAM_WcsCpy(e->m_14, v->m_14);
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s.m_00 = e->m_00;
    s.m_04 = e->m_04;
    s.m_08 = e->m_08;
    s.m_0c = e->m_0c;
    s.m_10 = 0;
    s.m_18 = m_f8;
    s.m_1c = m_20;
    e->m_20 = new c_GAM_w80e8(&s);
    e->m_20->SetTextW(v->m_14);
    e->m_20->AddPair((int)GAM_ScrKeyHandler, e->m_1c);
    if (!(e->m_10 & 1))
        e->m_20->SetId(e->m_20->Id() & 0x7fffffff);
    if (GAM_StrLen(v->m_18)) {
        e->m_20->SetSlot2(0, 0);
        e->m_20->SetSlot2(7, 0);
        e->m_20->SetSlot2(4, 0);
        {
            e->m_18 = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(v->m_18) + 1);
            GAM_StrCpy(e->m_18, v->m_18);
        }
        c_GAM_bitmap *bmp = new c_GAM_bitmap(e->m_18);
        bmp->Resize(s.m_08, s.m_0c);
        e->m_20->SetBitmapN(bmp, 0);
        e->m_20->SetBitmapN(bmp, 4);
        e->m_20->SetBitmapN(bmp, 7);
        bmp->Release();
    }
    else
        e->m_18 = 0;
    q->m_00 = 3;
    q->m_04 = e;
    return m_f8->m_12c.Add(q) - 1;
}

class c_GAM_apiInner {
public:
    int Func_1001b850(int i, s_GAM_el7 *src, int flags);
    void MarkDirty();                               // 0x10003170

    int _00[8];
    void *m_20;                     // +0x20
    int _24[66];
    s_GAM_itemArr m_12c;            // +0x12c
};

// STUB: GAME 0x1001b850 this/src registers swapped
int c_GAM_apiInner::Func_1001b850(int i, s_GAM_el7 *src, int flags)
{
    s_GAM_elem *q = (s_GAM_elem *)m_12c.m_00[i];
    if (!q || (unsigned int)i >= m_12c.m_08 || q->m_00 != 2)
        return 0;
    float x, y, w, h;
    g_1077748c->GetScreen(&x, &y, &w, &h);
    float sx = w * 0.0009765625f;
    float sy = h * 0.0013020834f;
    MarkDirty();
    s_GAM_el7 *e = (s_GAM_el7 *)((s_GAM_elem *)m_12c.m_00[i])->m_04;
    SNDS_DoTick();
    COM_SndExt_RenderFramePlayers(0.0f);
    if (flags & 1) {
        e->m_00 = (int)(src->m_00 * sx);
        e->m_04 = (int)(src->m_04 * sy);
    }
    if (flags & 2)
        e->m_10 = src->m_10;
    if (flags & 4) {
        if (e->m_14) {
            HeapFree(g_1077774c, 0, e->m_14);
            e->m_14 = 0;
        }
        if (e->m_18) {
            delete e->m_18;
            e->m_18 = 0;
        }
        if (GAM_StrLen(src->m_14)) {
            c_GAM_bitmap *bmp = new c_GAM_bitmap(src->m_14);
            if (bmp) {
                s_GAM_rcInit s;
                GAM_ZeroMem(&s, sizeof s);
                if (e->m_08 && e->m_0c) {
                    s.m_08 = e->m_08;
                    s.m_0c = e->m_0c;
                    bmp->Resize(e->m_08, e->m_0c);
                } else {
                    bmp->GetRange(&s.m_08, &s.m_0c);
                    s.m_08 = (int)(s.m_08 * sx);
                    s.m_0c = (int)(s.m_0c * sy);
                }
                s.m_00 = e->m_00;
                s.m_04 = e->m_04;
                s.m_10 = 0;
                s.m_18 = this;
                s.m_1c = m_20;
                e->m_18 = new c_GAM_w80ac(&s);
                s_GUI_bmpSet t;
                t.m_00 = 0;
                t.m_04 = bmp;
                t.m_08 = 4;
                e->m_18->SetBitmap(&t);
                e->m_14 = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(src->m_14) + 1);
                GAM_StrCpy(e->m_14, src->m_14);
                if (!(e->m_10 & 1))
                    e->m_18->SetId(e->m_18->Id() & 0x7fffffff);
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
    }
    return 1;
}

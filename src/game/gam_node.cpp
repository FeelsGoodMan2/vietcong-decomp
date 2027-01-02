// game.dll - c_GAM_node helpers kept out of line.
#include <windows.h>
#include <logs.h>
#include "gam_obj.h"

// FUNCTION: GAME 0x10003170
void c_GAM_node::MarkDirty() { m_flags |= 0x10; }

// FUNCTION: GAME 0x1000dc60
int c_GAM_inner::SwapF0(int v)
{
    int old = m_f0;
    m_f0 = v;
    return old;
}

// FUNCTION: GAME 0x1000dc80
int c_GAM_inner::GetF0() { return m_f0; }

// FUNCTION: GAME 0x1000dc90
unsigned int c_GAM_inner::Func_1000dc90() { return m_numItems; }

// FUNCTION: GAME 0x1000dff0
int c_GAM_inner::Func_1000dff0(unsigned int i)
{
    if (i >= m_numItems)
        return 0;
    return (~m_items[i]->m_flags >> 1) & 1;
}

// FUNCTION: GAME 0x1000e110
void c_GAM_inner::Func_1000e110() { m_08.Func_10102610(); }

// FUNCTION: GAME 0x1000e120
int c_GAM_inner::Get11c() { return m_11c; }

// FUNCTION: GAME 0x1000ede0
int c_GAM_inner::Func_1000ede0(int i)
{
    if ((unsigned int)i >= m_numItems)
        return -1;
    return m_items[i]->m_04;
}

// FUNCTION: GAME 0x1000ee40
void c_GAM_inner::Set110(int v) { m_110 = v; }

// FUNCTION: GAME 0x1000ee50
void c_GAM_inner::Func_1000ee50(int a) { m_114.Func_10003e10(a); }

// FUNCTION: GAME 0x1000ee70
void c_GAM_inner::Func_1000ee70(int a) { m_114.Func_10003e70(a); }


class c_GAM_flagPair {
public:
    c_GAM_flagPair();                               // 0x10019950
    c_GAM_flagPair &operator=(const c_GAM_flagPair &o); // 0x10019960

    int m_00;                       // +0x00
    int m_04;                       // +0x04
    c_GAM_flag01 m_08;              // +0x08
};

// FUNCTION: GAME 0x10019950
c_GAM_flagPair::c_GAM_flagPair() {}

// FUNCTION: GAME 0x10019960
c_GAM_flagPair &c_GAM_flagPair::operator=(const c_GAM_flagPair &o)
{
    m_00 = o.m_00;
    m_04 = o.m_04;
    m_08 = o.m_08;
    return *this;
}


// FUNCTION: GAME 0x1000df00
int c_GAM_inner::CountFlagged()
{
    int n = 0;
    if ((short)m_f0 == 1)
        return 0;
    for (unsigned int i = 0; i < m_numItems; i++)
        if (m_items[i]->m_flags & 1)
            n++;
    return n;
}

// FUNCTION: GAME 0x1000edb0
int c_GAM_inner::Func_1000edb0(int i, int v)
{
    if ((unsigned int)i >= m_numItems)
        return -1;
    s_GAM_innerItem *p = m_items[i];
    int old = p->m_04;
    p->m_04 = v;
    return old;
}

// FUNCTION: GAME 0x1000ee10
int c_GAM_inner::SetItem14(unsigned int i, int v)
{
    if (i >= m_numItems)
        return 0;
    m_items[i]->m_14 = v;
    return 1;
}

class c_GAM_ref8 {
public:
    int Acquire();                                  // 0x100054e0
    void Release();                                 // 0x100054f0
};

// FUNCTION: GAME 0x100018f0
void c_GAM_node::SetFlagBits(unsigned int f)
{
    f &= 0x31e1;
    unsigned long old = m_flags;
    if (f) {
        m_flags = old | f;
        if (m_flags != old && f != 0x2000) {
            m_flags |= 0x10;
            if (f & 0x20) {
                Func_100022f0(0x22, 0, 0, 0xc);
                Func_100022f0(0xc2, 1, 0, 8);
            }
        }
    }
}

static __forceinline void ClearBits(unsigned long &flags, unsigned long bits)
{
    flags &= ~bits;
}

// FUNCTION: GAME 0x10001950
void c_GAM_node::ClrFlagBits(unsigned int f)
{
    f &= 0x31e1;
    unsigned long old = m_flags;
    if (f) {
        ClearBits(m_flags, f);
        if (m_flags != old && f != 0x2000) {
            m_flags |= 0x10;
            if (f & 0x20) {
                Func_100022f0(0x22, 0, 0, 0xc);
                Func_100022f0(0xc2, 0, 0, 8);
            }
        }
    }
}

int GAM_10023ba0(int a, int b);                     // 0x10023ba0
int GAM_10023b10(int a, int b, int c, int d, int e); // 0x10023b10

// FUNCTION: GAME 0x10001d80
c_GAM_nodeOwner *c_GAM_node::SetOwner(c_GAM_nodeOwner *o)
{
    c_GAM_nodeOwner *old = m_owner;
    if (old != o) {
        if (old)
            GAM_10023ba0(old->m_34, (int)this);
        if (o)
            GAM_10023b10(o->m_34, (int)this, 0, -1, 0);
        m_owner = o;
    }
    return old;
}

// FUNCTION: GAME 0x100028c0
void c_GAM_node::Func_100028c0()
{
    if (!(m_flags & 4) && (m_flags & 0x80)) {
        if (m_owner)
            m_owner->Notify(0x12, this, 0, 0);
        m_flags |= 4;
        V9(0xc0, 1, 0);
        m_flags |= 0x10;
    }
}

// FUNCTION: GAME 0x10002f50
int c_GAM_node::SetRes(c_GAM_ref8 *r, unsigned int i)
{
    if (i >= 9)
        return 7;
    if (r)
        r->Acquire();
    if (m_res[i])
        m_res[i]->Release();
    m_res[i] = r;
    return 0;
}

// FUNCTION: GAME 0x10003050
void c_GAM_node::SetPos(int x, int y)
{
    if (x != m_04 || y != m_08) {
        Func_100022f0(0x22, 0, 0, 0xc);
        m_04 = x;
        m_08 = y;
        Func_100022f0(0x22, 0, 0, 0xc);
    }
}

// STUB: GAME 0x10001260 value and count registers swapped
unsigned long GAM_EncodeSigned7(unsigned long v, int n)
{
    v &= 0xffffff;
    if (n > 127)
        n = 127;
    else if (n < -127)
        n = -127;
    if (n < 0)
        n = -n | 0xffffff80;
    return v | (n << 24);
}

// FUNCTION: GAME 0x10001d00
void c_GAM_node::Func_10001d00()
{
    if (m_flags & 0x400) {
        if (m_c8) {
            if (m_owner)
                m_owner->Notify(0x2b, NULL, 0, 0);
            m_c8 = 0;
        }
        m_flags &= ~0x400;
        V7(10, 0, 0, 0);
        Func_100027c0(10, 0, 0);
    }
}

// FUNCTION: GAME 0x10002a80
void c_GAM_node::Func_10002a80()
{
    if ((m_flags & 0x100) && !(m_flags & 8)) {
        if (m_owner)
            m_owner->Notify(0x16, this, 0, 0);
        m_flags |= 8;
        if (m_e0)
            m_e0->Func_10002a80();
        if (m_owner)
            m_owner->Notify(0x27, this, 0, 0);
        V9(0x16, 1, 0);
        m_flags |= 0x10;
    }
}

extern HANDLE g_heap;

struct s_GAM_rcbuf {
    ~s_GAM_rcbuf()
    {
        if (m_data) {
            HeapFree(g_heap, 0, m_data);
            m_data = NULL;
        }
    }
    void Release()
    {
        if (--m_refs == 0)
            delete this;
    }

    void *m_data;                   // +0x00
    int m_refs;                     // +0x04
};

// FUNCTION: GAME 0x10002ef0
void c_GAM_node::SetBuf(s_GAM_rcbuf *b)
{
    if (m_bc) {
        m_bc->Release();
        m_bc = NULL;
    }
    if (b) {
        m_bc = b;
        b->m_refs++;
    }
}

// FUNCTION: GAME 0x10002fa0
int c_GAM_node::GetRes(unsigned int i, c_GAM_ref8 **out)
{
    if (i >= 9)
        return 7;
    if (m_res[i]) {
        m_res[i]->Acquire();
        *out = m_res[i];
        return 0;
    }
    *out = NULL;
    return 12;
}




int GAM_10023b60(int tab, int key, void *out);      // 0x10023b60

class c_GAM_refTab {
public:
    int Get(int key, c_GAM_ref8 **out);             // 0x10003ca0

    unsigned char _00[0xa0];
    int m_a0;
};

// FUNCTION: GAME 0x10003ca0
int c_GAM_refTab::Get(int key, c_GAM_ref8 **out)
{
    c_GAM_ref8 *p;
    int r = GAM_10023b60(m_a0, key, &p);
    if (r)
        return r;
    p->Acquire();
    *out = p;
    GAM_10023ba0(m_a0, key);
    return 0;
}

struct s_GAM_sysWnd {
    unsigned char _00[0xc0];
    int m_c0;
};

class c_GUI_SystemMaster {
public:
    s_GAM_sysWnd *GetWindowPointer(int key);        // 0x100032c0

    int m_00;
};

// FUNCTION: GAME 0x100032c0
s_GAM_sysWnd *c_GUI_SystemMaster::GetWindowPointer(int key)
{
    s_GAM_sysWnd *p;
    if (!GAM_10023b60(m_00, key, &p)) {
        p->m_c0++;
        GAM_10023ba0(m_00, key);
        return p;
    }
    LG(3, "!c_GUI_SystemMaster::GetWindowPointer - window doesn't exist");
    return NULL;
}

class c_GAM_rectNode {
public:
    int Invalidate(const RECT *r);                  // 0x10001a20

    unsigned long _00;
    int m_04;
    int m_08;
    unsigned char _0c[0x18];
    c_GAM_nodeOwner *m_24;
};

// FUNCTION: GAME 0x10001a20
int c_GAM_rectNode::Invalidate(const RECT *r)
{
    RECT rc;
    rc.left = r->left + m_04;
    rc.top = r->top + m_08;
    rc.right = r->right + m_04;
    rc.bottom = r->bottom + m_08;
    if (!m_24)
        return 0;
    return m_24->Notify(0x21, NULL, (int)&rc, 4);
}

// FUNCTION: GAME 0x1000df30
int c_GAM_inner::GetFlagged(unsigned int max, unsigned int *out)
{
    int n = 0;
    if (max < 1 || !out)
        return -1;
    if ((short)m_f0 == 1)
        return 0;
    for (unsigned int i = 0; i < m_numItems; i++) {
        if (m_items[i]->m_flags & 1) {
            *out = i;
            n++;
            out++;
            if (n >= max)
                break;
        }
    }
    return n;
}

// FUNCTION: GAME 0x1000de80
int c_GAM_inner::SetRangeFlag(int a, int b, int on)
{
    if ((unsigned int)a >= m_numItems || (unsigned int)b >= m_numItems)
        return -1;
    if ((short)m_f0 == 1 || (short)m_f0 == 2)
        return -1;
    if (b < a) {
        int t = a;
        a = b;
        b = t;
    }
    int n = abs(b - a);
    for (int i = 0; i <= n; i++) {
        if (on)
            (m_items[a + i])->m_flags |= 1;
        else
            (m_items[a + i])->m_flags &= ~1;
    }
    return n;
}

// FUNCTION: GAME 0x1000ed70
int c_GAM_inner::GetItemText(unsigned int i, c_GAM_flag01 *out)
{
    if (i >= m_numItems)
        return -1;
    *out = *(c_GAM_flag01 *)((char *)m_items[i] + 8);
    return out->Func_10003e00();
}

class c_GAM_1071bbe8 {
public:
    void Func_100ea0f0(int a);                      // 0x100ea0f0
};

extern c_GAM_1071bbe8 *g_1071bbe8;

void GAM_100ead70(int a, int b, int c);             // 0x100ead70

class c_GAM_closeNode : public c_GAM_node {
public:
    void Close();                                   // 0x100e2080
};

// FUNCTION: GAME 0x100e2080
void c_GAM_closeNode::Close()
{
    g_1071bbe8->Func_100ea0f0(1);
    GAM_100ead70(2, 0, 0);
    Func_100018c0();
}

// FUNCTION: GAME 0x100019f0
void c_GAM_node::Set30(int v)
{
    if (v == m_30)
        return;
    m_30 = v;
    m_flags |= 0x10;
}

class c_GAM_wnd28 {
public:
    void Send(int msg, int a, int b, int fl);       // 0x100022f0
    void SetFlag20(int on);                         // 0x10002a00

    unsigned char _00[0x28];
    unsigned int m_28;
};

// FUNCTION: GAME 0x10002a00
void c_GAM_wnd28::SetFlag20(int on)
{
    unsigned int old = m_28;
    if (on) {
        m_28 = old | 0x20;
        if (m_28 == old)
            return;
        m_28 |= 0x10;
        Send(0x22, 0, 0, 0xc);
        Send(0xc2, 1, 0, 8);
    } else {
        m_28 = old & ~0x20;
        if (m_28 == old)
            return;
        m_28 |= 0x10;
        Send(0x22, 0, 0, 0xc);
        Send(0xc2, 0, 0, 8);
    }
}

int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
int GAM_10023990(const unsigned short *s);          // 0x10023990
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src); // 0x10023950

class c_GAM_wndText {
public:
    void SetTextA(const char *s);                   // 0x10002ba0
    void SetTextW(const unsigned short *s);         // 0x10002c40

    unsigned char _00[0x28];
    unsigned int m_28;
    unsigned char _2c[0x8c];
    unsigned short *m_b8;
};

// FUNCTION: GAME 0x10002ba0
void c_GAM_wndText::SetTextA(const char *s)
{
    int changed = 0;
    if (m_b8) {
        changed = 1;
        HeapFree(g_heap, 0, m_b8);
        m_b8 = 0;
    }
    if (!s) {
        if (changed)
            m_28 |= 0x10;
        return;
    }
    int n = GAM_StrLen(s);
    if (!n) {
        if (changed)
            m_28 |= 0x10;
        return;
    }
    m_b8 = (unsigned short *)HeapAlloc(g_heap, 0, n * 2 + 2);
    GAM_StrToWcs(m_b8, s);
    m_28 |= 0x10;
}

// FUNCTION: GAME 0x10002c40
void c_GAM_wndText::SetTextW(const unsigned short *s)
{
    int changed = 0;
    if (m_b8) {
        HeapFree(g_heap, 0, m_b8);
        m_b8 = 0;
        changed = 1;
    }
    if (!s) {
        if (changed)
            m_28 |= 0x10;
        return;
    }
    int n = GAM_10023990(s);
    if (!n) {
        if (changed)
            m_28 |= 0x10;
        return;
    }
    m_b8 = (unsigned short *)HeapAlloc(g_heap, 0, n * 2 + 2);
    GAM_WcsCpy(m_b8, s);
    m_28 |= 0x10;
}

int GAM_ClipRect(RECT *d, const RECT *c);           // 0x10004a90
void GAM_FillMem(void *p, int elsz, unsigned int count, int value); // 0x10023150

class c_GAM_bmp32 {
public:
    void FillRect(RECT *r);                         // 0x10005a60

    unsigned char _00[0x10];
    unsigned int *m_10;
    int m_14;
    int m_18;
    int m_1c;
};

// FUNCTION: GAME 0x10005a60
void c_GAM_bmp32::FillRect(RECT *r)
{
    if (r->left >= r->right || r->top >= r->bottom)
        return;
    RECT c;
    c.left = 0;
    c.top = 0;
    c.right = m_18;
    c.bottom = m_1c;
    if (!GAM_ClipRect(&c, r))
        return;
    unsigned int *p = m_10 + (m_18 * c.top + c.left);
    for (int y = 0; y < c.bottom - c.top; y++) {
        GAM_FillMem(p, 4, c.right - c.left, m_14);
        p += m_18;
    }
}

void *GAM_AllocDbg(unsigned int n, const char *where, int tag); // 0x10023130
void GAM_FreeDbg(void *p);                                     // 0x10023140

class c_GUIB_font {
public:
    int CreateChars(int a, unsigned short *chars, unsigned int n, int d); // 0x10007010
    int CreateRange(int a, int first, unsigned int n, int d);
};

// FUNCTION: GAME 0x10007210
int c_GUIB_font::CreateRange(int a, int first, unsigned int n, int d)
{
    if (!n)
        return 0xc;
    unsigned short *buf = (unsigned short *)GAM_AllocDbg(n * 2, "c_GUIB_Font::CreateFontFromWindows", 0x12341234);
    for (unsigned int i = 0; i < n; i++)
        buf[i] = (unsigned short)(first + i);
    int r = CreateChars(a, buf, n, d);
    GAM_FreeDbg(buf);
    return r;
}

int GAM_10023b80(int tab, int key, void *out, int d);  // 0x10023b80
int GAM_10023bc0(int tab, void *h, int c);             // 0x10023bc0

struct s_GAM_cur28 {
    int m_magic;                    // +0x00
    unsigned char _04[4];
    int m_08;                       // +0x08
    int m_0c;                       // +0x0c
    int m_10;                       // +0x10
    unsigned char m_14;             // +0x14
};

class c_GAM_curList {
public:
    int Prev();
    int Find(int *key, void **data, int *size);

    unsigned char _00[0x10];
    char *m_10;                     // +0x10
    int m_14;                       // +0x14
    unsigned char _18[4];
    int m_1c;                       // +0x1c
    unsigned int m_20;              // +0x20
    unsigned char _24[4];
    s_GAM_cur28 *m_28;              // +0x28
};

// FUNCTION: GAME 0x10009800
int c_GAM_curList::Prev()
{
    s_GAM_cur28 *p = m_28;
    if (!p)
        return 9;
    if (m_20 & 0x10000000) {
        int *w = &p->m_0c;
        p->m_10 = m_14 - p->m_10 - *w;
    }
    int r = GAM_10023b80(m_1c, -2, &m_28, 0);
    if (r)
        return r;
    r = GAM_10023bc0(m_1c, m_28, 0);
    if (m_28)
        return r;
    m_20 &= ~0x10000000;
    return r;
}

// FUNCTION: GAME 0x10009970
int c_GAM_curList::Find(int *key, void **data, int *size)
{
    if (m_20 & 0x10000000)
        return 0x10;
    s_GAM_cur28 *r;
    char *end;
    if (!m_28) {
        r = (s_GAM_cur28 *)m_10;
        end = m_10 + m_14;
    } else {
        r = (s_GAM_cur28 *)((char *)m_28 + m_28->m_0c);
        end = (char *)m_28 + m_28->m_0c + m_28->m_10;
    }
    for (; (char *)r < end; r = (s_GAM_cur28 *)((char *)r + r->m_0c + r->m_10)) {
        if (r->m_magic != 0x2e5c2f2e)
            return 0xff;
        if ((r->m_14 & 2) && r->m_08 == *key) {
            *data = (char *)r + r->m_0c;
            if (size)
                *size = r->m_10;
            return 0;
        }
    }
    return 0xe;
}

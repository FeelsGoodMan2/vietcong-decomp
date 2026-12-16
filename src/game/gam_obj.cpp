// game.dll - small helpers and generic object classes from the start of the image.
#include <windows.h>
#include <logs.h>

extern HANDLE g_heap;

// FUNCTION: GAME 0x100012b0
int GAM_DecodeSigned7(unsigned long v)
{
    if (v & 0x80000000)
        return -(int)((v >> 24) & 0x7f);
    return (v >> 24) & 0x7f;
}

// FUNCTION: GAME 0x100012d0
int GAM_HeapFree(int a, void *p)
{
    if (p)
        HeapFree(g_heap, 0, p);
    return 1;
}

class c_GAM_refObj {
public:
    virtual ~c_GAM_refObj();

    void AddRef();                                  // 0x10001890
    void Release();                                 // 0x100018a0

    unsigned char _04[0xbc];
    int m_c0;                       // +0xc0
};

// FUNCTION: GAME 0x10001890
void c_GAM_refObj::AddRef() { m_c0++; }

// FUNCTION: GAME 0x100018a0
void c_GAM_refObj::Release()
{
    if (--m_c0 == 0)
        delete this;
}

class c_GAM_node;

class c_GAM_nodeOwner {
public:
    void Notify(int code, c_GAM_node *n, int a, int b); // 0x10001dd0
    void Notify24(c_GAM_node *n);                   // 0x100026d0
    void AddRef() { m_c0++; }

    unsigned char _00[0xc0];
    int m_c0;                       // +0xc0
};

class c_GAM_node {
public:
    unsigned long GetFlags();                       // 0x100019b0
    void SetId(int id);                             // 0x100019c0
    unsigned long GetDc();                          // 0x10001a10
    void Nop(int a, int b, int c, int d);           // 0x10001cc0
    void Invalidate();                              // 0x10002650
    int SetSlot(unsigned int i, int v);             // 0x10002b20
    void MarkDirty();                               // 0x10003170
    void Revalidate();                              // 0x10002680
    void Notify27();                                // 0x100026b0
    c_GAM_nodeOwner *GetOwner();                    // 0x100026f0
    int Get20();                                    // 0x10002740
    int GetSlot2(unsigned int i, int *out);         // 0x10002ff0

    unsigned char _00[0x20];
    int m_20;                       // +0x20
    c_GAM_nodeOwner *m_owner;       // +0x24
    unsigned long m_flags;          // +0x28
    int m_id;                       // +0x2c
    unsigned char _30[0x8];
    int m_slots[5];                 // +0x38
    int m_slots2[9];                // +0x4c
    unsigned char _70[0x6c];
    unsigned long m_dc;             // +0xdc
};

// FUNCTION: GAME 0x100019b0
unsigned long c_GAM_node::GetFlags() { return m_flags; }

// FUNCTION: GAME 0x100019c0
void c_GAM_node::SetId(int id)
{
    if (m_id != id) {
        m_id = id;
        m_flags |= 0x10;
    }
}

// FUNCTION: GAME 0x10001a10
unsigned long c_GAM_node::GetDc() { return m_dc; }

// FUNCTION: GAME 0x10001cc0
void c_GAM_node::Nop(int a, int b, int c, int d) {}

// FUNCTION: GAME 0x10002650
void c_GAM_node::Invalidate()
{
    if (!(m_flags & 2)) {
        m_flags |= 2;
        if (m_owner)
            m_owner->Notify(0xc, this, 0, 0);
    }
}

// FUNCTION: GAME 0x10002b20
int c_GAM_node::SetSlot(unsigned int i, int v)
{
    if (i >= 5)
        return 7;
    m_slots[i] = v;
    return 0;
}

// FUNCTION: GAME 0x10003170
void c_GAM_node::MarkDirty() { m_flags |= 0x10; }

int GAM_10004a60(void *p, int a, int b);            // 0x10004a60

class c_GAM_1d60 {
public:
    int Func_10001d60(int a, int b);                // 0x10001d60

    unsigned char _00[0xc];
    unsigned char m_0c[1];          // +0x0c
};

// FUNCTION: GAME 0x10001d60
int c_GAM_1d60::Func_10001d60(int a, int b) { return GAM_10004a60(m_0c, a, b); }

class c_GAM_54f0 {
public:
    void Func_100054f0();                           // 0x100054f0
};

// FUNCTION: GAME 0x100031a0
int GAM_100031a0(int a, c_GAM_54f0 *p)
{
    p->Func_100054f0();
    return 1;
}

// FUNCTION: GAME 0x10002680
void c_GAM_node::Revalidate()
{
    if (m_flags & 2) {
        m_flags &= ~2;
        if (m_owner)
            m_owner->Notify(0xd, this, 0, 0);
    }
}

// FUNCTION: GAME 0x100026b0
void c_GAM_node::Notify27()
{
    if (m_owner)
        m_owner->Notify(0x27, this, 0, 0);
}

// FUNCTION: GAME 0x100026d0
void c_GAM_nodeOwner::Notify24(c_GAM_node *n) { Notify(0x24, n, 0, 0); }

// FUNCTION: GAME 0x100026f0
c_GAM_nodeOwner *c_GAM_node::GetOwner()
{
    if (m_owner) {
        m_owner->AddRef();
        return m_owner;
    }
    return NULL;
}

// FUNCTION: GAME 0x10002740
int c_GAM_node::Get20() { return m_20; }

// FUNCTION: GAME 0x10002ff0
int c_GAM_node::GetSlot2(unsigned int i, int *out)
{
    if (i >= 9)
        return 7;
    *out = m_slots2[i];
    return 0;
}

class c_GAM_pair {
public:
    void GetSize(int *a, int *b);                   // 0x10003010
    void GetPos(int *a, int *b);                    // 0x10003030

    unsigned long _00;
    int m_04;                       // +0x04
    int m_08;                       // +0x08
    unsigned char _0c[0x8];
    int m_14;                       // +0x14
    int m_18;                       // +0x18
};

// FUNCTION: GAME 0x10003010
void c_GAM_pair::GetSize(int *a, int *b)
{
    if (a)
        *a = m_14;
    if (b)
        *b = m_18;
}

// FUNCTION: GAME 0x10003030
void c_GAM_pair::GetPos(int *a, int *b)
{
    *a = m_04;
    *b = m_08;
}

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0

    int m_00;                       // +0x00
    int m_04;                       // +0x04
};

// FUNCTION: GAME 0x10003cf0
c_GAM_flag01::c_GAM_flag01()
{
    m_04 = 1;
    m_00 = 0;
}

int GAM_10023990(char *s);                          // 0x10023990
int GAM_100232e0(char *a, char *b);                 // 0x100232e0

class c_GAM_str {
public:
    char *Get();                                    // 0x10003df0
    int Func_10003e00();                            // 0x10003e00
    int operator==(const c_GAM_str &o);             // 0x10003f30

    char *m_str;                    // +0x00
};

// FUNCTION: GAME 0x10003df0
char *c_GAM_str::Get() { return m_str; }

// FUNCTION: GAME 0x10003e00
int c_GAM_str::Func_10003e00() { return GAM_10023990(m_str); }

// STUB: GAME 0x10003f30 register choice
int c_GAM_str::operator==(const c_GAM_str &o) { return GAM_100232e0(m_str, o.m_str) == 0; }

void GAM_100896b0(unsigned long magic);             // 0x100896b0

// GLOBAL: GAME 0x1021e8f8
int g_1021e8f8;

// FUNCTION: GAME 0x10004a40
void GAM_10004a40()
{
    GAM_100896b0(0x12341234);
    g_1021e8f8 = 0;
}

class c_GAM_ref8 {
public:
    virtual ~c_GAM_ref8();

    int Acquire();                                  // 0x100054e0
    void ReleaseRef()
    {
        if (--m_08 == 0)
            delete this;
    }
    void Release();                                 // 0x100054f0
    void Set14(int v);                              // 0x100060f0

    int m_04;                       // +0x04
    int m_08;                       // +0x08
    unsigned char _0c[0x8];
    int m_14;                       // +0x14
};

// STUB: GAME 0x100054e0 original spills the return value to a stack local
int c_GAM_ref8::Acquire()
{
    int v = m_04;
    m_08++;
    return v;
}

// FUNCTION: GAME 0x100054f0
void c_GAM_ref8::Release() { ReleaseRef(); }

// FUNCTION: GAME 0x100060f0
void c_GAM_ref8::Set14(int v) { m_14 = v; }

class c_GAM_fwd {
public:
    void GetRange(int *a, int *b);                  // 0x10006500
    int Get10();                                    // 0x10006890
    int Func_10007470(int a, int b, int c, int d, int e); // 0x10007470
    int Func_100074a0(int a, int b, int mode, int c, int d, int e); // 0x100074a0
    int GetRange2(int *out);                        // 0x10007640
    int Func_10007660(int a, int b, int c);         // 0x10007660
    int Func_10007680(int a, int b, int c);         // 0x10007680
    int Func_100076a0(int mode, int a, int b, int c); // 0x100076a0
    int Func_100078b0(int a, int b, int c, int d, int e); // 0x100078b0
    int Func_100078e0(int a, int b, int c, int d, int e); // 0x100078e0
    int Func_10007d00(int a, int b, int c, int d, int e); // 0x10007d00
    int Func_10007d30(int a, int b, int c, int d, int e); // 0x10007d30
    int Func_100083e0(int a, int b, int c, int d);  // 0x100083e0
    int Func_10008400(int a, int b, int c, int d);  // 0x10008400
    int Func_10008460(int a, int b, int mode, int c, int d); // 0x10008460
    int Func_10008420(int a, int b);                // 0x10008420
    int Func_10008440(int a, int b);                // 0x10008440
    int Func_100089c0(int mode, int a, int b);      // 0x100089c0

    unsigned char _00[0x10];
    int m_10;                       // +0x10
    unsigned char _14[0x4];
    int m_18;                       // +0x18
    int m_1c;                       // +0x1c
};

// FUNCTION: GAME 0x10006500
void c_GAM_fwd::GetRange(int *a, int *b)
{
    *a = m_18;
    *b = m_1c;
}

// FUNCTION: GAME 0x10006890
int c_GAM_fwd::Get10() { return m_10; }

// FUNCTION: GAME 0x10007470
int c_GAM_fwd::Func_10007470(int a, int b, int c, int d, int e) { return Func_100074a0(a, b, 2, c, d, e); }

// FUNCTION: GAME 0x10007640
int c_GAM_fwd::GetRange2(int *out)
{
    out[0] = m_18;
    out[1] = m_1c;
    return 0;
}

// FUNCTION: GAME 0x10007660
int c_GAM_fwd::Func_10007660(int a, int b, int c) { return Func_100076a0(1, a, b, c); }

// FUNCTION: GAME 0x10007680
int c_GAM_fwd::Func_10007680(int a, int b, int c) { return Func_100076a0(2, a, b, c); }

// FUNCTION: GAME 0x100078b0
int c_GAM_fwd::Func_100078b0(int a, int b, int c, int d, int e) { return Func_100078e0(a, b, c, d, e); }

// FUNCTION: GAME 0x10007d00
int c_GAM_fwd::Func_10007d00(int a, int b, int c, int d, int e) { return Func_10007d30(a, b, c, d, e); }

// FUNCTION: GAME 0x100083e0
int c_GAM_fwd::Func_100083e0(int a, int b, int c, int d) { return Func_10008460(a, b, 1, c, d); }

// FUNCTION: GAME 0x10008400
int c_GAM_fwd::Func_10008400(int a, int b, int c, int d) { return Func_10008460(a, b, 2, c, d); }

// FUNCTION: GAME 0x10008420
int c_GAM_fwd::Func_10008420(int a, int b) { return Func_100089c0(1, a, b); }

// FUNCTION: GAME 0x10008440
int c_GAM_fwd::Func_10008440(int a, int b) { return Func_100089c0(2, a, b); }

void GAM_10023140(void *p);                         // 0x10023140

struct s_GAM_holder {
    unsigned char _00[0x10];
    c_GAM_ref8 *m_10;               // +0x10
};

// FUNCTION: GAME 0x10006a70
int GAM_ReleaseHolder(int a, s_GAM_holder *h)
{
    h->m_10->ReleaseRef();
    GAM_10023140(h);
    return 1;
}

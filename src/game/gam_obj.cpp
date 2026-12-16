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

    unsigned char _00[0x24];
    c_GAM_nodeOwner *m_owner;       // +0x24
    unsigned long m_flags;          // +0x28
    int m_id;                       // +0x2c
    unsigned char _30[0x8];
    int m_slots[5];                 // +0x38
    unsigned char _4c[0x90];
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

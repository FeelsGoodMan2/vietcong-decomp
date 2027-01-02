// game.dll - small helpers and generic object classes from the start of the image.
#include <windows.h>
#include <math.h>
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

#include "gam_obj.h"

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

// called, not inlined, by SetCellSlot below
#pragma auto_inline(off)
// FUNCTION: GAME 0x10002b20
int c_GAM_node::SetSlot(unsigned int i, int v)
{
    if (i >= 5)
        return 7;
    m_slots[i] = v;
    return 0;
}
#pragma auto_inline(on)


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

static __forceinline int StrEq(char *a, char *b)
{
    return GAM_100232e0(a, b) == 0;
}

// FUNCTION: GAME 0x10003f30
int c_GAM_str::operator==(const c_GAM_str &o) { return StrEq(m_str, o.m_str); }

int GAM_100896b0(unsigned long magic);             // 0x100896b0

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

class c_GAM_nodeEx : public c_GAM_node {
public:
    int Func_10001b70(int a, int b, int c);         // 0x10001b70
    void Func_10002c40(int a);                      // 0x10002c40
    void Set144(int v);                             // 0x1000a140
    int Func_1000a5c0(int a, int b, int c);         // 0x1000a5c0
    void SetMode(unsigned int v);                   // 0x1000a700
    void Func_1000a720(int a);                      // 0x1000a720
    unsigned int GetMode();                         // 0x1000a740
    void Func_1000a750();                           // 0x1000a750
    void Func_1000a6c0(unsigned int a);             // 0x1000a6c0

    unsigned char _e4[0x10];
    unsigned int m_f4;              // +0xf4
    unsigned int m_f8;              // +0xf8
    unsigned char _fc[0x48];
    int m_144;                      // +0x144
};

// FUNCTION: GAME 0x1000a140
void c_GAM_nodeEx::Set144(int v)
{
    if (v == m_144)
        return;
    m_144 = v;
    MarkDirty();
}

// FUNCTION: GAME 0x1000a5c0
int c_GAM_nodeEx::Func_1000a5c0(int a, int b, int c) { return Func_10001b70(a, b, c); }

// FUNCTION: GAME 0x1000a700
void c_GAM_nodeEx::SetMode(unsigned int v)
{
    if (v > 2 || m_f8 == v)
        return;
    m_f8 = v;
    MarkDirty();
}

// FUNCTION: GAME 0x1000a720
void c_GAM_nodeEx::Func_1000a720(int a)
{
    Func_10002c40(a);
    Func_1000a750();
}

// FUNCTION: GAME 0x1000a740
unsigned int c_GAM_nodeEx::GetMode() { return m_f8; }

class c_GAM_outer {
public:
    int Func_1000b3a0(int a, int b);                // 0x1000b3a0
    int Func_1000b3c0(int a, int b);                // 0x1000b3c0
    int Func_1000b3e0(int a, int b);                // 0x1000b3e0
    int Func_1000b400(int a);                       // 0x1000b400
    int Func_1000b420();                            // 0x1000b420
    int Get108();                                   // 0x1000b430
    int Func_1000b580(int a, int b);                // 0x1000b580
    int Func_1000b5a0(int a);                       // 0x1000b5a0

    unsigned char _00[0xf8];
    c_GAM_inner *m_f8;              // +0xf8
    unsigned char _fc[0xc];
    int m_108;                      // +0x108
};

// FUNCTION: GAME 0x1000b3a0
int c_GAM_outer::Func_1000b3a0(int a, int b) { return m_f8->Func_1000ece0(a, b); }

// FUNCTION: GAME 0x1000b3c0
int c_GAM_outer::Func_1000b3c0(int a, int b) { return m_f8->Func_1000ed70(a, b); }

// FUNCTION: GAME 0x1000b3e0
int c_GAM_outer::Func_1000b3e0(int a, int b) { return m_f8->Func_1000edb0(a, b); }

// FUNCTION: GAME 0x1000b400
int c_GAM_outer::Func_1000b400(int a) { return m_f8->Func_1000ede0(a); }

// FUNCTION: GAME 0x1000b420
int c_GAM_outer::Func_1000b420() { return m_f8->Func_1000dc90(); }

// FUNCTION: GAME 0x1000b430
int c_GAM_outer::Get108() { return m_108; }

// FUNCTION: GAME 0x1000b580
int c_GAM_outer::Func_1000b580(int a, int b) { return m_f8->Func_1000dfa0(a, b); }

// FUNCTION: GAME 0x1000b5a0
int c_GAM_outer::Func_1000b5a0(int a) { return m_f8->Func_1000dff0(a); }

class c_GAM_nodeS : public c_GAM_node {
public:
    void SetChar(char c);                           // 0x1000c4a0

    unsigned char _e4[0x14];
    short m_f8;                     // +0xf8
};

// FUNCTION: GAME 0x1000c4a0
void c_GAM_nodeS::SetChar(char c)
{
    m_f8 = c;
    MarkDirty();
}


class c_GAM_refA : public c_GAM_refObj {
public:
    virtual ~c_GAM_refA();                          // 0x10012440
};

// FUNCTION: GAME 0x10012440
c_GAM_refA::~c_GAM_refA() {}

class c_GAM_refB : public c_GAM_refObj {
public:
    virtual ~c_GAM_refB();                          // 0x100129b0
};

// FUNCTION: GAME 0x100129b0
c_GAM_refB::~c_GAM_refB() {}

class c_GAM_refC : public c_GAM_refObj {
public:
    virtual ~c_GAM_refC();                          // 0x10013350
};

// FUNCTION: GAME 0x10013350
c_GAM_refC::~c_GAM_refC() {}

void GAM_10013020(int i, int a);                    // 0x10013020

// FUNCTION: GAME 0x100131e0
void GAM_100131e0()
{
    for (unsigned int i = 0; i < 1001; i++)
        GAM_10013020(i, 0);
    GAM_100896b0(0x88447374);
}

class c_GAM_misc {
public:
    float Get104();                                 // 0x10014d10
    int Func_10015f00(int a, int b, int c);         // 0x10015f00
    int Func_100160d0(int a);                       // 0x100160d0
    int Func_100160f0(int a);                       // 0x100160f0
    int Func_10016880(int a, int b);                // 0x10016880
    int Func_10016c90(int a);                       // 0x10016c90
    int Get118();                                   // 0x10017ed0
    int GetF4();                                    // 0x10017ee0
    int SwapF8(int v);                              // 0x10018280
    unsigned int Func_100184a0();                   // 0x100184a0

    unsigned char _00[0x18];
    unsigned int m_18;              // +0x18
    unsigned char _1c[0xd8];
    int m_f4;                       // +0xf4
    int m_f8;                       // +0xf8
    unsigned int m_fc;              // +0xfc
    unsigned int m_100;             // +0x100
    float m_104;                    // +0x104
    unsigned char _108[0x10];
    int m_118;                      // +0x118
};

// FUNCTION: GAME 0x10014d10
float c_GAM_misc::Get104() { return m_104; }

// FUNCTION: GAME 0x100160d0
int c_GAM_misc::Func_100160d0(int a) { return Func_10015f00(a, 1, 0); }

// FUNCTION: GAME 0x100160f0
int c_GAM_misc::Func_100160f0(int a) { return Func_10015f00(a, 0, 0); }

// FUNCTION: GAME 0x10016c90
int c_GAM_misc::Func_10016c90(int a) { return Func_10016880(Get118(), a); }

// FUNCTION: GAME 0x10017ed0
int c_GAM_misc::Get118() { return m_118; }

#pragma auto_inline(off)
// FUNCTION: GAME 0x10017ee0
int c_GAM_misc::GetF4() { return m_f4; }
#pragma auto_inline(on)

// FUNCTION: GAME 0x10018280
int c_GAM_misc::SwapF8(int v)
{
    int old = m_f8;
    m_f8 = v;
    return old;
}

// FUNCTION: GAME 0x100184a0
unsigned int c_GAM_misc::Func_100184a0() { return (m_18 - m_fc) / (m_100 + 2); }

// Empty stubs.

// FUNCTION: GAME 0x10020440
void GAM_Nop_10020440() {}

// FUNCTION: GAME 0x10037390
void GAM_Nop_10037390() {}

// FUNCTION: GAME 0x100374b0
void GAM_Nop_100374b0() {}

// FUNCTION: GAME 0x100374c0
void GAM_Nop_100374c0() {}

// FUNCTION: GAME 0x100374d0
void GAM_Nop_100374d0() {}

// FUNCTION: GAME 0x100374e0
void GAM_Nop_100374e0() {}

// FUNCTION: GAME 0x100374f0
void GAM_Nop_100374f0() {}

// FUNCTION: GAME 0x10037500
void GAM_Nop_10037500() {}

// FUNCTION: GAME 0x10037510
void GAM_Nop_10037510() {}

// FUNCTION: GAME 0x10037530
void GAM_Nop_10037530() {}

// FUNCTION: GAME 0x100390b0
void GAM_Nop_100390b0() {}

// FUNCTION: GAME 0x100390c0
void GAM_Nop_100390c0() {}

// FUNCTION: GAME 0x100390d0
void GAM_Nop_100390d0() {}

// FUNCTION: GAME 0x100390e0
void GAM_Nop_100390e0() {}

// FUNCTION: GAME 0x10039fd0
void GAM_Nop_10039fd0() {}

class c_GAM_api {
public:
    int Func_10019e20(int a, int b);                // 0x10019e20
    int Func_1001a230(int a, int b);                // 0x1001a230
    int Func_1001a550(int a);                       // 0x1001a550
    int Func_1001a890(int a, int b);                // 0x1001a890
    int Func_1001aba0(int a);                       // 0x1001aba0
    int Func_1001adb0(int a, int b);                // 0x1001adb0
};

// FUNCTION: GAME 0x1001e460
int GAM_API_1001e460(c_GAM_api *p, int a) { return p->Func_1001aba0(a); }

// FUNCTION: GAME 0x1001e5d0
int GAM_API_1001e5d0(c_GAM_api *p, int a) { return p->Func_1001a550(a); }

// FUNCTION: GAME 0x1001e5e0
int GAM_API_1001e5e0(c_GAM_api *p, int a, int b) { return p->Func_1001a890(a, b); }

// FUNCTION: GAME 0x1001e880
int GAM_API_1001e880(c_GAM_api *p, int a) { return p->Func_10019e20(a, 0); }

// FUNCTION: GAME 0x1001ec70
int GAM_API_1001ec70(c_GAM_api *p, int a, int b) { return p->Func_1001adb0(a, b); }

struct s_GAM_apiEnt;

class c_GAM_apiInner {
public:
    int Func_1001b680(int a, int b, int c);         // 0x1001b680
    int Func_1001b850(int a, int b, int c);         // 0x1001b850
    int Func_1001bb80(int a, int b, int c);         // 0x1001bb80
    int Func_1001be20(int a, int b, int c);         // 0x1001be20
    int Func_1001bf00(int a, int b, int c);         // 0x1001bf00
    int Func_1001c020(int a, int b);                // 0x1001c020
    int Func_1001bf80(int a, int b);                // 0x1001bf80
    int Func_1001c9e0(float a, int b);              // 0x1001c9e0
    int Func_1001cca0(int a, int b);                // 0x1001cca0
    int Func_1001d100();                            // 0x1001d100
    void ClearRanges();                             // 0x1001cd50

    unsigned char _00[0x100];
    struct s_GAM_apiRange *m_100;   // +0x100
    unsigned long _104;
    unsigned int m_108;             // +0x108
    unsigned char _10c[0x20];
    inline struct s_GAM_apiEnt *Ent(unsigned int i, int type);

    struct s_GAM_apiEnt **m_ents;   // +0x12c
    unsigned long _130;
    unsigned int m_numEnts;         // +0x134
};

class c_GAM_apiNode : public c_GAM_node {
public:
    unsigned char _e4[0x14];
    c_GAM_apiInner *m_f8;           // +0xf8
};

// FUNCTION: GAME 0x1001e840
int GAM_API_1001e840(c_GAM_apiNode *p, int a, int b) { return p->m_f8->Func_1001bf80(a, b); }

// FUNCTION: GAME 0x1001e8c0
int GAM_API_1001e8c0(c_GAM_apiNode *p) { return p->m_f8->Func_1001d100(); }

// FUNCTION: GAME 0x1001e8d0
int GAM_API_1001e8d0(c_GAM_apiNode *p, int v)
{
    p->MarkDirty();
    return p->m_f8->Func_1001c9e0((float)v, 1);
}

// FUNCTION: GAME 0x1001e900
int GAM_API_1001e900(c_GAM_apiNode *p, int a, int b) { return p->m_f8->Func_1001cca0(a, b); }

// FUNCTION: GAME 0x1001eac0
int GAM_API_1001eac0(c_GAM_apiNode *p, int a, int b, int c) { return p->m_f8->Func_1001b680(a, b, c); }

// FUNCTION: GAME 0x1001e860
int GAM_API_1001e860(c_GAM_apiNode *p, int a, int b) { return p->m_f8->Func_1001c020(a, b); }

// FUNCTION: GAME 0x1001e8a0
int GAM_API_1001e8a0(c_GAM_api *p, int a) { return p->Func_1001a230(a, 0); }

// FUNCTION: GAME 0x1001eae0
int GAM_API_1001eae0(c_GAM_apiNode *p, int a, int b, int c) { return p->m_f8->Func_1001b850(a, b, c); }

// FUNCTION: GAME 0x1001eb00
int GAM_API_1001eb00(c_GAM_apiNode *p, int a, int b, int c) { return p->m_f8->Func_1001bb80(a, b, c); }

// FUNCTION: GAME 0x1001ebe0
int GAM_API_1001ebe0(c_GAM_apiNode *p, int a, int b, int c) { return p->m_f8->Func_1001be20(a, b, c); }

// FUNCTION: GAME 0x1001ec50
int GAM_API_1001ec50(c_GAM_apiNode *p, int a, int b, int c) { return p->m_f8->Func_1001bf00(a, b, c); }

// GLOBAL: GAME 0x10777858
int g_10777858;

struct s_GAM_outPair {
    unsigned char _00[0xf0];
    int *m_f0;                      // +0xf0
    int *m_f4;                      // +0xf4
};

// FUNCTION: GAME 0x1001eec0
void GAM_API_1001eec0(s_GAM_outPair *p)
{
    if (g_10777858 == 0x11) {
        *p->m_f0 = 0x1d;
        *p->m_f4 = 0;
    }
}

// FUNCTION: GAME 0x1001eef0
void GAM_API_1001eef0(s_GAM_outPair *p)
{
    if (g_10777858 == 0x11) {
        *p->m_f0 = 0x1e;
        *p->m_f4 = 0;
    }
}

void GAM_101d59e6(void *p);                         // 0x101d59e6

// FUNCTION: GAME 0x1001fed0
int GAM_1001fed0(void *p)
{
    GAM_101d59e6(p);
    return 0;
}

class c_GAM_quad {
public:
    c_GAM_quad();                                   // 0x10020580

    int m_00, m_04, m_08, m_0c;
};

// FUNCTION: GAME 0x10020580
c_GAM_quad::c_GAM_quad()
{
    m_08 = 0;
    m_0c = 0;
    m_04 = 0;
    m_00 = 0;
}

class c_GAM_triple {
public:
    c_GAM_triple(int a, int b, int c);              // 0x100209f0

    int m_00, m_04, m_08;
};

// FUNCTION: GAME 0x100209f0
c_GAM_triple::c_GAM_triple(int a, int b, int c)
{
    m_00 = a;
    m_04 = b;
    m_08 = c;
}

class c_GAM_self {
public:
    c_GAM_self();                                   // 0x100256e0
};

// FUNCTION: GAME 0x100256e0
c_GAM_self::c_GAM_self() {}

class c_GAM_vec {
public:
    void Add(float a, float b, float c);            // 0x100264c0
    void Sub(float a, float b, float c);            // 0x10029b50
    float Length();                                 // 0x1002f010
    float Dot(float a, float b, float c);           // 0x10041d20

    float x, y, z;
};

// FUNCTION: GAME 0x100264c0
void c_GAM_vec::Add(float a, float b, float c)
{
    x += a;
    y += b;
    z += c;
}

// FUNCTION: GAME 0x10029b50
void c_GAM_vec::Sub(float a, float b, float c)
{
    x -= a;
    y -= b;
    z -= c;
}

// FUNCTION: GAME 0x1002f010
float c_GAM_vec::Length() { return (float)sqrt(x * x + y * y + z * z); }

class c_GAM_mat44 {
public:
    void Identity();                                // 0x10029b70
    c_GAM_mat44 &Copy(const c_GAM_mat44 &o);        // 0x10043af0

    float m[16];
};

// FUNCTION: GAME 0x10029b70
void c_GAM_mat44::Identity()
{
    memset(this, 0, sizeof(*this));
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

struct s_GAM_range {
    unsigned char _000[0x188];
    int m_188;                      // +0x188
    int m_18c;                      // +0x18c
    unsigned char _190[0xc];
    float m_19c;                    // +0x19c
};

// FUNCTION: GAME 0x10032b80
float GAM_RangePos(s_GAM_range *r, int v) { return (v - r->m_188) / r->m_19c; }

// FUNCTION: GAME 0x10032bc0
float GAM_RangeLen(s_GAM_range *r) { return (r->m_18c - r->m_188 + 1) / r->m_19c; }

class c_GAM_24590 {
public:
    ~c_GAM_24590();                                 // 0x10024590
};

// FUNCTION: GAME 0x10032ba0
void GAM_Delete24590(c_GAM_24590 *p) { delete p; }

struct s_GAM_xform {
    float m_pos[3];                 // +0x00
    float m_rot[3];                 // +0x0c
    float m_scale[3];               // +0x18
};

class c_GAM_tree {
public:
    int IsHidden();                                 // 0x100332c0
    void SetPos(float x, float y, float z);         // 0x10042570
    int IsFlag8();                                  // 0x10087b80
    void SetRot(float x, float y, float z);         // 0x100425a0
    void SetScale(float x, float y, float z);       // 0x100425d0

    c_GAM_tree *m_parent;           // +0x00
    unsigned char _04[0x58];
    s_GAM_xform *m_xf;              // +0x5c
    unsigned long _60;
    unsigned int m_64;              // +0x64
};

// FUNCTION: GAME 0x100332c0
int c_GAM_tree::IsHidden()
{
    c_GAM_tree *p = this;
    do {
        if (p->m_64 & 4)
            return 1;
        p = p->m_parent;
    } while (p);
    return 0;
}

struct s_GAM_arrInner {
    unsigned char _00[0x20];
    int m_20;                       // +0x20
};

struct s_GAM_arrItem {
    s_GAM_arrInner *m_00;           // +0x00
};

class c_GAM_ptrArr {
public:
    unsigned int Count();                           // 0x10034850
    int *Get20(unsigned int i);                     // 0x10034860

    s_GAM_arrItem **m_items;        // +0x00
    unsigned long _04;
    unsigned int m_count;           // +0x08
};

// FUNCTION: GAME 0x10034850
unsigned int c_GAM_ptrArr::Count() { return m_count; }

static __forceinline s_GAM_arrItem *ArrAt(c_GAM_ptrArr *a, unsigned int i)
{
    if (i < a->m_count)
        return a->m_items[i];
    return NULL;
}

// FUNCTION: GAME 0x10034860
int *c_GAM_ptrArr::Get20(unsigned int i)
{
    s_GAM_arrItem *p = ArrAt(this, i);
    if (!p)
        return NULL;
    return &p->m_00->m_20;
}

// GLOBAL: GAME 0x10225408
int g_10225408;
// GLOBAL: GAME 0x1022540c
int g_1022540c;
// GLOBAL: GAME 0x10225410
int g_10225410;
// GLOBAL: GAME 0x10777710
int g_10777710;

// FUNCTION: GAME 0x100367c0
void GAM_100367c0() { g_1022540c = g_10225408 = 0; }

// FUNCTION: GAME 0x100367d0
int GAM_100367d0()
{
    if (!g_10777710) {
        switch (g_10225410) {
        case 1:
            break;
        default:
            return 0;
        }
    }
    return 1;
}

// FUNCTION: GAME 0x10041d20
float c_GAM_vec::Dot(float a, float b, float c)
{
    float r = c * z;
    r += b * y;
    r += a * x;
    return r;
}

// FUNCTION: GAME 0x10042570
void c_GAM_tree::SetPos(float x, float y, float z)
{
    m_xf->m_pos[0] = x;
    m_xf->m_pos[1] = y;
    m_xf->m_pos[2] = z;
    m_64 |= 4;
}

// FUNCTION: GAME 0x100425a0
void c_GAM_tree::SetRot(float x, float y, float z)
{
    m_xf->m_rot[0] = x;
    m_xf->m_rot[1] = y;
    m_xf->m_rot[2] = z;
    m_64 |= 4;
}

// FUNCTION: GAME 0x100425d0
void c_GAM_tree::SetScale(float x, float y, float z)
{
    m_xf->m_scale[0] = x;
    m_xf->m_scale[1] = y;
    m_xf->m_scale[2] = z;
    m_64 |= 0xc;
}

// FUNCTION: GAME 0x10043af0
c_GAM_mat44 &c_GAM_mat44::Copy(const c_GAM_mat44 &o)
{
    *this = o;
    return *this;
}

struct s_GAM_tree58 {
    s_GAM_tree58 *m_parent;         // +0x00
    unsigned char _04[0x54];
    unsigned int m_58;              // +0x58
    unsigned char _5c[0x3c];
    int m_98;                       // +0x98
};

// FUNCTION: GAME 0x1004a260
int GAM_Tree58Find(s_GAM_tree58 *p)
{
    do {
        if (p->m_58 & 8)
            return p->m_98;
        p = p->m_parent;
    } while (p);
    return -1;
}

// GLOBAL: GAME 0x106a1fd8
int g_106a1fd8;
// GLOBAL: GAME 0x106a1e84
HWND g_106a1e84;

// FUNCTION: GAME 0x10058160
void GAM_10058160()
{
    if (g_106a1fd8 == 10)
        SendMessageA(g_106a1e84, 0x46f, 0, 0);
}

// GLOBAL: GAME 0x106a1fa8
int g_106a1fa8[12];

// FUNCTION: GAME 0x1005b200
int GAM_1005b200(int v)
{
    for (int *p = g_106a1fa8; p < g_106a1fa8 + 12; p++)
        if (*p == v)
            return 1;
    return 0;
}

// GLOBAL: GAME 0x1039570c
HWND g_1039570c;

// FUNCTION: GAME 0x1005baf0
void GAM_1005baf0(int a, LPARAM b)
{
    if (g_1039570c)
        SendMessageA(g_1039570c, 0x402, a + 0x9d08, b);
}

extern struct s_NOD *g_1022fc90;

// FUNCTION: GAME 0x10079b80
void GAM_BuildOct() { COL_BuildOCT_from_NOD_1(g_1022fc90); }

class c_GAM_stub4 {
public:
    int Func_10079c80(int a, int b, int c, int d);  // 0x10079c80
};

// FUNCTION: GAME 0x10079c80
int c_GAM_stub4::Func_10079c80(int a, int b, int c, int d) { return 0; }

// FUNCTION: GAME 0x100a0af0
void GAM_Nop_100a0af0() {}

// FUNCTION: GAME 0x100a7ba0
void GAM_Nop_100a7ba0() {}

// FUNCTION: GAME 0x100c4a20
void GAM_Nop_100c4a20() {}

// FUNCTION: GAME 0x100c4a30
void GAM_Nop_100c4a30() {}

// FUNCTION: GAME 0x100c4a40
void GAM_Nop_100c4a40() {}

// FUNCTION: GAME 0x100c4a80
void GAM_Nop_100c4a80() {}

// FUNCTION: GAME 0x100c84c0
void GAM_Nop_100c84c0() {}

// FUNCTION: GAME 0x100d1310
void GAM_Nop_100d1310() {}

// FUNCTION: GAME 0x100d17c0
void __stdcall GAM_Nop_100d17c0(int, int, int) {}

// FUNCTION: GAME 0x100d3e90
void GAM_Nop_100d3e90() {}

// FUNCTION: GAME 0x100d3ea0
void GAM_Nop_100d3ea0() {}

// FUNCTION: GAME 0x100d3ed0
void GAM_Nop_100d3ed0() {}

// FUNCTION: GAME 0x100d5e40
void GAM_Nop_100d5e40() {}

// FUNCTION: GAME 0x100d61d0
void GAM_Nop_100d61d0() {}

// FUNCTION: GAME 0x100dba40
void GAM_Nop_100dba40() {}

// FUNCTION: GAME 0x101126f0
void GAM_Nop_101126f0() {}

// FUNCTION: GAME 0x10112720
void GAM_Nop_10112720() {}

// FUNCTION: GAME 0x101289b0
void GAM_Nop_101289b0() {}

// FUNCTION: GAME 0x101289c0
void GAM_Nop_101289c0() {}

// FUNCTION: GAME 0x101289e0
void GAM_Nop_101289e0() {}

// FUNCTION: GAME 0x101289f0
void GAM_Nop_101289f0() {}

// FUNCTION: GAME 0x10128a00
void GAM_Nop_10128a00() {}

// FUNCTION: GAME 0x10128a60
void GAM_Nop_10128a60() {}

// FUNCTION: GAME 0x10131400
void GAM_Nop_10131400() {}

// FUNCTION: GAME 0x1014aff0
void GAM_Nop_1014aff0() {}

// FUNCTION: GAME 0x1014b000
void GAM_Nop_1014b000() {}

// FUNCTION: GAME 0x1014b010
void GAM_Nop_1014b010() {}

// FUNCTION: GAME 0x1014b020
void GAM_Nop_1014b020() {}

// FUNCTION: GAME 0x1014b030
void GAM_Nop_1014b030() {}

// FUNCTION: GAME 0x1014b040
void GAM_Nop_1014b040() {}

// FUNCTION: GAME 0x1014b050
void GAM_Nop_1014b050() {}

// FUNCTION: GAME 0x1014b060
void GAM_Nop_1014b060() {}

// FUNCTION: GAME 0x1014b130
void GAM_Nop_1014b130() {}

// FUNCTION: GAME 0x10161c10
void GAM_Nop_10161c10() {}

// FUNCTION: GAME 0x1016bdc0
void __stdcall GAM_Nop_1016bdc0(int, int) {}

// FUNCTION: GAME 0x1016e8b0
void GAM_Nop_1016e8b0() {}

// FUNCTION: GAME 0x1016e8c0
void GAM_Nop_1016e8c0() {}

// FUNCTION: GAME 0x10187a20
void GAM_Nop_10187a20() {}

// FUNCTION: GAME 0x10187c20
void GAM_Nop_10187c20() {}

// FUNCTION: GAME 0x101c2960
void GAM_Nop_101c2960() {}

class c_GAM_list40 {
public:
    void *Cur();                                    // 0x10085f10

    unsigned char _000[0x14c];
    int m_14c;                      // +0x14c
    unsigned char *m_150;           // +0x150
    int m_154;                      // +0x154
};

// FUNCTION: GAME 0x10085f10
void *c_GAM_list40::Cur()
{
    if (!m_14c)
        return NULL;
    return m_150 + m_154 * 40;
}

// FUNCTION: GAME 0x10087b80
int c_GAM_tree::IsFlag8()
{
    c_GAM_tree *t = this;
    do {
        if (t->m_64 & 8)
            return 1;
        t = t->m_parent;
    } while (t);
    return 0;
}

class c_GAM_rec5 {
public:
    unsigned char *At(int i);                       // 0x10088030
};

// FUNCTION: GAME 0x10088030
unsigned char *c_GAM_rec5::At(int i) { return (unsigned char *)this + i * 5; }

int GAM_10089e40(s_NOD *root, int a, int b, int c); // 0x10089e40
void GAM_1008b9b0(s_NOD *root);                     // 0x1008b9b0
void GAM_1008bb20(s_NOD *root);                     // 0x1008bb20

// FUNCTION: GAME 0x10089f30
int GAM_10089f30(int a, int b, int c) { return GAM_10089e40(g_1022fc90, a, b, c); }

// FUNCTION: GAME 0x1008b990
void GAM_SndSwInit() { COM_SndSw_List_Init(g_1022fc90); }

// FUNCTION: GAME 0x1008b9a0
void GAM_SndSwRelease() { COM_SndSw_List_Release(); }

// FUNCTION: GAME 0x1008bb10
void GAM_1008bb10() { GAM_1008b9b0(g_1022fc90); }

// FUNCTION: GAME 0x1008bc00
void GAM_1008bc00()
{
    if (g_1022fc90)
        GAM_1008bb20(g_1022fc90);
}

// GLOBAL: GAME 0x10253264
HWND g_10253264;

// FUNCTION: GAME 0x10098960
void GAM_10098960(int a, char *s) { SendMessageA(g_10253264, 0x180, 0, (LPARAM)(s + 0x14)); }

struct s_GAM_a7aa0 {
    int Init();                                     // 0x100a7aa0

    int m_00;
    float m_04;
    float m_08;
    int m_0c;
    float m_10;
    float m_14;
};

// FUNCTION: GAME 0x100a7aa0
int s_GAM_a7aa0::Init()
{
    m_00 = 100;
    m_04 = 0.0f;
    m_0c = 100;
    m_08 = 1.0f;
    m_10 = 0.0f;
    m_14 = 1.0f;
    return 0;
}

class c_GAM_230280 {
public:
    void Func_100a49d0();                           // 0x100a49d0
};

// GLOBAL: GAME 0x10230280
c_GAM_230280 g_10230280;

// FUNCTION: GAME 0x100a7ad0
void GAM_100a7ad0() { g_10230280.Func_100a49d0(); }

// GLOBAL: GAME 0x10202f60
float g_10202f60;
// GLOBAL: GAME 0x10202f78
float g_10202f78;
// GLOBAL: GAME 0x106ad27c
float g_106ad27c;
// GLOBAL: GAME 0x106ad1b8
float g_106ad1b8;

// FUNCTION: GAME 0x100a7e20
void GAM_100a7e20() { g_106ad27c = g_10202f78 * g_10202f60; }

// FUNCTION: GAME 0x100a7e40
void GAM_100a7e40() { g_106ad1b8 = g_106ad27c * 3.0f; }

class c_GAM_anims {
public:
    int Load(int i, char *name);                    // 0x100b0fc0

    unsigned long _00[2];
    c_ske_stream *m_anims[1];       // +0x08
};

// FUNCTION: GAME 0x100b0fc0
int c_GAM_anims::Load(int i, char *name)
{
    c_ske_stream *s = SKE_LoadAnimData(name);
    m_anims[i] = s;
    return s != NULL;
}

// GLOBAL: GAME 0x10203074
float g_10203074;
// GLOBAL: GAME 0x102030b8
float g_102030b8;
// GLOBAL: GAME 0x106ad244
float g_106ad244;
// GLOBAL: GAME 0x106ad278
float g_106ad278;

// FUNCTION: GAME 0x100b1290
void GAM_100b1290()
{
    float t = g_102030b8 * (g_10203074 * g_10203074);
    g_106ad244 = (t + t) * 0.2f;
}

// FUNCTION: GAME 0x100b12c0
void GAM_100b12c0() { g_106ad278 = g_106ad244 * 9.424778f; }

// GLOBAL: GAME 0x1020338c
float g_1020338c;
// GLOBAL: GAME 0x102033d4
float g_102033d4;
// GLOBAL: GAME 0x106ac560
float g_106ac560;
// GLOBAL: GAME 0x106ad284
float g_106ad284;

// FUNCTION: GAME 0x100bec30
void GAM_100bec30()
{
    float t = g_102033d4 * (g_1020338c * g_1020338c);
    g_106ac560 = t + t;
}

// FUNCTION: GAME 0x100bec50
void GAM_100bec50() { g_106ad284 = g_106ac560 * 0.031415928f; }

// GLOBAL: GAME 0x106ad2a0
int g_106ad2a0;
// GLOBAL: GAME 0x106acec0
int g_106acec0;

int GAM_100c4180(int *tab, int a);                  // 0x100c4180

// FUNCTION: GAME 0x100c44c0
int GAM_100c44c0(int a)
{
    if (g_106ad2a0)
        return GAM_100c4180(&g_106acec0, a) == 0;
    return 0;
}

// GLOBAL: GAME 0x106b4540
int g_106b4540;
// GLOBAL: GAME 0x106b4544
int g_106b4544;

// FUNCTION: GAME 0x100c4a10
void GAM_100c4a10() { g_106b4540 = g_106b4544 = 0; }

struct s_GAM_106b4378 {
    unsigned char _00[0x64];
    float m_64;                     // +0x64
    unsigned char _68[0x120];
};

// GLOBAL: GAME 0x106b4378
s_GAM_106b4378 g_106b4378;

// FUNCTION: GAME 0x100c4a90
void GAM_100c4a90()
{
    memset(&g_106b4378, 0, sizeof(g_106b4378));
    g_106b4378.m_64 = 30.0f;
}

struct s_GAM_rec2c {
    unsigned char _00[0x2c];
};

// GLOBAL: GAME 0x106bf1a8
s_GAM_rec2c g_106bf1a8[1];

class c_GAM_recIdx {
public:
    s_GAM_rec2c *Get();                             // 0x100cb9e0

    unsigned long _00[2];
    int m_08;                       // +0x08
};

// FUNCTION: GAME 0x100cb9e0
s_GAM_rec2c *c_GAM_recIdx::Get() { return &g_106bf1a8[m_08]; }

// GLOBAL: GAME 0x102039a0
int g_102039a0;

// FUNCTION: GAME 0x100cc9c0
int GAM_NextId() { return g_102039a0++; }

// GLOBAL: GAME 0x1071bbac
int g_1071bbac;
// GLOBAL: GAME 0x1071bbd4
int g_1071bbd4;

void GAM_100e3cb0();                                // 0x100e3cb0

// FUNCTION: GAME 0x100e3e20
void GAM_100e3e20(int a, int id)
{
    if (g_1071bbac == id) {
        g_1071bbac = -1;
    }
    g_1071bbd4 &= ~1;
    GAM_100e3cb0();
}

class c_GAM_1071bad4 {
public:
    int Func_100110c0();                            // 0x100110c0
};

// GLOBAL: GAME 0x1071bbe4
int g_1071bbe4;
// GLOBAL: GAME 0x1071bbe0
int g_1071bbe0;
// GLOBAL: GAME 0x1071bad4
c_GAM_1071bad4 *g_1071bad4;

// FUNCTION: GAME 0x100e5da0
int GAM_100e5da0()
{
    if (!g_1071bbe4)
        return 0;
    if (!g_1071bbe0)
        return 1;
    return g_1071bad4->Func_100110c0();
}

struct s_GAM_conCmd {
    char *m_0;
    int m_4;
};
extern s_GAM_conCmd g_10205fa0[];
extern const s_GAM_conCmd g_101e8838;             // end mark of the table

// start-up code of the console command table: entry 67 is a copy of the end mark
// FUNCTION: GAME 0x100e6a20
void GAM_100e6a20() { g_10205fa0[67] = g_101e8838; }

class c_GAM_e6d40 {
public:
    void Func_100e6d40();                           // 0x100e6d40

    unsigned char _00[0x10];
    c_GAM_8sub m_10;                // +0x10
};

// FUNCTION: GAME 0x100e6d40
void c_GAM_e6d40::Func_100e6d40() { m_10.Func_10102610(); }

class c_GAM_ptrVec {
public:
    void Free();                                    // 0x100ea380
    void *Get(unsigned int i);                      // 0x100eaa30

    unsigned long _00[2];
    void **m_items;                 // +0x08
    unsigned long _0c;
    unsigned int m_count;           // +0x10
};

// FUNCTION: GAME 0x100ea380
void c_GAM_ptrVec::Free() { operator delete(m_items); }

// FUNCTION: GAME 0x100eaa30
void *c_GAM_ptrVec::Get(unsigned int i)
{
    if (i >= m_count)
        return NULL;
    return m_items[i];
}

class c_GAM_1071bbe8 {
public:
    ~c_GAM_1071bbe8();                              // 0x100e6b90
    void Func_100e6e10(int a);                      // 0x100e6e10
    void Func_100ea0f0(int a);                      // 0x100ea0f0

    int *m_00;
};

// GLOBAL: GAME 0x1071bbe8
c_GAM_1071bbe8 *g_1071bbe8;

// FUNCTION: GAME 0x100eacf0
void GAM_100eacf0(int a)
{
    if (g_1071bbe8)
        g_1071bbe8->Func_100e6e10(a);
}

// FUNCTION: GAME 0x100eacb0
void GAM_100eacb0()
{
    if (g_1071bbe8) {
        *g_1071bbe8->m_00 = 0;
        delete g_1071bbe8;
        g_1071bbe8 = NULL;
    }
}

class c_GAM_ee9d0 {
public:
    int Get34();                                    // 0x100ee9d0

    unsigned char _00[0x34];
    int m_34;                       // +0x34
};

// FUNCTION: GAME 0x100ee9d0
int c_GAM_ee9d0::Get34() { return m_34; }

class c_GAM_ddbb0 {
public:
    int Func_100ddbb0(int a, int c, int d, int e);  // 0x100ddbb0
    int Func_100ee310(int a, int c, int d, int e);  // 0x100ee310
    int Func_100effd0(int a, int b, int c, int d);  // 0x100effd0
};

// FUNCTION: GAME 0x100de1a0
int GAM_100de1a0(int a, c_GAM_ddbb0 *b, int c, int d, int e) { return b->Func_100ddbb0(a, c, d, e); }

// FUNCTION: GAME 0x100ee1d0
int GAM_100ee1d0(int a, c_GAM_ddbb0 *b, int c, int d, int e) { return b->Func_100ee310(a, c, d, e); }

// FUNCTION: GAME 0x100ee9e0
int GAM_100ee9e0(int a, int b, int c, int d, c_GAM_ddbb0 *e) { return e->Func_100effd0(a, b, c, d); }

class c_GAM_refD : public c_GAM_refObj {
public:
    virtual ~c_GAM_refD();                          // 0x100f7240
};

// FUNCTION: GAME 0x100f7240
c_GAM_refD::~c_GAM_refD() {}

class c_GAM_f7f30 {
public:
    void Func_100f7f30();                           // 0x100f7f30
};

// FUNCTION: GAME 0x100f7650
int GAM_100f7650(int a, c_GAM_f7f30 *b, int msg)
{
    int r = 0;
    if (msg == 0x701) {
        b->Func_100f7f30();
        r = 1;
    }
    return r;
}

struct s_GAM_1c8 {
    int v[0x72];
};

// GLOBAL: GAME 0x1071cbac
int g_1071cbac;
// GLOBAL: GAME 0x1071bd08
s_GAM_1c8 g_1071bd08;

// FUNCTION: GAME 0x100f9e50
int GAM_100f9e50(s_GAM_1c8 *out)
{
    if (!g_1071cbac)
        return 0;
    *out = g_1071bd08;
    return 1;
}

class c_GAM_refE : public c_GAM_refObj {
public:
    virtual ~c_GAM_refE();                          // 0x10103480
};

// FUNCTION: GAME 0x10103480
c_GAM_refE::~c_GAM_refE() {}

class c_GAM_refF : public c_GAM_refObj {
public:
    virtual ~c_GAM_refF();                          // 0x10105ec0
};

// FUNCTION: GAME 0x10105ec0
c_GAM_refF::~c_GAM_refF() {}

// FUNCTION: GAME 0x100018c0
void c_GAM_node::Func_100018c0()
{
    int r = Func_100027c0(0x23, this, 0);
    if (!r && m_owner)
        m_owner->Notify(0x23, (c_GAM_node *)m_dc, r, r);
}

// FUNCTION: GAME 0x10002520
int c_GAM_node::Forward(int code, int a, int b, int c)
{
    if (!m_owner)
        return 0;
    return m_owner->Notify(code, (c_GAM_node *)a, b, c);
}

// FUNCTION: GAME 0x10002620
void c_GAM_node::Func_10002620(int a)
{
    if (m_cc && a && m_owner)
        m_owner->Notify(0x2c, (c_GAM_node *)a, 0, 0);
}

// FUNCTION: GAME 0x10002710
c_GAM_nodeOwner *c_GAM_node::GetOwnerRef()
{
    c_GAM_nodeOwner *p;
    if (m_owner) {
        m_owner->Notify(0x2d, (c_GAM_node *)&p, 0, 0);
        if (p)
            p->AddRef();
        return p;
    }
    return NULL;
}

// FUNCTION: GAME 0x10002b40
int c_GAM_node::SetSlot2(unsigned int i, int v)
{
    if (i >= 9)
        return 7;
    if (m_slots2[i] != v) {
        m_slots2[i] = v;
        m_flags |= 0x10;
    }
    return 0;
}

// FUNCTION: GAME 0x10002b70
int c_GAM_node::SetSlot3(unsigned int i, int v)
{
    if (i >= 9)
        return 7;
    if (m_slots3[i] != v) {
        m_slots3[i] = v;
        m_flags |= 0x10;
    }
    return 0;
}

struct s_GAM_info3 {
    int a, b, c;
};

class c_GAM_info {
public:
    int GetInfo(s_GAM_info3 *out);                  // 0x10004390

    unsigned char _00[0x100];
    int *m_100;                     // +0x100
    int m_104;                      // +0x104
    int m_108;                      // +0x108
};

// FUNCTION: GAME 0x10004390
int c_GAM_info::GetInfo(s_GAM_info3 *out)
{
    if (out) {
        out->a = *m_100;
        out->c = m_104;
        out->b = m_108;
    }
    return 0;
}

// FUNCTION: GAME 0x10004a60
int GAM_PtInRect(const int *r, int x, int y)
{
    if (x >= r[0] && x < r[2] && y >= r[1] && y < r[3])
        return 1;
    return 0;
}

// FUNCTION: GAME 0x10001cd0
void c_GAM_node::Func_10001cd0()
{
    if (!(m_flags & 0x400)) {
        m_flags |= 0x400;
        V7(9, 0, 0, 0);
        Func_100027c0(9, 0, 0);
    }
}

// FUNCTION: GAME 0x10002900
void c_GAM_node::Func_10002900()
{
    if (m_flags & 4) {
        if (m_owner)
            m_owner->Notify(0x13, this, 0, 0);
        m_flags &= ~4;
        V9(0xc0, 0, 0);
        m_flags |= 0x10;
    }
}

// FUNCTION: GAME 0x10002ae0
void c_GAM_node::Func_10002ae0()
{
    if ((m_flags & 0x100) && (m_flags & 8)) {
        m_flags &= ~8;
        if (m_e0)
            m_e0->Func_10002ae0();
        V9(0x16, 0, 0);
        m_flags |= 0x10;
    }
}

// FUNCTION: GAME 0x1000a6c0
void c_GAM_nodeEx::Func_1000a6c0(unsigned int a)
{
    if (!a)
        a = 0x11;
    if ((a & 1) && (a & 2))
        a = 0x20;
    if ((a & 4) && (a & 8))
        a = 0x10;
    m_f4 = a;
    Func_1000a750();
}

int GAM_100896b0x(unsigned long magic, const void *p); // 0x100896b0

// GLOBAL: GAME 0x101fa250
extern const char g_guibTag[];

// FUNCTION: GAME 0x10004a00
int GAM_GuibInit()
{
    if (g_1021e8f8 != 0)
        return 1;
    int v = GAM_100896b0x(0x12341234, g_guibTag);
    int r = v;
    if (!r)
        g_1021e8f8 = 1;
    return 0;
    return r;
}

struct s_GAM_rect4 {
    int a, b, c, d;
};

class c_GAM_5a60 {
public:
    int Func_10005a60(s_GAM_rect4 *r);              // 0x10005a60
    int Func_10005b00(int a, int b, int c, int d);  // 0x10005b00
};

// FUNCTION: GAME 0x10005b00
int c_GAM_5a60::Func_10005b00(int a, int b, int c, int d)
{
    s_GAM_rect4 r;
    r.a = a;
    r.b = b;
    r.c = c;
    r.d = d;
    return Func_10005a60(&r);
}

class c_GAM_bitmap {
public:
    void SetPixel(int x, int y, unsigned int v);    // 0x10006820
    unsigned int GetPixel(int x, int y);            // 0x10006850
    void Blit(c_GAM_bitmap *src, int a1, int a2, int a3, int a4, int a5, int a6); // 0x10005770
    void BlitMasked(c_GAM_bitmap *src, int a1, int a2, int a3, int a4, int a5, int a6); // 0x100057c0
    void Func_10005820(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9); // 0x10005820

    unsigned char _00[0x10];
    unsigned int *m_bits;           // +0x10
    unsigned long _14;
    int m_w;                        // +0x18
    int m_h;                        // +0x1c
};

// FUNCTION: GAME 0x10006820
void c_GAM_bitmap::SetPixel(int x, int y, unsigned int v)
{
    if (x < m_w && x >= 0 && y < m_h && y >= 0)
        m_bits[y * m_w + x] = v;
}

// FUNCTION: GAME 0x10006850
unsigned int c_GAM_bitmap::GetPixel(int x, int y)
{
    if (x < m_w && x >= 0 && y < m_h && y >= 0)
        return m_bits[y * m_w + x];
    return 0xff000000;
}

struct s_GAM_heapObj {
    unsigned char _00[0x14];
    void *m_14;                     // +0x14
};

// FUNCTION: GAME 0x1000b790
int GAM_FreeHeapObj(int unused, s_GAM_heapObj *p)
{
    if (p->m_14) {
        HeapFree(g_heap, 0, p->m_14);
        p->m_14 = NULL;
    }
    if (p)
        HeapFree(g_heap, 0, p);
    return 1;
}

class c_GAM_c210 {
public:
    int Set118(int v);                              // 0x1000c210
    int SetPos(int v);                              // 0x1000c4c0
    int GetSel(unsigned int *a, unsigned int *b);   // 0x1000c5c0

    unsigned char _00[0x104];
    int m_104;                      // +0x104
    int m_108;                      // +0x108
    unsigned int m_10c;             // +0x10c
    unsigned int m_110;             // +0x110
    unsigned long _114;
    int m_118;                      // +0x118
    int m_11c;                      // +0x11c
    int m_120;                      // +0x120
    int m_124;                      // +0x124
};

int GAM_10023a30();                                 // 0x10023a30

// FUNCTION: GAME 0x1000c4c0
int c_GAM_c210::SetPos(int v)
{
    if (v <= m_104 && v >= 0) {
        m_108 = v;
        m_120 = GAM_10023a30();
        m_11c = m_118 != 2;
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x1000c5c0
int c_GAM_c210::GetSel(unsigned int *a, unsigned int *b)
{
    unsigned int s = m_10c;
    unsigned int e = m_110;
    if (s == e && !s)
        return 0;
    if (*a < *b) {
        *a = s;
        *b = m_110;
    } else {
        *a = e;
        *b = m_10c;
    }
    return 1;
}

// FUNCTION: GAME 0x1000c210
int c_GAM_c210::Set118(int v)
{
    int old = m_118;
    if (v == 2) {
        m_11c = 0;
        m_124 = 0;
    }
    m_118 = v;
    return old;
}

struct s_GAM_apiTarget {
    unsigned char _00[0xc];
    c_GAM_node *m_0c;               // +0x0c
    unsigned char _10[0x8];
    c_GAM_inner *m_18;              // +0x18
};

struct s_GAM_apiEnt {
    int m_type;                     // +0x00
    s_GAM_apiTarget *m_04;          // +0x04
};

inline s_GAM_apiEnt *c_GAM_apiInner::Ent(unsigned int i, int type)
{
    s_GAM_apiEnt *e = m_ents[i];
    if (e && i < m_numEnts && e->m_type == type)
        return e;
    return NULL;
}

static __forceinline int EntCall(s_GAM_apiEnt *e, int c)
{
    if (e) {
        s_GAM_apiTarget *t = e->m_04;
        return t->m_18->Func_1000ede0(c);
    }
    return 0;
}

// FUNCTION: GAME 0x1001e6d0
int GAM_API_1001e6d0(c_GAM_apiNode *p, unsigned int i, int c)
{
    return EntCall(p->m_f8->Ent(i, 4), c);
}

// STUB: GAME 0x1001e7f0 eax/ecx register swap (same as 1001e6d0 family)
int GAM_API_1001e7f0(c_GAM_apiNode *p, unsigned int i, int v)
{
    s_GAM_apiEnt *e = p->m_f8->Ent(i, 4);
    if (e) {
        c_GAM_inner *in = e->m_04->m_18;
        in->m_108 = v;
        ((c_GAM_node *)in)->MarkDirty();
        return 1;
    }
    return 0;
}

static __forceinline int EntGetF4(s_GAM_apiEnt *e)
{
    if (e) {
        s_GAM_apiTarget *t = e->m_04;
        return ((c_GAM_misc *)t->m_18)->GetF4();
    }
    return 0;
}

// FUNCTION: GAME 0x1001e760
int GAM_API_1001e760(c_GAM_apiNode *p, unsigned int i)
{
    return EntGetF4(p->m_f8->Ent(i, 4));
}

static __forceinline int EntAddText(s_GAM_apiEnt *e, int c)
{
    if (e && c) {
        s_GAM_apiTarget *t = e->m_04;
        return t->m_18->Func_1000e5b0(c);
    }
    return 0;
}

// FUNCTION: GAME 0x1001e600
int GAM_API_1001e600(c_GAM_apiNode *p, unsigned int i, int c)
{
    return EntAddText(p->m_f8->Ent(i, 4), c);
}

class c_GAM_wnd {
public:
    int Func_10010730(int a, int b, int c, int d);  // 0x10010730
};

// GLOBAL: GAME 0x1021e900
c_GAM_wnd *g_1021e900;

// FUNCTION: GAME 0x1000fd60
LRESULT __stdcall GAM_WndProc(int a, int b, int c, int d)
{
    if (g_1021e900)
        return g_1021e900->Func_10010730(a, b, c, d);
    MessageBoxA(NULL, "Neni komu volat obsluhu window procedury", "Fsecko fpici", 0);
    return 0;
}

class c_GAM_10cf0 {
public:
    void Func_10010cf0(int a, int b, int c, int d); // 0x10010cf0

    unsigned char _00[0x11c];
    c_GAM_node *m_11c;              // +0x11c
};

// FUNCTION: GAME 0x10010cf0
void c_GAM_10cf0::Func_10010cf0(int a, int b, int c, int d)
{
    if (a != 10 && a != 9) {
        if (m_11c)
            m_11c->Func_10001d00();
        m_11c = NULL;
    }
}

struct s_GAM_tab12 {
    int a, b, c;
};

// GLOBAL: GAME 0x1021e90c
s_GAM_tab12 g_1021e90c[1001];

// FUNCTION: GAME 0x10012ff0
int GAM_10012ff0(unsigned int i)
{
    if (i > 1000)
        i = 1000;
    if (!g_1021e90c[i].a)
        i = 1000;
    return g_1021e90c[i].a;
}

class c_GAM_sized {
public:
    void Func_100030a0(int w, int h);               // 0x100030a0
    void Func_10013c10();                           // 0x10013c10
    void SetSize(int w, int h);                     // 0x10013a70

    unsigned char _00[0x14];
    int m_w;                        // +0x14
    int m_h;                        // +0x18
};

// FUNCTION: GAME 0x10013a70
void c_GAM_sized::SetSize(int w, int h)
{
    if (w != m_w || h != m_h) {
        Func_100030a0(w, h);
        Func_10013c10();
    }
}

struct s_GAM_ent16 {
    int a;
    unsigned char _04[0xc];
};

class c_GAM_ent16s {
public:
    int SwapA(unsigned int i, int v);               // 0x10017a70

    unsigned char _00[0x11c];
    s_GAM_ent16 *m_11c;             // +0x11c
    unsigned long _120;
    unsigned int m_124;             // +0x124
};

// FUNCTION: GAME 0x10017a70
int c_GAM_ent16s::SwapA(unsigned int i, int v)
{
    if (i >= m_124)
        return -1;
    s_GAM_ent16 *e = &m_11c[i];
    int old = e->a;
    e->a = v;
    return old;
}

int GAM_100c3880(int *tab, int a, int b, int c);    // 0x100c3880
int GAM_100c3cc0(int *tab, int a, int b, int c);    // 0x100c3cc0
int GAM_100c3de0(int *tab, int a, int c);           // 0x100c3de0

// FUNCTION: GAME 0x100c4430
int GAM_100c4430(int a, int b)
{
    if (g_106ad2a0)
        return GAM_100c3880(&g_106acec0, a, b, 0x7ff) == 0;
    return 0;
}

// FUNCTION: GAME 0x100c4460
int GAM_100c4460(int a, int b)
{
    if (g_106ad2a0)
        return GAM_100c3cc0(&g_106acec0, a, b, 0x7f0) == 0;
    return 0;
}

// FUNCTION: GAME 0x100c4490
int GAM_100c4490(int a)
{
    if (g_106ad2a0)
        return GAM_100c3de0(&g_106acec0, a, 0x7f0) == 0;
    return 0;
}

class c_GAM_PLAY_occ {
public:
    void AddOccHD(short v);                         // 0x100c6f40
    int HasOcc(short v);                            // 0x100c6fe0
    void RemOccHD(unsigned short v);                // 0x100c6f80

    unsigned int m_num;             // +0x00
    unsigned int m_max;             // +0x04
    short *m_data;                  // +0x08
};

// FUNCTION: GAME 0x100c6f40
void c_GAM_PLAY_occ::AddOccHD(short v)
{
    if (m_num == m_max) {
        if (m_max)
            COM_message("c_GAM_PLAY_side::AddOccHD failed");
        return;
    }
    m_data[m_num] = v;
    m_num++;
}

// FUNCTION: GAME 0x100c6fe0
int c_GAM_PLAY_occ::HasOcc(short v)
{
    for (unsigned int i = 0; i < m_num; i++)
        if (m_data[i] == v)
            return 1;
    return 0;
}

struct s_GAM_sav3 {
    void Extend();                                  // 0x100ce330

    unsigned char _00[0xc];
    int m_0c, m_10, m_14;
};

// FUNCTION: GAME 0x100ce330
void s_GAM_sav3::Extend()
{
    GAM_SAV_Extend(&m_0c, 4);
    GAM_SAV_Extend(&m_10, 4);
    GAM_SAV_Extend(&m_14, 4);
}

// GLOBAL: GAME 0x106ad6c8
int g_106ad6c8;

void GAM_100cf210(s_NOD *root, int a);              // 0x100cf210

// FUNCTION: GAME 0x100cf6d0
void GAM_100cf6d0()
{
    s_NOD *root = g_1022fc90;
    int saved = g_106ad6c8;
    g_106ad6c8 = 0;
    GAM_100cf210(root, 0);
    g_106ad6c8 = saved;
}

extern int g_10779294;
// GLOBAL: GAME 0x10777374
float g_10777374;

class c_GAM_770e58 {
public:
    void Func_1011e500(int a);                      // 0x1011e500
};

// GLOBAL: GAME 0x10770e58
c_GAM_770e58 g_10770e58;

struct s_GAM_d0230 {
    void Func_100d0230();                           // 0x100d0230

    unsigned char _00[0x80];
    float m_80;                     // +0x80
};

// FUNCTION: GAME 0x100d0230
void s_GAM_d0230::Func_100d0230()
{
    m_80 = 0.0f;
    if (!g_10779294) {
        g_10777374 = 0.0f;
    }
    g_10770e58.Func_1011e500(0);
}

class c_GAM_refG : public c_GAM_refObj {
public:
    virtual ~c_GAM_refG();                          // 0x100e3a00

    unsigned char _pad[0x174 - sizeof(c_GAM_refObj)];
    void *m_174;                    // +0x174
};

// FUNCTION: GAME 0x100e3a00
c_GAM_refG::~c_GAM_refG()
{
    if (m_174)
        HeapFree(g_heap, 0, m_174);
}

struct s_GAM_xf7 {
    int m_00, m_04, m_08;
    int m_0c;
    unsigned char _10[8];
    float m_18;
};

// FUNCTION: GAME 0x100e4250
int GAM_100e4250(unsigned char flags, int a, int b, s_GAM_xf7 *out)
{
    if (flags & 8)
        out->m_18 = 1.0f;
    if (flags & 2)
        out->m_0c = 0;
    if (flags & 1) {
        out->m_00 = 0;
        out->m_04 = 0;
        out->m_08 = 0;
    }
    return 1;
}


int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src); // 0x10023950
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0

// FUNCTION: GAME 0x10003d00
c_GAM_flag01::c_GAM_flag01(const unsigned short *s)
{
    m_04 = 1;
    m_00 = (unsigned short *)HeapAlloc(g_heap, 0, GAM_wcslen(s) * 2 + 2);
    if (m_00)
        GAM_WcsCpy(m_00, s);
}

// FUNCTION: GAME 0x10003d50
c_GAM_flag01::c_GAM_flag01(const char *s)
{
    m_04 = 1;
    m_00 = (unsigned short *)HeapAlloc(g_heap, 0, GAM_StrLen(s) * 2 + 2);
    if (m_00)
        GAM_StrToWcs(m_00, s);
}

// FUNCTION: GAME 0x10003da0
c_GAM_flag01::c_GAM_flag01(const c_GAM_flag01 &o)
{
    m_04 = 1;
    m_00 = (unsigned short *)HeapAlloc(g_heap, 0, GAM_wcslen(o.m_00) * 2 + 2);
    if (m_00)
        GAM_WcsCpy(m_00, o.m_00);
}

// FUNCTION: GAME 0x10003e10
c_GAM_flag01 &c_GAM_flag01::operator=(const char *s)
{
    if (m_00) {
        HeapFree(g_heap, 0, m_00);
        m_00 = NULL;
    }
    m_00 = (unsigned short *)HeapAlloc(g_heap, 0, GAM_StrLen(s) * 2 + 2);
    if (m_00)
        GAM_StrToWcs(m_00, s);
    return *this;
}

// FUNCTION: GAME 0x10003e70
c_GAM_flag01 &c_GAM_flag01::operator=(const unsigned short *s)
{
    if (m_00) {
        HeapFree(g_heap, 0, m_00);
        m_00 = NULL;
    }
    m_00 = (unsigned short *)HeapAlloc(g_heap, 0, GAM_wcslen(s) * 2 + 2);
    if (m_00)
        GAM_WcsCpy(m_00, s);
    return *this;
}

// FUNCTION: GAME 0x10003ed0
c_GAM_flag01 &c_GAM_flag01::operator=(const c_GAM_flag01 &o)
{
    if (this != &o) {
        if (m_00) {
            HeapFree(g_heap, 0, m_00);
            m_00 = NULL;
        }
        m_00 = (unsigned short *)HeapAlloc(g_heap, 0, GAM_wcslen(o.m_00) * 2 + 2);
        if (m_00)
            GAM_WcsCpy(m_00, o.m_00);
    }
    return *this;
}

void GAM_10004b00(unsigned int *sb, int sw, int sh, int a1, int a2, unsigned int *db, int dw, int dh, int a3, int a4, int a5, int a6); // 0x10004b00
void GAM_10004c70(unsigned int *sb, int sw, int sh, int a1, int a2, unsigned int *db, int dw, int dh, int a3, int a4, int a5, int a6); // 0x10004c70

// FUNCTION: GAME 0x10005770
void c_GAM_bitmap::Blit(c_GAM_bitmap *src, int a1, int a2, int a3, int a4, int a5, int a6)
{
    GAM_10004b00(src->m_bits, src->m_w, src->m_h, a1, a2, m_bits, m_w, m_h, a3, a4, a5, a6);
}

// FUNCTION: GAME 0x100057c0
void c_GAM_bitmap::BlitMasked(c_GAM_bitmap *src, int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (m_w >= 1 && m_h >= 1)
        GAM_10004c70(src->m_bits, src->m_w, src->m_h, a1, a2, m_bits, m_w, m_h, a3, a4, a5, a6);
}

// FUNCTION: GAME 0x10005820
void c_GAM_bitmap::Func_10005820(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9)
{
    GAM_10004b00(m_bits, m_w, m_h, p1, p2, (unsigned int *)p3, p4, p5, p6, p7, p8, p9);
}

class c_GAM_twoVal : public c_GAM_node {
public:
    unsigned char _e4[0xc];
    int m_f0;                       // +0xf0
    int m_f4;                       // +0xf4
    int m_f8;                       // +0xf8
    int m_fc;                       // +0xfc
};

// FUNCTION: GAME 0x10003f50
int GAM_TwoValMsg(int id, c_GAM_twoVal *n, unsigned int msg, int v)
{
    int r = 0;
    if (msg >= 0x401 && msg <= 0x402) {
        if (id == n->m_f0) {
            n->m_f8 = v;
            n->MarkDirty();
            r = 1;
        }
        if (id == n->m_f4) {
            n->m_fc = v;
            n->MarkDirty();
            r = 1;
        }
    }
    return r;
}

int GAM_WcsToStr(char *dst, const unsigned short *src); // 0x100239f0

class c_GAM_textNode : public c_GAM_node {
public:
    int GetText(char *buf, unsigned int n);         // 0x1000c450

    unsigned char _e4[0xc];
    unsigned short *m_f0;           // +0xf0
};

// FUNCTION: GAME 0x1000c450
int c_GAM_textNode::GetText(char *buf, unsigned int n)
{
    int len = GAM_wcslen(m_f0);
    if ((unsigned int)(len + 1) > n) {
        buf[0] = 0;
        return 0;
    }
    GAM_WcsToStr(buf, m_f0);
    return len;
}

class c_GAM_rowList {
public:
    int SetRowHidden(unsigned int i, int show);     // 0x1000dfa0

    unsigned char _00[0x120];
    unsigned int **m_rows;          // +0x120
    unsigned char _124[0x4];
    unsigned int m_numRows;         // +0x128
};

// FUNCTION: GAME 0x1000dfa0
int c_GAM_rowList::SetRowHidden(unsigned int i, int show)
{
    if (i >= m_numRows)
        return 0;
    if (show) {
        *m_rows[i] &= ~2;
        return 1;
    }
    *m_rows[i] |= 2;
    return 1;
}

class c_GAM_valNode : public c_GAM_node {
public:
    unsigned char _e4[0x1c];
    int m_100;                      // +0x100
};

// FUNCTION: GAME 0x1000f4f0
int GAM_ValNodeMsg(int id, c_GAM_valNode *n, unsigned int msg, int v)
{
    switch (msg) {
    case 0x402:
        n->m_100 = v;
        n->MarkDirty();
        return 1;
    case 0x401:
        n->m_100 = v;
        n->MarkDirty();
        break;
    }
    return 1;
}

class c_GAM_rangeNode : public c_GAM_nodeEx {
public:
    int Func_1000fa70(int a, int b, int c);         // 0x1000fa70
    int Handle(unsigned int a, int b, int c);       // 0x1000f530
};

static __forceinline bool RangeMiss(c_GAM_rangeNode *self, unsigned int a, int b, int c)
{
    return a < 0x10 || a > 0x11 || !self->Func_1000fa70(a, b, c);
}

// FUNCTION: GAME 0x1000f530
int c_GAM_rangeNode::Handle(unsigned int a, int b, int c)
{
    if (RangeMiss(this, a, b, c))
        return Func_10001b70(a, b, c);
    return 1;
}

class c_GAM_wndObj {
public:
    LRESULT Proc(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x10010250
};

// FUNCTION: GAME 0x10010200
LRESULT __stdcall GAM_WndProc(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    c_GAM_wndObj *p = (c_GAM_wndObj *)GetWindowLongA(h, GWL_USERDATA);
    if (p) {
        LRESULT r = p->Proc(h, msg, w, l);
        if (r)
            return r;
    }
    return DefWindowProcA(h, msg, w, l);
}

class c_GAM_btn4 : public c_GAM_node {
public:
    unsigned char _e4[0x18];
    int m_ids[4];                   // +0xfc
};

// GLOBAL: GAME 0x101fa484
extern c_GAM_node *g_101fa484[4];

// FUNCTION: GAME 0x100126b0
int GAM_Btn4Msg(int id, c_GAM_btn4 *n, int msg)
{
    int r = 0;
    switch (msg) {
    case 0x101:
        for (unsigned int i = 0; i < 4; i++) {
            if (id == n->m_ids[i]) {
                n->Func_100027c0(0x500000, g_101fa484[i], 0);
                n->V6();
                r = 1;
                break;
            }
        }
        break;
    }
    return r;
}

// FUNCTION: GAME 0x100c6f80
void c_GAM_PLAY_occ::RemOccHD(unsigned short v)
{
    for (unsigned int i = 0; i < m_num; i++) {
        if (m_data[i] == (short)v) {
            m_data[i] = m_data[--m_num];
            return;
        }
    }
    if (m_max)
        COM_message("c_GAM_PLAY_side::RemOccHD failed 2 %d (hds: %d)", v, m_num);
}

class c_GAM_PLAY_member {
public:
    char *GetName();                                // 0x10181500

    unsigned char _00[0x8];
    int m_08;                       // +0x08
    int m_0c;                       // +0x0c
    int m_10;                       // +0x10
};

class c_GAM_PLAY_group {
public:
    void AddPl(c_GAM_PLAY_member *p);               // 0x100c7660
    void RemPl(c_GAM_PLAY_member *p);               // 0x100c76c0

    unsigned char _00[0x8];
    unsigned int m_max;             // +0x08
    unsigned int m_num;             // +0x0c
    c_GAM_PLAY_member **m_pl;       // +0x10
};

// FUNCTION: GAME 0x100c7660
void c_GAM_PLAY_group::AddPl(c_GAM_PLAY_member *p)
{
    if (m_num < m_max) {
        m_pl[m_num] = p;
        m_num++;
    } else {
        int c = p->m_10;
        int b = p->m_0c;
        int a = p->m_08;
        COM_message("c_GAM_PLAY_group::AddPl failed: %s [%d/%d/%d]  max is %d",
                    p->GetName(), a, b, c, m_max);
        LG(1, "c_GAM_PLAY_group::AddPl");
    }
}

// FUNCTION: GAME 0x100c76c0
void c_GAM_PLAY_group::RemPl(c_GAM_PLAY_member *p)
{
    for (unsigned int i = 0; i < m_num; i++) {
        if (m_pl[i] == p) {
            m_num--;
            m_pl[i] = m_pl[m_num];
            return;
        }
    }
    COM_message("c_GAM_PLAY_group::RemPl failed");
}

class c_GAM_skeScene {
public:
    void Release();                                 // 0x100b1110

    s_NOD *m_nod;                   // +0x00
    int m_04;                       // +0x04
    c_ske_stream *m_anims[20];      // +0x08
};

// FUNCTION: GAME 0x100b1110
void c_GAM_skeScene::Release()
{
    for (int i = 0; i < 20; i++) {
        if (m_anims[i]) {
            ISKE_Release_c_AnimData(m_anims[i]);
            m_anims[i] = NULL;
        }
    }
    if (m_nod) {
        XBES_Remove_Scene(m_nod);
        BES_ReleaseNOD(m_nod);
        m_nod = NULL;
        m_04 = 0;
    }
}

// GLOBAL: GAME 0x1071bbd0
int g_1071bbd0;

// FUNCTION: GAME 0x100e3c60
void GAM_MusicPause(int resume)
{
    if (!g_1071bbd0)
        return;
    if (!resume) {
        if (g_1071bbd4 & 0x40) {
            if (g_1071bbd4 & 1)
                SNDS_Music_StopFade(g_1071bbac, 2000);
            g_1071bbd4 &= ~0x40;
        }
    } else if (!(g_1071bbd4 & 0x40)) {
        g_1071bbd4 |= 0x40;
    }
}

// GLOBAL: GAME 0x1071bbd8
int g_1071bbd8;
// GLOBAL: GAME 0x1071bbcc
void *g_1071bbcc;

void GAM_101022a0();                                // 0x101022a0
void GAM_100896b0(int magic);                       // 0x100896b0

// FUNCTION: GAME 0x100e4390
void GAM_100e4390()
{
    if (g_1071bbd8) {
        GAM_101022a0();
        if (g_1071bbcc) {
            HeapFree(g_heap, 0, g_1071bbcc);
            g_1071bbcc = NULL;
        }
        GAM_100896b0(0x66112233);
        g_1071bbd8 = 0;
    }
}

struct s_GAM_lig88 {
    int m[9];
    int m_fog[13];                  // +0x24
};

// GLOBAL: GAME 0x106a5240
s_GAM_lig88 g_sceneLig;

class c_GAM_ligBlend {
public:
    void Set(const s_GAM_lig88 *l, float t);        // 0x100dc5d0

    int m_00;                       // +0x00
    float m_04;                     // +0x04
    s_GAM_lig88 m_from;             // +0x08
    s_GAM_lig88 m_to;               // +0x60
};

// FUNCTION: GAME 0x100dc5d0
void c_GAM_ligBlend::Set(const s_GAM_lig88 *l, float t)
{
    if (t <= 0.0f) {
        g_sceneLig = *l;
        return;
    }
    m_from = g_sceneLig;
    m_to = *l;
    m_00 = 0;
    m_04 = t;
}

class c_GAM_ligPending {
public:
    void Apply();                                   // 0x100dc470

    unsigned char _00[0xb8];
    int m_pending;                  // +0xb8
    s_GAM_lig88 m_lig;              // +0xbc
};

// FUNCTION: GAME 0x100dc470
void c_GAM_ligPending::Apply()
{
    if (m_pending) {
        g_sceneLig = m_lig;
        COM_REN_SetSceneLighting((s_lig_scene_lighting *)&g_sceneLig);
        COM_REN_SetSceneLightFog((s_COM_SceneLightFog *)g_sceneLig.m_fog);
        m_pending = 0;
    }
}

class c_GAM_okNode : public c_GAM_node {
public:
    unsigned char _e4[0x28];
    int m_10c;                      // +0x10c
    int m_110;                      // +0x110
    unsigned char _114[0xcc];
    char *m_1e0;                    // +0x1e0
    int *m_1e4;                     // +0x1e4
    char **m_1e8;                   // +0x1e8
};

// FUNCTION: GAME 0x100e0ee0
int GAM_OkNodeMsg(int id, c_GAM_okNode *n, int msg)
{
    int r = 0;
    if (msg == 0x101) {
        if (id == n->m_110) {
            n->V6();
            r = 1;
        }
        if (id == n->m_10c) {
            *n->m_1e8 = n->m_1e0 + 0x8c;
            *n->m_1e4 = 13;
            r = 1;
        }
    }
    return r;
}

// FUNCTION: GAME 0x100e6920
void GAM_SetMusicName(const char *s)
{
    if (g_1071bbd8) {
        if (g_1071bbcc) {
            HeapFree(g_heap, 0, g_1071bbcc);
            g_1071bbcc = NULL;
        }
        g_1071bbcc = HeapAlloc(g_heap, 0, GAM_StrLen(s) * 2 + 2);
        GAM_StrToWcs((unsigned short *)g_1071bbcc, s);
    }
}

class c_GAM_scrollBar {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void SetRange(int n, int a);
    void Func_10003010(int *a, int *b);             // 0x10003010
};

class c_GAM_listBox {
public:
    void Func_100030a0(int w, int h);               // 0x100030a0
    void Resize(int w, int h);                      // 0x10018dd0

    unsigned char _00[0x14];
    int m_14;                       // +0x14
    unsigned char _18[0x11c];
    c_GAM_scrollBar *m_134;         // +0x134
};

// FUNCTION: GAME 0x10018dd0
void c_GAM_listBox::Resize(int w, int h)
{
    Func_100030a0(w, h);
    m_134->Func_10003010(&h, &w);
    m_134->SetRange(m_14 - h + 1, 0);
}

class c_GAM_canvas {
public:
    void Line(int x0, int y0, int x1, int y1);      // 0x10006400
    void FrameRect(const RECT *r);                  // 0x10005b40
};

// FUNCTION: GAME 0x10005b40
void c_GAM_canvas::FrameRect(const RECT *r)
{
    Line(r->left, r->top, r->right - 1, r->top);
    Line(r->right - 1, r->top, r->right - 1, r->bottom - 1);
    Line(r->right - 1, r->bottom - 1, r->left, r->bottom - 1);
    Line(r->left, r->bottom - 1, r->left, r->top);
}

class c_GAM_btn {
public:
    unsigned char Func_10017ed0();                  // 0x10017ed0
};

int GAM_1000ae50(c_GAM_btn *p, int a, int msg, int b, int c); // 0x1000ae50

// FUNCTION: GAME 0x1000afe0
int GAM_1000afe0(c_GAM_btn *p, int a, int msg, int b, int c)
{
    if (msg == 0x804 && b == 1 && c == 1 && (p->Func_10017ed0() & 2))
        GAM_1000ae50(p, a, 0x101, 0, 0);
    return 0;
}

struct s_GAM_range2 {
    int m_00;
    int m_04;
};

class c_GAM_scrollView {
public:
    void Func_10003050(int a, int b);               // 0x10003050
    void Func_100026d0(s_GAM_range2 *r);            // 0x100026d0
    void SetDims(int a, int b);                     // 0x1000b650

    unsigned char _00[4];
    int m_04;
    int m_08;
    unsigned char _0c[0xc];
    int m_18;
    unsigned char _1c[0xdc];
    c_GAM_scrollBar *m_f8;
};

// FUNCTION: GAME 0x1000b650
void c_GAM_scrollView::SetDims(int a, int b)
{
    if (m_04 != a || m_08 != b) {
        Func_10003050(a, b);
        s_GAM_range2 r;
        r.m_00 = 0;
        r.m_04 = m_18;
        Func_100026d0(&r);
        m_f8->SetRange(r.m_00, r.m_04 - 1);
    }
}

struct s_GAM_gridCell {
    unsigned int m_00;
    unsigned char _04[0xc];
    int m_10;
};

struct s_GAM_gridRow {
    s_GAM_gridCell **m_cells;
};

class c_GAM_grid {
public:
    int SetRowFlag(unsigned int row, int on);       // 0x10018020
    void SetColor(int firstOnly);                   // 0x10018520

    unsigned char _00[0xf0];
    short m_f0;                     // +0xf0
    unsigned char _f2[0x1e];
    s_GAM_gridRow **m_rows;         // +0x110
    unsigned long _114;
    unsigned int m_numRows;         // +0x118
    unsigned char _11c[8];
    unsigned int m_numCols;         // +0x124
    unsigned char _128[0x10];
    int m_138;                      // +0x138
};

// FUNCTION: GAME 0x10018020
int c_GAM_grid::SetRowFlag(unsigned int row, int on)
{
    if (row >= m_numRows)
        return -1;
    if (m_f0 == 1)
        return -1;
    for (unsigned int c = 0; c < m_numCols; c++) {
        s_GAM_gridCell *cell = m_rows[row]->m_cells[c];
        if (cell) {
            if (on)
                cell->m_00 |= 1;
            else
                cell->m_00 &= ~1;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10018520
void c_GAM_grid::SetColor(int firstOnly)
{
    for (unsigned int r = 0; r < m_numRows; r++) {
        m_rows[r]->m_cells[0]->m_10 = m_138;
        if (!firstOnly)
            for (unsigned int c = 1; c < m_numCols; c++)
                m_rows[r]->m_cells[c]->m_10 = m_138;
    }
}

struct s_GAM_apiRange {
    unsigned int m_00;
    unsigned char _04[8];
};

// FUNCTION: GAME 0x1001cd50
void c_GAM_apiInner::ClearRanges()
{
    for (unsigned int i = 0; i < m_108; i++) {
        unsigned int end = i + 1 < m_108 ? m_100[i + 1].m_00 : m_100[i].m_00;
        for (unsigned int j = m_100[i].m_00; j <= end; j++) {
            s_GAM_apiEnt *e = m_ents[j];
            if (e && e->m_type == 6)
                e->m_04->m_0c->ClrFlagBits(0x20);
        }
    }
}

class c_GAM_slider : public c_GAM_node {
public:
    void Func_10013c10();                           // 0x10013c10
    int SetValue(float v);                          // 0x10014ca0

    unsigned char _e4[0x18];
    float m_fc;                     // +0xfc
    float m_100;                    // +0x100
    float m_104;                    // +0x104
};

// FUNCTION: GAME 0x10014ca0
int c_GAM_slider::SetValue(float v)
{
    if (v < m_fc || v > m_100)
        return 0xd;
    if (m_104 == v)
        return 0;
    m_104 = v;
    Func_10013c10();
    MarkDirty();
    return 0;
}

struct s_GAM_rangeCfg {
    int m_type;
    int m_min;
    int m_max;
    int m_val;
    int m_10;
    int m_14;
};

class c_GAM_rangeCtl {
public:
    int SetCfg(const s_GAM_rangeCfg *p);            // 0x10015090

    unsigned char _00[0x100];
    s_GAM_rangeCfg m_100;           // +0x100
};

// FUNCTION: GAME 0x10015090
int c_GAM_rangeCtl::SetCfg(const s_GAM_rangeCfg *p)
{
    int t = p->m_val;
    int v = t;
    if (p->m_type != 1 && p->m_type != 2)
        return 5;
    if (p->m_max < p->m_min)
        return 0xd;
    if (t > p->m_max)
        v = p->m_max;
    if (t < p->m_min)
        v = p->m_min;
    m_100 = *p;
    m_100.m_val = v;
    return 0;
}

struct s_GAM_tabItem {
    unsigned char _00[8];
    unsigned int m_08;
};

int GAM_10023b80(int tab, int key, int *h, s_GAM_tabItem **out); // 0x10023b80
int GAM_10023ba0(int tab, int h);                   // 0x10023ba0

class c_GAM_tabCtl : public c_GAM_node {
public:
    int Select(int key);                            // 0x10015e10
    int Deselect(int key);                          // 0x10015e80

    unsigned char _e4[0x18];
    int m_fc;                       // +0xfc
    int m_100;                      // +0x100
};

// FUNCTION: GAME 0x10015e10
int c_GAM_tabCtl::Select(int key)
{
    int h;
    s_GAM_tabItem *it;
    if (GAM_10023b80(m_100, key, &h, &it))
        return 0;
    if (!(it->m_08 & 1)) {
        if (it->m_08 & 2)
            m_fc = key;
        it->m_08 |= 1;
        MarkDirty();
    }
    return GAM_10023ba0(m_100, h) == 0;
}

// FUNCTION: GAME 0x10015e80
int c_GAM_tabCtl::Deselect(int key)
{
    int h;
    s_GAM_tabItem *it;
    if (GAM_10023b80(m_100, key, &h, &it))
        return 0;
    if (it->m_08 & 1) {
        if (m_fc == key)
            m_fc = -1;
        it->m_08 &= ~1;
        MarkDirty();
    }
    return GAM_10023ba0(m_100, h) == 0;
}

// FUNCTION: GAME 0x100c43c0
int GAM_NetTabInit()
{
    if (!g_106ad2a0) {
        int *p = &g_106acec0;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[27] = 0;
        p[28] = 0;
        p[73] = 0;
        p[74] = 0;
        p[75] = 0;
        p[98] = 0;
        p[99] = 0;
        p[122] = 0;
        p[123] = 0;
        p[146] = 0;
        p[147] = 0;
        p[170] = 0;
        g_106ad2a0 = 1;
        return 1;
    }
    return 0;
}

struct s_GAM_cellObj {
    unsigned char _00[0x20];
    c_GAM_node *m_20;

    int Set(int which, int v)
    {
        switch (which) {
        case 0:
            m_20->SetSlot(0, v);
            return 1;
        case 1:
            m_20->SetSlot(1, v);
            return 1;
        case 2:
            m_20->SetSlot(2, v);
            return 1;
        }
        return 1;
    }
};

struct s_GAM_cell {
    int m_type;
    s_GAM_cellObj *m_04;
};

class c_GAM_cellGrid {
public:
    int SetCellSlot(unsigned int idx, int which, int v); // 0x1001bf00

    unsigned char _00[0x12c];
    s_GAM_cell **m_cells;           // +0x12c
    unsigned long _130;
    unsigned int m_numCells;        // +0x134
};

// FUNCTION: GAME 0x1001bf00
int c_GAM_cellGrid::SetCellSlot(unsigned int idx, int which, int v)
{
    s_GAM_cell *c = m_cells[idx];
    if (c && idx < m_numCells && c->m_type == 3)
        return c->m_04->Set(which, v);
    return 0;
}

class c_GAM_nodeSl : public c_GAM_node {
public:
    int Func_10001b70(int a, int b, int c);         // 0x10001b70
    int Handle(unsigned int code, int a, int b);    // 0x1000b5c0

    unsigned char _e4[0x14];
    c_GAM_node *m_f8;               // +0xf8
};

// FUNCTION: GAME 0x1000b5c0
int c_GAM_nodeSl::Handle(unsigned int code, int a, int b)
{
    if (code >= 0x10) {
        if (code > 0x11) {
            if (code == 0xc2) {
                if (!a)
                    m_f8->ClrFlagBits(0x20);
                return 1;
            }
        } else if (code == 0x10) {
            Sleep(0);
        }
    }
    return Func_10001b70(code, a, b);
}

class c_GAM_bufSink {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void SetBuf(s_GAM_rcbuf *b);
};

class c_GAM_twoSink : public c_GAM_node {
public:
    void SetBufAll(s_GAM_rcbuf *b);                 // 0x1000b620

    unsigned char _e4[0x10];
    c_GAM_bufSink *m_f4;            // +0xf4
    unsigned long _f8;
    c_GAM_bufSink *m_fc;            // +0xfc
};

// FUNCTION: GAME 0x1000b620
void c_GAM_twoSink::SetBufAll(s_GAM_rcbuf *b)
{
    m_f4->SetBuf(b);
    m_fc->SetBuf(b);
    SetBuf(b);
}

class c_GAM_twoSinkB : public c_GAM_node {
public:
    void SetBufAll(s_GAM_rcbuf *b);                 // 0x100133f0

    unsigned char _e4[0xc];
    c_GAM_bufSink *m_f0;            // +0xf0
    c_GAM_bufSink *m_f4;            // +0xf4
};

// FUNCTION: GAME 0x100133f0
void c_GAM_twoSinkB::SetBufAll(s_GAM_rcbuf *b)
{
    if (m_f0)
        m_f0->SetBuf(b);
    if (m_f4)
        m_f4->SetBuf(b);
    SetBuf(b);
}


class c_GAM_music {
public:
    ~c_GAM_music();                                 // 0x10110d60
    void Play(int a);                               // 0x10110f00
};

// GLOBAL: GAME 0x1071baac
c_GAM_music *g_1071baac;
// GLOBAL: GAME 0x1071bb6c
c_GAM_music *g_1071bb6c;

// FUNCTION: GAME 0x100e41a0
void GAM_MusicSwitch(int fade, int a)
{
    if (!g_1071bbd0)
        return;
    g_1071bbd4 |= 0x20;
    if (g_1071bbd4 & 1)
        SNDS_Music_StopFade(g_1071bbac, fade);
    if (!(g_1071bbd4 & 2))
        return;
    g_1071bbd4 &= ~2;
    c_GAM_music *p = g_1071baac;
    if (p)
        delete p;
    g_1071baac = g_1071bb6c;
    g_1071bb6c->Play(a);
}

extern int *g_1071bbb4;
// GLOBAL: GAME 0x1071bb88
int g_1071bb88;
int GAM_10101f50();                                 // 0x10101f50

// FUNCTION: GAME 0x100e4320
int GAM_GuiInit()
{
    if (g_1071bbd8)
        return 1;
    g_1071bb88 = 0;
    g_1071bbb4 = 0;
    g_1071bbcc = 0;
    GAM_100896b0x(0x66112233, "GameGUI");
    int r = GAM_10101f50();
    if (r) {
        GAM_100896b0(0x66112233);
        return r;
    }
    g_1071bbd8 = 1;
    return 0;
}

struct s_GAM_m6 {
    float f[6];
};

struct s_GAM_mtl30 {
    float m_00;
    c_Vector3 m_04;
    s_GAM_m6 m_10;
    float m_28;
    float m_2c;
};

class c_GAM_mtlPair {
public:
    void SetA(s_GAM_mtl30 *m, unsigned int fl);     // 0x10025e30
    void SetB(s_GAM_mtl30 *m, unsigned int fl);     // 0x10025ec0

    unsigned char _00[0x100];
    s_GAM_mtl30 m_100;
    s_GAM_mtl30 m_130;
};

// FUNCTION: GAME 0x10025e30
void c_GAM_mtlPair::SetA(s_GAM_mtl30 *m, unsigned int fl)
{
    if (!m)
        return;
    m_100.m_2c = 1.0f;
    if (fl == 0xf) {
        m_100 = *m;
        return;
    }
    if (fl & 1)
        m_100.m_00 = m->m_00;
    if (fl & 2)
        m_100.m_04 = m->m_04;
    if (fl & 4)
        m_100.m_10 = m->m_10;
    if (fl & 8)
        m_100.m_28 = m->m_28;
}

// FUNCTION: GAME 0x10025ec0
void c_GAM_mtlPair::SetB(s_GAM_mtl30 *m, unsigned int fl)
{
    if (!m)
        return;
    m_130.m_2c = 1.0f;
    if (fl == 0xf) {
        m_130 = *m;
        return;
    }
    if (fl & 1)
        m_130.m_00 = m->m_00;
    if (fl & 2)
        m_130.m_04 = m->m_04;
    if (fl & 4)
        m_130.m_10 = m->m_10;
    if (fl & 8)
        m_130.m_28 = m->m_28;
}

struct s_GAM_selSt {
    int m_00;
    int m_04;
    int *m_08;
};

class c_GAM_selBox {
public:
    void MarkDirty();                               // 0x10003170
    void Func_1000bc10();                           // 0x1000bc10
    void Apply(s_GAM_selSt *s);                     // 0x1000bb80

    unsigned char _00[0xf8];
    unsigned int m_f8;
    unsigned char _fc[8];
    int m_104;
    int m_108;
    int *m_10c;
    int *m_110;
};

// FUNCTION: GAME 0x1000bb80
void c_GAM_selBox::Apply(s_GAM_selSt *s)
{
    int ch = 0;
    for (unsigned int i = 0; i < m_f8; i++) {
        if (m_10c[i] != s->m_08[i]) {
            ch = 1;
            m_10c[i] = s->m_08[i];
        }
    }
    if (ch)
        Func_1000bc10();
    if (s->m_00 != m_104 && s->m_04 != m_108)
        ch |= 1;
    if (ch) {
        m_104 = s->m_00;
        m_108 = s->m_04;
        MarkDirty();
    }
}


// GLOBAL: GAME 0x1071bb00
int g_1071bb00;
int GAM_10023cb0(int a, int b, int c);              // 0x10023cb0

// FUNCTION: GAME 0x100e40e0
void GAM_Music_Release()
{
    if (!g_1071bbd0)
        return;
    GAM_10023cb0(g_1071bb00, 1, 0);
    g_1071bbd4 |= 0x20;
    if (g_1071bbd4 & 1)
        SNDS_Music_Stop(g_1071bbac);
    c_GAM_music *p = g_1071baac;
    if (p) {
        delete p;
        p = g_1071baac;
    }
    if (g_1071bbd4 & 2) {
        c_GAM_music *q = g_1071bb6c;
        if (q) {
            delete q;
            p = g_1071baac;
        }
        g_1071bb6c = 0;
        if (p) {
            delete p;
            g_1071baac = 0;
        }
    }
    g_1071bbd0 = 0;
}

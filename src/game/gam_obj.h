// Generic node/owner classes from the start of game.dll.
#ifndef GAME_GAM_OBJ_H
#define GAME_GAM_OBJ_H

class c_GAM_node;

class c_GAM_nodeOwner {
public:
    int Notify(int code, c_GAM_node *n, int a, int b); // 0x10001dd0
    void Notify24(c_GAM_node *n);                   // 0x100026d0
    void AddRef() { m_c0++; }

    unsigned char _00[0x34];
    int m_34;                       // +0x34
    unsigned char _38[0x88];
    int m_c0;                       // +0xc0
};

class c_GAM_node {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7(int code, int a, int b, int c);
    virtual void V8();
    virtual void V9(int code, int a, int b);

    void Func_10001cd0();                           // 0x10001cd0
    void Func_10002900();                           // 0x10002900
    void Func_10002ae0();                           // 0x10002ae0
    void Func_10001d00();                           // 0x10001d00
    void Func_100022f0(int code, int a, int b, int c); // 0x100022f0
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    void Func_100028c0();                           // 0x100028c0
    void SetPos(int x, int y);                      // 0x10003050
    c_GAM_nodeOwner *SetOwner(c_GAM_nodeOwner *o);  // 0x10001d80
    int SetRes(class c_GAM_ref8 *r, unsigned int i); // 0x10002f50
    int GetRes(unsigned int i, class c_GAM_ref8 **out); // 0x10002fa0
    void Func_10002a80();                           // 0x10002a80
    void SetBuf(struct s_GAM_rcbuf *b);             // 0x10002ef0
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
    int Func_100027c0(int code, c_GAM_node *n, int a); // 0x100027c0
    void Func_100018c0();                           // 0x100018c0
    int Forward(int code, int a, int b, int c);     // 0x10002520
    void Func_10002620(int a);                      // 0x10002620
    c_GAM_nodeOwner *GetOwnerRef();                 // 0x10002710
    int SetSlot2(unsigned int i, int v);            // 0x10002b40
    int SetSlot3(unsigned int i, int v);            // 0x10002b70
    void Set30(int v);                              // 0x100019f0
    void Func_10002940(int v);                      // 0x10002940

    int m_04;                       // +0x04
    int m_08;                       // +0x08
    unsigned char _0c[0x14];
    int m_20;                       // +0x20
    c_GAM_nodeOwner *m_owner;       // +0x24
    unsigned long m_flags;          // +0x28
    int m_id;                       // +0x2c
    int m_30;                       // +0x30
    unsigned char _34[0x4];
    int m_slots[5];                 // +0x38
    int m_slots2[9];                // +0x4c
    int m_slots3[9];                // +0x70
    class c_GAM_ref8 *m_res[9];     // +0x94
    unsigned long _b8;
    struct s_GAM_rcbuf *m_bc;       // +0xbc
    unsigned char _c0[0x8];
    int m_c8;                       // +0xc8
    int m_cc;                       // +0xcc
    unsigned char _d0[0xc];
    unsigned long m_dc;             // +0xdc
    c_GAM_node *m_e0;               // +0xe0
};

struct s_GAM_innerItem {
    unsigned int m_flags;           // +0x00
    int m_04;                       // +0x04
    unsigned char _08[0xc];
    int m_14;                       // +0x14
};

class c_GAM_str2 {
public:
    void Func_10003e10(int a);                      // 0x10003e10
    void Func_10003e70(int a);                      // 0x10003e70

    char *m_str;                    // +0x00
};

class c_GAM_8sub {
public:
    void Func_10102610();                           // 0x10102610
};

class c_GAM_inner {
public:
    int SwapF0(int v);                              // 0x1000dc60
    int GetF0();                                    // 0x1000dc80
    unsigned int Func_1000dc90();                   // 0x1000dc90
    int Func_1000dfa0(int a, int b);                // 0x1000dfa0
    int Func_1000dff0(unsigned int i);              // 0x1000dff0
    void Func_1000e110();                           // 0x1000e110
    int Get11c();                                   // 0x1000e120
    void Set110(int v);                             // 0x1000ee40
    void Func_1000ee50(int a);                      // 0x1000ee50
    void Func_1000ee70(int a);                      // 0x1000ee70

    unsigned char _00[0x8];
    c_GAM_8sub m_08;                // +0x08
    unsigned char _09[0xe7];
    int m_f0;                       // +0xf0
    unsigned char _f4[0x14];
    int m_108;                      // +0x108
    unsigned long _10c;
    int m_110;                      // +0x110
    c_GAM_str2 m_114;               // +0x114
    unsigned long _118;
    int m_11c;                      // +0x11c
    s_GAM_innerItem **m_items;      // +0x120
    unsigned long _124;
    unsigned int m_numItems;        // +0x128
    int Func_1000ece0(int a, int b);                // 0x1000ece0
    int Func_1000ed70(int a, int b);                // 0x1000ed70
    int Func_1000edb0(int a, int b);                // 0x1000edb0
    int SetItem14(unsigned int i, int v);           // 0x1000ee10
    int Func_1000e5b0(int c);                       // 0x1000e5b0
    int CountFlagged();                             // 0x1000df00
    int GetFlagged(unsigned int max, unsigned int *out); // 0x1000df30
    int SetRangeFlag(int a, int b, int on);         // 0x1000de80
    int GetItemText(unsigned int i, class c_GAM_flag01 *out); // 0x1000ed70
    int Func_1000ede0(int i);                       // 0x1000ede0
};

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    c_GAM_flag01(const unsigned short *s);          // 0x10003d00
    c_GAM_flag01(const char *s);                    // 0x10003d50
    c_GAM_flag01(const c_GAM_flag01 &o);            // 0x10003da0
    c_GAM_flag01 &operator=(const char *s);         // 0x10003e10
    c_GAM_flag01 &operator=(const unsigned short *s); // 0x10003e70
    c_GAM_flag01 &operator=(const c_GAM_flag01 &o); // 0x10003ed0
    int Func_10003e00();                            // 0x10003e00

    unsigned short *m_00;           // +0x00
    int m_04;                       // +0x04
};

#endif

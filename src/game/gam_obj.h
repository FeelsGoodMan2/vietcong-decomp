// Generic node/owner classes from the start of game.dll.
#ifndef GAME_GAM_OBJ_H
#define GAME_GAM_OBJ_H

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

#endif

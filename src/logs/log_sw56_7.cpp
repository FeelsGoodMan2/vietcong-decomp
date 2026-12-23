// logs.dll: CRPT key loading.
#include <string.h>

typedef unsigned short unit;

extern short global_precision; // 0x1017f10c

struct s_SecBlock {
    unsigned int m_size;        // +0x00
    unit *m_reg;                // +0x04
    ~s_SecBlock() { memset(m_reg, 0, m_size * sizeof(unit)); delete m_reg; }
};

class c_LogInteger {
public:
    s_SecBlock reg;
    c_LogInteger(unsigned long value); // 0x100eadf0
};

class c_RSAPub {
public:
    int _04[7];
    c_RSAPub(const c_LogInteger &n, const c_LogInteger &e); // 0x100ee480
    virtual ~c_RSAPub();
    int Load(char *name); // 0x100f0900
};

class c_InvRSA {
public:
    int _04[20];
    c_InvRSA(const c_LogInteger &n, const c_LogInteger &e, const c_LogInteger &d, const c_LogInteger &p,
        const c_LogInteger &q, const c_LogInteger &dp, const c_LogInteger &dq, const c_LogInteger &u); // 0x100eeca0
    virtual ~c_InvRSA();
    int Load(char *name); // 0x100f0680
};

class c_CRPT_Key {
public:
    c_RSAPub *m_0;              // +0x00
    c_InvRSA *m_4;              // +0x04
    int Load(char *name, int pub); // 0x100444a0
};

// STUB: LOGS 0x100444a0 one shared epilogue in the original, ours duplicated
int c_CRPT_Key::Load(char *name, int pub)
{
    if (m_4) {
        delete m_4;
        m_4 = 0;
    }
    if (m_0) {
        delete m_0;
        m_0 = 0;
    }
    int r;
    if (pub) {
        m_4 = new c_InvRSA(c_LogInteger(1), c_LogInteger(1), c_LogInteger(1), c_LogInteger(1), c_LogInteger(1),
            c_LogInteger(1), c_LogInteger(1), c_LogInteger(1));
        r = m_4->Load(name);
    } else {
        m_0 = new c_RSAPub(c_LogInteger(1), c_LogInteger(1));
        r = m_0->Load(name);
    }
    return r;
}

// Swarm 47: out-of-line copy of the c_GAM_w82a8 destructor (vtable 101e82a8).
class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_wnd {
public:
    virtual ~c_GAM_wnd();                           // 0x10001660

    int _04[59];
};

class c_GAM_w82a8a : public c_GAM_wnd {
public:
    virtual ~c_GAM_w82a8a();

    c_GAM_ref8 *m_f0;               // +0xf0
};

// FUNCTION: GAME 0x10013a10
c_GAM_w82a8a::~c_GAM_w82a8a()
{
    if (m_f0)
        m_f0->Release();
}

// Swarm 47: animation holder constructor.
void operator delete(void *p);

struct s_GAM_animBuf {
    s_GAM_animBuf()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_animBuf() { operator delete(m_00); }
    void *m_00;
    int m_04;
    unsigned int m_08;
};

class c_MANM_Animation {
public:
    c_MANM_Animation(char *name);
    int Load(char *name);                           // 0x10034700

    s_GAM_animBuf m_buf;
};

// FUNCTION: GAME 0x10033530
c_MANM_Animation::c_MANM_Animation(char *name)
{
    Load(name);
}

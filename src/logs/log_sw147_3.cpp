// logs.dll: static constructor of 1000 elements with three vectors each.
class c_Vector3 {
public:
    float x, y, z;
    c_Vector3(); // 0x1002e430
};

inline void *operator new(unsigned int, void *p) { __assume(p != 0); return p; }

struct s_El10efd368 {
    c_Vector3 m_v[3];
    char _24[0x4c - 36];
};
extern s_El10efd368 g_10efd368[];

#pragma inline_depth(1)

// FUNCTION: LOGS 0x100a24b0
void LOG_100a24b0()
{
    s_El10efd368 *p = g_10efd368;
    int n = 1000;
    do {
        new (p) s_El10efd368;
        p++;
    } while (--n);
}

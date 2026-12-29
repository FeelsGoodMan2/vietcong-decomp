// logs.dll: sneak body construction, destruction and capsule collision helpers.
#include <windows.h>
#include <math.h>
#include <string.h>

extern HANDLE g_110cb9f0;
#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct c_Vector3 {
    float x, y, z;
};
struct c_Matrix {
    float m[16];
};
struct s_sneakA {
    int m_[12];
};
struct s_sneakB {
    int m_[6];
};
struct s_sneakData {
    s_sneakA a;
    s_sneakB b;
    int c;
    c_Vector3 d;
};

extern int g_10ff7d74;
extern void *g_10ff7d78;
extern void *g_10ff7d7c;
extern void *g_10ff7d80;
extern void *g_10ff7d84;
extern void *g_10ff7d88;
extern void *g_10ff7d8c;
extern void *g_10ff7d90;

static inline void LOG_SneakStaticInit()
{
    if (++g_10ff7d74 == 1) {
        g_10ff7d78 = HeapAlloc(g_110cb9f0, 0, 0x2ee0);
        g_10ff7d7c = HeapAlloc(g_110cb9f0, 0, 0x190);
        g_10ff7d80 = HeapAlloc(g_110cb9f0, 0, 0x37aa0);
        g_10ff7d88 = HeapAlloc(g_110cb9f0, 0, 0xbb80);
        g_10ff7d84 = HeapAlloc(g_110cb9f0, 0, 0x2ee0);
        g_10ff7d8c = HeapAlloc(g_110cb9f0, 0, 0x2ee0);
        g_10ff7d90 = HeapAlloc(g_110cb9f0, 0, 0x2ee0);
    }
}

class c_COM_sneak {
public:
    char m_0;               // +0x00
    s_sneakA m_4;           // +0x04
    s_sneakB m_34;          // +0x34
    int m_4c;               // +0x4c
    int m_50;               // +0x50
    int _54[10];
    char m_7c;              // +0x7c
    c_Vector3 m_80;         // +0x80
    c_Vector3 m_8c;         // +0x8c

    inline void SetData(char *data, unsigned long *size)
    {
        s_sneakData *d = (s_sneakData *)data;
        m_4 = d->a;
        m_34 = d->b;
        m_50 = d->c;
        m_80 = d->d;
        *size = sizeof(s_sneakData);
    }

    c_COM_sneak(char *data, unsigned long *size, void *owner);
    c_COM_sneak(int a, int b, int c, int d, int e, int f, int g);
    ~c_COM_sneak();
    void M_1010ae10(int a, int b, int c, int d, int e); // 0x1010ae10
};

// FUNCTION: LOGS 0x1010abf0
c_COM_sneak::c_COM_sneak(char *data, unsigned long *size, void *owner)
{
    s_sneakA *a = &m_4;
    LOG_SneakStaticInit();
    memset(this, 0, sizeof(c_COM_sneak));

    s_sneakData *d = (s_sneakData *)data;
    *a = d->a;
    m_34 = d->b;
    m_50 = d->c;
    m_80 = d->d;
    *size = sizeof(s_sneakData);

    m_0 = 1;
    m_4c = (int)owner;
    m_7c = 0;
}

// FUNCTION: LOGS 0x1010ad10
c_COM_sneak::c_COM_sneak(int a, int b, int c, int d, int e, int f, int g)
{
    LOG_SneakStaticInit();
    memset(this, 0, sizeof(c_COM_sneak));
    m_4c = e;
    m_50 = f;
    M_1010ae10(a, b, c, d, g);
    m_7c = 0;
}

// FUNCTION: LOGS 0x1010e660
c_COM_sneak::~c_COM_sneak()
{
    m_0 = 0;
    if (g_10ff7d74 == 1) {
        BES_FREE(g_10ff7d78);
        BES_FREE(g_10ff7d7c);
        BES_FREE(g_10ff7d80);
        BES_FREE(g_10ff7d88);
        BES_FREE(g_10ff7d84);
        BES_FREE(g_10ff7d8c);
        BES_FREE(g_10ff7d90);
    }
    g_10ff7d74--;
}

struct s_capsA {
    char _00[0x4c];
};
struct s_capsE {
    char _00[0xc];
    float m_c;
};
struct s_capsB {
    int _00[13];
    int m_34;               // +0x34
    s_capsE *m_38;          // +0x38
};

int LOG_100da690(void *a, void *b, c_Vector3 *pos, float r, int c, int d); // 0x100da690
int LOG_100db1a0(c_Vector3 *pos, float r, void *e, float er, int c, int d); // 0x100db1a0
void LOG_1010a600(c_Matrix *out, int a, int b, float c); // 0x1010a600

// FUNCTION: LOGS 0x1010a900
int LOG_1010a900(c_Vector3 *pos, float r, int n1, char **l1, int n3, s_capsB **l3, int n2, s_capsA *a2, int n4,
                 s_capsE *a4)
{
    int i;
    for (i = 0; i < n1; i++)
        if (LOG_100da690(l1[i], l1[i] + 0x24, pos, r, 0, 0))
            return 1;
    for (i = 0; i < n2; i++)
        if (LOG_100da690(&a2[i], (char *)&a2[i] + 0x24, pos, r, 0, 0))
            return 1;
    for (n1 = 0; n1 < n3; n1++) {
        for (i = 0; i < l3[n1]->m_34; i++) {
            s_capsE *e = &l3[n1]->m_38[i];
            if (LOG_100db1a0(pos, r, e, e->m_c, 0, 0))
                return 1;
        }
    }
    for (i = 0; i < n4; i++)
        if (LOG_100db1a0(pos, r, &a4[i], a4[i].m_c, 0, 0))
            return 1;
    return 0;
}

inline c_Vector3 LOG_Xform4(const c_Vector3 &v, const c_Matrix &mt)
{
    const float *m = mt.m;
    float w = 1.0f / (m[11] * v.z + m[7] * v.y + m[3] * v.x + m[15]);
    c_Vector3 r;
    r.x = (m[8] * v.z + m[4] * v.y + m[0] * v.x + m[12]) * w;
    r.y = (m[9] * v.z + m[5] * v.y + m[1] * v.x + m[13]) * w;
    r.z = (m[10] * v.z + m[6] * v.y + m[2] * v.x + m[14]) * w;
    return r;
}

struct s_capsS {
    c_Vector3 c;
    float r;
};

// FUNCTION: LOGS 0x1010aa30
float LOG_1010aa30(s_capsS *s, int a, int b, float len, int steps, int n1, char **l1, int n3, s_capsB **l3, int n2,
                   s_capsA *a2, int n4, s_capsE *a4)
{
    c_Vector3 v = s->c;
    len /= steps;
    c_Matrix m;
    LOG_1010a600(&m, a, b, len);
    int i;
    for (i = 0; i <= steps; i++) {
        if (!LOG_1010a900(&v, s->r, n1, l1, n3, l3, n2, a2, n4, a4)) {
            s->c = v;
            break;
        }
        float w = 1.0f / (v.x * m.m[3] + v.y * m.m[7] + v.z * m.m[11] + m.m[15]);
        c_Vector3 r;
        r.x = (v.x * m.m[0] + v.y * m.m[4] + v.z * m.m[8] + m.m[12]) * w;
        r.y = (v.x * m.m[1] + v.y * m.m[5] + v.z * m.m[9] + m.m[13]) * w;
        r.z = (v.x * m.m[2] + v.y * m.m[6] + v.z * m.m[10] + m.m[14]) * w;
        v = r;
    }
    return i * len;
}

int LOG_1010c6f0(int a, int b, int c, int d, c_Vector3 *v, int n); // 0x1010c6f0
void LOG_1010bdb0(int a, c_Vector3 *v, int n); // 0x1010bdb0

// FUNCTION: LOGS 0x1010c940
int LOG_1010c940(int a, int b, int c, int d)
{
    int i = 0;
    c_Vector3 v;
    if (LOG_1010c6f0(a, b, c, d, &v, 5))
        return 1;
    while (1) {
        LOG_1010bdb0(a, &v, 5);
        if (LOG_1010c6f0(a, b, c, d, &v, 5))
            goto yes;
        if (i > 4)
            break;
        i++;
    }
    if (v.x * v.x + v.z * v.z + v.y * v.y > 0.0004f)
yes:
        return 1;
    return 0;
}

#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

extern HANDLE g_1077774c;

struct s_GAM_geffData {
    c_Vector3 m_0;
    c_Vector3 m_c;
    c_Vector3 m_18;
};

struct s_GAM_geffEnt {
    s_GAM_geffEnt()
    {
        memset(this, 0, sizeof(*this));
    }
    inline void Init()
    {
        memset(this, 0, sizeof(*this));
        m_0 = 0;
        m_60 = 1;
        m_4 = 0;
        m_8 = 0;
        m_5c = 0;
        m_64 = 0;
        m_68 = 0;
        m_5c = (s_GAM_geffData *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_geffData));
        memset(m_5c, 0, sizeof(s_GAM_geffData));
        m_5c->m_18.z = 1.0f;
        m_5c->m_18.y = 1.0f;
        m_5c->m_18.x = 1.0f;
        memset(m_c, 0, sizeof(m_c));
        m_c[0] = 1.0f;
        m_c[5] = 1.0f;
        m_c[10] = 1.0f;
        m_c[15] = 1.0f;
        m_64 |= 0xc;
    }
    inline void SetPos(const c_Vector3 &v)
    {
        m_5c->m_0.x = v.x;
        m_5c->m_0.y = v.y;
        m_5c->m_0.z = v.z;
        m_64 |= 4;
    }
    inline void SetRot(const c_Vector3 &v)
    {
        m_5c->m_c.x = v.x;
        m_5c->m_c.y = v.y;
        m_5c->m_c.z = v.z;
        m_64 |= 4;
    }
    inline void SetRot0()
    {
        m_5c->m_c.x = 0;
        m_5c->m_c.y = 0;
        m_5c->m_c.z = 0;
        m_64 |= 4;
    }
    inline void SetScale(float x, float y, float z)
    {
        m_5c->m_18.x = x;
        m_5c->m_18.y = y;
        m_5c->m_18.z = z;
    }

    int m_0;
    int m_4;
    int m_8;
    float m_c[16];
    int _4c[4];
    s_GAM_geffData *m_5c;
    int m_60;
    int m_64;
    int m_68;
};

struct s_GAM_geffSlot {
    int m_0;
    s_GAM_geffEnt *m_4;
};

class c_GAM_geff {
public:
    void Add(c_Vector3 *pos, c_Vector3 *rot, c_Vector3 *size); // 0x100dc9b0

    int _00[4];
    unsigned int m_10;
    unsigned int m_14;
    s_GAM_geffSlot *m_18;
};

static __forceinline void SetPos(s_GAM_geffEnt *e, c_Vector3 v)
{
    e->m_5c->m_0 = v;
    e->m_64 |= 4;
}

// FUNCTION: GAME 0x100dc9b0
void c_GAM_geff::Add(c_Vector3 *pos, c_Vector3 *rot, c_Vector3 *size)
{
    if (m_10 == m_14) {
        m_14 += 10;
        s_GAM_geffSlot *p = (s_GAM_geffSlot *)HeapAlloc(g_1077774c, 0, m_14 * sizeof(s_GAM_geffSlot));
        if (m_10 > 0)
            memcpy(p, m_18, m_10 * sizeof(s_GAM_geffSlot));
        if (m_18) {
            HeapFree(g_1077774c, 0, m_18);
            m_18 = 0;
        }
        m_18 = p;
    }
    m_18[m_10].m_0 = 0;
    m_18[m_10].m_4 = (s_GAM_geffEnt *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_geffEnt));
    s_GAM_geffEnt *e = m_18[m_10].m_4;
    memset(e, 0, sizeof(*e));
    e->Init();
    SetPos(e, *pos);
    if (rot)
        e->SetRot(*rot);
    else
        e->SetRot0();
    if (size)
        e->SetScale(size->x, size->y, size->z);
    else
        e->SetScale(1.0f, 1.0f, 1.0f);
    e->m_64 |= 0xc;
    m_10++;
}

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

extern unsigned int g_1071bac0;
extern unsigned int g_1071bafc;
extern int g_1071bb50;

class c_GAM_fwd {
public:
    int Func_10007680(unsigned short *s, RECT *r, int f); // 0x10007680
};
class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};
class c_GUI_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};
struct s_GAM_rc { int x, y, w, h; };

class c_GAM_w86f0 {
public:
    int Layout();                                   // 0x100ddfa0
    int _00[3];
    RECT m_c;
    int _1c;
    c_GUI_styleR *m_20;
    int _24[51];
    s_GAM_rc m_f0;
    s_GAM_rc m_100;
    s_GAM_rc m_110;
    s_GAM_rc m_120;
    s_GAM_rc m_130;
    s_GAM_rc m_140;
    s_GAM_rc m_150;
    s_GAM_rc m_160;
};

// STUB: GAME 0x100ddfa0 store order
int c_GAM_w86f0::Layout()
{
    RECT rc = m_c;
    int fh;
    m_20->GetMetric(0x16, &fh);
    int k = g_1071bac0 + g_1071bb50 * 2 + 1;
    int x = rc.right - k - 1;
    c_GAM_fwd *font;
    if (m_20->GetMetric(0x11, &font))
        return -1;
    rc.left = 0;
    rc.top = 0;
    font->Func_10007680(WTXT_Get(0x20d3), &rc, 0);
    m_f0.x = 0;
    m_f0.y = 0;
    m_f0.w = m_c.right * 3 / 8;
    m_f0.h = m_c.bottom;
    m_100.x = m_f0.w + m_f0.x - 1;
    m_100.y = 0;
    m_100.w = m_c.right - m_f0.w - k + 1;
    m_100.h = m_100.w * 200 / 320;
    m_110.x = m_100.x;
    m_110.y = m_100.h - 1;
    m_110.w = m_100.w;
    m_110.h = m_c.bottom - m_110.y;
    m_120.x = x;
    m_120.y = 0;
    m_120.w = k + 1;
    m_120.h = m_c.bottom;
    m_130.y = g_1071bb50;
    m_130.x = g_1071bb50 + x + 1;
    m_130.w = g_1071bac0;
    m_130.h = g_1071bafc;
    m_160.x = m_130.x;
    m_160.y = m_130.y + g_1071bafc + g_1071bb50;
    m_160.w = g_1071bac0;
    m_160.h = fh * 3 - 2;
    m_150.y = m_c.bottom - g_1071bafc - g_1071bb50;
    m_150.x = g_1071bb50 + x + 1;
    m_150.w = g_1071bac0;
    m_150.h = g_1071bafc;
    ((c_GAM_ref8 *)font)->Release();
    return 0;
}

class c_GAM_w87ac {
public:
    int Func_100e3380();                            // 0x100e3380
    int _00[3];
    RECT m_c;
    int _1c;
    c_GUI_styleR *m_20;
    int _24[51];
    s_GAM_rc m_f0;
    s_GAM_rc m_100;
    s_GAM_rc m_110;
    s_GAM_rc m_120;
    s_GAM_rc m_130;
    s_GAM_rc m_140;
};

// STUB: GAME 0x100e3380 store order
int c_GAM_w87ac::Func_100e3380()
{
    RECT rc = m_c;
    int fh;
    m_20->GetMetric(0x16, &fh);
    int k = g_1071bac0 + g_1071bb50 * 2 + 1;
    int x = rc.right - k - 1;
    c_GAM_fwd *font;
    if (m_20->GetMetric(0x11, &font))
        return -1;
    rc.left = 0;
    rc.top = 0;
    font->Func_10007680(WTXT_Get(0x20d3), &rc, 0);
    m_f0.x = 0;
    m_f0.y = 0;
    m_f0.w = m_c.right * 3 / 8;
    m_f0.h = m_c.bottom;
    m_100.x = m_f0.w + m_f0.x - 1;
    m_100.y = 0;
    m_100.w = m_c.right - m_f0.w - k + 1;
    m_100.h = m_100.w * 186 / 290;
    m_110.x = m_100.x;
    m_110.y = m_100.h - 1;
    m_110.w = m_100.w;
    m_110.h = m_c.bottom - m_110.y;
    m_120.x = x;
    m_120.y = 0;
    m_120.w = k + 1;
    m_120.h = m_c.bottom;
    m_130.y = g_1071bb50 + 1;
    m_130.x = g_1071bb50 + x + 1;
    m_130.w = g_1071bac0;
    m_130.h = fh * 5 - 4;
    m_140.y = m_c.bottom - g_1071bafc - g_1071bb50 - 1;
    m_140.x = g_1071bb50 + x + 1;
    m_140.w = g_1071bac0;
    m_140.h = g_1071bafc;
    ((c_GAM_ref8 *)font)->Release();
    return 0;
}

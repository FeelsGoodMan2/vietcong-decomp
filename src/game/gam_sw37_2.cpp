// Swarm 37: inventory reset, scroll bar, two layouts, axis-angle matrix.
#include <windows.h>
#include <string.h>
#include <math.h>

#pragma intrinsic(sin, cos, sqrt, memset)

__declspec(dllimport) void COM_message(char *fmt, ...);

extern int g_10777d28;
struct s_SW37_weap { char _00[0xa8]; short m_a8; };
extern void *g_10830024[0xa0];

struct s_SW37_state { int _00; int m_4; };
class c_GAM_mp3034;
struct s_SW37_pl {
    char _00[0xf4];
    s_SW37_state *m_f4;
    char _f8[0x264 - 0xf8];
    float m_264;
    float m_268;
    char _26c[0x2d28 - 0x26c];
    float m_2d28[20];
};

struct s_SW37_slot { int m_id; int m_4; int m_8; int m_c; int m_10; };
struct s_SW37_hit { int m_id; int m_t; };
struct s_SW37_hits {
    unsigned int m_num;
    s_SW37_hit m_e[8];
    void Remove(unsigned char i)
    {
        m_num--;
        for (unsigned int k = i; k < m_num; k++)
            m_e[k] = m_e[k + 1];
    }
    void Put(int id, int t)
    {
        if (m_num == 8)
            Remove(0);
        m_e[m_num].m_id = id;
        m_e[m_num].m_t = t;
    }
};

class c_GAM_mp3034 {
public:
    void Reset();                                   // 0x10168450
    void DoReload(int slot, int b);                 // 0x10168190

    s_SW37_pl *m_0;
    s_SW37_slot m_slots[20];
    int m_194[16];
    int _1d4[3];
    s_SW37_hits m_1e0;
    int m_224;
    int _228[0x20];
    int m_2a8;
};

// FUNCTION: GAME 0x10168450
void c_GAM_mp3034::Reset()
{
    if (g_10777d28 == 1 && m_0 && m_0->m_f4 && m_0->m_f4->m_4 != 3) {
        for (unsigned int i = 0; 20 > i; i++) {
            int n;
            if (m_slots[i].m_id != 0)
                m_1e0.Put(m_slots[i].m_id, 0);
            memset(&m_slots[i], 0, sizeof(s_SW37_slot));
            float x = m_0->m_2d28[i] / m_0->m_268 - m_0->m_264;
            float w = fmod(x, 1.0);
            if (w < 0.2f)
                n = (int)x;
            else {
                float v = fmod(x, 1.0);
                if (v > 0.8f)
                    n = (int)x + 1;
                else {
                    COM_message("GNGetWeap() failed");
                    n = 0;
                }
            }
            m_slots[i].m_id = n;
            m_slots[i].m_8 = 0;
            if (m_slots[i].m_id != 0)
                m_slots[i].m_4 = ((s_SW37_weap *)g_10830024[m_slots[i].m_id])->m_a8;
        }
        memset(m_194, 0, sizeof m_194);
        DoReload(1, 1);
        m_224 = 0;
        m_2a8 = 0;
    }
}

float GAM_Trunc(float x);                           // 0x10023d50
int GAM_FtoI(float f);                              // 0x10023d80

class c_GUI_ctl {
public:
    int Send(int msg, int a, int b);                // 0x100027c0
    void Redraw();                                  // 0x10003170
    int _00[0xf4 / 4];
};
class c_GUI_scrollBar : public c_GUI_ctl {
public:
    int SetPos(int p);                              // 0x10013aa0
    int OnButton(int id, unsigned int msg, int a, int b);
    void UpdateThumb()
    {
        float r = m_100 - m_fc - m_10c;
        if (r == 0.0f)
            m_124 = 0;
        else {
            float t = (m_104 - m_fc) / r;
            m_124 = GAM_FtoI((m_11c - m_120) * t);
        }
    }
    int m_f4, m_f8;
    float m_fc, m_100, m_104, m_108, m_10c, m_110;
    int _114, m_118, m_11c, m_120, m_124, m_128, m_12c, m_130, m_134, m_138;
};

// FUNCTION: GAME 0x10013aa0
int c_GUI_scrollBar::SetPos(int p)
{
    float old = m_104;
    if (p < 0)
        p = 0;
    int mx = m_11c - m_120;
    if (p > mx)
        p = mx;
    m_124 = p;
    m_104 = (m_100 - m_fc - m_10c) * ((float)p / mx) + m_fc;
    if (m_110 != 0.0f) {
        float t = (m_104 - m_fc) / m_110;
        float tr = GAM_Trunc(t);
        if (t - tr >= 0.5f)
            tr += 1.0f;
        m_104 = tr * m_110 + m_fc;
        if (m_104 > m_100)
            m_104 = m_100;
        UpdateThumb();
    }
    return m_104 != old ? 1 : 0;
}

// FUNCTION: GAME 0x100144d0
int c_GUI_scrollBar::OnButton(int id, unsigned int msg, int a, int b)
{
    int res = 0;
    if (msg >= 0x101 && msg <= 0x102) {
    float r = m_100 - m_fc;
    if (m_10c < r) {
        float old = m_104;
        if (id == m_f4) {
            m_104 -= m_108;
            if (m_104 < m_fc)
                m_104 = m_fc;
        }
        if (id == m_f8) {
            m_104 += m_108;
            float mx = m_100 - m_10c;
            if (m_104 > mx)
                m_104 = mx;
        }
        if (old != m_104) {
            UpdateThumb();
            Redraw();
            switch (m_12c) {
            case 2:
                Send(0x401, (int)m_104, 0);
            case 1:
                Send(0x901, (int)m_104, 0);
                break;
            }
        }
    }
    res = 1;
    }
    return res;
}

class c_GUI_styleR {
public:
    int GetMetric(int id, int *out);                // 0x10003320
};
extern unsigned int g_1071bac0;
extern unsigned int g_1071bafc;
extern int g_1071bb50;

struct s_SW37_rect { int x, y, w, h; };

class c_SW37_panel {
public:
    void Layout();

    int _00[5];
    int m_14;
    int m_18;
    int _1c;
    c_GUI_styleR *m_20;
    int _24[(0xf0 - 0x24) / 4];
    s_SW37_rect m_f0, m_100, m_110, m_120, m_130, m_140;
    int m_150, m_154, m_158, m_15c;
};

// FUNCTION: GAME 0x101037f0
void c_SW37_panel::Layout()
{
    int h;
    m_20->GetMetric(0x16, &h);
    m_130.x = m_14 - (g_1071bb50 * 2 + 2) - g_1071bac0;
    m_130.y = 0;
    m_130.w = g_1071bac0 + g_1071bb50 * 2 + 2;
    m_130.h = m_18;
    m_140.x = 0;
    m_140.y = 0;
    m_140.w = m_14 - m_130.w + 1;
    m_140.h = m_18;
    m_f0.x = g_1071bb50 * 2 + 2;
    m_f0.y = m_18 * 2 / 3;
    m_f0.w = m_140.w / 2;
    m_f0.h = h;
    m_100 = m_f0;
    m_100.y += h;
    m_110 = m_100;
    m_110.y += h * 2;
    m_120 = m_110;
    m_120.y += h;
    m_150 = g_1071bb50 + 1;
    m_154 = m_18 - g_1071bafc - g_1071bb50 - 1;
    m_158 = g_1071bac0;
    m_15c = g_1071bafc;
}

class c_SW37_table {
public:
    void Layout();

    int _00[5];
    int m_14;
    int m_18;
    int _1c;
    c_GUI_styleR *m_20;
    int _24[(0xf8 - 0x24) / 4];
    int m_f8, m_fc, m_100, m_104, m_108, m_10c, m_110, m_114;
    int _118[2];
    s_SW37_rect *m_120;
    int _124;
    unsigned int m_128;
    int _12c;
    s_SW37_rect *m_130;
    int *m_134;
    unsigned int m_138;
};

// FUNCTION: GAME 0x10100310
void c_SW37_table::Layout()
{
    int h;
    m_20->GetMetric(0x16, &h);
    int x = 0;
    int i = 0;
    int w = m_14 / 2 + 1;
    int k = (unsigned int)(3 * w) / 5;
    int y = 0;
    int j = 0;
    s_SW37_rect *&r130 = m_130;
    s_SW37_rect *&r120 = m_120;
    do {
        if (i >= m_128)
            break;
        if (i == m_138) {
            m_100 = w;
            m_fc = y;
            m_104 = m_18 - y;
            m_f8 = x;
            x = m_14 / 2;
            w = m_14 - x;
            k = (unsigned int)(w * 3) / 5;
            y = 0;
        }
        r130[i].y = y;
        r130[i].h = h;
        r130[i].x = x;
        if (m_134[i])
            m_130[i].w = w;
        else {
            r120[j].y = y;
            r120[j].h = h;
            r120[j].w = w - k + 1;
            r120[j].x = k + x - 1;
            r130[i].w = k;
            j++;
        }
        y += m_130[i].h - 1;
        i++;
    } while (1);
    m_108 = x;
    m_10c = y;
    m_110 = w;
    m_114 = m_18 - y;
}

inline float SW37_Len(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }

// FUNCTION: GAME 0x100b3060
void GAM_100b3060(const float *v, float *m)
{
    float len = SW37_Len(v[0], v[1], v[2]);
    if (len > 0.0f) {
        float c = (float)cos(len);
        float s = (float)sin(len);
        float t = 1.0f - c;
        float k = 1.0f / len;
        float x = k * v[0];
        float y = k * v[1];
        float z = k * v[2];
        float xx = x * x * t;
        float yy = y * y * t;
        float zz = z * z * t;
        float xy = y * x * t;
        float xz = z * x * t;
        float yz = z * y * t;
        float xs = x * s;
        float ys = y * s;
        float zs = z * s;
        m[0] = xx + c;
        m[1] = zs + xy;
        m[2] = xz - ys;
        m[3] = 0;
        m[4] = xy - zs;
        m[5] = yy + c;
        m[6] = xs + yz;
        m[7] = 0;
        m[8] = ys + xz;
        m[9] = yz - xs;
        m[10] = zz + c;
        m[11] = 0;
        m[12] = 0;
        m[13] = 0;
        m[14] = 0;
        m[15] = 1.0f;
    } else {
        memset(m, 0, 16 * sizeof(float));
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }
}

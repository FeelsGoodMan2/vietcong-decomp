// Swarm 55: scroll bar layout.
#include <windows.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_Round(float x);                             // 0x10023d80
int GAM_10013930(int a, void *w, int msg, int v);   // 0x10013930

struct s_GAM_box {
    int x, y, w, h;
};

struct s_GAM_rcInit {
    s_GAM_box m_rc;                 // +0x00
    int m_10;
    int m_14;
    void *m_18;                     // +0x18
    void *m_1c;
    void *m_20;
    void *m_24;
};

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
    int Get(int key, c_GAM_ref8 **out);             // 0x10003ca0
};

class c_GAM_btn {
public:
    c_GAM_btn(s_GAM_rcInit *p);                     // 0x10009bc0
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Move(int x, int y);                // +0x10
    virtual void Size(int w, int h);                // +0x14
    void Release();                                 // 0x100018a0
    int SetSlot(unsigned int i, int v);             // 0x10002b20
    int SetRes(c_GAM_ref8 *r, unsigned int i);      // 0x1000a000
    void Set144(int v);                             // 0x1000a140

    int _04[0x51];
};

class c_GUI_scroll {
public:
    void Recalc();

    int _00[5];
    int m_14;                       // +0x14
    int m_18;                       // +0x18
    int _1c;
    c_GAM_styleR *m_20;             // +0x20
    int _24[0x34];
    c_GAM_btn *m_f4;                // +0xf4
    c_GAM_btn *m_f8;                // +0xf8
    float m_fc;                     // +0xfc
    float m_100;                    // +0x100
    float m_104;                    // +0x104
    int _108;
    float m_10c;                    // +0x10c
    int _110;
    int m_114;                      // +0x114
    int m_118;                      // +0x118
    int m_11c;                      // +0x11c
    int m_120;                      // +0x120
    int m_124;                      // +0x124
    int _128;
    int m_12c;                      // +0x12c
    int m_130;                      // +0x130
    int _134[2];
    int m_13c;                      // +0x13c
};

// STUB: GAME 0x10013c10 stack slots of the button rects
void c_GUI_scroll::Recalc()
{
    int flags = m_130;
    m_11c = (flags & 1) ? m_14 : m_18;
    if (flags & 4) {
        if (m_f4) {
            m_f4->Release();
            m_f4 = 0;
        }
        if (m_f8) {
            m_f8->Release();
            m_f8 = 0;
        }
        m_114 = 0;
        m_118 = 0;
    } else {
        int x2, y2, w, h, cross, along;
        if (flags & 1) {
            h = m_18;
            w = m_14;
            cross = h;
            along = w;
            y2 = 0;
        } else {
            cross = m_14;
            along = m_18;
            w = m_14;
            x2 = 0;
        }
        m_20->GetMetric(0x16, &m_114);
        if (m_114 > cross)
            m_114 = cross;
        if (m_114 > along / 2)
            m_114 = along / 2;
        int id1, id2, id3, id4;
        if (m_130 & 1) {
            w = m_114;
            x2 = m_14 - w;
            id1 = 5;
            id3 = 7;
            id2 = 6;
            id4 = 8;
        } else {
            h = m_114;
            y2 = m_18 - h;
            id1 = 1;
            id3 = 3;
            id2 = 2;
            id4 = 4;
        }
        if (!m_f4) {
            s_GAM_rcInit s;
            GAM_ZeroMem(&s, sizeof s);
            s.m_rc.x = x2;
            s.m_rc.y = y2;
            s.m_rc.w = w;
            s.m_rc.h = h;
            s.m_10 = 0;
            s.m_24 = this;
            s.m_20 = (void *)GAM_10013930;
            s.m_1c = m_20;
            s.m_18 = this;
            s.m_rc.x = 0;
            s.m_rc.y = 0;
            m_f4 = new c_GAM_btn(&s);
            int n;
            m_20->GetMetric(0x1f, &n);
            m_f4->SetSlot(2, n);
            m_f4->Set144(4);
        } else
            m_f4->Size(w, h);
        if (!m_f8) {
            s_GAM_rcInit s;
            GAM_ZeroMem(&s, sizeof s);
            s.m_10 = 0;
            s.m_24 = this;
            s.m_20 = (void *)GAM_10013930;
            s.m_1c = m_20;
            s.m_18 = this;
            s.m_rc.x = x2;
            s.m_rc.y = y2;
            s.m_rc.w = w;
            s.m_rc.h = h;
            m_f8 = new c_GAM_btn(&s);
            int n;
            m_20->GetMetric(0x1f, &n);
            m_f8->SetSlot(2, n);
            m_f8->Set144(4);
        } else {
            m_f8->Size(w, h);
            m_f8->Move(x2, y2);
        }
        if (m_13c) {
            c_GAM_ref8 *r;
            if (!m_20->Get(id3, &r)) {
                m_f8->SetRes(r, 0);
                m_f8->SetRes(r, 6);
                r->Release();
            }
            if (!m_20->Get(id4, &r)) {
                m_f8->SetRes(r, 4);
                m_f8->SetRes(r, 7);
                r->Release();
            }
            if (!m_20->Get(id1, &r)) {
                m_f4->SetRes(r, 0);
                m_f4->SetRes(r, 6);
                r->Release();
            }
            if (!m_20->Get(id2, &r)) {
                m_f4->SetRes(r, 4);
                m_f4->SetRes(r, 7);
                r->Release();
            }
            m_13c = 0;
        }
        m_118 = m_114;
        m_11c += -m_114 * 2;
    }
    if (m_12c == 2) {
        if (m_100 - m_fc > m_10c) {
            int v;
            m_20->GetMetric(0x16, &v);
            m_120 = GAM_Round((float)m_11c * m_10c / (m_100 - m_fc));
            v /= 2;
            if (m_120 < v && v < m_11c)
                m_120 = v;
        } else
            m_120 = 0;
    }
    float range = m_100 - m_fc - m_10c;
    if (range == 0.0f) {
        m_124 = 0;
        return;
    }
    m_124 = GAM_Round((float)(m_11c - m_120) * ((m_104 - m_fc) / range));
}

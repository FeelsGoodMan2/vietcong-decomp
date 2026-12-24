// Worker 71: painting of the list box.
#include <windows.h>

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};
class c_GAM_str {
public:
    char *Get();                                    // 0x10003df0
    char *m_str;
};
class c_GAM_sl6 {
public:
    void Get(int *o);                               // 0x10014830
};
class c_GAM_pair {
public:
    void GetSize(int *a, int *b);                   // 0x10003010
};
class c_GAM_ref8 {
public:
    void Set14(int v);                              // 0x100060f0
};
class c_GAM_bmp32 {
public:
    void FillRect(RECT *r);                         // 0x10005a60
};
class c_GAM_5a60 {
public:
    int Func_10005b00(int a, int b, int c, int d);  // 0x10005b00
};
class c_GUI_bitmap {
public:
    void DrawLine(int x0, int y0, int x1, int y1);  // 0x10006400
};
class c_GAM_rectNode {
public:
    int Invalidate(const RECT *r);                  // 0x10001a20
};
class c_GAM_fwd {
public:
    int Func_10007680(int a, int b, int c);         // 0x10007680
    int Func_10008400(int a, int b, int c, int d);  // 0x10008400
    int _00[6];
    int m_18;                       // line height
};

struct s_GUI_li {
    int m_00;                       // flags: 1 selected, 2 disabled
    int m_04;
    c_GAM_str m_08;
    int _0c;
    int m_10;                       // height
    int m_14;                       // color
};

class c_GUI_list2 {
public:
    void Func_1000ef20();
    int _00[3];
    RECT m_rc;                      // +0x0c
    c_GAM_ref8 *m_1c;               // canvas
    int _20[3];
    unsigned int m_2c;
    unsigned int m_30;              // alignment of the text
    int _34[7];
    int m_50, m_54, m_58, m_5c;
    int _60;
    int m_64;
    int _68;
    int m_6c;
    int _70[4];
    int m_80;
    int _84;
    int m_88;
    int _8c[0x19];
    unsigned int m_f0;
    unsigned int m_f4;              // selected
    int _f8[2];
    unsigned int m_100;             // first shown
    int m_104;                      // scrollbar shown
    int m_108;                      // own item colors
    int _10c;
    int m_110;                      // head height
    c_GAM_str m_114;                // head text
    int _118;
    c_GAM_fwd *m_11c;               // font
    s_GUI_li **m_120;
    int _124;
    unsigned int m_128;             // items
    c_GAM_sl6 *m_12c;               // scrollbar
};

// STUB: GAME 0x1000ef20 register choice of y and the zero register, small block order
void c_GUI_list2::Func_1000ef20()
{
    int w = 0;
    int h = 0;
    int selY = 0;
    int sbw = 0;
    int sbh = 0;
    int found = 0;
    int y = 0;
    RECT rc;
    if (m_104) {
        RECT r = m_rc;
        ((c_GAM_pair *)m_12c)->GetSize(&w, &h);
        r.right = m_rc.right;
        r.left = m_rc.right - w;
        m_1c->Set14(0);
        ((c_GAM_bmp32 *)m_1c)->FillRect(&r);
    }

    c_GAM_fwd *font = m_11c;
    if (font) {
        int fh = font->m_18;
        s_GUI_scrollInfo s;
        m_12c->Get((int *)&s);
        ((c_GAM_pair *)m_12c)->GetSize(&sbw, &sbh);
        if (!m_104) {
            sbh = 0;
            sbw = 0;
        } else
            sbw--;
        if (m_f0 & 0x80000) {
            m_1c->Set14(m_50);
            ((c_GAM_5a60 *)m_1c)->Func_10005b00(1, 1, m_rc.right - sbw - 1, m_110);
            rc.left = 3;
            rc.top = (unsigned int)(m_110 - fh) >> 1;
            font->Func_10007680((int)m_114.Get(), (int)&rc, 0);
            rc.right = m_rc.right;
            font->Func_10008400((int)m_1c, m_6c, (int)m_114.Get(), (int)&rc);
            m_1c->Set14(m_58);
            y = m_110;
            ((c_GUI_bitmap *)m_1c)->DrawLine(0, y, m_rc.right - sbw - 1, y);
        }

        unsigned int end = m_128;
        unsigned int i = m_100;
        int page = (int)s.m_page;
        if (page && end - i > (unsigned int)page)
            end = i + page;
        for (; i < end; i++) {
            rc.left = 0;
            rc.top = 0;
            font->Func_10007680((int)m_120[i]->m_08.Get(), (int)&rc, 0);
            h = ((unsigned int)(m_120[i]->m_10 - rc.bottom - 1) >> 1) + y;
            w = rc.left + 2;
            if (m_30 & 2)
                w = m_rc.right - rc.right - sbw - 2;
            if (m_30 & 0x10)
                w = (m_rc.right - rc.right - sbw - 2) / 2;
            if (m_30 & 4)
                h = y;
            if (m_30 & 8)
                h = m_120[i]->m_10 - rc.bottom + y - 1;
            s_GUI_li *it = m_120[i];
            if (it->m_00 & 1) {
                m_1c->Set14(m_5c);
                ((c_GAM_5a60 *)m_1c)->Func_10005b00(rc.left + 1, y + 1, m_rc.right - sbw - 1, m_120[i]->m_10 + y);
                RECT tr;
                tr.left = w + 2;
                tr.top = h;
                tr.right = m_rc.right - sbw - 1;
                tr.bottom = m_120[i]->m_10 + h;
                if (m_120[i]->m_00 & 2)
                    font->Func_10008400((int)m_1c, m_88, (int)m_120[i]->m_08.Get(), (int)&tr);
                else
                    font->Func_10008400((int)m_1c, m_80, (int)m_120[i]->m_08.Get(), (int)&tr);
            } else {
                if (!(it->m_00 & 2)) {
                    if (m_108)
                        m_1c->Set14(it->m_14);
                    else
                        m_1c->Set14(m_54);
                } else
                    m_1c->Set14(m_64);
                if (m_2c & 0x40000000)
                    ((c_GAM_5a60 *)m_1c)->Func_10005b00(rc.left + 1, y + 1, m_rc.right - sbw - 1, m_120[i]->m_10 + y);
                else
                    ((c_GAM_5a60 *)m_1c)->Func_10005b00(rc.left + 1, y, m_rc.right - sbw - 1, m_120[i]->m_10 + y);
                RECT tr;
                tr.left = w + 2;
                tr.top = h;
                tr.right = m_rc.right - sbw - 1;
                tr.bottom = m_120[i]->m_10 + h;
                font->Func_10008400((int)m_1c, m_80, (int)m_120[i]->m_08.Get(), (int)&tr);
            }
            if (i == m_f4) {
                found = 1;
                selY = y;
            }
            y += m_120[i]->m_10;
            if (y >= m_rc.bottom)
                break;
            if (m_2c & 0x40000000) {
                m_1c->Set14(m_58);
                ((c_GUI_bitmap *)m_1c)->DrawLine(0, y, m_rc.right - sbw - 1, y);
            }
        }

        if (m_f4 != 0xeeeeeeee && found) {
            m_1c->Set14(m_58);
            ((c_GUI_bitmap *)m_1c)->DrawLine(rc.left + 1, selY, m_rc.right - sbw - 2, selY);
            int y2 = m_120[m_f4]->m_10 + selY;
            ((c_GUI_bitmap *)m_1c)->DrawLine(rc.left + 1, y2, m_rc.right - sbw - 2, y2);
        }

        rc = m_rc;
        rc.top = y;
        m_1c->Set14(m_54);
        if (!(m_2c & 0x40000000) && m_f4 + 1 != m_128)
            ((c_GAM_5a60 *)m_1c)->Func_10005b00(rc.left, rc.top, m_rc.right - sbw - 1, rc.bottom);
        else
            ((c_GAM_5a60 *)m_1c)->Func_10005b00(rc.left, rc.top + 1, m_rc.right - sbw - 1, rc.bottom);
    }

    if (m_2c & 0x80000000) {
        m_1c->Set14(m_58);
        ((c_GUI_bitmap *)m_1c)->DrawLine(0, 0, m_rc.right, 0);
        ((c_GUI_bitmap *)m_1c)->DrawLine(0, 0, 0, m_rc.bottom);
        ((c_GUI_bitmap *)m_1c)->DrawLine(m_rc.right - 1, 0, m_rc.right - 1, m_rc.bottom);
        ((c_GUI_bitmap *)m_1c)->DrawLine(0, m_rc.bottom - 1, m_rc.right, m_rc.bottom - 1);
    }
    rc.left = 0;
    rc.top = 0;
    rc.right = m_rc.right;
    rc.bottom = m_rc.bottom;
    ((c_GAM_rectNode *)this)->Invalidate(&rc);
}

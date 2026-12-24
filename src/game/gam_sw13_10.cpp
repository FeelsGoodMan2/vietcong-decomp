// GUI controls: background picture and edit line drawing.
#include <windows.h>

void *operator new(unsigned int n);                 // 0x101d527d
void operator delete(void *p);                      // 0x101d5272
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void GAM_FillMem(void *p, int elsz, unsigned int count, int value); // 0x10023150
int GAM_wcslen(const unsigned short *s);            // 0x10023990

class c_GUI_bmpA {
public:
    void Blit(c_GUI_bmpA *dst, int x, int y, int sx, int sy, int w, int h); // 0x10005770
    void Clear(RECT *r);                            // 0x10005a60
    void Fill(int x0, int y0, int x1, int y1);      // 0x10005b00
    void SetColor(int c);                           // 0x100060f0
    void Line(int x0, int y0, int x1, int y1);      // 0x10006400
    void GetSize(int *w, int *h);                   // 0x10006500
};
class c_GUI_fontA {
public:
    void Release();                                 // 0x100054f0
    int PutText(c_GUI_bmpA *dst, int col, int x, int y, unsigned short *s); // 0x10007470
    int CalcRectA(char *s, RECT *r, int f);         // 0x10007660
    int CalcRect(unsigned short *s, RECT *r, int f); // 0x10007680
};
class c_GUI_styleA {
public:
    int GetMetric(int id, void *out);               // 0x10003320
};
class c_GUI_wndA {
public:
    void Flush(RECT *r);                            // 0x10001a20
    void GetSize(int *w, int *h);                   // 0x10003010
    void GetPos(int *x, int *y);                    // 0x10003030
    int _00[3];
    RECT m_c;
    c_GUI_bmpA *m_1c;
    c_GUI_styleA *m_20;
    int _24;
    unsigned int m_28;
    unsigned int m_2c;
    int _30[7];
    int m_4c;
    int _50[2];
    int m_58;
    int m_5c;
    int _60;
    int m_64;
    int _68[2];
    int m_70;
    int _74[5];
    int m_88;
    int _8c[25];
};

class c_GUI_pictA : public c_GUI_wndA {
public:
    void Draw();
    c_GUI_wndA *m_f0;
    c_GUI_wndA *m_f4;
    int m_f8;
    int m_fc;
    int *m_100;
    unsigned int m_104;
    c_GUI_bmpA *m_108;
};

// STUB: GAME 0x10004610 w/h stack slots swapped, register use in the centring part
void c_GUI_pictA::Draw()
{
    RECT r, q;
    if (!(m_104 & 0x100)) {
        if (m_2c & 0x80000000) {
            r.left = 1;
            r.top = 1;
            r.right = m_c.right - 1;
            r.bottom = m_c.bottom - 1;
        } else {
            r.left = 0;
            r.top = 0;
            r.right = m_c.right;
            r.bottom = m_c.bottom;
        }
        if (m_104 & 0x10) {
            int n = 0;
            if (m_f0) {
                n = 1;
                m_f0->GetPos((int *)&q.left, (int *)&q.top);
                m_f0->GetSize((int *)&q.right, (int *)&q.bottom);
                q.right += q.left;
                q.bottom += q.top;
                m_1c->SetColor(0);
                m_1c->Clear(&q);
                r.bottom = q.top;
            }
            if (m_f4) {
                n++;
                m_f4->GetPos((int *)&q.left, (int *)&q.top);
                m_f4->GetSize((int *)&q.right, (int *)&q.bottom);
                q.right += q.left;
                q.bottom += q.top;
                m_1c->SetColor(0);
                m_1c->Clear(&q);
                r.right = q.left;
            }
            if (n == 2) {
                m_1c->SetColor(*m_100);
                m_1c->Fill(q.left, q.bottom, q.right, q.right - q.left + q.bottom);
            }
        }
        if (!m_108) {
            m_1c->SetColor(*m_100);
            m_1c->Clear(&r);
        } else {
            int h, w;
            m_108->GetSize(&w, &h);
            if (m_104 & 1) {
                for (int x = r.left; x < r.right; x += w)
                    for (int y = r.top; y < r.bottom; y += h)
                        m_108->Blit(m_1c, x, y, 0, 0, w, h);
            } else {
                m_1c->SetColor(*m_100);
                if (!(m_104 & 0x10) && (m_104 & 2)) {
                    q.left = (m_c.right - w) / 2;
                    q.top = (m_c.bottom - h) / 2;
                    q.right = q.left + w;
                    q.bottom = q.top + h;
                } else {
                    q.left = r.left;
                    q.top = r.top;
                    q.right = r.left + w;
                    q.bottom = r.top + h;
                }
                if (q.right > r.right)
                    q.right = r.right;
                if (q.bottom > r.bottom)
                    q.bottom = r.bottom;
                if (q.left > r.left)
                    m_1c->Fill(r.left, r.top, q.left, r.bottom);
                if (q.top > r.top)
                    m_1c->Fill(q.left, r.top, q.right, q.top);
                if (q.right < r.right)
                    m_1c->Fill(q.right, r.top, r.right, r.bottom);
                if (q.bottom < r.bottom)
                    m_1c->Fill(q.left, q.bottom, q.right, r.bottom);
                m_108->Blit(m_1c, q.left, q.top, m_f8, m_fc, q.right - q.left, q.bottom - q.top);
            }
        }
        if (m_2c & 0x80000000) {
            m_1c->SetColor(m_58);
            m_1c->Line(0, 0, m_c.right - 1, 0);
            m_1c->Line(m_c.right - 1, 1, m_c.right - 1, m_c.bottom - 2);
            m_1c->Line(m_c.right - 1, m_c.bottom - 1, 0, m_c.bottom - 1);
            m_1c->Line(0, m_c.bottom - 2, 0, 1);
        }
        if (m_28 & 8)
            m_1c->Line(0, 0, m_c.right - 1, m_c.bottom - 1);
    }
    Flush(&m_c);
}

class c_GUI_editA : public c_GUI_wndA {
public:
    void Draw();
    unsigned short *m_f0;
    int _f4;
    unsigned short m_f8;
    unsigned short _fa;
    int _fc[2];
    int m_104;
    int m_108;
    unsigned int m_10c;
    unsigned int m_110;
    int _114[2];
    int m_11c;
    int _120[2];
    int m_128;
};

inline int GUI_TextWidth(c_GUI_fontA *font, unsigned short *buf, int n)
{
    RECT q;
    unsigned short c = buf[n];
    buf[n] = 0;
    q.left = 0;
    q.top = 0;
    font->CalcRect(buf, &q, 0);
    buf[n] = c;
    return q.right - q.left;
}

// STUB: GAME 0x1000d560 scheduling around the two selection width calls
void c_GUI_editA::Draw()
{
    c_GUI_fontA *font;
    int fg, bg;
    if (m_28 & 0x40) {
        fg = m_88;
        bg = m_64;
    } else {
        fg = m_70;
        bg = m_4c;
    }
    m_1c->SetColor(bg);
    m_1c->Fill(0, 0, m_c.right, m_c.bottom);
    if (!m_20->GetMetric(0x11, &font)) {
        RECT r, cur, full;
        int x1, x2;
        int len = m_104;
        unsigned short *buf = (unsigned short *)operator new(len * 2 + 2);
        if (!m_f8)
            GAM_CopyMem(buf, m_f0, len * 2 + 2);
        else {
            GAM_FillMem(buf, 2, len, m_f8);
            buf[len] = 0;
        }
        unsigned int a, b;
        if (m_10c > m_110) {
            a = m_110;
            b = m_10c;
        } else {
            a = m_10c;
            b = m_110;
        }
        if (a != b) {
            RECT q;
            unsigned short c = buf[a];
            buf[a] = 0;
            q.left = 0;
            q.top = 0;
            font->CalcRect(buf, &q, 0);
            buf[a] = c;
            x1 = q.right - q.left;
            unsigned short c2 = buf[b];
            buf[b] = 0;
            q.left = 0;
            q.top = 0;
            font->CalcRect(buf, &q, 0);
            buf[b] = c2;
            x2 = q.right - q.left;
        } else
            x2 = x1 = 0;
        int k = m_108;
        unsigned short c = buf[k];
        buf[k] = 0;
        cur.left = 0;
        cur.top = 0;
        font->CalcRect(buf, &cur, 0);
        buf[k] = c;
        int w = cur.right - cur.left;
        while (m_128 + w >= m_c.right)
            m_128 -= 50;
        while (m_128 + w < 0)
            m_128 += 50;
        full.left = 0;
        full.top = 0;
        font->CalcRect(buf, &full, 0);
        r = m_c;
        r.left = m_128 + full.left + 2;
        if (m_2c & 0x80000000) {
            r.left++;
            r.top++;
            r.right--;
            r.bottom--;
        }
        if (m_10c != m_110 || m_10c != 0) {
            m_1c->SetColor(m_5c);
            m_1c->Fill(m_128 + x1 + 2, r.top, m_128 + x2 + 2, m_c.bottom - r.top);
            m_1c->SetColor(m_58);
        }
        font->CalcRect(buf, &r, 0x20);
        font->PutText(m_1c, fg, r.left, r.top, buf);
        if (m_11c) {
            m_1c->SetColor(m_70);
            if (!GAM_wcslen(buf)) {
                cur.left = 0;
                cur.top = 0;
                font->CalcRectA("A", &cur, 0);
                int d = (m_c.bottom - cur.bottom) / 2;
                m_1c->Line(2, d + cur.top + 1, 2, m_c.bottom - d - 2);
            } else
                m_1c->Line(m_128 + cur.right + 2, r.top + cur.top + 1, m_128 + cur.right + 2, m_c.bottom - r.top - 2);
        }
        font->Release();
        operator delete(buf);
    }
    if (m_2c & 0x80000000) {
        m_1c->SetColor(m_58);
        m_1c->Line(0, 0, m_c.right - 1, 0);
        m_1c->Line(0, 0, 0, m_c.bottom - 1);
        m_1c->Line(m_c.right - 1, 0, m_c.right - 1, m_c.bottom - 1);
        m_1c->Line(0, m_c.bottom - 1, m_c.right - 1, m_c.bottom - 1);
    }
    {
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = m_c.right;
    rc.bottom = m_c.bottom;
    Flush(&rc);
    }
}

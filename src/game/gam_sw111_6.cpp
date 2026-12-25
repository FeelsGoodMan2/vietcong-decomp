// Keyboard input of the text field.

class c_GUI_wndSend { public: int SendQ(int msg, int a, int b); };              // 0x100027c0
class c_GUI_scroll { public: int SetSel(unsigned int a, unsigned int b); };     // 0x1000c510
class c_GAM_node { public: void MarkDirty(); void Func_10002620(int a); };      // 0x10003170 0x10002620
class c_GUI_styleR { public: int GetMetric(unsigned int id, void *out); };      // 0x10003320
class c_GAM_c210 {
public:
    int SetPos(int v);                              // 0x1000c4c0
    int GetSel(unsigned int *a, unsigned int *b);   // 0x1000c5c0
};
int GAM_10023a30();                                 // 0x10023a30
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void GAM_MoveMemBack(void *dst, const void *src, unsigned int n); // 0x100231e0

class c_GUI_inputR {
public:
    int OnKey(int msg, int a, int b);

    int Sel(unsigned int a, unsigned int b) { return ((c_GUI_scroll *)this)->SetSel(a, b); }
    void Dirty() { ((c_GAM_node *)this)->MarkDirty(); }
    __forceinline int SetPos(int v)                 // inline copy of 0x1000c4c0
    {
        if (v <= m_104 && v >= 0) {
            m_108 = v;
            m_120 = GAM_10023a30();
            m_11c = m_118 != 2;
            return 1;
        }
        return 0;
    }
    __forceinline int GetSel(unsigned int *a, unsigned int *b) // inline copy of 0x1000c5c0
    {
        unsigned int s = m_10c;
        unsigned int e = m_110;
        if (s == e && !s)
            return 0;
        if (*a < *b) {
            *a = s;
            *b = m_110;
        } else {
            *a = m_110;
            *b = m_10c;
        }
        return 1;
    }
    __forceinline void Delete(unsigned int p, unsigned int n)
    {
        if (p != -1 && p != m_104 && n && m_118 != 2) {
            unsigned short *d = m_f0 + p;
            unsigned int k = m_104 - n - p;
            GAM_CopyMem(d, d + n, k * 2);
            GAM_ZeroMem(d + k, m_104 * 2 - (k + p) * 2);
            m_104 -= n;
            ((c_GUI_wndSend *)this)->SendQ(0x802, m_108, m_104);
        }
    }
    __forceinline void Insert(unsigned short c)
    {
        if ((unsigned int)(m_104 + 1) < m_f4 && m_118 != 2) {
            unsigned short *d = m_f0 + m_108;
            GAM_MoveMemBack(d + 1, d, m_104 * 2 - m_108 * 2);
            m_f0[m_108] = c;
            m_104++;
            m_108++;
            ((c_GUI_wndSend *)this)->SendQ(0x802, m_108, m_104);
            Dirty();
        }
    }
    void KeySound()
    {
        int snd;
        m_20->GetMetric(0x21, &snd);
        ((c_GAM_node *)this)->Func_10002620(snd);
    }

    int _0[8];
    c_GUI_styleR *m_20;
    int _24[0x33];
    unsigned short *m_f0;                           // text
    unsigned int m_f4;                              // capacity
    int _f8[3];
    int m_104;                                      // length
    unsigned int m_108;                             // caret
    unsigned int m_10c, m_110;                      // selection
    int _114;
    int m_118;                                      // 2: read only
    int m_11c, m_120;                               // caret visible, time of its last change
};

#define KEY_SHIFT 0x80000

// a: character | 0x10000 or virtual key | modifiers
// STUB: GAME 0x1000cb10 merging of the case tails
int c_GUI_inputR::OnKey(int msg, int a, int b)
{
    unsigned int lo = 0, hi = 0;
    switch (msg) {
    case 0x10:
        if (a & 0x10000) {
            a &= 0xff;
            if (GetSel(&lo, &hi)) {
                if (lo > hi) {
                    unsigned int t = lo;
                    lo = hi;
                    hi = t;
                }
                Delete(lo, hi - lo);
                SetPos(lo);
                Sel(0, 0);
                Dirty();
            }
            Insert((unsigned short)a);
        } else {
            if (!m_104)
                return 1;
            switch (a & 0xffff) {
            case 8:                                 // backspace
                if (GetSel(&lo, &hi)) {
                    if (lo > hi) {
                        unsigned int t = lo;
                        lo = hi;
                        hi = t;
                    }
                    Delete(lo, hi - lo);
                    SetPos(lo);
                    Sel(0, 0);
                    Dirty();
                    KeySound();
                    return 1;
                }
                Delete(m_108 - 1, 1);
                SetPos(m_108 - 1);
                Dirty();
                break;
            case 46:
                if (GetSel(&lo, &hi)) {
                    if (lo > hi) {
                        unsigned int t = lo;
                        lo = hi;
                        hi = t;
                    }
                    Delete(lo, hi - lo);
                    SetPos(lo);
                    Sel(0, 0);
                    Dirty();
                    Dirty();
                    break;
                }
                Delete(m_108, 1);
                Dirty();
                KeySound();
                return 1;
            case 0x25:                              // left, up
            case 0x26:
                if (a & KEY_SHIFT) {
                    if (GetSel(&lo, &hi)) {
                        if (m_108 > 0)
                            Sel(-1, m_108 - 1);
                        SetPos(m_108 - 1);
                        Dirty();
                        return 1;
                    } else {
                        Sel(m_108, m_108 - 1);
                        SetPos(m_108 - 1);
                        Dirty();
                        return 1;
                    }
                } else {
                    Sel(0, 0);
                    SetPos(m_108 - 1);
                    Dirty();
                    return 1;
                }
            case 0x27:                              // right, down
            case 0x28:
                if (a & KEY_SHIFT) {
                    if (GetSel(&lo, &hi)) {
                        if (m_108 < m_104)
                            Sel(-1, m_108 + 1);
                        SetPos(m_108 + 1);
                        Dirty();
                        return 1;
                    } else {
                        Sel(m_108, m_108 + 1);
                        SetPos(m_108 + 1);
                        Dirty();
                        return 1;
                    }
                } else {
                    Sel(0, 0);
                    SetPos(m_108 + 1);
                    Dirty();
                    return 1;
                }
            case 0x24:                              // home
                if (a & KEY_SHIFT) {
                    if (GetSel(&lo, &hi)) {
                        Sel(-1, 0);
                        SetPos(0);
                        Dirty();
                        return 1;
                    } else {
                        Sel(m_108, 0);
                        ((c_GAM_c210 *)this)->SetPos(0);
                        Dirty();
                        return 1;
                    }
                } else {
                    Sel(0, 0);
                    ((c_GAM_c210 *)this)->SetPos(0);
                    Dirty();
                    return 1;
                }
            case 0x23:                              // end
                if (a & KEY_SHIFT) {
                    if (((c_GAM_c210 *)this)->GetSel(&lo, &hi))
                        Sel(-1, m_104);
                    else
                        Sel(m_108, m_104);
                    ((c_GAM_c210 *)this)->SetPos(m_104);
                    Dirty();
                    return 1;
                } else {
                    Sel(0, 0);
                    ((c_GAM_c210 *)this)->SetPos(m_104);
                    Dirty();
                    return 1;
                }
            default:
                return 1;
            }
        }
        KeySound();
        return 1;
    case 0x11:
        return 1;
    }
    return 0;
}

// Style metrics, bitmap stretch and file records, slider and label drawing, window messages, spline tangents.
#include <windows.h>
#include <string.h>

void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void GAM_FillMem(void *p, int elsz, unsigned int count, int value); // 0x10023150
void *GAM_AllocDbg(unsigned int n, const char *where, int tag); // 0x10023130
void GAM_FreeDbg(void *p);                          // 0x10023140
int GUI_RectClip(int *a, int *b);                   // 0x10004a90
struct s_GUI_part { int m_00, m_len; int m_flags; };
int GUI_HashList(void *h, void ***list, unsigned int *n); // 0x10023c40
int GUI_HashGet(void *h, void *k, s_GUI_part **out); // 0x10023b60
int GUI_HashDel(void *h, void *k);                  // 0x10023ba0
void GUI_HashListFree(void *list);                  // 0x10023c60
int GUI_HashAt(void *h, int i, void **key, void **out); // 0x10023b80
int GUI_HashEnd(void *h, void *k, int c);           // 0x10023bc0

class c_GUI_canvasR {
public:
    void SetColor(int c);                           // 0x100060f0
    void Line(int x0, int y0, int x1, int y1);      // 0x10006400
    void Clear(RECT *r);                            // 0x10005a60
    void Frame(RECT *r, int c);                     // 0x10005ba0
    void FrameRect(const RECT *r);                  // 0x10005b40
};
class c_GUI_fontR {
public:
    int Acquire();                                  // 0x100054e0
    int Draw(c_GUI_canvasR *c, int col, int x, int y, char *s); // 0x10007470
    int DrawIn(c_GUI_canvasR *c, int col, char *s, RECT *r); // 0x10008400
    int Measure(char *s, RECT *r, int f);           // 0x10007680
    int _00[6];
    int m_18;
};
class c_GUI_bmpR {
public:
    void GetRange(int *a, int *b);                  // 0x10006500
    void Blit(c_GUI_canvasR *src, int x, int y, int sx, int sy, int w, int h); // 0x100057c0
};

class c_GUI_styleR {
public:
    int GetMetric(unsigned int id, void *out);
    int _00[3];
    int m_0c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28;
    int m_2c, m_30, m_34, m_38, m_3c, m_40, m_44, m_48, m_4c, m_50, m_54, m_58, m_5c;
    int m_60, m_64, m_68, m_6c, m_70, m_74, m_78, m_7c, m_80, m_84, m_88, m_8c;
    int m_90;
    c_GUI_fontR *m_94, *m_98, *m_9c;
};

// FUNCTION: GAME 0x10003320
int c_GUI_styleR::GetMetric(unsigned int id, void *out)
{
    switch (id) {
    case 8: *(int *)out = m_2c; break;
    case 0xb: *(int *)out = m_30; break;
    case 0xd: *(int *)out = m_34; break;
    case 9: *(int *)out = m_38; break;
    case 0xa: *(int *)out = m_3c; break;
    case 0xe: *(int *)out = m_40; break;
    case 0xc: *(int *)out = m_44; break;
    case 0xf: *(int *)out = m_48; break;
    case 0x10: *(int *)out = m_4c; break;
    case 0: *(int *)out = m_50; break;
    case 4: *(int *)out = m_5c; break;
    case 1: *(int *)out = m_54; break;
    case 3: *(int *)out = m_58; break;
    case 5: *(int *)out = m_60; break;
    case 6: *(int *)out = m_64; break;
    case 7: *(int *)out = m_68; break;
    case 0x11:
        if (!m_94)
            return 9;
        *(c_GUI_fontR **)out = m_94;
        m_94->Acquire();
        break;
    case 0x12:
        if (!m_98)
            return 9;
        *(c_GUI_fontR **)out = m_98;
        m_98->Acquire();
        break;
    case 0x13:
        if (!m_9c)
            return 9;
        *(c_GUI_fontR **)out = m_9c;
        m_9c->Acquire();
        break;
    case 0x15: *(int *)out = m_80; break;
    case 0x16: *(int *)out = m_84; break;
    case 0x17: *(int *)out = m_88; break;
    case 0x18: *(int *)out = m_8c; break;
    case 0x19: *(int *)out = m_90; break;
    case 0x14: *(int *)out = m_6c; break;
    case 0x24: *(int *)out = m_70; break;
    case 0x25: *(int *)out = m_74; break;
    case 0x1b: *(int *)out = m_78; break;
    case 0x1a: *(int *)out = m_7c; break;
    case 0x1c: *(int *)out = m_0c; break;
    case 0x1d: *(int *)out = m_10; break;
    case 0x1e: *(int *)out = m_14; break;
    case 0x1f: *(int *)out = m_18; break;
    case 0x20: *(int *)out = m_1c; break;
    case 0x21: *(int *)out = m_28; break;
    case 0x22: *(int *)out = m_20; break;
    case 0x23: *(int *)out = m_24; break;
    default:
        return 7;
    }
    return 0;
}

struct s_REC_hdrR { unsigned int m_magic, m_04, m_08, m_size, m_pos, m_type; int m_data[4]; };
struct s_REC_keyR { int m_00, m_04; char *m_08; };
class c_REC_fileR {
public:
    int BeginRaw(int *id);                          // 0x10009870
    int Begin(s_REC_keyR *k);                       // 0x100095f0
    int Seek(s_REC_keyR *k);                        // 0x10009760
    int Find(int *id, void **data, int *size);      // 0x10009970
    int EndRaw();                                   // 0x10009a00
    char *Put(void *p, unsigned int n);             // 0x10009b50
    char *PutI(void *p, unsigned int n)
    {
        char *d;
        if (m_14 + n > m_18) {
            unsigned int g = (m_14 - m_18 + n) >> 12;
            g = (g + 1) * 0x1000;
            if (!VirtualAlloc(m_10 + m_18, g, MEM_COMMIT, PAGE_READWRITE))
                return 0;
            m_18 += g;
        }
        d = m_10 + m_14;
        GAM_CopyMem(d, p, n);
        m_14 += n;
        return d;
    }
    int WriteRaw(int *id, void *p, unsigned int n);
    int WriteRawI(int *id, void *p, unsigned int n)
    {
        int r = BeginRaw(id);
        if (r)
            return r;
        if (!m_24)
            r = 9;
        else if (!Put(p, n))
            r = 6;
        else
            return EndRaw();
        EndRawI();
        return r;
    }
    int EndRawI()
    {
        if (!m_24)
            return 9;
        if (m_20 & 0x10000000)
            m_24->m_pos = m_14 - m_24->m_size - m_24->m_pos;
        m_24 = 0;
        if (!m_28)
            m_20 &= ~0x10000000;
        return 0;
    }
    int End()
    {
        if (!m_28)
            return 9;
        if (m_20 & 0x10000000)
            m_28->m_pos = m_14 - m_28->m_size - m_28->m_pos;
        int r = GUI_HashAt(m_1c, -2, (void **)&m_28, 0);
        if (r)
            return r;
        r = GUI_HashEnd(m_1c, m_28, 0);
        if (!m_28)
            m_20 &= ~0x10000000;
        return r;
    }
    int _00[4];
    char *m_10;
    unsigned int m_14;
    unsigned int m_18;
    void *m_1c;
    unsigned int m_20;
    s_REC_hdrR *m_24;
    s_REC_hdrR *m_28;
};

// FUNCTION: GAME 0x10009a40
int c_REC_fileR::WriteRaw(int *id, void *p, unsigned int n)
{
    int r = BeginRaw(id);
    if (r)
        return r;
    if (!m_24)
        r = 9;
    else if (!PutI(p, n))
        r = 6;
    else
        return EndRawI();
    EndRawI();
    return r;
}

class c_GUI_msgR {
public:
    int CurButton(int i);
    int _00[0x3f];
    int m_fc[4];
};
// FUNCTION: GAME 0x100129c0
int c_GUI_msgR::CurButton(int i)
{
    if ((unsigned int)i < 4) {
        if (m_fc[i])
            return i;
        return CurButton(i + 1);
    }
    return CurButton(0);
}

class c_GUI_bitmapR {
public:
    void Resize(int w, int h);
    void Frame(RECT *q, int c);
    void ToDC(HDC dc, int x, int y, int *rc);
    int Load(c_REC_fileR *f, int key);
    int Save(c_REC_fileR *f, int key);
    void Line(int x0, int y0, int x1, int y1);      // 0x10006400
    int _00[4];
    unsigned int *m_10;
    int m_14;
    int m_w;
    int m_h;
};

void GUI_Shrink(unsigned int *d, int dw, int dh, unsigned int *s, int sw, int sh); // 0x10004e60
void GUI_Grow(unsigned int *d, int dw, int dh, unsigned int *s, int sw, int sh); // 0x100050a0

// FUNCTION: GAME 0x10005870
void c_GUI_bitmapR::Resize(int w, int h)
{
    unsigned int *old = m_10;
    unsigned int *t;
    if (!old || w <= 0 || h <= 0)
        return;
    int ow = m_w;
    if (w == ow && h == m_h)
        return;
    int oh = m_h;
    m_10 = 0;
    m_10 = (unsigned int *)GAM_AllocDbg(w * h * 4, "Bitmap data", 0x12341234);
    m_w = w;
    m_h = h;
    if (w <= ow) {
        if (h <= oh)
            GUI_Shrink(m_10, w, h, old, ow, oh);
        else {
            t = (unsigned int *)GAM_AllocDbg(ow * h * 4, "Stretch: tmp bitmap", 0x12341234);
            GUI_Grow(t, ow, m_h, old, ow, oh);
            GUI_Shrink(m_10, m_w, m_h, t, ow, m_h);
            GAM_FreeDbg(t);
        }
    } else {
        if (h >= oh)
            GUI_Grow(m_10, w, h, old, ow, oh);
        else {
            t = (unsigned int *)GAM_AllocDbg(oh * w * 4, "Stretch: tmp bitmap", 0x12341234);
            GUI_Grow(t, m_w, oh, old, ow, oh);
            GUI_Shrink(m_10, m_w, m_h, t, m_w, oh);
            GAM_FreeDbg(t);
        }
    }
    GAM_FreeDbg(old);
}

// FUNCTION: GAME 0x10005ba0
void c_GUI_bitmapR::Frame(RECT *q, int c)
{
    int r[4];
    int a[4];
    *(RECT *)r = *q;
    r[2]--;
    r[3]--;
    Line(r[0], r[1], r[2], r[1]);
    Line(r[2], r[1], r[2], r[3]);
    Line(r[2], r[3], r[0], r[3]);
    Line(r[0], r[3], r[0], r[1]);
    if (r[2] >= r[0] + 2 && r[3] >= r[1] + 2) {
        r[0]++;
        r[1]++;
        a[0] = 0;
        a[1] = 0;
        a[2] = m_w;
        a[3] = m_h;
        if (GUI_RectClip(a, r)) {
            unsigned int *p = m_10 + a[1] * m_w + a[0];
            for (int i = 0; i < a[3] - a[1]; i++) {
                GAM_FillMem(p, 4, a[2] - a[0], c);
                p += m_w;
            }
        }
    }
}

// FUNCTION: GAME 0x10005f90
void c_GUI_bitmapR::ToDC(HDC dc, int x, int y, int *rc)
{
    int a[4];
    BITMAPINFO bi;
    a[0] = 0;
    a[1] = 0;
    a[2] = m_w;
    a[3] = m_h;
    if (!GUI_RectClip(a, rc))
        return;
    int w = a[2] - a[0];
    int h = a[3] - a[1];
    unsigned int *buf = (unsigned int *)GAM_AllocDbg(h * w * 4, "Temporary bitmap", 0x12341234);
    if (!buf)
        return;
    unsigned int *s = m_10 + (a[3] - 1) * m_w + a[0];
    unsigned int *d = buf;
    for (int i = 0; i < h; i++) {
        GAM_CopyMem(d, s, w * 4);
        d += w;
        s -= m_w;
    }
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biHeight = h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biClrImportant = 0;
    bi.bmiHeader.biClrUsed = 0;
    bi.bmiHeader.biCompression = 0;
    bi.bmiHeader.biSizeImage = m_h * m_w * 4;
    bi.bmiHeader.biXPelsPerMeter = 0;
    bi.bmiHeader.biYPelsPerMeter = 0;
    SetDIBitsToDevice(dc, x, y, w, h, 0, 0, 0, h, buf, &bi, 0);
    GAM_FreeDbg(buf);
}

// FUNCTION: GAME 0x10004b00
void GUI_BlitCopy(unsigned int *dst, int dw, int dh, int dx, int dy, unsigned int *src, int sw, int sh, int sx, int sy, int w, int h)
{
    int r[4];
    int d[4];
    int s[4];
    s[0] = 0;
    s[1] = 0;
    s[2] = sw;
    s[3] = sh;
    r[0] = dx < 0 ? sx - dx : sx;
    r[1] = dy < 0 ? sy - dy : sy;
    r[2] = sx + w;
    r[3] = sy + h;
    if (!GUI_RectClip(s, r))
        return;
    d[0] = 0;
    d[1] = 0;
    d[2] = dw;
    d[3] = dh;
    r[0] = dx;
    r[1] = dy;
    r[2] = dx + w;
    r[3] = dy + h;
    if (!GUI_RectClip(d, r))
        return;
    int cw = s[2] - s[0];
    if (d[2] - d[0] < cw)
        cw = d[2] - d[0];
    int ch = s[3] - s[1];
    if (d[3] - d[1] < ch)
        ch = d[3] - d[1];
    dst += d[1] * dw + d[0];
    src += s[1] * sw + s[0];
    for (int i = 0; i < ch; i++) {
        GAM_CopyMem(dst, src, cw * 4);
        dst += dw;
        src += sw;
    }
}

// FUNCTION: GAME 0x10006520
int c_GUI_bitmapR::Load(c_REC_fileR *f, int key)
{
    s_REC_keyR k;
    int id, n;
    int *hd;
    void *data;
    k.m_00 = 0x1001;
    k.m_04 = key;
    k.m_08 = 0;
    if (f->Seek(&k)) {
        f->End();
        return 0;
    }
    id = 1;
    if (f->Find(&id, (void **)&hd, &n)) {
        f->End();
        return 0;
    }
    int h = hd[3];
    int w = hd[2];
    if (m_10)
        GAM_FreeDbg(m_10);
    m_10 = (unsigned int *)GAM_AllocDbg(w * h * 4, "Bitmap data", 0x12341234);
    m_w = w;
    m_h = h;
    id = 2;
    if (f->Find(&id, &data, &n)) {
        f->End();
        return 0;
    }
    GAM_CopyMem(m_10, data, n);
    f->End();
    return 1;
}

// FUNCTION: GAME 0x100068a0
int c_GUI_bitmapR::Save(c_REC_fileR *f, int key)
{
    s_REC_keyR k;
    int info[4];
    int id;
    int r;
    k.m_00 = 0x1001;
    k.m_04 = key;
    k.m_08 = 0;
    r = f->Begin(&k);
    if (r)
        return r;
    id = 1;
    info[1] = 0;
    info[0] = 0;
    info[2] = m_w;
    info[3] = m_h;
    r = f->WriteRawI(&id, info, sizeof(info));
    if (r) {
        f->End();
        return r;
    }
    id = 2;
    int n = m_w * m_h * 4;
    unsigned int *p = m_10;
    if (!f->BeginRaw(&id)) {
        if (f->m_24)
            f->Put(p, n);
        f->EndRaw();
    }
    return f->End();
}

class c_GUI_wndR {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void SetPos(int x, int y);              // +0x10
    virtual void SetSize(int w, int h);             // +0x14
    int OnMsg(int msg, unsigned int a, int b);
    int Send(int msg, int a, int b);                // 0x100027c0
    int DefMsg(int msg, int a, int b);              // 0x10001b70
    int Notify(int code, void *n, int a, int b);    // 0x10001dd0
    int Key(int a, int b, int c, int d);            // 0x10001a80
    void Show(unsigned int f);                      // 0x100018f0
    void Hide(unsigned int f);                      // 0x10001950
    void Flush(RECT *r);                            // 0x10001a20
    void Beep(int a);                               // 0x10002620
    void GetSize(int *w, int *h);                   // 0x10003010
    void GetPos(int *x, int *y);                    // 0x10003030
    void Redraw();                                  // 0x10003170
    void MapPoint(POINT *p);                        // 0x100026d0
    void Func_100026b0();                           // 0x100026b0
    void Func_100028c0();                           // 0x100028c0
    void Func_100018a0();                           // 0x100018a0
    c_GUI_wndR *GetOwner();                         // 0x10002710
    int Select(int i, int on);                      // 0x1000dca0
    int Func_1000dde0(int a, int b);                // 0x1000dde0
    unsigned int ListNum();                         // 0x1000dc90

    int m_04;
    int m_08;
    RECT m_rc;                      // +0x0c
    c_GUI_canvasR *m_1c;
    int m_20;
    c_GUI_wndR *m_24;
    int m_28;
    unsigned int m_2c;
    int m_30;
    int _34[3];
    int m_40;
    int _44[2];
    int m_4c, m_50, m_54, m_58, m_5c;
    int m_60, m_64, m_68, m_6c, m_70, m_74, m_78, m_7c, m_80, m_84, m_88, m_8c;
    int m_90;
    c_GUI_fontR *m_94;
    int _98[8];
    char *m_b8;
    void **m_bc;
    int m_c0;
    unsigned int m_c4;
    int m_c8;
    int m_cc;
    int m_d0;
    int m_d4;
    int _d8[6];
};

// FUNCTION: GAME 0x10001b70
int c_GUI_wndR::OnMsg(int msg, unsigned int a, int b)
{
    int r = 0;
    switch (msg) {
    case 0x25:
        if (m_28 & 0x400 && !m_c8 && m_bc) {
            if (!m_c4) {
                m_c4 = a;
                break;
            }
            if (a > m_c4 + 1000) {
                POINT p;
                p.x = m_d0 + m_04;
                p.y = m_d4 + m_08;
                if (m_24)
                    m_24->Notify(0x2a, &p, (int)*m_bc, 0);
                m_c8 = 1;
            }
        }
        break;
    case 0x20:
        r = Key(a, b, 0, 1);
        break;
    case 0x2a:
        r = Send(0x2a, a, b);
        break;
    case 0x2b:
        r = Send(0x2b, a, b);
        break;
    }
    return r;
}

class c_GUI_sliderR : public c_GUI_wndR {
public:
    void DrawBar();
    void DrawKnob();
    int _f0[10];
    int m_118;
    int _11c;
    int m_120;
    int m_124;
    int _128[2];
    int m_130;
    int m_134;
    int m_138;
    int _13c;
    c_GUI_bmpR *m_140;
    int _144[3];
    c_GUI_bmpR *m_150;
    int _154;
    c_GUI_bmpR *m_158;
    c_GUI_bmpR *m_15c;
};
inline void GUI_Border(c_GUI_wndR *w, RECT &r, RECT &q)
{
    if (w->m_2c & 0x80000000) {
        r = q;
        r.right += r.left;
        r.bottom += r.top;
        w->m_1c->SetColor(w->m_58);
        w->m_1c->FrameRect(&r);
    }
}
// FUNCTION: GAME 0x10014870
void c_GUI_sliderR::DrawBar()
{
    int c, bg;
    RECT r;
    int sel = 0;
    if (m_28 & 0x40) {
        c = m_64;
        bg = m_64;
    } else {
        if (m_138)
            c = m_68;
        else if (m_134)
            c = m_5c;
        else {
            c = m_4c;
            sel = 1;
        }
        bg = m_54;
    }
    if (m_130 & 2) {
        r.left = m_rc.left;
        r.top = m_124 + m_118;
        r.right = m_rc.right;
        r.bottom = m_120 + r.top;
    } else {
        r.left = m_124 + m_118;
        r.top = m_rc.top;
        r.right = m_120 + r.left;
        r.bottom = m_rc.bottom;
    }
    m_1c->SetColor(bg);
    m_1c->Clear(&m_rc);
    if (m_120) {
        if (sel && ((unsigned char *)&c)[3] != 0xff)
            ((unsigned char *)&c)[3] = 0xff;
        m_1c->SetColor(m_58);
        m_1c->Frame(&r, c);
    }
    GUI_Border(this, r, m_rc);
    Flush(&m_rc);
}
// FUNCTION: GAME 0x10014d20
void c_GUI_sliderR::DrawKnob()
{
    int c, bg;
    c_GUI_bmpR *b;
    RECT r;
    if (m_28 & 0x40) {
        bg = m_64;
        b = m_158;
        c = m_64;
    } else {
        if (m_138) {
            b = m_15c;
            c = m_68;
        } else if (m_134) {
            b = m_150;
            c = m_5c;
        } else {
            b = m_140;
            c = m_4c;
        }
        bg = m_54;
    }
    if (m_130 & 2) {
        r.left = m_rc.left;
        r.top = m_124 + m_118;
        r.right = m_rc.right;
        r.bottom = m_120 + r.top;
    } else {
        r.left = m_124 + m_118;
        r.top = m_rc.top;
        r.right = m_120 + r.left;
        r.bottom = m_rc.bottom;
    }
    m_1c->SetColor(bg);
    m_1c->Clear(&m_rc);
    if (m_120) {
        m_1c->SetColor(m_58);
        m_1c->Frame(&r, c);
        if (b) {
            int w, h;
            b->GetRange(&w, &h);
            r.left += (r.right - w - r.left) / 2;
            r.top += (r.bottom - h - r.top) / 2;
            b->Blit(m_1c, r.left, r.top, 0, 0, w, h);
        }
    }
    GUI_Border(this, r, m_rc);
    Flush(&m_rc);
}

class c_GUI_labelR : public c_GUI_wndR {
public:
    void Draw();
};
// FUNCTION: GAME 0x100157e0
void c_GUI_labelR::Draw()
{
    int col, bg;
    RECT r;
    if (m_28 & 0x40) {
        col = m_88;
        bg = m_64;
    } else {
        col = m_70;
        bg = m_50;
    }
    m_1c->SetColor(bg);
    m_1c->Clear(&m_rc);
    int fl = m_30;
    int h = m_94->m_18;
    if (m_2c & 0x80000000) {
        m_1c->SetColor(m_58);
        m_1c->Line(0, 0, m_rc.right - 1, 0);
        m_1c->Line(0, 1, 0, m_rc.bottom - 2);
        m_1c->Line(m_rc.right - 1, 1, m_rc.right - 1, m_rc.bottom - 2);
        m_1c->Line(0, m_rc.bottom - 1, m_rc.right - 1, m_rc.bottom - 1);
        r.left = m_rc.left + 3;
        r.top = m_rc.top + 1;
        r.right = m_rc.left + (m_rc.right - r.left) - 1;
        r.bottom = m_rc.bottom + m_rc.top - 1;
    } else {
        r.left = m_rc.left;
        r.top = m_rc.top;
        int ww = m_rc.right - r.left;
        r.right = m_rc.left + ww;
        r.bottom = m_rc.bottom + m_rc.top;
    }
    if (h > r.bottom - r.top)
        fl = fl & ~0xc | 0x20;
    if (m_b8) {
        if (m_30 == 0x80000000)
            m_94->DrawIn(m_1c, col, m_b8, &r);
        else {
            m_94->Measure(m_b8, &r, fl);
            m_94->Draw(m_1c, col, r.left, r.top, m_b8);
        }
    }
    Flush(&m_rc);
}

class c_GUI_inputR : public c_GUI_wndR {
public:
    int OnMsg2(int msg, unsigned int a, int b);
    int OnKey(int msg, int a, int b);               // 0x1000cb10
    void SetSel(int a, int b);                      // 0x1000c510
    int _f0[10];
    int m_118;
    int m_11c;
    unsigned int m_120;
};
// FUNCTION: GAME 0x1000c620
int c_GUI_inputR::OnMsg2(int msg, unsigned int a, int b)
{
    int done = 0;
    switch (msg) {
    case 0x10:
    case 0x11:
        done = OnKey(msg, a, b);
        break;
    case 0xc0:
        if (!a) {
            m_11c = a;
            SetSel(a, a);
        }
        break;
    case 0x25:
        if (m_28 & 4 && m_120 + 0x14d < a && m_118 != 2) {
            m_120 = a;
            m_11c = m_11c == 0;
            Redraw();
        }
        break;
    }
    if (!done)
        return DefMsg(msg, a, b);
    return 1;
}

class c_GUI_comboR : public c_GUI_wndR {
public:
    int m_f0;
    int m_f4;
    c_GUI_wndR *m_f8;
    int _fc[3];
    int m_108;
};
// FUNCTION: GAME 0x1000ae50
int GUI_ComboDrop(void *w, c_GUI_comboR *c, int msg, int a, int b)
{
    if (msg == 0x101) {
    if (c->m_f0) {
        if (c->m_f8->ListNum()) {
            c->m_f8->Hide(0x20);
            c->m_f0 = 0;
            c->Func_100028c0();
        }
    } else {
    int cw, ch, x, y, lx, ly, lw, lh, ow, oh;
    POINT p, q;
    c->GetSize(&cw, &ch);
    c->GetPos(&x, &y);
    c->m_f8->GetPos(&lx, &ly);
    c->m_f8->GetSize(&lw, &lh);
    ch--;
    p.x = 0;
    p.y = 0;
    c->MapPoint(&p);
    q.x = 0;
    q.y = 0;
    c->m_f8->MapPoint(&q);
    c_GUI_wndR *o = c->GetOwner();
    o->GetSize(&ow, &oh);
    o->Func_100018a0();
    if (p.y + lh + ch > oh)
        c->m_f8->SetPos(p.x, p.y - lh + 1);
    else
        c->m_f8->SetPos(p.x, p.y + ch);
    int sel = c->m_108;
    c->m_f8->Func_1000dde0(-1, 0);
    c->m_f8->Select(sel, 1);
    c->m_f8->Show(0x20);
    c->m_f0 = 1;
    c->m_f8->Func_100026b0();
    c->m_f8->Func_100028c0();
    }
    }
    return 0;
}

class c_GUI_barsR : public c_GUI_wndR {
public:
    void OnMouse(int code, int *pt, int c, int d);
    int Press(int i, int on, int c);                // 0x10015f00
    int m_f0;
    int _f4[3];
    void *m_100;
};
// FUNCTION: GAME 0x10015ae0
void c_GUI_barsR::OnMouse(int code, int *pt, int c, int d)
{
    void **list;
    unsigned int n;
    s_GUI_part *row;
    if (code == 9 || code == 10)
        return;
    int v = m_f0 & 1 ? pt[0] : pt[1];
    if (code != 1 && code != 2)
        return;
    if (GUI_HashList(m_100, &list, &n) || !n)
        return;
    int pos = 0;
    int stop = 0;
    for (unsigned int i = 0; i < n && !stop; i++) {
        if (!GUI_HashGet(m_100, list[i], &row)) {
            if (pos <= v && row->m_len + pos > v && row->m_flags & 1 && (!(m_f0 & 4) || !(row->m_flags & 2))) {
                if (Press(i, ~(unsigned int)row->m_flags >> 1 & 1, 1))
                    Beep(m_40);
                stop = 1;
            }
            pos += row->m_len;
            GUI_HashDel(m_100, list[i]);
        }
    }
    GUI_HashListFree(list);
}

class c_Vec3S {
public:
    c_Vec3S() {}
    c_Vec3S(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
inline c_Vec3S V_Sub(const c_Vec3S &a, const c_Vec3S &b)
{
    c_Vec3S r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vec3S V_Add(const c_Vec3S &a, const c_Vec3S &b)
{
    c_Vec3S r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vec3S V_Mul(const c_Vec3S &a, float f)
{
    c_Vec3S r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
class c_SPL_curve {
public:
    c_SPL_curve(unsigned int n);
    void Clear();
    c_Vec3S m_00, m_0c, m_18, m_24;
    int m_30;
    unsigned int m_34;
    void **m_38;
    float m_3c;
};
// FUNCTION: GAME 0x1001fee0
c_SPL_curve::c_SPL_curve(unsigned int n)
{
    m_00 = c_Vec3S(0, 0, 0);
    m_0c = c_Vec3S(0, 0, 0);
    m_18 = c_Vec3S(0, 0, 0);
    m_24 = c_Vec3S(0, 0, 0);
    m_30 = 0;
    if (n < 2)
        n = 2;
    else if (n > 500)
        n = 500;
    m_34 = n;
    m_38 = new void *[n];
    m_3c = 1.0f;
}
// FUNCTION: GAME 0x10020480
void c_SPL_curve::Clear()
{
    m_00 = c_Vec3S(0, 0, 0);
    m_0c = c_Vec3S(0, 0, 0);
    m_18 = c_Vec3S(0, 0, 0);
    m_24 = c_Vec3S(0, 0, 0);
    m_30 = 0;
    m_34 = 0;
    if (m_38) {
        delete[] m_38;
        m_38 = 0;
    }
    m_3c = 1.0f;
}
class c_SPL_path {
public:
    int AutoTan(unsigned int i);
    int SetTan(unsigned int i, c_Vec3S *v, int mode);  // 0x10020e00
    int GetPos(unsigned int i, c_Vec3S *v, int mode);  // 0x10020ec0
    unsigned int m_00;
};
// FUNCTION: GAME 0x10021b80
int c_SPL_path::AutoTan(unsigned int i)
{
    c_Vec3S cur, next, prev, t;
    if (i >= m_00)
        return 0;
    if (i && i != m_00 - 1) {
        GetPos(i - 1, &prev, 5);
        GetPos(i, &cur, 5);
        GetPos(i + 1, &next, 5);
        c_Vec3S a = V_Mul(V_Sub(next, cur), 0.5f);
        c_Vec3S b = V_Mul(V_Sub(cur, prev), 0.5f);
        t = V_Add(b, a);
        SetTan(i, &t, 4);
    } else {
        SetTan(i, &c_Vec3S(0, 0, 0), 4);
    }
    return 1;
}

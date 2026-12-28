// Swarm 126: software blits, bitmap tint and font text layout.
#include <windows.h>

int GAM_ClipRect(RECT *d, const RECT *c);           // 0x10004a90
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_10023c40(int list, unsigned int **items, unsigned int *n); // 0x10023c40
int GAM_Delete(void *p);                            // 0x10023c60
int GAM_10023b60(int a, int b, int c);              // 0x10023b60
int GAM_10023ba0(int a, int b);                     // 0x10023ba0

// FUNCTION: GAME 0x10004c70
void GAM_10004c70(unsigned int *db, int dw, int dh, int dx, int dy, unsigned int *sb, int sw,
                  int sh, int sx, int sy, int w, int h)
{
    if (dw < 1 || dh < 1 || sw < 1 || sh < 1)
        return;
    RECT a, b;
    a.left = 0;
    a.top = 0;
    a.right = sw;
    a.bottom = sh;
    b.left = dx < 0 ? sx - dx : sx;
    b.top = dy < 0 ? sy - dy : sy;
    b.right = sx + w;
    b.bottom = sy + h;
    if (!GAM_ClipRect(&a, &b))
        return;
    RECT c;
    c.left = 0;
    c.top = 0;
    c.right = dw;
    c.bottom = dh;
    b.left = dx;
    b.top = dy;
    b.right = dx + w;
    b.bottom = dy + h;
    if (!GAM_ClipRect(&c, &b))
        return;
    w = a.right - a.left;
    if (c.right - c.left < w)
        w = c.right - c.left;
    h = a.bottom - a.top;
    int ch = c.bottom - c.top;
    if (ch < h)
        h = ch;
    db = db + (c.top * dw + c.left);
    sb = sb + (a.top * sw + a.left);
    dw = (dw - w) * 4;
    sw = (sw - w) * 4;
    int rows, cols;
    __asm {
        mov esi, sb
        mov edi, db
        xor eax, eax
        mov ecx, h
        mov rows, ecx
    line:
        mov ecx, w
        mov cols, ecx
    pixel:
        xor ebx, ebx
        xor ecx, ecx
        mov bl, [esi + 3]
        mov cl, [edi + 3]
        or bl, bl
        je next
        or cl, cl
        je copy
        cmp bl, 0xff
        jne blend
    copy:
        mov eax, [esi]
        mov [edi], eax
        jmp next
    blend:
        xor eax, eax
        mov ecx, ebx
        not cl
        inc ecx
        inc ebx
        mov al, [esi]
        mul ebx
        mov sx, eax
        xor eax, eax
        mov al, [edi]
        mul ecx
        add eax, sx
        shr eax, 8
        mov [edi], al
        mov al, [esi + 1]
        mul ebx
        mov sx, eax
        xor eax, eax
        mov al, [edi + 1]
        mul ecx
        add eax, sx
        shr eax, 8
        mov [edi + 1], al
        mov al, [esi + 2]
        mul ebx
        mov sx, eax
        xor eax, eax
        mov al, [edi + 2]
        mul ecx
        add eax, sx
        shr eax, 8
        mov [edi + 2], al
    next:
        add esi, 4
        add edi, 4
        dec cols
        jnz pixel
        add esi, sw
        add edi, dw
        dec rows
        jnz line
    }
}

// STUB: GAME 0x10004e60 register use in the area-average loop
void GUI_Shrink(unsigned int *dst, int dstW, int dstH, unsigned int *src, int srcW, int srcH)
{
    unsigned char *d = (unsigned char *)dst;
    unsigned char *s = (unsigned char *)src;
    unsigned int dw = dstW, dh = dstH, sw = srcW, sh = srcH;
    int yph = 0;
    for (unsigned int row = dh; row > 0; row--) {
        int xp = 0;
        unsigned char *col = s;
        int rowOff;
        int yp;
        for (unsigned int k = dw; k > 0; k--) {
            unsigned char *p = col;
            int moreY = 1;
            rowOff = 0;
            unsigned int s0 = 0, s1 = 0, s2 = 0, s3 = 0, total = 0;
            yp = yph;
            int ncols;
            int x;
            do {
                unsigned int wy;
                unsigned char *q;
                int moreX = 1;
                x = xp;
                ncols = 0;
                if (yp < 0) {
                    yp += dh;
                    wy = yp;
                } else if ((unsigned int)(yp + dh) < sh) {
                    yp += dh;
                    wy = dh;
                } else if ((unsigned int)(yp + dh) == sh) {
                    yp = 0;
                    wy = dh;
                    moreY = 0;
                } else {
                    wy = sh - yp;
                    yp = yp - sh;
                    moreY = 0;
                }
                q = p + 1;
                do {
                    unsigned int wx;
                    if (x < 0) {
                        x += dw;
                        wx = x;
                    } else if ((unsigned int)(x + dw) < sw) {
                        x += dw;
                        wx = dw;
                    } else if ((unsigned int)(x + dw) == sw) {
                        wx = dw;
                        x = 0;
                        moreX = 0;
                    } else {
                        wx = sw - x;
                        x = x - sw;
                        moreX = 0;
                    }
                    unsigned int w = wx * wy;
                    total += w;
                    s0 += q[1] * w;
                    s1 += q[0] * w;
                    s2 += q[-1] * w;
                    s3 += q[2] * w;
                    if (x >= 0) {
                        ncols++;
                        q += 4;
                    }
                } while (moreX);
                if (yp >= 0) {
                    rowOff += sw;
                    p += sw * 4;
                }
            } while (moreY);
            d += 4;
            xp = x;
            d[-2] = (unsigned char)(s0 / total);
            d[-3] = (unsigned char)(s1 / total);
            d[-4] = (unsigned char)(s2 / total);
            d[-1] = (unsigned char)(s3 / total);
            col += ncols * 4;
        }
        s += rowOff * 4;
        yph = yp;
    }
}

class c_GAM_bitmap {
public:
    void Func_100059c0(int color);                  // 0x100059c0
    int _00[4];
    unsigned char *m_bits;          // +0x10
    int _14;
    int m_w;                        // +0x18
    int m_h;                        // +0x1c
};

// FUNCTION: GAME 0x100059c0
void c_GAM_bitmap::Func_100059c0(int color)
{
    unsigned int c2 = ((unsigned char *)&color)[2];
    unsigned int c1 = ((unsigned char *)&color)[1];
    unsigned int c0 = ((unsigned char *)&color)[0];
    unsigned char *p = m_bits;
    unsigned int n = m_h * m_w;
    unsigned int div3 = 0x2fe;
    if (n) {
        __asm {
            mov esi, p
            xor ebx, ebx
            mov edi, esi
            mov eax, ebx
            mov ecx, n
        next:
            mov al, [esi]
            mov ebx, eax
            mov al, [esi + 1]
            add ebx, eax
            mov al, [esi + 2]
            add ebx, eax
            mov eax, c0
            mul ebx
            div div3
            mov [edi], al
            mov eax, c1
            mul ebx
            div div3
            mov [edi + 1], al
            mov eax, c2
            mul ebx
            div div3
            mov [edi + 2], al
            mov al, [esi + 3]
            mov [edi + 3], al
            add esi, 4
            add edi, 4
            loop next
        }
    }
}

struct s_GAM_fontOpt {
    int m_00, m_04, m_08;
};

class c_GUI_measure {
public:
    void Load(unsigned int c, s_GAM_fontOpt *a, HDC dc); // 0x10006cc0
};

struct s_GAM_fontD {
    unsigned char _00[0x10];
    unsigned int m_flags;           // +0x10
    int _14;
    int m_height;                   // +0x18
    int m_ascent;                   // +0x1c
    int m_list;                     // +0x20
    int _24[2];
    s_GAM_fontOpt m_opt;            // +0x2c
    int _38;
    HDC m_dc;                       // +0x3c
};

class c_GUIB_font {
public:
    int CreateChars(int a, unsigned short *chars, unsigned int n, int d); // 0x10007010
};

// FUNCTION: GAME 0x10007010
int c_GUIB_font::CreateChars(int a, unsigned short *chars, unsigned int n, int d)
{
    s_GAM_fontD *f = (s_GAM_fontD *)this;
    s_GAM_fontOpt opt;
    if (!d)
        GAM_ZeroMem(&opt, sizeof opt);
    else
        opt = *(s_GAM_fontOpt *)d;
    HFONT font = CreateFontIndirectA((LOGFONTA *)a);
    if (!font)
        return 4;
    HDC screen = GetDC(0);
    HDC dc = CreateCompatibleDC(screen);
    HBITMAP bm = CreateCompatibleBitmap(screen, 100, 100);
    SelectObject(dc, bm);
    SelectObject(dc, font);
    SetTextColor(dc, 0);
    SetBkColor(dc, 0xffffff);
    TEXTMETRICA tm;
    GetTextMetricsA(dc, &tm);
    f->m_height = tm.tmHeight;
    f->m_ascent = tm.tmAscent;
    if (n > 0) {
        unsigned short *p = chars;
        unsigned int k = n;
        do {
            ((c_GUI_measure *)this)->Load(*p, &opt, dc);
            p++;
        } while (--k);
    }
    ReleaseDC(0, screen);
    DeleteDC(dc);
    DeleteObject(bm);
    DeleteObject(font);
    {
        int max = 0;
        unsigned int *keys;
        unsigned int num;
        if (!GAM_10023c40(f->m_list, &keys, &num) && num) {
            for (unsigned int i = 0; i < num; i++) {
                unsigned int key = keys[i];
                int *g;
                if (GAM_10023b60(f->m_list, key, (int)&g)) {
                    if (!(f->m_flags & 2))
                        continue;
                    ((c_GUI_measure *)this)->Load(key, &f->m_opt, f->m_dc);
                    int *g2;
                    if (GAM_10023b60(f->m_list, key, (int)&g2))
                        continue;
                    if (g2[1] > f->m_height)
                        f->m_height = g2[1];
                    g = g2;
                }
                if (g[1] > max)
                    max = g[1];
                GAM_10023ba0(f->m_list, keys[i]);
            }
            f->m_height = max;
            GAM_Delete(keys);
        }
    }
    f->m_flags |= 1;
    return 0;
}

class c_GAM_fwd {
public:
    int Func_100076a0(int mode, int a, int b, int c); // 0x100076a0
};

// STUB: GAME 0x100076a0 register use; full logic
int c_GAM_fwd::Func_100076a0(int mode, int text, int rect, int flags)
{
    s_GAM_fontD *f = (s_GAM_fontD *)this;
    int maxw = 0;
    int first = 1;
    int empty = 0;
    int h = 0;
    int w = 0;
    unsigned char *p = (unsigned char *)text;
    if (!p)
        p = (unsigned char *)&empty;
    unsigned int next;
    switch (mode) {
    case 1:
        next = *p;
        break;
    case 2:
        next = *(unsigned short *)p;
        break;
    default:
        return 0;
    }
    int *g;
    while (next) {
        unsigned int c = next;
        p += mode;
        if (mode == 1)
            next = *p;
        else
            next = *(unsigned short *)p;
        if (c == '\n') {
            w = 0;
            h += f->m_height;
            continue;
        }
        if (GAM_10023b60(f->m_list, c, (int)&g)) {
            if (!(f->m_flags & 2))
                continue;
            ((c_GUI_measure *)this)->Load(c, &f->m_opt, f->m_dc);
            int *g2;
            if (GAM_10023b60(f->m_list, c, (int)&g2))
                continue;
            if (g2[1] > f->m_height)
                f->m_height = g2[1];
            g = g2;
        }
        if (first) {
            h += f->m_height;
            first = 0;
        }
        w += g[0];
        if (next)
            w -= g[2];
        if (w > maxw)
            maxw = w;
        GAM_10023ba0(f->m_list, c);
    }
    int *r = (int *)rect;
    int left = r[0];
    int top = r[1];
    int right = r[2];
    int bottom = r[3];
    if (!flags)
        flags = 5;
    if (flags & 1) {
        r[0] = left;
        r[2] = maxw + left;
    }
    if (flags & 2) {
        r[0] = r[2] - maxw;
        r[3] = right;
    }
    if (flags & 4) {
        r[1] = top;
        r[3] = top + h;
    }
    if (flags & 8) {
        r[1] = bottom - h;
        r[3] = bottom;
    }
    if (flags & 0x10) {
        int x = (right - left - maxw) / 2 + left;
        r[0] = x;
        r[2] = x + maxw;
    }
    if (flags & 0x20) {
        int avail = bottom - top;
        if (avail >= h) {
            int y = (avail - h) / 2 + top;
            r[1] = y;
            r[3] = y + h;
        } else {
            int y = bottom - (avail - h) / 2;
            r[3] = y;
            r[1] = y - h;
        }
    }
    return 0;
}

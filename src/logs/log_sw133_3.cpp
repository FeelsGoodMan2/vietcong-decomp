// logs.dll: depth buffer test of triangles and spheres. The original has its optimiser off here (inline assembly
// in the pixel loops).
#include <math.h>

typedef unsigned int uint;

struct s_ChkTri;

struct s_ChkSphere {
    int x, y, r, z;
};

struct s_ChkSpan {
    int x0, x1;                 // +0x00
    int y;                      // +0x08
    int r;                      // +0x0c
    int z0, z1;                 // +0x10
    int cl, cr;                 // +0x18 clipped at the left, right border
};

struct s_ChkHdr {
    int m_0;                    // +0x00 width
    int m_4;                    // +0x04 height
    int m_8;                    // +0x08 bytes per pixel
    int m_c;                    // +0x0c bytes per row
    int m_10;                   // +0x10
    char *m_14;                 // +0x14 depths
};

extern s_ChkSpan *g_10ff8a80[128];
extern int g_10ff8c80;          // last column
extern int g_10ff8c84;          // last row
extern uint g_10ff8c88;         // spans used
extern s_ChkHdr *g_10ff8c8c;
extern s_ChkSpan g_10ff8ca8[];

int LOG_10121c30(s_ChkTri *p); // 0x10121c30

#pragma optimize("", off)
// is any pixel of a triangle in front of the depth buffer
// FUNCTION: LOGS 0x10122910
int LOG_10122910(void *v)
{
    int unused, dx0l, cnt, dx15, pitchn, step0;
    char *pz;
    int ez1o, ez0, pix0, sx1, x1p, yyk, z1a5, sx09, x04;
    char *q;
    int z0az, dz0, stride6, dz1o, z1bp, e1h, dyt, e0l, z0be, sz14, z1, sz08, z0s, iv, nr;
    nr = LOG_10121c30((s_ChkTri *)v);
    if (nr > 0) {
        pitchn = g_10ff8c8c->m_8;
        for (iv = 0; iv < nr; iv++) {
            z0az = g_10ff8a80[iv]->z0;
            z0be = g_10ff8a80[iv + 1]->z0;
            z1a5 = g_10ff8a80[iv]->z1;
            z1bp = g_10ff8a80[iv + 1]->z1;
            dyt = g_10ff8a80[iv + 1]->y - g_10ff8a80[iv]->y;
            dx0l = g_10ff8a80[iv + 1]->x0 - g_10ff8a80[iv]->x0;
            if (dx0l < 0) {
                dx0l = -dx0l;
                sx09 = -1;
            } else if (dx0l > 0)
                sx09 = 1;
            else
                sx09 = 0;
            dx15 = g_10ff8a80[iv + 1]->x1 - g_10ff8a80[iv]->x1;
            if (dx15 < 0) {
                dx15 = -dx15;
                sx1 = -1;
            } else if (dx15 > 0)
                sx1 = 1;
            else
                sx1 = 0;
            dz0 = z0be - z0az;
            if (dz0 < 0) {
                dz0 = -dz0;
                sz08 = -1;
            } else if (dz0 > 0)
                sz08 = 1;
            else
                sz08 = 0;
            dz1o = z1bp - z1a5;
            if (dz1o < 0) {
                dz1o = -dz1o;
                sz14 = -1;
            } else if (dz1o > 0)
                sz14 = 1;
            else
                sz14 = 0;
            yyk = g_10ff8a80[iv]->y;
            x04 = g_10ff8a80[iv]->x0;
            x1p = g_10ff8a80[iv]->x1;
            z0s = z0az;
            z1 = z1a5;
            cnt = dyt;
            dx0l <<= 1;
            dx15 <<= 1;
            dz0 <<= 1;
            dz1o <<= 1;
            e0l = dx0l - dyt;
            e1h = dx15 - dyt;
            ez0 = dz0 - dyt;
            ez1o = dz1o - dyt;
            dyt <<= 1;
            stride6 = g_10ff8c8c->m_c;
            pix0 = g_10ff8c8c->m_8;
            pz = g_10ff8c8c->m_14 + x04 * pitchn + yyk * stride6;
            if (sx09 < 0)
                __asm neg pix0
            cnt++;
            while (cnt) {
                unused = 0;
                q = pz;
                if (x1p == x04) {
                    __asm {
                        mov eax, z0s
                        mov edi, q
                        cmp eax, [edi]
                        jle visible
                    }
                } else {
                    __asm {
                        mov eax, z0s
                        mov esi, z1
                        mov ecx, 1
                        sub esi, eax
                        jae up
                        neg ecx
                        neg esi
                    up:
                        mov step0, ecx
                        shl esi, 1
                        mov edi, x1p
                        sub edi, x04
                        mov edx, esi
                        sub edx, edi
                        mov ecx, edi
                        inc ecx
                        shl edi, 1
                        mov ebx, q
                        push ebp                    // the step of the depth in ebp
                        mov ebp, step0
                    pixel:
                        cmp eax, [ebx]
                        jle hit
                        add ebx, 4
                        or edi, edi
                        je next
                    climb:
                        cmp edx, 0
                        jle flat
                        add eax, ebp
                        sub edx, edi
                        jmp climb
                    flat:
                        add edx, esi
                    next:
                        loop pixel
                        pop ebp
                    }
                }
                if (dyt) {
                    while (e0l > 0) {
                        __asm {
                            mov eax, pix0
                            add pz, eax
                        }
                        x04 += sx09;
                        e0l -= dyt;
                    }
                    e0l += dx0l;
                    while (e1h > 0) {
                        x1p += sx1;
                        e1h -= dyt;
                    }
                    e1h += dx15;
                    while (ez0 > 0) {
                        z0s += sz08;
                        ez0 -= dyt;
                    }
                    ez0 += dz0;
                    while (ez1o > 0) {
                        z1 += sz14;
                        ez1o -= dyt;
                    }
                    ez1o += dz1o;
                }
                yyk++;
                __asm {
                    mov eax, stride6
                    add pz, eax
                }
                cnt--;
            }
        }
    }
    return 0;
hit:
    __asm pop ebp
visible:
    return 1;
}

// is any pixel of a sphere (a filled circle of one depth) in front of the depth buffer
// FUNCTION: LOGS 0x10122ce0
int LOG_10122ce0(void *v)
{
    int y, erh, x, zh, topm, w, d;
    s_ChkSphere *p;
    int el8;
    p = (s_ChkSphere *)v;
    x = p->x;
    y = p->y;
    zh = p->z;
    if (x + p->r < 0)
        return 0;
    if (x - p->r > g_10ff8c80)
        return 0;
    if (y + p->r < 0)
        return 0;
    if (y - p->r > g_10ff8c84)
        return 0;
    el8 = -1;
    erh = -1;
    topm = 0;

    // upper half, rows downwards
    if (y > 0) {
        g_10ff8c88 = 0;
        if (y - p->r >= 0 && x >= 0 && x <= g_10ff8c80) {
            g_10ff8ca8[g_10ff8c88].x0 = x;
            g_10ff8ca8[g_10ff8c88].x1 = x;
            g_10ff8ca8[g_10ff8c88].r = 0;
            g_10ff8ca8[g_10ff8c88].y = y - p->r;
            g_10ff8ca8[g_10ff8c88].cl = 0;
            g_10ff8ca8[g_10ff8c88].cr = 0;
            g_10ff8c88++;
        }
        if (y - p->r < 0) {
            w = (int)(float)sqrt(p->r * p->r - y * y);
            g_10ff8ca8[g_10ff8c88].r = w;
            g_10ff8ca8[g_10ff8c88].x0 = x - w;
            g_10ff8ca8[g_10ff8c88].x1 = x + w;
            g_10ff8ca8[g_10ff8c88].y = 0;
            g_10ff8ca8[g_10ff8c88].cl = 0;
            g_10ff8ca8[g_10ff8c88].cr = 0;
            if (g_10ff8ca8[g_10ff8c88].x1 >= 0 && g_10ff8ca8[g_10ff8c88].x0 <= g_10ff8c80) {
                if (g_10ff8ca8[g_10ff8c88].x0 <= 0) {
                    g_10ff8ca8[g_10ff8c88].x0 = 0;
                    g_10ff8ca8[g_10ff8c88].cl = 1;
                }
                if (g_10ff8ca8[g_10ff8c88].x1 >= g_10ff8c80) {
                    g_10ff8ca8[g_10ff8c88].x1 = g_10ff8c80;
                    g_10ff8ca8[g_10ff8c88].cr = 1;
                }
                g_10ff8c88++;
                topm = p->r - y;
            }
        }
        if (y > g_10ff8c84) {
            d = g_10ff8c84 - y;
            w = (int)(float)sqrt(p->r * p->r - d * d);
            g_10ff8ca8[g_10ff8c88].r = w;
            g_10ff8ca8[g_10ff8c88].x0 = x - w;
            g_10ff8ca8[g_10ff8c88].x1 = x + w;
            g_10ff8ca8[g_10ff8c88].y = g_10ff8c84;
            g_10ff8ca8[g_10ff8c88].cl = 0;
            g_10ff8ca8[g_10ff8c88].cr = 0;
            if (g_10ff8ca8[g_10ff8c88].x1 >= 0 && g_10ff8ca8[g_10ff8c88].x0 <= g_10ff8c80) {
                if (g_10ff8ca8[g_10ff8c88].x0 <= 0) {
                    g_10ff8ca8[g_10ff8c88].x0 = 0;
                    g_10ff8ca8[g_10ff8c88].cl = 1;
                }
                if (g_10ff8ca8[g_10ff8c88].x1 >= g_10ff8c80) {
                    g_10ff8ca8[g_10ff8c88].x1 = g_10ff8c80;
                    g_10ff8ca8[g_10ff8c88].cr = 1;
                }
                g_10ff8c88++;
            }
        }
        if (x - p->r < 0) {
            w = (int)(float)sqrt(p->r * p->r - x * x);
            if (x < 0)
                g_10ff8ca8[g_10ff8c88].r = -x;
            else
                g_10ff8ca8[g_10ff8c88].r = x;
            g_10ff8ca8[g_10ff8c88].cl = 1;
            g_10ff8ca8[g_10ff8c88].cr = 0;
            if (y - w < g_10ff8c84) {
                g_10ff8ca8[g_10ff8c88].x0 = 0;
                g_10ff8ca8[g_10ff8c88].x1 = x + x;
                if (y > w) {
                    g_10ff8ca8[g_10ff8c88].y = y - w;
                    if (g_10ff8ca8[g_10ff8c88].x1 < 0)
                        g_10ff8ca8[g_10ff8c88].x1 = 0;
                    if (g_10ff8ca8[g_10ff8c88].x1 > g_10ff8c80) {
                        g_10ff8ca8[g_10ff8c88].x1 = g_10ff8c80;
                        g_10ff8ca8[g_10ff8c88].cr = 1;
                    }
                    g_10ff8c88++;
                }
            }
            el8 = w;
        } else
            el8 = 0;
        if (x + p->r > g_10ff8c80) {
            d = g_10ff8c80 - x;
            w = (int)(float)sqrt(p->r * p->r - d * d);
            if (d < 0)
                g_10ff8ca8[g_10ff8c88].r = -d;
            else
                g_10ff8ca8[g_10ff8c88].r = -d;
            g_10ff8ca8[g_10ff8c88].cl = 0;
            g_10ff8ca8[g_10ff8c88].cr = 1;
            if (y - w < g_10ff8c84) {
                g_10ff8ca8[g_10ff8c88].x0 = x + x - g_10ff8c80;
                g_10ff8ca8[g_10ff8c88].x1 = g_10ff8c80;
                if (y > w) {
                    g_10ff8ca8[g_10ff8c88].y = y - w;
                    if (g_10ff8ca8[g_10ff8c88].x0 > g_10ff8c80)
                        g_10ff8ca8[g_10ff8c88].x0 = g_10ff8c80;
                    if (g_10ff8ca8[g_10ff8c88].x0 < 0) {
                        g_10ff8ca8[g_10ff8c88].x0 = 0;
                        g_10ff8ca8[g_10ff8c88].cl = 1;
                    }
                    g_10ff8c88++;
                }
            }
            erh = w;
        } else
            erh = 0;
        if (y <= g_10ff8c84) {
            g_10ff8ca8[g_10ff8c88].x0 = x - p->r;
            g_10ff8ca8[g_10ff8c88].cl = 0;
            g_10ff8ca8[g_10ff8c88].cr = 0;
            if (g_10ff8ca8[g_10ff8c88].x0 < 0) {
                g_10ff8ca8[g_10ff8c88].x0 = 0;
                g_10ff8ca8[g_10ff8c88].cl = 1;
            }
            g_10ff8ca8[g_10ff8c88].x1 = x + p->r;
            if (g_10ff8ca8[g_10ff8c88].x1 > g_10ff8c80) {
                g_10ff8ca8[g_10ff8c88].x1 = g_10ff8c80;
                g_10ff8ca8[g_10ff8c88].cr = 1;
            }
            g_10ff8ca8[g_10ff8c88].y = y;
            g_10ff8c88++;
        }
        if (g_10ff8c88 > 1) {
            uint i;
            s_ChkSpan *tmp;
            uint last;
            char *q;
            int hj, pixo, stridev;
            uint jr;
            int f0l, f18;
            for (i = 0; i < g_10ff8c88; i++)
                g_10ff8a80[i] = &g_10ff8ca8[i];
            last = g_10ff8c88 - 1;
            for (i = 0; i < last; i++) {
                for (jr = i + 1; jr < g_10ff8c88; jr++) {
                    if (g_10ff8a80[i]->y > g_10ff8a80[jr]->y) {
                        tmp = g_10ff8a80[i];
                        g_10ff8a80[i] = g_10ff8a80[jr];
                        g_10ff8a80[jr] = tmp;
                    }
                }
            }
            pixo = g_10ff8c8c->m_8;
            stridev = g_10ff8c8c->m_c;
            for (i = 0; i < last; i++) {
                hj = g_10ff8a80[i + 1]->y - g_10ff8a80[i]->y;
                if (hj) {
                    f0l = g_10ff8a80[i]->x0 == g_10ff8a80[i + 1]->x0;
                    f18 = g_10ff8a80[i]->x1 == g_10ff8a80[i + 1]->x1;
                    if (f0l && f18) {
                        int wr;
                        q = g_10ff8c8c->m_14 + g_10ff8a80[i]->x0 * pixo + g_10ff8a80[i]->y * g_10ff8c8c->m_c;
                        wr = g_10ff8a80[i]->x1 - g_10ff8a80[i]->x0;
                        __asm {
                            mov edx, hj
                            inc edx
                            mov esi, q
                            mov eax, zh
                            mov ebx, pixo
                        row1:
                            mov ecx, wr
                            inc ecx
                            mov edi, esi
                        pixel1:
                            cmp eax, [edi]
                            jle visible
                            add edi, ebx
                            loop pixel1
                            add esi, stridev
                            dec edx
                            jnz row1
                        }
                    } else {
                        int dyym, dx, dd, wr, dyu, cye, rr, xr7, cxx, r1, xlo;
                        cxx = g_10ff8a80[i]->x0;
                        cye = g_10ff8a80[i]->y;
                        rr = g_10ff8a80[i]->r;
                        r1 = rr + 1;
                        dyu = y - cye;
                        dd = 1 - dyu;
                        dx = r1 * r1 - rr * rr;
                        dyym = dyu * 2 - 2;
                        xr7 = x + rr;
                        xlo = x - rr;
                        if (g_10ff8a80[i]->cl)
                            q = g_10ff8c8c->m_14 + g_10ff8a80[i]->x0 * pixo + g_10ff8a80[i]->y * g_10ff8c8c->m_c;
                        else
                            q = g_10ff8c8c->m_14 + xlo * pixo + g_10ff8a80[i]->y * g_10ff8c8c->m_c;
                        hj++;
                        while (hj) {
                            if (g_10ff8a80[i]->cr)
                                wr = g_10ff8a80[i]->x1;
                            else
                                wr = xr7;
                            if (g_10ff8a80[i]->cl)
                                wr -= g_10ff8a80[i]->x0;
                            else
                                wr -= xlo;
                            __asm {
                                mov edi, q
                                mov eax, zh
                                mov ebx, pixo
                                mov ecx, wr
                                inc ecx
                            pixel3:
                                cmp eax, [edi]
                                jle visible
                                add edi, ebx
                                loop pixel3
                            }
                            while (dd < 0) {
                                dd += dx;
                                dx += 2;
                                if (xr7 < g_10ff8c80)
                                    xr7++;
                                if (xlo > 0) {
                                    if (!g_10ff8a80[i]->cl)
                                        __asm {
                                            mov eax, pixo
                                            sub q, eax
                                        }
                                    xlo--;
                                }
                            }
                            dd -= dyym;
                            dyym -= 2;
                            cye++;
                            __asm {
                                mov eax, stridev
                                add q, eax
                            }
                            hj--;
                        }
                    }
                } else if (g_10ff8a80[i + 1] && g_10ff8a80[i + 1]->r) {
                    g_10ff8a80[i + 1]->cl = 1;
                    g_10ff8a80[i + 1]->cr = 1;
                    g_10ff8a80[i + 1]->x0 = 0;
                    g_10ff8a80[i + 1]->x1 = g_10ff8c80;
                }
            }
        }
    }

    // lower half, rows upwards
    if (y < g_10ff8c84) {
        g_10ff8c88 = 0;
        if (y + p->r <= g_10ff8c84 && x >= 0 && x <= g_10ff8c80) {
            g_10ff8ca8[g_10ff8c88].x0 = x;
            g_10ff8ca8[g_10ff8c88].x1 = x;
            g_10ff8ca8[g_10ff8c88].r = 0;
            g_10ff8ca8[g_10ff8c88].y = y + p->r;
            g_10ff8ca8[g_10ff8c88].cl = 0;
            g_10ff8ca8[g_10ff8c88].cr = 0;
            g_10ff8c88++;
        }
        if (y < 0) {
            w = (int)(float)sqrt(p->r * p->r - y * y);
            g_10ff8ca8[g_10ff8c88].r = w;
            g_10ff8ca8[g_10ff8c88].x0 = x - w;
            g_10ff8ca8[g_10ff8c88].x1 = x + w;
            g_10ff8ca8[g_10ff8c88].y = 0;
            g_10ff8ca8[g_10ff8c88].cl = 0;
            g_10ff8ca8[g_10ff8c88].cr = 0;
            if (g_10ff8ca8[g_10ff8c88].x1 >= 0 && g_10ff8ca8[g_10ff8c88].x0 <= g_10ff8c80) {
                if (g_10ff8ca8[g_10ff8c88].x0 <= 0) {
                    g_10ff8ca8[g_10ff8c88].x0 = 0;
                    g_10ff8ca8[g_10ff8c88].cl = 1;
                }
                if (g_10ff8ca8[g_10ff8c88].x1 >= g_10ff8c80) {
                    g_10ff8ca8[g_10ff8c88].x1 = g_10ff8c80;
                    g_10ff8ca8[g_10ff8c88].cr = 1;
                }
                g_10ff8c88++;
                topm = p->r - y;
            }
        }
        if (y + p->r > g_10ff8c84) {
            d = g_10ff8c84 - y;
            w = (int)(float)sqrt(p->r * p->r - d * d);
            g_10ff8ca8[g_10ff8c88].r = w;
            g_10ff8ca8[g_10ff8c88].x0 = x - w;
            g_10ff8ca8[g_10ff8c88].x1 = x + w;
            g_10ff8ca8[g_10ff8c88].y = g_10ff8c84;
            g_10ff8ca8[g_10ff8c88].cl = 0;
            g_10ff8ca8[g_10ff8c88].cr = 0;
            if (g_10ff8ca8[g_10ff8c88].x1 >= 0 && g_10ff8ca8[g_10ff8c88].x0 <= g_10ff8c80) {
                if (g_10ff8ca8[g_10ff8c88].x0 <= 0) {
                    g_10ff8ca8[g_10ff8c88].x0 = 0;
                    g_10ff8ca8[g_10ff8c88].cl = 1;
                }
                if (g_10ff8ca8[g_10ff8c88].x1 >= g_10ff8c80) {
                    g_10ff8ca8[g_10ff8c88].x1 = g_10ff8c80;
                    g_10ff8ca8[g_10ff8c88].cr = 1;
                }
                g_10ff8c88++;
            }
        }
        if (x - p->r < 0) {
            w = (int)(float)sqrt(p->r * p->r - x * x);
            if (x < 0)
                g_10ff8ca8[g_10ff8c88].r = -x;
            else
                g_10ff8ca8[g_10ff8c88].r = x;
            g_10ff8ca8[g_10ff8c88].cl = 1;
            g_10ff8ca8[g_10ff8c88].cr = 0;
            if (y + w > 0) {
                g_10ff8ca8[g_10ff8c88].x0 = 0;
                g_10ff8ca8[g_10ff8c88].x1 = x + x;
                if (y + w < g_10ff8c84) {
                    g_10ff8ca8[g_10ff8c88].y = y + w;
                    if (g_10ff8ca8[g_10ff8c88].x1 < 0)
                        g_10ff8ca8[g_10ff8c88].x1 = 0;
                    if (g_10ff8ca8[g_10ff8c88].x1 > g_10ff8c80) {
                        g_10ff8ca8[g_10ff8c88].x1 = g_10ff8c80;
                        g_10ff8ca8[g_10ff8c88].cr = 1;
                    }
                    g_10ff8c88++;
                }
            }
            el8 = w;
        } else
            el8 = 0;
        if (x + p->r > g_10ff8c80) {
            d = g_10ff8c80 - x;
            w = (int)(float)sqrt(p->r * p->r - d * d);
            if (d < 0)
                g_10ff8ca8[g_10ff8c88].r = -d;
            else
                g_10ff8ca8[g_10ff8c88].r = -d;
            g_10ff8ca8[g_10ff8c88].cl = 0;
            g_10ff8ca8[g_10ff8c88].cr = 1;
            if (y + w > 0) {
                g_10ff8ca8[g_10ff8c88].x0 = x + x - g_10ff8c80;
                g_10ff8ca8[g_10ff8c88].x1 = g_10ff8c80;
                if (y + w < g_10ff8c84) {
                    g_10ff8ca8[g_10ff8c88].y = y + w;
                    if (g_10ff8ca8[g_10ff8c88].x0 > g_10ff8c80)
                        g_10ff8ca8[g_10ff8c88].x0 = g_10ff8c80;
                    if (g_10ff8ca8[g_10ff8c88].x0 < 0) {
                        g_10ff8ca8[g_10ff8c88].x0 = 0;
                        g_10ff8ca8[g_10ff8c88].cl = 1;
                    }
                    g_10ff8c88++;
                }
            }
            erh = w;
        } else
            erh = 0;
        if (y >= 0) {
            g_10ff8ca8[g_10ff8c88].x0 = x - p->r;
            g_10ff8ca8[g_10ff8c88].cl = 0;
            g_10ff8ca8[g_10ff8c88].cr = 0;
            if (g_10ff8ca8[g_10ff8c88].x0 < 0) {
                g_10ff8ca8[g_10ff8c88].x0 = 0;
                g_10ff8ca8[g_10ff8c88].cl = 1;
            }
            g_10ff8ca8[g_10ff8c88].x1 = x + p->r;
            if (g_10ff8ca8[g_10ff8c88].x1 > g_10ff8c80) {
                g_10ff8ca8[g_10ff8c88].x1 = g_10ff8c80;
                g_10ff8ca8[g_10ff8c88].cr = 1;
            }
            g_10ff8ca8[g_10ff8c88].y = y;
            g_10ff8c88++;
        }
        if (g_10ff8c88 > 1) {
            uint i;
            s_ChkSpan *tmp;
            uint last;
            char *q;
            int hj, pixo, stridev;
            uint jr;
            int f0l, f18;
            for (i = 0; i < g_10ff8c88; i++)
                g_10ff8a80[i] = &g_10ff8ca8[i];
            last = g_10ff8c88 - 1;
            for (i = 0; i < last; i++) {
                for (jr = i + 1; jr < g_10ff8c88; jr++) {
                    if (g_10ff8a80[i]->y < g_10ff8a80[jr]->y) {
                        tmp = g_10ff8a80[i];
                        g_10ff8a80[i] = g_10ff8a80[jr];
                        g_10ff8a80[jr] = tmp;
                    }
                }
            }
            pixo = g_10ff8c8c->m_8;
            stridev = g_10ff8c8c->m_c;
            for (i = 0; i < last; i++) {
                hj = g_10ff8a80[i]->y - g_10ff8a80[i + 1]->y;
                if (hj) {
                    f0l = g_10ff8a80[i]->x0 == g_10ff8a80[i + 1]->x0;
                    f18 = g_10ff8a80[i]->x1 == g_10ff8a80[i + 1]->x1;
                    if (f0l && f18) {
                        int wr;
                        q = g_10ff8c8c->m_14 + g_10ff8a80[i]->x0 * pixo + g_10ff8a80[i]->y * g_10ff8c8c->m_c;
                        wr = g_10ff8a80[i]->x1 - g_10ff8a80[i]->x0;
                        __asm {
                            mov edx, hj
                            inc edx
                            mov esi, q
                            mov eax, zh
                            mov ebx, pixo
                        row2:
                            mov ecx, wr
                            inc ecx
                            mov edi, esi
                        pixel2:
                            cmp eax, [edi]
                            jle visible
                            add edi, ebx
                            loop pixel2
                            sub esi, stridev
                            dec edx
                            jnz row2
                        }
                    } else {
                        int dyym, dx, dd, dyu, rr, xr7, r1, xlo;
                        rr = g_10ff8a80[i]->r;
                        xr7 = x + rr;
                        xlo = x - rr;
                        __asm {
                            mov ebx, offset g_10ff8a80
                            mov eax, i
                            mov ebx, [ebx + eax * 4]
                            mov ecx, g_10ff8c8c
                            cmp dword ptr [ebx + 0x18], 0   // cl
                            je openstart
                            mov eax, [ebx]
                            jmp start
                        openstart:
                            mov eax, xlo
                        start:
                            mov edx, pixo
                            mul edx
                            mov esi, eax
                            mov eax, [ebx + 8]
                            mov edx, [ecx + 0xc]
                            mul edx
                            add esi, eax
                            add esi, [ecx + 0x14]
                            mov q, esi
                        }
                        r1 = rr + 1;
                        dyu = g_10ff8a80[i]->y - y;
                        dd = 1 - dyu;
                        dx = r1 * r1 - rr * rr;
                        dyym = dyu * 2 - 2;
                        hj++;
                        while (hj) {
                            __asm {
                                mov ebx, offset g_10ff8a80
                                mov eax, i
                                mov ebx, [ebx + eax * 4]
                                cmp dword ptr [ebx + 0x1c], 0   // cr
                                je openright
                                mov ecx, [ebx + 4]
                                jmp left
                            openright:
                                mov ecx, xr7
                            left:
                                cmp dword ptr [ebx + 0x18], 0   // cl
                                je openleft
                                mov eax, [ebx]
                                jmp width
                            openleft:
                                mov eax, xlo
                            width:
                                sub ecx, eax
                                mov edi, q
                                mov eax, zh
                                mov ebx, pixo
                                inc ecx
                            pixel4:
                                cmp eax, [edi]
                                jle visible
                                add edi, ebx
                                loop pixel4
                            }
                            while (dd < 0) {
                                dd += dx;
                                dx += 2;
                                if (xr7 < g_10ff8c80)
                                    xr7++;
                                if (xlo > 0) {
                                    if (!g_10ff8a80[i]->cl)
                                        __asm {
                                            mov eax, pixo
                                            sub q, eax
                                        }
                                    xlo--;
                                }
                            }
                            dd -= dyym;
                            dyym -= 2;
                            __asm {
                                mov eax, stridev
                                sub q, eax
                            }
                            hj--;
                        }
                    }
                } else if (g_10ff8a80[i + 1] && g_10ff8a80[i + 1]->r) {
                    g_10ff8a80[i + 1]->cl = 1;
                    g_10ff8a80[i + 1]->cr = 1;
                    g_10ff8a80[i + 1]->x0 = 0;
                    g_10ff8a80[i + 1]->x1 = g_10ff8c80;
                }
            }
        }
    }
    return 0;
visible:
    return 1;
}

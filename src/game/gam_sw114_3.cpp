// Spline segment evaluation, paged text/picture view layout.
#include <windows.h>
#include <math.h>
#include <stdio.h>

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
    c_Vector3 Add(c_Vector3 v) const;               // 0x10020a10
};
c_Vector3 GAM_VecScale(float s, const c_Vector3 &v); // 0x10020f80

class c_GAM_curve2 {
public:
    float Eval(float t, float a);                   // 0x1001fff0
    c_Vector3 m_00, m_0c, m_18, m_24;
};
class c_SPL_curveS {
public:
    int Eval(float t, c_Vector3 *out, int norm);
    int m_00;
    c_GAM_curve2 **m_04;
    int m_08;
    unsigned int m_0c;
};

// STUB: GAME 0x10020700 x87 stack order of the basis polynomials, logic complete
int c_SPL_curveS::Eval(float t, c_Vector3 *out, int norm)
{
    unsigned int i = (unsigned int)floor(t);
    if (i >= m_0c)
        return 0;
    if (norm == 1) {
        c_GAM_curve2 *seg = m_04[i];
        float s = seg->Eval(t - (float)i, 0.0f);
        float s2 = s * s;
        float s3 = s2 * s;
        float a = 3.0f * s2;
        float b = s3 + s3;
        c_Vector3 d, c, e;
        float h11 = s3 - s2;
        d.x = h11 * seg->m_24.x;
        d.y = h11 * seg->m_24.y;
        d.z = h11 * seg->m_24.z;
        float h01 = a - b;
        c.x = h01 * seg->m_18.x;
        c.y = h01 * seg->m_18.y;
        c.z = h01 * seg->m_18.z;
        float h10 = s - (s2 + s2) + s3;
        e.x = h10 * seg->m_0c.x;
        e.y = h10 * seg->m_0c.y;
        e.z = h10 * seg->m_0c.z;
        *out = GAM_VecScale(1.0f - a + b, seg->m_00).Add(e).Add(c).Add(d);
    } else {
        c_GAM_curve2 *seg = m_04[i];
        float s = t - (float)i;
        float s2 = s * s;
        float s3 = s2 * s;
        float a = 3.0f * s2;
        float b = s3 + s3;
        c_Vector3 d, c, e, p, q;
        float h11 = s3 - s2;
        d.x = h11 * seg->m_24.x;
        d.y = h11 * seg->m_24.y;
        d.z = h11 * seg->m_24.z;
        float h01 = a - b;
        c.x = h01 * seg->m_18.x;
        c.y = h01 * seg->m_18.y;
        c.z = h01 * seg->m_18.z;
        float h10 = s - (s2 + s2) + s3;
        e.x = h10 * seg->m_0c.x;
        e.y = h10 * seg->m_0c.y;
        e.z = h10 * seg->m_0c.z;
        float h00 = 1.0f - a + b;
        p.x = h00 * seg->m_00.x;
        p.y = h00 * seg->m_00.y;
        p.z = h00 * seg->m_00.z;
        q.x = p.x + e.x;
        q.y = p.y + e.y;
        q.z = p.z + e.z;
        *out = q.Add(c).Add(d);
    }
    return 1;
}

struct s_GUI_tri2 {
    int m_0;                        // element
    int m_4;                        // character offset
};
struct s_GUI_fit {
    int m_0, m_4, m_8, m_c;         // width, used height, lines, next offset
};
class c_GAM_fwd {
public:
    int Func_100078b0(unsigned short *s, int start, int w, int h, s_GUI_fit *out); // 0x100078b0
    int Release();                                  // 0x100054f0
};
class c_GUI_styleR { public: int GetMetric(unsigned int id, void *out); }; // 0x10003320
class c_GAM_pair { public: void GetSize(int *a, int *b); }; // 0x10003010
struct s_GUI_upText {
    unsigned short *m_0;
    unsigned int m_4;               // style
    unsigned int m_c_dummy;
};
struct s_GUI_upData {
    unsigned short *m_0;            // text, or picture name
    unsigned int m_4;               // font style
    int _08;
    union {
        int m_c;                    // flags
        c_GAM_pair *m_pic;
    };
    int m_10;                       // indent
    int _14;
    int m_18;                       // width
};
struct s_GUI_upElem {
    int m_00;
    s_GUI_upData *m_04;
};
struct s_GUI_upStyle { int _00[5]; c_GAM_fwd *m_14; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GUI_Unescape(unsigned short *src, unsigned short *dst, unsigned int max); // 0x1001d1f0
extern HANDLE g_1077774c;
extern int g_102217f4;

class c_GUI_upView {
public:
    int Layout(s_GUI_tri2 *a, s_GUI_tri2 *b, RECT *r);
    int _00[8];
    c_GUI_styleR *m_20;             // +0x20
    int _24[0x3f];
    s_GUI_upStyle **m_120;          // +0x120
    int _124;
    unsigned int m_128;
    s_GUI_upElem **m_12c;
    int _130;
    unsigned int m_134;
};

// STUB: GAME 0x1001cdc0 frame layout, logic complete
int c_GUI_upView::Layout(s_GUI_tri2 *a, s_GUI_tri2 *b, RECT *r)
{
    if (!m_134)
        return -1;
    c_GAM_fwd *font;
    if (m_20->GetMetric(0x11, &font))
        return 0;
    int width = r->right - r->left;
    int height = r->bottom - r->top;
    s_GUI_fit fit;
    fit.m_8 = 0;
    int start;
    if (m_12c[a->m_0]->m_00 == 5)
        start = a->m_4;
    else
        start = 0;
    unsigned int i = a->m_0;
    int done = 0;
    int used;
    char msg[512];
    for (;;) {
        if (i >= m_134) {
            --i;
            b->m_0 = i;
            b->m_4 = -1;
            break;
        }
        s_GUI_upElem *e = m_12c[i];
        if (e) {
            switch (e->m_00) {
            case 3:
            case 4:
                used = 0;
                break;
            case 5: {
                s_GUI_upData *s = e->m_04;
                if ((s->m_c & 0x10000) && i != a->m_0) {
                    b->m_0 = i;
                    b->m_4 = 0;
                    goto out;
                }
                unsigned short *buf = (unsigned short *)HeapAlloc(g_1077774c, 0,
                                                                  GAM_wcslen(s->m_0) * 2 + 2);
                GUI_Unescape(s->m_0, buf, GAM_wcslen(s->m_0) + 1);
                int w;
                if (s->m_c & 4) {
                    w = s->m_18 ? s->m_18 : width;
                    w -= s->m_10;
                } else
                    w = width;
                used = height;
                unsigned int st = s->m_4;
                int res;
                if (st + 1 <= m_128)
                    res = m_120[st]->m_14->Func_100078b0(buf, start, w, height, &fit);
                else
                    res = font->Func_100078b0(buf, start, w, height, &fit);
                used = fit.m_4;
                if (buf)
                    HeapFree(g_1077774c, 0, buf);
                if (res != -1) {
                    if (res == 1) {
                        b->m_0 = i;
                        b->m_4 = fit.m_c;
                        done = res;
                    } else
                        start = 0;
                }
                break;
            }
            case 6: {
                s_GUI_upData *s = e->m_04;
                if (!s->m_pic) {
                    used = 0;
                    break;
                }
                int w;
                s->m_pic->GetSize(&w, &used);
                if (w < r->right - r->left && used < r->bottom - r->top) {
                    if (used >= height) {
                        b->m_0 = i;
                        b->m_4 = 0;
                        done = 1;
                    }
                } else {
                    sprintf(msg, "The picture \"%s\" is too big!", s->m_0);
                    if (!g_102217f4) {
                        COM_message(msg);
                        g_102217f4 = 1;
                    }
                    LG(1, msg);
                    b->m_0 = i + 1;
                    b->m_4 = 0;
                    done = 1;
                }
                break;
            }
            }
            height -= used;
            if (done)
                break;
        }
        ++i;
    }
out:
    font->Release();
    r->bottom -= r->top + height;
    return done;
}

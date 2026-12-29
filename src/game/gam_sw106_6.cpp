// Swarm 106: text menu row and GUI node mouse dispatch.
#include <windows.h>
#include <stddef.h>

__declspec(dllimport) void INP_GetKeyName(unsigned long key, char *buf, unsigned long n);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *s, unsigned short *out);

class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49();
    virtual void Draw(void *v, int n, int fmt, int type, int tex, int b, int c, int d);    // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual void V59(); virtual void V60(); virtual void V61(); virtual void V62();
    virtual void __cdecl Print(float x, float y, int flags, float sx, float sy,
                               unsigned long col, const char *fmt, ...);                   // +0xfc
    virtual float TextWidth(int flags, float sx, unsigned short *s);                        // +0x100
    virtual void V65();
    virtual void Text(float x, float y, int flags, float sx, float sy,
                      unsigned long col, unsigned short *s);                                // +0x108
};
extern c_GAM_drv7 *g_1077748c;

struct s_GAM_vtxT {
    float x, y, z, rhw;
    unsigned long col;
    float u, v;
};
struct s_GAM_txtRow {
    int m_flags;
    unsigned short m_txt[66];
    unsigned long m_key;                    // +0x88
};
class c_GAM_txtMenu {
public:
    void DrawRow(float x, float y, int mode, s_GAM_txtRow *r);
    int _00[0x2e];
    int m_b8;                               // background texture
};

static __forceinline void DrawRight(float x, float y, unsigned long col, unsigned short *s)
{
    g_1077748c->Text(x - g_1077748c->TextWidth(1, 1.0f, s), y, 1, 1.0f, 1.0f, col, s);
}

// FUNCTION: GAME 0x10117520
void c_GAM_txtMenu::DrawRow(float x, float y, int mode, s_GAM_txtRow *r)
{
    s_GAM_vtxT q[6];
    float y0, y1;
    int i;

    if (mode) {
        y0 = (float)(unsigned int)(mode * 25) + 3.0f;
        y1 = y0 + 21.0f;
    } else {
        y0 = 0.0f;
        y1 = 23.0f;
    }
    q[0].x = 0.0f;
    q[0].y = y0;
    q[1].x = 255.0f;
    q[1].y = y0;
    q[2].x = 0.0f;
    q[2].y = y1;
    q[5].x = 255.0f;
    q[5].y = y1;
    float dy = y - y0;
    for (i = 0; i < 6; i++) {
        q[i].u = (q[i].x + 0.5f) * (1.0f / 256.0f);
        q[i].v = (q[i].y + 0.5f) * (1.0f / 256.0f);
        q[i].x = x + q[i].x;
        q[i].y = dy + q[i].y;
        q[i].z = 0.0f;
        q[i].rhw = 1.0f;
        q[i].col = 0xffffffff;
    }
    q[3] = q[2];
    q[4] = q[1];
    if (mode)
        y -= 3.0f;
    g_1077748c->Draw(q, 2, 0x144, 4, m_b8, 3, 1, 1);
    if (*(unsigned char *)&r->m_flags & 2)
        g_1077748c->Print(x + 4.0f, y + 4.0f, 1, 1.0f, 1.0f, 0x88ffffff, "x");
    float ty = y + 4.0f;
    g_1077748c->Text(x + 20.0f, ty, 1, 1.0f, 1.0f, 0x88ffffff, r->m_txt);
    if (r->m_key) {
        char name[0x20];
        unsigned short wname[0x20];
        INP_GetKeyName(r->m_key, name, 0x20);
        UNI_AnsiToUni(name, wname);
        DrawRight(x + 240.0f, ty, 0x88ffeeee, wname);
    }
}

struct s_GAM_ptM { int x, y; };

int GAM_PtInRect(const RECT *r, int x, int y);                  // 0x10004a60
int GAM_ClipRect(RECT *d, const RECT *c);                       // 0x10004a90
int GAM_10023c40(int list, class c_GAM_node ***items, unsigned int *n); // 0x10023c40
int GAM_Delete(void *p);                                        // 0x10023c60

class c_GAM_nodeOwner {
public:
    int Notify(int code, class c_GAM_node *n, int a, int b);    // 0x10001dd0
};

class c_GAM_node {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6();
    virtual void V7(int code, s_GAM_ptM *p, int a, const RECT *clip);      // +0x1c
    virtual void V8();
    virtual int V9(int code, int a, int b);                                // +0x24
    virtual int V10(int x, int y);                                         // +0x28
    int Mouse(int msg, s_GAM_ptM *pt, int a, const RECT *clip);
    void Func_10002a80();                                                  // 0x10002a80

    int m_4;                                // x
    int m_8;                                // y
    RECT m_0c;
    int _1c[2];
    c_GAM_nodeOwner *m_24;                  // parent
    unsigned int m_28;                      // flags
    int _2c[2];
    int m_34;                               // list of children
    int _38[0x23];
    int m_c4;
    int _c8[2];
    int m_d0, m_d4;                         // last mouse position
    int _d8[2];
    c_GAM_node *m_e0;

    void Hover(int on)
    {
        if ((m_28 & 0x60) != 0x20)
            return;
        if (on) {
            if (!(m_28 & 0x400) && m_24)
                m_24->Notify(9, this, 0, 0);
        } else if ((m_28 & 0x400) && m_24) {
            m_24->Notify(0xa, this, 0, 0);
        }
    }
};

// STUB: GAME 0x10002060 register assignment of the rect and point locals; emutest OK 56/62
int c_GAM_node::Mouse(int msg, s_GAM_ptM *pt, int a, const RECT *clip)
{
    int res = 0;

    if ((m_28 & 0x40) || !(m_28 & 0x20))
        return 0;

    s_GAM_ptM p;
    p.x = pt->x - m_4;
    p.y = pt->y - m_8;
    RECT r = *clip;
    r.left -= m_4;
    r.right -= m_4;
    r.top -= m_8;
    r.bottom -= m_8;
    if (!GAM_ClipRect(&r, &m_0c)) {
        r.left = 0;
        r.top = 0;
        r.right = 0;
        r.bottom = 0;
    }
    if (!(m_28 & 2)) {
        c_GAM_node **items;
        unsigned int n;
        if (!GAM_10023c40(m_34, &items, &n) && n) {
            unsigned int i = 0;
            do {
                if (i >= n)
                    break;
                res = items[i++]->Mouse(msg, &p, a, &r);
            } while (!res);
            GAM_Delete(items);
            if (res)
                goto focus;
        }
    }
    {
        int hit;
        if (m_28 & 2) {
            hit = 1;
        } else {
            hit = GAM_PtInRect(&r, p.x, p.y);
            if (hit)
                hit = V10(p.x, p.y);
        }
        if (hit) {
            Hover(hit);
            m_d0 = p.x;
            m_d4 = p.y;
            m_c4 = 0;
            V7(msg, &p, a, clip);
        } else {
            if (!(m_28 & 0x200))
                return 0;
            if (msg == 1 || msg == 2 || msg == 4 || msg == 6) {
                V7(0xb, &p, a, clip);
                return 1;
            }
            return 1;
        }
    }
focus:
    if (msg == 1 || msg == 4 || msg == 6) {
        if ((m_28 & 0x100) && !(m_28 & 8)) {
            if (m_24)
                m_24->Notify(0x16, this, 0, 0);
            m_28 |= 8;
            if (m_e0)
                m_e0->Func_10002a80();
            if (m_24)
                m_24->Notify(0x27, this, 0, 0);
            V9(0x16, 1, 0);
            m_28 |= 0x10;
        }
    }
    return 1;
}

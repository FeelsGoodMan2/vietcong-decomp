// Swarm 106: player equipment names and GUI node notifications.
#include <windows.h>
#include <stdio.h>
#include <string.h>

extern HANDLE g_1077774c;

class c_GAM_dabA {
public:
    int Pick(int id, void **name, void **data, int *list, unsigned int n);  // 0x100dabb0
};
class c_GAM_dabB {
public:
    int Pick(int id, void **name, void **data, int *list, unsigned int n);  // 0x100dacb0
};
struct c_GAM_106c2e10 { int m_0; };
extern c_GAM_106c2e10 g_106c2e10;

struct s_GAM_eqpName { char *m_bes; char *m_eqp; };

class c_GAM_mpPl {
public:
    void Func_10157a60(int a, int b);

    int _00[3];
    unsigned char m_0c;                     // +0xc
    int _10[(0x2d8c - 0x10) / 4];
    int m_2d8c;                             // +0x2d8c, number of entries
    s_GAM_eqpName *m_2d90;                  // +0x2d90
    int _2d94[(0x2f28 - 0x2d94) / 4];
    int m_2f28[8];
    int m_2f48[8];
};

inline char *GAM_Dup(const char *s)
{
    char *d = (char *)HeapAlloc(g_1077774c, 0, strlen(s) + 1);
    return d;
}

// FUNCTION: GAME 0x10157a60
void c_GAM_mpPl::Func_10157a60(int a, int b)
{
    char buf[0x100];
    void *name;
    void *data;

    if (m_2d8c || (m_0c & 0x10))
        return;
    m_2d90 = (s_GAM_eqpName *)HeapAlloc(g_1077774c, 0, 2 * sizeof(s_GAM_eqpName));
    if (((c_GAM_dabA *)&g_106c2e10)->Pick(a, &name, &data, m_2f28, 8)) {
        sprintf(buf, "g\\equipment\\%s.bes", name);
        m_2d90->m_bes = (char *)HeapAlloc(g_1077774c, 0, strlen(buf) + 1);
        strcpy(m_2d90->m_bes, buf);
        sprintf(buf, "g\\equipment\\%s.eqp", data);
        m_2d90->m_eqp = (char *)HeapAlloc(g_1077774c, 0, strlen(buf) + 1);
        strcpy(m_2d90->m_eqp, buf);
        m_2d8c = 1;
    }
    if (((c_GAM_dabB *)&g_106c2e10)->Pick(b, &name, &data, m_2f48, 8)) {
        sprintf(buf, "g\\equipment\\%s.bes", name);
        m_2d90[m_2d8c].m_bes = (char *)HeapAlloc(g_1077774c, 0, strlen(buf) + 1);
        strcpy(m_2d90[m_2d8c].m_bes, buf);
        sprintf(buf, "g\\equipment\\%s.eqp", data);
        m_2d90[m_2d8c].m_eqp = (char *)HeapAlloc(g_1077774c, 0, strlen(buf) + 1);
        strcpy(m_2d90[m_2d8c].m_eqp, buf);
        m_2d8c++;
    }
    if (!m_2d8c && m_2d90) {
        HeapFree(g_1077774c, 0, m_2d90);
        m_2d90 = 0;
    }
}

struct s_GAM_ptN { int x, y; };
struct s_GAM_rcN { int l, t, r, b; };

class c_GAM_nodeOwner {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8();
    virtual int V9(int code, int a, int b);                     // +0x24
    int Notify(int code, class c_GAM_node *n, int a, int b);
    void Func_10002ae0();                                       // 0x10002ae0

    int m_4;                                // x
    int m_8;                                // y
    int _0c[6];
    c_GAM_nodeOwner *m_24;                  // parent
    unsigned int m_28;                      // flags
    int _2c[2];
    int m_34;                               // list of children
    int _38[0x2a];
    c_GAM_nodeOwner *m_e0;                  // focused child
};

int GAM_10023b40(int a, int b, int c, int d);                   // 0x10023b40
int GAM_10023b80(int a, int b, int *c, int d);                  // 0x10023b80

// STUB: GAME 0x10001dd0 switch and recursion loop layout; emutest OK 41/46
int c_GAM_nodeOwner::Notify(int code, c_GAM_node *n, int a, int b)
{
    switch (code) {
    case 0x24:
        if (m_24) {
            s_GAM_ptN *p = (s_GAM_ptN *)n;
            p->x += m_4;
            p->y += m_8;
            return m_24->Notify(code, n, a, b);
        }
        break;
    case 0x16:
        if (m_28 & 0x100) {
            c_GAM_nodeOwner *f = m_e0;
            if (f && (f->m_28 & 0x100) && (f->m_28 & 8)) {
                f->m_28 &= ~8;
                if (f->m_e0)
                    f->m_e0->Func_10002ae0();
                f->V9(0x16, 0, 0);
                f->m_28 |= 0x10;
            }
            m_e0 = (c_GAM_nodeOwner *)n;
            return 1;
        }
        goto up;
    case 0x17:
        if (m_28 & 0x100) {
            if (m_e0 == (c_GAM_nodeOwner *)n)
                m_e0 = 0;
            return 1;
        }
        goto up;
    case 9: case 10: case 12: case 13: case 18: case 19: case 20:
    case 35: case 41: case 43: case 44: case 45:
    up:
        if (m_24)
            return m_24->Notify(code, n, a, b);
        break;
    case 0x2a:
        if (m_24) {
            s_GAM_ptN pt;
            pt.x = ((s_GAM_ptN *)n)->x + m_4;
            pt.y = ((s_GAM_ptN *)n)->y + m_8;
            return m_24->Notify(code, (c_GAM_node *)&pt, a, b);
        }
        break;
    case 0x27:
        if (!GAM_10023b80(m_34, -1, &code, 0) && code != (int)n) {
            GAM_10023b40(m_34, (int)n, -1, 0);
            ((c_GAM_nodeOwner *)n)->m_28 |= 0x10;
        }
        if (m_24)
            return m_24->Notify(0x27, (c_GAM_node *)this, a, b);
        return 0;
    case 0x21:
        if (m_24) {
            s_GAM_rcN r;
            const s_GAM_rcN *s = (const s_GAM_rcN *)a;
            r.l = s->l + m_4;
            r.t = s->t + m_8;
            r.r = s->r + m_4;
            r.b = s->b + m_8;
            return m_24->Notify(code, n, (int)&r, b);
        }
        break;
    }
    if (!(m_28 & 0x40))
        return V9(code, (int)n, a);
    return 0;
}

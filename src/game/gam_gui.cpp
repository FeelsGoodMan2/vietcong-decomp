// GUI library: node visibility, tables, curves, string helpers, list storage.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <logs.h>

extern HANDLE g_heap;
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180

class c_GUI_node;
int GUI_HashList(void *h, c_GUI_node ***list, unsigned int *n); // 0x10023c40
void GUI_HashListFree(void *list);                  // 0x10023c60

class c_GUI_node {
public:
    int OnEvent(int a, int b, int c, int flags);    // 0x100022f0
    int Broadcast(int a, int b, int c, int flags);  // 0x10002550
    void SetHidden(int on);                         // 0x10002940

    unsigned char _00[0x28];
    unsigned int m_flags;           // +0x28
    unsigned char _2c[8];
    void *m_34;                     // +0x34
};

// FUNCTION: GAME 0x10002550
int c_GUI_node::Broadcast(int a, int b, int c, int flags)
{
    c_GUI_node **list;
    unsigned int n;
    int r = 0;
    if (GUI_HashList(m_34, &list, &n) || !n)
        return 0;
    unsigned int i;
    if (flags & 4) {
        for (i = n; !r || (flags & 8);) {
            if (i <= 0)
                break;
            i--;
            r = list[i]->OnEvent(a, b, c, flags);
        }
    } else {
        for (i = 0; !r || (flags & 8); i++) {
            if (i >= n)
                break;
            r = list[i]->OnEvent(a, b, c, flags);
        }
    }
    GUI_HashListFree(list);
    return r;
}

struct s_GUI_v3 {
    float x, y, z;
};

struct s_GUI_key {
    s_GUI_v3 m_00;
    s_GUI_v3 m_0c;
    s_GUI_v3 m_18;
    s_GUI_v3 m_24;
    int m_30;
};

class c_GUI_curve {
public:
    int SetPos(unsigned int i, s_GUI_v3 *v, int mode);  // 0x10020d40
    int SetTan(unsigned int i, s_GUI_v3 *v, int mode);  // 0x10020e00
    int GetPos(unsigned int i, s_GUI_v3 *v, int mode);  // 0x10020ec0
    int GetTan(unsigned int i, s_GUI_v3 *v, int mode);  // 0x10020fd0

    unsigned int m_num;
    s_GUI_key **m_keys;
};

// STUB: GAME 0x10020d40 ebx pushed for the whole function in the original
int c_GUI_curve::SetPos(unsigned int i, s_GUI_v3 *v, int mode)
{
    if (i >= m_num)
        return 0;
    if (i == 0) {
        m_keys[0]->m_00 = *v;
        m_keys[0]->m_30 = 0;
        return 1;
    }
    if (mode == 2 || mode == 4) {
        m_keys[i - 1]->m_18 = *v;
        m_keys[i - 1]->m_30 = 0;
    }
    if (i != m_num - 1 && (mode == 3 || mode == 4)) {
        m_keys[i]->m_00 = *v;
        m_keys[i]->m_30 = 0;
    }
    return 1;
}

// STUB: GAME 0x10020e00 ebx pushed for the whole function in the original
int c_GUI_curve::SetTan(unsigned int i, s_GUI_v3 *v, int mode)
{
    if (i >= m_num)
        return 0;
    if (i == 0) {
        m_keys[0]->m_0c = *v;
        m_keys[0]->m_30 = 0;
        return 1;
    }
    if (mode == 2 || mode == 4) {
        m_keys[i - 1]->m_24 = *v;
        m_keys[i - 1]->m_30 = 0;
    }
    if (i != m_num - 1 && (mode == 3 || mode == 4)) {
        m_keys[i]->m_0c = *v;
        m_keys[i]->m_30 = 0;
    }
    return 1;
}

// FUNCTION: GAME 0x10020ec0
int c_GUI_curve::GetPos(unsigned int i, s_GUI_v3 *v, int mode)
{
    if (i >= m_num)
        return 0;
    switch (mode) {
    case 5:
        if (i == 0) {
            *v = m_keys[0]->m_00;
            return 1;
        }
        *v = m_keys[i - 1]->m_18;
        return 1;
    case 3:
        if (i == m_num - 1)
            return 0;
        *v = m_keys[i]->m_00;
        return 1;
    case 2:
        if (i == 0)
            return 0;
        *v = m_keys[i - 1]->m_18;
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10020fd0
int c_GUI_curve::GetTan(unsigned int i, s_GUI_v3 *v, int mode)
{
    if (i >= m_num)
        return 0;
    switch (mode) {
    case 5:
        if (i == 0) {
            *v = m_keys[0]->m_0c;
            return 1;
        }
        *v = m_keys[i - 1]->m_24;
        return 1;
    case 3:
        if (i == m_num - 1)
            return 0;
        *v = m_keys[i]->m_0c;
        return 1;
    case 2:
        if (i == 0)
            return 0;
        *v = m_keys[i - 1]->m_24;
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x10022010
int GUI_ParseInt(int *out, char *s)
{
    int v = 0;
    int base = 10;
    int sign = 1;
    int d;
    if (!*s)
        return 0xc;
    if (*s == '0' && s[1] == 'x') {
        base = 16;
        s += 2;
    } else if (*s == '-') {
        s++;
        sign = -1;
    }
    for (; *s; s++) {
        if (*s >= '0' && *s <= '9')
            d = *s - '0';
        else if (*s >= 'a' && *s <= 'f') {
            if (base != 16)
                return 5;
            d = *s - 'a' + 10;
        } else if (*s >= 'A' && *s <= 'F' && base == 16)
            d = *s - 'A' + 10;
        else
            return 5;
        v = v * base + d;
    }
    *out = v * sign;
    return 0;
}

// STUB: GAME 0x1001d1f0 one jump goes to another copy of the same tail
int GUI_Unescape(unsigned short *src, unsigned short *dst, unsigned int max)
{
    unsigned int n = 0;
    if (!src || !dst || !max)
        return 0;
    for (int i = 0; src[i] && n < max;) {
        if (src[i] == '\\') {
            switch (src[i + 1]) {
            case 't':
                dst[n++] = 9;
                i += 2;
                continue;
            case 'n':
                dst[n++] = 10;
                if (src[i + 2] == ' ') {
                    i += 3;
                    continue;
                }
                i += 2;
                continue;
            case 'l':
                dst[n++] = 0xf;
                i += 2;
                continue;
            }
        }
        dst[n++] = src[i];
        i++;
    }
    dst[n] = 0;
    return n;
}

struct s_GUI_tri {
    int a, b, c;
};

class c_GUI_triArr {
public:
    int Resize(int n, int keep);                    // 0x1001ef80

    s_GUI_tri *m_00;
    int m_04;
    int m_08;
};

struct s_GUI_item {
    unsigned int m_flags;
};

class c_GUI_listBox {
public:
    int Select(unsigned int i, int on);             // 0x1000dde0

    unsigned char _00[0xf0];
    short m_f0;
    unsigned char _f2[0x2e];
    s_GUI_item **m_120;
    int _124;
    unsigned int m_128;
};

// FUNCTION: GAME 0x1000dde0
int c_GUI_listBox::Select(unsigned int i, int on)
{
    if (i >= m_128 && i != -1)
        return -1;
    if (m_f0 == 1)
        return -1;
    int r;
    if (i == -1) {
        r = 0xeeeeeeee;
        for (unsigned int k = 0; k < m_128; k++) {
            if (on)
                m_120[k]->m_flags |= 1;
            else
                m_120[k]->m_flags &= ~1;
        }
    } else {
        r = m_120[i]->m_flags & 1;
        if (on)
            m_120[i]->m_flags |= 1;
        else
            m_120[i]->m_flags &= ~1;
    }
    return r;
}

class c_GUI_scroll {
public:
    int Send(int msg, int a, int b);                // 0x100027c0
    int SetSel(unsigned int a, unsigned int b);     // 0x1000c510

    unsigned char _00[0x104];
    unsigned int m_104;
    int _108;
    int m_10c;
    int m_110;
};

// FUNCTION: GAME 0x1000c510
int c_GUI_scroll::SetSel(unsigned int a, unsigned int b)
{
    if (a == -1) {
        m_110 = b;
        Send(0x801, m_10c, b);
        return 1;
    }
    if (a > m_104 || b > m_104)
        return 0;
    if (a == 0 && b == 0) {
        if (m_10c || m_110)
            Send(0x801, m_10c, m_110);
    } else
        Send(0x801, m_10c, m_110);
    m_10c = a;
    m_110 = b;
    return 1;
}

struct s_GUI_pt {
    int x, y;
};

class c_GUI_slider {
public:
    int Send(int msg, int a, int b);                // 0x100027c0
    void OnDrag(s_GUI_pt *p);                       // 0x10015570

    unsigned char _00[0xc];
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    unsigned char _1c[0xe4];
    int m_100;
    int m_104;
    int m_108;
    int m_10c;
    int _110;
    int m_114;
    int _118;
    int m_11c;
};

// FUNCTION: GAME 0x10015570
void c_GUI_slider::OnDrag(s_GUI_pt *p)
{
    int old = m_10c;
    m_10c = m_11c;
    if (m_100 == 1) {
        if (p->y < m_10)
            m_10c = m_11c + (m_10 - p->y) * m_114;
        if (p->y > m_18)
            m_10c = m_11c - (p->y - m_18) * m_114;
    }
    if (m_100 == 2) {
        if (p->y < m_0c)
            m_10c = m_11c - (m_0c - p->y) * m_114;
        if (p->y > m_14)
            m_10c = m_11c + (p->y - m_14) * m_114;
    }
    if (m_10c > m_108)
        m_10c = m_108;
    if (m_10c < m_104)
        m_10c = m_104;
    if (m_10c != old)
        Send(0xa02, m_10c, 0);
}

class c_GUI_wnd {
public:
    void SetCol(int i, int c);                      // 0x10002b40
    void SetCol2(int i, int c);                     // 0x10002b70
    void Redraw();                                  // 0x10003170
};

struct s_GUI_cell {
    int m_00;
    struct s_GUI_cellD *m_04;
};

struct s_GUI_cellD {
    unsigned char _00[0x20];
    c_GUI_wnd *m_20;
};

struct s_GUI_cols {
    int m_00;
    int _04[3];
    int m_10;
    int _14[2];
    int m_1c;
};

class c_GUI_tabs {
public:
    int SetColors(unsigned int i, s_GUI_cols *c, unsigned int mask); // 0x1001be20

    unsigned char _00[0x12c];
    s_GUI_cell **m_12c;
    int _130;
    unsigned int m_134;
};

// FUNCTION: GAME 0x1001be20
int c_GUI_tabs::SetColors(unsigned int i, s_GUI_cols *c, unsigned int mask)
{
    s_GUI_cell *e = m_12c[i];
    if (!e || i >= m_134 || e->m_00 != 3)
        return 0;
    s_GUI_cellD *d = e->m_04;
    d->m_20->Redraw();
    if (mask & 0x10000) {
        if (mask & 1)
            d->m_20->SetCol2(0, c->m_00);
        if (mask & 2)
            d->m_20->SetCol2(7, c->m_1c);
        if (mask & 4)
            d->m_20->SetCol2(4, c->m_10);
    }
    if (mask & 0x20000) {
        if (mask & 1)
            d->m_20->SetCol(0, c->m_00);
        if (mask & 2)
            d->m_20->SetCol(7, c->m_1c);
        if (mask & 4)
            d->m_20->SetCol(4, c->m_10);
    }
    return 1;
}

struct s_GUI_hashRow {
    int m_00;
    int m_04;
};

int GUI_HashGet(void *h, void *k, s_GUI_hashRow **out); // 0x10023b60
int GUI_HashDel(void *h, void *k);                  // 0x10023ba0

class c_GUI_measure {
public:
    void Recalc();                                  // 0x10007380
    void Load(void *k, void *a, int b);             // 0x10006cc0

    unsigned char _00[0x10];
    unsigned char m_10;
    unsigned char _11[7];
    int m_18;
    int _1c;
    void *m_20;
    unsigned char _24[8];
    int m_2c[4];
    int m_3c;
};

// FUNCTION: GAME 0x10007380
void c_GUI_measure::Recalc()
{
    void **list;
    unsigned int n;
    s_GUI_hashRow *row;
    int max = 0;
    if (GUI_HashList(m_20, (c_GUI_node ***)&list, &n) || !n)
        return;
    for (unsigned int i = 0; i < n; i++) {
        s_GUI_hashRow *r;
        void *k = list[i];
        if (GUI_HashGet(m_20, k, &row)) {
            if (!(m_10 & 2))
                continue;
            Load(k, m_2c, m_3c);
            if (GUI_HashGet(m_20, k, &r))
                continue;
            if (r->m_04 > m_18)
                m_18 = r->m_04;
            row = r;
        }
        if (row->m_04 > max)
            max = row->m_04;
        GUI_HashDel(m_20, list[i]);
    }
    m_18 = max;
    GUI_HashListFree(list);
}

struct s_GUI_colRec {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    unsigned int m_10;
    void *m_14;
};

int GUI_HashFind(void *h, int *out);                // 0x10023be0
int GUI_HashAdd(void *h, int key, void *rec, int t); // 0x10023af0

class c_GUI_grid {
public:
    int AddRow(int *src);                           // 0x1000b9d0

    unsigned char _00[0xf0];
    void *m_f0;
    int m_f4;
    unsigned int m_f8;
    unsigned char _fc[0x18];
    int m_114;
};

// FUNCTION: GAME 0x1000b9d0
int c_GUI_grid::AddRow(int *src)
{
    int id;
    if (!src)
        return -1;
    if (GUI_HashFind(m_f0, &id))
        return -1;
    s_GUI_colRec *r = (s_GUI_colRec *)HeapAlloc(g_heap, 0, sizeof(s_GUI_colRec));
    GAM_ZeroMem(r, sizeof(s_GUI_colRec));
    r->m_00 = src[0];
    r->m_04 = src[1];
    r->m_08 = src[1];
    r->m_0c = src[2];
    r->m_10 = m_f8;
    r->m_08 = r->m_04;
    r->m_14 = HeapAlloc(g_heap, 0, m_f8 * 8);
    GAM_ZeroMem(r->m_14, m_f8 * 8);
    if (GUI_HashAdd(m_f0, m_114++, r, -2)) {
        if (r)
            HeapFree(g_heap, 0, r);
        return -1;
    }
    m_f4++;
    return id;
}

int GUI_RectClip(int *a, int *b);                   // 0x10004a90

class c_GUI_surf {
public:
    void Blit(int src, int x, int y, int sx, int sy, int w, int h); // 0x100057c0
};

struct s_GUI_blit {
    int m_00;
    int *m_04;
    int *m_08;
};

struct s_GUI_rc {
    int m[4];
};

class c_GUI_drawNode {
public:
    int Draw(s_GUI_blit *b, int *rc, s_GUI_rc *out, int paint); // 0x10001a80

    unsigned char _00[0x1c];
    c_GUI_surf *m_1c;
    unsigned char _20[8];
    unsigned int m_flags;
};

// STUB: GAME 0x10001a80 failure block placed first, zero kept in ebp
int c_GUI_drawNode::Draw(s_GUI_blit *b, int *rc, s_GUI_rc *out, int paint)
{
    s_GUI_rc r;
    if (!GUI_RectClip(b->m_08, rc) || (r = *(s_GUI_rc *)b->m_08, !GUI_RectClip(r.m, b->m_04))) {
        b->m_08[0] = 0;
        b->m_08[1] = 0;
        b->m_08[2] = 0;
        b->m_08[3] = 0;
        return 0;
    }
    if (paint && !(m_flags & 0x800))
        m_1c->Blit(b->m_00, r.m[0], r.m[1], r.m[0] - rc[0], r.m[1] - rc[1], r.m[2] - r.m[0], r.m[3] - r.m[1]);
    if (out)
        *out = r;
    return 1;
}

struct s_GUI_wait {
    s_GUI_wait *m_next;
    s_GUI_wait *m_prev;
    int _08[2];
    int m_id;
};

struct s_GUI_queue {
    int _00[2];
    HANDLE m_08;
    int _0c[3];
    s_GUI_wait *m_head;
    s_GUI_wait *m_tail;
};

int GUI_QueueRun(s_GUI_queue *q, s_GUI_wait *w, int a, int b); // 0x10022110

// FUNCTION: GAME 0x10022550
int GUI_QueueTake(s_GUI_queue *q, int id, int a, int b)
{
    if (q->m_08 != INVALID_HANDLE_VALUE) {
        int r = WaitForSingleObject(q->m_08, INFINITE);
        if (r)
            return r != WAIT_TIMEOUT ? 3 : 2;
    }
    for (s_GUI_wait *w = q->m_head; w; w = w->m_next) {
        if (w->m_id == id) {
            if (w->m_prev)
                w->m_prev->m_next = w->m_next;
            else
                q->m_head = w->m_next;
            if (w->m_next)
                w->m_next->m_prev = w->m_prev;
            else
                q->m_tail = w->m_prev;
            int r = GUI_QueueRun(q, w, a, b);
            if (q->m_08 != INVALID_HANDLE_VALUE)
                ReleaseMutex(q->m_08);
            return r;
        }
    }
    if (q->m_08 != INVALID_HANDLE_VALUE)
        ReleaseMutex(q->m_08);
    return 0;
}

class c_GUI_btn {
public:
    void Press();                                   // 0x10002650
    void Unpress();                                 // 0x10002680
    void SetImg(int i);                             // 0x10002620
    int Send(int msg, int a, int b);                // 0x100027c0
    void Redraw();                                  // 0x10003170
    void OnMouse(int ev, int x, int y, int z);      // 0x1000a5e0

    unsigned char _00[0x28];
    unsigned int m_flags;
    unsigned char _2c[0xc];
    int m_38;
    int _3c;
    int m_40;
    unsigned char _44[0xac];
    int m_f0;
    int _f4;
    int m_f8;
};

// FUNCTION: GAME 0x1000a5e0
void c_GUI_btn::OnMouse(int ev, int x, int y, int z)
{
    switch (ev) {
    case 1:
    case 2:
        Press();
        m_f0 = 1;
        break;
    case 3:
        Unpress();
        if (m_f0 && (m_flags & 0x400)) {
            m_f8 = m_f8 == 0;
            SetImg(m_40);
            Send(0x201, m_f8, 0);
            Redraw();
        }
        m_f0 = 0;
        break;
    case 9:
        Redraw();
        SetImg(m_38);
        break;
    case 10:
        Redraw();
        break;
    }
}

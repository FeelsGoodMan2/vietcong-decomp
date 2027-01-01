// GUI library, part 2: locked list, key tracks, dialogs, splitter, archive lookup.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

int GUI_HashList(void *h, void *list, unsigned int *n); // 0x10023c40
void GUI_HashListFree(void *list);                  // 0x10023c60
int GUI_HashDel(void *h, void *k);                  // 0x10023ba0
int GUI_HashSeek(void *h, void *from, int a, int b, int c); // 0x10023b10

struct s_GUI_ent {
    s_GUI_ent *m_next;
    s_GUI_ent *m_prev;
    int m_ref;
    int _0c;
    unsigned int m_id;
    int _14[2];
    int m_val;
};

struct s_GUI_list {
    unsigned int m_num;
    int _04;
    HANDLE m_lock;
    int _0c[3];
    s_GUI_ent *m_head;
    s_GUI_ent *m_tail;
    s_GUI_ent **m_sorted;
};

#define GUI_LOCK(q) \
    if ((q)->m_lock != INVALID_HANDLE_VALUE) { \
        int e = WaitForSingleObject((q)->m_lock, INFINITE); \
        if (e) \
            return e != WAIT_TIMEOUT ? 3 : 2; \
    }
#define GUI_UNLOCK(q) \
    if ((q)->m_lock != INVALID_HANDLE_VALUE) \
        ReleaseMutex((q)->m_lock);

static __forceinline int GUI_Release(s_GUI_list *q)
{
    if (q->m_lock == INVALID_HANDLE_VALUE)
        return 0;
    return ReleaseMutex(q->m_lock) ? 0 : 3;
}

// FUNCTION: GAME 0x10022600
int GUI_ListFind(s_GUI_list *q, unsigned int id, int *out)
{
    s_GUI_ent *w;
    GUI_LOCK(q)
    unsigned int n = q->m_num;
    if (!n) {
        GUI_UNLOCK(q)
        return 0xc;
    }
    s_GUI_ent **t = q->m_sorted;
    if (t) {
        unsigned int lo = 0;
        unsigned int hi = n - 1;
        while (lo != hi) {
            unsigned int mid = (lo + hi) / 2;
            w = t[mid];
            if (w->m_id == id)
                goto found;
            if (w->m_id < id) {
                if (lo == mid)
                    lo = mid + 1;
                else
                    lo = mid;
            } else
                hi = mid;
        }
        w = t[lo];
        if (w->m_id == id)
            goto found;
    } else {
        for (w = q->m_head; w; w = w->m_next)
            if (w->m_id == id)
                goto found;
    }
    GUI_UNLOCK(q)
    return 3;
found:
    if (out) {
        w->m_ref++;
        *out = w->m_val;
    }
    return GUI_Release(q);
}

static __forceinline int GUI_ListYield(s_GUI_list *q, s_GUI_ent *w, int *id, int *val)
{
    if (val) {
        w->m_ref++;
        *val = w->m_val;
    }
    if (id)
        *id = w->m_id;
    if (q->m_lock == INVALID_HANDLE_VALUE)
        return 0;
    return ReleaseMutex(q->m_lock) ? 0 : 3;
}

// FUNCTION: GAME 0x10022700
int GUI_ListAt(s_GUI_list *q, unsigned int i, int *id, int *val)
{
    s_GUI_ent *w;
    GUI_LOCK(q)
    switch (i) {
    default:
        if (i + 1 > q->m_num) {
            int r = (q->m_num != 0) + 0xc;
            GUI_UNLOCK(q)
            return r;
        }
        w = q->m_head;
        for (; i > 0; i--)
            w = w->m_next;
        break;
    case -1:
        w = q->m_head;
        if (!w) {
            GUI_UNLOCK(q)
            return 0xc;
        }
        goto found;
    case -2:
        w = q->m_tail;
        if (w) {
found:
            return GUI_ListYield(q, w, id, val);
        }
        GUI_UNLOCK(q)
        return 0xc;
    }
}

// FUNCTION: GAME 0x10022af0
int GUI_ListIds(s_GUI_list *q, unsigned int **list, unsigned int *n)
{
    GUI_LOCK(q)
    if (!q->m_num) {
        *n = 0;
        GUI_UNLOCK(q)
        return 0;
    }
    unsigned int *p = new unsigned int[q->m_num];
    if (!p) {
        GUI_UNLOCK(q)
        return 6;
    }
    s_GUI_ent *w = q->m_head;
    if (w) {
        unsigned int *d = p;
        do {
            *d++ = w->m_id;
            w = w->m_next;
        } while (w);
    }
    *n = q->m_num;
    *list = p;
    GUI_UNLOCK(q)
    return 0;
}

struct s_GUI_vec {
    float x, y, z;
};

struct s_GUI_pkey {
    int m_id;
    s_GUI_vec m_pos;
    int m_10;
};

struct s_GUI_k30 {
    int m_t;
    int _04[11];
};

class c_GUI_track {
public:
    int Get(int id, s_GUI_pkey *out, int rel);      // 0x10024a00
    int GetAt(unsigned int i, s_GUI_pkey *out, int rel); // 0x10024be0
    int SetAt(unsigned int i, s_GUI_pkey *in, int rel); // 0x10024c90
    int Sample(int t, s_GUI_k30 *out);              // 0x10026a50
    int Near(int t, s_GUI_k30 *out, int side);      // 0x10026090
    int Mix(s_GUI_k30 *a, s_GUI_k30 *b, int t, s_GUI_k30 *out, int c); // 0x10026f40

    unsigned int Num() { return (unsigned int)m_1c4; }
    unsigned int Find(int id)
    {
        for (unsigned int i = 0; i < Num(); i++)
            if (m_1bc[i]->m_id == id)
                return i;
        return 0x80000001;
    }
    int Base(s_GUI_pkey *out)
    {
        if (!out)
            return -7;
        if (m_1a4 != 2)
            return -1;
        *out = m_160;
        return 0;
    }
    int Def(s_GUI_k30 *out)
    {
        if (!out)
            return -7;
        *out = m_100;
        return 0;
    }

    unsigned char _00[0x100];
    s_GUI_k30 m_100;
    unsigned char _130[0x30];
    s_GUI_pkey m_160;
    unsigned char _174[0x30];
    int m_1a4;
    int _1a8[5];
    s_GUI_pkey **m_1bc;
    int _1c0;
    int m_1c4;
};

static __forceinline unsigned int GUI_TrackNum(c_GUI_track *t)
{
    if (t->m_1a4 != 2)
        return 0;
    return (unsigned int)t->m_1c4;
}

static __forceinline unsigned int GUI_TrackFind(c_GUI_track *t, int id)
{
    unsigned int i = 0;
    while (1) {
        if (i >= GUI_TrackNum(t))
            break;
        if (t->m_1bc[i]->m_id == id)
            return i;
        i++;
    }
    return 0x80000001;
}

// FUNCTION: GAME 0x10024a00
int c_GUI_track::Get(int id, s_GUI_pkey *out, int rel)
{
    if (!out)
        return -7;
    if (m_1a4 != 2)
        return -1;
    unsigned int i = GUI_TrackFind(this, id);
    if (i == 0x80000001)
        return 0x80000001;
    *out = *m_1bc[i];
    if (rel) {
        s_GUI_pkey b;
        Base(&b);
        out->m_pos.x += b.m_pos.x;
        out->m_pos.y += b.m_pos.y;
        out->m_pos.z += b.m_pos.z;
    }
    return 0;
}

// FUNCTION: GAME 0x10024be0
int c_GUI_track::GetAt(unsigned int i, s_GUI_pkey *out, int rel)
{
    if (!out)
        return -7;
    if (m_1a4 != 2)
        return -1;
    if (i >= GUI_TrackNum(this))
        return -6;
    *out = *m_1bc[i];
    if (rel) {
        s_GUI_pkey b;
        Base(&b);
        out->m_pos.x += b.m_pos.x;
        out->m_pos.y += b.m_pos.y;
        out->m_pos.z += b.m_pos.z;
    }
    return 0;
}

// FUNCTION: GAME 0x10024c90
int c_GUI_track::SetAt(unsigned int i, s_GUI_pkey *in, int rel)
{
    if (!in)
        return -7;
    if (m_1a4 != 2)
        return -1;
    if (i >= GUI_TrackNum(this))
        return -6;
    if (rel) {
        s_GUI_pkey b;
        Base(&b);
        s_GUI_vec v;
        v.x = in->m_pos.x - b.m_pos.x;
        v.y = in->m_pos.y - b.m_pos.y;
        v.z = in->m_pos.z - b.m_pos.z;
        m_1bc[i]->m_pos = v;
        m_1bc[i]->m_id = in->m_id;
    } else
        *m_1bc[i] = *in;
    return 0;
}

// FUNCTION: GAME 0x10026a50
int c_GUI_track::Sample(int t, s_GUI_k30 *out)
{
    s_GUI_k30 a, b;
    out->m_t = t;
    int ra = Near(t, &a, 1);
    if (ra == 0x80000001)
        return ra;
    int rb = Near(t, &b, 2);
    if (rb == 0x80000001)
        return rb;
    if (ra == 0x80000002) {
        if (rb == ra) {
            Def(out);
            out->m_t = t;
            return 0;
        }
        *out = b;
        out->m_t = t;
        return 0;
    }
    if (rb == 0x80000002) {
        *out = a;
        out->m_t = t;
        return 0;
    }
    Mix(&a, &b, t, out, 0);
    return 0;
}

// FUNCTION: GAME 0x10025340
s_GUI_vec GUI_Project(const s_GUI_vec &v, const float *m)
{
    s_GUI_vec r;
    float w = 1.0f / (v.x * m[3] + v.y * m[7] + v.z * m[11] + m[15]);
    r.x = (v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12]) * w;
    r.y = (v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13]) * w;
    r.z = (v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]) * w;
    return r;
}

struct s_GUI_fileDlg {
    int m_save;
    int m_multi;
    HWND m_owner;
    HINSTANCE m_inst;
    const char *m_title;
    const char *m_filter;
    int m_filterIdx;
    const char *m_ext;
    const char *m_dir;
    char m_file[0x104];
};

extern "C" int __stdcall GUI_SaveName(OPENFILENAMEA *o); // 0x101d5266
extern "C" int __stdcall GUI_OpenName(OPENFILENAMEA *o); // 0x101d5260

// STUB: GAME 0x1002b780 zero kept in ecx instead of ebx
int GUI_FileDialog(s_GUI_fileDlg *d)
{
    OPENFILENAMEA o;
    o.lStructSize = sizeof(o);
    o.hwndOwner = d->m_owner;
    o.hInstance = d->m_inst;
    o.lpstrFilter = d->m_filter;
    o.lpstrCustomFilter = 0;
    o.nMaxCustFilter = 0;
    o.nFilterIndex = d->m_filterIdx;
    o.lpstrFile = d->m_file;
    *o.lpstrFile = 0;
    o.nMaxFile = 0x104;
    o.lpstrFileTitle = 0;
    o.nMaxFileTitle = 0;
    o.lpstrInitialDir = d->m_dir;
    o.lpstrTitle = d->m_title;
    o.Flags = (d->m_multi ? 0x200 : 0) | 0xa8000c;
    o.nFileOffset = 0;
    o.nFileExtension = 0;
    o.lpstrDefExt = d->m_ext;
    o.lCustData = 0;
    o.lpfnHook = 0;
    o.lpTemplateName = 0;
    if (d->m_save ? GUI_SaveName(&o) : GUI_OpenName(&o))
        return o.nFileOffset;
    return 0;
}

int GUI_IsNumber(char *s);                          // 0x10023340
int GUI_ParseFloat(float *out, char *s);            // 0x10023470

// FUNCTION: GAME 0x1002c040
float GUI_DlgFloat(HWND h, int id, int *ok)
{
    char buf[256] = "";
    float f;
    GetDlgItemTextA(h, id, buf, 256);
    if (!GUI_IsNumber(buf)) {
        if (ok)
            *ok = 0;
        return 0.0f;
    }
    if (!GUI_ParseFloat(&f, buf)) {
        if (ok)
            *ok = 1;
        return f;
    }
    if (ok)
        *ok = 0;
    return 0.0f;
}

// FUNCTION: GAME 0x1002de10
BOOL CALLBACK GUI_NameDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    char *p;
    switch (msg) {
    default:
        return FALSE;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL:
            EndDialog(h, 1);
            return TRUE;
        case IDOK:
            p = (char *)GetWindowLongA(h, GWL_USERDATA);
            GetDlgItemTextA(h, 0x3ec, p, 0x104);
            EndDialog(h, 0);
            return TRUE;
        }
        break;
    case WM_INITDIALOG:
        SetDlgItemTextA(h, 0x3ec, (char *)lp);
        SendDlgItemMessageA(h, 0x3ec, EM_SETSEL, 0, -1);
        SetFocus(GetDlgItem(h, 0x3ec));
        SetWindowLongA(h, GWL_USERDATA, lp);
        break;
    }
    return TRUE;
}

class c_GUI_hnode {
public:
    void SetHidden(int on);                         // 0x10002940

    unsigned char _00[0x28];
    unsigned int m_flags;
    unsigned char _2c[8];
    void *m_34;
};

// FUNCTION: GAME 0x10002940
void c_GUI_hnode::SetHidden(int on)
{
    c_GUI_hnode **list;
    unsigned int n;
    if (((~m_flags >> 6) & 1) == on)
        return;
    unsigned int old = m_flags;
    if (on) {
        m_flags &= ~0x40;
        if (m_flags != old)
            m_flags |= 0x10;
    } else {
        m_flags |= 0x40;
        if (m_flags != old)
            m_flags |= 0x10;
    }
    if (GUI_HashList(m_34, &list, &n) || !n)
        return;
    for (unsigned int i = 0; i < n; i++) {
        c_GUI_hnode *c = list[i];
        if (on) {
            if (!(c->m_flags & 0x2000))
                c->SetHidden(1);
        } else if (c->m_flags & 0x40)
            c->m_flags |= 0x2000;
        else {
            c->m_flags &= ~0x2000;
            c->SetHidden(0);
        }
    }
    GUI_HashListFree(list);
}

struct s_GUI_pak {
    int m_magic;
    int m_k0;
    int m_k1;
    int m_0c;
    int m_10;
    int m_14;
};

class c_GUI_pakFile {
public:
    int Seek(int *key);                             // 0x10009760

    unsigned char _00[0x10];
    unsigned int m_10;
    unsigned int m_14;
    int _18;
    void *m_1c;
    unsigned int m_20;
    int _24;
    s_GUI_pak *m_28;
};

// FUNCTION: GAME 0x10009760
int c_GUI_pakFile::Seek(int *key)
{
    s_GUI_pak *p, *end;
    if (m_20 & 0x10000000)
        return 0x10;
    if (!m_28) {
        p = (s_GUI_pak *)m_10;
        end = (s_GUI_pak *)(m_14 + m_10);
    } else {
        p = (s_GUI_pak *)((char *)m_28 + m_28->m_0c);
        end = (s_GUI_pak *)((char *)m_28 + (m_28->m_10 + m_28->m_0c));
    }
    while (p < end) {
        if (p->m_magic != 0x2e5c2f2e)
            return 0xff;
        if ((p->m_14 & 1) && p->m_k0 == key[0] && p->m_k1 == key[1]) {
            int r = GUI_HashSeek(m_1c, m_28, 0, -2, 0);
            if (!r)
                m_28 = p;
            return r;
        }
        p = (s_GUI_pak *)((char *)p + (p->m_10 + p->m_0c));
    }
    return 0xe;
}

class c_GUI_gnode {
public:
    void Unlink();                                  // 0x100018a0
    void Attach(void *owner);                       // 0x10001d80
};

struct s_GUI_gcell {
    c_GUI_gnode *m_node;
    int m_val;
};

struct s_GUI_grow {
    int _00[5];
    s_GUI_gcell *m_14;
};

int GUI_HashAt(void *h, int i, void **key, s_GUI_grow **out); // 0x10023b80

class c_GUI_grid2 {
public:
    int SetCell(int row, unsigned int col, s_GUI_gcell *c); // 0x1000bad0
    void Layout();                                  // 0x1000bc10
    void Redraw();                                  // 0x10003170

    unsigned char _00[0xf0];
    void *m_f0;
    int _f4;
    unsigned int m_f8;
};

// FUNCTION: GAME 0x1000bad0
int c_GUI_grid2::SetCell(int row, unsigned int col, s_GUI_gcell *c)
{
    void *key;
    s_GUI_grow *r;
    if (!c || col >= m_f8 || GUI_HashAt(m_f0, row, &key, &r))
        return 0;
    if (r->m_14[col].m_node)
        r->m_14[col].m_node->Unlink();
    c->m_node->Attach(this);
    r->m_14[col].m_node = c->m_node;
    r->m_14[col].m_val = c->m_val;
    GUI_HashDel(m_f0, key);
    Layout();
    Redraw();
    return 1;
}

struct s_GUI_line {
    int m_n;
    int m_04;
    int m_08;
};

class c_GUI_text {
public:
    int Ends(s_GUI_line *a, s_GUI_line *b);         // 0x1001cca0
    void Last(s_GUI_line *o)
    {
        if (m_108)
            *o = m_100[m_108 - 1];
    }
    int Count(int n)
    {
        int c = 0;
        for (int i = 0; i < n; i++)
            if (m_12c[i])
                c++;
        return c;
    }

    unsigned char _00[0x100];
    s_GUI_line *m_100;
    int _104;
    unsigned int m_108;
    float m_10c;
    unsigned char _110[0x1c];
    int *m_12c;
};

// FUNCTION: GAME 0x1001cca0
int c_GUI_text::Ends(s_GUI_line *a, s_GUI_line *b)
{
    int c, i;
    if (m_108) {
        if (a) {
            c = 0;
            for (i = 0; i < m_100[0].m_n; i++)
                if (m_12c[i])
                    c++;
            *a = m_100[0];
            a->m_n = c;
        }
        if (b) {
            c = 0;
            if (m_108)
                *b = m_100[m_108 - 1];
            for (i = 0; i < b->m_n; i++)
                if (m_12c[i])
                    c++;
            b->m_n = c;
        }
    }
    return (int)m_10c;
}

// FUNCTION: GAME 0x10021ef0
int GUI_Split(char *dst, char *src, char *delim, char *quote)
{
    int quoted = 0;
    char c = *src;
    if (!c) {
        dst[0] = c;
        dst[1] = c;
        return 0;
    }
    int has = 0;
    int n = 0;
    while (c) {
        int found = 0;
        if (quoted) {
            if (c != quote[1]) {
                has = 1;
                *dst++ = c;
            }
            else {
                quoted = 0;
                n++;
                *dst++ = 0;
                has = 0;
            }
        }
        else {
            for (char *d = delim; *d; d++) {
                if (c == *d) {
                    found = 1;
                    break;
                }
            }
            if (quote && c == quote[0])
                quoted = 1;
            else if (found) {
                if (has) {
                    n++;
                    *dst++ = 0;
                    has = 0;
                }
            }
            else {
                {
                    has = 1;
                    *dst++ = c;
                }
            }
        }
        c = *++src;
    }
    if (has)
        n++;
    *dst = 0;
    return n;
}

struct s_GUI_tri {
    int a, b, c;
};

class c_GUI_triArr {
public:
    int Resize(unsigned int n, int keep);           // 0x1001ef80

    s_GUI_tri *m_data;
    unsigned int m_cap;
    unsigned int m_num;
};

// FUNCTION: GAME 0x1001ef80
int c_GUI_triArr::Resize(unsigned int n, int keep)
{
    s_GUI_tri *p;
    if (n == m_cap) {
        if (!keep)
            m_num = 0;
        return 1;
    }
    if (n) {
        p = (s_GUI_tri *)operator new((n + 1) * sizeof(s_GUI_tri));
        if (!p)
            return 0;
        if (keep) {
            int c = n < m_cap ? n : m_cap;
            for (int i = 0; i < c; i++)
                p[i] = m_data[i];
            if (m_num > n)
                m_num = n;
        } else
            m_num = 0;
    } else
        p = 0;
    delete m_data;
    m_cap = n;
    m_data = p;
    return 1;
}

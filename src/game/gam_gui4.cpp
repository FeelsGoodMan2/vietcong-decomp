// GUI library, part 4: locked list deletion and sorting, memo clearing, label drawing, multi-select paths.
#include <windows.h>
#include <string.h>

struct s_GUI_ent {
    s_GUI_ent *m_next;
    s_GUI_ent *m_prev;
    int m_ref;
    HANDLE m_event;
    unsigned int m_id;
    int _14[2];
    int m_val;
};

struct s_GUI_list {
    unsigned int m_num;
    int _04;
    HANDLE m_lock;
    HANDLE m_event;
    int m_closing;
    int _14;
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

static inline int GUI_Wait(HANDLE h)
{
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    int e = WaitForSingleObject(h, INFINITE);
    if (e)
        return e != WAIT_TIMEOUT ? 3 : 2;
    return 0;
}

static inline int GUI_Release(HANDLE h)
{
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    return ReleaseMutex(h) ? 0 : 3;
}

int GUI_ListUnref(s_GUI_list *q, unsigned int id);  // 0x100227f0
int GUI_ListGet(s_GUI_list *q, unsigned int **out, unsigned int *n); // 0x10022af0

static __forceinline int GUI_Unlock(HANDLE h)
{
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    return ReleaseMutex(h) ? 0 : 3;
}

static __forceinline int GUI_NewEvent(HANDLE *out)
{
    HANDLE ev = CreateEventA(0, TRUE, 0, 0);
    if (!ev)
        return 8;
    *out = ev;
    return 0;
}

static __forceinline void GUI_CloseEvent(HANDLE h)
{
    if (h != INVALID_HANDLE_VALUE && h)
        CloseHandle(h);
}

// FUNCTION: GAME 0x100229e0
int GUI_ListDel(s_GUI_list *q, unsigned int id, int wait)
{
    HANDLE ev;
    int r;
    GUI_LOCK(q)
    s_GUI_ent *w;
    for (w = q->m_head; w; w = w->m_next) {
        if (w->m_id == id)
            goto found;
    }
    GUI_Unlock(q->m_lock);
    return 3;
found:
    if (wait) {
        r = GUI_NewEvent(&ev);
        if (r) {
            GUI_Unlock(q->m_lock);
            return r;
        }
        w->m_event = ev;
    }
    GUI_Unlock(q->m_lock);
    r = GUI_ListUnref(q, id);
    if (r) {
        if (wait)
            GUI_CloseEvent(ev);
        return r;
    }
    if (wait) {
        r = GUI_Wait(ev);
        GUI_CloseEvent(ev);
    }
    return r;
}

// FUNCTION: GAME 0x10022d90
int GUI_ListFree(s_GUI_list *q, int del, int wait)
{
    unsigned int *ids;
    unsigned int n;
    GUI_LOCK(q)
    q->m_closing = 1;
    GUI_UNLOCK(q)
    if (del) {
        if (!GUI_ListGet(q, &ids, &n) && n) {
            for (unsigned int i = 0; i < n; i++)
                GUI_ListDel(q, ids[i], wait);
            operator delete(ids);
        }
    }
    if (q->m_lock != INVALID_HANDLE_VALUE)
        WaitForSingleObject(q->m_lock, INFINITE);
    if (q->m_lock != INVALID_HANDLE_VALUE)
        CloseHandle(q->m_lock);
    if (q->m_event != INVALID_HANDLE_VALUE)
        WaitForSingleObject(q->m_event, INFINITE);
    if (q->m_event != INVALID_HANDLE_VALUE)
        CloseHandle(q->m_event);
    if (q->m_sorted)
        operator delete(q->m_sorted);
    operator delete(q);
    return 0;
}

// FUNCTION: GAME 0x10022e90
int GUI_ListSort(s_GUI_list *q)
{
    s_GUI_ent *w;
    s_GUI_ent *best;
    GUI_LOCK(q)
    if (q->m_sorted) {
        operator delete(q->m_sorted);
        q->m_sorted = 0;
    }
    unsigned int n = q->m_num;
    unsigned int &r = n;
    if (r) {
        r <<= 2;
        s_GUI_ent **t = (s_GUI_ent **)operator new(r);
        q->m_sorted = t;
        if (!t) {
            GUI_UNLOCK(q)
            return 6;
        }
        unsigned int k = 0;
        unsigned int lo = 0;
        for (w = q->m_head; w; w = w->m_next)
            if (w->m_id == 0)
                q->m_sorted[k++] = w;
        while (k < q->m_num) {
            unsigned int min = 0xffffffff;
            for (w = q->m_head; w; w = w->m_next)
                if (w->m_id > lo && w->m_id < min) {
                    best = w;
                    min = w->m_id;
                }
            for (w = best; w; w = w->m_next)
                if (w->m_id == min)
                    q->m_sorted[k++] = w;
            lo = min;
        }
    }
    return GUI_Release(q->m_lock);
}

struct s_GUI_vec {
    float x, y, z;
};
struct s_GUI_key {
    int m_id;
    s_GUI_vec m_pos;
    int _10;
};

class c_GUI_track {
public:
    int SetKey(int id, s_GUI_key *k, int rel);      // 0x10024ad0
    unsigned int Find(int id)
    {
        unsigned int i = 0;
        for (;;) {
            if (i >= m_num)
                return 0x80000001;
            if (m_keys[i]->m_id == id)
                return i;
            i++;
        }
    }
    void GetBase(s_GUI_key *o)
    {
        if (o)
            *o = m_base;
    }

    unsigned char _00[0x160];
    s_GUI_key m_base;
    unsigned char _174[0x30];
    int m_kind;                     // +0x1a4
    unsigned char _1a8[0x14];
    s_GUI_key **m_keys;             // +0x1bc
    int _1c0;
    unsigned int m_num;
};

// STUB: GAME 0x10024ad0 this kept in edx in the original, spilled in ours
int c_GUI_track::SetKey(int id, s_GUI_key *k, int rel)
{
    if (!k)
        return -7;
    if (m_kind != 2)
        return -1;
    unsigned int i = Find(id);
    if (i == 0x80000001)
        return 0x80000001;
    if (rel) {
        s_GUI_key b;
        GetBase(&b);
        s_GUI_vec v;
        v.x = k->m_pos.x - b.m_pos.x;
        v.y = k->m_pos.y - b.m_pos.y;
        v.z = k->m_pos.z - b.m_pos.z;
        m_keys[i]->m_pos = v;
    } else
        m_keys[i]->m_pos = k->m_pos;
    m_keys[i]->m_id = id;
    return 0;
}

// FUNCTION: GAME 0x100302c0
int GUI_GetSelFile(char *src, char *dst, int idx)
{
    int n = strlen(src);
    if (src[n + 1]) {
        int i;
        int pos = n + 1;
        for (i = 0; i < idx; i++) {
            pos += strlen(src + pos) + 1;
            if (!strlen(src + pos))
                return i;
        }
        char *p = src + pos;
        int len = strlen(p) + 1;
        memcpy(dst, p, len);
        if (strlen(dst))
            return i;
        return i - 1;
    }
    n = strlen(src);
    while (src[n] != '\\')
        n--;
    char *p = src + n + 1;
    int len = strlen(p) + 1;
    memcpy(dst, p, len);
    return 0;
}

struct s_GUI_scrollInfo {
    float m_min;
    float m_max;
    float m_pos;
    float m_page;
    float m_step;
    unsigned int m_flags;
};
class c_GUI_bar {
public:
    void Hide(unsigned int f);                      // 0x10001950
    int SetInfo(s_GUI_scrollInfo *s);               // 0x10014760
    void GetInfo(s_GUI_scrollInfo *s);              // 0x10014830
};
class c_GUI_row {
public:
    ~c_GUI_row();                                   // 0x1000e110
    int _00;
};
class c_GUI_canvas {
public:
    void SetColor(int c);                           // 0x100060f0
    void Frame(RECT *r, int c);                     // 0x10005ba0
    void Clear(RECT *r);                            // 0x10005a60
};
class c_GUI_font2 {
public:
    int Release();                                  // 0x100054f0
    void Draw(c_GUI_canvas *c, char *text, int fmt, RECT *r); // 0x10008400

    int _00[6];
    int m_h;
};
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180

class c_GUI_base {
public:
    void Redraw();                                  // 0x10003170
    int GetFont(int i, c_GUI_font2 **out);          // 0x10002fa0
    void Flush(RECT *r);                            // 0x10001a20

    int _00[3];
    RECT m_rc;                      // +0x0c
    c_GUI_canvas *m_canvas;         // +0x1c
    int _20[3];
    unsigned int m_flags;           // +0x2c
    int _30[8];
    int m_50;
    int _54;
    int m_58;
    int _5c[5];
    char *m_text;                   // +0x70
    int _74[17];
    int m_fmt;                      // +0xb8
    int _bc[13];
};

class c_GUI_label : public c_GUI_base {
public:
    void Draw();                                    // 0x10012600
};

// STUB: GAME 0x10012600 text height added in eax in the original
void c_GUI_label::Draw()
{
    c_GUI_font2 *f;
    if (m_flags & 0x80000000) {
        m_canvas->SetColor(m_58);
        m_canvas->Frame(&m_rc, m_50);
    } else
        m_canvas->Clear(&m_rc);
    if (!GetFont(0, &f)) {
        RECT r;
        r.left = m_flags >> 31 | 2;
        r.right = m_rc.right - 4;
        int y = (m_rc.bottom - f->m_h) / 2;
        r.top = y;
        y += f->m_h;
        r.bottom = y;
        f->Draw(m_canvas, m_text, m_fmt, &r);
        f->Release();
    }
    Flush(&m_rc);
}

class c_GUI_memo2 : public c_GUI_base {
public:
    int Clear();                                    // 0x1000e020
    void Select(int a, int b);                      // 0x1000dca0

    int _f0[2];
    int m_f8;
    int _fc;
    int m_100;
    int m_104;
    int _108[6];
    c_GUI_row **m_rows;             // +0x120
    int m_max;
    unsigned int m_num;
    c_GUI_bar *m_bar;
};

// FUNCTION: GAME 0x1000e020
int c_GUI_memo2::Clear()
{
    s_GUI_scrollInfo s;
    unsigned int i;
    int *q = &m_f8;

    m_100 = 0;
    *q = 0;
    for (i = 0; i < m_num; i++)
        delete m_rows[i];

    m_num = 0;
    GAM_ZeroMem(m_rows, m_max * 4);
    Select(0xeeeeeeee, 1);
    m_bar->GetInfo(&s);
    s.m_pos = 0;
    s.m_max = 0;
    s.m_page = 0;
    s.m_min = 0;
    m_bar->SetInfo(&s);
    if (m_bar) {
        m_bar->Hide(0x20);
        m_104 = 0;
    }
    Redraw();
    return m_max;
}

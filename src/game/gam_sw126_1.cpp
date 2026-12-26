// Swarm 126: GUI locked lists and string helpers.
#include <windows.h>
#include <string.h>

struct s_GUI_ent {
    s_GUI_ent *m_next;
    s_GUI_ent *m_prev;
    int m_ref;
    HANDLE m_event;
    unsigned int m_id;
    char *m_data;
    int m_size;
    int m_val;
};

struct s_GUI_list {
    unsigned int m_num;
    int m_threaded;
    HANDLE m_lock;
    HANDLE m_event;
    int m_closing;
    void (*m_free)(unsigned int id, int val);
    s_GUI_ent *m_head;
    s_GUI_ent *m_tail;
    s_GUI_ent **m_sorted;
};

struct s_DL_list;
struct s_DL_node;
int DL_Insert(s_DL_list *l, s_DL_node *n, int where, unsigned int data); // 0x10022110

// STUB: GAME 0x100222b0 inline asm memset in the original
int GAM_100222b0(int list, int id, int val, int where)
{
    s_GUI_list *q = (s_GUI_list *)list;
    s_GUI_ent *n = (s_GUI_ent *)operator new(sizeof(s_GUI_ent));
    if (n) {
        memset(n, 0, sizeof(s_GUI_ent));
        if (q->m_lock != INVALID_HANDLE_VALUE) {
            int e = WaitForSingleObject(q->m_lock, INFINITE);
            if (e) {
                int r = e != WAIT_TIMEOUT ? 3 : 2;
                operator delete(n);
                return r;
            }
        }
        if (q->m_closing) {
            if (q->m_lock != INVALID_HANDLE_VALUE)
                ReleaseMutex(q->m_lock);
            operator delete(n);
            return 0xf;
        }
        n->m_val = val;
        n->m_ref = 1;
        n->m_id = id;
        n->m_event = 0;
        if (where != -2) {
            if (where != -1) {
                int r = DL_Insert((s_DL_list *)q, (s_DL_node *)n, -5, where);
                if (r) {
                    if (q->m_lock != INVALID_HANDLE_VALUE)
                        ReleaseMutex(q->m_lock);
                    return r;
                }
            } else {
                n->m_next = q->m_head;
                n->m_prev = 0;
                if (q->m_head) {
                    q->m_head->m_prev = n;
                    q->m_head = n;
                } else {
                    q->m_tail = n;
                    q->m_head = n;
                }
            }
        } else {
            n->m_next = 0;
            n->m_prev = q->m_tail;
            if (q->m_tail)
                q->m_tail->m_next = n;
            else
                q->m_head = n;
            q->m_tail = n;
        }
        q->m_num++;
        if (q->m_lock != INVALID_HANDLE_VALUE)
            ReleaseMutex(q->m_lock);
    }
    return 0;
}

// STUB: GAME 0x10022420 inline asm memset in the original
int GAM_10022420(int list, int id, int val, int where, int data)
{
    s_GUI_list *q = (s_GUI_list *)list;
    s_GUI_ent *n = (s_GUI_ent *)operator new(sizeof(s_GUI_ent));
    if (n) {
        memset(n, 0, sizeof(s_GUI_ent));
        if (q->m_lock != INVALID_HANDLE_VALUE) {
            int e = WaitForSingleObject(q->m_lock, INFINITE);
            if (e) {
                int r = e != WAIT_TIMEOUT ? 3 : 2;
                operator delete(n);
                return r;
            }
        }
        if (q->m_closing) {
            if (q->m_lock != INVALID_HANDLE_VALUE)
                ReleaseMutex(q->m_lock);
            operator delete(n);
            return 0xf;
        }
        n->m_id = id;
        n->m_ref = 1;
        n->m_event = 0;
        n->m_val = val;
        int r = DL_Insert((s_DL_list *)q, (s_DL_node *)n, where, data);
        if (r) {
            if (q->m_lock != INVALID_HANDLE_VALUE)
                ReleaseMutex(q->m_lock);
            operator delete(n);
            return r;
        }
        q->m_num++;
        if (q->m_lock != INVALID_HANDLE_VALUE)
            ReleaseMutex(q->m_lock);
    }
    return 0;
}

// STUB: GAME 0x100227f0 inline asm memcpy and frame pointer in the original
int GUI_ListUnref(s_GUI_list *q, unsigned int id)
{
    unsigned int idx;
    s_GUI_ent *w;
    if (q->m_lock != INVALID_HANDLE_VALUE) {
        int e = WaitForSingleObject(q->m_lock, INFINITE);
        if (e)
            return e != WAIT_TIMEOUT ? 3 : 2;
    }
    unsigned int n = q->m_num;
    if (!n) {
        if (q->m_lock != INVALID_HANDLE_VALUE)
            ReleaseMutex(q->m_lock);
        return 0xc;
    }
    s_GUI_ent **t = q->m_sorted;
    if (t) {
        unsigned int lo = 0;
        unsigned int hi = n - 1;
        while (lo != hi) {
            unsigned int mid = (hi + lo) >> 1;
            w = t[mid];
            if (w->m_id == id) {
                idx = mid;
                goto found;
            }
            if (w->m_id >= id)
                hi = mid;
            else if (lo == mid)
                lo = mid + 1;
            else
                lo = mid;
        }
        w = t[lo];
        if (w->m_id == id) {
            idx = lo;
            goto found;
        }
    } else {
        for (w = q->m_head; w; w = w->m_next)
            if (w->m_id == id)
                goto found;
    }
    if (q->m_lock != INVALID_HANDLE_VALUE)
        ReleaseMutex(q->m_lock);
    return 3;
found:
    if (--w->m_ref == 0) {
        s_GUI_ent **s = q->m_sorted;
        if (s) {
            unsigned int cnt = q->m_num;
            if (idx + 1 < cnt)
                memcpy(&s[idx], &s[idx + 1], (cnt - idx - 1) * 4);
        }
        if (w->m_prev)
            w->m_prev->m_next = w->m_next;
        else
            q->m_head = w->m_next;
        if (w->m_next)
            w->m_next->m_prev = w->m_prev;
        else
            q->m_tail = w->m_prev;
        q->m_num--;
        if (q->m_lock != INVALID_HANDLE_VALUE)
            ReleaseMutex(q->m_lock);
        if (q->m_free)
            q->m_free(w->m_id, w->m_val);
        HANDLE ev = w->m_event;
        if (w->m_data)
            operator delete(w->m_data);
        operator delete(w);
        if (ev && ev != INVALID_HANDLE_VALUE)
            SetEvent(ev);
        return 0;
    }
    if (q->m_lock != INVALID_HANDLE_VALUE)
        ReleaseMutex(q->m_lock);
    return 0;
}

// STUB: GAME 0x10022ba0 inline asm strlen/strcpy in the original
int GAM_10022ba0(int list, int id, int str)
{
    s_GUI_list *q = (s_GUI_list *)list;
    char *s = (char *)str;
    if (q->m_lock != INVALID_HANDLE_VALUE) {
        int e = WaitForSingleObject(q->m_lock, INFINITE);
        if (e)
            return e != WAIT_TIMEOUT ? 3 : 2;
    }
    s_GUI_ent *w;
    for (w = q->m_head; w; w = w->m_next)
        if (w->m_id == id)
            break;
    if (!w) {
        if (q->m_lock != INVALID_HANDLE_VALUE)
            ReleaseMutex(q->m_lock);
        return 3;
    }
    if (w->m_data)
        operator delete(w->m_data);
    if (s) {
        int len = strlen(s);
        w->m_size = len + 1;
        char *d = (char *)operator new(len + 1);
        w->m_data = d;
        if (d)
            strcpy(d, s);
    } else {
        w->m_data = 0;
        w->m_size = 0;
    }
    if (q->m_lock == INVALID_HANDLE_VALUE)
        return 0;
    return ReleaseMutex(q->m_lock) ? 0 : 3;
}

// STUB: GAME 0x10022cb0 inline asm memset in the original
int GAM_10022cb0(int fn, int threaded)
{
    s_GUI_list *q = (s_GUI_list *)operator new(sizeof(s_GUI_list));
    if (!q)
        return 0;
    memset(q, 0, sizeof(s_GUI_list));
    if (threaded) {
        q->m_lock = CreateMutexA(0, FALSE, 0);
        if (!q->m_lock) {
            operator delete(q);
            return 0;
        }
        q->m_event = CreateMutexA(0, FALSE, 0);
        if (!q->m_event) {
            if (q->m_lock != INVALID_HANDLE_VALUE)
                CloseHandle(q->m_lock);
            operator delete(q);
            return 0;
        }
    } else {
        q->m_lock = INVALID_HANDLE_VALUE;
        q->m_event = INVALID_HANDLE_VALUE;
    }
    q->m_free = (void (*)(unsigned int, int))fn;
    q->m_threaded = threaded;
    q->m_closing = 0;
    return (int)q;
}

// STUB: GAME 0x10023250 inline asm strlen and repe cmpsb in the original
int GAM_StrCmpI(const char *a, const char *b)
{
    unsigned int la = a ? strlen(a) : 0;
    unsigned int lb = b ? strlen(b) : 0;
    if (lb == la && !lb)
        return 0;
    unsigned int n = lb;
    if (lb >= la)
        n = la;
    if (!lb)
        return 1;
    if (!la)
        return 2;
    unsigned int i;
    for (i = 0; i + 1 < n && a[i] == b[i]; i++)
        ;
    if ((unsigned char)a[i] > (unsigned char)b[i])
        return 1;
    if ((unsigned char)a[i] < (unsigned char)b[i])
        return 2;
    if (la > lb)
        return 1;
    if (la == lb)
        return 0;
    return 2;
}

// STUB: GAME 0x10023750 inline asm strlen in the original
int GAM_RegSetStr(HKEY k, const char *n, const char *s)
{
    char empty = 0;
    if (!n)
        return 5;
    if (!s)
        s = &empty;
    return RegSetValueExA(k, n, 0, 1, (const BYTE *)s, strlen(s) + 1) ? 0xff : 0;
}

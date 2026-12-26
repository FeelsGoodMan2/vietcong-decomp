// logs.dll: reference counted handle table (insert, release, create) and a string compare.
// The originals zero and copy memory with inline assembler.
#include <windows.h>
#include <string.h>

#pragma optimize("y", off)

typedef unsigned long ulong;

struct WNode {
    WNode *m_next;              // 0x00
    WNode *m_prev;              // 0x04
    int m_refs;                 // 0x08
    HANDLE m_event;             // 0x0c
    unsigned long m_id;         // 0x10
    void *m_14;                 // 0x14
    int m_18;                   // 0x18
    void *m_obj;                // 0x1c
};

struct WTab {
    unsigned long m_count;                        // 0x00
    int m_04;                                     // 0x04
    HANDLE m_mutex;                               // 0x08
    HANDLE m_mutex2;                              // 0x0c
    int m_closed;                                 // 0x10
    void (*m_destroy)(unsigned long id, void *o); // 0x14
    WNode *m_head;                                // 0x18
    WNode *m_tail;                                // 0x1c
    WNode **m_sorted;                             // 0x20
};

struct s_WTab;

int HTAB_Insert(WTab *t, WNode *n, int mode, unsigned long id);

static __forceinline void Unlock(WTab *t)
{
    if (t->m_mutex != INVALID_HANDLE_VALUE)
        ReleaseMutex(t->m_mutex);
}

static __forceinline HANDLE CreateMutexChecked()
{
    HANDLE h = CreateMutexA(0, 0, 0);
    if (h != (HANDLE)0x198 && !h)
        return 0;
    return h;
}

// STUB: LOGS 0x1012fbb0 original clears the node with inline asm
int LOG_1012fbb0(s_WTab *tab, unsigned long id, void *obj, unsigned long timeout)
{
    WTab *t = (WTab *)tab;
    WNode *n = new WNode;
    if (n) {
        memset(n, 0, sizeof(WNode));
        if (t->m_mutex != INVALID_HANDLE_VALUE) {
            DWORD r = WaitForSingleObject(t->m_mutex, INFINITE);
            if (r) {
                int e = r == WAIT_TIMEOUT ? 2 : 3;
                delete n;
                return e;
            }
        }
        if (t->m_closed) {
            Unlock(t);
            delete n;
            return 0xf;
        }
        n->m_obj = obj;
        n->m_refs = 1;
        n->m_id = id;
        n->m_event = 0;
        switch (timeout) {
        case (ulong)-2:
            n->m_next = 0;
            n->m_prev = t->m_tail;
            if (t->m_tail) {
                t->m_tail->m_next = n;
                t->m_tail = n;
            } else {
                t->m_head = n;
                t->m_tail = n;
            }
            break;
        case (ulong)-1:
            n->m_next = t->m_head;
            n->m_prev = 0;
            if (t->m_head) {
                t->m_head->m_prev = n;
                t->m_head = n;
            } else {
                t->m_tail = n;
                t->m_head = n;
            }
            break;
        default: {
            int err = HTAB_Insert(t, n, -5, timeout);
            if (err) {
                Unlock(t);
                return err;
            }
            break;
        }
        }
        t->m_count++;
        Unlock(t);
    }
    return 0;
}

// STUB: LOGS 0x1012ffb0 original closes the gap in the sorted array with inline asm
unsigned long LOG_1012ffb0(s_WTab *tab, unsigned long id)
{
    WTab *t = (WTab *)tab;
    WNode *n;
    unsigned long idx;
    if (t->m_mutex != INVALID_HANDLE_VALUE) {
        DWORD r = WaitForSingleObject(t->m_mutex, INFINITE);
        if (r)
            return r == WAIT_TIMEOUT ? 2 : 3;
    }
    if (!t->m_count) {
        Unlock(t);
        return 0xc;
    }
    if (t->m_sorted) {
        unsigned long lo = 0;
        unsigned long hi = t->m_count - 1;
        while (lo != hi) {
            unsigned long mid = (lo + hi) >> 1;
            n = t->m_sorted[mid];
            if (n->m_id == id) {
                idx = mid;
                goto found;
            }
            if (n->m_id < id) {
                if (lo == mid)
                    lo = mid + 1;
                else
                    lo = mid;
            } else {
                hi = mid;
            }
        }
        n = t->m_sorted[lo];
        if (n->m_id == id) {
            idx = lo;
            goto found;
        }
    } else {
        for (n = t->m_head; n; n = n->m_next) {
            if (n->m_id == id)
                goto found;
        }
    }
    Unlock(t);
    return 3;
found:
    if (--n->m_refs == 0) {
        if (t->m_sorted) {
            if (idx + 1 < t->m_count)
                memcpy(&t->m_sorted[idx], &t->m_sorted[idx + 1], (t->m_count - (idx + 1)) * 4);
        }
        if (n->m_prev)
            n->m_prev->m_next = n->m_next;
        else
            t->m_head = n->m_next;
        if (n->m_next)
            n->m_next->m_prev = n->m_prev;
        else
            t->m_tail = n->m_prev;
        t->m_count--;
        Unlock(t);
        if (t->m_destroy)
            t->m_destroy(n->m_id, n->m_obj);
        HANDLE ev = n->m_event;
        if (n->m_14)
            delete n->m_14;
        delete n;
        if (ev && ev != INVALID_HANDLE_VALUE)
            SetEvent(ev);
        return 0;
    }
    Unlock(t);
    return 0;
}

// STUB: LOGS 0x10130360 original clears the table with inline asm
s_WTab *LOG_10130360(void *f, int a)
{
    WTab *t = new WTab;
    if (t) {
        memset(t, 0, sizeof(WTab));
        if (a) {
            HANDLE h = CreateMutexChecked();
            t->m_mutex = h;
            if (!h) {
                delete t;
                return 0;
            }
            h = CreateMutexChecked();
            t->m_mutex2 = h;
            if (!h) {
                if (t->m_mutex != INVALID_HANDLE_VALUE)
                    CloseHandle(t->m_mutex);
                delete t;
                return 0;
            }
        } else {
            t->m_mutex = INVALID_HANDLE_VALUE;
            t->m_mutex2 = INVALID_HANDLE_VALUE;
        }
        t->m_destroy = (void (*)(unsigned long, void *))f;
        t->m_04 = a;
        t->m_closed = 0;
    }
    return (s_WTab *)t;
}

// STUB: LOGS 0x101306e0 original compares with inline asm
int LOG_101306e0(char *a, char *b)
{
    unsigned int la = 0;
    if (a)
        la = strlen(a);
    unsigned int lb = 0;
    if (b)
        lb = strlen(b);
    int res;
    unsigned int n = lb;
    if (n == la && !n) {
        res = 0;
    } else {
        if (n >= la)
            n = la;
        if (!lb) {
            res = 1;
        } else if (!la) {
            res = 2;
        } else {
            unsigned char *p = (unsigned char *)a;
            unsigned char *q = (unsigned char *)b;
            while (--n && *p == *q) {
                p++;
                q++;
            }
            if (*p > *q)
                res = 1;
            else if (*p < *q)
                res = 2;
            else if (la > lb)
                res = 1;
            else if (la == lb)
                res = 0;
            else
                res = 2;
        }
    }
    return res;
}

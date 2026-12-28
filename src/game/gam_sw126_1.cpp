// Swarm 126: GUI locked lists and string helpers.
#include <windows.h>
#include <string.h>
#include "asmmem.h"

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

static __forceinline int ListLock(s_GUI_list *q)
{
    if (q->m_lock != INVALID_HANDLE_VALUE) {
        DWORD r = WaitForSingleObject(q->m_lock, INFINITE);
        if (r) {
            if (r == WAIT_TIMEOUT)
                return 2;
            return 3;
        }
    }
    return 0;
}

static __forceinline void ListUnlock(s_GUI_list *q)
{
    HANDLE h = q->m_lock;
    if (h != INVALID_HANDLE_VALUE)
        ReleaseMutex(h);
}

static __forceinline HANDLE CreateMutexChecked()
{
    HANDLE h = CreateMutexA(0, 0, 0);
    if (h != (HANDLE)0x198 && !h)
        return 0;
    return h;
}

// FUNCTION: GAME 0x100222b0
int GAM_100222b0(int list, int id, int val, int where)
{
    s_GUI_list *q = (s_GUI_list *)list;
    s_GUI_ent *n = (s_GUI_ent *)operator new(sizeof(s_GUI_ent));
    if (n) {
        AsmMemFill(n, 1, sizeof(s_GUI_ent), 0);
        int e = ListLock(q);
        if (e) {
            operator delete(n);
            return e;
        }
        if (q->m_closing) {
            ListUnlock(q);
            operator delete(n);
            return 0xf;
        }
        n->m_ref = 1;
        n->m_id = id;
        n->m_val = val;
        n->m_event = 0;
        if (where != -2) {
            if (where != -1) {
                int r = DL_Insert((s_DL_list *)q, (s_DL_node *)n, -5, where);
                if (r) {
                    ListUnlock(q);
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
        ListUnlock(q);
    }
    return 0;
}

// FUNCTION: GAME 0x10022420
int GAM_10022420(int list, int id, int val, int where, int data)
{
    s_GUI_list *q = (s_GUI_list *)list;
    s_GUI_ent *n = (s_GUI_ent *)operator new(sizeof(s_GUI_ent));
    if (n) {
        AsmMemFill(n, 1, sizeof(s_GUI_ent), 0);
        int e = ListLock(q);
        if (e) {
            operator delete(n);
            return e;
        }
        if (q->m_closing) {
            ListUnlock(q);
            operator delete(n);
            return 0xf;
        }
        n->m_id = id;
        n->m_ref = 1;
        n->m_event = 0;
        n->m_val = val;
        int r = DL_Insert((s_DL_list *)q, (s_DL_node *)n, where, data);
        if (r) {
            ListUnlock(q);
            operator delete(n);
            return r;
        }
        q->m_num++;
        ListUnlock(q);
    }
    return 0;
}

// STUB: GAME 0x100227f0 asm array remove written; registers differ around it
int GUI_ListUnref(s_GUI_list *q, unsigned int id)
{
    unsigned int idx;
    s_GUI_ent *w;
    int e = ListLock(q);
    if (e)
        return e;
    unsigned int n = q->m_num;
    if (!n) {
        ListUnlock(q);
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
            if (w->m_id < id) {
                if (lo == mid)
                    lo = mid + 1;
                else
                    lo = mid;
            } else {
                hi = mid;
            }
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
    ListUnlock(q);
    return 3;
found:
    if (--w->m_ref == 0) {
        s_GUI_ent **s = q->m_sorted;
        if (s) {
            unsigned int cnt = q->m_num;
            if (idx + 1 < cnt) {
                int bytes = (cnt - (idx + 1)) * 4;
                AsmMemCopy(&s[idx], &s[idx + 1], bytes);
            }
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
        ListUnlock(q);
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
    ListUnlock(q);
    return 0;
}

// STUB: GAME 0x10022ba0 inline asm string copy written; one xor is placed 4 lines earlier
int GAM_10022ba0(int list, int id, int str)
{
    s_GUI_list *q = (s_GUI_list *)list;
    if (q->m_lock != INVALID_HANDLE_VALUE) {
        int e = WaitForSingleObject(q->m_lock, INFINITE);
        if (e)
            return e != WAIT_TIMEOUT ? 3 : 2;
    }
    for (s_GUI_ent *w = q->m_head; w; w = w->m_next) {
        if (w->m_id == id) {
            if (w->m_data)
                operator delete(w->m_data);
            if (str) {
                w->m_size = AsmStrLen((char *)str) + 1;
                w->m_data = (char *)operator new(w->m_size);
                AsmStrCopy(w->m_data, (char *)str);
            } else {
                w->m_data = 0;
                w->m_size = 0;
            }
            if (q->m_lock == INVALID_HANDLE_VALUE)
                return 0;
            return ReleaseMutex(q->m_lock) ? 0 : 3;
        }
    }
    if (q->m_lock != INVALID_HANDLE_VALUE)
        ReleaseMutex(q->m_lock);
    return 3;
}

// FUNCTION: GAME 0x10022cb0
int GAM_10022cb0(int fn, int threaded)
{
    s_GUI_list *q = (s_GUI_list *)operator new(sizeof(s_GUI_list));
    void *p = q;
    if (!q)
        return 0;
    unsigned int n = sizeof(s_GUI_list);
    __asm {
        xor eax, eax
        mov edi, p
        or edi, edi
        je cleared
        mov ebx, n
        mov ecx, ebx
        shr ecx, 2
        rep stosd
        and ebx, 3
        je cleared
        mov ecx, ebx
        rep stosb
    cleared:
    }
    if (threaded) {
        q->m_lock = CreateMutexChecked();
        if (!q->m_lock) {
            operator delete(q);
            return 0;
        }
        q->m_event = CreateMutexChecked();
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

// FUNCTION: GAME 0x10023250
int GAM_StrCmpI(const char *a, const char *b)
{
    int r;
    __asm {
        mov edi, a
        xor ebx, ebx
        or edi, edi
        je len2
        mov ecx, -1
        xor eax, eax
        repne scasb
        mov ebx, -2
        sub ebx, ecx
    len2:
        mov edi, b
        xor edx, edx
        or edi, edi
        je compare
        mov ecx, -1
        xor eax, eax
        repne scasb
        mov edx, -2
        sub edx, ecx
    compare:
        mov ecx, edx
        cmp ecx, ebx
        jne differ
        or ecx, ecx
        je equal
    differ:
        jb shorter
        mov ecx, ebx
    shorter:
        or edx, edx
        je greater
        or ebx, ebx
        je less
        mov edi, a
        mov esi, b
        repe cmpsb
        mov al, [edi - 1]
        cmp al, [esi - 1]
        ja greater
        jb less
        cmp ebx, edx
        ja greater
        je equal
    less:
        mov r, 2
        jmp done
    greater:
        mov r, 1
        jmp done
    equal:
        mov r, 0
    done:
    }
    return r;
}

// FUNCTION: GAME 0x10023750
int GAM_RegSetStr(HKEY k, const char *n, const char *s)
{
    char empty = 0;
    if (!n)
        return 5;
    if (!s)
        s = &empty;
    int l;
    __asm {
        xor eax, eax
        mov l, eax
        mov edi, s
        or edi, edi
        je done
        mov ecx, -1
        repne scasb
        mov l, -2
        sub l, ecx
    done:
    }
    return RegSetValueExA(k, n, 0, 1, (const BYTE *)s, l + 1) ? 0xff : 0;
}

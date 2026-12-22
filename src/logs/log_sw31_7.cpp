// Win32 file helpers, string helpers and the reference-counted handle table.

#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned __int64 u64;

// The upper half of a 64-bit position, for the calls that return it by pointer.
#define HIPART(x) ((unsigned long *)&(x) + 1)
#define SETLOW(x, lo) (((x) & 0xffffffff00000000) + (lo))

struct WNode {
    WNode *m_next;       // 0x00
    WNode *m_prev;       // 0x04
    int m_refs;          // 0x08
    HANDLE m_event;      // 0x0c
    unsigned long m_id;  // 0x10
    void *m_14;          // 0x14
    int m_18;            // 0x18
    void *m_obj;         // 0x1c
};

struct WTab {
    unsigned long m_count;                        // 0x00
    int m_04;                                     // 0x04
    HANDLE m_mutex;                               // 0x08
    int m_0c;                                     // 0x0c
    int m_closed;                                 // 0x10
    void (*m_destroy)(unsigned long id, void *o); // 0x14
    WNode *m_head;                                // 0x18
    WNode *m_tail;                                // 0x1c
    WNode **m_sorted;                             // 0x20
};

static inline HANDLE OpenRead(char *name)
{
    HANDLE f = CreateFileA(name, 0x80000000, 3, 0, 3, 0, 0);
    if (f == INVALID_HANDLE_VALUE)
        return 0;
    return f;
}

static inline unsigned long FRead(HANDLE f, void *buf, unsigned long n)
{
    unsigned long got;
    return ReadFile(f, buf, n, &got, 0) ? got : 0;
}

static inline unsigned long FWrite(HANDLE f, void *buf, unsigned long n)
{
    unsigned long got;
    return WriteFile(f, buf, n, &got, 0) ? got : 0;
}

static inline u64 FSize(HANDLE f)
{
    u64 p;
    unsigned long lo = GetFileSize(f, HIPART(p));
    if (lo == 0xffffffff && GetLastError())
        return (u64)-1;
    return SETLOW(p, lo);
}

// FUNCTION: LOGS 0x1012f190
HANDLE FIO_OpenRead(char *name, unsigned long mode)
{
    unsigned long flags = 0;
    mode |= 0x80000000;
    if (mode & 2) {
        mode &= ~2;
        flags = 0x8000000;
    }
    HANDLE f = CreateFileA(name, mode, 3, 0, 3, flags, 0);
    return f != INVALID_HANDLE_VALUE ? f : 0;
}

// FUNCTION: LOGS 0x1012f1d0
HANDLE FIO_OpenReadW(unsigned short *name, unsigned long mode)
{
    unsigned long flags = 0;
    mode |= 0x80000000;
    if (mode & 2) {
        mode &= ~2;
        flags = 0x8000000;
    }
    HANDLE f = CreateFileW(name, mode, 3, 0, 3, flags, 0);
    return f != INVALID_HANDLE_VALUE ? f : 0;
}

// FUNCTION: LOGS 0x1012f210
HANDLE FIO_Create(char *name, int force)
{
    HANDLE f = CreateFileA(name, 0xc0000000, 3, 0, 2, 0, 0);
    if (f == INVALID_HANDLE_VALUE) {
        if (force && GetLastError() == 5) {
            unsigned long a = GetFileAttributesA(name);
            if (a != 0xffffffff && SetFileAttributesA(name, a & ~1)) {
                f = CreateFileA(name, 0xc0000000, 3, 0, 2, 0, 0);
                return f != INVALID_HANDLE_VALUE ? f : 0;
            }
        }
        return 0;
    }
    return f;
}

// FUNCTION: LOGS 0x1012f290
unsigned long FIO_Read(HANDLE f, void *buf, unsigned long n)
{
    return ReadFile(f, buf, n, &n, 0) ? n : 0;
}

// FUNCTION: LOGS 0x1012f2c0
unsigned long FIO_Write(HANDLE f, void *buf, unsigned long n)
{
    return WriteFile(f, buf, n, &n, 0) ? n : 0;
}

static inline u64 FSeek(HANDLE f, u64 pos, unsigned long mode)
{
    unsigned long r = SetFilePointer(f, (unsigned long)pos, (long *)HIPART(pos), mode);
    if (r == 0xffffffff && GetLastError())
        return (u64)-1;
    return SETLOW(pos, r);
}

// STUB: LOGS 0x1012f2f0 register allocation of the returned high half
u64 FIO_SeekSet(HANDLE f, u64 pos)
{
    return FSeek(f, pos, 0);
}

// FUNCTION: LOGS 0x1012f350
u64 FIO_Seek(HANDLE f, u64 pos, unsigned long mode)
{
    unsigned long r = SetFilePointer(f, (unsigned long)pos, (long *)HIPART(pos), mode);
    if (r == 0xffffffff && GetLastError())
        return (u64)-1;
    return SETLOW(pos, r);
}

// FUNCTION: LOGS 0x1012f390
u64 FIO_Size(HANDLE f)
{
    u64 p;
    unsigned long lo = GetFileSize(f, HIPART(p));
    if (lo == 0xffffffff && GetLastError())
        return (u64)-1;
    return SETLOW(p, lo);
}

// FUNCTION: LOGS 0x1012f3d0
u64 FIO_AppendFile(HANDLE out, char *name, char key, char add)
{
    char buf[0x10000];
    HANDLE f = OpenRead(name);
    if (!f)
        return 0;
    u64 size = FSize(f);
    u64 left = size;
    while (left > 0) {
        u64 n = left > sizeof(buf) ? sizeof(buf) : left;
        if (FRead(f, buf, (unsigned long)n) != n) {
            CloseHandle(f);
            return size - left;
        }
        for (unsigned long i = 0; i < n; i++)
            buf[i] = (buf[i] ^ key) + add;
        unsigned long w = FWrite(out, buf, (unsigned long)n);
        if (w < n) {
            CloseHandle(f);
            return size + (w - left);
        }
        left -= n;
    }
    CloseHandle(f);
    return size;
}

// FUNCTION: LOGS 0x1012f5b0
void *MEM_Alloc(int size)
{
    return operator new(size + 16);
}

// FUNCTION: LOGS 0x1012f5d0
void MEM_Free(void *p)
{
    operator delete(p);
}

// FUNCTION: LOGS 0x1012f8a0
int STR_Split(char *dst, char *src, char *seps)
{
    if (!*src) {
        dst[0] = 0;
        dst[1] = 0;
        return 0;
    }
    int in = 0;
    int n = 0;
    do {
        for (char *p = seps; *p; p++) {
            if (*src == *p) {
                if (in) {
                    n++;
                    *dst++ = 0;
                    in = 0;
                }
                goto next;
            }
        }
        in = 1;
        *dst++ = *src;
    next:
        src++;
    } while (*src);
    if (in)
        n++;
    *dst = 0;
    return n;
}

// FUNCTION: LOGS 0x1012f910
int STR_Find(char *s, char *sub)
{
    int i = 0;
    while (*s) {
        char *a = s;
        char *b = sub;
        while (*b == *a && *b) {
            a++;
            b++;
        }
        if (!*b)
            return i;
        s++;
        i++;
    }
    return -1;
}

// FUNCTION: LOGS 0x1012f960
int STR_ToInt(int *out, char *s)
{
    int val = 0;
    int base = 10;
    int sign = 1;
    if (!*s)
        return 12;
    if (*s == '0' && s[1] == 'x') {
        base = 16;
        s += 2;
    } else if (*s == '-') {
        s++;
        sign = -1;
    }
    while (*s) {
        int d;
        if (*s >= '0' && *s <= '9') {
            d = *s - '0';
        } else if (*s >= 'a' && *s <= 'f') {
            if (base != 16)
                return 5;
            d = *s - 'a' + 10;
        } else if (*s >= 'A' && *s <= 'F') {
            if (base != 16)
                return 5;
            d = *s - 'A' + 10;
        } else {
            return 5;
        }
        val = val * base + d;
        s++;
    }
    *out = val * sign;
    return 0;
}

static inline void PushFront(WTab *t, WNode *n)
{
    n->m_next = t->m_head;
    n->m_prev = 0;
    if (t->m_head) {
        t->m_head->m_prev = n;
        t->m_head = n;
    } else {
        t->m_tail = n;
        t->m_head = n;
    }
}

static inline void PushBack(WTab *t, WNode *n)
{
    n->m_next = 0;
    n->m_prev = t->m_tail;
    if (t->m_tail) {
        t->m_tail->m_next = n;
        t->m_tail = n;
    } else {
        t->m_head = n;
        t->m_tail = n;
    }
}

static inline void InsBefore(WTab *t, WNode *n, WNode *at)
{
    n->m_next = at;
    n->m_prev = at->m_prev;
    at->m_prev = n;
    if (n->m_prev)
        n->m_prev->m_next = n;
    else
        t->m_head = n;
}

// FUNCTION: LOGS 0x1012fa10
int HTAB_Insert(WTab *t, WNode *n, int mode, unsigned long id)
{
    int err = 0;
    WNode *p;
    switch (mode) {
    case -1:
        PushFront(t, n);
        break;
    case -2:
        PushBack(t, n);
        break;
    case -4:
        err = 3;
        for (p = t->m_head; p && err;) {
            if (p->m_id == id) {
                InsBefore(t, n, p);
                err = 0;
            } else {
                p = p->m_next;
            }
        }
        break;
    case -3:
        err = 3;
        for (p = t->m_head; p && err;) {
            if (p->m_id == id) {
                n->m_next = p->m_next;
                n->m_prev = p;
                p->m_next = n;
                if (n->m_next)
                    n->m_next->m_prev = n;
                else
                    t->m_tail = n;
                err = 0;
            } else {
                p = p->m_next;
            }
        }
        break;
    case -5:
        if (id > t->m_count)
            return 13;
        p = t->m_head;
        while (id > 0) {
            p = p->m_next;
            id--;
        }
        if (!p) {
            PushBack(t, n);
        } else {
            n->m_next = p;
            n->m_prev = p->m_prev;
            if (p->m_prev)
                p->m_prev->m_next = n, p->m_prev = n;
            else
                t->m_head = n, p->m_prev = n;
        }
        break;
    default:
        err = 7;
    }
    return err;
}

#define LOCK(t)                                                        \
    if ((t)->m_mutex != INVALID_HANDLE_VALUE) {                        \
        unsigned long r = WaitForSingleObject((t)->m_mutex, INFINITE); \
        if (r)                                                         \
            return r == WAIT_TIMEOUT ? 2 : 3;                          \
    }

static inline int Unlock(WTab *t)
{
    if (t->m_mutex == INVALID_HANDLE_VALUE)
        return 0;
    return ReleaseMutex(t->m_mutex) ? 0 : 3;
}

// FUNCTION: LOGS 0x1012fd20
int HTAB_Get(WTab *t, unsigned long id, void **obj)
{
    WNode *n;
    LOCK(t);
    if (!t->m_count) {
        Unlock(t);
        return 12;
    }
    if (t->m_sorted) {
        unsigned long lo = 0;
        unsigned long hi = t->m_count - 1;
        while (lo != hi) {
            unsigned long mid = (lo + hi) >> 1;
            n = t->m_sorted[mid];
            if (n->m_id == id)
                goto found;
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
        if (n->m_id == id)
            goto found;
    } else {
        for (n = t->m_head; n; n = n->m_next) {
            if (n->m_id == id)
                goto found;
        }
    }
    Unlock(t);
    return 3;
found:
    if (obj) {
        n->m_refs++;
        *obj = n->m_obj;
    }
    return Unlock(t);
}

// FUNCTION: LOGS 0x1012fe20
int HTAB_GetLowest(WTab *t, unsigned long *id, void **obj)
{
    LOCK(t);
    WNode *n = t->m_head;
    if (n) {
        for (WNode *p = n->m_next; p; p = p->m_next) {
            if (p->m_id < n->m_id)
                n = p;
        }
        if (id)
            *id = n->m_id;
        if (obj) {
            n->m_refs++;
            *obj = n->m_obj;
        }
        return Unlock(t);
    }
    Unlock(t);
    return 3;
}

// FUNCTION: LOGS 0x1012fec0
int HTAB_GetAt(WTab *t, unsigned long idx, unsigned long *id, void **obj)
{
    WNode *n;
    LOCK(t);
    switch (idx) {
    default:
        if (idx + 1 > t->m_count) {
            int err = t->m_count ? 13 : 12;
            Unlock(t);
            return err;
        }
        n = t->m_head;
        while (idx > 0) {
            n = n->m_next;
            idx--;
        }
        goto found;
    case -1:
        n = t->m_head;
        if (n)
            goto found;
        Unlock(t);
        return 12;
    case -2:
        n = t->m_tail;
        if (n) {
        found:
    if (obj) {
        n->m_refs++;
        *obj = n->m_obj;
    }
    if (id)
        *id = n->m_id;
    return Unlock(t);
        }
    }
    Unlock(t);
    return 12;
}

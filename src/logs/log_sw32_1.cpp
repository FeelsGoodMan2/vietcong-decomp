// logs.dll: W_* operating system wrappers (files, registry, mutexes, wide strings, waitable id table).
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

struct s_W_Init {
    int m_0;
    char *m_4;                  // +0x04
    int m_8;
};

struct s_WTabNode {
    s_WTabNode *m_next;         // +0x00
    int _04[2];
    HANDLE m_event;             // +0x0c
    unsigned long m_id;         // +0x10
};

struct s_WTab {
    unsigned long m_count;      // +0x00
    int m_locked;               // +0x04
    HANDLE m_mutex;             // +0x08
    HANDLE m_mutex2;            // +0x0c
    int m_closing;              // +0x10
    void *m_14;                 // +0x14
    s_WTabNode *m_first;        // +0x18
    int _1c;
    void *m_20;                 // +0x20
};

extern s_W_Init g_110a15e0;
extern int g_110a15ec;

int LOG_1012f8a0(int a, int b, int c); // 0x1012f8a0
int LOG_1012f960(int a, int b); // 0x1012f960
int LOG_1012fbb0(s_WTab *t, unsigned long id, void *obj, unsigned long timeout); // 0x1012fbb0
int LOG_1012fd20(s_WTab *t, int b, int c); // 0x1012fd20
int LOG_1012fe20(s_WTab *t, int b, int c); // 0x1012fe20
int LOG_1012fec0(s_WTab *t, int b, int c, int d); // 0x1012fec0
unsigned long LOG_1012ffb0(s_WTab *t, unsigned long id); // 0x1012ffb0
s_WTab *LOG_10130360(void *f, int a); // 0x10130360

static inline unsigned long W_Lock(HANDLE h, DWORD t)
{
    if (h != (HANDLE)-1) {
        DWORD r = WaitForSingleObject(h, t);
        if (r)
            return r == WAIT_TIMEOUT ? 2 : 3;
    }
    return 0;
}

#define W_LOCK_RET(h) \
    if (h != (HANDLE)-1) { \
        DWORD r = WaitForSingleObject(h, INFINITE); \
        if (r) \
            return r == WAIT_TIMEOUT ? 2 : 3; \
    }

static inline unsigned long W_Unlock(HANDLE h)
{
    if (h == (HANDLE)-1)
        return 0;
    return ReleaseMutex(h) ? 0 : 3;
}

static inline unsigned long W_CloseMutex(HANDLE h)
{
    if (h == (HANDLE)-1)
        return 0;
    return CloseHandle(h) ? 0 : 3;
}

static inline unsigned long W_WaitEvent(HANDLE h, DWORD t)
{
    if (h == (HANDLE)-1)
        return 0;
    if (t == 0xffffffff)
        t = INFINITE;
    DWORD r = WaitForSingleObject(h, t);
    if (r)
        return r == WAIT_TIMEOUT ? 2 : 3;
    return 0;
}

static inline HANDLE W_CreateEvent()
{
    return CreateEventA(0, 1, 0, 0);
}

static inline unsigned long W_CloseEvent(HANDLE h)
{
    if (h == (HANDLE)-1)
        return 0;
    if (!h)
        return 3;
    return CloseHandle(h) ? 0 : 3;
}

static __forceinline unsigned long W_NewEvent(HANDLE *out)
{
    HANDLE h = CreateEventA(0, 1, 0, 0);
    if (!h)
        return 8;
    *out = h;
    return 0;
}

// FUNCTION: LOGS 0x101301a0
unsigned long LOG_101301a0(s_WTab *t, unsigned long id, int wait)
{
    HANDLE ev;
    unsigned long r;
    W_LOCK_RET(t->m_mutex)
    s_WTabNode *n;
    for (n = t->m_first; n; n = n->m_next) {
        if (n->m_id == id)
            goto found;
    }
    W_Unlock(t->m_mutex);
    return 3;
found:
    if (wait) {
        r = W_NewEvent(&ev);
        if (r) {
            W_Unlock(t->m_mutex);
            return r;
        }
        n->m_event = ev;
    }
    W_Unlock(t->m_mutex);
    r = LOG_1012ffb0(t, id);
    if (r) {
        if (wait)
            W_CloseEvent(ev);
        return r;
    }
    if (wait) {
        r = W_WaitEvent(ev, 0xffffffff);
        W_CloseEvent(ev);
    }
    return r;
}

// FUNCTION: LOGS 0x101302b0
unsigned long LOG_101302b0(s_WTab *t, unsigned long **ids, unsigned long *n)
{
    W_LOCK_RET(t->m_mutex)
    if (!t->m_count) {
        *n = 0;
        W_Unlock(t->m_mutex);
        return 0;
    }
    unsigned long *p = new unsigned long[t->m_count];
    if (!p) {
        W_Unlock(t->m_mutex);
        return 6;
    }
    unsigned long i = 0;
    for (s_WTabNode *c = t->m_first; c; c = c->m_next)
        p[i++] = c->m_id;
    *n = t->m_count;
    *ids = p;
    W_Unlock(t->m_mutex);
    return 0;
}

// FUNCTION: LOGS 0x10130440
unsigned long LOG_10130440(s_WTab *t, int all, int wait)
{
    unsigned long *ids;
    unsigned long n;
    W_LOCK_RET(t->m_mutex)
    t->m_closing = 1;
    W_Unlock(t->m_mutex);
    if (all && !LOG_101302b0(t, &ids, &n) && n) {
        for (unsigned long i = 0; i < n; i++)
            LOG_101301a0(t, ids[i], wait);
        delete ids;
    }
    W_Lock(t->m_mutex, INFINITE);
    W_CloseMutex(t->m_mutex);
    W_Lock(t->m_mutex2, INFINITE);
    W_CloseMutex(t->m_mutex2);
    if (t->m_20)
        delete t->m_20;
    delete t;
    return 0;
}

// FUNCTION: LOGS 0x10130540
HANDLE LOG_10130540(char *name)
{
    HANDLE h = CreateFileA(name, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, 0, 0);
    return h != INVALID_HANDLE_VALUE ? h : 0;
}

// FUNCTION: LOGS 0x10130570
int LOG_10130570(HANDLE f)
{
    return CloseHandle(f);
}

// FUNCTION: LOGS 0x10130580
unsigned long LOG_10130580(char *name)
{
    if (!DeleteFileA(name)) {
        switch (GetLastError()) {
        case 2:
            return 0xe;
        case 5:
            return 0xff;
        default:
            return 0xff;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x101305b0
unsigned long LOG_101305b0(HANDLE f, void *buf, DWORD len)
{
    DWORD done;
    if (WriteFile(f, buf, len, &done, 0) && done == len)
        return 0;
    GetLastError();
    return 3;
}

// FUNCTION: LOGS 0x101305f0
unsigned long LOG_101305f0(HANDLE f, long pos)
{
    return SetFilePointer(f, pos, 0, FILE_BEGIN) == 0xffffffff ? 3 : 0;
}

// FUNCTION: LOGS 0x10130620
void *LOG_10130620(unsigned int size)
{
    return operator new(size);
}

// FUNCTION: LOGS 0x10130630
void LOG_10130630(void *p)
{
    if (p)
        delete p;
}

// FUNCTION: LOGS 0x10130770
int LOG_10130770(unsigned short *a, unsigned short *b)
{
    int i = 0;
    while (a[i] == b[i] && a[i] && b[i])
        i++;
    if (a[i] == b[i] && !b[i])
        return 0;
    return b[i] < a[i] ? 1 : 2;
}

// FUNCTION: LOGS 0x101307d0
int LOG_101307d0(char *d, char *fmt, ...)
{
    va_list v;
    va_start(v, fmt);
    return vsprintf(d, fmt, v);
}

// FUNCTION: LOGS 0x101307f0
void LOG_101307f0(char *d, char *fmt, va_list v)
{
    vsprintf(d, fmt, v);
}

// FUNCTION: LOGS 0x10130810
int LOG_10130810(int a, int b)
{
    return LOG_1012f960(a, b);
}

// FUNCTION: LOGS 0x10130900
int LOG_10130900(int a, int b, int c)
{
    return LOG_1012f8a0(a, b, c);
}

static inline unsigned short W_Upper(unsigned short c)
{
    if (c >= 'a' && c <= 'z')
        c -= 0x20;
    return c;
}

// STUB: LOGS 0x10130920 wide upper-case copy: both arguments are loaded before the loop
int LOG_10130920(unsigned short *d, unsigned short *s)
{
    int i = 0;
    if (!s) {
        *d = 0;
        return i;
    }
    for (; *s; s++, d++, i++)
        *d = W_Upper(*s);
    *d = 0;
    return i;
}

// FUNCTION: LOGS 0x10130970
unsigned long LOG_10130970(HANDLE h, DWORD t)
{
    return W_Lock(h, t);
}

// FUNCTION: LOGS 0x101309a0
unsigned long LOG_101309a0(HANDLE h)
{
    return W_Unlock(h);
}

// FUNCTION: LOGS 0x101309c0
HANDLE LOG_101309c0(int owner)
{
    HANDLE h = CreateMutexA(0, owner, 0);
    if (h == (HANDLE)0x198 || h)
        return h;
    return 0;
}

// FUNCTION: LOGS 0x101309e0
unsigned long LOG_101309e0(HANDLE h)
{
    return W_CloseMutex(h);
}

// FUNCTION: LOGS 0x10130a00
unsigned long LOG_10130a00(HANDLE h, DWORD t)
{
    if (h == (HANDLE)-1)
        return 0;
    if (t == 0xffffffff)
        t = INFINITE;
    DWORD r = WaitForSingleObject(h, t);
    if (r)
        return r == WAIT_TIMEOUT ? 2 : 3;
    return 0;
}

// FUNCTION: LOGS 0x10130a40
unsigned long LOG_10130a40(HANDLE h, int set)
{
    if (h == (HANDLE)-1)
        return 0;
    if (set)
        return SetEvent(h) ? 0 : 3;
    return ResetEvent(h) ? 0 : 3;
}

// FUNCTION: LOGS 0x10130a80
HANDLE LOG_10130a80(int a)
{
    return W_CreateEvent();
}

// FUNCTION: LOGS 0x10130a90
unsigned long LOG_10130a90(HANDLE h)
{
    return W_CloseEvent(h);
}

// FUNCTION: LOGS 0x10130ac0
unsigned long LOG_10130ac0(HKEY k, char *name, DWORD *out)
{
    DWORD type;
    DWORD size = 0;
    if (RegQueryValueExA(k, name, 0, &type, 0, &size))
        return 0xff;
    *out = size;
    return 0;
}

// FUNCTION: LOGS 0x10130b70
unsigned long LOG_10130b70(HKEY k, char *name, DWORD val)
{
    if (!name)
        return 5;
    DWORD v = val;
    return RegSetValueExA(k, name, 0, REG_DWORD, (BYTE *)&v, 4) ? 0xff : 0;
}

// FUNCTION: LOGS 0x10130bb0
unsigned long LOG_10130bb0(HKEY k, char *name, void *buf, DWORD len)
{
    DWORD type;
    DWORD size = len;
    return RegQueryValueExA(k, name, 0, &type, (BYTE *)buf, &size) ? 0xff : 0;
}

// FUNCTION: LOGS 0x10130bf0
HKEY LOG_10130bf0(char *name)
{
    HKEY k;
    if (!name)
        return 0;
    return RegCreateKeyA(HKEY_LOCAL_MACHINE, name, &k) ? 0 : k;
}

// FUNCTION: LOGS 0x10130c20
HKEY LOG_10130c20(char *name)
{
    HKEY k;
    return RegOpenKeyA(HKEY_LOCAL_MACHINE, name, &k) ? 0 : k;
}

// FUNCTION: LOGS 0x10130c50
long LOG_10130c50(HKEY k)
{
    return RegCloseKey(k);
}

// FUNCTION: LOGS 0x10130c60
int LOG_10130c60(unsigned short *d, unsigned short *s)
{
    int n = -1;
    if (!d)
        return 0;
    if (!s) {
        *d = 0;
        return 0;
    }
    unsigned short c;
    do {
        c = s[++n];
        d[n] = c;
    } while (c);
    return n;
}

// FUNCTION: LOGS 0x10130ca0
int LOG_10130ca0(unsigned short *s)
{
    int n = 0;
    if (!s)
        return 0;
    while (s[n])
        n++;
    return n;
}

// FUNCTION: LOGS 0x10130cc0
int LOG_10130cc0(unsigned short *d, unsigned char *s)
{
    int n = -1;
    if (!d)
        return 0;
    if (!s) {
        *d = 0;
        return 0;
    }
    unsigned char c;
    do {
        c = s[++n];
        d[n] = c;
    } while (c);
    return n;
}

// FUNCTION: LOGS 0x10130d00
int LOG_10130d00(char *d, unsigned short *s)
{
    int n = -1;
    if (!d)
        return 0;
    if (!s) {
        *d = 0;
        return 0;
    }
    unsigned short c;
    do {
        c = s[++n];
        if (c & 0xff00)
            d[n] = '?';
        else
            d[n] = (char)c;
    } while (c);
    return n;
}

// FUNCTION: LOGS 0x10130d50
int LOG_10130d50(s_WTab *t, unsigned long id, void *obj, unsigned long timeout)
{
    return LOG_1012fbb0(t, id, obj, timeout);
}

// FUNCTION: LOGS 0x10130d70
unsigned long LOG_10130d70(s_WTab *t)
{
    return W_Lock(t->m_mutex2, INFINITE);
}

// FUNCTION: LOGS 0x10130da0
unsigned long LOG_10130da0(s_WTab *t)
{
    return W_Unlock(t->m_mutex2);
}

// FUNCTION: LOGS 0x10130dd0
int LOG_10130dd0(s_WTab *t, int b, int c)
{
    return LOG_1012fd20(t, b, c);
}

// FUNCTION: LOGS 0x10130df0
int LOG_10130df0(s_WTab *t, int b, int c)
{
    return LOG_1012fe20(t, b, c);
}

// FUNCTION: LOGS 0x10130e10
int LOG_10130e10(s_WTab *t, int b, int c, int d)
{
    return LOG_1012fec0(t, b, c, d);
}

// FUNCTION: LOGS 0x10130e30
unsigned long LOG_10130e30(s_WTab *t, unsigned long id)
{
    return LOG_1012ffb0(t, id);
}

// FUNCTION: LOGS 0x10130e50
unsigned long LOG_10130e50(s_WTab *t, unsigned long id, int wait)
{
    return LOG_101301a0(t, id, wait);
}

// FUNCTION: LOGS 0x10130e70
unsigned long LOG_10130e70(s_WTab *t, unsigned long *n)
{
    W_LOCK_RET(t->m_mutex)
    *n = t->m_count;
    return W_Unlock(t->m_mutex);
}

// FUNCTION: LOGS 0x10130ed0
unsigned long LOG_10130ed0(s_WTab *t, unsigned long **ids, unsigned long *n)
{
    return LOG_101302b0(t, ids, n);
}

// FUNCTION: LOGS 0x10130ef0
unsigned long LOG_10130ef0(unsigned long *ids)
{
    delete ids;
    return 0;
}

// FUNCTION: LOGS 0x10130f00
s_WTab *LOG_10130f00(void *f, int a)
{
    return LOG_10130360(f, a);
}

// FUNCTION: LOGS 0x10130f20
unsigned long LOG_10130f20(s_WTab *t, int all, int wait)
{
    return LOG_10130440(t, all, wait);
}

// FUNCTION: LOGS 0x10130f50
unsigned long LOG_10130f50(unsigned long n)
{
    return rand() * n >> 15;
}

static inline unsigned long W_InitBody(s_W_Init *p)
{
    if (g_110a15ec) {
        g_110a15ec++;
        return 0;
    }
    g_110a15e0 = *p;
    g_110a15ec = 1;
    srand(GetTickCount());
    return 0;
}

// FUNCTION: LOGS 0x10131070
unsigned long W_Init(s_W_Init *p, char *name)
{
    s_W_Init s = *p;
    s.m_4 = name;
    return W_InitBody(&s);
}

// FUNCTION: LOGS 0x101310d0
unsigned long W_Init(s_W_Init *p)
{
    return W_InitBody(p);
}

// FUNCTION: LOGS 0x10131120
void W_Exit()
{
    if (g_110a15ec)
        g_110a15ec--;
}

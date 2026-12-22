// logs.dll: HTTP downloads (DWNLD_*).
#include <windows.h>

struct s_NetEvent;
struct s_NetHash;

struct DWNLD_dummy;

struct s_DWNLD_FileStatus {
    int m_state;                // +0x00
    int m_error;                // +0x04
    int m_done;                 // +0x08
    int m_total;                // +0x0c
    int m_time;                 // +0x10
};

struct s_DWNLD_FileParams {
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    void (*m_proc)(int id, s_DWNLD_FileStatus *st, void *user); // +0x0c
    void *m_user;               // +0x10
};

class c_LogHttpConn {
public:
    virtual void v00(); virtual void v04(); virtual void v08();
    virtual void Cancel();      // +0x0c
};

struct s_LogDwnFile {
    char *m_host;               // +0x00
    char *m_path;               // +0x04
    char *m_local;              // +0x08
    int m_c;                    // +0x0c
    s_NetEvent *m_event;        // +0x10
    c_LogHttpConn *m_conn;      // +0x14
    int m_18;                   // +0x18
    s_DWNLD_FileStatus m_status; // +0x1c
    int m_30;                   // +0x30
    int m_34;                   // +0x34
    void *m_38;                 // +0x38
    int m_3c;                   // +0x3c
    s_DWNLD_FileParams m_params; // +0x40
    int m_id;                   // +0x54
};

struct s_LogDwnThread {
    HANDLE m_thread;            // +0x00
    int m_refs;                 // +0x04
    int m_id;                   // +0x08
};

struct s_LogDwnProgress {
    int _00[129];
    int m_done;                 // +0x204
    int m_total;                // +0x208
    int m_start;                // +0x20c
};

extern s_NetHash *g_1036d884;
extern int g_1036d888;
extern s_NetHash *g_1036d88c;
extern int g_1036d890;

int LOG_1012efe0(char *s); // 0x1012efe0
int LOG_1012f910(char *s, char *what); // 0x1012f910
void *LOG_10130620(int n); // 0x10130620
void LOG_10130630(void *p); // 0x10130630
void LOG_10130670(void *p, unsigned long n); // 0x10130670
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
void LOG_10130a00(s_NetEvent *e, int t); // 0x10130a00
s_NetEvent *LOG_10130a80(int a); // 0x10130a80
void LOG_10130a90(s_NetEvent *e); // 0x10130a90
unsigned long LOG_10130d40(); // 0x10130d40
int LOG_10130d50(s_NetHash *tab, int id, void *obj, int timeout); // 0x10130d50
int LOG_10130d70(s_NetHash *tab); // 0x10130d70
void LOG_10130da0(s_NetHash *tab); // 0x10130da0
int LOG_10130dd0(s_NetHash *tab, int id, void *out); // 0x10130dd0
void LOG_10130e30(s_NetHash *tab, int id); // 0x10130e30
int LOG_10130ed0(s_NetHash *tab, int **ids, unsigned int *n); // 0x10130ed0
void LOG_10130ef0(int *ids); // 0x10130ef0
s_NetHash *LOG_10130f00(void *f, int a); // 0x10130f00
void LOG_10130f20(s_NetHash *tab, int a, int b); // 0x10130f20
int LOG_100466f0(int, HANDLE *h); // 0x100466f0
int LOG_10046710(int, void *p); // 0x10046710
unsigned long __stdcall LOG_10046860(void *id); // 0x10046860

static inline void SetStatus(s_NetHash *tab, s_LogDwnFile *d, s_DWNLD_FileStatus *st)
{
    if (!LOG_10130d70(tab)) {
        d->m_status.m_state = st->m_state;
        switch (st->m_state) {
        case 2:
            d->m_status = *st;
            break;
        case 1:
            d->m_status.m_error = st->m_error;
            break;
        }
        LOG_10130da0(tab);
        if (d->m_params.m_proc) {
            s_DWNLD_FileStatus copy = *st;
            d->m_params.m_proc(d->m_id, &copy, d->m_params.m_user);
        }
    }
}

// progress callback of the HTTP connection
// FUNCTION: LOGS 0x10046760
int LOG_10046760(s_LogDwnProgress *p, int id)
{
    s_LogDwnFile *d;
    s_DWNLD_FileStatus st;
    if (!LOG_10130dd0(g_1036d88c, id, &d)) {
        LOG_10130670(&st, sizeof(st));
        st.m_state = 2;
        st.m_done = p->m_done;
        st.m_total = p->m_total;
        st.m_time = LOG_10130d40() - p->m_start;
        SetStatus(g_1036d88c, d, &st);
        LOG_10130e30(g_1036d88c, id);
    }
    return 1;
}

// FUNCTION: LOGS 0x10046cd0
int DWNLD_Init()
{
    if (g_1036d890++ == 0) {
        g_1036d88c = LOG_10130f00(LOG_10046710, 1);
        g_1036d884 = LOG_10130f00(LOG_100466f0, 1);
        g_1036d888 = 1;
    }
    return 1;
}

// FUNCTION: LOGS 0x10046d20
void DWNLD_Exit()
{
    int *ids;
    unsigned int n;
    s_LogDwnFile *d;
    s_LogDwnThread *t;
    if (!g_1036d890)
        return;
    if (--g_1036d890)
        return;
    if (!LOG_10130ed0(g_1036d88c, &ids, &n) && n) {
        for (unsigned int i = 0; i < n; i++) {
            if (!LOG_10130dd0(g_1036d88c, ids[i], &d)) {
                if (!LOG_10130d70(g_1036d88c)) {
                    if (d->m_conn)
                        d->m_conn->Cancel();
                    LOG_10130da0(g_1036d88c);
                }
                LOG_10130e30(g_1036d88c, ids[i]);
            }
        }
        LOG_10130ef0(ids);
    }
    if (!LOG_10130ed0(g_1036d884, &ids, &n) && n) {
        for (unsigned int j = 0; j < n; j++) {
            if (!LOG_10130dd0(g_1036d884, ids[j], &t)) {
                WaitForSingleObject(t->m_thread, INFINITE);
                LOG_10130e30(g_1036d884, ids[j]);
            }
        }
        LOG_10130ef0(ids);
    }
    LOG_10130f20(g_1036d88c, 1, 0);
    LOG_10130f20(g_1036d884, 1, 0);
}

static inline char *DupStr(char *s)
{
    char *d = (char *)LOG_10130620(LOG_1012efe0(s) + 1);
    LOG_101306a0(d, s);
    return d;
}

// FUNCTION: LOGS 0x10046ea0
void *DWNLD_GetHttpFile(char *local, char *url, s_DWNLD_FileParams *params)
{
    char buf[512];
    int i, id;
    s_LogDwnFile *d;
    s_NetEvent *event;
    HANDLE thread;
    unsigned long tid;
    if (!g_1036d890)
        return 0;
    LOG_101306a0(buf, url);
    i = LOG_1012f910(buf, "/");
    if (i == -1)
        return 0;
    d = (s_LogDwnFile *)LOG_10130620(sizeof(s_LogDwnFile));
    LOG_10130670(d, sizeof(s_LogDwnFile));
    d->m_path = (char *)LOG_10130620(LOG_1012efe0(buf + i) + 1);
    LOG_101306a0(d->m_path, buf + i);
    buf[i] = 0;
    d->m_host = (char *)LOG_10130620(LOG_1012efe0(buf) + 1);
    LOG_101306a0(d->m_host, buf);
    d->m_local = (char *)LOG_10130620(LOG_1012efe0(local) + 1);
    LOG_101306a0(d->m_local, local);
    thread = 0;
    event = LOG_10130a80(0);
    d->m_event = event;
    if (event) {
        id = g_1036d888++;
        d->m_id = id;
        d->m_params = *params;
        d->m_30 = 0x10;
        d->m_3c = id;
        d->m_38 = LOG_10046760;
        d->m_34 = params->m_4;
        tid = LOG_10130d50(g_1036d88c, id, d, -1);
        if (!tid) {
            thread = CreateThread(0, 0, LOG_10046860, (void *)id, 0, &tid);
            if (!thread)
                LOG_10130e30(g_1036d88c, id);
        }
    }
    if (!thread) {
        if (d->m_host)
            LOG_10130630(d->m_host);
        if (d->m_path)
            LOG_10130630(d->m_path);
        if (d->m_local)
            LOG_10130630(d->m_local);
        if (event)
            LOG_10130a90(event);
        return 0;
    }
    s_LogDwnThread *t = (s_LogDwnThread *)LOG_10130620(sizeof(s_LogDwnThread));
    LOG_10130670(t, sizeof(s_LogDwnThread));
    t->m_id = id;
    t->m_thread = thread;
    t->m_refs = 1;
    LOG_10130d50(g_1036d884, id, t, -1);
    LOG_10130a00(event, -1);
    LOG_10130a90(event);
    LOG_10130e30(g_1036d88c, id);
    return (void *)id;
}

// FUNCTION: LOGS 0x100470b0
void DWNLD_CloseFile(void *f)
{
    s_LogDwnThread *t;
    s_LogDwnFile *d;
    int id = (int)f;
    if (!g_1036d890)
        return;
    if (LOG_10130dd0(g_1036d884, id, &t))
        return;
    switch (t->m_refs) {
    case 1:
        if (!LOG_10130dd0(g_1036d88c, id, &d)) {
            if (!LOG_10130d70(g_1036d88c)) {
                if (d->m_conn)
                    d->m_conn->Cancel();
                LOG_10130da0(g_1036d88c);
                WaitForSingleObject(t->m_thread, INFINITE);
            }
            LOG_10130e30(g_1036d88c, id);
            LOG_10130e30(g_1036d88c, id);
        }
    }
    LOG_10130e30(g_1036d884, id);
    LOG_10130e30(g_1036d884, id);
}

// FUNCTION: LOGS 0x10047180
int DWNLD_GetFileStatus(void *f, s_DWNLD_FileStatus *st)
{
    s_LogDwnFile *d;
    int id = (int)f;
    if (!g_1036d890)
        return 0;
    if (LOG_10130dd0(g_1036d88c, id, &d))
        return 0;
    if (LOG_10130d70(g_1036d88c)) {
        LOG_10130e30(g_1036d88c, id);
        return 0;
    }
    *st = d->m_status;
    LOG_10130da0(g_1036d88c);
    LOG_10130e30(g_1036d88c, id);
    return 1;
}

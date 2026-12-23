// logs.dll: downloading a file over http with a speed limit.
#include <windows.h>

struct s_HttpItem {
    char *m_name;               // +0x00
    char *m_val;                // +0x04
};

struct s_HttpAnswer {
    int m_code;                 // +0x00
    char *m_text;               // +0x04
    unsigned int m_n;           // +0x08
    s_HttpItem *m_items;        // +0x0c
};

int LOG_10056320(char *buf, int len, s_HttpAnswer *a, int *used); // 0x10056320
void LOG_1012ef80(void *d, void *s, unsigned long n); // 0x1012ef80
int LOG_1012efe0(char *s); // 0x1012efe0
int LOG_1012f910(char *s, char *what); // 0x1012f910
HANDLE LOG_10130540(char *name); // 0x10130540
int LOG_10130570(HANDLE f); // 0x10130570
int LOG_101305b0(HANDLE f, void *buf, DWORD len); // 0x101305b0
int LOG_101305f0(HANDLE f, long pos); // 0x101305f0
void *LOG_10130620(unsigned int size, char *name, unsigned int tag); // 0x10130620
void LOG_10130630(void *p); // 0x10130630
void LOG_10130670(void *p, unsigned long n); // 0x10130670
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
void LOG_101307d0(char *d, char *fmt, ...); // 0x101307d0
int LOG_10130810(int *v, char *s); // 0x10130810
unsigned long LOG_10130a40(HANDLE h, int set); // 0x10130a40
unsigned long LOG_10130d40(); // 0x10130d40

// one tcp connection
class c_NetConn {
public:
    virtual void __stdcall AddRef();
    virtual void __stdcall Release();
    virtual void __stdcall V8();
    virtual void Close();       // +0x0c
    virtual int Send(void *buf, int len, int c, int d); // +0x10
    virtual int GetEvent(int *pak, int *type, int *len, char **data); // +0x14
    virtual void Free(int pak, int used); // +0x18
    virtual void GetHost(char *buf, int *size, int *port); // +0x1c
    virtual HANDLE GetHandle(); // +0x20
};

// the file being written; the callback gets a pointer to it
struct s_DlFile {
    HANDLE m_file;              // +0x00
    char m_name[512];           // +0x04
    unsigned int m_size;        // +0x204
    unsigned int m_pos;         // +0x208
    unsigned long m_start;      // +0x20c
    unsigned int m_rate;        // +0x210  bytes per second
};

typedef int (*t_DlCallback)(s_DlFile *f, void *user);

struct s_DlOptions {
    unsigned int m_size;        // +0x00  size of the structure
    unsigned int m_rate;        // +0x04
    t_DlCallback m_cb;          // +0x08
    void *m_user;               // +0x0c
};

class c_LogDownload {
public:
    virtual void V0();
    c_NetConn *m_conn;          // +0x04
    s_DlFile m_f;               // +0x08
    int m_refs;                 // +0x21c
    HANDLE m_event;             // +0x220

    int Request(unsigned int kind, s_HttpItem *h, unsigned int n, t_DlCallback cb, void *user); // 0x100564b0
    int Get(char *name, char *file, s_DlOptions *opt); // 0x100568f0
};

// kind: 0x1001 GET, 0x1002 GET of a part, 0x1003 HEAD
// STUB: LOGS 0x100564b0 target of one jump: the first if (r) goto end
int c_LogDownload::Request(unsigned int kind, s_HttpItem *h, unsigned int n, t_DlCallback cb, void *user)
{
    int pak = 0;
    int more = 1;
    int header = 1;
    unsigned int done = 0;
    int used;
    unsigned int total;
    int len, type;
    char *data;
    s_HttpAnswer a;
    HANDLE ev[4];
    unsigned int i;
    DWORD w;
    int r;
    ev[0] = m_conn->GetHandle();
    ev[1] = m_event;
    char *tmp = (char *)LOG_10130620(0x1000, "HTTP_iProcessFile tmp", 0x77889900);
    switch (kind) {
    case 0x1001:
    case 0x1002:
        LOG_101307d0(tmp, "GET %s HTTP/1.0\r\n", m_f.m_name);
        break;
    case 0x1003:
        LOG_101307d0(tmp, "HEAD %s HTTP/1.0\r\n", m_f.m_name);
        break;
    default:
        LOG_10130630(tmp);
        return 0xfe;
    }
    char *p = tmp + LOG_1012efe0(tmp);
    for (i = 0; i < n; i++) {
        LOG_101307d0(p, "%s %s\r\n", h[i].m_name, h[i].m_val);
        p += LOG_1012efe0(p);
    }
    LOG_101307d0(p, "\r\n");
    r = m_conn->Send(tmp, LOG_1012efe0(tmp), 0, 0);
    if (r)
        goto end;
    do {
        w = WaitForMultipleObjects(2, ev, FALSE, 4000);
        if (w == WAIT_TIMEOUT) {
            r = 5;
        } else if (w == 1) {
            r = 0xfd;
        } else {
            LOG_10130a40(m_conn->GetHandle(), 0);
            if (more) {
            while (1) {
                r = m_conn->GetEvent(&pak, &type, &len, &data);
                if (r)
                    break;
                used = 0;
                switch (type) {
                case 1:
                    used = len;
                    if (header) {
                        r = LOG_10056320(data, len, &a, &used);
                        if (r)
                            goto end;
                        if (!a.m_n) {
                            if (a.m_items)
                                LOG_10130630(a.m_items);
                            r = 6;
                            goto end;
                        }
                        if (a.m_code != 200 && a.m_code != 206) {
                            switch (a.m_code) {
                            case 400:
                                r = 6;
                                break;
                            case 404:
                                r = 7;
                                break;
                            default:
                                r = 8;
                                break;
                            }
                            if (a.m_items)
                                LOG_10130630(a.m_items);
                            goto end;
                        }
                        total = 0;
                        for (i = 0; i < a.m_n; i++) {
                            if (LOG_1012f910(a.m_items[i].m_name, "Content-Length") != -1) {
                                r = LOG_10130810((int *)&total, a.m_items[i].m_val);
                                if (r) {
                                    if (a.m_items)
                                        LOG_10130630(a.m_items);
                                    r = 6;
                                    goto end;
                                }
                                break;
                            }
                        }
                        if (a.m_items)
                            LOG_10130630(a.m_items);
                        if (!total) {
                            r = a.m_code == 404 ? 7 : 6;
                            goto end;
                        }
                        header = 0;
                        switch (kind) {
                        case 0x1001:
                            m_f.m_size = total;
                            break;
                        case 0x1003:
                            m_f.m_size = total;
                            more = 0;
                            break;
                        }
                    } else {
                        if (kind <= 0x1002) {
                            if (LOG_101305f0(m_f.m_file, m_f.m_pos)) {
                                r = 0x10;
                                goto end;
                            }
                            r = LOG_101305b0(m_f.m_file, data, used);
                            if (r) {
                                r = 0x10;
                                goto end;
                            }
                            done += used;
                            m_f.m_pos += used;
                            if (cb && !cb(&m_f, user)) {
                                r = 0xfd;
                                m_conn->Close();
                                goto end;
                            }
                        }
                        if (done >= total) {
                            more = 0;
                            r = 0;
                        }
                    }
                    break;
                case 2:
                    r = 9;
                    goto end;
                case 3:
                    r = len;
                    goto end;
                case 4:
                    r = 0;
                    break;
                }
                m_conn->Free(pak, used);
                pak = 0;
                if (!more)
                    goto end;
            }
            }
        }
    } while (r == 0x11 && more);
end:
    if (pak)
        m_conn->Free(pak, used);
    LOG_10130630(tmp);
    return r;
}

// one part already asked for
struct s_DlPart {
    unsigned long m_time;       // +0x00
    unsigned int m_len;         // +0x04
};

// FUNCTION: LOGS 0x100568f0
int c_LogDownload::Get(char *name, char *file, s_DlOptions *opt)
{
    s_DlOptions o;
    s_HttpItem h[10];
    s_DlPart part[5];
    char range[256];
    char host[512];
    unsigned int len;           // of the options, of the host name, then of the part
    int port, r;
    unsigned int n, delay, i;
    LOG_10130a40(m_event, 0);
    LOG_10130670(&m_f, sizeof(m_f));
    LOG_10130670(&o, sizeof(o));
    if (opt) {
        len = opt->m_size > sizeof(o) ? sizeof(o) : opt->m_size;
        LOG_1012ef80(&o, opt, len);
    }
    m_f.m_file = LOG_10130540(file);
    if (!m_f.m_file)
        return 0x10;
    m_f.m_start = LOG_10130d40();
    m_f.m_rate = o.m_rate;
    LOG_101306a0(m_f.m_name, name);
    len = sizeof(host);
    m_conn->GetHost(host, (int *)&len, &port);
    h[0].m_name = "Accept:";
    h[0].m_val = "*/*";
    h[1].m_name = "Accept-Encoding:";
    h[1].m_val = "identity";
    h[2].m_name = "Host:";
    h[2].m_val = host;
    h[3].m_name = "Connection:";
    h[3].m_val = "Keep-Alive";
    if (!o.m_rate) {
        r = Request(0x1001, h, 4, o.m_cb, o.m_user);
        LOG_10130570(m_f.m_file);
        return r;
    }
    r = Request(0x1003, h, 4, o.m_cb, o.m_user);
    if (r) {
        LOG_10130570(m_f.m_file);
        return r;
    }
    h[4].m_name = "Range:";
    h[4].m_val = range;
    LOG_10130670(part, sizeof(part));
    n = 0;
    while (m_f.m_pos < m_f.m_size) {
        unsigned long now = LOG_10130d40();
        if (n && delay < 3000) {
            unsigned int sum = 0;
            len = 0;
            for (i = 0; i < n; i++)
                sum += part[i].m_len;
            now -= part[0].m_time;
            if (!now)
                continue;
            unsigned int rate = sum * 1000 / now;
            if (rate > m_f.m_rate) {
                // too fast
                delay = (rate - m_f.m_rate) * now / m_f.m_rate;
                if (delay > 3000)
                    delay = 3000;
                Sleep(delay);
            } else {
                len = m_f.m_rate * now / 1000 - sum;
                if (len > 9000)
                    len = 9000;
            }
        } else {
            len = m_f.m_rate;
            delay = 0;
        }
        if (!len)
            continue;
        if (len < m_f.m_rate / 2)
            len = m_f.m_rate / 2;
        if (len > m_f.m_size - m_f.m_pos)
            len = m_f.m_size - m_f.m_pos;
        if (len > m_f.m_rate * 2)
            len = m_f.m_rate * 2;
        if (n < 5) {
            part[n].m_len = len;
            part[n].m_time = LOG_10130d40();
            n++;
        } else {
            LOG_1012ef80(part, part + 1, 4 * sizeof(s_DlPart));
            part[n - 1].m_len = len;
            part[n - 1].m_time = LOG_10130d40();
        }
        LOG_101307d0(range, "bytes=%d-%d", m_f.m_pos, m_f.m_pos + len - 1);
        r = Request(0x1002, h, 5, o.m_cb, o.m_user);
        if (r) {
            LOG_10130570(m_f.m_file);
            return r;
        }
    }
    LOG_10130570(m_f.m_file);
    return 0;
}

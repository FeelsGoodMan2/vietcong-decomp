// logs.dll: HTTP download thread.
#include <windows.h>

struct s_NetHash;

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

class c_LogRefSrc {
public:
    virtual void AddRef();
    virtual void Release();     // +0x04
    virtual int V8();           // +0x08
    virtual void Close();       // +0x0c
};

class c_UNET_Connection : public c_LogRefSrc {
public:
    int _04[0x4c / 4];
    c_UNET_Connection(char *name, unsigned long port); // 0x10126150
};

class c_LogDownload {
public:
    virtual void V0();
    virtual void Release();     // +0x04
    virtual int Get(char *name, char *file, int *opt); // +0x08
    int _04[0x220 / 4];
    c_LogDownload(c_LogRefSrc *p); // 0x10056cf0
};

struct s_LogDwnFile {
    char *m_host;               // +0x00
    char *m_path;               // +0x04
    char *m_local;              // +0x08
    int m_c;                    // +0x0c
    HANDLE m_event;             // +0x10
    c_LogDownload *m_conn;      // +0x14
    int m_18;                   // +0x18
    s_DWNLD_FileStatus m_status; // +0x1c
    int m_opt[4];               // +0x30
    s_DWNLD_FileParams m_params; // +0x40
    int m_id;                   // +0x54
};

extern s_NetHash *g_1036d88c;

void LOG_10130670(void *p, unsigned long n); // 0x10130670
int LOG_10130dd0(s_NetHash *tab, void *id, s_LogDwnFile **out); // 0x10130dd0
unsigned long LOG_10130a40(HANDLE h, int set); // 0x10130a40
int LOG_10130d70(s_NetHash *tab); // 0x10130d70
void LOG_10130da0(s_NetHash *tab); // 0x10130da0
unsigned long LOG_10130580(char *name, int a); // 0x10130580
unsigned long LOG_10126c60(); // 0x10126c60
void LOG_10126ce0(); // 0x10126ce0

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

// STUB: LOGS 0x10046860 complete logic; original keeps zero in esi, ours in ebx
unsigned long __stdcall LOG_10046860(void *id)
{
    s_DWNLD_FileStatus st;
    s_LogDwnFile *d;
    LOG_10130670(&st, sizeof(st));
    if (!LOG_10130dd0(g_1036d88c, id, &d)) {
        LOG_10130a40(d->m_event, 1);
        st.m_state = 4;
        SetStatus(g_1036d88c, d, &st);
        unsigned long err = LOG_10126c60();
        if (err) {
            st.m_state = 1;
            st.m_error = err;
            SetStatus(g_1036d88c, d, &st);
        } else {
            c_UNET_Connection *conn = new c_UNET_Connection(d->m_host, 0x50);
            int r = conn->V8();
            if (r) {
                st.m_state = 1;
                st.m_error = r;
                SetStatus(g_1036d88c, d, &st);
            } else {
                c_LogDownload *dl = new c_LogDownload(conn);
                LOG_10130d70(g_1036d88c);
                d->m_conn = dl;
                LOG_10130da0(g_1036d88c);
                r = dl->Get(d->m_path, d->m_local, d->m_opt);
                LOG_10130d70(g_1036d88c);
                d->m_conn = 0;
                LOG_10130da0(g_1036d88c);
                if (r) {
                    st.m_state = 1;
                    st.m_error = r;
                    if (!(d->m_params.m_8 & 1))
                        LOG_10130580(d->m_local, 0);
                    SetStatus(g_1036d88c, d, &st);
                } else {
                    st.m_state = 3;
                    SetStatus(g_1036d88c, d, &st);
                }
                if (dl) {
                    if (!LOG_10130d70(g_1036d88c)) {
                        d->m_conn = 0;
                        d->m_18 = 1;
                        LOG_10130da0(g_1036d88c);
                    }
                    dl->Release();
                }
            }
            if (conn) {
                conn->Close();
                conn->Release();
            }
            LOG_10126ce0();
        }
    }
    return (unsigned long)-1;
}

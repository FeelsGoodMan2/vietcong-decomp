// logs.dll: callbacks, tokenizers, constructors and DIFTABLE exports.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

typedef unsigned long ulong;
typedef unsigned int uint;

extern HWND g_102418e0;
extern HHOOK g_102418dc;
extern HANDLE g_110cb9f0;
extern int g_10efce0c;
extern ulong g_10ff94a8;

struct s_SpyConn {
    int _00[112];
    char *m_1c0;                // +0x1c0 info
    int m_1c4;                  // +0x1c4
    char *m_1c8;                // +0x1c8 rules
    int m_1cc;                  // +0x1cc
};

void LG(ulong lvl, char *fmt, ...); // 0x10138220
uint LOG_10096e10(void *h, s_SpyConn **out); // 0x10096e10
uint LOG_10096f00(void *h, int a); // 0x10096f00
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0
void LOG_10130630(void *p); // 0x10130630
void LOG_101307f0(char *d, char *fmt, va_list v); // 0x101307f0
unsigned int LOG_10130f40(int id, ...); // 0x10130f40

class c_RecvQueue {
public:
    void Run(); // 0x10126890
};

class c_LogHashFinder {
public:
    int _00[0x348 / 4];
    ~c_LogHashFinder(); // 0x10045a80
    int Clear(); // 0x10044c10
};

class s_COM_CBFH_DiferencesTable {
public:
    int _00[4];
    ~s_COM_CBFH_DiferencesTable(); // 0x100466e0
    void Init(); // 0x10045a90
    int Clear(); // 0x10046070
    int Load(char *name); // 0x10046320
    int LogToFile(char *name); // 0x10046580
};

typedef unsigned char byte;
class c_LogRng;
struct c_A {
    virtual ~c_A() {}
    virtual unsigned int MaxPlaintextLength() = 0;
    virtual unsigned int CipherTextLength() = 0;
};
struct c_C {
    virtual ~c_C() {}
    virtual unsigned int MaxMessageLength() = 0;
    virtual unsigned int SignatureLength() = 0;
};
struct c_Enc : public c_A {
    c_Enc(); // 0x100efcf0
    virtual void Encrypt(c_LogRng &rng, const byte *in, unsigned int len, byte *out) = 0;
};
struct c_Dec : public c_A {
    c_Dec(); // 0x100efd00
    virtual unsigned int Decrypt(const byte *cipher, byte *plain) = 0;
};
struct c_Ver : public c_C {
    c_Ver(); // 0x100efd10
    virtual int Verify(const byte *message, unsigned int len, const byte *sig) = 0;
};

// low level keyboard hook of the development console
// FUNCTION: LOGS 0x1001e0f0
LRESULT CALLBACK LOG_1001e0f0(int code, WPARAM w, LPARAM l)
{
    if (code < 0)
        return CallNextHookEx(g_102418dc, code, w, l);
    if (code == 0) {
        if (!(l & 0xc0000000)) {
            SendMessageA(g_102418e0, WM_KEYDOWN, w, l);
            return 0;
        }
        if ((l & 0xc0000000) == 0xc0000000) {
            SendMessageA(g_102418e0, WM_KEYUP, w, l);
            return 0;
        }
    }
    return CallNextHookEx(g_102418dc, code, w, l);
}

// FUNCTION: LOGS 0x10045a80
c_LogHashFinder::~c_LogHashFinder()
{
    Clear();
}

// FUNCTION: LOGS 0x100466e0
s_COM_CBFH_DiferencesTable::~s_COM_CBFH_DiferencesTable()
{
    Clear();
}

static inline uint GetConn(void *h, s_SpyConn **out)
{
    if (out)
        return LOG_10096e10(h, out);
    return 1;
}

// FUNCTION: LOGS 0x10097410
void LOG_10097410(char *d, int size, void *h)
{
    s_SpyConn *c;
    uint r = GetConn(h, &c);
    if (r == 0 || r == 0x10b || r == 10) {
        if (size < c->m_1cc + 1)
            LG(5, "!! SPY_rules_callback: Too long data");
        else
            LOG_101306a0(d, c->m_1c8);
        if (g_10efce0c)
            LOG_10096f00(h, 1);
    }
}

// FUNCTION: LOGS 0x10097490
void LOG_10097490(char *d, int size, void *h)
{
    s_SpyConn *c;
    uint r = GetConn(h, &c);
    if (r == 0 || r == 0x10b || r == 10) {
        if (size < c->m_1c4 + 1)
            LG(5, "!! SPY_info_callback: Too long data");
        else
            LOG_101306a0(d, c->m_1c0);
        if (g_10efce0c)
            LOG_10096f00(h, 1);
    }
}

// FUNCTION: LOGS 0x100a24a0
int LOG_100a24a0(void *p)
{
    free(p);
    return 0;
}

// FUNCTION: LOGS 0x1004f500
int LOG_1004f500()
{
    extern int g_1036f7d0;
    g_1036f7d0++;
    return 0;
}

// FUNCTION: LOGS 0x100500c0
int LOG_100500c0()
{
    extern int g_1036f804;
    g_1036f804++;
    return 0;
}

// FUNCTION: LOGS 0x100efcf0
c_Enc::c_Enc()
{
}

// FUNCTION: LOGS 0x100efd00
c_Dec::c_Dec()
{
}

// FUNCTION: LOGS 0x100efd10
c_Ver::c_Ver()
{
}

// FUNCTION: LOGS 0x101260d0
void LOG_101260d0(int lvl, char *fmt, int err)
{
    char buf[0x200];
    LOG_101307f0(buf, fmt, (va_list)&err);
}

struct s_126100 {
    int _00[2];
    void *m_8;                  // +0x08
};

// FUNCTION: LOGS 0x10126100
int LOG_10126100(void *, s_126100 *s)
{
    if (s->m_8)
        LOG_10130630(s->m_8);
    LOG_10130630(s);
    return 1;
}

// receive thread
// FUNCTION: LOGS 0x10126130
DWORD WINAPI LOG_10126130(void *p)
{
    ((c_RecvQueue *)p)->Run();
    return 1;
}

// STUB: LOGS 0x10126ce0 one byte: WSACleanup is called through the dllimport pointer
ulong UNET_Exit()
{
    if (!g_10ff94a8)
        return 2;
    WSACleanup();
    if (--g_10ff94a8 == 0)
        LOG_10130f40(0x93746511);
    return 0;
}

// next word of a text, returns the position behind it
// FUNCTION: LOGS 0x10126e60
ulong LOG_10126e60(char *buf, ulong pos, ulong len, char *tok)
{
    unsigned char *b = (unsigned char *)buf;
    char *v = buf;
    for (;;) {
        while ((b[pos] < '!' || b[pos] > 0xff) && pos < len)
            pos++;
        if (pos == len) {
            *tok = 0;
            return pos;
        }
        if (b[pos] != '/' || b[pos + 1] != '/')
            break;
        while (1) {
            if (!(pos < len && b[++pos] != '\r')) {
                break;
                char *w = tok;
            }
            ;
        }
    }
    while (b[pos] > ' ' && b[pos] <= 0xff)
        *tok++ = b[pos++];
    *tok = 0;
    return pos;
}

// FUNCTION: LOGS 0x10126ed0
ulong LOG_10126ed0(unsigned short *buf, ulong pos, ulong len, unsigned short *tok)
{
    for (;;) {
        while (buf[pos] < '!' && pos < len)
            pos++;
        if (pos == len) {
            *tok = 0;
            return pos;
        }
        if (buf[pos] != '/' || buf[pos + 1] != '/')
            break;
        while (1) {
            if (!(pos < len && buf[++pos] != '\n'))
                break;
            ;
        }
    }
    while (buf[pos] > ' ')
        *tok++ = buf[pos++];
    *tok = 0;
    return pos;
}

// reads one character from a file through a 1 kB buffer
// FUNCTION: LOGS 0x10139f90
char LOG_10139f90(HANDLE h, char *buf, unsigned long *pos, unsigned long *total, unsigned long max)
{
    if (*total >= max)
        return 0;
    if (*pos >= 0x400) {
        *pos = 0;
        DWORD n = 0;
        ReadFile(h, buf, 0x400, &n, 0);
    }
    char c = buf[(*pos)++];
    ++*total;
    return c;
}

// FUNCTION: LOGS 0x1013da20
void *COM_DIFTABLE_Create()
{
    s_COM_CBFH_DiferencesTable *t = (s_COM_CBFH_DiferencesTable *)HeapAlloc(g_110cb9f0, 0, 0x10);
    memset(t, 0, 0x10);
    t->Init();
    return t;
}

// FUNCTION: LOGS 0x1013da50
void COM_DIFTABLE_Release(void *p)
{
    s_COM_CBFH_DiferencesTable *t = (s_COM_CBFH_DiferencesTable *)p;
    if (t) {
        t->Clear();
        HeapFree(g_110cb9f0, 0, t);
    }
}

// FUNCTION: LOGS 0x1013da80
int COM_DIFTABLE_Load(void *p, char *name)
{
    return !((s_COM_CBFH_DiferencesTable *)p)->Load(name);
}

// FUNCTION: LOGS 0x1013daa0
void COM_DIFTABLE_LogToFile(void *p, char *name)
{
    ((s_COM_CBFH_DiferencesTable *)p)->LogToFile(name);
}

// FUNCTION: LOGS 0x1014bc80
void SocketShutDown()
{
    WSACleanup();
}

// writes a string value into the registry: 0 ok, 0xff failed, 5 without a name
// FUNCTION: LOGS 0x10130b00
int LOG_10130b00(void *key, char *name, char *s)
{
    char empty = 0;
    if (!name)
        return 5;
    if (!s)
        s = &empty;
    int len;
    __asm {
        xor eax, eax
        mov len, eax
        mov edi, s
        or edi, edi
        je done
        mov ecx, 0xffffffff
        repne scasb
        mov len, 0xfffffffe
        sub len, ecx
    done:
    }
    return RegSetValueExA((HKEY)key, name, 0, REG_SZ, (BYTE *)s, len + 1) ? 0xff : 0;
}

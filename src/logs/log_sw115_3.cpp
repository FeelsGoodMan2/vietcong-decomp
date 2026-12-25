// logs.dll: small exports, list 115 (frustum tests, UniNet, UTXT, messages, strings).
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

extern int g_10ff0a50;
extern c_Vector3 g_10fa69c8[6];
extern float g_10fe6d70[6];

// The original loop is inline assembler; it compares the distance and the radius as integers.
static inline int LOG_SphereVisible(const c_Vector3 *p, float r, int count)
{
    const c_Vector3 *n = g_10fa69c8;
    const float *d = g_10fe6d70;
    do {
        float dist = n->x * p->x + n->y * p->y + n->z * p->z + *d;
        if (*(int *)&dist >= *(int *)&r)
            return 0;
        n++;
        d++;
    } while (--count);
    return 1;
}

// STUB: LOGS 0x100e4570 original is inline asm
int REN_sphere_visible(c_Vector3 *pos, float r)
{
    g_10ff0a50++;
    return LOG_SphereVisible(pos, r, 6);
}

// STUB: LOGS 0x100e4610 original is inline asm
int REN_sphere_visible(s_sphere *s)
{
    g_10ff0a50++;
    return LOG_SphereVisible(&s->m_pos, s->m_r, 6);
}

// STUB: LOGS 0x100e46b0 original is inline asm
int REN_sphere_visible_planes(s_sphere *s, int planes)
{
    g_10ff0a50++;
    return LOG_SphereVisible(&s->m_pos, s->m_r, planes);
}

unsigned int LOG_10130f40(int id, ...); // 0x10130f40
extern ulong g_10ff94a8;

// FUNCTION: LOGS 0x10126c60
ulong UNET_Init()
{
    WSADATA data;
    int err = WSAStartup(0x202, &data);
    if (err) {
        switch (err) {
        case 0x2733:
            return 1;
        case 0x276d:
            return 2;
        }
        return 0xff;
    }
    if (++g_10ff94a8 <= 1)
        LOG_10130f40(0x93746511, "UniNet");
    return 0;
}

// FUNCTION: LOGS 0x10126d80
char *UNET_GetErrorTxt(ulong err)
{
    switch (err) {
    case 0:
        return "Operation completed successfully";
    case 1:
        return "unexpected WSA_WOULDBLOCK";
    case 2:
        return "Socket has not been initialized";
    case 3:
        return "Cannot obtain IP from URL";
    case 4:
        return "Error while creating socket";
    case 5:
        return "Operation timeouted";
    case 6:
        return "Unexpected data on input (protocol error)";
    case 7:
        return "Requested item (host / file ) not found";
    case 8:
        return "Unknown error value returned from remote server";
    case 9:
        return "Remote server closed the socket";
    case 0x10:
        return "Error creating destination file";
    case 0x11:
        return "No more data";
    case 0x12:
        return "Input buffer is too small to fit the data";
    case 0xfd:
        return "User canceled operation";
    case 0xfe:
        return "Wrong input parameter";
    case 0xff:
        return "Unspecified error";
    }
    return "Undefined error value !!";
}

void LG(ulong lvl, char *fmt, ...); // 0x10138220
extern HANDLE g_110cb9f0;
extern ulong g_10ff9800[60000];
extern unsigned short *g_11034180;
extern unsigned short *g_11034184[60000];
extern ulong g_1106eb10;
extern int g_1106eb14;
extern unsigned short *g_1106eb18;

// FUNCTION: LOGS 0x10127e90
void UTXT_Release()
{
    LG(0xd, "UTXT_Release");
    memset(g_11034184, 0, sizeof g_11034184);
    memset(g_10ff9800, 0, sizeof g_10ff9800);
    BES_FREE(g_11034180);
    BES_FREE(g_1106eb18);
    g_1106eb10 = 0;
    g_1106eb14 = 0;
    LG(0xd, "UTXT_Release end");
}

// STUB: LOGS 0x101383a0 original copies varargs with inline asm, ours uses vsprintf
void COM_message(char *fmt, ...)
{
    char buf[1000];
    va_list va;
    va_start(va, fmt);
    vsprintf(buf, fmt, va);
    va_end(va);
}

static inline char LOG_TxtDiff(const char *a, const char *b)
{
    for (;;) {
        char ca = *a++, cb = *b++;
        if (!ca && !cb)
            return 0;
        if (ca != cb)
            return 1;
    }
}

// STUB: LOGS 0x10138610 original is inline asm
int COM_TXT_strings_same(char *a, char *b)
{
    if (!a)
        return b == 0;
    if (!b)
        return 0;
    return 1 - (unsigned char)LOG_TxtDiff(a, b);
}

static inline char LOG_TxtDiffLen(const char *a, const char *b, ulong n)
{
    for (; n; n--) {
        char ca = *a++, cb = *b++;
        if (!ca && !cb)
            return 0;
        if (ca != cb)
            return 1;
    }
    return 0;
}

// STUB: LOGS 0x10138670 original is inline asm
int COM_TXT_strings_same_len(char *a, char *b, ulong n)
{
    return 1 - (unsigned char)LOG_TxtDiffLen(a, b, n);
}

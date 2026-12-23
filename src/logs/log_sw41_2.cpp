// logs.dll: BES / scene helpers, stream archive and string table.
#include <windows.h>
#include <string.h>
#include <ctype.h>

typedef unsigned long ulong;
typedef unsigned int uint;
typedef unsigned char uchar;
typedef unsigned short ushort;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class c_Matrix {
public:
    float m[16];
};

struct s_ArrData {
    void *m_0;                  // +0x00
    uint m_4;                   // +0x04
    void **m_8;                 // +0x08
    void **m_c;                 // +0x0c
    int _10[2];
};

struct s_TobData {
    int _00;
    uint m_4;                   // +0x04
    int _08;
    void **m_c;                 // +0x0c
};

struct s_NOD;

struct s_LodData {
    int _00[6];
    s_TobData *m_18;            // +0x18
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    int _04;
    char m_name[0x50];          // +0x08
    uchar m_58;                 // +0x58
    char _59[0x23];
    int m_type;                 // +0x7c
    void *m_data;               // +0x80
};

struct s_AddNod {
    int _00[2];
    char *m_8;                  // +0x08
};

struct s_StrObj {
    int _00[14];
    int m_38;                   // +0x38
};

struct s_StrTab {
    uint m_0;                   // +0x00
    int _04;
    uchar *m_8;                 // +0x08
    uint m_c;                   // +0x0c
};

extern HANDLE g_110cb9f0;
extern char g_102416dc[];

void COM_message(char *fmt, ...); // 0x101383a0
int LOG_1012efe0(char *s); // 0x1012efe0
int LOG_1012f010(char *a, char *b); // 0x1012f010
uint LOG_101306a0(char *d, char *s); // 0x101306a0

// FUNCTION: LOGS 0x10011a90
void LOG_10011a90(s_NOD *n, s_AddNod *add)
{
    while (n->m_58 & 0x20)
        n = n->m_parent;
    if (n->m_type == 1) {
        s_TobData *t = ((s_LodData *)n->m_data)->m_18;
        if (!t)
            return;
        uint i;
        for (i = 1; i < t->m_4; i++) {
            if (!t->m_c[i]) {
                t->m_c[i] = add;
                return;
            }
        }
        COM_message("BES_TOB_AddLod err2  (%d) in '%s' (trying to add '%s'), parent: %s",
                    t->m_4 + 1, n->m_name, add->m_8 + 8, n->m_parent->m_name);
    } else {
        COM_message("BES_TOB_AddLod err1");
    }
}

// FUNCTION: LOGS 0x10012a70
c_Vector3 LOG_10012a70(const c_Vector3 &v, const c_Matrix &m)
{
    float w = 1.0f / (m.m[11] * v.z + m.m[3] * v.x + m.m[7] * v.y + m.m[15]);
    c_Vector3 r;
    r.x = (m.m[8] * v.z + m.m[4] * v.y + v.x * m.m[0] + m.m[12]) * w;
    r.y = (m.m[9] * v.z + m.m[1] * v.x + m.m[5] * v.y + m.m[13]) * w;
    r.z = (m.m[10] * v.z + m.m[2] * v.x + m.m[6] * v.y + m.m[14]) * w;
    return r;
}

// FUNCTION: LOGS 0x10012da0
int LOG_10012da0(s_NOD *n, s_NOD *src)
{
    s_ArrData *s = (s_ArrData *)src->m_data;
    s_ArrData *d = (s_ArrData *)HeapAlloc(g_110cb9f0, 0, sizeof(s_ArrData));
    d->m_0 = n;
    d->m_4 = s->m_4;
    if (d->m_4 > 0) {
        d->m_8 = (void **)HeapAlloc(g_110cb9f0, 0, d->m_4 * 4);
        memcpy(d->m_8, s->m_8, d->m_4 * 4);
        d->m_c = (void **)HeapAlloc(g_110cb9f0, 0, d->m_4 * 4);
        memcpy(d->m_c, s->m_c, d->m_4 * 4);
    } else {
        d->m_8 = 0;
        d->m_c = 0;
    }
    n->m_data = d;
    return 1;
}

// FUNCTION: LOGS 0x1001c820
void LOG_1001c820(s_StrObj *o, char *name, s_StrTab *t)
{
    uchar *p = t->m_8;
    if (!o->m_38) {
        while (p < t->m_8 + t->m_0) {
            uchar n = *p++;
            if (!LOG_1012f010(name, (char *)p))
                return;
            p += n + 1;
        }
    } else {
        p += t->m_0;
    }
    uchar len = (uchar)LOG_1012efe0(name);
    if (len + t->m_0 + 2 > t->m_c) {
        VirtualAlloc(t->m_8 + t->m_c, 0x8000, 0x1000, 4);
        t->m_c += 0x8000;
    }
    len = (uchar)LOG_101306a0((char *)p + 1, name);
    *p = len;
    t->m_0 += len + 2;
}

// STUB: LOGS 0x1001e8e0 block layout and register use of the two scan loops
void LOG_1001e8e0(char *s)
{
    int i = 0;
    int j;
    char *p;
    while (s[i]) {
        if (s[i] == '|')
            goto found;
        i++;
    }
fail:
    s[0] = 0;
    return;
found:
    while (s[++i]) {
        if (isdigit(s[i]) || s[i] == '+' || s[i] == '-')
            break;
    }
    p = s + i;
    j = 0;
    while (*p) {
        g_102416dc[j] = *p;
        if (*p == ' ' || *p == '\t' || *p == '(' || *p == '_')
            goto done;
        if (*p != 'e' && *p != 'E' && isalpha(*p))
            goto done;
        p++;
        j++;
    }
    goto fail;
done:
    g_102416dc[j] = 0;
    strcpy(s, g_102416dc);
}

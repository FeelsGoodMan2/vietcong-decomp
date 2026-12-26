// logs.dll: LZW library, quaternions, allocation tracking (MEM_*), memory statistics (COM_MEMSTAT_*).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct s_LMG_app2 {
    int _00[19];
    unsigned long m_flags;      // +0x4c
};

struct s_LMV_buf {
    int _00[2];
    void *m_p;                  // +0x08
};

struct s_LMV_app {
    HWND m_hwnd;                // +0x00
    int _04[38];
    s_LMV_buf *m_9c;            // +0x9c
    void *m_a0;                 // +0xa0
    ~s_LMV_app();
};

extern struct s_LMG_app *g_10372924;
#define g_10372924 (*(s_LMG_app2 **)&g_10372924)
extern s_LMV_app *g_10372930;

void LOG_1008b760(); // 0x1008b760
void LOG_1008b9f0(float dt, int b, int c, int d); // 0x1008b9f0
void LOG_10088ac0(); // 0x10088ac0

// FUNCTION: LOGS 0x1008c440
void LOG_1008c440()
{
    g_10372924->m_flags &= ~0x48;
    LOG_1008b760();
    g_10372924->m_flags &= ~2;
    while (!(g_10372924->m_flags & 8)) {
        LOG_1008b9f0(0.02f, 0, 0, 0);
        LOG_10088ac0();
    }
}

inline s_LMV_app::~s_LMV_app()
{
    s_LMV_buf *b = m_9c;
    if (b) {
        BES_FREE(b->m_p);
        HeapFree(g_110cb9f0, 0, b);
    }
    if (m_hwnd)
        DestroyWindow(g_10372930->m_hwnd);
    if (m_a0)
        operator delete(m_a0);
}

// FUNCTION: LOGS 0x1008c490
void LOG_1008c490()
{
    delete g_10372930;
}

struct s_LZW_key {
    unsigned char *m_p;         // +0x00
    unsigned int m_len;         // +0x04
};

#pragma pack(push, 1)
struct s_LZW_node {
    s_LZW_node *m_next;         // +0x00
    s_LZW_node *m_child;        // +0x04
    int m_key;                  // +0x08
    unsigned char m_c;          // +0x0c
};
#pragma pack(pop)

struct s_LZW {
    s_LZW_key *m_keys;          // +0x00
    s_LZW_node *m_nodes;        // +0x04
    unsigned int m_max;         // +0x08
    unsigned int m_used;        // +0x0c
    unsigned char *m_out;       // +0x10
    unsigned int m_outSize;     // +0x14
    unsigned int m_outPos;      // +0x18
    unsigned char *m_in;        // +0x1c
    unsigned int m_inSize;      // +0x20
    unsigned int m_inPos;       // +0x24
    int m_bits;                 // +0x28
    int m_bitPos;               // +0x2c
    unsigned int m_nKey;        // +0x30
    int m_34;                   // +0x34
    int m_38;                   // +0x38
    int m_decode;               // +0x3c
};

struct s_W_Init {
    int m_0[3];
};

extern s_LZW *g_1037384c;
extern int g_10373848;
extern int g_10373850;
extern int g_10373854;

void LOG_10130670(void *p, unsigned long n); // 0x10130670
unsigned long W_Init(s_W_Init *w);
void W_Exit();
void CALC_STAT_WriteInfo_a(unsigned long id, char *name); // 0x10130f40
void CALC_STAT_WriteInfo_b(unsigned long id); // 0x10130f40

// FUNCTION: LOGS 0x1008c510
s_LZW *LOG_1008c510()
{
    s_LZW *s = (s_LZW *)BES_Alloc(sizeof(s_LZW));
    if (!s)
        return 0;
    s->m_keys = (s_LZW_key *)BES_Alloc(0x80010);
    if (!s->m_keys) {
        BES_FREE(s);
        return 0;
    }
    s->m_nodes = (s_LZW_node *)BES_Alloc(0x110010);
    if (!s->m_nodes) {
        BES_FREE(s);
        BES_FREE(s->m_keys);
        return 0;
    }
    return s;
}

// FUNCTION: LOGS 0x1008c5a0
unsigned char LOG_1008c5a0(s_LZW *s, unsigned int pos, unsigned int len)
{
    unsigned int w = pos;
    if (w >= s->m_inSize)
        return 0;
    if (len != 1) {
        if (len + w > s->m_inSize)
            len = s->m_inSize - w;
        unsigned char *p = s->m_in + w;
        if (s->m_decode == 1) {
            s_LZW_key *v = &s->m_keys[s->m_nKey];
            v->m_p = p;
            v->m_len = len;
        }
        else {
            s_LZW_node *n;
            if (s->m_nKey == 0)
                n = 0;
            else
                n = &s->m_nodes[*p];
            s_LZW_node *parent = 0;
            int i = 0;
            s_LZW_node *prev = 0;
            while (i < len) {
                if (n == 0) {
                    n = (s_LZW_node *)((char *)s->m_nodes + s->m_used);
                    s->m_used += sizeof(s_LZW_node);
                    if (s->m_used > s->m_max)
                        return 0;
                    n->m_child = 0;
                    n->m_next = 0;
                    n->m_c = p[i++];
                    if (i == len) {
                        n->m_key = s->m_nKey;
                        s_LZW_key *k = &s->m_keys[s->m_nKey];
                        k->m_p = p;
                        k->m_len = len;
                    }
                    else
                        n->m_key = -1;
                    if (prev)
                        prev->m_next = n;
                    if (parent && !parent->m_child)
                        parent->m_child = n;
                    break;
                }
                if (n->m_c == p[i]) {
                    prev = 0;
                    parent = n;
                    n = n->m_child;
                    i++;
                }
                else {
                    prev = n;
                    n = n->m_next;
                }
            }
        }
        s->m_nKey++;
        if ((s->m_nKey + s->m_decode) >> s->m_bits)
            s->m_bits++;
    }
    return 1;
}

// FUNCTION: LOGS 0x1008c6d0
unsigned char LOG_1008c6d0(s_LZW *s)
{
    s->m_bits = 9;
    s->m_bitPos = 0;
    s->m_nKey = 0x101;
    s->m_used = 0x100 * sizeof(s_LZW_node);
    if (s->m_max < 0x100 * sizeof(s_LZW_node))
        return 0;
    s_LZW_node *n = s->m_nodes;
    for (unsigned int i = 0; i < 0x100; i++) {
        n->m_c = (unsigned char)i;
        n->m_key = i;
        n->m_next = 0;
        n->m_child = 0;
        s_LZW_key *k = &s->m_keys[i];
        k->m_p = 0;
        k->m_len = 0;
        s_LZW_node *o = n++;
        o->m_next = n;
    }
    return 1;
}

// FUNCTION: LOGS 0x1008c730
s_LZW *LOG_1008c730(char *src, unsigned long len, char *dst, unsigned long max)
{
    s_LZW *s;
    if (!g_10373850 && !g_10373848 && g_10373854) {
        s = g_1037384c;
        g_10373850 = 1;
    } else {
        s = LOG_1008c510();
        if (!s)
            return s;
    }
    s->m_in = (unsigned char *)src;
    s->m_inSize = len;
    s->m_max = 0x110010;
    s->m_outPos = 0;
    s->m_inPos = 0;
    s->m_out = (unsigned char *)dst;
    s->m_outSize = max;
    return s;
}

inline void LZW_FreeGlobal(s_LZW *s)
{
    if (!s)
        return;
    BES_FREE(s->m_nodes);
    BES_FREE(s->m_keys);
    BES_FREE(s);
}

inline void LZW_Free(s_LZW *s)
{
    BES_FREE(s->m_nodes);
    BES_FREE(s->m_keys);
    BES_FREE(s);
}

// FUNCTION: LOGS 0x1008c7a0
void LOG_1008c7a0(s_LZW *s)
{
    if (s == g_1037384c) {
        g_10373850 = 0;
        return;
    }
    LZW_Free(s);
}

// FUNCTION: LOGS 0x1008cd70
int LOG_1008cd70(int *flags)
{
    if (g_10373854) {
        g_10373854++;
        return 0;
    }
    s_W_Init w;
    LOG_10130670(&w, sizeof(w));
    int r = W_Init(&w);
    if (r)
        return r;
    CALC_STAT_WriteInfo_a(0x89895454, "LZW_lib");
    g_10373848 = *flags;
    g_10373850 = 0;
    g_1037384c = 0;
    if (!g_10373848) {
        g_1037384c = LOG_1008c510();
        if (!g_1037384c) {
            CALC_STAT_WriteInfo_b(0x89895454);
            W_Exit();
            return 6;
        }
    }
    g_10373854 = 1;
    return 0;
}

// FUNCTION: LOGS 0x1008ce20
void LOG_1008ce20()
{
    if (!g_10373854)
        return;
    if (--g_10373854)
        return;
    if (g_1037384c)
        LZW_Free(g_1037384c);
    CALC_STAT_WriteInfo_b(0x89895454);
    W_Exit();
}

class c_Vector3 {
public:
    float x, y, z;
};

struct s_quat {
    float w, x, y, z;
};

// FUNCTION: LOGS 0x1008cea0
void LOG_1008cea0(s_quat *a, s_quat *b, float t, s_quat *r)
{
    float to[4];
    float omega, cosom, sinom, s0, s1;
    cosom = a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
    if (cosom < 0.0) {
        cosom = -cosom;
        to[0] = -b->x;
        to[1] = -b->y;
        to[2] = -b->z;
        to[3] = -b->w;
    } else {
        to[0] = b->x;
        to[1] = b->y;
        to[2] = b->z;
        to[3] = b->w;
    }
    if (1.0f - cosom > 100.0f) {
        omega = (float)acos(cosom);
        sinom = (float)sin(omega);
        s0 = (float)sin((1.0f - t) * omega) / sinom;
        s1 = (float)sin(t * omega) / sinom;
    } else {
        s0 = 1.0f - t;
        s1 = t;
    }
    r->x = s0 * a->x + s1 * to[0];
    r->y = s0 * a->y + s1 * to[1];
    r->z = s0 * a->z + s1 * to[2];
    r->w = s0 * a->w + s1 * to[3];
}

// FUNCTION: LOGS 0x1008cfd0
void LOG_1008cfd0(s_quat *q, float *m)
{
    float x = q->x, y = q->y, z = q->z, w = q->w;
    float x2 = x + x;
    float y2 = y + y;
    float z2 = z + z;
    float xx = x * x2, xy = x * y2, xz = x * z2;
    float yy = y * y2, yz = y * z2, zz = z * z2;
    float wx = w * x2, wy = w * y2, wz = w * z2;
    m[0] = 1.0f - (yy + zz);
    m[1] = xy - wz;
    m[2] = xz + wy;
    m[3] = 0;
    m[4] = xy + wz;
    m[5] = 1.0f - (xx + zz);
    m[6] = yz - wx;
    m[7] = 0;
    m[8] = xz - wy;
    m[9] = yz + wx;
    m[10] = 1.0f - (xx + yy);
    m[11] = 0;
    m[12] = 0;
    m[13] = 0;
    m[14] = 0;
    m[15] = 1.0f;
}

inline float QuatLen(float w, float x, float y, float z)
{
    return (float)sqrt(w * w + x * x + y * y + z * z);
}

// FUNCTION: LOGS 0x1008d0f0
void LOG_1008d0f0(s_quat *q)
{
    float l = 1.0f / QuatLen(q->w, q->x, q->y, q->z);
    q->w *= l;
    q->x *= l;
    q->y *= l;
    q->z *= l;
}

// FUNCTION: LOGS 0x1008d150
void LOG_1008d150(s_quat *a, s_quat *b, s_quat *r)
{
    r->w = a->w * b->w - a->x * b->x - a->y * b->y - a->z * b->z;
    r->x = a->w * b->x + a->x * b->w + a->y * b->z - a->z * b->y;
    r->y = a->w * b->y + a->y * b->w + a->z * b->x - a->x * b->z;
    r->z = a->w * b->z + a->z * b->w + a->x * b->y - a->y * b->x;
}

// FUNCTION: LOGS 0x1008d1e0
void LOG_1008d1e0(c_Vector3 *v, s_quat *q)
{
    float r = v->x * 0.5f;
    float p = v->y * 0.5f;
    float y = v->z * 0.5f;
    float cr = (float)cos(r);
    float cy = (float)cos(y);
    float cp = (float)cos(p);
    float sr = (float)sin(r);
    float sy = (float)sin(y);
    float sp = (float)sin(p);
    float cpcy = cp * cy;
    float spsy = sp * sy;
    q->w = cr * cpcy + sr * spsy;
    q->x = sr * cpcy - cr * spsy;
    q->z = cr * cp * sy + sr * sp * cy;
    q->y = cr * sp * cy - sr * cp * sy;
}

#define SNAP0(v) if ((v) < 0.0001f && (v) > -0.0001f) (v) = 0;

// FUNCTION: LOGS 0x1008d2a0
void LOG_1008d2a0(c_Vector3 *v, s_quat *q)
{
    s_quat qx, qy, qz, t;
    float y = v->y * -0.0087266462f;
    float x = v->x * 0.0087266462f;
    float z = v->z * -0.0087266462f;
    qx.w = (float)cos(y);
    qx.x = (float)sin(y);
    qx.y = 0;
    qx.z = 0;
    qy.w = (float)cos(x);
    qy.x = 0;
    qy.y = (float)sin(x);
    qy.z = 0;
    qz.w = (float)cos(z);
    qz.x = 0;
    qz.y = 0;
    qz.z = (float)sin(z);
    LOG_1008d150(&qz, &qx, &t);
    LOG_1008d150(&t, &qy, q);
    SNAP0(q->x);
    SNAP0(q->y);
    SNAP0(q->z);
    SNAP0(q->w);
}

// FUNCTION: LOGS 0x1008d3f0
void LOG_1008d3f0(c_Vector3 *v, s_quat *q, c_Vector3 *r)
{
    float x = q->x, y = q->y, z = q->z, w = q->w;
    float x2 = x + x;
    float y2 = y + y;
    float z2 = z + z;
    float xx = x * x2, xy = x * y2, xz = x * z2;
    float yy = y * y2, yz = y * z2, zz = z * z2;
    float wx = w * x2, wy = w * y2, wz = w * z2;
    float vx = v->x, vy = v->y, vz = v->z;
    r->x = vx - (yy + zz) * vx + (xz - wy) * vz + (xy + wz) * vy;
    r->y = (xy - wz) * vx + vy - (xx + zz) * vy + (yz + wx) * vz;
    r->z = (xz + wy) * vx + (yz - wx) * vy + vz - (xx + yy) * vz;
}

typedef int (*BCMP)(void *a, void *b);
typedef void *(*BADD)(void *list, void *v);
typedef void *(*BFREE)(void *list);

struct s_BTree {
    int _00[14];
};

struct s_MEM_block {
    void *m_ptr;                // +0x00
    unsigned long m_size;       // +0x04
    unsigned long m_id;         // +0x08
};

struct s_MEM_stat {
    unsigned long m_id;         // +0x00
    unsigned long m_n;          // +0x04
    unsigned long m_size;       // +0x08
    void *m_ptr;                // +0x0c
};

int LOG_100012a0(s_BTree *t, int order, int keySize, BCMP cmp, BADD add, BADD find, BADD remove, BFREE fr); // 0x100012a0
int LOG_10001370(s_BTree *t, void *key, void *v); // 0x10001370
void *LOG_100019c0(s_BTree *t, void *key, void *arg); // 0x100019c0
void *LOG_10001a30(s_BTree *t, void *key, void *v); // 0x10001a30
int LOG_10001aa0(s_BTree *t, void *key, void *v); // 0x10001aa0
int LOG_10002310(s_BTree *t); // 0x10002310
void COM_EXCP_SetProc(unsigned long i, unsigned long v);
void COM_AddToLogFile(char *name, char *txt);

extern CRITICAL_SECTION g_110ce590;
extern s_BTree g_10373860;
extern s_MEM_stat g_10373898[5000];
extern s_MEM_block g_10387118[1000000];
extern unsigned int g_10373858;
extern s_MEM_block *g_1037385c;
extern int g_10ef8c18;
extern int g_10ef8c1c;
extern int g_10ef8c20;
extern int g_10ef8c24;

void MEM_Log_Blocks(char *name, char *title);

// FUNCTION: LOGS 0x1008d6f0
int LOG_1008d6f0(void *a, void *b)
{
    unsigned int x = *(unsigned int *)a;
    unsigned int y = *(unsigned int *)b;
    if (x == y)
        return 0;
    return x < y ? 1 : -1;
}

// FUNCTION: LOGS 0x1008d710
void *LOG_1008d710(void *list, void *v)
{
    return v;
}

// FUNCTION: LOGS 0x1008d720
void *LOG_1008d720(void *list, void *v)
{
    g_1037385c = (s_MEM_block *)list;
    return (void *)1;
}

void *LOG_1008d730a(void *list, void *v); // 0x1008d730
void *LOG_1008d730b(void *list); // 0x1008d730

// FUNCTION: LOGS 0x1008d520
void *MEM_Add_Block(void *p, unsigned long size, unsigned long id)
{
    EnterCriticalSection(&g_110ce590);
    COM_EXCP_SetProc(1, 0x2c64254);
    if (!g_10ef8c18) {
        if (LOG_100012a0(&g_10373860, 10, 4, LOG_1008d6f0, LOG_1008d710, LOG_1008d720, LOG_1008d730a, LOG_1008d730b)) {
            if (!g_10ef8c1c) {
                COM_EXCP_SetProc(1, 0x1b3e6f14);
                g_10ef8c1c = 1;
                COM_AddToLogFile("dev\\memstat_err.txt", "Init failed");
                COM_EXCP_SetProc(1, 0x1b3e6f15);
            }
            LeaveCriticalSection(&g_110ce590);
            return p;
        }
        g_10ef8c18 = 1;
    }
    COM_EXCP_SetProc(1, 0x2c64255);
    COM_EXCP_SetProc(2, g_10373858);
    if (g_10373858 < 1000000) {
        COM_EXCP_SetProc(1, 0x2c64256);
        g_10387118[g_10373858].m_ptr = p;
        g_10387118[g_10373858].m_size = size;
        g_10387118[g_10373858].m_id = id;
        COM_EXCP_SetProc(1, 0x2c64257);
        LOG_10001370(&g_10373860, &p, &g_10387118[g_10373858]);
        COM_EXCP_SetProc(1, 0x2c64258);
        g_10373858++;
    } else if (!g_10ef8c20) {
        COM_EXCP_SetProc(1, 0x51b7498);
        g_10ef8c20 = 1;
        COM_AddToLogFile("dev\\memstat_err.txt", "Too many");
        COM_EXCP_SetProc(1, 0x51b7499);
        MEM_Log_Blocks("dev\\memstat_tomany.txt", 0);
        COM_EXCP_SetProc(1, 0x51b749a);
    }
    COM_EXCP_SetProc(1, 0x2c64259);
    LeaveCriticalSection(&g_110ce590);
    return p;
}

// FUNCTION: LOGS 0x1008d740
void MEM_Free_Block(void *p, unsigned long id)
{
    char txt[256];
    EnterCriticalSection(&g_110ce590);
    COM_EXCP_SetProc(1, 0x1b444704);
    if (LOG_100019c0(&g_10373860, &p, 0)) {
        COM_EXCP_SetProc(1, 0x1b444705);
        LOG_10001aa0(&g_10373860, &p, g_1037385c);
        COM_EXCP_SetProc(1, 0x1b444706);
        *g_1037385c = g_10387118[g_10373858 - 1];
        g_10373858--;
        COM_EXCP_SetProc(1, 0x1b444707);
        LOG_10001a30(&g_10373860, g_1037385c, g_1037385c);
    } else if (!g_10ef8c24) {
        COM_EXCP_SetProc(1, 0x1d8d1040);
        g_10ef8c24 = 1;
        sprintf(txt, "Not found: %08x id: %d [%08x]", p, id);
        COM_AddToLogFile("dev\\memstat_err.txt", txt);
        COM_EXCP_SetProc(1, 0x1d8d1041);
        MEM_Log_Blocks("dev\\memstat_notfound.txt", 0);
        COM_EXCP_SetProc(1, 0x1d8d1042);
    }
    COM_EXCP_SetProc(1, 0x1b444708);
    LeaveCriticalSection(&g_110ce590);
}

// FUNCTION: LOGS 0x1008d8a0
void MEM_Release()
{
    if (g_10ef8c18 == 1) {
        LOG_10002310(&g_10373860);
        g_10ef8c18 = 0;
    }
}

// FUNCTION: LOGS 0x1008d8d0
void MEM_Log_Blocks(char *name, char *title)
{
    unsigned int i, j, n;
    unsigned long total;
    FILE *f;
    EnterCriticalSection(&g_110ce590);
    n = 0;
    for (i = 0; i < g_10373858; i++) {
        unsigned long id = g_10387118[i].m_id;
        for (j = 0; j < n; j++) {
            if (g_10373898[j].m_id == id) {
                g_10373898[j].m_n++;
                g_10373898[j].m_size += g_10387118[i].m_size;
                break;
            }
        }
        if (j == n) {
            g_10373898[j].m_id = id;
            g_10373898[j].m_n = 1;
            g_10373898[j].m_size = g_10387118[i].m_size;
            g_10373898[j].m_ptr = g_10387118[i].m_ptr;
            n++;
            if (n == 5000)
                break;
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n - 1; j++) {
            if (g_10373898[j].m_size < g_10373898[j + 1].m_size) {
                s_MEM_stat t = g_10373898[j];
                g_10373898[j] = g_10373898[j + 1];
                g_10373898[j + 1] = t;
            }
        }
    }
    SetFileAttributesA(name, FILE_ATTRIBUTE_NORMAL);
    f = fopen(name, "wt");
    fprintf(f, "Ptero-Engine-2 : Memory allocation statistic...\n");
    if (title)
        fprintf(f, "%s\n\n", title);
    total = 0;
    if (!n)
        fprintf(f, "     no memory allocated\n");
    else
        for (i = 0; i < n; i++) {
            fprintf(f, "     mem: %u       blocks: %u       id: %u  [0x%x]   [ptr: %08X]\n", g_10373898[i].m_size,
                    g_10373898[i].m_n, g_10373898[i].m_id, g_10373898[i].m_id, g_10373898[i].m_ptr);
            total += g_10373898[i].m_size;
        }
    fprintf(f, "\nTotal memory allocated: %d bytes\n", total);
    fprintf(f, "Total blocks allocated: %d\n", g_10373858);
    fprintf(f, "Memory allocation statistic end\n");
    fclose(f);
    LeaveCriticalSection(&g_110ce590);
}

struct s_NOD_dbg {
    int _00[2];
    char m_name[0x60];          // +0x08
    int m_n;                    // +0x68
    s_NOD_dbg **m_child;        // +0x6c
    int _70[3];
    int m_type;                 // +0x7c
};

// FUNCTION: LOGS 0x1008dd90
int LOG_1008dd90(FILE *f, s_NOD_dbg *n, int indent)
{
    if (n) {
        int i;
        for (i = 0; i < indent; i++)
            fputc(' ', f);
        fprintf(f, "NOD: '%s', nodtype: %d, adress: %p, children: %d\n", n->m_name, n->m_type, n, n->m_n);
        for (i = 0; i < n->m_n; i++)
            LOG_1008dd90(f, n->m_child[i], indent + 4);
    }
    return 1;
}

extern unsigned long g_10ef8c28[5];
extern char *g_101776b8[5];

extern "C" {

// FUNCTION: LOGS 0x1008de10
int COM_MEMSTAT_AddMemory(unsigned short dom, unsigned long n)
{
    if (dom >= 5)
        return -1;
    if (g_10ef8c28[dom] + n < g_10ef8c28[dom])
        return -2;
    g_10ef8c28[dom] += n;
    return 0;
}

// FUNCTION: LOGS 0x1008de50
int COM_MEMSTAT_SubMemory(unsigned short dom, unsigned long n)
{
    if (dom >= 5)
        return -1;
    if (g_10ef8c28[dom] - n > g_10ef8c28[dom])
        return -3;
    g_10ef8c28[dom] -= n;
    return 0;
}

// FUNCTION: LOGS 0x1008de90
int COM_MEMSTAT_GetMemory(unsigned short dom, unsigned long *out)
{
    if (dom >= 5)
        return -1;
    if (!out)
        return -4;
    *out = g_10ef8c28[dom];
    return 0;
}

// FUNCTION: LOGS 0x1008dec0
int COM_MEMSTAT_GetName(unsigned short dom, char **out)
{
    if (dom >= 5)
        return -1;
    if (!out)
        return -4;
    *out = g_101776b8[dom];
    return 0;
}

static inline int WriteDom(unsigned short dom, FILE *f)
{
    if (dom >= 5)
        return -1;
    if (!f)
        return -4;
    if (fprintf(f, "Domain name: %s\nDomain memory: %u\n", g_101776b8[dom], g_10ef8c28[dom]) < 0)
        return -6;
    return 0;
}

// FUNCTION: LOGS 0x1008def0
int COM_MEMSTAT_WriteToFile(unsigned short dom, FILE *f)
{
    return WriteDom(dom, f);
}

static inline int WriteAll(FILE *f)
{
    for (unsigned short i = 0; i < 5; i++) {
        int r = WriteDom(i, f);
        if (r)
            return r;
        if (fprintf(f, "\n") < 0)
            return -6;
    }
    return 0;
}

// FUNCTION: LOGS 0x1008df40
int COM_MEMSTAT_WriteToFile_All(FILE *f)
{
    return WriteAll(f);
}

// STUB: LOGS 0x1008dfc0 one jl goes to another copy of the 'return -6' tail
int COM_MEMSTAT_CreateFile(char *name)
{
    FILE *f = fopen(name, "w");
    if (!f)
        return -5;
    if (fprintf(f, "Pten II domain memory statistic:\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n\n") < 0)
        return -6;
    int r = WriteAll(f);
    if (r)
        return r;
    unsigned short i;
    unsigned long total;
    for (i = 0, total = 0; i < 5; i++) {
        if (total + g_10ef8c28[i] < total)
            goto close;
        total += g_10ef8c28[i];
    }
    if (fprintf(f, "Total memory used: %u\n", total) < 0)
        return -6;
close:
    return fclose(f) == -1 ? -7 : 0;
}

}

struct s_COM_ex {
    unsigned long m[24];
};

extern s_COM_ex g_10efcc74;

// FUNCTION: LOGS 0x1008e0b0
int COM_InitExValues(unsigned long *p)
{
    g_10efcc74 = *(s_COM_ex *)p;
    return 1;
}

class c_Matrix4 {
public:
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;

    void Set(unsigned int i, unsigned int j, float v);
    float Get(unsigned int i, unsigned int j);
};

// FUNCTION: LOGS 0x1008e0d0
void c_Matrix4::Set(unsigned int i, unsigned int j, float v)
{
    switch (i) {
    case 0:
        switch (j) {
        case 0: _11 = v; break;
        case 1: _12 = v; break;
        case 2: _13 = v; break;
        case 3: _14 = v; break;
        }
        break;
    case 1:
        switch (j) {
        case 0: _21 = v; break;
        case 1: _22 = v; break;
        case 2: _23 = v; break;
        case 3: _24 = v; break;
        }
        break;
    case 2:
        switch (j) {
        case 0: _31 = v; break;
        case 1: _32 = v; break;
        case 2: _33 = v; break;
        case 3: _34 = v; break;
        }
        break;
    case 3:
        switch (j) {
        case 0: _41 = v; break;
        case 1: _42 = v; break;
        case 2: _43 = v; break;
        case 3: _44 = v; break;
        }
        break;
    }
}

// FUNCTION: LOGS 0x1008e220
float c_Matrix4::Get(unsigned int i, unsigned int j)
{
    switch (i) {
    case 0:
        switch (j) {
        case 0: return _11;
        case 1: return _12;
        case 2: return _13;
        case 3: return _14;
        }
        break;
    case 1:
        switch (j) {
        case 0: return _21;
        case 1: return _22;
        case 2: return _23;
        case 3: return _24;
        }
        break;
    case 2:
        switch (j) {
        case 0: return _31;
        case 1: return _32;
        case 2: return _33;
        case 3: return _34;
        }
        break;
    case 3:
        switch (j) {
        case 0: return _41;
        case 1: return _42;
        case 2: return _43;
        case 3: return _44;
        }
        break;
    }
    return 0;
}

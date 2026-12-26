// logs.dll: INP_* keyboard and mouse input.
#include <windows.h>
#include <string.h>

void LG(unsigned long lvl, char *fmt, ...); // 0x10138220
char *UNI_UniToAnsi(unsigned short *u, char *a, int n); // 0x1013cb90

struct s_INPdev {
    virtual long __stdcall QueryInterface(void *, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;          // +0x08
    virtual long __stdcall v0c() = 0;
    virtual long __stdcall v10() = 0;
    virtual long __stdcall v14() = 0;
    virtual long __stdcall v18() = 0;
    virtual long __stdcall Acquire() = 0;                   // +0x1c
    virtual long __stdcall Unacquire() = 0;                 // +0x20
    virtual long __stdcall v24() = 0;
    virtual long __stdcall GetDeviceData(unsigned long size, void *data, unsigned long *n, unsigned long fl) = 0; // +0x28
    virtual long __stdcall v2c() = 0;
    virtual long __stdcall v30() = 0;
    virtual long __stdcall SetCooperativeLevel(HWND h, unsigned long fl) = 0; // +0x34
    virtual long __stdcall GetObjectInfo(void *info, unsigned long obj, unsigned long how) = 0; // +0x38
};

struct s_INPkey {
    unsigned char m_down;       // +0x00
    unsigned char m_just;       // +0x01
    unsigned char m_short;      // +0x02
    float m_time;               // +0x04
    unsigned long m_stamp;      // +0x08
    unsigned long m_block;      // +0x0c
};

struct s_INPevent {
    unsigned long m_ofs;
    unsigned long m_data;
    unsigned long m_stamp;
    unsigned long m_seq;
    unsigned long m_app;
};

struct s_INPmouse {
    float m_x;                  // +0x00
    float m_y;                  // +0x04
    float m_z;                  // +0x08
    float m_0c[10];             // +0x0c
    int m_down[10];             // +0x34
    int m_short[10];            // +0x5c
    int m_long[10];             // +0x84
    int m_just[10];             // +0xac
    int m_d4[10];               // +0xd4
};

struct INP_MouseProp {
    int m_00[7];
};

struct s_INP_UniControl {
    unsigned char m_type;       // +0x00
    unsigned char m_type2;      // +0x01
    unsigned char m_idx;        // +0x02
    unsigned char m_idx2;       // +0x03
};

struct s_INPobjInfo {
    unsigned long m_size;       // +0x00
    int _04[7];
    unsigned short m_name[260]; // +0x20
    int _228[6];
};

extern HWND g_110c9cb8;
extern s_INPdev *g_110c9cbc;    // keyboard
extern int g_110c9cb0;
extern struct INP_Mouse g_110c9cc0;
#define g_110c9ccc (*(s_INPmouse *)((char *)&g_110c9cc0 + 0xc))
extern long g_110c9dc8;
extern s_INPdev *g_110ca2d0;    // DirectInput
extern s_INPdev *g_110ca338;    // mouse
extern INP_MouseProp g_110ca340;
extern s_INPkey g_110ca370[256];
extern int g_110cb370;
extern s_INPevent g_110cb378[64];
extern unsigned long g_110cb878;
extern char g_110cb894[64];
extern int g_110cb8d4;

void LOG_101363e0(float dt); // 0x101363e0
void LOG_101365b0(float dt); // 0x101365b0
void INP_Clear(int block); // 0x101378a0

// FUNCTION: LOGS 0x10136330
int INP_Release()
{
    if (g_110ca2d0) {
        LG(0xd, "INP_Release");
        if (g_110c9cbc)
            g_110c9cbc->Unacquire();
        if (g_110ca338)
            g_110ca338->Unacquire();
        if (g_110c9cbc) {
            g_110c9cbc->Release();
            g_110c9cbc = 0;
        }
        if (g_110ca338) {
            g_110ca338->Release();
            g_110ca338 = 0;
        }
        if (g_110ca2d0) {
            g_110ca2d0->Release();
            g_110ca2d0 = 0;
        }
        LG(0xd, "INP_Release end");
    }
    return 1;
}

// FUNCTION: LOGS 0x101363e0
void LOG_101363e0(float dt)
{
    unsigned int i;
    for (i = 0; i < 256; i++) {
        g_110ca370[i].m_short = 0;
        g_110ca370[i].m_just = 0;
        if (g_110ca370[i].m_block > 0)
            g_110ca370[i].m_block--;
    }
    for (i = 0; i < g_110cb878; i++) {
        if (!(g_110cb378[i].m_data & 0x80)) {
            unsigned long k = g_110cb378[i].m_ofs;
            g_110ca370[k].m_down = 0;
            g_110ca370[k].m_time = 0;
            if (g_110cb378[i].m_stamp - g_110ca370[k].m_stamp < 200)
                g_110ca370[k].m_short = 1;
        }
    }
    g_110cb878 = 64;
    g_110c9dc8 = g_110c9cbc->GetDeviceData(sizeof(s_INPevent), g_110cb378, &g_110cb878, 0);
    if (g_110c9dc8 != 0) {
        g_110cb878 = 0;
        g_110c9dc8 = g_110c9cbc->Acquire();
        return;
    }
    for (i = 0; i < 256; i++) {
        if (g_110ca370[i].m_down)
            g_110ca370[i].m_time += dt;
    }
    for (i = 0; i < g_110cb878; i++) {
        if (g_110cb378[i].m_data & 0x80) {
            unsigned long k = g_110cb378[i].m_ofs;
            if (g_110ca370[k].m_block == 0) {
                g_110ca370[k].m_stamp = g_110cb378[i].m_stamp;
                g_110ca370[k].m_down = 1;
                g_110ca370[k].m_just = 1;
                g_110ca370[k].m_time = 0;
            }
        }
    }
}

// FUNCTION: LOGS 0x101364f0
void INP_ClearKey(unsigned long k)
{
    g_110ca370[k].m_down = 0;
    g_110ca370[k].m_just = 0;
    g_110ca370[k].m_short = 0;
    g_110ca370[k].m_block = 3;
}

// FUNCTION: LOGS 0x10136520
int INP_GetKey(unsigned long k)
{
    return g_110ca370[k].m_down;
}

// FUNCTION: LOGS 0x10136540
int INP_GetKeyJustPressed(unsigned long k)
{
    return g_110ca370[k].m_just;
}

// FUNCTION: LOGS 0x10136560
int INP_GetKeyShortPressed(unsigned long k)
{
    return g_110ca370[k].m_short;
}

static inline int KeyLong(unsigned long k)
{
    if (g_110ca370[k].m_down && g_110ca370[k].m_time >= 0.2f)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x10136580
int INP_GetKeyLongPressed(unsigned long k)
{
    return KeyLong(k);
}

// FUNCTION: LOGS 0x101368b0
void INP_Check(float dt, unsigned long fl)
{
    LOG_101363e0(dt);
    LOG_101365b0(dt);
    if (fl & 3) {
        s_INPkey k29, kc5, k58;
        if (fl & 2) {
            k29 = g_110ca370[0x29];
            kc5 = g_110ca370[0xc5];
            k58 = g_110ca370[0x58];
        } else {
            memset(&k29, 0, sizeof(k29));
            memset(&kc5, 0, sizeof(kc5));
            memset(&k58, 0, sizeof(k58));
        }
        memset(g_110ca370, 0, sizeof(g_110ca370));
        g_110ca370[0x29] = k29;
        g_110ca370[0xc5] = kc5;
        g_110ca370[0x58] = k58;
    }
    if (fl & 4) {
        for (unsigned int i = 0; i < 10; i++) {
            g_110c9ccc.m_just[i] = 0;
            g_110c9ccc.m_down[i] = 0;
            g_110c9ccc.m_d4[i] = 0;
        }
        g_110c9ccc.m_x = 0;
        g_110c9ccc.m_y = 0;
        g_110c9ccc.m_z = 0;
    }
    if (g_110c9cb0) {
        INP_Clear(0);
        g_110c9cb0--;
    }
}

// FUNCTION: LOGS 0x10136a60
void INP_SetMouseProp(INP_MouseProp *p)
{
    g_110ca340 = *p;
}

// FUNCTION: LOGS 0x10136a80
int INP_UC_SetAsync(s_INP_UniControl *u, unsigned long n)
{
    INP_Check(0.1f, 0);
    unsigned int i;
    for (i = 0; i < 256; i++) {
        if (g_110ca370[i].m_down) {
            switch (i) {
            case 1:
                (&u->m_type)[n] = 0;
                (&u->m_idx)[n] = 0;
                return 1;
            case 0x29:
            case 0x58:
            case 0xdb:
            case 0xdc:
                break;
            default:
                (&u->m_type)[n] = 1;
                (&u->m_idx)[n] = (unsigned char)i;
                return 1;
            }
        }
    }
    int k = -1;
    for (i = 0; i < 10; i++) {
        if (g_110c9ccc.m_just[i])
            k = i + 10;
    }
    if (k == -1) {
        if (g_110c9ccc.m_z > 8.0f)
            k = 4;
        else if (g_110c9ccc.m_z < -8.0f)
            k = 5;
        else
            return 0;
    }
    (&u->m_type)[n] = 2;
    (&u->m_idx)[n] = (unsigned char)k;
    return 1;
}

// STUB: LOGS 0x10136c50 ecx/edx swapped for the button index
int INP_UC_Set(s_INP_UniControl *u, unsigned long n)
{
    unsigned int k;
    Sleep(300);
    INP_Check(0.3f, 0);
    Sleep(100);
    while (1) {
        Sleep(100);
        INP_Check(0.1f, 0);
        for (k = 0; k < 256; k++) {
            if (g_110ca370[k].m_down)
 {
                if (k == 1)
                    return 0;
                (&u->m_type)[n] = 1;
                (&u->m_idx)[n] = (unsigned char)k;
                return 1;
            }
        }
        k = -1;
        for (unsigned int j = 0; j < 10; j++) {
            if (g_110c9ccc.m_just[j])
                k = j + 10;
        }
        if (k == -1) {
            if (g_110c9ccc.m_x > 8.0f)
                k = 0;
            else if (g_110c9ccc.m_x < -8.0f)
                k = 1;
            else if (g_110c9ccc.m_y > 8.0f)
                k = 2;
            else if (g_110c9ccc.m_y < -8.0f)
                k = 3;
            else if (g_110c9ccc.m_z > 8.0f)
                k = 4;
            else if (g_110c9ccc.m_z < -8.0f)
                k = 5;
        }
        if (k != -1) {
            (&u->m_type)[n] = 2;
            (&u->m_idx)[n] = (unsigned char)k;
            return 1;
        }
    }
}

// FUNCTION: LOGS 0x10136da0
int INP_UC_GetName(s_INP_UniControl *u, unsigned long i, char *out, unsigned long n)
{
    strcpy(out, "ERR - INP_UC_GetName");
    return 1;
}

// FUNCTION: LOGS 0x10137150
char *INP_GetKeyName(unsigned long k)
{
    char buf[64];
    s_INPobjInfo info;
    memset(&info, 0, sizeof(info));
    info.m_size = sizeof(info);
    g_110c9dc8 = g_110c9cbc->GetObjectInfo(&info, k, 1);
    UNI_UniToAnsi(info.m_name, buf, 64);
    if (strlen(buf) < 63)
        strcpy(g_110cb894, buf);
    else {
        memcpy(g_110cb894, buf, 63);
        g_110cb894[63] = 0;
    }
    return g_110cb894;
}

// FUNCTION: LOGS 0x10137210
void INP_GetKeyName(unsigned long k, char *out, unsigned long n)
{
    char buf[64];
    s_INPobjInfo info;
    memset(&info, 0, sizeof(info));
    info.m_size = sizeof(info);
    g_110c9dc8 = g_110c9cbc->GetObjectInfo(&info, k, 1);
    UNI_UniToAnsi(info.m_name, buf, 64);
    if (strlen(buf) < n)
        strcpy(out, buf);
    else {
        memcpy(out, buf, n - 1);
        out[n - 1] = 0;
    }
}

// FUNCTION: LOGS 0x101372e0
void LOG_101372e0(unsigned int type, unsigned int i)
{
    switch (type) {
    case 2:
        if (i < 10) {
            switch (i) {
            case 0:
            case 1:
                g_110c9ccc.m_x = 0;
                break;
            case 2:
            case 3:
                g_110c9ccc.m_y = 0;
                break;
            case 4:
            case 5:
                g_110c9ccc.m_z = 0;
                break;
            }
        } else {
            g_110c9ccc.m_down[i - 10] = 0;
            g_110c9ccc.m_just[i - 10] = 0;
            g_110c9ccc.m_d4[i - 10] = 0;
            g_110c9ccc.m_long[i - 10] = 0;
            g_110c9ccc.m_short[i - 10] = 0;
        }
        break;
    case 1:
        g_110ca370[i].m_down = 0;
        g_110ca370[i].m_just = 0;
        g_110ca370[i].m_short = 0;
        g_110ca370[i].m_block = 3;
        break;
    }
}

// FUNCTION: LOGS 0x10137390
void INP_UC_Clear(s_INP_UniControl *u)
{
    if (u->m_type2)
        LOG_101372e0(u->m_type2, u->m_idx2);
    LOG_101372e0(u->m_type, u->m_idx);
}

// FUNCTION: LOGS 0x101373d0
float LOG_101373d0(unsigned int type, unsigned int i)
{
    switch (type) {
    case 2:
        if (g_110cb8d4)
            break;
        if (i < 10) {
            float v;
            switch (i) {
            case 0: v = g_110c9ccc.m_x; break;
            case 1: v = -g_110c9ccc.m_x; break;
            case 2: v = g_110c9ccc.m_y; break;
            case 3: v = -g_110c9ccc.m_y; break;
            case 4: v = g_110c9ccc.m_z; break;
            case 5: v = -g_110c9ccc.m_z; break;
            }
            if (v < 0.0f)
                v = 0.0f;
            return v;
        }
        if (g_110c9ccc.m_down[i - 10])
            return 1.0f;
        break;
    case 1:
        if (g_110ca370[i].m_down)
            return 1.0f;
        break;
    }
    return 0.0f;
}

// FUNCTION: LOGS 0x101374a0
float INP_UC_GetStatus(s_INP_UniControl *u)
{
    float a, b;
    if (u->m_type2)
        a = LOG_101373d0(u->m_type2, u->m_idx2);
    else
        a = 0;
    b = LOG_101373d0(u->m_type, u->m_idx);
    return a > b ? a : b;
}

// FUNCTION: LOGS 0x10137500
float LOG_10137500(unsigned int type, unsigned int i)
{
    switch (type) {
    case 2:
        if (g_110cb8d4)
            break;
        if (i < 10) {
            float v;
            switch (i) {
            case 0: v = g_110c9ccc.m_x; break;
            case 1: v = -g_110c9ccc.m_x; break;
            case 2: v = g_110c9ccc.m_y; break;
            case 3: v = -g_110c9ccc.m_y; break;
            case 4: v = g_110c9ccc.m_z; break;
            case 5: v = -g_110c9ccc.m_z; break;
            }
            return v <= 0.0f ? 0.0f : 1.0f;
        }
        if (g_110c9ccc.m_just[i - 10])
            return 1.0f;
        break;
    case 1:
        if (g_110ca370[i].m_just)
            return 1.0f;
        break;
    }
    return 0.0f;
}

// FUNCTION: LOGS 0x101375e0
unsigned long INP_UC_GetStatusJustPressed(s_INP_UniControl *u)
{
    unsigned long a, b;
    a = u->m_type2 ? LOG_10137500(u->m_type2, u->m_idx2) == 1.0f : 0;
    b = LOG_10137500(u->m_type, u->m_idx) == 1.0f;
    return a > b ? a : b;
}

static inline unsigned long GetShort(unsigned int type, unsigned int i)
{
    switch (type) {
    case 2:
        if (g_110cb8d4)
            return 0;
        if (i < 10)
            return 0;
        return g_110c9ccc.m_short[i - 10];
    case 1:
        return g_110ca370[i].m_short;
    }
    return 0;
}

static inline unsigned long GetLong(unsigned int type, unsigned int i)
{
    switch (type) {
    case 2:
        if (g_110cb8d4)
            return 0;
        if (i < 10)
            return 0;
        return g_110c9ccc.m_long[i - 10];
    case 1:
        if (g_110ca370[i].m_down && g_110ca370[i].m_time >= 0.2f)
            return 1;
        return 0;
    }
    return 0;
}

// FUNCTION: LOGS 0x10137650
unsigned long INP_UC_GetStatusShort(s_INP_UniControl *u)
{
    unsigned long a, b;
    if (u->m_type2)
        a = GetShort(u->m_type2, u->m_idx2);
    else
        a = 0;
    b = GetShort(u->m_type, u->m_idx);
    return a > b ? a : b;
}

// FUNCTION: LOGS 0x101376e0
unsigned long INP_UC_GetStatusLong(s_INP_UniControl *u)
{
    unsigned long a, b;
    if (u->m_type2)
        a = GetLong(u->m_type2, u->m_idx2);
    else
        a = 0;
    b = GetLong(u->m_type, u->m_idx);
    return a > b ? a : b;
}

// FUNCTION: LOGS 0x101377b0
void INP_MouseSwitchCoopMode(int excl)
{
    if (g_110ca338) {
        g_110cb370 = excl;
        LG(4, "Mouse to exlusive: %d", excl);
        g_110c9dc8 = g_110ca338->Unacquire();
        if (excl)
            g_110c9dc8 = g_110ca338->SetCooperativeLevel(g_110c9cb8, 5);
        else
            g_110c9dc8 = g_110ca338->SetCooperativeLevel(g_110c9cb8, 10);
        g_110c9dc8 = g_110ca338->Acquire();
    }
}

// FUNCTION: LOGS 0x10137820
void INP_KeyboardSwitchCoopMode(int back)
{
    if (g_110c9cbc) {
        LG(3, "Keyboard to background: %d", back);
        g_110c9dc8 = g_110c9cbc->Unacquire();
        if (back) {
            g_110c9dc8 = g_110c9cbc->SetCooperativeLevel(g_110c9cb8, 10);
            g_110c9dc8 = g_110c9cbc->Acquire();
        } else
            g_110c9dc8 = g_110c9cbc->SetCooperativeLevel(g_110c9cb8, 6);
    }
}

// FUNCTION: LOGS 0x101378a0
void INP_Clear(int block)
{
    s_INPkey k[4];
    k[0] = g_110ca370[0x1d];
    k[1] = g_110ca370[0x9d];
    k[2] = g_110ca370[0x2a];
    k[3] = g_110ca370[0x36];
    memset(g_110ca370, 0, sizeof(g_110ca370));
    g_110ca370[0x1d] = k[0];
    g_110ca370[0x9d] = k[1];
    g_110ca370[0x2a] = k[2];
    g_110ca370[0x36] = k[3];
    for (unsigned int i = 0; i < 10; i++) {
        g_110c9ccc.m_just[i] = 0;
        g_110c9ccc.m_down[i] = 0;
        g_110c9ccc.m_d4[i] = 0;
    }
    g_110c9ccc.m_x = 0;
    g_110c9ccc.m_y = 0;
    g_110c9ccc.m_z = 0;
    if (block)
        g_110c9cb0 = 4;
}

// FUNCTION: LOGS 0x10137a20
void INP_ClearAllDevices()
{
    memset(g_110ca370, 0, sizeof(g_110ca370));
    for (unsigned int i = 0; i < 10; i++) {
        g_110c9ccc.m_down[i] = 0;
        g_110c9ccc.m_just[i] = 0;
        g_110c9ccc.m_d4[i] = 0;
        g_110c9ccc.m_long[0] = 0;
        g_110c9ccc.m_short[0] = 0;
        g_110c9ccc.m_0c[0] = 0;
    }
}

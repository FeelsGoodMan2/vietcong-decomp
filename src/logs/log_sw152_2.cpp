// logs.dll: INP_* init, mouse update, control names.
#include <windows.h>
#include <string.h>
#include <wchar.h>

void LG(unsigned long lvl, char *fmt, ...); // 0x10138220
unsigned short *WTXT_Get(unsigned long id); // 0x10127f30
unsigned short *UNI_AnsiToUni(char *a, unsigned short *u); // 0x1013cb50
unsigned short *UNI_AnsiToUniBuf(char *a, unsigned long i); // 0x1013cc50

struct s_DIPropDw {
    unsigned long m_size;
    unsigned long m_headerSize;
    unsigned long m_obj;
    unsigned long m_how;
    unsigned long m_data;
};

struct s_DIMouseState {
    long m_x, m_y, m_z;
    unsigned char m_but[4];
};

struct s_INPdev {
    virtual long __stdcall QueryInterface(void *, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;          // +0x08
    virtual long __stdcall CreateDevice(const GUID &g, s_INPdev **d, void *outer) = 0; // +0x0c
    virtual long __stdcall v10() = 0;
    virtual long __stdcall v14() = 0;
    virtual long __stdcall SetProperty(unsigned long prop, s_DIPropDw *d) = 0; // +0x18
    virtual long __stdcall Acquire() = 0;                   // +0x1c
    virtual long __stdcall Unacquire() = 0;                 // +0x20
    virtual long __stdcall GetDeviceState(unsigned long size, void *data) = 0; // +0x24
    virtual long __stdcall GetDeviceData(unsigned long size, void *data, unsigned long *n, unsigned long fl) = 0; // +0x28
    virtual long __stdcall SetDataFormat(const void *f) = 0; // +0x2c
    virtual long __stdcall v30() = 0;
    virtual long __stdcall SetCooperativeLevel(HWND h, unsigned long fl) = 0; // +0x34
    virtual long __stdcall GetObjectInfo(void *info, unsigned long obj, unsigned long how) = 0; // +0x38
};

struct s_INPevent {
    unsigned long m_ofs;
    unsigned long m_data;
    unsigned long m_stamp;
    unsigned long m_seq;
    unsigned long m_app;
};

struct INP_Mouse {
    float m_px, m_py, m_pz;     // +0x00 accumulated position
    float m_x, m_y, m_z;        // +0x0c last movement
    float m_time[10];           // +0x18
    int m_down[10];             // +0x40
    int m_short[10];            // +0x68
    int m_long[10];             // +0x90
    int m_just[10];             // +0xb8
    int m_d4[10];               // +0xe0
};

struct INP_MouseProp {
    float m_minx, m_maxx;
    float m_miny, m_maxy;
    float m_minz, m_maxz;
    float m_sens;
};

struct s_INP_UniControl {
    unsigned char m_type;       // +0x00
    unsigned char m_type2;      // +0x01
    unsigned char m_idx;        // +0x02
    unsigned char m_idx2;       // +0x03
};

struct s_INPobjInfoW {
    unsigned long m_size;       // +0x00
    int _04[7];
    unsigned short m_name[260]; // +0x20
    int _228[6];
};

struct s_INPkeyText {
    unsigned long m_key;
    unsigned long m_id;
};

struct s_INPkeyChar {
    unsigned long m_key;
    char m_c;
};

extern HINSTANCE g_110c9cb4;
extern HWND g_110c9cb8;
extern s_INPdev *g_110c9cbc;    // keyboard
extern struct INP_Mouse g_110c9cc0;
extern long g_110c9dc8;
extern s_INPdev *g_110ca2d0;    // DirectInput
extern s_INPdev *g_110ca338;    // mouse
extern INP_MouseProp g_110ca340;
extern GUID g_110ca360;
extern GUID g_110cb880;
extern unsigned long g_110cb890;
extern s_INPevent g_110c9dd0[64];
extern const GUID g_10161050;   // GUID_SysKeyboard
extern const GUID g_10161060;   // GUID_SysMouse
extern const GUID g_10161168;   // IID_IDirectInput8W
extern const int g_10161364[];  // c_dfDIMouse
extern const int g_1016156c[];  // c_dfDIKeyboard
extern unsigned long g_10185070[];
extern char g_101850c0[][2];
extern s_INPkeyText g_10184eb8[];
extern s_INPkeyChar g_10184d38[];

extern "C" long __stdcall DirectInput8Create(HINSTANCE inst, unsigned long ver, const GUID &iid, void **out, void *outer); // 0x1014ffd0

static inline int InpRelease()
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

// FUNCTION: LOGS 0x10136040
int INP_Init(HWND wnd)
{
    g_110c9cb8 = wnd;
    InpRelease();
    LG(0xd, "INP_Init");
    g_110c9dc8 = DirectInput8Create(g_110c9cb4, 0x800, g_10161168, (void **)&g_110ca2d0, 0);
    if (g_110c9dc8 < 0)
        return 0;
    LG(3, "Dinput: %08X", g_110ca2d0);
    g_110cb880 = g_10161050;
    g_110c9cbc = 0;
    g_110ca338 = 0;
    g_110ca360 = g_10161060;
    g_110c9dc8 = g_110ca2d0->CreateDevice(g_110cb880, &g_110c9cbc, 0);
    if (g_110c9dc8 < 0)
        return 0;
    g_110c9dc8 = g_110ca2d0->CreateDevice(g_110ca360, &g_110ca338, 0);
    if (g_110c9dc8 < 0)
        return 0;
    g_110c9dc8 = g_110c9cbc->SetCooperativeLevel(wnd, 10);
    if (g_110c9dc8 < 0)
        return 0;
    g_110c9dc8 = g_110ca338->SetCooperativeLevel(wnd, 10);
    if (g_110c9dc8 < 0)
        return 0;
    g_110c9dc8 = g_110c9cbc->SetDataFormat(g_1016156c);
    g_110c9dc8 = g_110ca338->SetDataFormat(g_10161364);
    s_DIPropDw p;
    p.m_size = sizeof(p);
    p.m_headerSize = 16;
    p.m_obj = 0;
    p.m_how = 0;
    p.m_data = 0x40;
    g_110c9dc8 = g_110c9cbc->SetProperty(1, &p);
    g_110c9dc8 = g_110c9cbc->Acquire();
    p.m_size = sizeof(p);
    p.m_headerSize = 16;
    p.m_obj = 0;
    p.m_how = 0;
    p.m_data = 1;
    g_110c9dc8 = g_110ca338->SetProperty(2, &p);
    p.m_size = sizeof(p);
    p.m_headerSize = 16;
    p.m_obj = 0;
    p.m_how = 0;
    p.m_data = 0x40;
    g_110c9dc8 = g_110ca338->SetProperty(1, &p);
    g_110c9dc8 = g_110ca338->Acquire();
    LG(0xd, "INP_Init end");
    return 1;
}

// FUNCTION: LOGS 0x101365b0
void LOG_101365b0(float dt)
{
    s_DIMouseState st;
    g_110c9dc8 = g_110ca338->GetDeviceState(sizeof(st), &st);
    if (g_110c9dc8 == 0x8007001e || g_110c9dc8 == 0x8007000c) {
        g_110c9dc8 = g_110ca338->Acquire();
        if (g_110c9dc8 == 0x80070005) {
            g_110c9cc0.m_x = 0;
            g_110c9cc0.m_y = 0;
            g_110c9cc0.m_z = 0;
            memset(g_110c9cc0.m_down, 0, sizeof(g_110c9cc0.m_down));
            return;
        }
        g_110c9dc8 = g_110ca338->GetDeviceState(sizeof(st), &st);
    }
    g_110c9cc0.m_x = st.m_x * g_110ca340.m_sens;
    g_110c9cc0.m_y = st.m_y * g_110ca340.m_sens;
    g_110c9cc0.m_z = (float)st.m_z;
    g_110c9cc0.m_px += g_110c9cc0.m_x;
    g_110c9cc0.m_py += g_110c9cc0.m_y;
    g_110c9cc0.m_pz += g_110c9cc0.m_z;
    if (g_110ca340.m_maxx != g_110ca340.m_minx) {
        if (g_110c9cc0.m_px > g_110ca340.m_maxx)
            g_110c9cc0.m_px = g_110ca340.m_maxx;
        if (g_110c9cc0.m_px < g_110ca340.m_minx)
            g_110c9cc0.m_px = g_110ca340.m_minx;
    }
    if (g_110ca340.m_maxy != g_110ca340.m_miny) {
        if (g_110c9cc0.m_py > g_110ca340.m_maxy)
            g_110c9cc0.m_py = g_110ca340.m_maxy;
        if (g_110c9cc0.m_py < g_110ca340.m_miny)
            g_110c9cc0.m_py = g_110ca340.m_miny;
    }
    if (g_110ca340.m_maxz != g_110ca340.m_minz) {
        if (g_110c9cc0.m_pz > g_110ca340.m_maxz)
            g_110c9cc0.m_pz = g_110ca340.m_maxz;
        if (g_110c9cc0.m_pz < g_110ca340.m_minz)
            g_110c9cc0.m_pz = g_110ca340.m_minz;
    }
    unsigned int i;
    for (i = 0; i < 10; i++) {
        g_110c9cc0.m_just[i] = 0;
        g_110c9cc0.m_d4[i] = 0;
        g_110c9cc0.m_short[i] = 0;
        g_110c9cc0.m_long[i] = 0;
    }
    for (i = 0; i < g_110cb890; i++) {
        if (!(g_110c9dd0[i].m_data & 0xffffff80)) {
            unsigned long k = g_110c9dd0[i].m_ofs;
            if (k >= 0xc && k < 0x16) {
                g_110c9cc0.m_down[k - 0xc] = 0;
                g_110c9cc0.m_d4[k - 0xc] = 1;
                if (g_110c9cc0.m_time[k - 0xc] < 0.2f)
                    g_110c9cc0.m_short[k - 0xc] = 1;
            }
        }
    }
    g_110cb890 = 0x40;
    g_110c9dc8 = g_110ca338->GetDeviceData(sizeof(s_INPevent), g_110c9dd0, &g_110cb890, 0);
    if (g_110c9dc8 < 0) {
        g_110cb890 = 0;
        return;
    }
    for (i = 0; i < g_110cb890; i++) {
        if (g_110c9dd0[i].m_data & 0xffffff80) {
            unsigned long k = g_110c9dd0[i].m_ofs;
            if (k >= 0xc && k < 0x16) {
                g_110c9cc0.m_down[k - 0xc] = 1;
                g_110c9cc0.m_just[k - 0xc] = 1;
                g_110c9cc0.m_time[k - 0xc] = 0;
            }
        }
    }
    for (i = 0; i < 10; i++) {
        if (g_110c9cc0.m_down[i]) {
            g_110c9cc0.m_time[i] += dt;
            if (!(g_110c9cc0.m_time[i] < 0.2f))
                g_110c9cc0.m_long[i] = 1;
        }
    }
}

// STUB: LOGS 0x10136dd0 register allocation in the control type switch
int INP_UC_GetNameW(s_INP_UniControl *u, unsigned long i, unsigned short *out, unsigned long n)
{
    s_INPobjInfoW info;
    switch ((&u->m_type)[i]) {
    default:
        UNI_AnsiToUni("Unknown", out);
        return 0;
    case 2:
        switch ((&u->m_idx)[i]) {
        case 4:
            swprintf(out, UNI_AnsiToUniBuf("%s+", 0), WTXT_Get(0x1f91));
            return 1;
        case 5:
            swprintf(out, UNI_AnsiToUniBuf("%s-", 0), WTXT_Get(0x1f91));
            return 1;
        case 10:
            wcscpy(out, WTXT_Get(0x1f8e));
            return 1;
        case 11:
            wcscpy(out, WTXT_Get(0x1f8f));
            return 1;
        case 12:
            wcscpy(out, WTXT_Get(0x1f90));
            return 1;
        default:
            unsigned long obj = g_10185070[(&u->m_idx)[i]];
            memset(&info, 0, sizeof(info));
            info.m_size = sizeof(info);
            g_110c9dc8 = g_110ca338->GetObjectInfo(&info, obj, 1);
            if (n < 0x104)
                info.m_name[n] = 0;
            swprintf(out, UNI_AnsiToUniBuf("Mouse %S %S", 0), info.m_name, g_101850c0[(&u->m_idx)[i]]);
            return 1;
        }
    case 1: {
        int j;
        unsigned long id = 0;
        for (j = 0; g_10184eb8[j].m_key; j++) {
            if (g_10184eb8[j].m_key == (&u->m_idx)[i]) {
                id = g_10184eb8[j].m_id;
                break;
            }
        }
        if (!id) {
            for (j = 0; g_10184d38[j].m_key; j++)
                if (g_10184d38[j].m_key == (&u->m_idx)[i])
                    break;
            if (g_10184d38[j].m_c) {
                swprintf(out, UNI_AnsiToUniBuf("%C", 0), g_10184d38[j].m_c);
                return 1;
            }
        } else {
            wcscpy(out, WTXT_Get(id));
            return 1;
        }
        memset(&info, 0, sizeof(info));
        info.m_size = sizeof(info);
        memset(info.m_name, 0, 0x104);
        g_110c9dc8 = g_110c9cbc->GetObjectInfo(&info, (&u->m_idx)[i], 1);
        if (n < 0x104)
            info.m_name[n] = 0;
        wcscpy(out, info.m_name);
        return 1;
    }
    case 0:
        wcscpy(out, WTXT_Get(0x1b80));
        return 0;
    }
}

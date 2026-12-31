// Swarm 55: server creation page notify handler.
#include <windows.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_RegSetStr(HKEY k, const char *n, const char *s);   // 0x10023750
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
LONG GAM_RegClose(HKEY h);                          // 0x10023940
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10

struct s_GAM_opts {
    int v[0x72];
};
int GAM_SaveServerOpts(s_GAM_opts *o);              // 0x100f9d50

extern HANDLE g_1077774c;
extern s_GAM_opts g_1071bd08;
extern char g_1071c228[];
extern char g_1071c788[];
extern char *g_1071cb9c;
extern char *g_1071cba0;
extern void *g_1071cba4;
extern int g_1071cbac;

class c_GAM_wnd {
public:
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    void SetHidden(int on);                         // 0x10002940
    void SetFlag20(int on);                         // 0x10002a00
    int GetText(char *buf, unsigned int n);         // 0x1000c450

    int _00[0x41];
    unsigned int m_104;             // +0x104
};

class c_GAM_bitmap {
public:
    c_GAM_bitmap(char *name);                       // 0x100055c0
    void Release();                                 // 0x100054f0

    int _00[8];
};

struct s_GUI_bmpSet {
    int m_00;
    c_GAM_bitmap *m_04;
    int m_08, m_0c, m_10;
};

class c_GAM_pic {
public:
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170
};

class c_GAM_srvEdit {
public:
    void ReadTexts();                               // 0x100fbea0
};

class c_GAM_srvGrid {
public:
    void GetRows(void **out, unsigned int *cnt);    // 0x100ff0c0
    void SaveList();                                // 0x100ff3b0
};

struct s_GAM_label {
    int m_00;
    char *m_04;
};

struct s_GAM_start {
    char *m_00;
    char *m_04;
    char *m_08;
    int m_0c;
    void *m_10;
    void *m_14;
    unsigned int m_18;
    int m_1c;
};

class c_GAM_srvPage14 {
public:
    int Notify(c_GAM_wnd *a, unsigned int msg, int c, int d);
    int SendQ(int msg, int a, int b);               // 0x100027c0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    void SetLabel(s_GAM_label *a);                  // 0x10101220
    int Save();                                     // 0x10101540

    int _00[0x14];
    int m_50;                       // +0x50
    int _54[0x2a];
    c_GAM_wnd *m_fc;                // +0xfc
    c_GAM_pic *m_100;               // +0x100
    int _104;
    c_GAM_wnd *m_108;               // +0x108
    c_GAM_wnd *m_10c;               // +0x10c
    c_GAM_wnd *m_110;               // +0x110
    int _114[0x28];
    c_GAM_srvGrid *m_1b4;           // +0x1b4
    int m_1b8;                      // +0x1b8
    int m_1bc;                      // +0x1bc
    c_GAM_srvEdit *m_1c0;           // +0x1c0
    c_GAM_wnd *m_1c4;               // +0x1c4
    int _1c8;
    s_GAM_start *m_1cc;             // +0x1cc
    s_GAM_opts m_1d0;               // +0x1d0
};

static __forceinline char *SrvOptsName()
{
    if (!g_1071cbac)
        return 0;
    return g_1071c228;
}

// FUNCTION: GAME 0x10101810
int c_GAM_srvPage14::Notify(c_GAM_wnd *a, unsigned int msg, int c, int d)
{
    int res = 1;
    switch (msg) {
    case 0x802:
        if (a == m_fc) {
            if (d) {
                if (m_110)
                    m_110->SetHidden(1);
                m_108->SetHidden(1);
            } else {
                if (m_110)
                    m_110->SetHidden(0);
                m_108->SetHidden(0);
            }
        }
        break;
    case 0x301:
        switch (c) {
        case 2:
            m_1c4->SetFlag20(1);
            ((c_GAM_wnd *)m_1c0)->SetFlag20(0);
            ((c_GAM_wnd *)m_1b4)->SetFlag20(0);
            break;
        case 1:
            m_1c4->SetFlag20(0);
            ((c_GAM_wnd *)m_1c0)->SetFlag20(1);
            ((c_GAM_wnd *)m_1b4)->SetFlag20(0);
            break;
        case 0:
            m_1c4->SetFlag20(0);
            ((c_GAM_wnd *)m_1c0)->SetFlag20(0);
            ((c_GAM_wnd *)m_1b4)->SetFlag20(1);
            break;
        }
        m_1bc = c;
        break;
    case 0x101: {
        if (a == m_10c) {
            ClrFlagBits(0x20);
            SendQ(0x6604, 0, 0);
            if (!m_1b8 && g_1071cb9c) {
                HeapFree(g_1077774c, 0, g_1071cb9c);
                g_1071cb9c = 0;
            }
        }
        if (a == m_108) {
            unsigned int n = m_fc->m_104;
            if (!n)
                return 0;
            if (g_1071cb9c) {
                HeapFree(g_1077774c, 0, g_1071cb9c);
                g_1071cb9c = 0;
            }
            g_1071cb9c = (char *)HeapAlloc(g_1077774c, 0, n + 1);
            m_fc->GetText(g_1071cb9c, n + 1);
            m_1c0->ReadTexts();
            g_1071bd08 = m_1d0;
            GAM_SaveServerOpts(&g_1071bd08);
            s_GAM_start *s = (s_GAM_start *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_start));
            GAM_ZeroMem(s, sizeof(s_GAM_start));
            s->m_04 = g_1071cb9c;
            s->m_00 = SrvOptsName();
            s->m_08 = 0;
            s_GAM_opts opts;
            if (g_1071cbac)
                opts = g_1071bd08;
            char *pw = (char *)&opts.v[12];
            if (pw && *pw) {
                if (g_1071cba0) {
                    HeapFree(g_1077774c, 0, g_1071cba0);
                    g_1071cba0 = 0;
                }
                g_1071cba0 = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(pw) + 1);
                GAM_StrCpy(g_1071cba0, pw);
                s->m_08 = g_1071cba0;
            }
            s->m_10 = g_1071cba4;
            m_1b4->GetRows(&s->m_14, &s->m_18);
            m_1b4->SaveList();
            GAM_GetRegistryPath(g_1071c788, "Multiplayer");
            HKEY k = GAM_RegCreate(g_1071c788);
            if (k) {
                GAM_RegSetStr(k, "GameName", g_1071cb9c);
                GAM_RegClose(k);
            }
            if (!m_1b8) {
                if (opts.v[4]) {
                    s->m_0c = 4;
                    s->m_1c = 1;
                } else {
                    s->m_0c = 3;
                    s->m_1c = 1;
                }
            } else
                s->m_0c = m_1b8;
            SendQ(0x6605, (int)s, 0);
            m_1cc = s;
        }
        if (a == m_110) {
            unsigned int n = m_fc->m_104;
            if (!n)
                return 1;
            if (g_1071cb9c) {
                HeapFree(g_1077774c, 0, g_1071cb9c);
                g_1071cb9c = 0;
            }
            g_1071cb9c = (char *)HeapAlloc(g_1077774c, 0, n + 1);
            m_fc->GetText(g_1071cb9c, n + 1);
            GAM_GetRegistryPath(g_1071c788, "Multiplayer");
            HKEY k = GAM_RegCreate(g_1071c788);
            if (k) {
                GAM_RegSetStr(k, "GameName", g_1071cb9c);
                GAM_RegClose(k);
            }
            m_1c0->ReadTexts();
            g_1071bd08 = m_1d0;
            GAM_SaveServerOpts(&g_1071bd08);
            m_1b4->SaveList();
            Save();
        }
        break;
    }
    case 0x6610: {
        c_GAM_bitmap *bmp = new c_GAM_bitmap(((s_GAM_label *)c)->m_04);
        s_GUI_bmpSet t;
        t.m_00 = m_50;
        t.m_08 = 4;
        t.m_04 = bmp;
        m_100->SetBitmap(&t);
        bmp->Release();
        break;
    }
    default:
        res = 0;
        break;
    case 0x6612:
        if (a == (c_GAM_wnd *)m_1b4) {
            if (c) {
                if (m_110)
                    m_110->ClrFlagBits(0x40);
                m_108->ClrFlagBits(0x40);
            } else {
                if (m_110)
                    m_110->SetFlagBits(0x40);
                m_108->SetFlagBits(0x40);
            }
        }
        break;
    case 0x6611:
        SetLabel((s_GAM_label *)c);
        break;
    }
    return res;
}

#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

class c_Vector3 {
public:
    float x, y, z;
};
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
#include <io.h>

extern HANDLE g_1077774c;
struct s_NOD;
struct s_SNDS_SoundCapability;
struct s_SNDS_SoundCapabilityExt;
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) int SNDS_TestSoundCapabilities(HWND w, s_SNDS_SoundCapability *a, s_SNDS_SoundCapabilityExt *b);
__declspec(dllimport) int SNDS_Mixer_GetExtControl(unsigned long id, unsigned long *v);
__declspec(dllimport) int SNDS_Player_RenderFrame(unsigned long id);
__declspec(dllimport) unsigned int NET_GetHostInfo_Int(void *list, void *host, char *key, int id, int *v);
__declspec(dllimport) unsigned int NET_GetHostInfo_String(void *list, void *host, char *key, char *def, char *out, unsigned long *len);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

struct s_GAM_edSet { int m_0; int m_4, m_8, m_c; char **m_10; };
class c_GAM_nameSets {
public:
    int Remove(char *name);                         // 0x100a5210
    int AddName(char *name);                        // 0x100a4e70
    int Num()
    {
        for (int i = 0; i < m_884; i++)
            if (m_88c[i].m_0 == m_404)
                return m_88c[i].m_c;
        return 0;
    }
    char *Name(int n)
    {
        for (int i = 0; i < m_884; i++)
            if (m_88c[i].m_0 == m_404) {
                if (n < m_88c[i].m_c)
                    return m_88c[i].m_10[n];
                return 0;
            }
        return 0;
    }
    int m_0;
    char m_4[0x400];
    int m_404;
    int _408[287];
    int m_884;
    int m_888;
    s_GAM_edSet *m_88c;
};
extern c_GAM_nameSets *g_10551704;

// FUNCTION: GAME 0x100a6d30
BOOL CALLBACK GAM_NameSetDlg(HWND w, UINT msg, WPARAM wp, LPARAM lp)
{
    char buf[1024];
    int i, n;
    switch (msg) {
    case 0x4de:
        SendDlgItemMessage(w, 0x3ec, LB_RESETCONTENT, 0, 0);
        n = g_10551704->Num();
        for (i = 0; i < n; i++)
            SendDlgItemMessage(w, 0x3ec, LB_ADDSTRING, 0, (LPARAM)g_10551704->Name(i));
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x400:
            n = SendDlgItemMessage(w, 0x3ec, LB_GETCOUNT, 0, 0);
            for (i = 0; i < n; i++)
                if (SendDlgItemMessage(w, 0x3ec, LB_GETSEL, i, 0) > 0) {
                    SendDlgItemMessage(w, 0x3ec, LB_GETTEXT, i, (LPARAM)buf);
                    g_10551704->Remove(buf);
                    SendDlgItemMessage(w, 0x3ec, LB_DELETESTRING, i, 0);
                    i--;
                    n--;
                }
            break;
        case 0x3ff:
            n = SendDlgItemMessage(w, 0x3ed, LB_GETCOUNT, 0, 0);
            for (i = 0; i < n; i++)
                if (SendDlgItemMessage(w, 0x3ed, LB_GETSEL, i, 0) > 0) {
                    SendDlgItemMessage(w, 0x3ed, LB_GETTEXT, i, (LPARAM)buf);
                    if (SendDlgItemMessage(w, 0x3ec, LB_FINDSTRINGEXACT, 0, (LPARAM)buf) == -1) {
                        g_10551704->AddName(buf);
                        SendDlgItemMessage(w, 0x3ec, LB_ADDSTRING, 0, (LPARAM)buf);
                    }
                }
            break;
        }
        break;
    case WM_INITDIALOG: {
        _finddata_t fd;
        g_10551704 = (c_GAM_nameSets *)lp;
        sprintf(buf, "%s\\%s", g_10551704->m_4, "*.bes");
        long h = _findfirst(buf, &fd);
        if (h != -1) {
            do {
                if (fd.name[0] != '.' && 0 == (fd.attrib & _A_SUBDIR))
                    SendDlgItemMessage(w, 0x3ed, LB_ADDSTRING, 0, (LPARAM)fd.name);
            } while (_findnext(h, &fd) != -1);
            _findclose(h);
        }
        n = g_10551704->Num();
        for (i = 0; i < n; i++)
            SendDlgItemMessage(w, 0x3ec, LB_ADDSTRING, 0, (LPARAM)g_10551704->Name(i));
        break;
    }
    }
    return FALSE;
}

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
struct s_GUI_slideInfo { float m_0, m_4, m_8, m_c; int m_10; };
class c_GUI_scroll { public: int SetSlide(s_GUI_slideInfo *s); }; // 0x10014b60
class c_GAM_nodeEx {
public:
    void SetMode(unsigned int v);                   // 0x1000a700
    void Show(unsigned int f);                      // 0x100018f0
    void Hide(unsigned int f);                      // 0x10001950
};
class c_GAM_comboQ {
public:
    unsigned int Count();                           // 0x1000b420
    int GetData(int i);                             // 0x1000b400
    void SetSel(int i, int f);                      // 0x1000b440
};
struct s_GAM_sndOpt {
    unsigned int m_0, m_4, m_8, m_c;
    int m_10, m_14;
    unsigned int m_18;
    int m_1c;
    unsigned int m_20;
    int _24;
    int m_28, m_2c, m_30, m_34;
};
class c_GAM_drv15 {
public:
    V16(A) V4(B) V4(C)
    virtual HWND GetWnd();                          // 0x60
};
extern c_GAM_drv15 *g_1077748c;
extern int g_1071cc0c;
class c_GAM_sndPage {
public:
    void Refresh();                                 // 0x1010e5d0
    void Fill(s_GAM_sndOpt *o);                     // 0x1010e6f0
    int _000[83];
    c_GAM_nodeEx *m_14c, *m_150;
    int _154[15];
    c_GAM_comboQ *m_190, *m_194;
    c_GUI_scroll *m_198, *m_19c, *m_1a0, *m_1a4, *m_1a8, *m_1ac;
    c_GAM_nodeEx *m_1b0, *m_1b4, *m_1b8, *m_1bc, *m_1c0, *m_1c4;
};

// FUNCTION: GAME 0x1010e6f0
void c_GAM_sndPage::Fill(s_GAM_sndOpt *o)
{
    int caps[8];
    if (SNDS_TestSoundCapabilities(g_1077748c->GetWnd(), (s_SNDS_SoundCapability *)caps, 0)) {
        s_GUI_slideInfo s;
        unsigned long i;
        GAM_ZeroMem(&s, sizeof(s));
        s.m_8 = (float)o->m_c;
        s.m_4 = 5.0f;
        s.m_0 = 0;
        s.m_10 = 1;
        s.m_c = 1.0f;
        m_198->SetSlide(&s);
        s.m_8 = (float)o->m_0;
        s.m_4 = 100.0f;
        s.m_10 = 1;
        s.m_0 = 10.0f;
        s.m_c = 0;
        m_19c->SetSlide(&s);
        s.m_8 = (float)o->m_4;
        m_1a0->SetSlide(&s);
        s.m_8 = (float)o->m_8;
        m_1a4->SetSlide(&s);
        s.m_8 = (float)o->m_18;
        s.m_0 = 45.0f;
        m_1a8->SetSlide(&s);
        s.m_0 = 5.0f;
        s.m_8 = (float)o->m_20;
        m_1ac->SetSlide(&s);
        if (o->m_14) {
            m_1b0->SetMode(1);
            m_14c->Show(0x20);
            m_150->Hide(0x20);
        } else {
            m_1b0->SetMode(0);
            m_14c->Hide(0x20);
            m_150->Show(0x20);
        }
        if (o->m_2c)
            m_1b8->SetMode(1);
        else
            m_1b8->SetMode(0);
        if (!caps[0])
            m_1b8->Show(0x40);
        if (o->m_28)
            m_1b4->SetMode(1);
        else
            m_1b4->SetMode(0);
        if (o->m_30)
            m_1bc->SetMode(1);
        else
            m_1bc->SetMode(0);
        if (o->m_34)
            m_1c0->SetMode(1);
        else
            m_1c0->SetMode(0);
        if (!SNDS_Mixer_GetExtControl(1, &i))
            m_1c4->Show(0x40);
        if (o->m_1c)
            m_1c4->SetMode(1);
        else
            m_1c4->SetMode(0);
        for (i = 0; i < m_190->Count(); i++)
            if (m_190->GetData(i) == o->m_10) {
                m_190->SetSel(i, 1);
                break;
            }
        for (i = 0; i < m_194->Count(); i++)
            if (m_194->GetData(i) == g_1071cc0c) {
                m_194->SetSel(i, 1);
                break;
            }
        Refresh();
    }
}

int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
class c_GAM_wndText { public: void SetTextW(const unsigned short *s); }; // 0x10002c40
extern int g_1071c0d0, g_1071c11c, g_1071bb64;
extern unsigned int g_1071c784;
extern char g_1071c124[], g_1071c57c[], *g_1071cba0;
class c_GAM_joinDlg {
public:
    int OnHost(int msg, int a, int b, void *host);  // 0x10103d60
    void Done(int a, int b);                        // 0x10104200
    int _000[63];
    c_GAM_wndText *m_fc;
    int _100[22];
    void *m_158;
    int m_15c;
    int m_160;
    void *m_164;
};

// FUNCTION: GAME 0x10103d60
int c_GAM_joinDlg::OnHost(int msg, int a, int b, void *host)
{
    int v;
    int pass;
    int ver;
    int maxPl;
    int game;
    int numPl;
    char name[300];
    unsigned short text[300];
    switch (msg) {
    case 1: {
        void *list = m_158;
        NET_GetHostInfo_Int(list, host, "hostport", 0x1531, &v);
        if (v != g_1071c0d0)
            break;
        v = 200;
        NET_GetHostInfo_String(list, host, "hostname", "??", name, (unsigned long *)&v);
        GAM_StrCpy(g_1071c124, name);
        v = 200;
        NET_GetHostInfo_Int(list, host, "gamever", 0, &game);
        if (game != g_1071c11c) {
            NET_GetHostInfo_Int(list, host, "uver", 0x60, &ver);
            GAM_WSprintf(text, L"%s\n%s: %d.%02d\n %s: %d.%02d", WTXT_Get(0x180b), WTXT_Get(0x180f), g_1071c784 / 100, g_1071c784 % 100,
                         WTXT_Get(0x1810), ver / 100, ver % 100);
            m_fc->SetTextW(text);
            m_15c = 6;
            Done(1, 0);
            return 1;
        }
        NET_GetHostInfo_Int(list, host, "maxplayers", 0, &maxPl);
        unsigned int e = NET_GetHostInfo_Int(list, host, "numplayers", 0, &numPl);
        if ((e != 0 && e != 0x10b && e != 10) || numPl >= maxPl) {
            m_fc->SetTextW(WTXT_Get(0x180e));
            m_15c = 6;
            Done(1, 0);
            return 1;
        }
        m_164 = host;
        pass = 0;
        if (!NET_GetHostInfo_Int(list, host, "password", 0, &pass) && pass && !g_1071c57c[0]) {
            SNDS_PlaySound(g_1071bb64, 0x1f6, 0, 0, 0, 0, 0, 0);
            SNDS_Player_RenderFrame(g_1071bb64);
            m_fc->SetTextW(WTXT_Get(0x1811));
            m_15c = 8;
            Done(1, 1);
            return 1;
        }
        if (g_1071cba0) {
            HeapFree(g_1077774c, 0, g_1071cba0);
            g_1071cba0 = NULL;
        }
        if (g_1071c57c[0]) {
            g_1071cba0 = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(g_1071c57c) + 1);
            GAM_StrCpy(g_1071cba0, g_1071c57c);
        }
        m_15c = 5;
        break;
    }
    case 10:
        break;
    default:
        return 0;
    }
    return 1;
}

#define NS_GROW 10
#define NS_FREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

// FUNCTION: GAME 0x100a4e70
int c_GAM_nameSets::AddName(char *name)
{
    if (name) {
        int i, j, n, l;
        char *s;
        for (i = 0; i < m_884; i++)
            if (m_88c[i].m_0 == m_404) {
                for (j = 0; j < m_88c[i].m_c; j++)
                    if (!stricmp(name, m_88c[i].m_10[j]))
                        return 0;
                if (m_88c[i].m_c + 1 >= m_88c[i].m_8) {
                    n = m_88c[i].m_8 + NS_GROW;
                    char **a = (char **)HeapAlloc(g_1077774c, 0, n * sizeof(char *));
                    if (!a)
                        return -2;
                    if (m_88c[i].m_c > 0) {
                        for (j = 0; j < m_88c[i].m_c; j++)
                            a[j] = m_88c[i].m_10[j];
                        NS_FREE(m_88c[i].m_10);
                    }
                    m_88c[i].m_10 = a;
                    m_88c[i].m_8 = n;
                }
                l = strlen(name) + 1;
                if (l < 2)
                    return -3;
                s = (char *)HeapAlloc(g_1077774c, 0, l);
                if (!s)
                    return -2;
                strcpy(s, name);
                m_88c[i].m_10[m_88c[i].m_c] = s;
                m_88c[i].m_c++;
                m_0 = 1;
                return 0;
            }
        if (m_884 + 1 >= m_888) {
            n = m_888 + NS_GROW;
            s_GAM_edSet *a = (s_GAM_edSet *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_edSet));
            if (!a)
                return -2;
            if (m_888 > 0) {
                for (j = 0; j < m_884; j++)
                    a[j] = m_88c[j];
                NS_FREE(m_88c);
            }
            m_88c = a;
            m_888 = n;
        }
        char **t = (char **)HeapAlloc(g_1077774c, 0, NS_GROW * sizeof(char *));
        if (!t)
            return -2;
        l = strlen(name) + 1;
        if (l < 2) {
            HeapFree(g_1077774c, 0, t);
            return -3;
        }
        s = (char *)HeapAlloc(g_1077774c, 0, l);
        if (!s) {
            HeapFree(g_1077774c, 0, t);
            return -2;
        }
        strcpy(s, name);
        t[0] = s;
        m_88c[m_884].m_0 = m_404;
        m_88c[m_884].m_4 = 0;
        m_88c[m_884].m_8 = NS_GROW;
        m_88c[m_884].m_c = 1;
        m_88c[m_884].m_10 = t;
        m_884++;
        m_0 = 1;
    }
    return 0;
}

// Mixed functions, part 11: server damage, shadow shutdown, menu music release, tokenizer, news text.
#include <windows.h>
#include <string.h>

extern HANDLE g_heap;
__declspec(dllimport) void COM_message(char *fmt, ...);

struct s_GAM_plInfo11 {
    int _00[2];
    float m_hp;
    int _0c;
    float m_maxHp;
};
class c_GAM_pl11 {
public:
    int IsDead();                                   // 0x1018cc80
    void SetHp(float hp, int by, int a, float t, int b); // 0x10188e70

    int _00[0xb4];
    s_GAM_plInfo11 *m_2d0;
    int _2d4[0x262];
    int m_c5c;
};
void GAM_SendKill(int id, int by, int how);         // 0x10162460

class c_GNET_player {
public:
    void SRV_DoDamage(float dmg, int by, int how, int b, int kill); // 0x101631a0

    int m_00;
    int _04[3];
    int m_10;
    int _14[3];
    int m_20;
    int _24[0x34];
    c_GAM_pl11 *m_f4;
    int _f8[0xb8b];
    float m_2f24;
    int _2f28[0x30];
    int m_2fe8;
    int _2fec[0xf];
    float m_3028;
    float m_302c;
};

// FUNCTION: GAME 0x101631a0
void c_GNET_player::SRV_DoDamage(float dmg, int by, int how, int b, int kill)
{
    float hp;
    c_GAM_pl11 *p = m_f4;
    if (!p) {
        COM_message("c_GNET_player::SRV_DoDamage() error");
        return;
    }
    int alive = !p->IsDead();
    if (dmg > 1000.0f) {
        hp = p->m_2d0->m_maxHp * -2.0f;
        if (dmg == 999999.0f)
            how = 0xc9;
    } else
        hp = p->m_2d0->m_hp - dmg;
    if (p->m_2d0->m_hp > 0.0f && hp <= 0.0f) {
        GAM_SendKill(m_00, by, how);
        m_2fe8 = m_00;
        m_302c = 3.402823466e+38f;
        m_3028 = -3.0f;
    }
    if (kill && hp <= 0.0f)
        hp = -p->m_2d0->m_maxHp - 1.0f;
    if (how == 0xff)
        p->SetHp(hp, by, 0, -1.0f, b);
    else
        p->SetHp(hp, 0, 0, -1.0f, b);
    if (p->IsDead()) {
        if (alive) {
            m_2f24 = 0.001f;
            p->m_c5c = by;
        }
        if (m_10 == 4)
            m_20 = 6;
    }
}

struct s_NOD;
struct s_ED_cmd {
    int _00;
    s_ED_cmd *m_next;
};
class c_GAM_selSet {
public:
    void Clear();                                   // 0x1004b030
};
__declspec(dllimport) void COM_SHM_Release();
__declspec(dllimport) void COM_WpsClear();
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
unsigned __int64 GAM_Ticks();                       // 0x10059360
extern char g_1080d488[256];
extern unsigned int g_1054eee8;
extern s_ED_cmd *g_1054ef00;
extern s_ED_cmd *g_1054eef8;
extern s_ED_cmd *g_1054eefc;
extern c_GAM_selSet g_1022fc70;
// GLOBAL: GAME 0x1054eef0
unsigned __int64 g_1054eef0;
// GLOBAL: GAME 0x106ab3cc
s_NOD *g_106ab3cc[0xe6];

// FUNCTION: GAME 0x1004d790
void GAM_EditorRelease()
{
    s_ED_cmd *e;
    s_ED_cmd *n;
    g_1080d488[0] = 0;
    COM_SHM_Release();
    g_1054eee8 = (g_1054eee8 & ~2) | 1;
    g_1054eef0 = GAM_Ticks();
    for (e = g_1054ef00; e; e = n) {
        n = e->m_next;
        if (e)
            HeapFree(g_heap, 0, e);
    }
    for (e = g_1054eef8; e; e = n) {
        n = e->m_next;
        if (e)
            HeapFree(g_heap, 0, e);
    }
    g_1054eef8 = 0;
    g_1054eefc = 0;
    g_1054ef00 = 0;
    g_1022fc70.Clear();
    COM_WpsClear();
    for (unsigned int i = 0; i < 0xe6; i++) {
        if (g_106ab3cc[i]) {
            BES_ReleaseNOD(g_106ab3cc[i]);
            g_106ab3cc[i] = 0;
        }
    }
}

class c_GAM_ref11 {
public:
    void Release();                                 // 0x100018a0
};
void GAM_MusicPause(int resume);                    // 0x100e3c60
// GLOBAL: GAME 0x1071cba0
char *g_1071cba0;
// GLOBAL: GAME 0x1071cb9c
char *g_1071cb9c;

class c_GAM_mpMenu {
public:
    void Free();                                    // 0x100ee5a0
    int _00[2];
    c_GAM_ref11 *m_08;
    c_GAM_ref11 *m_0c;
    c_GAM_ref11 *m_10;
    c_GAM_ref11 *m_14;
    c_GAM_ref11 *m_18;
};

// FUNCTION: GAME 0x100ee5a0
void c_GAM_mpMenu::Free()
{
    GAM_MusicPause(1);
    if (m_14)
        m_14->Release();
    if (m_08)
        m_08->Release();
    if (m_0c)
        m_0c->Release();
    if (m_18)
        m_18->Release();
    if (m_10)
        m_10->Release();
    if (g_1071cba0) {
        HeapFree(g_heap, 0, g_1071cba0);
        g_1071cba0 = 0;
    }
    if (g_1071cb9c) {
        HeapFree(g_heap, 0, g_1071cb9c);
        g_1071cb9c = 0;
    }
}

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
int GAM_FtoI(float f);                              // 0x10023d80
void GAM_RegPath(char *dst, char *key);             // 0x10128c10
HKEY GAM_RegOpen(char *path);                       // 0x10023910
int GAM_RegSize(HKEY k, const char *name, DWORD *len); // 0x10023710
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len); // 0x100238a0
LONG GAM_RegClose(HKEY h);                          // 0x10023940
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_WcsToStr(char *dst, const unsigned short *src); // 0x100239f0
// GLOBAL: GAME 0x1071bb58
int g_1071bb58;
// GLOBAL: GAME 0x1071bbb0
float g_1071bbb0;
// GLOBAL: GAME 0x1071c88c
int g_1071c88c;
// GLOBAL: GAME 0x1071c788
char g_1071c788[0x104];
// GLOBAL: GAME 0x1071bc00
int g_1071bc00;

// FUNCTION: GAME 0x100ee1f0
void GAM_MpMenuInit()
{
    DWORD n;
    g_1071cb9c = 0;
    g_1071cba0 = 0;
    g_1071c88c = g_1071bb58 / 4;
    g_1071bc00 = GAM_FtoI((unsigned int)g_1071c88c * g_1071bbb0 * 0.625f);
    GAM_RegPath(g_1071c788, "Multiplayer");
    HKEY k = GAM_RegOpen(g_1071c788);
    if (k) {
        if (!GAM_RegSize(k, "GameName", &n)) {
            g_1071cb9c = (char *)HeapAlloc(g_heap, 0, n);
            GAM_RegQuery(k, "GameName", (BYTE *)g_1071cb9c, n);
        }
        GAM_RegClose(k);
    }
    if (!g_1071cb9c) {
        g_1071cb9c = (char *)HeapAlloc(g_heap, 0, GAM_wcslen(WTXT_Get(0x17cb)) + 1);
        GAM_WcsToStr(g_1071cb9c, WTXT_Get(0x17cb));
    }
}

int GAM_StrLen(const char *s);                      // 0x10023340

// FUNCTION: GAME 0x100ea2a0
int GAM_GetToken(char *dst, char *src, char open, char close, char *skip)
{
    unsigned int k = 0;
    int found = 0;
    unsigned int i = 0;
    if (!dst || !src)
        return 0;
    unsigned int n = GAM_StrLen(src) + 1;
    unsigned int m = GAM_StrLen(skip);
    while (src[i] != open && i < n)
        i++;
    if (i != n) {
        i++;
        while (src[i] != close && i <= n) {
            if (skip) {
                found = 0;
                for (unsigned int j = 0; j < m; j++) {
                    if (src[i] == skip[j]) {
                        found = 1;
                        break;
                    }
                }
            }
            if (!found)
                dst[k++] = src[i];
            i++;
        }
    }
    dst[k] = 0;
    if (i == n)
        return 0;
    return i + 1;
}

class c_GAM_1071bbe8 {
public:
    void Func_100e6e10(int a);                      // 0x100e6e10
};
extern c_GAM_1071bbe8 *g_1071bbe8;
class c_GAM_font11 {
public:
    int Acquire();                                  // 0x100054e0
};
struct s_GAM_line11 {
    int _00[3];
    int m_0c;
};
struct s_GAM_lines11 {
    s_GAM_line11 *Get(unsigned int i)
    {
        if (i >= m_num)
            return 0;
        return m_arr[i];
    }
    int _00[2];
    s_GAM_line11 **m_arr;
    int _0c;
    unsigned int m_num;
};
void GAM_ExpandText(char *dst, char *src);          // 0x100ea1a0

class c_GAM_newsView {
public:
    int SetText(char *s, int a);                    // 0x100e7f90
    void AddLine(char *s);                          // 0x100e9050
    void Layout(s_GAM_lines11 *l, int a);           // 0x100e8f40

    int _00[2];
    int m_08;
    int _0c;
    c_GAM_font11 *m_10;
    c_GAM_font11 *m_14;
    int _18[17];
    s_GAM_lines11 *m_5c;
    int _60[26];
    int m_c8;
    int _cc;
    int m_d0;
    int m_d4;
    int m_d8;
};

// FUNCTION: GAME 0x100e7f90
int c_GAM_newsView::SetText(char *s, int a)
{
    char line[0x400];
    char out[0x400];
    if (!m_08)
        return 0;
    unsigned int n = 0;
    for (unsigned int j = 0; s[j]; j++)
        if (s[j] == '\r')
            n++;
    for (unsigned int i = 0; i < n; i++) {
        int k = 0;
        while (s[k] != '\r' && s[k]) {
            line[k] = s[k];
            k++;
        }
        line[k] = 0;
        if (s[k] == '\r')
            k++;
        if (s[k] == '\n')
            k++;
        GAM_ExpandText(out, line);
        AddLine(out);
        s += k;
    }
    if (!m_10)
        return 0;
    if (!m_14) {
        m_14 = m_10;
        m_10->Acquire();
    }
    Layout(m_5c, 1);
    int id = m_5c->Get(0)->m_0c;
    m_c8 = 1;
    m_d8 = id;
    m_d0 = 0;
    m_d4 = 0;
    g_1071bbe8->Func_100e6e10(0);
    return 1;
}

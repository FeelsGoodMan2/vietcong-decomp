// Swarm 14, part 6: grass objects, rain cache, score order, graphics dialog, controls file, favourites.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
extern HANDLE g_1077774c;
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode, int a);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
void *GAM_101d5acf(unsigned int size);              // 0x101d5acf
void GAM_101d59e6(void *p);                         // 0x101d59e6

// ---- grass
struct s_GAM_grsA { int _00[0x1a]; s_GAM_grsA *m_next; };
struct s_GAM_grsB { int _00[0x19]; s_GAM_grsB *m_next; };
struct s_GAM_grs {
    c_Vector3 m_0;
    float m_c;
    s_GAM_grsA *m_10; int m_14;
    s_GAM_grsA *m_18; int m_1c;
    s_GAM_grsB *m_20; int m_24;
    s_GAM_grsB *m_28; int m_2c;
};
int GAM_100a8270(s_GAM_grsA *d, c_Vector3 *p, float r, int n, int b);        // 0x100a8270
int GAM_100a9a80(s_GAM_grsA *d, c_Vector3 *p, float r, int n, int a, int b); // 0x100a9a80
int GAM_100abb20(s_GAM_grsB *d, c_Vector3 *p, float r, int a, int b);        // 0x100abb20
int GAM_100adcd0(s_GAM_grsB *d, c_Vector3 *p, float r, int a, int b);        // 0x100adcd0
inline float GAM_RndTo(float f) { return f * ((rand() % 1001) * 0.001f); }
#define FREELIST(T, L) while (L) { T *k = L; L = k->m_next; GAM_101d59e6(k); }

// FUNCTION: GAME 0x100afd40
int GAM_GrsInit(s_GAM_grs *s, c_Vector3 *p, float r, unsigned int na, unsigned int nb, unsigned int nc, unsigned int nd,
                int a, float t, int b)
{
    unsigned int i;
    s->m_0 = *p;
    s->m_c = t < 0.001f ? 100000.0f : t;
    s->m_10 = NULL;
    s->m_14 = 0;
    for (i = 0; i < na; i++) {
        s_GAM_grsA *d = (s_GAM_grsA *)GAM_101d5acf(sizeof(s_GAM_grsA));
        if (!d)
            break;
        d->m_next = s->m_10;
        s->m_10 = d;
        if (GAM_100a8270(d, p, r, (int)(GAM_RndTo(6.0f) + 0.5f), b))
            break;
        s->m_14++;
    }
    if (i < na) {
        FREELIST(s_GAM_grsA, s->m_10)
        return -1;
    }
    s->m_18 = NULL;
    s->m_1c = 0;
    for (i = 0; i < nb; i++) {
        s_GAM_grsA *d = (s_GAM_grsA *)GAM_101d5acf(sizeof(s_GAM_grsA));
        if (!d)
            break;
        d->m_next = s->m_18;
        s->m_18 = d;
        if (GAM_100a9a80(d, p, r, (int)(GAM_RndTo(2.0f) + 0.5f), a, b))
            break;
        s->m_1c++;
    }
    if (i < nb) {
        FREELIST(s_GAM_grsA, s->m_10)
        FREELIST(s_GAM_grsA, s->m_18)
        return -2;
    }
    s->m_20 = NULL;
    s->m_24 = 0;
    for (i = 0; i < nc; i++) {
        s_GAM_grsB *d = (s_GAM_grsB *)GAM_101d5acf(sizeof(s_GAM_grsB));
        if (!d)
            break;
        d->m_next = s->m_20;
        s->m_20 = d;
        if (GAM_100abb20(d, p, r, a, b))
            break;
        s->m_24++;
    }
    if (i < nc) {
        FREELIST(s_GAM_grsA, s->m_10)
        FREELIST(s_GAM_grsA, s->m_18)
        FREELIST(s_GAM_grsB, s->m_20)
        return -3;
    }
    s->m_28 = NULL;
    s->m_2c = 0;
    for (i = 0; i < nd; i++) {
        s_GAM_grsB *d = (s_GAM_grsB *)GAM_101d5acf(sizeof(s_GAM_grsB));
        if (!d)
            break;
        d->m_next = s->m_28;
        s->m_28 = d;
        if (GAM_100adcd0(d, p, r, a, b))
            break;
        s->m_2c++;
    }
    if (i < nd) {
        FREELIST(s_GAM_grsA, s->m_10)
        FREELIST(s_GAM_grsA, s->m_18)
        FREELIST(s_GAM_grsB, s->m_20)
        FREELIST(s_GAM_grsB, s->m_28)
        return -4;
    }
    return 0;
}

// ---- rain cache
struct s_GAM_rainTex { unsigned int m_0; int m_4; float m_8; int _0c[10]; };
struct s_GAM_rainRec { int _00[5]; };
struct s_GAM_rainCell {
    s_GAM_rainTex *m_0;
    int m_4, m_8, m_c, m_10, m_14, m_18;
    unsigned int m_1c;
    void *m_20;
};
void GAM_LevelDir(char *out);                       // 0x10139370
class c_GAM_rain14 {
public:
    int Load();                                     // 0x100d7270
    s_GAM_rainTex *Find(unsigned int id)
    {
        for (unsigned int i = 0; i < m_4; i++)
            if (m_8[i].m_0 == id)
                return &m_8[i];
        return &m_c;
    }
    int m_0;
    unsigned int m_4;
    s_GAM_rainTex *m_8;
    s_GAM_rainTex m_c;
    float m_40, m_44, m_48, m_4c;
    int m_50, m_54, m_58, m_5c;
    unsigned int m_60, m_64;
    s_GAM_rainCell *m_68;
};
inline float GAM_Sq(float f) { return f * f; }

// FUNCTION: GAME 0x100d7270
int c_GAM_rain14::Load()
{
    char path[0x200];
    GAM_LevelDir(path);
    strcat(path, "\\rain.dat");
    if (!BF_FileExist(path))
        return 0;
    void *f = BF_FileOpen(path, 0);
    unsigned int n;
    float x;
    unsigned int id;
    BF_FileRead(f, &n, 4);
    if (n != 2)
        goto bad;
    BF_FileRead(f, &n, 4);
    if (n != m_4)
        goto bad;
    {
        float sum = 0;
        for (n = 0; n < m_4; n++)
            sum += m_8[n].m_0 * m_8[n].m_8;
        BF_FileRead(f, &x, 4);
        if ((float)fabs(sum - x) > 0.01f)
            goto bad;
    }
    BF_FileRead(f, &x, 4);
    if (x != m_40)
        goto bad;
    BF_FileRead(f, &x, 4);
    if (x != m_44) {
    bad:
        BF_FileClose(f);
        return 0;
    }
    BF_FileRead(f, &m_50, 4);
    BF_FileRead(f, &m_58, 4);
    BF_FileRead(f, &m_54, 4);
    BF_FileRead(f, &m_5c, 4);
    BF_FileRead(f, &m_60, 4);
    BF_FileRead(f, &m_64, 4);
    m_68 = (s_GAM_rainCell *)HeapAlloc(g_1077774c, 0, m_60 * m_64 * sizeof(s_GAM_rainCell));
    memset(m_68, 0, m_60 * m_64 * sizeof(s_GAM_rainCell));
    for (n = 0; n < m_60 * m_64; n++) {
        BF_FileRead(f, &id, 4);
        if (id == -1)
            memset(&m_68[n], 0, sizeof(s_GAM_rainCell));
        else {
            m_68[n].m_0 = Find(id);
            BF_FileRead(f, &m_68[n].m_1c, 4);
            BF_FileRead(f, &m_68[n].m_4, 4);
            BF_FileRead(f, &m_68[n].m_8, 4);
            BF_FileRead(f, &m_68[n].m_c, 4);
            BF_FileRead(f, &m_68[n].m_10, 4);
            BF_FileRead(f, &m_68[n].m_14, 4);
            BF_FileRead(f, &m_68[n].m_18, 4);
            if (m_68[n].m_1c) {
                m_68[n].m_20 = HeapAlloc(g_1077774c, 0, m_68[n].m_1c * 10);
                BF_FileRead(f, m_68[n].m_20, m_68[n].m_1c * 10);
            }
        }
    }
    BF_FileClose(f);
    m_48 = GAM_Sq(m_44);
    m_4c = m_40 * 0.333f;
    return 1;
}

// ---- score order
struct s_GAM_statPlr14 { int _00[2]; unsigned int m_grp; int m_c, m_10, m_14, m_18, m_1c; int _20[3]; int m_2c; };
struct s_GAM_stats14 {
    int _00[3];
    int m_numPlr;
    s_GAM_statPlr14 *m_plr;
    unsigned int m_numGrp;
    int _18[3];
    unsigned int m_keys[5];
};
extern s_GAM_stats14 *g_107632d4;
extern int g_10761c40[100];

#define SORTKEY(F) \
    { \
        int a = g_107632d4->m_plr[g_10761c40[j]].F * dir; \
        int b = g_107632d4->m_plr[g_10761c40[0]].F * dir; \
        if (a < b) { \
            g_10761c40[j] = g_10761c40[n - 1]; \
            n--; \
            j--; \
        } else if (a > b) { \
            for (int m = j; m < n; m++) \
                g_10761c40[m - j] = g_10761c40[m]; \
            n -= j; \
            j = 0; \
        } \
    }

// FUNCTION: GAME 0x10121600
int GAM_StatNext(unsigned int g)
{
    int n = 0;
    for (int i = 0; i < g_107632d4->m_numPlr; i++)
        if ((unsigned int)n < 100 && !g_107632d4->m_plr[i].m_2c
            && (g_107632d4->m_plr[i].m_grp == g
                || (g_107632d4->m_plr[i].m_grp >= g_107632d4->m_numGrp && g >= g_107632d4->m_numGrp)))
            g_10761c40[n++] = i;
    if (!n)
        return -1;
    for (int k = 0; k < 5; k++) {
        int dir = g_107632d4->m_keys[k] & 0x80000000 ? -1 : 1;
        for (int j = 1; j < n; j++) {
            switch (g_107632d4->m_keys[k] & 0x7fffffff) {
            case 0:
                return g_10761c40[0];
            case 1:
                SORTKEY(m_c)
                break;
            case 2:
                SORTKEY(m_10)
                break;
            case 3:
                SORTKEY(m_14)
                break;
            case 4:
                SORTKEY(m_18)
                break;
            case 5:
                SORTKEY(m_1c)
                break;
            default:
                COM_message("#&#%@%&$(@#~@#$%!#%@#&^(%&*($$^#%^&*&^*#");
                break;
            }
        }
        if (n < 2)
            break;
    }
    return g_10761c40[0];
}

// ---- options dialog
class c_GAM_iface14c {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void Refresh();                         // +0x14
};
extern c_GAM_iface14c *g_1077748c;
struct s_GAM_dlgOpt { int m_0, m_4, m_8, m_c, m_10, m_14, m_18, m_1c, m_20; unsigned int m_24; };
extern s_GAM_dlgOpt g_1022ce48;
void GAM_10136b10(int a, int b);                    // 0x10136b10
void GAM_1009d400(int a, void *b);                  // 0x1009d400

// STUB: GAME 0x1009cc10 toggles read the old value into esi
BOOL CALLBACK GAM_OptDlgProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_MOVE:
    case WM_SIZE:
        GAM_10136b10(1, 0);
        g_1077748c->Refresh();
        return 0;
    case WM_INITDIALOG:
        SetWindowTextA(wnd, (char *)lp);
        CheckRadioButton(wnd, 0x43b, 0x43e, 0x43b);
        CheckRadioButton(wnd, 0x43f, 0x442, 0x43f);
        g_1022ce48.m_0 = 0;
        g_1022ce48.m_4 = 0;
        g_1022ce48.m_8 = 0;
        g_1022ce48.m_c = 0;
        g_1022ce48.m_10 = 0;
        g_1022ce48.m_14 = 0;
        g_1022ce48.m_18 = 0;
        g_1022ce48.m_1c = 0;
        g_1022ce48.m_20 = 0;
        g_1022ce48.m_24 = 0x11;
        return 0;
    case WM_COMMAND:
    {
        int id = LOWORD(wp);
        switch (id) {
        case 1:
            GAM_1009d400(2, (void *)1);
            EndDialog(wnd, 1);
            return 0;
        case 2:
            GAM_1009d400(2, 0);
            EndDialog(wnd, 0);
            return 0;
        case 3:
            GAM_1009d400(4, 0);
            return 0;
        case 0x3eb: g_1022ce48.m_0 = g_1022ce48.m_0 ? 0 : 1; break;
        case 0x3ec: g_1022ce48.m_4 = g_1022ce48.m_4 ? 0 : 1; break;
        case 0x3ed: g_1022ce48.m_8 = g_1022ce48.m_8 ? 0 : 1; break;
        case 0x3ee: g_1022ce48.m_c = g_1022ce48.m_c ? 0 : 1; break;
        case 0x3ef: g_1022ce48.m_10 = g_1022ce48.m_10 ? 0 : 1; break;
        case 0x3f0: g_1022ce48.m_14 = g_1022ce48.m_14 ? 0 : 1; break;
        case 0x3f1: g_1022ce48.m_18 = g_1022ce48.m_18 ? 0 : 1; break;
        case 0x3f2: g_1022ce48.m_1c = g_1022ce48.m_1c ? 0 : 1; break;
        case 0x43b:
            g_1022ce48.m_24 = g_1022ce48.m_24 & ~0xf | 1;
            CheckRadioButton(wnd, 0x43b, 0x43e, id);
            break;
        case 0x43c:
            g_1022ce48.m_24 = g_1022ce48.m_24 & ~0xf | 2;
            CheckRadioButton(wnd, 0x43b, 0x43e, id);
            break;
        case 0x43d:
            g_1022ce48.m_24 = g_1022ce48.m_24 & ~0xf | 4;
            CheckRadioButton(wnd, 0x43b, 0x43e, id);
            break;
        case 0x43e:
            g_1022ce48.m_24 = g_1022ce48.m_24 & ~0xf | 8;
            CheckRadioButton(wnd, 0x43b, 0x43e, id);
            break;
        case 0x43f:
            g_1022ce48.m_24 = g_1022ce48.m_24 & ~0xf0 | 0x10;
            CheckRadioButton(wnd, 0x43f, 0x442, id);
            break;
        case 0x440:
            g_1022ce48.m_24 = g_1022ce48.m_24 & ~0xf0 | 0x20;
            CheckRadioButton(wnd, 0x43f, 0x442, id);
            break;
        case 0x441:
            g_1022ce48.m_24 = g_1022ce48.m_24 & ~0xf0 | 0x40;
            CheckRadioButton(wnd, 0x43f, 0x442, id);
            break;
        case 0x442:
            g_1022ce48.m_24 = g_1022ce48.m_24 & ~0xf0 | 0x80;
            CheckRadioButton(wnd, 0x43f, 0x442, id);
            break;
        case 0x3f3: g_1022ce48.m_20 = g_1022ce48.m_20 ? 0 : 1; break;
        default:
            return 0;
        }
        GAM_1009d400(5, &g_1022ce48);
        return 0;
    }
    }
    return 0;
}

// ---- controls file
struct s_GAM_ctrl14 { unsigned int m_0; int _04[4]; int m_14; };
struct s_GAM_ctrHdr { unsigned int m_0, m_4, m_8; };
class c_GAM_nodeEx { public: void SetMode(unsigned int v); }; // 0x1000a700
class c_GAM_slider { public: int SetValue(float v); };        // 0x10014ca0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
extern unsigned int g_102088a0[60];
class c_OPT_Controls {
public:
    int LoadFile(char *name, int def);              // 0x1010a290
    int Find(unsigned int id)
    {
        for (unsigned int i = 0; i < 60; i++)
            if (m_2b8[i].m_0 == id)
                return i;
        return -1;
    }
    int _00[0xae];
    s_GAM_ctrl14 *m_2b8, *m_2bc;
    int m_2c0;
    void *m_2c4;
    int _2c8[0x18];
    c_GAM_nodeEx *m_328, *m_32c;
    int _330[2];
    c_GAM_slider *m_338, *m_33c;
};

// STUB: GAME 0x1010a290 ebx/ebp swapped for this and the definition pointer
int c_OPT_Controls::LoadFile(char *name, int def)
{
    if (!BF_FileExist(name))
        return -1;
    void *f = BF_FileOpen(name, 0x80000000, 0);
    s_GAM_ctrHdr h;
    BF_FileRead(f, &h, sizeof(h));
    if (h.m_0 != 0x43545253 || h.m_4 != 0xc)
        return -1;
    if (def) {
        if (m_2bc)
            delete m_2bc;
        if (h.m_8 > 0x200)
            COM_message("c_OPT_Controls::LoadDefault() error1");
        m_2bc = new s_GAM_ctrl14[0x200];
        BF_FileRead(f, m_2bc, h.m_8 * sizeof(s_GAM_ctrl14));
    } else {
        if (m_2b8)
            delete m_2b8;
        if (h.m_8 > 0x200)
            COM_message("c_OPT_Controls::LoadDefault() error2");
        m_2b8 = new s_GAM_ctrl14[0x200];
        BF_FileRead(f, m_2b8, h.m_8 * sizeof(s_GAM_ctrl14));
    }
    s_GAM_ctrl14 *buf = new s_GAM_ctrl14[60];
    GAM_ZeroMem(buf, 60 * sizeof(s_GAM_ctrl14));
    unsigned int i;
    for (i = 0; i < 60; i++)
        buf[i].m_0 = g_102088a0[i];
    if (def) {
        for (i = 0; i < 60; i++)
            for (unsigned int k = 0; k < h.m_8; k++)
                if (m_2bc[k].m_0 == buf[i].m_0) {
                    buf[i] = m_2bc[k];
                    break;
                }
        if (m_2bc)
            delete m_2bc;
        m_2bc = buf;
        m_328->SetMode(m_2bc[Find(0x28)].m_14);
        m_32c->SetMode(m_2bc[Find(0x29)].m_14);
        m_338->SetValue(*(float *)&m_2bc[Find(0x2a)].m_14);
        m_33c->SetValue(*(float *)&m_2bc[Find(0x2b)].m_14);
    } else {
        for (i = 0; i < 60; i++)
            for (unsigned int k = 0; k < h.m_8; k++)
                if (m_2b8[k].m_0 == buf[i].m_0) {
                    buf[i] = m_2b8[k];
                    break;
                }
        if (m_2b8)
            delete m_2b8;
        m_2b8 = buf;
        m_328->SetMode(m_2b8[Find(0x28)].m_14);
        m_32c->SetMode(m_2b8[Find(0x29)].m_14);
        m_338->SetValue(*(float *)&m_2b8[Find(0x2a)].m_14);
        m_33c->SetValue(*(float *)&m_2b8[Find(0x2b)].m_14);
    }
    if (m_2c4) {
        delete m_2c4;
        m_2c4 = NULL;
        m_2c0 = 0;
    }
    BF_FileClose(f);
    return 0;
}

// ---- favourites
struct s_GAM_favRec {
    int m_0;
    char m_4[16];
    unsigned int m_14;
    int m_18, m_1c;
    unsigned short *m_20;
    char *m_24;
    int m_28;
};
struct s_GAM_ptf { unsigned int m_0, m_4, m_8, m_c; };
struct s_GAM_chunk { unsigned int m_0, m_4; };
extern float g_1071cbd4;
HANDLE GAM_OpenFile(const char *name, unsigned char mode); // 0x10022fc0
int GAM_ReadFile(HANDLE h, void *buf, DWORD n);     // 0x10023040
BOOL GAM_CloseHandle(HANDLE h);                     // 0x10023000
int GAM_SPrintf(char *d, char *f, ...);             // 0x10023370
int GAM_DeleteFile(const char *name, int f);        // 0x10023010
int GAM_FileSize(HANDLE h, DWORD *size);            // 0x100230c0
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_HashAdd(void *h, void *key, void *r, int t); // 0x10023af0
class c_GAM_favs {
public:
    void Load();                                    // 0x100f4e70
    int _00[0x15f];
    void *m_57c;
};

#define FAVADD \
    if (has && !GAM_StrCmpI(rec->m_4, ip) && rec->m_14 == y.m_4) \
        rec->m_18 += (y.m_c - y.m_8) / 60000; \
    GAM_HashAdd(m_57c, rec, rec, -2);

// STUB: GAME 0x100f4e70 ebx/ebp swapped for the file handle and HeapAlloc import
void c_GAM_favs::Load()
{
    s_GAM_favRec *rec = NULL;
    HANDLE f = GAM_OpenFile("Cfg\\favourites.cfg", 1);
    if (!f)
        return;
    int has;
    s_GAM_ptf x, y;
    char ip[16];
    HANDLE g = GAM_OpenFile("Cfg\\ptf.cfg", 1);
    if (!g)
        has = 0;
    else {
        int err = GAM_ReadFile(g, &x, sizeof(x));
        GAM_CloseHandle(g);
        if (err)
            has = 0;
        else {
            x.m_0 -= 0x132e2aa;
            y = x;
            y.m_4 -= 0x132e2aa;
            has = 1;
            GAM_SPrintf(ip, "%d.%d.%d.%d", x.m_0 >> 24, (x.m_0 >> 16) & 0xff, (x.m_0 >> 8) & 0xff, x.m_0 & 0xff);
            GAM_DeleteFile("Cfg\\ptf.cfg", 1);
            g_1071cbd4 = 0;
        }
    }
    DWORD size;
    s_GAM_chunk c;
    GAM_FileSize(f, &size);
    if (size < 8)
        goto done;
    GAM_ReadFile(f, &c, 8);
    if (c.m_0 != 0x48574112)
        goto done;
    size -= 8;
    if (!size)
        goto done;
    do {
        if (GAM_ReadFile(f, &c, 8)) {
            GAM_CloseHandle(f);
            if (rec) {
                if (rec->m_20) {
                    HeapFree(g_1077774c, 0, rec->m_20);
                    rec->m_20 = NULL;
                }
                if (rec->m_24) {
                    HeapFree(g_1077774c, 0, rec->m_24);
                    rec->m_24 = NULL;
                }
                HeapFree(g_1077774c, 0, rec);
            }
            return;
        }
        unsigned int i;
        switch (c.m_0) {
        case 1:
            if (rec) {
                FAVADD
            }
            rec = (s_GAM_favRec *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_favRec));
            GAM_ZeroMem(rec, sizeof(s_GAM_favRec));
            rec->m_20 = (unsigned short *)HeapAlloc(g_1077774c, 0, c.m_4 + 2);
            GAM_ReadFile(f, rec->m_20, c.m_4);
            rec->m_20[c.m_4 / 2] = 0;
            break;
        case 2:
            rec->m_0 = 1;
            c.m_4 = 0;
            break;
        case 3:
            GAM_ReadFile(f, rec->m_4, c.m_4);
            rec->m_4[c.m_4] = 0;
            for (i = 0; i < c.m_4; i++)
                rec->m_4[i] ^= 0x1f;
            break;
        case 4:
            GAM_ReadFile(f, &rec->m_14, c.m_4);
            break;
        case 5:
            GAM_ReadFile(f, &rec->m_18, c.m_4);
            break;
        case 6:
            GAM_ReadFile(f, &rec->m_1c, c.m_4);
            break;
        case 7:
            rec->m_24 = (char *)HeapAlloc(g_1077774c, 0, c.m_4 + 1);
            GAM_ReadFile(f, rec->m_24, c.m_4);
            rec->m_24[c.m_4] = 0;
            for (i = 0; i < c.m_4; i++)
                rec->m_24[i] ^= 0x1f;
            break;
        }
        if (size < c.m_4 + 8)
            size = 0;
        else
            size -= c.m_4 + 8;
    } while (size);
    if (rec) {
        FAVADD
    }
done:
    GAM_CloseHandle(f);
}

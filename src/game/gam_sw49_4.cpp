// Swarm 49: message handlers of the menu windows.
#include <windows.h>
#include <string.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_10023b60(void *h, int key, void *out);      // 0x10023b60
int GAM_10023ba0(void *h, int key);                 // 0x10023ba0
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
int GAM_RegQuerySize(HKEY k, const char *name, DWORD *out); // 0x10023710
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len); // 0x100238a0
int GAM_RegSetStr(HKEY k, const char *n, const char *s); // 0x10023750
LONG GAM_RegClose(HKEY h);                          // 0x10023940
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void SNDS_DoTick();
extern HANDLE g_1077774c;
extern char g_1021e8fc[];
extern char g_1071c788[];

class c_GAM_bitmap {
public:
    c_GAM_bitmap(int w, int h);                     // 0x10005500
    c_GAM_bitmap(char *name);                       // 0x100055c0
    void Release();                                 // 0x100054f0
    void Func_10005820(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9); // 0x10005820

    int _00[8];
};

struct s_GUI_bmpSet {
    int m_00;                       // +0x00
    c_GAM_bitmap *m_04;             // +0x04
    int m_08;                       // +0x08
    int m_0c, m_10;
};

class c_GUI_picS {
public:
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170
};

int GAM_PLAY_SaveSlotLoad(int slot, int a);         // 0x100ce6f0

class c_GAM_saveDlg14 {
public:
    int SetShot(int a);

    int _00[20];
    int m_50;                       // +0x50
    int _54[73];
    c_GUI_picS *m_178;              // +0x178
};

// STUB: GAME 0x100dda80 placement of the return 0 block
int c_GAM_saveDlg14::SetShot(int a)
{
    s_GUI_bmpSet s;
    if (a != -1) {
        void *mem = HeapAlloc(g_1077774c, 0, 0x3e800);
        if (mem) {
            c_GAM_bitmap *b = new c_GAM_bitmap(320, 200);
            GAM_PLAY_SaveSlotLoad(a, (int)mem);
            b->Func_10005820(0, 0, (int)mem, 320, 200, 0, 0, 320, 200);
            s.m_00 = m_50;
            s.m_04 = b;
            s.m_08 = 4;
            m_178->SetBitmap(&s);
            b->Release();
            HeapFree(g_1077774c, 0, mem);
        } else
            return 0;
    } else {
        s.m_00 = m_50;
        s.m_04 = 0;
        s.m_08 = 4;
        m_178->SetBitmap(&s);
    }
    return 1;
}

class c_GAM_list {
public:
    int GetF4();                                    // 0x10017ee0
    int GetData(int i);                             // 0x1000ede0
};

class c_GAM_wndText {
public:
    void SetTextW(const unsigned short *s);         // 0x10002c40
};

class c_GAM_node {
public:
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    int AddPair(int a, int b);                      // 0x10002750
};

struct s_GAM_item16 {
    int m_00;
    int m_04;
    unsigned long m_08;
    char *m_0c;
};

class c_GAM_skinPage {
public:
    int HandleMsg(void *ctl, unsigned int msg, int a, int b);

    int _00[19];
    int m_4c;                       // +0x4c
    int _50[64];
    c_GAM_list *m_150;              // +0x150
    c_GUI_picS *m_154;              // +0x154
    int _158;
    c_GAM_wndText *m_15c;           // +0x15c
    int _160;
    c_GAM_node *m_164;              // +0x164
    int *m_168;                     // +0x168
    int *m_16c;                     // +0x16c
    int m_170;                      // +0x170
    s_GAM_item16 *m_174;            // +0x174
};

// FUNCTION: GAME 0x100e3a30
int c_GAM_skinPage::HandleMsg(void *ctl, unsigned int msg, int a, int b)
{
    switch (msg) {
    case 0x503:
        if (ctl == m_150) {
            int i = m_150->GetData(m_150->GetF4());
            if (i != -1) {
                if (m_174[i].m_00 != m_170) {
                    *m_16c = m_174[i].m_00;
                    *m_168 = 0x2a;
                }
            }
        }
        break;
    case 0x501:
        if (ctl == m_150) {
            SNDS_DoTick();
            int i = m_150->GetData(a);
            if (i != -1) {
                m_15c->SetTextW(WTXT_Get(m_174[i].m_08));
                c_GAM_bitmap *bmp = new c_GAM_bitmap(m_174[i].m_0c);
                if (!bmp)
                    return 0;
                s_GUI_bmpSet s;
                s.m_00 = m_4c;
                s.m_04 = bmp;
                s.m_08 = 4;
                m_154->SetBitmap(&s);
                bmp->Release();
                if (m_174[i].m_00 == m_170)
                    m_164->SetFlagBits(0x40);
                else
                    m_164->ClrFlagBits(0x40);
            }
        }
        break;
    case 0x101:
        if (ctl == m_164) {
            int i = m_150->GetData(m_150->GetF4());
            if (i != 0xeeeeeeee) {
                *m_16c = m_174[i].m_00;
                *m_168 = 0x2a;
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}

struct s_GAM_pick {
    int m_00;
    int m_04;
};

class c_GAM_skinPage2 {
public:
    int HandleMsg(void *ctl, unsigned int msg, int a, int b);

    int _00[19];
    int m_4c;                       // +0x4c
    int _50[64];
    c_GAM_list *m_150;              // +0x150
    c_GUI_picS *m_154;              // +0x154
    int _158;
    c_GAM_wndText *m_15c;           // +0x15c
    int _160;
    c_GAM_node *m_164;              // +0x164
    int *m_168;                     // +0x168
    s_GAM_pick **m_16c;             // +0x16c
    s_GAM_item16 *m_170;            // +0x170
    s_GAM_pick *m_174;              // +0x174
};

// FUNCTION: GAME 0x100e3150
int c_GAM_skinPage2::HandleMsg(void *ctl, unsigned int msg, int a, int b)
{
    switch (msg) {
    case 0x503:
        if (ctl == m_150) {
            int i = m_150->GetData(m_150->GetF4());
            if (i != -1) {
                m_174 = new s_GAM_pick;
                m_174->m_00 = m_170[i].m_00;
                m_174->m_04 = 0;
                *m_16c = m_174;
                *m_168 = 7;
            }
        }
        break;
    case 0x501:
        if (ctl == m_150) {
            SNDS_DoTick();
            int i = m_150->GetData(a);
            if (i != -1) {
                m_15c->SetTextW(WTXT_Get(m_170[i].m_08));
                c_GAM_bitmap *bmp = new c_GAM_bitmap(m_170[i].m_0c);
                if (!bmp)
                    return 0;
                s_GUI_bmpSet s;
                s.m_00 = m_4c;
                s.m_04 = bmp;
                s.m_08 = 4;
                m_154->SetBitmap(&s);
                bmp->Release();
            }
        }
        break;
    case 0x101:
        if (ctl == m_164) {
            int i = m_150->GetData(m_150->GetF4());
            if (i != 0xeeeeeeee) {
                m_174 = new s_GAM_pick;
                m_174->m_00 = m_170[i].m_00;
                m_174->m_04 = 0;
                *m_16c = m_174;
                *m_168 = 7;
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}

struct s_GAM_398arg {
    int m_00, m_04, m_08, m_0c, m_10, m_14, m_18, m_1c, m_20, m_24;
};

class c_GAM_w398 : public c_GAM_node {
public:
    c_GAM_w398(s_GAM_398arg *a, int b);             // 0x10100800
    void Release();                                 // 0x100018a0

    int _00[230];
};

class c_GAM_slotWnd8 {
public:
    void Highlight(int on);                         // 0x100ea0f0
};

struct s_GAM_c120 {
    int _00[14];
    c_GAM_slotWnd8 *m_38;
};

extern s_GAM_c120 *g_1071c120;
extern int g_1071bb58;

class c_GAM_ddbb0 {
public:
    int Func_100ee310(void *ctl, unsigned int msg, int a, int b);

    int m_00, m_04;
    c_GAM_node *m_08;               // +0x08
    c_GAM_node *m_0c;               // +0x0c
    int _10;
    c_GAM_w398 *m_14;               // +0x14
    void *m_18;                     // +0x18
    int _1c;
    int m_20;                       // +0x20
    int _24;
    int m_28;                       // +0x28
    int *m_2c;                      // +0x2c
    int m_30;                       // +0x30
    int _34[2];
    int *m_3c;                      // +0x3c
};

int GAM_100ee1d0(int a, c_GAM_ddbb0 *b, int c, int d, int e); // 0x100ee1d0

// FUNCTION: GAME 0x100ee310
int c_GAM_ddbb0::Func_100ee310(void *ctl, unsigned int msg, int a, int b)
{
    int r = 1;
    switch (msg) {
    case 0x6602:
        if (m_14 && b == m_30)
            m_14->SetFlagBits(0x20);
        else {
            if (m_14)
                m_14->Release();
            s_GAM_398arg s;
            GAM_ZeroMem(&s, sizeof(s));
            s.m_04 = s.m_00 = m_20;
            s.m_10 = 0;
            s.m_18 = m_04;
            s.m_1c = m_00;
            s.m_08 = g_1071bb58 - 2 * m_20;
            s.m_0c = m_28;
            m_14 = new c_GAM_w398(&s, b);
            m_14->AddPair((int)GAM_100ee1d0, (int)this);
        }
        m_30 = b;
        if (b == 3)
            m_08->ClrFlagBits(0x20);
        else
            m_0c->ClrFlagBits(0x20);
        g_1071c120->m_38->Highlight(0);
        break;
    case 0x6601:
        *m_2c = 4;
        *m_3c = a;
        break;
    case 0x23:
        if (ctl == m_18) {
            m_18 = 0;
            r = 0;
        }
        break;
    case 0x6605:
        *m_2c = 5;
        *m_3c = a;
        break;
    case 0x6604:
        if (ctl == m_14) {
            if (m_30 == 3)
                m_08->SetFlagBits(0x20);
            else
                m_0c->SetFlagBits(0x20);
        }
        if (ctl == m_0c) {
            g_1071c120->m_38->Highlight(1);
            m_0c->ClrFlagBits(0x20);
        }
        if (ctl == m_08) {
            g_1071c120->m_38->Highlight(1);
            m_08->ClrFlagBits(0x20);
        }
        break;
    case 0x6603:
        break;
    default:
        return 0;
    }
    return r;
}

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    ~c_GAM_flag01();                                // 0x10102610
    c_GAM_flag01 &operator=(const unsigned short *s); // 0x10003e70

    unsigned short *m_00;
    int m_04;
};

struct s_GAM_newName {
    c_GAM_flag01 *m_00;
    int m_04;
    int m_08;
};

class c_GAM_favList {
public:
    int Add(int id, s_GAM_newName *s);              // 0x10015c80
};

class c_GAM_joinWnd {
public:
    int Join();
    void FreeText()
    {
        if (m_510) {
            HeapFree(g_1077774c, 0, m_510);
            m_510 = 0;
        }
    }

    int _00[70];
    c_GAM_favList *m_118;           // +0x118
    int _11c[253];
    char *m_510;                    // +0x510
    int m_514;                      // +0x514
    unsigned int m_518[4];          // +0x518
    int m_528;                      // +0x528
    int _52c[9];
    int m_550;                      // +0x550
};

// FUNCTION: GAME 0x100f5f30
int c_GAM_joinWnd::Join()
{
    if (m_550 != 4)
        return 0;
    m_514 = 0;
    FreeText();
    GAM_GetRegistryPath(g_1071c788, "Multiplayer");
    HKEY k = GAM_RegOpen(g_1071c788);
    if (!k)
        return 0;
    int ver;
    DWORD len;
    GAM_RegQuery(k, "Update version downloaded", (BYTE *)&ver, 4);
    if (GAM_RegQuerySize(k, "Update description", &len)) {
        GAM_RegClose(k);
        return 0;
    }
    m_510 = (char *)HeapAlloc(g_1077774c, 0, len + 1);
    if (GAM_RegQuery(k, "Update description", (BYTE *)m_510, len)) {
        FreeText();
        m_510 = 0;
        GAM_RegClose(k);
        return 0;
    }
    GAM_RegClose(k);
    m_514 = ver;
    m_510[len] = 0;
    if (m_528 == -1) {
        unsigned int mx = 0;
        for (int i = 0; i < 6; i++)
            if ((&m_518[0])[i] > mx && (&m_518[0])[i] != 0xffffffff)
                mx = (&m_518[0])[i];
        m_528 = mx + 1;
        s_GAM_newName s;
        GAM_ZeroMem(&s, sizeof(s));
        s.m_08 = 1;
        s.m_00 = new c_GAM_flag01;
        *s.m_00 = WTXT_Get(0x1904);
        m_118->Add(m_528, &s);
        if (s.m_00)
            delete s.m_00;
    }
    return 1;
}

struct s_GAM_bodyRec {
    char *m_00;
    char *m_04;
    int m_08;
    int m_0c;
};

class c_GAM_outer {
public:
    int Func_1000b400(int a);                       // 0x1000b400
    int Get108();                                   // 0x1000b430
};

struct s_GAM_capOut {
    char m_000[0x104];
    char m_104[0x104];
    char m_208[0x104];
};

class c_GAM_bodyPage {
public:
    void Apply(const char *key, int a, int b, s_GAM_capOut *out);

    int _00[66];
    c_GAM_outer *m_108;             // +0x108
    c_GAM_outer *m_10c;             // +0x10c
    int _110[40];
    void *m_1b0;                    // +0x1b0
    void *m_1b4;                    // +0x1b4
};

// FUNCTION: GAME 0x100f81f0
void c_GAM_bodyPage::Apply(const char *key, int a, int b, s_GAM_capOut *out)
{
    c_GAM_flag01 *str = new c_GAM_flag01;
    int n = -1;
    s_GAM_bodyRec *e;
    int sel = m_10c->Get108();
    if (sel != 0xeeeeeeee) {
        int id = m_10c->Func_1000b400(sel);
        if (!GAM_10023b60(m_1b0, id, &e)) {
            n = e->m_0c;
            GAM_StrCpy(out->m_208, e->m_00);
            HKEY k = GAM_RegCreate(key);
            if (k) {
                GAM_RegSetStr(k, "Body BES", e->m_00);
                GAM_RegClose(k);
            }
            GAM_10023ba0(m_1b0, id);
        }
    }
    sel = m_108->Get108();
    if (sel != 0xeeeeeeee) {
        int id = m_108->Func_1000b400(sel);
        if (!GAM_10023b60(m_1b4, id, &e)) {
            char buf[260];
            if (n != -1 && e->m_04)
                GAM_sprintf(buf, e->m_04, n, e->m_0c);
            else
                buf[0] = 0;
            if (e->m_00)
                GAM_StrCpy(out->m_000, e->m_00);
            else
                out->m_000[0] = 0;
            GAM_StrCpy(out->m_104, buf);
            HKEY k = GAM_RegCreate(key);
            if (k) {
                if (e->m_00)
                    GAM_RegSetStr(k, "Cap BES", e->m_00);
                else
                    GAM_RegSetStr(k, "Cap BES", g_1021e8fc);
                GAM_RegSetStr(k, "Cap EQP", buf);
                GAM_RegClose(k);
            }
            GAM_10023ba0(m_1b4, id);
        }
    }
    delete str;
}

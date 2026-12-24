// Swarm 49: item labels, the direct connect dialog, level loading and the mission picker.
#include <windows.h>
#include <string.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
int GAM_RegSetDword(HKEY k, const char *name, DWORD v); // 0x10023820
int GAM_RegSetStr(HKEY k, const char *n, const char *s); // 0x10023750
int GAM_RegSetBin(HKEY k, const char *name, const BYTE *data, DWORD len); // 0x10023860
LONG GAM_RegClose(HKEY h);                          // 0x10023940
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_swprintf(unsigned short *buf, const unsigned short *fmt, ...); // 0x10023390
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_LDR_Start(unsigned long a, unsigned long b);
extern HANDLE g_1077774c;

class c_GAM_bitmap {
public:
    c_GAM_bitmap(int w, int h);                     // 0x10005500
    c_GAM_bitmap(char *name);                       // 0x100055c0
    void Release();                                 // 0x100054f0
    void Set14(int v);                              // 0x100060f0
    void Func_10005b00(int a, int b, int c, int d); // 0x10005b00

    int _00[8];
};

struct s_GAM_textDesc {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
};

class c_GAM_font {
public:
    int Func_10008440(const unsigned short *s, int w);      // 0x10008440
    void Func_10008400(c_GAM_bitmap *b, int c, const unsigned short *s, s_GAM_textDesc *d); // 0x10008400
};

struct s_GUI_bmpSet {
    int m_00;
    c_GAM_bitmap *m_04;
    int m_08;
    int m_0c, m_10;
};

class c_GUI_picS {
public:
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170
};

class c_GAM_styleR {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};

struct s_GAM_label {
    int _00[3];
    const unsigned short *m_0c;     // +0x0c
    int _10[8];
    int m_30;                       // +0x30
};

class c_GAM_labelWnd {
public:
    void SetLabel(s_GAM_label *a);

    int _00[8];
    c_GAM_styleR *m_20;             // +0x20
    int _24[11];
    int m_50;                       // +0x50
    int _54[8];
    int m_74;                       // +0x74
    int _78[7];
    c_GAM_font *m_94;               // +0x94
    int _98[24];
    c_GUI_picS *m_f8;               // +0xf8
    int _fc[16];
    int m_13c;                      // +0x13c
    int m_140;                      // +0x140
    int _144[33];
    s_GAM_label *m_1c8;             // +0x1c8
};

// STUB: GAME 0x10101220 parameter kept in ebx in the original, different register allocation
void c_GAM_labelWnd::SetLabel(s_GAM_label *a)
{
    if (m_1c8 == a)
        return;
    int x;
    m_20->GetMetric(0x16, &x);
    int len = GAM_wcslen(a->m_0c) + GAM_wcslen(WTXT_Get(0x1792)) + 0x28;
    unsigned short *buf = (unsigned short *)HeapAlloc(g_1077774c, 0, len * 2);
    GAM_swprintf(buf, (const unsigned short *)L"%s %d\n%s", WTXT_Get(0x1792), a->m_30, a->m_0c);
    c_GAM_font *f = m_94;
    int w;
    int h = m_140;
    if (f->Func_10008440(buf, m_13c - 6) > h - 4) {
        h = f->Func_10008440(buf, m_13c - x - 5) + 4;
        w = m_13c - x;
    } else
        w = m_13c;
    c_GAM_bitmap *b = new c_GAM_bitmap(w, h);
    b->Set14(m_50);
    b->Func_10005b00(0, 0, w, h);
    s_GAM_textDesc d;
    d.m_00 = 3;
    d.m_04 = 2;
    d.m_08 = w - 2;
    d.m_0c = h;
    f->Func_10008400(b, m_74, buf, &d);
    s_GUI_bmpSet s;
    GAM_ZeroMem(&s, sizeof(s));
    s.m_00 = 0;
    s.m_08 = 0x10;
    s.m_04 = b;
    m_f8->SetBitmap(&s);
    b->Release();
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    m_1c8 = a;
}

class c_GAM_textNode {
public:
    int GetText(char *buf, unsigned int n);         // 0x1000c450

    int _00[65];
    unsigned int m_104;             // +0x104
};

class c_GUI_hnode {
public:
    void SetHidden(int on);                         // 0x10002940
};

extern char g_1071c788[];
extern char g_1071c680[];
extern char g_1071c57c[];
extern int g_1071c0d0;
extern int g_1071bb58;
extern int g_1071bae8;
extern void *g_1071bb28;

struct s_GAM_rcInit {
    int m_00, m_04, m_08, m_0c, m_10;
    unsigned int m_14;
    void *m_18;
    void *m_1c;
    int _20[2];
};

class c_GAM_w170 {
public:
    c_GAM_w170(s_GAM_rcInit *p, int a);             // 0x101039b0

    int _00[92];
};

class c_GAM_addr {
public:
    int OnMsg(void *ctl, unsigned int msg, int a, int b);
    int Parse(char *src, char *dst, int *port);     // 0x10103700

    int _00[8];
    void *m_20;                     // +0x20
    int _24[79];
    void *m_160;
    c_GAM_textNode *m_164;          // +0x164
    int _168;
    c_GAM_textNode *m_16c;          // +0x16c
    int _170[2];
    c_GUI_hnode *m_178;             // +0x178
    int m_17c;                      // +0x17c
    char m_180[0x80];               // +0x180
};

// STUB: GAME 0x10103490 the original does not merge the two result-1 exits
int c_GAM_addr::OnMsg(void *ctl, unsigned int msg, int a, int b)
{
    int r = 0;
    switch (msg) {
    case 0x802:
        if (ctl == m_164) {
            char buf[200];
            m_164->GetText(buf, 200);
            m_178->SetHidden(Parse(buf, m_180, &m_17c));
            r = 1;
        }
        if (ctl == m_16c)
            return 1;
        break;
    case 0x101:
        if (ctl == m_178) {
            GAM_GetRegistryPath(g_1071c788, "Multiplayer");
            HKEY k = GAM_RegCreate(g_1071c788);
            if (k) {
                GAM_RegSetDword(k, "Direct port", m_17c);
                GAM_RegSetStr(k, "Direct IP", m_180);
                unsigned int len = m_16c->m_104;
                char *p = (char *)HeapAlloc(g_1077774c, 0, len + 1);
                m_16c->GetText(p, len + 1);
                for (unsigned int i = 0; i < len; i++)
                    p[i] ^= 0x1f;
                GAM_RegSetBin(k, "Direct password", (BYTE *)p, len);
                if (p)
                    HeapFree(g_1077774c, 0, p);
                GAM_RegClose(k);
            }
            GAM_StrCpy(g_1071c680, m_180);
            g_1071c0d0 = m_17c;
            m_16c->GetText(g_1071c57c, 0x104);
            s_GAM_rcInit s;
            GAM_ZeroMem(&s, sizeof(s));
            s.m_14 |= 0x200;
            s.m_1c = m_20;
            s.m_10 = 0;
            s.m_00 = g_1071bb58 / 10;
            s.m_04 = g_1071bae8 / 3;
            s.m_08 = g_1071bb58 - (g_1071bb58 / 10) * 2;
            s.m_0c = g_1071bae8 - (g_1071bae8 / 3) * 2;
            s.m_18 = g_1071bb28;
            new c_GAM_w170(&s, 0);
            r = 1;
        }
        break;
    }
    return r;
}

struct s_GAM_mapDef;

class s_GAM_v16arr {
public:
    s_GAM_v16arr(int tag, const void *src, unsigned int n); // 0x101025c0
    int GetCur(s_GAM_mapDef **b, int *c, int *d);   // 0x10102650

    int _00[5];
};

struct s_GAM_loadDef {
    char *m_00;
    char *m_04;
    char *m_08;
    int m_0c;
    int m_10;
    const void *m_14;
    unsigned int m_18;
    int m_1c;
};

struct s_GAM_1c8;
int GAM_100f9e50(s_GAM_1c8 *out);                   // 0x100f9e50
void GAM_Release(int a, int b);                     // 0x1013beb0
extern int g_10779274;
extern float g_10777644;

class c_GAM_loader12 {
public:
    void F_101361b0(s_GAM_loadDef *p);
    void Destroy();                                 // 0x10136420

    int m_00;                       // +0x00
    int m_04;                       // +0x04
    int _08[14];
    char *m_40;                     // +0x40
    char *m_44;                     // +0x44
    char *m_48;                     // +0x48
    int m_4c;                       // +0x4c
    int _50[4];
    int m_60[3];                    // +0x60
    int m_6c;                       // +0x6c
    int _70[110];
    int m_228;                      // +0x228
    int _22c[11];
    s_GAM_v16arr *m_258;            // +0x258
    s_GAM_mapDef *m_25c;            // +0x25c
    int m_260;                      // +0x260
    int _264[67];
    int m_370;                      // +0x370
    char m_374[0x100];              // +0x374
};

// STUB: GAME 0x101361b0 argument setup order around the m_258 store
void c_GAM_loader12::F_101361b0(s_GAM_loadDef *p)
{
    g_10779274 = 1;
    g_10777644 = -0.3f;
    COM_LDR_Start(0, 0);
    GAM_Release(1, 1);
    Destroy();
    m_228 = 0;
    m_370 = 0;
    m_04 = 5;
    m_00 = 1;
    strcpy(m_374, p->m_04);
    if (!GAM_100f9e50((s_GAM_1c8 *)m_60))
        COM_message("MM_GetServerOptions() failed");
    if (p->m_1c)
        m_6c = 1;
    m_4c = p->m_0c;
    unsigned int len = strlen(p->m_04) + 1;
    if (len > 0x20)
        len = 0x20;
    m_44 = (char *)HeapAlloc(g_1077774c, 0, len);
    memcpy(m_44, p->m_04, len);
    m_44[len - 1] = 0;
    if (p->m_08 && p->m_08[0]) {
        m_48 = (char *)HeapAlloc(g_1077774c, 0, strlen(p->m_08) + 1);
        strcpy(m_48, p->m_08);
    }
    if (p->m_00 && p->m_00[0]) {
        m_40 = (char *)HeapAlloc(g_1077774c, 0, strlen(p->m_00) + 1);
        strcpy(m_40, p->m_00);
    }
    if (p->m_14) {
        s_GAM_v16arr *v = new s_GAM_v16arr(p->m_10, p->m_14, p->m_18);
        int x;
        m_258 = v;
        if (v->GetCur((s_GAM_mapDef **)&x, (int *)&m_25c, &m_260))
            COM_message("GetCurrentMission failed");
    }
}

struct s_GAM_qfCampOut {
    int _00[4];
    char *m_10;
};
struct s_GAM_txtItem {
    int _00[3];
};
struct s_GAM_qfMisOut {
    int _00[3];
};
struct s_GAM_eqOut {
    int _00[3];
};
struct s_GAM_txtOut {
    int _00[3];
};

int GAM_GetCampaigns(s_GAM_qfCampOut *out, unsigned int *max); // 0x100d1ad0
int GAM_GetTxtItems4(s_GAM_txtItem *out, unsigned int *n);     // 0x100d1c00
int GAM_GetMissions(int g, s_GAM_qfMisOut *out, unsigned int *max); // 0x100d1c60
int GAM_ListEquip(int cls, int kind, s_GAM_eqOut *out, unsigned int *num); // 0x100d1d10
int GAM_GetTexts(int row, int grp, s_GAM_txtOut *out, unsigned int *cnt); // 0x100d1b70

struct s_GAM_list90 {
    int _00[36];
    unsigned int m_90;              // +0x90
};

class c_GAM_quickPage {
public:
    void Fill(int cls);

    int _00[120];
    s_GAM_list90 *m_1e0;            // +0x1e0
    int _1e4[2];
    s_GAM_txtOut *m_1ec;            // +0x1ec
    unsigned int m_1f0;             // +0x1f0
    s_GAM_qfMisOut *m_1f4;          // +0x1f4
    unsigned int m_1f8;             // +0x1f8
    s_GAM_txtItem *m_1fc;           // +0x1fc
    unsigned int m_200;             // +0x200
    s_GAM_eqOut *m_204;             // +0x204
    unsigned int m_208;             // +0x208
    s_GAM_eqOut *m_20c;             // +0x20c
    unsigned int m_210;             // +0x210
    s_GAM_qfCampOut *m_214;         // +0x214
    unsigned int m_218;             // +0x218
    int _21c;
    c_GAM_bitmap *m_220;            // +0x220
};

// FUNCTION: GAME 0x100e2910
void c_GAM_quickPage::Fill(int cls)
{
    m_218 = 0;
    GAM_GetCampaigns(0, &m_218);
    m_214 = (s_GAM_qfCampOut *)HeapAlloc(g_1077774c, 0, m_218 * sizeof(s_GAM_qfCampOut));
    GAM_GetCampaigns(m_214, &m_218);
    s_GAM_list90 *l = m_1e0;
    s_GAM_qfCampOut *c = m_214;
    m_220 = l->m_90 >= m_218 ? new c_GAM_bitmap(100, 60) : new c_GAM_bitmap(c[l->m_90].m_10);
    m_200 = 0;
    GAM_GetTxtItems4(0, &m_200);
    m_1fc = (s_GAM_txtItem *)HeapAlloc(g_1077774c, 0, m_200 * sizeof(s_GAM_txtItem));
    GAM_GetTxtItems4(m_1fc, &m_200);
    m_1f8 = 0;
    GAM_GetMissions(cls, 0, &m_1f8);
    m_1f4 = (s_GAM_qfMisOut *)HeapAlloc(g_1077774c, 0, m_1f8 * sizeof(s_GAM_qfMisOut));
    GAM_GetMissions(cls, m_1f4, &m_1f8);
    m_208 = 0;
    GAM_ListEquip(cls, 0, 0, &m_208);
    m_204 = (s_GAM_eqOut *)HeapAlloc(g_1077774c, 0, m_208 * sizeof(s_GAM_eqOut));
    GAM_ListEquip(cls, 0, m_204, &m_208);
    m_210 = 0;
    GAM_ListEquip(cls, 1, 0, &m_210);
    m_20c = (s_GAM_eqOut *)HeapAlloc(g_1077774c, 0, m_210 * sizeof(s_GAM_eqOut));
    GAM_ListEquip(cls, 1, m_20c, &m_210);
    m_1f0 = 0;
    GAM_GetTexts(cls, l->m_90, 0, &m_1f0);
    m_1ec = (s_GAM_txtOut *)HeapAlloc(g_1077774c, 0, m_1f0 * sizeof(s_GAM_txtOut));
    GAM_GetTexts(cls, l->m_90, m_1ec, &m_1f0);
}

// Update downloads, statistics page layout, debug texts, weapon slot list.
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) char *OSI_Get();
__declspec(dllimport) float OSI_GetTime();
__declspec(dllimport) void CNS_AddTxtSysTime(char *s);
__declspec(dllimport) void COM_AddToLogFile(char *file, char *txt);
__declspec(dllimport) int COM_CopyFile(char *src, char *dst, unsigned long max);

class c_GAM_drv8 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual unsigned int GetW();    // +0x3c
    virtual unsigned int GetH();    // +0x40
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48();
    virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int c, int tex, int e, int f, int g); // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual unsigned int FontH(int font); // +0xec
    virtual void V60(); virtual void V61(); virtual void V62();
    virtual void Print(float x, float y, int font, float sx, float sy, int col, char *fmt, ...); // +0xfc
};
extern c_GAM_drv8 *g_1077748c;

// GLOBAL: GAME 0x10777484
float g_10777484;
// GLOBAL: GAME 0x10778f4c
int g_10778f4c;
// GLOBAL: GAME 0x10778f50
int g_10778f50;
// GLOBAL: GAME 0x10778f54
float g_10778f54;
// GLOBAL: GAME 0x107774b8
float g_107774b8;

// STUB: GAME 0x1012af30 original keeps a second copy of the time on the FPU stack
void GAM_DrawOsi()
{
    if (OSI_Get()) {
        float t = OSI_GetTime();
        float h = t > 0.25 ? 20.0f : t * 80.0f;
        g_1077748c->Print(5.0f, g_10777484 - h, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, OSI_Get());
    }
}

// FUNCTION: GAME 0x1012b150
void GAM_DrawCamLock()
{
    g_1077748c->Print(5.0f, g_107774b8, g_10778f4c, g_10778f54, g_10778f54, g_10778f50, "!!! Camera locked !!! (NUM Enter to change)");
    g_107774b8 += g_1077748c->FontH(g_10778f4c) * g_10778f54;
}

struct s_GAM_quad8 {
    float m_x0, m_y0, m_x1, m_y1;
    float m_u0, m_v0, m_u1, m_v1;
    unsigned long m_col;
    void *m_buf;
    int *m_num;
};
int GAM_AddQuad(s_GAM_quad8 *q, float z);           // 0x10112e70
extern int g_1075cd8c;

// FUNCTION: GAME 0x1011e420
void GAM_DrawFull()
{
    int n = 0;
    s_GAM_quad8 q;
    char buf[168];
    q.m_num = &n;
    q.m_buf = buf;
    q.m_u0 = 0.0f;
    q.m_v0 = 0.0f;
    q.m_u1 = 1.0f;
    q.m_v1 = 1.0f;
    q.m_x0 = -1.0f;
    q.m_y0 = -1.0f;
    q.m_x1 = g_1077748c->GetW() + 1.0f;
    q.m_y1 = g_1077748c->GetH() + 1.0f;
    q.m_col = 0xffffffff;
    GAM_AddQuad(&q, 1.0f);
    g_1077748c->Draw(buf, (unsigned int)n / 3, 0x144, 4, g_1075cd8c, 3, 1, 1);
}

struct s_GAM_txtRow {
    int m_col;
    wchar_t m_txt[70];
};
extern float g_10762b00;
extern float g_107632d8;
class c_GAM_txtMenu {
public:
    void Draw();                                    // 0x101177b0
    void DrawRow(float x, float y, int mode, s_GAM_txtRow *r); // 0x10117520
    int _00[2];
    float m_x;
    float m_y;
    unsigned int m_num;
    s_GAM_txtRow *m_rows;
    unsigned int m_sel;
    int _1c;
    s_GAM_txtRow m_head;
};

// STUB: GAME 0x101177b0 argument evaluation order of the row and the mode
void c_GAM_txtMenu::Draw()
{
    if (m_num) {
        if (m_head.m_txt[0])
            DrawRow(g_10762b00 + m_x, g_107632d8 + m_y, 0, &m_head);
        float y = m_y + 23.0f;
        for (unsigned int i = 0; i < m_num; i++) {
            DrawRow(g_10762b00 + m_x, g_107632d8 + y, (i == m_sel) + 1, &m_rows[i]);
            y += 20.0f;
        }
    }
}

class c_GAM_update8 {
public:
    void Finish();                                  // 0x101125f0
    int m_0;
    int _04;
    int m_8;
    float m_c;
    int _10;
    int m_14;
};

// FUNCTION: GAME 0x101125f0
void c_GAM_update8::Finish()
{
    char a[260];
    char b[260];
    sprintf(a, "hradba\\download\\HradBa%05d.cbf", m_14);
    sprintf(b, "hradba\\versions\\HradBa%05d.cbf", m_14);
    if (COM_CopyFile(a, b, 500000)) {
        m_8 = 1;
        CNS_AddTxtSysTime("HB update check: new version downloaded");
        COM_AddToLogFile("hradba\\hb_updatechecks.txt", "Info: new version downloaded");
        sprintf(b, "New version downloaded: %d", m_14);
        COM_AddToLogFile("hradba\\hb_updates.txt", b);
    } else {
        CNS_AddTxtSysTime("HB update check: new version copy failed");
        COM_AddToLogFile("hradba\\hb_updatechecks.txt", "Info: new version copy failed");
    }
    m_14 = 0;
    DeleteFileA(a);
    if (m_c > 0.0f)
        m_0 = 1;
    else
        m_0 = 0;
}

struct s_GAM_kindObj {
    struct { int _00[31]; unsigned char m_7c; } *m_0;
};
struct s_GAM_plr8 {
    int _00[0xea];
    int m_3a8[20];
    s_GAM_kindObj *m_3f8[20];
};
extern s_GAM_plr8 *g_1080d458;
extern int g_10777d28;
extern unsigned int g_102095fc[];
int GAM_GetSlotOrder(unsigned int *ids, unsigned int *n); // 0x1010af50
s_GAM_kindObj *GAM_CurWeapon();                     // 0x1018d510

class c_GAM_slotSel {
public:
    void Open(int a);                               // 0x1011e8a0
    int m_0;
    int m_4;
    int m_8;
    int _0c;
    int m_10;
    int m_14;
    int m_18[10];
};

// STUB: GAME 0x1011e8a0 player pointer is kept in ecx across the loop
void c_GAM_slotSel::Open(int a)
{
    unsigned int ids[10];
    m_0 = a;
    switch (m_4) {
    case 0:
        m_8 = 0;
    case 3:
        m_4 = 1;
    }
    unsigned int n;
    m_14 = 0;
    m_10 = 0;
    n = 10;
    if (GAM_GetSlotOrder(ids, &n)) {
        for (unsigned int i = 0; i < n; i++) {
            if (ids[i] < 10) {
                unsigned int k = g_102095fc[ids[i]];
                if (g_1080d458->m_3f8[k] && (!g_10777d28 || !(g_1080d458->m_3f8[k]->m_0->m_7c & 0x10))) {
                    if (g_1080d458->m_3f8[k] == GAM_CurWeapon())
                        m_10 = m_14;
                    m_18[m_14] = g_1080d458->m_3a8[k];
                    m_14++;
                }
            }
        }
    }
    if (!m_14) {
        m_0 = 0;
        m_4 = 0;
    }
}

struct s_GAM_statGrp {
    int _00[4];
    int m_num;
};
struct s_GAM_statPlr {
    int _00[2];
    unsigned int m_grp;
    int _0c[9];
};
struct s_GAM_stats {
    int _00[3];
    unsigned int m_numPlr;
    s_GAM_statPlr *m_plr;
    unsigned int m_numGrp;
    s_GAM_statGrp *m_grp;
};
extern s_GAM_stats *g_107632d4;
extern float g_102096ac;
extern float g_102096b0;
extern float g_102096b8;
extern float g_102096c4;
extern float g_102096c8;
extern float g_102096d4;
extern float g_1071d068;
extern float g_107633f0;
extern float g_1077646c;
extern float g_10770d2c;

// STUB: GAME 0x10120460 both branches share the store of the x position
int GAM_StatLayout()
{
    float h = g_102096b0;
    unsigned int i;
    for (i = 0; i < g_107632d4->m_numGrp; i++)
        if (g_107632d4->m_grp[i].m_num > 0)
            h += g_107632d4->m_grp[i].m_num * g_102096c4 + g_102096b8;
    int extra = 0;
    for (i = 0; i < g_107632d4->m_numPlr; i++) {
        if (g_107632d4->m_plr[i].m_grp >= g_107632d4->m_numGrp) {
            if (!extra) {
                h += g_102096d4;
                extra = 1;
            }
            h += g_102096c4;
        }
    }
    h += g_102096c8;
    float x;
    float a = g_1071d068 - (g_102096ac + g_102096ac);
    if (a > h) {
        g_107633f0 = 1.0f;
        x = (a - h) * 0.5f + g_107632d8;
    } else {
        g_107633f0 = a / h;
        x = g_107632d8;
    }
    g_1077646c = x + g_102096ac;
    g_10770d2c = h;
    return 0;
}

struct s_GAM_animRow {
    int _00;
    char *m_name;
    int _08;
};
struct s_GAM_animReq {
    int m_0;
    int m_4;
    void *m_8;
    int m_c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
};
extern s_GAM_animRow *g_1022540c;
extern int g_10225410;
extern int g_106b4378;
extern int g_106b4388;
extern int g_106b4398;
extern int g_106b43a8;
extern int g_10777710;
void GAM_AnimCb();                                  // 0x10111c30

class c_GAM_animOwn {
public:
    int Start(int flags);                           // 0x10111fb0
    int _00[3];
    void (*m_c)(s_GAM_animReq *r);
    int m_10;
};

// FUNCTION: GAME 0x10111fb0
int c_GAM_animOwn::Start(int flags)
{
    s_GAM_animReq r;
    r.m_0 = 1;
    r.m_4 = 0;
    r.m_8 = GAM_AnimCb;
    r.m_c = flags;
    r.m_10 = g_106b4378;
    r.m_14 = g_106b4388;
    r.m_18 = g_106b43a8;
    r.m_1c = g_106b4398;
    r.m_20 = 0xc6;
    if (g_10225410 && !_stricmp(g_1022540c[g_10225410].m_name, "fistalpha"))
        r.m_c |= 4;
    if (g_10777710)
        r.m_c |= 0xc;
    m_c(&r);
    m_10 = r.m_4;
    return r.m_4 != 0;
}

class c_GAM_optDef {
public:
    int _00[5];
    int m_off;
};
class c_GAM_optCtl {
public:
    int Conv(int v);                                // 0x1000b400
};
extern c_GAM_optDef g_102065d0[];
struct s_GAM_optRow {
    int _00[3];
    int m_def;
    int _10[2];
};
class c_GAM_optDlg {
public:
    int OnMsg(int id, int msg, int val, int d);     // 0x10100250
    int _00[0x47];
    int *m_11c;
    int _120;
    s_GAM_optRow *m_124;
    int _128[5];
    char *m_13c;
};

// STUB: GAME 0x10100250 register choice, original returns 0 from a preset eax
int c_GAM_optDlg::OnMsg(int id, int msg, int val, int d)
{
    int r = 0;
    unsigned int i;
    switch (msg) {
    case 0xd01:
        for (i = 0; i < 13; i++) {
            if (m_11c[i] == id) {
                *(int *)(m_13c + g_102065d0[m_124[i].m_def].m_off) = val;
                r = 1;
                break;
            }
        }
        break;
    case 0x701:
        for (i = 0; i < 13; i++) {
            if (m_11c[i] == id) {
                c_GAM_optDef *o = &g_102065d0[m_124[i].m_def];
                *(int *)(m_13c + o->m_off) = ((c_GAM_optCtl *)id)->Conv(val);
                r = 1;
                break;
            }
        }
        break;
    }
    return r;
}

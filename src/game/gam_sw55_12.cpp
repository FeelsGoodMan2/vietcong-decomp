// Swarm 55: server list row.
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
int GAM_WcsCmp(const unsigned short *a, const unsigned short *b);   // 0x100232e0
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
extern int g_1071c11c;
extern char g_1021e8fc[];
extern unsigned short g_10207510[];

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    ~c_GAM_flag01();                                // 0x10102610
    c_GAM_flag01 &operator=(const char *s);         // 0x10003e10
    c_GAM_flag01 &operator=(const unsigned short *s); // 0x10003e70

    unsigned short *m_00;
    int m_04;
};

struct s_GAM_intArr {
    s_GAM_intArr()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_intArr() { operator delete(m_00); }

    int *m_00;
    unsigned int m_04;
    unsigned int m_08;
};

struct s_GAM_srvInfo;

struct s_GAM_cellIn {
    int m_00;
    s_GAM_srvInfo *m_04;
    c_GAM_flag01 m_08;
    int m_10;
    s_GAM_intArr m_14;
};

struct s_GAM_srvInfo {
    int _00[7];
    unsigned int m_1c;              // +0x1c
    int m_20;                       // +0x20
    int m_24;                       // +0x24
    int m_28;                       // +0x28
    int _2c;
    unsigned int m_30;              // +0x30
    unsigned int m_34;              // +0x34
    unsigned char m_38;             // +0x38
    unsigned short *m_3c;           // +0x3c
    unsigned short *m_40;           // +0x40
    unsigned short *m_44;           // +0x44
    int _48;
    unsigned short *m_4c;           // +0x4c
};

struct s_GAM_efArgs {
    void *m_0;
    void *m_4;
    int m_8;
};

void GAM_100eeb10(int a, int b, s_GAM_efArgs *p);   // 0x100eeb10

class c_GAM_font;

class c_GAM_grid {
public:
    int Func_10016c90(int a);                       // 0x10016c90
    int AddIcon(unsigned int row, unsigned int col, c_GAM_font *f);   // 0x10017c90
    int SetCell(unsigned int row, unsigned int col, s_GAM_cellIn *in); // 0x10017b30
    int SetCallback(void (*f)(int, int, s_GAM_efArgs *), s_GAM_efArgs *p); // 0x10017440
};

class c_GAM_wndText {
public:
    void SetTextW(const unsigned short *s);         // 0x10002c40
};

class c_GAM_mpWnd {
public:
    int Func_100f6380(s_GAM_srvInfo *v);

    int _00[0x48];
    c_GAM_wndText *m_120;           // +0x120
    c_GAM_wndText *m_124;           // +0x124
    int _128[0x4d];
    c_GAM_grid *m_25c;              // +0x25c
    int _260[0x8b];
    int m_48c;                      // +0x48c
    int _490;
    unsigned int m_494;             // +0x494
    unsigned int m_498;             // +0x498
    unsigned short *m_49c;          // +0x49c
    int m_4a0, m_4a4, m_4a8, m_4ac, m_4b0, m_4b4, m_4b8, m_4bc;
    int m_4c0, m_4c4, m_4c8;
    unsigned int m_4cc;             // +0x4cc
    int m_4d0, m_4d4;
    int _4d8[0x16];
    c_GAM_font *m_530;              // +0x530
    c_GAM_font *m_534;
    c_GAM_font *m_538;
    c_GAM_font *m_53c;
    c_GAM_font *m_540;
    c_GAM_font *m_544;
    int _548[0xb];
    int m_574;                      // +0x574
    int m_578;                      // +0x578
};

// FUNCTION: GAME 0x100f6380
int c_GAM_mpWnd::Func_100f6380(s_GAM_srvInfo *v)
{
    s_GAM_cellIn cell;
    if (m_48c) {
        if (v->m_1c > m_498)
            return 0;
        if (m_494 && v->m_34 <= m_494)
            return 0;
        if (*m_49c && GAM_WcsCmp(m_49c, v->m_40))
            return 0;
        if (m_4a0 && !(v->m_38 & 4))
            return 0;
        if (m_4a8 && !(v->m_38 & 0x10))
            return 0;
        if (m_4ac && !(v->m_38 & 2))
            return 0;
        if (m_4b0 && v->m_20 != g_1071c11c)
            return 0;
        if (m_4b4 && (v->m_38 & 1))
            return 0;
        if (m_4b8 == 1 && !v->m_24)
            return 0;
        if (m_4b8 == 2 && v->m_24)
            return 0;
        if (m_4bc == 1 && !v->m_28)
            return 0;
        if (m_4bc == 2 && v->m_28)
            return 0;
        if (m_4a4 && v->m_34 >= v->m_30)
            return 0;
    }
    cell.m_00 = 0;
    cell.m_08 = g_1021e8fc;
    cell.m_04 = v;
    if (v->m_20 != g_1071c11c || v->m_34 >= v->m_30)
        cell.m_00 |= 2;
    int row = m_25c->Func_10016c90((int)&cell);
    if (v->m_38 & 2)
        m_25c->AddIcon(row, 0, m_530);
    else
        m_25c->AddIcon(row, 0, m_544);
    if (v->m_38 & 4)
        m_25c->AddIcon(row, 0, m_534);
    else
        m_25c->AddIcon(row, 0, m_544);
    if (v->m_38 & 1)
        m_25c->AddIcon(row, 0, m_538);
    else
        m_25c->AddIcon(row, 0, m_544);
    if (v->m_24)
        m_25c->AddIcon(row, 0, m_540);
    else
        m_25c->AddIcon(row, 0, m_544);
    cell.m_08 = v->m_44;
    m_25c->SetCell(row, m_4c0, &cell);
    cell.m_08 = v->m_4c;
    m_25c->SetCell(row, m_4c4, &cell);
    cell.m_08 = v->m_3c;
    m_25c->SetCell(row, m_4c8, &cell);
    char buf[16];
    GAM_sprintf(buf, "%d/%d", v->m_34, v->m_30);
    cell.m_08 = buf;
    m_25c->SetCell(row, m_4d0, &cell);
    if (m_4cc <= 4) {
        GAM_sprintf(buf, "%d", v->m_1c);
        cell.m_08 = buf;
        m_25c->SetCell(row, m_4cc, &cell);
    }
    m_574++;
    m_578 += v->m_34;
    unsigned short text[200];
    GAM_WSprintf(text, g_10207510, WTXT_Get(0x1906), m_578);
    m_124->SetTextW(text);
    GAM_WSprintf(text, g_10207510, WTXT_Get(0x1905), m_574);
    m_120->SetTextW(text);
    s_GAM_efArgs s;
    s.m_8 = m_4d4;
    s.m_0 = this;
    s.m_4 = m_25c;
    m_25c->SetCallback(GAM_100eeb10, &s);
    return 1;
}

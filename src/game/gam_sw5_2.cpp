// Multiplayer: ban by name, ban list, map end rule, kick dialog, votes, menu fade, copy progress.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
inline c_Vector3 operator*(const c_Vector3 &a, float k) { c_Vector3 r; r.x = a.x * k; r.y = a.y * k; r.z = a.z * k; return r; }
inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }

struct s_CNS_command {
    int m_id;
    int _04[2];
    char *m_name;
    int m_num;
    int *m_args;
};
struct INP_Mouse { int _00[0x2e]; int m_b8; };
__declspec(dllimport) void CNS_AddTxt(char *txt);
__declspec(dllimport) void CNS_AddCommand(s_CNS_command *c);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_CreateDirForFile(char *name);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) INP_Mouse *INP_GetMouseState();

struct s_GAM_act { int m_0; int _04[0xb3]; struct { int _00[2]; float m_8; float m_c; } *m_2d0; };
struct s_GAM_mpPl {
    int m_id;
    int _04[4];
    int m_team;                     // +0x14
    int _18[4];
    char m_name[0xcc];              // +0x28
    s_GAM_act *m_act;               // +0xf4
};
struct s_GAM_cliRec {
    int _00[2];
    int m_id;
    int _0c;
    int m_10;
    int _14[11];
};
struct s_GAM_cliTab {
    int IsAdmin(int id)
    {
        for (unsigned int i = 0; i < m_num; i++)
            if (m_rec[i].m_id == id)
                return m_rec[i].m_10;
        return 0;
    }
    unsigned int m_num;
    s_GAM_cliRec m_rec[64];
};
class c_GAM_kickList {
public:
    void Add(int id, char c);                       // 0x1016bc50
};
struct s_GAM_cmdS2 { int m_id; char *m_arg; int m_hours; };
class c_GAM_drvQ {
public:
    virtual void V0();
    virtual void V1();
    virtual int GetY();               // +0x08
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual HWND GetWnd();            // +0x60
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void Fade();              // +0x238
};
struct s_GAM_plyF { int _00[0x32]; int m_c8; };

extern s_GAM_mpPl *g_107ae9c8[64];
extern s_GAM_cliTab g_107bf210;
extern c_GAM_kickList g_107c03b0;
extern c_GAM_drvQ *g_1077748c;
extern s_GAM_plyF *g_1080d458;
extern HANDLE g_1077774c;
extern int g_1020da78;
extern int g_10777f6c;

s_GAM_mpPl *GAM_MpPl(int id);                       // 0x1014b590
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
void GAM_SendEvent(int id, int a, int b, int c, int d); // 0x10166440
void GAM_BanCmd(int id, unsigned int hours, int srv, int to); // 0x10143f90
void GAM_BanIpCmd(int id, unsigned int hours, int srv, int to); // 0x10144270
void GAM_VoteYes(int id);                           // 0x10165c20
void GAM_SetEndRule(int kind, int num);             // 0x10169340

// FUNCTION: GAME 0x10144120
void GAM_BanNameCmd(s_GAM_cmdS2 *c, int srv, int to)
{
    char msg[0x100];
    char name[0x100];
    char find[0x100];
    int found = 0;
    strcpy(find, c->m_arg);
    COM_TXT_ConvertToSmallCaseString(find);
    for (unsigned int i = 0; i < 64; i++) {
        if (g_107ae9c8[i]) {
            strcpy(name, g_107ae9c8[i]->m_name);
            COM_TXT_ConvertToSmallCaseString(name);
            if (COM_TXT_strings_same(name, find)) {
                if (found) {
                    sprintf(msg, "More %s players found. Use list command and player id please.", name);
                    CNS_AddTxt(msg);
                    return;
                }
                found = g_107ae9c8[i]->m_id;
            }
        }
    }
    if (found) {
        GAM_BanCmd(found, c->m_hours, srv, to);
        return;
    }
    sprintf(msg, "%s not found. Use list command and player id please.", c->m_arg);
    CNS_AddTxt(msg);
}

// FUNCTION: GAME 0x10144610
void GAM_BanIpNameCmd(s_GAM_cmdS2 *c, int srv, int to)
{
    char msg[0x100];
    char name[0x100];
    char find[0x100];
    int found = 0;
    strcpy(find, c->m_arg);
    COM_TXT_ConvertToSmallCaseString(find);
    for (unsigned int i = 0; i < 64; i++) {
        if (g_107ae9c8[i]) {
            strcpy(name, g_107ae9c8[i]->m_name);
            COM_TXT_ConvertToSmallCaseString(name);
            if (COM_TXT_strings_same(name, find)) {
                if (found) {
                    sprintf(msg, "More %s players found. Use list command and player id please.", name);
                    CNS_AddTxt(msg);
                    return;
                }
                found = g_107ae9c8[i]->m_id;
            }
        }
    }
    if (found) {
        GAM_BanIpCmd(found, c->m_hours, srv, to);
        return;
    }
    sprintf(msg, "%s not found. Use list command and player id please.", c->m_arg);
    CNS_AddTxt(msg);
}

inline void GAM_AdmFwd(int to, void *cmd, int n)
{
    char m[100];
    int *c = (int *)cmd;
    if (to && c[0]) {
        m[0] = 0x58;
        m[1] = (char)n;
        m[2] = 0;
        *(int *)(m + 3) = c[0];
        for (int i = 0; i < n; i++)
            ((int *)(m + 7))[i] = c[i + 1];
        GAM_CliSend(to, m, 7 + 4 * n, 1, 0);
    }
}

struct s_GAM_mapDef;
class c_GAM_mapList {
public:
    int SetKind(unsigned int i, int kind, int num); // 0x10102750
    int GetCur(s_GAM_mapDef **b, int *kind, int *num); // 0x10102650
    unsigned int Cur();                             // 0x10102d40
};
extern c_GAM_mapList *g_10777f80;
struct s_GAM_ruleCmd { int m_id; unsigned int m_map; int m_kind; int m_num; };

// FUNCTION: GAME 0x10145230
void GAM_MapRuleCmd(s_GAM_ruleCmd *c, int srv, int to)
{
    int kind;
    int cnt;
    if (!srv) {
        GAM_AdmFwd(to, c, 3);
        return;
    }
    if (g_10777f6c) {
        if (to)
            GAM_SendEvent(to, 0x1d, 0, 1, 0);
        else
            GAM_SendEvent(0, 0x1d, 0, 0, 1);
        return;
    }
    int num = c->m_num;
    switch (c->m_kind) {
    case 2:
        kind = 4;
        break;
    case 1:
        kind = 2;
        break;
    case 0:
        kind = 1;
        num *= 60;
        break;
    }
    if (g_10777f80->SetKind(c->m_map, kind, num)) {
        if (to)
            GAM_SendEvent(to, 0x1a, 2, 1, 0);
        else
            GAM_SendEvent(0, 0x1a, 2, 0, 1);
        return;
    }
    if (c->m_map == g_10777f80->Cur()) {
        GAM_SendEvent(2, 0x1a, 1, 1, 1);
        if (g_10777f80->GetCur(0, &kind, &cnt)) {
            COM_message("GNET_ML_ChangeEndRule() failed");
            return;
        }
        GAM_SetEndRule(kind, cnt);
    } else
        GAM_SendEvent(2, 0x1a, 0, 1, 1);
}

extern int g_1079ca78;

// FUNCTION: GAME 0x101454d0
void GAM_AddCheatCmds()
{
    char buf[0x100];
    int arg[20];
    s_CNS_command c;
    if (g_1079ca78)
        return;
    g_1079ca78 = 1;
    sprintf(buf, "Ch%ss %sab%s", "eat", "en", "led");
    CNS_AddTxt(buf);
    memset(&c, 0, sizeof(c));
    sprintf(buf, "ch%smo", "tam");
    c.m_id = 100;
    c.m_name = buf;
    c.m_num = 0;
    CNS_AddCommand(&c);
    sprintf(buf, "c%sal", "hthe");
    c.m_id = 101;
    c.m_name = buf;
    c.m_num = 0;
    CNS_AddCommand(&c);
    sprintf(buf, "c%salt%s", "hthe", "eam");
    c.m_id = 102;
    c.m_name = buf;
    c.m_num = 0;
    CNS_AddCommand(&c);
    sprintf(buf, "ch%sena%s", "tgr", "des");
    c.m_id = 103;
    c.m_name = buf;
    c.m_num = 0;
    CNS_AddCommand(&c);
    sprintf(buf, "%stal%s", "ch", "lqf");
    c.m_id = 105;
    c.m_name = buf;
    c.m_num = 0;
    CNS_AddCommand(&c);
    sprintf(buf, "%sh%stej", "c", "tkos");
    c.m_id = 107;
    c.m_name = buf;
    c.m_num = 0;
    CNS_AddCommand(&c);
    sprintf(buf, "c%seap", "htw");
    c.m_id = 104;
    c.m_name = buf;
    c.m_args = arg;
    c.m_num = 1;
    arg[0] = 2;
    CNS_AddCommand(&c);
    sprintf(buf, "cht%s", "3pv");
    c.m_id = 106;
    c.m_name = buf;
    c.m_args = arg;
    c.m_num = 1;
    arg[0] = 2;
    CNS_AddCommand(&c);
    sprintf(buf, "cht%sib%ss", "cann", "al");
    c.m_id = 108;
    c.m_name = buf;
    c.m_num = 0;
    CNS_AddCommand(&c);
}

int GAM_ListHit(float x, float y, void *list);      // 0x10125140
struct s_GAM_kickEnt { int _00[10]; int m_id; int _2c; };
class c_GAM_kickDlg {
public:
    void Update(float dt);                          // 0x1013f330
    void Close()
    {
        m_open = 0;
        if (g_1080d458)
            g_1080d458->m_c8 |= 4;
    }
    int m_open;
    int m_id;
    int m_sel;
    s_GAM_kickEnt m_ent[64];
    int m_list[2];                  // +0xc0c
    unsigned int m_num;             // +0xc14
};

// FUNCTION: GAME 0x1013f330
void c_GAM_kickDlg::Update(float dt)
{
    POINT p;
    if (!m_open)
        return;
    GetCursorPos(&p);
    ScreenToClient(g_1077748c->GetWnd(), &p);
    p.y -= g_1077748c->GetY();
    m_sel = GAM_ListHit((float)p.x, (float)p.y, m_list);
    if (!m_id && m_sel == (int)m_num)
        m_sel = -1;
    if (m_sel < 0 || !INP_GetMouseState()->m_b8)
        return;
    if ((unsigned int)m_sel < m_num) {
        m_id = m_ent[m_sel].m_id;
        return;
    }
    if (m_sel == (int)m_num) {
        if (!m_id)
            return;
        if (!g_1020da78)
            GAM_VoteYes(m_id);
        else if (!g_107bf210.IsAdmin(m_id)) {
            char m[2];
            m[0] = 0x4d;
            m[1] = 3;
            GAM_NetSend(m_id, m, 2, 1, 0);
            g_107c03b0.Add(m_id, 3);
        }
        Close();
    } else
        Close();
}

class c_GAM_voteAct {
public:
    void Run();                                     // 0x1013fdc0
    void Update(float dt);                          // 0x1013fc10
    void Reset()
    {
        if (m_c) {
            HeapFree(g_1077774c, 0, m_c);
            m_c = 0;
        }
        m_4 = 0;
        m_8 = 0;
        m_10 = 0;
        m_14 = 0;
        m_18 = 0;
        m_1c = 0;
        m_20 = 0;
        m_24 = 0;
        m_28 = 0;
        m_2c = 0;
    }
    int _00;
    int m_4;
    int m_8;
    int *m_c;
    int m_10, m_14, m_18, m_1c;
    unsigned int m_20;
    int m_24, m_28;
    float m_2c;
};
inline float VRat(float a, float b) { return a / b; }
inline unsigned int GAM_NumPlayers()
{
    unsigned int n = 0;
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id)
            n++;
    return n;
}

// FUNCTION: GAME 0x1013fc10
void c_GAM_voteAct::Update(float dt)
{
    if (!m_4)
        return;
    m_2c -= dt;
    if (m_2c < 0.0f) {
        if (g_1020da78) {
            unsigned int n = GAM_NumPlayers();
            if (n && (float)((double)m_20 / (double)n) >= 0.49f)
                Run();
        }
        Reset();
    }
    switch (m_4) {
    case 1:
        if (!GAM_MpPl(*m_c))
            Reset();
        break;
    }
}

#define MB(v) ((v) * (1.0f / 1048576.0f))
extern HWND g_1077773c;
extern HWND g_10777740;
extern HWND g_10777744;
extern unsigned int g_10777738;
extern unsigned int g_1077833c;
extern unsigned int g_10778674;
extern unsigned int g_107790d8;
extern unsigned int g_10777854;
extern unsigned int g_10777d24;

// STUB: GAME 0x1013b0c0 one lea/fstp pair scheduled the other way round
void GAM_CopyProgress(char *text)
{
    char buf[0x100];
    SetWindowTextA(g_1077773c, text);
    if (g_1077833c > 0) {
        sprintf(buf, "copied / checked / total files :   %d / %d / %d", g_107790d8, g_10778674, g_10777738);
        SetWindowTextA(g_10777740, buf);
        sprintf(buf, "copied / checked / total MB:   %2.1f / %2.1f / %2.1f", MB(g_10777d24), MB(g_1077833c), MB(g_10777854));
        SetWindowTextA(g_10777744, buf);
    } else {
        sprintf(buf, "files : %d", g_10777738);
        SetWindowTextA(g_10777740, buf);
        sprintf(buf, "MBs: %2.1f", MB(g_10777854));
        SetWindowTextA(g_10777744, buf);
    }
}

struct s_GAM_evt16 {
    int m_type;
    char *m_id;
    char *m_ip;
    float m_secs;
    int m_kind;
    int m_done;
    int _18[94];
};
class c_GAM_evtQ {
public:
    void Push(s_GAM_evt16 *e);                      // 0x10112070
};
extern c_GAM_evtQ g_1071d050;
struct s_GAM_ban {
    void Set(char *name, char *ip, char *id, float secs); // 0x101410f0
    void Save(FILE *f);                             // 0x101412c0
    void Load(FILE *f);                             // 0x101411e0
    int Same(const s_GAM_ban &b)
    {
        return (m_key[0] == b.m_key[0] && m_key[1] == b.m_key[1] && m_key[2] == b.m_key[2]) || COM_TXT_strings_same(m_ip, b.m_ip);
    }
    void Free()
    {
        if (m_name) {
            HeapFree(g_1077774c, 0, m_name);
            m_name = 0;
        }
        if (m_ip) {
            HeapFree(g_1077774c, 0, m_ip);
            m_ip = 0;
        }
    }
    void *m_name;
    int _04;
    int m_key[3];
    int _14;
    char *m_ip;
    float m_time;
};
class c_GAM_banList {
public:
    void Add(char *name, char *ip, char *id, float secs, int kind); // 0x10141940
    int RemoveIp(char *ip);                         // 0x10141bd0
    int Load(char *name, unsigned int *num);        // 0x10141580
    void Update(float dt);                          // 0x101417c0
    void Remove(unsigned int i)
    {
        if (i < m_num) {
            s_GAM_ban *b = &m_arr[i];
            b->Free();
            m_num--;
            for (unsigned int j = i; j < m_num; j++)
                m_arr[j] = m_arr[j + 1];
            Save();
        }
    }
    void Save()
    {
        COM_CreateDirForFile("cfg\\ban2.dat");
        SetFileAttributesA("cfg\\ban2.dat", FILE_ATTRIBUTE_NORMAL);
        FILE *f = fopen("cfg\\ban2.dat", "wb");
        if (f) {
            fwrite(&m_num, 1, 4, f);
            for (unsigned int i = 0; i < m_num; i++)
                m_arr[i].Save(f);
            fclose(f);
        }
    }
    float m_wait;
    unsigned int m_num;
    s_GAM_ban *m_arr;
};

// FUNCTION: GAME 0x10141940
void c_GAM_banList::Add(char *name, char *ip, char *id, float secs, int kind)
{
    s_GAM_evt16 e;
    e.m_type = 16;
    e.m_id = id;
    e.m_ip = ip;
    e.m_secs = secs;
    e.m_kind = kind;
    e.m_done = 0;
    g_1071d050.Push(&e);
    if (e.m_done)
        return;
    s_GAM_ban *n = (s_GAM_ban *)HeapAlloc(g_1077774c, 0, (m_num + 1) * sizeof(s_GAM_ban));
    if (m_num > 0)
        memcpy(n, m_arr, m_num * sizeof(s_GAM_ban));
    if (m_arr) {
        HeapFree(g_1077774c, 0, m_arr);
        m_arr = 0;
    }
    m_arr = n;
    m_arr[m_num].Set(name, ip, id, secs);
    m_num++;
    Save();
}

// FUNCTION: GAME 0x10141bd0
int c_GAM_banList::RemoveIp(char *ip)
{
    for (unsigned int i = 0; i < m_num; i++) {
        if (m_arr[i].m_ip && COM_TXT_strings_same(ip, m_arr[i].m_ip)) {
            Remove(i);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10141580
int c_GAM_banList::Load(char *name, unsigned int *num)
{
    FILE *f = fopen(name, "rb");
    int added = 0;
    if (f) {
        unsigned int n;
        fread(&n, 1, 4, f);
        *num = n;
        if (n) {
            s_GAM_ban *a = (s_GAM_ban *)HeapAlloc(g_1077774c, 0, (m_num + n) * sizeof(s_GAM_ban));
            if (m_num)
                memcpy(a, m_arr, m_num * sizeof(s_GAM_ban));
            if (m_arr) {
                HeapFree(g_1077774c, 0, m_arr);
                m_arr = 0;
            }
            m_arr = a;
            unsigned int k = m_num;
            for (unsigned int i = 0; i < n; i++) {
                m_arr[k].Load(f);
                for (unsigned int j = 0; j < m_num; i++)
                    if (m_arr[k].Same(m_arr[0]))
                        break;
                if (j < m_num)
                    m_arr[k].Free();
                else {
                    k++;
                    added++;
                }
            }
            m_num = k;
        }
        fclose(f);
        Save();
    } else {
        *num = 0;
    }
    return added;
}

// FUNCTION: GAME 0x101417c0
void c_GAM_banList::Update(float dt)
{
    m_wait -= dt;
    if (m_wait > 0.0f)
        return;
    m_wait = 120.0f;
    for (unsigned int i = 0; i < m_num; i++) {
        if (m_arr[i].m_time > 0.0f) {
            m_arr[i].m_time -= 120.0f;
            if (m_arr[i].m_time <= 0.0f) {
                m_num--;
                m_arr[i].Free();
                m_arr[i] = m_arr[m_num];
                i--;
            }
        }
    }
    Save();
}

void GAM_Tick();                                    // 0x100dd1a0
void GAM_Tick1();                                   // 0x100dd1a0
void GAM_Tick2();                                   // 0x100dd1a0
extern float g_107781bc;
extern float g_10777648;
extern int g_10779254;
extern int g_10777858;
extern c_Vector3 g_10778178;
class c_GAM_menuFade {
public:
    void Update(float dt);                          // 0x10139b50
    float m_0, m_4, m_8, m_c;
    c_Vector3 m_10;
    c_Vector3 m_1c;
    c_Vector3 m_28;
    int m_34;
    float m_38;
};
inline c_Vector3 V_Lerp(const c_Vector3 &a, const c_Vector3 &b, float t) { return b * t + a * (1.0f - t); }

// FUNCTION: GAME 0x10139b50
void c_GAM_menuFade::Update(float dt)
{
    float a = (float)pow(0.30000001192092896, dt);
    float k = 1.0f - a;
    m_0 = k * m_8 + a * m_0;
    m_4 = k * m_c + a * m_4;
    g_107781bc = m_4;
    g_10777648 = m_0;
    if (m_38 > 0.0f) {
        m_38 += dt;
        if (m_38 > 1.0f) {
            m_38 = -1.0f;
            switch (m_34) {
            case 3:
                GAM_Tick();
                g_1077748c->Fade();
                g_10779254 = 4;
                g_10777858 = 8;
                break;
            case 2:
                GAM_Tick2();
                g_1077748c->Fade();
                g_10779254 = 4;
                g_10777858 = 8;
                break;
            case 1:
                GAM_Tick1();
                g_1077748c->Fade();
                g_10779254 = 4;
                g_10777858 = 8;
                break;
            }
            m_1c = m_28;
        } else
            m_1c = V_Lerp(m_10, m_28, m_38);
    } else if (m_38 < 0.0f) {
        m_38 += dt;
        if (m_38 > 0.0f)
            m_38 = 0.0f;
        m_1c = V_Lerp(m_10, m_28, -m_38);
    }
    g_10778178 = m_1c;
}

void GAM_ActHeal(s_GAM_act *a, s_GAM_act *b, float v, int kind); // 0x101140a0
struct s_GAM_auraEnt { int _00; int m_id; int m_kind; float m_a; float m_b; };
class c_GAM_auras {
public:
    void Apply(s_GAM_mpPl *pl, int kind, float k);  // 0x101273a0
    unsigned int m_num;
    s_GAM_auraEnt m_ent[64];
};

// FUNCTION: GAME 0x101273a0
void c_GAM_auras::Apply(s_GAM_mpPl *pl, int kind, float k)
{
    for (unsigned int i = 0; i < m_num; i++) {
        if (m_ent[i].m_kind == kind) {
            s_GAM_mpPl *p = GAM_MpPl(m_ent[i].m_id);
            if (p && p != pl && p->m_team == pl->m_team) {
                float r;
                switch (kind) {
                case 3:
                    if (p->m_act && p->m_act->m_0 == 1) {
                        r = m_ent[i].m_a / m_ent[i].m_b;
                        if (r > 1.0f)
                            r = 1.0f;
                        GAM_ActHeal(pl->m_act, p->m_act, r * k, 3);
                    }
                    break;
                case 2:
                    if (p->m_act && p->m_act->m_0 == 1 && p->m_act->m_2d0->m_8 < p->m_act->m_2d0->m_c) {
                        r = m_ent[i].m_a / m_ent[i].m_b;
                        if (r > 1.0f)
                            r = 1.0f;
                        GAM_ActHeal(pl->m_act, p->m_act, r * k, 2);
                    }
                    break;
                }
            }
        }
    }
}

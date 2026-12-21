// Multiplayer: game menu update, round time messages.
#include <windows.h>
#include <wchar.h>

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
void GAM_TimeMsg(unsigned short id);                // 0x10165620
int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800

class c_GAM_kickDlg {
public:
    void Update(float dt);                          // 0x1013f330
};
class c_GAM_client {
public:
    void Send1f(char v);                            // 0x10163310
    int m_id;
};
extern int g_10777f70;
extern int g_107c0f4c;
extern int g_1020db44;
extern int g_1020da80;
extern c_GAM_kickDlg g_10797180;
extern c_GAM_client *g_107c0fa0;

class c_GAM_joinMenu {
public:
    void Update(float dt);                          // 0x1013e0a0
    void Input(float dt);                           // 0x1013de10
    void Join(int a);                               // 0x1013cf00
    void SetPage(int a, int b);                     // 0x1013da00
    int m_state;
    int m_4;
    int _08[0x86];
    int m_220;
    int m_224;
    float m_228;
};

// FUNCTION: GAME 0x1013e0a0
void c_GAM_joinMenu::Update(float dt)
{
    if (g_10777f70) {
        m_state = 0;
        return;
    }
    g_10797180.Update(dt);
    if (!g_107c0f4c && (!g_107c0fa0 || !g_107c0fa0->m_id))
        return;
    if (!m_224)
        Input(dt);
    switch (m_state) {
    case 5:
        m_228 -= dt;
        if (m_228 < 0.0f) {
            m_state = 0;
            Join(1);
        }
        break;
    case 4:
        if (!g_107c0fa0 || !g_107c0fa0->m_id)
            break;
        COM_EXCP_SetProc(2, 3);
        g_107c0fa0->Send1f((unsigned char)m_4);
        m_state = 0;
        break;
    case 1:
        if (g_1020db44 && m_4 && !g_1020da80)
            break;
        switch (m_220) {
        case 1:
            SetPage(3, 0);
            break;
        case 0:
            SetPage(1, 0);
            break;
        }
        break;
    }
}

#pragma pack(push, 1)
struct s_GAM_msgTime {
    char m_type;
    char m_1;
    char m_kind;
    unsigned int m_limit;
    float m_time;
};
#pragma pack(pop)
extern unsigned int g_10777f88;
extern int g_10777f84;
class c_GAM_roundTime {
public:
    void Set(float t, int kind);                    // 0x1013f030
    void Send()
    {
        s_GAM_msgTime m;
        m_wait = 20.0f;
        m.m_type = 8;
        m.m_1 = (char)g_10777f84;
        m.m_limit = g_10777f88;
        m.m_time = m_time;
        m.m_kind = (char)m_kind;
        GAM_NetSend(2, &m, 11, 1, 0);
    }
    float m_wait;
    float m_time;
    int m_kind;
};

// FUNCTION: GAME 0x1013f030
void c_GAM_roundTime::Set(float t, int kind)
{
    float a = (float)g_10777f88 - m_time;
    float b = (float)g_10777f88 - t;
    if (a > 60.0f && b <= 60.0f)
        GAM_TimeMsg(0x3fb);
    if (a > 30.0f && b <= 30.0f)
        GAM_TimeMsg(0x3fc);
    if (a > 10.0f && b <= 10.0f)
        GAM_TimeMsg(0x3fd);
    m_time = t;
    if (m_kind != kind) {
        m_kind = kind;
        Send();
    }
}

class c_GAM_drvK {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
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
    virtual int GetW();               // +0x3c
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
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
    virtual float TextW(int font, float s, unsigned short *txt); // +0x100
};
extern c_GAM_drvK *g_1077748c;
extern int g_107c0f58;
class c_GAM_voting {
public:
    int Answer(char *txt);                          // 0x1013f950
};
extern c_GAM_voting g_1079ca30;
void GAM_SendChat(int kind, char *txt);             // 0x10163850
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long buf);
__declspec(dllimport) void INP_ClearKey(unsigned long k);
__declspec(dllimport) void INP_Check(float t, unsigned long a);

class c_GAM_chatIn {
public:
    void Key(int key);                              // 0x1013e380
    int m_open;
    int m_kind;
    unsigned int m_len;
    char m_buf[0x80];
};

// FUNCTION: GAME 0x1013e380
void c_GAM_chatIn::Key(int key)
{
    unsigned short w[0xc0];
    if (!m_open)
        return;
    if (g_107c0f58 != 8) {
        m_open = 0;
        return;
    }
    switch (key) {
    default:
        if (m_len < 0x7f) {
            swprintf(w, UNI_AnsiToUniBuf("%s %S", 0), WTXT_Get(m_kind + 0x43e), m_buf);
            float len = g_1077748c->TextW(0, 1.0f, w);
            if ((unsigned int)(g_1077748c->GetW() - 30) > len && key >= 0x20 && key <= 0x7e) {
                m_buf[m_len] = (char)key;
                m_len++;
                m_buf[m_len] = 0;
            }
        }
        break;
    case 0x1b:
        m_open = 0;
        INP_Check(0.001f, 0);
        INP_ClearKey(1);
        break;
    case 0xd:
        INP_ClearKey(0x9c);
        INP_ClearKey(0x1c);
        if (g_1079ca30.Answer(m_buf))
            GAM_SendChat(m_kind, m_buf);
        m_open = 0;
        break;
    case 8:
        if (m_len > 0)
            m_len--;
        m_buf[m_len] = 0;
        break;
    }
}

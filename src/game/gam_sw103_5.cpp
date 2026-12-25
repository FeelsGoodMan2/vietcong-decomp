// Editor/scene: fills an entity slot with a new node of one of the 16 kinds.
#include <windows.h>
#include <string.h>

struct s_NOD {
    int _00[0x16];
    unsigned int m_58;
    int _5c[15];
    int m_98;
};
class c_POS;
__declspec(dllimport) void COM_TXT_ReleativeToDir(char *s, char *dir);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *parent, c_POS *pos, unsigned long f);
__declspec(dllimport) s_NOD *BES_NOD_CreateEmptyBES();
__declspec(dllimport) s_NOD *BES_NOD_CreateDummy();
__declspec(dllimport) s_NOD *BES_NOD_CreateScrHelper();
__declspec(dllimport) s_NOD *BES_NOD_CreateLevelItem();
__declspec(dllimport) s_NOD *BES_NOD_CreateLight(unsigned long f);
__declspec(dllimport) s_NOD *BES_NOD_CreateEvent(unsigned long f);
__declspec(dllimport) s_NOD *BES_NOD_CreateWaypoint(unsigned long f);
__declspec(dllimport) s_NOD *BES_NOD_CreateUserDefined(unsigned long type);
__declspec(dllimport) s_NOD *BES_NOD_CreateSndSw(unsigned long f);
__declspec(dllimport) s_NOD *BES_NOD_CreateWorldSector();
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);

struct s_ED_cmd {
    int m_size;
    s_ED_cmd *m_next;
    s_ED_cmd *m_prev;
    int m_type;
    int m_time;
    int m_14;                                       // slot
};
struct s_ED_cmdV : s_ED_cmd { int m_18; };
struct s_ED_cmdS : s_ED_cmd { char m_18[4]; };
extern HANDLE g_1077774c;
extern int g_1054dac4;                              // no undo records while not 0
extern s_ED_cmd *g_1054ef00;
extern int g_1025324c;
extern s_ED_cmd *g_1054eef8;
extern s_ED_cmd *g_1054eefc;
extern unsigned int g_1054eee8;
extern char g_102535dc[];
extern int g_1022cb18[23];                          // kinds shown by the editor

struct s_ED_file { char *m_0; s_NOD *m_4; };
class c_ED_ent_list {
public:
    s_NOD *LoadBES(char *name);                     // 0x10049fb0
    s_NOD *FindBES(char *name)
    {
        char s[256];
        strcpy(s, name);
        COM_TXT_ConvertToSmallCaseString(s);
        for (unsigned int i = 0; i < m_c; i++)
            if (COM_TXT_strings_same(s, m_4[i].m_0))
                return m_4[i].m_4;
        return 0;
    }
    int m_0;
    s_ED_file *m_4;
    unsigned int m_8;
    unsigned int m_c;
    int _10[4];
    s_NOD *m_20;
};
extern c_ED_ent_list g_1022fc70;

__forceinline void ED_CmdFreeList(s_ED_cmd *p)
{
    if (p) {
        do {
            s_ED_cmd *n = p->m_next;
            if (p)
                HeapFree(g_1077774c, 0, p);
            p = n;
        } while (p);
    }
}
__forceinline void ED_CmdLink(s_ED_cmd *c)
{
    if (g_1054ef00) {
        ED_CmdFreeList(g_1054ef00);
        g_1054ef00 = NULL;
    }
    c->m_time = g_1025324c;
    if (g_1054eef8) {
        g_1054eefc->m_next = c;
        c->m_prev = g_1054eefc;
        c->m_next = NULL;
        g_1054eefc = c;
    } else {
        g_1054eefc = c;
        g_1054eef8 = c;
        c->m_next = NULL;
        c->m_prev = NULL;
    }
    g_1054eee8 |= 3;
}
__forceinline void ED_CmdNew(int type, int id)
{
    s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_cmd));
    c->m_size = sizeof(s_ED_cmd);
    c->m_type = type;
    c->m_14 = id;
    ED_CmdLink(c);
}
__forceinline void ED_CmdNew(int type, int id, int v)
{
    s_ED_cmdV *c = (s_ED_cmdV *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_cmdV));
    c->m_size = sizeof(s_ED_cmdV);
    c->m_type = type;
    c->m_14 = id;
    c->m_18 = v;
    ED_CmdLink(c);
}
struct s_ED_slot {
    int Load(unsigned int id, int a, char *name, int b);
    void Init();                                    // 0x100428d0
    char *m_0;                                      // BES file
    void *m_4;                                      // bounding box
    s_NOD *m_8;
};

// STUB: GAME 0x10043bf0 tail merging of the inlined undo records, logic complete
int s_ED_slot::Load(unsigned int id, int a, char *name, int b)
{
    m_8 = 0;
    m_4 = 0;
    switch (a) {
    case 0: {
        char path[1024];                            // not set for an empty name, the undo record copies it all the same
        if (!name[0]) {
            m_0 = (char *)HeapAlloc(g_1077774c, 0, strlen("emptyBES") + 1);
            strcpy(m_0, "emptyBES");
            m_8 = BES_NOD_CreateEmptyBES();
        } else {
            strcpy(path, name);
            COM_TXT_ReleativeToDir(path, g_102535dc);
            s_NOD *n = g_1022fc70.FindBES(path);
            if (!n) {
                n = g_1022fc70.LoadBES(path);
                if (!n)
                    return 0;
            }
            m_0 = (char *)HeapAlloc(g_1077774c, 0, strlen(path) + 1);
            strcpy(m_0, path);
            m_8 = BES_NOD_Duplicate(n, 0, 0, 0);
        }
        if (!g_1054dac4) {
            int len = strlen(path);
            s_ED_cmdS *c = (s_ED_cmdS *)HeapAlloc(g_1077774c, 0, len + sizeof(s_ED_cmdS));
            c->m_size = len + sizeof(s_ED_cmdS);
            c->m_type = 2;
            c->m_14 = id;
            memcpy(c->m_18, path, len + 1);
            ED_CmdLink(c);
        }
        break;
    }
    case 1:
        m_8 = BES_NOD_CreateDummy();
        if (!g_1054dac4)
            ED_CmdNew(0x28, id);
        break;
    case 0xa:
        m_8 = BES_NOD_CreateScrHelper();
        break;
    case 0xe:
        m_8 = BES_NOD_CreateLevelItem();
        break;
    case 7:
        m_8 = BES_NOD_CreateDummy();
        if (!g_1054dac4)
            ED_CmdNew(0x31, id);
        break;
    case 2:
        m_8 = BES_NOD_CreateLight(b);
        if (!g_1054dac4) {
            s_ED_cmd *c = (s_ED_cmd *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_cmd));
            c->m_size = sizeof(s_ED_cmd);
            if (b & 1)
                c->m_type = 0x2a;
            else
                c->m_type = 0x29;
            c->m_14 = id;
            ED_CmdLink(c);
        }
        break;
    case 3:
        m_8 = BES_NOD_CreateEvent(b);
        if (!g_1054dac4)
            ED_CmdNew(0x2b, id);
        break;
    case 4:
        m_8 = BES_NOD_CreateWaypoint(b);
        if (!m_8)
            return 0;
        if (!g_1054dac4)
            ED_CmdNew(0x2e, id, b);
        break;
    case 5:
        m_8 = BES_NOD_CreateUserDefined(0x101);
        if (!g_1054dac4)
            ED_CmdNew(0x2d, id, 5);
        break;
    case 8:
        m_8 = BES_NOD_CreateUserDefined(0x102);
        if (!g_1054dac4)
            ED_CmdNew(0x2d, id, 8);
        break;
    case 9:
        m_8 = BES_NOD_CreateWorldSector();
        if (m_8)
            m_8->m_98 = id;
        break;
    case 6:
        m_8 = BES_NOD_CreateSndSw(b);
        if (!g_1054dac4)
            ED_CmdNew(0x30, id, b);
        break;
    case 0xb:
        m_8 = BES_NOD_CreateUserDefined(0x103);
        break;
    case 0xc:
        m_8 = BES_NOD_CreateUserDefined(0x104);
        break;
    case 0xd:
        m_8 = BES_NOD_CreateUserDefined(0x105);
        break;
    case 0xf:
        m_8 = BES_NOD_CreateUserDefined(0x106);
        break;
    }
    BES_NOD_SetParent(m_8, g_1022fc70.m_20);
    m_8->m_58 |= 8;
    m_4 = HeapAlloc(g_1077774c, 0, 0x18);
    Init();
    switch (a) {
    case 0:
        g_1022cb18[0] = 1;
        return 1;
    case 1:
    case 7:
        g_1022cb18[1] = 1;
        return 1;
    case 2:
        g_1022cb18[2] = 1;
        return 1;
    case 3:
        g_1022cb18[4] = 1;
        return 1;
    case 4:
        g_1022cb18[5] = 1;
        return 1;
    case 6:
        g_1022cb18[11] = 1;
        return 1;
    case 5:
        g_1022cb18[6] = 1;
        return 1;
    case 8:
        g_1022cb18[15] = 1;
        return 1;
    case 0xa:
        g_1022cb18[17] = 1;
        return 1;
    case 0xb:
        g_1022cb18[18] = 1;
        return 1;
    case 0xc:
        g_1022cb18[19] = 1;
        return 1;
    case 0xd:
        g_1022cb18[21] = 1;
        return 1;
    case 0xe:
        g_1022cb18[20] = 1;
        return 1;
    case 0xf:
        g_1022cb18[22] = 1;
        break;
    }
    return 1;
}

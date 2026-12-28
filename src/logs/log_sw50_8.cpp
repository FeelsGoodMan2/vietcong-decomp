// logs.dll: script objects (constructors, destructor and loading).
#include <windows.h>
#include <string.h>

void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
int BF_FileExist(char *name); // 0x1001c750
int SCR_LoadScript(char *name);
int SCR_EnableFnToScript(int h, char *name, void *fn);
void *SCR_ExecScript(int h, ...);
int SCR_DeleteScript(int h);

struct s_SdbBlock {
    int _00[0x1c / 4];
    int *m_1c;                  // +0x1c
    int m_20;                   // +0x20
};

struct s_ScriptSlot {           // 0x18
    s_SdbBlock *m_p;
    int _04[5];
};

extern int g_110a15c8;
extern int g_1106f948[];
extern s_ScriptSlot g_110a0868[];
extern int g_101840c0;

class c_LogScript;

class c_LogVarTab {
public:
    int m_0, m_4, m_8;
    void *m_c;                  // +0x0c
    void *m_10;                 // +0x10
    void *m_14;                 // +0x14
    void *m_18;                 // +0x18
    int m_1c, m_20, m_24, m_28, m_2c;
    int m_n;                    // +0x30
    int _34[3];
    char *m_40;                 // +0x40

    c_LogVarTab() {}
    c_LogVarTab(c_LogScript *src, void *data); // 0x100f10c0
    ~c_LogVarTab() { M_100f4290(); }
    void M_100f0e20(char *buf, int *table, unsigned int mode); // 0x100f0e20
    int M_100f12c0(char *name, void *value); // 0x100f12c0
    void M_100f4290(); // 0x100f4290
};

class c_LogScript : public c_LogVarTab {
public:
    int m_44;                   // +0x44
    c_LogScript *m_48;          // +0x48
    c_LogScript *m_4c;          // +0x4c
    char m_name[0x104];         // +0x50
    int m_154;                  // +0x154

    c_LogScript(char *name, int id, void *data);
    __forceinline c_LogScript(c_LogScript *src, int id, void *data) : c_LogVarTab(src, data)
    {
        strcpy(m_name, src->m_name);
        m_154 = 1;
        m_44 = id;
        m_4c = 0;
        m_48 = 0;
    }
    ~c_LogScript();
};

extern c_LogScript *g_110a15cc;

// FUNCTION: LOGS 0x10129190
c_LogScript::~c_LogScript()
{
    M_100f4290();
    m_44 = -1;
    m_4c = 0;
    m_48 = 0;
}

// FUNCTION: LOGS 0x101290a0
c_LogScript::c_LogScript(char *name, int id, void *data)
{
    void *f = BF_FileOpen(name, 0);
    unsigned int size = (unsigned int)BF_FileSize(f);
    char *buf = new char[size];
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    int *table;
    if (!g_110a15c8)
        table = g_1106f948;
    else {
        s_SdbBlock *b = g_110a0868[g_110a15c8].m_p;
        table = b->m_1c + b->m_20;
    }
    M_100f0e20(buf, table, (unsigned int)data);
    delete buf;
    strcpy(m_name, name);
    m_44 = id;
    m_4c = 0;
    m_48 = 0;
    m_154 = 1;
}

static __inline c_LogScript *LOG_FindScript(int h)
{
    for (c_LogScript *s = g_110a15cc; s; s = s->m_48)
        if (s->m_44 == h)
            return s;
    return 0;
}

static __inline void LOG_Enable(int h, char *name, void *fn)
{
    c_LogScript *s = LOG_FindScript(h);
    if (s)
        s->M_100f12c0(name, fn);
}

static __inline char *LOG_SdbName(const char *name)
{
    int len = strlen(name);
    char *p = new char[len + 4];
    strcpy(p, name);
    for (; len > 0; len--) {
        if (p[len - 1] == '.') {
            p[len++] = 's';
            p[len++] = 'd';
            p[len] = 'b';
            p[len + 1] = 0;
            return p;
        }
    }
    return 0;
}

static __inline void *LOG_FindData(const char *name)
{
    for (c_LogScript *s = g_110a15cc; s; s = s->m_48)
        if (strcmp(s->m_name, name) == 0)
            return s->m_14;
    return 0;
}

static __inline void LOG_LinkScript(c_LogScript *s)
{
    g_101840c0++;
    if (!g_101840c0)
        g_101840c0 = 1;
    if (g_110a15cc) {
        s->m_48 = g_110a15cc;
        g_110a15cc->m_4c = s;
    }
    g_110a15cc = s;
}

// STUB: LOGS 0x10129210 complete logic; block layout of the inlined sdb name and search helpers
int SCR_LoadScript(char *name)
{
    if (!BF_FileExist(name))
        return 0;
    char *sdb = LOG_SdbName(name);
    void *data = 0;
    if (!sdb || !BF_FileExist(sdb))
        data = LOG_FindData(name);
    c_LogScript *s = new c_LogScript(name, g_101840c0, data);
    s->m_40 = sdb;
    LOG_LinkScript(s);
    LOG_Enable(s->m_44, "SCR_LoadScript(*char)int", SCR_LoadScript);
    LOG_Enable(s->m_44, "SCR_EnableFnToScript(int,*char,*void)int", SCR_EnableFnToScript);
    LOG_Enable(s->m_44, "SCR_ExecScript(int,...)*void", SCR_ExecScript);
    LOG_Enable(s->m_44, "SCR_DeleteScript(int)int", SCR_DeleteScript);
    return s->m_44;
}

// STUB: LOGS 0x10129450 complete logic; block layout of the inlined find, sdb name and search helpers
int SCR_LoadScript2(int h)
{
    c_LogScript *src = LOG_FindScript(h);
    if (!src)
        return 0;

    char *sdb = LOG_SdbName(src->m_name);
    void *data;
    if (sdb && BF_FileExist(sdb))
        data = 0;
    else
        data = LOG_FindData(src->m_name);

    if (sdb)
        delete sdb;

    c_LogScript *s = new c_LogScript(src, g_101840c0, data);
    LOG_LinkScript(s);
    return s->m_44;
}

// logs.dll: collision material loading and shader initialisation.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

extern HANDLE g_110cb9f0;

class c_COM_ColMat {
public:
    int _000[0x392];
    float m_e48;                // +0xe48
    float m_e4c;                // +0xe4c
    int _e50[28];
    c_COM_ColMat *m_ec0;        // +0xec0 wet variant

    void Load(char *name); // 0x1003ee10
};

extern c_COM_ColMat *g_10368de4[26][27];

int CRP_GetFilename(char *name, char *out, int f); // 0x1013c500
int BF_FileExist(char *name); // 0x1001c750

static __forceinline void ColMatFree(c_COM_ColMat *&slot)
{
    if (slot) {
        BES_FREE(slot->m_ec0);
        BES_FREE(slot);
    }
}

static __forceinline void ColMatMakeWet(c_COM_ColMat *m, c_COM_ColMat *src, char *name)
{
    BES_FREE(m->m_ec0);
    m->m_ec0 = (c_COM_ColMat *)HeapAlloc(g_110cb9f0, 0, sizeof(c_COM_ColMat));
    memcpy(m->m_ec0, src, sizeof(c_COM_ColMat));
    m->m_ec0->m_ec0 = 0;
    if (*name)
        m->m_ec0->Load(name);
}

static __forceinline void ColMatRelease(c_COM_ColMat *&slot)
{
    c_COM_ColMat *m = slot;
    if (m) {
        BES_FREE(m->m_ec0);
        BES_FREE(slot);
    }
}

// FUNCTION: LOGS 0x1003f8f0
void COM_ColMat_Init()
{
    char name[256];
    char crp[256];
    unsigned int i, j;
    char c1, c2;
    for (i = 0; i < 26; i++)
        for (j = 0; j < 27; j++)
            ColMatRelease(g_10368de4[i][j]);
    for (i = 0, c1 = 'a'; c1 <= 'z'; i++, c1++) {
        sprintf(name, "ini\\materials\\%c.txt", c1);
        CRP_GetFilename(name, crp, 1);
        if (!BF_FileExist(name) && !BF_FileExist(crp))
            continue;
        g_10368de4[i][0] = (c_COM_ColMat *)HeapAlloc(g_110cb9f0, 0, sizeof(c_COM_ColMat));
        memset(g_10368de4[i][0], 0, sizeof(c_COM_ColMat));
        g_10368de4[i][0]->m_e48 = 0.8f;
        g_10368de4[i][0]->m_e4c = 20.0f;
        g_10368de4[i][0]->Load(name);
        sprintf(name, "ini\\wetmaterials\\%c.txt", c1);
        if (BF_FileExist(name))
            ColMatMakeWet(g_10368de4[i][0], g_10368de4[i][0], name);
        for (j = 1, c2 = 'a'; c2 <= 'z'; j++, c2++) {
            sprintf(name, "ini\\materials\\%c%c.txt", c1, c2);
            CRP_GetFilename(name, crp, 1);
            if (!BF_FileExist(name) && !BF_FileExist(crp))
                continue;
            g_10368de4[i][j] = (c_COM_ColMat *)HeapAlloc(g_110cb9f0, 0, sizeof(c_COM_ColMat));
            memcpy(g_10368de4[i][j], g_10368de4[i][0], sizeof(c_COM_ColMat));
            g_10368de4[i][j]->m_ec0 = 0;
            g_10368de4[i][j]->Load(name);
            sprintf(name, "ini\\wetmaterials\\%c%c.txt", c1, c2);
            if (!BF_FileExist(name))
                *name = 0;
            if (g_10368de4[i][0]->m_ec0)
                ColMatMakeWet(g_10368de4[i][j], g_10368de4[i][0]->m_ec0, name);
            else
                ColMatMakeWet(g_10368de4[i][j], g_10368de4[i][j], name);
        }
    }
}

struct s_SHdesc {
    ulong m_[0x22];
};

class c_SH {
public:
    void Release(); // 0x10105300
};

class c_RenDev {
public:
#define V4(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
#define V64(n) V16(n##a) V16(n##b) V16(n##c) V16(n##d)
    V64(a) V16(b) V16(c) V4(d)
    virtual void e0();
    virtual ulong TexLoad(char *name, int a, int b);    // +0x194
    V64(f)
    virtual int CheckShader(c_SH *s, ulong *tex);       // +0x298
    virtual void SetShaders(c_SH **s, ulong *sb);       // +0x29c
};

extern c_RenDev *g_1036f8a0;
extern c_SH *g_10ff7870[80];
extern s_SHdesc *g_10ff79b0;
extern ulong g_10ff79b4[8];
extern ulong g_10ff79d8[2][10];

int LOG_100dd760(char *name); // 0x100dd760
c_SH *LOG_10104a10(s_SHdesc *d, int *err, int f); // 0x10104a10
void LOG_10104dc0(); // 0x10104dc0
int COM_SB_CreateFromFile(char *name, ulong *out); // 0x10105390
void COM_SB_Init(ulong id, char *name); // 0x101055e0
void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

#define LOADSB(x, k) \
    sprintf(name, "ini\\%s\\shader_%s.txt", "shaders2", x); \
    if (COM_SB_CreateFromFile(name, out)) { \
        g_10ff79d8[0][k] = out[0]; \
        g_10ff79d8[1][k] = out[1]; \
    }

// FUNCTION: LOGS 0x10104e00
int COM_SH_Init(int f)
{
    char name[96];
    char fname[64];
    ulong out[2];
    s_SHdesc desc;
    LOG_10104dc0();
    unsigned int i;
    for (i = 0; i < 8; i++) {
        sprintf(name, "dev\\validate%d.tga", i);
        if (!(g_10ff79b4[i] = g_1036f8a0->TexLoad(name, 0, 0)))
            break;
    }
    LOADSB("default", 0)
    LOADSB("defaultnoz", 1)
    LOADSB("defaultnozwrite", 6)
    LOADSB("hud", 2)
    LOADSB("fnt", 3)
    LOADSB("shadow", 4)
    LOADSB("drop", 5)
    LOADSB("add", 7)
    COM_SB_Init(8, "fntblend");
    g_1036f8a0->SetShaders(g_10ff7870, &g_10ff79d8[0][0]);
    memset(g_10ff7870, 0, sizeof(c_SH *) * 80);
    for (i = 0; i < 80; i++) {
        int done = 0;
        for (char c = 'a'; c <= 'o'; c++) {
            if (done)
                break;
            sprintf(fname, "ini\\%s\\shader_%d%c.txt", "shaders2", i, c);
            if (!BF_FileExist(fname))
                continue;
            memset(&desc, 0, sizeof(desc));
            g_10ff79b0 = &desc;
            int errors = LOG_100dd760(fname);
            if (errors)
                COM_message("Compiling file '%s' errors: %d", fname, errors);
            int err;
            c_SH *sh = LOG_10104a10(&desc, &err, f);
            g_10ff7870[i] = sh;
            if (!sh)
                continue;
            if (!err && !g_1036f8a0->CheckShader(sh, g_10ff79b4)) {
                if (g_10ff7870[i]) {
                    g_10ff7870[i]->Release();
                    g_10ff7870[i] = 0;
                }
                continue;
            }
            done = 1;
        }
        if (g_10ff7870[i])
            LG(3, "Shader %d ok", i);
        else
            LG(3, "Shader %d failed", i);
    }
    LOG_10104dc0();
    return 1;
}

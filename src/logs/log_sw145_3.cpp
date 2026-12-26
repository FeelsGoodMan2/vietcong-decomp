// logs.dll: identical folded stubs, a few small destructors and the grow type loader.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

struct jpeg_decompress_struct;

class c_ScrObj {
public:
    int m_refs;
    void Ref(); // 0x10034a90
};

struct s_NODm {
    void M_10034d00(void *p); // 0x10034d00
};

class s_COM_CBFH_DiferencesTable {
public:
    int m_count;                // +0x00
    int m_cap;                  // +0x04
    int m_hashSize;             // +0x08
    int HashSize(); // 0x100460e0
};

// FUNCTION: LOGS 0x10034a90
void c_ScrObj::Ref()
{
    m_refs++;
}

// FUNCTION: LOGS 0x10034d00
void s_NODm::M_10034d00(void *p)
{
}

// FUNCTION: LOGS 0x100460e0
int s_COM_CBFH_DiferencesTable::HashSize()
{
    return m_hashSize;
}

// FUNCTION: LOGS 0x1005cda0
void start_pass_dcolor(jpeg_decompress_struct *cinfo)
{
}

// FUNCTION: LOGS 0x1008d730
void *LOG_1008d730()
{
    return 0;
}

void MEM_Free(void *p); // 0x1012f5d0

struct s_LOG_10048c00 {
    int _00[2];
    s_LOG_10048c00 *m_8;        // +0x08
    int _0c[70];
    void *m_124;                // +0x124
    void *m_128;                // +0x128

    void *ScalarDtor(unsigned int flags); // 0x10048c00
};

// FUNCTION: LOGS 0x10048c00
void *s_LOG_10048c00::ScalarDtor(unsigned int flags)
{
    if (m_8) {
        m_8->ScalarDtor(1);
        m_8 = 0;
    }
    if (m_124) {
        MEM_Free(m_124);
        m_124 = 0;
    }
    if (m_128) {
        MEM_Free(m_128);
        m_128 = 0;
    }
    if (flags & 1)
        operator delete(this);
    return this;
}

class c_RenDev {
public:
#define V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define V50(p) V10(p##a) V10(p##b) V10(p##c) V10(p##d) V10(p##e)
    V50(a) V50(b) V50(c)
    V10(x) V10(y) V10(z)
    virtual void k0(); virtual void k1(); virtual void k2();
    virtual void FreeTex(int id);       // +0x2dc
};

struct s_BurnLights {
    int m_n;                    // +0x00
    void *m_4;                  // +0x04
    void *m_8;                  // +0x08
    void *m_c;                  // +0x0c
    int *m_10;                  // +0x10
    int _14[24];
};

extern s_BurnLights g_10249fe0;
extern c_RenDev *g_1036f8a0;

// FUNCTION: LOGS 0x10026e30
void LOG_10026e30()
{
    if (g_10249fe0.m_n > 0) {
        free(g_10249fe0.m_4);
        free(g_10249fe0.m_8);
        free(g_10249fe0.m_c);
        for (int i = 0; i < g_10249fe0.m_n; i++)
            g_1036f8a0->FreeTex(g_10249fe0.m_10[i]);
        free(g_10249fe0.m_10);
        g_10249fe0.m_n = 0;
    }
}

unsigned long BF_FileRead(void *f, void *buf, unsigned long n);
void *BF_FileOpen(char *name, unsigned long mode);
void BF_FileClose(void *f);
unsigned __int64 BF_FileSize(void *f);
int BF_FileExist(char *name);
void *INI_read(char *buf, unsigned long len, char *sect, char *fmt, unsigned long *n, int hex);
void INI_release(void *p); // 0x10068950

extern HANDLE g_110cb9f0;

struct s_COM_GROW_type {
    int m_id;                   // +0x00
    unsigned int m_flags;       // +0x04
    float m_density;            // +0x08
    float m_vis;                // +0x0c
    float m_aiVis;              // +0x10
    float m_aiVis2;             // +0x14

    void Load(unsigned long id, char *dir); // 0x1003fdd0
};

// STUB: LOGS 0x1003fdd0 argument load and store scheduling (emutest OK)
void s_COM_GROW_type::Load(unsigned long id, char *dir)
{
    char path[512];
    m_id = id;
    m_aiVis = 0;
    m_aiVis2 = 1.0f;
    m_flags = 0;
    m_density = 1024.0f;
    m_vis = 0;
    sprintf(path, "%s\\%c\\ini.txt", dir, (char)id);
    if (BF_FileExist(path)) {
        void *f = BF_FileOpen(path, 0);
        unsigned long size = (unsigned long)BF_FileSize(f);
        char *buf = (char *)HeapAlloc(g_110cb9f0, 0, size);
        BF_FileRead(f, buf, size);
        BF_FileClose(f);
        unsigned long n;
        float *v = (float *)INI_read(buf, size, "GROW_VISIBILITY", "f", &n, 0);
        if (n > 0)
            m_vis = v[0];
        INI_release(v);
        v = (float *)INI_read(buf, size, "GROW_DENSITY", "f", &n, 0);
        if (n > 0)
            m_density = v[0];
        INI_release(v);
        int *s = (int *)INI_read(buf, size, "GROW_SORT", "i", &n, 0);
        if (n > 0 && s[0])
            m_flags |= 1;
        INI_release(s);
        v = (float *)INI_read(buf, size, "GROW_AIVISIBILITY", "ff", &n, 0);
        if (n > 0) {
            m_aiVis = v[0];
            m_aiVis2 = v[1];
        }
        INI_release(v);
        if (buf)
            HeapFree(g_110cb9f0, 0, buf);
    }
}

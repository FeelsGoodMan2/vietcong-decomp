// logs.dll: grass, loading of the meshes, texture and parameter maps from <dir>\grass.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_NOD;
class c_POS;
struct s_GrassMapDesc {
    int m_n;                    // +0x00
    void *m_t;                  // +0x04
    int _08[40];
};
struct s_GrassMap;

struct s_bound {
    float m_v[7];
};

struct s_BF_FindFile {
    unsigned int m_size;        // +0x00
    unsigned int m_pos;         // +0x04
    unsigned char *m_buf;       // +0x08
    int m_0c;                   // +0x0c
};

#define V10(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();

class c_RenDev {
public:
    V10(v0) V10(v1) V10(v2) V10(v3) V10(v4) V10(v5) V10(v6) V10(v7) V10(v8) V10(v9)
    virtual void v100();
    virtual int LoadTex(char *name, int a, int b); // +0x194
    virtual void v102();
    virtual void FreeTex(int t); // +0x19c
};

extern HANDLE g_110cb9f0;
extern c_RenDev *g_1036f8a0;
extern float g_1036f828[];
#define g_1036f85c (*(float *)((char *)&g_1036f828 + 0x34))
#define g_1036f860 (*(float *)((char *)&g_1036f828 + 0x38))
#define g_1036f864 (*(float *)((char *)&g_1036f828 + 0x3c))

s_NOD *BES_Load(char *name, unsigned long flags, void *arg); // 0x1000c6c0
void BES_ReleaseNOD(s_NOD *n); // 0x1000cb30
s_NOD *BES_NOD_Duplicate(s_NOD *src, s_NOD *parent, c_POS *pos, unsigned long flags); // 0x10012e60
void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
char *BF_FindFirstFile(char *path, int mode, s_BF_FindFile *ff); // 0x1001cb70
char *BF_FindNextFile(s_BF_FindFile *ff); // 0x1001d4b0
int COL_CFaces_GetSceneBoundFromCfaceList(s_bound *b); // 0x100330c0
int LOG_100523d0(s_GrassMap *m, s_GrassMapDesc *d); // 0x100523d0

#define GRASS_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_Grass {
public:
    char _00[0xd0];
    unsigned int m_nNod;        // +0xd0
    s_NOD **m_nod;              // +0xd4
    s_NOD **m_list;             // +0xd8
    int m_tex;                  // +0xdc
    s_bound m_bound;            // +0xe0

    int M_10052bc0(char *name, s_GrassMapDesc *d); // 0x10052bc0
    int M_10053d30(s_GrassMapDesc *d); // 0x10053d30
    int M_10053ec0(char *name); // 0x10053ec0

    __forceinline void FreeNods()
    {
        for (unsigned int i = 0; i < m_nNod; i++) {
            BES_ReleaseNOD(m_nod[i]);
            BES_ReleaseNOD(m_list[i]);
        }
        GRASS_FREE(m_nod);
        GRASS_FREE(m_list);
    }
    __forceinline void FreeList()
    {
        for (unsigned int i = 0; i < m_nNod; i++)
            BES_ReleaseNOD(m_list[i]);
        GRASS_FREE(m_list);
    }
};

// FUNCTION: LOGS 0x10053ec0
int c_Grass::M_10053ec0(char *name)
{
    char path[512];
    unsigned int cap = 10;
    unsigned int i;

    m_list = (s_NOD **)HeapAlloc(g_110cb9f0, 0, cap * 4);
    if (!m_list)
        return -1;
    m_nNod = 0;
    sprintf(path, "%s\\grass\\*.BES", name);
    s_BF_FindFile ff;
    char *fn = BF_FindFirstFile(path, 0, &ff);
    if (fn) {
        unsigned int size = 40;
        do {
            if (m_nNod == cap) {
                size += 40;
                cap += 10;
                s_NOD **n = (s_NOD **)HeapAlloc(g_110cb9f0, 0, size);
                if (!n)
                    break;
                for (i = 0; i < m_nNod; i++)
                    n[i] = m_list[i];
                GRASS_FREE(m_list);
                m_list = n;
            }
            m_list[m_nNod] = BES_Load(fn, 0, 0);
            if (m_list[m_nNod])
                m_nNod++;
            fn = BF_FindNextFile(&ff);
        } while (fn);
    }
    if (!m_nNod) {
        GRASS_FREE(m_list);
        return -2;
    }
    m_nod = (s_NOD **)HeapAlloc(g_110cb9f0, 0, m_nNod * 4);
    if (!m_nod) {
        FreeList();
        return -3;
    }
    for (i = 0; i < m_nNod; i++) {
        m_nod[i] = BES_NOD_Duplicate(m_list[i], 0, 0, 0);
        if (!m_nod[i]) {
            for (int j = i - 1; j >= 0; j--)
                BES_ReleaseNOD(m_nod[j]);
            GRASS_FREE(m_nod);
            FreeList();
            return -4;
        }
    }
    sprintf(path, "%s\\grass\\grass.dds", name);
    m_tex = g_1036f8a0->LoadTex(path, 1, 0);
    if (!m_tex) {
        FreeNods();
        return -3;
    }
    if (!COL_CFaces_GetSceneBoundFromCfaceList(&m_bound)) {
        g_1036f8a0->FreeTex(m_tex);
        FreeNods();
        return -4;
    }
    s_GrassMapDesc d;
    sprintf(path, "%s\\grass\\grass.dat", name);
    void *f = BF_FileOpen(path, 0x80000000);
    if (!f) {
        g_1036f85c = 1.0f;
        g_1036f860 = 4.0f;
        g_1036f864 = 4.5f;
    } else {
        BF_FileClose(f);
        if (M_10052bc0(path, &d)) {
            g_1036f8a0->FreeTex(m_tex);
            FreeNods();
            BF_FileClose(f);
            return -5;
        }
    }
    if (LOG_100523d0((s_GrassMap *)this, &d)) {
        g_1036f8a0->FreeTex(m_tex);
        FreeNods();
        M_10053d30(&d);
        return -6;
    }
    M_10053d30(&d);
    return 0;
}

// logs.dll: loading of light map data files (.ldt).
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

struct s_LM_page2 {             // 0x24 bytes
    float m_x, m_y;             // +0x00
    float m_ax, m_ay;           // +0x08
    float m_bx, m_by;           // +0x10
    int m_index;                // +0x18
    void *m_p;                  // +0x1c
    ulong m_size;               // +0x20
};

struct s_LM_tab {               // 0x30 bytes
    int m_i;                    // +0x00
    ulong m_id;                 // +0x04
    unsigned __int64 m_key;     // +0x08
    ulong m_flags;              // +0x10
    int m_refs;                 // +0x14
    ulong m_18;                 // +0x18
    ulong m_1c;                 // +0x1c
    void *m_20;                 // +0x20
    unsigned int m_n;           // +0x24
    s_LM_page2 *m_a;            // +0x28
    int _2c;

    s_LM_tab()
    {
        memset(this, 0, sizeof(*this));
        m_refs = 1;
    }
};

struct s_LM_uv {                // 0x18 bytes
    float m_v[6];
};

struct s_I3D_LM_loaded {
    int m_0;                    // +0x00
    s_LM_uv *m_4;               // +0x04
    s_LM_tab **m_8;             // +0x08
    s_LM_tab **m_c;             // +0x0c
    unsigned int m_n;           // +0x10
};

extern HANDLE g_110cb9f0;

int BF_FileExist(char *name); // 0x1001c750
void *BF_FileOpen(char *name, ulong mode); // 0x1001a0f0
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
void BF_FileClose(void *f); // 0x1001a2c0
s_I3D_LM_loaded *LOG_10083080(void *f, unsigned int n, ulong id, unsigned __int64 key, void *a); // 0x10083080

// STUB: LOGS 0x10083360 register allocation
s_I3D_LM_loaded *LDT_LoadLightData(char *path, ulong id, unsigned __int64 key, void *a)
{
    char name[260];
    sprintf(name, "%s\\%08X_%08X%08X.ldt", path, id, (ulong)(key >> 32), (ulong)key);
    if (!BF_FileExist(name))
        return 0;
    void *f = BF_FileOpen(name, 0x80000000);
    ulong n;
    BF_FileRead(f, &n, 4);
    if (!(n & 0xffff0000))
        return LOG_10083080(f, n, id, key, a);
    ulong ver = (0xffffffff - (n >> 16)) & 0xff;
    n &= 0xffff;
    s_I3D_LM_loaded *l = new s_I3D_LM_loaded;
    l->m_0 = 0;
    l->m_4 = 0;
    l->m_8 = 0;
    l->m_c = 0;
    l->m_n = 0;
    s_LM_tab **tabs = (s_LM_tab **)HeapAlloc(g_110cb9f0, 0, n * 4);
    l->m_n = n;
    int total = 0;
    unsigned int i;
    for (i = 0; i < n; i++) {
        ulong skip;
        BF_FileRead(f, &skip, 4);
        s_LM_tab *t = new s_LM_tab;
        t->m_flags |= ver;
        t->m_i = i;
        t->m_key = key;
        t->m_id = id;
        tabs[i] = t;
        t->m_20 = a;
        BF_FileRead(f, &t->m_18, 4);
        BF_FileRead(f, &t->m_1c, 4);
        BF_FileRead(f, &t->m_n, 4);
        t->m_a = (s_LM_page2 *)HeapAlloc(g_110cb9f0, 0, t->m_n * sizeof(s_LM_page2));
        s_LM_page2 *p = t->m_a;
        for (unsigned int j = 0; j < t->m_n; j++, p++) {
            BF_FileRead(f, &p->m_index, 4);
            BF_FileRead(f, &p->m_x, 4);
            BF_FileRead(f, &p->m_y, 4);
            BF_FileRead(f, &p->m_ax, 4);
            BF_FileRead(f, &p->m_ay, 4);
            BF_FileRead(f, &p->m_bx, 4);
            BF_FileRead(f, &p->m_by, 4);
            BF_FileRead(f, &p->m_size, 4);
            p->m_p = HeapAlloc(g_110cb9f0, 0, p->m_size);
            BF_FileRead(f, p->m_p, p->m_size);
            total++;
        }
    }
    BF_FileClose(f);
    l->m_0 = total;
    l->m_4 = (s_LM_uv *)HeapAlloc(g_110cb9f0, 0, total * sizeof(s_LM_uv));
    l->m_8 = (s_LM_tab **)HeapAlloc(g_110cb9f0, 0, total * 4);
    total = 0;
    for (i = 0; i < n; i++) {
        s_LM_tab *t = tabs[i];
        s_LM_page2 *p = t->m_a;
        for (unsigned int j = 0; j < t->m_n; j++, p++) {
            l->m_8[p->m_index] = tabs[i];
            total++;
            float *r = l->m_4[p->m_index].m_v;
            r[0] = p->m_x;
            r[1] = p->m_y;
            r[2] = p->m_ax + p->m_x;
            r[3] = p->m_ay + p->m_y;
            r[4] = p->m_bx + p->m_x;
            r[5] = p->m_by + p->m_y;
            for (int k = 0; k < 3; k++) {
                r[k * 2] += 0.5f;
                r[k * 2 + 1] += 0.5f;
            }
        }
    }
    l->m_c = tabs;
    return l;
}

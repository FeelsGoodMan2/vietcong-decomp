// Swarm 101, part 4: level scene release and tick, item type table.
#include <windows.h>
#include <string.h>

__declspec(dllimport) void SCR_DeleteScript(int s);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int s, ...);
__declspec(dllimport) char *SCR_GetExecError(int s);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int INP_GetKey(unsigned long k);
__declspec(dllimport) void INP_ClearAllDevices();
__declspec(dllimport) int CRP_GetFilename(char *name, char *out, int a);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) unsigned __int64 BF_FileSize(char *name);
__declspec(dllimport) unsigned long CRP_ReadFile(char *name, char *buf, unsigned long n);
__declspec(dllimport) void *INI_read(char *buf, unsigned long n, char *sec, char *fmt, unsigned long *cnt, int a);
__declspec(dllimport) void *INI_read_file(const char *name, char *sec, char *fmt, unsigned long *cnt, int a);
__declspec(dllimport) void INI_release(void *p);
__declspec(dllimport) void COM_TXT_CutSpacesAtEnd(char *s);

extern HANDLE g_1077774c;

struct s_GAM_lsMsg { int m_00; int _04[3]; float m_10; float m_14; int _18[3]; };
struct s_GAM_lsMsg8 { int m_00; int m_04; int _08[6]; };
class c_GAM_LevelScript {
public:
    void DoTick(float dt);                          // 0x100c5160
    __forceinline void SceneRelease()
    {
        if (m_00) {
            s_GAM_lsMsg m;
            memset(&m, 0, sizeof(m));
            m.m_00 = 8;
            COM_EXCP_SetProc(0, 0x63d6b4);
            COM_EXCP_SetProc(7, 0x63d6b4);
            void *r = SCR_ExecScript(m_00, &m);
            COM_EXCP_SetProc(0, 0x63d6b5);
            COM_EXCP_SetProc(7, 0x63d6b5);
            if (!r)
                COM_message("c_GAM_LevelScript::SceneRelease: %s", SCR_GetExecError(m_00));
        }
    }
    int m_00;
};
__forceinline void GAM_DelScript(int &s)
{
    if (s) {
        SCR_DeleteScript(s);
        SCR_MakeException(0, 0x10001, s, 0);
        s = 0;
    }
}
struct s_GAM_hscrScene { int _00[0x1e]; int m_78; };
extern unsigned int g_106c2bec;
extern s_GAM_hscrScene *g_106ad6ec[];

class c_GAM_scrHelper8 {
public:
    void CallScript(int id);                        // 0x100d3140
    int m_0;
    int m_4;
    float m_8;
    float m_c;
};
extern unsigned int g_106b4540;
extern c_GAM_scrHelper8 *g_106b4544;

void GAM_1008bc00();                                // 0x1008bc00
class c_GAM_102adac { public: int m_0; };
extern c_GAM_102adac g_106ad4ac, g_106ad4b0;
extern c_GAM_LevelScript g_106ad4b8;
class s_GAM_eqpAtt {
public:
    void Release();                                 // 0x100ce2e0
};
class c_GAM_leadList {
public:
    void Tick(float dt);                            // 0x100ce090
    void *m_0;
};
extern c_GAM_leadList g_106b4508;
extern int g_106b4520, g_106b450c, g_106b4510, g_106b4514, g_106b4518;
extern float g_106b4524, g_106b4528, g_106b452c;
class c_GAM_wmodel {
public:
    void Release();                                 // 0x100ca440
    int m_0;
    int m_4;
    char *m_8;
    int _0c[2];
    float m_14;
    float m_18;
    int m_1c, m_20, m_24;
    int m_28;
};
extern c_GAM_wmodel g_106bf1a8[230];
extern int g_106c2be8;
class c_GAM_e920List {
public:
    void Free();                                    // 0x100c6ea0
    int m_0;
    char *m_4;
    int _08[5];
};
extern c_GAM_e920List g_106ae080[10];
extern void *g_106ad6e8;
extern int g_106ad6d8;

// FUNCTION: GAME 0x100c8e50
void GAM_100c8e50(int a)
{
    for (unsigned int i = 0; i < g_106b4540; i++) {
        c_GAM_scrHelper8 *e = &g_106b4544[i];
        e->CallScript(2);
        if (e->m_4) {
            SCR_DeleteScript(e->m_4);
            SCR_MakeException(0, 0x10001, e->m_4, 0);
            e->m_4 = 0;
        }
    }
    g_106b4540 = 0;
    if (g_106b4544) {
        HeapFree(g_1077774c, 0, g_106b4544);
        g_106b4544 = 0;
    }
    {
    s_GAM_lsMsg8 m;
    memset(&m, 0, sizeof(m));
    for (unsigned int j = 0; j < g_106c2bec; j++) {
        s_GAM_hscrScene *s = g_106ad6ec[j];
        m.m_00 = 5;
        m.m_04 = (int)s;
        COM_EXCP_SetProc(0, 0x63d6c2);
        COM_EXCP_SetProc(7, 0x63d6c2);
        void *r = SCR_ExecScript(s->m_78, &m);
        COM_EXCP_SetProc(0, 0x63d6c3);
        COM_EXCP_SetProc(7, 0x63d6c3);
        if (!r)
            COM_message("GAM_PLAY_Scene_Restart() error\n\n%s", SCR_GetExecError(s->m_78));
    }
    g_106c2bec = 0;
    }
    g_106ad4b8.SceneRelease();
    GAM_1008bc00();
    GAM_DelScript(g_106ad4ac.m_0);
    g_106b4508.m_0 = 0;
    ((s_GAM_eqpAtt *)&g_106b4508)->Release();
    g_106b4520 = 0;
    g_106b450c = 0;
    g_106b4510 = 0;
    g_106b4514 = 0;
    g_106b4518 = 0;
    g_106b4524 = 0;
    g_106b4528 = 0;
    g_106b452c = 0;
    if (a) {
        for (c_GAM_wmodel *w = g_106bf1a8; w < &g_106bf1a8[230]; w++)
            w->Release();
        memset(g_106bf1a8, 0, sizeof(g_106bf1a8));
        g_106c2be8 = 0;
    }
    GAM_DelScript(g_106ad4b8.m_00);
    {
        c_GAM_e920List *s = g_106ae080;
        for (int k = 10; k; k--, s++)
            s->Free();
    }
    GAM_DelScript(g_106ad4b0.m_0);
    if (g_106ad6e8) {
        HeapFree(g_1077774c, 0, g_106ad6e8);
        g_106ad6e8 = 0;
    }
    g_106ad6d8 = 0;
}

class c_SW37_talk {
public:
    void Tick(float dt);                            // 0x100c7380
    char _00[0x920];
};
struct s_GAM_nat82 { unsigned int m_0; c_SW37_talk *m_4; int _08[5]; };
extern s_GAM_nat82 g_106ae08c[10];
struct s_GAM_ActiveDobj { int m_0; float m_4; };
extern s_GAM_ActiveDobj g_106ae1f8;
void GAM_PLAY_Scene_DoTick(float dt, int all);      // 0x100cf910
struct s_GAM_rel12 { int a, b, c; };
extern float g_106b457c;
extern s_GAM_rel12 g_106b4570;
struct s_GAM_bombSet {
    float m_0;
    s_GAM_rel12 m_4;
    float m_10;
    int m_14;
    int _18;
    float m_1c;
    float m_20;
    int m_24;
};
class c_GAM_bombing {
public:
    void Tick(float dt);                            // 0x100d05b0
    int _00[5];
    int m_14;
    char _18[0x2ac - 0x18];
};
extern c_GAM_bombing g_106c1930;
extern c_GAM_bombing g_106b4608[];
extern c_GAM_bombing g_106bf108_end[];
extern int g_10777d28;
extern float g_10778334;
class c_GAM_b4378 {
public:
    void Tick(float f);                             // 0x100d3600
    int m_0;
};
extern c_GAM_b4378 g_106b4378;
class c_GAM_d6d8 {
public:
    void Tick(float dt);                            // 0x100d1100
};
struct s_GAM_area { int _00[4]; float m_10; };
extern s_GAM_area g_106bf108[];
extern unsigned int g_106c2bf4;
struct s_GAM_witemD { unsigned char m_0; unsigned char _01[3]; int m_4; };
class c_GAM_witem {
public:
    void Reset();                                   // 0x100cc180
};
struct s_GAM_glowT { s_GAM_witemD *m_0; float m_4; };
extern s_GAM_glowT *g_106ad6cc;
extern unsigned int g_106adbf0;
extern float g_106c2bf8;
int GAM_10161b00(int v);                            // 0x10161b00
struct s_GAM_debrief { float m_0; int _04; int m_8; };
extern s_GAM_debrief g_106b45b0;
extern unsigned int g_10777d30;
class c_GAM_QF {
public:
    void Tick(float dt);                            // 0x101d2380
};
extern c_GAM_QF g_10826d80;
extern int g_10777fb8;
extern float g_106ad4bc, g_106ad4c0;
void GAM_FlushSounds();                             // 0x10161c60
int GAM_MusicTick(float dt);                        // 0x100d1fb0

// FUNCTION: GAME 0x100c9150
void GAM_100c9150(float dt)
{
    g_106ad4b8.DoTick(dt);
    s_GAM_nat82 *g = g_106ae08c;
    for (int n = 10; n; n--, g++) {
        if (g->m_0) {
            for (unsigned int i = 0; i < g->m_0; i++)
                g->m_4[i].Tick(dt);
        }
    }
    g_106ae1f8.m_0 = 0;
    g_106ae1f8.m_4 = 3.402823466e+38f;
    for (unsigned int c = 0; c < g_106b4540; c++) {
        c_GAM_scrHelper8 *e = &g_106b4544[c];
        e->m_8 = dt + e->m_8;
        if (!(e->m_8 < e->m_c))
            e->CallScript(3);
    }
    GAM_PLAY_Scene_DoTick(dt, 1);
    if (g_106b457c > 0.0f) {
        g_106b457c -= dt;
        if (!(g_106b457c > 0.0f)) {
            s_GAM_bombSet *b = (s_GAM_bombSet *)&g_106c1930;
            b->m_0 = 5.0f;
            b->m_4 = g_106b4570;
            b->m_10 = 10.0f;
            b->m_14 = 10;
            b->m_24 = 0;
            b->m_1c = 0.5f;
            b->m_20 = 1.0f;
        }
    }
    g_106c1930.Tick(dt);
    if (g_10777d28 == 1) {
        g_106b4378.Tick(g_10778334);
        for (c_GAM_bombing *p = g_106b4608; p < g_106b4608 + 64; p++) {
            if (p->m_14)
                p->Tick(dt);
        }
    }
    ((c_GAM_d6d8 *)&g_106ad6d8)->Tick(dt);
    for (unsigned int a = 0; a < g_106c2bf4; a++) {
        g_106bf108[a].m_10 -= dt;
        if (!(g_106bf108[a].m_10 > 0.0f)) {
            g_106bf108[a] = g_106bf108[--g_106c2bf4];
            a--;
        }
    }
    g_106c2bf4 = g_106c2bf4;
    for (unsigned int k = 0; k < g_106adbf0; k++) {
        if (g_106ad6cc[k].m_0->m_0 & 2) {
            g_106ad6cc[k].m_4 -= dt;
            if (!(g_106ad6cc[k].m_4 > 0.0f)) {
                ((c_GAM_witem *)g_106ad6cc[k].m_0)->Reset();
                g_106ad6cc[k].m_4 = g_106c2bf8;
                GAM_10161b00(g_106ad6cc[k].m_0->m_4);
            }
        }
    }
    g_106b45b0.m_0 += dt;
    switch (g_10777d30) {
    case 0:
        g_106b45b0.m_8 = 0;
        break;
    case 1:
        g_106b45b0.m_8 = 2;
        break;
    default:
        g_106b45b0.m_8 = 1;
        break;
    }
    g_106b4508.Tick(dt);
    g_10826d80.Tick(dt);
    if (g_10777fb8) {
        if (INP_GetKey(1) || INP_GetKey(0x1c) || INP_GetKey(0x39)) {
            g_10777fb8 = 0;
            if (g_106ad4b8.m_00) {
                s_GAM_lsMsg m;
                memset(&m, 0, sizeof(m));
                m.m_00 = 0xe;
                m.m_10 = g_106ad4c0 - g_106ad4bc;
                m.m_14 = g_106ad4c0;
                COM_EXCP_SetProc(0, 0x63d6b2);
                COM_EXCP_SetProc(7, 0x63d6b2);
                void *r = SCR_ExecScript(g_106ad4b8.m_00, &m);
                COM_EXCP_SetProc(0, 0x63d6b3);
                COM_EXCP_SetProc(7, 0x63d6b3);
                if (!r)
                    COM_message("c_GAM_LevelScript::StorySkip: %s", SCR_GetExecError(g_106ad4b8.m_00));
                g_106ad4c0 = m.m_14;
                g_106ad4bc = m.m_14;
            }
            INP_ClearAllDevices();
        }
    }
    GAM_FlushSounds();
    GAM_MusicTick(dt);
}

// FUNCTION: GAME 0x100ca100
void GAM_100ca100()
{
    if (g_106c2be8)
        return;
    for (c_GAM_wmodel *w = g_106bf1a8; w < &g_106bf1a8[230]; w++)
        w->Release();
    memset(g_106bf1a8, 0, sizeof(g_106bf1a8));
    g_106c2be8 = 1;
    char *name;
    for (unsigned int k = 0; k < 2; k++) {
        switch (k) {
        case 1:
            name = "ini\\items2.txt";
            break;
        case 0:
            name = "ini\\items.txt";
            break;
        }
        char path[256];
        CRP_GetFilename(name, path, 1);
        if (!BF_FileExist(path))
            return;
        unsigned long size = (unsigned long)BF_FileSize(path);
        char *buf = (char *)HeapAlloc(g_1077774c, 0, size + 1);
        CRP_ReadFile(name, buf, size);
        buf[size - 1] = 0xd;
        unsigned long cnt;
        void *data;
        if (buf)
            data = INI_read(buf, size, "ITEM", "iisifiiif", &cnt, 0);
        else
            data = INI_read_file(name, "ITEM", "iisifiiif", &cnt, 0);
        unsigned int i = 0;
        if (i < cnt) {
            int *p = (int *)data;
            do {
                unsigned int idx = *p;
                p++;
                if (idx > 0 && idx < 230) {
                    g_106bf1a8[idx].m_4 = *p;
                    p++;
                    char *s = (char *)HeapAlloc(g_1077774c, 0, strlen((char *)p) + 1);
                    g_106bf1a8[idx].m_8 = s;
                    strcpy(s, (char *)p);
                    p += 16;
                    g_106bf1a8[idx].m_0 = *p;
                    p++;
                    COM_TXT_CutSpacesAtEnd(g_106bf1a8[idx].m_8);
                    g_106bf1a8[idx].m_14 = *(float *)p;
                    p++;
                    g_106bf1a8[idx].m_1c = *p;
                    p++;
                    g_106bf1a8[idx].m_20 = *p;
                    p++;
                    g_106bf1a8[idx].m_24 = *p;
                    p++;
                    g_106bf1a8[idx].m_18 = *(float *)p;
                    p++;
                } else {
                    if (!(idx < 230))
                        COM_message("GAM_ITEMTYPE_Init() item index out of range");
                    p += 23;
                }
                i++;
            } while (i < cnt);
        }
        INI_release(data);
        if (buf)
            HeapFree(g_1077774c, 0, buf);
    }
}

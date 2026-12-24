// Player viewer (menu soldier model): rebuild it for the new loadout.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_NOD;
class c_ISKE;
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void EQP_Release(void *e);
__declspec(dllimport) void ISKE_Release(c_ISKE *s);
__declspec(dllimport) void ISKE_RemAttObjExt(c_ISKE *i, s_NOD *n, void *eqp);
__declspec(dllimport) int BF_FileExist(char *name);

struct s_GAM_cfgItem {
    int _00[6];
    void *m_18;
};
struct s_GAM_PL_stats {
    int _00[6];
    unsigned int m_18;
    s_GAM_cfgItem *m_1c;
};
struct s_GAM_plCfg {
    int _00[3];
    char m_dir[0x20];               // +0x0c
    char m_bes[0x9c];               // +0x2c
    float m_lods[(0x210 - 0xc8) / 4]; // +0xc8
    s_GAM_PL_stats *m_210;          // +0x210
    int _214[3];
};
int GAM_LoadPlCfg(s_GAM_plCfg *c, char *name);      // 0x1018f980
int GAM_AddAttObj(c_ISKE *iske, char *bes, char *eqp, int load, s_NOD **outNod, void **outEqp, int x); // 0x1016ee70

class c_GAM_PL_LoadedBES_list {
public:
    s_NOD *LoadBES(char *name, c_ISKE **ske, float *lods, void **xd); // 0x10191ab0
};
class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void Refresh();                         // +0xb4
};
extern c_GAM_drv7 *g_1077748c;
extern HANDLE g_1077774c;
extern c_GAM_PL_LoadedBES_list g_10803b68;
extern void *g_10830024[0xa0];

struct s_GAM_viewCfg {
    char *m_name;                   // +0x00
    unsigned int m_num;             // +0x04
    int _08[2];
    char *m_bes[10];                // +0x10
    char *m_eqp[10];                // +0x38
    int m_weap;                     // +0x60
    int m_64, m_68, m_6c, m_70;
    int m_74, m_78, m_7c;
};

inline void GAM_FreeStats(s_GAM_PL_stats *st)
{
    for (unsigned int i = 0; i < st->m_18; i++) {
        if (st->m_1c[i].m_18) {
            HeapFree(g_1077774c, 0, st->m_1c[i].m_18);
            st->m_1c[i].m_18 = 0;
        }
    }
    if (st->m_1c) {
        HeapFree(g_1077774c, 0, st->m_1c);
        st->m_1c = 0;
    }
    if (st)
        HeapFree(g_1077774c, 0, st);
}

class c_GAM_attObj {
public:
    void Func_101b4300(s_GAM_viewCfg *c);           // 0x101b4300
    void Detach();                                  // 0x101b4ae0
    void DetachAll();                               // 0x101b4a70
    void Release()
    {
        DetachAll();
        Detach();
        if (m_name) {
            HeapFree(g_1077774c, 0, m_name);
            m_name = 0;
        }
        if (m_57c) {
            BES_ReleaseNOD(m_57c);
            m_57c = 0;
        }
        if (m_580) {
            ISKE_Release(m_580);
            m_580 = 0;
        }
    }

    int m_0;                        // +0x00
    char *m_name;                   // +0x04
    int m_weap;                     // +0x08
    void *m_eqp;                    // +0x0c
    s_NOD *m_nod;                   // +0x10
    unsigned int m_num;             // +0x14
    char m_bes[10][0x40];           // +0x18
    char m_eqpName[10][0x40];       // +0x298
    s_NOD *m_518[10];               // +0x518
    void *m_540[10];                // +0x540
    int m_568, m_56c, m_570, m_574;
    int _578;
    s_NOD *m_57c;                   // +0x57c
    c_ISKE *m_580;                  // +0x580
    void *m_584;
    int m_588;
    int m_58c;
};

// STUB: GAME 0x101b4300 DetachAll/Detach inlined differently per call site
void c_GAM_attObj::Func_101b4300(s_GAM_viewCfg *c)
{
    s_GAM_plCfg cfg;
    char path[256];
    char bes[256];
    char eqp[256];
    if (!c || !c->m_name) {
        Release();
        return;
    }
    m_0 = c->m_74;
    m_588 = c->m_78;
    m_58c = c->m_7c;
    if (!COM_TXT_strings_same(m_name, c->m_name)) {
        Release();
        if (!BF_FileExist(c->m_name)) {
            Release();
            return;
        }
        memset(&cfg, 0, sizeof(cfg));
        if (!GAM_LoadPlCfg(&cfg, c->m_name)) {
            GAM_FreeStats(cfg.m_210);
            Release();
            return;
        }
        GAM_FreeStats(cfg.m_210);
        m_name = (char *)HeapAlloc(g_1077774c, 0, strlen(c->m_name) + 1);
        strcpy(m_name, c->m_name);
        sprintf(path, "%s\\%s\\%s.bes", "G\\Characters", cfg.m_dir, cfg.m_bes);
        m_57c = g_10803b68.LoadBES(path, &m_580, cfg.m_lods, &m_584);
        if (!m_57c) {
            Release();
            return;
        }
    }
    int changed = m_num != c->m_num;
    if (!changed) {
        unsigned int i;
        for (i = 0; i < m_num; i++) {
            if (!COM_TXT_strings_same(m_bes[i], c->m_bes[i]) || !COM_TXT_strings_same(m_eqpName[i], c->m_eqp[i]))
                break;
        }
        changed = i != m_num;
    }
    if (changed) {
        DetachAll();
        m_num = c->m_num;
        for (unsigned int i = 0; i < c->m_num; i++) {
            strcpy(m_bes[i], c->m_bes[i]);
            strcpy(m_eqpName[i], c->m_eqp[i]);
            GAM_AddAttObj(m_580, c->m_bes[i], c->m_eqp[i], 0, &m_518[i], &m_540[i], 0);
        }
    }
    if (m_weap != c->m_weap) {
        Detach();
        m_weap = c->m_weap;
        if (c->m_weap) {
            sprintf(bes, "%s\\%s\\%s_stg.bes", "G\\Weapons", (char *)g_10830024[c->m_weap] + 0xc,
                    (char *)g_10830024[c->m_weap] + 0xc);
            sprintf(eqp, "%s\\%s\\eqp\\%s_3pv.eqp", "G\\Weapons", (char *)g_10830024[c->m_weap] + 0xc,
                    (char *)g_10830024[c->m_weap] + 0xc);
            GAM_AddAttObj(m_580, bes, eqp, 0, &m_nod, &m_eqp, 0);
        }
    }
    m_568 = c->m_64;
    m_56c = c->m_68;
    m_570 = c->m_6c;
    m_574 = c->m_70;
    g_1077748c->Refresh();
}

// Server list window: load the filter settings from the registry and fill the filter controls.
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

void GAM_MMLog(char *fmt, ...);                     // 0x100eb910
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
LONG GAM_RegClose(HKEY h);                          // 0x10023940
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len);  // 0x100238a0
int GAM_RegQuerySize(HKEY k, const char *name, DWORD *out);         // 0x10023710
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
unsigned int GAM_HashAt(void *h, unsigned int i, void **key, unsigned int *out); // 0x10023b80
int GAM_HashUnlock(void *h, void *key);             // 0x10023ba0
unsigned int GAM_HashCount(void *h, unsigned int *out);      // 0x10023be0
int GAM_StrToWcs(unsigned short *dst, const char *src);      // 0x100239b0
int GAM_WcsUprCpy(unsigned short *dst, const unsigned short *src);  // 0x100235c0
int GAM_WcsCmp(const unsigned short *a, const unsigned short *b);   // 0x100232e0
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src);     // 0x10023950

extern HANDLE g_1077774c;
extern char g_1071c788[];
extern void *g_1071cba4;

struct s_GAM_rangeCfg {
    int m_type, m_min, m_max, m_val, m_10, m_14;
};

class c_GAM_wnd {
public:
    void SetFlag20(int on);                         // 0x10002a00
    void SetTextA(const char *s);                   // 0x10002ba0
};
class c_GAM_w8334 : public c_GAM_wnd {
public:
    int SetCfg(const s_GAM_rangeCfg *p);            // 0x10015090
};
class c_GAM_w8114 : public c_GAM_wnd {
public:
    void SetMode(unsigned int v);                   // 0x1000a700
};
class c_GAM_w8140 : public c_GAM_wnd {
public:
    void SetVisRows(unsigned int n);                // 0x1000b1f0
    unsigned int AddItemA(const char *s);           // 0x1000b260
    unsigned int AddItem(const unsigned short *s);  // 0x1000b300
    int SetData(int i, int v);                      // 0x1000b3e0
    int GetData(int i);                             // 0x1000b400
    unsigned int Count();                           // 0x1000b420
    int Pick(unsigned int i, int f);                // 0x1000b440
};

struct s_GAM_modeRec { int _00[2]; void *m_8; };
struct s_GAM_typeRec { char *m_0; };

class c_GAM_mpWnd {
public:
    void Func_100f43b0();                           // 0x100f43b0

    int _00[0x264 / 4];
    c_GAM_w8114 *m_264;
    c_GAM_wnd *m_268, *m_26c;
    int _270[3];
    c_GAM_wnd *m_27c;
    c_GAM_w8334 *m_280;
    c_GAM_wnd *m_284;
    c_GAM_w8334 *m_288;
    c_GAM_w8140 *m_28c, *m_290, *m_294;
    int _298;
    c_GAM_w8114 *m_29c, *m_2a0, *m_2a4, *m_2a8, *m_2ac, *m_2b0;
    int _2b4[(0x48c - 0x2b4) / 4];
    int m_48c, m_490;
    unsigned int m_494, m_498;
    unsigned short *m_49c;
    int m_4a0, m_4a4, m_4a8, m_4ac, m_4b0, m_4b4;
    int m_4b8, m_4bc;
    int _4c0[5];
    int m_4d4, m_4d8;
    int _4dc[(0x550 - 0x4dc) / 4];
    int m_550;
};

#define REG(name, field) GAM_RegQuery(k, name, (BYTE *)&field, 4)

// FUNCTION: GAME 0x100f43b0
void c_GAM_mpWnd::Func_100f43b0()
{
    GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings()");
    GAM_MMLog("this->pcP1CheckFilter = 0x%08x", m_264);
    m_48c = 0;
    m_494 = 0;
    m_498 = 1000;
    m_4a0 = 0;
    m_4a4 = 1;
    m_4a8 = 0;
    m_4ac = 0;
    m_4b0 = 1;
    m_4b4 = 0;
    m_4b8 = 0;
    m_4d4 = -1;
    m_4d8 = 0;
    if (m_49c) {
        HeapFree(g_1077774c, 0, m_49c);
        m_49c = 0;
    }
    GAM_GetRegistryPath(g_1071c788, "Multiplayer");
    HKEY k = GAM_RegOpen(g_1071c788);
    DWORD size;
    if (k) {
        GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - loading from registry");
        REG("Use filters", m_48c);
        REG("Filter Players", m_494);
        REG("Filter Ping", m_498);
        REG("Filter Dedicated", m_4a0);
        REG("Filter ServerFull", m_4a4);
        REG("Filter Favourites", m_4a8);
        REG("Filter VietnamMode", m_4ac);
        REG("Filter Version", m_4b0);
        REG("Filter NoPassword", m_4b4);
        REG("Filter Hradba", m_4b8);
        REG("Filter Voice chat", m_4bc);
        if (m_550 == 4) {
            REG("Sort column INET", m_4d4);
            REG("Sort direction INET", m_4d8);
        } else {
            REG("Sort column LAN", m_4d4);
            REG("Sort direction LAN", m_4d8);
        }
        if (!GAM_RegQuerySize(k, "Filter GameMode", &size)) {
            GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - MM_SL2_REG_FGAMEMODE (%d)", size);
            m_49c = (unsigned short *)HeapAlloc(g_1077774c, 0, size);
            GAM_RegQuery(k, "Filter GameMode", (BYTE *)m_49c, size);
        } else {
            m_49c = (unsigned short *)HeapAlloc(g_1077774c, 0, 2);
            *m_49c = 0;
        }
        GAM_RegClose(k);
    } else {
        GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - invalid registry");
        m_49c = (unsigned short *)HeapAlloc(g_1077774c, 0, 2);
        *m_49c = 0;
    }
    if (m_494 > 0x40)
        m_494 = 0x40;
    if (m_498 > 1000)
        m_498 = 1000;
    GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - FilterEnabled");
    GAM_MMLog("this->pcP1CheckFilter = 0x%08x", m_264);
    if (m_48c)
        m_264->SetMode(1);
    else
        m_264->SetMode(0);
    GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - iP1ShowFiltersDialog()");
    {
        int on = m_490;
        if (m_48c) {
            m_268->SetFlag20(on);
            m_26c->SetFlag20(0);
        } else {
            m_268->SetFlag20(0);
            m_26c->SetFlag20(on);
        }
    }
    s_GAM_rangeCfg cfg;
    char num[100];
    GAM_ZeroMem(&cfg, sizeof(cfg));
    cfg.m_10 = 1;
    cfg.m_max = 0x40;
    cfg.m_min = 0;
    cfg.m_14 = 1;
    cfg.m_type = 1;
    cfg.m_val = m_494;
    m_280->SetCfg(&cfg);
    GAM_sprintf(num, "%d", cfg.m_val);
    m_27c->SetTextA(num);
    if (m_288) {
        cfg.m_10 = 1;
        cfg.m_max = 1000;
        cfg.m_min = 0;
        cfg.m_14 = 10;
        cfg.m_type = 1;
        cfg.m_val = m_498;
        m_288->SetCfg(&cfg);
        GAM_sprintf(num, "%d", cfg.m_val);
        m_284->SetTextA(num);
    } else {
        m_498 = 10000;
    }
    GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - FilterDedicated");
    if (m_4a0)
        m_29c->SetMode(1);
    else
        m_29c->SetMode(0);
    GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - FilterServerFull");
    if (m_4a4)
        m_2a0->SetMode(1);
    else
        m_2a0->SetMode(0);
    if (m_2a4) {
        GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - FilterFavourites");
        if (m_4a8)
            m_2a4->SetMode(1);
        else
            m_2a4->SetMode(0);
    } else {
        m_4a8 = 0;
    }
    GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - FilterVietnamMode");
    if (m_4ac)
        m_2a8->SetMode(1);
    else
        m_2a8->SetMode(0);
    GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - FilterVersion");
    if (m_4b0)
        m_2ac->SetMode(1);
    else
        m_2ac->SetMode(0);
    GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - NoPassword");
    if (m_4b4)
        m_2b0->SetMode(1);
    else
        m_2b0->SetMode(0);
    GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() - CheckBoxes completed");

    // the game types of all maps, each name once
    unsigned int sel = 0xeeeeeeee;
    unsigned int num2 = 0;
    unsigned int cnt = 0;
    GAM_HashCount(g_1071cba4, &cnt);
    unsigned int i, j, n;
    for (i = 0; i < cnt; i++) {
        void *key;
        s_GAM_modeRec *mode;
        if (!GAM_HashAt(g_1071cba4, i, &key, (unsigned int *)&mode)) {
            unsigned int sub = 0;
            GAM_HashCount(mode->m_8, &sub);
            for (j = 0; j < sub; j++) {
                void *key2;
                s_GAM_typeRec *type;
                if (!GAM_HashAt(mode->m_8, j, &key2, (unsigned int *)&type)) {
                    unsigned short name[260];
                    int found = 0;
                    GAM_StrToWcs(name, type->m_0);
                    GAM_WcsUprCpy(name, name);
                    for (n = 0; n < num2; n++) {
                        if (!GAM_WcsCmp(name, (unsigned short *)m_28c->GetData(n))) {
                            found = 1;
                            n = num2;
                        }
                    }
                    if (!found) {
                        num2++;
                        int item = m_28c->AddItemA(type->m_0);
                        int len = GAM_wcslen(name);
                        unsigned short *w = (unsigned short *)HeapAlloc(g_1077774c, 0, len * 2 + 2);
                        GAM_WcsCpy(w, name);
                        m_28c->SetData(item, (int)w);
                        if (!GAM_WcsCmp(name, m_49c)) {
                            sel = item;
                            m_28c->Pick(item, 1);
                        }
                    }
                    GAM_HashUnlock(mode->m_8, key2);
                }
            }
            GAM_HashUnlock(g_1071cba4, key);
        }
    }

    int item = m_28c->AddItem(WTXT_Get(0x1920));
    unsigned short *empty = (unsigned short *)HeapAlloc(g_1077774c, 0, 2);
    *empty = 0;
    m_28c->SetData(item, (int)empty);
    if (sel == 0xeeeeeeee)
        m_28c->Pick(item, 1);
    unsigned int rows = m_28c->Count();
    if (rows > 10)
        rows = 10;
    m_28c->SetVisRows(rows);

    item = m_290->AddItem(WTXT_Get(0x1920));
    m_290->SetData(item, 0);
    item = m_290->AddItem(WTXT_Get(0x18f6));
    m_290->SetData(item, 1);
    item = m_290->AddItem(WTXT_Get(0x18f7));
    m_290->SetData(item, 2);
    m_290->Pick(0, 1);
    for (i = 0; i < 3; i++) {
        if (m_290->GetData(i) == m_4b8) {
            m_290->Pick(i, 1);
            break;
        }
    }

    item = m_294->AddItem(WTXT_Get(0x1920));
    m_294->SetData(item, 0);
    item = m_294->AddItem(WTXT_Get(0x18fd));
    m_294->SetData(item, 1);
    item = m_294->AddItem(WTXT_Get(0x18fe));
    m_294->SetData(item, 2);
    m_294->Pick(0, 1);
    for (i = 0; i < 3; i++) {
        if (m_294->GetData(i) == m_4bc) {
            m_294->Pick(i, 1);
            break;
        }
    }
    GAM_MMLog("c_MM_ServerList2::iP1LoadFilterSettings() ##");
}

// quick fight dialog (vtable 101e8748): load saved choices and fill all lists
#include <windows.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
extern HANDLE g_1077774c;
extern char *g_102054b0[5];

int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len); // 0x100238a0
LONG GAM_RegClose(HKEY h);                          // 0x10023940

struct s_GAM_qfCampOut {
    int m_0;                        // level id
    int m_4;                        // disabled
    unsigned short *m_8;            // name
    unsigned short *m_c;            // description
    char *m_10;                     // picture
};
struct s_GAM_txtItem { int _00[3]; };
struct s_GAM_qfMisOut { int _00[3]; };
struct s_GAM_eqOut { int _00[3]; };
struct s_GAM_txtOut { int _00[3]; };
int GAM_GetCampaigns(s_GAM_qfCampOut *out, unsigned int *max); // 0x100d1ad0
int GAM_GetTxtItems4(s_GAM_txtItem *out, unsigned int *n);     // 0x100d1c00
int GAM_GetMissions(int g, s_GAM_qfMisOut *out, unsigned int *max); // 0x100d1c60
int GAM_ListEquip(int cls, int kind, s_GAM_eqOut *out, unsigned int *num); // 0x100d1d10

class c_GAM_listInner {
public:
    unsigned int AddW(const unsigned short *a);     // 0x1000e610
};
class c_GAM_inner {
public:
    int Func_1000edb0(int i, int v);                // 0x1000edb0
    int Func_1000ede0(int i);                       // 0x1000ede0
};
class c_GUI_list2 {
public:
    int Select(unsigned int i, int on);             // 0x1000dca0
};
class c_GAM_rowList {
public:
    int SetRowHidden(unsigned int i, int show);     // 0x1000dfa0
};
class c_GAM_wndText {
public:
    void SetTextW(const unsigned short *s);         // 0x10002c40
};
class c_GAM_mapDlg {
public:
    void SetMap(char *name, int b);                 // 0x100e02c0
};
class c_GAM_list1;
class c_GAM_quickDlg {
public:
    void FillList(c_GAM_list1 *l, s_GAM_txtOut *t, unsigned int n, int sel); // 0x100e0370
    void FillTexts(int a, int b);                   // 0x100e0400
};

class c_GAM_w8748 {
public:
    void Func_100e0660();                           // 0x100e0660
    int _00[0x3c];
    c_GAM_listInner *m_f0;          // +0xf0 campaigns
    int _f4;
    c_GAM_wndText *m_f8;            // +0xf8
    int _fc;
    c_GAM_listInner *m_100;         // +0x100 difficulty
    int _104[4];
    c_GAM_list1 *m_114;             // +0x114
    c_GAM_list1 *m_118, *m_11c, *m_120;
    int _124;
    c_GAM_list1 *m_128, *m_12c, *m_130, *m_134;
    int _138[0x4d];
    int m_26c;                      // +0x26c side
    int m_270;                      // +0x270 level id
};

// STUB: GAME 0x100e0660 local array init order differs; logic reread block by block (emutest WEAK)
void c_GAM_w8748::Func_100e0660()
{
    int vc[5] = { -1, -1, -1, -1, -1 };
    int us[5] = { -1, -1, -1, -1, -1 };
    int level = 0xeeeeeeee;
    int diff = 1;
    m_26c = 0;
    char path[0x104];
    unsigned int i;
    GAM_GetRegistryPath(path, "QuickFight");
    HKEY key = GAM_RegOpen(path);
    if (key) {
        GAM_RegQuery(key, "Side", (BYTE *)&m_26c, 4);
        if (m_26c != 0 && m_26c != 1)
            m_26c = 0;
        GAM_RegQuery(key, "Difficulty", (BYTE *)&diff, 4);
        GAM_RegQuery(key, "LevelID", (BYTE *)&level, 4);
        for (i = 0; i < 5; i++) {
            GAM_sprintf(path, "US %s", g_102054b0[i]);
            GAM_RegQuery(key, path, (BYTE *)&us[i], 4);
            GAM_sprintf(path, "VC %s", g_102054b0[i]);
            GAM_RegQuery(key, path, (BYTE *)&vc[i], 4);
        }
        GAM_RegClose(key);
    }
    for (i = 0; i < 4; i++) {
        int id = m_100->AddW(WTXT_Get(0x20dd + i));
        ((c_GAM_inner *)m_100)->Func_1000edb0(id, i);
    }
    ((c_GUI_list2 *)m_100)->Select(diff, 1);

    unsigned int n = 0;
    int sel = 0xeeeeeeee;
    GAM_GetCampaigns(0, &n);
    s_GAM_qfCampOut *camp = (s_GAM_qfCampOut *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_qfCampOut));
    GAM_GetCampaigns(camp, &n);
    for (i = 0; i < n; i++) {
        s_GAM_qfCampOut *c = (s_GAM_qfCampOut *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_qfCampOut));
        *c = camp[i];
        int id = m_f0->AddW(c->m_8);
        ((c_GAM_inner *)m_f0)->Func_1000edb0(id, (int)c);
        if (c->m_4)
            ((c_GAM_rowList *)m_f0)->SetRowHidden(id, 0);
        else if (sel == 0xeeeeeeee)
            sel = id;
        if (c->m_0 == level)
            sel = id;
        m_270 = c->m_0;
    }
    if (sel != 0xeeeeeeee) {
        ((c_GUI_list2 *)m_f0)->Select(sel, 1);
        s_GAM_qfCampOut *c = (s_GAM_qfCampOut *)((c_GAM_inner *)m_f0)->Func_1000ede0(sel);
        m_f8->SetTextW(c->m_c);
        ((c_GAM_mapDlg *)this)->SetMap(c->m_10, c->m_4);
        m_270 = c->m_0;
    }
    if (camp)
        HeapFree(g_1077774c, 0, camp);

    ((c_GAM_quickDlg *)this)->FillTexts(us[0], vc[0]);

    void *list;
    n = 0;
    GAM_GetTxtItems4(0, &n);
    list = HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_txtItem));
    GAM_GetTxtItems4((s_GAM_txtItem *)list, &n);
    ((c_GAM_quickDlg *)this)->FillList(m_114, (s_GAM_txtOut *)list, n, us[1]);
    if (list)
        HeapFree(g_1077774c, 0, list);

    n = 0;
    GAM_GetMissions(0, 0, &n);
    list = HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_qfMisOut));
    GAM_GetMissions(0, (s_GAM_qfMisOut *)list, &n);
    ((c_GAM_quickDlg *)this)->FillList(m_118, (s_GAM_txtOut *)list, n, us[2]);
    if (list)
        HeapFree(g_1077774c, 0, list);

    n = 0;
    GAM_ListEquip(0, 0, 0, &n);
    list = HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_eqOut));
    GAM_ListEquip(0, 0, (s_GAM_eqOut *)list, &n);
    ((c_GAM_quickDlg *)this)->FillList(m_11c, (s_GAM_txtOut *)list, n, us[3]);
    if (list)
        HeapFree(g_1077774c, 0, list);

    n = 0;
    GAM_ListEquip(0, 1, 0, &n);
    list = HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_eqOut));
    GAM_ListEquip(0, 1, (s_GAM_eqOut *)list, &n);
    ((c_GAM_quickDlg *)this)->FillList(m_120, (s_GAM_txtOut *)list, n, us[4]);
    if (list)
        HeapFree(g_1077774c, 0, list);

    n = 0;
    GAM_GetTxtItems4(0, &n);
    list = HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_txtItem));
    GAM_GetTxtItems4((s_GAM_txtItem *)list, &n);
    ((c_GAM_quickDlg *)this)->FillList(m_128, (s_GAM_txtOut *)list, n, vc[1]);
    if (list)
        HeapFree(g_1077774c, 0, list);

    n = 0;
    GAM_GetMissions(1, 0, &n);
    list = HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_qfMisOut));
    GAM_GetMissions(1, (s_GAM_qfMisOut *)list, &n);
    ((c_GAM_quickDlg *)this)->FillList(m_12c, (s_GAM_txtOut *)list, n, vc[2]);
    if (list)
        HeapFree(g_1077774c, 0, list);

    n = 0;
    GAM_ListEquip(1, 0, 0, &n);
    list = HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_eqOut));
    GAM_ListEquip(1, 0, (s_GAM_eqOut *)list, &n);
    ((c_GAM_quickDlg *)this)->FillList(m_130, (s_GAM_txtOut *)list, n, vc[3]);
    if (list)
        HeapFree(g_1077774c, 0, list);

    n = 0;
    GAM_ListEquip(1, 1, 0, &n);
    list = HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_eqOut));
    GAM_ListEquip(1, 1, (s_GAM_eqOut *)list, &n);
    ((c_GAM_quickDlg *)this)->FillList(m_134, (s_GAM_txtOut *)list, n, vc[4]);
    if (list)
        HeapFree(g_1077774c, 0, list);
}

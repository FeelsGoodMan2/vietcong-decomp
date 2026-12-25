// Scene: replaces the multiplayer helper points of the scene by the objects dev\editor\mp_helpers.ini gives them.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct parsed_buffer_t { int _00[0x86]; };
struct s_V3 { int x, y, z; };
struct s_GAM_xform {
    s_V3 m_pos;
    float m_c, m_10, m_14;                          // rotation
    float m_18, m_1c, m_20;                         // scale
};
class c_GAM_wnode {
public:
    void SetPos(const s_V3 &v) { m_5c->m_pos = v; m_64 |= 4; }
    void SetRotX(float a) { m_5c->m_c = a; m_64 |= 4; }
    void SetRotY(float a) { m_5c->m_10 = a; m_64 |= 4; }
    void SetRotZ(float a) { m_5c->m_14 = a; m_64 |= 4; }
    int _00[0x17];
    s_GAM_xform *m_5c;
    int m_60;
    unsigned int m_64;
};
struct s_ED_helper { unsigned int m_0; int m_4; };  // group and key in the ini file, from 1
struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode *m_4;
    char m_8[0x74];
    int m_7c;
    s_ED_helper *m_80;
};
struct s_ED_slot { char *m_0; void *m_4; s_NOD *m_8; };
struct s_ED_sel { int m_0; s_NOD *m_4; };
class c_ED_ent_list {
public:
    void Remove(s_ED_sel *s);                       // 0x1004aea0
    int _00[9];
    s_ED_slot **m_24;
    unsigned int m_28;
};
extern c_ED_ent_list g_1022fc70;
extern HANDLE g_1077774c;
extern int g_1054dac4;                              // no undo records while not 0
extern char g_1022cd40[0x100];                      // last directory of the insert dialog

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int COM_IFB_Init(parsed_buffer_t *b, char *name);
__declspec(dllimport) void COM_IFB_Release(parsed_buffer_t *b);
__declspec(dllimport) int COM_IFB_GetNumGroups(parsed_buffer_t *b);
__declspec(dllimport) int COM_IFB_GetGroupNumKeys(parsed_buffer_t *b, int g);
__declspec(dllimport) int COM_IFB_GetNthGroup(parsed_buffer_t *b, int g, char *out, int max);
__declspec(dllimport) int COM_IFB_GetGroupNthKey(parsed_buffer_t *b, const char *group, int k, char *out, int max);
__declspec(dllimport) int COM_IFB_GetGroupKeyNthParam(parsed_buffer_t *b, const char *group, const char *key, int n, char *out, int max);
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
__declspec(dllimport) void BES_UpdateSecList(s_NOD *n);
int ED_NewEntity(int type, unsigned int idx, int b); // 0x1005c8c0
unsigned long ED_OBJ_Insert(char *name, unsigned long f, int a); // 0x1004e1c0

inline void ED_SetInsertDir(char *name)
{
    strcpy(g_1022cd40, name);
    int k = strlen(g_1022cd40);
    while (k && g_1022cd40[k] != '\\')
        k--;
    g_1022cd40[k] = 0;
}

// STUB: GAME 0x10068090 place of the endless clean-up loop and scheduling, logic complete
void ED_AfterSave()
{
    parsed_buffer_t ini;
    if (COM_IFB_Init(&ini, "dev\\editor\\mp_helpers.ini") != 1)
        return;
    unsigned int groups = COM_IFB_GetNumGroups(&ini);
    if (groups <= 0) {
        COM_IFB_Release(&ini);
        LG(3, "MP helper TOGAME: COM_IFB_GetNumGroups()==%d <= 0", groups);
        return;
    }
    // per group: number of keys, then how often each key was used
    int **cnt = (int **)HeapAlloc(g_1077774c, 0, groups * 4);
    if (!cnt) {
        COM_IFB_Release(&ini);
        LG(3, "MP helper TOGAME: counter==0");
        return;
    }
    unsigned int i;
    for (i = 0; i < groups; i++) {
        unsigned int keys = COM_IFB_GetGroupNumKeys(&ini, i);
        cnt[i] = (int *)HeapAlloc(g_1077774c, 0, keys * 4 + 4);
        if (!cnt[i]) {
            // never ends in the original either
            for (unsigned int j = i - 1; j >= 0; j--) {
                if (cnt[j]) {
                    HeapFree(g_1077774c, 0, cnt[j]);
                    cnt[j] = 0;
                }
            }
        }
        cnt[i][0] = keys;
        for (; keys > 0; keys--)
            cnt[i][keys] = 0;
    }

    g_1054dac4++;
    for (i = 1; i < g_1022fc70.m_28; i++) {
        if (!g_1022fc70.m_24[i])
            continue;
        s_NOD *n = g_1022fc70.m_24[i]->m_8;
        if (!n || n->m_7c != 0x103)
            continue;
        s_ED_helper *h = n->m_80;
        if (!h)
            continue;
        char group[128], key[128], num[128], name[128];
        char file[512];
        if (!COM_IFB_GetNthGroup(&ini, h->m_0 - 1, group, 0x7f)) {
            LG(3, "MP helper TOGAME: FALSE == COM_IFB_GetNthGroup(%d)", h->m_0 - 1);
            continue;
        }
        if (!COM_IFB_GetGroupNthKey(&ini, group, h->m_4 - 1, key, 0x7f)) {
            LG(3, "MP helper TOGAME: FALSE == COM_IFB_GetGroupNthKey(%d)", h->m_4 - 1);
            continue;
        }
        if (!COM_IFB_GetGroupKeyNthParam(&ini, group, key, 0, file, 0x1ff)) {
            LG(3, "MP helper TOGAME: FALSE == COM_IFB_GetGroupKeyNthParam(%s,%s,0)", group, key);
            continue;
        }
        if (!COM_IFB_GetGroupKeyNthParam(&ini, group, key, 1, name, 0x7f)) {
            LG(3, "MP helper TOGAME: FALSE == COM_IFB_GetGroupKeyNthParam(%s,%s,1)", group, key);
            continue;
        }
        if (!COM_IFB_GetGroupKeyNthParam(&ini, group, key, 2, num, 0x31)) {
            LG(3, "MP helper TOGAME: FALSE == COM_IFB_GetGroupKeyNthParam(%s,%s,2)", group, key);
            continue;
        }
        int id;
        if (!_stricmp(file, "null")) {
            id = ED_NewEntity(1, 0, 0);
            LG(1, "MP helper TOGAME: ED_CreateEntity(ED_CREATEENT_DUM,0,0)==%d", id);
        } else {
            ED_SetInsertDir(file);
            id = ED_OBJ_Insert(file, 0, 1);
            LG(1, "MP helper TOGAME: ED_OBJ_Insert(%s,0,TRUE)==%d", file, id);
        }
        if (id && g_1022fc70.m_24[id] && g_1022fc70.m_24[id]->m_8) {
            char *s;
            if ((unsigned int)atoi(num) > 1) {
                sprintf(num, "%s%d", name, cnt[h->m_0 - 1][h->m_4]);
                s = num;
            } else
                s = name;
            strcpy(g_1022fc70.m_24[id]->m_8->m_8, s);
            LG(1, "MP helper TOGAME: ED_ent_list.ent[id]->nod->dev_name=='%s'", g_1022fc70.m_24[id]->m_8->m_8);
            g_1022fc70.m_24[id]->m_8->m_4->SetPos(g_1022fc70.m_24[i]->m_8->m_4->m_5c->m_pos);
            g_1022fc70.m_24[id]->m_8->m_4->SetRotX(g_1022fc70.m_24[i]->m_8->m_4->m_5c->m_c);
            g_1022fc70.m_24[id]->m_8->m_4->SetRotY(g_1022fc70.m_24[i]->m_8->m_4->m_5c->m_10);
            g_1022fc70.m_24[id]->m_8->m_4->SetRotZ(g_1022fc70.m_24[i]->m_8->m_4->m_5c->m_14);
            BES_NOD_SetParent(g_1022fc70.m_24[id]->m_8, g_1022fc70.m_24[i]->m_8);
            BES_UpdateSecList(g_1022fc70.m_24[id]->m_8);
            float *p = (float *)g_1022fc70.m_24[id]->m_8->m_4->m_5c;
            LG(1, "MP helper TOGAME: LOC(%.2f,%.2f,%.2f),ROT(%.2f,%.2f,%.2f),SCA(%.2f,%.2f,%.2f)", p[0], p[1], p[2], p[3], p[4],
               p[5], p[6], p[7], p[8]);
            s_ED_sel sel;
            sel.m_0 = id;
            sel.m_4 = 0;
            g_1022fc70.Remove(&sel);
            if (h->m_0 < 2) {
                cnt[0][h->m_4]++;
                cnt[1][h->m_4]++;
            } else
                cnt[h->m_0 - 1][h->m_4]++;
        } else
            COM_message("MPhelper initialization failed: %s\nFailed to create: %s", g_1022fc70.m_24[i]->m_8->m_8, file);
    }
    g_1054dac4--;
    for (i = 0; i < groups; i++) {
        if (cnt[i]) {
            HeapFree(g_1077774c, 0, cnt[i]);
            cnt[i] = 0;
        }
    }
    HeapFree(g_1077774c, 0, cnt);
    COM_IFB_Release(&ini);
}

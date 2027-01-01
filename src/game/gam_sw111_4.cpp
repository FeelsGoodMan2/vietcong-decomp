// Campaign table, items of the scene, and two blocks of a saved game (view animations, script helpers).
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;
struct s_NOD;
extern HANDLE g_1077774c;
#define GALLOC(n) HeapAlloc(g_1077774c, 0, n)

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(ulong a, ulong b);
__declspec(dllimport) void COM_EXCP_SetTxtProc(ulong a, char *b);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void *INI_read_file(const char *name, char *sec, char *fmt, ulong *cnt, int a);
__declspec(dllimport) void INI_release(void *p);
__declspec(dllimport) void GAM_SAV_Get(void *p, char *buf, ulong &pos, ulong n);
__declspec(dllimport) long SCR_LoadScriptGlobals(int h, char *data);
__declspec(dllimport) s_NOD *BES_NOD_GetEntity(s_NOD *n, char *name);

struct s_GAM_level {
    int m_id;
    int m_4, m_8, m_c;
    char m_name[0x40];
    unsigned int m_exp;
};
extern s_GAM_level *g_106b4538;
extern unsigned int g_106ae1f4;

// Reads the missions of the campaign (ini\campaign.txt).
// FUNCTION: GAME 0x100cf000
void GAM_100cf000()
{
    ulong n;
    unsigned int i, j, num;
    g_106ae1f4 = 0;
    if (g_106b4538) {
        HeapFree(g_1077774c, 0, g_106b4538);
        g_106b4538 = 0;
    }
    int *data = (int *)INI_read_file("ini\\campaign.txt", "MIS", "iiisi", &n, 0);
    int k = 0;
    g_106ae1f4 = n;
    g_106b4538 = (s_GAM_level *)GALLOC(n * sizeof(s_GAM_level));
    memset(g_106b4538, 0, n * sizeof(s_GAM_level));
    num = n;
    k = 0;
    for (i = 0; i < n; i++) {
        g_106b4538[i].m_id = data[k++];
        g_106b4538[i].m_4 = data[k++];
        g_106b4538[i].m_8 = data[k++];
        strcpy(g_106b4538[i].m_name, (char *)&data[k]);
        k += 16;
        g_106b4538[i].m_c = data[k++];
    }
    INI_release(data);
    data = (int *)INI_read_file("ini\\campaign.txt", "LEV", "ii", &n, 0);
    k = 0;
    for (i = 0; i < n; i++) {
        int id = data[k++];
        int exp = data[k++];
        for (j = 0; j < num; j++)
            if (g_106b4538[j].m_id == id) {
                g_106b4538[j].m_exp = exp;
                break;
            }
    }
    INI_release(data);
}

// ---- items
class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
struct s_GAM_xform { c_Vector3 m_pos, m_rot, m_scale; };
class c_GAM_wnode {
public:
    int _0[23];
    s_GAM_xform *m_5c;
};
struct s_NOD {
    s_NOD *m_0;                                     // parent
    c_GAM_wnode *m_4;
    char m_8[0x50];                                 // name
    unsigned int m_58;
    int _5c[3];
    unsigned int m_68;                              // children
    s_NOD **m_6c;
    int _70[3];
    int m_7c;                                       // type
    int *m_80;                                      // data by type
};
#pragma pack(push, 1)
struct s_GAM_createHdr {
    char m_type;
    int m_1;                                        // item
    int m_5;
    c_Vector3 m_pos, m_v1, m_v2, m_v3;
    unsigned int m_len;                             // bytes that follow
    unsigned int m_flags;
    unsigned char m_41;
};
struct s_GAM_createAmmo {
    s_GAM_createHdr m;
    char m_data[4];
};
#pragma pack(pop)
struct s_GAM_createMsg;
int GNET_SRV_CreateItem(int id, s_GAM_createMsg *m, int from, int *len); // 0x101614f0

struct s_GAM_ammoDef { unsigned short m_num; short _2[25]; };
struct s_GAM_weapDef { int _0[0x2a]; s_GAM_ammoDef m_a8[2]; };
extern s_GAM_weapDef *g_10830024[];
class c_GAM_wmodel {
public:
    int m_0;                                        // weapon
    int m_4;
    char *m_8;                                      // model
    int _c[5];
    int m_20;                                       // no weapon
    int _24[2];
};
extern c_GAM_wmodel g_106bf1a8[230];

#define EX(n) COM_EXCP_SetProc(0, 0xe3000 + n) /* place of a crash */

inline int GAM_ItemAmmo(int item, unsigned short *out)
{
    if (g_106bf1a8[item].m_20)
        return 0;
    s_GAM_weapDef *d = g_10830024[g_106bf1a8[item].m_0];
    if (!d)
        return 0;
    for (int i = 0; i < 2; i++)
        out[i] = d->m_a8[i].m_num;
    return 4;
}

// Creates the items of the scene (nodes "#<item>" and nodes of type 0x13) if create is set; the nodes "#..." are hidden.
// FUNCTION: GAME 0x100cf210
void GAM_100cf210(s_NOD *n, int create)
{
    unsigned short ammo[2];
    s_GAM_createHdr m;
    s_GAM_createAmmo ma;

    EX(0xd1);
    if (n->m_7c == 0x13)
        goto object;
    if (n->m_8[0] == '#') {
        EX(0xd2);
        switch (n->m_7c) {
        case 6:
            EX(0xd3);
            if (create) {
                EX(0xd4);
                COM_EXCP_SetTxtProc(0, n->m_8);
                memset(&m, 0, sizeof(m));
                m.m_1 = atoi(n->m_8 + 1);
                EX(0xd5);
                COM_EXCP_SetProc(1, m.m_1);
                if ((unsigned int)m.m_1 < 230 && g_106bf1a8[m.m_1].m_8) {
                    EX(0xd6);
                    m.m_pos = n->m_4->m_5c->m_pos;
                    EX(0xd7);
                    m.m_len = GAM_ItemAmmo(m.m_1, ammo);
                    EX(0xd8);
                    if (!m.m_len) {
                        EX(0xd9);
                        GNET_SRV_CreateItem(0, (s_GAM_createMsg *)&m, 0, 0);
                        EX(0xda);
                    } else {
                        EX(0xdb);
                        ma.m = m;
                        memcpy(ma.m_data, ammo, m.m_len);
                        GNET_SRV_CreateItem(0, (s_GAM_createMsg *)&ma, 0, 0);
                        EX(0xdc);
                    }
                } else
                    COM_message("Wrong item type: %s", n->m_8);
                EX(0xdd);
            }
            break;
        case 0:
        object:
            EX(0xde);
            COM_EXCP_SetTxtProc(0, n->m_8);
            if (n->m_7c == 0)
                n->m_58 |= 0x8000;
            EX(0xdf);
            if (create) {
                EX(0xe0);
                memset(&m, 0, sizeof(m));
                switch (n->m_7c) {
                case 0x13:
                    m.m_1 = *n->m_80;
                    break;
                case 0:
                    m.m_1 = atoi(n->m_8 + 1);
                    break;
                }
                EX(0xe1);
                COM_EXCP_SetProc(1, m.m_1);
                if ((unsigned int)m.m_1 < 230 && g_106bf1a8[m.m_1].m_8) {
                    EX(0xe2);
                    m.m_pos = n->m_4->m_5c->m_pos;
                    EX(0xe3);
                    m.m_len = GAM_ItemAmmo(m.m_1, ammo);
                    EX(0xe4);
                    if (!m.m_len) {
                        EX(0xe5);
                        GNET_SRV_CreateItem(0, (s_GAM_createMsg *)&m, (int)n, 0);
                        EX(0xe6);
                    } else {
                        EX(0xe7);
                        ma.m = m;
                        EX(0xe8);
                        COM_EXCP_SetProc(2, m.m_len);
                        memcpy(ma.m_data, ammo, m.m_len);
                        EX(0xe9);
                        GNET_SRV_CreateItem(0, (s_GAM_createMsg *)&ma, (int)n, 0);
                        EX(0xea);
                    }
                } else
                    COM_message("Wrong item type: %s", n->m_8);
            }
            EX(0xe9);
            break;
        }
    }
    EX(0xea);
    for (unsigned int i = 0; i < n->m_68; i++) {
        EX(0xeb);
        GAM_100cf210(n->m_6c[i], create);
        EX(0xec);
    }
    EX(0x133);
}

// ---- saved view animation
struct s_GAM_pe8 { char *m_00; int m_04; };
extern s_GAM_pe8 *g_106ad2ac[];
extern unsigned int g_106c2be4;
extern s_NOD *g_1022fc90;                           // root of the scene
int GAM_LoadAnimFile(char *name);                   // 0x10031f40

inline s_GAM_pe8 *GAM_AnimFile(unsigned int i) { return g_106ad2ac[i]; }
inline int GAM_SameAnim(s_GAM_pe8 *e, char *name) 
{
    char *a = e->m_00;
    return COM_TXT_strings_same(a, name);
}

// Animation file by its name; loads it when it is new.
inline s_GAM_pe8 *GAM_GetAnimFile(char *name)
{
    for (unsigned int i = 0; i < g_106c2be4; i++)
        if (GAM_SameAnim(g_106ad2ac[i], name))
            return GAM_AnimFile(i);
    s_GAM_pe8 *e = (s_GAM_pe8 *)GALLOC(sizeof(s_GAM_pe8));
    g_106ad2ac[g_106c2be4] = e;
    e->m_00 = (char *)GALLOC(strlen(name) + 1);
    strcpy(e->m_00, name);
    e->m_04 = GAM_LoadAnimFile(name);
    g_106c2be4++;
    return g_106ad2ac[g_106c2be4 - 1];
}

struct s_GAM_sav50 {                                // s_GAM_ViewAnim
    void Load(char *buf, ulong &pos);
    char m_0[0x80];                                 // file
    s_GAM_pe8 *m_80;
    int m_84, m_88, m_8c;
    s_NOD *m_90;                                    // linked object
    int m_94, m_98;
};

// FUNCTION: GAME 0x100d0320
void s_GAM_sav50::Load(char *buf, ulong &pos)
{
    ulong len;
    if (buf[pos]) {
        GAM_SAV_Get(m_0, buf, pos, 0x80);
        m_80 = GAM_GetAnimFile(m_0);
        GAM_SAV_Get(&m_84, buf, pos, 4);
        GAM_SAV_Get(&m_88, buf, pos, 4);
        GAM_SAV_Get(&m_8c, buf, pos, 4);
        GAM_SAV_Get(&m_94, buf, pos, 4);
        GAM_SAV_Get(&m_98, buf, pos, 4);
        GAM_SAV_Get(&len, buf, pos, 4);
        if (len) {
            m_90 = BES_NOD_GetEntity(g_1022fc90, buf + pos);
            if (!m_90)
                COM_message("s_GAM_ViewAnim::Load() failed : link object not found: %s", buf + pos);
            pos += len;
        } else
            m_90 = 0;
        if (!m_80) {
            COM_message("Load: ViewAnim [%s] error", m_0);
            m_0[0] = 0;
        }
    } else {
        m_0[0] = 0;
        m_80 = 0;
        pos += 4;
    }
}

// ---- saved script helpers
inline int GAM_SameName(char *a, s_NOD *n) { return COM_TXT_strings_same(a, n->m_8); }
struct s_GAM_scrHelper {                            // c_GAM_ScriptHelper
    void Load(char *buf, ulong &pos)
    {
        long len;
        GAM_SAV_Get(&len, buf, pos, 4);
        pos += len;                                 // name
        GAM_SAV_Get(&m_08, buf, pos, 4);
        GAM_SAV_Get(&m_0c, buf, pos, 4);
        GAM_SAV_Get(&len, buf, pos, 4);
        if (len && m_04) {
            if (len != SCR_LoadScriptGlobals(m_04, buf + pos))
                COM_message("c_GAM_ScriptHelper::Load() warning");
        }
        pos += len;
    }
    s_NOD *m_00;
    int m_04;                                       // script
    int m_08, m_0c;
};
struct s_SC_save3 {
    void Get(char *buf, ulong &pos);
    unsigned int m_num;
    s_GAM_scrHelper *m_4;
};

// FUNCTION: GAME 0x100d33c0
void s_SC_save3::Get(char *buf, ulong &pos)
{
    ulong n;
    char name[64];
    GAM_SAV_Get(&n, buf, pos, 4);
    for (ulong i = 0; i < n; i++) {
        unsigned int j;
        int len = *(int *)(buf + pos);
        memcpy(name, buf + pos + 4, len);
        name[len] = 0;
        for (j = 0; j < m_num; j++)
            if (GAM_SameName(name, m_4[j].m_00)) {
                m_4[j].Load(buf, pos);
                break;
            }
        if (j == m_num) {
            s_GAM_scrHelper skip;                   // its script handle is not initialised, as in the original
            skip.Load(buf, pos);
        }
    }
}

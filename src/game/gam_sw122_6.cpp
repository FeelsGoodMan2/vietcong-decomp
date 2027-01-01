// swarm worker 122: normals blend, player BES list, AI load
#include <windows.h>
#include <string.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
inline c_Vector3 operator*(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}
inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
__declspec(dllimport) void COM_NormalChar3tocVec3(char *c, c_Vector3 *v);

class c_GAM_c7c {
public:
    void Lerp(char *a, char *b, float ka, float kb); // 0x10187510

    c_Vector3 m_v[3];
};

// FUNCTION: GAME 0x10187510
void c_GAM_c7c::Lerp(char *a, char *b, float ka, float kb)
{
    c_Vector3 va, vb;
    COM_NormalChar3tocVec3(a, &va);
    COM_NormalChar3tocVec3(b, &vb);
    m_v[0] = va * ka + vb * kb;
    COM_NormalChar3tocVec3(a + 3, &va);
    COM_NormalChar3tocVec3(b + 3, &vb);
    m_v[1] = va * ka + vb * kb;
    COM_NormalChar3tocVec3(a + 6, &va);
    COM_NormalChar3tocVec3(b + 6, &vb);
    m_v[2] = va * ka + vb * kb;
}

struct s_NOD;
class c_ske_skelet;
class c_ISKE;
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long flags, void *info);
__declspec(dllimport) unsigned long XBES_Add_Scene(s_NOD *n);
__declspec(dllimport) c_ISKE *BES_GetFirst_ISKE(s_NOD *n);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *COM_MSHDEF_XLoadData(c_ske_skelet *s, char *name);

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual int V24();
};
extern c_GAM_drv7 *g_1077748c;
extern HANDLE g_1077774c;
extern char g_10210c60[];

struct s_GAM_besEntry {
    char m_name[0x104];
    s_NOD *m_104;
    c_ske_skelet **m_108;
    c_ske_skelet *m_10c;
    void *m_110;
};
struct s_GAM_besOpt { int m_0; void *m_4; };

class c_GAM_PlayerLoader {
public:
    void Load(char *bes);                           // 0x10191880

    unsigned int m_count;
    s_GAM_besEntry *m_e[1];
};

// FUNCTION: GAME 0x10191880
void c_GAM_PlayerLoader::Load(char *bes)
{
    char name[0xfc];
    strcpy(name, bes);
    COM_TXT_ConvertToSmallCaseString(name);
    LG(3, "c_GAM_PL_LoadedBES_list::PreLoadBES : %s", name);
    for (unsigned int i = 0; i < m_count; i++)
        if (!strcmp(m_e[i]->m_name, name))
            return;
    LG(3, "c_GAM_PL_LoadedBES_list::PreLoadBES : not found, loading BES");
    m_e[m_count] = (s_GAM_besEntry *)HeapAlloc(g_1077774c, 0, 0x114);
    s_GAM_besEntry *e = m_e[m_count];
    s_GAM_besOpt opt;
    opt.m_0 = 8;
    opt.m_4 = g_10210c60;
    e->m_104 = BES_Load(name, 0x18, &opt);
    e->m_110 = 0;
    if (!e->m_104)
        return;
    XBES_Add_Scene(e->m_104);
    e->m_108 = (c_ske_skelet **)BES_GetFirst_ISKE(e->m_104);
    e->m_10c = *e->m_108;
    strcpy(e->m_name, name);
    m_count++;
    if (!g_1077748c->V24())
        return;
    char path[0xfc];
    strcpy(path, bes);
    COM_TXT_CutFilenameExtension(path);
    strcat(path, ".xdt");
    if (BF_FileExist(path))
        e->m_110 = COM_MSHDEF_XLoadData(e->m_10c, path);
}

struct s_GAM_ply8k {
    int _00[2];
    int m_8;
    int m_c;
    int m_10;
};
extern unsigned int g_1080c770;
extern s_GAM_ply8k *g_1080c774[];

inline s_GAM_ply8k *GAM_FindByKey122(int key)
{
    for (unsigned int i = 0; i < g_1080c770; i++)
        if ((((g_1080c774[i]->m_8 << 8) + g_1080c774[i]->m_c) << 16) + g_1080c774[i]->m_10 == key)
            return g_1080c774[i];
    return 0;
}

struct s_GAM_aiPt122 {
    c_Vector3 m_0;
    s_GAM_ply8k *m_c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
};

struct s_GAM_PL_ai318 {
    void Load(char *buf, unsigned long &pos);       // 0x101925d0

    int m_0;
    int m_4;
    int m_8;
    unsigned int m_c;
    int m_10;
    int m_14;
    s_GAM_aiPt122 m_pt[0x40];
    int m_818;
    s_GAM_ply8k *m_81c;
    int m_820;
    int m_824;
    int m_828;
};

#define RD(v) pos += 4; v = *(int *)(buf + pos)

// FUNCTION: GAME 0x101925d0
void s_GAM_PL_ai318::Load(char *buf, unsigned long &pos)
{
    unsigned int i;
    RD(m_4);
    RD(m_c);
    RD(m_10);
    RD(m_14);
    RD(m_820);
    pos += 4;
    m_81c = 0;
    m_818 = *(int *)(buf + pos);
    RD(m_824);
    RD(m_828);
    RD(i);
    pos += 4;
    m_81c = GAM_FindByKey122(i);
    for (i = 0; i < m_c; i++) {
        m_pt[i].m_0 = *(c_Vector3 *)(buf + pos);
        pos += 0xc;
        m_pt[i].m_10 = *(int *)(buf + pos);
        RD(m_pt[i].m_14);
        RD(m_pt[i].m_18);
        RD(m_pt[i].m_1c);
        int key;
        RD(key);
        pos += 4;
        if (key == -1)
            m_pt[i].m_c = 0;
        else
            m_pt[i].m_c = GAM_FindByKey122(key);
    }
}

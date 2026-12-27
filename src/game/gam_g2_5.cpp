// Part A group 5: wide font write, AI checkpoint, shake, weapon attach/reload, stats, bone remap.

class c_Vector3 {
public:
    float x, y, z;
};

class c_ISKE;
struct s_NOD;
__declspec(dllimport) void ISKE_AddAttObjExt(c_ISKE *iske, s_NOD *nod, void *bone, int flag);
__declspec(dllimport) void ISKE_RemAttObjExt(c_ISKE *iske, s_NOD *nod, void *bone);

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65();
    virtual void PrintW(float x, float y, int font, float sx, float sy, unsigned long col, unsigned short *s); // +0x108 (66)
};
extern c_GAM_drv7 *g_1077748c;

class c_GAM_ptQ {
public:
    int Peek(c_Vector3 *out);                       // 0x100c8530
};

struct s_GAM_side28 {
    unsigned char *m_00;
    unsigned char _04[0x18];
};
extern s_GAM_side28 g_106ae090[10];

class c_GAM_shake {
public:
    void Add(float v);

    float m_00;
};

struct s_GAM_anim;

class c_GAM_player {
public:
    void AddAnim(s_GAM_anim *anim);                 // 0x10172ca0
    int Get_328State();                             // 0x1018c890
};
extern c_GAM_player *g_1080d458;

struct s_GAM_camState {
    unsigned int Get04();                           // 0x10102d30
};
extern s_GAM_camState g_10778120;

extern c_ISKE *g_1080365c;

struct s_GAM_weapDef {
    unsigned char _000[0x164];
    void *m_164;
    unsigned char _168[0x94];
    s_GAM_anim *m_1fc[4];
};

class c_GAM_weapon {
public:
    void Scr3pv_Reload(c_GAM_player *who);          // 0x101c67d0
    void Func_101c6d00();
    void Func_101c6d40();
    void Func_101c98c0();

    s_GAM_weapDef *m_00;
    c_GAM_player *m_04;
    int _08[3];
    s_NOD *m_14;
    unsigned char _18[0x48];
    int m_60;
};

class c_GAM_weapDef9 {
public:
    void FreeScene();                               // 0x101c5460
};
extern c_GAM_weapDef9 *g_10830024[0xa0];

extern int g_1082df94;
extern int g_1082dff0;
extern float g_1082e014[0xa0];

struct s_ED_boneName {
    unsigned int m_00;
    char m_04[0x20];
};
extern s_ED_boneName g_101fc010[];

struct s_GAM_animEv {
    int _00[5];
    unsigned int m_14;
    int _18[4];
};

class c_GAM_1017f040_obj {
public:
    void Func_10085fc0();

    unsigned int m_00;
    s_GAM_animEv *m_04;
};

// FUNCTION: GAME 0x101b9640
void SC_Fnt_WriteW(float a, float b, unsigned short *c, float d, unsigned long e)
{
    g_1077748c->PrintW(a, b, 0, d, d, e, c);
}

// FUNCTION: GAME 0x101bcc70
int SC_Ai_GetCurCheckPoint(unsigned long a, unsigned long b, c_Vector3 *c)
{
    return ((c_GAM_ptQ *)(g_106ae090[a].m_00 + b * 0x920 + 0x20))->Peek(c);
}

// FUNCTION: GAME 0x101c2770
void c_GAM_shake::Add(float v)
{
    m_00 += v;
    if (m_00 > 50.0f)
        m_00 = 50.0f;
}

// FUNCTION: GAME 0x101c6d00
void c_GAM_weapon::Func_101c6d00()
{
    if (m_14 && !m_60) {
        ISKE_AddAttObjExt(g_1080365c, m_14, m_00->m_164, 0);
        m_60 = 1;
    }
}

// FUNCTION: GAME 0x101c6d40
void c_GAM_weapon::Func_101c6d40()
{
    if (m_14 && m_60) {
        ISKE_RemAttObjExt(g_1080365c, m_14, m_00->m_164);
        m_60 = 0;
    }
}

// FUNCTION: GAME 0x101c98c0
void c_GAM_weapon::Func_101c98c0()
{
    if (m_00->m_1fc[m_04->Get_328State()])
        m_04->AddAnim(m_00->m_1fc[m_04->Get_328State()]);
    if (g_1080d458 != m_04 || g_10778120.Get04() != 3)
        Scr3pv_Reload(m_04);
}

// FUNCTION: GAME 0x101cf2f0
void GAM_101cf2f0()
{
    for (unsigned int i = 0; i < 0xa0; i++)
        if (g_10830024[i])
            g_10830024[i]->FreeScene();
}

// FUNCTION: GAME 0x101d3cd0
void GAM_StatHit(int wpn, float hp, int first)
{
    g_1082e014[wpn] += hp;
    if ((unsigned int)wpn >= 0x1d && (unsigned int)wpn <= 0x1e) {
        g_1082dff0 = 1;
        return;
    }
    if (first)
        g_1082df94++;
}

// FUNCTION: GAME 0x10085fc0
void c_GAM_1017f040_obj::Func_10085fc0()
{
    for (unsigned int i = 0; i < m_00; i++)
        m_04[i].m_14 = g_101fc010[m_04[i].m_14].m_00;
}

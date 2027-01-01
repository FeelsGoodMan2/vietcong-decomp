// Swarm 14, part 3: equipment tables, console layout, player debug text, map markers, level init, score table.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
struct s_NOD;
struct s_REN_VideoOpt { int m_0; int m_4; };
__declspec(dllimport) void *INI_read_file(const char *file, char *sec, char *key, unsigned long *n, int a);
__declspec(dllimport) void INI_release(void *p);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);
__declspec(dllimport) int SCR_DeleteScript(int h);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *s, unsigned short *out);

extern HANDLE g_1077774c;

inline char *COM_StrDup(char *s)
{
    char *r = (char *)HeapAlloc(g_1077774c, 0, strlen(s) + 1);
    strcpy(r, s);
    return r;
}

// ---- equipment tables
struct s_GAM_aegRow { int m_id; char m_name[0x40]; };
struct s_GAM_aegRow2 { int m_a; int m_b; char m_name[0x40]; };
struct s_GAM_aegEnt { int m_a; int m_b; char *m_name; };
class c_GAM_AEG {
public:
    void Init(int a);                               // 0x100da7a0
    char *m_bes[0x80];
    unsigned int m_numHead;         // +0x200
    unsigned int m_numBody;         // +0x204
    s_GAM_aegEnt *m_head;           // +0x208
    s_GAM_aegEnt *m_body;           // +0x20c
};

// FUNCTION: GAME 0x100da7a0
void c_GAM_AEG::Init(int a)
{
    unsigned long n;
    char *buf = (char *)INI_read_file("ini\\eqp.txt", "BES", "is", &n, 0);
    char *p;
    unsigned int i;
    i = 0;
    if (n > 0) {
        p = buf;
        do {
        unsigned int id = *(unsigned int *)p;
        p += 4;
        if (id > 0 && id < 0x80) {
            m_bes[id] = (char *)HeapAlloc(g_1077774c, 0, strlen(p) + 1);
            strcpy(m_bes[id], p);
        } else
            COM_message("c_GAM_AEG::Init() : BES index out of range (%d)", id);
        p += 0x40;
        i++;
        } while (i < n);
    }
    INI_release(buf);
    buf = (char *)INI_read_file("ini\\eqp.txt", "EQP_HEAD", "iis", &n, 0);
    p = buf;
    if (n > 0) {
        m_head = (s_GAM_aegEnt *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_aegEnt));
        m_numHead = 0;
        for (i = 0; i < n; i++) {
            m_head[m_numHead].m_a = *(int *)p;
            p += 4;
            m_head[m_numHead].m_b = *(int *)p;
            p += 4;
            m_head[m_numHead].m_name = (char *)HeapAlloc(g_1077774c, 0, strlen(p) + 1);
            strcpy(m_head[m_numHead].m_name, p);
            p += 0x40;
            m_numHead++;
        }
    }
    INI_release(buf);
    buf = (char *)INI_read_file("ini\\eqp.txt", "EQP_BODY", "iis", &n, 0);
    p = buf;
    if (n > 0) {
        m_body = (s_GAM_aegEnt *)HeapAlloc(g_1077774c, 0, n * sizeof(s_GAM_aegEnt));
        m_numBody = 0;
        for (i = 0; i < n; i++) {
            m_body[m_numBody].m_a = *(int *)p;
            p += 4;
            m_body[m_numBody].m_b = *(int *)p;
            p += 4;
            m_body[m_numBody].m_name = (char *)HeapAlloc(g_1077774c, 0, strlen(p) + 1);
            strcpy(m_body[m_numBody].m_name, p);
            p += 0x40;
            m_numBody++;
        }
    }
    INI_release(buf);
}

// ---- window layout
class c_GAM_font { public: int GetMetric(int id, unsigned int *out); }; // 0x10003320
struct s_GAM_rc { int x, y, w, h; };
extern int g_1071bac0, g_1071bafc, g_1071bb50;
class c_GAM_wnd14 {
public:
    void Layout();                                  // 0x10105ed0
    int _00[3];
    s_GAM_rc m_0c;
    int _1c;
    c_GAM_font *m_20;
    int _24[0x34];
    s_GAM_rc m_f4;
    s_GAM_rc m_104;
    s_GAM_rc m_114;
    s_GAM_rc m_124;
    s_GAM_rc m_134;
    s_GAM_rc m_144;
    s_GAM_rc m_154;
    s_GAM_rc m_164;
    s_GAM_rc m_174;
    s_GAM_rc m_184;
    s_GAM_rc m_194;
    s_GAM_rc m_1a4;
    s_GAM_rc m_1b4;
    s_GAM_rc m_1c4;
};

// STUB: GAME 0x10105ed0 register allocation of the line height and title width locals
void c_GAM_wnd14::Layout()
{
    s_GAM_rc rc = m_0c;
    int bw = (int)(g_1071bac0 * 0.87f);
    int bh = (int)(g_1071bafc * 0.85f);
    unsigned int lh;
    m_20->GetMetric(0x16, &lh);
    int sw = g_1071bac0 + g_1071bb50 * 2 + 2;
    m_f4.x = 0;
    m_f4.y = 0;
    m_f4.w = rc.w = rc.w - sw + 1;
    m_f4.h = lh;
    m_104.x = 0;
    m_104.y = lh - 1;
    m_104.w = (rc.w - lh) / 2 + 1;
    m_104.h = rc.h - g_1071bb50 * 2 - g_1071bafc - lh + 1;
    m_114.x = m_104.w + lh;
    m_114.y = m_104.y;
    m_114.w = m_104.w;
    m_114.h = m_104.h;
    m_124.x = 0;
    int y = lh - 1 + m_104.h;
    m_124.y = y - 1;
    m_124.w = rc.w;
    m_124.h = g_1071bafc + g_1071bb50 * 2;
    m_154.x = g_1071bb50;
    m_154.y = y + g_1071bb50;
    m_154.w = bw;
    m_154.h = bh;
    m_164.x = m_154.w + m_154.x + g_1071bb50;
    m_164.y = m_154.y;
    m_164.w = m_154.w;
    m_164.h = m_154.h;
    m_174.x = m_114.x + g_1071bb50;
    m_174.y = m_154.y;
    m_174.w = m_154.w;
    m_174.h = m_154.h;
    m_184.x = m_154.w + m_174.x + g_1071bb50;
    m_184.y = m_154.y;
    m_184.w = m_154.w;
    m_184.h = m_154.h;
    m_134.x = m_104.w - 1;
    m_134.y = lh - 1;
    m_134.w = lh + 2;
    m_134.h = m_104.h;
    int x = rc.w - 1;
    m_144.x = x;
    m_144.y = 0;
    m_144.w = sw;
    m_144.h = rc.h;
    x += g_1071bb50;
    y = g_1071bb50;
    m_1b4.x = x;
    m_1b4.y = y;
    m_1b4.w = g_1071bac0;
    m_1b4.h = g_1071bafc;
    y += g_1071bb50 + g_1071bafc;
    m_1c4.x = x;
    m_1c4.y = y;
    m_1c4.w = g_1071bac0;
    m_1c4.h = g_1071bafc;
    y = rc.h - (g_1071bb50 + g_1071bafc) * 2;
    m_194.x = x;
    m_194.y = y;
    m_194.w = g_1071bac0;
    m_194.h = g_1071bafc;
    y += g_1071bb50 + g_1071bafc;
    m_1a4.x = x;
    m_1a4.y = y;
    m_1a4.w = g_1071bac0;
    m_1a4.h = g_1071bafc;
}

// ---- players
struct s_GAM_seen { class c_GAM_ply14 *m_0; c_Vector3 m_4; int m_10; };
class c_GAM_vis14 { public: void Collect(s_GAM_seen *out, unsigned int *n); }; // 0x101939a0
class c_GAM_ai14 {
public:
    int Get27c();                                   // 0x101a4cd0
    int _00[8];
    int m_20;
    int _24[11];
    int m_50;
    int _54[0x47];
    int m_170;
    int _174[0x37];
    int m_250;
    int _254[0x31];
    c_GAM_vis14 m_318;
};
struct s_GAM_hp14 { int _00[2]; float m_8; int _0c; float m_10; };
struct s_GAM_378 { int _00[0x28]; int m_a0; };
struct s_GAM_mp14 {
    int m_0;
    int _04[3];
    int m_10, m_14, m_18, _1c, m_20, _24;
    unsigned short m_28[0x66];
    int *m_f4;
    int _f8[0xb21];
    int m_2d7c, m_2d80, m_2d84, m_2d88;
    int _2d8c[0x77];
    int m_2f68;
    int _2f6c[5];
    int m_2f80;
};
class c_GAM_ply14 {
public:
    char *GetName();                                // 0x10181500
    c_Vector3 GetPos();                             // 0x1018b9a0
    float Get_fc();                                 // 0x1018ba30
    float Get_f4();                                 // 0x1018ba40
    int IsDead();                                   // 0x1018cc80
    int IsInside();                                 // 0x1018cca0
    void GetGroup(c_GAM_ply14 **out, unsigned int *n, int a); // 0x1017b720
    int IsInactive() { return (~m_c8 & 0x2000) == 0; }

    int _00[2];
    int m_8, m_c, m_10, m_14, m_18;
    int _1c[0x2b];
    unsigned int m_c8;
    int _cc[11];
    float m_f8, m_fc, m_100, m_104;
    int _108;
    s_GAM_mp14 *m_10c;
    int _110[0x70];
    s_GAM_hp14 *m_2d0;
    int _2d4[0x29];
    s_GAM_378 *m_378;
    int _37c[0xbf];
    c_GAM_ai14 *m_678;
};
extern unsigned int g_1080c770;
extern c_GAM_ply14 *g_1080c774[];
struct s_GAM_dbgLine { unsigned int m_0; char *m_4; char *m_8; };

// FUNCTION: GAME 0x100d22e0
int GAM_DbgPlayers(s_GAM_dbgLine *out, unsigned int *num)
{
    char buf[0x1000];
    char ai[0x1000];
    if (*num < g_1080c770) {
        *num = g_1080c770;
        return 0;
    }
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_ply14 *p = g_1080c774[i];
        int mem = p->m_10, grp = p->m_c, side = p->m_8;
        sprintf(buf, "%d/%d/%d %s", side, grp, mem, p->GetName());
        if (!(~p->m_c8 & 0x2000))
            strcat(buf, " INACT");
        if (p->IsInside())
            strcat(buf, " DTH");
        else if (p->IsDead())
            strcat(buf, " WOUND");
        out[i].m_0 = i;
        out[i].m_4 = (char *)HeapAlloc(g_1077774c, 0, strlen(buf) + 1);
        strcpy(out[i].m_4, buf);
        float rx = p->m_f8, r1 = p->m_104, r0 = p->m_100;
        s_GAM_378 *o = p->m_378;
        s_GAM_hp14 *hp = p->m_2d0;
        sprintf(buf, "hp: %2.2f max: %2.2f  dth: %d\npos: %2.2f %2.2f %2.2f  rotz: %2.2f %2.2f %2.2f  rx: %2.2f %2.2f\n",
                hp->m_8, hp->m_10, o->m_a0, p->GetPos().x, p->GetPos().y, p->GetPos().z,
                p->Get_fc(), r0, r1, p->Get_f4(), rx);
        c_GAM_ai14 *a = p->m_678;
        if (a) {
            int l0 = a->m_20, l1 = a->m_50, l2 = a->m_170, l9 = a->m_250;
            sprintf(ai, "=== AI ===\nScriptmode: %d  L9: %d  L2: %d L1: %d L0: %d\n",
                    !a->Get27c(), l9, l2, l1, l0);
            strcat(buf, ai);
        }
        out[i].m_8 = (char *)HeapAlloc(g_1077774c, 0, strlen(buf) + 1);
        strcpy(out[i].m_8, buf);
    }
    *num = g_1080c770;
    return 1;
}

class c_GAM_auras14 { public: void Apply(s_GAM_mp14 *pl, int kind, float k); int m_num; }; // 0x101273a0
struct s_GAM_mtx14 { c_Vector3 m_0; int _0c[6]; c_Vector3 m_24; };
class c_GAM_iface14 {
public:
#define V8(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); \
    virtual void a##4(); virtual void a##5(); virtual void a##6(); virtual void a##7();
    V8(a) V8(b) V8(c)
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual s_GAM_mtx14 *GetCam();                  // +0x70
    virtual void d5(); virtual void d6(); virtual void d7();
    V8(e) V8(f) V8(g) V8(h)
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3(); virtual void i4();
    virtual void Set114(int a);                     // +0x114
};
struct s_GAM_rel14 { float m[8][10]; };
struct s_GAM_mapObj { int _00[0x3d]; c_GAM_ply14 *m_f4; };
extern c_GAM_iface14 *g_1077748c;
extern s_GAM_rel14 g_106adef0;
extern c_GAM_auras14 g_107620f8;
extern s_GAM_mapObj *g_10776d1c;
extern int g_10768544, g_1075ce1c, g_10777338, g_10777340;
extern c_Vector3 g_107632e0;
int GAM_IsMapObj(s_GAM_mapObj *o);                  // 0x10163d30
void GAM_MapMark(c_GAM_ply14 *me, c_GAM_ply14 *p, c_Vector3 *pos, float a, int col); // 0x101141f0

// FUNCTION: GAME 0x10114530
void GAM_MapMarks(c_GAM_ply14 *me, float a, int only)
{
    unsigned int n;
    if (only) {
        g_10777338 = 1;
        n = 0;
    } else {
        g_10777338 = 0;
        if (g_10776d1c) {
            if (GAM_IsMapObj(g_10776d1c) && g_10776d1c->m_f4) {
                GAM_MapMark(me, g_10776d1c->m_f4, NULL, a, g_10768544);
                g_10777338 = 1;
            } else
                g_10776d1c = NULL;
        }
        if (g_1075ce1c) {
            GAM_MapMark(me, NULL, &g_107632e0, a, g_1075ce1c);
            g_10777338 = 1;
        }
        if (g_10777340)
            return;
        if ((unsigned int)me->m_14 > 0 && (unsigned int)me->m_14 <= 3)
            return;
        g_1077748c->Set114(1);
        int side = me->m_8;
        unsigned int i;
        for (i = 0; i < g_1080c770; i++) {
            c_GAM_ply14 *p = g_1080c774[i];
            if (p != me && !(g_106adef0.m[side][p->m_8] < 0.0f)
                && (!me->m_14 || me->m_14 != p->m_14 || me->m_18 == p->m_18))
                GAM_MapMark(me, p, NULL, a, 0);
        }
        c_GAM_ply14 *list[64];
        s_GAM_seen tmp[32];
        s_GAM_seen out[64];
        unsigned int num = 64;
        unsigned int cnt;
        me->GetGroup(list, &num, 1);
        n = 0;
        for (i = 0; i < num; i++) {
            if (list[i]->m_678) {
                cnt = 32;
                list[i]->m_678->m_318.Collect(tmp, &cnt);
                for (unsigned int j = 0; j < cnt; j++)
                    if (tmp[j].m_0) {
                        unsigned int k;
                        for (k = 0; k < n; k++)
                            if (out[k].m_0 == tmp[j].m_0)
                                break;
                        if (k == n)
                            out[n++] = tmp[j];
                    }
            }
        }
        for (i = 0; i < n; i++)
            GAM_MapMark(me, out[i].m_0, &out[i].m_4, a, 0);
    }
    switch (me->m_10c->m_2f68) {
    case 4:
    case 0x18:
        g_107620f8.Apply(me->m_10c, 2, a);
        break;
    case 5:
    case 0x19:
        g_107620f8.Apply(me->m_10c, 3, a);
        break;
    }
    if (n)
        g_10777338 = 1;
}

// ---- level start
class c_GAM_scripts14 {
public:
    int LoadRender();                               // 0x100c4ab0
    int LoadLevel(int force);                       // 0x100c4cf0
    void Tick(float dt);                            // 0x100c5160
    int m_0;
};
class c_GAM_groups14 { public: void Init(); };      // 0x100c56e0
class c_GAM_102adac { public: void Init(); };       // 0x100d18d0
class c_GAM_scrHlp14 {
public:
    void CallScript(int id);                        // 0x100d3140
    void Free()
    {
        CallScript(2);
        if (m_4) {
            SCR_DeleteScript(m_4);
            SCR_MakeException(0, 0x10001, m_4, 0);
            m_4 = 0;
        }
    }
    void *m_0;
    int m_4, m_8, m_c;
};
class c_GAM_ccoll14 {
public:
    void Collect(s_NOD *n);                         // 0x100d3250
    void Free()
    {
        for (unsigned int i = 0; i < m_count; i++)
            m_ents[i].Free();
        m_count = 0;
        if (m_ents) {
            HeapFree(g_1077774c, 0, m_ents);
            m_ents = NULL;
        }
    }
    void Init(s_NOD *n)
    {
        Free();
        Collect(n);
        if (m_count) {
            m_ents = (c_GAM_scrHlp14 *)HeapAlloc(g_1077774c, 0, m_count * sizeof(c_GAM_scrHlp14));
            m_count = 0;
            Collect(n);
        }
    }
    unsigned int m_count;
    c_GAM_scrHlp14 *m_ents;
};
struct s_GAM_lvlInfo { int m[9]; };
struct s_GAM_renInfo { c_Vector3 m_0, m_c; };
extern int g_1080d468, g_10777fb8, g_10777fc0, g_10777fc4, g_10777fc8, g_10777fcc, g_10777fd8, g_10777fd0, g_1077811c;
extern char g_107ae990;
extern unsigned int g_106ae1e8, g_102039a4;
extern int g_106c2bfc, g_106b4500, g_106c2c00, g_106b4508, g_106b450c, g_106b4510, g_106b4514, g_106b4518, g_106b4520;
extern c_GAM_scripts14 g_106ad4b8, g_106ad4b0;
extern c_GAM_102adac g_106ad4ac;
extern s_NOD *g_1022fc90;
extern c_GAM_ccoll14 g_106b4540;
void GAM_SetSkinIds(int side);                      // 0x100c89a0
void GAM_HudReset();                                // 0x10112940
void GAM_101d0dc0();                                // 0x101d0dc0

// FUNCTION: GAME 0x100c8b00
int GAM_GameplayInit(int load, int force)
{
    g_1080d468 = 0;
    g_10777fb8 = 0;
    g_10777fc0 = 0;
    g_10777fc4 = 1;
    g_10777fc8 = 1;
    g_10777fcc = 0;
    g_10777fd8 = 0;
    g_10777fd0 = 0;
    g_1077811c = 0;
    g_107ae990 = 0;
    REN_GetVideoOpt()->m_4 = 1;
    GAM_SetSkinIds(0);
    g_102039a4 = g_106ae1e8 = 0xaaaaaaaa;
    g_106c2bfc = 0;
    g_106b4500 = 0;
    g_106c2c00 = 0;
    GAM_HudReset();
    COM_INFW_SetText("Init gameplay 0");
    GAM_101d0dc0();
    COM_INFW_SetText("Init gameplay 1");
    ((c_GAM_groups14 *)&g_106adef0)->Init();
    COM_INFW_SetText("Init gameplay 2");
    if (!g_106ad4b8.LoadLevel(force))
        return 0;
    if (g_106ad4b8.m_0) {
        s_GAM_lvlInfo info;
        memset(&info, 0, sizeof(info));
        info.m[0] = 7;
        COM_EXCP_SetProc(0, 0x63d6aa);
        COM_EXCP_SetProc(7, 0x63d6aa);
        void *r = SCR_ExecScript(g_106ad4b8.m_0, &info);
        COM_EXCP_SetProc(0, 0x63d6ab);
        COM_EXCP_SetProc(7, 0x63d6ab);
        if (!r)
            COM_message("c_GAM_LevelScript::SceneInit: %s", SCR_GetExecError(g_106ad4b8.m_0));
    }
    COM_INFW_SetText("Init gameplay 3");
    if (!load)
        g_106ad4b8.Tick(0.1f);
    COM_INFW_SetText("Init gameplay 4");
    g_106b4508 = 0;
    g_106b450c = 0;
    g_106b4510 = 0;
    g_106b4514 = 0;
    g_106b4518 = 0;
    g_106b4520 = 0;
    COM_INFW_SetText("Init gameplay 5");
    g_106ad4b0.LoadRender();
    if (g_106ad4b0.m_0) {
        s_GAM_renInfo info;
        info.m_0 = g_1077748c->GetCam()->m_0;
        info.m_c = g_1077748c->GetCam()->m_24;
        COM_EXCP_SetProc(0, 0x9fbde);
        COM_EXCP_SetProc(7, 0x9fbde);
        void *r = SCR_ExecScript(g_106ad4b0.m_0, &info);
        COM_EXCP_SetProc(0, 0x9fbdf);
        COM_EXCP_SetProc(7, 0x9fbdf);
        if (!r)
            COM_message("c_GAM_RenderControlScript::DoTick : %s", SCR_GetExecError(g_106ad4b0.m_0));
    }
    g_106ad4ac.Init();
    if (g_1022fc90)
        g_106b4540.Init(g_1022fc90);
    return 1;
}

// ---- score table
struct s_GAM_5dw { int m[5]; };
struct s_GAM_teamRow { int m_0, m_4, m_8, m_c, m_10; };
struct s_GAM_scoreRow {
    unsigned short *m_name;
    int m_class, m_team, m_c, m_10, m_14, m_18, m_1c;
    unsigned int m_color;
    int m_24, m_28, m_2c;
};
struct s_GAM_scoreTab {
    unsigned short *m_0, *m_4, *m_8;
    unsigned int m_num;
    s_GAM_scoreRow *m_rows;
    int m_numTeams;
    s_GAM_teamRow *m_teams;
    int m_1c;
    int m_20;
    s_GAM_5dw m_24;
    unsigned int m_38, m_3c;
};
struct s_GAM_class14 { int m_0; int _04[60]; };
struct s_GAM_teamInf { int m_0, m_4; int _08[5]; };
extern int g_1075cde0, g_107687a0, g_1071dae0, g_107c0f4c, g_107bddf4, g_1075ce00, g_107aecc0, g_1075cde8, g_1075cdec;
extern int g_1020da78, g_1076874c, g_1075cde4, g_1075ce04;
struct s_GAM_scCfg { int m_10[2], m_18[2]; };
extern s_GAM_scCfg g_1075cdf0;
extern s_GAM_teamInf g_106ae094[2];
extern s_GAM_mp14 *g_107c0fa0, *g_107ae9c8[64], *g_10776914;
extern char g_107c0f60[];
extern unsigned short g_1077809c[];
extern s_GAM_5dw g_1075ce08;
extern s_GAM_class14 g_1079a414[];
void GAM_LimitText(unsigned short *out, const char *sep, int brief); // 0x101259e0
void GAM_DrawScore(s_GAM_scoreTab *t);              // 0x10122590

// STUB: GAME 0x10125ac0 team row loop counts down with another pointer base
int GAM_ShowScore()
{
    if (g_1075cde0 && !g_107687a0 && !g_1071dae0 && (g_107c0f4c || (g_107c0fa0 && g_107c0fa0->m_0) || g_107bddf4)) {
    s_GAM_scoreTab t;
    s_GAM_teamRow teams[2];
    unsigned short limits[0x80];
    unsigned short name[0x100];
    s_GAM_scoreRow rows[64];
    t.m_0 = UNI_AnsiToUni(g_107c0f60, name);
    GAM_LimitText(limits, "", 0);
    t.m_4 = limits;
    t.m_8 = g_1077809c;
    t.m_1c = g_1075ce00 | 0x20;
    t.m_24 = g_1075ce08;
    t.m_38 = 0xffbda86e;
    unsigned int n = 0;
    unsigned int i;
    for (i = 0; i < 64; i++) {
        s_GAM_mp14 *p = g_107ae9c8[i];
        if (!p || p->m_18)
            continue;
        if (g_107aecc0 == 2 && g_107c0fa0 == p)
            continue;
        switch (p->m_14) {
        case 0:
            if (g_1075cde8)
                continue;
            break;
        case 1:
            if (g_1075cdec)
                continue;
            break;
        }
        if ((unsigned int)p->m_20 < 2 || (unsigned int)p->m_20 > 6)
            continue;
        rows[n].m_name = p->m_28;
        if (p->m_2f68)
            rows[n].m_class = g_1079a414[p->m_2f68].m_0;
        else
            rows[n].m_class = 0;
        if (!g_107c0fa0 && !g_1020da78) {
            rows[n].m_18 = -99999;
            rows[n].m_14 = -99999;
            rows[n].m_10 = -99999;
            rows[n].m_c = -99999;
        } else {
            rows[n].m_18 = p->m_2d84;
            rows[n].m_14 = p->m_2d80;
            rows[n].m_10 = p->m_2d7c;
            rows[n].m_c = p->m_2d88;
        }
        rows[n].m_1c = p->m_2f80;
        rows[n].m_team = p->m_14;
        if (p->m_10 == 1)
            rows[n].m_color = 0xffffffff;
        else if (p->m_f4 && *p->m_f4 == 1)
            rows[n].m_color = 0xffcccccc;
        else
            rows[n].m_color = 0xff666666;
        if (p == g_10776914)
            rows[n].m_24 = g_1076874c;
        else
            rows[n].m_24 = 0;
        n++;
    }
    if (g_1075cde4) {
        t.m_teams = teams;
        t.m_numTeams = 2;
        s_GAM_scCfg *c = &g_1075cdf0;
        s_GAM_teamInf *f = g_106ae094;
        for (i = 0; i < 2; i++) {
            s_GAM_teamRow *r = &teams[i];
            r->m_0 = c[0].m_10[0];
            r->m_c = c->m_18[0];
            r->m_8 = f->m_0;
            r->m_4 = f->m_4;
            c = (s_GAM_scCfg *)((int *)c + 1);
            f++;
        }
        t.m_20 = g_1075ce04;
    } else {
        t.m_numTeams = 1;
        t.m_teams = teams;
        teams[0].m_c = 0x55bda86e;
        teams[0].m_0 = 0;
        t.m_20 = 0;
        for (i = 0; i < n; i++)
            rows[i].m_team = 0;
    }
    for (i = 0; i < n; i++)
        if (!rows[i].m_class)
            rows[i].m_team = 0xff;
    t.m_3c = 0x30000000;
    t.m_num = n;
    t.m_rows = rows;
    GAM_DrawScore(&t);
    return 1;
    }
    return 0;
}

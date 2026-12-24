// Frame tick, voice command tables, weapon animation loader.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_INP_UniControl { int m_0; };
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_PROF2_Begin(unsigned long a);
__declspec(dllimport) void COM_PROF2_End(unsigned long a);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) unsigned long INP_UC_GetStatusJustPressed(s_INP_UniControl *u);
__declspec(dllimport) void COM_WP_Blockers_DoTick(float dt);
__declspec(dllimport) void COM_CARS_DoTick(float dt);
__declspec(dllimport) void COM_BURN_List_DoTick(float dt);
__declspec(dllimport) void COM_BURNLIGHT_DoTick(float dt);
__declspec(dllimport) char *COM_BURN_NET_GetLast(unsigned long *n);
__declspec(dllimport) void OSI_DoTick(float dt);
__declspec(dllimport) void PTC_DoTick(float dt);
__declspec(dllimport) void COM_PtcExt_DoTick(float dt);
__declspec(dllimport) void COM_FLRs_DoTick(float dt);
__declspec(dllimport) void COM_EVLIST_DoTick(float dt);
__declspec(dllimport) void COM_ExLights_DoTick(float dt);
__declspec(dllimport) void SNDS_DoTick();
__declspec(dllimport) void COM_SndExt_RenderFramePlayers(float dt);

class c_GAM_client12 {
public:
    void Tick(float dt);                            // 0x101488b0
};
class c_GAM_joinMenu {
public:
    void Open(int force);                           // 0x1013cd20
    void Join(int force);                           // 0x1013cf00
    int _00[4];
    int m_10;
};
class c_GAM_kickDlg12 {
public:
    void Set(int v);                                // 0x1013e350
    int m_0;
};
class c_GAM_ligs12 {
public:
    void Tick(float dt);                            // 0x100dc630
};
struct s_GAM_aiState { int _00[0x98]; int m_260; };
struct s_GAM_ply12 { int _00[0x43]; s_GAM_aiState *m_10c; };
#define V8(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); \
    virtual void V##n##4(); virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7();
class c_GAM_drv12c {
public:
    V8(0) V8(1) V8(2) V8(3) V8(4)
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void Vb4();                             // +0xb4
};
void GAM_1015fd00(float dt);                        // 0x1015fd00
void GAM_100c9150(float dt);                        // 0x100c9150
void GAM_MpUpdate(float dt);                        // 0x1013e1c0
void GAM_10119370(float dt);                        // 0x10119370
void GAM_1018f050(float dt, int a);                 // 0x1018f050
void SC_NOD_ApplyDSTR();                            // 0x101bdb20
void GAM_101c51c0(float dt);                        // 0x101c51c0
void GAM_10116f20(float dt);                        // 0x10116f20
void GAM_CellTick(float dt);                        // 0x100d4e50
void GAM_CellsTick(float dt);                       // 0x100d8c00
void GAM_TickTimedNods(float dt);                   // 0x100da500
void GAM_101b6820(float dt);                        // 0x101b6820
void GAM_TNodes_Tick(float dt);                     // 0x100dd050
void GAM_100c44c0(float dt);                        // 0x100c44c0
int GNET_SRV_SendBurning(char *msg, unsigned int n); // 0x10161200
void GAM_CurveSounds(float dt);                     // 0x101c2520
void GAM_100d4300(float dt);                        // 0x100d4300
extern int g_10777858;
extern int g_107c0f58;
extern float g_10778334;
extern c_GAM_client12 g_107ae320;
extern int g_10777d28;
extern int g_10777d94;
extern c_GAM_kickDlg12 g_10794330;
extern c_GAM_joinMenu g_107965d8;
extern s_INP_UniControl g_10777bf8;
extern s_INP_UniControl g_10777bfc;
extern s_INP_UniControl g_10777c04;
extern s_INP_UniControl g_10777c08;
extern int g_107c0fa0;
extern int g_1020daec;
extern int g_107cfc58;
extern float g_1077816c;
extern int g_10777fe0;
extern s_GAM_ply12 *g_1080d458;
extern int g_10778124;
extern int g_1077812c;
extern c_GAM_ligs12 g_10718a60;
extern int g_107790b0;
extern unsigned int g_10777fbc;
extern c_GAM_drv12c *g_1077748c;
extern int g_107790bc;

inline float GAM_RndRange(float a, float b) 
{
    float r = rand() * 3.0518509447574615e-05f;
    return r * (b - a) + a;
}

// FUNCTION: GAME 0x10131af0
void GAM_FrameTick(float dt)
{
    unsigned long n;
    switch (g_10777858) {
    case 2:
        if (g_107c0f58 == 10)
            g_107ae320.Tick(g_10778334);
        break;
    }
    if (dt <= 0.0f)
        return;
    switch (g_10777858) {
    case 2:
        COM_EXCP_SetProc(0, 0x6e);
        if (g_10777d28 == 1 && !g_10794330.m_0) {
            if (INP_UC_GetStatusJustPressed(&g_10777bf8))
                g_107965d8.Open(0);
            if (INP_UC_GetStatusJustPressed(&g_10777bfc) && g_107c0fa0) {
                g_107965d8.m_10 = g_1020daec;
                g_107965d8.Join(0);
            }
            if (INP_UC_GetStatusJustPressed(&g_10777c04))
                g_10794330.Set(0);
            if (g_107cfc58 && INP_UC_GetStatusJustPressed(&g_10777c08))
                g_10794330.Set(1);
        }
        g_1077816c -= dt;
        if (g_1077816c < 0.0f) {
            float m = GAM_RndRange(7.0f, 15.0f);
            g_1077816c = m * 60.0f;
            g_10777fe0 |= 0x800;
        }
        COM_EXCP_SetProc(0, 0x6f);
        COM_EXCP_SetProc(0, 0x70);
    case 16:
        COM_EXCP_SetProc(0, 0x461);
        COM_PROF2_Begin(0x17);
        GAM_1015fd00(dt);
        COM_PROF2_End(0x17);
        COM_EXCP_SetProc(0, 0x46a);
        if (!g_1080d458 || !g_1080d458->m_10c->m_260) {
            COM_EXCP_SetProc(0, 0x71);
            COM_PROF2_Begin(0x17);
            GAM_100c9150(dt);
            GAM_MpUpdate(dt);
            COM_EXCP_SetProc(0, 0x72);
            GAM_10119370(dt);
            COM_PROF2_End(0x17);
            COM_PROF2_Begin(7);
            COM_WP_Blockers_DoTick(dt);
            COM_PROF2_End(7);
            COM_EXCP_SetProc(0, 0x73);
            COM_PROF2_Begin(0x17);
            COM_CARS_DoTick(dt);
            COM_PROF2_End(0x17);
        }
        COM_PROF2_Begin(3);
        COM_EXCP_SetProc(0, 0x74);
        if (g_10777858 == 16)
            GAM_1018f050(dt, 0);
        else
            GAM_1018f050(dt, g_10778124 && g_1077812c);
        COM_EXCP_SetProc(0, 0x75);
        SC_NOD_ApplyDSTR();
        COM_EXCP_SetProc(0, 0x1b631778);
        COM_PROF2_End(3);
        COM_PROF2_Begin(0x17);
        GAM_101c51c0(dt);
        COM_EXCP_SetProc(0, 0x76);
        GAM_10116f20(dt);
        COM_PROF2_End(0x17);
        COM_PROF2_Begin(0x18);
        GAM_CellTick(dt);
        COM_PROF2_End(0x18);
        COM_PROF2_Begin(0x19);
        GAM_CellsTick(dt);
        COM_PROF2_End(0x19);
        COM_PROF2_Begin(0x17);
        GAM_TickTimedNods(dt);
        GAM_101b6820(dt);
        GAM_TNodes_Tick(dt);
        COM_PROF2_End(0x17);
        COM_EXCP_SetProc(0, 0x77);
        COM_PROF2_Begin(0x1f);
        GAM_100c44c0(dt);
        COM_PROF2_End(0x1f);
        COM_EXCP_SetProc(0, 0x78);
        COM_PROF2_Begin(0x1a);
        COM_BURN_List_DoTick(dt);
        COM_BURNLIGHT_DoTick(dt);
        {
            char *p = COM_BURN_NET_GetLast(&n);
            if (p)
                GNET_SRV_SendBurning(p, n);
        }
        COM_PROF2_End(0x1a);
        g_10718a60.Tick(dt);
        GAM_CurveSounds(dt);
        break;
    }
    OSI_DoTick(dt);
    COM_EXCP_SetProc(0, 0x79);
    COM_PROF2_Begin(0x1b);
    PTC_DoTick(dt);
    COM_PtcExt_DoTick(dt);
    COM_FLRs_DoTick(dt);
    GAM_100d4300(dt);
    COM_PROF2_End(0x1b);
    COM_PROF2_Begin(0x1c);
    if (g_10777858 == 2 || (g_107790b0 && g_10777858 == 1))
        COM_EVLIST_DoTick(dt);
    COM_PROF2_End(0x1c);
    COM_PROF2_Begin(0x1d);
    COM_ExLights_DoTick(dt);
    COM_PROF2_End(0x1d);
    if ((g_10777d28 != 1 || !g_10777d94) && g_10777fbc < 3)
        g_1077748c->Vb4();
    COM_PROF2_Begin(6);
    COM_EXCP_SetProc(0, 0x7a);
    switch (g_107790bc) {
    case 0:
        SNDS_DoTick();
    case 1:
        COM_SndExt_RenderFramePlayers(dt);
        break;
    }
    COM_EXCP_SetProc(0, 0x7b);
    COM_PROF2_End(6);
}

__declspec(dllimport) int CRP_GetFilename(char *n, char *out, int a);
__declspec(dllimport) int BF_FileExist(char *n);
__declspec(dllimport) unsigned __int64 BF_FileSize(char *n);
__declspec(dllimport) unsigned long CRP_ReadFile(char *n, char *buf, unsigned long len);
__declspec(dllimport) void *INI_read(char *buf, unsigned long len, char *sec, char *fmt, unsigned long *n, int a);
__declspec(dllimport) void *INI_read_file(const char *n, char *sec, char *fmt, unsigned long *cnt, int a);
__declspec(dllimport) void INI_release(void *p);
struct s_GAM_quick12 { int m_id, m_4, m_8, m_c, m_10; };
extern s_GAM_quick12 g_107969d8[2][7][7];
extern int g_107942f8[2][7];
extern HANDLE g_1077774c;

// STUB: GAME 0x1013e770 register choice for name, size and data in the per-team loop
void GAM_LoadComco()
{
    unsigned int team;
    memset(g_107969d8, 0, sizeof(g_107969d8));
    memset(g_107942f8, 0, sizeof(g_107942f8));
    for (team = 0; team < 2; team++) {
        char *name;
        char path[256];
        unsigned long n;
        unsigned int i, size, a, b;
        char *data;
        void *p0, *p1, *p2;
        int *q0, *q1, *q2;
        switch (team) {
        case 1:
            name = "ini\\comco_vc.txt";
            break;
        case 0:
            name = "ini\\comco_us.txt";
            break;
        }
        CRP_GetFilename(name, path, 1);
        if (!BF_FileExist(path))
            return;
        {
            size = (unsigned int)BF_FileSize(path);
            data = (char *)HeapAlloc(g_1077774c, 0, size + 1);
            CRP_ReadFile(name, data, size);
            data[size] = '\r';
            if (data)
                p0 = INI_read(data, size, "GROUP", "ii", &n, 0);
            else
                p0 = INI_read_file(name, "GROUP", "ii", &n, 0);
            q0 = (int *)p0;
            for (i = 0; i < n; i++) {
                a = *q0++;
                b = *q0++;
                if (a >= 7)
                    COM_message("GROUP - wrong index: %d", a);
                else
                    g_107942f8[team][a] = b;
            }
            INI_release(p0);
            if (data)
                p1 = INI_read(data, size, "COMCO", "iiiii", &n, 0);
            else
                p1 = INI_read_file(name, "COMCO", "iiiii", &n, 0);
            q1 = (int *)p1;
            for (i = 0; i < n; i++) {
                a = *q1++;
                b = *q1++;
                if (a < 7 && b < 7) {
                    g_107969d8[team][a][b].m_id = *q1++;
                    g_107969d8[team][a][b].m_4 = *q1++;
                    g_107969d8[team][a][b].m_8 = *q1++;
                } else {
                    COM_message("COMCO - wrong indexes: %d / %d", a, b);
                    q1 += 3;
                }
            }
            INI_release(p1);
            if (data)
                p2 = INI_read(data, size, "COMCO_ANM", "iiiiiii", &n, 0);
            else
                p2 = INI_read_file(name, "COMCO_ANM", "iiiiiii", &n, 0);
            q2 = (int *)p2;
            for (unsigned int k = 0; k < n; k++) {
                a = *q2++;
                b = *q2++;
                if (a < 7 && b < 7) {
                    g_107969d8[team][a][b].m_id = *q2++;
                    g_107969d8[team][a][b].m_4 = *q2++;
                    g_107969d8[team][a][b].m_8 = *q2++;
                    g_107969d8[team][a][b].m_c = *q2++;
                    g_107969d8[team][a][b].m_10 = *q2++;
                } else {
                    COM_message("COMCO_ANM - wrong indexes: %d / %d", a, b);
                    q2 += 3;
                }
            }
            INI_release(p2);
            if (data)
                HeapFree(g_1077774c, 0, data);
        }
    }
}

class c_ske_stream;
__declspec(dllimport) void GAM_SAV_Get(void *p, char *buf, unsigned long &pos, unsigned long n);
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *n);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *n);
__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);
template <class T> inline void GAM_SAV_Rd(T &v, char *buf, unsigned long &pos)
{
    v = *(T *)(buf + pos);
    pos += 4;
}
class c_ED_ANM_stg {
public:
    void LoadEvents(char *name);                    // 0x10085ff0
    void Func_10085fc0();                           // 0x10085fc0
    void Free(int self);                            // 0x10085f80
    int m_0;
    int m_4;
};
inline void GAM_LoadStg(c_ED_ANM_stg *&p, char *name)
{
    p = (c_ED_ANM_stg *)HeapAlloc(g_1077774c, 0, sizeof(c_ED_ANM_stg));
    memset(p, 0, sizeof(c_ED_ANM_stg));
    p->LoadEvents(name);
    p->Func_10085fc0();
}
inline void GAM_FreeStg(c_ED_ANM_stg *&p)
{
    if (p) {
        p->Free(1);
        p = 0;
    }
}
struct s_GAM_wanm {
    c_ske_stream *m_anim;
    char *m_name;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    c_ED_ANM_stg *m_ev;
};
struct s_GAM_wanmKey { int m_00, m_04, m_08, m_0c, m_10, m_14, m_18, m_1c; };
class c_GAM_wanmSet {
public:
    void Load(char *buf, unsigned long &pos);       // 0x101714a0
    int m_00;
    int m_04;
    s_GAM_wanm m_08[2];
    unsigned int m_48;
    s_GAM_wanmKey m_4c[9];
    int _16c;
    int m_170;
    int m_174;
    int m_178;
    int m_17c;
    int m_180;
    int m_184;
};

// STUB: GAME 0x101714a0 loop base pointer is the event member instead of the name member
void c_GAM_wanmSet::Load(char *buf, unsigned long &pos)
{
    unsigned long n;
    unsigned int i;
    char tmp[256];
    GAM_SAV_Rd(m_04, buf, pos);
    pos += 4;
    GAM_SAV_Rd(m_48, buf, pos);
    for (i = 0; i < m_48; i++) {
        GAM_SAV_Rd(m_4c[i].m_08, buf, pos);
        GAM_SAV_Rd(m_4c[i].m_0c, buf, pos);
        GAM_SAV_Rd(m_4c[i].m_00, buf, pos);
        GAM_SAV_Rd(m_4c[i].m_18, buf, pos);
        GAM_SAV_Rd(m_4c[i].m_10, buf, pos);
        GAM_SAV_Rd(m_4c[i].m_1c, buf, pos);
        GAM_SAV_Rd(m_4c[i].m_04, buf, pos);
        GAM_SAV_Rd(m_4c[i].m_14, buf, pos);
    }
    GAM_SAV_Rd(m_170, buf, pos);
    GAM_SAV_Rd(m_174, buf, pos);
    GAM_SAV_Rd(m_178, buf, pos);
    GAM_SAV_Rd(m_17c, buf, pos);
    GAM_SAV_Rd(m_180, buf, pos);
    GAM_SAV_Rd(m_184, buf, pos);
    for (i = 0; i < 2; i++) {
        GAM_SAV_Get(&n, buf, pos, 4);
        if (n) {
            m_08[i].m_name = (char *)HeapAlloc(g_1077774c, 0, n);
            GAM_SAV_Get(m_08[i].m_name, buf, pos, n);
            m_08[i].m_anim = SKE_LoadAnimData(m_08[i].m_name);
            strcpy(tmp, m_08[i].m_name);
            COM_TXT_CutFilenameExtension(tmp);
            strcat(tmp, ".sto");
            if (BF_FileExist(tmp)) {
                GAM_LoadStg(m_08[i].m_ev, tmp);
            }
            GAM_SAV_Get(&m_08[i].m_08, buf, pos, 4);
            GAM_SAV_Get(&m_08[i].m_0c, buf, pos, 4);
            GAM_SAV_Get(&m_08[i].m_10, buf, pos, 4);
            GAM_SAV_Get(&m_08[i].m_14, buf, pos, 4);
            GAM_SAV_Get(&m_08[i].m_18, buf, pos, 4);
        } else {
            if (m_08[i].m_name) {
                if (m_08[i].m_anim) {
                    ISKE_Release_c_AnimData(m_08[i].m_anim);
                    m_08[i].m_anim = 0;
                }
                if (m_08[i].m_name) {
                    HeapFree(g_1077774c, 0, m_08[i].m_name);
                    m_08[i].m_name = 0;
                }
            } else
                m_08[i].m_anim = 0;
            GAM_FreeStg(m_08[i].m_ev);
        }
    }
}

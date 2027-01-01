// Swarm 69, part 10: model preview window rendering.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void Scale(float f)
    {
        x *= f;
        y *= f;
        z *= f;
    }
    void Normalize()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f)
            Scale(1.0f / l);
    }
};
struct s_NOD;
struct s_GAM_animInfo { int _00[2]; float m_fps; unsigned int m_frames; };
struct s_GAM_animW { int _00; s_GAM_animInfo **m_4; };
extern s_GAM_animW *g_10804014[];
struct s_GAM_animState { s_GAM_animInfo **m_0; float m_4, m_8; };
class c_ISKE {
public:
    int _00[2];
    int m_8;
    s_GAM_animState *m_c;
    c_Vector3 m_10, m_1c;
    int _28;
    int m_2c;
    int _30[0x1b];
    int m_9c;
    int _a0;
    int m_a4;
    int _a8[3];
    int m_b4;
    int _b8[0x29];
    int m_15c;
    int _160[0x2d];
    int m_214;
    int _218[2];
    int m_220;
};
struct I3D_CameraProp {
    float m_0, m_4, m_8, m_c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28, m_2c, m_30, m_34, m_38, m_3c;
};
struct s_lig_scene_lighting { c_Vector3 m_0, m_c, m_18; };
struct s_RenderBuffer_nod_iske { s_NOD *m_0; c_ISKE *m_4; };

__declspec(dllimport) void REN_SetCamera(I3D_CameraProp *c);
__declspec(dllimport) s_lig_scene_lighting *COM_REN_GetSceneLightingTrue();
__declspec(dllimport) void COM_REN_SetSceneLighting(s_lig_scene_lighting *l);
__declspec(dllimport) void ISKE_SetForceLOD(c_ISKE *s, unsigned long lod);
__declspec(dllimport) void ISKE_Skelet_Set(c_ISKE *s, float t);
__declspec(dllimport) void REN_Render_Nod_Iske(s_RenderBuffer_nod_iske *b, unsigned long f);
__declspec(dllimport) void ISKE_RemAttObjExt(c_ISKE *s, s_NOD *n, void *eqp);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void EQP_Release(void *e);
__declspec(dllimport) void ISKE_Release(c_ISKE *s);
extern HANDLE g_1077774c;
extern float g_10777714, g_10777484, g_10777488;

class c_GAM_drvP {
public:
    virtual void F0();
    virtual void F1();
    virtual void F2();
    virtual void F3();
    virtual void F4();
    virtual void F5();
    virtual void F6();
    virtual void V1c();
    virtual void V20();
    virtual void SetViewport(int x, int y, int w, int h, int a, float z);
    virtual void Clear(int x0, int y0, int x1, int y1, int flags, int color, float z);
    virtual void F11();
    virtual void F12();
    virtual void F13();
    virtual void F14();
    virtual unsigned int GetW();
    virtual unsigned int GetH();
    virtual void F17();
    virtual void F18();
    virtual void F19();
    virtual void F20();
    virtual void F21();
    virtual void F22();
    virtual void F23();
    virtual void F24();
    virtual void F25();
    virtual void F26();
    virtual void F27();
    virtual I3D_CameraProp *GetCam();
    virtual void F29();
    virtual void F30();
    virtual void F31();
    virtual int GetV80();
    virtual void F33();
    virtual void V88(int a);
    virtual void F35();
    virtual void F36();
    virtual void F37();
    virtual void F38();
    virtual void F39();
    virtual void F40();
    virtual void F41();
    virtual void F42();
    virtual void F43();
    virtual void F44();
    virtual void F45();
    virtual void F46();
    virtual void F47();
    virtual void F48();
    virtual void F49();
    virtual void F50();
    virtual void F51();
    virtual void F52();
    virtual void F53();
    virtual void F54();
    virtual void F55();
    virtual void F56();
    virtual void F57();
    virtual void F58();
    virtual void F59();
    virtual void F60();
    virtual void F61();
    virtual void F62();
    virtual void F63();
    virtual void F64();
    virtual void F65();
    virtual void F66();
    virtual void F67();
    virtual void F68();
    virtual void F69();
    virtual void F70();
    virtual void F71();
    virtual void F72();
    virtual void F73();
    virtual void F74();
    virtual void F75();
    virtual void F76();
    virtual void F77();
    virtual void F78();
    virtual void F79();
    virtual void F80();
    virtual void F81();
    virtual void F82();
    virtual void F83();
    virtual void F84();
    virtual void F85();
    virtual void F86();
    virtual void F87();
    virtual void F88();
    virtual void F89();
    virtual void F90();
    virtual void F91();
    virtual void F92();
    virtual void F93();
    virtual void F94();
    virtual void F95();
    virtual void F96();
    virtual void F97();
    virtual void F98();
    virtual void F99();
    virtual void F100();
    virtual void F101();
    virtual void F102();
    virtual void F103();
    virtual void F104();
    virtual void F105();
    virtual void F106();
    virtual void F107();
    virtual void F108();
    virtual void F109();
    virtual void F110();
    virtual void F111();
    virtual void F112();
    virtual void F113();
    virtual void F114();
    virtual void F115();
    virtual void F116();
    virtual void F117();
    virtual void F118();
    virtual void F119();
    virtual void F120();
    virtual void F121();
    virtual void F122();
    virtual void F123();
    virtual void F124();
    virtual void F125();
    virtual void F126();
    virtual void F127();
    virtual void F128();
    virtual void F129();
    virtual void F130();
    virtual void F131();
    virtual void F132();
    virtual void F133();
    virtual void F134();
    virtual void F135();
    virtual void F136();
    virtual void F137();
    virtual void F138();
    virtual void F139();
    virtual void F140();
    virtual void F141();
    virtual void F142();
    virtual void F143();
    virtual void F144();
    virtual void F145();
    virtual void F146();
    virtual void F147();
    virtual void F148();
    virtual void F149();
    virtual void F150();
    virtual void F151();
    virtual void F152();
    virtual void F153();
    virtual void F154();
    virtual void F155();
    virtual void F156();
    virtual void F157();
    virtual void F158();
    virtual void F159();
    virtual void F160();
    virtual void F161();
    virtual void F162();
    virtual void F163();
    virtual void F164();
    virtual void F165();
    virtual void F166();
    virtual void F167();
    virtual void F168();
    virtual void F169();
    virtual void F170();
    virtual void F171();
    virtual void F172();
    virtual void V2b4();
};
extern c_GAM_drvP *g_1077748c;

class c_GAM_spwiz {
public:
    void Apply();                                   // 0x100d9ca0
    int m_00;
    float m_04;
    float m_08;
};
extern c_GAM_spwiz g_106c90d8;

// SIZE 0x590
class c_GAM_1080c910 {
public:
    void Func_101b4c40();                           // 0x101b4c40

    int _000;
    void *m_4;
    int m_8;
    void *m_c;
    s_NOD *m_10;
    unsigned int m_14;
    int _018[0x140];
    s_NOD *m_518[10];
    void *m_540[10];
    int m_568, m_56c;
    unsigned int m_570, m_574;
    float m_578;
    s_NOD *m_57c;
    c_ISKE *m_580;
    int m_584;
    int m_588;
    int m_58c;
};

// STUB: GAME 0x101b4c40 local placement in the SEH frame, logic complete
void c_GAM_1080c910::Func_101b4c40()
{
    int failed = 0;
    __try {
        if (m_57c && m_580) {
            I3D_CameraProp old = *g_1077748c->GetCam();
            I3D_CameraProp cam;
            memset(&cam, 0, sizeof(cam));
            cam.m_28 = -1.0f;
            if (m_588) {
                cam.m_4 = 14.0f;
                cam.m_8 = 0.9f;
                cam.m_c = 0.1996f;
            } else {
                cam.m_4 = 10.0f;
                cam.m_8 = 0.9f;
                cam.m_c = 0.2828f;
            }
            cam.m_10 = 0.1f;
            cam.m_14 = 300.0f;
            float h = (float)g_1077748c->GetH() * m_570;
            float aspect = h / ((float)g_1077748c->GetW() * m_574);
            cam.m_18 = g_1077748c->GetV80() * aspect * 1.33333302f;
            if (m_588)
                cam.m_4 = cam.m_4 * 1.32876241f * cam.m_18;
            else
                cam.m_4 = cam.m_4 * 1.88597405f * cam.m_18;
            cam.m_1c = 1.0f;
            cam.m_20 = 1.0f;
            cam.m_38 = 1.0f;
            g_1077748c->V88(0);
            REN_SetCamera(&cam);
            g_1077748c->V88(1);
            s_lig_scene_lighting saved = *COM_REN_GetSceneLightingTrue();
            s_lig_scene_lighting lig;
            lig.m_c.x = 0.50999999f;
            lig.m_c.y = -0.52999997f;
            lig.m_c.z = -1.10000002f;
            lig.m_c.Normalize();
            lig.m_0.x = 0.7f;
            lig.m_0.y = 0.7f;
            lig.m_0.z = 0.7f;
            lig.m_18.x = 1.0f;
            lig.m_18.y = 1.0f;
            lig.m_18.z = 1.0f;
            COM_REN_SetSceneLighting(&lig);
            g_1077748c->V2b4();
            int anim = m_58c;
            m_580->m_8 = 1;
            s_GAM_animInfo **info = g_10804014[anim]->m_4;
            m_580->m_c->m_0 = info;
            s_GAM_animState *st = m_580->m_c;
            s_GAM_animInfo *ai = *st->m_0;
            st->m_4 = (float)fmod(m_578, ai->m_frames / ai->m_fps);
            m_580->m_c->m_8 = 1.0f;
            m_580->m_10.x = 0;
            m_580->m_10.y = 0;
            m_580->m_10.z = 0;
            m_580->m_1c.x = 0;
            m_580->m_1c.y = 0;
            m_580->m_1c.z = 0;
            ISKE_SetForceLOD(m_580, 0);
            m_580->m_9c = 0;
            m_580->m_2c = 0;
            m_580->m_a4 = 0;
            m_580->m_b4 = m_584;
            m_580->m_15c = 0;
            m_580->m_214 = 0;
            m_580->m_220 = 0;
            ISKE_Skelet_Set(m_580, g_10777714);
            s_RenderBuffer_nod_iske buf;
            buf.m_0 = m_57c;
            buf.m_4 = m_580;
            g_1077748c->Clear(m_568, m_56c, m_570 + m_568, m_56c + m_574, 2, 0, 1.0f);
            g_1077748c->SetViewport(m_568, m_56c, m_570, m_574, 0, 1.0f);
            if (!m_588)
                g_1077748c->V1c();
            g_106c90d8.m_08 = 0.1f;
            g_106c90d8.Apply();
            REN_Render_Nod_Iske(&buf, 0);
            if (!m_588)
                g_1077748c->V20();
            g_1077748c->SetViewport(0, 0, (int)g_10777488, (int)g_10777484, 0, 1.0f);
            REN_SetCamera(&old);
            COM_REN_SetSceneLighting(&saved);
            g_1077748c->V2b4();
        }
    } __except (1) {
        failed = 1;
    }
    __try {
        if (failed) {
            for (unsigned int i = 0; i < m_14; i++) {
                if (m_518[i]) {
                    ISKE_RemAttObjExt(m_580, m_518[i], m_540[i]);
                    BES_ReleaseNOD(m_518[i]);
                    m_518[i] = 0;
                }
                if (m_540[i]) {
                    EQP_Release(m_540[i]);
                    m_540[i] = 0;
                }
            }
            m_14 = 0;
            if (m_10 && m_c) {
                ISKE_RemAttObjExt(m_580, m_10, m_c);
                BES_ReleaseNOD(m_10);
                EQP_Release(m_c);
                m_10 = 0;
                m_c = 0;
            }
            m_8 = 0;
            if (m_4) {
                HeapFree(g_1077774c, 0, m_4);
                m_4 = 0;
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
    } __except (1) {
        memset(this, 0, sizeof(*this));
    }
}

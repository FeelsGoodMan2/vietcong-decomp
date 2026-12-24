// Computer players: the state machine of a gunner manning a mounted weapon.
#include <windows.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_ske_skelet;
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long bone, c_Vector3 *v);
__declspec(dllimport) void COM_message(char *fmt, ...);

struct s_GAM_animInfo80 {
    int _00[2];
    float m_8;                      // frames per second
    int m_c;                        // frames
};
struct s_GAM_animW {
    int m_0;
    s_GAM_animInfo80 **m_4;
};
extern s_GAM_animW *g_10804014[];

class c_GAM_ply8 {
public:
    c_Vector3 GetWorldNeckPos();                    // 0x1018bcb0
    c_Vector3 GetNeckPos()
    {
        c_Vector3 v;
        if (!SKE_GetBoneEndLoc(*m_378, 11, &v))
            COM_message("c_GAM_player::GetWorldNeckPos() failed");
        return v;
    }
    int _00[0x32];
    unsigned int m_c8;              // +0xc8
    int _cc[(0x328 - 0xcc) / 4];
    float m_328;                    // +0x328, 0 prone .. 2 standing
    int _32c[(0x378 - 0x32c) / 4];
    c_ske_skelet **m_378;           // +0x378
    int _37c[(0x85c - 0x37c) / 4];
    float m_85c;                    // +0x85c
};
extern c_GAM_ply8 *g_1080d458;

struct s_GAM_camState {
    unsigned int Get04();                           // 0x10102d30
};
extern s_GAM_camState g_10778120;

class c_GAM_drv8b {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual c_Vector3 *GetCam(); // +0x70
};
extern c_GAM_drv8b *g_1077748c;

class c_GAM_ai8 {
public:
    void ForceLook(c_Vector3 *at, int mode, int pitch, int id); // 0x101a9fb0
};

class s_GAM_aiS {
public:
    void UpdateOcc();                               // 0x101a4040
    void Func_1019aa70(float dt);                   // 0x1019aa70

    int GetAnim() const
    {
        switch (m_e04) {
        case 1: return m_0->m_85c > 0.7f ? 0x38d : 0x38f;
        case 2: return m_0->m_85c > 0.7f ? 0x38d : 0x38e;
        case 3: return m_0->m_85c > 0.7f ? 0x38d : 0x390;
        case 10: return 0x394;
        case 11: return 0x395;
        case 12: return 0x396;
        case 13: return 0x397;
        }
        return 0;
    }
    float AnimLen() const
    {
        s_GAM_animInfo80 *a = *g_10804014[GetAnim()]->m_4;
        return (float)(unsigned int)(a->m_c - 1) / a->m_8;
    }
    void Stop()
    {
        m_20 = 0;
        m_50 = 0;
        m_60 = 0;
        m_170 = 0;
        UpdateOcc();
    }

    c_GAM_ply8 *m_0;                // +0x00
    int _04[7];
    int m_20;
    int _24[11];
    int m_50;
    int _54[3];
    int m_60;
    int _64[0x43];
    int m_170;
    int _174[(0x328 - 0x174) / 4];
    unsigned int m_328;             // +0x328
    int _32c[(0xe04 - 0x32c) / 4];
    int m_e04;                      // +0xe04, state
    float m_e08;                    // +0xe08, time in state
    int _e0c[(0xe64 - 0xe0c) / 4];
    int m_e64;                      // +0xe64, stance wanted
    float m_e68;                    // +0xe68
};

// STUB: GAME 0x1019aa70 register choice and stack slots
void s_GAM_aiS::Func_1019aa70(float dt)
{
    c_Vector3 at;
    switch (m_e04) {
    case 0:
        if (m_0->m_c8 & 0x80000) {
            m_e04 = 1;
            m_e08 = 0.0f;
            return;
        }
        if (m_0->m_c8 & 1) {
            if (g_1080d458->m_328 < 1.0f) {
                m_e64 = 0;
                m_e08 = 0.0f;
                m_e68 = 0.0f;
                m_e04 = 10;
                return;
            }
            m_e08 = 0.0f;
            m_e68 = 0.0f;
            m_e04 = 12;
            m_e64 = 1;
            return;
        }
        break;
    case 1:
        m_e08 += dt;
        if (m_e08 > AnimLen()) {
            m_e08 = 0.0f;
            m_e04 = 2;
        }
        return;
    case 2:
        if (m_0->m_c8 & 0x80000) {
            m_e08 += dt;
            float len = AnimLen();
            if (m_e08 > len) {
                float t = m_e08;
                do {
                    t -= len;
                } while (t > len);
                m_e08 = t;
            }
            return;
        }
        m_e08 = 0.0f;
        m_e04 = 3;
        return;
    case 3:
        m_e08 += dt;
        if (m_e08 > AnimLen()) {
            m_e08 = 0.0f;
            m_e04 = 0;
        }
        return;
    case 10:
    case 12: {
        m_e08 += dt;
        if (m_e08 > AnimLen()) {
            m_e08 = 0.0f;
            m_e04 = 14;
        }
        Stop();
        if (g_1080d458 && g_10778120.Get04() != 3)
            at = g_1080d458->GetWorldNeckPos();
        else
            at = *g_1077748c->GetCam();
        ((c_GAM_ai8 *)this)->ForceLook(&at, 0x3f800000, 0, 0x21);
        return;
    }
    case 11:
    case 13: {
        m_e08 += dt;
        if (m_e08 > AnimLen()) {
            m_e08 = 0.0f;
            m_e04 = 0;
        }
        Stop();
        if (g_1080d458 && g_10778120.Get04() != 3)
            at = g_1080d458->GetNeckPos();
        else
            at = *g_1077748c->GetCam();
        ((c_GAM_ai8 *)this)->ForceLook(&at, 0x3f800000, 0, 0x21);
        return;
    }
    case 14: {
        if (!(m_0->m_c8 & 1)) {
            if (g_1080d458->m_328 < 1.0f)
                m_e04 = 11;
            else
                m_e04 = 13;
            m_e08 = 0.0f;
        } else {
            int want = 1;
            if (m_328 > 0)
                m_e68 = 100.0f;
            else if (g_1080d458->m_328 == 2.0f)
                want = 2;
            else if (g_1080d458->m_328 < 1.0f)
                want = 0;
            if (want != m_e64) {
                m_e68 += dt;
                if (m_e68 > 6.5f)
                    m_e64 = want;
            } else
                m_e68 = 0.0f;
        }
        Stop();
        if (g_1080d458 && g_10778120.Get04() != 3)
            at = g_1080d458->GetNeckPos();
        else
            at = *g_1077748c->GetCam();
        ((c_GAM_ai8 *)this)->ForceLook(&at, 0x3f800000, 0, 0x21);
        return;
    }
    }
}

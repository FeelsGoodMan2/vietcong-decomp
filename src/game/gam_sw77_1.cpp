// Swarm 77, part 1: AI player: fills the control command of one frame (turning, walking, posture, aim and fire).
#include <windows.h>
#include <math.h>
#include <float.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline void V_AddTo(c_Vector3 &a, c_Vector3 b) { a.x += b.x; a.y += b.y; a.z += b.z; }
inline float V_Yaw(const c_Vector3 &v) { return (float)atan2(v.x, v.y); }

class c_ske_skelet;
class c_PHS_do;
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);
__declspec(dllimport) int SKE_GetBoneEndLoc(c_ske_skelet *s, unsigned long b, c_Vector3 *p);
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *a, c_Vector3 *b, int c, c_PHS_do *d, int e);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_EXCP_SetTxtProc(unsigned long a, char *b);

struct s_GAM_ent920 { //@
    int _0[0x1d3];
    int m_74c;
};
class c_GAM_teamTab {
public:
    s_GAM_ent920 *Func_100c5e00();                  // 0x100c5e00
    int m_0;
};
extern c_GAM_teamTab g_106adef0;
class c_GAM_nop3 {
public:
    void Func_100d17c0(void *a, void *b, void *c);  // 0x100d17c0
    int m_0;
};
extern c_GAM_nop3 g_106ae208;
extern int g_1080d468;

struct s_GAM_2d0 { int _00[2]; float m_8; };
struct s_GAM_10c { int _00[10]; char m_28[4]; };
struct s_GAM_contacts { int m_0; int _04[0x20]; c_Vector3 m_84[1]; };
struct s_GAM_skelM { c_ske_skelet *m_0; };
class c_GAM_ai;
class c_GAM_ply8 { //@
public:
    c_Vector3 GetHeadPos();                         // 0x1018ba90
    c_Vector3 BonePos(float ph, int a);             // 0x1018be50
    int Busy()
    {
        return m_ab8 > 0.0f || m_b38 > 0.0f || (m_c8 & 0x404000) || IsDead() || (m_678 && AiE04());
    }
    int IsDead() { return m_2d0->m_8 > 0.0f ? 0 : 1; }
    int AiE04();
    int Stance() { return m_328 == 2.0f ? 2 : m_328 >= 1.0f ? 1 : 0; }
    c_Vector3 GetNeckPos()
    {
        c_Vector3 p;
        if (!SKE_GetBoneEndLoc(m_378->m_0, 0xb, &p))
            COM_message("c_GAM_player::GetWorldNeckPos() failed");
        return p;
    }
    c_Vector3 GetEyePos()
    {
        if (m_14)
            return m_34;
        c_Vector3 p = m_d0;
        V_AddTo(p, BonePos(m_328, 1));
        return p;
    }
    int _0[0x2];
    int m_8;
    int m_c;
    int _10;
    int m_14;
    int _18[0x7];
    c_Vector3 m_34;
    int _40[0x22];
    unsigned int m_c8;
    int _cc;
    c_Vector3 m_d0;
    int _dc[0x6];
    float m_f4;
    int _f8;
    float m_fc;
    int _100[0x3];
    s_GAM_10c *m_10c;
    int _110[0x70];
    s_GAM_2d0 *m_2d0;
    int _2d4[0x15];
    float m_328;
    int _32c[0x13];
    s_GAM_skelM *m_378;
    int _37c[0x48];
    s_GAM_contacts *m_49c;
    int _4a0[0x76];
    c_GAM_ai *m_678;
    int _67c[0x3];
    int m_688;
    int _68c[0x2];
    c_GAM_ply8 *m_694;
    int _698[0x36];
    int m_770;
    int _774[0x4];
    float m_784;
    int _788;
    float m_78c;
    int _790[0x33];
    float m_85c;
    int _860;
    float m_864;
    float m_868;
    int _86c[0x6b];
    int m_a18;
    int _a1c[0x3];
    int m_a28;
    int _a2c[0x23];
    float m_ab8;
    int _abc[0x1f];
    float m_b38;
};
extern c_GAM_ply8 *g_1080d458;
int GAM_1019e030(c_Vector3 *from, c_Vector3 *to, c_GAM_ply8 *p); // 0x1019e030
void GAM_AiSay(c_GAM_ply8 *p, int what, float a, float b, int c); // 0x101c1fa0

// Controls of a player for one frame (SIZE 0xe8).
struct s_GAM_plCmd { //@
    float m_0;
    float m_4;                      // turn left
    float m_8;                      // turn right
    float m_c;                      // look, negative difference
    float m_10;                     // look, positive difference
    float m_14;
    int m_18;                       // forward
    int m_1c;                       // back
    int m_20;                       // strafe
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int _50;
    int m_54;
    int _58[0x7];
    int m_74;
    int m_78;
    int _7c[0x2];
    int m_84;
    int _88[0x14];
    float m_d8;
    c_Vector3 m_dc;
};

class c_GAM_ai { //@
public:
    int Func_1019ea00(int a, float b);              // 0x1019ea00
    int TryGrenade();                               // 0x1019f4f0
    void FillCmd(s_GAM_plCmd *cmd, float dt);       // 0x101a0de0
    int IsLocked()
    {
        int r = g_1080d458 && g_1080d458->m_8 == m_0->m_8 && g_1080d458->m_c == m_0->m_c ? 1 : 0;
        if (r)
            r = g_106adef0.Func_100c5e00()->m_74c;
        return r;
    }
    c_GAM_ply8 *m_0;
    int _4[0x3];
    int m_10;
    int m_14;
    int m_18;
    float m_1c;
    int m_20;
    c_Vector3 m_24;
    float m_30;
    float m_34;
    float m_38;
    float m_3c;
    int _40[0x3];
    float m_4c;
    int m_50;
    int _54[0x47];
    int m_170;
    int _174[0x12];
    int m_1bc;
    int _1c0[0x6];
    float m_1d8;
    int _1dc[0x3];
    int m_1e8;
    int _1ec[0x8];
    int m_20c;
    int _210[0x1b];
    int m_27c;
    c_GAM_ply8 *m_280;
    int _284;
    float m_288;
    float m_28c;
    int m_290;
    int _294[0x7];
    int m_2b0;
    int m_2b4;
    c_GAM_ply8 *m_2b8;
    c_Vector3 m_2bc;
    float m_2c8;
    c_Vector3 m_2cc;
    int m_2d8;
    int m_2dc;
    int m_2e0;
    int _2e4[0x4];
    int m_2f4;
    c_Vector3 m_2f8;
    int m_304;
    int m_308;
    int m_30c;
    float m_310;
    int _314[0x5];
    int m_328;
    int _32c[0x205];
    int m_b40;
    int _b44[0x13];
    int m_b90;
    int _b94[0x7];
    float m_bb0;
    int _bb4[0x12];
    int m_bfc;
    int m_c00;
    int m_c04;
    int _c08[0x8];
    float m_c28;
    int _c2c[0xe];
    int m_c64;
    c_GAM_ply8 *m_c68;
    int _c6c[0x48];
    int m_d8c;
    int _d90[0x7];
    c_GAM_ply8 *m_dac;
    int _db0[0x15];
    int m_e04;
    int _e08[0x5];
    int m_e1c;
    int _e20[0x3];
    int m_e2c;
    int _e30[0xf];
    float m_e6c;
};
inline int c_GAM_ply8::AiE04() { return m_678->m_e04; }

#define TURN(neg, pos) \
    if (d < 0.0f) \
        cmd->neg = d * -100.0f; \
    else \
        cmd->pos = d * 100.0f;

// STUB: GAME 0x101a0de0 vector temporaries and frame layout; emutest OK 302/310 branches (function split at the __except in functions.csv)
void c_GAM_ai::FillCmd(s_GAM_plCmd *cmd, float dt)
{
    float ang, cur, pitch, curPitch, d, ad, k;
    c_Vector3 v, from, to;
    int act;
    unsigned int dir;

    memset(cmd, 0, sizeof(*cmd));
    cmd->m_0 = 1.0f;
    if (m_e1c != 2 ? 0 : m_e2c)
        return;
    int pitchDone = 0;

    if (m_c04 == 2) {
        ang = m_c28;
        cur = m_0->m_fc;
        ang = COM_hlp_SetZero2Pi(ang);
        cur = COM_hlp_SetZero2Pi(cur);
        d = COM_hlp_GetAnglesDiff(cur, ang);
        ad = (float)fabs(d);
        k = dt * 8.0f / ad;
        if (k < 1.0f)
            d *= k;
        TURN(m_4, m_8)
        if (ad < 0.05f)
            m_c04 = 3;
        return;
    }
    if (m_0->m_864 > 0.0f) {
        switch (m_0->Stance()) {
        case 1:
            if (m_0->m_85c < 0.7f)
                cmd->m_34 = 1;
            return;
        case 2:
            if (m_0->m_85c < 0.1f)
                cmd->m_3c = 1;
            return;
        }
        return;
    }

    if (m_280) {
        m_2f4 = 1;
        m_2f8 = m_280->GetNeckPos();
        v = V_Sub(m_2f8, m_0->m_d0);
        m_10 |= 1;
        m_1c = V_Yaw(v);
    }

    if (m_20 != 1 || m_0->Busy()) {
        act = Func_1019ea00(0, 100.0f);
    } else {
        c_Vector3 pos = m_0->m_d0;
        ang = (float)atan2(m_24.x - pos.x, m_24.y - pos.y);
        if (m_2f4) {
            v = V_Sub(m_2f8, m_0->m_d0);
            float rel = (float)atan2(v.x, v.y) - ang + 0.392699093f;
            dir = (unsigned int)(COM_hlp_SetZero2Pi(rel) * 1.27323949f);
            ang += dir * 0.785398185f;
        } else {
            dir = 0;
        }
        cur = m_0->m_fc;
        ang = COM_hlp_SetZero2Pi(ang);
        cur = COM_hlp_SetZero2Pi(cur);
        d = COM_hlp_GetAnglesDiff(cur, ang);
        ad = (float)fabs(d);
        if (ad > 0.001) {
            k = dt * 8.0f / ad;
            if (k < 1.0f)
                d *= k;
        }
        TURN(m_4, m_8)
        if (ad < 0.785398185f) {
            switch (dir) {
            case 0:
                cmd->m_18 = 1;
                break;
            case 1:
                cmd->m_18 = cmd->m_20 = 1;
                break;
            case 2:
                cmd->m_20 = 1;
                break;
            case 3:
                cmd->m_1c = cmd->m_20 = 1;
                break;
            case 4:
                cmd->m_1c = 1;
                break;
            case 5:
                cmd->m_1c = cmd->m_24 = 1;
                break;
            case 6:
                cmd->m_24 = 1;
                break;
            case 7:
                cmd->m_18 = cmd->m_24 = 1;
                break;
            }
        } else {
            m_3c = 0.0f;
        }
        if (m_3c > 0.5f) {
            // blocked: jump over low obstacles, crouch under high ones
            int high = 0;
            int low = 0;
            for (unsigned int i = 0; i < (unsigned int)m_0->m_49c->m_0; i++) {
                float z = m_0->m_49c->m_84[i].z - m_0->m_d0.z;
                if (z > 1.0f && z < 2.0f)
                    high = 1;
                else if (z > 0.2f && z < 0.8f)
                    low = 1;
            }
            if (m_4c > 0.0f) {
                cmd->m_34 = 1;
            } else if (high) {
                cmd->m_34 = 1;
                m_4c = 1.0f;
            } else if (low) {
                g_106ae208.Func_100d17c0(&m_0->m_d0, &m_24, m_0);
                if (m_3c > 2.3f)
                    cmd->m_30 = 1;
                else
                    cmd->m_28 = 1;
            }
        } else {
            m_4c = 0.0f;
        }
        act = Func_1019ea00(0, 30.0f);
        if (m_38 < 0.3f) {
            c_Vector3 a = m_0->m_d0;
            c_Vector3 b = m_24;
            float dx = a.x - b.x;
            float dy = a.y - b.y;
            float dist = (float)sqrt(dx * dx + dy * dy);
            if (dist < dt + dt || dist < 0.1f)
                cmd->m_d8 = 0.4f;
            else if (dist < 0.6f)
                cmd->m_4c = 1;
        }
    }

    if (m_1d8 > 0.0f && !(m_0->m_868 > 0.0f))
        act = TryGrenade();
    if (m_1d8 < 0.0f)
        cmd->m_84 = 1;

    if (m_27c == 0) {
        switch (m_304) {
        case 0:
            cmd->m_4c = 1;
            break;
        case 1:
            cmd->m_54 = 1;
            break;
        }
        switch (m_308) {
        case 1:
            if (m_0->m_85c < 0.7f)
                cmd->m_34 = 1;
            break;
        case 2:
            cmd->m_3c = 1;
            break;
        }
        if (m_20 == 0 && m_50 == 0 && m_170 == 0) {
            if (m_0->m_78c > 0.0f) {
                m_310 = m_0->m_784;
                m_30c = 1;
            }
        } else {
            m_30c = 0;
        }
        if (m_2b0 && !IsLocked() && !(m_0->m_868 > 0.0f)) {
            switch (m_2b4) {
            case 2:
                v = V_Sub(m_2bc, m_0->m_d0);
                m_310 = V_Yaw(v);
                m_30c = 1;
                break;
            }
        }
        if (m_dac) {
            c_Vector3 p = m_dac->m_d0;
            v = V_Sub(p, m_0->m_d0);
            m_310 = V_Yaw(v);
            m_30c = 1;
        }
        if (m_30c) {
            ang = m_310;
            cur = m_0->m_fc;
            ang = COM_hlp_SetZero2Pi(ang);
            cur = COM_hlp_SetZero2Pi(cur);
            d = COM_hlp_GetAnglesDiff(cur, ang);
            ad = (float)fabs(d);
            k = dt * 8.0f / ad;
            if (k < 1.0f)
                d *= k;
            TURN(m_4, m_8)
            if (ad < 0.05f)
                m_30c = 0;
        }
    } else {
        switch (m_14) {
        case 1:
            if (m_0->m_85c < 0.7f)
                cmd->m_34 = 1;
            break;
        case 2:
            cmd->m_3c = 1;
            break;
        }
        if (m_18) {
            cmd->m_54 = 1;
            switch (m_18) {
            case 2:
                cmd->m_44 = 1;
                break;
            case 3:
                cmd->m_48 = 1;
                break;
            }
        }
        if (!m_328 && m_20c == 4) {
            switch (m_304) {
            case 0:
                cmd->m_4c = 1;
                break;
            case 1:
                cmd->m_54 = 1;
                break;
            }
        }
        if (m_10 & 2)
            cmd->m_4c = 1;
        if (m_10 & 1) {
            ang = m_1c;
            goto turn;
        }
        switch (m_0->m_688) {
        case 2: {
            c_Vector3 p = m_0->m_694->m_d0;
            v = V_Sub(p, m_0->m_d0);
            ang = V_Yaw(v);
        }
        turn:
            cur = m_0->m_fc;
            ang = COM_hlp_SetZero2Pi(ang);
            cur = COM_hlp_SetZero2Pi(cur);
            d = COM_hlp_GetAnglesDiff(cur, ang);
            ad = (float)fabs(d);
            if (ad > 0.01f) {
                k = dt * 8.0f / ad;
                if (k < 1.0f)
                    d *= k;
                TURN(m_4, m_8)
            } else {
                cmd->m_4 = cmd->m_8 = 0;
            }
            break;
        default:
            if (m_20 && !m_0->Busy())
                break;
            ang = m_288;
            cur = m_0->m_fc;
            ang = COM_hlp_SetZero2Pi(ang);
            cur = COM_hlp_SetZero2Pi(cur);
            d = COM_hlp_GetAnglesDiff(cur, ang);
            if (d < -1e-5f || d > 1e-5f) {
                ad = (float)fabs(d);
                if (m_290)
                    k = dt * 0.6f / ad;
                else
                    k = dt * 8.0f / ad;
                if (k < 1.0f)
                    d *= k;
                TURN(m_4, m_8)
            }
            pitch = m_28c;
            if (pitch != FLT_MAX) {
                curPitch = m_0->m_f4;
                pitch = COM_hlp_SetZero2Pi(pitch);
                curPitch = COM_hlp_SetZero2Pi(curPitch);
                d = COM_hlp_GetAnglesDiff(curPitch, pitch);
                if (d < -1e-5f || d > 1e-5f) {
                    ad = (float)fabs(d);
                    k = dt * 8.0f / ad;
                    if (k < 1.0f)
                        d *= k;
                    TURN(m_c, m_10)
                }
                pitchDone = 1;
            }
            break;
        }
        if (!m_328) {
            switch (m_b40) {
            case 2:
                cmd->m_54 = 1;
                break;
            }
            if (m_0->m_770 && m_0->m_85c < 0.7f && !m_b90)
                cmd->m_34 = 1;
        }
    }

    m_c64 = 0;
    if (m_2b0 && !IsLocked()) {
        switch (m_2b4) {
        case 0:
            if (pitchDone)
                goto finish;
            pitch = 0;
            break;
        case 1:
            if (act == 0 && !(m_0->m_328 == m_2c8 && m_1bc == 2))
                goto finish;
            from = m_0->GetEyePos();
            to = m_2bc;
            if (act == 0) {
                c_GAM_ply8 *t = m_2b8;
                if (t) {
                    COM_EXCP_SetProc(0, 0x2c7d1584);
                    __try {
                        COM_EXCP_SetProc(1, (unsigned long)t);
                        COM_EXCP_SetProc(0, 0x2c7d1585);
                        COM_EXCP_SetTxtProc(0, t->m_10c->m_28);
                        COM_EXCP_SetProc(0, 0x2c7d1586);
                        COM_EXCP_SetTxtProc(1, m_0->m_10c->m_28);
                        to = t->GetHeadPos();
                        COM_EXCP_SetProc(0, 0x2c7d15da);
                        v = V_Sub(to, from);
                        if (COL_GetLineCollision(&from, &v, 1, 0, 0))
                            to = m_2bc;
                        COM_EXCP_SetProc(0, 0x2c7d15db);
                    } __except (1) {
                        m_2b4 = 0;
                        m_2b8 = 0;
                        pitch = 0;
                        goto look;
                    }
                } else if (g_1080d468) {
                    v = V_Sub(to, from);
                    if (COL_GetLineCollision(&from, &v, 1, 0, 0))
                        goto finish;
                }
            }
            goto aim;
        case 2:
            from = m_0->GetEyePos();
            to = m_2bc;
        aim:
            V_AddTo(to, m_2cc);
            v = V_Sub(to, from);
            ang = V_Yaw(v);
            cur = m_0->m_fc;
            ang = COM_hlp_SetZero2Pi(ang);
            cur = COM_hlp_SetZero2Pi(cur);
            if (!((float)fabs(COM_hlp_GetAnglesDiff(cur, ang)) < 0.392699093f))
                goto finish;
            if (!GAM_1019e030(&from, &to, m_0))
                goto finish;
            if (m_bb0 > m_e6c ? 1 : 0) {
                cmd->m_74 = cmd->m_78 = 1;
                cmd->m_dc = to;
                if (m_2dc) {
                    m_2dc = 0;
                    m_2b4 = 0;
                    m_2d8 = 0;
                    m_2e0 = 1;
                }
                m_c64 = 1;
                m_c68 = m_2b8;
            }
            GAM_AiSay(m_0, 5, 1.0f, 0.0f, 0);
            {
                float dx = to.x - from.x;
                float dy = to.y - from.y;
                float dz = to.z - from.z;
                pitch = -(float)atan2(dz, sqrt(dx * dx + dy * dy));
            }
            break;
        default:
            goto finish;
        }
    } else {
        if (pitchDone)
            goto finish;
        pitch = 0;
    }
look:
    curPitch = m_0->m_f4;
    pitch = COM_hlp_SetZero2Pi(pitch);
    curPitch = COM_hlp_SetZero2Pi(curPitch);
    d = COM_hlp_GetAnglesDiff(curPitch, pitch);
    k = dt * 8.0f / (float)fabs(d);
    if (k < 1.0f)
        d *= k;
    TURN(m_c, m_10)

finish:
    if (m_27c == 1) {
        if (cmd->m_28 || m_34 * 0.7f < m_30) {
            cmd->m_34 = 0;
            cmd->m_38 = 0;
            cmd->m_3c = 0;
            cmd->m_40 = 0;
        }
    }
    if (m_bfc)
        cmd->m_2c = 1;
    if (m_c00)
        cmd->m_34 = 1;
    if (m_c04 == 2)
        cmd->m_74 = 1;
    if (m_d8c)
        cmd->m_4c = 1;
    if (m_0->m_a18 && m_0->m_a28)
        cmd->m_4 = cmd->m_8 = cmd->m_c = cmd->m_10 = cmd->m_14 = 0;
    if (m_1e8)
        cmd->m_4c = 1;
    if (m_0->m_c8 & 0x40000) {
        cmd->m_28 = 1;
        m_0->m_c8 &= ~0x40000;
    }
    if (m_0->m_868 > 0.0f) {
        cmd->m_4 = 0;
        cmd->m_8 = 0;
        cmd->m_74 = 0;
        cmd->m_78 = 0;
    }
}

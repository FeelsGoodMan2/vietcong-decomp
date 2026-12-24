// logs.dll: physics engine, sounds of an object that rolls, slides or hits something.
#include <windows.h>
#include "log_phs.h"

// one running sound of an object, five of them from c_PHS_obj + 0x2c4
struct s_PHS_snd {
    unsigned long m_id;         // +0x00  0 = none
    c_Vector3 m_pos;            // +0x04
    float m_vol;                // +0x10
    float m_fre;                // +0x14
    float m_len;                // +0x18  seconds of fading in or out
    float m_t;                  // +0x1c  seconds since the start of the fading
};

// 0, 1: hit (own and other material), 2: soft hit, 3: rolling, 4: the rolling sound before (fading out)
#define SND(o, i) ((s_PHS_snd *)&(o)->_2c4[0] + (i))

void *COM_SndCtrl_Create(void *p, unsigned long type, unsigned long x); // 0x10108f70
int SNDS_PlaySound(unsigned long id, unsigned long snd, void *a, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f); // 0x1011b280
void LG(unsigned long level, char *fmt, ...); // 0x10138220

extern float g_10f4c480;                // seconds of the current step
extern unsigned char g_10f4c4a4;        // 1 = write the sounds into the log
extern unsigned long g_10f4c490, g_10f4c494, g_10f4c498, g_10f4c49c, g_10f4c4a0;
extern c_Vector3 g_10f30dd0;
extern float g_1017cacc, g_1017cad0, g_1017cad4, g_1017cad8;
extern float g_10f4c3b4[50];            // time of the last hit sound
extern c_PHS_obj *g_10f4c4b4[50];       // and its object

#define PLAY(o, s, fl) SNDS_PlaySound(0, (s)->m_id, COM_SndCtrl_Create((o)->m_do, 9, (s)->m_id), 9, (unsigned long)(o), fl, 0, 0)

// the values PHS_GetSndPhsInfo returns, and the log line
#define SHOW(s) \
    g_10f30dd0 = (s)->m_pos; \
    g_1017cad4 = (s)->m_vol; \
    g_1017cad8 = (s)->m_fre; \
    if (g_10f4c4a4) \
        LG(3, "SndPhs: idx[%d,%d],id=[%d,%d,%d],pos[%.1f,%.1f,%.1f],vol=%.1f,fre=%.1f,loo=%.1f,fri=%.1f", g_10f4c490, g_10f4c494, g_10f4c498, \
           g_10f4c49c, g_10f4c4a0, g_10f30dd0.x, g_10f30dd0.y, g_10f30dd0.z, g_1017cad4, g_1017cad8, g_1017cacc, g_1017cad0)

__forceinline float Clamp(float x, float lo, float hi)
{
    if (x < lo)
        return lo;
    if (x > hi)
        return hi;
    return x;
}

#define CLAMP(v, lo, hi) \
    if (v < lo) \
        v = lo; \
    else if (v > hi) \
        v = hi

// part of v along n
__forceinline c_Vector3 Along(const c_Vector3 &v, const c_Vector3 &n)
{
    if (V_Dot(n, n) > 0.000001f)
        return V_Mul(n, V_Dot(v, n) / V_Dot(n, n));
    return V_Mul(n, V_Dot(v, n));
}

// hit sound number i: volume and pitch from the momentum
__forceinline void SetHit(s_PHS_snd *s, c_PHS_obj *o, c_Vector3 *pos, c_Vector3 *v)
{
    s->m_pos = *pos;
    s->m_vol = V_LenX(*v) * o->m_mass * 0.025f + 0.75f;
    CLAMP(s->m_vol, 0.75f, 1.0f);
    s->m_fre = s->m_vol * 1.60000014f - 0.400000095f;
    CLAMP(s->m_fre, 0.8f, 1.2f);
    s->m_t = 0;
    s->m_len = 0;
}

// v == 0: o is rolling or driving over the material m0; else o has hit something with the change of speed v.
// STUB: LOGS 0x100cf8d0 complete; registers, stack layout and scheduling
void fs_world::M_100cf8d0(c_PHS_obj *o, c_Vector3 *pos, c_Vector3 *v, unsigned long m0, unsigned long m1)
{
    int i;

    if (o->m_nWheel > 0 && !v) {
        // vehicle: a new material starts a new sound, the old one fades out
        if (m0 && SND(o, 3)->m_id != m_matSnd[m0 - 1].m_loop) {
            if (SND(o, 4)->m_vol > 0.0f) {
                SND(o, 4)->m_vol = 0;
                PLAY(o, SND(o, 4), 0x86005000);
            }
            *SND(o, 4) = *SND(o, 3);
            SND(o, 4)->m_t = 0;
            SND(o, 4)->m_len = 2.0f - V_LenX(o->m_90) * 0.0479999967f;
            if (SND(o, 4)->m_len < 0.0f)
                SND(o, 4)->m_len = 0;
            SND(o, 3)->m_id = m_matSnd[m0 - 1].m_loop;
            SND(o, 3)->m_t = 0;
            SND(o, 3)->m_len = 2.0f - V_LenX(o->m_90) * 0.0479999967f;
            if (SND(o, 3)->m_len < 0.0f)
                SND(o, 3)->m_len = 0;
        }
        if (SND(o, 4)->m_vol > 0.0f) {
            if (SND(o, 4)->m_t < SND(o, 4)->m_len) {
                SND(o, 4)->m_t += g_10f4c480;
                if (SND(o, 4)->m_len > 0.000001f)
                    SND(o, 4)->m_vol -= SND(o, 4)->m_vol / SND(o, 4)->m_len * SND(o, 4)->m_t;
                if (SND(o, 4)->m_vol < 0.0f)
                    SND(o, 4)->m_vol = 0;
            } else {
                SND(o, 4)->m_vol = 0;
            }
            PLAY(o, SND(o, 4), 0x86005000);
        }
        if (SND(o, 3)->m_id) {
            SND(o, 3)->m_pos = *pos;
            float slip = 0;
            float vol;
            for (i = 0; i < o->m_nWheel; i++) {
                float f = M_100cf3d0(o, i);
                if (f > slip)
                    slip = f;
            }
            if (slip > 2.0f) {
                if (V_Dot(o->m_90, o->m_90) > 100.0f)
                    SNDS_PlaySound(0, 0x28ce, COM_SndCtrl_Create(pos, 1, 0), 1, 0, 0x80000000, 0, 0);
                if (slip > 2.25f)
                    slip = 2.25f;
                float k = slip * 0.5f;
                SND(o, 3)->m_fre = V_LenX(o->m_90) * k * 0.0639999956f + 0.611111104f;
                CLAMP(SND(o, 3)->m_fre, 0.7f, 1.5f);
                vol = V_LenX(o->m_90) * k * 0.0439999998f + 0.388888866f;
                CLAMP(vol, 0.45f, 1.0f);
            } else {
                SND(o, 3)->m_fre = V_LenX(o->m_90) * 0.0639999956f + 0.611111104f;
                CLAMP(SND(o, 3)->m_fre, 0.7f, 1.5f);
                vol = V_LenR(o->m_90) * 0.0439999998f + 0.388888866f;
                CLAMP(vol, 0.45f, 1.0f);
            }
            if (SND(o, 3)->m_t < SND(o, 3)->m_len) {
                SND(o, 3)->m_t += g_10f4c480;
                if (SND(o, 3)->m_len > 0.000001f)
                    SND(o, 3)->m_vol = vol / SND(o, 3)->m_len * SND(o, 3)->m_t;
            }
            SND(o, 3)->m_vol = vol;
            g_10f4c490 = m0;
            g_10f4c498 = SND(o, 3)->m_id;
            SHOW(SND(o, 3));
            PLAY(o, SND(o, 3), 0x86005000);
        }
        if (o->m_364 > 0.5f) {
            SNDS_PlaySound(0, 0x2abd, COM_SndCtrl_Create(&SND(o, 3)->m_pos, 1, 0), 1, 0, 0x80000000, 0, 0);
            o->m_364 = 0;
        }
        return;
    }
    if (o->m_3b4 == 1 && !v) {
        // rolling: speed along the surface and the turning
        float slide = V_LenX(V_Sub(o->m_90, Along(o->m_90, o->m_3b8)));
        float turn;
        if (o->m_nForce > 0) {
            c_Matrix mat = V_NodeMat(o->m_do->m_nod);
            c_Vector3 c = V_Point(o->m_centerAll, mat);
            c_Vector3 a = V_Sub(V_Point(o->m_force[0], mat), c);
            a = V_Mul(a, o->m_forceVal[0] / V_Len(a));
            turn = V_Dot(a, o->m_3b8);
        } else {
            turn = 0;
        }
        if (m0 && m_matSnd[m0 - 1].m_loop) {
            SND(o, 3)->m_id = m_matSnd[m0 - 1].m_loop;
            SND(o, 3)->m_pos = *pos;
            float f = turn + slide;
            SND(o, 3)->m_vol = f * 0.0933333263f + 0.222222239f;
            CLAMP(SND(o, 3)->m_vol, 0.3f, 1.0f);
            SND(o, 3)->m_fre = f * 0.106666662f + 0.611111104f;
            CLAMP(SND(o, 3)->m_fre, 0.7f, 1.5f);
            SND(o, 3)->m_t = 0;
            SND(o, 3)->m_len = 0;
            g_10f4c490 = m0;
            g_10f4c498 = SND(o, 3)->m_id;
            SHOW(SND(o, 3));
            PLAY(o, SND(o, 3), 0x86005000);
        }
        if (m1 && m_matSnd[m1 - 1].m_loop2) {
            SND(o, 4)->m_id = m_matSnd[m1 - 1].m_loop2;
            SND(o, 4)->m_pos = *pos;
            SND(o, 4)->m_vol = (V_LenX(o->m_90) + turn) * 0.0933333263f + 0.222222239f;
            CLAMP(SND(o, 4)->m_vol, 0.3f, 1.0f);
            SND(o, 4)->m_fre = (V_LenX(o->m_90) + turn) * 0.106666662f + 0.611111104f;
            CLAMP(SND(o, 4)->m_fre, 0.7f, 1.5f);
            SND(o, 4)->m_t = 0;
            SND(o, 4)->m_len = 0;
            g_10f4c494 = m1;
            g_10f4c49c = SND(o, 4)->m_id;
            SHOW(SND(o, 4));
            PLAY(o, SND(o, 4), 0x86005000);
        }
        return;
    }
    if (m0 < 1 || m1 < 1)
        return;
    // a second hit within 0.1 s, or a weak one, is soft
    float now = (float)GetTickCount() * 0.001f;
    bool soft = false;
    for (i = 0; i < 50; i++) {
        if (g_10f4c4b4[i] == o) {
            if (now - g_10f4c3b4[i] < 0.1f)
                soft = true;
            g_10f4c3b4[i] = now;
            break;
        }
    }
    if (i >= 50) {
        for (i = 0; i < 50; i++)
            if (!g_10f4c4b4[i] || now - g_10f4c3b4[i] > 0.1f)
                break;
        if (i >= 50)
            return;
        g_10f4c3b4[i] = now;
        g_10f4c4b4[i] = o;
    }
    float e = g_1017cacc - 1.0f + 0.3f;
    e = e < -0.000001f || e > 0.000001f ? 1.0f / e : 1.0f;
    // mass 0 gives NaN here, which the original treats as "not greater"; this compiler run reverses the comparison
    if (o->m_mass != 0.0f && e / o->m_mass * o->m_mass > V_LenX(*v) * o->m_mass) {
        if (soft == true)
            return;
        soft = true;
    }
    if (o->m_radiusAll < 0.00001f || !soft) {
        SND(o, 0)->m_id = m_1908 ? m_sndB[m0 - 1][m1 - 1] : m_snd[m0 - 1][m1 - 1];
        if (SND(o, 0)->m_id) {
            SetHit(SND(o, 0), o, pos, v);
            g_10f4c498 = m_1908 ? m_sndB[m0 - 1][m1 - 1] : m_snd[m0 - 1][m1 - 1];
            g_10f4c49c = m_1908 ? m_sndB2[m0 - 1][m1 - 1] : m_snd2[m0 - 1][m1 - 1];
            SHOW(SND(o, 0));
            PLAY(o, SND(o, 0), 0x86000400);
        }
        SND(o, 1)->m_id = m_1908 ? m_sndB2[m0 - 1][m1 - 1] : m_snd2[m0 - 1][m1 - 1];
        if (SND(o, 1)->m_id) {
            SetHit(SND(o, 1), o, pos, v);
            g_10f4c498 = m_1908 ? m_sndB[m0 - 1][m1 - 1] : m_snd[m0 - 1][m1 - 1];
            g_10f4c49c = m_1908 ? m_sndB2[m0 - 1][m1 - 1] : m_snd2[m0 - 1][m1 - 1];
            SHOW(SND(o, 1));
            PLAY(o, SND(o, 1), 0x86000400);
        }
    } else {
        SND(o, 2)->m_id = m_1908 ? m_sndB3[m0 - 1][m1 - 1] : m_snd3[m0 - 1][m1 - 1];
        if (SND(o, 2)->m_id) {
            SetHit(SND(o, 2), o, pos, v);
            g_10f4c4a0 = m_1908 ? m_sndB3[m0 - 1][m1 - 1] : m_snd3[m0 - 1][m1 - 1];
            SHOW(SND(o, 2));
            PLAY(o, SND(o, 2), 0x86000400);
        }
    }
}

c_Vector3 LOG_1002e470(float k, const c_Vector3 &a); // 0x1002e470

// Speed of the wheel along its axle and the difference between its turning and the way over the ground.
// STUB: LOGS 0x100cf3d0 complete; registers, stack layout and scheduling
float fs_world::M_100cf3d0(c_PHS_obj *o, int wheel)
{
    c_Matrix m = o->m_do->m_nod->M_100087b0();
    c_Vector3 a = LOG_10012a70(o->m_23c[wheel], m);
    c_Vector3 dir = LOG_10012a70(o->m_23c[wheel].Add(o->m_240[wheel]), m).Sub(a);
    c_Vector3 vel = o->m_90.Add(LOG_1002e470(g_10f4c480, *(c_Vector3 *)&m_30));
    if (o->m_258[wheel] <= o->m_25c[wheel])
        return 0;
    c_Matrix mat = o->m_do->m_nod->RefMatC();
    c_Vector3 ax = LOG_10012a70(V_Add(o->m_23c[wheel], o->m_248[wheel]), mat).Sub(V_Point(o->m_23c[wheel], mat));
    c_Vector3 along = o->m_90.Sub(LOG_1002e470(o->m_90.Dot(ax) / ax.Dot(ax), ax));
    c_Vector3 side = LOG_1002e470(o->m_90.Dot(ax) / ax.Dot(ax), ax);
    float l = side.Length();
    if (!(l > 0.0f))
        l = 0;
    return (float)fabs(o->m_274[wheel] - M_100cd890(o, wheel)) * 4.0f + l;
}

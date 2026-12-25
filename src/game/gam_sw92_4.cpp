// Sound library callback: position, volume and frequency of every sound source of the game.
#include <windows.h>
#include <string.h>
#include <math.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

struct s_SNDS_SoundParams {
    float x, y, z;
    float m_c;                      // distance
    float m_10;                     // obstruction
    float m_14;                     // frequency
    float m_18;                     // volume
    float m_1c;
};

class c_PHS_do;
class c_COM_Ship;
class c_COM_Car;
class c_COM_Heli;
struct s_COM_sndctrl_vecext;
struct s_COM_sarea { int _00[12]; float m_30; };

__declspec(dllimport) void COM_SndCtrl_Release(void *ctrl, unsigned long type);
__declspec(dllimport) void COM_SHIP_GetEngineSoundWorldPos(c_COM_Ship *o, unsigned long i, c_Vector3 *out);
__declspec(dllimport) void COM_CAR_GetEngineSoundWorldPos(c_COM_Car *o, unsigned long i, c_Vector3 *out);
__declspec(dllimport) void COM_HELI_GetEngineSoundWorldPos(c_COM_Heli *o, unsigned long i, c_Vector3 *out);
__declspec(dllimport) void PHS_GetObjectSoundInfo(c_PHS_do *o, unsigned long i, c_Vector3 *pos, float *vol, float *freq);
__declspec(dllimport) float COM_SndCtrl_GetObstructionRatio(s_COM_sndctrl_vecext *p);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned long COM_WAY_FindSndSw(c_Vector3 *p);
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long id);
__declspec(dllimport) int COM_SndExt_IsEarWheeze();
__declspec(dllimport) float COM_SHIP_GetEngineSoundVolume(c_COM_Ship *o, unsigned long i);
__declspec(dllimport) float COM_CAR_GetEngineSoundVolume(c_COM_Car *o, unsigned long i);
__declspec(dllimport) float COM_HELI_GetEngineSoundVolume(c_COM_Heli *o, unsigned long i);
__declspec(dllimport) float COM_CAR_GetEngineSoundFreq(c_COM_Car *o, unsigned long i);
__declspec(dllimport) float COM_HELI_GetEngineSoundFreq(c_COM_Heli *o, unsigned long i);
__declspec(dllimport) float COM_SHIP_GetEngineSoundFreq(c_COM_Ship *o, unsigned long i);

class c_GAM_player {
public:
    void Set_830(int v);                            // 0x1017bd00
    void LoadSpeech(int id);                        // 0x10180cc0
    void ReleaseSpeech(int id);                     // 0x10180dc0
    c_Vector3 Get_d0();                             // 0x1018b9a0
    c_Vector3 GetWorldNeckPos();                    // 0x1018bcb0
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
    float GetSAreaValue();                          // 0x10177ce0

    int _00[50];
    unsigned int m_c8;              // +0xc8
};

struct s_GAM_matrix { float m[4][4]; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0

    int _00[3];
    s_GAM_matrix m_c;               // +0x0c
    int _4c[5];
    unsigned int m_60;              // +0x60
};

class c_GAM_Radio {
public:
    int GetPos(c_Vector3 *out);                     // 0x100cdd00
};
class c_GAM_reach {
public:
    int Test(c_Vector3 *a, c_Vector3 *b);           // 0x101c23e0
};
class c_GAM_c2480 {
public:
    float Get();                                    // 0x101c2480
};

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual c_Vector3 *GetCamera();                 // +0x70
};

struct s_GAM_sndObj { void *m_0; unsigned long m_4; };

extern c_GAM_drv7 *g_1077748c;
extern c_GAM_Radio g_106b4508;
extern int g_10778124;
extern int g_1077812c;
extern int g_1077814c;
extern float g_107790c4;
extern c_Vector3 g_10800a38;
extern c_Vector3 g_10800a5c;
extern c_Vector3 g_10800a68;
extern c_GAM_player *g_1080d458;

int GAM_GlowPos(int id, c_Vector3 *out);            // 0x100cc210
int GAM_IsKnownId(unsigned int id);                 // 0x10118ea0

inline c_Vector3 GAM_MatPos(s_GAM_matrix *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}

// STUB: GAME 0x10128d00 complete, 86 % aligned, registers and the distance clamp differ
int GAM_SNDS_Callback(unsigned long flags, void *data, int type, s_SNDS_SoundParams *out)
{
    if (flags & 0x80) {
        switch (type) {
        case 6:
        case 7:
            ((c_GAM_player *)data)->Set_830(2);
            return 1;
        case 16:
        case 19:
        case 21:
            ((c_GAM_player *)((s_GAM_sndObj *)data)->m_0)->LoadSpeech(((s_GAM_sndObj *)data)->m_4 & 0xfffffff);
            return 1;
        }
        return 1;
    }
    if (flags & 0x80000000) {
        switch (type) {
        case 6:
        case 7:
            ((c_GAM_player *)data)->Set_830(0);
            break;
        case 16:
        case 19:
        case 21:
            ((c_GAM_player *)((s_GAM_sndObj *)data)->m_0)->ReleaseSpeech(((s_GAM_sndObj *)data)->m_4 & 0xfffffff);
            break;
        }
        COM_SndCtrl_Release(data, type);
        return 1;
    }

    s_GAM_sndObj *o = (s_GAM_sndObj *)data;
    if (flags & 7) {
        c_Vector3 pos;
        c_GAM_player *p;
        switch (type) {
        case 3:
            pos = *(c_Vector3 *)data;
            break;
        case 2: {
            c_GAM_wnode *n = (c_GAM_wnode *)data;
            if (n->m_60 <= 1)
                return 0;
            s_GAM_matrix tmp;
            n->GetWorld(&tmp);
            pos = GAM_MatPos(&n->m_c);
            break;
        }
        case 11:
            COM_SHIP_GetEngineSoundWorldPos((c_COM_Ship *)o->m_0, o->m_4, &pos);
            break;
        case 8:
            COM_CAR_GetEngineSoundWorldPos((c_COM_Car *)o->m_0, o->m_4, &pos);
            break;
        case 12:
            COM_HELI_GetEngineSoundWorldPos((c_COM_Heli *)o->m_0, o->m_4, &pos);
            break;
        case 24:
            if (!GAM_GlowPos((int)data, &pos))
                return 0;
            break;
        case 6:
            p = (c_GAM_player *)data;
            if (p->Is_2d0_08_NotPositive())
                return 0;
            goto player;
        case 7:
            p = (c_GAM_player *)data;
            goto player;
        case 21:
            p = (c_GAM_player *)o->m_0;
            goto player;
        case 26:
            p = (c_GAM_player *)o->m_0;
            if (p->Is_2d0_08_NotPositive())
                return 0;
            goto player;
        case 16:
            p = (c_GAM_player *)o->m_0;
            if (p->Is_2d0_08_NotPositive())
                return 0;
            if (!GAM_IsKnownId(o->m_4))
                return 0;
        player:
            if (p == g_1080d458 && g_10778124 == 3 && g_1077812c)
                pos = g_10800a38;
            else if (~p->m_c8 & 0x2000)
                pos = p->GetWorldNeckPos();
            else {
                pos = p->Get_d0();
                pos.z += 1.0f;
            }
            break;
        case 10:
            g_106b4508.GetPos(&pos);
            break;
        case 25: {
            g_106b4508.GetPos(&pos);
            c_Vector3 d = V_Sub(pos, *g_1077748c->GetCamera());
            float len = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
            if (len > 2.0f) {
                pos = V_Sub(pos, *g_1077748c->GetCamera());
                float k = 2.0f / len;
                pos.x *= k;
                pos.y *= k;
                pos.z *= k;
                c_Vector3 c = *g_1077748c->GetCamera();
                pos.x = c.x + pos.x;
                pos.y = c.y + pos.y;
                pos.z = c.z + pos.z;
            }
            break;
        }
        case 9: {
            float vol;
            PHS_GetObjectSoundInfo((c_PHS_do *)o->m_0, o->m_4, &pos, &vol, 0);
            if (vol == 0.0f)
                return 0;
            break;
        }
        case 13:
            if (!((c_GAM_reach *)data)->Test(g_1077748c->GetCamera(), &pos))
                return 0;
            break;
        case 1:
        case 15:
            pos = *(c_Vector3 *)data;
            break;
        case 19:
            if (((c_GAM_player *)o->m_0)->Is_2d0_08_NotPositive())
                return 0;
            if (!GAM_IsKnownId(o->m_4))
                return 0;
            pos = *g_1077748c->GetCamera();
            break;
        case 14:
        case 20:
            pos = *g_1077748c->GetCamera();
            break;
        default:
            COM_message("GAM_SNDS_Callback, unknown type : %d", type);
            return 0;
        }

        c_Vector3 b = g_10800a68;
        c_Vector3 r;
        r.x = g_10800a5c.y * b.z - g_10800a5c.z * b.y;
        r.y = g_10800a5c.z * b.x - g_10800a5c.x * b.z;
        r.z = g_10800a5c.x * b.y - g_10800a5c.y * b.x;
        c_Vector3 cam = g_10800a38;
        float s = 1.0f;
        c_Vector3 na, nb;
        na.x = -g_10800a5c.x;
        na.y = -g_10800a5c.y;
        na.z = -g_10800a5c.z;
        nb.x = -g_10800a68.x;
        nb.y = -g_10800a68.y;
        nb.z = -g_10800a68.z;
        c_Vector3 d = V_Sub(pos, cam);
        c_Vector3 l;
        l.x = (r.x * d.x + r.y * d.y + r.z * d.z) * s;
        l.y = (na.x * d.x + na.y * d.y + na.z * d.z) * s;
        l.z = (nb.x * d.x + nb.y * d.y + nb.z * d.z) * s;
        if (flags & 1) {
            out->x = l.x;
            out->y = -l.y;
            out->z = -l.z;
        }
        if (flags & 2)
            out->m_c = (float)sqrt(l.x * l.x + l.y * l.y + l.z * l.z);
        if (flags & 4) {
            if (type != 3) {
                COM_message("GAM_SNDS_Callback, wrong type [ %d ] for ObstructionRatio", type);
                out->m_10 = 0;
                return 0;
            }
            out->m_10 = COM_SndCtrl_GetObstructionRatio((s_COM_sndctrl_vecext *)data);
        }
    }

    if (flags & 8) {
        switch (type) {
        case 4:
            if (g_1077814c && g_1080d458)
                out->m_18 = g_1080d458->GetSAreaValue();
            else {
                unsigned long id = COM_WAY_FindSndSw(g_1077748c->GetCamera());
                if (id)
                    out->m_18 = COM_SAREA_Get(id)->m_30 * 0.01f;
                else
                    out->m_18 = 1.0f;
            }
            break;
        case 17:
            if (data && !GAM_IsKnownId((unsigned int)data))
                return 0;
            out->m_18 = 0.85f;
            break;
        case 23:
            out->m_18 = g_107790c4;
            if (out->m_18 == 0.0f)
                return 0;
            break;
        case 22:
            if (!COM_SndExt_IsEarWheeze())
                return 0;
            out->m_18 = 1.0f;
            break;
        case 18:
            out->m_18 = *(float *)data;
            break;
        case 11:
            out->m_18 = COM_SHIP_GetEngineSoundVolume((c_COM_Ship *)o->m_0, o->m_4);
            break;
        case 8:
            out->m_18 = COM_CAR_GetEngineSoundVolume((c_COM_Car *)o->m_0, o->m_4);
            break;
        case 15:
            out->m_18 = ((float *)data)[5];
            if (out->m_18 == 0.0f)
                return 0;
            break;
        case 12:
            out->m_18 = COM_HELI_GetEngineSoundVolume((c_COM_Heli *)o->m_0, o->m_4);
            break;
        case 9:
            PHS_GetObjectSoundInfo((c_PHS_do *)o->m_0, o->m_4, 0, &out->m_18, 0);
            if (out->m_18 == 0.0f)
                return 0;
            break;
        case 13:
            out->m_18 = ((c_GAM_c2480 *)data)->Get();
            break;
        case 19: {
            c_GAM_player *p = (c_GAM_player *)o->m_0;
            if (p && p == g_1080d458 && p->Is_2d0_08_NotPositive())
                return 0;
            if (!GAM_IsKnownId(o->m_4))
                return 0;
            out->m_18 = 1.0f;
            break;
        }
        case 5:
        case 20:
            out->m_18 = 1.0f;
            break;
        default:
            COM_message("GAM_SNDS_Callback, wrong type [ %d ] for Volume", type);
            break;
        }
    }

    if (flags & 0x20) {
        switch (type) {
        case 8:
            out->m_14 = COM_CAR_GetEngineSoundFreq((c_COM_Car *)o->m_0, o->m_4);
            if (out->m_14 == 0.0f)
                return 0;
            break;
        case 12:
            out->m_14 = COM_HELI_GetEngineSoundFreq((c_COM_Heli *)o->m_0, o->m_4);
            if (out->m_14 == 0.0f)
                return 0;
            break;
        case 11:
            out->m_14 = COM_SHIP_GetEngineSoundFreq((c_COM_Ship *)o->m_0, o->m_4);
            if (out->m_14 == 0.0f)
                return 0;
            break;
        case 9: {
            float vol;
            PHS_GetObjectSoundInfo((c_PHS_do *)o->m_0, o->m_4, 0, &vol, &out->m_14);
            if (vol == 0.0f)
                return 0;
            break;
        }
        default:
            COM_message("GAM_SNDS_Callback, wrong type [ %d ] for Freq", type);
            break;
        }
    }
    if ((flags & 0x10) && type == 17)
        out->m_1c = 0.35f;
    return 1;
}

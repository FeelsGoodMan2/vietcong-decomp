// Medic target search, spectator controls, mounted weapon init, dropping the pick-up list.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 { public: float x, y, z;
    c_Vector3() {} };
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
struct s_NOD { int _00[2]; char m_name[0x40]; };
class c_ske_stream;
struct INP_Mouse { int _00[3]; float m_c; float m_10; int _14[11]; int m_40; int m_44; };
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long cp);
__declspec(dllimport) void BES_FindNodNameBegin(s_NOD *n, char *name, unsigned long len, s_NOD **out, unsigned long *num, unsigned long max, int a, int b);
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *n);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) INP_Mouse *INP_GetMouseState();
__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long k);
__declspec(dllimport) int INP_GetKey(unsigned long k);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *n);
extern HANDLE g_1077774c;

struct s_GAM_wpInfo {
    int m_0;
    int _04[28];
    int m_74;
    int _78[3];
    float m_84;
    int _88[47];
    int m_144;
    int m_148[2];
};
struct s_GAM_weapon { s_GAM_wpInfo *m_0; };
struct s_GAM_state { int _00[2]; float m_8; float m_c; float m_10; };
class c_GAM_ai15 {
public:
    int IsCurPlayer();                              // 0x101a52d0
    int _00[202];
    unsigned int m_328;
};
struct s_GAM_mpPl;
struct s_GAM_pickup { int m_idx; unsigned int m_num; char m_8; char m_9; char m_a; char m_b; };
class c_GAM_player {
public:
    void USE_DoHeal(c_GAM_player *who, unsigned int n); // 0x1017a9a0
    void RemoveWeapon(s_GAM_weapon *w);             // 0x1018d4a0
    void SelectSlot(int slot, int silent, int force); // 0x1018e3b0
    void DropPickups();
    void GiveWeapon(int slot, int id);

    int _00[2];
    int m_8;
    int m_c;
    int m_10;
    int _14[45];
    unsigned int m_c8;
    int _cc;
    c_Vector3 m_d0;
    int _dc[12];
    s_GAM_mpPl *m_10c;
    int _110[112];
    s_GAM_state *m_2d0;
    int _2d4[53];
    int m_3a8[20];
    s_GAM_weapon *m_3f8[20];
    int _448[140];
    c_GAM_ai15 *m_678;
    int _67c[12];
    int m_6ac;
    int _6b0[114];
    unsigned int m_878;
    s_GAM_pickup m_87c[20];
    int _96c[13];
    float m_9a0;
};
struct s_GAM_group { int _00[3]; unsigned int m_num; c_GAM_player **m_arr; int _14[579]; };
struct s_GAM_groups { s_GAM_group *m_0; int _04[6]; };
extern s_GAM_groups g_106ae090[];
extern c_GAM_player *g_1080d458;
void GAM_AiSpeak(c_GAM_player *b, int id, float t, float a, int c); // 0x101c1fa0

class c_GAM_medic {
public:
    int Follow(c_GAM_player *p, int first);         // 0x10197ea0
    void FindPatient();
    c_GAM_player *m_0;
    int _04[795];
    int m_c70;
    int _c74[136];
    float m_e94;
    float m_e98;
};

inline float GAM_HealPrio(s_GAM_state *s, int quiet)
{
    if (-s->m_10 < s->m_8 && s->m_8 < 0.0f) {
        if (quiet)
            return 100.0f - s->m_8;
        return -s->m_8;
    }
    if (s->m_8 > 0.0f && s->m_8 < s->m_c) {
        if (quiet)
            return s->m_10 - s->m_8;
        if (s->m_8 * 2.0f < s->m_10)
            return s->m_10 - s->m_8;
    }
    return 0.0f;
}

// STUB: GAME 0x10197940 best target kept in registers instead of the stack
void c_GAM_medic::FindPatient()
{
    unsigned int i;
    c_GAM_player *p = m_0;
    if (p->m_10 == 1 && p->m_678 && p->m_678->IsCurPlayer())
        return;
    for (i = 0; i < 20; i++) {
        if (p->m_3f8[i]) {
            switch (p->m_3f8[i]->m_0->m_74) {
            case 2:
                goto found;
            case 3:
                return;
            }
        }
    }
    return;
found:
    if (m_e98 <= 0.0f && m_0->m_2d0->m_8 > 0.0f && m_0->m_2d0->m_8 < m_0->m_2d0->m_c) {
        if ((m_0->m_c8 & 0x100) || m_0->m_9a0 > 0.0f)
            return;
        m_0->USE_DoHeal(m_0, 2);
        m_e98 = 8.0f;
        return;
    }
    if (m_c70)
        return;
    s_GAM_group *g = &g_106ae090[m_0->m_8].m_0[m_0->m_c];
    int quiet = m_0->m_678->m_328 == 0;
    c_GAM_player *best = 0;
    float bestv = 0.0f;
    for (i = 0; i < g->m_num; i++) {
        c_GAM_player *o = g->m_arr[i];
        if (o == m_0)
            continue;
        if (m_e94 != 0.0f && !(V_DistSq(m_0->m_d0, o->m_d0) < m_e94))
            continue;
        if (o == g_1080d458 && (!quiet || V_DistSq(m_0->m_d0, o->m_d0) > 64.0f))
            continue;
        float v = GAM_HealPrio(o->m_2d0, quiet);
        if (v > bestv) {
            bestv = v;
            best = o;
        }
    }
    if (!best)
        return;
    if (best->m_678 && best->m_678->m_328 > 0)
        GAM_AiSpeak(best, 0xc, 0.0f, 0.0f, 0);
    Follow(best, 1);
}

struct s_GAM_record { int m_on; int _04; char m_name[0x80]; int m_num; int m_frames; };
extern s_GAM_record g_1079dfc8;
extern int g_107aecc0;
void GAM_10115f10(const unsigned short *s);         // 0x10115f10
class c_GAM_ctrlRot {
public:
    int IsModeValid(unsigned int mode);             // 0x10148060
    void UpdateRenderData();                        // 0x10148100
    void CtrlRotateX(float v);                      // 0x10148280
    void CtrlRotateZ(float v);                      // 0x10148420
    void CtrlZoom(float v);                         // 0x101484c0
    void CtrlRotateLimited(float v);                // 0x10148600
    void Update(float dt);
    unsigned int m_0;
    float m_4;
    int m_8;
    int _0c[336];
    unsigned int m_54c;
    unsigned int *m_550;
    int _554[69];
    unsigned int m_668;
    int m_66c;
};
inline unsigned int GAM_MaxMode() { return (g_107aecc0 == 2) + 2; }

// STUB: GAME 0x101488b0 scratch register rotation
void c_GAM_ctrlRot::Update(float dt)
{
    char buf[256];
    unsigned int old;
    float v;
    INP_Mouse *ms;
    m_4 -= dt;
    if (INP_GetKeyJustPressed(0xcb)) {
        old = m_0;
        do {
            m_0 = m_0 == 0 ? GAM_MaxMode() : m_0 - 1;
            if (old == m_0)
                break;
        } while (!IsModeValid(m_0));
        if (old != m_0)
            UpdateRenderData();
    }
    if (INP_GetKeyJustPressed(0xcd)) {
        old = m_0;
        do {
            if (m_0 >= GAM_MaxMode())
                m_0 = 0;
            else
                m_0++;
            if (old == m_0)
                break;
        } while (!IsModeValid(m_0));
        if (old != m_0)
            UpdateRenderData();
    }
    if (INP_GetKeyJustPressed(0xc8) && m_550 && *m_550 > 0)
        --*m_550;
    if (INP_GetKeyJustPressed(0xd0) && m_550) {
        ++*m_550;
        if (*m_550 >= m_54c)
            *m_550 = m_54c - 1;
    }
    ms = INP_GetMouseState();
    CtrlRotateX(ms->m_10);
    CtrlRotateZ(ms->m_c);
    v = 0.0f;
    if (ms->m_40)
        v = 1.0f;
    if (ms->m_44)
        v -= 1.0;
    v *= dt;
    if (INP_GetKey(0x36))
        v *= 0.2f;
    if (INP_GetKey(0x35))
        v *= 5.0f;
    CtrlRotateLimited(v);
    v = 1.0f;
    if (INP_GetKey(0x4f))
        v = 2.0f;
    if (INP_GetKey(0x52))
        v *= 0.5f;
    CtrlZoom((float)pow(v, dt * 2.0f));
    if (g_107aecc0 == 2) {
        if (INP_GetKeyJustPressed(0x4e) && m_668 < 4)
            m_668++;
        if (INP_GetKeyJustPressed(0x4a) && m_668 > 0)
            m_668--;
        if (INP_GetKeyJustPressed(0xc5))
            m_66c = !m_66c;
        if (INP_GetKeyJustPressed(0x39)) {
            if (g_1079dfc8.m_on) {
                sprintf(buf, "Saved %d BMP files (%s_%02d_????.bmp) to replay\\bmp folder", g_1079dfc8.m_frames - 1, g_1079dfc8.m_name, g_1079dfc8.m_num);
                GAM_10115f10(UNI_AnsiToUniBuf(buf, 0));
            } else {
                do {
                    g_1079dfc8.m_num++;
                    sprintf(buf, "replay\\bmp\\%s_%02d_0001.bmp", g_1079dfc8.m_name, g_1079dfc8.m_num);
                } while (BF_FileExist(buf));
            }
            g_1079dfc8.m_frames = 0;
            g_1079dfc8.m_on = !g_1079dfc8.m_on;
        }
    }
    if (INP_GetKeyJustPressed(0x1c)) {
        if (m_8 & 1)
            m_8 &= ~1;
        else
            m_8 |= 1;
    }
}

struct s_GAM_mwpInit {
    int m_0;
    int m_4;
    int m_8;
    s_NOD *m_c;
    s_NOD *m_10;
    int m_14, m_18, m_1c, m_20, m_24, m_28, m_2c, m_30, m_34;
    float m_38, m_3c, m_40, m_44;
    int m_48, m_4c, m_50;
    struct s_GAM_mwpLink *m_54;
    unsigned int m_58;
    char *m_5c;
};
struct s_GAM_mwpSeat { int _00[40]; class c_GAM_mwp *m_a0; };
struct s_GAM_mwpLink {
    int _00[2];
    s_GAM_mwpSeat *m_8;
    unsigned int m_c;
    int _10[2];
    int m_18;
    s_GAM_mwpSeat *Seat(unsigned int i) { if (i >= m_c) return 0; return &m_8[i]; }
};
class c_GAM_mwpWeap { public: void Func_101c5f10(int a, class c_GAM_mwp *b, s_GAM_wpInfo *c, int d); int _00[64]; }; // 0x101c5f10
class c_GAM_mwp {
public:
    void Init(s_GAM_mwpInit *in);
    int m_0;
    int m_4;
    char m_name[0x40];
    s_NOD *m_48;
    int m_4c, m_50, m_54, m_58, m_5c, m_60, m_64, m_68, m_6c;
    float m_70, m_74, m_78, m_7c;
    int m_80;
    s_NOD *m_84;
    int m_88, m_8c, m_90, m_94, m_98;
    float m_9c, m_a0;
    int m_a4;
    c_GAM_mwpWeap *m_a8;
    int _ac;
    int m_b0;
    s_GAM_mwpLink *m_b4;
    unsigned int m_b8;
    c_ske_stream *m_bc[3];
    unsigned short m_c8;
    float m_cc;
};
extern unsigned int g_1083034c;
extern c_GAM_mwp *g_1082e494[];
extern s_GAM_wpInfo *g_10830024[0xa0];
extern int g_1020da78;
extern unsigned short g_107c0224;
inline c_GAM_mwp *GAM_FindMwp(char *name)
{
    for (unsigned int i = 0; i < g_1083034c; i++)
        if (COM_TXT_strings_same(g_1082e494[i]->m_name, name))
            return g_1082e494[i];
    return 0;
}

// FUNCTION: GAME 0x101cf310
void c_GAM_mwp::Init(s_GAM_mwpInit *in)
{
    char buf[256];
    unsigned long n;
    if (in->m_c) {
        strcpy(m_name, in->m_c->m_name);
        if (GAM_FindMwp(m_name))
            COM_message("c_GAM_mwp::Init(): '%s' already exists", m_name);
    } else
        m_name[0] = 0;
    m_48 = in->m_10;
    m_58 = in->m_20;
    m_4c = in->m_14;
    m_50 = in->m_18;
    m_54 = in->m_1c;
    m_5c = in->m_24;
    m_60 = in->m_28;
    m_64 = in->m_2c;
    m_6c = in->m_34;
    m_68 = in->m_30;
    m_94 = in->m_0;
    m_0 = in->m_4;
    m_4 = in->m_8;
    m_70 = in->m_38;
    m_74 = in->m_3c;
    m_78 = in->m_40;
    m_7c = in->m_44;
    m_80 = in->m_48;
    m_98 = in->m_4c;
    m_9c = (m_78 + m_7c) * 0.5f;
    m_a0 = (m_74 + m_70) * 0.5f;
    m_a4 = 0;
    m_a8 = 0;
    if ((unsigned int)in->m_0 >= 0xa0)
        COM_message("c_GAM_mwp::Init(), wrong weap_type: %d", in->m_0);
    else if (!g_10830024[in->m_0])
        COM_message("c_GAM_mwp::Init(), weap_type does not exist: %d", in->m_0);
    else {
        m_a8 = (c_GAM_mwpWeap *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_mwpWeap));
        m_a8->Func_101c5f10(0, this, g_10830024[in->m_0], 0);
    }
    m_b0 = in->m_50;
    m_b4 = in->m_54;
    m_b8 = in->m_58;
    switch (in->m_50) {
    default:
        COM_message("c_GAM_mwp::Init(), unsupported link %d", in->m_50);
        break;
    case 1:
        m_b4->Seat(m_b8)->m_a0 = this;
        m_b4->m_18++;
        break;
    case 0:
        break;
    }
    memset(m_bc, 0, sizeof(m_bc));
    if (in->m_5c) {
        sprintf(buf, "g\\characters\\anims\\link\\%s\\up.stg", in->m_5c);
        m_bc[0] = SKE_LoadAnimData(buf);
        sprintf(buf, "g\\characters\\anims\\link\\%s\\center.stg", in->m_5c);
        m_bc[1] = SKE_LoadAnimData(buf);
        sprintf(buf, "g\\characters\\anims\\link\\%s\\down.stg", in->m_5c);
        m_bc[2] = SKE_LoadAnimData(buf);
    }
    n = 0;
    m_84 = 0;
    BES_FindNodNameBegin(m_48, "flash", 5, &m_84, &n, 1, 0, 0);
    m_88 = 0;
    m_8c = 0;
    m_90 = 0;
    if (!g_1020da78) {
        m_c8 = 0;
        m_cc = 0.1f;
    } else {
        g_107c0224++;
        if (g_107c0224 > 0xf0)
            g_107c0224 = 1;
        m_c8 = g_107c0224;
    }
}

struct s_GAM_wmodel { unsigned int m_id; int _04[10]; };
extern s_GAM_wmodel g_106bf1a8[];
extern char g_108302a4[];
extern int g_1020da7c;
void GAM_1011ed30();                                // 0x1011ed30
void SC_P_Speech2(s_GAM_mpPl *pl, unsigned long id, float *time); // 0x101ba6c0
s_GAM_weapon *GAM_WEAP_Create(c_GAM_player *pl, int id, int arg); // 0x101c6940
void GAM_SendHit(s_GAM_mpPl *p, int a, void *data, int len, c_Vector3 *pos, int e, c_Vector3 *v1, c_Vector3 *v2,
                 c_Vector3 *v3, int f, int g, int h); // 0x10161300

inline void GAM_PickupSpeech(unsigned int id)
{
    int s;
    COM_EXCP_SetProc(0, 0x132277);
    if (id < 0xa0) {
        s_GAM_wpInfo *w = g_10830024[id];
        if (w) {
            if (g_108302a4[id])
                s = w->m_148[rand() % 2];
            else {
                g_108302a4[id] = 1;
                s = w->m_144;
            }
            COM_EXCP_SetProc(0, 0x132278);
            if (s) {
                float t = 1.6f;
                SC_P_Speech2(g_1080d458->m_10c, s, &t);
            }
        }
    }
}
inline void c_GAM_player::GiveWeapon(int slot, int id)
{
    if (m_3f8[slot])
        RemoveWeapon(m_3f8[slot]);
    m_3a8[slot] = id;
    s_GAM_weapon *w = GAM_WEAP_Create(this, id, 0);
    m_3f8[slot] = w;
    if (w && w->m_0->m_84 < 1.0f)
        w->m_0->m_84 = 2.0f;
}

// STUB: GAME 0x10179220 store scheduled around the fmul by pi
void c_GAM_player::DropPickups()
{
    for (unsigned int i = 0; i < m_878; i++) {
        for (unsigned int j = 0; j < m_87c[i].m_num; j++) {
            if (g_10830024[g_106bf1a8[m_87c[i].m_idx].m_id]->m_74 == 7) {
                if (g_1020da7c == 2 && g_1080d458) {
                    unsigned int k;
                    for (k = 10; k < 20; k++)
                        if (!g_1080d458->m_3f8[k])
                            break;
                    if (k == 20)
                        break;
                    GAM_1011ed30();
                    GAM_PickupSpeech(g_106bf1a8[m_87c[i].m_idx].m_id);
                    g_1080d458->GiveWeapon(k, g_106bf1a8[m_87c[i].m_idx].m_id);
                    g_1080d458->SelectSlot(k, 0, 0);
                }
            } else {
                c_Vector3 pos, rot;
                char b[4];
                int len;
                pos = m_d0;
                pos.z = GAM_Rnd1() * 0.2f + pos.z + 0.5f;
                pos.x += GAM_Rnd1() * 0.4f;
                pos.y += GAM_Rnd1() * 0.4f;
                rot.x = GAM_Rnd1() * 3.14159265f;
                rot.z = 1.5707964f;
                rot.y = 0.0f;
                if (g_106bf1a8[m_87c[i].m_idx].m_id == 0x3b)
                    len = 0;
                else if (g_106bf1a8[m_87c[i].m_idx].m_id == 0x32)
                    len = 0;
                else {
                    b[0] = m_87c[i].m_8;
                    b[1] = m_87c[i].m_9;
                    b[2] = m_87c[i].m_a;
                    len = 3;
                }
                GAM_SendHit(m_10c, m_87c[i].m_idx, b, len, &pos, m_6ac, 0, 0, &rot, 1, 0, 0);
            }
        }
    }
    m_878 = 0;
}

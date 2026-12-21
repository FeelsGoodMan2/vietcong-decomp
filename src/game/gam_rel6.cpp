// Quick save and load, shadow settings, order sound, path turn angle, segment distances, server list parsing.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <wchar.h>
#include <logs.h>
#include <logs_types.h>

struct s_GAM_hpInfo {
    int _00[2];
    float m_hp;
    int _0c;
    float m_maxHp;
    float Ratio() { return m_hp / m_maxHp; }
};

class c_GAM_brainB;

class c_GAM_bodyB {
public:
    c_Vector3 GetViewPos(int a);                    // 0x1018bba0

    int m_id;
    int _04;
    int m_side;                     // +0x08
    unsigned char _0c[0xc4];
    c_Vector3 m_pos;                // +0xd0
    unsigned char _dc[0x1f4];
    s_GAM_hpInfo *m_2d0;
    unsigned char _2d4[0x3a4];
    c_GAM_brainB *m_678;
};

class c_GAM_seen {
public:
    void Add(c_Vector3 *pos, c_GAM_bodyB *who, float a, float b, int c, int d, int e); // 0x10192980
    void Update();                                  // 0x101933f0
    void DropDead();                                // 0x10193310

    struct s_Rec {
        c_Vector3 m_pos;
        c_GAM_bodyB *m_who;
        int _10[2];
        int m_18;
        int _1c;
    };

    int _00[3];
    unsigned int m_num;
    int _10[2];
    s_Rec m_recs[8];                // +0x18
};

// FUNCTION: GAME 0x10193310
void c_GAM_seen::DropDead()
{
    for (unsigned int i = 0; i < m_num; i++) {
        if (m_recs[i].m_who && m_recs[i].m_who->m_2d0->m_hp <= 0.0f) {
            m_recs[i].m_18 = 0;
            c_Vector3 pos = m_recs[i].m_who->m_pos;
            for (unsigned int j = 0; j < m_num; j++)
                if (!m_recs[j].m_who) {
                    c_Vector3 d = pos - m_recs[j].m_pos;
                    if (d.x * d.x + d.y * d.y < 64.0f)
                        m_recs[j].m_18 = 0;
                }
            m_recs[i].m_who = 0;
        }
    }
}

void GAM_AiSpeak(c_GAM_bodyB *b, int id, float t, int a, int c); // 0x101c1fa0

class c_GAM_brainB {
public:
    int Wake();                                     // 0x101a37d0
    void Recoil(float a, float b);                  // 0x1019b1e0

    c_GAM_bodyB *m_body;
    unsigned char _04[0x188];
    int m_18c;
    float m_190;
    unsigned char _194[0x38];
    float m_1cc;
    int _1d0[2];
    float m_1d8;
    unsigned char _1dc[0x5c];
    int m_238;
    unsigned char _23c[0x40];
    int m_27c;
    unsigned char _280[0x98];
    int _318[4];
    int m_328;
    unsigned char _32c[0x880];
    float m_bac;
    int _bb0;
    float m_bb4;
    float m_bb8;
    float m_bbc;
    unsigned char _bc0[0x104];
    int m_cc4;
    unsigned char _cc8[0x1a4];
    float m_e6c;
};

// STUB: GAME 0x101a37d0 push edx scheduled one instruction early
int c_GAM_brainB::Wake()
{
    if (m_1d8 < 0.0f)
        return 1;
    if (m_1d8 > 0.0f)
        return 0;
    switch (m_18c) {
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 12:
    case 13:
        return 0;
    case 2:
        m_18c = 1;
        break;
    case 11:
        m_18c = 10;
        break;
    }
    m_190 = ((float)rand() * (2.0f / 32767.0f) - 1.0f) * 0.5f + 1.5f;
    m_1d8 = -m_190;
    m_1cc = m_190 + 2.0f;
    GAM_AiSpeak(m_body, 0x13, 2.0f, 0, 0);
    return 1;
}

// STUB: GAME 0x1019b1e0 common factor recomputed in the original, reused in ours
void c_GAM_brainB::Recoil(float a, float b)
{
    float t = m_bb8;
    t -= m_body->m_2d0->Ratio();
    t /= m_bb8;
    if (t < 0.0f)
        t = 0.0f;
    b = (float)fabs(b);
    b *= ((*(float *)((char *)this + 0xbbc) - 1.0f) * t + 1.0f);
    b = b * m_bb4 + m_e6c - a;
    m_e6c = b;
    if (b < 0.0f) {
        m_e6c = 0;
        return;
    }
    float lim = ((*(float *)((char *)this + 0xbbc) - 1.0f) * t + 1.0f) * m_bac;
    if (b > lim)
        m_e6c = lim;
}

struct s_GAM_v2f {
    float x, y;
    s_GAM_v2f operator-(s_GAM_v2f v)
    {
        s_GAM_v2f r;
        r.x = x - v.x;
        r.y = y - v.y;
        return r;
    }
};

class c_GAM_path2 {
public:
    float MaxTurn(float ang, float dist);           // 0x101a4540

    unsigned int m_num;
    unsigned int m_cur;
    s_GAM_v2f *m_pts;
};

// FUNCTION: GAME 0x101a4540
float c_GAM_path2::MaxTurn(float ang, float dist)
{
    ang = COM_hlp_SetZero2Pi(ang);
    float max = 0.0f;
    float len = 0.0f;
    for (unsigned int i = m_cur + 1; i < m_num; i++) {
        if (!(len < dist))
            break;
        s_GAM_v2f d = m_pts[i - 1] - m_pts[i];
        len += (float)sqrt(d.x * d.x + d.y * d.y);
        float a = COM_hlp_SetZero2Pi((float)atan2(d.x, d.y));
        a = (float)fabs(COM_hlp_GetAnglesDiff(ang, a));
        if (a > max)
            max = a;
    }
    return max;
}

// GLOBAL: GAME 0x10802a08
int g_10802a08;
// GLOBAL: GAME 0x10802a0c
float g_10802a0c;
// GLOBAL: GAME 0x10802a10
int g_10802a10;
void GAM_LevelDir(char *out);                       // 0x10139370

// FUNCTION: GAME 0x101b6b00
void GAM_LoadShadowIni()
{
    char file[256];
    unsigned long n;
    g_10802a08 = 2;
    g_10802a0c = 1.0f;
    g_10802a10 = 0;
    GAM_LevelDir(file);
    strcat(file, "\\level.ini");
    if (BF_FileExist(file)) {
        int *d = (int *)INI_read_file(file, "PL_shad", "if", &n, 0);
        int k = 0;
        unsigned long i;
        for (i = 0; i < n; i++) {
            g_10802a08 = d[k++];
            g_10802a0c = *(float *)&d[k++];
        }
        INI_release(d);
        d = (int *)INI_read_file(file, "PL_noshoot_light", "i", &n, 0);
        k = 0;
        for (i = 0; i < n; i++)
            g_10802a10 = d[k++];
        INI_release(d);
    }
}

void GAM_SpawnObj(int kind, unsigned int id, c_Vector3 *pos, int len, char *data, int f, int g, int h, int i, int j,
                  int k, int l, int m, int n);      // 0x100cc2c0
struct s_GAM_objP {
    unsigned char _00[0x18];
    c_PHS_do *m_18;
};
extern unsigned int g_102039a0;
extern s_GAM_objP **g_106ad2a8;
extern unsigned int g_106aff10;

// STUB: GAME 0x101b7520 zero vector uses ecx and is stored later
void GAM_LoadObjects(char *p)
{
    c_Vector3 pos;
    memset(&pos, 0, sizeof(pos));
    unsigned int num = *(unsigned int *)p;
    p += 4;
    for (unsigned int i = 0; i < num; i++) {
        unsigned int id = *(unsigned int *)p;
        p += 4;
        int kind = *(int *)p;
        p += 4;
        int len = *(int *)p;
        p += 4;
        char *data;
        if (len) {
            data = p;
            p += len;
        } else
            data = 0;
        if (id >= g_102039a0)
            g_102039a0 = id + 1;
        GAM_SpawnObj(kind, id, &pos, len, data, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        s_GAM_objP *o = g_106ad2a8[g_106aff10 - 1];
        int size = *(int *)p;
        p += 4;
        PHS_SetObjectNetInfo(o->m_18, p);
        p += size;
    }
}

char *GAM_GetSaveDir();                             // 0x100ce580
int GAM_SAV_Save(char *name, int *info);            // 0x101b7660
void GAM_HintId(int id);                            // 0x10115f40
void GAM_HintText(const unsigned short *s);         // 0x10115f10
extern int g_10778084;

// FUNCTION: GAME 0x101b89d0
void GAM_QuickSave()
{
    int info[3];
    char path[256];
    wchar_t text[256];
    info[0] = 0x23b4;
    info[1] = 0x23b5;
    sprintf(path, "%s\\quicksave.psg", GAM_GetSaveDir());
    GAM_SAV_Save(path, info);
    if (g_10778084 == -1) {
        GAM_HintId(0x84b);
        return;
    }
    if (g_10778084)
        swprintf(text, (wchar_t *)UNI_AnsiToUniBuf("%s. %s %d", 0), WTXT_Get(0x84b), WTXT_Get(0x7da), g_10778084);
    else
        swprintf(text, (wchar_t *)UNI_AnsiToUniBuf("%s. %s", 0), WTXT_Get(0x84b), WTXT_Get(0x7db));
    GAM_HintText(text);
}

void GAM_101b7e50(char *path);                      // 0x101b7e50
extern int g_10779274;
extern float g_10777644;

// FUNCTION: GAME 0x101b8ad0
int GAM_QuickLoad(int testOnly)
{
    char path[256];
    sprintf(path, "%s\\quicksave.psg", GAM_GetSaveDir());
    COM_SndExt_ResetPlayers();
    SNDS_Music_StopAll();
    if (BF_FileExist(path)) {
        if (!testOnly) {
            SNDS_Music_StopAll();
            COM_SndExt_ResetPlayers();
            COM_LDR_Reinit(0, 0);
            COM_LDR_IncRefCount();
            COM_LDR_UpdAlpha(255);
            COM_LDR_UpdPerc(0.0f);
            COM_LDR_DoRender(1);
            g_10779274 = 1;
            g_10777644 = -0.3f;
            GAM_101b7e50(path);
            COM_LDR_DecRefCount();
        }
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x101b8cd0
float GAM_DistToSeg(c_Vector3 *p, c_Vector3 *a, c_Vector3 *b)
{
    c_Vector3 r;
    c_Vector3 d = *b - *a;
    CALC_NearestPointLineSegment(p, a, &d, &r);
    c_Vector3 v = *p - r;
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// FUNCTION: GAME 0x101b8d80
float GAM_DistToSeg2D(c_Vector3 *p, c_Vector3 *a, c_Vector3 *b)
{
    c_Vector3 r;
    c_Vector3 d = *b - *a;
    c_Vector3 a2 = *a;
    c_Vector3 p2 = *p;
    d.z = 0;
    a2.z = 0;
    p2.z = 0;
    CALC_NearestPointLineSegment(&p2, &a2, &d, &r);
    c_Vector3 v = p2 - r;
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

struct s_GAM_plB {
    unsigned char _00[0xf4];
    c_GAM_bodyB *m_body;
};
extern float g_106adef0[][10];

// FUNCTION: GAME 0x101bc690
void GAM_TellSeen(s_GAM_plB *a, s_GAM_plB *b, int kind)
{
    if (a && b && a->m_body && a->m_body->m_678 && b->m_body
        && g_106adef0[a->m_body->m_side][b->m_body->m_side] < 0.0f) {
        c_Vector3 pos;
        pos = b->m_body->GetViewPos(0);
        ((c_GAM_seen *)a->m_body->m_678->_318)->Add(&pos, b->m_body, -1.0f, 1.0f, 0, 0, kind);
        ((c_GAM_seen *)a->m_body->m_678->_318)->Update();
    }
}

class c_GAM_fades {
public:
    void Tick(float dt);                            // 0x1017b960

    struct s_Rec {
        int _00[2];
        float m_alpha;
        float m_left;
        float m_age;
        float m_in;
        float m_out;
    };

    unsigned char _00[0x7a0];
    unsigned int m_num;
    s_Rec m_recs[16];
};

#define GMIN(a, b) ((a) < (b) ? (a) : (b))

// STUB: GAME 0x1017b960 local copy of the time left stays on the FPU stack in ours
void c_GAM_fades::Tick(float dt)
{
    for (unsigned int i = 0; i < m_num; i++) {
        s_Rec *r = &m_recs[i];
        float left = r->m_left - dt;
        r->m_left = left;
        float age = r->m_age + dt;
        r->m_age = age;
        if (left > 0.0f) {
            float a = left / r->m_out;
            left = age / r->m_in;
            r->m_alpha = GMIN(1.0f, GMIN(a, left));
        } else {
            m_num--;
            for (unsigned int j = i; j < m_num; j++)
                m_recs[j] = m_recs[j + 1];
            i--;
        }
    }
}

struct s_GAM_matB {
    float m[4][4];
    c_Vector3 Mul(c_Vector3 v)
    {
        if (!this)
            return v;
        c_Vector3 r;
        float w = 1.0f / (v.z * m[2][3] + v.y * m[1][3] + v.x * m[0][3] + m[3][3]);
        r.x = (v.z * m[2][0] + v.y * m[1][0] + v.x * m[0][0] + m[3][0]) * w;
        r.y = (v.z * m[2][1] + v.y * m[1][1] + v.x * m[0][1] + m[3][1]) * w;
        r.z = (v.z * m[2][2] + v.y * m[1][2] + v.x * m[0][2] + m[3][2]) * w;
        return r;
    }
};

class c_GAM_nodeM {
public:
    void GetMatrix(s_GAM_matB *m);                  // 0x10032ee0
    c_Vector3 ToWorld(c_Vector3 v);                 // 0x1017a8b0

    int _00[3];
    s_GAM_matB m_mat;
};

// FUNCTION: GAME 0x1017a8b0
c_Vector3 c_GAM_nodeM::ToWorld(c_Vector3 v)
{
    s_GAM_matB t;
    GetMatrix(&t);
    return m_mat.Mul(v);
}

#pragma pack(push, 1)
struct s_GAM_b16 {
    int m[4];
};
struct s_GAM_b14 {
    int m[3];
    short m_0c;
};
struct s_GAM_modeRec {
    int m_id;
    s_GAM_b16 m_a;
    s_GAM_b14 m_b;
    short _22;
    unsigned int m_num;
    unsigned char m_names[10][0x33];
    short _226;
};
#pragma pack(pop)

class c_GAM_modeList {
public:
    void Read(char *m);                             // 0x1014a080

    unsigned int m_num;
    int m_04;
    s_GAM_modeRec m_recs[8];
};

// STUB: GAME 0x1014a080 register choice for this and the record pointer
void c_GAM_modeList::Read(char *m)
{
    m_num = *(unsigned short *)m;
    m_04 = *(unsigned short *)(m + 2);
    unsigned int pos = 4;
    for (unsigned int i = 0; i < m_num; i++) {
        m_recs[i].m_id = *(unsigned short *)(m + pos);
        pos += 2;
        m_recs[i].m_a = *(s_GAM_b16 *)(m + pos);
        pos += 16;
        m_recs[i].m_b = *(s_GAM_b14 *)(m + pos);
        pos += 14;
        m_recs[i].m_num = *(unsigned char *)(m + pos);
        pos++;
        for (unsigned int j = 0; j < m_recs[i].m_num; j++) {
            unsigned char *q = m_recs[i].m_names[j];
            q[0] = m[pos];
            pos++;
            if (q[0])
                memcpy(&q[1], m + pos, q[0]);
            pos += q[0];
        }
    }
}

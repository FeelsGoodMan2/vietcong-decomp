// logs.dll: COM_CAR_* / COM_SHIP_* / COM_HELI_* vehicles: lists, entries, engine sound, saving.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

typedef unsigned long ulong;
class c_ske_stream;
class c_PHS_do;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    float Length(); // 0x1002e440
    float Dot(c_Vector3 b); // 0x10029920
    c_Vector3 Sub(c_Vector3 b); // 0x10010ec0
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    c_Vector3 operator+(c_Vector3 b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

struct s_Mat {
    float m[16];
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    float m_mat[16];            // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void GetMatrix(s_Mat *out); // 0x100087b0
    float *Mat() { s_Mat t; GetMatrix(&t); return m_mat; }
    void SetPos(c_Vector3 p) { m_move->m_pos = p; m_flags |= 4; }
    void SetRotX(float a) { m_move->m_rot.x = a; m_flags |= 4; }
    void SetRotY(float a) { m_move->m_rot.y = a; m_flags |= 4; }
    void SetRotZ(float a) { m_move->m_rot.z = a; m_flags |= 4; }
    float GetRotY() { return m_move->m_rot.y; }
    float GetRotZ() { return m_move->m_rot.z; }
};

struct s_NOD {
    int _00;
    c_POS *m_pos;               // +0x04
    char m_name[0x50];          // +0x08
    ulong m_flags;              // +0x58
    int _5c[10];
    class c_ShadowObj *m_shadow; // +0x84
    int _88;
    c_PHS_do *m_ent;            // +0x8c
};

extern HANDLE g_110cb9f0;

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)

void COM_message(char *fmt, ...); // 0x101383a0

inline c_Vector3 Transform(c_Vector3 *v, float *m)
{
    float w = 1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v->x + m[4] * v->y + m[8] * v->z + m[12]) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13]) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14]) * w;
    return r;
}

inline float DistSq(c_Vector3 a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

inline c_Vector3 TransformV(c_Vector3 v, float *m)
{
    if (!m)
        return v;
    float w = 1.0f / (m[3] * v.x + m[11] * v.z + m[7] * v.y + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v.x + m[8] * v.z + m[4] * v.y + m[12]) * w;
    r.y = (m[1] * v.x + m[9] * v.z + m[5] * v.y + m[13]) * w;
    r.z = (m[2] * v.x + m[10] * v.z + m[6] * v.y + m[14]) * w;
    return r;
}

inline c_Vector3 ToWorld(s_NOD *nod, c_Vector3 v)
{
    return TransformV(v, nod->m_pos->Mat());
}

inline c_Vector3 MatPos(float *m)
{
    c_Vector3 r;
    if (!m) {
        memset(&r, 0, sizeof(r));
        return r;
    }
    float w = 1.0f / m[15];
    r.x = m[12] * w;
    r.y = m[13] * w;
    r.z = m[14] * w;
    return r;
}

struct s_CamInfo {
    c_Vector3 m_pos;            // +0x00
    int _0c[4];
    float m_1c;                 // +0x1c
};

class c_RenDev {
public:
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f) V4(g)
    virtual s_CamInfo *GetCam(); // +0x70
    virtual void h1(); virtual void h2(); virtual void h3();
    V4(i) V4(j) V4(k) V4(l)
    virtual void m0(); virtual void m1();
    virtual void DrawTris(void *vtx, ulong n, ulong fmt, int prim, int a, int b, int c, int d); // +0xc8
    virtual void m3();
    V4(n) V4(o) V4(p) V4(q)
    virtual void r0(); virtual void r1(); virtual void r2();
    virtual void SetBlend(int n); // +0x11c
    V4(s)
    virtual void SetTexture(int n); // +0x130
};

extern c_RenDev *g_1036f8a0;

void SAV_Put(void *p, int n); // 0x10055da0
void SAV_Get(void *p, char *buf, unsigned long &pos, int n); // 0x10055d70
class c_ske_stream *SKE_LoadAnimData(char *name); // 0x10107e90
int BF_FileExist(char *name); // 0x1001c750
int COM_StrEq(char *a, char *b); // 0x10138610

struct s_COM_Car_Entry {
    int m_used;                 // +0x00
    int m_type;                 // +0x04
    void *m_user;               // +0x08
    int m_idx;                  // +0x0c
    unsigned long m_id;         // +0x10
    int m_14;                   // +0x14
    int m_18;                   // +0x18
    c_Vector3 m_pos;            // +0x1c
    float m_r;                  // +0x28
    float m_rad;                // +0x2c
    c_Vector3 m_30;             // +0x30
    c_Vector3 m_3c;             // +0x3c
    int m_48, m_4c, m_50, m_54, m_58, m_5c; // +0x48
    int m_nView;                // +0x60
    float m_angle;              // +0x64
    int m_68;                   // +0x68
    int m_6c;                   // +0x6c
    int m_70;                   // +0x70
    c_ske_stream *m_anim[11];   // +0x74
    int m_a0;                   // +0xa0
};


struct s_CarEngine {
    float m_max;                // +0x00
    float m_min;                // +0x04
    float m_dec;                // +0x08
    float m_maxR;               // +0x0c
    float *m_tab0;              // +0x10
    float *m_tab1;              // +0x14
    float *m_tab2;              // +0x18
    float m_f0;                 // +0x1c
    float m_r0;                 // +0x20
    float m_f1;                 // +0x24
    float m_r1;                 // +0x28
    float m_2c;                 // +0x2c
    float m_rpm;                // +0x30
    float m_smooth;             // +0x34
    int m_reverse;              // +0x38
    c_Vector3 m_pos;            // +0x3c
    int m_running;              // +0x48

    void SetRpm(float v) { m_smooth = m_rpm = v; }
    void SetPos(c_Vector3 *p) { m_pos = *p; }
    float GetFreq()
    {
        float s = m_smooth;
        if (!m_running)
            return 0.0f;
        if (s < m_r0)
            s = m_r0;
        return (s - m_r0) * ((m_f1 - m_f0) / (m_r1 - m_r0)) + m_f0;
    }
    float Tab(float *t, float x)
    {
        if (!t)
            return 1.0f;
        if (x > m_max)
            x = m_max;
        x *= 0.001f;
        unsigned int i = (unsigned int)x;
        float f = x - i;
        return (1.0f - f) * t[i] + f * t[i + 1];
    }
    float Gain(float x)
    {
        if (x > m_max)
            x = m_max;
        x *= 0.001f;
        unsigned int i = (unsigned int)x;
        float f = x - i;
        return (1.0f - f) * m_tab1[i] + f * m_tab1[i + 1];
    }
    void Tick(float dt, float gas); // 0x1002bdd0
};

struct s_CarWheel {
    unsigned long m_flags;      // +0x00
    int m_id;                   // +0x04
    s_NOD *m_nod;               // +0x08
    float m_angle;              // +0x0c
    float m_y;                  // +0x10
};

struct s_SC_Car_Init {
    s_NOD *m_nod;               // +0x00
    s_NOD *m_dash;              // +0x04
    int m_08;                   // +0x08
    int m_0c;                   // +0x0c
    int m_10;                   // +0x10
    int m_14;                   // +0x14
    int m_18[11];               // +0x18
    int m_44;                   // +0x44
    int m_48;                   // +0x48
    int m_4c;                   // +0x4c
    float m_max;                // +0x50
    float m_min;                // +0x54
    float m_dec;                // +0x58
    float m_maxR;               // +0x5c
    c_Vector3 m_pos;            // +0x60
    float m_f0;                 // +0x6c
    float m_r0;                 // +0x70
    float m_f1;                 // +0x74
    float m_r1;                 // +0x78
    float m_7c;                 // +0x7c
    unsigned long m_nTab;       // +0x80
    float *m_tab0;              // +0x84
    float *m_tab1;              // +0x88
    float *m_tab2;              // +0x8c
    int m_90;                   // +0x90
    unsigned long m_nGear;      // +0x94
    float *m_gear;              // +0x98
    int m_9c;                   // +0x9c
};

struct s_SC_Car_AddWheel {
    c_Vector3 m_a;              // +0x00
    c_Vector3 m_b;              // +0x0c
    int m_18[9];                // +0x18
    int m_3c;                   // +0x3c
    int m_40;                   // +0x40
    int m_44;                   // +0x44
    int m_48[4];                // +0x48
};

struct s_WheelPhys {
    c_Vector3 m_a;              // +0x00
    c_Vector3 m_b;              // +0x0c
    c_Vector3 m_dir;            // +0x18
    int m_24[8];                // +0x24
    float m_44;                 // +0x44
    float m_48;                 // +0x48
    int m_4c;                   // +0x4c
    bool m_50;                  // +0x50
    int m_54[4];                // +0x54
};

struct s_WheelState {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_dir;            // +0x0c
    int _18[5];
    float m_2c;                 // +0x2c
    int _30[7];
    float m_4c;                 // +0x4c
    int _50[5];
};

struct s_SC_Car_AddEntry {
    ulong m_id;                 // +0x00
    int m_04;                   // +0x04
    int m_08;                   // +0x08
    c_Vector3 m_pos;            // +0x0c
    float m_rad;                // +0x18
    c_Vector3 m_1c;             // +0x1c
    c_Vector3 m_28;             // +0x28
    int m_34, m_38, m_3c, m_40, m_44, m_48; // +0x34
    ulong m_nView;              // +0x4c
    char *m_name;               // +0x50
    int m_54;                   // +0x54
    int m_58;                   // +0x58
    int m_5c;                   // +0x5c
};

struct s_VehCtrl {              // 0x1c bytes, input of one tick
    int m_direct;               // +0x00
    float m_left;               // +0x04
    float m_right;              // +0x08
    float m_gas;                // +0x0c
    float m_brake;              // +0x10
    float m_back;               // +0x14
    float m_steer;              // +0x18
};

class c_COM_Car {
public:
    s_NOD *m_nod;               // +0x00
    char *m_name;               // +0x04
    unsigned int m_nWheel;      // +0x08
    s_CarWheel m_wheel[16];     // +0x0c
    float m_14c;                // +0x14c
    float m_150;                // +0x150
    float m_154;                  // +0x154
    float m_158[11];              // +0x158
    float m_184;                  // +0x184
    float m_188;                  // +0x188
    float m_18c;                  // +0x18c
    float m_190;                  // +0x190
    float m_194;                  // +0x194
    float m_steer;              // +0x198
    float m_19c;                // +0x19c
    float m_1a0;                // +0x1a0
    s_VehCtrl m_ctrl;           // +0x1a4
    s_COM_Car_Entry *m_entry;   // +0x1c0
    unsigned int m_nEntry;      // +0x1c4
    s_NOD *m_dash;              // +0x1c8
    float m_1cc;                // +0x1cc
    float m_1d0;                  // +0x1d0
    int m_1d4;                  // +0x1d4
    s_CarEngine m_eng;          // +0x1d8
    float m_224;                  // +0x224
    unsigned int m_nGear;       // +0x228
    float *m_gear;              // +0x22c
    unsigned int m_curGear;     // +0x230
    unsigned int m_newGear;     // +0x234
    float m_gearTime;           // +0x238
    float m_speed;              // +0x23c
    float m_240;                // +0x240
    int m_244;                  // +0x244
    int m_248;                  // +0x248

    void Init(s_NOD *nod, s_SC_Car_Init *init); // 0x1002b3e0
    void Release(); // 0x1002b680
    void ResetDash() { if (m_dash) m_dash->m_pos->SetRotY(m_1cc); }
    void WheelAdd(s_NOD *nod, s_SC_Car_AddWheel *w); // 0x1002b810
    void EntryAdd(s_SC_Car_AddEntry *e); // 0x1002b9a0
    s_COM_Car_Entry *GetEntry(c_Vector3 *pos, float *dist, int flag); // 0x1002bc00
    void DoTick(float t); // 0x1002bf50
    void RenderShadow(); // 0x1002c9b0
    void SetWheelsNod(float t); // 0x1002cba0
    void Save(); // 0x1002f830
    void Load(char *buf, unsigned long &pos); // 0x1002f940
};

struct s_SC_Ship_Init {
    s_NOD *m_nod;               // +0x00
    int m_04;                   // +0x04
    int m_08;                   // +0x08
    int m_0c;                   // +0x0c
    float m_max;                // +0x10
    float m_min;                // +0x14
    float m_dec;                // +0x18
    c_Vector3 m_pos;            // +0x1c
    c_Vector3 m_28;             // +0x28
    float m_f0;                 // +0x34
    float m_r0;                 // +0x38
    float m_f1;                 // +0x3c
    float m_r1;                 // +0x40
    float m_44;                 // +0x44
    int m_48;                   // +0x48
    int m_4c;                   // +0x4c
};

struct s_SC_PHS_IWantToFloat;

class c_COM_Ship {
public:
    s_NOD *m_nod;               // +0x00
    char *m_name;               // +0x04
    float m_08;                 // +0x08
    float m_0c;                 // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    float m_18;                 // +0x18
    float m_1c;                 // +0x1c
    c_Vector3 m_20;             // +0x20
    s_VehCtrl m_ctrl;           // +0x2c
    s_COM_Car_Entry *m_entry;   // +0x48
    unsigned int m_nEntry;      // +0x4c
    s_CarEngine m_eng;          // +0x50
    int m_9c[3];                // +0x9c

    void Init(s_NOD *nod, s_SC_Ship_Init *init); // 0x1002d480
    void EntryAdd(s_SC_Car_AddEntry *e); // 0x1002d5c0
    void DoTick(float t); // 0x1002d800
    s_COM_Car_Entry *GetEntry(c_Vector3 *pos, float *dist, int flag); // 0x1002e4e0
};

struct s_SC_Heli_Init {
    s_NOD *m_nod;               // +0x00
    int m_04;                   // +0x04
    int m_08;                   // +0x08
    float m_0c;                 // +0x0c
    float m_10;                 // +0x10
    unsigned long m_flags;      // +0x14
};

class c_COM_Heli;

class c_HeliDust {
public:
    c_COM_Heli *m_heli;         // +0x00
    float m_04;                 // +0x04
    float m_08;                 // +0x08
    float m_0c;                 // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    void DoTick(float t); // 0x1002fe60
    void Init(c_COM_Heli *h, unsigned int i)
    {
        m_heli = h;
        m_0c = 3.0f;
        m_10 = 5.0f;
        m_04 = i * 3.14159274f * 0.25f;
        m_08 = (i + 1) * 3.14159274f * 0.25f;
        m_14 = rand() * (1.0f / 32767.0f);
    }
};

class c_COM_Heli {
public:
    s_NOD *m_nod;               // +0x00
    char *m_name;               // +0x04
    s_COM_Car_Entry *m_entry;   // +0x08
    unsigned int m_nEntry;      // +0x0c
    int m_10;                   // +0x10
    int m_14;                   // +0x14
    int m_refs;                 // +0x18
    c_HeliDust m_dust[8];       // +0x1c
    unsigned long m_flags;      // +0xdc
    int m_snd[2];               // +0xe0
    float m_time;               // +0xe8
    float m_distOld;            // +0xec
    float m_dist;               // +0xf0
    float m_near;               // +0xf4
    float m_f8;                 // +0xf8

    void Init(s_NOD *nod, s_SC_Heli_Init *init); // 0x1002ea90
    void EntryAdd(s_SC_Car_AddEntry *e); // 0x1002ebe0
    void ChangeEntryStativ(unsigned long i, char *name); // 0x1002ee30
    s_COM_Car_Entry *GetEntry(c_Vector3 *pos, float *dist, int flag); // 0x1002eee0
    void DoTick(); // 0x1002f0a0
    void Tick(float t)
    {
        m_time += t;
        DoTick();
        if (!(m_flags & 1))
            for (unsigned int i = 0; i < 8; i++)
                m_dust[i].DoTick(t);
    }
};

extern c_COM_Car *g_1024b0a8[];
extern unsigned int g_1024b134;
extern c_COM_Ship *g_1024b13c[];
extern unsigned int g_1024b12c;
extern c_COM_Heli *g_1024b1bc[];
extern unsigned int g_1024b128;

int COM_MAI_Get(float x, float y, float *z); // 0x100330f0

void *COM_SndCtrl_Create(void *p, ulong type, ulong x); // 0x10108f70
ulong COM_SndExt_GetPlayer(ulong i); // 0x10109a70
int SNDS_PlaySound(ulong id, ulong snd, void *a, ulong b, ulong c, ulong d, ulong e, ulong f); // 0x1011b280

struct s_PHS_wheeldata {
    c_Vector3 m_0, m_c, m_18;
    float m_24, m_28, m_2c, m_30, m_34, m_38, m_3c, m_40, m_44, m_48, m_4c;
    unsigned char m_50;
    float m_54, m_58, m_5c, m_60;
};

int PHS_SetObjectFrozenFlag(c_PHS_do *p, int b); // 0x100a3cc0
int PHS_IsObjectFrozen(c_PHS_do *p); // 0x100a3c80
int PHS_GetObjectWheelData(c_PHS_do *p, int i, s_PHS_wheeldata *w); // 0x100a3ef0
int PHS_SetObjectWheelData(c_PHS_do *p, int i, s_PHS_wheeldata *w); // 0x100a3f60

struct c_PHS_dynamo {           // 0x164 bytes
    c_Vector3 m_pos;            // +0x00
    float m_mass;               // +0x0c
    c_Vector3 m_vel;            // +0x10
    int m_1c;                   // +0x1c
    int m_20[20];               // +0x20
    c_Vector3 m_70[20];         // +0x70
    int m_160;                  // +0x160
};

c_Vector3 LOG_1002e470(float k, const c_Vector3 &a); // 0x1002e470

class c_LogMat4 {
public:
    float m[16];
    void Identity(); // 0x1002e4c0
};

c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0
c_Vector3 LOG_10010810(float *m); // 0x10010810
void PHS_GetObjectKinetics(c_PHS_do *p, c_PHS_dynamo *d); // 0x100a3af0
void LOG_100a3880(c_PHS_do *p, c_Vector3 *force, c_Vector3 *at, float t); // 0x100a3880

inline float Len(const c_Vector3 &a)
{
    return (float)sqrt(a.z * a.z + a.y * a.y + a.x * a.x);
}

inline void Norm(c_Vector3 &a)
{
    float l = Len(a);
    if (l > 0.0f) {
        l = 1.0f / l;
        a.x *= l;
        a.y *= l;
        a.z *= l;
    }
}

inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = b.z * a.y - b.y * a.z;
    r.y = b.x * a.z - b.z * a.x;
    r.z = b.y * a.x - b.x * a.y;
    return r;
}

inline float Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

// direction of the local vector v in the world
inline c_Vector3 WorldDir(s_NOD *nod, c_Vector3 v)
{
    c_Vector3 o = LOG_10010810(nod->m_pos->Mat());
    c_Vector3 r = LOG_10005de0(&v, nod->m_pos->Mat()) - o;
    Norm(r);
    return r;
}

// STUB: LOGS 0x1002d800 inlined vector helpers; emutest OK 54/58 (denormals ignored)
void c_COM_Ship::DoTick(float t)
{
    unsigned int i;
    for (i = 0; i < m_nEntry; i++)
        if (m_entry[i].m_id == 1) {
            if (!m_entry[i].m_used)
                m_eng.m_running = 0;
            else if (!m_eng.m_running) {
                m_eng.m_running = 1;
                SNDS_PlaySound(0, *(ulong *)&m_eng.m_2c, COM_SndCtrl_Create(this, 0xb, 0), 0xb, (ulong)this, 0x86007700, 0, 0);
            }
            break;
        }

    if (m_ctrl.m_gas == 0.0f && m_ctrl.m_back == 0.0f) {
        m_eng.m_rpm -= t * m_eng.m_dec;
        if (m_eng.m_rpm < m_eng.m_min)
            m_eng.m_rpm = m_eng.m_min;
    } else {
        m_eng.m_rpm += t * 2000.0f;
        if (m_eng.m_rpm > m_eng.m_max)
            m_eng.m_rpm = m_eng.m_max;
    }
    m_eng.m_smooth = m_eng.m_rpm;

    // rudder
    if (m_ctrl.m_direct) {
        m_14 = m_ctrl.m_steer;
        if (m_14 > m_08)
            m_14 = m_08;
        if (-m_08 > m_14)
            m_14 = -m_08;
    } else {
        float d = m_ctrl.m_right - m_ctrl.m_left;
        if (fabs(d) > 0.1f) {
            m_14 += d * m_0c * t;
            if (d > 0.0f) {
                if (m_14 > m_08)
                    m_14 = m_08;
            } else {
                float lo = -m_08;
                if (m_14 < lo)
                    m_14 = lo;
            }
        } else {
            float r = t * m_10;
            if (m_14 < 0.0f) {
                m_14 += r;
                if (m_14 > 0.0f)
                    m_14 = 0.0f;
            } else {
                m_14 -= r;
                if (m_14 < 0.0f)
                    m_14 = 0.0f;
            }
        }
    }

    c_Vector3 dir;
    float power;
    dir.x = dir.y = dir.z = 0.0f;
    if (m_ctrl.m_gas != 0.0f) {
        power = m_18;
        dir.y = 1.0f;
        dir.z = -0.1f;
    } else if (m_ctrl.m_back != 0.0f) {
        power = m_1c;
        dir.y = -1.0f;
    }

    if (dir.y != 0.0f) {
        c_Vector3 p = m_20;
        c_Vector3 at = LOG_10005de0(&p, m_nod->m_pos->Mat());
        float a = -m_14;
        float m[16];
        float c = (float)cos(a);
        memset(m, 0, sizeof(m));
        float s = (float)sin(a);
        m[1] = -s;
        float w = 1.0f / (m[11] * dir.z + m[7] * dir.y + m[3] * dir.x + 1.0f);
        c_Vector3 v;
        v.x = (dir.x * c + m[8] * dir.z + s * dir.y + m[12]) * w;
        v.y = (m[9] * dir.z + c * dir.y + m[1] * dir.x + m[13]) * w;
        v.z = (m[6] * dir.y + m[2] * dir.x + m[14] + dir.z) * w;
        c_Vector3 f = WorldDir(m_nod, v);
        float k = power * m_eng.m_rpm;
        f.x *= k;
        f.y *= k;
        f.z *= k;
        LOG_100a3880(m_nod->m_ent, &f, &at, t);

        // keeps the hull level: three times the part that acts upwards at the propeller
        c_Vector3 up;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        c_Vector3 n = Cross(m_20, Cross(up, m_20));
        Norm(n);
        k = (float)fabs(Dot(f, n)) * 3.0f;
        c_Vector3 g;
        g.x = n.x * k;
        g.y = n.y * k;
        g.z = n.z * k;
        f = g;
        c_PHS_dynamo dyn;
        PHS_GetObjectKinetics(m_nod->m_ent, &dyn);
        at = dyn.m_pos;
        LOG_100a3880(m_nod->m_ent, &f, &at, t);
    } else if (!PHS_IsObjectFrozen(m_nod->m_ent)) {
        c_Vector3 p = m_20;
        c_Vector3 at = LOG_10005de0(&p, m_nod->m_pos->Mat());
        c_PHS_dynamo dyn;
        PHS_GetObjectKinetics(m_nod->m_ent, &dyn);
        float a = -m_14;
        float c = (float)cos(a);
        float s = (float)sin(a);
        c_LogMat4 m;
        m.Identity();
        m.m[1] = -s;
        m.m[0] = c;
        m.m[4] = s;
        m.m[5] = c;
        float w = 1.0f / (m.m[15] + m.m[7]);
        c_Vector3 v;
        v.x = (m.m[12] + s) * w;
        v.y = (m.m[13] + c) * w;
        v.z = (m.m[14] + m.m[6]) * w;
        c_Vector3 r = WorldDir(m_nod, v);   // rudder axis
        c_Vector3 n;
        n.x = 0.0f;
        n.y = 0.0f;
        n.z = 1.0f;
        n = WorldDir(m_nod, n);             // deck normal

        // sideways part of the velocity, reversed
        float dn = Dot(dyn.m_vel, n);
        float dr = Dot(dyn.m_vel, r);
        c_Vector3 e = dyn.m_vel - r * dr - n * dn;
        e.x = -e.x;
        e.y = -e.y;
        e.z = -e.z;
        float q = 1.0f;
        c_Vector3 h = dyn.m_vel.Sub(LOG_1002e470(dyn.m_vel.Dot(n), n));
        if (h.Length() > 0.0f)
            q = h.Dot(r) / h.Length();
        q = 1.0f - (float)sqrt(fabs(q));
        q = e.Length() * q;
        float f1 = dyn.m_mass * q / t;
        float f2 = q * 2400.0f;
        e = LOG_1002e470(f1 < f2 ? f1 : f2, e);
        LOG_100a3880(m_nod->m_ent, &e, &at, t);
    }
}

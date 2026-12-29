// logs.dll: COM_CAR_* / COM_SHIP_* / COM_HELI_* vehicles: lists, entries, engine sound, saving.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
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
    char m_name[0x84];          // +0x08
    void *m_ent;                // +0x8c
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

class c_RenDev {
public:
#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f) V4(g)
    virtual c_Vector3 *GetCamPos(); // +0x70
};

extern c_RenDev *g_1036f8a0;

void SAV_Put(void *p, int n); // 0x10055da0
void SAV_Get(void *p, char *buf, unsigned long &pos, int n); // 0x10055d70
void LOG_1006b6a0(void *anim); // 0x1006b6a0
void *LOG_10107e90(char *name); // 0x10107e90
int BF_FileExist(char *name); // 0x1001c750
int COM_StrEq(char *a, char *b); // 0x10138610

struct s_COM_Car_Entry {
    int m_used;                 // +0x00
    int m_type;                 // +0x04
    int _08[2];
    unsigned long m_id;         // +0x10
    int _14[2];
    c_Vector3 m_pos;            // +0x1c
    int _28;
    float m_rad;                // +0x2c
    int _30[15];
    int m_6c;                   // +0x6c
    int _70;
    void *m_anim[11];           // +0x74
    int m_a0;                   // +0xa0

    void Free()
    {
        for (int i = 0; i < 11; i++)
            if (m_anim[i]) {
                LOG_1006b6a0(m_anim[i]);
                m_anim[i] = 0;
            }
        m_a0 = 0;
    }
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

struct s_SC_Car_AddEntry;

class c_COM_Car {
public:
    s_NOD *m_nod;               // +0x00
    char *m_name;               // +0x04
    unsigned int m_nWheel;      // +0x08
    s_CarWheel m_wheel[16];     // +0x0c
    float m_14c;                // +0x14c
    int m_150;                  // +0x150
    int m_154;                  // +0x154
    int m_158[11];              // +0x158
    int m_184;                  // +0x184
    int m_188;                  // +0x188
    int m_18c;                  // +0x18c
    int m_190;                  // +0x190
    int m_194;                  // +0x194
    int m_198[2];               // +0x198
    float m_1a0;                // +0x1a0
    int m_1a4[7];               // +0x1a4
    s_COM_Car_Entry *m_entry;   // +0x1c0
    unsigned int m_nEntry;      // +0x1c4
    s_NOD *m_dash;              // +0x1c8
    float m_1cc;                // +0x1cc
    int m_1d0;                  // +0x1d0
    int m_1d4;                  // +0x1d4
    s_CarEngine m_eng;          // +0x1d8
    int m_224;                  // +0x224
    unsigned int m_nGear;       // +0x228
    float *m_gear;              // +0x22c
    int m_230;                  // +0x230
    int m_234;                  // +0x234
    int m_238;                  // +0x238
    int m_23c[3];               // +0x23c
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
    int m_08;                   // +0x08
    int m_0c;                   // +0x0c
    int m_10;                   // +0x10
    int m_14;                   // +0x14
    int m_18;                   // +0x18
    int m_1c;                   // +0x1c
    c_Vector3 m_20;             // +0x20
    int m_2c[7];                // +0x2c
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

int LOG_100a3e80(void *ent, s_WheelPhys *w); // 0x100a3e80
int LOG_100a3ef0(void *ent, int id, s_WheelState *out); // 0x100a3ef0
void LOG_100a3fd0(void *ent, int id); // 0x100a3fd0
void LOG_100a4020(void *ent, float a, float b, float c); // 0x100a4020
int LOG_100a40e0(void *ent); // 0x100a40e0
void LOG_100a4100(void *ent, int flags); // 0x100a4100
void LOG_100a4770(void *ent, s_SC_PHS_IWantToFloat *f); // 0x100a4770
int LOG_10108f70(void *p, int a, int b); // 0x10108f70
void LOG_1011b280(int a, int b, int c, int d, void *p, float e, int f, int g); // 0x1011b280
int COM_MAI_Get(float x, float y, float *z); // 0x100330f0

inline char *StrDup(char *s)
{
    char *p = (char *)NEW(strlen(s) + 1);
    strcpy(p, s);
    return p;
}

inline float *TabDup(float *s, unsigned int n)
{
    float *p = (float *)NEW(n * 4);
    memcpy(p, s, n * 4);
    return p;
}

// FUNCTION: LOGS 0x1002b3e0
void c_COM_Car::Init(s_NOD *nod, s_SC_Car_Init *init)
{
    m_nod = nod;
    m_name = (char *)NEW(strlen(init->m_nod->m_name) + 1);
    strcpy(m_name, init->m_nod->m_name);
    m_14c = *(float *)&init->m_0c;
    m_150 = init->m_10;
    m_154 = init->m_14;
    m_184 = init->m_44;
    m_188 = init->m_48;
    m_18c = init->m_4c;
    memcpy(m_158, init->m_18, sizeof(m_158));
    m_194 = 0;
    m_nEntry = 0;
    m_eng.m_max = init->m_max;
    m_eng.m_maxR = init->m_maxR;
    m_eng.m_min = init->m_min;
    m_eng.m_dec = init->m_dec;
    m_eng.m_smooth = m_eng.m_rpm = m_eng.m_min;
    m_eng.m_pos = init->m_pos;
    m_eng.m_2c = init->m_7c;
    m_eng.m_f0 = init->m_f0;
    m_eng.m_f1 = init->m_f1;
    m_eng.m_r0 = init->m_r0;
    m_eng.m_r1 = init->m_r1;
    m_eng.m_running = 0;
    m_190 = init->m_9c;
    m_eng.m_tab1 = (float *)NEW(init->m_nTab * 4);
    memcpy(m_eng.m_tab1, init->m_tab1, init->m_nTab * 4);
    m_eng.m_tab0 = (float *)NEW(init->m_nTab * 4);
    memcpy(m_eng.m_tab0, init->m_tab0, init->m_nTab * 4);
    m_eng.m_tab2 = (float *)NEW(init->m_nTab * 4);
    memcpy(m_eng.m_tab2, init->m_tab2, init->m_nTab * 4);
    m_224 = init->m_90;
    m_nGear = init->m_nGear;
    m_gear = (float *)NEW(init->m_nGear * 4);
    memcpy(m_gear, init->m_gear, init->m_nGear * 4);
    m_230 = -1;
    m_248 = 1;
    m_dash = init->m_dash;
    m_1d0 = init->m_08;
    if (m_dash)
        m_1cc = m_dash->m_pos->GetRotY();
    g_1024b0a8[g_1024b134++] = this;
}

// STUB: LOGS 0x1002b680 position of m_nGear = 0 and register of the entry offset
void c_COM_Car::Release()
{
    unsigned int i;
    FREE(m_name);
    FREE(m_eng.m_tab0);
    FREE(m_eng.m_tab1);
    FREE(m_eng.m_tab2);
    FREE(m_gear);
    m_nGear = 0;
    ResetDash();
    for (i = 0; i < m_nWheel; i++)
        LOG_100a3fd0(m_nod->m_ent, m_wheel[i].m_id);
    for (i = 0; i < m_nEntry; i++) m_entry[i].Free();
    FREE(m_entry);
    c_COM_Car *t = this;
    if (t)
        HeapFree(g_110cb9f0, 0, t);
}

// FUNCTION: LOGS 0x1002b810
void c_COM_Car::WheelAdd(s_NOD *nod, s_SC_Car_AddWheel *w)
{
    s_WheelPhys p;
    m_wheel[m_nWheel].m_nod = nod;
    p.m_a = w->m_a;
    p.m_b = w->m_b;
    p.m_24[0] = w->m_18[0];
    p.m_24[1] = w->m_18[1];
    p.m_24[2] = w->m_18[2];
    p.m_24[3] = w->m_18[3];
    p.m_44 = 0;
    p.m_24[4] = (*(4 + w->m_18));
    p.m_24[5] = w->m_18[5];
    p.m_24[6] = w->m_18[6];
    p.m_24[7] = w->m_18[7];
    p.m_4c = w->m_18[8];
    p.m_48 = 0;
    p.m_50 = 0 != w->m_3c;
    p.m_54[0] = w->m_48[0];
    p.m_54[1] = w->m_48[1];
    p.m_54[2] = w->m_48[2];
    p.m_54[3] = w->m_48[3];
    memset(&p.m_dir, 0, sizeof(p.m_dir));
    p.m_dir.x = (w->m_44) ? -1.0f : 1.0f;
    m_wheel[m_nWheel].m_id = LOG_100a3e80(m_nod->m_ent, &p);
    m_wheel[m_nWheel].m_angle = 0;
    m_wheel[m_nWheel].m_flags = 0;
    if (w->m_40) {
        w = w;
        m_wheel[m_nWheel].m_flags |= 1;
        w = w;
    }
    if (w->m_44)
        m_wheel[m_nWheel].m_flags |= 2;
    if (w->m_3c) {
        m_wheel[m_nWheel].m_flags |= 4;
        w = w;
    }
    m_wheel[m_nWheel].m_y = m_wheel[m_nWheel].m_nod->m_pos->GetRotZ();
    m_nWheel++;
}

#define GET_ENTRY \
    if (m_nEntry) { \
        float *m = m_nod->m_pos->Mat(); \
        float best = 3.402823466e+38f; \
        unsigned int found = 0xffffffff; \
        for (unsigned int i = 0; i < m_nEntry; i++) { \
            if (m_entry[i].m_used) \
                continue; \
            if (flag && m_entry[i].m_6c) \
                continue; \
            float l = DistSq(Transform(&m_entry[i].m_pos, m), *pos); \
            if (l < m_entry[i].m_rad && l < best) { \
                best = l; \
                found = i; \
            } \
        } \
        if (found < 0xffffffff) { \
            if (dist) \
                *dist = best; \
            return &m_entry[found]; \
        } \
    } \
    return 0;

// FUNCTION: LOGS 0x1002bc00
s_COM_Car_Entry *c_COM_Car::GetEntry(c_Vector3 *pos, float *dist, int flag)
{
    GET_ENTRY
}

// FUNCTION: LOGS 0x1002bdd0
void s_CarEngine::Tick(float dt, float gas)
{
    float g = (float)fabs(gas);
    if (m_reverse) {
        if (g > 0.0f) {
            m_rpm += Gain(m_rpm) * g * dt * 50.0f;
            if (m_rpm > m_maxR)
                m_rpm = m_maxR;
        } else {
            m_rpm -= dt * m_dec;
            if (m_rpm < m_min)
                m_rpm = m_min;
        }
    } else {
        if (g > 0.0f) {
            m_rpm += Gain(m_rpm) * g * dt * 50.0f;
            if (m_rpm > m_max)
                m_rpm = m_max;
        } else {
            m_rpm -= dt * m_dec;
            if (m_rpm < m_min)
                m_rpm = m_min;
        }
    }
    float k = (float)pow(0.1f, dt);
    m_smooth = (1.0f - k) * m_rpm + k * m_smooth;
}

// FUNCTION: LOGS 0x1002cba0
void c_COM_Car::SetWheelsNod(float t)
{
    s_WheelState s;
    for (unsigned int i = 0; i < m_nWheel; i++) {
        if (LOG_100a3ef0(m_nod->m_ent, m_wheel[i].m_id, &s)) {
            if (m_wheel[i].m_flags & 2)
                s.m_4c = -s.m_4c;
            m_wheel[i].m_angle += s.m_4c * t;
            m_wheel[i].m_nod->m_pos->SetPos(s.m_pos + s.m_dir * s.m_2c);
            m_wheel[i].m_nod->m_pos->SetRotX(m_wheel[i].m_angle);
            if (m_wheel[i].m_flags & 1)
                m_wheel[i].m_nod->m_pos->SetRotZ(m_1a0 * m_14c + m_wheel[i].m_y);
        } else
            COM_message("c_COM_Car::_SetWheelsNod() failed");
    }
}

// FUNCTION: LOGS 0x1002ccd0
c_COM_Car *COM_Car_Create(s_NOD *nod, s_SC_Car_Init *init)
{
    c_COM_Car *c = (c_COM_Car *)NEW(sizeof(c_COM_Car));
    memset(c, 0, sizeof(c_COM_Car));
    c->Init(nod, init);
    return c;
}

// FUNCTION: LOGS 0x1002cd10
void COM_CAR_WheelAdd(c_COM_Car *c, s_NOD *nod, s_SC_Car_AddWheel *w)
{
    c->WheelAdd(nod, w);
}

// FUNCTION: LOGS 0x1002cd30
void COM_CAR_EntryAdd(c_COM_Car *c, s_SC_Car_AddEntry *e)
{
    c->EntryAdd(e);
}

// FUNCTION: LOGS 0x1002cd40
void COM_CAR_SetAirResistance(c_COM_Car *c, float x, float y, float z)
{
    LOG_100a4020(c->m_nod->m_ent, x, y, z);
}

inline void ShipFree(c_COM_Ship *s)
{
    FREE(s->m_eng.m_tab0);
    FREE(s->m_eng.m_tab1);
    FREE(s->m_eng.m_tab2);
    FREE(s->m_name);
    FREE(s->m_entry);
    if (s)
        HeapFree(g_110cb9f0, 0, s);
}

inline void HeliFree(c_COM_Heli *h)
{
    if (--h->m_refs)
        return;
    for (unsigned int i = 0; i < h->m_nEntry; i++)
        h->m_entry[i].Free();
    FREE(h->m_entry);
    FREE(h->m_name);
    if (h)
        HeapFree(g_110cb9f0, 0, h);
}

// STUB: LOGS 0x1002cd70 register of the heli entry offset
void COM_CARS_Release()
{
    unsigned int i;
    for (i = 0; i < g_1024b134; i++)
        g_1024b0a8[i]->Release();
    g_1024b134 = 0;
    for (i = 0; i < g_1024b12c; i++)
        ShipFree(g_1024b13c[i]);
    g_1024b12c = 0;
    for (i = 0; i < g_1024b128; i++)
        HeliFree(g_1024b1bc[i]);
    g_1024b128 = 0;
}

// STUB: LOGS 0x1002cf60 dust loop is strength-reduced
void COM_CARS_DoTick(float t)
{
    unsigned int i;
    for (i = 0; i < g_1024b134; i++)
        g_1024b0a8[i]->DoTick(t);
    for (i = 0; i < g_1024b12c; i++)
        g_1024b13c[i]->DoTick(t);
    for (i = 0; i < g_1024b128; i++) {
        g_1024b1bc[i]->Tick(t);
    }
}

inline int CarHasEntry(c_COM_Car *c, s_COM_Car_Entry *e)
{
    for (unsigned int i = 0; i < c->m_nEntry; i++)
        if (&c->m_entry[i] == e)
            return 1;
    return 0;
}

// FUNCTION: LOGS 0x1002d020
void COM_CARS_RenderShadow(s_COM_Car_Entry *skip)
{
    for (unsigned int i = 0; i < g_1024b134; i++) {
        if (skip && CarHasEntry(g_1024b0a8[i], skip))
            continue;
        g_1024b0a8[i]->RenderShadow();
    }
}

#define FIND_ENTRY(arr, n, cls) \
    cls *best = 0; \
    float min = 3.402823466e+38f; \
    float d; \
    for (unsigned int i = 0; i < n; i++) { \
        s_COM_Car_Entry *e = arr[i]->GetEntry(pos, &d, flag); \
        if (e && d < min) { \
            *out = e; \
            best = arr[i]; \
            min = d; \
        } \
    } \
    return best;

// FUNCTION: LOGS 0x1002d080
c_COM_Car *COM_CARS_GetEntry(c_Vector3 *pos, s_COM_Car_Entry **out, int flag)
{
    FIND_ENTRY(g_1024b0a8, g_1024b134, c_COM_Car)
}

// FUNCTION: LOGS 0x1002d100
void COM_CAR_GetEngineSoundWorldPos(c_COM_Car *c, unsigned long i, c_Vector3 *out)
{
    *out = ToWorld(c->m_nod, c->m_eng.m_pos);
}

// FUNCTION: LOGS 0x1002d200
float COM_CAR_GetEngineSoundFreq(c_COM_Car *c, unsigned long i)
{
    return c->m_eng.GetFreq();
}

// FUNCTION: LOGS 0x1002d260
float COM_CAR_GetEngineSoundVolume(c_COM_Car *c, unsigned long i)
{
    return c->m_eng.Tab(c->m_eng.m_tab2, c->m_eng.m_smooth);
}

// FUNCTION: LOGS 0x1002d2d0
void COM_CAR_EngineSoundStopped(c_COM_Car *c, unsigned long i)
{
    c->m_eng.m_running = 0;
}

// FUNCTION: LOGS 0x1002d2e0
c_COM_Car *COM_CAR_Get(char *name)
{
    for (unsigned int i = 0; i < g_1024b134; i++) {
        c_COM_Car *c = g_1024b0a8[i];
        if (COM_StrEq(c->m_name, name))
            return g_1024b0a8[i];
    }
    return 0;
}

// STUB: LOGS 0x1002d330 registers of the transformed vector
s_COM_Car_Entry *COM_CAR_GetWorldEntryPos(c_COM_Car *c, unsigned long id, c_Vector3 *out)
{
    unsigned int i;
    for (i = 0; i < c->m_nEntry; i++)
        if (!c->m_entry[i].m_used && c->m_entry[i].m_id == id && !c->m_entry[i].m_type)
            goto found;
    return 0;
found:
    c_Vector3 p, w;
    p = c->m_entry[i].m_pos;
    w = ToWorld(c->m_nod, p);
    *out = w;
    return &c->m_entry[i];
}

// FUNCTION: LOGS 0x1002d480
void c_COM_Ship::Init(s_NOD *nod, s_SC_Ship_Init *init)
{
    m_nod = nod;
    m_name = (char *)NEW(strlen(init->m_nod->m_name) + 1);
    strcpy(m_name, init->m_nod->m_name);
    m_08 = init->m_04;
    m_0c = init->m_08;
    m_10 = init->m_0c;
    m_18 = init->m_48;
    m_1c = init->m_4c;
    m_14 = 0;
    m_18 = init->m_48;
    m_1c = init->m_4c;
    m_nEntry = 0;
    m_eng.m_max = init->m_max;
    m_eng.m_min = init->m_min;
    m_eng.m_dec = init->m_dec;
    m_eng.m_smooth = m_eng.m_rpm = m_eng.m_min;
    m_eng.m_pos = init->m_pos;
    m_eng.m_running = 0;
    m_eng.m_2c = init->m_44;
    m_eng.m_f0 = init->m_f0;
    m_eng.m_f1 = init->m_f1;
    m_eng.m_r0 = init->m_r0;
    m_eng.m_r1 = init->m_r1;
    m_eng.m_tab2 = 0;
    m_20 = init->m_28;
    LOG_1011b280(0, 0x76c, LOG_10108f70(this, 0xb, 0), 0xb, this, -8221.75f, 0, 0);
    g_1024b13c[g_1024b12c++] = this;
}

// FUNCTION: LOGS 0x1002e4e0
s_COM_Car_Entry *c_COM_Ship::GetEntry(c_Vector3 *pos, float *dist, int flag)
{
    GET_ENTRY
}

// FUNCTION: LOGS 0x1002e6a0
c_COM_Ship *COM_Ship_Create(s_NOD *nod, s_SC_Ship_Init *init, s_SC_PHS_IWantToFloat *f)
{
    c_COM_Ship *c = (c_COM_Ship *)NEW(sizeof(c_COM_Ship));
    memset(c, 0, sizeof(c_COM_Ship));
    c->Init(nod, init);
    LOG_100a4770(nod->m_ent, f);
    return c;
}

// FUNCTION: LOGS 0x1002e6f0
void COM_SHIP_GetEngineSoundWorldPos(c_COM_Ship *c, unsigned long i, c_Vector3 *out)
{
    *out = ToWorld(c->m_nod, c->m_eng.m_pos);
}

// FUNCTION: LOGS 0x1002e7f0
float COM_SHIP_GetEngineSoundFreq(c_COM_Ship *c, unsigned long i)
{
    return c->m_eng.GetFreq();
}

// FUNCTION: LOGS 0x1002e840
float COM_SHIP_GetEngineSoundVolume(c_COM_Ship *c, unsigned long i)
{
    return c->m_eng.Tab(c->m_eng.m_tab2, c->m_eng.m_smooth);
}

// FUNCTION: LOGS 0x1002e8b0
void COM_SHIP_EntryAdd(c_COM_Ship *c, s_SC_Car_AddEntry *e)
{
    c->EntryAdd(e);
}

// FUNCTION: LOGS 0x1002e8c0
void COM_SHIP_EngineSoundStopped(c_COM_Ship *c, unsigned long i)
{
    c->m_eng.m_running = 0;
}

// FUNCTION: LOGS 0x1002e8d0
c_COM_Ship *COM_SHIPS_GetEntry(c_Vector3 *pos, s_COM_Car_Entry **out, int flag)
{
    FIND_ENTRY(g_1024b13c, g_1024b12c, c_COM_Ship)
}

// STUB: LOGS 0x1002e950 registers of the transformed vector
s_COM_Car_Entry *COM_SHIP_GetWorldEntryPos(c_COM_Ship *c, unsigned long id, c_Vector3 *out)
{
    unsigned int i;
    for (i = 0; i < c->m_nEntry; i++)
        if (!c->m_entry[i].m_used && c->m_entry[i].m_id == id)
            goto found;
    return 0;
found:
    c_Vector3 p, w;
    p = c->m_entry[i].m_pos;
    w = ToWorld(c->m_nod, p);
    *out = w;
    return &c->m_entry[i];
}

// FUNCTION: LOGS 0x1002ea90
void c_COM_Heli::Init(s_NOD *nod, s_SC_Heli_Init *init)
{
    m_refs = 1;
    m_name = (char *)NEW(strlen(init->m_nod->m_name) + 1);
    strcpy(m_name, init->m_nod->m_name);
    m_flags = init->m_flags;
    m_nod = nod;
    m_10 = init->m_04;
    m_14 = init->m_08;
    m_near = init->m_0c;
    m_f8 = init->m_10;
    m_nEntry = 0;
    m_entry = 0;
    LOG_100a4100(m_nod->m_ent, LOG_100a40e0(nod->m_ent) | 0x80);
    if (!(m_flags & 1)) {
        unsigned int i = 0;
        float *e = &m_dust[0].m_08;
        do {
            *((c_COM_Heli **)e - 2) = this;
            e[1] = 3.0f;
            e[2] = 5.0f;
            e[-1] = (float)(i * 3.14159274f) * 0.25f;
            *e = (float)((i + 1) * 3.14159274f) * 0.25f;
            e[3] = rand() * (1.0f / 32767.0f);
            e += 6;
            i++;
        } while (i < 8);
    }
    g_1024b1bc[g_1024b128++] = this;
}

// FUNCTION: LOGS 0x1002ee30
void c_COM_Heli::ChangeEntryStativ(unsigned long i, char *name)
{
    if (i >= m_nEntry) {
        COM_message("c_COM_Heli::ChangeEntryStativ(%d,%s) failed - wrong index", i, name);
        return;
    }
    if (!BF_FileExist(name)) {
        COM_message("c_COM_Heli::ChangeEntryStativ(%d,%s) failed - file not found", i, name);
        return;
    }
    if (m_entry[i].m_anim[2])
        LOG_1006b6a0(m_entry[i].m_anim[2]);
    m_entry[i].m_anim[2] = LOG_10107e90(name);
    for (int k = 3; k < 6; k++)
        if (m_entry[i].m_anim[k]) {
            LOG_1006b6a0(m_entry[i].m_anim[k]);
            m_entry[i].m_anim[k] = 0;
        }
}

// FUNCTION: LOGS 0x1002eee0
s_COM_Car_Entry *c_COM_Heli::GetEntry(c_Vector3 *pos, float *dist, int flag)
{
    GET_ENTRY
}

// FUNCTION: LOGS 0x1002f270
c_COM_Heli *COM_HELI_Create(s_NOD *nod, s_SC_Heli_Init *init)
{
    c_COM_Heli *c = (c_COM_Heli *)NEW(sizeof(c_COM_Heli));
    memset(c, 0, sizeof(c_COM_Heli));
    c->Init(nod, init);
    return c;
}

// FUNCTION: LOGS 0x1002f2b0
void COM_HELI_Release(c_COM_Heli *h)
{
    HeliFree(h);
}

// FUNCTION: LOGS 0x1002f370
void COM_HELI_EntryAdd(c_COM_Heli *h, s_SC_Car_AddEntry *e)
{
    h->EntryAdd(e);
}

// FUNCTION: LOGS 0x1002f380
void COM_HELI_ChangeEntryStativ(c_COM_Heli *h, unsigned long i, char *name)
{
    h->ChangeEntryStativ(i, name);
}

// FUNCTION: LOGS 0x1002f3a0
void COM_HELI_EngineSoundStopped(c_COM_Heli *h, unsigned long i)
{
    h->m_snd[i] = 0;
}

inline float VLen(c_Vector3 v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// FUNCTION: LOGS 0x1002f3c0
void COM_HELI_GetEngineSoundWorldPos(c_COM_Heli *h, unsigned long i, c_Vector3 *out)
{
    *out = MatPos(h->m_nod->m_pos->Mat());
    if (!i) {
        h->m_distOld = h->m_dist;
        h->m_dist = VLen(*g_1036f8a0->GetCamPos() - *out);
    }
}

// FUNCTION: LOGS 0x1002f4a0
float COM_HELI_GetEngineSoundFreq(c_COM_Heli *h, unsigned long i)
{
    if (!h->m_snd[i])
        return 0.0f;
    return 1.0f;
}

// FUNCTION: LOGS 0x1002f4d0
float COM_HELI_GetEngineSoundVolume(c_COM_Heli *h, unsigned long i)
{
    if (!h->m_snd[i])
        return 0.0f;
    switch (i) {
    case 1: {
        float l = VLen(MatPos(h->m_nod->m_pos->Mat()) - *g_1036f8a0->GetCamPos());
        if (l >= h->m_near)
            return 1.0f;
        l /= h->m_near;
        return (1.0f - l) * h->m_f8 + l;
    }
    }
    return 1.0f;
}

// FUNCTION: LOGS 0x1002f5d0
c_COM_Heli *COM_HELIS_GetEntry(c_Vector3 *pos, s_COM_Car_Entry **out, int flag)
{
    FIND_ENTRY(g_1024b1bc, g_1024b128, c_COM_Heli)
}

// FUNCTION: LOGS 0x1002f650
c_COM_Heli *COM_HELI_Get(char *name)
{
    for (unsigned int i = 0; i < g_1024b128; i++) {
        c_COM_Heli *c = g_1024b1bc[i];
        if (COM_StrEq(c->m_name, name))
            return g_1024b1bc[i];
    }
    return 0;
}

// STUB: LOGS 0x1002f6a0 registers of the transformed vector
s_COM_Car_Entry *COM_HELI_GetWorldEntryPos(c_COM_Heli *c, unsigned long id, c_Vector3 *out)
{
    unsigned int i;
    for (i = 0; i < c->m_nEntry; i++)
        if (!c->m_entry[i].m_used && c->m_entry[i].m_id == id && !c->m_entry[i].m_type)
            goto found;
    return 0;
found:
    c_Vector3 p, w;
    p = c->m_entry[i].m_pos;
    w = ToWorld(c->m_nod, p);
    *out = w;
    return &c->m_entry[i];
}

// FUNCTION: LOGS 0x1002f7e0
c_COM_Ship *COM_SHIP_Get(char *name)
{
    for (unsigned int i = 0; i < g_1024b12c; i++) {
        c_COM_Ship *c = g_1024b13c[i];
        if (COM_StrEq(c->m_name, name))
            return g_1024b13c[i];
    }
    return 0;
}

// FUNCTION: LOGS 0x1002f830
void c_COM_Car::Save()
{
    unsigned int n = strlen(m_name) + 1;
    SAV_Put(&n, 4);
    SAV_Put(m_name, n);
    SAV_Put(&m_nWheel, 4);
    for (n = 0; n < m_nWheel; n++)
        SAV_Put(&m_wheel[n].m_angle, 4);
    SAV_Put(&m_194, 4);
    SAV_Put(&m_198[0], 4);
    SAV_Put(m_1a4, 0x1c);
    SAV_Put(&m_eng.m_rpm, 4);
    SAV_Put(&m_eng.m_smooth, 4);
    SAV_Put(&m_eng.m_reverse, 4);
    SAV_Put(&m_230, 4);
    SAV_Put(&m_234, 4);
    SAV_Put(&m_238, 4);
    SAV_Put(m_23c, 0xc);
    SAV_Put(&m_248, 4);
}

// FUNCTION: LOGS 0x1002f940
void c_COM_Car::Load(char *buf, unsigned long &pos)
{
    unsigned int n, k;
    SAV_Get(&n, buf, pos, 4);
    pos += n;
    SAV_Get(&k, buf, pos, 4);
    if (k != m_nWheel) {
        COM_message("c_COM_Car::Load() number of wheels differs");
        return;
    }
    for (n = 0; n < m_nWheel; n++)
        SAV_Get(&m_wheel[n].m_angle, buf, pos, 4);
    SAV_Get(&m_194, buf, pos, 4);
    SAV_Get(&m_198[0], buf, pos, 4);
    SAV_Get(m_1a4, buf, pos, 0x1c);
    SAV_Get(&m_eng.m_rpm, buf, pos, 4);
    SAV_Get(&m_eng.m_smooth, buf, pos, 4);
    SAV_Get(&m_eng.m_reverse, buf, pos, 4);
    SAV_Get(&m_230, buf, pos, 4);
    SAV_Get(&m_234, buf, pos, 4);
    SAV_Get(&m_238, buf, pos, 4);
    SAV_Get(m_23c, buf, pos, 0xc);
    SAV_Get(&m_248, buf, pos, 4);
}

inline void ShipSave(c_COM_Ship *s)
{
    unsigned int n = strlen(s->m_name) + 1;
    SAV_Put(&n, 4);
    SAV_Put(s->m_name, n);
    SAV_Put(&s->m_14, 4);
    SAV_Put(s->m_2c, 0x1c);
    SAV_Put(&s->m_eng.m_rpm, 4);
    SAV_Put(&s->m_eng.m_smooth, 4);
    SAV_Put(s->m_9c, 0xc);
}

inline void HeliSave(c_COM_Heli *s)
{
    unsigned int n = strlen(s->m_name) + 1;
    SAV_Put(&n, 4);
    SAV_Put(s->m_name, n);
}

// FUNCTION: LOGS 0x1002fa90
void COM_CARS_Save()
{
    unsigned int i;
    SAV_Put(&g_1024b134, 4);
    for (i = 0; i < g_1024b134; i++)
        g_1024b0a8[i]->Save();
    SAV_Put(&g_1024b12c, 4);
    for (i = 0; i < g_1024b12c; i++)
        ShipSave(g_1024b13c[i]);
    SAV_Put(&g_1024b128, 4);
    for (i = 0; i < g_1024b128; i++)
        HeliSave(g_1024b1bc[i]);
}

// FUNCTION: LOGS 0x10030030
unsigned long COM_HELI_GetMwos(s_sphere *s, float *r, unsigned long max)
{
    unsigned int n = 0;
    float z;
    for (unsigned int i = 0; i < g_1024b128; i++) {
        c_Vector3 d = MatPos(g_1024b1bc[i]->m_nod->m_pos->Mat()) - *g_1036f8a0->GetCamPos();
        if (d.x * d.x + d.y * d.y + d.z * d.z < 22500.0f && !(g_1024b1bc[i]->m_flags & 1)) {
            c_Vector3 p = MatPos(g_1024b1bc[i]->m_nod->m_pos->Mat());
            if (COM_MAI_Get(p.x, p.y, &z)) {
                float h = p.z - z;
                if (h < 10.0f && h > 0.0f) {
                    s[n].m_pos = p;
                    s[n].m_pos.z = z;
                    s[n].m_r = 15.0f;
                    r[n] = 20.0f;
                    n++;
                    if (n == max)
                        return n;
                }
            }
        }
    }
    return n;
}

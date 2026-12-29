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
    float m_steer;              // +0x198
    float m_19c;                // +0x19c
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

int COM_MAI_Get(float x, float y, float *z); // 0x100330f0

void *COM_SndCtrl_Create(void *p, ulong type, ulong x); // 0x10108f70
ulong COM_SndExt_GetPlayer(ulong i); // 0x10109a70
int SNDS_PlaySound(ulong id, ulong snd, void *a, ulong b, ulong c, ulong d, ulong e, ulong f); // 0x1011b280

struct s_REN_VideoOpt {
    int _00[6];
    float m_shadow;             // +0x18
};

class c_ShadowObj {
public:
    ulong m_flags;              // +0x00
    c_POS *m_pos;               // +0x04
    unsigned int m_n;           // +0x08
    int _0c;
    struct c_cface *m_face;      // +0x10
    void M_10017ff0(); // 0x10017ff0
};

struct s_Vert_xyzdif;
struct s_EFF;

s_REN_VideoOpt *REN_GetVideoOpt(); // 0x100eadc0
void PHS_Object_GetBSphere(c_PHS_do *p, s_sphere *s); // 0x100a3a00
int REN_sphere_visible(s_sphere *s); // 0x100e4610
void COM_SDWO_Compute(struct c_cface *f, int n, s_sphere *s, float a, float b, float c); // 0x100f9800
s_Vert_xyzdif *COM_SDWO_GetShadowData(ulong *n); // 0x100f9840
s_EFF *PTC_Create_RotatedZ(ulong k, c_Vector3 *v, float rz, float a, float b); // 0x100df6b0

inline float V_Dist(const c_Vector3 &a, const c_Vector3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

inline float V_LenV(c_Vector3 a)
{
    return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

inline float V_Len(const c_Vector3 &a)
{
    return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

inline float Rad(float a)
{
    float r = a;
    return r * 0.0174532924f;
}

inline float CamDist(const c_Vector3 &p)
{
    c_Vector3 d = p - g_1036f8a0->GetCam()->m_pos;
    return V_Len(d) * g_1036f8a0->GetCam()->m_1c;
}

// grows the entry array by one and returns the new entry
static __forceinline s_COM_Car_Entry *EntryNew(s_COM_Car_Entry *&arr, unsigned int &n)
{
    s_COM_Car_Entry *a = (s_COM_Car_Entry *)NEW((n + 1) * sizeof(s_COM_Car_Entry));
    if (n) {
        memcpy(a, arr, n * sizeof(s_COM_Car_Entry));
        FREE(arr);
    }
    s_COM_Car_Entry *e = &(arr = a)[n];
    n++;
    return e;
}

static __forceinline void EntryFill(s_COM_Car_Entry *p, unsigned int &n, s_SC_Car_AddEntry *e)
{
    p->m_used = 0;
    p->m_type = 0;
    p->m_idx = n - 1;
    p->m_pos = e->m_pos;
    float r = e->m_rad;
    p->m_r = r;
    p->m_rad = r * r;
    p->m_14 = e->m_04;
    p->m_id = e->m_id;
    p->m_30 = e->m_1c;
    p->m_3c = e->m_28;
    p->m_18 = e->m_08;
    p->m_48 = e->m_34;
    p->m_4c = e->m_38;
    p->m_50 = e->m_3c;
    p->m_54 = e->m_40;
}

static __forceinline void EntryVehicle(s_COM_Car_Entry *p, unsigned int &n, s_SC_Car_AddEntry *e)
{
    char name[256];
    EntryFill(p, n, e);
    p->m_58 = e->m_44;
    p->m_5c = e->m_48;
    p->m_nView = e->m_nView;
    if (e->m_nView > 0)
        p->m_angle = Rad((float)(e->m_nView - 1) * 45.0f);
    else
        p->m_angle = 0.0f;
    p->m_68 = e->m_54;
    p->m_6c = e->m_58;
    p->m_a0 = 0;
    memset(p->m_anim, 0, sizeof(p->m_anim));
    if (e->m_name) {
        for (unsigned int i = 0; i < 9; i++) {
            sprintf(name, "g\\characters\\anims\\link\\%s\\%d.stg", e->m_name, i);
            if (BF_FileExist(name))
                p->m_anim[i] = SKE_LoadAnimData(name);
        }
        sprintf(name, "g\\characters\\anims\\link\\%s\\death.stg", e->m_name);
        if (BF_FileExist(name))
            p->m_anim[9] = SKE_LoadAnimData(name);
        if (e->m_nView > 0) {
            sprintf(name, "g\\characters\\anims\\link\\%s\\%db.stg", e->m_name, e->m_nView);
            if (BF_FileExist(name))
                p->m_anim[10] = SKE_LoadAnimData(name);
        }
    }
}

// FUNCTION: LOGS 0x1002b9a0
void c_COM_Car::EntryAdd(s_SC_Car_AddEntry *e)
{
    char name[256];
    s_COM_Car_Entry *a = (s_COM_Car_Entry *)NEW((m_nEntry + 1) * sizeof(s_COM_Car_Entry));
    if (m_nEntry) {
        memcpy(a, m_entry, m_nEntry * sizeof(s_COM_Car_Entry));
        FREE(m_entry);
    }
    s_COM_Car_Entry *p = &a[m_nEntry];
    m_entry = a;
    m_nEntry++;

    p->m_used = 0;
    p->m_idx = m_nEntry - 1;
    p->m_type = 0;
    p->m_pos = e->m_pos;
    float r = e->m_rad;
    p->m_r = r;
    p->m_rad = r * r;
    p->m_14 = e->m_04;
    p->m_id = e->m_id;
    p->m_30 = e->m_1c;
    p->m_3c = e->m_28;
    p->m_18 = e->m_08;
    p->m_48 = e->m_34;
    p->m_4c = e->m_38;
    p->m_50 = e->m_3c;
    p->m_54 = e->m_40;
    p->m_58 = e->m_44;
    p->m_5c = e->m_48;
    p->m_nView = e->m_nView;
    if (e->m_nView > 0)
        p->m_angle = Rad((float)(e->m_nView - 1) * 45.0f);
    else
        p->m_angle = 0.0f;
    p->m_68 = e->m_54;
    p->m_6c = e->m_58;
    p->m_a0 = 0;
    memset(p->m_anim, 0, sizeof(p->m_anim));
    if (e->m_name) {
        for (unsigned int i = 0; i < 9; i++) {
            sprintf(name, "g\\characters\\anims\\link\\%s\\%d.stg", e->m_name, i);
            if (BF_FileExist(name))
                p->m_anim[i] = SKE_LoadAnimData(name);
        }
        sprintf(name, "g\\characters\\anims\\link\\%s\\death.stg", e->m_name);
        if (BF_FileExist(name))
            p->m_anim[9] = SKE_LoadAnimData(name);
        if (e->m_nView > 0) {
            sprintf(name, "g\\characters\\anims\\link\\%s\\%db.stg", e->m_name, e->m_nView);
            if (BF_FileExist(name))
                p->m_anim[10] = SKE_LoadAnimData(name);
        }
    }
}

// FUNCTION: LOGS 0x1002c9b0
void c_COM_Car::RenderShadow()
{
    if (!(m_nod->m_flags & 0x40000) || REN_GetVideoOpt()->m_shadow < 0.1f)
        return;
    s_sphere s;
    PHS_Object_GetBSphere(m_nod->m_ent, &s);
    c_Vector3 cam = g_1036f8a0->GetCam()->m_pos;
    float dx = s.m_pos.x - cam.x;
    float dy = s.m_pos.y - cam.y;
    float dz = s.m_pos.z - cam.z;
    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz) * g_1036f8a0->GetCam()->m_1c;
    float k;
    if (dist > 13.0f || REN_GetVideoOpt()->m_shadow < 0.8f)
        k = 1.0f;
    else
        k = 0.9f;
    if (dist / (REN_GetVideoOpt()->m_shadow * 0.9f + 0.1f) > 100.0f)
        return;
    dist = REN_GetVideoOpt()->m_shadow * 0.5f + 1.5f;
    s.m_r *= dist;
    if (!REN_sphere_visible(&s))
        return;
    s.m_r /= dist;
    m_nod->m_shadow->M_10017ff0();
    c_ShadowObj *o = m_nod->m_shadow;
    COM_SDWO_Compute(o->m_face, o->m_n, &s, s.m_r + s.m_r, 0.02f, k);
    ulong n;
    s_Vert_xyzdif *v = COM_SDWO_GetShadowData(&n);
    if (n > 0) {
        g_1036f8a0->SetTexture(0);
        g_1036f8a0->SetBlend(3);
        g_1036f8a0->DrawTris(v, n, 0x42, 4, 0, 0, 1, 1);
    }
}

// FUNCTION: LOGS 0x1002d5c0
void c_COM_Ship::EntryAdd(s_SC_Car_AddEntry *e)
{
    char name[256];
    s_COM_Car_Entry *a = (s_COM_Car_Entry *)NEW((m_nEntry + 1) * sizeof(s_COM_Car_Entry));
    if (m_nEntry) {
        memcpy(a, m_entry, m_nEntry * sizeof(s_COM_Car_Entry));
        FREE(m_entry);
    }
    s_COM_Car_Entry *p = &a[m_nEntry];
    m_entry = a;
    m_nEntry++;
    p->m_used = 0;
    p->m_idx = m_nEntry - 1;
    p->m_type = 0;
    p->m_pos = e->m_pos;
    float r = e->m_rad;
    p->m_r = r;
    p->m_rad = r * r;
    p->m_14 = e->m_04;
    p->m_id = e->m_id;
    p->m_30 = e->m_1c;
    p->m_3c = e->m_28;
    p->m_18 = e->m_08;
    p->m_48 = e->m_34;
    p->m_4c = e->m_38;
    p->m_50 = e->m_3c;
    p->m_54 = e->m_40;
    p->m_58 = e->m_44;
    p->m_5c = e->m_48;
    p->m_nView = e->m_nView;
    if (e->m_nView > 0)
        p->m_angle = Rad((float)(e->m_nView - 1) * 45.0f);
    else
        p->m_angle = 0.0f;
    p->m_68 = e->m_54;
    p->m_6c = e->m_58;
    p->m_a0 = 0;
    memset(p->m_anim, 0, sizeof(p->m_anim));
    if (e->m_name) {
        for (unsigned int i = 0; i < 9; i++) {
            sprintf(name, "g\\characters\\anims\\link\\%s\\%d.stg", e->m_name, i);
            if (BF_FileExist(name))
                p->m_anim[i] = SKE_LoadAnimData(name);
        }
        sprintf(name, "g\\characters\\anims\\link\\%s\\death.stg", e->m_name);
        if (BF_FileExist(name))
            p->m_anim[9] = SKE_LoadAnimData(name);
        if (e->m_nView > 0) {
            sprintf(name, "g\\characters\\anims\\link\\%s\\%db.stg", e->m_name, e->m_nView);
            if (BF_FileExist(name))
                p->m_anim[10] = SKE_LoadAnimData(name);
        }
    }
}

// FUNCTION: LOGS 0x1002ebe0
void c_COM_Heli::EntryAdd(s_SC_Car_AddEntry *e)
{
    char name[256];
    s_COM_Car_Entry *a = (s_COM_Car_Entry *)NEW((m_nEntry + 1) * sizeof(s_COM_Car_Entry));
    if (m_nEntry) {
        memcpy(a, m_entry, m_nEntry * sizeof(s_COM_Car_Entry));
        FREE(m_entry);
    }
    s_COM_Car_Entry *p = &a[m_nEntry];
    m_entry = a;
    m_nEntry++;
    p->m_used = 0;
    p->m_idx = m_nEntry - 1;
    p->m_type = 0;
    p->m_pos = e->m_pos;
    float r = e->m_rad;
    p->m_r = r;
    p->m_rad = r * r;
    p->m_14 = e->m_04;
    p->m_id = e->m_id;
    p->m_30 = e->m_1c;
    p->m_3c = e->m_28;
    p->m_18 = e->m_08;
    p->m_48 = e->m_34;
    p->m_4c = e->m_38;
    p->m_50 = e->m_3c;
    p->m_54 = e->m_40;
    p->m_68 = 0;
    p->m_6c = e->m_58;
    p->m_a0 = 0;
    p->m_70 = e->m_5c;
    memset(p->m_anim, 0, sizeof(p->m_anim));
    sprintf(name, "g\\characters\\anims\\link\\%s\\enter.stg", e->m_name);
    p->m_anim[0] = SKE_LoadAnimData(name);
    sprintf(name, "g\\characters\\anims\\link\\%s\\exit.stg", e->m_name);
    p->m_anim[1] = SKE_LoadAnimData(name);
    sprintf(name, "g\\characters\\anims\\link\\%s\\stativ.stg", e->m_name);
    p->m_anim[2] = SKE_LoadAnimData(name);
    sprintf(name, "g\\characters\\anims\\link\\%s\\mwp0.stg", e->m_name);
    if (BF_FileExist(name))
        p->m_anim[3] = SKE_LoadAnimData(name);
    sprintf(name, "g\\characters\\anims\\link\\%s\\mwp1.stg", e->m_name);
    if (BF_FileExist(name))
        p->m_anim[4] = SKE_LoadAnimData(name);
    sprintf(name, "g\\characters\\anims\\link\\%s\\mwp2.stg", e->m_name);
    if (BF_FileExist(name))
        p->m_anim[5] = SKE_LoadAnimData(name);
}

static __forceinline void HeliDist(c_COM_Heli *h)
{
    c_Vector3 p = MatPos(h->m_nod->m_pos->Mat());
    h->m_distOld = h->m_dist;
    h->m_dist = V_Dist(g_1036f8a0->GetCam()->m_pos, p);
}

// FUNCTION: LOGS 0x1002f0a0
void c_COM_Heli::DoTick()
{
    for (unsigned int i = 0; i < 2; i++) {
        if ((&m_10)[i] && !m_snd[i]) {
            m_snd[i] = 1;
            if (i == 0) {
                m_distOld = 0.0f;
                m_dist = 0.0f;
                m_time = 0.0f;
            }
            SNDS_PlaySound(COM_SndExt_GetPlayer(2), (&m_10)[i], COM_SndCtrl_Create(this, 0xc, i), 0xc, (ulong)this, 0x86007700, 0, 0);
            if (i == 0) {
                m_distOld = 0.0f;
                m_dist = 0.0f;
                m_time = 0.0f;
                HeliDist(this);
                HeliDist(this);
            }
        }
    }
}

// STUB: LOGS 0x1002fe60 x87 order and frame; emutest OK
void c_HeliDust::DoTick(float t)
{
    m_14 -= t;
    if (m_14 > 0.0f)
        return;
    c_Vector3 pos = MatPos(m_heli->m_nod->m_pos->Mat());
    float k = rand() * (1.0f / 32767.0f);
    c_Vector3 v;
    v.x = 0.0f;
    v.y = (m_10 - m_0c) * k + m_0c;
    v.z = 0.0f;
    k = rand() * (1.0f / 32767.0f);
    float ang = (m_08 - m_04) * k + m_04;
    float z;
    float m[16];
    memset(m, 0, sizeof(m));
    float c = (float)cos(ang);
    float s = (float)sin(ang);
    m[0] = c;
    m[1] = -s;
    m[4] = s;
    m[5] = c;
    m[10] = 1.0f;
    m[15] = 1.0f;
    float w = 1.0f / (m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15]);
    c_Vector3 o;
    o.x = (m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12]) * w;
    o.y = (m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13]) * w;
    o.z = (m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]) * w;
    pos.x = o.x + pos.x;
    pos.y = o.y + pos.y;
    pos.z = o.z + pos.z;
    if (COM_MAI_Get(pos.x, pos.y, &z)) {
        float d = pos.z - z;
        if (d < 10.0f && d > 0.0f) {
            pos.z = z;
            PTC_Create_RotatedZ(0xb, &pos, ang, 1.0f, 1.0f);
            m_14 = 1.0f;
            return;
        }
    }
    m_14 = 5.0f;
}

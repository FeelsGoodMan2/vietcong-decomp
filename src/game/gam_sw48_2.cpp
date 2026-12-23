// Swarm 48: camera / object tracks (constructors from the file headers and the loaders).
#include <windows.h>

__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long access);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_AddB(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

class c_GAM_self {
public:
    c_GAM_self();                                   // 0x100256e0
    float m[6];
};

struct s_ED_rot {
    float m[6];
};

struct s_ED_key {
    int m_0;
    c_Vector3 m_4;
    s_ED_rot m_10;
    float m_28;
    float m_2c;
};

struct s_ED_ang {
    int m_0;
    c_Vector3 m_4;
    float m_10;
};

struct s_ED_oldKey {
    int m_0;
    c_Vector3 m_4;
    s_ED_rot m_10;
    float m_28;
};

struct s_ED_oldAng {
    int m_0;
    c_Vector3 m_4;
};

struct s_ED_hdr {                   // 0xc8 bytes, "AB_2"
    int m_00, m_04, m_08;
    char m_0c[0x10];
    unsigned int m_1c;              // +0x1c
    int m_20, m_24;
    int m_28;                       // +0x28 first key
    c_Vector3 m_2c;
    c_GAM_self m_38;
    float m_50, m_54;
    int m_58;                       // +0x58 second key
    c_Vector3 m_5c;
    c_GAM_self m_68;
    float m_80, m_84;
    int m_88;                       // +0x88
    float m_8c;
    int m_90;
    float m_94;
    int m_98;                       // +0x98
    unsigned int m_9c;
    s_ED_ang m_a0;                  // +0xa0
    s_ED_ang m_b4;                  // +0xb4
};

struct s_ED_hdrOld {                // 0xb4 bytes
    int m_00, m_04;
    char m_08[0x10];
    unsigned int m_18;              // +0x18
    int m_1c, m_20;
    int m_24;                       // +0x24 first key
    c_Vector3 m_28;
    c_GAM_self m_34;
    float m_4c;
    int m_50;                       // +0x50 second key
    c_Vector3 m_54;
    c_GAM_self m_60;
    float m_78;
    int m_7c;                       // +0x7c
    float m_80;
    int m_84;
    float m_88;
    int m_8c;                       // +0x8c
    unsigned int m_90;
    s_ED_oldAng m_94;               // +0x94
    s_ED_oldAng m_a4;               // +0xa4
};

struct s_ED_arr {
    s_ED_arr()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_ED_arr() { delete m_00; }
    int **m_00;
    unsigned int m_04;
    unsigned int m_08;
};

class c_GAM_quad {
public:
    c_GAM_quad();                                   // 0x10020580
    ~c_GAM_quad();                                  // 0x10020590
    int Set3c(unsigned int i, int v);               // 0x10021ce0

    int m_00, m_04, m_08, m_0c;
};

class c_ED_tracks {
public:
    c_ED_tracks(s_ED_hdr *h);
    c_ED_tracks(s_ED_hdrOld *h);
    c_ED_tracks(char *name, s_ED_key *key, int type);
    int AddKey(s_ED_key *in, c_Vector3 *tan);       // 0x10025110
    int AddAng(s_ED_ang *in, c_Vector3 *tan);       // 0x10025b10

    void SetBase(const s_ED_key *k)
    {
        if (k) {
            m_100.m_2c = 1.0f;
            m_100 = *k;
        }
    }
    void SetCur(const s_ED_key *k)
    {
        if (k) {
            m_130.m_2c = 1.0f;
            m_130 = *k;
        }
    }
    void SetAng(const s_ED_ang *a)
    {
        if (a)
            m_160 = *a;
    }
    void SetAng2(const s_ED_ang *a)
    {
        if (a)
            m_174 = *a;
    }
    void SetRate(float f)
    {
        if (f != 0.0f)
            m_19c = f;
    }
    void SetScale(float f) { m_198 = f; }
    void GetKey(unsigned int i, s_ED_key *out)
    {
        if (out && i < m_1b0.m_08)
            *out = *(s_ED_key *)m_1b0.m_00[i];
    }

    char m_000[0x100];              // +0x000 name
    s_ED_key m_100;                 // +0x100
    s_ED_key m_130;                 // +0x130
    s_ED_ang m_160;                 // +0x160
    s_ED_ang m_174;                 // +0x174
    int m_188, m_18c, m_190;        // +0x188
    int m_194;                      // +0x194
    float m_198;                    // +0x198
    float m_19c;                    // +0x19c
    int m_1a0;                      // +0x1a0
    int m_1a4;                      // +0x1a4
    int m_1a8;                      // +0x1a8
    int m_1ac;                      // +0x1ac
    s_ED_arr m_1b0;                 // +0x1b0
    s_ED_arr m_1bc;                 // +0x1bc
    c_GAM_quad m_1c8;               // +0x1c8
    c_GAM_quad m_1d8;               // +0x1d8
};

static inline void ED_ConvKey(const s_ED_oldKey *o, s_ED_key *k)
{
    k->m_28 = o->m_28;
    k->m_2c = 1.0f;
    k->m_4 = o->m_4;
    k->m_10 = o->m_10;
    k->m_0 = o->m_0;
}

static inline void ED_ConvAng(const s_ED_oldAng *o, s_ED_ang *a)
{
    a->m_10 = 1.0f;
    a->m_4 = o->m_4;
    a->m_0 = o->m_0;
}

// FUNCTION: GAME 0x10024400
c_ED_tracks::c_ED_tracks(s_ED_hdr *h)
{
    GAM_StrCpy(m_000, h->m_0c);
    m_188 = h->m_20;
    m_18c = h->m_24;
    m_190 = h->m_20;
    m_1a4 = h->m_98 & 0xfffeffff;
    m_1ac = 0;
    m_1a8 = 1;
    SetBase((s_ED_key *)&h->m_28);
    SetCur((s_ED_key *)&h->m_58);
    if (m_1a4 == 2) {
        SetAng(&h->m_a0);
        SetAng2(&h->m_b4);
    }
    m_194 = h->m_88;
    SetRate(h->m_8c);
    m_1a0 = h->m_90;
    SetScale(h->m_94);
}

// FUNCTION: GAME 0x10024190
c_ED_tracks::c_ED_tracks(s_ED_hdrOld *h)
{
    GAM_StrCpy(m_000, h->m_08);
    m_188 = h->m_1c;
    m_18c = h->m_20;
    m_190 = h->m_1c;
    m_1a4 = h->m_8c & 0xfffeffff;
    m_1ac = 0;
    m_1a8 = 1;
    s_ED_key k;
    ED_ConvKey((s_ED_oldKey *)&h->m_24, &k);
    SetBase(&k);
    ED_ConvKey((s_ED_oldKey *)&h->m_50, &k);
    SetCur(&k);
    if (m_1a4 == 2) {
        s_ED_ang a;
        ED_ConvAng(&h->m_94, &a);
        SetAng(&a);
        ED_ConvAng(&h->m_a4, &a);
        SetAng2(&a);
    }
    m_194 = h->m_7c;
    SetRate(h->m_80);
    m_1a0 = h->m_84;
    SetScale(h->m_88);
}

// STUB: GAME 0x10023ff0 position of the m_1a4 store
c_ED_tracks::c_ED_tracks(char *name, s_ED_key *key, int type)
{
    m_1a4 = type;
    m_1a0 = 1;
    m_1a8 = 1;
    m_188 = 0;
    m_18c = 100;
    m_190 = 0;
    m_19c = 30.0f;
    m_194 = 0;
    m_198 = 1.0f;
    m_1ac = 0;
    GAM_StrCpy(m_000, name);
    if (key) {
        m_130 = *key;
        m_130.m_0 = m_188;
        m_100 = m_130;
        if (type == 2) {
            m_174.m_0 = m_188;
            m_174.m_4 = V_AddB(m_130.m_4, *(c_Vector3 *)&m_130.m_10);
            m_160 = m_174;
        }
    }
}

// FUNCTION: GAME 0x10032240
int GAM_10032240(char *name)
{
    s_ED_hdr h;
    if (BF_FileExist(name)) {
        void *f = BF_FileOpen(name, GENERIC_READ);
        if (f) {
            BF_FileRead(f, &h, 0xc8);
            if (h.m_00 == 0x325f4142 && h.m_04 == 0xc8) {
                c_ED_tracks *t = new c_ED_tracks(&h);
                unsigned int i;
                c_Vector3 tan;
                s_ED_key k;
                for (i = 0; i < h.m_1c; i++) {
                    BF_FileRead(f, &k, 0x30);
                    if (h.m_98 & 0x10000) {
                        BF_FileRead(f, &tan, 0xc);
                        t->AddKey(&k, &tan);
                    } else {
                        t->AddKey(&k, 0);
                    }
                }
                for (i = 0; i < h.m_1c; i++) {
                    t->GetKey(i, &k);
                    t->m_1c8.Set3c(i, *(int *)&k.m_2c);
                }
                if (h.m_98 & 2) {
                    for (i = 0; i < h.m_9c; i++) {
                        s_ED_ang a;
                        BF_FileRead(f, &a, 0x14);
                        if (h.m_98 & 0x10000) {
                                BF_FileRead(f, &tan, 0xc);
                            t->AddAng(&a, &tan);
                        } else {
                            t->AddAng(&a, 0);
                        }
                    }
                }
                BF_FileClose(f);
                return (int)t;
            }
            BF_FileClose(f);
        }
    }
    return 0;
}

// FUNCTION: GAME 0x10031fc0
int GAM_10031fc0(char *name)
{
    s_ED_hdrOld h;
    if (BF_FileExist(name)) {
        void *f = BF_FileOpen(name, GENERIC_READ);
        if (f) {
            BF_FileRead(f, &h, 0xb4);
            if (h.m_00 == 0x6d6e4142 && h.m_04 == 0xb4) {
                c_ED_tracks *t = new c_ED_tracks(&h);
                unsigned int i;
                c_Vector3 tan;
                for (i = 0; i < h.m_18; i++) {
                    s_ED_oldKey o;
                    BF_FileRead(f, &o, 0x2c);
                    s_ED_key k;
                    ED_ConvKey(&o, &k);
                    if (h.m_8c & 0x10000) {
                        BF_FileRead(f, &tan, 0xc);
                        t->AddKey(&k, &tan);
                    } else {
                        t->AddKey(&k, 0);
                    }
                }
                if (h.m_8c & 2) {
                    for (i = 0; i < h.m_90; i++) {
                        s_ED_oldAng o;
                        BF_FileRead(f, &o, 0x10);
                        s_ED_ang a;
                        ED_ConvAng(&o, &a);
                        if (h.m_8c & 0x10000) {
                                BF_FileRead(f, &tan, 0xc);
                            t->AddAng(&a, &tan);
                        } else {
                            t->AddAng(&a, 0);
                        }
                    }
                }
                BF_FileClose(f);
                return (int)t;
            }
            BF_FileClose(f);
        }
    }
    return 0;
}

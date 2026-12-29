// Swarm 126: camera track keys, animation parsing and rotation sampling.
#include <windows.h>
#include <math.h>
#include <logs.h>

extern HANDLE g_1077774c;

struct c_Vec126 { float x, y, z; };
struct s_GAM_key5 {
    int m_t;
    c_Vec126 m_4;
    int m_10;
};

class c_ED_tracks_s52 {
public:
    unsigned int Count(int type);                   // 0x10025d20
};

class c_GAM_par2 {
public:
    int Find(int id, int type);                     // 0x10025dc0
};

class c_GAM_vec {
public:
    void Add(float a, float b, float c);            // 0x100264c0
};

class c_ED_tracks {
public:
    int Near5(int frame, s_GAM_key5 *out, int dir); // 0x100262a0

    unsigned int Index(int id)
    {
        for (unsigned int i = 0; m_1a4 == 2 && i < m_1c4; i++)
            if (m_1bc[i]->m_t == id)
                return i;
        return 0x80000001;
    }
    void Base(s_GAM_key5 *out)
    {
        if (out && m_1a4 == 2)
            *out = m_160;
    }

    int _00[0x58];
    s_GAM_key5 m_160;               // +0x160
    int _174[5];
    int m_188;                      // +0x188
    int m_18c;                      // +0x18c
    int _190[5];
    int m_1a4;                      // +0x1a4
    int _1a8[5];
    s_GAM_key5 **m_1bc;             // +0x1bc
    int _1c0;
    unsigned int m_1c4;             // +0x1c4
};

static __forceinline unsigned int Count2(c_ED_tracks *self, int type)
{
    if (self->m_1a4 == type)
        return self->m_1c4;
    return 0;
}

static __forceinline unsigned int Index2(c_ED_tracks *self, int id)
{
    for (unsigned int i = 0; i < Count2(self, 2); i++)
        if (self->m_1bc[i]->m_t == id)
            return i;
    return 0x80000001;
}

static __forceinline unsigned int FindKey(c_ED_tracks *self, int id, int type)
{
    for (unsigned int k = 0; k < ((c_ED_tracks_s52 *)self)->Count(type); k++)
        if (self->m_1bc[k]->m_t == id)
            return k;
    return 0x80000001;
}

// FUNCTION: GAME 0x100262a0
int c_ED_tracks::Near5(int frame, s_GAM_key5 *out, int dir)
{
    int f = frame;
    switch (dir) {
    case 1:
        if (frame < m_188)
            return 0x80000001;
        while (f >= m_188) {
            if (Index2(this, f) != 0x80000001) {
                if (out && m_1a4 == 2) {
                    int k = ((c_GAM_par2 *)this)->Find(f, m_1a4);
                    if (k != 0x80000001) {
                        *out = *m_1bc[k];
                        s_GAM_key5 base;
                        Base(&base);
                        out->m_4.x += base.m_4.x;
                        out->m_4.y += base.m_4.y;
                        out->m_4.z += base.m_4.z;
                    }
                }
                return f;
            }
            f--;
        }
        break;
    case 2:
        if (frame > m_18c)
            return 0x80000001;
        while (f <= m_18c) {
            if (Index2(this, f) != 0x80000001) {
                if (out && m_1a4 == 2) {
                    unsigned int k = FindKey(this, f, m_1a4);
                    if (k != 0x80000001) {
                        *out = *m_1bc[k];
                        s_GAM_key5 base;
                        Base(&base);
                        typedef void (c_GAM_vec::*t_AddVec)(c_Vec126);
                        (((c_GAM_vec *)&out->m_4)->*(t_AddVec)&c_GAM_vec::Add)(base.m_4);
                    }
                }
                return f;
            }
            f++;
        }
        break;
    }
    return 0x80000002;
}

struct s_GAM_anm {
    char *m_name;
    void *m_keys1;
    void *m_keys2;
    void *m_keys3;
};

struct s_GAM_anmHdr {
    int _00[2];
    int m_n1, m_n2, m_n3;
};

int GAM_StrLen(const char *s);                      // 0x10023340
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0

class c_MANM_Animation {
public:
    int Parse(void *p);                             // 0x100335e0

    s_GAM_anm **m_data;
    unsigned int m_cap;
    unsigned int m_num;
};

static __forceinline int GrowAnm(c_MANM_Animation *self, unsigned int newCap)
{
    if (newCap != self->m_cap) {
        s_GAM_anm **buf;
        if (newCap) {
            buf = (s_GAM_anm **)operator new(newCap * 4 + 4);
            if (!buf)
                return 0;
            int n = self->m_cap;
            if (newCap < (unsigned int)n)
                n = newCap;
            for (int i = 0; i < n; i++)
                buf[i] = self->m_data[i];
            if (self->m_num > newCap)
                self->m_num = newCap;
        } else
            buf = 0;
        operator delete(self->m_data);
        self->m_cap = newCap;
        self->m_data = buf;
    }
    return 1;
}

static __forceinline int AddAnm(c_MANM_Animation *self, s_GAM_anm *a)
{
    if (self->m_num >= self->m_cap && !GrowAnm(self, self->m_cap + 0x40))
        return 0;
    self->m_data[self->m_num] = a;
    self->m_num++;
    return self->m_num;
}

// FUNCTION: GAME 0x100335e0
int c_MANM_Animation::Parse(void *p)
{
    unsigned char *src = (unsigned char *)p;
    if (!src)
        return 0;
    s_GAM_anmHdr *h = (s_GAM_anmHdr *)src;
    s_GAM_anm *a = (s_GAM_anm *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_anm));
    COM_EXCP_SetProc(0, 0x8306f8);
    int s = GAM_StrLen((char *)src + 0x20) + 0x21;
    COM_EXCP_SetProc(6, s);
    a->m_name = (char *)HeapAlloc(g_1077774c, 0, s);
    GAM_CopyMem(a->m_name, src, s);
    int pos = s;
    COM_EXCP_SetProc(0, 0x8306f9);
    COM_EXCP_SetProc(1, s);
    s = h->m_n1 * 20;
    COM_EXCP_SetProc(6, s);
    if (s) {
        a->m_keys1 = HeapAlloc(g_1077774c, 0, s);
        GAM_CopyMem(a->m_keys1, src + pos, s);
        pos += s;
    } else
        a->m_keys1 = 0;
    COM_EXCP_SetProc(0, 0x8306fa);
    COM_EXCP_SetProc(2, pos);
    s = h->m_n2 * 24;
    COM_EXCP_SetProc(6, s);
    if (s) {
        a->m_keys2 = HeapAlloc(g_1077774c, 0, s);
        GAM_CopyMem(a->m_keys2, src + pos, s);
        pos += s;
    } else
        a->m_keys2 = 0;
    COM_EXCP_SetProc(0, 0x8306fb);
    COM_EXCP_SetProc(3, pos);
    s = h->m_n3 * 20;
    COM_EXCP_SetProc(6, s);
    if (s) {
        a->m_keys3 = HeapAlloc(g_1077774c, 0, s);
        GAM_CopyMem(a->m_keys3, src + pos, s);
    } else
        a->m_keys3 = 0;
    COM_EXCP_SetProc(0, 0x8306fc);
    COM_EXCP_SetProc(4, pos);
    return AddAnm(this, a);
}

struct s_GAM_quat { float w, x, y, z; };
void GAM_QuatSlerp(s_GAM_quat *a, s_GAM_quat *b, float t, s_GAM_quat *out); // 0x100332e0

struct s_ED_key5 { int m_0; int m_t; float x, y, z; };
struct s_ED_key6 { int m_0; int m_t; float x, y, z, w; };
struct s_ED_animHdr { int _00[3]; int m_c; };
struct s_ED_anim { s_ED_animHdr *m_hdr; };

class c_ED_anims {
public:
    int FindB(unsigned int i, int t, int mode, s_ED_key6 *out); // 0x100340c0
    int SampleR(unsigned int i, int t, s_ED_key6 *out);         // 0x100343b0

    s_ED_anim **m_items;
    int _04;
    unsigned int m_num;
};

// STUB: GAME 0x100343b0 x87 order in the normalize; full logic
int c_ED_anims::SampleR(unsigned int i, int t, s_ED_key6 *out)
{
    if (i < m_num) {
        s_ED_anim *an = m_items[i];
        if (an && an->m_hdr->m_c) {
            s_ED_key6 a, b;
            int ra = FindB(i, t, 1, &a);
            int rb = FindB(i, t, 2, &b);
            if (ra) {
                if (rb) {
                    int d = b.m_t - a.m_t;
                    float f;
                    if (d)
                        f = (float)(t - a.m_t) / (float)d;
                    else
                        f = 0;
                    s_GAM_quat qa, qb, qr;
                    qa.w = a.w;
                    qa.x = a.x;
                    qa.y = a.y;
                    qa.z = a.z;
                    qb.w = b.w;
                    qb.x = b.x;
                    qb.y = b.y;
                    qb.z = b.z;
                    GAM_QuatSlerp(&qa, &qb, f, &qr);
                    float k = 1.0f / (float)sqrt(qr.z * qr.z + qr.y * qr.y + qr.x * qr.x + qr.w * qr.w);
                    qr.w *= k;
                    qr.x *= k;
                    qr.y *= k;
                    qr.z *= k;
                    out->y = qr.y;
                    out->m_0 = a.m_0;
                    out->z = qr.z;
                    out->w = qr.w;
                    out->m_t = a.m_t;
                    out->x = qr.x;
                    return 1;
                }
                *out = a;
                return 1;
            }
            if (rb) {
                *out = b;
                return 1;
            }
        }
    }
    return 0;
}

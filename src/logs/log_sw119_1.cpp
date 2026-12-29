// logs.dll: particle effects, creation and per frame update.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned long ulong;
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};

class c_Matrix {
public:
    float m[16];
    c_Matrix() {}
};

class c_POS {
public:
    int _00[3];
    c_Matrix m_mat;             // +0x0c
    int _4c[5];
    int m_refs;                 // +0x60

    c_Matrix GetMatrix(); // 0x100087b0
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

struct s_PtcKey {               // 0x58 bytes
    float m_t0;                 // +0x00
    float m_t1;                 // +0x04
    float m_inv;                // +0x08
    float m_r0;                 // +0x0c
    float m_g0;                 // +0x10
    float m_b0;                 // +0x14
    float m_a0;                 // +0x18
    float m_r1;                 // +0x1c
    float m_g1;                 // +0x20
    float m_b1;                 // +0x24
    float m_a1;                 // +0x28
    float m_size0;              // +0x2c
    float m_size1;              // +0x30
    float m_rot0;               // +0x34
    float m_rot1;               // +0x38
    c_Vector3 m_acc;            // +0x3c
    c_Vector3 m_accRnd;         // +0x48
    float m_blend;              // +0x54
};

struct s_PtcSpr {               // 0x78 bytes
    int _00[3];
    float m_t0;                 // +0x0c
    float m_t1;                 // +0x10
    float m_rate;               // +0x14
    float m_interval;           // +0x18
    float m_life;               // +0x1c
    float m_lifeRnd;            // +0x20
    float m_speed;              // +0x24
    float m_size;               // +0x28
    float m_sizeRnd;            // +0x2c
    int _30[2];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_posRnd;         // +0x44
    c_Vector3 m_vel;            // +0x50
    c_Vector3 m_velRnd;         // +0x5c
    float m_rot;                // +0x68
    unsigned char m_same;       // +0x6c
    unsigned char m_cr;         // +0x6d
    unsigned char m_cg;         // +0x6e
    unsigned char m_cb;         // +0x6f
    uint m_nKey;                // +0x70
    s_PtcKey *m_key;            // +0x74
};

struct s_PtcDef {               // 0x30 bytes
    int _00[3];
    uint m_n;                   // +0x0c
    s_PtcSpr *m_spr;            // +0x10
    float m_repeat;             // +0x14
    float m_duration;           // +0x18
    float m_radius;             // +0x1c
    float m_maxDist;            // +0x20
    int m_noVis;                // +0x24
    ulong m_sound;              // +0x28
    float m_2c;                 // +0x2c
};

struct s_PtcPart {              // 0x50 bytes
    int m_used;                 // +0x00
    float m_age;                // +0x04
    float m_life;               // +0x08
    float m_accTime;            // +0x0c
    float m_angle;              // +0x10
    float m_baseSize;           // +0x14
    float m_size;               // +0x18
    ulong m_color;              // +0x1c
    c_Vector3 m_pos;            // +0x20
    c_Vector3 m_vel;            // +0x2c
    int m_key;                  // +0x38
    c_Vector3 m_acc;            // +0x3c
    unsigned char m_cr;         // +0x48
    unsigned char m_cg;         // +0x49
    unsigned char m_cb;         // +0x4a
    unsigned char _4b;
    float m_rot;                // +0x4c
};

struct s_EFF {                  // 0x30 bytes
    ulong m_type;               // +0x00
    c_POS *m_pos;               // +0x04
    c_Vector3 m_vec;            // +0x08
    float m_scale;              // +0x14
    float m_18;                 // +0x18
    float m_time;               // +0x1c
    s_PtcPart **m_part;         // +0x20
    int *m_nPart;               // +0x24
    float *m_wait;              // +0x28
    void *m_sector;             // +0x2c
};

struct I3D_CameraProp {
    c_Vector3 m_pos;
};

extern HANDLE g_110cb9f0;
extern s_EFF g_10f9cd70[512];
extern s_PtcDef g_10fa3ce0[200];
extern I3D_CameraProp g_10ff0a10;
extern struct I3D_CameraProp g_10ff0a10;
#define g_10ff0a30 (*(float *)((char *)&g_10ff0a10 + 0x20))

int REN_sphere_visible(s_sphere *s); // 0x100e4610
void *COM_SPO_FindSectorFromPoint(c_Vector3 *p); // 0x100fe640
void *COM_SndCtrl_Create(void *p, ulong type, ulong x); // 0x10108f70
int SNDS_PlaySound(ulong id, ulong snd, void *a, ulong b, ulong c, ulong d, ulong e, ulong f); // 0x1011b280
void COM_EXCP_SetProc(ulong i, ulong v); // 0x1013c280
void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
void LOG_100debd0(s_EFF *e); // 0x100debd0

static __forceinline s_EFF *PTC_GetFree_eff()
{
    uint size1 = sizeof(s_EFF);
    char *p = (char *)g_10f9cd70;
    __asm {
        mov edi, p
        xor eax, eax
        mov ebx, size1
    next:
        add edi, ebx
        cmp [edi], eax
        jne next
        sub edi, p
        mov p, edi
    }
    uint i = (uint)p / sizeof(s_EFF);
    if (i == 511) {
        LG(2, "PTC_GetFree_eff returns NULL");
        return 0;
    }
    if (i >= 512)
        COM_message("PTC_GetFree_eff failed");
    return &g_10f9cd70[i];
}

static inline c_Vector3 MatPos(c_Matrix *m)
{
    if (!m)
        return c_Vector3(0, 0, 0);
    float k = 1.0f / m->m[15];
    return c_Vector3(m->m[12] * k, m->m[13] * k, m->m[14] * k);
}

static inline float DistSq(const c_Vector3 &a, const c_Vector3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

static inline float PtcRnd(float r)
{
    return ((float)rand() * (2.0f / 32767.0f) - 1.0f) * r;
}

// FUNCTION: LOGS 0x100df020
s_EFF *PTC_Create_Static(ulong k, float x, float y, float z, float a, float b)
{
    if (!k || k >= 200)
        return 0;
    s_PtcDef *d = &g_10fa3ce0[k];
    float dx = g_10ff0a10.m_pos.x - x;
    float dy = g_10ff0a10.m_pos.y - y;
    float dz = g_10ff0a10.m_pos.z - z;
    if ((dx * dx + dy * dy + dz * dz) * g_10ff0a30 > d->m_maxDist)
        return 0;
    s_sphere s;
    s.m_pos.x = x;
    s.m_pos.y = y;
    s.m_pos.z = z;
    if (!d->m_noVis) {
        s.m_r = d->m_radius;
        if (!REN_sphere_visible(&s))
            return 0;
    }
    s_EFF *e = PTC_GetFree_eff();
    if (!e)
        return 0;
    e->m_type = k;
    e->m_scale = a;
    e->m_time = 0;
    e->m_pos = 0;
    e->m_18 = b * d->m_2c;
    e->m_vec.x = x;
    e->m_vec.y = y;
    e->m_vec.z = z;
    e->m_sector = COM_SPO_FindSectorFromPoint(&s.m_pos);
    if (d->m_sound) {
        c_Vector3 p(x, y, z);
        SNDS_PlaySound(0, d->m_sound, COM_SndCtrl_Create(&p, 1, 0), 1, (ulong)e, 0x80000900, 0, 0);
    }
    e->m_part = (s_PtcPart **)HeapAlloc(g_110cb9f0, 0, d->m_n * 4);
    e->m_nPart = (int *)HeapAlloc(g_110cb9f0, 0, d->m_n * 4);
    e->m_wait = (float *)HeapAlloc(g_110cb9f0, 0, d->m_n * 4);
    for (uint i = 0; i < d->m_n; i++) {
        s_PtcSpr *spr = d->m_spr;
        float t = spr->m_t1 - spr->m_t0;
        if (t > spr->m_life)
            t = spr->m_life;
        int n = (int)(t * spr->m_rate) + 1;
        if (n < 3)
            n = 3;
        e->m_nPart[i] = n;
        e->m_part[i] = (s_PtcPart *)HeapAlloc(g_110cb9f0, 0, n * sizeof(s_PtcPart));
        memset(e->m_part[i], 0, n * sizeof(s_PtcPart));
        e->m_wait[i] = 0;
    }
    return e;
}

static __forceinline c_Vector3 PtcMatPos(c_Matrix *m)
{
    c_Vector3 r;
    if (!m) {
        memset(&r, 0, sizeof(r));
        return r;
    }
    float k = 1.0f / m->m[15];
    r.x = m->m[12] * k;
    r.y = m->m[13] * k;
    r.z = m->m[14] * k;
    return r;
}

// FUNCTION: LOGS 0x100df2c0
s_EFF *PTC_Create(ulong k, c_POS *p, float a, float b)
{
    if (!k || k >= 200)
        return 0;
    s_EFF *e = PTC_GetFree_eff();
    if (!e)
        return 0;
    s_PtcDef *d = &g_10fa3ce0[k];
    p->GetMatrix();
    c_Vector3 pos = PtcMatPos(&p->m_mat);
    c_Vector3 v = pos;
    if (DistSq(g_10ff0a10.m_pos, pos) * g_10ff0a30 > (float)(a * a) * d->m_maxDist)
        return 0;
    if (!d->m_noVis) {
        s_sphere s;
        s.m_pos = pos;
        s.m_r = d->m_radius;
        if (!REN_sphere_visible(&s))
            return 0;
    }
    e->m_type = k;
    e->m_time = 0;
    e->m_scale = a;
    e->m_18 = b * d->m_2c;
    if (p)
        p->m_refs++;
    e->m_pos = p;
    e->m_vec.x = 0;
    e->m_vec.y = 0;
    e->m_vec.z = 0;
    e->m_sector = COM_SPO_FindSectorFromPoint(&v);
    if (d->m_sound)
        SNDS_PlaySound(0, d->m_sound, COM_SndCtrl_Create(&v, 1, 0), 1, (ulong)e, 0x80000900, 0, 0);
    e->m_part = (s_PtcPart **)HeapAlloc(g_110cb9f0, 0, d->m_n * 4);
    e->m_nPart = (int *)HeapAlloc(g_110cb9f0, 0, d->m_n * 4);
    e->m_wait = (float *)HeapAlloc(g_110cb9f0, 0, d->m_n * 4);
    for (uint i = 0; i < d->m_n; i++) {
        s_PtcSpr *spr = d->m_spr;
        float t = spr->m_t1 - spr->m_t0;
        if (t > spr->m_life)
            t = spr->m_life;
        int n = (int)(t * spr->m_rate) + 1;
        if (n < 1)
            n = 1;
        e->m_nPart[i] = n;
        e->m_part[i] = (s_PtcPart *)HeapAlloc(g_110cb9f0, 0, n * sizeof(s_PtcPart));
        memset(e->m_part[i], 0, n * sizeof(s_PtcPart));
        e->m_wait[i] = 0;
    }
    return e;
}

// STUB: LOGS 0x100df800 asm free slot search written; registers differ
void PTC_DoTick(float dt)
{
    for (uint i = 0; i < 512; i++) {
        s_EFF *e = &g_10f9cd70[i];
        if (!e->m_type)
            continue;
        COM_EXCP_SetProc(0, 0x1644640);
        COM_EXCP_SetProc(1, i);
        s_PtcDef *d = &g_10fa3ce0[e->m_type];
        COM_EXCP_SetProc(0, 0x1644640);
        COM_EXCP_SetProc(2, e->m_type);
        int alive = 0;
        for (uint j = 0; j < d->m_n; j++) {
            uint nPart = e->m_nPart[j];
            s_PtcPart *part = e->m_part[j];
            s_PtcSpr *spr = &d->m_spr[j];
            int emit = 1;
            if (e->m_time < spr->m_t0 || !(e->m_time < spr->m_t1))
                emit = 0;
            float step = dt * spr->m_speed * e->m_18;
            s_PtcPart *p = part;
            for (uint n = 0; n < nPart; n++, p++) {
                if (!p->m_used)
                    continue;
                p->m_age += step;
                if (!(p->m_age < p->m_life)) {
                    p->m_used = 0;
                    continue;
                }
                s_PtcKey *key = spr->m_key;
                uint nKey = spr->m_nKey;
                uint k;
                alive = 1;
                for (k = 0; k < nKey; k++, key++) {
                    if (!(p->m_age < key->m_t0) && p->m_age < key->m_t1)
                        break;
                }
                if (k == nKey)
                    continue;
                p->m_accTime -= step;
                if (p->m_accTime < 0) {
                    p->m_accTime += 0.05f;
                    if (p->m_key != (int)k) {
                        p->m_key = k;
                        p->m_acc.x = PtcRnd(key->m_accRnd.x) + key->m_acc.x;
                        p->m_acc.y = PtcRnd(key->m_accRnd.y) + key->m_acc.y;
                        p->m_acc.z = PtcRnd(key->m_accRnd.z) + key->m_acc.z;
                        float s = e->m_scale;
                        p->m_acc.x = s * p->m_acc.x;
                        p->m_acc.y = s * p->m_acc.y;
                        p->m_acc.z = s * p->m_acc.z;
                    }
                    float f = key->m_blend;
                    float g = 1.0f - f;
                    p->m_vel.x = g * p->m_vel.x + f * p->m_acc.x;
                    p->m_vel.y = g * p->m_vel.y + f * p->m_acc.y;
                    p->m_vel.z = g * p->m_vel.z + f * p->m_acc.z;
                }
                p->m_pos.x = step * p->m_vel.x + p->m_pos.x;
                p->m_pos.y = step * p->m_vel.y + p->m_pos.y;
                p->m_pos.z = step * p->m_vel.z + p->m_pos.z;
                float frac = (p->m_age - key->m_t0) * key->m_inv;
                float inv = 1.0f - frac;
                p->m_angle = (float)fmod((frac * key->m_rot1 + inv * key->m_rot0 + p->m_rot) * step + p->m_angle, 6.2831854820251465);
                if (p->m_angle < 0)
                    p->m_angle += 6.2831855f;
                p->m_size = (frac * key->m_size1 + inv * key->m_size0) * p->m_baseSize;
                int r = (int)(frac * key->m_r1 + inv * key->m_r0 + (int)p->m_cr);
                int a = (int)(frac * key->m_a1 + inv * key->m_a0);
                int gr = (int)(frac * key->m_g1 + inv * key->m_g0 + (int)p->m_cg);
                int bl = (int)(frac * key->m_b1 + inv * key->m_b0 + (int)p->m_cb);
                p->m_color = (((r + a * 0x100) * 0x100 + gr) * 0x100) + bl;
            }
            if (!emit)
                continue;
            if (e->m_wait[j] <= 0) {
                uint lim = nPart * sizeof(s_PtcPart) - sizeof(s_PtcPart);
                do {
                    e->m_wait[j] += spr->m_interval;
                    s_PtcPart *first = e->m_part[j];
                    uint step = sizeof(s_PtcPart);
                    s_PtcPart *q;
                    __asm {
                        mov edi, first
                        mov ebx, step
                        sub edi, ebx
                        xor eax, eax
                    next:
                        add edi, ebx
                        cmp [edi], eax
                        jne next
                        mov q, edi
                        sub edi, first
                        mov first, edi
                    }
                    if ((uint)first < lim && q) {
                        q->m_used = 1;
                        alive = 1;
                        if (!e->m_pos) {
                            q->m_pos.x = (PtcRnd(spr->m_posRnd.x) + spr->m_pos.x) * e->m_scale + e->m_vec.x;
                            q->m_pos.y = (PtcRnd(spr->m_posRnd.y) + spr->m_pos.y) * e->m_scale + e->m_vec.y;
                            q->m_pos.z = (PtcRnd(spr->m_posRnd.z) + spr->m_pos.z) * e->m_scale + e->m_vec.z;
                        } else {
                            q->m_pos.x = PtcRnd(spr->m_posRnd.x) + spr->m_pos.x;
                            q->m_pos.y = PtcRnd(spr->m_posRnd.y) + spr->m_pos.y;
                            q->m_pos.z = PtcRnd(spr->m_posRnd.z) + spr->m_pos.z;
                        }
                        q->m_vel.x = PtcRnd(spr->m_velRnd.x) + spr->m_vel.x;
                        q->m_vel.y = PtcRnd(spr->m_velRnd.y) + spr->m_vel.y;
                        q->m_vel.z = PtcRnd(spr->m_velRnd.z) + spr->m_vel.z;
                        float life = PtcRnd(spr->m_lifeRnd) + spr->m_life;
                        q->m_accTime = 0;
                        q->m_age = 0;
                        q->m_key = -1;
                        q->m_life = life;
                        q->m_angle = 0;
                        q->m_cr = spr->m_cr ? (unsigned char)(rand() % spr->m_cr) : 0;
                        if (spr->m_same) {
                            q->m_cg = q->m_cb = q->m_cr;
                        } else {
                            q->m_cg = spr->m_cg ? (unsigned char)(rand() % spr->m_cg) : 0;
                            q->m_cb = spr->m_cb ? (unsigned char)(rand() % spr->m_cb) : 0;
                        }
                        if (spr->m_rot == 0.0f)
                            q->m_rot = 0;
                        else
                            q->m_rot = PtcRnd(spr->m_rot);
                        q->m_baseSize = spr->m_size;
                        if (spr->m_sizeRnd > 0)
                            q->m_baseSize = PtcRnd(spr->m_sizeRnd) + q->m_baseSize;
                        if (*(int *)&e->m_scale != 0x3f800000) {
                            if (e->m_pos) {
                                float s = e->m_scale;
                                q->m_pos.x = s * q->m_pos.x;
                                q->m_pos.y = s * q->m_pos.y;
                                q->m_pos.z = s * q->m_pos.z;
                            }
                            float s = e->m_scale;
                            q->m_vel.x = s * q->m_vel.x;
                            q->m_vel.y = s * q->m_vel.y;
                            q->m_vel.z = s * q->m_vel.z;
                            q->m_baseSize = q->m_baseSize * e->m_scale;
                        }
                    }
                } while (e->m_wait[j] <= 0);
            }
            e->m_wait[j] -= step;
        }
        e->m_time = dt * e->m_18 + e->m_time;
        if (!alive && !(e->m_time < d->m_duration))
            LOG_100debd0(e);
        COM_EXCP_SetProc(0, 0x16446a3);
    }
}

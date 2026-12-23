// logs.dll: sneak (stealth collision body) exports and the ADPCM voice decoder.
#include <windows.h>
#include <math.h>

struct c_Vector3 {
    float x, y, z;
};
struct s_sphere {
    c_Vector3 c;
    float r;
};
struct s_COL_past_info;

inline c_Vector3 LOG_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

int CALC_InterLineGlobeOpt(c_Vector3 &o, c_Vector3 &d, float len, s_sphere *s, float *t);

struct s_sneakA {
    int m_[12];
};
struct s_sneakB {
    int m_[6];
};
struct s_sneakData {
    s_sneakA a;             // +0x00
    s_sneakB b;             // +0x30
    int c;                  // +0x48
    c_Vector3 d;            // +0x4c
};

class c_COM_sneak {
public:
    char m_0;               // +0x00
    s_sphere m_sph[3];      // +0x04
    s_sneakB m_34;          // +0x34
    int _4c;
    int m_50;               // +0x50
    int _54[10];
    char m_7c;              // +0x7c
    c_Vector3 m_80;         // +0x80
    c_Vector3 m_8c;         // +0x8c

    c_COM_sneak(char *name, unsigned long *n, void *p) throw(); // 0x1010abf0
    ~c_COM_sneak();                                     // 0x1010e660
    void M_1010d390(c_Vector3 *a, float b, float c, s_COL_past_info *d); // 0x1010d390
};

extern c_COM_sneak *g_10ff7da0;

// FUNCTION: LOGS 0x1010f080
void *COM_SNEAK_Create(char *name, unsigned long *n, void *p)
{
    g_10ff7da0 = new c_COM_sneak(name, n, p);
    return g_10ff7da0;
}

// FUNCTION: LOGS 0x1010f0c0
void COM_SNEAK_Release(void *p)
{
    g_10ff7da0 = 0;
    delete (c_COM_sneak *)p;
}

// FUNCTION: LOGS 0x1010f0f0
void COM_SNEAK_Move(void *p, c_Vector3 *a, float b, float c, s_COL_past_info *d)
{
    ((c_COM_sneak *)p)->M_1010d390(a, b, c, d);
}

// FUNCTION: LOGS 0x1010f110
void COM_SNEAK_GetPos(void *p, c_Vector3 *out)
{
    *out = ((c_COM_sneak *)p)->m_sph[0].c;
}

// FUNCTION: LOGS 0x1010f130
float COM_SNEAK_GetRz(void *p)
{
    c_COM_sneak *s = (c_COM_sneak *)p;
    if (!s->m_0)
        return -3.402823466e+38f;
    c_Vector3 d = LOG_SubV(s->m_sph[1].c, s->m_sph[0].c);
    return (float)atan2(d.x, d.y);
}

// FUNCTION: LOGS 0x1010f180
void COM_SNEAK_GetSphere(void *p, unsigned long i, s_sphere *out)
{
    *out = ((c_COM_sneak *)p)->m_sph[i];
}

// FUNCTION: LOGS 0x1010f1b0
void COM_SNEAK_GetLookVector(void *p, c_Vector3 *out)
{
    c_COM_sneak *s = (c_COM_sneak *)p;
    if (s->m_7c == 1) {
        *out = s->m_8c;
        return;
    }
    *out = LOG_SubV(s->m_sph[1].c, s->m_sph[0].c);
}

// FUNCTION: LOGS 0x1010f230
void COM_SNEAK_GetData(void *p, char *data, unsigned long *size)
{
    c_COM_sneak *s = (c_COM_sneak *)p;
    s_sneakData *d = (s_sneakData *)data;
    d->a = *(s_sneakA *)s->m_sph;
    d->b = s->m_34;
    d->c = s->m_50;
    d->d = s->m_80;
    *size = sizeof(s_sneakData);
}

// FUNCTION: LOGS 0x1010f280
void COM_SNEAK_SetData(void *p, char *data, unsigned long *size)
{
    c_COM_sneak *s = (c_COM_sneak *)p;
    s_sneakData *d = (s_sneakData *)data;
    *(s_sneakA *)s->m_sph = d->a;
    s->m_34 = d->b;
    s->m_50 = d->c;
    s->m_80 = d->d;
    *size = sizeof(s_sneakData);
}

// FUNCTION: LOGS 0x1010f2d0
int COM_SNEAK_CollideLine(void *p, c_Vector3 *o, c_Vector3 *d, float len)
{
    c_COM_sneak *s = (c_COM_sneak *)p;
    for (unsigned int i = 0; i < 3; i++)
        if (CALC_InterLineGlobeOpt(*o, *d, len, &s->m_sph[i], 0))
            return 1;
    return 0;
}

extern int g_101815f4[16];
extern int g_10181634[89];

// STUB: LOGS 0x1010f320 register allocation in ADPCM decoder
int LOG_1010f320(short *outp, int *outBytes, char *in, int *inBytes, int len)
{
    if (!len) {
        *inBytes = 0;
        *outBytes = 0;
        return 1;
    }
    *inBytes = ((unsigned int)len >> 1) + 4;
    *outBytes = len * 2;
    int valpred = *(short *)in;
    int index = (unsigned char)in[2];
    signed char *inp = (signed char *)in + 4;
    int step = g_10181634[index];
    *outp++ = valpred;
    len--;
    int bufferstep = 1;
    for (; len; len--) {
        int delta;
        if (bufferstep) {
            delta = *inp & 0xf;
        } else {
            delta = (*inp++ >> 4) & 0xf;
        }
        bufferstep = !bufferstep;
        index += g_101815f4[delta];
        if (index < 0)
            index = 0;
        else if (index > 88)
            index = 88;
        int sign = delta & 8;
        delta = delta & 7;
        int vpdiff = step >> 3;
        if (delta & 4)
            vpdiff += step;
        if (delta & 2)
            vpdiff += step >> 1;
        if (delta & 1)
            vpdiff += step >> 2;
        if (sign)
            valpred -= vpdiff;
        else
            valpred += vpdiff;
        if (valpred > 32767)
            valpred = 32767;
        else if (valpred < -32768)
            valpred = -32768;
        step = g_10181634[index];
        *outp++ = valpred;
    }
    return 1;
}

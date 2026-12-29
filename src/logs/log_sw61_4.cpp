// logs.dll: loading the state of cars, ships and helicopters from a save.
#include <windows.h>

typedef unsigned long ulong;

int COM_TXT_strings_same(char *a, char *b); // 0x10138610

class c_COM_Car {
public:
    void *m_nod;                // +0x00
    char *m_name;               // +0x04

    int Is(char *name) { return COM_TXT_strings_same(m_name, name); }
    void Load(char *buf, ulong &pos); // 0x1002f940
};

class c_COM_Ship {
public:
    void *m_nod;                // +0x00
    char *m_name;               // +0x04
    int _08[3];
    int m_14;                   // +0x14
    int _18[5];
    int m_2c[7];                // +0x2c
    int _48[14];
    int m_80;                   // +0x80
    int m_84;                   // +0x84
    int _88[5];
    int m_9c[3];                // +0x9c

    int Is(char *name) { return COM_TXT_strings_same(m_name, name); }
};

class c_COM_Heli {
public:
    void *m_nod;                // +0x00
    char *m_name;               // +0x04

    int Is(char *name) { return COM_TXT_strings_same(m_name, name); }
};

extern unsigned int g_1024b134;
extern unsigned int g_1024b12c;
extern unsigned int g_1024b128;
extern c_COM_Car *g_1024b0a8[];
extern c_COM_Ship *g_1024b13c[];
extern c_COM_Heli *g_1024b1bc[];

void GAM_SAV_Get(void *p, char *buf, ulong &pos, ulong n); // 0x10055d70
void COM_message(char *fmt, ...); // 0x101383a0

static inline c_COM_Car *FindCar(char *name)
{
    for (unsigned int i = 0; i < g_1024b134; i++)
        if (g_1024b0a8[i]->Is(name))
            return g_1024b0a8[i];
    return 0;
}

static inline c_COM_Ship *FindShip(char *name)
{
    for (unsigned int i = 0; i < g_1024b12c; i++)
        if (g_1024b13c[i]->Is(name))
            return g_1024b13c[i];
    return 0;
}

static inline c_COM_Heli *FindHeli(char *name)
{
    for (unsigned int i = 0; i < g_1024b128; i++)
        if (g_1024b1bc[i]->Is(name))
            return g_1024b1bc[i];
    return 0;
}

static __forceinline int NameSame(char *a, char *b) { return COM_TXT_strings_same(a, b); }

static __forceinline c_COM_Car *FindCar2(char *name)
{
    for (unsigned int i = 0; i < g_1024b134; i++) {
        c_COM_Car *c = g_1024b0a8[i];
        if (NameSame(c->m_name, name))
            return g_1024b0a8[i];
    }
    return 0;
}

static __forceinline c_COM_Ship *FindShip2(char *name)
{
    for (unsigned int i = 0; i < g_1024b12c; i++) {
        c_COM_Ship *s = g_1024b13c[i];
        if (NameSame(s->m_name, name))
            return g_1024b13c[i];
    }
    return 0;
}

static __forceinline c_COM_Heli *FindHeli2(char *name)
{
    for (unsigned int i = 0; i < g_1024b128; i++) {
        c_COM_Heli *h = g_1024b1bc[i];
        if (NameSame(h->m_name, name))
            return g_1024b1bc[i];
    }
    return 0;
}

// FUNCTION: LOGS 0x1002fbd0
void COM_CARS_Load(char *buf, ulong &pos)
{
    ulong n, i;
    GAM_SAV_Get(&n, buf, pos, 4);
    for (i = 0; i < n; i++) {
        c_COM_Car *c = FindCar2(buf + pos + 4);
        if (!c) {
            COM_message("COM_CARS_Load() failed: car '%s' not found", buf + pos + 4);
            return;
        }
        c->Load(buf, pos);
    }
    GAM_SAV_Get(&n, buf, pos, 4);
    for (i = 0; i < n; i++) {
        c_COM_Ship *s = FindShip2(buf + pos + 4);
        if (!s) {
            COM_message("COM_CARS_Load() failed: ship '%s' not found", buf + pos + 4);
            return;
        }
        ulong len;
        GAM_SAV_Get(&len, buf, pos, 4);
        pos += len;
        GAM_SAV_Get(&s->m_14, buf, pos, 4);
        GAM_SAV_Get(s->m_2c, buf, pos, 0x1c);
        GAM_SAV_Get(&s->m_80, buf, pos, 4);
        GAM_SAV_Get(&s->m_84, buf, pos, 4);
        GAM_SAV_Get(s->m_9c, buf, pos, 0xc);
    }
    GAM_SAV_Get(&n, buf, pos, 4);
    for (i = 0; i < n; i++) {
        c_COM_Heli *h = FindHeli2(buf + pos + 4);
        if (!h) {
            COM_message("COM_CARS_Load() failed: heli '%s' not found", buf + pos + 4);
            break;
        }
        ulong len;
        GAM_SAV_Get(&len, buf, pos, 4);
        pos += len;
    }
}

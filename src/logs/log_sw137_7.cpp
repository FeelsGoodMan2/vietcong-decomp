// logs.dll: physics engine, water faces around a point.
#include <string.h>

struct c_cface;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3(); // 0x1002e430
};

// one water face with the state of the query
struct s_PHS_water {
    c_cface *m_face;            // +0x00
    c_Vector3 m_v[2];           // +0x04
    int m_1c;                   // +0x1c
    float m_20;                 // +0x20
};

// the array sits in a struct with an empty destructor, which is registered with atexit
struct s_PHS_waterArr {
    s_PHS_water v[100];
    ~s_PHS_waterArr() {}
};

extern c_cface *g_10f37b90[];

void WAT_OCT_GetFaces(c_Vector3 *pos, float r, c_cface **out, unsigned long *n); // 0x10033310

// STUB: LOGS 0x100d1cf0 prologue order around the static array guard (static address differs, emutest false alarm)
void LOG_100d1cf0(c_Vector3 *pos, float r, s_PHS_water **out, unsigned long *n)
{
    static s_PHS_waterArr water;
    unsigned long num = *n;
    WAT_OCT_GetFaces(pos, r, g_10f37b90, &num);
    *n = num;
    for (int i = 0; i < (int)*n; i++) {
        water.v[i].m_face = g_10f37b90[i];
        memset(water.v[i].m_v, 0, sizeof(water.v[i].m_v));
        water.v[i].m_1c = 0;
        water.v[i].m_20 = 1000.0f;
        out[i] = &water.v[i];
    }
}

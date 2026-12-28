// logs.dll: burning lights, key track rotation, config line reader, facial data and item iterator.
#include <windows.h>
#include <string.h>
#include <math.h>

typedef unsigned long ulong;
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;
};

#define LOG_MIN(a, b) ((a) < (b) ? (a) : (b))

struct s_BurnLight {
    float m_life;               // +0x00
    float m_age;                // +0x04
    float m_int;                // +0x08
    int _0c[3];
};

class s_BurnLights {
public:
    int _00;
    float m_timer;              // +0x04
    int _08[3];
    s_BurnLight m_l[4];         // +0x14
    void Tick(float t);
    void M_10026200(); // 0x10026200
};

// STUB: LOGS 0x100260f0 fpu spill of age and life
void s_BurnLights::Tick(float t)
{
    int flag = 0;
    for (int i = 0; i < 4; i++) {
        s_BurnLight *p = &m_l[i];
        if (p->m_life == 0.0f) {
            flag = 1;
        } else {
            p->m_life -= t;
            float age = t + p->m_age;
            p->m_age = age;
            if (p->m_life <= 0.0f) {
                p->m_life = 0;
                p->m_int = 0;
                flag = 1;
            } else {
                float x = age + age + 0.1f;
                x = LOG_MIN(1.0f, x);
                float y = p->m_life * 0.5f;
                y = LOG_MIN(1.0f, y);
                p->m_int = LOG_MIN(x, y);
            }
        }
    }
    m_timer -= t;
    if (flag && m_timer <= 0.0f) {
        m_timer = 0.5f;
        M_10026200();
    }
}

struct s_KeyPair {
    int a, b;
};

class c_Poly {
public:
    int m_n;                    // +0x00
    c_Vector3 *m_v;             // +0x04
    int _08[6];
    s_KeyPair *m_edge;          // +0x20
    void M_1004da70(int e);
};

// STUB: LOGS 0x1004da70 copy of edge end points uses other registers
void c_Poly::M_1004da70(int e)
{
    int ia = m_edge[e].a;
    int ib = m_edge[e].b;
    c_Vector3 a = m_v[ia];
    c_Vector3 b = m_v[ib];
    float ang;
    if ((float)fabs(a.x - b.x) > 0.0001f) {
        if (a.x > b.x) {
            a = m_v[ib];
            b = m_v[ia];
        }
        ang = (float)atan((b.y - a.y) / (b.x - a.x));
    } else {
        ang = 1.5707964f;
    }
    ang = -ang;
    float si = (float)sin(ang);
    float co = (float)cos(ang);
    for (int i = 0; i < m_n; i++) {
        float x = m_v[i].x;
        float y = m_v[i].y;
        m_v[i].x = co * x - si * y;
        m_v[i].y = si * x + co * y;
    }
}

static inline char LOG_GetCh(HANDLE h, char *buf, uint *pos, uint *fpos, uint size)
{
    if (*fpos >= size)
        return 0;
    if (*pos >= 0x400) {
        *pos = 0;
        DWORD n = 0;
        ReadFile(h, buf, 0x400, &n, 0);
    }
    char c = buf[(*pos)++];
    (*fpos)++;
    return c;
}

// FUNCTION: LOGS 0x1013a080
int LOG_1013a080(HANDLE h, char *buf, uint *pos, uint *fpos, uint size, char *out, uint max)
{
    uint v = max;
    char c;
    do {
        c = LOG_GetCh(h, buf, pos, fpos, size);
        if (!c)
            return 0;
    } while (c == ' ' || c == '\t' || c == '\n' || c == '\r');
    if (c) {
        if (!*pos)
            return 0;
        else {
            (*pos)--;
            uint i = 0;
            do {
                c = LOG_GetCh(h, buf, pos, fpos, size);
                if (!c) {
                    goto done;
                }
                out[i++] = c;
            } while (i < v - 1 && c != ' ' && c != '\t' && c != '\n' && c != '\r');
            if (c && i)
                i--;
        done:
            out[i] = 0;
            return 1;
        }
    }
    return 0;
}

void *BF_FileOpen(char *name, ulong mode, int flag);
ulong BF_FileRead(void *f, void *buf, ulong n);
void BF_FileClose(void *f);

class c_Tables {
public:
    int _00[3];
    uint m_0c;                  // +0x0c
    void *m_10;                 // +0x10
    uint m_14;                  // +0x14
    void *m_18;                 // +0x18
    int m_1c;                   // +0x1c
    int Load(char *name);
};

// STUB: LOGS 0x100f0900 load order of length compare and registers
int c_Tables::Load(char *name)
{
    void *f = BF_FileOpen(name, 0, 0);
    if (!f)
        return 0;
    char tmp[0x400];
    uint len = 0;
    BF_FileRead(f, &len, 1);
    BF_FileRead(f, tmp, len);
    if (len <= m_0c) {
        memset(m_10, 0, m_0c * 2);
        memcpy(m_10, tmp, len);
    }
    BF_FileRead(f, &len, 1);
    BF_FileRead(f, tmp, len);
    if (len <= m_14) {
        memset(m_18, 0, m_14 * 2);
        memcpy(m_18, tmp, len);
    }
    BF_FileRead(f, &m_1c, 4);
    BF_FileClose(f);
    return 1;
}

struct s_Item {
    unsigned char m_0;
    unsigned char m_1;
    char _02[0x166];
};

struct s_ItemList {
    uint m_n;
    s_Item *m_arr;
};

struct s_LMG_app {
    int _00[0x6c / 4];
    s_ItemList *m_6c;
    s_ItemList *m_70;
};

struct s_ItemIter {
    int m_state;                // +0x00
    uint m_idx;                 // +0x04
    uint m_flags;               // +0x08
};

extern s_LMG_app *g_10372924;

static inline s_Item *LOG_NextItem(s_ItemList *l, s_ItemIter *it)
{
    s_Item *r = 0;
    uint i;
    if (it->m_idx < l->m_n) {
        s_Item *p = &l->m_arr[it->m_idx];
        for (i = it->m_idx; i < l->m_n; i++, p++) {
            if (!(it->m_flags & 0x10)) {
                if (!(it->m_flags & 4) && (p->m_1 & 1))
                    continue;
                if ((it->m_flags & 0x20) && (p->m_1 & 1))
                    continue;
                if ((it->m_flags & 8) && !(p->m_0 & 0x10))
                    continue;
            }
            r = p;
            break;
        }
    }
    it->m_idx = i + 1;
    return r;
}

// STUB: LOGS 0x10086980 inlined list search register allocation
s_Item *LOG_10086980(s_ItemIter *it)
{
    s_Item *r = 0;
    if (!it->m_state) {
        r = LOG_NextItem(g_10372924->m_6c, it);
        if (!r) {
            it->m_idx = 0;
            if (it->m_flags & 2)
                it->m_state = 1;
        }
    }
    if (it->m_state == 1 && !r)
        r = LOG_NextItem(g_10372924->m_70, it);
    return r;
}

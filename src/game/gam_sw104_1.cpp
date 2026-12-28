// Swarm 104, part 1: grow lighting and grow type loading, scene light blend, network send flush.
#include <windows.h>
#include <string.h>
#include <math.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};
__forceinline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Scale(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
struct s_ED_mat { float m[4][4]; };
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0

__declspec(dllimport) void LMG_GetLightingInSpace(c_Vector3 *p, float *out, unsigned long f);

class c_GAM_tree {
public:
    int IsHidden();                                 // 0x100332c0
    void GetWorld(s_ED_mat *m);                     // 0x10032ee0
    c_GAM_tree *m_parent;
    int _04[2];
    s_ED_mat m_c;                                   // +0x0c
    int _4c[6];
    unsigned int m_64;                              // +0x64
};
struct s_GAM_glSub {
    c_Vector3 m_0;                                  // local position
    c_Vector3 m_c;                                  // cached world position
    float m_18;
    c_GAM_tree *m_1c;
    int m_20;                                       // 4: cache dirty
    const c_Vector3 &WorldPos()
    {
        if ((m_20 & 4) || (m_1c->m_64 & 4) || (m_1c->m_parent && m_1c->m_parent->IsHidden())) {
            s_ED_mat w;
            c_GAM_tree *t = m_1c;
            m_20 &= ~4;
            t->GetWorld(&w);
            m_c = ED_TransformPoint(&m_0, &t->m_c);
        }
        return m_c;
    }
};
struct s_GAM_glObj {
    int _00[3];
    s_GAM_glSub *m_c;
};
struct s_GAM_growObj {
    int _00[26];
    unsigned int m_68;
    s_GAM_growObj **m_6c;
    int _70[3];
    int m_7c;
    s_GAM_glObj *m_80;
};
struct s_GAM_glDirs {
    c_Vector3 v[4];
    s_GAM_glDirs()
    {
        v[0].x = 0.0f;
        v[0].y = 0.0f;
        v[0].z = -1.0f;
        v[1].z = 0.0f;
        v[2].z = 0.0f;
        v[3].z = 0.0f;
        v[1].x = (float)cos(0.0);
        v[1].y = (float)sin(0.0);
        v[2].x = (float)cos((double)2.0943952f);
        v[2].y = (float)sin((double)2.0943952f);
        v[3].x = (float)cos((double)4.1887903f);
        v[3].y = (float)sin((double)4.1887903f);
    }
    ~s_GAM_glDirs() {}
};

// STUB: GAME 0x100db690 x87 and stack slot order in the four sample points
int GAM_GrowLight(s_GAM_growObj *o, c_Vector3 *pos, float rot, float *out)
{
    static s_GAM_glDirs dirs;
    if (o->m_7c == 1 && o->m_80 && o->m_80->m_c) {
        c_Vector3 p = o->m_80->m_c->WorldPos();
        p = V_Add(p, V_Scale(dirs.v[0], o->m_80->m_c->m_18 * 0.5f));
        c_Vector3 q1 = V_Add(p, V_Scale(dirs.v[1], o->m_80->m_c->m_18 * 0.75f));
        c_Vector3 q2 = V_Add(p, V_Scale(dirs.v[2], o->m_80->m_c->m_18 * 0.75f));
        c_Vector3 q3 = V_Add(p, V_Scale(dirs.v[3], o->m_80->m_c->m_18 * 0.75f));
        float l1, l2, l3, l4;
        LMG_GetLightingInSpace(&p, &l1, 0);
        LMG_GetLightingInSpace(&q1, &l2, 0);
        LMG_GetLightingInSpace(&q2, &l3, 0);
        LMG_GetLightingInSpace(&q3, &l4, 0);
        *out = (l4 + l3 + l2 + l1) * 0.25f;
        return 0;
    }
    for (unsigned int i = 0; i < o->m_68; i++) {
        if (o->m_6c[i] && !GAM_GrowLight(o->m_6c[i], pos, rot, out))
            return 0;
    }
    return -1;
}

__declspec(dllimport) int BF_FileExist(char *name);
struct s_NOD;
class c_POS;
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long fl, void *p);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *p, c_POS *pos, unsigned long fl);
__declspec(dllimport) void BES_RenderNOD(s_NOD *n, unsigned long fl);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) int COM_question(char *fmt, ...);
extern HANDLE g_1077774c;
struct s_COM_GROW_type;

class c_GAM_GROW_type {
public:
    void Func_100dbfc0(unsigned int i);             // 0x100dbfc0
};
class c_GAM_growSet {
public:
    void Load(int id, char *buf, unsigned int *pos); // 0x100dc170
    int _00[3];
};
class c_GAM_nodSet8 {
public:
    void Clear();                                   // 0x100d5a30
    int _00[16];
};
class s_GAM_ent40c {
public:
    unsigned int Load(s_COM_GROW_type *t, char *buf, unsigned long *pos); // 0x100dbd00
    s_COM_GROW_type *m_0;
    unsigned int m_4;
    s_NOD **m_8;
    char **m_c;
    int *m_10;
    int *m_14;
    int m_18[6];
    int m_30, m_34;
    unsigned int m_38;
    c_GAM_growSet *m_3c;
};
extern unsigned int g_1071ba88;
extern s_GAM_ent40c g_106c91e8[1];

// FUNCTION: GAME 0x100dbd00
unsigned int s_GAM_ent40c::Load(s_COM_GROW_type *t, char *buf, unsigned long *pos)
{
    m_0 = t;
    m_4 = *(unsigned int *)(buf + *pos);
    *pos += 4;
    m_c = (char **)HeapAlloc(g_1077774c, 0, m_4 * 4);
    memset(m_c, 0, m_4 * 4);
    m_8 = (s_NOD **)HeapAlloc(g_1077774c, 0, m_4 * 4);
    memset(m_8, 0, m_4 * 4);
    m_10 = (int *)HeapAlloc(g_1077774c, 0, m_4 * 4);
    memset(m_10, 0, m_4 * 4);
    m_14 = (int *)HeapAlloc(g_1077774c, 0, m_4 * 4);
    memset(m_14, 0, m_4 * 4);
    for (unsigned int i = 0; i < m_4; i++) {
        unsigned int len = *(unsigned int *)(buf + *pos);
        *pos += 4;
        m_c[i] = (char *)HeapAlloc(g_1077774c, 0, len);
        memcpy(m_c[i], buf + *pos, len);
        *pos += len;
        if (!BF_FileExist(m_c[i])) {
            if (COM_question("Grow load, file not found: %s\nDo you want to generate grow.dat again?", m_c[i]))
                return 1;
            for (unsigned int k = 0; k < g_1071ba88; k++)
                ((c_GAM_nodSet8 *)g_106c91e8)[k].Clear();
            g_1071ba88 = 0;
            return 2;
        }
        s_NOD *n = BES_Load(m_c[i], 4, 0);
        m_8[i] = BES_NOD_Duplicate(n, 0, 0, 0);
        BES_RenderNOD(m_8[i], 0);
        BES_ReleaseNOD(n);
        ((c_GAM_GROW_type *)this)->Func_100dbfc0(i);
    }
    memcpy(m_18, buf + *pos, sizeof(m_18));
    *pos += 0x18;
    m_30 = *(int *)(buf + *pos);
    *pos += 4;
    m_34 = *(int *)(buf + *pos);
    *pos += 4;
    m_38 = *(unsigned int *)(buf + *pos);
    *pos += 4;
    m_3c = (c_GAM_growSet *)HeapAlloc(g_1077774c, 0, m_38 * sizeof(c_GAM_growSet));
    for (unsigned int j = 0; j < m_38; j++)
        m_3c[j].Load((int)this, buf, (unsigned int *)pos);
    return 0;
}

struct s_lig_scene_lighting;
struct s_COM_SceneLightFog;
__declspec(dllimport) void COM_REN_SetSceneLighting(s_lig_scene_lighting *l);
__declspec(dllimport) void COM_REN_SetSceneLightFog(s_COM_SceneLightFog *f);
__declspec(dllimport) unsigned long COM_InterpolateARGB(unsigned long a, unsigned long b, float wa, float wb);

struct s_GAM_fog { int m_0, m_4; };
struct s_GAM_lig {
    c_Vector3 m_0;
    c_Vector3 m_c;
    c_Vector3 m_18;
    s_GAM_fog m_24;
    unsigned long m_2c;
    float m_30, m_34, m_38, m_3c;
    unsigned long m_40;
    float m_44;
    int _48[4];
};
extern s_GAM_lig g_106a5240;

inline float V_Len(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline void V_Norm(c_Vector3 &v)
{
    float l = V_Len(v.x, v.y, v.z);
    if (l > 0.0f) {
        float r = 1.0f / l;
        v.x *= r;
        v.y *= r;
        v.z *= r;
    }
}

class c_GAM_ligs12 {
public:
    void Tick(float dt);                            // 0x100dc630
    float m_0;                                      // time
    float m_4;                                      // duration
    s_GAM_lig m_8;                                  // from
    s_GAM_lig m_60;                                 // to
};

// FUNCTION: GAME 0x100dc630
void c_GAM_ligs12::Tick(float dt)
{
    if (m_4 == 0.0f)
        return;
    m_0 += dt;
    float k;
    if (m_0 > m_4) {
        m_0 = m_4;
        m_4 = 0;
        k = 1.0f;
    } else
        k = m_0 / m_4;
    float j = 1.0f - k;
    g_106a5240.m_0.x = m_60.m_0.x * k + m_8.m_0.x * j;
    g_106a5240.m_0.y = m_60.m_0.y * k + m_8.m_0.y * j;
    g_106a5240.m_0.z = m_60.m_0.z * k + m_8.m_0.z * j;
    g_106a5240.m_18.x = m_60.m_18.x * k + m_8.m_18.x * j;
    g_106a5240.m_18.y = m_60.m_18.y * k + m_8.m_18.y * j;
    g_106a5240.m_18.z = m_60.m_18.z * k + m_8.m_18.z * j;
    g_106a5240.m_c.x = m_60.m_c.x * k + m_8.m_c.x * j;
    g_106a5240.m_c.y = m_60.m_c.y * k + m_8.m_c.y * j;
    g_106a5240.m_c.z = m_60.m_c.z * k + m_8.m_c.z * j;
    V_Norm(g_106a5240.m_c);
    if (j > 0.5f)
        g_106a5240.m_24 = m_8.m_24;
    else
        g_106a5240.m_24 = m_60.m_24;
    g_106a5240.m_30 = m_60.m_30 * k + m_8.m_30 * j;
    g_106a5240.m_34 = m_60.m_34 * k + m_8.m_34 * j;
    g_106a5240.m_2c = COM_InterpolateARGB(m_8.m_2c, m_60.m_2c, j, k);
    g_106a5240.m_38 = m_60.m_38 * k + m_8.m_38 * j;
    g_106a5240.m_3c = m_60.m_3c * k + m_8.m_3c * j;
    g_106a5240.m_44 = m_60.m_44 * k + m_8.m_44 * j;
    g_106a5240.m_40 = COM_InterpolateARGB(m_8.m_40, m_60.m_40, j, k);
    COM_REN_SetSceneLighting((s_lig_scene_lighting *)&g_106a5240);
    COM_REN_SetSceneLightFog((s_COM_SceneLightFog *)&g_106a5240.m_24);
}

__declspec(dllimport) unsigned int NET_SendMessage(void *h, void *to, unsigned long rel, void *buf, unsigned long len);
__declspec(dllimport) unsigned int NET_SendMessageToServer(void *h, void *to, unsigned long rel, void *buf, unsigned long len);
int GAM_10023a30();                                 // 0x10023a30
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0

struct s_GAM_pend {
    unsigned int m_len;
    int m_flags;                                    // 1 droppable, 2 own message, 4/8 send flags
    int _08;
    unsigned int m_ofs;
    int m_sent;
};
class c_GAM_dummyConn {
public:
    void Func_1016e190();                           // 0x1016e190
    unsigned int Send(unsigned long rel, void *p, unsigned int n)
    {
        if (m_0)
            return NET_SendMessage(m_4, m_8, rel, p, n);
        return NET_SendMessageToServer(m_4, m_8, rel, p, n);
    }
    int m_0;
    void *m_4;
    void *m_8;
    int _0c;
    char *m_10;
    int _14;
    unsigned int m_18;
    s_GAM_pend *m_1c;
    int _20;
    unsigned int m_24;
    int _28[261];
    int m_43c;
    int m_440;
    int _444[3];
    int m_450;
    void *m_454;
    unsigned int m_458;
    int m_45c;
    int _460;
    int m_464;
    unsigned int m_468;
    int _46c;
    int m_470;
    unsigned int m_474;
    int m_478;
    int m_47c;
    int _480[6];
    unsigned int m_498;
    int _49c;
    int m_4a0;
};

// STUB: GAME 0x1016e190 register allocation
void c_GAM_dummyConn::Func_1016e190()
{
    unsigned int sent = 0;
    unsigned int n = 0;
    char *start = 0;
    m_464 += m_18;
    unsigned int now = GAM_10023a30();

    if (m_47c == 2) {
        for (unsigned int j = 0; j < m_24; j++)
            if (m_1c[j].m_flags & 1)
                m_1c->m_sent = 1;                   // sic: the original always marks record 0
    }

    for (unsigned int i = 0; i < m_24; i++) {
        if (m_1c[i].m_flags & 2) {
            if (n) {
                if (!Send(0, start, n))
                    sent += n;
                n = 0;
            }

            int f = m_1c[i].m_flags;
            unsigned long rel = 1;
            if (f & 4)
                rel = 3;
            if (f & 8)
                rel |= 4;

            if (!Send(rel, m_10 + m_1c[i].m_ofs, m_1c[i].m_len))
                sent += n;
            m_1c[i].m_sent = 1;
        }

        if (!m_1c[i].m_sent) {
            if (n) {
                if (m_1c[i].m_len + n > 0x400) {
                    if (!Send(0, start, n))
                        sent += n;
                    n = 0;
                } else {
                    GAM_CopyMem(start + n, m_10 + m_1c[i].m_ofs,
                                m_1c[i].m_len);
                    goto add;
                }
            }

            start = m_10 + m_1c[i].m_ofs;
        add:
            n += m_1c[i].m_len;
        }
    }

    if (n) {
        if (!Send(0, start, n))
            sent += n;
        n = 0;
    }

    m_468 += sent;
    m_440 += sent;
    m_474 = m_468 * 1000 / (now - m_498 + 1);
    m_18 = 0;
    m_24 = 0;

    if (m_4a0) {
        m_47c = 0;
        m_45c = 0;
        m_43c = 0;
        m_464 = 0;
        m_468 = 0;
        m_470 = 0;
        m_474 = 0;
        m_450 = 0;
        m_478 = 0;
        GAM_ZeroMem(m_454, m_458 * 8);
        m_498 = GAM_10023a30();
        m_4a0 = 0;
    }
}

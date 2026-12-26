// logs.dll: COM_BURN_* burning objects (list, network buffer, colour material table).
#include <windows.h>
#include <string.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_POS_move;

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

    void Release(unsigned long *link); // 0x10008250
    void AddLink(unsigned long *link); // 0x10010880
};

extern HANDLE g_110cb9f0;

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)

void COM_message(char *fmt, ...); // 0x101383a0

struct s_NOD {
    int _00;
    c_POS *m_pos;               // +0x04
    int _08[33];
    void *m_ent;                // +0x8c
    class c_COM_BURN_obj *m_burn; // +0x90
};

class c_BurnSph {
public:
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_r;                  // +0x18
    c_POS *m_node;              // +0x1c
    unsigned long m_flags;      // +0x20

    void Release(); // 0x10026cf0
    void SetPos(float x, float y, float z) { m_pos.x = x; m_pos.y = y; m_pos.z = z; m_world = m_pos; m_flags |= 4; }
    void Set(c_Vector3 p, float r) { m_r = r; m_pos = p; m_flags |= 4; }
};

struct s_BurnMat {
    int _00[913];
    float m_time;               // +0xe44
};

struct s_BurnPoint {
    c_Vector3 m_pos;            // +0x00
    s_BurnMat *m_mat;           // +0x0c
};

struct s_BurnPart {
    int _00[7];
    void *m_1c;                 // +0x1c
    unsigned int m_n;           // +0x20
    s_BurnPoint *m_p;           // +0x24
};

class c_BurnFx {
public:
    int m_refs;                 // +0x00
    unsigned int m_n;           // +0x04
    s_BurnPart *m_part;         // +0x08

    void Release(); // 0x10024c90
};

struct s_BurnState {
    float m_time;               // +0x00
    float m_rnd;                // +0x04
    float m_08;                 // +0x08
};

struct s_BurnBlock {
    s_sphere m_s;               // +0x00
    int m_10;                   // +0x10
    int m_14;                   // +0x14
};

class c_COM_BURN_obj {
public:
    unsigned long m_flags;      // +0x00
    s_NOD *m_nod;               // +0x04
    c_BurnFx *m_fx;             // +0x08
    s_BurnState **m_state;      // +0x0c
    int _10;
    unsigned int m_nQ;          // +0x14
    void *m_q;                  // +0x18
    c_BurnSph *m_sph;           // +0x1c
    unsigned int m_nBlock;      // +0x20
    s_BurnBlock *m_block;       // +0x24

    int Init(s_NOD *nod); // 0x10020850
    void StopAll(); // 0x10020b90
    void FreeBlockers(); // 0x10020c90
    void DoTick(float t); // 0x10020cc0
    void FreeQueue(); // 0x10021680
    void NetBurn(unsigned long part, unsigned long point); // 0x100216b0
    int GetSpheres(s_sphere *s, unsigned int *n, unsigned int max); // 0x100217e0
    void Save(char *buf, unsigned long &pos); // 0x10021af0
    int Load(char *buf, unsigned long &pos); // 0x10021c50
    int IsBurning(float k); // 0x10021e90
    int GetBurning(s_sphere *s); // 0x10021f60
    void CreateBlockers(s_sphere *s, unsigned long n); // 0x10022620
    void Ignite(s_BurnPoint *p); // 0x10022740
    void PutOut(s_BurnPoint *p); // 0x100228e0
    void TryToIgnite(s_sphere *s, float *t, int flag); // 0x10022e50

    void *Ent() { return m_nod->m_ent; }
    void Free0()
    {
        if (!(m_flags & 4))
            Unlist();
        m_nod->m_burn = 0;
    }
    inline void Unlist();
    void FreeQ() { FREE(m_q); m_nQ = 0; }
    void FreeB() { m_nBlock = 0; FREE(m_block); }
    void Stop(int a)
    {
        StopAll();
        FreeQ();
        FreeB();
        m_flags &= ~1;
        if (a)
            m_flags |= 2;
        else
            m_flags &= ~2;
    }
};

struct s_BurnColor {
    unsigned int m_n;           // +0x00
    int *m_p;                   // +0x04
};

struct s_BurnRec {
    unsigned int m_a;           // +0x00
    int m_b;                    // +0x04
    int m_c;                    // +0x08
};

struct s_BurnLightState {
    int _00[24];
};

struct s_BurnLights {
    float m_0;                  // +0x00
    float m_4;                  // +0x04
    s_BurnLightState m_s;       // +0x08
    void Tick(float t); // 0x100260f0
};

extern float g_10241900;
extern unsigned int g_10244908;
extern float g_1024490c;
extern int g_10244f50;
extern int g_10244f54;
extern s_BurnColor *g_10244f58;
extern float g_10244f5c;
extern s_NOD *g_10244f60[];
extern s_BurnLights g_10245f68;
extern struct s_BurnLights g_10245f68;
#define g_10245f70 (*(s_BurnLightState *)((char *)&g_10245f68 + 0x8))
#define g_10245fd0 (*(unsigned int *)((char *)&g_10245f68 + 0x68))
#define g_10245fd4 (*(unsigned int *)((char *)&g_10245f68 + 0x6c))
#define g_10245fd8 ((c_COM_BURN_obj **)((char *)&g_10245f68 + 0x70))
extern unsigned int g_10249fd8;
extern float g_10249fdc;
extern struct s_BurnLights g_10249fe0;
#define g_1024a018 (*(unsigned int *)((char *)&g_10249fe0 + 0x38))
#define g_1024a01c ((unsigned char *)((char *)&g_10249fe0 + 0x3c))

int LOG_100a3d20(void *ent); // 0x100a3d20
s_BurnRec *LOG_10068880(char *file, char *sect, char *fmt, unsigned int *n, int a); // 0x10068880
void LOG_10068950(s_BurnRec *r); // 0x10068950

inline void ListAdd(c_COM_BURN_obj *o)
{
    if (g_1024a018 < 0x1000)
        g_10245fd8[g_1024a018++] = o;
    else
        COM_message("COM_BURN_List_Add() failed");
}

inline void ListRemove(c_COM_BURN_obj *o)
{
    for (unsigned int i = 0; i < g_1024a018; i++)
        if (g_10245fd8[i] == o) {
            g_10245fd8[i] = g_10245fd8[--g_1024a018];
            return;
        }
    COM_message("COM_BURN_List_Remove() failed");
}

// FUNCTION: LOGS 0x10020b90
void c_COM_BURN_obj::StopAll()
{
    if (!m_state)
        return;
    for (unsigned int i = 0; i < m_fx->m_n; i++) {
        for (unsigned int j = 0; j < m_fx->m_part[i].m_n; j++)
            if (m_state[i][j].m_time > 0.0f)
                PutOut(&m_fx->m_part[i].m_p[j]);
        FREE(m_state[i]);
    }
    FREE(m_state);
}

// FUNCTION: LOGS 0x10020c90
void c_COM_BURN_obj::FreeBlockers()
{
    FreeB();
}

// FUNCTION: LOGS 0x10021680
void c_COM_BURN_obj::FreeQueue()
{
    FreeQ();
}

inline float Rnd1()
{
    return rand() * (2.0f / 32767.0f) - 1.0f;
}

inline s_BurnState **NewState(c_BurnFx *fx);

#define ALLOC_STATE \
    if (!m_state) { \
        m_state = (s_BurnState **)NEW(m_fx->m_n * sizeof(s_BurnState *)); \
        for (unsigned int i = 0; i < m_fx->m_n; i++) { \
            m_state[i] = (s_BurnState *)NEW(m_fx->m_part[i].m_n * sizeof(s_BurnState)); \
            memset(m_state[i], 0, m_fx->m_part[i].m_n * sizeof(s_BurnState)); \
        } \
    }

// FUNCTION: LOGS 0x100216b0
void c_COM_BURN_obj::NetBurn(unsigned long part, unsigned long point)
{
    if (m_fx->m_n <= part || m_fx->m_part[part].m_n <= point)
        return;
    ALLOC_STATE
    m_state[part][point].m_time = m_fx->m_part[part].m_p[point].m_mat->m_time;
    m_state[part][point].m_rnd = (Rnd1() + 1.0f) * 0.2f;
    m_flags |= 1;
}

// FUNCTION: LOGS 0x10021af0
void c_COM_BURN_obj::Save(char *buf, unsigned long &pos)
{
    c_BurnFx *fx = m_fx;
    buf[pos] = (char)fx->m_n;
    pos++;
    for (unsigned int i = 0; i < fx->m_n; i++) {
        s_BurnPart *p = &fx->m_part[i];
        buf[pos] = (char)p->m_n;
        pos++;
        for (unsigned int j = 0; j < p->m_n; j++) {
            unsigned char c;
            if (m_state[i][j].m_time == 0.0f)
                c = 0;
            else if (m_state[i][j].m_time < 0.0f)
                c = 0xff;
            else
                c = (unsigned char)(m_state[i][j].m_time / p->m_p[j].m_mat->m_time * 200.0f + 1.0f);
            buf[pos] = c;
            pos++;
        }
    }
}

// FUNCTION: LOGS 0x10021c20
void COM_BURN_obj_LoadStatus_Fake(char *buf, unsigned long &pos)
{
    unsigned int n = (unsigned char)buf[pos];
    pos++;
    for (unsigned int i = 0; i < n; i++) {
        unsigned int k = (unsigned char)buf[pos];
        pos++;
        pos += k;
    }
}

// FUNCTION: LOGS 0x10021c50
int c_COM_BURN_obj::Load(char *buf, unsigned long &pos)
{
    ALLOC_STATE m_flags |= 1;
    char *v = buf;
    c_BurnFx *fx = m_fx;
    unsigned int n = (unsigned char)v[pos];
    pos++;
    if (n != fx->m_n) {
        COM_message("c_COM_BURN_obj::LoadStatus(), grids differ");
        return 0;
    }
    for (int i = 0; i < fx->m_n; i++) {
        unsigned int k;
        s_BurnPart *p = &fx->m_part[i];
        k = (unsigned char)v[pos];
        pos++;
        if (k != p->m_n) {
            COM_message("c_COM_BURN_obj::LoadStatus(), dots differ");
            return 0;
        }
        for (unsigned int j = 0; j < p->m_n; j++) {
            unsigned char c = v[pos];
            pos++;
            if (c != 0) {
                if (c != 0xff) {
                    float w = (c - 1.0f) * 0.005f;
                    m_state[i][j].m_time = w * p->m_p[j].m_mat->m_time;
                    m_state[i][j].m_08 = 0;
                    m_state[i][j].m_rnd = (Rnd1() + 1.0f) * 0.2f;
                }
                else
                    m_state[i][j].m_time = -1.0f;
            }
            else
                m_state[i][j].m_time = 0;
        }
    }
    return 1;
}

// STUB: LOGS 0x10021e90 register choice for this and flags
int c_COM_BURN_obj::IsBurning(float k)
{
    unsigned long f = m_flags;
    if (f & 2) {
        if (!(f & 1))
            return 0;
        c_BurnFx *fx = m_fx;
        unsigned int cnt = 0;
        unsigned int total = 0;
        unsigned int i;
        for (i = 0; i < fx->m_n; i++)
            total += fx->m_part[i].m_n;
        unsigned int need = (unsigned int)((1.0f - k) * total);
        need++;
        for (i = 0; i < fx->m_n; i++)
            for (unsigned int j = 0; j < fx->m_part[i].m_n; j++)
                if (m_state[i][j].m_time == 0.0f) {
                    cnt++;
                    if (cnt == need)
                        return 0;
                }
    }
    return 1;
}

// FUNCTION: LOGS 0x10022620
void c_COM_BURN_obj::CreateBlockers(s_sphere *s, unsigned long n)
{
    FreeB();
    m_nBlock = n;
    m_block = (s_BurnBlock *)NEW(n * sizeof(s_BurnBlock));
    for (unsigned int k = 0; k < m_nBlock; k++) {
        m_block[k].m_s = s[k];
        m_block[k].m_14 = 0;
        m_block[k].m_10 = 0;
    }
    if (m_flags & 1)
        for (unsigned int i = 0; i < m_fx->m_n; i++)
            for (unsigned int j = 0; j < m_fx->m_part[i].m_n; j++)
                if (m_state[i][j].m_time > 0.0f)
                    Ignite(&m_fx->m_part[i].m_p[j]);
}

// FUNCTION: LOGS 0x10024c90
void c_BurnFx::Release()
{
    if (--m_refs)
        return;
    for (unsigned int i = 0; i < m_n; i++) {
        FREE(m_part[i].m_p);
        FREE(m_part[i].m_1c);
    }
    FREE(m_part);
    c_BurnFx *t = this;
    if (t)
        HeapFree(g_110cb9f0, 0, t);
}

// FUNCTION: LOGS 0x10025170
int COM_BURNOBJ_Init(c_COM_BURN_obj *o, s_NOD *nod)
{
    return o->Init(nod);
}

// STUB: LOGS 0x10025180 register choice in the last copy
c_COM_BURN_obj *COM_BURNOBJ_Duplicate(c_COM_BURN_obj *src, s_NOD *nod)
{
    c_COM_BURN_obj *o = (c_COM_BURN_obj *)NEW(sizeof(c_COM_BURN_obj));
    memset(o, 0, sizeof(c_COM_BURN_obj));
    o->m_flags = 2;
    o->m_nod = nod;
    o->m_fx = src->m_fx;
    o->m_fx->m_refs++;
    c_BurnSph *s = (c_BurnSph *)NEW(sizeof(c_BurnSph));
    o->m_sph = s;
    c_POS *node = nod->m_pos;
    node->AddLink(&s->m_flags);
    s->m_pos.z = 0;
    s->m_pos.y = 0;
    s->m_pos.x = 0;
    s->m_node = node;
    s->m_world = s->m_pos;
    s->m_flags |= 4;
    c_BurnSph *q = src->m_sph;
    c_BurnSph *d = o->m_sph;
    d->Set(q->m_pos, q->m_r);
    ListAdd(o);
    return o;
}

// FUNCTION: LOGS 0x100259a0
void COM_BURN_List_Add(c_COM_BURN_obj *o)
{
    ListAdd(o);
}

// FUNCTION: LOGS 0x100259d0
void COM_BURN_List_Remove(c_COM_BURN_obj *o)
{
    ListRemove(o);
}

// FUNCTION: LOGS 0x10025a20
int COM_BURN_GetBurnSpheres(s_sphere *s, unsigned long *n)
{
    unsigned int k = 0;
    for (unsigned int i = 0; i < g_1024a018; i++)
        if (!g_10245fd8[i]->GetSpheres(s, &k, *n))
            return 0;
    *n = k;
    return 1;
}

// FUNCTION: LOGS 0x10025d40
void COM_BURN_List_StopAll(int a)
{
    for (unsigned int i = 0; i < g_1024a018; i++)
        g_10245fd8[i]->Stop(a);
}

// FUNCTION: LOGS 0x10025dd0
void COM_BURNOBJ_TryToIgnite(c_COM_BURN_obj *o, s_sphere *s, float *t)
{
    o->TryToIgnite(s, t, 1);
}

// FUNCTION: LOGS 0x10025df0
void COM_BURN_List_TryToIgnite(s_sphere *s, int flag)
{
    for (unsigned int i = 0; i < g_1024a018; i++)
    {
        s_NOD *n = g_10245fd8[i]->m_nod;
        if (!LOG_100a3d20(n->m_ent))
            g_10245fd8[i]->TryToIgnite(s, 0, flag);
    }
    g_10249fdc = 0;
}

inline void NetPut(unsigned char c)
{
    g_1024a01c[g_10249fd8] = c;
    g_10249fd8++;
}

// FUNCTION: LOGS 0x10025e60
void LOG_10025e60(unsigned int obj, unsigned int part, unsigned int point)
{
    if (g_10244908 == obj) {
        if (g_10245fd0 == (part & 0xff)) {
            NetPut(point);
            return;
        }
        NetPut(0xff);
        NetPut(part);
        NetPut(point);
        g_10245fd0 = part & 0xff;
        return;
    }
    if (g_10244908 != -1) {
        g_1024a01c[g_10249fd8] = 0xff;
        g_10249fd8++;
        g_1024a01c[g_10249fd8] = 0xff;
        g_10249fd8++;
    }
    if (obj > 0xffff)
        COM_message("COM_BURN_NET_Extend() error: %d", obj);
    *(unsigned short *)&g_1024a01c[g_10249fd8] = (unsigned short)obj;
    g_10249fd8 += 2;
    NetPut(part);
    NetPut(point);
    g_10244908 = obj;
}

// FUNCTION: LOGS 0x10025f30
char *COM_BURN_NET_GetLast(unsigned long *n)
{
    if (g_10244908 != -1) {
        g_1024a01c[g_10249fd8] = 0xff;
        g_10249fd8++;
        g_1024a01c[g_10249fd8] = 0xff;
        g_10249fd8++;
        *n = g_10249fd8;
        g_10249fd8 = 3;
        g_10244908 = -1;
        return (char *)g_1024a01c;
    }
    return 0;
}

// FUNCTION: LOGS 0x10025f70
void COM_BURNOBJ_NET_Burn(c_COM_BURN_obj *o, unsigned long part, unsigned long point)
{
    o->NetBurn(part, point);
}

// FUNCTION: LOGS 0x10025fa0
void COM_BURNOBJ_Save(c_COM_BURN_obj *o, char *buf, unsigned long &pos)
{
    o->Save(buf, pos);
}

inline void LoadFake(char *buf, unsigned long &pos)
{
    unsigned int n = (unsigned char)buf[pos];
    pos++;
    for (unsigned int i = 0; i < n; i++) {
        unsigned int k = (unsigned char)buf[pos];
        pos++;
        pos += k;
    }
}

// FUNCTION: LOGS 0x10025fc0
void COM_BURNOBJ_Load(c_COM_BURN_obj *o, char *buf, unsigned long &pos)
{
    unsigned long p = pos;
    if (!o->Load(buf, pos)) {
        pos = p;
        LoadFake(buf, pos);
    }
}

// FUNCTION: LOGS 0x10026000
int COM_BURNOBJ_IsBurning(c_COM_BURN_obj *o, float k)
{
    return o->IsBurning(k);
}

// FUNCTION: LOGS 0x10026010
void COM_BURNOBJ_StopBurning(c_COM_BURN_obj *o, int a)
{
    o->Stop(a);
}

// FUNCTION: LOGS 0x10026090
void COM_BURNOBJ_CreateBlockers(c_COM_BURN_obj *o, s_sphere *s, unsigned long n)
{
    o->CreateBlockers(s, n);
}

// FUNCTION: LOGS 0x100260b0
int COM_BURN_GetBurning(s_sphere *s)
{
    for (unsigned int i = 0; i < g_1024a018; i++)
        if (g_10245fd8[i]->GetBurning(s))
            return 1;
    return 0;
}

inline void BurnClear()
{
    memset(&g_10245f70, 0, sizeof(g_10245f70));
    g_10249fd8 = 3;
    g_10244908 = -1;
    for (unsigned int i = 0; i < g_10245fd4; i++)
        FREE(g_10244f58[i].m_p);
    FREE(g_10244f58);
    g_10245fd4 = 0;
}

// FUNCTION: LOGS 0x10025430
void COM_BURN_Release()
{
    BurnClear();
}

struct s_BurnColItem {
    int m_0;
    int m_4;
};

// STUB: LOGS 0x100254c0 register swap in the first loop
void COM_BURN_Init()
{
    BurnClear();
    unsigned int n;
    unsigned int max = 0;
    s_BurnRec *r = LOG_10068880("ini\\flames.txt", "FLM_flame", "iif", &n, 0);
    unsigned int k;
    for (unsigned int m = 0; m < n; m++)
        if (r[m].m_a >= max)
            max = r[m].m_a + 1;
    g_10245fd4 = max;
    g_10244f58 = (s_BurnColor *)NEW(max * sizeof(s_BurnColor));
    memset(g_10244f58, 0, max * sizeof(s_BurnColor));
    for (unsigned int i = 0; i < max; i++) {
        unsigned int c = 0;
        for (k = 0; k < n; k++)
            if (r[k].m_a == i)
                c++;
        g_10244f58[i].m_n = c;
        if (c) {
            g_10244f58[i].m_p = (int *)NEW(c * sizeof(s_BurnColItem));
            c = 0;
            for (k = 0; k < n; k++)
                if (r[k].m_a == i) {
                    ((s_BurnColItem *)g_10244f58[i].m_p)[c].m_0 = r[k].m_b;
                    ((s_BurnColItem *)g_10244f58[i].m_p)[c].m_4 = r[k].m_c;
                    c++;
                }
        }
    }
    LOG_10068950(r);
    g_10245f68.m_0 = 30.0f;
    g_10245f68.m_4 = 0;
    memset(&g_10245f68.m_s, 0, sizeof(g_10245f68.m_s));
}

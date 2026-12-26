// logs.dll: ISKE_* creation, areas, LODs and attached objects.
#include <windows.h>
#include <float.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};

class c_Matrix {
public:
    float m[16];
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c

    c_Matrix GetMatrix(); // 0x100087b0
};

struct s_NOD {
    int m_0;
    c_POS *m_pos;               // +0x04
    int _08[20];
    unsigned long m_flags;      // +0x58
};

class c_ske_bone {
public:
    void GetSphereMat(c_Matrix *out); // 0x10105970
};

class c_ISKE_COL {
public:
    int _00[3];
    c_Vector3 *m_bound;         // +0x0c
    c_ske_bone *m_bone;         // +0x10
};

struct s_robjPart {
    unsigned int m_id;          // +0x00
    int _04[4];
    unsigned long *m_flags;     // +0x14
    int _18;
};

class c_Robj {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual unsigned int GetParts(int a, int b);
    virtual void GetPart(s_robjPart *p);

    int _04[6];
    void *m_1c;                 // +0x1c
};

struct s_ISKE_obj {
    char m_area;                // +0x00
    char m_lod;                 // +0x01
    char m_c2;                  // +0x02
    char m_var;                 // +0x03
    c_Robj *m_obj;              // +0x04
};

class c_ISKE_obj_list {
public:
    unsigned int m_n;           // +0x00
    s_ISKE_obj *m_items;        // +0x04
    int m_refs;                 // +0x08

    void AddObj(c_Robj *o, char *name, int area, int var); // 0x1006aca0
};

struct s_ISKE_lod {
    unsigned int m_n;           // +0x00
    unsigned long m_force;      // +0x04
    unsigned int m_cur;         // +0x08
    float *m_dist;              // +0x0c
};

struct s_ISKE_area {
    char *m_name;
    char *m_var;
};

class c_ISKE {
public:
    void *m_skelet;             // +0x00
    unsigned long m_4;          // +0x04
    unsigned long m_8;          // +0x08
    void *m_c;                  // +0x0c
    c_Vector3 m_10;             // +0x10
    c_Vector3 m_1c;             // +0x1c
    int m_28;
    int m_2c;                   // +0x2c
    int m_30[3];
    void *m_3c;                 // +0x3c
    c_ISKE_COL *m_col;          // +0x40
    c_ISKE_obj_list *m_list;    // +0x44
    s_ISKE_area m_area[10];     // +0x48
    s_ISKE_lod *m_lod;          // +0x98
    int m_9c;
    int m_a0;                   // +0xa0
    int m_a4;
    int m_a8;                   // +0xa8
    int m_ac[2];                // +0xac
    int m_b4;
    unsigned int m_nAtt;        // +0xb8
    s_NOD *m_att[10];           // +0xbc
    void *m_attEqp[10];         // +0xe4
    int m_attFlag[10];          // +0x10c
    s_NOD *m_attPos[10];        // +0x134
    int _15c[36];
    void *m_burn[10];           // +0x1ec
    int _214[4];

    void Init(unsigned long a, unsigned long b); // 0x1006a120
    void InitLod(unsigned int n, float *dist); // 0x1006a240
    void SelectLod(c_Vector3 *eye, float k); // 0x1006a350
    void SelectObjs(); // 0x1006a5d0
    void RemAttObj(s_NOD *n, void *e); // 0x1006ad70
    void SetTransformAttObjs(int a); // 0x1006ae10
};

extern HANDLE g_110cb9f0;
extern struct s_REN_spwiz g_1018c978;
#define g_1018c984 (*(float *)((char *)&g_1018c978 + 0xc))

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
int LOG_10108450(void *s, void *e, c_Matrix *out); // 0x10108450

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)
#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

// FUNCTION: LOGS 0x1006a080
c_ISKE_obj_list *LOG_1006a080()
{
    c_ISKE_obj_list *l = (c_ISKE_obj_list *)BES_Alloc(sizeof(c_ISKE_obj_list));
    l->m_items = 0;
    l->m_n = 0;
    l->m_refs = 1;
    return l;
}

// FUNCTION: LOGS 0x1006a0b0
c_ISKE *ISKE_Create()
{
    c_ISKE *p = (c_ISKE *)BES_Alloc(sizeof(c_ISKE));
    memset(p, 0, sizeof(c_ISKE));
    p->m_4 = 0;
    p->m_8 = 0;
    p->m_c = 0;
    p->m_3c = 0;
    p->m_list = 0;
    p->m_lod = 0;
    p->m_nAtt = 0;
    memset(p->m_area, 0, sizeof(p->m_area));
    memset(&p->m_10, 0, sizeof(p->m_10));
    memset(&p->m_1c, 0, sizeof(p->m_1c));
    p->m_col = 0;
    p->m_skelet = 0;
    return p;
}

// FUNCTION: LOGS 0x1006a120
void c_ISKE::Init(unsigned long a, unsigned long b)
{
    BES_FREE(m_c);
    if (m_list) {
        c_ISKE_obj_list *l = m_list;
        if (--l->m_refs == 0) {
            BES_FREE(l->m_items);
            BES_FREE(l);
        }
        m_list = 0;
    }
    m_4 = a;
    m_8 = 0;
    m_c = BES_Alloc(a * 12);
    m_3c = BES_Alloc(b * 12);
    memset(m_3c, 0, b * 12);
    m_2c = 0;
    m_a0 = 0;
    memset(m_ac, 0, sizeof(m_ac));
    m_a8 = 0;
    memset(m_burn, 0, sizeof(m_burn));
}

// FUNCTION: LOGS 0x1006a200
void ISKE_InitAreas(c_ISKE *p, char **names)
{
    for (int i = 0; i < 10; i++)
        p->m_area[i].m_name = names[i];
}

// FUNCTION: LOGS 0x1006a220
void ISKE_InitAreasVariation(c_ISKE *p, char **names)
{
    for (int i = 0; i < 10; i++)
        p->m_area[i].m_var = names[i];
}

static inline float Sqr(float x)
{
    return x * x;
}

// FUNCTION: LOGS 0x1006a240
void c_ISKE::InitLod(unsigned int n, float *dist)
{
    char used[128];
    unsigned int i, lods;

    memset(used, 0, sizeof(used));
    for (i = 0; i < m_list->m_n; i++)
        used[m_list->m_items[i].m_lod] = 1;
    lods = 0;
    while (used[lods])
        lods++;
    for (i = lods; i < 128; i++) {
        if (used[i])
            LG(2, "Incorrect LOD found: %d  (LOD %d is not present!)", i, lods);
    }
    if (n != lods)
        LG(1, "c_ISKE::InitLod  : ilods!=lods (%d != %d)", n, lods);
    if (lods > 0) {
        m_lod = (s_ISKE_lod *)BES_Alloc(sizeof(s_ISKE_lod));
        m_lod->m_n = lods;
        m_lod->m_force = -1;
        m_lod->m_dist = (float *)BES_Alloc(lods * sizeof(float));
        for (i = 0; i < lods; i++)
            m_lod->m_dist[i] = Sqr(dist[i]);
    }
}

static inline c_Vector3 Transform(c_Vector3 *v, c_Matrix *m)
{
    if (!m)
        return *v;
    float w = 1.0f / (m->m[3] * v->x + m->m[7] * v->y + m->m[11] * v->z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v->x + m->m[4] * v->y + m->m[8] * v->z + m->m[12]) * w;
    r.y = (m->m[1] * v->x + m->m[5] * v->y + m->m[9] * v->z + m->m[13]) * w;
    r.z = (m->m[2] * v->x + m->m[6] * v->y + m->m[10] * v->z + m->m[14]) * w;
    return r;
}

static inline float Dist2(c_Vector3 a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

// STUB: LOGS 0x1006a350 complete; differs in register choice (m_lod in ecx, not edx) and x87 stores
void c_ISKE::SelectLod(c_Vector3 *eye, float k)
{
    if (!m_lod)
        return;
    if (m_lod->m_force == -1) {
        if (m_col && m_col->m_bone) {
            c_Matrix m;
            m_col->m_bone->GetSphereMat(&m);
            c_Vector3 c = Transform(m_col->m_bound, &m);
            k *= Dist2(*eye, c);
            float d2 = k * g_1018c984;
            s_ISKE_lod *l = m_lod;
            unsigned int i;
            for (i = 0; i < l->m_n; i++) {
                if (d2 < l->m_dist[i])
                    break;
            }
            if (i > 2) {
                for (i = 0; i < l->m_n; i++) {
                    if (k < l->m_dist[i]) {
                        i = l->m_n - 1;
                        break;
                    }
                }
            }
            l->m_cur = i;
        } else {
            m_lod->m_cur = 0;
        }
    } else {
        m_lod->m_cur = m_lod->m_force;
    }
}

// FUNCTION: LOGS 0x1006a530
void ISKE_SetForceLOD(c_ISKE *p, unsigned long lod)
{
    if (p->m_lod)
        p->m_lod->m_force = lod;
}

// FUNCTION: LOGS 0x1006a550
void ISKE_InitLod(c_ISKE *p, unsigned long n, float *dist)
{
    p->InitLod(n, dist);
}

// FUNCTION: LOGS 0x1006a570
unsigned long ISKE_CalculateLods(c_ISKE *p)
{
    char used[128];
    unsigned int i;

    memset(used, 0, sizeof(used));
    c_ISKE_obj_list *l = p->m_list;
    for (i = 0; i < l->m_n; i++)
        used[l->m_items[i].m_lod] = 1;
    i = 0;
    while (used[i])
        i++;
    return i;
}

// FUNCTION: LOGS 0x1006a5d0
void c_ISKE::SelectObjs()
{
    char lod;
    unsigned int i, j, n;
    int on;
    s_robjPart part;

    if (!m_list)
        return;
    if (m_lod)
        lod = (char)m_lod->m_cur;
    else
        lod = -1;
    for (i = 0; i < m_list->m_n; i++) {
        s_ISKE_obj *o = &m_list->m_items[i];
        char *name = m_area[o->m_area].m_name;
        char *var = m_area[o->m_area].m_var;
        if (name) {
            if (*name == o->m_c2 && (lod == -1 || lod == o->m_lod) && (!var || *var == o->m_var))
                on = 1;
            else
                on = 0;
        } else {
            if (o->m_lod == 0 && o->m_c2 == 0 && o->m_var == 0)
                on = 1;
            else
                on = 0;
        }
        c_Robj *r = o->m_obj;
        n = r->GetParts(0, 0);
        for (j = 0; j < n; j++) {
            part.m_id = j;
            r->GetPart(&part);
            if (on)
                *part.m_flags &= ~1;
            else
                *part.m_flags |= 1;
        }
    }
}

// FUNCTION: LOGS 0x1006aca0
void c_ISKE_obj_list::AddObj(c_Robj *o, char *name, int area, int var)
{
    if (!o->m_1c) {
        LG(2, "c_ISKE_obj_list::AddObj: obj->Robj==NULL");
        return;
    }
    s_ISKE_obj *p = (s_ISKE_obj *)BES_Alloc((m_n + 1) * sizeof(s_ISKE_obj));
    if (m_n > 0) {
        memcpy(p, m_items, m_n * sizeof(s_ISKE_obj));
        BES_FREE(m_items);
    }
    p[m_n].m_obj = o;
    p[m_n].m_area = (char)area;
    p[m_n].m_lod = name[0] - '0';
    p[m_n].m_c2 = name[1] - 'A';
    p[m_n].m_var = (char)var;
    m_items = p;
    m_n++;
}

// FUNCTION: LOGS 0x1006ad70
void c_ISKE::RemAttObj(s_NOD *n, void *e)
{
    for (unsigned int i = 0; i < m_nAtt; i++) {
        if (m_att[i] == n && m_attEqp[i] == e) {
            m_nAtt--;
            m_att[i] = m_att[m_nAtt];
            m_attEqp[i] = m_attEqp[m_nAtt];
            m_attFlag[i] = m_attFlag[m_nAtt];
            m_attPos[i] = m_attPos[m_nAtt];
            return;
        }
    }
    COM_message("c_ISKE::RemAttObjExt failed");
}

// FUNCTION: LOGS 0x1006ae10
void c_ISKE::SetTransformAttObjs(int a)
{
    c_Matrix m;

    for (unsigned int i = 0; i < m_nAtt; i++) {
        if (m_att[i]->m_flags & 0x8000)
            continue;
        if (!m_attFlag[i] && a)
            continue;
        if (!LOG_10108450(m_skelet, m_attEqp[i], &m))
            continue;
        if (!(m.m[0] > -FLT_MAX) || !(m.m[0] < FLT_MAX))
            return;
        c_POS *pos = m_att[i]->m_pos;
        pos->GetMatrix();
        pos->m_mat = m;
        pos = m_att[i]->m_pos;
        for (unsigned int j = 0; j < pos->m_nLink; j++)
            *pos->m_link[j] |= 4;
    }
}

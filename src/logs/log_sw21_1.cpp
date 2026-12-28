// logs.dll: ISKE_* exports, animated skeleton instances (attached objects, collision clusters, burn areas).
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

class c_Matrix {
public:
    float m[16];
};

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    c_Matrix m_mat;             // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
    void GetScale(c_Vector3 *out); // 0x10008670
    int IsFlag8(); // 0x10008770
    int IsFlag4(); // 0x10008790
    c_Matrix GetMatrix(); // 0x100087b0
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

inline void POS_ReleaseIn(c_POS *t, unsigned long *link)
{
    if (link) {
        unsigned int i;
        for (i = 0; i < t->m_nLink; i++)
            if (t->m_link[i] == link)
                break;
        t->m_link[i] = t->m_link[--t->m_nLink];
    }
    if (--t->m_refs == 0) {
        if (t->m_parent)
            t->m_parent->Release(&t->m_flags);
        BES_FREE(t->m_link);
        BES_FREE(t->m_68);
        BES_FREE(t->m_move);
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
}

inline c_Vector3 MulCoord(const c_Vector3 *v, const float *m)
{
    if (!m)
        return *v;
    float w = 1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v->x + m[4] * v->y + m[8] * v->z + m[12]) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13]) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14]) * w;
    return r;
}

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    c_POS *m_08;                // +0x08
    int _0c[19];
    unsigned long m_flags;      // +0x58
};

struct s_SKE_boneInfo {
    int _00[2];
    char *m_name;               // +0x08
    int m_id;                   // +0x0c
};

class c_ske_bone {
public:
    int m_0;
    s_SKE_boneInfo *m_info;     // +0x04

    void GetSphereMat(c_Matrix *out); // 0x10105970
    void SetGlobalRotation(float x, float y, float z, float w); // 0x10105940
};

struct s_SKE_skelet_Set {
    int m_0;
    void *m_stream;             // +0x04
    int m_8;                    // +0x08
    int *m_c;                   // +0x0c
    int *m_10;                  // +0x10
    int m_14;                   // +0x14
    int m_18;                   // +0x18
    int m_1c;                   // +0x1c
    c_Vector3 m_20;             // +0x20
    void *m_2c;                 // +0x2c
    float m_30;                 // +0x30
};

class c_ske_skelet {
public:
    int _00[7];
    c_ske_bone **m_bone;        // +0x1c

    void Set(s_SKE_skelet_Set *s); // 0x10107130
};

class c_ske_stream {
public:
    void GetHipsPosition(unsigned long t, c_Vector3 *out); // 0x10107860
};

struct s_COL_input {
    unsigned int m_n;           // +0x00
    s_sphere *m_sph;            // +0x04
    int *m_flag;                // +0x08
    c_ske_bone *m_bone;         // +0x0c
};

struct s_COL_ray {
    c_Vector3 *m_from;          // +0x00
    c_Vector3 *m_dir;           // +0x04
    c_Vector3 *m_ndir;          // +0x08
    float m_len;                // +0x0c
    float *m_dist;              // +0x10
    char m_part;                // +0x14
};

class c_ISKE_COL_cluster {
public:
    unsigned int m_n;           // +0x00
    s_sphere *m_sph;            // +0x04
    int *m_part;                // +0x08
    c_ske_bone *m_bone;         // +0x0c
    s_sphere *m_bound;          // +0x10

    void Fill(s_COL_input *in); // 0x1006c290
    int Collide(s_COL_ray *r); // 0x1006c020
};

struct s_ISKE_COL_info;

class c_ISKE_COL {
public:
    unsigned int m_max;         // +0x00
    unsigned int m_n;           // +0x04
    c_ISKE_COL_cluster *m_cl;   // +0x08
    s_sphere *m_bound;          // +0x0c
    c_ske_bone *m_bone;         // +0x10
    int m_14;                   // +0x14

    void AddCluster(s_COL_input *in); // 0x1006b860
    int GetBound(s_sphere *out); // 0x1006ba00
    int LineCollide(c_Vector3 *from, c_Vector3 *dir, float *dist, char *part); // 0x1006bb00
    int LineCollideThru(s_ISKE_COL_info *info); // 0x1006bd50
};

struct s_BURN_item {
    int m_0, m_4, m_8;
    c_POS *m_pos;               // +0x0c
};

struct s_BURN_area {
    int m_0, m_4;
    unsigned int m_n;           // +0x08
    s_BURN_item *m_item;        // +0x0c
};

class c_SPO_Walker;

class c_ISKE {
public:
    c_ske_skelet *m_skelet;     // +0x00
    int m_4;
    void *m_stream;             // +0x08
    int m_c;                    // +0x0c
    int m_10[3];                // +0x10
    int m_1c[4];                // +0x1c
    int m_2c;                   // +0x2c
    c_Vector3 m_30;             // +0x30
    int m_3c;                   // +0x3c
    c_ISKE_COL *m_col;          // +0x40
    int _44[23];
    void *m_dth;                // +0xa0
    int _a4[5];
    unsigned int m_nAtt;        // +0xb8
    s_NOD *m_att[10];           // +0xbc
    void *m_attEqp[10];         // +0xe4
    int m_attFlag[10];          // +0x10c
    s_NOD *m_attPos[10];        // +0x134
    int _15c[36];
    s_BURN_area *m_burn[10];    // +0x1ec

    void Init(unsigned long a, unsigned long b); // 0x1006a120
    void ReleaseAttObjs(int a); // 0x1006a6e0
    void RemAttObj(s_NOD *n, void *e); // 0x1006ad70
    void SetTransformAttObjs(int a); // 0x1006ae10
    void RenderAttObjs(unsigned long flags, int all); // 0x1006af00
    void BurnInitArea(unsigned long a, float b); // 0x1006b060
    void DoTick(float a, int b); // 0x1006cd30
};

int SKE_EQP_IsOnHead(void *e); // 0x10108430
c_Vector3 *LOG_10108450(c_ske_skelet *s, void *e, c_Matrix *out); // 0x10108450
void BES_NOD_SetObjsAlpha(s_NOD *n, unsigned char a); // 0x10016560
void BES_NOD_SetI3DobjFlags(s_NOD *n, unsigned long f); // 0x10017f50
void REN_RenderNOD(s_NOD *n, unsigned long f); // 0x100e6a30
void SKE_DTH_Release(void *p); // 0x1005bce0
void *SKE_DTH_Init(c_ISKE *s); // 0x1005bc60
int LOG_10027c00(c_Vector3 *from, c_Vector3 *ndir, float len, s_sphere *s, float *dist); // 0x10027c00
int LOG_10027eb0(c_Vector3 *from, c_Vector3 *dir, s_sphere *s, float *dist); // 0x10027eb0
void Calculate_BSphere_spheres(s_sphere *s, unsigned long n, unsigned long iter, s_sphere *out); // 0x10027690
int REN_sphere_visible(s_sphere *s); // 0x100e4610
c_ske_bone *LOG_10107f10(c_ske_bone *b, c_ske_skelet *s); // 0x10107f10
void LOG_100ffc00(s_NOD *n, c_SPO_Walker *w); // 0x100ffc00
void COM_EXCP_SetProc(unsigned long i, unsigned long v); // 0x1013c280

// FUNCTION: LOGS 0x1006af00
void c_ISKE::RenderAttObjs(unsigned long flags, int all)
{
    c_POS *p;
    c_Matrix m;
    for (int i = 0; i < m_nAtt; i++) {
        if (!(m_att[i]->m_flags & 0x8000)) {
            if (all && SKE_EQP_IsOnHead(m_attEqp[i]))
                continue;
            if (m_attPos[i]) {
                c_POS *q = m_attPos[i]->m_08;
                m = q->GetMatrix();
                float v = ((float *)m_attPos[i])[0] / ((float *)m_attPos[i])[1] * 255.0f;
                BES_NOD_SetObjsAlpha(m_att[i], (unsigned char)(v));
            }
            else {
                if (!LOG_10108450(m_skelet, m_attEqp[i], &m))
                    continue;
                if (m.m[0] <= -3.402823466e+38f || m.m[0] >= 3.402823466e+38f)
                    break;
            }
            p = m_att[i]->m_pos;
            p->GetMatrix();
            p->m_mat = m;
            p = m_att[i]->m_pos;
            for (unsigned int j = 0; j < p->m_nLink; j++)
                *p->m_link[j] |= 4;
            REN_RenderNOD(m_att[i], flags);
        }
        continue;
    }
}

// FUNCTION: LOGS 0x1006b660
void ISKE_Init(c_ISKE *s, unsigned long a, unsigned long b)
{
    s->Init(a, b);
}

// FUNCTION: LOGS 0x1006b690
void ISKE_ReleaseAttObjs(c_ISKE *s, int a)
{
    s->ReleaseAttObjs(a);
}

// FUNCTION: LOGS 0x1006b6b0
void ISKE_AddAttObjExt(c_ISKE *s, s_NOD *n, void *eqp, int flag)
{
    if (s->m_nAtt == 10) {
        COM_message("c_ISKE::AddAttObj - failed");
        return;
    }
    BES_NOD_SetI3DobjFlags(n, 0x400);
    s->m_att[s->m_nAtt] = n;
    s->m_attEqp[s->m_nAtt] = eqp;
    s->m_attFlag[s->m_nAtt] = flag;
    s->m_attPos[s->m_nAtt] = 0;
    s->m_nAtt++;
}

// FUNCTION: LOGS 0x1006b730
void ISKE_RemAttObjExt(c_ISKE *s, s_NOD *n, void *eqp)
{
    s->RemAttObj(n, eqp);
}

// FUNCTION: LOGS 0x1006b750
void ISKE_DTH_Init(c_ISKE *s, int keep)
{
    if (keep && s->m_dth)
        return;
    if (s->m_dth) {
        SKE_DTH_Release(s->m_dth);
        s->m_dth = 0;
    }
    s->m_dth = SKE_DTH_Init(s);
}

// FUNCTION: LOGS 0x1006b7a0
void ISKE_DTH_Release(c_ISKE *s)
{
    if (s->m_dth) {
        SKE_DTH_Release(s->m_dth);
        s->m_dth = 0;
    }
}

inline c_ISKE_COL *COL_CreateIn(unsigned int n)
{
    c_ISKE_COL *c = (c_ISKE_COL *)BES_Alloc(sizeof(c_ISKE_COL));
    LG(3, "ISKE_COL_Create : %x   clusters: %d", c, n);
    c->m_max = n;
    c->m_n = 0;
    c->m_bound = 0;
    c->m_bone = 0;
    c->m_14 = 1;
    if (n > 0) {
        c->m_cl = (c_ISKE_COL_cluster *)BES_Alloc(n * sizeof(c_ISKE_COL_cluster));
        memset(c->m_cl, 0, n * sizeof(c_ISKE_COL_cluster));
    } else {
        c->m_cl = 0;
        LG(2, "ICOL_SKE_Create(): clusters==0");
    }
    return c;
}

// FUNCTION: LOGS 0x1006b7d0
c_ISKE_COL *LOG_1006b7d0(unsigned int n)
{
    return COL_CreateIn(n);
}

// FUNCTION: LOGS 0x1006b860
void c_ISKE_COL::AddCluster(s_COL_input *in)
{
    LG(4, "AddCluster : %x   spheres: %d  bone_id: %d   %s", this, in->m_n, in->m_bone->m_info->m_id,
       in->m_bone->m_info->m_name);
    char tag[8];
    tag[4] = 0;
    int found = -1;
    for (unsigned int i = 0; i < in->m_n; i++) {
        *(int *)tag = in->m_flag[i];
        if (!strcmp(tag, "BND") || !strcmp(tag, "BND ")) {
            if (m_bound) {
                LG(2, "Multiple Bound sphere found: (flags: 'BND')");
            } else {
                m_bound = (s_sphere *)BES_Alloc(sizeof(s_sphere));
                *m_bound = in->m_sph[i];
                m_bone = in->m_bone;
                found = i;
            }
        }
    }
    if (found != -1) {
        in->m_n--;
        for (unsigned int k = found; k < in->m_n; k++) {
            in->m_sph[k] = in->m_sph[k + 1];
            in->m_flag[k] = in->m_flag[k + 1];
        }
    }
    m_cl[m_n].Fill(in);
    m_n++;
}

// FUNCTION: LOGS 0x1006ba00
int c_ISKE_COL::GetBound(s_sphere *out)
{
    if (m_bound) {
        c_Matrix m;
        m_bone->GetSphereMat(&m);
        out->m_pos = MulCoord(&m_bound->m_pos, m.m);
        out->m_r = m_bound->m_r;
        return 1;
    }
    return 0;
}

inline float VDotV(c_Vector3 a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline c_Vector3 VScale(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

// FUNCTION: LOGS 0x1006bb00
int c_ISKE_COL::LineCollide(c_Vector3 *from, c_Vector3 *dir, float *dist, char *part)
{
    s_COL_ray r;
    float d;
    c_Vector3 nd;
    float len = (float)sqrt(VDotV(*dir, *dir));
    nd = VScale(*dir, 1.0f / len);
    r.m_from = from;
    r.m_dir = dir;
    r.m_ndir = &nd;
    r.m_len = len;
    r.m_dist = &d;
    if (m_bound) {
        c_Matrix m;
        m_bone->GetSphereMat(&m);
        s_sphere s;
        s_sphere *b = m_bound;
        s.m_pos = MulCoord(&b->m_pos, m.m);
        s.m_r = b->m_r;
        if (!LOG_10027c00(r.m_from, r.m_ndir, r.m_len, &s, 0))
            return 0;
    }
    *dist = 3.402823466e+38f;
    for (unsigned int i = 0; i < m_max; i++) {
        s_COL_ray *q = &r;
        if (m_cl[i].Collide(q) && d < *dist) {
            *dist = d;
            if (part)
                *part = r.m_part;
        }
    }
    if (*dist <= 1.0f)
        return 1;
    return 0;
}

// STUB: LOGS 0x1006c020 zero of the loop index is shared too early
int c_ISKE_COL_cluster::Collide(s_COL_ray *r)
{
    *r->m_dist = 3.402823466e+38f;
    c_Matrix m;
        m_bone->GetSphereMat(&m);
    s_sphere s;
    if (m_bound) {
        s_sphere *b = m_bound;
        s.m_pos = MulCoord(&b->m_pos, m.m);
        s.m_r = b->m_r;
        if (!LOG_10027c00(r->m_from, r->m_ndir, r->m_len, &s, NULL))
            return 0;
    }
    float d;
    unsigned int i = 0;
    if (m_n > 0) for (; i < m_n; i++) {
        s.m_pos = MulCoord(&m_sph[i].m_pos, m.m);
        s.m_r = m_sph[i].m_r;
        if (LOG_10027eb0(r->m_from, r->m_dir, &s, &d) && d < *r->m_dist) {
            *r->m_dist = d;
            r->m_part = m_part[i];
        }
    }
    if (*r->m_dist <= 1.0f)
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x1006c290
void c_ISKE_COL_cluster::Fill(s_COL_input *in)
{
    m_n = in->m_n;
    m_sph = (s_sphere *)HeapAlloc(g_110cb9f0, 0, in->m_n * sizeof(s_sphere));
    m_part = (int *)HeapAlloc(g_110cb9f0, 0, in->m_n * 4);
    memcpy(m_sph, in->m_sph, m_n * sizeof(s_sphere));
    char *f = (char *)in->m_flag;
    for (unsigned int i = 0; i < m_n; i++) {
        char c;
        if (*f == '#') {
            c = f[1] - 'A';
        } else {
            char tag[8];
            *(int *)tag = *(int *)f;
            tag[4] = 0;
            LG(1, "c_ISKE_COL_cluster::Fill: Unknown flag: %s", tag);
            c = 15;
        }
        m_part[i] = c;
        f += 4;
    }
    m_bone = in->m_bone;
    if (m_n > 1) {
        m_bound = (s_sphere *)BES_Alloc(sizeof(s_sphere));
        Calculate_BSphere_spheres(m_sph, m_n, 10, m_bound);
    }
}

// FUNCTION: LOGS 0x1006c380
int ISKE_COL_LineCollide(c_ISKE_COL *c, c_Vector3 *from, c_Vector3 *dir, float *dist, char *part)
{
    return c->LineCollide(from, dir, dist, part);
}

// FUNCTION: LOGS 0x1006c3a0
int ISKE_COL_LineCollideThru(c_ISKE_COL *c, s_ISKE_COL_info *info)
{
    return c->LineCollideThru(info);
}

// FUNCTION: LOGS 0x1006c3b0
int ISKE_COL_IsVisible(c_ISKE_COL *c)
{
    if (c->m_bound) {
        c_Matrix m;
        c->m_bone->GetSphereMat(&m);
        s_sphere s;
        s.m_pos = MulCoord(&c->m_bound->m_pos, m.m);
        s.m_r = c->m_bound->m_r;
        return REN_sphere_visible(&s);
    }
    return 1;
}

// FUNCTION: LOGS 0x1006c4b0
void ISKE_Skelet_Set(c_ISKE *s, float t)
{
    if (!s->m_stream) {
        LG(2, "ISKE_Skelet_Set: phases==0");
        return;
    }
    s_SKE_skelet_Set d;
    memset(&d, 0, sizeof(d));
    d.m_stream = s->m_stream;
    d.m_8 = s->m_c;
    d.m_c = s->m_10;
    d.m_10 = s->m_1c;
    d.m_14 = s->m_3c;
    d.m_1c = s->m_2c;
    d.m_20 = s->m_30;
    d.m_2c = s->m_dth;
    d.m_30 = t;
    s->m_skelet->Set(&d);
}

// FUNCTION: LOGS 0x1006c550
void ISKE_Skelet_SetGlobalRotation(c_ske_skelet *s, unsigned long bone, float x, float y, float z, float w)
{
    s->m_bone[bone]->SetGlobalRotation(x, y, z, w);
}

struct s_name15 {
    char c[15];
};

struct s_partName {
    char m_id;
    char m_name[15];
};

class c_partNames {
public:
    unsigned int m_n;
    s_partName *m_e;
    char Find(char *name, int *num); // 0x1006c580
};

// STUB: LOGS 0x1006c580 this is copied to another register
char c_partNames::Find(char *name, int *num)
{
    char b[16];
    *(s_name15 *)b = *(s_name15 *)name;
    b[14] = 0;
    b[2] = ' ';
    b[1] = ' ';
    b[0] = ' ';
    for (unsigned int i = 0; i < m_n; i++) {
        int k = 0;
        while (m_e[i].m_name[k] && b[k] == m_e[i].m_name[k])
            k++;
        if (!m_e[i].m_name[k]) {
            if (!b[k]) {
                *num = 0;
                return m_e[i].m_id;
            }
            char t[3];
            t[0] = b[k];
            t[1] = b[k + 1];
            t[2] = 0;
            *num = atoi(t);
            return m_e[i].m_id;
        }
    }
    return 15;
}

// FUNCTION: LOGS 0x1006c670
void ISKE_COL_Duplicate(c_ISKE *src, c_ISKE *dst)
{
    c_ISKE_COL *a = src->m_col;
    c_ISKE_COL *c = COL_CreateIn(a->m_max);
    dst->m_col = c;
    c->m_n = c->m_max;
    if (a->m_bound) {
        c->m_bound = (s_sphere *)BES_Alloc(sizeof(s_sphere));
        *c->m_bound = *a->m_bound;
        c->m_bone = LOG_10107f10(a->m_bone, dst->m_skelet);
        if (!c->m_bone)
            LG(1, "ISKE_COL_Duplicate : bone not found 1");
    }
    c_ISKE_COL_cluster *d = c->m_cl;
    c_ISKE_COL_cluster *s = a->m_cl;
    for (unsigned int i = 0; i < a->m_max; i++) {
        d->m_bone = LOG_10107f10(s->m_bone, dst->m_skelet);
        if (!d->m_bone)
            LG(1, "ISKE_COL_Duplicate : bone not found 2");
        if (s->m_bound) {
            d->m_bound = (s_sphere *)BES_Alloc(sizeof(s_sphere));
            *d->m_bound = *s->m_bound;
        } else {
            c->m_cl[i].m_bound = 0;
        }
        d->m_n = s->m_n;
        d->m_sph = (s_sphere *)BES_Alloc(d->m_n * sizeof(s_sphere));
        memcpy(d->m_sph, s->m_sph, d->m_n * sizeof(s_sphere));
        d->m_part = (int *)HeapAlloc(g_110cb9f0, 0, d->m_n * 4);
        memcpy(d->m_part, s->m_part, d->m_n * 4);
        d++;
        s++;
    }
}

// FUNCTION: LOGS 0x1006c890
void ISKE_BURN_InitArea(c_ISKE *s, unsigned long a, float b)
{
    s->BurnInitArea(a, b);
}

inline void BURN_Clear(c_ISKE *s, unsigned long k)
{
    if (s->m_burn[k]) {
        s_BURN_area *a = s->m_burn[k];
        for (unsigned int i = 0; i < a->m_n; i++) {
            if (a->m_item[i].m_pos) {
                POS_ReleaseIn(a->m_item[i].m_pos, 0);
                a->m_item[i].m_pos = 0;
            }
        }
        BES_FREE(a->m_item);
        if (a)
            HeapFree(g_110cb9f0, 0, a);
        s->m_burn[k] = 0;
    }
}

// FUNCTION: LOGS 0x1006c8b0
void ISKE_BURN_ClearArea(c_ISKE *s, unsigned long k)
{
    BURN_Clear(s, k);
}

// FUNCTION: LOGS 0x1006c9c0
void ISKE_BURN_ClearAll(c_ISKE *s)
{
    for (unsigned long k = 0; k < 10; k++)
        BURN_Clear(s, k);
}

// FUNCTION: LOGS 0x1006caf0
void ISKE_DoTick(c_ISKE *s, float a, int b)
{
    s->DoTick(a, b);
}

// FUNCTION: LOGS 0x1006d030
void COM_SKE_Skelet_Set(c_ske_skelet *s, s_SKE_skelet_Set *d)
{
    s->Set(d);
}

// FUNCTION: LOGS 0x1006d040
void ISKE_SetTransformAttObjs(c_ISKE *s, int a)
{
    s->SetTransformAttObjs(a);
}

// FUNCTION: LOGS 0x1006d050
void ISKE_SetWalkerAttObjs(c_ISKE *s, c_SPO_Walker *w)
{
    for (unsigned int i = 0; i < s->m_nAtt; i++)
        LOG_100ffc00(s->m_att[i], w);
    COM_EXCP_SetProc(0, 0x156d2b1f);
}

// FUNCTION: LOGS 0x1006d0a0
void COM_Stream_GetHipsPosition(c_ske_stream *s, unsigned long t, c_Vector3 *out)
{
    s->GetHipsPosition(t, out);
}

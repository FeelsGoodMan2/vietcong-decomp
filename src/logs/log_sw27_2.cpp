// logs.dll: matrix inversion (LU), matrix helpers, node lists of skeletons, burn area file, head mesh data (COM_MSHDEF_*).
#include <windows.h>
#include <string.h>
#include <math.h>

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

class c_Vector3 {
public:
    float x, y, z;
};

class c_Vector2 {
public:
    float x, y;
};

class c_Matrix {
public:
    float m[16];

    float &operator()(int i, int j) { return m[i * 4 + j]; }
    void Set(unsigned int i, unsigned int j, float v); // 0x1008e0d0
    float Get(unsigned int i, unsigned int j); // 0x1008e220
};

// FUNCTION: LOGS 0x1008e330
void LOG_1008e330(c_Matrix *m, int *idx, float *d)
{
    int i, imax, j, k;
    float big, dum, sum, temp;
    float vv[4];
    *d = 1.0f;
    for (i = 0; i < 4; i++) {
        big = 0;
        for (j = 0; j < 4; j++)
            if ((temp = (float)fabs(m->Get(i, j))) > big)
                big = temp;
        vv[i] = 1.0f / big;
    }
    for (j = 0; j < 4; j++) {
        for (i = 0; i < j; i++) {
            sum = m->Get(i, j);
            for (k = 0; k < i; k++)
                sum -= m->Get(i, k) * m->Get(k, j);
            m->Set(i, j, sum);
        }
        big = 0;
        for (i = j; i < 4; i++) {
            sum = m->Get(i, j);
            for (k = 0; k < j; k++)
                sum -= m->Get(i, k) * m->Get(k, j);
            m->Set(i, j, sum);
            if ((dum = vv[i] * (float)fabs(sum)) >= big) {
                big = dum;
                imax = i;
            }
        }
        if (j != imax) {
            for (k = 0; k < 4; k++) {
                dum = m->Get(imax, k);
                m->Set(imax, k, m->Get(j, k));
                m->Set(j, k, dum);
            }
            *d = -(*d);
            vv[imax] = vv[j];
        }
        idx[j] = imax;
        if (m->Get(j, j) == 0.0f)
            m->Set(j, j, 1e-20f);
        if (j != 3) {
            dum = 1.0f / m->Get(j, j);
            for (i = j + 1; i < 4; i++)
                m->Set(i, j, m->Get(i, j) * dum);
        }
    }
}

// FUNCTION: LOGS 0x1008e580
void LOG_1008e580(c_Matrix *m, int *idx, float *b)
{
    int i, ii = -1, ip, j;
    float sum;
    for (i = 0; i < 4; i++) {
        ip = idx[i];
        sum = b[ip];
        b[ip] = b[i];
        if (ii >= 0) {
            for (j = ii; j <= i - 1; j++)
                sum -= m->Get(i, j) * b[j];
        } else if (sum != 0.0)
            ii = i;
        b[i] = sum;
    }
    for (i = 3; i >= 0; i--) {
        sum = b[i];
        for (j = i + 1; j < 4; j++)
            sum -= m->Get(i, j) * b[j];
        b[i] = sum / m->Get(i, i);
    }
}

// FUNCTION: LOGS 0x1008e680
void LOG_1008e680(c_Matrix *m, c_Matrix *out)
{
    c_Matrix t = *m;
    int idx[4];
    float col[4];
    float d;
    LOG_1008e330(&t, idx, &d);
    for (int j = 0; j < 4; j++) {
        memset(col, 0, sizeof(col));
        col[j] = 1.0f;
        LOG_1008e580(&t, idx, col);
        for (int i = 0; i < 4; i++)
            out->Set(i, j, col[i]);
    }
}

// FUNCTION: LOGS 0x1008e730
void LOG_1008e730(float *a, float *b, float *r)
{
    r[0] = a[0] * b[0] + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
    r[1] = a[0] * b[1] + b[5] * a[1] + a[2] * b[9] + a[3] * b[13];
    r[2] = a[0] * b[2] + a[1] * b[6] + a[2] * b[10] + a[3] * b[14];
    r[3] = a[0] * b[3] + a[1] * b[7] + a[2] * b[11] + a[3] * b[15];
    r[4] = a[4] * b[0] + a[5] * b[4] + a[6] * b[8] + a[7] * b[12];
    r[5] = a[4] * b[1] + a[5] * b[5] + a[6] * b[9] + a[7] * b[13];
    r[6] = a[4] * b[2] + a[5] * b[6] + a[6] * b[10] + a[7] * b[14];
    r[7] = a[4] * b[3] + a[5] * b[7] + a[6] * b[11] + a[7] * b[15];
    r[8] = a[8] * b[0] + a[9] * b[4] + a[10] * b[8] + a[11] * b[12];
    r[9] = a[8] * b[1] + a[9] * b[5] + a[10] * b[9] + a[11] * b[13];
    r[10] = a[8] * b[2] + a[9] * b[6] + a[10] * b[10] + a[11] * b[14];
    r[11] = a[8] * b[3] + a[9] * b[7] + a[10] * b[11] + a[11] * b[15];
    r[12] = a[12] * b[0] + a[13] * b[4] + a[14] * b[8] + a[15] * b[12];
    r[13] = a[12] * b[1] + a[13] * b[5] + a[14] * b[9] + a[15] * b[13];
    r[14] = a[12] * b[2] + a[13] * b[6] + a[14] * b[10] + a[15] * b[14];
    r[15] = a[12] * b[3] + a[13] * b[7] + a[14] * b[11] + a[15] * b[15];
}

// FUNCTION: LOGS 0x1008e950
unsigned int LOG_1008e950(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned int f, int *which)
{
    if (!a)
        a = 0xffffffff;
    if (!b)
        b = 0xffffffff;
    if (!c)
        c = 0xffffffff;
    if (!d)
        d = 0xffffffff;
    if (!e)
        e = 0xffffffff;
    if (!f)
        f = 0xffffffff;
    if (a <= b && a <= c && a <= d && a <= e && a <= f) {
        if (which)
            *which = 1;
        return a;
    }
    if (b <= a && b <= c && b <= d && b <= e && b <= f) {
        if (which)
            *which = 2;
        return b;
    }
    if (c <= a && c <= b && c <= d && c <= e && c <= f) {
        if (which)
            *which = 3;
        return c;
    }
    if (d <= a && d <= b && d <= c && d <= e && d <= f) {
        if (which)
            *which = 4;
        return d;
    }
    if (e <= a && e <= b && e <= c && e <= d && e <= f) {
        if (which)
            *which = 5;
        return e;
    }
    if (f <= a && f <= b && f <= c && f <= d && f <= e) {
        if (which)
            *which = 6;
        return f;
    }
    if (which)
        *which = 0;
    return 0;
}

struct s_NOD_n {
    int _00[26];
    unsigned int m_n;           // +0x68
    s_NOD_n **m_child;          // +0x6c
};

// FUNCTION: LOGS 0x1008eaa0
s_NOD_n *LOG_1008eaa0(s_NOD_n *n, int *i)
{
    if (n) {
        if (*i == 0)
            return n;
        --*i;
        for (unsigned int k = 0; k < n->m_n; k++) {
            s_NOD_n *r = LOG_1008eaa0(n->m_child[k], i);
            if (r)
                return r;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1008eaf0
int LOG_1008eaf0(char *a, char *b)
{
    if (!a)
        return b == 0;
    if (!b)
        return 0;
    unsigned int n = strlen(a);
    if (n != strlen(b))
        return 0;
    for (unsigned int i = 0; i < n; i++) {
        if (*a != *b)
            return 0;
        a++;
        b++;
    }
    return 1;
}

struct s_sphere {
    float x, y, z, r;
};

struct s_COL_input {
    unsigned int m_n;           // +0x00
    s_sphere *m_sph;            // +0x04
    int *m_flag;                // +0x08
    class c_ske_bone *m_bone;   // +0x0c
    int m_10;                   // +0x10
};

class c_ISKE_COL {
public:
    void AddCluster(s_COL_input *in); // 0x1006b860
};

extern c_ISKE_COL *g_10efcc70;
extern float g_10177794;

// FUNCTION: LOGS 0x1008eb60
void LOG_1008eb60(int *data, class c_ske_bone *bone)
{
    s_COL_input in;
    int *p = data + 2;
    unsigned int n = *p++;
    in.m_bone = bone;
    in.m_n = n;
    in.m_sph = (s_sphere *)BES_Alloc(n * sizeof(s_sphere));
    in.m_flag = (int *)BES_Alloc(n * sizeof(int));
    for (unsigned int i = 0; i < n; i++) {
        *(int *)&in.m_sph[i].x = *++p;
        *(int *)&in.m_sph[i].y = *++p;
        *(int *)&in.m_sph[i].z = *++p;
        *(int *)&in.m_sph[i].r = *++p;
        in.m_flag[i] = *++p;
        ++p;
        if (in.m_flag[i] != ' DNB')
            in.m_sph[i].r *= g_10177794;
    }
    g_10efcc70->AddCluster(&in);
    BES_FREE(in.m_sph);
    BES_FREE(in.m_flag);
}

// FUNCTION: LOGS 0x1008ec80
void LOG_1008ec80(c_Vector3 *v, c_Vector3 *out, c_Matrix *mat)
{
    float *m = mat->m;
    float w = 1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v->x + m[4] * v->y + m[8] * v->z + m[12]) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13]) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14]) * w;
    *out = r;
}

// FUNCTION: LOGS 0x1008ed20
void LOG_1008ed20(c_Vector3 *v, c_Vector3 *out, c_Matrix *mat)
{
    float *m = mat->m;
    float w = 1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v->x + m[4] * v->y + m[8] * v->z) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z) * w;
    *out = r;
}

struct s_MSH_submesh {
    unsigned long m_id;         // +0x00
    unsigned short *m_idx;      // +0x04
    int _08;
    c_Vector3 *m_pos;           // +0x0c
    int _10[3];
    void *m_1c;                 // +0x1c
    int _20;
    c_Vector3 *m_norm;          // +0x24
    c_Vector3 *m_28;            // +0x28
    int _2c;
    unsigned long m_nVert;      // +0x30
    unsigned long *m_flags;     // +0x34
};

struct s_MSH {
    int _00[3];
    int m_index;                // +0x0c
    unsigned int m_n;           // +0x10
    s_MSH_submesh *m_sub;       // +0x14
    c_Matrix m_18;              // +0x18
};

struct s_BON;

struct s_BON_list {
    unsigned int m_n;           // +0x00
    s_BON *m_p[1];              // +0x04
};

struct s_BON {
    int m_0;
    s_MSH *m_info;              // +0x04
    unsigned char m_8;          // +0x08
    int _0c[4];
    c_Matrix m_1c;              // +0x1c
    int _5c[11];
    s_BON *m_88;                // +0x88
    s_BON_list *m_child;        // +0x8c
};

class c_ske_skelet {
public:
    unsigned long m_flags;      // +0x00
    s_BON *m_root;              // +0x04
    int _08[4];
    unsigned int m_n;           // +0x18
    s_BON **m_bone;             // +0x1c
    struct s_MSH_seams *m_20;   // +0x20
};

struct s_SKE_ctx {
    c_ske_skelet **m_0;         // +0x00
    int m_4;
    unsigned int m_n;           // +0x08
    unsigned char m_flags;      // +0x0c
};

// FUNCTION: LOGS 0x1008edc0
void LOG_1008edc0(c_ske_skelet *s, s_BON *b, s_SKE_ctx *c)
{
    if (c->m_flags & 2)
        s->m_bone[b->m_info->m_index] = b;
    else if (b->m_8) {
        s->m_bone[c->m_n] = b;
        b->m_info->m_index = c->m_n;
        c->m_n++;
    } else
        b->m_info->m_index = -1;
    if (b->m_child)
        for (unsigned int i = 0; i < b->m_child->m_n; i++)
            LOG_1008edc0(s, b->m_child->m_p[i], c);
}

void LOG_1008ee50(c_ske_skelet *s, s_BON *b, s_SKE_ctx *c);

static inline void AddRest(c_ske_skelet *s, s_BON *b, s_SKE_ctx *c)
{
    if (!(c->m_flags & 2) && b->m_info->m_index == -1) {
        s->m_bone[c->m_n] = b;
        b->m_info->m_index = c->m_n;
        c->m_n++;
    }
    if (b->m_child)
        for (unsigned int i = 0; i < b->m_child->m_n; i++)
            LOG_1008ee50(s, b->m_child->m_p[i], c);
}

// FUNCTION: LOGS 0x1008ee50
void LOG_1008ee50(c_ske_skelet *s, s_BON *b, s_SKE_ctx *c)
{
    AddRest(s, b, c);
}

// FUNCTION: LOGS 0x1008eed0
void LOG_1008eed0(s_SKE_ctx *c)
{
    c_ske_skelet *s = *c->m_0;
    if (c->m_flags & 2) {
        s->m_flags |= 1;
        c->m_n = 0x1c;
    } else if (c->m_n < 0x1c)
        c->m_n = 0x1c;
    s->m_n = c->m_n;
    s->m_bone = (s_BON **)BES_Alloc(c->m_n * 4);
    memset(s->m_bone, 0, c->m_n * 4);
    c->m_n = 0;
    LOG_1008edc0(s, s->m_root, c);
    AddRest(s, s->m_root, c);
    s_BON *b = 0;
    unsigned int i;
    for (i = 0; i < c->m_n; i++) {
        if (s->m_bone[i]) {
            b = s->m_bone[i];
            break;
        }
    }
    for (i = 0; i < c->m_n; i++)
        if (!s->m_bone[i])
            s->m_bone[i] = b;
}

class c_ske_axes {
public:
    void SetCount(int n); // 0x10106950
    void SetItem(int i, int a, int b, int c, int d, int e, int f); // 0x101069d0
};

// FUNCTION: LOGS 0x1008eff0
int LOG_1008eff0(c_ske_axes ***a, int *data)
{
    unsigned int n = *data++;
    int size = 4;
    (**a)->SetCount(n);
    for (unsigned int i = 0; i < n; i++) {
        (**a)->SetItem(i, data[0], data[1], data[2], data[3], data[4], data[5]);
        data += 6;
        size += 24;
    }
    return size;
}

struct s_MSH_data {
    int _00[6];
    void *m_18;                 // +0x18
    void *m_1c;                 // +0x1c
};

// FUNCTION: LOGS 0x1008f060
void COM_MSHDEF_XDataRelease(void *p)
{
    s_MSH_data *d = (s_MSH_data *)p;
    BES_FREE(d->m_1c);
    BES_FREE(d->m_18);
    if (d)
        operator delete(d);
}

struct s_MSH_phase {
    unsigned char m_flags;      // +0x00
    char *m_name;               // +0x04
    int m_8[2];                 // +0x08
    float m_10[2];              // +0x10
    int m_18[2];                // +0x18
    float m_20[2];              // +0x20
};

struct s_MSH_set {
    unsigned int m_n;           // +0x00
    s_MSH_phase m_p[1];         // +0x04
};

// FUNCTION: LOGS 0x1008f0b0
void COM_MSHDEF_XSetRelease(void *p)
{
    s_MSH_set *s = (s_MSH_set *)p;
    s_MSH_phase *e = s->m_p;
    for (unsigned int i = 0; i < s->m_n; i++) {
        BES_FREE(e->m_name);
        e++;
    }
    if (s)
        HeapFree(g_110cb9f0, 0, s);
}

void *BF_FileOpen(char *n, unsigned long f);
unsigned long BF_FileRead(void *f, void *b, unsigned long n);
void BF_FileClose(void *f);
unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos);

// STUB: LOGS 0x1008f3e0 register allocation (file handle in esi, two entry pointers in the original)
void *COM_MSHDEF_XLoadSet(char *name)
{
    unsigned int magic, ver, n, len;
    void *f = BF_FileOpen(name, 0x80000000);
    if (f == (void *)-1)
        return 0;
    BF_FileRead(f, &magic, 4);
    if (magic != 'TSXS') {
        BF_FileClose(f);
        return 0;
    }
    BF_FileRead(f, &ver, 4);
    if (ver > 1) {
        BF_FileClose(f);
        return 0;
    }
    BF_FileRead(f, &n, 4);
    s_MSH_set *s = (s_MSH_set *)BES_Alloc(n * sizeof(s_MSH_phase) + 4);
    s->m_n = n;
    s_MSH_phase *e = s->m_p;
    for (unsigned int i = 0; i < n; i++) {
        BF_FileRead(f, e, 4);
        BF_FileRead(f, &len, 4);
        if (len) {
            e->m_name = (char *)BES_Alloc(len + 1);
            BF_FileRead(f, e->m_name, len);
            e->m_name[len] = 0;
        } else
            e->m_name = 0;
        if (e->m_flags & 1) {
            BF_FileRead(f, &e->m_8[0], 4);
            BF_FileRead(f, &e->m_8[1], 4);
            BF_FileRead(f, &e->m_10[0], 4);
            BF_FileRead(f, &e->m_10[1], 4);
        }
        if (e->m_flags & 2) {
            BF_FileRead(f, &e->m_18[0], 4);
            BF_FileRead(f, &e->m_18[1], 4);
            BF_FileRead(f, &e->m_20[0], 4);
            BF_FileRead(f, &e->m_20[1], 4);
        }
        e++;
    }
    BF_FileClose(f);
    return s;
}

struct s_MSH_key {
    float m_t;                  // +0x00
    int m_phase;                // +0x04
};

struct s_MSH_speech {
    int m_size;                 // +0x00
    unsigned int m_n;           // +0x04
    s_MSH_key m_key[1];         // +0x08
};

extern char *g_10177798[20];

inline int FindPhase(s_MSH_set *s, char *name)
{
    for (unsigned int i = 0; i < s->m_n; i++)
        if (!strcmp(s->m_p[i].m_name, name))
            return i;
    return 0;
}

static __forceinline int PhaseByName(s_MSH_set *s, char *name)
{
    s_MSH_phase *e = s->m_p;
    for (unsigned int i = 0; i < s->m_n; e++, i++)
        if (!strcmp(e->m_name, name))
            return i;
    return 0;
}

static __forceinline int KeyPhase(s_MSH_set *s, unsigned int v)
{
    if (v >= 20)
        return 0;
    return PhaseByName(s, g_10177798[v]);
}

// FUNCTION: LOGS 0x1008f5a0
void *COM_MSHDEF_XLoadSpeech(void *set, char *name)
{
    unsigned int v, ver, len, n;
    void *f = BF_FileOpen(name, 0x80000000);
    if (!f)
        return 0;
    s_MSH_speech *s = 0;
    BF_FileRead(f, &v, 4);
    if (v == 'LTSH') {
        BF_FileRead(f, &ver, 4);
        if (ver > 2)
            goto end;
        if (ver < 2)
            goto end;
        BF_FileRead(f, &v, 4);
        if (v)
            BF_FileSeek(f, v);
        BF_FileRead(f, &len, 4);
        BF_FileRead(f, &n, 4);
        int size = n * sizeof(s_MSH_key) + 0x10;
        s = (s_MSH_speech *)BES_Alloc(size);
        memset(s, 0, size);
        s->m_size = size;
        s->m_n = n;
        s_MSH_key *k = s->m_key;
        for (unsigned int i = 0; i < n; k++, i++) {
            BF_FileRead(f, &k->m_t, 4);
            BF_FileRead(f, &v, 4);
            k->m_phase = KeyPhase((s_MSH_set *)set, v);
        }
    }
end:
    BF_FileClose(f);
    return s;
}

struct s_COM_speech_phase {
    s_MSH_speech *m_speech;     // +0x00
    float m_t;                  // +0x04
    int m_a;                    // +0x08
    int m_b;                    // +0x0c
    float m_wa;                 // +0x10
    float m_wb;                 // +0x14
};

// FUNCTION: LOGS 0x1008f780
void COM_MSHDEF_XGetSpeechPhase(s_COM_speech_phase *p)
{
    unsigned int i;
    int a, b;
    float w;
    s_MSH_speech *s = p->m_speech;
    unsigned int n = s->m_n;
    if (!n) {
        p->m_a = 0;
        p->m_b = 0;
        p->m_wb = 0;
        p->m_wa = 1.0f;
        return;
    }
    s_MSH_key *k = s->m_key;
    for (i = 0; i < n; i++) {
        if (k->m_t < p->m_t)
            k++;
        else {
            if (i == 0) {
                a = k->m_phase;
                w = 0;
                b = k[1].m_phase;
                k++;
            } else {
                k--;
                float t = k->m_t;
                a = k->m_phase;
                w = p->m_t - t;
                k++;
                w = w / (k->m_t - t);
                b = k->m_phase;
            }
            if (a != -1)
                goto found;
            break;
        }
    }
    k -= 2;
    a = k->m_phase;
    b = k[1].m_phase;
    w = 1.0f;
found:
    p->m_b = b;
    p->m_a = a;
    p->m_wa = 1.0f - w;
    p->m_wb = w;
}

struct s_MSH_seam {
    int m_bone;                 // +0x00
    int m_sub;                  // +0x04
    int m_vert;                 // +0x08
};

struct s_MSH_seams {
    unsigned int m_n;           // +0x00
    int m_d[1];                 // +0x04
};

inline int FindSub(s_MSH *m, unsigned long id)
{
    if (m)
        for (unsigned int i = 0; i < m->m_n; i++)
            if (m->m_sub[i].m_id >> 16 == id)
                return i;
    return 0;
}

// FUNCTION: LOGS 0x1008f820
void LOG_1008f820(c_ske_skelet *s)
{
    int bone;
    s_MSH *m;
    s_MSH_seam *p = (s_MSH_seam *)s->m_20->m_d;
    for (unsigned int i = 0; i < s->m_20->m_n; i++) {
        m = s->m_bone[p->m_bone]->m_info;
        p->m_sub = FindSub(m, p->m_sub);
        bone = p[1].m_bone;
        p++;
        m = s->m_bone[bone]->m_info;
        p->m_sub = FindSub(m, p->m_sub);
        p++;
    }
}

// FUNCTION: LOGS 0x10091d00
void LOG_10091d00(s_BON *b, int both)
{
    unsigned int i;
    s_MSH_submesh *m = b->m_info->m_sub;
    for (i = 0; i < b->m_info->m_n; i++) {
        if (m->m_flags && !(*m->m_flags & 1) && m->m_1c && !(*m->m_flags & 4)) {
            *m->m_flags |= 4;
            memset(m->m_norm, 0, m->m_nVert * sizeof(c_Vector3));
            if (both)
                memset(m->m_28, 0, m->m_nVert * sizeof(c_Vector3));
        }
        m++;
    }
    s_BON_list *l = b->m_child;
    if (l)
        for (i = 0; i < l->m_n; i++)
            LOG_10091d00(l->m_p[i], both);
}

void LOG_10091dc0(s_BON *b);

static inline void ClearDone(s_BON *b)
{
    unsigned int i;
    s_MSH_submesh *m = b->m_info->m_sub;
    for (i = 0; i < b->m_info->m_n; i++) {
        if (m->m_flags && !(*m->m_flags & 1))
            *m->m_flags &= ~4;
        m++;
    }
    s_BON_list *l = b->m_child;
    if (l)
        for (i = 0; i < l->m_n; i++)
            LOG_10091dc0(l->m_p[i]);
}

// FUNCTION: LOGS 0x10091dc0
void LOG_10091dc0(s_BON *b)
{
    ClearDone(b);
}

void LOG_10091ae0(s_BON *b, int both); // 0x10091ae0
void LOG_100920d0(c_ske_skelet *s, unsigned int mesh, void *data, int phase, float w); // 0x100920d0

// FUNCTION: LOGS 0x10091e30
unsigned long COM_MSHDEF_XSetPhase(c_ske_skelet *s, void *data, void *set, unsigned long phase, float w)
{
    s_MSH_set *t = (s_MSH_set *)set;
    unsigned long r = 0;
    if (phase >= t->m_n)
        return 0;
    s_MSH_phase *p = &t->m_p[phase];
    if (p->m_flags & 1) {
        r = 1;
        LOG_100920d0(s, 0, data, p->m_8[0], w * p->m_10[0]);
        LOG_100920d0(s, 0, data, p->m_8[1], w * p->m_10[1]);
    }
    if (p->m_flags & 2) {
        r |= 2;
        LOG_100920d0(s, 1, data, p->m_18[0], w * p->m_20[0]);
        LOG_100920d0(s, 1, data, p->m_18[1], w * p->m_20[1]);
    }
    return r;
}

// FUNCTION: LOGS 0x10091ee0
void COM_MSHDEF_DeformMeshes(c_ske_skelet *s, unsigned long flags)
{
    ClearDone(s->m_root);
    LOG_10091d00(s->m_root, flags & 1);
    LOG_10091ae0(s->m_root, flags & 1);
}

inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 operator*(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// FUNCTION: LOGS 0x10091f70
void LOG_10091f70(c_ske_skelet *s, float k)
{
    s_MSH_seams *t = s->m_20;
    if (!t)
        return;
    int *p = t->m_d;
    for (unsigned int i = 0; i < s->m_20->m_n; i++) {
        int bone = *p;
        int sub = *++p;
        int v = *++p;
        int bone2 = *++p;
        int sub2 = *++p;
        int v2 = *++p;
        p++;
        s_MSH_submesh *a = &s->m_bone[bone]->m_info->m_sub[sub];
        if (!(*a->m_flags & 1)) {
            s_MSH_submesh *b = &s->m_bone[bone2]->m_info->m_sub[sub2];
            c_Vector3 *va = &a->m_norm[a->m_idx[v]];
            c_Vector3 *vb = &b->m_norm[b->m_idx[v2]];
            *va = *va + (*vb - *va) * k;
        }
    }
}

struct s_MSH_def {
    unsigned int m_n;           // +0x00
    int _04[2];
    int m_stride;               // +0x0c
    int m_mesh[2];              // +0x10
    int *m_18;                  // +0x18
    char *m_1c;                 // +0x1c
};

// FUNCTION: LOGS 0x100920d0
void LOG_100920d0(c_ske_skelet *s, unsigned int mesh, void *data, int phase, float w)
{
    s_MSH_def *d;
    s_MSH_submesh *m;
    d = (s_MSH_def *)data;
    if (!phase || !d)
        return;
    for (int k = 0; k < 2; k++) {
        int *p = d->m_18;
        float *src = (float *)(d->m_1c + d->m_stride * phase);
        m = &s->m_bone[24]->m_info->m_sub[d->m_mesh[k]];
        for (unsigned int i = 0; i < d->m_n; i++) {
            int nv = *++p;
            unsigned int nr = *++p;
            int skip = *++p;
            ++p;
            if (i == mesh) {
                for (int r = 0; r < nr; r++) {
                    unsigned int cnt = *++p;
                    p += 2;
                    for (unsigned int j = 0; j < cnt; j++) {
                        c_Vector3 *v = &m->m_pos[*p];
                        v->x += *src++ * w;
                        v->y += *src++ * w;
                        v->z += *src++ * w;
                        p++;
                    }
                }
                break;
            }
            p = (int *)((char *)p + skip);
            src += nv * 3;
        }
    }
}

// FUNCTION: LOGS 0x100921f0
void LOG_100921f0(c_ske_skelet *s, unsigned int mesh, void *data)
{
    s_MSH_def *d;
    d = (s_MSH_def *)data;
    for (int k = 0; k < 2; k++) {
        int *p = d->m_18;
        c_Vector3 *src = (c_Vector3 *)d->m_1c;
        s_MSH_submesh *m = &s->m_bone[24]->m_info->m_sub[d->m_mesh[k]];
        for (unsigned int i = 0; i < d->m_n; i++) {
            unsigned int nv = *++p;
            unsigned int nr = *++p;
            int skip = *++p;
            ++p;
            if (i == mesh) {
                for (unsigned int r = 0; r < nr; r++) {
                    int cnt = *++p;
                    p += 2;
                    for (unsigned int j = 0; j < cnt; j++) {
                        m->m_pos[*p] = *src;
                        p++;
                        src++;
                    }
                }
                break;
            }
            p = (int *)((char *)p + skip);
            src += nv;
        }
    }
}

// FUNCTION: LOGS 0x100922d0
void COM_MSHDEF_ClosePhases(c_ske_skelet *s, unsigned long flags, void *data)
{
    if (data) {
        if (flags & 1)
            LOG_100921f0(s, 0, data);
        if (flags & 2)
            LOG_100921f0(s, 1, data);
    }
}

extern c_Matrix g_10ef8c70[1];

inline c_Matrix MatMul(c_Matrix &a, c_Matrix &b)
{
    c_Matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r(i, j) += b(k, j) * a(i, k);
    return r;
}

static __forceinline c_Matrix MatMulSwap(c_Matrix &a, c_Matrix &b)
{
    c_Matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++) {
                float bk = b(k, j);
                r(i, j) += bk * a(i, k);
            }
    return r;
}

// FUNCTION: LOGS 0x10092320
void COM_MSHDEF_SetMatricesPointers(c_ske_skelet *s, c_Matrix **m, unsigned long *n)
{
    unsigned int cnt = *n > s->m_n ? s->m_n : *n;
    for (unsigned int i = 0; i < cnt; i++) {
        s_BON *b = s->m_bone[i];
        if (!b) {
            g_10ef8c70[i] = s->m_bone[0]->m_1c;
            m[i] = &g_10ef8c70[i];
        } else {
            s_BON *c = b->m_88;
            if (!c)
                c = b;
            g_10ef8c70[i] = MatMulSwap(b->m_info->m_18, c->m_1c);
            m[i] = &g_10ef8c70[i];
        }
    }
    *n = cnt;
}

class c_ske_bone2 {
public:
    int _00[28];
    c_Vector3 m_70;             // +0x70
    int _7c[4];
    struct s_bone_list *m_8c;   // +0x8c

    void GetMatrix(c_Matrix *out); // 0x10105970
};

struct s_bone_list {
    int m_n;
    c_ske_bone2 *m_p[1];
};

#define BONE(s, i) ((c_ske_bone2 *)(s)->m_bone[i])

// FUNCTION: LOGS 0x10092460
void COM_MSHDEF_GetHandFireZone(c_ske_skelet *s, c_Vector3 *out)
{
    c_Matrix m;
    BONE(s, 3)->GetMatrix(&m);
    LOG_1008ec80(&BONE(s, 3)->m_70, &out[0], &m);
    BONE(s, 3)->m_8c->m_p[0]->GetMatrix(&m);
    LOG_1008ec80(&BONE(s, 3)->m_8c->m_p[0]->m_70, &out[1], &m);
    BONE(s, 22)->GetMatrix(&m);
    LOG_1008ec80(&BONE(s, 22)->m_70, &out[2], &m);
    BONE(s, 22)->m_8c->m_p[0]->GetMatrix(&m);
    LOG_1008ec80(&BONE(s, 22)->m_8c->m_p[0]->m_70, &out[3], &m);
}

inline c_Vector3 MulCoord(float x, float y, float z, const float *m)
{
    float w = 1.0f / (m[3] * x + m[7] * y + m[11] * z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * x + m[4] * y + m[8] * z + m[12]) * w;
    r.y = (m[1] * x + m[5] * y + m[9] * z + m[13]) * w;
    r.z = (m[2] * x + m[6] * y + m[10] * z + m[14]) * w;
    return r;
}

// FUNCTION: LOGS 0x10092540
int COM_MSHDEF_GetEyeWorldPos(c_ske_skelet *s, c_Vector3 *out)
{
    if (!s)
        return 0;
    s_BON *b = s->m_bone[24];
    if (!b)
        return 0;
    if (!b->m_info)
        return 0;
    if (!b->m_info->m_n)
        return 0;
    *out = MulCoord(0, -0.120000005f, 0.0600000024f, b->m_88->m_1c.m);
    return 1;
}

void LOG_100a3180(c_Matrix *m, int *idx, float *d); // 0x100a3180
void LOG_100250a0(c_Matrix *m, int *idx, float *b); // 0x100250a0

inline c_Matrix Inverse(c_Matrix t)
{
    c_Matrix r;
    int idx[4];
    float col[4];
    float d;
    LOG_100a3180(&t, idx, &d);
    for (int j = 0; j < 4; j++) {
        memset(col, 0, sizeof(col));
        col[j] = 1.0f;
        LOG_100250a0(&t, idx, col);
        for (int i = 0; i < 4; i++)
            r.m[i * 4 + j] = col[i];
    }
    return r;
}

// STUB: LOGS 0x10092620 stack slots of the inlined inverse, x stays on the FPU stack in the original
int COM_MSHDEF_GetEyeTexShift(c_ske_skelet *s, c_Vector3 *pos, c_Vector2 *out)
{
    out->x = 0;
    out->y = 0;
    if (!s)
        return 0;
    s_BON *b = s->m_bone[24];
    if (!b)
        return 0;
    if (!b->m_info)
        return 0;
    if (!b->m_info->m_n)
        return 0;
    c_Vector3 v;
    c_Matrix inv = Inverse(b->m_88->m_1c);
    LOG_1008ec80(pos, &v, &inv);
    float x = v.x - 0.0f;
    float y = v.y - -0.120000005f;
    float z = v.z - 0.0600000024f;
    float a = -(float)atan2(x, -y) * 0.31830987f;
    if (a < -0.216f)
        a = -0.216f;
    else if (a > 0.216f)
        a = 0.216f;
    float e = (float)atan2(z, (float)sqrt(y * y + x * x)) * 0.31830987f;
    if (e > 0.0567f)
        e = 0.0567f;
    else if (e < -0.112f)
        e = -0.112f;
    out->x = a;
    out->y = e;
    return 1;
}

// FUNCTION: LOGS 0x10092800
void COM_MSHDEF_GetEyeTexShiftRanges(c_Vector2 *mn, c_Vector2 *mx)
{
    mn->x = -0.216f;
    mn->y = -0.112f;
    mx->x = 0.216f;
    mx->y = 0.0567f;
}

struct s_SKE_metrics {
    int m[12];
};

extern s_SKE_metrics g_10ef8c40;

// FUNCTION: LOGS 0x10092830
int SKE_InitializeMetrics(unsigned long *p)
{
    g_10ef8c40 = *(s_SKE_metrics *)p;
    return 0;
}

struct s_COL_cluster {
    unsigned int m_n;           // +0x00
    s_sphere *m_sph;            // +0x04
    int *m_flag;                // +0x08
    int _0c[2];
};

struct s_COL_clusters {
    unsigned int m_n;           // +0x00
    int m_4;
    s_COL_cluster *m_p;         // +0x08
};

class c_ISKE {
public:
    unsigned long *m_0;         // +0x00
    int _04[15];
    s_COL_clusters *m_40;       // +0x40
};

// FUNCTION: LOGS 0x10092850
void COM_MSHDEF_ApplyTEH(c_ISKE *s)
{
    if (*s->m_0 & 4) {
        *s->m_0 &= ~4;
        for (unsigned int i = 0; i < s->m_40->m_n; i++)
            for (unsigned int j = 0; j < s->m_40->m_p[i].m_n; j++)
                if (s->m_40->m_p[i].m_flag[j] != ' DNB')
                    s->m_40->m_p[i].m_sph[j].r *= 10.0f;
    }
}

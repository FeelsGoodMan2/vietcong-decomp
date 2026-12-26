// logs.dll: blob shadows (c_COM_SDW): shadow quad of an object, shadows of all lights, simple circle shadow.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
    c_Vector3 Sub(c_Vector3 b); // 0x10010ec0
    c_Vector3 Cross(c_Vector3 b); // 0x10012930
    void Normalize(); // 0x10012990
    float Dot(c_Vector3 b); // 0x10029920
    float Length(); // 0x1002e440
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

class c_COM_ColMat {
public:
    int _00[0x84];
    unsigned long m_flags;      // +0x210
};

struct c_cface {
public:
    c_Vector3 m_v0, m_v1, m_v2; // +0x00
    c_Vector3 m_n;              // +0x24
    int _30[2];
    c_COM_ColMat *m_mat;        // +0x38
};

struct s_Vert_xyzdifuv {        // 0x18
    float x, y, z;
    unsigned long c;
    float u, v;
};

struct s_SDWpoly {              // 0x194
    int m_n;                    // +0x00
    c_Vector3 m_v[20];          // +0x04
    float m_a[20];              // +0xf4
    float m_b[20];              // +0x144
};

struct s_SDWlight {
    int _00;
    int m_type;                 // +0x04
    int _08[12];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_dir;            // +0x44
    float m_50;                 // +0x50 range
};

class c_COM_SDW {
public:
    s_Vert_xyzdifuv *m_0;       // +0x00 vertices of the current shadow
    int m_4;                    // +0x04 their number
    float m_8, m_c, m_10;       // +0x08
    int m_14;                   // +0x14 size of m_0
    s_SDWpoly m_poly[50];       // +0x18
    c_cface *m_face[500];       // +0x4f00
    int m_head;                 // +0x56d0
    int m_tail;                 // +0x56d4
    int m_faceCur;              // +0x56d8
    int m_nFace;                // +0x56dc
    c_Vector3 *m_56e0;          // +0x56e0 light
    c_Vector3 m_56e4;           // +0x56e4 direction from the light
    c_Vector3 m_56f0;           // +0x56f0 centre of the search
    float m_56fc;               // +0x56fc distance
    float m_5700;               // +0x5700 radius of the search
    float m_5704;               // +0x5704 its growth
    float m_5708;               // +0x5708 largest distance
    float m_570c;               // +0x570c range of the light
    float m_5710, m_5714;       // +0x5710 attenuation
    float m_5718;               // +0x5718
    float m_571c;               // +0x571c
    c_Vector3 m_quad[4];        // +0x5720
    c_Vector3 m_5750;           // +0x5750
    c_Vector3 m_575c;           // +0x575c
    float m_5768;               // +0x5768
    s_SDWlight **m_576c;        // +0x576c
    int m_max;                  // +0x5770
    int m_n;                    // +0x5774
    int m_nVert;                // +0x5778
    int *m_cnt;                 // +0x577c
    s_Vert_xyzdifuv **m_vert;   // +0x5780
    float m_5784, m_5788, m_578c, m_5790; // +0x5784

    bool M_100f4340(c_Vector3 *light, s_sphere *a, s_sphere *b); // 0x100f4340
    bool M_100f52e0(int n, c_Vector3 *v, float *a, float *b); // 0x100f52e0
    void M_100f53e0(); // 0x100f53e0
    bool M_100f5640(int n, c_Vector3 *v, float *a, float *b); // 0x100f5640
    bool M_100f5a40(c_Vector3 *light, float range, float a, float b); // 0x100f5a40
    void M_100f5d20(c_Vector3 *light, float range, float a, float b, float c); // 0x100f5d20
    void M_100f5ea0(); // 0x100f5ea0

    inline void Begin()
    {
        m_0 = m_vert[m_n];
        m_14 = m_nVert;
        m_tail = 0;
        m_head = 0;
        m_nFace = 0;
        m_faceCur = 0;
        m_4 = 0;
    }
    int M_100f6480(s_sphere *s, s_sphere *p, float r); // 0x100f6480
    int M_100f6830(s_sphere *s, float a, float b); // 0x100f6830
};

void COL_OCT_GetFaces_Hi(c_Vector3 *pos, float r, c_cface **out, unsigned long *n); // 0x10032f90
void WAT_OCT_GetFaces(c_Vector3 *pos, float r, c_cface **out, unsigned long *n); // 0x10033310

static inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline float LenSq(const c_Vector3 &a) { return a.z * a.z + a.y * a.y + a.x * a.x; }
static inline float Len(const c_Vector3 &a) { return (float)sqrt(a.z * a.z + a.y * a.y + a.x * a.x); }

c_Vector3 LOG_1002e470(float k, const c_Vector3 &a); // 0x1002e470
int LOG_100d9290(c_Vector3 *in, int n, c_Vector3 *point, c_Vector3 *normal, c_Vector3 *out, int *nOut); // 0x100d9290

static inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = b.x + a.x;
    r.y = b.y + a.y;
    r.z = b.z + a.z;
    return r;
}

static inline c_Vector3 operator*(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

static inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static inline float Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }

static inline float DotV(c_Vector3 a, const c_Vector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }

static inline c_Vector3 Neg(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}

static inline void Norm(c_Vector3 &a)
{
    float l = Len(a);
    if (l > 0.0f) {
        l = 1.0f / l;
        a.x *= l;
        a.y *= l;
        a.z *= l;
    }
}

// no shadow: the quad shrinks to a point
#define FAIL \
    m_quad[0] = m_quad[1] = m_quad[2] = m_quad[3] = mid; \
    return false;

// STUB: LOGS 0x100f4340 complete logic; float temporaries and stack slots
bool c_COM_SDW::M_100f4340(c_Vector3 *light, s_sphere *a, s_sphere *b)
{
    if ((m_tail + 1) % 50 == m_head)
        return false;
    bool degenerate = false;
    c_Vector3 mid = (a->m_pos + b->m_pos) * 0.5f;
    c_Vector3 p = mid - *light;
    c_Vector3 dir = p;
    c_Vector3 nrm = Cross(a->m_pos - mid, p);
    if (LenSq(nrm) < 1e-5f) {
        // light, a and b in one line: take any normal
        nrm = Cross(c_Vector3(1.0f, 0.0f, 0.0f), p);
        if (LenSq(nrm) < 1e-5f) {
            nrm = Cross(c_Vector3(0.0f, 1.0f, 0.0f), p);
            if (LenSq(nrm) < 1e-5f) {
                nrm = Cross(c_Vector3(0.0f, 0.0f, 1.0f), p);
                if (LenSq(nrm) < 1e-5f)
                    goto fail;
            }
        }
        degenerate = true;
        if (LenSq(a->m_pos - *light) > LenSq(b->m_pos - *light)) {
            s_sphere *t = a;
            a = b;
            b = t;
        }
    }
    Norm(nrm);
    {
        c_Vector3 lm;
        lm.x = light->x - mid.x;
        lm.y = light->y - mid.y;
        lm.z = light->z - mid.z;
        float r = (b->m_r + a->m_r) * 0.5f;
        if (!(LenSq(lm) > r * r)) {
            FAIL
        }
        // tangents from the light to the first sphere, in the plane of light, a and b
        c_Vector3 va = a->m_pos - *light;
        float ra = a->m_r;
        c_Vector3 ca = Cross(va, nrm);
        float la = Len(va);
        float lc = Len(ca);
        float h = la * la - ra * ra;
        if (!(h > 0.0f)) {
            FAIL
        }
        h = (float)sqrt(h);
        float k = ra / la / lc;
        float w = h / la / la;
        c_Vector3 t1 = (va * w + ca * k) * h;
        c_Vector3 t2 = (va * w - ca * k) * h;
        c_Vector3 s1 = t1;
        c_Vector3 s2 = t2;
        c_Vector3 q;
        if (degenerate) {
            p = t1 + *light;
            q = t2 + *light;
        } else {
            float ld = Len(p);
            float c1 = (float)fabs(Dot(t1, p) / (Len(t1) * ld));
            float c2 = (float)fabs(Dot(t2, p) / (Len(t2) * ld));
            if (c2 < c1)
                p = t2 + *light;
            else
                p = t1 + *light;
            // the same for the second one
            c_Vector3 vb = b->m_pos - *light;
            float rb = b->m_r;
            c_Vector3 cb = Cross(vb, nrm);
            float lb = Len(vb);
            lc = Len(cb);
            h = lb * lb - rb * rb;
            if (!(h > 0.0f))
                goto fail;
            h = (float)sqrt(h);
            w = h / lb;
            k = rb / lb / lc;
            w = w / lb;
            s1 = LOG_1002e470(h, LOG_1002e470(w, vb).Add(LOG_1002e470(k, cb)));
            s2 = LOG_1002e470(h, LOG_1002e470(w, vb).Sub(LOG_1002e470(k, cb)));
            c1 = (float)fabs(s1.Dot(dir) / (s1.Length() * dir.Length()));
            c2 = (float)fabs(s2.Dot(dir) / (s2.Length() * dir.Length()));
            if (c2 < c1)
                q = light->Add(s2);
            else
                q = light->Add(s1);
        }
        c_Vector3 c = LOG_1002e470(0.5f, p.Add(q));
        c_Vector3 e = p.Sub(c);
        c_Vector3 n = LOG_1002e470((b->m_r + a->m_r) * 0.5f, nrm);
        float u[4];
        float v[4];
        m_quad[0] = c.Add(e).Add(n);
        u[0] = 1.0f;
        v[0] = 1.0f;
        m_quad[1] = c.Add(e).Sub(n);
        u[1] = 1.0f;
        v[1] = 0.0f;
        m_quad[2] = c.Sub(e).Sub(n);
        u[2] = 0.0f;
        v[2] = 0.0f;
        m_quad[3] = c.Sub(e).Add(n);
        u[3] = 0.0f;
        v[3] = 1.0f;
        c_Vector3 da = a->m_pos.Sub(*light);
        c_Vector3 db = b->m_pos.Sub(*light);
        m_5750 = da.Cross(db);
        m_5750.Normalize();
        m_575c = m_56e4.Cross(m_5750);
        return M_100f52e0(4, m_quad, u, v);
    }
fail:
    FAIL
}

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define V16(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)

class c_RenDev {
public:
    V16(A) V16(B) V16(C) V16(D) V16(E) V16(F) V16(G) V16(H) V16(I) V16(J) V16(K)
    V4(L) V4(M) virtual void N0(); virtual void N1();
    virtual int GetLights(c_Vector3 *p, s_SDWlight **out, int max); // +0x2e8
};

extern c_RenDev *g_1036f8a0;

// STUB: LOGS 0x100f6480 complete logic; float temporaries and registers
int c_COM_SDW::M_100f6480(s_sphere *s, s_sphere *p, float r)
{
    c_Vector3 d = p->m_pos - s->m_pos;
    float l = Len(d);
    float t = l + p->m_r - s->m_r;
    float k = t / (l + l);
    s_sphere all;
    all.m_pos = d * k + s->m_pos;
    all.m_r = t * 0.5f + s->m_r;
    int n = g_1036f8a0->GetLights(&all.m_pos, m_576c, m_max);
    m_n = 0;
    for (int i = 0; i < n; i++) {
        if (m_n >= m_max)
            break;
        c_Vector3 pos;
        switch (m_576c[i]->m_type) {
        case 3:
            pos = (s->m_pos + p->m_pos) * 0.5f;
            pos.x = pos.x - m_576c[i]->m_dir.x * 1000.0f;
            pos.y = pos.y - m_576c[i]->m_dir.y * 1000.0f;
            pos.z = pos.z - m_576c[i]->m_dir.z * 1000.0f;
            Begin();
            M_100f4340(&pos, s, p);
            M_100f5d20(&pos, 2000.0f, 100.0f, m_5790, r);
            m_cnt[m_n] = m_4;
            m_n++;
            break;
        case 2:
            pos.x = m_576c[i]->m_pos.x;
            pos.y = m_576c[i]->m_pos.y;
            pos.z = m_576c[i]->m_pos.z;
            Begin();
            M_100f4340(&pos, s, p);
            M_100f5d20(&pos, m_576c[i]->m_50, 100.0f, m_5790, r);
            m_cnt[m_n] = m_4;
            m_n++;
            break;
        case 1:
            pos.x = m_576c[i]->m_pos.x;
            pos.y = m_576c[i]->m_pos.y;
            pos.z = m_576c[i]->m_pos.z;
            Begin();
            M_100f4340(&pos, s, p);
            M_100f5d20(&pos, m_576c[i]->m_50, 100.0f, m_5790, r);
            m_cnt[m_n] = m_4;
            m_n++;
            break;
        }
    }
    return m_n;
}

extern c_cface *g_10ff4bc4[];

#define VERT(q) { \
    c_Vector3 d = q - corner[0]; \
    m_vert[0][m_cnt[0]].x = ofs.x + q.x; \
    m_vert[0][m_cnt[0]].y = ofs.y + q.y; \
    m_vert[0][m_cnt[0]].z = ofs.z + q.z; \
    m_vert[0][m_cnt[0]].c = col; \
    m_vert[0][m_cnt[0]].u = Dot(d, e1) * k1; \
    m_vert[0][m_cnt[0]].v = Dot(d, e2) * k2; \
    m_cnt[0]++; \
}

// STUB: LOGS 0x100f6830 complete logic; float temporaries and scheduling
int c_COM_SDW::M_100f6830(s_sphere *s, float a, float b)
{
    float r = a * s->m_r;
    c_Vector3 pos = s->m_pos;
    unsigned long cnt = 1000;
    COL_OCT_GetFaces_Hi(&pos, r, g_10ff4bc4, &cnt);
    int n = cnt;
    int i;
    for (i = 0; i < n; i++) {
        if (0 != (g_10ff4bc4[i]->m_mat->m_flags & 1)) {
            g_10ff4bc4[i] = g_10ff4bc4[n - 1];
            n--;
            i--;
        }
    }
    cnt = 1000 - n;
    WAT_OCT_GetFaces(&pos, r, g_10ff4bc4 + n, &cnt);
    n += cnt;

    c_Vector3 corner[4];
    corner[0].x = pos.x - r;
    corner[0].y = pos.y - r;
    corner[0].z = pos.z;
    corner[1].x = pos.x + r;
    corner[1].y = pos.y - r;
    corner[1].z = pos.z;
    corner[2].x = pos.x + r;
    corner[2].y = pos.y + r;
    corner[2].z = pos.z;
    corner[3].x = pos.x - r;
    corner[3].y = pos.y + r;
    corner[3].z = pos.z;
    c_Vector3 top;
    top.x = pos.x;
    top.y = pos.y;
    top.z = pos.z + r;
    c_Vector3 e1, e2;
    e1.x = corner[1].x - corner[0].x;
    e1.y = corner[1].y - corner[0].y;
    e1.z = corner[1].z - corner[0].z;
    e2.x = corner[3].x - corner[0].x;
    e2.y = corner[3].y - corner[0].y;
    e2.z = corner[3].z - corner[0].z;
    c_Vector3 up = Cross(e1, e2);
    c_Vector3 n0 = Cross(e1, up);
    Norm(n0);
    c_Vector3 n1 = Cross(e2, up);
    Norm(n1);
    c_Vector3 n4(0.0f, 0.0f, 1.0f);
    c_Vector3 n2 = Neg(n0);
    c_Vector3 n3 = Neg(n1);
    m_n = 0;
    m_cnt[0] = 0;
    unsigned long col = 0xffffff - ((int)(b * -255.0f) << 24);
    for (i = 0; i < n; i++) {
        c_cface *f = g_10ff4bc4[i];
        if (!(DotV(f->m_n, up) > 0.0f))
            continue;
        c_Vector3 p1[10];
        c_Vector3 p2[10];
        int c1 = 3;
        int c2;
        p1[0] = f->m_v0;
        p1[1] = f->m_v1;
        p1[2] = f->m_v2;
        c_Vector3 ofs = f->m_n * m_578c;
        float k1 = 1.0f / LenSq(e1);
        float k2 = 1.0f / LenSq(e2);
        if (LOG_100d9290(p1, 3, &top, &n4, p2, &c2) <= 2)
            continue;
        if (LOG_100d9290(p2, c2, &corner[0], &n0, p1, &c1) <= 2)
            continue;
        if (LOG_100d9290(p1, c1, &corner[1], &n1, p2, &c2) <= 2)
            continue;
        if (LOG_100d9290(p2, c2, &corner[2], &n2, p1, &c1) <= 2)
            continue;
        if (LOG_100d9290(p1, c1, &corner[3], &n3, p2, &c2) <= 2)
            continue;
        if (m_cnt[0] + c2 * 3 - 6 >= m_nVert)
            break;
        for (int k = 2; k < c2; k++) {
            VERT(p2[0])
            VERT(p2[k - 1])
            VERT(p2[k])
        }
        m_n = 1;
    }
    return m_n;
}

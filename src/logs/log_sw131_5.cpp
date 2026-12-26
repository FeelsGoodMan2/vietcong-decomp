// logs.dll: blob shadows (c_COM_SDW): projecting the shadow quad onto the faces behind the object.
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

extern c_cface *g_10ff3bd4[];
extern unsigned long g_10ff6b08[];

// STUB: LOGS 0x100f53e0 complete logic; unused float temporaries at the end and stack slots
void c_COM_SDW::M_100f53e0()
{
    if (m_nFace >= 499)
        return;
    int old = m_nFace;
    while (m_56fc < m_5708 && m_56fc < m_570c) {
        unsigned long cnt = 1000;
        COL_OCT_GetFaces_Hi(&m_56f0, m_5700, g_10ff3bd4, &cnt);
        unsigned long cnt2 = 1000 - cnt;
        WAT_OCT_GetFaces(&m_56f0, m_5700, g_10ff3bd4 + cnt, &cnt2);
        cnt += cnt2;
        int i;
        for (i = 0; i < (int)cnt; i++) {
            if (0 != (g_10ff3bd4[i]->m_mat->m_flags & 1)) {
                g_10ff3bd4[i] = g_10ff3bd4[cnt - 1];
                cnt--;
                i--;
            }
        }
        for (i = 0; i < (int)cnt; i++) {
            c_cface *f = g_10ff3bd4[i];
            c_Vector3 d = *m_56e0 - f->m_v0;
            if (d.z * f->m_n.z + d.y * f->m_n.y + d.x * f->m_n.x > 0.0f) {
                m_face[m_nFace] = f;
                int j;
                for (j = 0; j < m_nFace; j++)
                    if (m_face[j] == m_face[m_nFace])
                        break;
                if (j >= m_nFace) {
                    if (m_nFace >= 499)
                        break;
                    m_nFace++;
                }
            }
        }
        m_56fc += m_5700 * 1.5f;
        c_Vector3 t;
        t.x = m_56fc * m_56e4.x;
        t.y = m_56fc * m_56e4.y;
        t.z = m_56fc * m_56e4.z;
        c_Vector3 p;
        p.x = t.x + m_56e0->x;
        p.y = t.y + m_56e0->y;
        p.z = t.z + m_56e0->z;
        m_56f0 = p;
        m_5700 = m_56fc * m_5704 + m_8;
        if (old < m_nFace)
            break;
    }
}

static inline float Length(const c_Vector3 &a)
{
    float z = a.z, y = a.y, x = a.x;
    return (float)sqrt(x * x + y * y + z * z);
}

static inline void Div(c_Vector3 &a, float k)
{
    a.x = a.x / k;
    a.y = a.y / k;
    a.z = a.z / k;
}

static inline unsigned int ShadowAlpha(float k)
{
    if (k < 0.0f)
        k = 0.0f;
    else if (k > 255.0f)
        k = 255.0f;
    return 255 - (int)k;
}

// STUB: LOGS 0x100f5640 complete logic; order of float compare and stack slots
bool c_COM_SDW::M_100f5640(int n, c_Vector3 *v, float *a, float *b)
{
    int i;
    if (n < 3)
        return false;
    for (i = 0; i < n; i++) {
        c_Vector3 d = *m_56e0 - v[i];
        c_Vector3 e = d;
        float l = Len(d);
        if (m_5710 > 0.0f) {
            if (l > m_570c)
                g_10ff6b08[i] = 0xffffff;
            else {
                float s = l;
                float k = (m_5718 / m_c) * (s - m_571c) + (s * m_5710 + m_5714) * s;
                g_10ff6b08[i] = ((int)(ShadowAlpha(k) * m_5768) << 24) + 0xffffff;
            }
        } else {
            float k = (m_5718 / m_c) * (l - m_571c);
            g_10ff6b08[i] = ((int)(ShadowAlpha(k) * m_5768) << 24) + 0xffffff;
        }
        if (l > 0.0f) {
            float f = 1.0f / l;
            e.x *= f;
            e.y *= f;
            e.z *= f;
        }
        c_Vector3 t;
        float g = m_10;
        t.x = g * e.x;
        t.y = g * e.y;
        t.z = g * e.z;
        v[i].x += t.x;
        v[i].y += t.y;
        v[i].z += t.z;
    }
    for (i = 1; i < n - 1; i++) {
        if (m_4 + 3 > m_14)
            return false;
        m_0[m_4].x = v[0].x;
        m_0[m_4].y = v[0].y;
        m_0[m_4].z = v[0].z;
        m_0[m_4].c = g_10ff6b08[0];
        m_0[m_4].u = a[0];
        m_0[m_4].v = b[0];
        m_4++;
        m_0[m_4].x = v[i].x;
        m_0[m_4].y = v[i].y;
        m_0[m_4].z = v[i].z;
        m_0[m_4].c = g_10ff6b08[i];
        m_0[m_4].u = a[i];
        m_0[m_4].v = b[i];
        m_4++;
        m_0[m_4].x = v[i + 1].x;
        m_0[m_4].y = v[i + 1].y;
        m_0[m_4].z = v[i + 1].z;
        m_0[m_4].c = g_10ff6b08[i + 1];
        m_0[m_4].u = a[i + 1];
        m_0[m_4].v = b[i + 1];
        m_4++;
    }
    return true;
}

// STUB: LOGS 0x100f5a40 complete logic; float temporaries
bool c_COM_SDW::M_100f5a40(c_Vector3 *light, float range, float a, float b)
{
    if (m_tail == m_head)
        return false;
    s_SDWpoly *q = &m_poly[m_head];
    c_Vector3 lo = q->m_v[0];
    c_Vector3 hi = q->m_v[0];
    for (int i = 1; i < q->m_n; i++) {
        if (q->m_v[i].x < lo.x)
            lo.x = q->m_v[i].x;
        else if (q->m_v[i].x > hi.x)
            hi.x = q->m_v[i].x;
        if (q->m_v[i].y < lo.y)
            lo.y = q->m_v[i].y;
        else if (q->m_v[i].y > hi.y)
            hi.y = q->m_v[i].y;
        if (q->m_v[i].z < lo.z)
            lo.z = q->m_v[i].z;
        else if (q->m_v[i].z > hi.z)
            hi.z = q->m_v[i].z;
    }
    m_56e0 = light;
    c_Vector3 sum;
    sum.x = hi.x + lo.x;
    sum.y = hi.y + lo.y;
    sum.z = hi.z + lo.z;
    lo.x = sum.x * 0.5f;
    lo.y = sum.y * 0.5f;
    lo.z = sum.z * 0.5f;
    m_56f0 = lo;
    m_56e4 = m_56f0 - *light;
    m_56fc = Length(m_56e4);
    m_5708 = m_56fc + m_c;
    c_Vector3 d = hi - lo;
    m_5700 = Length(d) + m_8;
    Div(m_56e4, m_56fc);
    m_570c = range;
    m_5704 = (m_5700 - m_8) / m_56fc;
    if (a > 0.0f) {
        float k = a * 4.0f;
        m_5710 = (510.0f - k) / (range * range);
        m_5714 = (k - 255.0f) / range;
    } else {
        m_5710 = 0;
        m_5714 = 0;
    }
    m_571c = m_56fc;
    m_5718 = b;
    return true;
}

// STUB: LOGS 0x100f5d20 complete logic; order of loads and one float kept on the stack
void c_COM_SDW::M_100f5d20(c_Vector3 *light, float range, float a, float b, float c)
{
    int i;
    m_4 = 0;
    m_5768 = c;
    if (!M_100f5a40(light, range, a, b))
        return;
    while (1) {
        if (m_tail == m_head || m_4 + 3 > m_14)
            break;
        if (m_nFace == m_faceCur)
            M_100f53e0();
        if (m_nFace == m_faceCur)
            break;
        M_100f5ea0();
    }
    // texture coordinates to 0..1
    float u0 = m_0[0].u;
    float u1 = m_0[0].u;
    float v0 = m_0[0].v;
    float v1 = m_0[0].v;
    for (i = 1; i < m_4; i++) {
        if (m_0[i].u < u0)
            u0 = m_0[i].u;
        else if (m_0[i].u > u1)
            u1 = m_0[i].u;
        if (m_0[i].v < v0)
            v0 = m_0[i].v;
        else if (v1 < m_0[i].v)
            v1 = m_0[i].v;
    }
    float du = u1 - u0;
    float dv = v1 - v0;
    for (i = 0; i < m_4; i++) {
        if (du < 1e-6f)
            m_0[i].u = 0;
        else
            m_0[i].u = (m_0[i].u - u0) / du;
        if (dv < 1e-6f)
            m_0[i].v = 0;
        else
            m_0[i].v = (m_0[i].v - v0) / dv;
    }
}

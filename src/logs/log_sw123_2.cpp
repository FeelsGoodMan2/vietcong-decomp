// logs.dll: lightmap unwrap: flattening a mesh and moving it to an edge of the page (0x1004a4d0, 0x1004bf50).
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
    c_Vector3 Minus(c_Vector3 b); // 0x10010ec0
    c_Vector3 Div(float k); // 0x1004b170
    float Dot(c_Vector3 b); // 0x10029920
    void Inc(c_Vector3 b); // 0x100298c0

    __forceinline void Normalize()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f) {
            l = 1.0f / l;
            x *= l;
            y *= l;
            z *= l;
        }
    }
    __forceinline void Neg()
    {
        c_Vector3 r;
        r.x = -x;
        r.y = -y;
        r.z = -z;
        *this = r;
    }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};

c_Vector3 LOG_1002e470(float k, const c_Vector3 &a); // 0x1002e470

static __forceinline c_Vector3 UV_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 UV_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 UV_AddV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = b.x + a.x;
    r.y = b.y + a.y;
    r.z = b.z + a.z;
    return r;
}

static __forceinline c_Vector3 UV_Mul(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

static __forceinline c_Vector3 UV_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static __forceinline float UV_Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static __forceinline float UV_Len(const c_Vector3 &a)
{
    return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

static __forceinline c_Vector3 UV_CrossV(c_Vector3 a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

struct s_LogTri {
    int v[3];
};

static __forceinline c_Vector3 UV_Normal(c_Vector3 *v, s_LogTri *t)
{
    return UV_Cross(UV_Sub(v[t->v[1]], v[t->v[0]]), UV_Sub(v[t->v[2]], v[t->v[0]]));
}

class c_LogUvMesh {
public:
    int m_vertN;                // +0x00
    c_Vector3 *m_verts;         // +0x04
    int m_triN;                 // +0x08
    s_LogTri *m_tris;           // +0x0c
    int *m_triIds;              // +0x10
    int m_nrmN;                 // +0x14
    s_LogTri *m_nrms;           // +0x18  border edge: two vertices and the third one of its triangle

    int Bounds(); // 0x1004aec0
    int M_1004a4d0();
};

// STUB: LOGS 0x1004a4d0 stack slots of the vector temporaries; emutest OK
int c_LogUvMesh::M_1004a4d0()
{
    int i, k;
    if (m_triN > 1) {
        c_Vector3 n, best, t;
        n.Set(0.0f, 0.0f, 1.0f);
        for (k = 0; k < 10; k++) {
            // the normal that is furthest from n
            best = UV_Normal(m_verts, &m_tris[0]);
            best.Normalize();
            float d = (float)fabs(UV_Dot(n, best));
            for (i = 0; i < m_triN; i++) {
                t = UV_Normal(m_verts, &m_tris[i]);
                t.Normalize();
                float e = (float)fabs(UV_Dot(t, n));
                if (e < d) {
                    d = e;
                    best = t;
                }
            }
            if (d > 0.0872550011f)
                break;
            if (UV_Dot(best, n) < 0.0f)
                best.Neg();
            n = UV_Mul(UV_Add(best, n), 0.5f);
            n.Normalize();
        }
        c_Vector3 u;
        u.Set(1.0f, 0.0f, 0.0f);
        if ((float)fabs(UV_Dot(u, n)) < 0.0872550011f)
            u.Set(0.0f, 1.0f, 0.0f);
        c_Vector3 a = UV_CrossV(n, u);
        c_Vector3 b = UV_Cross(n, a);
        for (i = 1; i < m_vertN; i++) {
            c_Vector3 d = UV_Sub(m_verts[i], m_verts[0]);
            m_verts[i].x = UV_Dot(d, a);
            m_verts[i].y = UV_Dot(d, b);
            m_verts[i].z = 0.0f;
        }
        m_verts[0].x = 0.0f;
        m_verts[0].y = 0.0f;
        m_verts[0].z = 0.0f;
        return 0;
    }
    c_Vector3 x = UV_Sub(m_verts[1], m_verts[0]);
    x.Normalize();
    c_Vector3 y = UV_Cross(UV_Cross(x, UV_Sub(m_verts[2], m_verts[0])), x);
    y.Normalize();
    c_Vector3 mid;
    mid = m_verts[0].Add(m_verts[1]).Add(m_verts[2]).Div(3.0f);
    c_Vector3 d;
    d = m_verts[0].Minus(mid);
    m_verts[0].x = x.Dot(d);
    m_verts[0].y = y.Dot(d);
    m_verts[0].z = 0;
    d = m_verts[1].Minus(mid);
    m_verts[1].x = x.Dot(d);
    m_verts[1].y = y.Dot(d);
    m_verts[1].z = 0;
    d = m_verts[2].Minus(mid);
    m_verts[2].x = x.Dot(d);
    m_verts[2].y = y.Dot(d);
    m_verts[2].z = 0;
    return 0;
}

class c_LogMat4 {
public:
    float m[16];
    c_LogMat4 &Mul(float *b); // 0x1004c980
    void RotZ(float a); // 0x1004ca10
    void Identity(); // 0x1002e4c0
    __forceinline void IdentityI()
    {
        memset(this, 0, sizeof(*this));
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }
};

// LOG_10005de0 without the null test
static __forceinline c_Vector3 UV_Xform(c_Vector3 *v, float *m)
{
    float w = 1.0f / (m[3] * v->x + m[7] * v->y + m[11] * v->z + m[15]);
    c_Vector3 r;
    r.x = (m[0] * v->x + m[4] * v->y + m[8] * v->z + m[12]) * w;
    r.y = (m[1] * v->x + m[5] * v->y + m[9] * v->z + m[13]) * w;
    r.z = (m[2] * v->x + m[6] * v->y + m[10] * v->z + m[14]) * w;
    return r;
}

static __forceinline c_Vector3 UV_SubB(c_Vector3 b, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

struct s_LogUvEdge {            // 0x2c bytes
    c_Vector3 m_v[3];           // +0x00
    s_LogUvEdge *m_next;        // +0x24
    s_LogUvEdge *m_prev;        // +0x28
};

class c_LogUvPage {
public:
    int M_1004bf50(c_LogUvMesh *m, int a, int b, float margin, int c);
};

// STUB: LOGS 0x1004bf50 order of the dot product terms in the two transform loops; emutest OK
int c_LogUvPage::M_1004bf50(c_LogUvMesh *m, int a, int b, float margin, int c)
{
    s_LogUvEdge *e = (s_LogUvEdge *)b;
    int i;
    c_Vector3 n = UV_Sub(e->m_v[1], e->m_v[0]);
    c_Vector3 f = UV_Sub(m->m_verts[m->m_nrms[a].v[1]], m->m_verts[m->m_nrms[a].v[0]]);
    float ang = UV_Dot(n, f) / (UV_Len(f) * UV_Len(n));
    if (ang <= -1.0f)
        ang = -3.14159274f;
    else if (ang >= 1.0f)
        ang = 0.0f;
    else
        ang = (float)acos(ang);
    n.x = -(e->m_v[1].y - e->m_v[0].y);
    n.y = e->m_v[1].x - e->m_v[0].x;
    n.z = 0.0f;
    if (UV_Dot(f, n) < 0.0f)
        ang = -ang;
    {
        c_LogMat4 mat, r;
        mat.IdentityI();
        r.Identity();
        r.RotZ(ang);
        mat.Mul(r.m);
        for (i = 0; i < m->m_vertN; i++)
            m->m_verts[i] = UV_Xform(&m->m_verts[i], mat.m);
    }
    if (UV_Dot(UV_Sub(e->m_v[2], e->m_v[0]), n) > 0.0f)
        n.Neg();
    n.Normalize();
    c_Vector3 d;
    if (UV_Dot(UV_SubB(m->m_verts[m->m_nrms[a].v[0]], m->m_verts[m->m_nrms[a].v[2]]), n) < 0.0f) {
        c_LogMat4 mat, r;
        mat.IdentityI();
        r.Identity();
        r.RotZ(3.14159274f);
        mat.Mul(r.m);
        for (i = 0; i < m->m_vertN; i++)
            m->m_verts[i] = UV_Xform(&m->m_verts[i], mat.m);
        margin *= 1.10000002f;
        if ((char)c == 'A')
            d = UV_Add(UV_Sub(e->m_v[0], m->m_verts[m->m_nrms[a].v[1]]), UV_Mul(n, margin));
        else if ((char)c == 'B')
            d = UV_Add(UV_Sub(e->m_v[1], m->m_verts[m->m_nrms[a].v[0]]), UV_Mul(n, margin));
        else
            d = UV_Mul(UV_AddV(e->m_v[0], e->m_v[1]), 0.5f)
                    .Minus(UV_Mul(UV_AddV(m->m_verts[m->m_nrms[a].v[0]], m->m_verts[m->m_nrms[a].v[1]]), 0.5f))
                    .Add(UV_Mul(n, margin));
    } else {
        margin *= 1.10000002f;
        if ((char)c == 'A')
            d = e->m_v[0].Minus(m->m_verts[m->m_nrms[a].v[0]]).Add(LOG_1002e470(margin, n));
        else if ((char)c == 'B')
            d = e->m_v[1].Minus(m->m_verts[m->m_nrms[a].v[1]]).Add(LOG_1002e470(margin, n));
        else
            d = e->m_v[0].Add(e->m_v[1]).Div(2.0f)
                    .Minus(m->m_verts[m->m_nrms[a].v[0]].Add(m->m_verts[m->m_nrms[a].v[1]]).Div(2.0f))
                    .Add(LOG_1002e470(margin, n));
    }
    for (i = 0; i < m->m_vertN; i++)
        m->m_verts[i].Inc(d);
    m->Bounds();
    return 0;
}

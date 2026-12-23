// logs.dll: lightmap page sizing and vertex sharing for triangles.
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_VertPool {
    int _00;
    c_Vector3 *m_v;             // +0x04
    int _08[2];
    int m_n;                    // +0x10
    void Add(const c_Vector3 &v, int *idx)
    {
        m_v[m_n] = v;
        *idx = m_n;
        m_n++;
    }
    void M_1004e6c0(c_Vector3 *tri, int *ia, int *ib, int *ic);
};

// FUNCTION: LOGS 0x1004e6c0
void s_VertPool::M_1004e6c0(c_Vector3 *tri, int *ia, int *ib, int *ic)
{
    if (*ia == -1) {
        if (*ib == -1) {
            if (*ic == -1) {
                Add(tri[0], ia);
                Add(tri[1], ib);
                Add(tri[2], ic);
            }
        } else if (*ic != -1) {
            Add(tri[0], ia);
        }
    } else if (*ib == -1) {
        if (*ic != -1)
            Add(tri[1], ib);
    } else if (*ic == -1) {
        Add(tri[2], ic);
    }
}

#pragma optimize("y", off)

struct s_LMRect {
    int _00;
    float m_u;                  // +0x04
    float m_v;                  // +0x08
    float m_du1;                // +0x0c
    float m_dv1;                // +0x10
    float m_du2;                // +0x14
    float m_dv2;                // +0x18
};

class c_LM_page {
public:
    int _00[2];
    int m_w;                    // +0x08
    int m_h;                    // +0x0c
    uint m_n;                   // +0x10
    s_LMRect **m_rect;          // +0x14
    int CalcSize();
};

// STUB: LOGS 0x100718f0 frame pointer function with other spill slots
int c_LM_page::CalcSize()
{
    float maxu = 0.0f;
    float maxv = 0.0f;
    for (uint i = 0; i < m_n; i++) {
        s_LMRect *r = m_rect[i];
        if (r->m_u > maxu)
            maxu = r->m_u;
        float t = r->m_du1 + r->m_u;
        if (t > maxu)
            maxu = t;
        t = r->m_du2 + r->m_u;
        if (t > maxu)
            maxu = t;
        if (r->m_v > maxv)
            maxv = r->m_v;
        t = r->m_dv1 + r->m_v;
        if (t > maxv)
            maxv = t;
        t = r->m_dv2 + r->m_v;
        if (t > maxv)
            maxv = t;
    }
    int w = (int)maxu + 2;
    int h = (int)maxv + 2;
    int pw;
    for (pw = 1; pw < w; pw <<= 1) {
    }
    int ph;
    for (ph = 1; ph < h; ph <<= 1) {
    }
    if (pw > 0x200)
        pw = 0x200;
    if (ph > 0x200)
        ph = 0x200;
    if (pw < 4 || ph < 4) {
        pw = 4;
        ph = pw;
    }
    if (m_w == pw && m_h == ph)
        return 0;
    m_w = pw;
    m_h = ph;
    return 1;
}

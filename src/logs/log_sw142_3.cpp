// logs.dll: sectors and portals: debug drawing, bounding planes and outline of a sector.
#include <windows.h>
#include <math.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;

    c_Vector3() {}
};

struct s_RenPoly {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    float m_d;                  // +0x30
};

struct s_Portal {
    int m_0;                    // +0x00
    uint m_n;                   // +0x04
    int m_8;                    // +0x08
    s_RenPoly *m_poly;          // +0x0c
    c_Vector3 m_center;         // +0x10
    float m_r;                  // +0x1c
    c_Vector3 m_normal;         // +0x20

    void Render();
};

class c_SEC {
public:
    int m_0;                    // +0x00
    c_SEC *m_orig;              // +0x04
    uint m_n;                   // +0x08
    s_RenPoly *m_poly;          // +0x0c
    c_Vector3 m_center;         // +0x10
    float m_r;                  // +0x1c
    uint m_nPortal;             // +0x20
    s_Portal *m_portal;         // +0x24
    uint m_nPlane;              // +0x28
    void *m_2c;                 // +0x2c  planes
    uint m_nLine;               // +0x30
    void *m_34;                 // +0x34  line vertices
    int m_refs;                 // +0x38

    void Render();
    void M_100e7710();
};

struct s_CalcBSphData {
    c_Vector3 *m_p;             // +0x00
    ulong m_stride;             // +0x04
    ulong m_n;                  // +0x08
};

struct s_SecVtx {
    float x, y, z;
    ulong m_col;
    ulong m_spec;
    float m_u, m_v;
};

struct s_LineVtx {
    c_Vector3 m_pos;
    ulong m_col;
};

struct s_SecPlane {
    c_Vector3 m_n;
    float m_d;
};

class c_RenDev {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60();
    virtual void v64(); virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88();
    virtual void v8c(); virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac(); virtual void vb0();
    virtual void vb4(); virtual void vb8(); virtual void vbc(); virtual void vc0(); virtual void vc4();
    virtual void DrawPrim(void *v, int n, ulong fvf, int type, int a, int b, int c, int d); // +0xc8
    virtual void vcc(); virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec(); virtual void vf0();
    virtual void vf4(); virtual void vf8(); virtual void vfc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118();
    virtual void SetBlend(int a); // +0x11c
};

extern c_RenDev *g_1036f8a0;
extern HANDLE g_110cb9f0;

void COM_message(char *fmt, ...); // 0x101383a0
void LG(ulong lvl, char *fmt, ...); // 0x10138220
void Calculate_BSphere_points(s_CalcBSphData **d, ulong n, ulong iter, c_Vector3 *c, float *r); // 0x10027450

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

// FUNCTION: LOGS 0x100e7210
void s_Portal::Render()
{
    s_SecVtx v[300];
    if (m_n > 100) {
        COM_message("c_SEC_portal::DEV_Render: too many faces");
        return;
    }
    s_SecVtx *d = v;
    for (uint i = 0; i < m_n; i++) {
        for (uint j = 0; j < 3; j++) {
            d->x = m_poly[i].m_v[j].x;
            d->y = m_poly[i].m_v[j].y;
            d->z = m_poly[i].m_v[j].z;
            d->m_col = 0x600000ff;
            d->m_spec = 0;
            d++;
        }
    }
    g_1036f8a0->SetBlend(2);
    g_1036f8a0->DrawPrim(v, m_n, 0x1c2, 4, 0, 6, 1, 1);
    g_1036f8a0->SetBlend(3);
}

// FUNCTION: LOGS 0x100e75a0
void c_SEC::Render()
{
    s_SecVtx v[600];
    if (m_n > 200) {
        COM_message("c_SEC::DEV_Render: too many faces");
        return;
    }
    ulong col;
    if (m_0 & 4) {
        g_1036f8a0->SetBlend(1);
        col = 0x90ff0000;
    } else {
        if (m_0 & 8)
            g_1036f8a0->SetBlend(2);
        else
            g_1036f8a0->SetBlend(1);
        col = 0x9000ff00;
    }
    s_SecVtx *d = v;
    for (uint i = 0; i < m_n; i++) {
        for (uint j = 0; j < 3; j++) {
            d->x = m_poly[i].m_v[j].x;
            d->y = m_poly[i].m_v[j].y;
            d->z = m_poly[i].m_v[j].z;
            d->m_col = col;
            d->m_spec = 0;
            d++;
        }
    }
    g_1036f8a0->DrawPrim(v, m_n, 0x1c2, 4, 0, 6, 1, 1);
    g_1036f8a0->SetBlend(3);
    for (uint k = 0; k < m_nPortal; k++)
        m_portal[k].Render();
    g_1036f8a0->SetBlend(1);
    g_1036f8a0->DrawPrim(m_34, m_nLine >> 1, 0x42, 2, 0, 6, 1, 1);
    g_1036f8a0->SetBlend(3);
}

inline void REN_CalcSphere(s_RenPoly *&poly, uint &num, c_Vector3 *c, float *r)
{
    s_CalcBSphData d;
    s_CalcBSphData *pd;
    c_Vector3 *p = (c_Vector3 *)HeapAlloc(g_110cb9f0, 0, num * sizeof(c_Vector3) * 3);
    d.m_p = p;
    d.m_stride = sizeof(c_Vector3);
    d.m_n = num * 3;
    for (uint i = 0; i < num; i++) {
        *p++ = poly[i].m_v[0];
        *p++ = poly[i].m_v[1];
        *p++ = poly[i].m_v[2];
    }
    pd = &d;
    Calculate_BSphere_points(&pd, 1, 11, c, r);
    BES_FREE(d.m_p);
}

inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline c_Vector3 V_Neg(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}

inline float V_DotIn(const c_Vector3 &a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float V_DotRef(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline c_Vector3 V_Mul(const c_Vector3 &a, float k)
{
    c_Vector3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

inline void V_Normalize(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f) {
        *v = V_Mul(*v, 1.0f / l);
    }
}

#define NEAR1(a, b, e) ((float)fabs((a) - (b)) < (e))

inline int V_SAME(const c_Vector3 &a, const c_Vector3 &b, float e)
{
    return NEAR1(a.x, b.x, e) && NEAR1(a.y, b.y, e) && NEAR1(a.z, b.z, e);
}

// STUB: LOGS 0x100e7710 frame layout, order of the inlined vector code
void c_SEC::M_100e7710()
{
    uint i, j, k;
    REN_CalcSphere(m_poly, m_n, &m_center, &m_r);
    {
        s_SecPlane pl[100];
        uint num = 0;
        for (i = 0; i < m_n; i++) {
            s_SecPlane s;
            s_RenPoly *p = &m_poly[i];
            c_Vector3 a = V_Sub(p->m_v[1], p->m_v[0]);
            c_Vector3 b = V_Sub(p->m_v[2], p->m_v[0]);
            s.m_n = V_Cross(a, b);
            V_Normalize(&s.m_n);
            s.m_d = V_DotIn(s.m_n, p->m_v[0]);
            p->m_n = s.m_n;
            p->m_d = s.m_d;
            // the normal points to the side of the other vertices
            for (j = 0; j < m_n; j++) {
                for (k = 0; k < 3; k++) {
                    float f = V_DotRef(s.m_n, m_poly[j].m_v[k]) - s.m_d;
                    if (fabs(f) > 0.1) {
                        if (f < 0.0f) {
                            s.m_n = V_Neg(s.m_n);
                            s.m_d = V_DotIn(s.m_n, m_poly[i].m_v[0]);
                        }
                        goto done;
                    }
                }
            }
        done:
            for (k = 0; k < num; k++)
                if (V_SAME(pl[k].m_n, s.m_n, 0.001f) && NEAR1(pl[k].m_d, s.m_d, 0.001f))
                    break;
            if (k == num) {
                if (k == 100)
                    LG(1, "c_SEC::CalculateBoundSph: Too many planes 01");
                else
                    pl[num++] = s;
            }
        }
        for (i = 0; i < m_nPortal; i++) {
            if (m_portal[i].m_0 & 1) {
                s_SecPlane s;
                s.m_n = V_Neg(m_portal[i].m_normal);
                s.m_d = V_DotIn(s.m_n, m_portal[i].m_poly->m_v[0]);
                for (k = 0; k < num; k++)
                    if (V_SAME(pl[k].m_n, s.m_n, 0.001f) && NEAR1(pl[k].m_d, s.m_d, 0.001f))
                        break;
                if (k == num) {
                    if (k == 100)
                        LG(1, "c_SEC::CalculateBoundSph: Too many planes 02");
                    else
                        pl[num++] = s;
                }
            }
        }
        BES_FREE(m_2c);
        m_nPlane = num;
        m_2c = HeapAlloc(g_110cb9f0, 0, num * sizeof(s_SecPlane));
        memcpy(m_2c, pl, num * sizeof(s_SecPlane));
    }
    {
        // edges between two faces that do not lie in one plane
        s_LineVtx v[200];
        char e[3][2];
        uint num = 0;
        e[0][0] = 0;
        e[0][1] = 1;
        e[1][0] = 1;
        e[1][1] = 2;
        e[2][0] = 0;
        e[2][1] = 2;
        for (i = 0; i < m_n; i++) {
            for (j = 0; j < 3; j++) {
                c_Vector3 a = m_poly[i].m_v[e[j][0]];
                c_Vector3 b = m_poly[i].m_v[e[j][1]];
                for (k = 0; k < num; k += 2) {
                    if (V_SAME(a, v[k].m_pos, 0.001f) && V_SAME(b, v[k + 1].m_pos, 0.001f))
                        break;
                    if (V_SAME(a, v[k + 1].m_pos, 0.001f) && V_SAME(b, v[k].m_pos, 0.001f))
                        break;
                }
                if (k != num)
                    continue;
                for (uint m = 0; m < m_n; m++) {
                    if (V_SAME(m_poly[m].m_n, m_poly[i].m_n, 0.01f) && NEAR1(m_poly[m].m_d, m_poly[i].m_d, 0.01f))
                        continue;
                    for (uint t = 0; t < 3; t++) {
                        if (V_SAME(m_poly[m].m_v[e[t][0]], a, 0.001f) && V_SAME(m_poly[m].m_v[e[t][1]], b, 0.001f))
                            break;
                        if (V_SAME(m_poly[m].m_v[e[t][1]], a, 0.001f) && V_SAME(m_poly[m].m_v[e[t][0]], b, 0.001f))
                            break;
                    }
                    if (t < 3) {
                        v[num].m_pos = a;
                        v[num].m_col = 0xff888888;
                        num++;
                        v[num].m_pos = b;
                        v[num].m_col = 0xff888888;
                        num++;
                        if (num == 200)
                            goto full;
                        break;
                    }
                }
            }
        }
    full:
        BES_FREE(m_34);
        m_nLine = num;
        m_34 = HeapAlloc(g_110cb9f0, 0, num * sizeof(s_LineVtx));
        memcpy(m_34, v, num * sizeof(s_LineVtx));
    }
}

// logs.dll: physics engine, debug drawing of one object.
#include <math.h>
#include "log_phs.h"

class c_REN_dev {
public:
#define V4(a) virtual void v##a##0(); virtual void v##a##1(); virtual void v##a##2(); virtual void v##a##3();
    V4(00) V4(01) V4(02) V4(03) V4(04) V4(05) V4(06)
    virtual c_Vector3 &GetPos(); // +0x70
    virtual void v074(); virtual void v078(); virtual void v07c();
    V4(08) V4(09) V4(0a) V4(0b)
    virtual void v0c0(); virtual void v0c4();
    virtual void DrawPrim(void *v, int n, ulong fmt, int type, void *tex, int b, int c, int d); // +0xc8
    virtual void v0cc();
    V4(0d) V4(0e) V4(0f) V4(10) V4(11) V4(12)
    virtual void v130(int a); // +0x130
};

extern class c_RenDev *g_1036f8a0;
#define g_1036f8a0 (*(c_REN_dev **)&g_1036f8a0)

struct s_SPO_secRef { void *m_sec; s_SPO_secRef *m_next; };

class c_SPO_Walker {
public:
    int _00[7];
    s_SPO_secRef *m_secs;       // +0x1c
};

void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, unsigned long col, int flag); // 0x100e99a0
int COM_SPO_SectorIsVisible(void *sec); // 0x100fe8b0

struct s_vtxCT { c_Vector3 m_pos; ulong m_col; float m_u, m_v; };
struct s_vtxT { c_Vector3 m_pos; float m_u, m_v; };

__forceinline c_Vector3 Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

__forceinline c_Vector3 Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

__forceinline c_Vector3 AddR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

__forceinline c_Vector3 SubR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

__forceinline c_Vector3 Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

__forceinline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

__forceinline float DotR(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

__forceinline float DistSq(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 d = SubR(a, b); return DotR(d, d); }
__forceinline float DotT(const c_Vector3 &a) { c_Vector3 b = a; return b.Dot(a); }

__forceinline void Scale(c_Vector3 *v, float f)
{
    v->x *= f;
    v->y *= f;
    v->z *= f;
}

__forceinline void Normalize(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f)
        Scale(v, 1.0f / l);
}

// point times matrix, the point by value
__forceinline c_Vector3 MulCoordV(c_Vector3 v, const c_Matrix &m)
{
    c_Vector3 r;
    float w = 1.0f / (m.m[3] * v.x + m.m[7] * v.y + m.m[11] * v.z + m.m[15]);
    r.x = (m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z + m.m[12]) * w;
    r.y = (m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z + m.m[13]) * w;
    r.z = (m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z + m.m[14]) * w;
    return r;
}

__forceinline c_Vector3 CrossW(const c_Vector3 &a, c_Vector3 b) { return Cross(a, b); }

// a: faces and wheels, b: second face or sphere set
// STUB: LOGS 0x100aec30 fld order in the point * matrix and dot product sums
void fs_world::DrawObj(c_PHS_obj *o, bool a, bool b)
{
    int i;
    s_sphere s;

    if (o->m_434) {
        s_SPO_secRef *p;
        for (p = o->m_434->m_secs; p; p = p->m_next)
            if (COM_SPO_SectorIsVisible(p->m_sec) == 1)
                break;
        if (!p)
            return;
    }
    g_1036f8a0->v130(0);
    c_Matrix m = o->m_do->m_nod->RefMat();
    if (a) {
        if (!m_tex0)
            return;
        if (o->m_nFace > 0) {
            for (i = 0; i < o->m_nWheel; i++) {
                c_Vector3 v[2];
                c_Vector3 e, f;
                e = SubR(PHS_MulCoordP(Add(o->m_23c[i], o->m_240[i]), m), PHS_MulCoordP(o->m_23c[i], m));
                Normalize(&e);
                s.m_pos = PHS_MulCoordP(o->m_23c[i], m);
                s.m_r = 0.05f;
                COM_RenderSphere(&s, 4, 0, 0xffffaa, 0);
                // suspension
                v[0] = PHS_MulCoordP(o->m_23c[i], m);
                v[1] = AddR(PHS_MulCoordP(o->m_23c[i], m), Mul(e, o->m_25c[i]));
                g_1036f8a0->DrawPrim(v, 1, 2, 2, 0, 0, 0, 1);
                s.m_pos = AddR(PHS_MulCoordP(o->m_23c[i], m), Mul(e, o->m_25c[i]));
                s.m_r = 0.05f;
                COM_RenderSphere(&s, 4, 0, 0xffffaa, 0);
                // axle
                v[0] = AddR(PHS_MulCoord(o->m_23c[i], m), Mul(e, o->m_25c[i]));
                v[1] = SubR(AddR(s.m_pos, MulCoordV(Add(o->m_23c[i], o->m_248[i]), m)), PHS_MulCoordP(o->m_23c[i], m));
                g_1036f8a0->DrawPrim(v, 1, 2, 2, 0, 0, 0, 1);
                // wheel
                s.m_pos = AddR(PHS_MulCoordP(o->m_23c[i], m), Mul(e, o->m_25c[i]));
                s.m_r = o->m_270[i];
                if (DistSq(g_1036f8a0->GetPos(), s.m_pos) > 100.0f)
                    COM_RenderSphere(&s, 4, 0, 0xaaffff, 0);
                else
                    COM_RenderSphere(&s, 10, 0, 0xaaffff, 0);
            }
            s.m_pos = PHS_MulCoordP(o->m_centerAll, m);
            s.m_r = 0.05f;
            COM_RenderSphere(&s, 4, 0, 0xffffaa, 0);
            s_vtxCT *vtx = (s_vtxCT *)operator new(o->m_nFace * 3 * sizeof(s_vtxCT));
            for (i = 0; i < o->m_nFace; i++) {
                // texture axes in the plane of the face, one texture per 0.1 units
                c_Vector3 e, f;
                e = Sub(o->m_face[i].m_v[2], o->m_face[i].m_v[0]);
                Normalize(&e);
                Scale(&e, 0.1f);
                f = CrossW(CrossW(e, Sub(o->m_face[i].m_v[1], o->m_face[i].m_v[0])), e);
                Normalize(&f);
                Scale(&f, 0.1f);
                vtx[i * 3].m_pos.x = o->m_face[i].m_v[0].x;
                vtx[i * 3].m_pos.y = o->m_face[i].m_v[0].y;
                vtx[i * 3].m_pos.z = o->m_face[i].m_v[0].z;
                vtx[i * 3].m_col = 0x88ffffff;
                vtx[i * 3].m_u = 0;
                vtx[i * 3].m_v = 0;
                vtx[i * 3 + 1].m_pos.x = o->m_face[i].m_v[1].x;
                vtx[i * 3 + 1].m_pos.y = o->m_face[i].m_v[1].y;
                vtx[i * 3 + 1].m_pos.z = o->m_face[i].m_v[1].z;
                vtx[i * 3 + 1].m_col = 0x88ffffff;
                vtx[i * 3 + 1].m_u = DotR(Sub(o->m_face[i].m_v[1], o->m_face[i].m_v[0]), e) / DotR(e, e);
                vtx[i * 3 + 1].m_v = DotR(Sub(o->m_face[i].m_v[1], o->m_face[i].m_v[0]), f) / DotR(f, f);
                vtx[i * 3 + 2].m_pos.x = o->m_face[i].m_v[2].x;
                vtx[i * 3 + 2].m_pos.y = o->m_face[i].m_v[2].y;
                vtx[i * 3 + 2].m_pos.z = o->m_face[i].m_v[2].z;
                vtx[i * 3 + 2].m_col = 0x88ffffff;
                vtx[i * 3 + 2].m_u = DotR(Sub(o->m_face[i].m_v[2], o->m_face[i].m_v[0]), e) / DotR(e, e);
                vtx[i * 3 + 2].m_v = DotR(Sub(o->m_face[i].m_v[2], o->m_face[i].m_v[0]), f) / DotR(f, f);
            }
            g_1036f8a0->DrawPrim(vtx, o->m_nFace, 0x142, 4, m_tex0, 0, 0, 1);
            operator delete(vtx);
        } else {
            s.m_pos = LOG_10012a70(o->m_sph.m_pos, m);
            s.m_r = o->m_sph.m_r;
            if (s.m_r < 0.025f)
                s.m_r = 0.025f;
            const c_Vector3 &e = g_1036f8a0->GetPos().Sub(s.m_pos);
            c_Vector3 e1 = e;
            c_Vector3 e2 = e;
            if (DotR(e1, e2) > 100.0f)
                COM_RenderSphere(&s, 12, 0, 0xffffaa, 0);
            else
                COM_RenderSphere(&s, 12, 0, 0xffffaa, 0);
            if (o->m_sph.m_r > 0.1f) {
                s.m_pos = LOG_10012a70(o->m_centerAll, m);
                s.m_r = 0.05f;
                COM_RenderSphere(&s, 4, 0, 0xffffaa, 0);
            }
        }
    }
    if (!b)
        return;
    if (!m_tex1)
        return;
    if (o->m_tri3) {
        s_vtxT *vtx = (s_vtxT *)operator new(o->m_nTri3 * 3 * sizeof(s_vtxT));
        for (i = 0; i < o->m_nTri3; i++) {
            c_Vector3 e, f, p0, p1, p2;
            p0 = o->m_do->m_nod->ToWorld(o->m_tri3[i].m_v[0]);
            p1 = o->m_do->m_nod->ToWorld(o->m_tri3[i].m_v[1]);
            p2 = o->m_do->m_nod->ToWorld(o->m_tri3[i].m_v[2]);
            e = p2.Sub(p0);
            e.Normalize();
            e.Scale(0.1f);
            f = e.Cross(p1.Sub(p0)).Cross(e);
            f.Normalize();
            f.Scale(0.1f);
            vtx[i * 3].m_pos.x = p0.x;
            vtx[i * 3].m_pos.y = p0.y;
            vtx[i * 3].m_pos.z = p0.z;
            vtx[i * 3].m_u = 0;
            vtx[i * 3].m_v = 0;
            vtx[i * 3 + 1].m_pos.x = p1.x;
            vtx[i * 3 + 1].m_pos.y = p1.y;
            vtx[i * 3 + 1].m_pos.z = p1.z;
            vtx[i * 3 + 1].m_u = p1.Sub(p0).Dot(e) / e.Dot(e);
            vtx[i * 3 + 1].m_v = p1.Sub(p0).Dot(f) / f.Dot(f);
            vtx[i * 3 + 2].m_pos.x = p2.x;
            vtx[i * 3 + 2].m_pos.y = p2.y;
            vtx[i * 3 + 2].m_pos.z = p2.z;
            vtx[i * 3 + 2].m_u = p2.Sub(p0).Dot(e) / e.Dot(e);
            vtx[i * 3 + 2].m_v = p2.Sub(p0).Dot(f) / f.Dot(f);
        }
        g_1036f8a0->DrawPrim(vtx, o->m_nTri3, 0x102, 4, m_tex0, 0, 0, 1);
        operator delete(vtx);
    } else if ((unsigned int)o->m_nSph > 0) {
        for (i = 0; i < o->m_nSph; i++) {
            s.m_pos = LOG_10012a70(o->m_sphs[i].m_pos, m);
            s.m_r = o->m_sphs[i].m_r;
            // fewer segments when far away
            float f = DotT(g_1036f8a0->GetPos().Sub(s.m_pos));
            if (f > 0.0f) {
                f = s.m_r * s.m_r / f * 13333.0f;
                if (f < 4.0f)
                    f = 4.0f;
                else if (f > 12.0f)
                    f = 12.0f;
            } else
                f = 12.0f;
            COM_RenderSphere(&s, (int)f, 0, 0xaaffaa, 0);
        }
    }
}

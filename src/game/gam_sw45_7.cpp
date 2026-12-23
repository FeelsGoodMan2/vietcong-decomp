// Swarm 45, part 7: editor, snapping to the vertices and edges of a model.
#include <windows.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};
struct s_ED_mat { float m[4][4]; };
class c_ED_wnode {
public:
    void GetWorld(s_ED_mat *m);                     // 0x10032ee0
    s_ED_mat *World()
    {
        s_ED_mat w;
        GetWorld(&w);
        return &m_c;
    }
    int _00[3];
    s_ED_mat m_c;
};
class c_ED_mesh {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual unsigned short GetNum(int lod);         // +0x14, number of parts
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual unsigned short GetFaces(unsigned short i, unsigned short **idx); // +0x30, number of triangles
    virtual unsigned short GetVerts(unsigned short i, c_Vector3 **v); // +0x34
};
struct s_ED_nod {
    int m_0;
    c_ED_wnode *m_4;                                // matrix
    int _08[24];
    unsigned short m_68;                            // number of children
    s_ED_nod **m_6c;
    int _70[3];
    int m_7c;                                       // kind, 1: mesh
    c_ED_mesh *m_80;
};
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0
int ED_WorldToScreen(c_Vector3 *p, c_Vector3 *out); // 0x100a0ce0
int ED_ScreenToRay(c_Vector3 *p, c_Vector3 *out);   // 0x100a0f30
int ED_ClipSegment(c_Vector3 *a, c_Vector3 *b, c_Vector3 *p, c_Vector3 *n, c_Vector3 *o1, c_Vector3 *o2); // 0x100a1160

inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Scale(float s, const c_Vector3 &v)
{
    c_Vector3 r;
    r.x = s * v.x;
    r.y = s * v.y;
    r.z = s * v.z;
    return r;
}
inline c_Vector3 V_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Cross(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.z * b.y - a.y * b.z;
    r.y = a.x * b.z - a.z * b.x;
    r.z = a.y * b.x - a.x * b.y;
    return r;
}
inline float V_Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }

static const float s_farV = 1e20f;
static const float s_farE = 1e20f;

inline c_Vector3 ED_ToWorld(c_Vector3 p, c_ED_wnode *n) { return ED_TransformPoint(&p, n->World()); }
inline void V_Dec(c_Vector3 &a, const c_Vector3 &b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}
// Keeps W as the best point when its screen distance is the smallest so far and at most eps.
#define ED_NEARER(W) \
    if (ED_WorldToScreen(&W, &s) == 1) { \
        c_Vector3 e = V_Sub(s, sp); \
        float d = (float)max(fabs(e.x), fabs(e.y)); \
        if (d <= eps && d < best) { \
            best = d; \
            pt = W; \
        } \
    }

// Vertex of a model (and its children) nearest to pos on the screen; only triangles that face the eye.
// STUB: GAME 0x100a24a0 logic complete; register of the vertex matrix pointer and one store order differ
int ED_SnapVertex(s_ED_nod *n, c_Vector3 *pos, c_Vector3 *eye, float eps, c_Vector3 *out)
{
    c_Vector3 sp, s, a, b, c, pt;
    float best;
    unsigned short i, j;
    c_ED_mesh *mesh;
    if (!ED_WorldToScreen(pos, &sp))
        return 0;
    best = s_farV;
    for (i = 0; i < n->m_68; i++) {
        if (n->m_6c[i] && ED_SnapVertex(n->m_6c[i], pos, eye, eps, &a) == 1)
            ED_NEARER(a)
    }
    mesh = n->m_80;
    if (n->m_7c == 1 && mesh) {
        unsigned short num = mesh->GetNum(0);
        for (i = 0; i < num; i++) {
            unsigned short *idx;
            c_Vector3 *verts;
            unsigned short cnt = mesh->GetFaces(i, &idx);
            mesh->GetVerts(i, &verts);
            for (j = 0; j < cnt * 3; j += 3) {
                a = ED_ToWorld(verts[idx[j]], n->m_4);
                b = ED_ToWorld(verts[idx[j + 1]], n->m_4);
                c = ED_ToWorld(verts[idx[j + 2]], n->m_4);
                c_Vector3 e1 = V_Sub(b, a);
                s = V_Sub(c, a);
                if (V_Dot(V_Sub(*eye, a), V_Cross(s, e1)) < 0.0f) {
                    ED_NEARER(a)
                    ED_NEARER(b)
                    ED_NEARER(c)
                }
            }
        }
        if (best != s_farV) {
            if (out)
                *out = pt;
            return 1;
        }
    } else if (!(best > eps)) {
        if (out)
            *out = pt;
        return 1;
    }
    return 0;
}

// Point on the edges of a model (and its children) nearest to pos on the screen. dist and dir (view direction)
// give the near plane the edges are cut with.
// STUB: GAME 0x100a2b10 logic complete; two stack slots swapped, register of the matrix pointer
int ED_SnapEdge(s_ED_nod *n, c_Vector3 *pos, c_Vector3 *eye, float dist, c_Vector3 *dir, float eps, c_Vector3 *out)
{
    c_Vector3 sp, s, pt, d, nn;
    c_Vector3 t[4];
    c_Vector3 seg[4];                               // three uncut edges need six: the original runs over here
    float best, m;
    unsigned short i, j;
    c_ED_mesh *mesh;
    if (!ED_WorldToScreen(pos, &sp))
        return 0;
    best = s_farE;
    for (i = 0; i < n->m_68; i++) {
        if (n->m_6c[i] && ED_SnapEdge(n->m_6c[i], pos, eye, dist, dir, eps, &seg[0]) == 1 && ED_WorldToScreen(&seg[0], &s) == 1) {
            d = V_Sub(s, sp);
            m = (float)max(fabs(d.x), fabs(d.y));
            if (m <= eps && m < best) {
                best = m;
                pt = seg[0];
            }
        }
    }
    mesh = n->m_80;
    if (n->m_7c == 1 && mesh) {
        unsigned short num = mesh->GetNum(0);
        for (i = 0; i < num; i++) {
            unsigned short *idx;
            c_Vector3 *verts;
            unsigned short cnt = mesh->GetFaces(i, &idx);
            mesh->GetVerts(i, &verts);
            for (j = 0; j < cnt * 3; j += 3) {
                t[0] = ED_ToWorld(verts[idx[j]], n->m_4);
                t[1] = ED_ToWorld(verts[idx[j + 1]], n->m_4);
                t[2] = ED_ToWorld(verts[idx[j + 2]], n->m_4);
                c_Vector3 e1 = V_Sub(t[1], t[0]);
                s = V_Sub(t[2], t[0]);
                nn = V_Cross(s, e1);
                d = V_Sub(*eye, t[0]);
                if (V_Dot(d, nn) < 0.0f) {
                    int k;
                    int num2 = 0;
                    t[3] = t[0];
                    nn = V_Add(V_Scale(dist, *dir), *eye);
                    for (k = 1; k < 4; k++)
                        if (ED_ClipSegment(&t[k - 1], &t[k], &nn, dir, &seg[num2], &seg[num2 + 1]) == 1)
                            num2 += 2;
                    for (k = 0; k < num2; k += 2) {
                        c_Vector3 a, b;
                        ED_WorldToScreen(&seg[k], &a);
                        ED_WorldToScreen(&seg[k + 1], &b);
                        // Nearest point of the segment on the screen.
                        c_Vector3 ab = V_Sub(b, a);
                        float len = V_Dot(ab, ab);
                        if (len > 0.0f && (m = -V_Dot(V_Sub(a, sp), ab)) > 0.0) {
                            if (m >= len)
                                d = b;
                            else
                                d = V_Add(V_Scale(m / len, ab), a);
                        } else
                            d = a;
                        s = d;
                        V_Dec(d, sp);
                        if (fabs(d.x) > fabs(d.y))
                            m = (float)fabs(d.x);
                        else
                            m = (float)fabs(d.y);
                        if (m <= eps && m < best) {
                            // Back to the edge: cut it with the plane through the eye that holds the ray.
                            ED_ScreenToRay(&s, &d);
                            s = V_SubV(seg[k + 1], seg[k]);
                            nn = V_Cross(d, V_Cross(d, s));
                            float den = V_Dot(nn, s);
                            if (den != 0.0f) {
                                float u = -(V_Dot(nn, V_SubV(seg[k], *eye)) / den);
                                pt = V_Add(V_Scale(u, s), seg[k]);
                                best = m;
                            }
                        }
                    }
                }
            }
        }
        if (best != s_farE) {
            if (out)
                *out = pt;
            return 1;
        }
    } else if (!(best > eps)) {
        if (out)
            *out = pt;
        return 1;
    }
    return 0;
}

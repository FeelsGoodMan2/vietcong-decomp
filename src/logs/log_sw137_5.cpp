// logs.dll: physics engine, move and turn the scene node of a dynamic object (com_phs.cpp).
#include <string.h>
#include "log_phs.h"

class c_LogMat4 : public c_Matrix {
public:
    c_LogMat4() {}
    void Identity(); // 0x1002e4c0
    c_LogMat4 Mult(const c_Matrix &b); // 0x100129e0
    c_LogMat4 &Mul(float *b); // 0x1004c980
    void M_100a3090(float x, float y, float z); // 0x100a3090
};

struct s_PhsEng {
    bool M_100d6600(c_PHS_obj *o); // 0x100d6600
};

extern fs_world g_10f1f658;

struct s_LogNodeF {
    void M_100a33a0(); // 0x100a33a0
};

static inline void Unit4(c_LogMat4 *t)
{
    memset(t, 0, sizeof(*t));
    t->m[0] = t->m[5] = t->m[10] = t->m[15] = 1.0f;
}

static __forceinline c_LogMat4 Mul4(const c_Matrix &src, const c_Matrix &b)
{
    c_Matrix a = src;
    c_LogMat4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i * 4 + j] += a.m[i * 4 + k] * b.m[k * 4 + j];
    return r;
}

static __forceinline c_LogMat4 Inverse4(const c_Matrix &src)
{
    c_Matrix m = src;
    c_LogMat4 r;
    int idx[4];
    float col[4];
    float d;
    LOG_100a3180(&m, idx, &d);
    for (int i = 0; i < 4; i++) {
        memset(col, 0, sizeof(col));
        col[i] = 1.0f;
        LOG_100250a0(&m, idx, col);
        for (int j = 0; j < 4; j++)
            r.m[j * 4 + i] = col[j];
    }
    return r;
}

static inline void SetPosI(c_LogNode *n, float x, float y, float z)
{
    n->m_trs->m_pos.x = x;
    n->m_trs->m_pos.y = y;
    n->m_trs->m_pos.z = z;
    n->m_flags |= 4;
}

static inline void SetRotI(c_LogNode *n, float x, float y, float z)
{
    n->m_trs->m_rot.x = x;
    n->m_trs->m_rot.y = y;
    n->m_trs->m_rot.z = z;
    n->m_flags |= 4;
}

static inline void AddX(c_LogNode *n, float f) { n->m_trs->m_pos.x += f; n->m_flags |= 4; }
static inline void AddY(c_LogNode *n, float f) { n->m_trs->m_pos.y += f; n->m_flags |= 4; }
static inline void AddZ(c_LogNode *n, float f) { n->m_trs->m_pos.z += f; n->m_flags |= 4; }

static __forceinline c_LogMat4 MulNod(const c_Matrix &src, const c_Matrix &b)
{
    c_Matrix a = src;
    c_LogMat4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++) {
                float f = b.m[k * 4 + j];
                r.m[i * 4 + j] += f * a.m[i * 4 + k];
            }
    return r;
}

static __forceinline c_LogNode *NodeParent(c_LogNode *n)
{
    return n->m_parent;
}

static __forceinline c_LogMat4 InvWorldMat(c_LogNode *n)
{
    return Inverse4(n->M_100087b0());
}

static __forceinline void MarkOld(c_LogNode *n) { n->m_flags |= 4; }
static __forceinline float PosX(c_LogNode *n) { return n->m_trs->m_pos.x; }
static __forceinline float PosY(c_LogNode *n) { return n->m_trs->m_pos.y; }
static __forceinline float PosZ(c_LogNode *n) { return n->m_trs->m_pos.z; }
static __forceinline void SetX(c_LogNode *n, float f) { n->m_trs->m_pos.x = f; MarkOld(n); }
static __forceinline void SetY(c_LogNode *n, float f) { n->m_trs->m_pos.y = f; MarkOld(n); }
static __forceinline void SetZ(c_LogNode *n, float f) { n->m_trs->m_pos.z = f; MarkOld(n); }

// FUNCTION: LOGS 0x100a2ca0
void LOG_100a2ca0(c_PHS_do *d, c_Vector3 *v)
{
    if (((s_PhsEng *)&g_10f1f658)->M_100d6600(d->m_obj) == 1) {
        if (NodeParent(d->m_nod)) {
            c_LogMat4 t;
            t.Identity();
            t.m[12] = v->x;
            t.m[13] = v->y;
            t.m[14] = v->z;
            c_LogMat4 w = MulNod(d->m_nod->RefMatC(), t);
            c_LogMat4 inv = InvWorldMat(NodeParent(d->m_nod));
            w.Mul(inv.m);
            d->m_nod->SetPos(w.m[12], w.m[13], w.m[14]);
        }
        else {
            c_Vector3 p;
            p = *v;
            SetX(d->m_nod, PosX(d->m_nod) + p.x);
            SetY(d->m_nod, PosY(d->m_nod) + p.y);
            SetZ(d->m_nod, PosZ(d->m_nod) + p.z);
        }
        g_10f1f658.UpdateFaces(d->m_obj, true);
    }
    else {
        c_LogMat4 t;
        Unit4(&t);
        t.M_100a3090(v->x, v->y, v->z);
        c_LogMat4 w = ((c_LogMat4 *)&d->m_nod->M_100087b0())->Mult(t);
        c_LogNode *n = d->m_nod;
        n->M_100087b0();
        n->m_mat = w;
        ((s_LogNodeF *)d->m_nod)->M_100a33a0();
        g_10f1f658.UpdateFaces(d->m_obj, true);
    }
}

static __forceinline c_LogMat4 Mul4b(const c_Matrix &src, const c_Matrix &b)
{
    c_Matrix a = src;
    c_LogMat4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++) {
                float t = b.m[k * 4 + j];
                r.m[i * 4 + j] += t * a.m[i * 4 + k];
            }
    return r;
}

static __forceinline c_LogNode *ParentOf(c_LogNode *n)
{
    return n->m_parent;
}

static __forceinline c_LogMat4 InverseWorld(c_LogNode *n)
{
    return Inverse4(n->M_100087b0());
}

// FUNCTION: LOGS 0x100a33f0
void LOG_100a33f0(c_PHS_do *d, c_Matrix *m)
{
    if (((s_PhsEng *)&g_10f1f658)->M_100d6600(d->m_obj) == 1) {
        c_LogMat4 w = Mul4b(d->m_nod->RefMatC(), *m);
        if (ParentOf(d->m_nod))
            w.Mul((float *)&InverseWorld(ParentOf(d->m_nod)));
        float rx, ry, rz, sx, sy, sz, px, py, pz;
        LOG_1000f570(&w, &rx, &ry, &rz, &sx, &sy, &sz, &px, &py, &pz);
        SetPosI(d->m_nod, px, py, pz);
        SetRotI(d->m_nod, rx, ry, rz);
    } else {
        c_LogMat4 w = ((c_LogMat4 *)&d->m_nod->M_100087b0())->Mult(*m);
        c_LogNode *n = d->m_nod;
        n->M_100087b0();
        n->m_mat = w;
        ((s_LogNodeF *)d->m_nod)->M_100a33a0();
    }
}

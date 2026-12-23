// logs.dll: physics world, object tree, octree cells (fs_world, first part).
#include "log_phs.h"

c_COM_ColMat *COM_Mat_Reindex_GetNew(c_COM_ColMat *old); // 0x10040180

// FUNCTION: LOGS 0x100aad10
int c_PHS_obj::AddForce(c_Vector3 p, float f)
{
    if (m_nForce < 20) {
        m_force[m_nForce] = p;
        m_forceVal[m_nForce] = f;
        m_nForce++;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x100ab4e0
c_PHS_obj *c_PHS_obj::AddChild(c_PHS_obj *o)
{
    int i;
    for (i = 0; i < m_nChild; i++)
        if (m_child[i] == o)
            return o;
    c_PHS_obj **old = m_child;
    m_child = new c_PHS_obj *[m_nChild + 1];
    for (i = 0; i < m_nChild; i++)
        m_child[i] = old[i];
    m_child[i] = o;
    o->m_parent = this;
    m_nChild++;
    if (old)
        delete[] old;
    c_Vector3 c;
    float mass, r;
    GetSphere(&c, &mass, &r, -1);
    SetSphere(&c, mass, r, 0);
    return o;
}

// FUNCTION: LOGS 0x100ab5c0
c_PHS_obj *c_PHS_obj::RemoveChild(c_PHS_obj *o)
{
    int k = -1;
    int i;
    for (i = 0; i < m_nChild; i++) {
        if (m_child[i] == o) {
            k = i;
            break;
        }
    }
    if (k == -1)
        return 0;
    m_child[k]->m_parent = 0;
    if (m_nChild == 1) {
        delete[] m_child;
        m_child = 0;
        m_nChild = 0;
    } else {
        c_PHS_obj **old = m_child;
        m_child = new c_PHS_obj *[m_nChild - 1];
        for (i = 0; i < k; i++)
            m_child[i] = old[i];
        for (i = k + 1; i < m_nChild; i++)
            m_child[i - 1] = old[i];
        m_nChild--;
        if (old)
            delete[] old;
    }
    c_Vector3 c;
    float mass, r;
    GetSphere(&c, &mass, &r, -1);
    SetSphere(&c, mass, r, 0);
    o->GetSphere(&c, &mass, &r, -1);
    o->SetSphere(&c, mass, r, 0);
    return o;
}

// FUNCTION: LOGS 0x100ac9d0
int PHS_FreeUnlisted(c_PHS_obj *o)
{
    if (o->m_flags & 2) {
        delete o;
        return 1;
    }
    return 0;
}

// STUB: LOGS 0x100aca00 registers of i and old swapped (ebx/ebp), zero compared through n
c_PHS_cell *c_PHS_cell::Add(int i)
{
    int mask = m_mask;
    if (mask & (1 << i)) {
        if (m_child) {
            int k = 0;
            int n = 0;
            for (; k < i; k++)
                n += (mask & (1 << k)) >> k;
            return m_child[n];
        }
        return 0;
    }
    int n = 0;
    c_PHS_cell **old = m_child;
    if (old == 0) {
        m_child = new c_PHS_cell *[1];
        m_child[n] = new c_PHS_cell;
        m_child[n]->m_parent = this;
        m_num = 1;
        m_mask = 1 << i;
        return m_child[n];
    }
    int k;
    for (k = 0; k < i; k++)
        n += (mask & (1 << k)) >> k;
    m_child = new c_PHS_cell *[m_num + 1];
    for (k = 0; k < n; k++)
        m_child[k] = old[k];
    m_child[n] = new c_PHS_cell;
    m_child[n]->m_parent = this;
    for (k = n; k < m_num; k++)
        m_child[k + 1] = old[k];
    m_num++;
    m_mask += 1 << i;
    delete[] old;
    return m_child[n];
}

// FUNCTION: LOGS 0x100acb80
void c_PHS_cell::Remove(int i)
{
    c_PHS_cell **old = m_child;
    if (!old)
        return;
    int mask = m_mask;
    if (!(mask & (1 << i)))
        return;
    int k = 0;
    int n = 0;
    for (; k < i; k++)
        n += (mask & (1 << k)) >> k;
    if (m_num == 1) {
        m_child = 0;
        m_num = 0;
        m_mask = 0;
    } else {
        m_child = new c_PHS_cell *[m_num - 1];
        for (k = 0; k < n; k++)
            m_child[k] = old[k];
        for (k = n + 1; k < m_num; k++)
            m_child[k - 1] = old[k];
        m_num--;
        m_mask -= 1 << i;
    }
    old[n]->Clear();
    delete old[n];
    delete[] old;
}

// FUNCTION: LOGS 0x100acce0
c_PHS_cell *c_PHS_cell::Get(int i)
{
    if (m_child) {
        int mask = m_mask;
        if (mask & (1 << i)) {
            int k = 0;
            int n = 0;
            for (; k < i; k++)
                n += (mask & (1 << k)) >> k;
            return m_child[n];
        }
    }
    return 0;
}

inline c_Vector3 operator+(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline c_Vector3 operator*(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

// Child cell the box a..b fits into, 0 when it crosses the middle: 0..7, else 8.
// FUNCTION: LOGS 0x100acd30
int PHS_CellOf(c_Vector3 *a, c_Vector3 *b, c_Vector3 *lo, c_Vector3 *hi)
{
    c_Vector3 c = (*lo + *hi) * 0.5f;
    if (b->x < c.x) {
        if (b->y < c.y) {
            if (b->z < c.z)
                return 0;
            if (a->z >= c.z)
                return 4;
        } else if (a->y >= c.y) {
            if (b->z < c.z)
                return 3;
            if (a->z >= c.z)
                return 7;
        }
    } else if (a->x >= c.x) {
        if (b->y < c.y) {
            if (b->z < c.z)
                return 1;
            if (a->z >= c.z)
                return 5;
        } else if (a->y >= c.y) {
            if (b->z < c.z)
                return 2;
            if (a->z >= c.z)
                return 6;
        }
    }
    return 8;
}

inline void PHS_ClearSounds(fs_world *w)
{
    for (int i = 0; i < 23; i++) {
        for (int j = 0; j < 23; j++) {
            w->m_snd[i][j] = 0;
            w->m_snd2[i][j] = 0;
            w->m_snd3[i][j] = 0;
            w->m_sndB[i][j] = 0;
            w->m_sndB2[i][j] = 0;
            w->m_sndB3[i][j] = 0;
        }
    }
    for (int k = 0; k < 23; k++) {
        w->m_matSnd[k].m_loop = 0;
        w->m_matSnd[k].m_loop2 = 0;
    }
    w->m_1908 = 0;
}

// FUNCTION: LOGS 0x100acec0
fs_world::fs_world()
{
    m_root = 0;
    m_all = 0;
    m_depth = 0;
    m_outside = 0;
    m_30 = 0;
    m_34 = 0;
    m_gravity = -10.0f;
    PHS_ClearSounds(this);
    m_tex0 = 0;
    m_tex1 = 0;
}

// FUNCTION: LOGS 0x100acf40
void fs_world::Release()
{
    if (m_root) {
        m_root->Clear();
        delete m_root;
    }
    m_root = 0;
    m_all = 0;
    m_depth = 0;
    while (m_outside) {
        c_PHS_obj *o = m_outside;
        m_outside = o->m_next;
        delete o;
    }
    m_30 = 0;
    m_34 = 0;
    m_gravity = -10.0f;
    PHS_ClearSounds(this);
}

// FUNCTION: LOGS 0x100add30
void fs_world::ReindexMats(c_PHS_obj *o)
{
    int i;
    o->m_mat = COM_Mat_Reindex_GetNew(o->m_mat);
    if (o->m_faceMat) {
        for (i = 0; i < o->m_nFace; i++)
            o->m_faceMat[i] = COM_Mat_Reindex_GetNew(o->m_faceMat[i]);
    }
    if (o->m_tri3Mat) {
        for (i = 0; i < o->m_nTri3; i++)
            o->m_tri3Mat[i] = COM_Mat_Reindex_GetNew(o->m_tri3Mat[i]);
    }
}

// FUNCTION: LOGS 0x100addd0
int fs_world::Init(s_PHS_Init *p)
{
    m_box = p->m_box;
    m_depth = p->m_depth;
    m_root = new c_PHS_cell;
    LoadSounds();
    return 0;
}

// STUB: LOGS 0x100ae9b0 one byte: cell->Remove(i) takes this from the parent register
int fs_world::Remove(c_PHS_obj *o)
{
    if (!m_root || !o || (o->m_flags & 2))
        return 0;
    if (!o->m_cell) {
        if (m_outside == o)
            m_outside = o->m_next;
        if (o->m_prev)
            o->m_prev->m_next = o->m_next;
        if (o->m_next)
            o->m_next->m_prev = o->m_prev;
    } else {
        c_PHS_cell *cell = o->m_cell;
        o->m_cell->Unlink(o);
        int i;
        for (i = 0; i < 8; i++)
            if (cell->Child(i))
                break;
        c_PHS_cell *parent = cell->m_parent;
        while (parent && !cell->m_first && i == 8) {
            for (i = 0; i < 8; i++) {
                if (parent->Child(i) == cell) {
                    cell = parent;
                    cell->Remove(i);
                    break;
                }
            }
            for (i = 0; i < 8; i++)
                if (cell->Child(i))
                    break;
            parent = cell->m_parent;
        }
    }
    if (m_all == o)
        m_all = o->m_allNext;
    if (o->m_allPrev)
        o->m_allPrev->m_allNext = o->m_allNext;
    if (o->m_allNext)
        o->m_allNext->m_allPrev = o->m_allPrev;
    delete o;
    return 0;
}

// FUNCTION: LOGS 0x100aebe0
void fs_world::SetParent(c_PHS_obj *o, c_PHS_obj *parent)
{
    if (o) {
        if (o->m_parent)
            o->m_parent->RemoveChild(o);
        if (parent)
            parent->AddChild(o);
    }
}

// logs.dll: BES node search functions, lightmap load, sector lists.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_NOD;

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    float m_mat[16];            // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
    void GetScale(c_Vector3 *out); // 0x10008670
    int IsFlag8(); // 0x10008770
};

extern HANDLE g_110cb9f0;

inline void *BES_Alloc(unsigned int size)
{
    return HeapAlloc(g_110cb9f0, 0, size);
}

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0


struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    void *m_faces;              // +0x48
    int _4c;
    unsigned __int64 m_hash;    // +0x50
    unsigned long m_flags;      // +0x58
    int _5c[2];
    float m_radius;             // +0x64
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    s_NOD *m_entity;            // +0x70
    int _74;
    int m_script;               // +0x78
    unsigned long m_type;       // +0x7c
    void *m_data;               // +0x80
    void *m_84;                 // +0x84
    int _88[3];
    void *m_bounds;             // +0x94
    int _98[2];
};


struct s_SecItem {
    void *m_sector;             // +0x00
    s_SecItem *m_next;          // +0x04
};

struct s_SecNodItem {
    int _00[4];
    s_SecNodItem *m_next;       // +0x10
};

struct s_SpoItem {
    int _00;
    void *m_item;               // +0x04
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
};

struct s_LODlist {
    int _00;
    unsigned int m_n;           // +0x04
    int _08;
    struct I3D_obj **m_lod;     // +0x0c
};

struct s_sphere;

struct I3D_objData {
    unsigned long m_flags;      // +0x04
    s_NOD *m_nod;               // +0x08
    int _0c[2];
    int m_14;                   // +0x14
    s_LODlist *m_lods;          // +0x18
    int _1c[2];
    int m_24;                   // +0x24
    int m_28;                   // +0x28
    s_sphere *m_bsph;           // +0x2c
    int _30[2];
    s_SecNodItem *m_38;         // +0x38
    s_SecItem *m_sec;           // +0x3c
    s_SpoItem *m_40;            // +0x40
};

class I3D_objV {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void Set(int what, void *v); // +0x2c
};

struct I3D_obj : public I3D_objV, public I3D_objData {
};

struct s_LMload {
    char *m_dir;
    unsigned long m_id;
    int m_8;
};

// FUNCTION: LOGS 0x10016720
void BES_NOD_LM_Load(char *dir, s_NOD *n, unsigned long id, int rec, unsigned long mask)
{
    unsigned int i;
    s_LMload info;
    if (n->m_type == 1) {
        I3D_obj *o = (I3D_obj *)n->m_data;
        if (o) {
            switch (o->m_14) {
            case 2:
                break;
            default:
                info.m_id = id;
                info.m_dir = dir;
                if ((o->m_flags & mask) && !o->m_24)
                    o->Set(10, &info);
                if (o->m_14 == 1) {
                    s_LODlist *l = o->m_lods;
                    for (i = 1; i < l->m_n; i++)
                        l->m_lod[i]->Set(10, &info);
                }
            }
        }
    }
    if (rec) {
        for (i = 0; i < n->m_nChild; i++)
            if (!id || !(n->m_child[i]->m_flags & 8))
                BES_NOD_LM_Load(dir, n->m_child[i], id, 1, mask);
    }
}

int LOG_10138670(char *a, char *b, unsigned long n); // 0x10138670
int LOG_10138610(char *a, char *b); // 0x10138610

// FUNCTION: LOGS 0x100167f0
s_NOD *BES_FindNodNameBegin(s_NOD *n, char *name, unsigned long len, int one, int stop)
{
    if (LOG_10138670(n->m_name, name, len))
        return n;
    if (!stop) {
        if (one)
            stop = 1;
        for (unsigned int i = 0; i < n->m_nChild; i++) {
            if (!(n->m_child[i]->m_flags & 8)) {
                s_NOD *r = BES_FindNodNameBegin(n->m_child[i], name, len, one, stop);
                if (r)
                    return r;
            }
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10016870
void BES_FindNodNameBegin(s_NOD *n, char *name, unsigned long len, s_NOD **out, unsigned long *cnt, unsigned long max, int one, int stop)
{
    if (LOG_10138670(n->m_name, name, len)) {
        if (out) {
            if (*cnt < max) {
                out[*cnt] = n;
                (*cnt)++;
            }
        } else
            (*cnt)++;
    }
    if (!stop) {
        if (one)
            stop = 1;
        for (unsigned int i = 0; i < n->m_nChild; i++)
            if (!(n->m_child[i]->m_flags & 8))
                BES_FindNodNameBegin(n->m_child[i], name, len, out, cnt, max, one, stop);
    }
}

// FUNCTION: LOGS 0x10016910
void BES_FindNodNameBeginEntity(s_NOD *n, char *name, unsigned long len, s_NOD **out, unsigned long *cnt, unsigned long max)
{
    if (LOG_10138670(n->m_name, name, len)) {
        if (out) {
            if (*cnt < max) {
                out[*cnt] = n;
                (*cnt)++;
            }
        } else
            (*cnt)++;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        if (n->m_child[i]->m_flags & 8)
            BES_FindNodNameBeginEntity(n->m_child[i], name, len, out, cnt, max);
}

struct s_REN_spwiz {
    int m_0[5];
};

extern s_REN_spwiz g_1018c978;

// FUNCTION: LOGS 0x10016c70
void REN_SetSpWiz(s_REN_spwiz *p)
{
    g_1018c978 = *p;
}

// FUNCTION: LOGS 0x10016c90
s_NOD *BES_GetChild(s_NOD *n, char *name)
{
    for (unsigned int i = 0; i < n->m_nChild; i++)
        if (LOG_10138610(n->m_child[i]->m_name, name))
            return n->m_child[i];
    return 0;
}

// FUNCTION: LOGS 0x10016ce0
s_NOD *BES_GetNod(s_NOD *n, char *name)
{
    if (LOG_10138610(n->m_name, name))
        return n;
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        s_NOD *r = BES_GetNod(n->m_child[i], name);
        if (r)
            return r;
    }
    return 0;
}

// FUNCTION: LOGS 0x10016d30
s_NOD *BES_GetNodEntity(s_NOD *n, char *name)
{
    if (LOG_10138610(n->m_name, name))
        return n;
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        if (n->m_child[i]->m_flags & 8) {
            s_NOD *r = BES_GetNodEntity(n->m_child[i], name);
            if (r)
                return r;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10016d90
s_NOD *BES_NOD_FindParentScript(s_NOD *n)
{
    while (n) {
        if (n->m_script)
            return n;
        if (n->m_flags & 8)
            return 0;
        n = n->m_parent;
    }
    return 0;
}

class c_PHS_do;

// FUNCTION: LOGS 0x10016db0
c_PHS_do *BES_GetFirstDobj(s_NOD *n)
{
    if (n->_88[1])
        return (c_PHS_do *)n->_88[1];
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        c_PHS_do *r = BES_GetFirstDobj(n->m_child[i]);
        if (r)
            return r;
    }
    return 0;
}

// FUNCTION: LOGS 0x10017ea0
s_NOD *BES_NOD_GetEntity(s_NOD *n, char *name)
{
    if (LOG_10138610(n->m_name, name))
        return n;
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        if (n->m_child[i]->m_flags & 8) {
            s_NOD *r = BES_NOD_GetEntity(n->m_child[i], name);
            if (r)
                return r;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10017f00
s_NOD *BES_NOD_GetSubEntity(s_NOD *n, char *name)
{
    if (LOG_10138610(n->m_name, name))
        return n;
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        s_NOD *r = BES_NOD_GetSubEntity(n->m_child[i], name);
        if (r)
            return r;
    }
    return 0;
}

// FUNCTION: LOGS 0x10017f50
void BES_NOD_SetI3DobjFlags(s_NOD *n, unsigned long flags)
{
    if (n->m_type == 1)
        ((I3D_obj *)n->m_data)->m_flags |= flags;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_NOD_SetI3DobjFlags(n->m_child[i], flags);
}

// FUNCTION: LOGS 0x10017f90
void BES_NOD_Set_WorldBsph(s_NOD *n, s_sphere *s)
{
    if (n->m_type == 1)
        ((I3D_obj *)n->m_data)->m_bsph = s;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_NOD_Set_WorldBsph(n->m_child[i], s);
}

// FUNCTION: LOGS 0x10017fd0
s_NOD *BES_GetParentEntity(s_NOD *n)
{
    while (!(n->m_flags & 8)) {
        if (!n->m_parent)
            break;
        n = n->m_parent;
    }
    return n;
}

extern void (__cdecl *g_1018f094)(struct s_NOD *,int,void *);
#define g_1018f094 (*(s_NOD *(**)(s_NOD *n, unsigned long msg, void *arg))&g_1018f094)

void LOG_100fea50(void *sector, I3D_obj *o); // 0x100fea50
void *LOG_100fe5c0(void *sector, I3D_obj *o, int a, int *b); // 0x100fe5c0
void LOG_100fbcf0(I3D_obj *o); // 0x100fbcf0

// FUNCTION: LOGS 0x10018a30
void BES_UpdateSecList(s_NOD *n)
{
    if (n->m_flags & 0x80000)
        return;
    if (n->m_type == 1) {
        I3D_obj *o = (I3D_obj *)n->m_data;
        if (o && o->m_14 != 2) {
            if (!o->m_38) {
                s_NOD *p = n;
                while (p) {
                    if (p->m_flags & 0x200)
                        break;
                    p = p->m_parent;
                }
                if (!p)
                    o->Set(0x20, 0);
            } else {
                s_SecItem *l = o->m_sec;
                while (l) {
                    o->m_sec = l->m_next;
                    if (o->m_40)
                        LOG_100fea50(l->m_sector, o);
                    if (l)
                        HeapFree(g_110cb9f0, 0, l);
                    l = o->m_sec;
                }
                s_SecNodItem *it = o->m_38;
                while (it) {
                    o->m_38 = it->m_next;
                    s_NOD *s = g_1018f094(0, 8, it);
                    if (s && s->m_type == 0xd) {
                        if (o->m_40)
                            o->m_40->m_item = LOG_100fe5c0(*(void **)s->m_data, o, o->m_40->m_8, &o->m_40->m_c);
                        s_SecItem *e = (s_SecItem *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SecItem));
                        e->m_sector = *(void **)s->m_data;
                        e->m_next = o->m_sec;
                        o->m_sec = e;
                    }
                    if (it)
                        HeapFree(g_110cb9f0, 0, it);
                    it = o->m_38;
                }
                LOG_100fbcf0(o);
            }
        }
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_UpdateSecList(n->m_child[i]);
}

void LOG_10018bb0(s_NOD *n, int under);

inline void FillUnderSectorIn(s_NOD *n, int under)
{
    if (n->m_type == 0xd)
        under = 1;
    if (under)
        n->m_flags |= 0x80000;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        LOG_10018bb0(n->m_child[i], under);
}

// FUNCTION: LOGS 0x10018bb0
void LOG_10018bb0(s_NOD *n, int under)
{
    if (n->m_type == 0xd)
        under = 1;
    if (under)
        n->m_flags |= 0x80000;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        LOG_10018bb0(n->m_child[i], under);
}

// FUNCTION: LOGS 0x10018c00
void BES_Fill_FL_UNDERSECTOR(s_NOD *n)
{
    FillUnderSectorIn(n, 0);
}

// FUNCTION: LOGS 0x10018c80
s_NOD *BES_FindSubEntity(s_NOD *n, unsigned __int64 hash)
{
    if (n->m_hash == hash)
        return n;
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        if (!(n->m_child[i]->m_flags & 8)) {
            s_NOD *r = BES_FindSubEntity(n->m_child[i], hash);
            if (r)
                return r;
        }
    }
    return 0;
}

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

// logs.dll: world sector user data, LOD lists, instance lists, cameras.

struct s_lig_scene_lighting {
    c_Vector3 m_dir;            // +0x00
    c_Vector3 m_c;              // +0x0c
    c_Vector3 m_18;             // +0x18
};

struct s_COM_SceneLightFog {
    int m_mode;                 // +0x00
    int _04;
    unsigned long m_color;      // +0x08
    float m_near;               // +0x0c
    float m_far;                // +0x10
};

struct s_SectorUserData {
    void *m_sector;             // +0x00
    int m_4;                    // +0x04
    c_Vector3 m_8;              // +0x08
    int m_14;                   // +0x14
    c_Vector3 m_18;             // +0x18
    c_Vector3 m_24;             // +0x24
    int m_30;                   // +0x30
    float m_34, m_38, m_3c;     // +0x34
    float m_near;               // +0x40
    float m_far;                // +0x44
};

struct s_NOD;

struct s_LODlist {
    int _00;
    unsigned int m_n;           // +0x04
    int _08;
    struct s_I3Dobj **m_lod;    // +0x0c
};

struct s_LODnods {
    int _00;
    unsigned int m_n;           // +0x04
    int _08;
    s_NOD **m_nod;              // +0x0c
};

struct s_I3Dobj {
    int _00[2];
    s_NOD *m_nod;               // +0x08
    int _0c[2];
    int m_14;                   // +0x14
    s_LODlist *m_lods;          // +0x18
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    c_POS *m_pos;               // +0x04
    char m_name[64];            // +0x08
    void *m_faces;              // +0x48
    int _4c[3];
    unsigned long m_flags;      // +0x58
    int _5c[3];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    s_NOD *m_entity;            // +0x70
    int _74;
    int m_script;               // +0x78
    unsigned long m_type;       // +0x7c
    void *m_data;               // +0x80
};

extern s_NOD *g_10240f28;

void *SPO_GetSectorUserData(void *s); // 0x100ffdd0
void *SPO_SetSectorUserData(void *s, void *d); // 0x100ffde0
s_COM_SceneLightFog *COM_REN_GetSceneLightFog(); // 0x100e9f80
s_lig_scene_lighting *COM_REN_GetSceneLighting(); // 0x100e9600

// FUNCTION: LOGS 0x10004f10
int BES_NOD_SetWorldSectorDefaultUserData()
{
    if (!g_10240f28)
        return 0;
    void *sec = *(void **)g_10240f28->m_data;
    if (!sec)
        return 0;
    s_SectorUserData *u = (s_SectorUserData *)BES_Alloc(sizeof(s_SectorUserData));
    if (!u)
        return 0;
    if (SPO_GetSectorUserData(sec)) {
        void *old = SPO_GetSectorUserData(sec);
        if (old)
            HeapFree(g_110cb9f0, 0, old);
        SPO_SetSectorUserData(sec, 0);
    }
    s_COM_SceneLightFog *f = COM_REN_GetSceneLightFog();
    s_lig_scene_lighting *l = COM_REN_GetSceneLighting();
    u->m_8.x = l->m_dir.x;
    u->m_8.y = l->m_dir.y;
    u->m_8.z = l->m_dir.z;
    u->m_4 = 1;
    u->m_24.x = l->m_18.x;
    u->m_24.y = l->m_18.y;
    u->m_24.z = l->m_18.z;
    u->m_18 = l->m_c;
    u->m_14 = 1;
    u->m_near = f->m_near;
    u->m_far = f->m_far;
    u->m_34 = ((f->m_color >> 16) & 0xff) * (1.0f / 255.0f);
    u->m_38 = ((f->m_color >> 8) & 0xff) * (1.0f / 255.0f);
    u->m_3c = (f->m_color & 0xff) * (1.0f / 255.0f);
    u->m_30 = f->m_mode;
    u->m_sector = sec;
    SPO_SetSectorUserData(sec, u);
    return 1;
}

inline void POS_ReleaseIn(c_POS *t, unsigned long *link)
{
    if (link) {
        unsigned int i;
        for (i = 0; i < t->m_nLink; i++)
            if (t->m_link[i] == link)
                break;
        t->m_link[i] = t->m_link[--t->m_nLink];
    }
    if (--t->m_refs == 0) {
        if (t->m_parent)
            t->m_parent->Release(&t->m_flags);
        BES_FREE(t->m_link);
        BES_FREE(t->m_68);
        BES_FREE(t->m_move);
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
}

// FUNCTION: LOGS 0x10008250
void c_POS::Release(unsigned long *link)
{
    if (link) {
        unsigned int i;
        for (i = 0; i < m_nLink; i++)
            if (m_link[i] == link)
                break;
        m_link[i] = m_link[--m_nLink];
    }
    if (--m_refs == 0) {
        if (m_parent)
            m_parent->Release(&m_flags);
        BES_FREE(m_link);
        BES_FREE(m_68);
        BES_FREE(m_move);
        c_POS *t = this;
        if (t)
            HeapFree(g_110cb9f0, 0, t);
    }
}

// FUNCTION: LOGS 0x10006e40
void LOG_10006e40(s_NOD *n, s_I3Dobj *base, s_I3Dobj **lods, unsigned long max, unsigned long level)
{
    if (n->m_type != 1)
        return;
    s_I3Dobj *o = (s_I3Dobj *)n->m_data;
    if (level == 0)
        lods[0] = o;
    else {
        if (o->m_14 != 2)
            return;
        if (level == max)
            LG(1, "BES_AddLOD: too many lods (%d) in '%s' (trying to add '%s')", max + 1, base->m_nod->m_name, n->m_name);
        else if (lods[level])
            LG(1, "BES_AddLOD: 2 lods of one level");
        else {
            POS_ReleaseIn(o->m_nod->m_pos, 0);
            o->m_nod->m_pos = base->m_nod->m_pos;
            base->m_nod->m_pos->m_refs++;
            lods[level] = o;
        }
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        LOG_10006e40(n->m_child[i], base, lods, max, level + 1);
}

int LOG_10006fa0(s_LODnods *d, s_NOD *n, unsigned int *cnt);

inline int LODnodsIn(s_LODnods *d, s_NOD *n, unsigned int *cnt)
{
    if (n->m_flags & 0x800000) {
        if (*cnt >= d->m_n) {
            COM_message("ERROR: BES_AddLodDummyLODs() - too many LODs!");
            return 0;
        }
        d->m_nod[*cnt] = n;
        (*cnt)++;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        if (n->m_child[i])
            if (!LOG_10006fa0(d, n->m_child[i], cnt))
                return 0;
    return 1;
}

// FUNCTION: LOGS 0x10006fa0
int LOG_10006fa0(s_LODnods *d, s_NOD *n, unsigned int *cnt)
{
    if (n->m_flags & 0x800000) {
        if (*cnt >= d->m_n) {
            COM_message("ERROR: BES_AddLodDummyLODs() - too many LODs!");
            return 0;
        }
        d->m_nod[*cnt] = n;
        (*cnt)++;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        if (n->m_child[i])
            if (!LOG_10006fa0(d, n->m_child[i], cnt))
                return 0;
    return 1;
}

// FUNCTION: LOGS 0x10007010
void LOG_10007010(s_NOD *n)
{
    unsigned int i;
    if (n->m_type == 1) {
        s_I3Dobj *o = (s_I3Dobj *)n->m_data;
        if (o->m_14 == 1 && o->m_lods && o->m_lods->m_n > 0)
            LOG_10006e40(n, o, o->m_lods->m_lod, o->m_lods->m_n, 0);
    } else if (n->m_type == 0x12) {
        s_LODnods *d = (s_LODnods *)n->m_data;
        if (d->m_n > 0) {
            i = 0;
            d->m_nod[i] = n;
            i++;
            LODnodsIn(d, n, &i);
            if (i != d->m_n) {
                COM_message("ERROR: BES_FillLODs() - any LOD expected!");
                d->m_n = i;
            }
        }
    }
    for (i = 0; i < n->m_nChild; i++)
        LOG_10007010(n->m_child[i]);
}

// FUNCTION: LOGS 0x10007130
void LOG_10007130(s_NOD *n)
{
    unsigned int i;
    if (n->m_type == 1 && ((s_I3Dobj *)n->m_data)->m_14 == 1) {
        s_LODlist *l = ((s_I3Dobj *)n->m_data)->m_lods;
        if (l) {
            for (i = 0; i < l->m_n; i++) {
                if (!l->m_lod[i]) {
                    LG(1, "Object '%s': missing LOD%d (should have %d lods, has %d only)", n->m_name, i, l->m_n, i);
                    l->m_n = i;
                    break;
                }
            }
        }
    }
    for (i = 0; i < n->m_nChild; i++)
        LOG_10007130(n->m_child[i]);
}

struct s_InstMesh;
struct s_InstVB;

class c_InstFaces {
public:
    int _00[18];
    int *m_48;                  // +0x48
    void Set(int *src); // 0x10005eb0
};

struct s_InstMesh {
    c_Vector3 m_0;              // +0x00
    int _0c[3];
    int m_18;                   // +0x18
    int _1c;
    unsigned long m_flags;      // +0x20
};

struct s_InstBlk {
    int m_0[24];                // +0x00
    int _60[25];
    unsigned long m_c4;         // +0xc4
};

struct s_InstObj {
    int _00[2];
    c_InstFaces *m_8;           // +0x08
    s_InstMesh *m_mesh;         // +0x0c
    s_InstBlk *m_10;            // +0x10
    int _14[2];
    int m_1c;                   // +0x1c
    int _20[4];
    int m_30;                   // +0x30
};

struct s_InstList {
    s_InstList *m_next;         // +0x00
    int m_id;                   // +0x04
    unsigned int m_n;           // +0x08
    unsigned int m_cap;         // +0x0c
    s_InstObj **m_obj;          // +0x10
};

extern s_InstList *g_1018fe48;

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61();
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76();
    virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81();
    virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86();
    virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void Inst(int mesh, int *b, s_InstObj *o); // +0x170
};
extern c_RenDev *g_1036f8a0;

// FUNCTION: LOGS 0x100071b0
void LOG_100071b0(s_InstObj *o, int id)
{
    s_InstList *prev;
    for (s_InstList *l = g_1018fe48; l; prev = l, l = l->m_next) {
        if (l->m_id == id) {
            if (l->m_n == l->m_cap) {
                unsigned int cap = l->m_cap;
                s_InstObj **p = (s_InstObj **)HeapAlloc(g_110cb9f0, 0, (cap + 8) * 4);
                memcpy(p, l->m_obj, l->m_cap * 4);
                BES_FREE(l->m_obj);
                l->m_obj = p;
                l->m_cap += 8;
            }
            l->m_obj[l->m_n] = o;
            l->m_n++;
            return;
        }
    }
    s_InstList *q = (s_InstList *)BES_Alloc(sizeof(s_InstList));
    if (!g_1018fe48)
        g_1018fe48 = q;
    else
        prev->m_next = q;
    q->m_id = id;
    q->m_n = 1;
    q->m_cap = 8;
    q->m_obj = (s_InstObj **)BES_Alloc(8 * 4);
    q->m_obj[0] = o;
    q->m_next = 0;
}

struct s_BES_Cam {
    char *m_name;               // +0x00
};

extern unsigned long g_1018c9ac;
extern s_BES_Cam **g_1018c9b8;

// FUNCTION: LOGS 0x10007fe0
void BES_CAM_Release()
{
    for (unsigned int i = 0; i < g_1018c9ac; i++) {
        s_BES_Cam *c = g_1018c9b8[i];
        BES_FREE(c->m_name);
        if (c)
            HeapFree(g_110cb9f0, 0, c);
    }
    BES_FREE(g_1018c9b8);
    g_1018c9ac = 0;
}

// FUNCTION: LOGS 0x10008060
void BES_CAM_Sort()
{
    for (unsigned int j = 0; j < g_1018c9ac; j++) {
        for (unsigned int i = 0; i < g_1018c9ac - 1; i++) {
            s_BES_Cam *b = g_1018c9b8[i + 1];
            s_BES_Cam *a = g_1018c9b8[i];
            if (strcmp(a->m_name, b->m_name) > 0) {
                g_1018c9b8[i] = b;
                g_1018c9b8[i + 1] = a;
            }
        }
    }
}

struct s_MatPart {
    int _00[10];
    void *m_28, *m_2c, *m_30, *m_34; // +0x28
    int _38[16];
};

struct s_MatParts {
    unsigned int m_n;           // +0x00
    s_MatPart *m_part;          // +0x04
};

// FUNCTION: LOGS 0x10008160
void LOG_10008160(s_MatParts **p)
{
    for (unsigned int i = 0; i < (*p)->m_n; i++) {
        BES_FREE((*p)->m_part[i].m_28);
        BES_FREE((*p)->m_part[i].m_2c);
        BES_FREE((*p)->m_part[i].m_30);
        BES_FREE((*p)->m_part[i].m_34);
    }
    BES_FREE((*p)->m_part);
    BES_FREE(*p);
}

class c_LogFlagNode4 {
public:
    c_LogFlagNode4 *m_parent;   // +0x00
    int _04[24];
    unsigned char m_flags;      // +0x64
    int IsFlag4();
};

// FUNCTION: LOGS 0x10008790
int c_LogFlagNode4::IsFlag4()
{
    c_LogFlagNode4 *p = this;
    while (!(p->m_flags & 4)) {
        p = p->m_parent;
        if (!p)
            return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x10008670
void c_POS::GetScale(c_Vector3 *out)
{
    if ((m_flags & 8) || (m_parent && m_parent->IsFlag8())) {
        for (unsigned int i = 0; i < m_nLink; i++)
            *m_link[i] |= 8;
        m_flags &= ~8;
        if (m_parent) {
            m_parent->GetScale(&m_scale);
            if (m_move) {
                m_scale.x *= m_move->m_scale.x;
                m_scale.y *= m_move->m_scale.y;
                m_scale.z *= m_move->m_scale.z;
            }
        } else if (m_move) {
            m_scale.x = m_move->m_scale.x;
            m_scale.y = m_move->m_scale.y;
            m_scale.z = m_move->m_scale.z;
        } else
            m_scale.x = m_scale.y = m_scale.z = 1.0f;
        m_maxScale = max(m_scale.x, max(m_scale.y, m_scale.z));
    }
    if (out)
        *out = m_scale;
}

struct s_Inst4c {
    int _00[19];
};

struct s_Inst18 {
    int _00[6];
};

struct s_InstFaces {
    unsigned int m_n;           // +0x00
    s_Inst4c *m_f;              // +0x04
    int m_refs;                 // +0x08
    s_Inst18 *m_c;              // +0x0c
};

class c_InstFacesOwner {
public:
    int _00[18];
    s_InstFaces *m_48;          // +0x48
    void Copy(s_InstFaces *src);
};

// FUNCTION: LOGS 0x10005eb0
void c_InstFacesOwner::Copy(s_InstFaces *src)
{
    m_48 = (s_InstFaces *)BES_Alloc(sizeof(s_InstFaces));
    m_48->m_refs = 1;
    m_48->m_n = src->m_n;
    if (m_48->m_n > 0)
        m_48->m_f = (s_Inst4c *)HeapAlloc(g_110cb9f0, 0, m_48->m_n * sizeof(s_Inst4c));
    else
        m_48->m_f = 0;
    for (unsigned int i = 0; i < src->m_n; i++)
        m_48->m_f[i] = src->m_f[i];
    m_48->m_c = (s_Inst18 *)BES_Alloc(sizeof(s_Inst18));
    *m_48->m_c = *src->m_c;
}

// logs.dll: BES_NOD_Create* with node data (light, event, waypoint, ...), node hashes, lightmap and flag walkers.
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


#include <stdio.h>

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


extern unsigned int g_1018f4f4;
extern int g_1018cab8;
extern unsigned __int64 g_1022d628[];
extern char g_10190238[][64];

// STUB: LOGS 0x10015250 ebx/ebp swap, character reloaded in the original
unsigned __int64 COM_HashString(char *s)
{
    unsigned __int64 h = 0;
    while (*s) {
        unsigned __int64 c = *(signed char *)s;
        if (c >= 'a' && c <= 'z')
            c -= 0x20;
        if (c < 0x20)
            COM_message("COM_HashString wrong character: %c (%d)", *s, c);
        if (c >= 0x60)
            COM_message("COM_HashString wrong character: %c (%d)", *s, c);
        h = h * 16 + (h >> 60) + (c - 0x20);
        s++;
    }
    return h;
}

// FUNCTION: LOGS 0x10015310
void LOG_10015310(s_NOD *n)
{
    unsigned int i;
    for (i = 0; i < g_1018f4f4; i++) {
        if (g_1022d628[i] == n->m_hash) {
            LG(1, "Same hash for: %s (as %s) id: %d", n->m_name, g_10190238[i], n->m_hash);
            g_1018cab8 = 1;
            break;
        }
    }
    if (i == g_1018f4f4) {
        g_1022d628[g_1018f4f4] = n->m_hash;
        strcpy(g_10190238[g_1018f4f4], n->m_name);
        g_1018f4f4++;
    }
    for (i = 0; i < n->m_nChild; i++)
        LOG_10015310(n->m_child[i]);
}

// FUNCTION: LOGS 0x100153f0
int BES_FindSameNodHashes(s_NOD *n)
{
    g_1018f4f4 = 0;
    g_1018cab8 = 0;
    LOG_10015310(n);
    return g_1018cab8;
}

// FUNCTION: LOGS 0x10015410
int BES_NOD_Is_Child(s_NOD *n, s_NOD *c)
{
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        s_NOD *p = n->m_child[i];
        if (p == c || BES_NOD_Is_Child(p, c))
            return 1;
    }
    return 0;
}

struct s_lig_light {
    int _00[8];
    unsigned long m_flags;      // +0x20
    c_POS *m_pos;               // +0x24
    int _28[7];
    void Init(); // 0x1006e6c0
};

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
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96();
    virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101();
    virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106();
    virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116();
    virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120(); virtual void v121();
    virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126();
    virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136();
    virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140(); virtual void v141();
    virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145(); virtual void v146();
    virtual void v147(); virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156();
    virtual void v157(); virtual void v158(); virtual void v159(); virtual void v160(); virtual void v161();
    virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166();
    virtual void v167(); virtual void v168(); virtual void v169();
    virtual void AddLight(unsigned long group, s_lig_light *l); // +0x2a8
};

extern c_RenDev *g_1036f8a0;

inline void POS_AddRef(c_POS *p, unsigned long *link)
{
    if (link) {
        unsigned int n = p->m_nLink++;
        unsigned long **a = (unsigned long **)HeapAlloc(g_110cb9f0, 0, p->m_nLink * 4);
        if (p->m_link) {
            memcpy(a, p->m_link, n * 4);
            BES_FREE(p->m_link);
        }
        p->m_link = a;
        a[n] = link;
    }
    p->m_refs++;
}

inline s_lig_light *CreateLightIn(c_POS *pos, unsigned long flags, unsigned long group)
{
    s_lig_light *l = (s_lig_light *)BES_Alloc(sizeof(s_lig_light));
    l->m_flags = flags | 0x10;
    l->m_pos = pos;
    l->Init();
    g_1036f8a0->AddLight(group, l);
    if (pos)
        POS_AddRef(pos, &l->m_flags);
    return l;
}

// STUB: LOGS 0x10015460 spill goes to another argument slot
s_lig_light *BES_CreateLight(c_POS *pos, unsigned long flags, unsigned long group)
{
    return CreateLightIn(pos, flags, group);
}

inline void POS_Init(c_POS *p)
{
    memset(p, 0, sizeof(c_POS));
    p->m_parent = 0;
    p->m_refs = 1;
    p->m_nLink = 0;
    p->m_link = 0;
    p->m_move = 0;
    p->m_flags = 0;
    p->m_68 = 0;
    p->m_move = (s_POS_move *)BES_Alloc(sizeof(s_POS_move));
    memset(p->m_move, 0, sizeof(s_POS_move));
    p->m_move->m_scale.z = 1.0f;
    p->m_move->m_scale.y = 1.0f;
    p->m_move->m_scale.x = 1.0f;
    memset(p->m_mat, 0, 64);
    p->m_mat[0] = 1.0f;
    p->m_mat[5] = 1.0f;
    p->m_mat[10] = 1.0f;
    p->m_mat[15] = 1.0f;
    p->m_flags |= 0xc;
}

inline void NOD_AllocPos(s_NOD *n)
{
    n->m_pos = (c_POS *)BES_Alloc(sizeof(c_POS));
    POS_Init(n->m_pos);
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

void BES_NOD_LIG_Fill_nod_cface(s_NOD *n); // 0x1000f2b0
void BES_NOD_DUM_Fill_nod_cface(s_NOD *n, float size); // 0x10002490

// FUNCTION: LOGS 0x10015520
s_NOD *BES_NOD_CreateLight(unsigned long flags)
{
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    n->m_entity = n;
    strcpy(n->m_name, "Light");
    n->m_flags = 8;
    NOD_AllocPos(n);
    n->m_type = 7;
    n->m_data = CreateLightIn(n->m_pos, flags, 0);
    BES_NOD_LIG_Fill_nod_cface(n);
    return n;
}

class c_COM_event {
public:
    int _00[9];
    void Init(s_NOD *n); // 0x10049b10
};

// FUNCTION: LOGS 0x100156e0
c_COM_event *BES_CreateEvent(s_NOD *n, unsigned long flags)
{
    c_COM_event *e = (c_COM_event *)BES_Alloc(sizeof(c_COM_event));
    e->Init(n);
    return e;
}

// FUNCTION: LOGS 0x10015710
s_NOD *BES_NOD_CreateEvent(unsigned long flags)
{
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    n->m_entity = n;
    strcpy(n->m_name, "Event");
    n->m_flags = 8;
    NOD_AllocPos(n);
    n->m_type = 8;
    c_COM_event *e = (c_COM_event *)BES_Alloc(sizeof(c_COM_event));
    e->Init(n);
    n->m_data = e;
    BES_NOD_DUM_Fill_nod_cface(n, 1.0f);
    return n;
}

short LOG_10131140(int a, s_NOD *n, unsigned long flags); // 0x10131140
void *LOG_10108dd0(s_NOD *n); // 0x10108dd0

// FUNCTION: LOGS 0x10015830
s_NOD *BES_NOD_CreateWaypoint(unsigned long flags)
{
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    n->m_entity = n;
    strcpy(n->m_name, "WayPoint");
    n->m_flags = 8;
    NOD_AllocPos(n);
    int w = LOG_10131140(0, n, flags);
    if (w == 0) {
        POS_ReleaseIn(n->m_pos, 0);
        if (n)
            HeapFree(g_110cb9f0, 0, n);
        return 0;
    }
    n->m_type = 9;
    n->m_data = (void *)w;
    BES_NOD_DUM_Fill_nod_cface(n, 0.25f);
    return n;
}

// FUNCTION: LOGS 0x100159d0
s_NOD *BES_NOD_CreateSndSw(unsigned long flags)
{
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    n->m_entity = n;
    strcpy(n->m_name, "SndSw");
    n->m_flags = 8;
    NOD_AllocPos(n);
    n->m_type = 10;
    n->m_data = LOG_10108dd0(n);
    BES_NOD_DUM_Fill_nod_cface(n, 0.5f);
    return n;
}

extern void (__cdecl *g_1018f094)(struct s_NOD *,int,void *);
#define g_1018f094 (*(void *(**)(s_NOD *n, unsigned long msg, void *arg))&g_1018f094)

// FUNCTION: LOGS 0x10015ad0
s_NOD *BES_NOD_CreateUserDefined(unsigned long type)
{
    s_NOD *n = (s_NOD *)BES_Alloc(sizeof(s_NOD));
    memset(n, 0, sizeof(s_NOD));
    n->m_entity = n;
    n->m_type = type;
    strcpy(n->m_name, (char *)g_1018f094(n, 2, 0));
    n->m_flags = 8;
    NOD_AllocPos(n);
    g_1018f094(n, 1, 0);
    g_1018f094(n, 3, 0);
    return n;
}

struct s_I3D_LM_block;

struct s_RenAlpha {
    int _00[2];
    unsigned char m_8;          // +0x08
};

struct s_Wobble {
    unsigned char m_flags;      // +0x00
    c_Vector3 m_4;              // +0x04
    int _10[6];
    c_Vector3 m_rot;            // +0x28
};

struct s_LODlist {
    int _00;
    unsigned int m_n;           // +0x04
    int _08;
    struct I3D_obj **m_lod;     // +0x0c
};

struct I3D_objData {
    unsigned long m_flags;      // +0x04
    s_NOD *m_nod;               // +0x08
    int _0c[2];
    int m_14;                   // +0x14
    s_LODlist *m_lods;          // +0x18
    int _1c[2];
    int m_24;                   // +0x24
    s_RenAlpha *m_28;           // +0x28
    s_Wobble *m_wobble;         // +0x2c
};

class I3D_objV {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void LM_Add(s_I3D_LM_block ***b, unsigned long *n, I3D_obj *base, unsigned long lod, unsigned long id, unsigned __int64 hash); // +0x28
    virtual void Set(int what, int v); // +0x2c
};

struct I3D_obj : public I3D_objV, public I3D_objData {
};

void LOG_1007d4c0(char *out, unsigned long id, unsigned __int64 hash); // 0x1007d4c0

// FUNCTION: LOGS 0x10015c40
void BES_NOD_LM_Delete(s_NOD *n, int rec, unsigned long id, char *dir)
{
    char path[256];
    char name[256];
    unsigned int i;
    if (n->m_flags & 0x200)
        return;
    if (n->m_type == 1) {
        I3D_obj *o = (I3D_obj *)n->m_data;
        if (o) {
            switch (o->m_14) {
            case 2:
                break;
            default:
                LOG_1007d4c0(name, id, n->m_hash);
                sprintf(path, "%s\\%s", dir, name);
                SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
                DeleteFileA(path);
                o->Set(14, 0);
                if (o->m_14 == 1) {
                    s_LODlist *l = o->m_lods;
                    for (i = 1; i < l->m_n; i++) {
                        LOG_1007d4c0(name, id, l->m_lod[i]->m_nod->m_hash);
                        sprintf(path, "%s\\%s", dir, name);
                        SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
                        DeleteFileA(path);
                        l->m_lod[i]->Set(14, 0);
                    }
                }
            }
        }
    }
    if (rec) {
        for (i = 0; i < n->m_nChild; i++)
            if (!id || !(n->m_child[i]->m_flags & 8))
                BES_NOD_LM_Delete(n->m_child[i], 1, id, dir);
    }
}

// FUNCTION: LOGS 0x10015dd0
void BES_NOD_LM_Add(s_NOD *n, s_I3D_LM_block ***b, unsigned long *cnt, int rec, unsigned long mask, int lods, unsigned long id)
{
    unsigned int i;
    if (n->m_flags & 0x4200)
        return;
    if (!(n->m_flags & 0xc06) && n->m_type == 1) {
        I3D_obj *o = (I3D_obj *)n->m_data;
        if (o) {
            switch (o->m_14) {
            case 2:
                break;
            default:
                if ((o->m_flags & mask) && ((mask & 4) || !o->m_24))
                    o->LM_Add(b, cnt, 0, 0, id, n->m_hash);
                if (lods && o->m_14 == 1 && !o->m_24) {
                    s_LODlist *l = o->m_lods;
                    for (i = 1; i < l->m_n; i++)
                        l->m_lod[i]->LM_Add(b, cnt, o, i, id, l->m_lod[i]->m_nod->m_hash);
                }
            }
        }
    }
    if (rec) {
        for (i = 0; i < n->m_nChild; i++)
            if (!id || !(n->m_child[i]->m_flags & 8))
                BES_NOD_LM_Add(n->m_child[i], b, cnt, rec, mask, lods, id);
    }
}

struct s_LM_item {
    int _00[13];
    void *m_34, *m_38, *m_3c;   // +0x34
    int m_40;
    void *m_44, *m_48;          // +0x44
};

// FUNCTION: LOGS 0x10015f00
void LOG_10015f00(s_LM_item *p)
{
    BES_FREE(p->m_34);
    BES_FREE(p->m_38);
    BES_FREE(p->m_3c);
    BES_FREE(p->m_44);
    BES_FREE(p->m_48);
    if (p)
        HeapFree(g_110cb9f0, 0, p);
}

struct s_BES_LM_calc {
    int _00[18];
    unsigned int m_n1;          // +0x48
    s_LM_item **m_1;            // +0x4c
    int _50[4];
    unsigned int m_n2;          // +0x60
    s_LM_item **m_2;            // +0x64
};

// FUNCTION: LOGS 0x10015f90
void BES_LM_calc_Release(s_BES_LM_calc *c)
{
    unsigned int i;
    for (i = 0; i < c->m_n1; i++)
        LOG_10015f00(c->m_1[i]);
    BES_FREE(c->m_1);
    c->m_n1 = 0;
    for (i = 0; i < c->m_n2; i++)
        LOG_10015f00(c->m_2[i]);
    BES_FREE(c->m_2);
    c->m_n2 = 0;
}

extern void *g_1018ceec;

// FUNCTION: LOGS 0x10016020
void BES_NOD_CreateStaticBounds_Init()
{
    BES_FREE(g_1018ceec);
    g_1018ceec = HeapAlloc(g_110cb9f0, 0, 0x40000);
}

// FUNCTION: LOGS 0x10016060
void BES_NOD_CreateStaticBounds_Release()
{
    BES_FREE(g_1018ceec);
}

void BES_NOD_ClearAllStaticBounds(s_NOD *n);

inline void ClearAllStaticBoundsIn(s_NOD *n)
{
    BES_FREE(n->m_bounds);
    n->m_flags &= ~0x8000;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_NOD_ClearAllStaticBounds(n->m_child[i]);
}

// FUNCTION: LOGS 0x10016430
void BES_NOD_ClearAllStaticBounds(s_NOD *n)
{
    BES_FREE(n->m_bounds);
    n->m_flags &= ~0x8000;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_NOD_ClearAllStaticBounds(n->m_child[i]);
}

// FUNCTION: LOGS 0x10016490
int BES_NOD_ClearNoSenceStaticBounds(s_NOD *n)
{
    if (n->m_flags & 0x200) {
        ClearAllStaticBoundsIn(n);
        return 0;
    }
    unsigned int cnt = 0;
    for (unsigned int i = 0; i < n->m_nChild; i++)
        if (BES_NOD_ClearNoSenceStaticBounds(n->m_child[i]))
            cnt++;
    if (cnt < 2) {
        BES_FREE(n->m_bounds);
        return n->m_type == 1;
    }
    return 1;
}

// FUNCTION: LOGS 0x10016560
void BES_NOD_SetObjsAlpha(s_NOD *n, unsigned char a)
{
    if (n->m_type == 1) {
        I3D_obj *o = (I3D_obj *)n->m_data;
        if (o)
            o->m_28->m_8 = a;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_NOD_SetObjsAlpha(n->m_child[i], a);
}

// FUNCTION: LOGS 0x100165b0
void BES_NOD_SetObjsScale(s_NOD *n, float s)
{
    if (n->m_type == 1) {
        I3D_obj *o = (I3D_obj *)n->m_data;
        if (o) {
            c_POS *p = o->m_nod->m_pos;
            p->m_move->m_scale.x = s;
            p->m_move->m_scale.y = s;
            p->m_move->m_scale.z = s;
            p->m_flags |= 0xc;
        }
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_NOD_SetObjsScale(n->m_child[i], s);
}

inline void POS_SetRot(c_POS *p, float x, float y, float z)
{
    p->m_move->m_rot.x = x;
    p->m_move->m_rot.y = y;
    p->m_move->m_rot.z = z;
    p->m_flags |= 4;
}

// FUNCTION: LOGS 0x10016610
void BES_NOD_DeinicializeWobble(s_NOD *n)
{
    if (n->m_type == 1) {
        I3D_obj *o = (I3D_obj *)n->m_data;
        if (o && (o->m_flags & 0x10)) {
            s_Wobble *w = o->m_wobble;
            if (!(w->m_flags & 1)) {
                POS_SetRot(o->m_nod->m_pos, w->m_rot.x, w->m_rot.y, w->m_rot.z);
                *(unsigned long *)w |= 1;
                memset(&w->m_4, 0, sizeof(w->m_4));
            }
        }
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_NOD_DeinicializeWobble(n->m_child[i]);
}

// FUNCTION: LOGS 0x100166a0
void BES_NOD_Set_ID3_OBJ_FLAG_NOLODALPHA(s_NOD *n)
{
    if (n->m_type == 1) {
        I3D_obj *o = (I3D_obj *)n->m_data;
        if (o)
            o->m_flags |= 0x20;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_NOD_Set_ID3_OBJ_FLAG_NOLODALPHA(n->m_child[i]);
}

// FUNCTION: LOGS 0x100166e0
void BES_NOD_Clear_ID3_OBJ_FLAG_NOLODALPHA(s_NOD *n)
{
    if (n->m_type == 1) {
        I3D_obj *o = (I3D_obj *)n->m_data;
        if (o)
            o->m_flags &= ~0x20;
    }
    for (unsigned int i = 0; i < n->m_nChild; i++)
        BES_NOD_Clear_ID3_OBJ_FLAG_NOLODALPHA(n->m_child[i]);
}

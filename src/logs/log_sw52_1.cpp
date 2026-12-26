// Slice 52: small exported BES, REN, COM and debug helper functions.
#include <stdlib.h>
#include <string.h>

struct s_NOD_ls52 {
    s_NOD_ls52 *m_parent;   // +0x00
    struct s_POS_ls52 *m_pos; // +0x04
    char pad_08[0x50];
    unsigned int m_flags;   // +0x58
    char pad_5c[0x0c];
    unsigned int m_numCh;   // +0x68
    s_NOD_ls52 **m_ch;      // +0x6c
    char pad_70[0x0c];
    int m_type;             // +0x7c
    void *m_i3d;            // +0x80
    struct c_ISKE_ls52 *m_iske; // +0x84
};

struct s_PRS_ls52 {
    float p0, p1, p2;
    float r0, r1, r2;
    float s0, s1, s2;
};

struct s_POS_ls52 {
    char pad_00[0x5c];
    s_PRS_ls52 *m_prs;      // +0x5c
    char pad_60[0x08];
    float *m_mat;           // +0x68
};

struct c_ISKE_ls52 {
    void SetPos2(s_POS_ls52 *p); // 0x100e8b60
    void SetPos4(s_POS_ls52 *p); // 0x100e8230
};

struct s_RenItem_ls52 {
    void *m_00;             // +0x00
    unsigned long m_04;     // +0x04
    s_NOD_ls52 *m_08;       // +0x08
    char pad_0c[0x0d];
    unsigned char m_19;     // +0x19
    char pad_1a[0x06];
    unsigned long m_20;     // +0x20
};

class c_RenList_ls52 {
public:
    void AddSpecial(s_RenItem_ls52 *r);                // 0x100e5120
    void AddIske(s_NOD_ls52 *n, c_ISKE_ls52 *iske);    // 0x100e4a40
};

extern class c_RenBuffer *g_10ff34a0;
#define g_10ff34a0 (*(c_RenList_ls52 **)&g_10ff34a0)

// FUNCTION: LOGS 0x10010900
void BES_RenderSpecial(s_POS_ls52 *pos, unsigned long flags, s_NOD_ls52 *nod, unsigned long k) {
    s_RenItem_ls52 r;
    r.m_00 = (void *)flags;
    r.m_08 = nod;
    r.m_04 = (unsigned long)pos;
    r.m_19 = 1;
    r.m_20 = k;
    g_10ff34a0->AddSpecial(&r);
}

// FUNCTION: LOGS 0x10011850
void BES_RenderNOD_iske(s_NOD_ls52 *nod, c_ISKE_ls52 *iske) {
    g_10ff34a0->AddIske(nod, iske);
}

// FUNCTION: LOGS 0x10012130
void *BES_GetFirst_I3D_obj(s_NOD_ls52 *nod) {
    if (nod->m_type == 1)
        return nod->m_i3d;
    for (unsigned int i = 0; i < nod->m_numCh; i++) {
        void *r = BES_GetFirst_I3D_obj(nod->m_ch[i]);
        if (r)
            return r;
    }
    return 0;
}

// FUNCTION: LOGS 0x10012170
c_ISKE_ls52 *BES_GetFirst_ISKE(s_NOD_ls52 *nod) {
    if (nod->m_type == 4)
        return nod->m_iske;
    for (unsigned int i = 0; i < nod->m_numCh; i++) {
        c_ISKE_ls52 *r = BES_GetFirst_ISKE(nod->m_ch[i]);
        if (r)
            return r;
    }
    return 0;
}

// ---- REN_Bbox_Render -------------------------------------------------------
class c_REN_Bbox_ls52 {
public:
    void Render(s_POS_ls52 *pos, unsigned long col, int flag); // 0x100149e0
};

// FUNCTION: LOGS 0x100149c0
void REN_Bbox_Render(c_REN_Bbox_ls52 *b, s_POS_ls52 *pos, unsigned long col, int flag) {
    b->Render(pos, col, flag);
}

// ---- BES_NOD_UpdateMovingSECOCL --------------------------------------------
static s_POS_ls52 *FindParentPos(s_NOD_ls52 *nod) {
    while (nod) {
        if (nod->m_pos)
            return nod->m_pos;
        nod = nod->m_parent;
    }
    return 0;
}

// FUNCTION: LOGS 0x100150e0
void BES_NOD_UpdateMovingSECOCL(s_NOD_ls52 *nod, s_POS_ls52 *defPos) {
    s_POS_ls52 *p;
    if (nod->m_flags & 2) {
        p = nod->m_pos ? nod->m_pos : (nod->m_parent ? FindParentPos(nod->m_parent) : 0);
        if (!p)
            p = defPos;
        nod->m_iske->SetPos2(p);
    }
    if (nod->m_flags & 4) {
        p = nod->m_pos ? nod->m_pos : (nod->m_parent ? FindParentPos(nod->m_parent) : 0);
        if (!p)
            p = defPos;
        nod->m_iske->SetPos4(p);
    }
    for (unsigned int i = 0; i < nod->m_numCh; i++)
        BES_NOD_UpdateMovingSECOCL(nod->m_ch[i], defPos);
}

// ---- BES_NOD_ClearTransform ------------------------------------------------
struct s_Mat4_ls52 {
    float m[4][4];
    void Identity() {
        memset(m, 0, sizeof(m));
        for (int i = 0; i < 4; i++)
            m[i][i] = 1.0f;
    }
};

// STUB: LOGS 0x100151a0 zero register hoisted into ebp instead of xor ecx + imm 0
void BES_NOD_ClearTransform(s_NOD_ls52 *nod) {
    s_POS_ls52 *p = nod->m_pos;
    if (p) {
        if (p->m_prs) {
            p->m_prs->p0 = 0.0f;
            p->m_prs->p1 = 0.0f;
            p->m_prs->p2 = 0.0f;
            p->m_prs->r0 = p->m_prs->r1 = p->m_prs->r2 = 0.0f;
            p->m_prs->s0 = p->m_prs->s1 = p->m_prs->s2 = 1.0f;
        } else {
            s_Mat4_ls52 m;
            m.Identity();
            memcpy(p->m_mat, &m, sizeof(m));
        }
    }
    for (unsigned int i = 0; i < nod->m_numCh; i++)
        BES_NOD_ClearTransform(nod->m_ch[i]);
}

// ---- COM_Register_ED_UD_function -------------------------------------------
typedef void *(*t_ED_UD_fn)(s_NOD_ls52 *, unsigned long, void *);
extern void (__cdecl *g_1018f094)(struct s_NOD *,int,void *);
#define g_1018f094 (*(t_ED_UD_fn *)&g_1018f094)
extern struct HINSTANCE__ *g_110cb8ec;
#define g_110cb8ec (*(int *)&g_110cb8ec)
extern int g_110cbaf8;
extern void *g_110cbafc;
#define g_110cbafc (*(int *)&g_110cbafc)

// FUNCTION: LOGS 0x10015be0
void COM_Register_ED_UD_function(t_ED_UD_fn fn) {
    int buf[3];
    g_1018f094 = fn;
    buf[0] = g_110cb8ec;
    buf[1] = g_110cbafc;
    buf[2] = g_110cbaf8;
    fn(0, 0x64, buf);
}

// ---- BES_LoadPreview -------------------------------------------------------
void *BES_LoadEx(char *a, int flags, char *b); // 0x1000c6c0

// FUNCTION: LOGS 0x10015c20
int BES_LoadPreview(char *a, char *b) {
    return BES_LoadEx(a, 0x80, b) != 0;
}

// ---- BES_RenderStat_Clear --------------------------------------------------
extern int g_1018c998;
extern int g_1018c99c;
extern int g_1018c9a0;
extern int g_1018c9a4;
extern int g_1018c9a8;

// FUNCTION: LOGS 0x10018c50
void BES_RenderStat_Clear() {
    g_1018c998 = 0;
    g_1018c99c = 0;
    g_1018c9a0 = 0;
    g_1018c9a4 = 0;
    g_1018c9a8 = 0;
}

// ---- COM_DebugerRelease ----------------------------------------------------
class c_Debuger_ls52 {
public:
    void Release(int flag); // 0x1012ef10
};

extern struct SDB_LIST g_1106f940;
#define g_1106f940 (*(c_Debuger_ls52 *)&g_1106f940)

// FUNCTION: LOGS 0x10020820
void COM_DebugerRelease() {
    g_1106f940.Release(1);
}

// ---- COM_BURNLIGHT_Release -------------------------------------------------
class c_RenDevObj_ls52 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77();
    virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101();
    virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113();
    virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125();
    virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137();
    virtual void v138(); virtual void v139(); virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159(); virtual void v160(); virtual void v161();
    virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167();
    virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173();
    virtual void v174(); virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182();
    virtual void FreeItem(void *item); // +0x2dc
};

extern class c_RenDev *g_1036f8a0;
#define g_1036f8a0 (*(c_RenDevObj_ls52 **)&g_1036f8a0)
extern struct s_BurnLights g_10249fe0;
#define g_10249fe0 (*(int *)&g_10249fe0)
#define g_10249fe4 (*(void **)((char *)&g_10249fe0 + 0x4))
#define g_10249fe8 (*(void **)((char *)&g_10249fe0 + 0x8))
#define g_10249fec (*(void **)((char *)&g_10249fe0 + 0xc))
#define g_10249ff0 (*(void ***)((char *)&g_10249fe0 + 0x10))

// FUNCTION: LOGS 0x10027180
void COM_BURNLIGHT_Release() {
    if (g_10249fe0 > 0) {
        free(g_10249fe4);
        free(g_10249fe8);
        free(g_10249fec);
        for (int i = 0; i < g_10249fe0; i++)
            g_1036f8a0->FreeItem(g_10249ff0[i]);
        free(g_10249ff0);
        g_10249fe0 = 0;
    }
}

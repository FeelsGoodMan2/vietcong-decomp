// logs.dll: lightmapper, checking the loaded scene for errors.
#include <windows.h>
#include <stdio.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_LM_name {
    int _00[2];
    char m_name[260];           // +0x08
};

struct s_LM_mesh {
    int _00[2];
    s_LM_name *m_8;             // +0x08
};

struct s_LM_tri3 {              // 0x24 bytes
    c_Vector3 m_v[3];
};

struct s_LM_block {
    int _00[6];
    s_LM_mesh *m_18;            // +0x18
    int _1c[4];
    void *m_2c;                 // +0x2c
    unsigned int m_nTris;       // +0x30
    s_LM_tri3 *m_tris;          // +0x34
};

struct s_LM_link {
    int m_0;                    // +0x00
    s_LM_link *m_next;          // +0x04
};

struct s_LM_i3d {
    int _00[36];
    s_LM_link *m_90;            // +0x90
};

struct s_LM_lampData {
    int _00[23];
    c_Vector3 *m_pos;           // +0x5c
};

struct s_LM_obj3 {
    int _00[9];
    s_LM_lampData *m_24;        // +0x24
    int _28[6];
    s_LM_i3d *m_40;             // +0x40
};

struct s_LM_scene {
    int _00[18];
    unsigned int m_nBlocks;     // +0x48
    s_LM_block **m_blocks;      // +0x4c
    int _50;
    unsigned int m_nLights;     // +0x54
    int _58;
    s_LM_obj3 **m_lights;       // +0x5c
    unsigned int m_n60;         // +0x60
    s_LM_block **m_64;          // +0x64
};

struct s_LMG_app {
    int _00[64];
    HWND m_dlg;                 // +0x100
};
extern s_LMG_app *g_10372924;

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154();
    virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164();
    virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174();
    virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184();
    virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189();
    virtual int Is2f8(s_LM_obj3 *o); // +0x2f8
    virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void v196();
    virtual void First(int id, int *out, int *it); // +0x314
};

extern c_RenDev *g_1036f8a0;

void LOG_1006f590(); // 0x1006f590
void COM_fpu_set();

static __forceinline void LMG_Log(const char *s)
{
    SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_ADDSTRING, 0, (LPARAM)s);
    int n = SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_GETCOUNT, 0, (LPARAM)s);
    if (n != -1 && n > 0)
        SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_SETCURSEL, n - 1, 0);
}

static inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline float LenSq(const c_Vector3 &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

static inline void Normalize(c_Vector3 &n, const c_Vector3 &v)
{
    n = v;
    float l = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (l > 0.0f) {
        float s = 1.0f / l;
        n.x = s * v.x;
        n.y = s * v.y;
        n.z = s * v.z;
    }
}

static inline float Dot(const c_Vector3 &a, const c_Vector3 &b)
{
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

static __forceinline void ReportMaterial(char *text, s_LM_block *b)
{
    char *name = b->m_18->m_8->m_name;
    if (name)
        sprintf(text, "no material: %s", name);
    else
        sprintf(text, "no material: unnamed object");
    LMG_Log(text);
    LOG_1006f590();
}

// STUB: LOGS 0x1007fe70 register and stack slot allocation
int LOG_1007fe70(s_LM_scene *s)
{
    char text[2048];
    LMG_Log("ERRORS:");
    LOG_1006f590();
    int err = 0;
    LOG_1006f590();
    unsigned int i;
    for (i = 0; i < s->m_n60; i++) {
        s_LM_block *b = s->m_64[i];
        if (!b->m_18) {
            LMG_Log("Block without i3d_obj");
            LOG_1006f590();
            err |= 0x80000000;
        } else if (!b->m_2c) {
            ReportMaterial(text, b);
            err |= 0x80000000;
        }
    }
    int points = 0;
    int lines = 0;
    COM_fpu_set();
    for (unsigned int n = 0; n < s->m_nBlocks; n++) {
        if (!s->m_blocks[n]->m_18) {
            LMG_Log("Block without i3d_obj");
            LOG_1006f590();
            err |= 0x80000000;
        } else {
            int it;
            int sec;
            g_1036f8a0->First((int)s->m_blocks[n]->m_18, &sec, &it);
            if (!sec) {
                char *name = s->m_blocks[n]->m_18->m_8->m_name;
                if (name)
                    sprintf(text, "no sector: %s", name);
                else
                    sprintf(text, "no sector: unnamed object");
                LMG_Log(text);
                LOG_1006f590();
                err |= 2;
            }
            if (!s->m_blocks[n]->m_2c) {
                ReportMaterial(text, s->m_blocks[n]);
                err |= 0x80000000;
            }
        }
        s_LM_tri3 *t = s->m_blocks[n]->m_tris;
        for (unsigned int k = 0; k < s->m_blocks[n]->m_nTris; k++, t++) {
            c_Vector3 e0 = t->m_v[1] - t->m_v[0];
            c_Vector3 e1 = t->m_v[2] - t->m_v[0];
            c_Vector3 e2 = t->m_v[1] - t->m_v[2];
            int shortEdges = 0;
            if (LenSq(e0) <= 0.000125f * 0.000125f)
                shortEdges = 1;
            if (LenSq(e1) <= 0.000125f * 0.000125f)
                shortEdges++;
            if (LenSq(e2) <= 0.000125f * 0.000125f)
                shortEdges++;
            if (shortEdges == 1) {
                sprintf(text, "Face as Line - %s", s->m_blocks[n]->m_18->m_8->m_name);
                LMG_Log(text);
                LOG_1006f590();
                lines++;
                err |= 8;
            } else if (shortEdges > 1) {
                sprintf(text, "Face as Point - %s", s->m_blocks[n]->m_18->m_8->m_name);
                points++;
                err |= 8;
                continue;
            }
            c_Vector3 n0, n1, n2;
            Normalize(n0, e0);
            Normalize(n1, e1);
            Normalize(n2, e2);
            int inLine = 0;
            if ((float)fabs(Dot(n1, n0)) >= 1.0f)
                inLine = 1;
            if ((float)fabs(Dot(n2, n0)) >= 1.0f)
                inLine++;
            if ((float)fabs(Dot(n2, n1)) >= 1.0f)
                inLine++;
            if ((unsigned int)inLine >= 2) {
                sprintf(text, "Face as Line - %s (3 pnts in line)", s->m_blocks[n]->m_18->m_8->m_name);
                LMG_Log(text);
                LOG_1006f590();
                lines++;
                err |= 0x80000008;
            }
        }
    }
    s_LM_obj3 **l = s->m_lights;
    for (i = 0; i < s->m_nLights; i++, l++) {
        s_LM_link *link;
        for (link = (*l)->m_40->m_90; link; link = link->m_next)
            if (link->m_0)
                break;
        if (!link && g_1036f8a0->Is2f8(*l)) {
            c_Vector3 p = *(*l)->m_24->m_pos;
            sprintf(text, "light has no sector: %3.3f %3.3f %3.3f", p.x, p.y, p.z);
            LMG_Log(text);
            LOG_1006f590();
            err |= 4;
        }
    }
    if (lines || points)
        err |= 1;
    if (!err) {
        LMG_Log("No Errors Found.");
        LOG_1006f590();
    }
    return err;
}

// logs.dll: small engine helpers (grow types, physics queries, material window, streams, receive queue).
#include <winsock2.h>
#include <windows.h>
#include <stdlib.h>

typedef unsigned long ulong;

struct s_COM_GROW_type {
    ulong m_id;                 // +0x00
    int _04[5];
};

extern ulong g_103682e8;
extern s_COM_GROW_type g_103698e0[];

// FUNCTION: LOGS 0x1003fff0
s_COM_GROW_type *LOG_1003fff0(ulong mat)
{
    ulong id = (mat >> 16) & 0xff;
    for (ulong i = 0; i < g_103682e8; i++)
        if (g_103698e0[i].m_id == id)
            return &g_103698e0[i];
    return 0;
}

class c_RenDev;
struct s_RenVec { float x, y, z; };
struct s_RenInfo { s_RenVec m_a, m_b, m_c; };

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
    virtual void v167(); virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171();
    virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175(); virtual void v176();
    virtual void v177(); virtual void v178(); virtual void v179(); virtual void v180(); virtual void v181();
    virtual void v182(); virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186();
    virtual void v187(); virtual void v188(); virtual void v189(); virtual void v190(); virtual void v191();
    virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void GetInfo(int id, s_RenInfo *out); // +0x310
};

extern c_RenDev *g_1036f8a0;

// STUB: LOGS 0x10076040 order of the last copies
void LOG_10076040(int id, s_RenInfo *d)
{
    s_RenInfo t;
    g_1036f8a0->GetInfo(id, &t);
    d->m_b.x = t.m_a.x;
    d->m_b.y = t.m_a.y;
    d->m_b.z = t.m_a.z;
    d->m_c.x = t.m_c.x;
    d->m_c.y = t.m_c.y;
    d->m_c.z = t.m_c.z;
    d->m_a.x = t.m_b.x;
    d->m_a.y = t.m_b.y;
    d->m_a.z = t.m_b.z;
}

struct s_ListNode {
    int m_v;                    // +0x00
    s_ListNode *m_next;         // +0x04
};
struct s_ListHead {
    int _00[36];
    s_ListNode *m_90;           // +0x90
};
struct s_ListOwner {
    int _00[16];
    s_ListHead *m_40;           // +0x40
};

// FUNCTION: LOGS 0x100771e0
int LOG_100771e0(s_ListOwner **o, int v)
{
    for (s_ListNode *n = (*o)->m_40->m_90; n; n = n->m_next)
        if (n->m_v == v)
            return 1;
    return 0;
}

struct s_LMG_app {
    int _00[19];
    ulong m_flags;              // +0x4c
};
struct s_LMV_app {
    int _00[39];
    void *m_9c;                 // +0x9c
};

extern s_LMG_app *g_10372924;
extern s_LMV_app *g_10372930;

void LOG_10088570(void *p); // 0x10088570

// FUNCTION: LOGS 0x1008a460
int __stdcall LOG_1008a460(void *a, int msg, int c, int d)
{
    switch (msg) {
    case 0xf:
        if (g_10372930 && g_10372930->m_9c)
            LOG_10088570(g_10372930->m_9c);
        break;
    case 0x10:
        g_10372924->m_flags |= 8;
        g_10372924->m_flags |= 0x20;
        return 1;
    }
    return 0;
}

class c_PHS_obj;

class c_PHS_obj {
public:
    int _00[142];
    int m_nWheel;               // +0x238
    int _23c[27];
    int *m_wheelId;             // +0x2a8
    bool M_100ac9c0(int i); // 0x100ac9c0
};

struct c_COM_ColMat {
    int _00[132];
    unsigned char m_210;        // +0x210
};

struct s_sphere;

struct s_PHS_face {
    int _00[11];
    float m_nz;                 // +0x2c
    int _30[2];
    c_COM_ColMat *m_mat;        // +0x38
    int _3c[4];
};

struct s_PHS_objF {
    int _00[4];
    int m_nFace;                // +0x10
    int _14[10];
    s_PHS_face *m_face;         // +0x3c
};

int LOG_10028710(s_PHS_face *f, s_sphere *s); // 0x10028710

struct s_LogBox { float x0, x1, y0, y1, z0, z1; };
struct s_V3 { float x, y, z; };

class c_PHS_engine {
public:
    int _00[2];
    s_LogBox m_box;             // +0x08
    bool M_100cf330(c_PHS_obj *o, int i); // 0x100cf330
    void M_100d5370(int a, int b); // 0x100d5370
    bool M_100d6630(c_PHS_obj *o, s_sphere *s, float r); // 0x100d6630
};

// FUNCTION: LOGS 0x100cf330
bool c_PHS_engine::M_100cf330(c_PHS_obj *o, int i)
{
    int k;
    for (k = 0; k < o->m_nWheel; k++)
        if (o->m_wheelId[k] == i)
            break;
    if (k == o->m_nWheel)
        return false;
    return o->M_100ac9c0(k);
}

// FUNCTION: LOGS 0x100d5370
void c_PHS_engine::M_100d5370(int a, int b)
{
    s_V3 *mn = (s_V3 *)a;
    s_V3 *mx = (s_V3 *)b;
    mn->x = m_box.x0;
    mn->y = m_box.y0;
    mn->z = m_box.z0;
    mx->x = m_box.x1;
    mx->y = m_box.y1;
    mx->z = m_box.z1;
}

// FUNCTION: LOGS 0x100d6630
bool c_PHS_engine::M_100d6630(c_PHS_obj *o, s_sphere *s, float r)
{
    s_PHS_objF *p = (s_PHS_objF *)o;
    for (int i = 0; i < p->m_nFace; i++) {
        if (!(p->m_face[i].m_nz < r) && !(p->m_face[i].m_mat->m_210 & 2) && LOG_10028710(&p->m_face[i], s) == 1)
            return true;
    }
    return false;
}

struct s_Cells {
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
};

extern int g_10fa62b4;
extern unsigned int g_10fa62b8;
extern unsigned int g_10fa62bc;

// FUNCTION: LOGS 0x100e10e0
void *LOG_100e10e0()
{
    s_Cells *p = (s_Cells *)malloc(sizeof(s_Cells));
    if (p) {
        p->m_0 = 0;
        p->m_4 = 1;
        p->m_8 = 0;
        g_10fa62b4++;
        g_10fa62b8 += 0x32;
        g_10fa62bc += 0x64;
    }
    return p;
}

struct s_Stream {
    int _00[7];
    ulong m_size;               // +0x1c
    int _20[5];
    ulong m_pos;                // +0x34
};

extern void *g_10ff7da4;

int LOG_10130dd0(void *tab, ulong id, void *out); // 0x10130dd0
int LOG_10130e30(void *tab, ulong id); // 0x10130e30

// FUNCTION: LOGS 0x101108b0
int LOG_101108b0(void *f, ulong pos)
{
    s_Stream *s;
    int ok = 1;
    if (LOG_10130dd0(g_10ff7da4, (ulong)f, &s))
        return 0;
    if (s->m_size > pos)
        s->m_pos = pos;
    else
        ok = 0;
    LOG_10130e30(g_10ff7da4, (ulong)f);
    return ok;
}

ulong LOG_10130a40(HANDLE h, int set); // 0x10130a40
int LOG_1012efe0(char *s); // 0x1012efe0
unsigned int LOG_101306a0(char *d, char *s); // 0x101306a0

class c_RecvQueue {
public:
    int _00[10];
    HANDLE m_28;                // +0x28
    int _2c;
    int m_30;                   // +0x30
    SOCKET m_34;                // +0x34
    int _38;
    char *m_3c;                 // +0x3c
    int m_40;                   // +0x40
    int m_44;                   // +0x44
    HANDLE m_48;                // +0x48
    int M_10126570();
    int M_10126840(char *name, int *len, int *x);
};

// FUNCTION: LOGS 0x10126570
int c_RecvQueue::M_10126570()
{
    m_30 = 1;
    if (m_48) {
        LOG_10130a40(m_28, 1);
        WaitForMultipleObjects(1, &m_48, TRUE, INFINITE);
        CloseHandle(m_48);
        m_48 = 0;
    }
    if (m_34 != INVALID_SOCKET) {
        closesocket(m_34);
        m_34 = INVALID_SOCKET;
    }
    m_44 = 0;
    return 0;
}

// FUNCTION: LOGS 0x10126840
int c_RecvQueue::M_10126840(char *name, int *len, int *x)
{
    *len = LOG_1012efe0(m_3c) + 1;
    *x = m_40;
    LOG_101306a0(name, m_3c);
    return 0;
}

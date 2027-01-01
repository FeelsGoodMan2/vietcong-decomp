// logs.dll: light map build driver, walks all faces and dispatches per texture / per node.
#include <windows.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };

struct s_LM_mesh;
struct s_LM_node {
    int _00[6];
    s_LM_mesh *m_18;            // +0x18
};

struct s_LM_page14c {
    int _00[21];
    void *m_54;                 // +0x54
    int m_58;                   // +0x58
    void Clear()
    {
        if (m_54) {
            HeapFree(g_110cb9f0, 0, m_54);
            m_54 = 0;
        }
        m_54 = 0;
        m_58 = 0;
    }
};

struct s_UWpatch {
    int _00[2];
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
    int _10[74];
    s_LM_node *m_138;           // +0x138
    int _13c[4];
    s_LM_page14c *m_14c;        // +0x14c
    int _150[6];
    void FreePage()
    {
        if (m_14c)
            m_14c->Clear();
        if (m_14c) {
            operator delete(m_14c);
            m_14c = 0;
        }
    }
};

struct s_LM_faces {
    unsigned int m_n;           // +0x00
    s_UWpatch *m_4;             // +0x04
};

struct s_LM_frame {
    c_Vector3 m_0, m_c, m_18;
};

struct s_LMG_app {
    int _00[19];
    ulong m_flags;              // +0x4c
    int _50[2];
    int m_58;                   // +0x58
    int m_5c;                   // +0x5c
    int _60[3];
    s_LM_faces *m_6c;           // +0x6c
    int _70[4];
    float m_80;                 // +0x80
    int m_84;
    int m_88;                   // +0x88
    int _8c[2];
    c_Vector3 m_94;             // +0x94
    c_Vector3 m_a0;             // +0xa0
    c_Vector3 m_ac;             // +0xac
    int _b8;
    s_LM_mesh *m_bc;            // +0xbc
    int _c0[16];
    HWND m_100;                 // +0x100
    int _104[6];
    int m_11c;                  // +0x11c
    int m_120;
    int m_124;                  // +0x124
};
extern s_LMG_app *g_10372924;

class c_RenDev {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void M_310(s_LM_mesh *mesh, s_LM_frame *out);
};
extern c_RenDev *g_1036f8a0;

int LOG_1007ae50(int firstPage, s_UWpatch *faces, unsigned int n); // 0x1007ae50
void LOG_1007bbe0(s_UWpatch *faces, unsigned int n); // 0x1007bbe0
void LOG_1007c050(); // 0x1007c050

static inline void Progress2Start(unsigned int n)
{
    if (g_10372924->m_100) {
        g_10372924->m_80 = 32000.0f / (float)(n ? n : 1);
        HWND h = GetDlgItem(g_10372924->m_100, 0x478);
        SendMessageA(h, 0x401, 0, 0x7d000000);
    }
}

static inline void Progress2Reset()
{
    if (g_10372924->m_100) {
        g_10372924->m_88 = 0;
        HWND h = GetDlgItem(g_10372924->m_100, 0x478);
        SendMessageA(h, 0x402, 0, 0);
    }
}

// STUB: LOGS 0x1007c1c0 complete logic; stack slot layout (emutest OK with 1-5 faces)
int LOG_1007c1c0(int flags)
{
    g_10372924->m_5c = 0;
    g_10372924->m_58 = 0;
    int mode = flags & 3;
    unsigned int total = 0;
    s_LM_mesh *mesh = 0;
    int res = 0;
    int tex0 = -1;
    int tex1 = -1;
    s_UWpatch *start = 0;
    unsigned int n = 0;
    if (mode == 0) {
        LOG_1007c050();
        Progress2Start(g_10372924->m_6c->m_n);
        Progress2Reset();
        g_10372924->m_124 = 0;
        g_10372924->m_11c = 0;
    } else if (mode == 1) {
        Progress2Start(g_10372924->m_6c->m_n);
        Progress2Reset();
        g_10372924->m_124 = 0;
        g_10372924->m_11c = 0;
    }
    s_UWpatch *f = g_10372924->m_6c->m_4;
    int page = 0;
    for (unsigned int i = 0; i < g_10372924->m_6c->m_n; i++, f++) {
        switch (mode) {
        case 0:
            if (tex0 != f->m_8 || tex1 != f->m_c) {
                if (n)
                    page += LOG_1007ae50(page, start, n);
                n = 0;
                start = f;
                tex0 = f->m_8;
                tex1 = f->m_c;
            }
            if (mesh != f->m_138->m_18) {
                page = 0;
                mesh = f->m_138->m_18;
            }
            f->FreePage();
            n++;
            total++;
            if (g_10372924->m_flags & 2) {
                g_10372924->m_bc = f->m_138->m_18;
                return total;
            }
            break;
        case 1:
            if (mesh != f->m_138->m_18) {
                s_LMG_app *app = g_10372924;
                s_LM_frame fr;
                g_1036f8a0->M_310(f->m_138->m_18, &fr);
                app->m_a0 = fr.m_0;
                app->m_94 = fr.m_c;
                app->m_ac = fr.m_18;
                if (n)
                    LOG_1007bbe0(start, n);
                mesh = f->m_138->m_18;
                tex0 = f->m_8;
                tex1 = f->m_c;
                n = 0;
                start = f;
            }
            n++;
            total++;
            if (g_10372924->m_flags & 2) {
                g_10372924->m_bc = f->m_138->m_18;
                return res;
            }
            break;
        case 2:
            f->FreePage();
            break;
        }
    }
    if (mode == 0) {
        if (n)
            LOG_1007ae50(page, start, n);
    } else if (mode == 1) {
        if (n)
            LOG_1007bbe0(start, n);
    }
    res = 1;
    if (mode == 0)
        return total;
    return res;
}

// logs.dll: COM_SH_* / COM_SB_* shaders and state blocks.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef unsigned long ulong;

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102();
    virtual void DestroyShader(ulong h); // +0x19c
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113();
    virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133();
    virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153();
    virtual void v154(); virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159(); virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164();
    virtual void ReleaseSB(ulong h); // +0x294
    virtual void v166(); virtual void v167();
    virtual void SetSB(void *a, void *b); // +0x2a0
};

struct s_SHpass {
    ulong m_flags;              // +0x00
    ulong m_h[2];               // +0x04
    int _0c[6];
};

class c_SH {
public:
    ulong m_n;                  // +0x00
    s_SHpass *m_pass;           // +0x04
    int m_8;                    // +0x08

    void Release();
};

// parsed shader file
struct s_SHdesc {
    ulong m_n;                  // +0x00
    int _04[33];
};

struct s_SBtable {
    ulong m_h[2][10];
};

extern HANDLE g_110cb9f0;
extern c_RenDev *g_1036f8a0;
extern s_SHdesc *g_10ff79b0;
extern c_SH *g_10ff7870[80];
extern ulong g_10ff79b4[8];
extern ulong g_10ff79d8[2][10];

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
int BF_FileExist(char *n); // 0x1001c750
int LOG_100dd760(char *name); // 0x100dd760
c_SH *LOG_10104a10(s_SHdesc *d, int *err, int f); // 0x10104a10

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

static inline void PASS_Release(s_SHpass *p)
{
    for (int j = 0; j < 2; j++) {
        if (p->m_h[j]) {
            g_1036f8a0->ReleaseSB(p->m_h[j]);
            p->m_h[j] = 0;
        }
    }
}

static inline void SH_Release(c_SH *s)
{
    for (ulong i = 0; i < s->m_n; i++)
        PASS_Release(&s->m_pass[i]);
    if (s->m_pass)
        HeapFree(g_110cb9f0, 0, s->m_pass);
    if (s)
        HeapFree(g_110cb9f0, 0, s);
}

// FUNCTION: LOGS 0x10104dc0
void LOG_10104dc0()
{
    for (unsigned int i = 0; i < 8; i++)
        if (g_10ff79b4[i])
            g_1036f8a0->DestroyShader(g_10ff79b4[i]);
    memset(g_10ff79b4, 0, sizeof(g_10ff79b4));
}

// FUNCTION: LOGS 0x101051e0
int COM_SH_Release()
{
    if (g_1036f8a0)
        g_1036f8a0->SetSB(g_10ff7870, g_10ff79d8);
    for (unsigned int i = 0; i < 80; i++) {
        if (g_10ff7870[i]) {
            SH_Release(g_10ff7870[i]);
            g_10ff7870[i] = 0;
        }
    }
    for (unsigned int k = 0; k < 2; k++) {
        for (int j = 0; j < 10; j++) {
            if (g_10ff79d8[k][j]) {
                g_1036f8a0->ReleaseSB(g_10ff79d8[k][j]);
                g_10ff79d8[k][j] = 0;
            }
        }
    }
    return 1;
}

// FUNCTION: LOGS 0x10105300
void c_SH::Release()
{
    SH_Release(this);
}

// FUNCTION: LOGS 0x10105390
int COM_SB_CreateFromFile(char *name, ulong *out)
{
    int err;
    c_SH *s;
    unsigned int i;
    s_SHdesc d;
    if (!BF_FileExist(name))
        goto fail;
    memset(&d, 0, sizeof(d));
    g_10ff79b0 = &d;
    err = LOG_100dd760(name);
    if (err)
        COM_message("Compiling file '%s' errors: %d", name, err);
    if (d.m_n != 1) {
        LG(1, "COM_SB_CreateFromFile %s: phases!=1", name);
fail:
        return 0;
    }
    s = LOG_10104a10(&d, 0, 0);
    out[0] = s->m_pass->m_h[0];
    out[1] = s->m_pass->m_h[1];
    for (i = 0; i < 2; i++)
        s->m_pass->m_h[i] = 0;
    SH_Release(s);
    return 1;
}

// FUNCTION: LOGS 0x101054d0
c_SH *COM_SH_CreateFromFile(char *name)
{
    if (BF_FileExist(name)) {
        s_SHdesc d;
        memset(&d, 0, sizeof(d));
        g_10ff79b0 = &d;
        int err = LOG_100dd760(name);
        if (err)
            COM_message("Compiling file '%s' errors: %d", name, err);
        return LOG_10104a10(&d, 0, 0);
    }
    return 0;
}

// FUNCTION: LOGS 0x10105550
void COM_c_SH_Release(c_SH *s)
{
    SH_Release(s);
}

// FUNCTION: LOGS 0x101055e0
void COM_SB_Init(ulong id, char *name)
{
    if (id >= 10) {
        LG(1, "COM_SHADER_Init: wrong id: %d", id);
        return;
    }
    ulong h[2];
    char path[64];
    sprintf(path, "ini\\%s\\shader_%s.txt", "shaders2", name);
    if (COM_SB_CreateFromFile(path, h)) {
        g_10ff79d8[0][id] = h[0];
        g_10ff79d8[1][id] = h[1];
    }
}

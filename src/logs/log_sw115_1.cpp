// logs.dll: small exports, list 115 (BES, debugger, burn objects, colmat).
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    void Mul(float f) { x *= f; y *= f; z *= f; }
};

class c_Matrix {
public:
    float m[16];
};

struct s_sphere;
struct SCRIPT;
extern HANDLE g_110cb9f0;

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    ulong **m_link;             // +0x08
    int _0c[20];
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    ulong m_flags;              // +0x64
    void *m_68;                 // +0x68

    void Release(ulong *link); // 0x10008250
    void SetPos(float x, float y, float z) { m_move->m_pos.x = x; m_move->m_pos.y = y; m_move->m_pos.z = z; m_flags |= 4; }
    void SetScale(float x, float y, float z) { m_move->m_scale.x = x; m_move->m_scale.y = y; m_move->m_scale.z = z; m_flags |= 0xc; }
    void SetRot(float x, float y, float z) { m_move->m_rot.x = x; m_move->m_rot.y = y; m_move->m_rot.z = z; m_flags |= 4; }
};

void LOG_1000f570(c_Matrix *m, float *rx, float *ry, float *rz, float *sx, float *sy, float *sz, float *px, float *py, float *pz); // 0x1000f570

// FUNCTION: LOGS 0x10012b80
void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m)
{
    float rx, ry, rz, sx, sy, sz, px, py, pz;
    LOG_1000f570(m, &rx, &ry, &rz, &sx, &sy, &sz, &px, &py, &pz);
    if ((float)fabs(sx) < 1e-7f)
        sx = 1.0f;
    if ((float)fabs(sy) < 1e-7f)
        sy = 1.0f;
    if ((float)fabs(sz) < 1e-7f)
        sz = 1.0f;
    p->SetPos(px, py, pz);
    p->SetScale(sx, sy, sz);
    p->SetRot(rx, ry, rz);
}

struct SDB_LIST {
    int M_1012b3f0(int h, char *name); // 0x1012b3f0
    int M_1012b600(SCRIPT *s); // 0x1012b600
    int M_1012b760(int h); // 0x1012b760
    int M_1012c780(); // 0x1012c780
};

struct s_DBG_10241598 {
    void M_1001dda0(); // 0x1001dda0
    void M_1001dea0(); // 0x1001dea0
};

struct s_Cam {
    int _00[9];
    c_Vector3 m_24;             // +0x24
    c_Vector3 m_30;             // +0x30
};

class c_RenDev {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual HWND GetHWnd();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual s_Cam *GetCamera();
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
    virtual void GetObjColor(void *o, float *r, float *g, float *b);
};

extern SDB_LIST g_1106f940;
extern s_DBG_10241598 g_10241598;
extern HHOOK g_102418dc;
extern HWND g_102418e0;
extern c_RenDev *g_1036f8a0;

LRESULT CALLBACK LOG_1001e0f0(int code, WPARAM w, LPARAM l); // 0x1001e0f0
BOOL CALLBACK LOG_1001ef60(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x1001ef60
BOOL CALLBACK LOG_10020370(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x10020370

// FUNCTION: LOGS 0x100206b0
int DebugerExceptionHandler(SCRIPT *s, unsigned int code, unsigned int a, unsigned int b)
{
    switch (code) {
    case 0xffff:
        g_1106f940.M_1012b3f0(a, (char *)b);
        return 0;
    case 0:
        g_1106f940.M_1012b600(s);
        g_102418dc = SetWindowsHookExA(WH_KEYBOARD, LOG_1001e0f0, 0, GetCurrentThreadId());
        g_10241598.M_1001dda0();
        if (!g_102418e0) {
            DialogBoxParamA(GetModuleHandleA(0), (LPCSTR)0x65, g_1036f8a0->GetHWnd(), LOG_1001ef60, 0);
            g_102418e0 = 0;
        } else {
            DialogBoxParamA(GetModuleHandleA(0), (LPCSTR)0x65, g_102418e0, LOG_1001ef60, 0);
        }
        g_10241598.M_1001dea0();
        g_1106f940.M_1012c780();
        UnhookWindowsHookEx(g_102418dc);
        return 0;
    case 0x10000:
        g_102418dc = SetWindowsHookExA(WH_KEYBOARD, LOG_1001e0f0, 0, GetCurrentThreadId());
        g_10241598.M_1001dda0();
        DialogBoxParamA(GetModuleHandleA(0), (LPCSTR)0x6c, g_1036f8a0->GetHWnd(), LOG_10020370, 0);
        g_102418e0 = 0;
        g_10241598.M_1001dea0();
        UnhookWindowsHookEx(g_102418dc);
        return 0;
    case 0x10001:
        g_1106f940.M_1012b760(a);
        break;
    }
    return 0;
}

void COM_message(char *fmt, ...); // 0x101383a0

class c_BurnFx {
public:
    void Release(); // 0x10024c90
};

struct s_BurnModel {
    int _00[7];
    c_POS *m_1c;                // +0x1c
    ulong m_20;                 // +0x20
};

class c_COM_BURN_obj {
public:
    unsigned char m_flags;      // +0x00
    c_POS *m_04;                // +0x04
    c_BurnFx *m_08;             // +0x08
    int _0c[2];
    int m_14;                   // +0x14
    void *m_18;                 // +0x18
    s_BurnModel *m_1c;          // +0x1c
    int m_20;                   // +0x20
    void *m_24;                 // +0x24

    void StopAll(); // 0x10020b90
    int GetSpheres(s_sphere *s, unsigned int *n, unsigned int max); // 0x100217e0
};

struct s_BurnPos {
    int _00[36];
    int m_90;                   // +0x90
};

extern struct s_BurnLights g_10249fe0;
#define g_1024a018 (*(unsigned int *)((char *)&g_10249fe0 + 0x38))
extern struct s_BurnLights g_10245f68;
#define g_10245fd8 ((c_COM_BURN_obj **)((char *)&g_10245f68 + 0x70))

static inline void LOG_PosRelease(c_POS *p, ulong *link)
{
    if (link) {
        unsigned int i;
        for (i = 0; i < p->m_nLink; i++)
            if (p->m_link[i] == link)
                break;
        p->m_link[i] = p->m_link[--p->m_nLink];
    }
    if (--p->m_refs == 0) {
        if (p->m_parent)
            p->m_parent->Release(&p->m_flags);
        BES_FREE(p->m_link);
        BES_FREE(p->m_68);
        BES_FREE(p->m_move);
        if (p)
            HeapFree(g_110cb9f0, 0, p);
    }
}

static inline void LOG_BurnListRemove(c_COM_BURN_obj *o)
{
    unsigned int i;
    for (i = 0; i < g_1024a018; i++)
        if (g_10245fd8[i] == o) {
            g_10245fd8[i] = g_10245fd8[--g_1024a018];
            return;
        }
    COM_message("COM_BURN_List_Remove() failed");
}

static __forceinline void LOG_BurnPosUnlink(c_POS *p, ulong *link)
{
    if (link != 0) {
        unsigned int i;
        for (i = 0; i < p->m_nLink; i++)
            if (p->m_link[i] == link)
                break;
        p->m_link[i] = p->m_link[--p->m_nLink];
    }
    if (--p->m_refs == 0) {
        if (p->m_parent != 0)
            p->m_parent->Release(&p->m_flags);
        BES_FREE(p->m_link);
        BES_FREE(p->m_68);
        BES_FREE(p->m_move);
        BES_FREE(p);
    }
}

static __forceinline void LOG_BurnModelFree(s_BurnModel *m)
{
    LOG_BurnPosUnlink(m->m_1c, &m->m_20);
    BES_FREE(m);
}

// FUNCTION: LOGS 0x10025270
void COM_BURNOBJ_Release(c_COM_BURN_obj *o)
{
    if (!(o->m_flags & 4))
        LOG_BurnListRemove(o);
    ((s_BurnPos *)o->m_04)->m_90 = 0;
    BES_FREE(o->m_18);
    o->m_14 = 0;
    o->StopAll();
    o->m_20 = 0;
    BES_FREE(o->m_24);
    if (o->m_1c) {
        LOG_BurnModelFree(o->m_1c);
        o->m_1c = 0;
    }
    if (o->m_08) {
        o->m_08->Release();
        o->m_08 = 0;
    }
    BES_FREE(o);
}

struct s_BurnSpheres {
    float m_s[100][4];
    ~s_BurnSpheres() {}
};

struct s_BurnLights {
    int m_count;                // +0x00
    char *m_sph;                // +0x04
    int _08[2];
    void **m_obj;               // +0x10

    void M_100268b0(s_sphere *s, unsigned int n); // 0x100268b0
    void M_10026bd0(float dt); // 0x10026bd0
};

extern float g_10249fdc;
extern s_BurnLights g_10249fe0;
void COM_RenderSphere(s_sphere *s, int n, c_Matrix *m, ulong col, int flag); // 0x100e99a0

static inline unsigned int LOG_BurnCollect(s_sphere *s, unsigned int max)
{
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_1024a018; i++)
        if (!g_10245fd8[i]->GetSpheres(s, &n, max))
            return max;
    return n;
}

// FUNCTION: LOGS 0x10026ed0
void COM_BURNLIGHT_DoTick(float dt)
{
    static s_BurnSpheres spheres;
    g_10249fdc -= dt;
    if (g_10249fdc < 0.0f) {
        g_10249fdc = 2.0f;
        unsigned int k = 100;
        unsigned int n = 0;
        unsigned int i;
        for (i = 0; i < g_1024a018; i++) {
            if (!g_10245fd8[i]->GetSpheres((s_sphere *)spheres.m_s, &n, 100))
                goto got;
        }
        k = n;
    got:
        g_10249fe0.M_100268b0((s_sphere *)spheres.m_s, k);
    }
    g_10249fe0.M_10026bd0(dt);
    if ((GetKeyState('Q') & 0x4000) && (GetKeyState('P') & 0x4000)) {
        for (int i = 0; i < g_10249fe0.m_count; i++) {
            float r, g, b;
            g_1036f8a0->GetObjColor(g_10249fe0.m_obj[i], &r, &g, &b);
            ulong col = (((((int)(r * 255.0f) | 0x1000) << 8) | (int)(g * 255.0f)) << 8) | (int)(b * 255.0f);
            COM_RenderSphere((s_sphere *)(g_10249fe0.m_sph + i * 16), 10, 0, col, 0);
        }
    }
}

struct s_COM_ColMat_CharEvent {
    int m_[3];
};

class c_COM_ColMat {
public:
    int _000[0x8d];
    s_COM_ColMat_CharEvent m_ev[8][32];   // +0x234
    int _e34[35];
    c_COM_ColMat *m_ec0;        // +0xec0
};

extern c_COM_ColMat *g_10368de4[26][27];

// FUNCTION: LOGS 0x1003fcb0
void COM_ColMat_Release()
{
    for (unsigned int i = 0; i < 26; i++)
        for (unsigned int j = 0; j < 27; j++) {
            c_COM_ColMat *p = g_10368de4[i][j];
            if (p) {
                BES_FREE(p->m_ec0);
                BES_FREE(g_10368de4[i][j]);
            }
        }
}

struct c_cface {
    int _00[14];
    c_COM_ColMat *m_38;         // +0x38
};

c_cface *COL_GetLineFirstCollision(c_Vector3 *pos, c_Vector3 *dir, float *dist, int low); // 0x10033330

// FUNCTION: LOGS 0x1003fd40
s_COM_ColMat_CharEvent *COM_ColMat_GetCharEvent(ulong a, ulong b, c_Vector3 *pos, c_Vector3 *dir, int low)
{
    float dist;
    c_cface *f = COL_GetLineFirstCollision(pos, dir, &dist, 1);
    if (f) {
        dir->Mul(dist);
        if (low && f->m_38->m_ec0)
            return &f->m_38->m_ec0->m_ev[a][b];
        return &f->m_38->m_ev[a][b];
    }
    return 0;
}

struct s_COM_GROW_type {
    int m_[6];
    void Load(ulong id, char *dir); // 0x1003fdd0
};

extern ulong g_103682e8;
extern s_COM_GROW_type g_103698e0[];
void COM_COL_GR_GetTypes(bool *types, ulong n); // 0x10033220
void LOG_100331f0(); // 0x100331f0

// FUNCTION: LOGS 0x1003ff50
void COM_GROW_Init(char *dir)
{
    bool types[128];
    g_103682e8 = 0;
    memset(types, 0, sizeof types);
    COM_COL_GR_GetTypes(types, 128);
    for (unsigned int i = 0; 128 > i; i++) {
        if (types[i]) {
            g_103698e0[g_103682e8].Load(i, dir);
            g_103682e8++;
        }
    }
    LOG_100331f0();
}

struct s_lig_scene_lighting;
s_lig_scene_lighting *COM_REN_GetSceneLighting(); // 0x100e9600

struct s_lig_compute_info {
    unsigned int m_flags;       // +0x00
    int _04;
    c_Vector3 *m_08;            // +0x08
    s_lig_scene_lighting *m_0c; // +0x0c
};

extern c_Vector3 g_103728b8;

static inline c_Vector3 LOG_MatDir(const c_Matrix *m)
{
    c_Vector3 v(0.0f, 1.0f, 0.0f);
    if (m) {
        v.x = m->m[4];
        v.y = m->m[5];
        v.z = m->m[6];
    }
    return v;
}

// STUB: LOGS 0x1006e3a0 matrix temporaries
void LIG_Fill_Light_Compute_info(s_lig_compute_info *info)
{
    info->m_flags |= 1;
    s_Cam *cam = g_1036f8a0->GetCamera();
    c_Vector3 u = cam->m_30;
    c_Vector3 d = cam->m_24;
    c_Matrix mx;
    mx.m[0] = u.z * d.y - u.y * d.z;
    mx.m[1] = u.x * d.z - u.z * d.x;
    mx.m[2] = u.y * d.x - u.x * d.y;
    mx.m[4] = d.x;
    mx.m[5] = d.y;
    mx.m[6] = d.z;
    mx.m[8] = u.x;
    mx.m[9] = u.y;
    mx.m[10] = u.z;
    g_103728b8 = LOG_MatDir(&mx);
    info->m_08 = &g_103728b8;
    info->m_0c = COM_REN_GetSceneLighting();
}

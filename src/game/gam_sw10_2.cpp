// Editor start-up, mouse picking, scene lighting settings and their dialog.
#include <windows.h>
#include <commctrl.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    void Normalize()
    {
        float l = (float)sqrt(x * x + y * y + z * z);
        if (l > 0.0f) {
            l = 1.0f / l;
            x *= l;
            y *= l;
            z *= l;
        }
    }
    float x, y, z;
    c_Vector3() {}
};
inline c_Vector3 V_Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = b.z * a.y - b.y * a.z;
    r.y = b.x * a.z - b.z * a.x;
    r.z = b.y * a.x - b.x * a.y;
    return r;
}
inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

struct s_lig_scene_lighting;
struct s_COM_SceneLightFog;
struct s_ED_objPropDlg {
    int m_00;
    unsigned char m_04[6];
    float m_0c[3];
    float m_18;
    float m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
};
struct s_ED_ligFog { int m_0; int m_4; unsigned int m_8; float m_c, m_10, m_14, m_18; unsigned int m_1c; float m_20, m_24, m_28; };
class c_ED_light {
public:
    void Reset();                                   // 0x100597d0
    c_Vector3 m_0;
    c_Vector3 m_c;
    c_Vector3 m_18;
    s_ED_ligFog m_24;
    float m_50, m_54;
};

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long fl);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long len);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) void COM_SAREA_Init(unsigned long n);
__declspec(dllimport) int COM_REG_GetDword(char *name, unsigned long *v, unsigned long def);
__declspec(dllimport) void COM_REN_SetSceneLighting(s_lig_scene_lighting *l);
__declspec(dllimport) void COM_REN_SetBackgroudFogColor(unsigned long c);
__declspec(dllimport) void COM_REN_SetSceneLightFog(s_COM_SceneLightFog *f);

struct s_ED_cam { c_Vector3 m_0; float m_c, m_10, m_14, m_18, _1c, _20; c_Vector3 m_24, m_30; };
#define VF(n) virtual void V##n();
class c_GAM_drvE {
public:
    VF(0) VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10) VF(11) VF(12) VF(13) VF(14)
    virtual unsigned int GetW();                    // +0x3c
    virtual unsigned int GetH();                    // +0x40
    VF(17) VF(18) VF(19) VF(20) VF(21) VF(22) VF(23)
    virtual HWND GetWnd();                          // +0x60
    VF(25) VF(26) VF(27)
    virtual s_ED_cam *GetCam();                     // +0x70
    VF(29)
    virtual float GetZoom();                        // +0x78
    VF(31)
    virtual int GetWide();                          // +0x80
    VF(33) VF(34)
    virtual int IsWide();                           // +0x8c
    VF(36) VF(37) VF(38) VF(39) VF(40) VF(41) VF(42) VF(43) VF(44) VF(45) VF(46) VF(47) VF(48) VF(49)
    VF(50) VF(51) VF(52) VF(53) VF(54) VF(55) VF(56) VF(57) VF(58) VF(59) VF(60) VF(61) VF(62) VF(63)
    VF(64) VF(65) VF(66) VF(67) VF(68) VF(69) VF(70) VF(71) VF(72) VF(73) VF(74) VF(75) VF(76) VF(77)
    VF(78) VF(79) VF(80) VF(81) VF(82) VF(83) VF(84) VF(85) VF(86) VF(87) VF(88) VF(89) VF(90) VF(91)
    VF(92) VF(93) VF(94) VF(95) VF(96) VF(97) VF(98) VF(99) VF(100) VF(101) VF(102) VF(103) VF(104)
    VF(105) VF(106) VF(107) VF(108) VF(109) VF(110) VF(111) VF(112) VF(113) VF(114)
    virtual void SetName(char *s);                  // +0x1cc
};
extern c_GAM_drvE *g_1077748c;
extern HANDLE g_1077774c;
extern float g_10777488, g_10777484;

struct s_ED_mat { float m[4][4]; };
s_ED_mat *GAM_MatFromAxes(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, s_ED_mat *m); // 0x10028c80
inline c_Vector3 ED_MatMul(c_Vector3 v, s_ED_mat *m)
{
    if (!m)
        return v;
    c_Vector3 r;
    float w = 1.0f / (v.x * m->m[0][3] + v.y * m->m[1][3] + v.z * m->m[2][3] + m->m[3][3]);
    r.x = (v.x * m->m[0][0] + v.y * m->m[1][0] + v.z * m->m[2][0] + m->m[3][0]) * w;
    r.y = (v.x * m->m[0][1] + v.y * m->m[1][1] + v.z * m->m[2][1] + m->m[3][1]) * w;
    r.z = (v.x * m->m[0][2] + v.y * m->m[1][2] + v.z * m->m[2][2] + m->m[3][2]) * w;
    return r;
}

inline void ED_DirMat(const c_Vector3 *y, const c_Vector3 *z, s_ED_mat *m)
{
    c_Vector3 r;
    r = V_Cross(*y, *z);
    GAM_MatFromAxes(&r, y, z, m);
}

struct s_ED_ray { c_Vector3 m_0, m_c; float m_18; int _1c; c_Vector3 m_20; int m_2c; int m_30; };
struct s_ED_slot {
    void Prop(int a, void *e, void *data);          // 0x1003ba50
};
class c_ED_ent_listP {
public:
    int Pick(unsigned int x, unsigned int y, c_Vector3 *pos, c_Vector3 *nrm, int flags); // 0x10048770
    int _00[9];
    s_ED_slot **m_24;
    unsigned int m_28;
};

// FUNCTION: GAME 0x10048770
int c_ED_ent_listP::Pick(unsigned int x, unsigned int y, c_Vector3 *pos, c_Vector3 *nrm, int flags)
{
    float best, t, h;
    s_ED_mat m;
    s_ED_ray r;
    c_Vector3 v;
    float fx = (float)x - g_10777488 * 0.5f;
    float fy = (float)y - g_10777484 * 0.5f;
    s_ED_cam *cam = g_1077748c->GetCam();
    t = (float)tan(cam->m_c * 0.5f);
    h = g_10777488 * 0.5f;
    v.x = -(fx / h * t);
    v.y = 1.0f;
    v.z = -(fy / h * t);
    v.x = -v.x;
    ED_DirMat(&cam->m_24, &cam->m_30, &m);
    c_Vector3 p = ED_MatMul(v, &m);
    r.m_0 = cam->m_0;
    r.m_c = V_Mul(p, 1000.0f);
    r.m_2c = flags;
    best = FLT_MAX;
    for (unsigned int i = 1; i < m_28; i++) {
        if (m_24[i]) {
            r.m_18 = FLT_MAX;
            m_24[i]->Prop(0x65, 0, &r);
            if (r.m_18 < best) {
                best = r.m_18;
                *nrm = r.m_20;
            }
        }
    }
    if (best < FLT_MAX) {
        *pos = V_Add(cam->m_0, V_Mul(r.m_c, best));
        return 1;
    }
    return 0;
}

extern c_ED_light g_106a5240;
extern HWND g_1054eee0;
extern int g_106ab3ac;
extern int g_1022fae4;
void ED_LigDlgFill(HWND w);                         // 0x10058590
void ED_LigDlgUpdate(HWND w);                       // 0x10058de0

#define SCS_F(n, v) BF_FileRead(f, &v, n)
#define SCS_M(t, v) v = *(t *)p; p += sizeof(t)

// FUNCTION: GAME 0x10059880
int ED_SCS_Load(void *f, char *p, c_ED_light *l)
{
    int cur, ver;
    if (!l) {
        l = (c_ED_light *)&g_106a5240;
        cur = 1;
    } else {
        cur = 0;
    }
    l->Reset();
    int size;
    if (f) {
        BF_FileRead(f, &ver, 4);
        switch (ver) {
        default:
            LG(1, "ED_SCS_Load");
            break;
        case 2:
            SCS_F(12, l->m_0);
            SCS_F(12, l->m_18);
            SCS_F(12, l->m_c);
            SCS_F(4, l->m_24.m_0);
            SCS_F(4, l->m_24.m_8);
            SCS_F(4, l->m_24.m_c);
            SCS_F(4, l->m_24.m_10);
            SCS_F(4, l->m_24.m_4);
            SCS_F(4, l->m_24.m_1c);
            SCS_F(4, l->m_24.m_14);
            SCS_F(4, l->m_24.m_18);
            SCS_F(4, l->m_24.m_20);
            SCS_F(4, l->m_50);
            SCS_F(4, l->m_54);
            break;
        case 1:
            SCS_F(12, l->m_0);
            SCS_F(12, l->m_18);
            SCS_F(12, l->m_c);
            SCS_F(4, l->m_24.m_0);
            SCS_F(4, l->m_24.m_8);
            SCS_F(4, l->m_24.m_c);
            SCS_F(4, l->m_24.m_10);
            SCS_F(4, l->m_24.m_4);
            SCS_F(4, l->m_24.m_1c);
            SCS_F(4, l->m_24.m_14);
            SCS_F(4, l->m_24.m_18);
            SCS_F(4, l->m_24.m_20);
            break;
        }
        size = 0;
    } else {
        char *start = p;
        SCS_M(int, ver);
        switch (ver) {
        default:
            COM_message("Say to Erik: SCO load, unknown SCS version");
            LG(1, "ED_SCS_Load");
            break;
        case 2:
            SCS_M(c_Vector3, l->m_0);
            SCS_M(c_Vector3, l->m_18);
            SCS_M(c_Vector3, l->m_c);
            SCS_M(int, l->m_24.m_0);
            SCS_M(int, l->m_24.m_8);
            SCS_M(float, l->m_24.m_c);
            SCS_M(float, l->m_24.m_10);
            SCS_M(int, l->m_24.m_4);
            SCS_M(int, l->m_24.m_1c);
            SCS_M(float, l->m_24.m_14);
            SCS_M(float, l->m_24.m_18);
            SCS_M(float, l->m_24.m_20);
            SCS_M(float, l->m_50);
            SCS_M(float, l->m_54);
            if (l->m_24.m_20 < 1.0f)
                COM_message("Say to Erik: SCO load, probably wrong LightFog.fcp: %2.2f", l->m_24.m_20);
            break;
        case 1:
            SCS_M(c_Vector3, l->m_0);
            SCS_M(c_Vector3, l->m_18);
            SCS_M(c_Vector3, l->m_c);
            SCS_M(int, l->m_24.m_0);
            SCS_M(int, l->m_24.m_8);
            SCS_M(float, l->m_24.m_c);
            SCS_M(float, l->m_24.m_10);
            SCS_M(int, l->m_24.m_4);
            SCS_M(int, l->m_24.m_1c);
            SCS_M(float, l->m_24.m_14);
            SCS_M(float, l->m_24.m_18);
            SCS_M(float, l->m_24.m_20);
            if (l->m_24.m_20 < 1.0f)
                COM_message("Say to Erik: SCO load, probably wrong LightFog.fcp: %2.2f", l->m_24.m_20);
            break;
        }
        size = p - start;
    }
    if (cur) {
        if (g_1054eee0) {
            g_106ab3ac = 0;
            ED_LigDlgFill(g_1054eee0);
            g_106ab3ac = 1;
            ED_LigDlgUpdate(g_1054eee0);
        } else {
            COM_REN_SetSceneLighting((s_lig_scene_lighting *)&g_106a5240);
            COM_REN_SetSceneLightFog((s_COM_SceneLightFog *)&g_106a5240.m_24);
        }
    }
    if (!g_1022fae4)
        COM_REN_SetBackgroudFogColor(l->m_24.m_8);
    return size;
}

struct s_ED_mat44 {
    void Identity()
    {
        memset(this, 0, sizeof(*this));
        m[0][0] = 1.0f;
        m[1][1] = 1.0f;
        m[2][2] = 1.0f;
        m[3][3] = 1.0f;
    }
    float m[4][4];
};
struct s_ED_pos { int _00[6]; float m_18, m_1c, m_20; };
struct s_ED_node {
    int m_0, m_4, m_8;
    s_ED_mat44 m_c;
    int _4c[4];
    s_ED_pos *m_5c;
    int m_60, m_64, m_68;
    void Init()
    {
        memset(this, 0, sizeof(*this));
        m_0 = 0;
        m_60 = 1;
        m_4 = 0;
        m_8 = 0;
        m_5c = 0;
        m_64 = 0;
        m_68 = 0;
        m_5c = (s_ED_pos *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_pos));
        memset(m_5c, 0, sizeof(s_ED_pos));
        m_5c->m_20 = 1.0f;
        m_5c->m_1c = 1.0f;
        m_5c->m_18 = 1.0f;
        memset(&m_c, 0, sizeof(m_c));
        m_c.m[0][0] = 1.0f;
        m_c.m[1][1] = 1.0f;
        m_c.m[2][2] = 1.0f;
        m_c.m[3][3] = 1.0f;
        m_64 |= 0xc;
    }
};
struct s_ED_glob {
    float m_0, m_4, m_8, m_c, m_10, m_14;
    s_ED_node *m_18;
    float m_1c, m_20, m_24, m_28, m_2c, m_30, m_34;
    int m_38, m_3c;
    s_ED_node *m_40;
    int _44;
    float m_48, m_4c, m_50, m_54, m_58, m_5c;
};
extern s_ED_glob g_1022cbdc;
extern int g_1022cb18[23];
extern char g_106aa2d0[];

inline float ED_Rnd()
{
    float r = (float)(rand() % 100) * 0.01f;
    return r;
}
inline s_ED_node *ED_NewNode()
{
    return (s_ED_node *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_node));
}

// FUNCTION: GAME 0x1004c240
void ED_InitState()
{
    g_1022cbdc.m_0 = FLT_MAX;
    g_1022cbdc.m_4 = FLT_MAX;
    g_1022cbdc.m_8 = FLT_MAX;
    g_1022cbdc.m_c = 1e20f;
    g_1022cbdc.m_10 = 1e20f;
    g_1022cbdc.m_14 = 1e20f;
    g_1022cbdc.m_20 = 0.1f;
    g_1022cbdc.m_24 = 1.0f;
    g_1022cbdc.m_1c = ED_Rnd() * 0.9f + 0.1f;
    g_1022cbdc.m_28 = 0.0f;
    g_1022cbdc.m_2c = 1.0f;
    g_1022cbdc.m_30 = 0.0f;
    g_1022cbdc.m_38 = 0;
    g_1022cbdc.m_3c = -1;
    g_1022cbdc.m_34 = 0.3f;
    g_1022cbdc.m_48 = FLT_MAX;
    g_1022cbdc.m_4c = FLT_MAX;
    g_1022cbdc.m_50 = FLT_MAX;
    g_1022cbdc.m_54 = FLT_MAX;
    g_1022cbdc.m_58 = FLT_MAX;
    g_1022cbdc.m_5c = FLT_MAX;
    if (!g_1022cbdc.m_18) {
        s_ED_node *n = g_1022cbdc.m_18 = ED_NewNode();
        n->Init();
    }
    if (!g_1022cbdc.m_40) {
        s_ED_node *n = g_1022cbdc.m_40 = ED_NewNode();
        n->Init();
    }
    for (int i = 0; i < 23; i++)
        g_1022cb18[i] = 1;
    g_106aa2d0[0] = 0;
    g_1077748c->SetName(g_106aa2d0);
    memset(&g_106a5240, 0, sizeof(g_106a5240));
    g_106a5240.m_24.m_0 = 0;
    g_106a5240.m_24.m_4 = 0;
    g_106a5240.m_24.m_8 = 0;
    g_106a5240.m_24.m_1c = -1;
    g_106a5240.m_24.m_18 = 2000.0f;
    g_106a5240.m_24.m_14 = 1000.0f;
    g_106a5240.m_24.m_20 = 1000.0f;
    g_106a5240.m_24.m_10 = 2000.0f;
    g_106a5240.m_24.m_c = 1000.0f;
    g_106a5240.m_0.x = 0.3f;
    g_106a5240.m_0.y = 0.3f;
    g_106a5240.m_0.z = 0.3f;
    g_106a5240.m_18.x = 0.6f;
    g_106a5240.m_18.y = 0.6f;
    g_106a5240.m_18.z = 0.6f;
    g_106a5240.m_c.x = 1.0f;
    g_106a5240.m_c.y = 1.0f;
    g_106a5240.m_c.z = -1.0f;
    g_106a5240.m_c.Normalize();
    COM_REN_SetSceneLighting((s_lig_scene_lighting *)&g_106a5240);
    COM_REN_SetBackgroudFogColor(g_106a5240.m_24.m_8);
}

inline void ED_InitSpin(HWND w, int lo, int hi)
{
    UDACCEL a[100];
    SendMessageA(w, UDM_SETBASE, 10, 0);
    SendMessageA(w, UDM_SETRANGE32, lo, hi);
    a[0].nSec = 0;
    a[0].nInc = 1;
    a[1].nSec = 1;
    a[1].nInc = 5;
    a[2].nSec = 2;
    a[2].nInc = 10;
    SendMessageA(w, UDM_SETACCEL, 3, (LPARAM)a);
}
inline void ED_SetDlgFloat(HWND w, int id, float v)
{
    char s[64];
    sprintf(s, "%2.2f", v);
    SetDlgItemTextA(w, id, s);
}

// FUNCTION: GAME 0x10058590
void ED_LigDlgFill(HWND w)
{
    char s[64];
    ED_InitSpin(GetDlgItem(w, 0x461), -1000, 100000);
    ED_InitSpin(GetDlgItem(w, 0x46c), -1000, 100000);
    ED_InitSpin(GetDlgItem(w, 0x465), -1000, 100000);
    ED_InitSpin(GetDlgItem(w, 0x475), -1000, 100000);
    ED_InitSpin(GetDlgItem(w, 0x46d), 1, 50000);
    SetDlgItemInt(w, 0x469, (int)(g_106a5240.m_0.x * 255.0f), 0);
    SetDlgItemInt(w, 0x46a, (int)(g_106a5240.m_0.y * 255.0f), 0);
    SetDlgItemInt(w, 0x46e, (int)(g_106a5240.m_0.z * 255.0f), 0);
    SetDlgItemInt(w, 0x462, (g_106a5240.m_24.m_1c >> 16) & 0xff, 0);
    SetDlgItemInt(w, 0x463, (g_106a5240.m_24.m_1c >> 8) & 0xff, 0);
    SetDlgItemInt(w, 0x464, g_106a5240.m_24.m_1c & 0xff, 0);
    sprintf(s, "%2.2f", g_106a5240.m_c.x);
    SetDlgItemTextA(w, 0x472, s);
    sprintf(s, "%2.2f", g_106a5240.m_c.y);
    SetDlgItemTextA(w, 0x473, s);
    sprintf(s, "%2.2f", g_106a5240.m_c.z);
    SetDlgItemTextA(w, 0x474, s);
    SetDlgItemInt(w, 0x46f, (int)(g_106a5240.m_18.x * 255.0f), 0);
    SetDlgItemInt(w, 0x470, (int)(g_106a5240.m_18.y * 255.0f), 0);
    SetDlgItemInt(w, 0x471, (int)(g_106a5240.m_18.z * 255.0f), 0);
    CheckDlgButton(w, 0x419, g_106a5240.m_24.m_0);
    SetDlgItemInt(w, 0x421, (int)g_106a5240.m_24.m_c, 0);
    SetDlgItemInt(w, 0x422, (int)g_106a5240.m_24.m_10, 0);
    CheckDlgButton(w, 0x41a, g_106a5240.m_24.m_4);
    SetDlgItemInt(w, 0x424, (int)g_106a5240.m_24.m_14, 0);
    SetDlgItemInt(w, 0x425, (int)g_106a5240.m_24.m_18, 0);
    SetDlgItemInt(w, 0x476, (g_106a5240.m_24.m_8 >> 16) & 0xff, 0);
    SetDlgItemInt(w, 0x477, (g_106a5240.m_24.m_8 >> 8) & 0xff, 0);
    SetDlgItemInt(w, 0x478, g_106a5240.m_24.m_8 & 0xff, 0);
    SetDlgItemInt(w, 0x423, (int)g_106a5240.m_24.m_20, 0);
}

class c_ED_gizmo {
public:
    void Init(float a, int b, int c, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, unsigned int c4, int d, int x, int y, int w, int h, c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *up, float n, float f, float sx, float sy, int e); // 0x100a1670
    void Update();                                  // 0x100a1960
};
extern c_ED_gizmo g_1022ceb8;
extern char g_102535dc[];
extern unsigned int g_1054eee8;
extern unsigned __int64 g_1054eef0;
extern s_ED_objPropDlg g_106a520c;
extern int g_106ab3cc[0xe6];
extern int g_106aa310;
extern float g_106aa314;
extern int g_106aa318;
void ED_InitA(int a);                               // 0x10064cf0
void ED_InitVars();                                 // 0x1004c5b0
void ED_InitB();                                    // 0x10088a80
void ED_InitC();                                    // 0x10088f80
void ED_InitD();                                    // 0x10039470
unsigned __int64 GAM_Ticks();                       // 0x10059360
HMENU GAM_MenuOwnerR(HMENU m, UINT id);             // 0x10038a30
inline HMENU ED_MenuOwner(HMENU m, UINT id)
{
    int n = GetMenuItemCount(m);
    for (int i = 0; i < n; i++) {
        if (GetMenuItemID(m, i) == id)
            return m;
        HMENU s = GetSubMenu(m, i);
        if (s) {
            HMENU r = GAM_MenuOwnerR(s, id);
            if (r)
                return r;
        }
    }
    return 0;
}

inline void ED_CheckSaveMenu()
{
    unsigned long opt;
    COM_REG_GetDword("PTE_ED_PROP_SAVELOAD_OPT", &opt, 0);
    CheckMenuItem(ED_MenuOwner(GetMenu(g_1077748c->GetWnd()), 0x9e4a), 0x9e4a, opt ? 8 : 0);
}

inline float ED_TanHalf(float a)
{
    return (float)tan(a * 0.5f);
}

// FUNCTION: GAME 0x1004d3f0
void ED_Start()
{
    float h, w;
    ED_InitA(0);
    GetCurrentDirectoryA(0xff, g_102535dc);
    COM_TXT_ConvertToSmallCaseString(g_102535dc);
    strcat(g_102535dc, "\\");
    ED_InitState();
    ED_InitVars();
    if (BF_FileExist("cfg\\editor.scs")) {
        void *f = BF_FileOpen("cfg\\editor.scs", 0);
        ED_SCS_Load(f, 0, 0);
        BF_FileClose(f);
    }
    POINT pt;
    g_1054eee8 &= ~2;
    g_1054eef0 = GAM_Ticks();
    SetFocus(g_1077748c->GetWnd());
    COM_SAREA_Init(0x40);
    g_106a520c.m_00 = 0;
    g_106a520c.m_04[0] = 1;
    g_106a520c.m_04[1] = 0;
    g_106a520c.m_04[2] = 1;
    g_106a520c.m_04[3] = 1;
    g_106a520c.m_04[4] = 0;
    g_106a520c.m_04[5] = 0;
    g_106a520c.m_0c[0] = g_106a520c.m_0c[1] = g_106a520c.m_0c[2] = 8.0f;
    g_106a520c.m_18 = 1.0f;
    g_106a520c.m_1c = 1.0f;
    g_106a520c.m_20 = 100;
    g_106a520c.m_24 = 0;
    g_106a520c.m_28 = 0;
    g_106a520c.m_2c = 0;
    ED_InitB();
    ED_InitC();
    memset(g_106ab3cc, 0, sizeof(g_106ab3cc));
    g_106aa314 = 0.15f;
    g_106aa310 = 0xffffff;
    g_106aa318 = 1;
    GetCursorPos(&pt);
    ScreenToClient(g_1077748c->GetWnd(), &pt);
    pt.x = pt.x - g_1077748c->GetW() / 2;
    pt.y = g_1077748c->GetH() / 2 - pt.y;
    w = g_1077748c->GetCam()->m_c * 0.79786f;
    float v = ED_TanHalf(w);
    h = v;
    h *= g_1077748c->GetCam()->m_10;
    w = g_1077748c->IsWide() == 1 ? g_1077748c->GetWide() * h * 1.333333f : g_1077748c->GetCam()->m_18 * h;
    g_1022ceb8.Init(1.0f, 0xa, 5, 0xff808080, 0xffa0a0a0, 0xffff0000, 0xff00ff00, 0xff0000ff, 9, pt.x, pt.y,
        g_1077748c->GetW(), g_1077748c->GetH(), &g_1077748c->GetCam()->m_0, &g_1077748c->GetCam()->m_24,
        &g_1077748c->GetCam()->m_30, g_1077748c->GetCam()->m_10, g_1077748c->GetZoom() * g_1077748c->GetCam()->m_14,
        w * 2.0f, h * 2.0f, 0);
    g_1022ceb8.Update();
    ED_InitD();
    ED_CheckSaveMenu();
}

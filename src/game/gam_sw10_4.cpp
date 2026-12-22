// Editor dialogs: tab window, placement tab, lighting read-back, camera focus.
#include <windows.h>
#include <commctrl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    void operator+=(c_Vector3 v);                   // 0x100264c0
    c_Vector3 operator-(c_Vector3 v) const;         // 0x100249b0
    c_Vector3 Cross(c_Vector3 v) const;             // 0x10024fc0
    float x, y, z;
};
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline float V_Len(const c_Vector3 &a)
{
    return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

struct s_lig_scene_lighting;
struct s_COM_SceneLightFog;
struct s_BF_FindFile { int _00[4]; };
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_WPOS_Get(unsigned long id, RECT *r, unsigned long *v);
__declspec(dllimport) char *BF_FindFirstFile(char *mask, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void COM_REN_SetSceneLighting(s_lig_scene_lighting *l);
__declspec(dllimport) void COM_REN_SetSceneLightFog(s_COM_SceneLightFog *f);

struct s_ED_mat { float m[4][4]; };
struct s_ED_cam { c_Vector3 m_0; int _0c[6]; c_Vector3 m_24, m_30; };
#define VF(n) virtual void V##n();
class c_GAM_drvF {
public:
    VF(0) VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10) VF(11) VF(12) VF(13) VF(14)
    VF(15) VF(16) VF(17) VF(18) VF(19) VF(20) VF(21) VF(22) VF(23)
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
    VF(26) VF(27)
    virtual s_ED_cam *GetCam();                     // +0x70
};
extern c_GAM_drvF *g_1077748c;

class c_ED_node {
public:
    void GetWorld(s_ED_mat *m);                     // 0x10032ee0
    s_ED_mat *World()
    {
        s_ED_mat w;
        GetWorld(&w);
        return &m_c;
    }
    int _00[3];
    s_ED_mat m_c;
};
struct s_ED_nod { int m_0; c_ED_node *m_4; };
struct s_ED_slot {
    void Prop(int a, void *e, void *data);          // 0x1003ba50
    void PlaceAheadOfCamera();
    int m_0;
    float *m_4;
    s_ED_nod *m_8;
};
s_ED_mat *GAM_MatFromAxes(const c_Vector3 *x, const c_Vector3 *y, const c_Vector3 *z, s_ED_mat *m); // 0x10028c80
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0

inline c_Vector3 ED_MatMul(const c_Vector3 &v, s_ED_mat *m)
{
    if (!m)
        return v;
    c_Vector3 r;
    float w = 1.0f / (v.z * m->m[2][3] + v.y * m->m[1][3] + v.x * m->m[0][3] + m->m[3][3]);
    r.x = (v.z * m->m[2][0] + v.y * m->m[1][0] + v.x * m->m[0][0] + m->m[3][0]) * w;
    r.y = (v.z * m->m[2][1] + v.y * m->m[1][1] + v.x * m->m[0][1] + m->m[3][1]) * w;
    r.z = (v.z * m->m[2][2] + v.y * m->m[1][2] + v.x * m->m[0][2] + m->m[3][2]) * w;
    return r;
}
inline void ED_DirMat(const c_Vector3 *y, const c_Vector3 *z, s_ED_mat *m)
{
    c_Vector3 r;
    r = y->Cross(*z);
    GAM_MatFromAxes(&r, y, z, m);
}

// STUB: GAME 0x1004dc60 y/z product order in the third point transform
void ED_ENT_PlaceAheadOfCamera(s_ED_slot *s)
{
    c_Vector3 centre, corner, zero, d, p;
    s_ED_mat m;
    float len;
    float *b = s->m_4;
    if (!b) {
        LG(1, "ED_ENT_PlaceAheadOfCamera");
        return;
    }
    centre.x = (b[0] + b[1]) * 0.5f;
    centre.y = (b[2] + b[3]) * 0.5f;
    centre.z = (b[4] + b[5]) * 0.5f;
    corner.x = b[0];
    corner.y = b[2];
    corner.z = b[4];
    memset(&zero, 0, sizeof(zero));
    if (s->m_8->m_4) {
        centre = ED_MatMul(centre, s->m_8->m_4->World());
        corner = ED_MatMul(corner, s->m_8->m_4->World());
        zero = ED_MatMul(zero, s->m_8->m_4->World());
    } else {
        LG(3, "ED_ENT_PlaceAheadOfCamera ???");
    }
    d = V_Sub(centre, corner);
    len = V_Len(d);
    s_ED_cam *cam = g_1077748c->GetCam();
    d.x = 0.0f;
    d.y = len * 1.5f;
    d.z = 0.0f;
    ED_DirMat(&cam->m_24, &cam->m_30, &m);
    p = ED_TransformPoint(&d, &m);
    p += cam->m_0;
    p += zero - centre;
    s->Prop(0xb, 0, &p);
}

struct s_ED_win {
    HWND m_0, m_4, m_8, m_c;
    int _10;
    DLGTEMPLATE *m_14[11];
    int _40[5];
    char m_54[11][20];
    unsigned int m_130[12];
};
extern s_ED_win g_106a1e78;
void ED_WIN_Layout();                               // 0x1004f260
void ED_WIN_OnSelChanged(int force);                // 0x1004f110

inline DLGTEMPLATE *ED_LoadDlg(char *name)
{
    HRSRC r = FindResourceA(NULL, name, RT_DIALOG);
    GetLastError();
    return (DLGTEMPLATE *)LockResource(LoadResource(g_1077748c->GetInst(), r));
}
inline void ED_WIN_AddTab(unsigned int id)
{
    unsigned int k;
    for (k = 0; k < 12; k++) {
        if (!g_106a1e78.m_130[k])
            break;
    }
    if (k == 12) {
        COM_message("ED_WIN_AddTab: failed 001");
        return;
    }
    TCITEMA ti;
    ti.mask = TCIF_TEXT | TCIF_IMAGE;
    ti.iImage = -1;
    ti.pszText = g_106a1e78.m_54[id - 1];
    g_106a1e78.m_130[k] = id;
    SendMessageA(g_106a1e78.m_4, TCM_INSERTITEMA, k, (LPARAM)&ti);
}

// FUNCTION: GAME 0x1004f380
void ED_WIN_Init(HWND w)
{
    unsigned long mask;
    memset(g_106a1e78.m_130, 0, sizeof(g_106a1e78.m_130));
    g_106a1e78.m_0 = w;
    g_106a1e78.m_4 = GetDlgItem(w, 0x40a);
    g_106a1e78.m_8 = GetDlgItem(w, 0x416);
    SendMessageA(g_106a1e78.m_4, 0x1334, 0, 0x54000000);
    g_106a1e78.m_14[0] = ED_LoadDlg("IDD_ED_TAB_TRANSFORM");
    g_106a1e78.m_14[1] = ED_LoadDlg("IDD_ED_TAB_HISTORY");
    g_106a1e78.m_14[2] = ED_LoadDlg("IDD_ED_TAB_LIB");
    g_106a1e78.m_14[3] = ED_LoadDlg("IDD_ED_TAB_LM");
    g_106a1e78.m_14[4] = ED_LoadDlg("IDD_ED_TAB_PROPS");
    g_106a1e78.m_14[5] = ED_LoadDlg("IDD_ED_TAB_SCENE");
    g_106a1e78.m_14[6] = ED_LoadDlg("IDD_ED_TAB_HELP");
    g_106a1e78.m_14[7] = ED_LoadDlg("IDD_ED_TAB_LOG");
    g_106a1e78.m_14[8] = ED_LoadDlg("IDD_ED_TAB_BES_DATABASE");
    g_106a1e78.m_14[9] = ED_LoadDlg("IDD_ED_TAB_SCN_PROPS");
    g_106a1e78.m_14[10] = ED_LoadDlg("IDD_ED_TAB_DOBJTYPE");
    strcpy(g_106a1e78.m_54[0], "Transform");
    strcpy(g_106a1e78.m_54[1], "History");
    strcpy(g_106a1e78.m_54[2], "Place");
    strcpy(g_106a1e78.m_54[3], "LMs");
    strcpy(g_106a1e78.m_54[4], "Properties");
    strcpy(g_106a1e78.m_54[5], "Scene");
    strcpy(g_106a1e78.m_54[6], "Help");
    strcpy(g_106a1e78.m_54[7], "Log");
    strcpy(g_106a1e78.m_54[8], "Database");
    strcpy(g_106a1e78.m_54[9], "Scene");
    strcpy(g_106a1e78.m_54[10], "Dobj type");
    COM_WPOS_Get(3, NULL, &mask);
    if (!mask)
        mask = 0x371;
    for (unsigned int i = 1; i < 12; i++) {
        if (i != 6 && (mask & (1 << (i - 1))))
            ED_WIN_AddTab(i);
    }
    ED_WIN_Layout();
    ED_WIN_OnSelChanged(0);
}

struct s_ED_glob { float m_0, m_4; int _08; float m_c, m_10, m_14; int m_18; };
extern s_ED_glob g_1022cbfc;
class c_ED_lib {
public:
    void Clear();                                   // 0x10066fb0
    void Load(char *name);                          // 0x100673e0
    unsigned int m_0;
    char m_4[64];
    unsigned char m_44[1000];
    char *m_42c[1000];
    char *m_13cc[1000];
};
extern c_ED_lib g_10250b48;
struct s_ED_txt { char m_0[0x2c]; };
extern unsigned int g_106a2cb0;
extern s_ED_txt g_106a2cb4[];
struct s_ED_libs { unsigned int m_0; int m_4; char m_8[100][64]; };
extern s_ED_libs g_106a37c0;
extern char g_106a50c8[];
extern int g_106a51c8;
extern float g_106a51f8, g_106a51fc, g_106a5200, g_106a5204;
void ED_SnapDlgSet(HWND w);                         // 0x1004fef0

#define ED_SETF(id, v) sprintf(s, "%2.2f", v); SetDlgItemTextA(w, id, s)

inline void ED_AddLibName(char *s)
{
    strcpy(g_106a37c0.m_8[g_106a37c0.m_0], s);
    g_106a37c0.m_0++;
}

// FUNCTION: GAME 0x100500f0
void ED_PlaceDlgInit(HWND w, char *lib)
{
    char s[256];
    s_BF_FindFile ff;
    unsigned int i;
    char *p;
    HWND h;
    g_106a37c0.m_0 = 0;
    g_106a50c8[0] = 0;
    if (!g_106a51c8)
        g_106a51c8 = 0x42b;
    g_10250b48.Clear();
    ED_SETF(0x464, g_1022cbfc.m_0);
    ED_SETF(0x463, g_1022cbfc.m_4);
    ED_SETF(0x463, g_1022cbfc.m_4);
    ED_SETF(0x465, g_1022cbfc.m_c);
    ED_SETF(0x466, g_1022cbfc.m_10);
    ED_SETF(0x462, g_1022cbfc.m_14);
    CheckDlgButton(w, 0x427, g_1022cbfc.m_18);
    SendMessageA(GetDlgItem(w, 0x520), CB_ADDSTRING, 0, (LPARAM)"None");
    for (i = 0; i < g_106a2cb0; i++)
        SendMessageA(GetDlgItem(w, 0x520), CB_ADDSTRING, 0, (LPARAM)g_106a2cb4[i].m_0);
    SendMessageA(GetDlgItem(w, 0x520), CB_SETCURSEL, 0, 0);
    if (g_106a51f8 == 0.0f)
        g_106a51f8 = 100.0f;
    if (g_106a51fc == 0.0f)
        g_106a51fc = 100.0f;
    if (g_106a5200 == 0.0f)
        g_106a5200 = 100.0f;
    if (g_106a5204 == 0.0f)
        g_106a5204 = 100.0f;
    CheckRadioButton(w, 0x42b, 0x42d, g_106a51c8);
    ED_SnapDlgSet(w);
    sprintf(s, "%s\\*.ptl", "dev\\libs");
    p = BF_FindFirstFile(s, 0, &ff);
    while (p) {
        strcpy(s, p);
        COM_TXT_leave_filename(s);
        COM_TXT_CutFilenameExtension(s);
        COM_TXT_ConvertToSmallCaseString(s);
        if (!lib) {
            if (!g_10250b48.m_4[0])
                g_10250b48.Load(s);
        } else if (COM_TXT_strings_same(lib, s)) {
            g_10250b48.Clear();
            g_10250b48.Load(s);
        }
        ED_AddLibName(s);
        p = BF_FindNextFile(&ff);
    }
    h = GetDlgItem(w, 0x429);
    SendMessageA(h, CB_RESETCONTENT, 0, 0);
    for (i = 0; i < g_106a37c0.m_0; i++)
        SendMessageA(h, CB_ADDSTRING, 0, (LPARAM)g_106a37c0.m_8[i]);
    SendMessageA(h, CB_SETCURSEL, g_106a37c0.m_4, 0);
    EnableWindow(GetDlgItem(w, 0x40d), g_106a37c0.m_0 > 0);
    EnableWindow(GetDlgItem(w, 0x40e), g_106a37c0.m_0 > 0);
    h = GetDlgItem(w, 0x42a);
    SendMessageA(h, LB_RESETCONTENT, 0, 0);
    for (i = 0; i < g_10250b48.m_0; i++) {
        if (g_10250b48.m_13cc[i])
            SendMessageA(h, LB_ADDSTRING, 0, (LPARAM)g_10250b48.m_13cc[i]);
        else
            SendMessageA(h, LB_ADDSTRING, 0, (LPARAM)g_10250b48.m_42c[i]);
        if (g_10250b48.m_44[i])
            SendMessageA(h, LB_SETSEL, 1, i);
    }
}

struct s_ED_ligFog { int m_0; int m_4; unsigned int m_8; float m_c, m_10, m_14, m_18; unsigned int m_1c; float m_20, m_24, m_28; };
struct s_ED_light {
    c_Vector3 m_0, m_c, m_18;
    s_ED_ligFog m_24;
    float m_50, m_54;
};
extern s_ED_light g_106a5240;
extern int g_106ab3ac;
void ED_DrawColorBox(HWND w, int id);               // 0x10058a10

inline float ED_DlgCol(HWND w, int id, BOOL *ok)
{
    float f = (float)GetDlgItemInt(w, id, ok, 0);
    if (!*ok)
        f = 0.0f;
    return f * (1.0f / 255.0f);
}
inline unsigned int ED_DlgByte(HWND w, int id, BOOL *ok)
{
    unsigned int v = GetDlgItemInt(w, id, ok, 0);
    if (!*ok)
        return 0;
    return v & 0xff;
}
inline float ED_DlgFloat(HWND w, int id)
{
    char s[64];
    GetDlgItemTextA(w, id, s, 63);
    return (float)atof(s);
}

// FUNCTION: GAME 0x10058de0
void ED_LigDlgUpdate(HWND w)
{
    BOOL ok;
    unsigned int v;
    if (g_106ab3ac) {
        v = GetDlgItemInt(w, 0x423, &ok, 0);
        if (ok && v >= 1) {
            g_106a5240.m_24.m_20 = (float)v;
            g_106a5240.m_0.x = ED_DlgCol(w, 0x469, &ok);
            g_106a5240.m_0.y = ED_DlgCol(w, 0x46a, &ok);
            g_106a5240.m_0.z = ED_DlgCol(w, 0x46e, &ok);
            g_106a5240.m_24.m_1c = (ED_DlgByte(w, 0x462, &ok) + 0xff00) << 16;
            g_106a5240.m_24.m_1c += ED_DlgByte(w, 0x463, &ok) << 8;
            g_106a5240.m_24.m_1c += ED_DlgByte(w, 0x464, &ok);
            g_106a5240.m_c.x = ED_DlgFloat(w, 0x472);
            g_106a5240.m_c.y = ED_DlgFloat(w, 0x473);
            g_106a5240.m_c.z = ED_DlgFloat(w, 0x474);
            g_106a5240.m_18.x = ED_DlgCol(w, 0x46f, &ok);
            g_106a5240.m_18.y = ED_DlgCol(w, 0x470, &ok);
            g_106a5240.m_18.z = ED_DlgCol(w, 0x471, &ok);
            g_106a5240.m_24.m_c = (float)GetDlgItemInt(w, 0x421, &ok, 0);
            g_106a5240.m_24.m_10 = (float)GetDlgItemInt(w, 0x422, &ok, 0);
            g_106a5240.m_24.m_14 = (float)GetDlgItemInt(w, 0x424, &ok, 0);
            g_106a5240.m_24.m_18 = (float)GetDlgItemInt(w, 0x425, &ok, 0);
            g_106a5240.m_24.m_8 = ED_DlgByte(w, 0x476, &ok) << 16;
            g_106a5240.m_24.m_8 += ED_DlgByte(w, 0x477, &ok) << 8;
            g_106a5240.m_24.m_8 += ED_DlgByte(w, 0x478, &ok);
            COM_REN_SetSceneLighting((s_lig_scene_lighting *)&g_106a5240);
            COM_REN_SetSceneLightFog((s_COM_SceneLightFog *)&g_106a5240.m_24);
            ED_DrawColorBox(w, 0x40c);
            ED_DrawColorBox(w, 0x40d);
            ED_DrawColorBox(w, 0x40e);
            ED_DrawColorBox(w, 0x40f);
        }
    }
}

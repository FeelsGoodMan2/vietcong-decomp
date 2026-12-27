// Group 4 (TODO_1): c_ED_entListS::DrawSel (10048ae0) and GAM_CamDlgProc (1002f090 + 100301f8).
#include <windows.h>
#include <commctrl.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};

struct s_GAM_mat44 {
    float m[4][4];
};

struct s_NOD;
__declspec(dllimport) int INP_GetKey(unsigned long k);
__declspec(dllimport) void COM_WPOS_Get(unsigned long id, RECT *r, unsigned long *f);
__declspec(dllimport) void COM_WPOS_Set(unsigned long id, RECT *r, unsigned long f);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv7 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};
extern c_GAM_drv7 *g_1077748c;
extern HANDLE g_1077774c;

// ---- 10048ae0 c_ED_entListS::DrawSel ---------------------------------------
struct s_POS_trs {
    c_Vector3 pos;
    c_Vector3 rot;
    c_Vector3 scl;
};

struct s_ED_bbox6 {
    float minX, maxX;
    float minY, maxY;
    float minZ, maxZ;
};

void ED_MatFromAngles(s_GAM_mat44 *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz); // 0x1003a520
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);           // 0x10033250
c_Vector3 GAM_Dehomogenize(const s_GAM_mat44 *h);       // 0x100499d0
void GAM_10039d70(c_Vector3 *origin, c_Vector3 *axis); // 0x10039d70

class c_POS {
public:
    s_GAM_mat44 GetWorld();                             // 0x10032ee0
    int IsDirty();                                  // 0x100332c0
    s_GAM_mat44 GetWorldInline()
    {
        if (!(m_flags & 2)) {
            if ((m_flags & 4) || (m_parent && m_parent->IsDirty())) {
                for (unsigned int i = 0; i < m_nDeps; i++)
                    *m_deps[i] |= 4;
                m_flags &= ~4;
                if (m_parent) {
                    if (m_trs) {
                        s_GAM_mat44 loc;
                        ED_MatFromAngles(&loc,
                            m_trs->rot.x, m_trs->rot.y, m_trs->rot.z,
                            m_trs->scl.x, m_trs->scl.y, m_trs->scl.z,
                            m_trs->pos.x, m_trs->pos.y, m_trs->pos.z);
                        m_world = GAM_MatMul(m_parent->GetWorld(), loc);
                    } else {
                        m_world = GAM_MatMul(m_parent->GetWorld(), *m_mat);
                    }
                } else {
                    if (m_trs) {
                        ED_MatFromAngles(&m_world,
                            m_trs->rot.x, m_trs->rot.y, m_trs->rot.z,
                            m_trs->scl.x, m_trs->scl.y, m_trs->scl.z,
                            m_trs->pos.x, m_trs->pos.y, m_trs->pos.z);
                    } else {
                        m_world = *m_mat;
                    }
                }
            }
        }
        return m_world;
    }
    c_POS *m_parent;
    unsigned int m_nDeps;
    unsigned int **m_deps;
    s_GAM_mat44 m_world;
    int _4c[4];
    s_POS_trs *m_trs;
    int _60;
    unsigned int m_flags;
    s_GAM_mat44 *m_mat;
};

struct s_NOD {
    s_NOD *m_0;
    c_POS *m_4;
    int _08[29];
    int m_7c;
};

struct s_ED_slot {
    int m_0;
    s_ED_bbox6 *m_4;
    s_NOD *m_8;
    void Prop(int a, s_NOD *e, void *data);         // 0x1003ba50
};

struct s_ED_sel {
    unsigned int m_0;
    s_NOD *m_4;
};

extern unsigned int g_101fc3cc;
extern int g_101fc3fc;
extern int g_1054c344;
extern unsigned int g_106ab768;

static inline c_Vector3 MatMulPt(c_Vector3 v, const s_GAM_mat44 &m)
{
    float invW = 1.0f / (v.z * m.m[2][3] + v.y * m.m[1][3] + v.x * m.m[0][3] + m.m[3][3]);
    c_Vector3 r;
    r.x = (v.z * m.m[2][0] + v.y * m.m[1][0] + v.x * m.m[0][0] + m.m[3][0]) * invW;
    r.y = (v.z * m.m[2][1] + v.y * m.m[1][1] + v.x * m.m[0][1] + m.m[3][1]) * invW;
    r.z = (v.z * m.m[2][2] + v.y * m.m[1][2] + v.x * m.m[0][2] + m.m[3][2]) * invW;
    return r;
}

class c_ED_entListS {
public:
    void DrawSel(int a);
    int _00[5];
    unsigned int m_hoverId;
    s_NOD *m_hoverSub;
    float m_hoverTimer;
    int _20;
    s_ED_slot **m_slots;
    int _28;
    s_ED_sel *m_sel;
    unsigned int m_nSel;
};

// STUB: GAME 0x10048ae0 frame size (0x6c0 vs 0x4a4) and register allocation; emutest OK
void c_ED_entListS::DrawSel(int a)
{
    if (!m_slots)
        return;
    int ctrl = INP_GetKey(0x9d) | INP_GetKey(0x1d);
    c_Vector3 avg;
    if (!ctrl && m_nSel > 1) {
        avg.x = 0.0f;
        avg.y = 0.0f;
        avg.z = 0.0f;
        for (unsigned int i = 0; i < m_nSel; i++) {
            s_NOD *n = m_sel[i].m_4 ? m_sel[i].m_4 : m_slots[m_sel[i].m_0]->m_8;
            if (n->m_7c != 0x11) {
                c_POS *p = n->m_4;
                p->GetWorld();
                c_Vector3 v = GAM_Dehomogenize(&p->m_world);
                avg.x += v.x;
                avg.y += v.y;
                avg.z += v.z;
            }
        }
        avg.x /= (float)m_nSel;
        avg.y /= (float)m_nSel;
        avg.z /= (float)m_nSel;
    }
    unsigned int cnt8 = 0;
    for (unsigned int k = 0; k < m_nSel; k++) {
        if (m_sel[k].m_4) {
            if (m_sel[k].m_4->m_7c == 8)
                cnt8++;
        } else if (m_sel[k].m_0) {
            if (m_slots[m_sel[k].m_0]->m_8->m_7c == 8)
                cnt8++;
        }
    }
    g_101fc3fc = (cnt8 <= 10) ? 1 : 0;
    for (unsigned int i = 0; i < m_nSel; i++) {
        s_ED_sel *sel = &m_sel[i];
        s_NOD *n = sel->m_4 ? sel->m_4 : m_slots[sel->m_0]->m_8;
        if (n->m_7c == 0x11)
            continue;
        if (g_106ab768 == 2) {
            c_Vector3 origin, axis;
            origin.x = 0.0f;
            origin.y = 0.0f;
            origin.z = 0.0f;
            axis.x = 0.0f;
            axis.y = 0.0f;
            axis.z = 0.0f;
            if (m_nSel > 1 && ctrl != 1) {
                origin = avg;
            } else {
                s_GAM_mat44 mw;
                if (!sel->m_4)
                    mw = m_slots[sel->m_0]->m_8->m_4->GetWorldInline();
                else
                    mw = sel->m_4->m_4->GetWorldInline();
                origin = MatMulPt(origin, mw);
            }
            switch (g_101fc3cc) {
            case 0: {
                s_ED_slot *sl = m_slots[m_sel[i].m_0];
                axis.x = (sl->m_8->m_4->m_trs->scl.x + 1.0f) * (sl->m_4->maxX - sl->m_4->minX);
                GAM_10039d70(&origin, &axis);
                break;
            }
            case 1: {
                s_ED_slot *sl = m_slots[m_sel[i].m_0];
                axis.y = (sl->m_4->maxY - sl->m_4->minY) * (sl->m_8->m_4->m_trs->scl.y + 1.0f);
                GAM_10039d70(&origin, &axis);
                break;
            }
            case 2: {
                s_ED_slot *sl = m_slots[m_sel[i].m_0];
                axis.z = (sl->m_4->maxZ - sl->m_4->minZ) * (sl->m_8->m_4->m_trs->scl.z + 1.0f);
                GAM_10039d70(&origin, &axis);
                break;
            }
            case 3: {
                s_GAM_mat44 mw = m_sel[i].m_4 ? m_sel[i].m_4->m_4->GetWorld() : m_slots[m_sel[i].m_0]->m_8->m_4->GetWorld();
                c_Vector3 z0, u;
                z0.x = 0.0f; z0.y = 0.0f; z0.z = 0.0f;
                u.x = 1.0f; u.y = 0.0f; u.z = 0.0f;
                c_Vector3 p0 = MatMulPt(z0, mw);
                c_Vector3 p1 = MatMulPt(u, mw);
                axis.x = p1.x - p0.x;
                axis.y = p1.y - p0.y;
                axis.z = p1.z - p0.z;
                float len = (float)sqrt(axis.z * axis.z + axis.y * axis.y + axis.x * axis.x);
                if (len > 0.0f) {
                    float inv = 1.0f / len;
                    axis.x *= inv;
                    axis.y *= inv;
                    axis.z *= inv;
                }
                s_ED_slot *sl = m_slots[m_sel[i].m_0];
                float scale = (sl->m_8->m_4->m_trs->scl.x + 1.0f) * (sl->m_4->maxX - sl->m_4->minX);
                axis.x *= scale;
                axis.y *= scale;
                axis.z *= scale;
                GAM_10039d70(&origin, &axis);
                break;
            }
            case 4: {
                s_GAM_mat44 mw = m_sel[i].m_4 ? m_sel[i].m_4->m_4->GetWorld() : m_slots[m_sel[i].m_0]->m_8->m_4->GetWorld();
                c_Vector3 z0, u;
                z0.x = 0.0f; z0.y = 0.0f; z0.z = 0.0f;
                u.x = 0.0f; u.y = 1.0f; u.z = 0.0f;
                c_Vector3 p0 = MatMulPt(z0, mw);
                c_Vector3 p1 = MatMulPt(u, mw);
                axis.x = p1.x - p0.x;
                axis.y = p1.y - p0.y;
                axis.z = p1.z - p0.z;
                float len = (float)sqrt(axis.z * axis.z + axis.y * axis.y + axis.x * axis.x);
                if (len > 0.0f) {
                    float inv = 1.0f / len;
                    axis.x *= inv;
                    axis.y *= inv;
                    axis.z *= inv;
                }
                s_ED_slot *sl = m_slots[m_sel[i].m_0];
                float scale = (sl->m_8->m_4->m_trs->scl.y + 1.0f) * (sl->m_4->maxX - sl->m_4->minX);
                axis.x *= scale;
                axis.y *= scale;
                axis.z *= scale;
                GAM_10039d70(&origin, &axis);
                break;
            }
            case 5: {
                s_GAM_mat44 mw = m_sel[i].m_4 ? m_sel[i].m_4->m_4->GetWorld() : m_slots[m_sel[i].m_0]->m_8->m_4->GetWorld();
                c_Vector3 z0, u;
                z0.x = 0.0f; z0.y = 0.0f; z0.z = 0.0f;
                u.x = 0.0f; u.y = 0.0f; u.z = 1.0f;
                c_Vector3 p0 = MatMulPt(z0, mw);
                c_Vector3 p1 = MatMulPt(u, mw);
                axis.x = p1.x - p0.x;
                axis.y = p1.y - p0.y;
                axis.z = p1.z - p0.z;
                float len = (float)sqrt(axis.z * axis.z + axis.y * axis.y + axis.x * axis.x);
                if (len > 0.0f) {
                    float inv = 1.0f / len;
                    axis.x *= inv;
                    axis.y *= inv;
                    axis.z *= inv;
                }
                s_ED_slot *sl = m_slots[m_sel[i].m_0];
                float scale = (sl->m_8->m_4->m_trs->scl.z + 1.0f) * (sl->m_4->maxX - sl->m_4->minX);
                axis.x *= scale;
                axis.y *= scale;
                axis.z *= scale;
                GAM_10039d70(&origin, &axis);
                break;
            }
            }
        }
        m_slots[m_sel[i].m_0]->Prop(0x33, m_sel[i].m_4, 0);
        if (g_1054c344)
            m_slots[m_sel[i].m_0]->Prop(0x32, m_sel[i].m_4, 0);
    }
    if (m_hoverId) {
        unsigned int col = 0xffffffff;
        if (m_hoverTimer <= 0.5f)
            col = 0xff00aa00;
        if (m_slots[m_hoverId])
            m_slots[m_hoverId]->Prop(0x35, m_hoverSub, &col);
    }
}

// ---- 1002f090 GAM_CamDlgProc -----------------------------------------------
struct s_GAM_objSlot {
    s_NOD *m_0;
    int m_4;
};
struct s_ED_pairArr {
    s_GAM_objSlot *m_0;
    unsigned int m_4;
    unsigned int m_8;
    unsigned int RemoveAt(unsigned int i);          // 0x10034880
};

struct s_ED_key {
    int m_0;
    c_Vector3 pos;
    c_Vector3 dir;
    c_Vector3 up;
    float fov;
    float m_2c;
};

struct s_ED_ang {
    int m_0;
    c_Vector3 pos;
    float m_10;
};

struct s_ED_keyArr {
    s_ED_key **m_0;
    unsigned int m_4;
    unsigned int m_8;
};

struct s_ED_angArr {
    s_ED_ang **m_0;
    unsigned int m_4;
    unsigned int m_8;
};

class c_SPL_path7 {
public:
    int Remove(unsigned int i);                     // 0x100217e0
    int _00[4];
};

struct c_GAM_self {
    c_GAM_self();                                   // 0x100256e0
    int _00[4];
};

class c_ED_tracks {
public:
    ~c_ED_tracks();                                 // 0x10024590
    void SetB(s_ED_key *m, unsigned int fl);        // 0x10025ec0
    int SetK(const s_ED_ang *p, int mask);          // 0x10026020
    int Sample(int t, s_ED_key *out);               // 0x10026a50
    int SampleKey(int t, s_ED_key *out, s_ED_ang *k); // 0x10026b40
    unsigned int Count(int type)
    {
        switch (type) {
        case 1:
            return m_1b0.m_8;
        case 2:
            if (m_1a4 == 2)
                return m_1bc.m_8;
        }
        return 0;
    }
    char m_000[0x100];
    s_ED_key m_100;
    s_ED_key m_130;
    s_ED_ang m_160;
    s_ED_ang m_174;
    int m_188;
    int m_18c;
    int m_190;
    int m_194;
    float m_198;
    float m_19c;
    int m_1a0;
    int m_1a4;
    int m_1a8;
    int m_1ac;
    s_ED_keyArr m_1b0;
    s_ED_angArr m_1bc;
    c_SPL_path7 m_1c8;
    c_SPL_path7 m_1d8;
};

struct s_ED_trackProps {
    int m_00;           // m_188
    int m_04;           // m_18c
    int m_08;           // m_1a0
    int m_0c;           // m_194
    float m_10;         // m_19c
    float m_14;         // m_198
    c_ED_tracks *m_18;
};

extern HWND g_10224320;
extern HWND g_10224324[3];
extern int g_10224330;
extern int g_10224334;
extern int g_10224344;
extern int g_10224348;
extern int g_10224354;
extern float g_10224360;
extern char g_10224364[260];
extern char g_10224468[260];
extern s_ED_pairArr g_1022456c;
extern float g_10777374;
extern int g_10779290;

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_RegQuerySize(HKEY k, const char *name, DWORD *out); // 0x10023710
int GAM_RegSetStr(HKEY k, const char *n, const char *s); // 0x10023750
int GAM_RegQuery(HKEY k, const char *name, BYTE *data, DWORD len); // 0x100238a0
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
HKEY GAM_RegOpen(const char *key);                  // 0x10023910
LONG GAM_RegClose(HKEY h);                          // 0x10023940
int GAM_1002a790(HWND hDlg);                        // 0x1002a790
int ED_ImportAnim(HWND h);                          // 0x1002aa70
void GAM_1002b380(HWND h, int idx);                 // 0x1002b380
int ED_FillTimeline(HWND h, int type);              // 0x1002b970
int ED_TrackKey(HWND h, s_ED_key *k, float *speed); // 0x1002bec0
int ED_TrackShow(s_ED_key *k, float t);             // 0x1002c100
int ED_TrackCmd(HWND w, int cmd);                   // 0x1002cfe0
BOOL CALLBACK ED_TrackPropsDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x1002d4d0
BOOL CALLBACK GUI_NameDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x1002de10
LRESULT CALLBACK ED_TrackProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x1002dee0
BOOL CALLBACK ED_CamTabProc(HWND h, UINT msg, WPARAM wp, LPARAM lp); // 0x1002e1b0
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
void SC_DisplayBinocular(int v);                    // 0x101bd4a0

static inline c_ED_tracks *ED_GetCaretTrack(HWND h)
{
    int idx = SendDlgItemMessageA(h, 0x493, LB_GETCARETINDEX, 0, 0);
    if (idx == -1)
        return 0;
    LRESULT d = SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, idx, 0);
    return d == -1 ? 0 : (c_ED_tracks *)d;
}

static inline c_ED_tracks *ED_GetSelTrackDlg(HWND h, unsigned int i)
{
    int n = SendDlgItemMessageA(h, 0x493, LB_GETSELCOUNT, 0, 0);
    if (n == -1 || i >= (unsigned int)n)
        return 0;
    int *b = (int *)HeapAlloc(g_1077774c, 0, n * 4);
    SendDlgItemMessageA(h, 0x493, LB_GETSELITEMS, n, (LPARAM)b);
    c_ED_tracks *r = (c_ED_tracks *)SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, b[i], 0);
    if (b)
        HeapFree(g_1077774c, 0, b);
    return r;
}

// STUB: GAME 0x1002f090 frame size (0x1bc vs 0x290); all messages and 11 WM_COMMAND cases complete
BOOL CALLBACK GAM_CamDlgProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m) {
    case WM_NOTIFY:
        if (w == 0x52f && ((NMHDR *)l)->code == TCN_SELCHANGE) {
            int sel = SendMessageA(((NMHDR *)l)->hwndFrom, TCM_GETCURSEL, 0, 0);
            switch (sel) {
            case 0:
                if (g_10224330 != 0) {
                    ShowWindow(g_10224324[g_10224330], SW_HIDE);
                    g_10224330 = 0;
                    ShowWindow(g_10224324[0], SW_SHOW);
                }
                break;
            case 1:
                if (g_10224330 != 1) {
                    ShowWindow(g_10224324[g_10224330], SW_HIDE);
                    g_10224330 = 1;
                    ShowWindow(g_10224324[1], SW_SHOW);
                }
                break;
            case 2:
                if (g_10224330 != 2) {
                    ShowWindow(g_10224324[g_10224330], SW_HIDE);
                    g_10224330 = 2;
                    ShowWindow(g_10224324[2], SW_SHOW);
                }
                break;
            }
        }
        return TRUE;
    case WM_CLOSE:
        SendMessageA(g_1077748c->GetWnd(), WM_COMMAND, 0x9dc5, 0);
        return TRUE;
    case WM_DESTROY: {
        RECT r;
        GetWindowRect(h, &r);
        COM_WPOS_Set(6, &r, 0);
        char regPath[260];
        GAM_GetRegistryPath(regPath, "CamEditor");
        HKEY k = GAM_RegCreate(regPath);
        if (k) {
            GAM_RegSetStr(k, "AnimPath", g_10224364);
            GAM_RegSetStr(k, "BesPath", g_10224468);
            GAM_RegClose(k);
        }
        LONG *oldProc = (LONG *)GetWindowLongA(h, GWL_USERDATA);
        SetWindowLongA(h, GWL_WNDPROC, *oldProc);
        operator delete(oldProc);
        SetWindowLongA(h, GWL_USERDATA, 0);
        unsigned int i = 0;
        for (;;) {
            int cnt = SendDlgItemMessageA(h, 0x493, LB_GETCOUNT, 0, 0);
            if (cnt == -1 || i >= (unsigned int)cnt)
                break;
            cnt = SendDlgItemMessageA(h, 0x493, LB_GETCOUNT, 0, 0);
            if (cnt != -1 && i < (unsigned int)cnt) {
                LRESULT d = SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, i, 0);
                if (d != -1 && d != 0) {
                    c_ED_tracks *tr = (c_ED_tracks *)d;
                    tr->~c_ED_tracks();
                    operator delete(tr);
                }
            }
            i++;
        }
        for (i = 0; i < g_1022456c.m_8; i++) {
            if (g_1022456c.m_0[i].m_0) {
                BES_ReleaseNOD(g_1022456c.m_0[i].m_0);
                g_1022456c.m_0[i].m_0 = 0;
            }
        }
        g_10779290 = 0;
        return TRUE;
    }
    case WM_INITDIALOG: {
        RECT r;
        COM_WPOS_Get(6, &r, 0);
        if (r.left || r.top)
            SetWindowPos(h, 0, r.left, r.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);
        SetFocus(GetDlgItem(h, 0x41c));
        CheckRadioButton(h, 0x42d, 0x42e, 0x42d);
        CheckDlgButton(h, 0x419, 1);
        LONG *oldProc = new LONG;
        g_10224354 = 0;
        *oldProc = SetWindowLongA(h, GWL_WNDPROC, (LONG)ED_TrackProc);
        SetWindowLongA(h, GWL_USERDATA, (LONG)oldProc);
        HWND tab = GetDlgItem(h, 0x52f);
        TC_ITEMA tci;
        tci.mask = TCIF_TEXT | TCIF_PARAM;
        tci.pszText = "Keys";
        tci.lParam = 0;
        SendMessageA(tab, TCM_INSERTITEMA, 0, (LPARAM)&tci);
        tci.pszText = "Edit";
        tci.lParam = 1;
        SendMessageA(tab, TCM_INSERTITEMA, 1, (LPARAM)&tci);
        tci.pszText = "Tools";
        tci.lParam = 2;
        SendMessageA(tab, TCM_INSERTITEMA, 2, (LPARAM)&tci);
        g_10224324[0] = CreateDialogParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xc7), tab, ED_CamTabProc, 0);
        GetWindowRect(g_10224324[0], &r);
        SendMessageA(tab, TCM_ADJUSTRECT, 0, (LPARAM)&r);
        ScreenToClient(tab, (POINT *)&r);
        SetWindowPos(g_10224324[0], 0, r.left, r.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);
        g_10224330 = 0;
        g_10224324[1] = CreateDialogParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xc9), tab, ED_CamTabProc, 0);
        GetWindowRect(g_10224324[1], &r);
        SendMessageA(tab, TCM_ADJUSTRECT, 0, (LPARAM)&r);
        ScreenToClient(tab, (POINT *)&r);
        SetWindowPos(g_10224324[1], 0, r.left, r.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_HIDEWINDOW);
        g_10224324[2] = CreateDialogParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xca), tab, ED_CamTabProc, 0);
        GetWindowRect(g_10224324[2], &r);
        SendMessageA(tab, TCM_ADJUSTRECT, 0, (LPARAM)&r);
        ScreenToClient(tab, (POINT *)&r);
        SetWindowPos(g_10224324[2], 0, r.left, r.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_HIDEWINDOW);
        SendDlgItemMessageA(g_10224324[0], 0x444, 0x406, 1, 0x64ff9c);
        SendDlgItemMessageA(g_10224324[0], 0x444, 0x405, 1, 0);
        SendDlgItemMessageA(g_10224324[0], 0x4d9, 0x406, 1, 0x64ff9c);
        SendDlgItemMessageA(g_10224324[0], 0x4d9, 0x405, 1, 0);
        EnableWindow(GetDlgItem(g_10224324[0], 0x444), FALSE);
        EnableWindow(GetDlgItem(g_10224324[0], 0x4d9), FALSE);
        char regPath[260];
        GAM_GetRegistryPath(regPath, "CamEditor");
        HKEY k = GAM_RegOpen(regPath);
        if (k) {
            memset(g_10224364, 0, sizeof(g_10224364));
            memset(g_10224468, 0, sizeof(g_10224468));
            DWORD sz;
            GAM_RegQuerySize(k, "AnimPath", &sz);
            if (sz)
                GAM_RegQuery(k, "AnimPath", (BYTE *)g_10224364, sz + 1);
            GAM_RegQuerySize(k, "BesPath", &sz);
            if (sz)
                GAM_RegQuery(k, "BesPath", (BYTE *)g_10224468, sz + 1);
            GAM_RegClose(k);
        }
        return TRUE;
    }
    case 0x800e: {
        c_ED_tracks *tr = ED_GetCaretTrack(h);
        if (!tr)
            return TRUE;
        int type = tr->m_1a8;
        unsigned int idx = 0x80000001;
        for (unsigned int i = 0; i < tr->Count(type); i++) {
            if (type == 1) {
                if (tr->m_1b0.m_0[i]->m_0 == (int)w) {
                    idx = i;
                    break;
                }
            } else if (type == 2) {
                if (tr->m_1bc.m_0[i]->m_0 == (int)w) {
                    idx = i;
                    break;
                }
            }
        }
        if (idx != 0x80000001 && idx < tr->Count(type)) {
            if (type == 1) {
                tr->m_1c8.Remove(idx);
                operator delete(tr->m_1b0.m_0[idx]);
                if (idx < tr->m_1b0.m_8) {
                    GAM_CopyMem(&tr->m_1b0.m_0[idx], &tr->m_1b0.m_0[idx + 1], (tr->m_1b0.m_8 - idx) * 4);
                    tr->m_1b0.m_8--;
                    GAM_ZeroMem(&tr->m_1b0.m_0[tr->m_1b0.m_8], 4);
                }
            } else if (type == 2) {
                tr->m_1d8.Remove(idx);
                operator delete(tr->m_1bc.m_0[idx]);
                if (idx < tr->m_1bc.m_8) {
                    GAM_CopyMem(&tr->m_1bc.m_0[idx], &tr->m_1bc.m_0[idx + 1], (tr->m_1bc.m_8 - idx) * 4);
                    tr->m_1bc.m_8--;
                    GAM_ZeroMem(&tr->m_1bc.m_0[tr->m_1bc.m_8], 4);
                }
            }
        }
        SendDlgItemMessageA(h, 0x495, 0x8009, w, 0);
        return TRUE;
    }
    case 0x800d: {
        unsigned int cnt = SendDlgItemMessageA(h, 0x493, LB_GETSELCOUNT, 0, 0);
        for (unsigned int i = 0; i < cnt; i++) {
            c_ED_tracks *tr = ED_GetSelTrackDlg(h, i);
            if (!tr)
                continue;
            tr->m_130.m_0 = (int)w;
            c_GAM_self dummy;
            s_ED_key k;
            s_ED_ang a;
            if (tr->m_1a4 == 1) {
                if (!tr->Sample((int)w, &k))
                    tr->SetB(&k, 0xf);
            } else if (tr->m_1a4 == 2) {
                if (!tr->SampleKey((int)w, &k, &a)) {
                    tr->SetB(&k, 0xf);
                    tr->SetK(&a, 0xf);
                }
            }
            if (cnt == 1)
                g_10224360 = (float)((int)w - tr->m_188) / tr->m_19c;
        }
        c_GAM_self dummy2;
        s_ED_key k2;
        float speed;
        int r = ED_TrackKey(h, &k2, &speed);
        if (r == -8 || r == (int)0x80000001)
            ED_TrackShow(0, 0.0f);
        else
            ED_TrackShow(&k2, speed);
        return TRUE;
    }
    case WM_COMMAND: {
        unsigned int id = LOWORD(w);
        switch (id) {
        case 0x40c:
            GAM_1002a790(h);
            break;
        case 0x40d: {
            int idx = SendDlgItemMessageA(h, 0x493, LB_GETCARETINDEX, 0, 0);
            if (idx != -1) {
                LRESULT d = SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, idx, 0);
                if (d != 0 && d != -1) {
                    c_ED_tracks *tr = (c_ED_tracks *)d;
                    tr->~c_ED_tracks();
                    operator delete(tr);
                    SendDlgItemMessageA(h, 0x493, LB_DELETESTRING, idx, 0);
                    g_1022456c.RemoveAt(idx);
                    SendDlgItemMessageA(h, 0x495, 0x800b, 0, 0x64);
                }
            }
            break;
        }
        case 0x40f:
            if (IsDlgButtonChecked(h, 0x424))
                ED_TrackCmd(h, 7);
            else
                ED_TrackCmd(h, 1);
            break;
        case 0x410:
            if (IsDlgButtonChecked(h, 0x424))
                ED_TrackCmd(h, 8);
            else
                ED_TrackCmd(h, 6);
            break;
        case 0x411:
            if (IsDlgButtonChecked(h, 0x424))
                ED_TrackCmd(h, 2);
            else
                ED_TrackCmd(h, 3);
            break;
        case 0x412:
            if (IsDlgButtonChecked(h, 0x424))
                ED_TrackCmd(h, 4);
            else
                ED_TrackCmd(h, 5);
            break;
        case 0x413: {
            c_ED_tracks *tr = ED_GetCaretTrack(h);
            if (tr) {
                if (g_10224354) {
                    SetDlgItemTextA(h, 0x413, ">");
                    g_10224354 = 0;
                } else {
                    SetDlgItemTextA(h, 0x413, "| |");
                    g_10224354 = 1;
                    if (SendDlgItemMessageA(h, 0x493, LB_GETSELCOUNT, 0, 0) != 1)
                        g_10224360 = 0.0f;
                }
            }
            break;
        }
        case 0x414: {
            int idx;
            int c = SendDlgItemMessageA(h, 0x493, LB_GETCARETINDEX, 0, 0);
            if (c != -1) {
                idx = c;
                SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, c, 0);
            }
            GAM_1002b380(h, idx);
            break;
        }
        case 0x415:
            ED_ImportAnim(h);
            break;
        case 0x493:
            if (HIWORD(w) == LBN_DBLCLK) {
                int idx = SendDlgItemMessageA(h, 0x493, LB_GETCURSEL, 0, 0);
                char name[260];
                SendDlgItemMessageA(h, 0x493, LB_GETTEXT, idx, (LPARAM)name);
                if (!DialogBoxParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xc6), h, GUI_NameDlgProc, (LPARAM)name)
                    && strlen(name)) {
                    LRESULT d = SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, idx, 0);
                    SendDlgItemMessageA(h, 0x493, LB_DELETESTRING, idx, 0);
                    SendDlgItemMessageA(h, 0x493, LB_INSERTSTRING, idx, (LPARAM)name);
                    SendDlgItemMessageA(h, 0x493, LB_SETITEMDATA, idx, d);
                    SendDlgItemMessageA(h, 0x493, LB_SETSEL, TRUE, idx);
                    SendDlgItemMessageA(h, 0x493, LB_SETCARETINDEX, idx, 0);
                    c_ED_tracks *tr = ED_GetCaretTrack(h);
                    if (tr)
                        GAM_StrCpy(tr->m_000, name);
                }
            }
            break;
        case 0x497: {
            c_ED_tracks *tr = ED_GetCaretTrack(h);
            if (tr) {
                s_ED_trackProps tp;
                tp.m_00 = tr->m_188;
                tp.m_04 = tr->m_18c;
                tp.m_0c = tr->m_194;
                tp.m_10 = tr->m_19c;
                tp.m_08 = tr->m_1a0;
                tp.m_18 = tr;
                tp.m_14 = tr->m_198;
                if (!DialogBoxParamA(g_1077748c->GetInst(), MAKEINTRESOURCEA(0xa8), h, ED_TrackPropsDlgProc, (LPARAM)&tp)) {
                    g_10779290 = g_10224334;
                    if (!g_10224334)
                        g_10777374 = 0.0f;
                    SC_DisplayBinocular(g_10224344);
                    tr->m_188 = tp.m_00;
                    tr->m_18c = tp.m_04;
                    tr->m_194 = tp.m_0c;
                    if (tp.m_10 != 0.0f)
                        tr->m_19c = tp.m_10;
                    tr->m_1a0 = tp.m_08;
                    tr->m_198 = tp.m_14;
                    SendDlgItemMessageA(h, 0x495, 0x8003, tp.m_00, tp.m_04);
                    int curFrame = tr->m_130.m_0;
                    if (curFrame < tp.m_00) {
                        s_ED_key k;
                        s_ED_ang a;
                        if (tr->m_1a4 == 1) {
                            if (!tr->Sample(tp.m_00, &k)) {
                                tr->m_130 = k;
                                tr->m_130.m_2c = 1.0f;
                            }
                        } else if (tr->m_1a4 == 2) {
                            if (!tr->SampleKey(tp.m_00, &k, &a)) {
                                tr->SetB(&k, 0xf);
                                tr->SetK(&a, 0xf);
                            }
                        }
                        SendDlgItemMessageA(h, 0x495, 0x8004, tp.m_00, 1);
                    } else if (curFrame > tp.m_04) {
                        s_ED_key k;
                        s_ED_ang a;
                        if (tr->m_1a4 == 1) {
                            if (!tr->Sample(tp.m_04, &k)) {
                                tr->m_130 = k;
                                tr->m_130.m_2c = 1.0f;
                            }
                        } else if (tr->m_1a4 == 2) {
                            if (!tr->SampleKey(tp.m_04, &k, &a)) {
                                tr->SetB(&k, 0xf);
                                tr->SetK(&a, 0xf);
                            }
                        }
                        SendDlgItemMessageA(h, 0x495, 0x8004, tp.m_00, 1);
                    } else {
                        SendDlgItemMessageA(h, 0x495, 0x8004, curFrame, 1);
                    }
                    if (SendDlgItemMessageA(g_10224320, 0x493, LB_GETSELCOUNT, 0, 0) == 1) {
                        c_ED_tracks *cur = ED_GetCaretTrack(h);
                        g_10224360 = (float)cur->m_188 / cur->m_19c;
                    }
                }
            }
            break;
        }
        }
        switch (HIWORD(w)) {
        case 0:
            if (id == 0x419)
                g_10224348 = IsDlgButtonChecked(h, 0x419);
            break;
        case 1:
            ED_FillTimeline(h, 1);
            break;
        }
        return TRUE;
    }
    default:
        return FALSE;
    }
}

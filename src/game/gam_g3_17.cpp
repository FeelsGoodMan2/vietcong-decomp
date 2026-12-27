// Group 17 (TODO_3): 3 medium-large functions (1876 B - 2138 B).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;

    c_Vector3 Cross(float a, float b, float c) const; // 0x10024fc0
    void Normalize();                               // 0x10025020
};

struct s_GAM_mat44 {
    float m[16];
};

struct s_ED_trs {
    c_Vector3 pos;
    c_Vector3 rot;
    c_Vector3 scale;
};

struct s_ED_tree {
    char *m_name;
    int m_isDir;
    s_ED_tree *m_sib;
    s_ED_tree *m_child;
};

struct s_ED_dup17 {
    char m_dir[0x200];
    char m_src[0x64];
    char m_dst[0x64];
};

struct s_ED_in109 {
    int _00[4];
    int m_10;
    int _14;
    int m_18;
    int _1c;
    int m_20;
    int _24[2];
    unsigned int m_2c;
};

struct s_ED_key17 {
    int m_id;
    c_Vector3 m_pos;
    c_Vector3 m_dir;
    c_Vector3 m_up;
    float m_fov;
    float m_2c;

    s_ED_key17();                                   // 0x100256e0
};

class c_ED_tracks {
public:
    char _000[0x100];
    s_ED_key17 m_base;                              // +0x100
    s_ED_key17 m_cur;                               // +0x130
    char _160[0x44];
    int m_1a4;                                      // +0x1a4
    int m_mode;                                     // +0x1a8
    int _1ac;
    s_ED_key17 **m_keys1;                           // +0x1b0

    int SetKey(int id, s_ED_key17 *in, int rel);    // 0x10024820
    int Find(int id, int type);                     // 0x10025dc0
    void SetB(s_ED_key17 *m, unsigned int fl);      // 0x10025ec0

    int Func_10028ce0(s_ED_in109 *in);
};

class c_GAM_wnode17 {
public:
    char _00[0x5c];
    s_ED_trs *m_trs;
};

struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode17 *m_4;
};

struct s_ED_slot {
    int _00[2];
    s_NOD *m_8;
};

struct s_ED_sel {
    int m_0;
    s_NOD *m_4;
};

class c_ED_ent_list {
public:
    void PropV06(const c_Vector3 *v);               // 0x10044b10
    void PropV0a(c_Vector3 v);                      // 0x10045d00
    void PropV0f(const c_Vector3 *v);               // 0x10046110
};

class c_ED_undoMove {
public:
    void Set(int kind, c_Vector3 *v);               // 0x10066b00
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv17 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7();
    virtual void *GetCamData();                     // +0x70 (28)
};

__declspec(dllimport) void COM_DrawImageHDC(HDC, char *, int, int);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *);

void GAM_AxisRot(c_Vector3 *a, float ang, s_GAM_mat44 *m); // 0x10023ed0
c_Vector3 GUI_Project(const c_Vector3 &v, const s_GAM_mat44 *m); // 0x10025340
int ED_KeyAdd(s_ED_key17 *a, s_ED_key17 *b, s_ED_key17 *out); // 0x1002a650
s_ED_tree *GAM_FreeLNodes(s_ED_tree *n);            // 0x10052e10
s_ED_tree *GAM_10054150(char *prefix, char *pattern); // 0x10054150

extern float g_1022435c;
extern s_ED_dup17 *g_1022db30;
extern c_ED_ent_list g_1022fc70;
extern s_ED_slot **g_1022fc94;
extern s_ED_sel *g_1022fc9c;
extern unsigned int g_1022fca0;
extern c_ED_undoMove g_10253250;
extern int g_1054dac4;
extern int g_1054ef80;
extern int g_1054efe8;
extern HWND g_106a1e84;
extern c_GAM_drv17 *g_1077748c;
extern HANDLE g_1077774c;

static inline void ED_FreeTree17(s_ED_tree *n)
{
    while (n) {
        s_ED_tree *cur = n;
        n = n->m_sib;
        if (cur->m_child)
            GAM_FreeLNodes(cur->m_child);
        if (cur->m_name) {
            HeapFree(g_1077774c, 0, cur->m_name);
            cur->m_name = 0;
        }
        if (cur)
            HeapFree(g_1077774c, 0, cur);
    }
}

// STUB: GAME 0x1009a260 37.2% nested SendDlgItemMessageA/strlen ordering and free loop registers
BOOL CALLBACK ED_DupDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    char buf1[512];
    char buf2[512];

    switch (msg) {
    case WM_DRAWITEM:
        {
            DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)lp;
            if (dis->CtlID == 0x53f)
                COM_DrawImageHDC(dis->hDC, "dev\\editor\\duplicate_scene.tga", 0, 0);
        }
        break;
    case WM_INITDIALOG:
        g_1022db30 = (s_ED_dup17 *)lp;
        {
            s_ED_tree *t = GAM_10054150("Levels", "*.sco");
            for (s_ED_tree *p = t; p; p = p->m_sib) {
                if (p->m_child)
                    SendDlgItemMessageA(h, 0x4dc, LB_ADDSTRING, 0, (LPARAM)p->m_name);
            }
            ED_FreeTree17(t);

            SendDlgItemMessageA(h, 0x4dc, LB_SETCURSEL, 0, 0);
            strcpy(buf1, "Levels\\");
            int sel = SendDlgItemMessageA(h, 0x4dc, LB_GETCURSEL, 0, 0);
            SendDlgItemMessageA(h, 0x4dc, LB_GETTEXT, sel, (LPARAM)(buf1 + strlen(buf1)));

            s_ED_tree *t2 = GAM_10054150(buf1, "*.sco");
            SendDlgItemMessageA(h, 0x4b3, LB_RESETCONTENT, 0, 0);
            for (s_ED_tree *p2 = t2; p2; p2 = p2->m_sib) {
                if (!p2->m_child) {
                    strcpy(buf1, p2->m_name);
                    COM_TXT_CutFilenameExtension(buf1);
                    SendDlgItemMessageA(h, 0x4b3, LB_ADDSTRING, 0, (LPARAM)buf1);
                }
            }
            ED_FreeTree17(t2);
            SetFocus(GetDlgItem(h, 0x4dc));
        }
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            if (SendDlgItemMessageA(h, 0x4dc, LB_GETCURSEL, 0, 0) == -1) {
                MessageBoxA(h, "No level name specified.", "ERROR", MB_ICONERROR);
                SetFocus(GetDlgItem(h, 0x4dc));
                return 0;
            }
            if (SendDlgItemMessageA(h, 0x4b3, LB_GETCURSEL, 0, 0) == -1) {
                MessageBoxA(h, "No sub-level name specified.", "ERROR", MB_ICONERROR);
                SetFocus(GetDlgItem(h, 0x4b3));
                return 0;
            }
            GetDlgItemTextA(h, 0x41c, buf1, 0x1ff);
            if (!buf1[0]) {
                MessageBoxA(h, "No destination name specified.", "ERROR", MB_ICONERROR);
                SetFocus(GetDlgItem(h, 0x41c));
                return 0;
            }
            {
                int cnt = SendDlgItemMessageA(h, 0x4b3, LB_GETCOUNT, 0, 0);
                int i;
                for (i = 0; i < cnt; i++) {
                    SendDlgItemMessageA(h, 0x4b3, LB_GETTEXT, i, (LPARAM)buf2);
                    if (!_stricmp(buf1, buf2))
                        break;
                }
                if (i < cnt) {
                    MessageBoxA(h, "Name conflict detected.", "ERROR", MB_ICONERROR);
                    SetFocus(GetDlgItem(h, 0x41c));
                    return 0;
                }
            }
            strcpy(g_1022db30->m_dir, "Levels\\");
            {
                int sel = SendDlgItemMessageA(h, 0x4dc, LB_GETCURSEL, 0, 0);
                SendDlgItemMessageA(h, 0x4dc, LB_GETTEXT, sel, (LPARAM)(g_1022db30->m_dir + strlen(g_1022db30->m_dir)));
                sel = SendDlgItemMessageA(h, 0x4b3, LB_GETCURSEL, 0, 0);
                SendDlgItemMessageA(h, 0x4b3, LB_GETTEXT, sel, (LPARAM)g_1022db30->m_src);
                GetDlgItemTextA(h, 0x41c, g_1022db30->m_dst, 0x63);
            }
            strcpy(buf1, g_1022db30->m_dir);
            strcat(buf1, "\\");
            strcat(buf1, g_1022db30->m_dst);
            strcat(buf1, ".sco");
            {
                FILE *f = fopen(buf1, "rb");
                if (f) {
                    fclose(f);
                    if (MessageBoxA(h, "Destination sub-level already exists.\n\nOverwrite ?", "That is the serious question !", MB_YESNO | MB_ICONQUESTION) == IDNO) {
                        SetFocus(GetDlgItem(h, 0x41c));
                        return 0;
                    }
                }
            }
            EndDialog(h, 1);
            break;
        case IDCANCEL:
            EndDialog(h, 0);
            break;
        case 0x41c:
            GetDlgItemTextA(h, 0x41c, buf1, 0x1ff);
            break;
        case 0x4b3:
            break;
        case 0x4dc:
            if (HIWORD(wp) == LBN_SELCHANGE) {
                strcpy(buf1, "Levels\\");
                int sel = SendDlgItemMessageA(h, 0x4dc, LB_GETCURSEL, 0, 0);
                SendDlgItemMessageA(h, 0x4dc, LB_GETTEXT, sel, (LPARAM)(buf1 + strlen(buf1)));
                s_ED_tree *t = GAM_10054150(buf1, "*.sco");
                SendDlgItemMessageA(h, 0x4b3, LB_RESETCONTENT, 0, 0);
                for (s_ED_tree *p = t; p; p = p->m_sib) {
                    if (!p->m_child) {
                        strcpy(buf1, p->m_name);
                        COM_TXT_CutFilenameExtension(buf1);
                        SendDlgItemMessageA(h, 0x4b3, LB_ADDSTRING, 0, (LPARAM)buf1);
                    }
                }
                ED_FreeTree17(t);
            }
            break;
        }
        break;
    }
    return 0;
}

static inline c_Vector3 Project17(const c_Vector3 &v, const s_GAM_mat44 *m)
{
    c_Vector3 r;
    float inv = 1.0f / (v.z * m->m[11] + v.y * m->m[7] + v.x * m->m[3] + m->m[15]);
    r.x = (v.z * m->m[8] + v.y * m->m[4] + v.x * m->m[0] + m->m[12]) * inv;
    r.y = (v.z * m->m[9] + v.y * m->m[5] + v.x * m->m[1] + m->m[13]) * inv;
    r.z = (v.z * m->m[10] + v.y * m->m[6] + v.x * m->m[2] + m->m[14]) * inv;
    return r;
}

static inline void Norm17(c_Vector3 &v)
{
    float l = (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
    if (l > 0.0f) {
        float inv = 1.0f / l;
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
}

// STUB: GAME 0x10028ce0 15.0% frame size 0x100 vs 0xf4 and x87/register allocation
int c_ED_tracks::Func_10028ce0(s_ED_in109 *in)
{
    if (m_mode == 2)
        return 1;
    if (!in->m_18)
        return 0;

    int id = m_cur.m_id;
    float ax, ay, az;
    if (m_1a4 != 2 && (in->m_2c & 1)) {
        ay = 0.0f;
        ax = (float)in->m_20 / ((1.0f / g_1022435c) * 10000.0f);
        az = 0.0f;
    } else if (m_1a4 != 2 && (in->m_2c & 2)) {
        ax = 0.0f;
        ay = 0.0f;
        az = (float)in->m_20 / ((1.0f / g_1022435c) * 10000.0f);
    } else {
        ax = 0.0f;
        ay = -((float)in->m_20 / ((1.0f / g_1022435c) * 10000.0f));
        az = 0.0f;
    }

    g_1077748c->GetCamData();
    if (!in->m_10)
        return 0;

    s_ED_key17 key, base;
    int idx = Find(id, 1);
    if (idx != (int)0x80000001) {
        key = *m_keys1[idx];
        base = m_base;
        ED_KeyAdd(&key, &base, &key);
    }

    s_GAM_mat44 m;
    GAM_AxisRot(&key.m_up, ax, &m);
    key.m_dir = Project17(key.m_dir, &m);
    Norm17(key.m_dir);

    GAM_AxisRot(&key.m_dir, ay, &m);
    key.m_up = Project17(key.m_up, &m);
    Norm17(key.m_up);

    c_Vector3 right;
    right.x = key.m_up.z * key.m_dir.y - key.m_up.y * key.m_dir.z;
    right.y = key.m_dir.z * key.m_up.x - key.m_up.z * key.m_dir.x;
    right.z = key.m_up.y * key.m_dir.x - key.m_dir.y * key.m_up.x;
    Norm17(right);

    GAM_AxisRot(&right, az, &m);
    key.m_dir = Project17(key.m_dir, &m);
    Norm17(key.m_dir);

    key.m_up = GUI_Project(key.m_up, &m);
    Norm17(key.m_up);

    SetKey(id, &key, 1);

    s_ED_key17 cur = m_cur;
    GAM_AxisRot(&cur.m_up, ax, &m);
    cur.m_dir = GUI_Project(cur.m_dir, &m);
    cur.m_dir.Normalize();

    GAM_AxisRot(&cur.m_dir, ay, &m);
    cur.m_up = GUI_Project(cur.m_up, &m);
    cur.m_up.Normalize();

    c_Vector3 right2 = cur.m_dir.Cross(cur.m_up.x, cur.m_up.y, cur.m_up.z);
    right2.Normalize();

    GAM_AxisRot(&right2, az, &m);
    cur.m_dir = GUI_Project(cur.m_dir, &m);
    cur.m_dir.Normalize();
    cur.m_up = GUI_Project(cur.m_up, &m);
    cur.m_up.Normalize();

    SetB(&cur, 4);
    return 0;
}

static inline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// STUB: GAME 0x1005f5b0 53.9% stack slot ordering of pos/rot/scale/cur vectors
void ED_LmExport()
{
    char buf[100];
    c_Vector3 pos, rot, scale, cur;
    HWND dlg = g_106a1e84;

    if (!GetDlgItemTextA(dlg, 0x40d, buf, 100)) {
        SetFocus(GetDlgItem(dlg, 0x40d));
        return;
    }
    pos.x = (float)atof(buf);

    if (!GetDlgItemTextA(dlg, 0x40e, buf, 100)) {
        SetFocus(GetDlgItem(dlg, 0x40e));
        return;
    }
    pos.y = (float)atof(buf);

    if (!GetDlgItemTextA(dlg, 0x40f, buf, 100)) {
        SetFocus(GetDlgItem(dlg, 0x40f));
        return;
    }
    pos.z = (float)atof(buf);

    if (!GetDlgItemTextA(dlg, 0x410, buf, 100)) {
        SetFocus(GetDlgItem(dlg, 0x410));
        return;
    }
    rot.x = (float)atof(buf);

    if (!GetDlgItemTextA(dlg, 0x411, buf, 100)) {
        SetFocus(GetDlgItem(dlg, 0x411));
        return;
    }
    rot.y = (float)atof(buf);

    if (!GetDlgItemTextA(dlg, 0x412, buf, 100)) {
        SetFocus(GetDlgItem(dlg, 0x412));
        return;
    }
    rot.z = (float)atof(buf);

    rot.x *= 0.0174532924f;
    rot.y *= 0.0174532924f;
    rot.z *= 0.0174532924f;

    if (g_1054efe8) {
        if (!GetDlgItemTextA(dlg, 0x41a, buf, 100)) {
            SetFocus(GetDlgItem(dlg, 0x41a));
            return;
        }
        scale.x = (float)atof(buf) * 0.01f;
    } else {
        if (!GetDlgItemTextA(dlg, 0x413, buf, 100)) {
            SetFocus(GetDlgItem(dlg, 0x413));
            return;
        }
        scale.x = (float)atof(buf);

        if (!GetDlgItemTextA(dlg, 0x415, buf, 100)) {
            SetFocus(GetDlgItem(dlg, 0x415));
            return;
        }
        scale.y = (float)atof(buf);

        if (!GetDlgItemTextA(dlg, 0x416, buf, 100)) {
            SetFocus(GetDlgItem(dlg, 0x416));
            return;
        }
        scale.z = (float)atof(buf);

        scale.x *= 0.01f;
        scale.y *= 0.01f;
        scale.z *= 0.01f;
    }

    if (g_1054ef80 == 1) {
        if (g_1022fca0) {
            s_NOD *n = g_1022fc9c[0].m_4 ? g_1022fc9c[0].m_4 : g_1022fc94[g_1022fc9c[0].m_0]->m_8;
            cur = n->m_4->m_trs->pos;
        }
        if ((float)fabs(cur.x - pos.x) >= 0.0001f || (float)fabs(cur.y - pos.y) >= 0.0001f || (float)fabs(cur.z - pos.z) >= 0.0001f) {
            pos = pos - cur;
            g_10253250.Set(1, &pos);
            g_10253250.Set(0, 0);
            g_1054dac4++;
            g_1022fc70.PropV0a(pos);
            g_1054dac4--;
        }

        if (g_1022fca0) {
            s_NOD *n = g_1022fc9c[0].m_4 ? g_1022fc9c[0].m_4 : g_1022fc94[g_1022fc9c[0].m_0]->m_8;
            cur = n->m_4->m_trs->rot;
        }
        if ((float)fabs(cur.x - rot.x) >= 0.0001f || (float)fabs(cur.y - rot.y) >= 0.0001f || (float)fabs(cur.z - rot.z) >= 0.0001f) {
            rot = rot - cur;
            g_10253250.Set(4, &rot);
            g_10253250.Set(0, 0);
            g_1054dac4++;
            g_1022fc70.PropV06(&rot);
            g_1054dac4--;
        }

        if (g_1054efe8) {
            if (scale.x != 1.0f) {
                scale.z = scale.y = scale.x;
                g_10253250.Set(5, &scale);
                g_10253250.Set(0, 0);
                g_1054dac4++;
                g_1022fc70.PropV0f(&scale);
                g_1054dac4--;
            }
        } else {
            if (g_1022fca0) {
                s_NOD *n = g_1022fc9c[0].m_4 ? g_1022fc9c[0].m_4 : g_1022fc94[g_1022fc9c[0].m_0]->m_8;
                cur = n->m_4->m_trs->scale;
            }
            if ((float)fabs(cur.x - scale.x) >= 0.0001f || (float)fabs(cur.y - scale.y) >= 0.0001f || (float)fabs(cur.z - scale.z) >= 0.0001f) {
                cur.x = scale.x / cur.x;
                cur.y = scale.y / cur.y;
                cur.z = scale.z / cur.z;
                g_10253250.Set(5, &cur);
                g_10253250.Set(0, 0);
                g_1054dac4++;
                g_1022fc70.PropV0f(&cur);
                g_1054dac4--;
            }
        }
    } else {
        if (pos.x != 0.0f || pos.y != 0.0f || pos.z != 0.0f) {
            g_10253250.Set(1, &pos);
            g_10253250.Set(0, 0);
            g_1054dac4++;
            g_1022fc70.PropV0a(pos);
            g_1054dac4--;
        }
        if (rot.x != 0.0f || rot.y != 0.0f || rot.z != 0.0f) {
            g_10253250.Set(4, &rot);
            g_10253250.Set(0, 0);
            g_1054dac4++;
            g_1022fc70.PropV06(&rot);
            g_1054dac4--;
        }
        if (g_1054efe8)
            scale.z = scale.y = scale.x;
        if (scale.x != 0.0f || scale.y != 0.0f || scale.z != 0.0f) {
            g_10253250.Set(5, &scale);
            g_10253250.Set(0, 0);
            g_1054dac4++;
            g_1022fc70.PropV0f(&scale);
            g_1054dac4--;
        }
    }

    g_1054ef80 = -1;
}

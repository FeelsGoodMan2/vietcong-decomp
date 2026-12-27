// Group 21 (TODO_4): 3 camera-editor functions (2783 B - 3008 B).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;

    c_Vector3 Sub(float a, float b, float c) const; // 0x100249b0
    c_Vector3 Cross(float a, float b, float c) const; // 0x10024fc0
    void Normalize();                               // 0x10025020
    void Add(float a, float b, float c);            // 0x100264c0
};

struct s_GUI_fileDlg21 {
    int m_00;
    int m_04;
    HWND m_hwnd;
    HINSTANCE m_inst;
    char *m_title;
    char *m_filter;
    int m_save;
    char *m_defExt;
    char *m_initDir;
    char m_path[0x400];
};

struct s_ED_in109 {
    int _00[4];
    int m_10;
    int _14;
    int m_18;
    int _1c;
    int m_20;
    int m_24;
    int m_28;
    unsigned int m_2c;
};

struct s_ED_key21 {
    int m_id;
    c_Vector3 m_pos;
    c_Vector3 m_dir;
    c_Vector3 m_up;
    float m_fov;
    float m_2c;

    s_ED_key21();                                   // 0x100256e0
};

struct s_ED_ang21 {
    int m_id;
    c_Vector3 m_pos;
    float m_10;
};

struct s_ED_camData21 {
    c_Vector3 pos;
    float fov;
    int _10[5];
    c_Vector3 dir;
    c_Vector3 up;
};

class c_GUI_curve21 {
public:
    int _00[4];
    int SetPos(unsigned int i, c_Vector3 *v, int mode); // 0x10020d40
    int GetPos(unsigned int i, c_Vector3 *v, int mode); // 0x10020ec0
};

class c_ED_tracks {
public:
    char _000[0x100];
    s_ED_key21 m_base;                              // +0x100
    s_ED_key21 m_cur;                               // +0x130
    s_ED_ang21 m_angBase;                           // +0x160
    s_ED_ang21 m_angCur;                            // +0x174
    char _188[0x1c];
    int m_1a4;                                      // +0x1a4
    int m_mode;                                     // +0x1a8
    int _1ac;
    s_ED_key21 **m_keys1;                           // +0x1b0
    int _1b4;
    unsigned int m_cnt1;                            // +0x1b8
    s_ED_ang21 **m_keys2;                           // +0x1bc
    int _1c0;
    unsigned int m_cnt2;                            // +0x1c4
    c_GUI_curve21 m_curve1;                         // +0x1c8
    c_GUI_curve21 m_curve2;                         // +0x1d8

    int SetAngKey(int id, s_ED_ang21 *k, int rel);  // 0x10024ad0
    unsigned int Count(int type);                   // 0x10025d20
    int Find(int id, int type);                     // 0x10025dc0
    void SetA(s_ED_key21 *m, unsigned int fl);      // 0x10025e30
    void SetB(s_ED_key21 *m, unsigned int fl);      // 0x10025ec0
    int GetAngA(s_ED_ang21 *out);                   // 0x10025f50
    int SetAngA(const s_ED_ang21 *p, int mask);     // 0x10025f80
    int GetAngB(s_ED_ang21 *out);                   // 0x10025ff0
    int SetAngB(const s_ED_ang21 *p, int mask);     // 0x10026020

    int Func_100280c0(s_ED_in109 *in);
    int Func_10027500(s_ED_in109 *in);
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv21 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7();
    virtual s_ED_camData21 *GetCamData();           // +0x70 (28)
};

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrLen(const char *s);                      // 0x10023340
int GUI_ParseFloat(float *out, char *s);            // 0x10023470
int ED_KeySub(s_ED_key21 *a, s_ED_key21 *b, s_ED_key21 *out); // 0x1002a510
int ED_KeyAdd(s_ED_key21 *a, s_ED_key21 *b, s_ED_key21 *out); // 0x1002a650
int GUI_FileDialog(s_GUI_fileDlg21 *d);             // 0x1002b780
int GUI_GetSelFile(char *src, char *dst, int idx);  // 0x100302c0

extern HWND g_10224320;
extern float g_1022435c;
extern char g_10224364[260];
extern c_GAM_drv21 *g_1077748c;

static inline float DlgGetFloat21(HWND h, int id, int *ok)
{
    char buf[256] = "";
    GetDlgItemTextA(h, id, buf, sizeof(buf));
    if (!GAM_StrLen(buf)) {
        if (ok) *ok = 0;
        return 0.0f;
    }
    float v;
    if (!GUI_ParseFloat(&v, buf)) {
        if (ok) *ok = 1;
        return v;
    }
    if (ok) *ok = 0;
    return 0.0f;
}

// STUB: GAME 0x100303a0 frame layout and WM_COMMAND switch register choice
BOOL CALLBACK GAM_100303a0(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    s_GUI_fileDlg21 fd;
    char msgBuf[1024];
    char fullPath[260];
    char lineBuf[260];
    DWORD rw;

    switch (msg) {
    case WM_DESTROY:
        {
            unsigned int cnt = SendDlgItemMessageA(h, 0x3e8, LB_GETCOUNT, 0, 0);
            for (unsigned int i = 0; i < cnt; i++) {
                int data = SendDlgItemMessageA(h, 0x3e8, LB_GETITEMDATA, i, 0);
                if (data == -1)
                    break;
                unsigned int *hdr = (unsigned int *)data;
                if (*hdr == 0x325f4142 || *hdr == 0x6d6e4142)
                    operator delete(hdr);
            }
            return 1;
        }
    case WM_CLOSE:
        EndDialog(h, 0);
        return 1;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x3e9:
            fd.m_inst = g_1077748c->GetInst();
            fd.m_initDir = strlen(g_10224364) ? g_10224364 : 0;
            fd.m_hwnd = h;
            fd.m_save = 1;
            fd.m_defExt = "*.anm";
            fd.m_filter = "Animation files (*.anm)\0*.anm\0All files (*.*)\0*.*\0";
            fd.m_title = "Open animation files...";
            fd.m_00 = 1;
            fd.m_04 = 1;
            if (!GUI_FileDialog(&fd))
                return 0;
            {
                unsigned int num = GUI_GetSelFile(fd.m_path, lineBuf, 0xffff);
                for (unsigned int i = 0; i < num + 1; i++) {
                    GUI_GetSelFile(fd.m_path, lineBuf, i);
                    if (!num) {
                        strcpy(fullPath, fd.m_path);
                    } else {
                        int len = strlen(fd.m_path);
                        if (fd.m_path[len - 1] == '\\')
                            sprintf(fullPath, "%s%s", fd.m_path, lineBuf);
                        else
                            sprintf(fullPath, "%s\\%s", fd.m_path, lineBuf);
                    }
                    HANDLE hf = CreateFileA(fullPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
                    if (hf == INVALID_HANDLE_VALUE) {
                        MessageBoxA(h, fullPath, "Can't open file:", MB_ICONERROR);
                    } else {
                        unsigned int magic = 0;
                        ReadFile(hf, &magic, 4, &rw, 0);
                        SetFilePointer(hf, 0, 0, FILE_BEGIN);
                        if (magic == 0x6d6e4142) {
                            unsigned int *hdr = (unsigned int *)operator new(0xb4);
                            ReadFile(hf, hdr, 0xb4, &rw, 0);
                            if (hdr[0] == 0x6d6e4142 && hdr[1] == 0xb4) {
                                int idx = SendDlgItemMessageA(h, 0x3e8, LB_ADDSTRING, 0, (LPARAM)fullPath);
                                SendDlgItemMessageA(h, 0x3e8, LB_SETITEMDATA, idx, (LPARAM)hdr);
                            }
                        } else if (magic == 0x325f4142) {
                            unsigned int *hdr = (unsigned int *)operator new(0xc8);
                            ReadFile(hf, hdr, 0xc8, &rw, 0);
                            if (hdr[0] == 0x325f4142 && hdr[1] == 0xc8) {
                                int idx = SendDlgItemMessageA(h, 0x3e8, LB_ADDSTRING, 0, (LPARAM)fullPath);
                                SendDlgItemMessageA(h, 0x3e8, LB_SETITEMDATA, idx, (LPARAM)hdr);
                            }
                        }
                        CloseHandle(hf);
                    }
                }
            }
            return 1;
        case 0x3ef:
            {
                int sel = SendDlgItemMessageA(h, 0x3e8, LB_GETCURSEL, 0, 0);
                int data = SendDlgItemMessageA(h, 0x3e8, LB_GETITEMDATA, sel, 0);
                if (data == -1)
                    return 1;
                unsigned int *hdr = (unsigned int *)data;
                if (*hdr == 0x325f4142 || *hdr == 0x6d6e4142)
                    operator delete(hdr);
                sel = SendDlgItemMessageA(h, 0x3e8, LB_GETCURSEL, 0, 0);
                SendDlgItemMessageA(h, 0x3e8, LB_DELETESTRING, sel, 0);
                SendDlgItemMessageA(h, 0x3e8, LB_SETCURSEL, 0, 0);
            }
            return 1;
        case 0x40d:
            fd.m_inst = g_1077748c->GetInst();
            fd.m_hwnd = h;
            fd.m_save = 1;
            fd.m_defExt = "*.txt";
            fd.m_filter = "scenemove files (scenemove.txt)\0scenemove.txt\0All files (*.*)\0*.*\0";
            fd.m_initDir = 0;
            fd.m_title = "Open scenemove.txt...";
            fd.m_00 = 1;
            fd.m_04 = 0;
            if (!GUI_FileDialog(&fd))
                return 0;
            {
                FILE *f = fopen(fd.m_path, "r");
                if (!f) {
                    MessageBoxA(h, fd.m_path, "Can't open file:", MB_ICONERROR);
                    return 1;
                }
                GAM_ZeroMem(lineBuf, 0x104);
                if (!fgets(lineBuf, 0x104, f))
                    MessageBoxA(h, fd.m_path, "Can't read from file:", MB_ICONERROR);
                GAM_ZeroMem(lineBuf, 0x104);
                if (!fgets(lineBuf, 0x104, f))
                    MessageBoxA(h, fd.m_path, "Can't open file:", MB_ICONERROR);
                lineBuf[strlen(lineBuf) - 1] = 0;
                SetDlgItemTextA(h, 0x3eb, lineBuf);
                GAM_ZeroMem(lineBuf, 0x104);
                if (!fgets(lineBuf, 0x104, f))
                    MessageBoxA(h, fd.m_path, "Can't open file:", MB_ICONERROR);
                lineBuf[strlen(lineBuf) - 1] = 0;
                SetDlgItemTextA(h, 0x3ec, lineBuf);
                GAM_ZeroMem(lineBuf, 0x104);
                if (!fgets(lineBuf, 0x104, f))
                    MessageBoxA(h, fd.m_path, "Can't open file:", MB_ICONERROR);
                SetDlgItemTextA(h, 0x3ed, lineBuf);
                fclose(f);
            }
            return 1;
        case 0x3ee:
            {
                int ok;
                float dx = DlgGetFloat21(h, 0x3eb, &ok);
                if (!ok) {
                    MessageBoxA(h, "Bad argument in X axis field!", "Error wole:", MB_ICONERROR);
                    return 1;
                }
                float dy = DlgGetFloat21(h, 0x3ec, &ok);
                if (!ok) {
                    MessageBoxA(h, "Bad argument in Y axis field!", "Error wole:", MB_ICONERROR);
                    return 1;
                }
                float dz = DlgGetFloat21(h, 0x3ed, &ok);
                if (!ok) {
                    MessageBoxA(h, "Bad argument in Z axis field!", "Error wole:", MB_ICONERROR);
                    return 1;
                }
                unsigned int cnt = SendDlgItemMessageA(h, 0x3e8, LB_GETCOUNT, 0, 0);
                for (unsigned int i = 0; i < cnt; i++) {
                    if (SendDlgItemMessageA(h, 0x3e8, LB_GETTEXT, i, (LPARAM)fullPath) == -1)
                        continue;
                    DWORD attr = GetFileAttributesA(fullPath);
                    if (attr != (DWORD)-1 && (attr & FILE_ATTRIBUTE_READONLY)) {
                        sprintf(msgBuf, "File %s is read-only, owerwrite?", fullPath);
                        if (MessageBoxA(h, msgBuf, "Warning", MB_YESNO | MB_ICONWARNING) == IDNO)
                            continue;
                        SetFileAttributesA(fullPath, attr & ~FILE_ATTRIBUTE_READONLY);
                    }
                    HANDLE hf = CreateFileA(fullPath, GENERIC_WRITE, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
                    if (hf == INVALID_HANDLE_VALUE) {
                        MessageBoxA(h, fullPath, "Can't open file:", MB_ICONERROR);
                        continue;
                    }
                    int data = SendDlgItemMessageA(h, 0x3e8, LB_GETITEMDATA, i, 0);
                    if (data == -1)
                        continue;
                    unsigned int *hdr = (unsigned int *)data;
                    if (*hdr == 0x6d6e4142) {
                        float *p1 = (float *)((char *)hdr + 0x28);
                        float *p2 = (float *)((char *)hdr + 0x54);
                        p1[0] += dx; p1[1] += dy; p1[2] += dz;
                        p2[0] += dx; p2[1] += dy; p2[2] += dz;
                        WriteFile(hf, hdr, 0xb4, &rw, 0);
                    } else if (*hdr == 0x325f4142) {
                        float *p1 = (float *)((char *)hdr + 0x2c);
                        float *p2 = (float *)((char *)hdr + 0x5c);
                        p1[0] += dx; p1[1] += dy; p1[2] += dz;
                        p2[0] += dx; p2[1] += dy; p2[2] += dz;
                        WriteFile(hf, hdr, 0xc8, &rw, 0);
                    }
                    CloseHandle(hf);
                }
                EndDialog(h, 1);
                MessageBoxA(h, "All animations in list were moved.", "Ok", MB_ICONINFORMATION);
            }
            return 1;
        case 0x49c:
            EndDialog(h, 0);
            return 1;
        }
        return 1;
    }
    return 0;
}

static inline void Norm21(c_Vector3 &v)
{
    float l = (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
    if (l > 0.0f) {
        float inv = 1.0f / l;
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
}

static inline c_Vector3 CalcDragDelta21(s_ED_in109 *in)
{
    float scale = (1.0f / g_1022435c) * 1000.0f;
    float mx = (float)in->m_20 / scale;
    float my = -((float)in->m_24 / scale);

    s_ED_camData21 *cam = g_1077748c->GetCamData();
    c_Vector3 right;
    right.x = cam->up.z * cam->dir.y - cam->up.y * cam->dir.z;
    right.y = cam->up.x * cam->dir.z - cam->up.z * cam->dir.x;
    right.z = cam->up.y * cam->dir.x - cam->up.x * cam->dir.y;
    Norm21(right);

    c_Vector3 dv;
    dv.x = right.x * mx + my * cam->up.x;
    dv.y = right.y * mx + my * cam->up.y;
    dv.z = right.z * mx + my * cam->up.z;

    if ((in->m_2c & 3) == 3) {
        dv.x = 0.0f;
        dv.y = 0.0f;
        dv.z = (float)in->m_28 / ((1.0f / g_1022435c) * 1000.0f);
    } else if (in->m_2c & 2) {
        dv.x = 0.0f;
        dv.z = 0.0f;
    } else if (in->m_2c & 1) {
        dv.y = 0.0f;
        dv.z = 0.0f;
    } else {
        dv.z = 0.0f;
    }
    return dv;
}

// STUB: GAME 0x100280c0 frame layout and inlined vector/key helpers
int c_ED_tracks::Func_100280c0(s_ED_in109 *in)
{
    s_ED_ang21 angBase;
    if (m_1a4 == 2)
        angBase = m_angBase;

    int curId = m_cur.m_id;
    c_Vector3 dv = CalcDragDelta21(in);

    if (in->m_10) {
        s_ED_ang21 angCur;
        if (m_1a4 == 2)
            angCur = m_angCur;
        angCur.m_pos.x += dv.x;
        angCur.m_pos.y += dv.y;
        angCur.m_pos.z += dv.z;
        if (m_1a4 == 2)
            m_angCur.m_pos = angCur.m_pos;

        s_ED_ang21 k;
        if (m_1a4 == 2) {
            int f = Find(curId, 2);
            if (f != (int)0x80000001) {
                k = *m_keys2[f];
                s_ED_ang21 tmp;
                GetAngA(&tmp);
                k.m_pos.Add(tmp.m_pos.x, tmp.m_pos.y, tmp.m_pos.z);

                k.m_pos.x += dv.x;
                k.m_pos.y += dv.y;
                k.m_pos.z += dv.z;
                SetAngKey(curId, &k, 1);

                unsigned int idx = 0;
                while (idx < Count(2)) {
                    if (m_keys2[idx]->m_id == curId)
                        break;
                    idx++;
                }
                if (idx >= Count(2))
                    idx = 0x80000001;
                m_curve2.GetPos(idx, &k.m_pos, 5);
                k.m_pos.x += dv.x;
                k.m_pos.y += dv.y;
                k.m_pos.z += dv.z;
                m_curve2.SetPos(idx, &k.m_pos, 4);
            }
        } else {
            k.m_pos.x += dv.x;
            k.m_pos.y += dv.y;
            k.m_pos.z += dv.z;
            SetAngKey(curId, &k, 1);
            unsigned int idx = 0;
            while (idx < Count(2)) {
                if (m_keys2[idx]->m_id == curId)
                    break;
                idx++;
            }
            if (idx >= Count(2))
                idx = 0x80000001;
            m_curve2.GetPos(idx, &k.m_pos, 5);
            k.m_pos.x += dv.x;
            k.m_pos.y += dv.y;
            k.m_pos.z += dv.z;
            m_curve2.SetPos(idx, &k.m_pos, 4);
        }

        unsigned int nSel = SendDlgItemMessageA(g_10224320, 0x495, 0x800c, 0, 0);
        int *selIds = 0;
        if (nSel) {
            selIds = (int *)operator new(nSel * 4);
            nSel = SendDlgItemMessageA(g_10224320, 0x495, 0x800c, (WPARAM)selIds, nSel);
        }
        for (unsigned int i = 0; i < nSel; i++) {
            int kid = selIds[i];
            if (kid == curId)
                continue;
            if (m_1a4 == 2) {
                int f = Find(kid, 2);
                if (f == (int)0x80000001) {
                    MessageBoxA(g_10224320, "e?", "", 0);
                    continue;
                }
                k = *m_keys2[f];
                s_ED_ang21 tmp;
                GetAngA(&tmp);
                k.m_pos.Add(tmp.m_pos.x, tmp.m_pos.y, tmp.m_pos.z);
            }
            k.m_pos.x += dv.x;
            k.m_pos.y += dv.y;
            k.m_pos.z += dv.z;
            SetAngKey(kid, &k, 1);

            unsigned int idx = 0;
            while (idx < Count(2)) {
                if (m_keys2[idx]->m_id == kid)
                    break;
                idx++;
            }
            if (idx >= Count(2))
                idx = 0x80000001;
            m_curve2.GetPos(idx, &k.m_pos, 5);
            k.m_pos.x += dv.x;
            k.m_pos.y += dv.y;
            k.m_pos.z += dv.z;
            m_curve2.SetPos(idx, &k.m_pos, 4);
        }
        if (nSel)
            operator delete(selIds);

        s_ED_key21 key, base;
        int f = Find(curId, 1);
        if (f != (int)0x80000001) {
            key = *m_keys1[f];
            base = m_base;
            ED_KeyAdd(&key, &base, &key);

            c_Vector3 r;
            r.x = key.m_up.z * key.m_dir.y - key.m_up.y * key.m_dir.z;
            r.y = key.m_dir.z * key.m_up.x - key.m_up.z * key.m_dir.x;
            r.z = key.m_up.y * key.m_dir.x - key.m_dir.y * key.m_up.x;
            Norm21(r);

            key.m_dir.x = angCur.m_pos.x - key.m_pos.x;
            key.m_dir.y = angCur.m_pos.y - key.m_pos.y;
            key.m_dir.z = angCur.m_pos.z - key.m_pos.z;
            Norm21(key.m_dir);

            key.m_up.x = key.m_dir.z * r.y - key.m_dir.y * r.z;
            key.m_up.y = r.z * key.m_dir.x - key.m_dir.z * r.x;
            key.m_up.z = key.m_dir.y * r.x - r.y * key.m_dir.x;
            Norm21(key.m_up);

            s_ED_key21 base2, out;
            int f2 = Find(curId, 1);
            if (f2 != (int)0x80000001) {
                base2 = m_base;
                ED_KeySub(&base2, &key, &out);
                out.m_id = curId;
                *m_keys1[f2] = out;
            }
        }

        if (m_1a4 == 2)
            angCur = m_angCur;

        c_Vector3 r;
        r.x = m_cur.m_up.z * m_cur.m_dir.y - m_cur.m_up.y * m_cur.m_dir.z;
        r.y = m_cur.m_up.x * m_cur.m_dir.z - m_cur.m_up.z * m_cur.m_dir.x;
        r.z = m_cur.m_up.y * m_cur.m_dir.x - m_cur.m_up.x * m_cur.m_dir.y;
        Norm21(r);

        m_cur.m_dir = angCur.m_pos.Sub(m_cur.m_pos.x, m_cur.m_pos.y, m_cur.m_pos.z);
        m_cur.m_dir.Normalize();
        m_cur.m_up = r.Cross(m_cur.m_dir.x, m_cur.m_dir.y, m_cur.m_dir.z);
        m_cur.m_up.Normalize();
        SetB(&m_cur, 6);
    } else {
        GetAngA(&angBase);
        angBase.m_pos.Add(dv.x, dv.y, dv.z);
        SetAngA(&angBase, 2);

        s_ED_ang21 angCur;
        GetAngB(&angCur);
        angCur.m_pos.Add(dv.x, dv.y, dv.z);
        SetAngB(&angCur, 2);

        m_cur = m_cur;
        c_Vector3 r = m_cur.m_dir.Cross(m_cur.m_up.x, m_cur.m_up.y, m_cur.m_up.z);
        r.Normalize();
        m_cur.m_dir = angCur.m_pos.Sub(m_cur.m_pos.x, m_cur.m_pos.y, m_cur.m_pos.z);
        m_cur.m_dir.Normalize();
        m_cur.m_up = r.Cross(m_cur.m_dir.x, m_cur.m_dir.y, m_cur.m_dir.z);
        m_cur.m_up.Normalize();
        SetB(&m_cur, 4);
    }

    return 0;
}

// STUB: GAME 0x10027500 frame layout and inlined vector/key helpers
int c_ED_tracks::Func_10027500(s_ED_in109 *in)
{
    s_ED_key21 base0 = m_base;
    int curId = m_cur.m_id;
    c_Vector3 dv = CalcDragDelta21(in);

    if (in->m_10) {
        s_ED_key21 key, base;
        int f = Find(curId, 1);
        if (f != (int)0x80000001) {
            key = *m_keys1[f];
            base = m_base;
            ED_KeyAdd(&key, &base, &key);

            key.m_pos.x += dv.x;
            key.m_pos.y += dv.y;
            key.m_pos.z += dv.z;

            if (m_1a4 == 2) {
                s_ED_ang21 angCur = m_angCur;
                c_Vector3 r;
                r.x = key.m_up.z * key.m_dir.y - key.m_up.y * key.m_dir.z;
                r.y = key.m_dir.z * key.m_up.x - key.m_up.z * key.m_dir.x;
                r.z = key.m_up.y * key.m_dir.x - key.m_dir.y * key.m_up.x;
                Norm21(r);

                key.m_dir.x = angCur.m_pos.x - key.m_pos.x;
                key.m_dir.y = angCur.m_pos.y - key.m_pos.y;
                key.m_dir.z = angCur.m_pos.z - key.m_pos.z;
                Norm21(key.m_dir);

                key.m_up.x = key.m_dir.z * r.y - key.m_dir.y * r.z;
                key.m_up.y = r.z * key.m_dir.x - key.m_dir.z * r.x;
                key.m_up.z = key.m_dir.y * r.x - r.y * key.m_dir.x;
                Norm21(key.m_up);
            }

            s_ED_key21 base2, out;
            int f2 = Find(curId, 1);
            if (f2 != (int)0x80000001) {
                base2 = m_base;
                ED_KeySub(&base2, &key, &out);
                out.m_id = curId;
                *m_keys1[f2] = out;
            }

            unsigned int idx = 0;
            while (idx < Count(1)) {
                if (m_keys1[idx]->m_id == curId)
                    break;
                idx++;
            }
            if (idx >= Count(1))
                idx = 0x80000001;
            m_curve1.GetPos(idx, &key.m_pos, 5);
            key.m_pos.x += dv.x;
            key.m_pos.y += dv.y;
            key.m_pos.z += dv.z;
            m_curve1.SetPos(idx, &key.m_pos, 4);
        }

        unsigned int nSel = SendDlgItemMessageA(g_10224320, 0x495, 0x800c, 0, 0);
        int *selIds = 0;
        if (nSel) {
            selIds = (int *)operator new(nSel * 4);
            nSel = SendDlgItemMessageA(g_10224320, 0x495, 0x800c, (WPARAM)selIds, nSel);
        }
        for (unsigned int i = 0; i < nSel; i++) {
            int kid = selIds[i];
            if (kid == curId)
                continue;
            s_ED_key21 baseS;
            int fs = Find(kid, 1);
            if (fs == (int)0x80000001) {
                MessageBoxA(g_10224320, "e?", "", 0);
                continue;
            }
            key = *m_keys1[fs];
            baseS = m_base;
            ED_KeyAdd(&key, &baseS, &key);

            key.m_pos.x += dv.x;
            key.m_pos.y += dv.y;
            key.m_pos.z += dv.z;

            s_ED_key21 base2, out;
            int fs2 = Find(kid, 1);
            if (fs2 != (int)0x80000001) {
                base2 = m_base;
                ED_KeySub(&base2, &key, &out);
                out.m_id = kid;
                *m_keys1[fs2] = out;
            }

            unsigned int idx = 0;
            while (idx < Count(1)) {
                if (m_keys1[idx]->m_id == kid)
                    break;
                idx++;
            }
            if (idx >= Count(1))
                idx = 0x80000001;
            m_curve1.GetPos(idx, &key.m_pos, 5);
            key.m_pos.x += dv.x;
            key.m_pos.y += dv.y;
            key.m_pos.z += dv.z;
            m_curve1.SetPos(idx, &key.m_pos, 4);
        }
        if (nSel)
            operator delete(selIds);

        s_ED_key21 cur = m_cur;
        cur.m_pos.x += dv.x;
        cur.m_pos.y += dv.y;
        cur.m_pos.z += dv.z;
        if (m_1a4 == 2) {
            s_ED_ang21 angCur = m_angCur;
            c_Vector3 r;
            r.x = cur.m_up.z * cur.m_dir.y - cur.m_up.y * cur.m_dir.z;
            r.y = cur.m_up.x * cur.m_dir.z - cur.m_up.z * cur.m_dir.x;
            r.z = cur.m_up.y * cur.m_dir.x - cur.m_up.x * cur.m_dir.y;
            r.Normalize();

            cur.m_dir = angCur.m_pos.Sub(cur.m_pos.x, cur.m_pos.y, cur.m_pos.z);
            cur.m_dir.Normalize();
            cur.m_up = r.Cross(cur.m_dir.x, cur.m_dir.y, cur.m_dir.z);
            cur.m_up.Normalize();
        }
        SetB(&cur, 6);
    } else {
        base0 = m_base;
        base0.m_pos.Add(dv.x, dv.y, dv.z);
        SetA(&base0, 2);

        s_ED_key21 cur = m_cur;
        cur.m_pos.Add(dv.x, dv.y, dv.z);
        if (m_1a4 == 2) {
            s_ED_ang21 angCur;
            GetAngB(&angCur);
            c_Vector3 r = cur.m_dir.Cross(cur.m_up.x, cur.m_up.y, cur.m_up.z);
            r.Normalize();
            cur.m_dir = angCur.m_pos.Sub(cur.m_pos.x, cur.m_pos.y, cur.m_pos.z);
            cur.m_dir.Normalize();
            cur.m_up = r.Cross(cur.m_dir.x, cur.m_dir.y, cur.m_dir.z);
            cur.m_up.Normalize();
        }
        SetB(&cur, 6);
    }

    return 0;
}

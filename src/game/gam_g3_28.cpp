// Group 28 (TODO_4): ED_SoundEdDlgProc (9243 B + 270 B switch table piece).
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_ED_snd28 {
    unsigned int m_id;                              // +0x00
    char *m_file;                                   // +0x04
    float m_vol;                                    // +0x08
    float m_freq;                                   // +0x0c
    float m_pitch;                                  // +0x10
    int m_react;                                    // +0x14
    int m_loop;                                     // +0x18
    s_ED_snd28 *m_next;                             // +0x1c
    s_ED_snd28 *m_prev;                             // +0x20
    char *m_name;                                   // +0x24
    int m_lbIdx;                                    // +0x28
    int m_msLbIdx;                                  // +0x2c
};

struct s_ED_msnd28 {
    unsigned int m_id;                              // +0x00
    int m_nIds;                                     // +0x04
    unsigned int *m_ids;                            // +0x08
    s_ED_msnd28 *m_next;                            // +0x0c
    s_ED_msnd28 *m_prev;                            // +0x10
    char *m_name;                                   // +0x14
    int m_lbIdx;                                    // +0x18
};

struct s_SNDS_PlayerInit {
    unsigned int m_00;
    unsigned int m_04;
    void *m_08;
    unsigned int m_0c;
};

struct s_ED_sndSelArg28 {
    char *m_path;
    float m_freq;
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv28 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60
    virtual HINSTANCE GetInst();                    // +0x64
};

__declspec(dllimport) void COM_CreateDirectory(char *path);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void SNDS_DoTick();
__declspec(dllimport) int SNDS_Player_Create(s_SNDS_PlayerInit *init, int flags, unsigned long *outHandle);
__declspec(dllimport) int SNDS_Player_Destroy(unsigned long handle);
__declspec(dllimport) int SNDS_Player_RenderFrame(unsigned long handle);
__declspec(dllimport) int SNDS_PlaySound(unsigned long player, unsigned long sndId, void *user, unsigned long flag, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
__declspec(dllimport) int SNDS_UnloadSoundDatabase(unsigned long dbId);

int GAM_10093610(char *fname, s_ED_snd28 **list1, s_ED_msnd28 **list2); // 0x10093610
int GAM_LoadRes(char *name, s_ED_snd28 **la, s_ED_msnd28 **lb);         // 0x10093850
int GAM_FreeLists(s_ED_snd28 **a, s_ED_msnd28 **b);                     // 0x10093b40
int ED_ImportSounds(s_ED_snd28 *s, s_ED_msnd28 *m, char *name, unsigned long fl); // 0x10093c00
BOOL CALLBACK ED_SndSelProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);    // 0x10093eb0
int GAM_HitFilter(unsigned int flags, int *a, int *out, void *hi);      // 0x10094040
void GAM_GetLevelDir(char *s);                                          // 0x1012a060

extern unsigned int g_101fde04;
extern unsigned long g_101fde08;
extern char g_1021e8fc[];
extern s_ED_msnd28 *g_10250b40;
extern char g_10393a4c[256];
extern s_ED_snd28 *g_1054d994;
extern s_ED_snd28 *g_10551e54;
extern char g_106a27dc[256];
extern s_ED_msnd28 *g_106a2bec;
extern int g_106abbec;
extern int g_106abbf0;
extern int g_106abbf4;
extern int g_106abbf8;
extern c_GAM_drv28 *g_1077748c;
extern HANDLE g_1077774c;

static inline void RemoveSndFromMsnds28(unsigned int sndId)
{
    for (s_ED_msnd28 *m = g_10250b40; m; m = m->m_next) {
        int i;
        for (i = 0; i < m->m_nIds; i++) {
            if (m->m_ids[i] == sndId)
                break;
        }
        if (i < m->m_nIds) {
            if (m->m_nIds == 1) {
                if (m->m_ids) {
                    HeapFree(g_1077774c, 0, m->m_ids);
                    m->m_ids = 0;
                }
                m->m_nIds = 0;
            } else {
                unsigned int *ni = (unsigned int *)HeapAlloc(g_1077774c, 0, (m->m_nIds - 1) * 4);
                if (!ni) {
                    COM_message("ERROR: Out of memory.");
                } else {
                    int j;
                    for (j = 0; j < i; j++)
                        ni[j] = m->m_ids[j];
                    for (j = i + 1; j < m->m_nIds; j++)
                        ni[j - 1] = m->m_ids[j];
                    if (m->m_ids) {
                        HeapFree(g_1077774c, 0, m->m_ids);
                        m->m_ids = 0;
                    }
                    m->m_ids = ni;
                    m->m_nIds--;
                }
            }
        }
    }
}

static inline int AbsDiff28(int a, int b)
{
    int d = a - b;
    return (d < 0) ? -d : d;
}

// STUB: GAME 0x10094080 frame 0x168 vs 0x130 and WM_COMMAND switch register choice
BOOL CALLBACK ED_SoundEdDlgProc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    char buf[256];

    switch (m) {
    case WM_NOTIFY:
        {
            NMHDR *nm = (NMHDR *)lp;
            if (nm->code == NM_RELEASEDCAPTURE || nm->code == NM_CUSTOMDRAW) {
                if (nm->idFrom == 0x444) {
                    if (g_10551e54) {
                        int pos = SendDlgItemMessageA(w, 0x444, TBM_GETPOS, 0, 0);
                        g_10551e54->m_vol = (float)pos;
                        sprintf(buf, "%.2f", (double)g_10551e54->m_vol);
                        SetDlgItemTextA(w, 0x463, buf);
                    }
                } else if (nm->idFrom == 0x4d9) {
                    if (g_10551e54) {
                        int pos = SendDlgItemMessageA(w, 0x4d9, TBM_GETPOS, 0, 0);
                        g_10551e54->m_pitch = (float)pos;
                        sprintf(buf, "%.2f", (double)g_10551e54->m_pitch);
                        SetDlgItemTextA(w, 0x464, buf);
                    }
                }
            }
        }
        return 0;

    case WM_DESTROY:
        GAM_FreeLists(&g_1054d994, &g_10250b40);
        if (g_101fde04 != (unsigned int)-1)
            KillTimer(w, g_101fde04);
        if (g_101fde08 != (unsigned long)-1)
            SNDS_Player_Destroy(g_101fde08);
        return 1;

    case WM_INITDIALOG:
        {
            GAM_GetLevelDir(g_10393a4c);
            strcat(g_10393a4c, "\\data\\");
            strcat(g_10393a4c, (char *)lp);
            strcat(g_10393a4c, "\\snd");
            COM_CreateDirectory(g_10393a4c);

            strcpy(g_106a27dc, g_10393a4c);
            strcat(g_106a27dc, "\\snd.dat");

            FILE *f = fopen(g_106a27dc, "rb");
            if (!f) {
                g_1054d994 = 0;
                g_10250b40 = 0;
                if (GAM_10093610(g_106a27dc, &g_1054d994, &g_10250b40) != 1) {
                    COM_message("Cannot create 'snd.dat' file.");
                    EndDialog(w, 0);
                    return 1;
                }
            } else {
                fclose(f);
            }

            if (GAM_LoadRes(g_106a27dc, &g_1054d994, &g_10250b40) != 1) {
                COM_message("Cannot read 'snd.dat' file.");
                EndDialog(w, 0);
                return 1;
            }

            for (s_ED_snd28 *s = g_1054d994; s; s = s->m_next) {
                s->m_lbIdx = SendDlgItemMessageA(w, 0x4dc, LB_ADDSTRING, 0, (LPARAM)s->m_name);
                for (s_ED_snd28 *p = s->m_prev; p; p = p->m_prev) {
                    if (p->m_lbIdx >= s->m_lbIdx)
                        p->m_lbIdx++;
                }
                if (!s->m_loop) {
                    s->m_msLbIdx = SendDlgItemMessageA(w, 0x40e, LB_ADDSTRING, 0, (LPARAM)s->m_name);
                    for (s_ED_snd28 *p = s->m_prev; p; p = p->m_prev) {
                        if (!p->m_loop && p->m_msLbIdx >= s->m_msLbIdx)
                            p->m_msLbIdx++;
                    }
                }
            }

            SendDlgItemMessageA(w, 0x3f3, CB_ADDSTRING, 0, (LPARAM)"No reaction");
            SendDlgItemMessageA(w, 0x3f3, CB_ADDSTRING, 0, (LPARAM)"Light volume degradation");
            SendDlgItemMessageA(w, 0x3f3, CB_ADDSTRING, 0, (LPARAM)"Massive volume degradation");
            SendDlgItemMessageA(w, 0x3f3, CB_ADDSTRING, 0, (LPARAM)"Peace only (can't be looped)");
            SendDlgItemMessageA(w, 0x3f3, CB_ADDSTRING, 0, (LPARAM)"Fight only (can't be looped)");

            SendDlgItemMessageA(w, 0x444, TBM_SETRANGE, 1, MAKELONG(1, 100));
            SendDlgItemMessageA(w, 0x4d9, TBM_SETRANGE, 1, MAKELONG(0, 150));

            g_10551e54 = 0;
            SendDlgItemMessageA(w, 0x4dc, LB_SETCURSEL, 0, 0);
            SendMessageA(w, WM_COMMAND, 0x4dc, 0);

            for (s_ED_msnd28 *ms = g_10250b40; ms; ms = ms->m_next) {
                ms->m_lbIdx = SendDlgItemMessageA(w, 0x409, LB_ADDSTRING, 0, (LPARAM)ms->m_name);
                for (s_ED_msnd28 *p = ms->m_prev; p; p = p->m_prev) {
                    if (p->m_lbIdx >= ms->m_lbIdx)
                        p->m_lbIdx++;
                }
            }

            g_106a2bec = 0;
            SendDlgItemMessageA(w, 0x409, LB_SETCURSEL, 0, 0);
            SendMessageA(w, WM_COMMAND, 0x409, 0);

            s_SNDS_PlayerInit pi;
            pi.m_00 = 4;
            pi.m_04 = 0x80000000;
            pi.m_08 = (void *)GAM_HitFilter;
            pi.m_0c = 0;
            if (!SNDS_Player_Create(&pi, 0, &g_101fde08)) {
                COM_message("SND Editor error: SNDS_Player_Create() - FAILED!");
                g_101fde08 = (unsigned long)-1;
            }
            if (!SetTimer(w, g_101fde04, 100, 0)) {
                g_101fde04 = (unsigned int)-1;
                COM_message(g_1021e8fc);
                return 0;
            }
        }
        return 1;

    case WM_TIMER:
        if (g_101fde04 != (unsigned int)-1) {
            SNDS_DoTick();
            SNDS_Player_RenderFrame(g_101fde08);
            if (g_106abbf4 == 1) {
                SetDlgItemTextA(w, 0x40c, "Play");
                g_106abbf4 = 0;
                g_106abbec = 0;
                SNDS_UnloadSoundDatabase(5);
            }
            if (g_106abbf8 == 1) {
                SetDlgItemTextA(w, 0x40d, "Play");
                g_106abbf8 = 0;
                g_106abbf0 = 0;
                SNDS_UnloadSoundDatabase(6);
            }
        }
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            {
                int incomplete = 0;
                for (s_ED_snd28 *s = g_1054d994; s; s = s->m_next) {
                    if (!s->m_file) {
                        incomplete = 1;
                        break;
                    }
                }
                if (!incomplete) {
                    for (s_ED_msnd28 *ms = g_10250b40; ms; ms = ms->m_next) {
                        if ((unsigned int)ms->m_nIds < 1) {
                            incomplete = 1;
                            break;
                        }
                    }
                }
                if (incomplete) {
                    if (MessageBoxA(w,
                        "There is any single sound without 'File' specified or\n"
                        "there is any multisound without any 'Sound' specified.\n"
                        "This sound will not be saved and therefore loosed.\n\n"
                        "Save anyway?",
                        "ERROR", MB_YESNO | MB_ICONQUESTION) == IDNO) {
                        return 0;
                    }
                }
                if (GAM_10093610(g_106a27dc, &g_1054d994, &g_10250b40) != 1)
                    COM_message("ERROR: Cannot write changes to 'snd.dat' file.");
                EndDialog(w, 1);
            }
            break;

        case IDCANCEL:
            EndDialog(w, 0);
            break;

        case IDABORT:
            if (g_10551e54) {
                s_ED_sndSelArg28 arg;
                arg.m_path = buf;
                strcpy(buf, g_10393a4c);
                if (DialogBoxParamA(g_1077748c->GetInst(), (LPCSTR)0xd0, g_1077748c->GetWnd(), ED_SndSelProc, (LPARAM)&arg) == 1) {
                    if (!g_10551e54->m_file || _stricmp(arg.m_path, g_10551e54->m_file) != 0) {
                        if (g_10551e54->m_file) {
                            HeapFree(g_1077774c, 0, g_10551e54->m_file);
                            g_10551e54->m_file = 0;
                        }
                        g_10551e54->m_file = (char *)HeapAlloc(g_1077774c, 0, strlen(arg.m_path) + 1);
                        if (!g_10551e54->m_file) {
                            COM_message("ERROR: Out of memory.");
                            return 0;
                        }
                        strcpy(g_10551e54->m_file, arg.m_path);
                        SetWindowTextA(GetDlgItem(w, 0x462), g_10551e54->m_file);
                    }
                    if (g_10551e54->m_freq != arg.m_freq)
                        g_10551e54->m_freq = arg.m_freq;
                }
            }
            break;

        case 0x3f3:
            if (g_10551e54 && HIWORD(wp) == CBN_SELCHANGE) {
                g_10551e54->m_react = SendDlgItemMessageA(w, 0x3f3, CB_GETCURSEL, 0, 0);
                if (g_10551e54->m_react == -1) {
                    g_10551e54->m_react = 0;
                    SendDlgItemMessageA(w, 0x3f3, CB_SETCURSEL, 0, 0);
                }
                if ((unsigned int)g_10551e54->m_react > 2 && g_10551e54->m_loop == 1) {
                    g_10551e54->m_loop = 0;
                    CheckDlgButton(w, 0x419, g_10551e54->m_loop);
                }
            }
            break;

        case 0x3f9:
            if (g_106a2bec) {
                SendDlgItemMessageA(w, 0x40e, LB_SETSEL, 0, (LPARAM)-1);
                if (g_106a2bec->m_ids) {
                    HeapFree(g_1077774c, 0, g_106a2bec->m_ids);
                    g_106a2bec->m_ids = 0;
                }
                g_106a2bec->m_nIds = 0;
            }
            break;

        case 0x408:
            if (g_10551e54) {
                int oldIdx = g_10551e54->m_lbIdx;
                SendDlgItemMessageA(w, 0x4dc, LB_DELETESTRING, oldIdx, 0);
                for (s_ED_snd28 *s = g_1054d994; s; s = s->m_next) {
                    if (s != g_10551e54 && s->m_lbIdx >= g_10551e54->m_lbIdx)
                        s->m_lbIdx--;
                }
                if (!g_10551e54->m_loop) {
                    SendDlgItemMessageA(w, 0x40e, LB_DELETESTRING, g_10551e54->m_msLbIdx, 0);
                    for (s_ED_snd28 *s = g_1054d994; s; s = s->m_next) {
                        if (s != g_10551e54 && !s->m_loop && s->m_msLbIdx >= g_10551e54->m_msLbIdx)
                            s->m_msLbIdx--;
                    }
                    g_10551e54->m_msLbIdx = -1;
                    RemoveSndFromMsnds28(g_10551e54->m_id);
                }
                if (g_10551e54->m_next)
                    g_10551e54->m_next->m_prev = g_10551e54->m_prev;
                if (g_10551e54->m_prev)
                    g_10551e54->m_prev->m_next = g_10551e54->m_next;
                else
                    g_1054d994 = g_10551e54->m_next;
                if (g_10551e54->m_file) {
                    HeapFree(g_1077774c, 0, g_10551e54->m_file);
                    g_10551e54->m_file = 0;
                }
                if (g_10551e54->m_name) {
                    HeapFree(g_1077774c, 0, g_10551e54->m_name);
                    g_10551e54->m_name = 0;
                }
                if (g_10551e54)
                    HeapFree(g_1077774c, 0, g_10551e54);

                g_10551e54 = g_1054d994;
                if (g_10551e54) {
                    for (s_ED_snd28 *s = g_10551e54->m_next; s; s = s->m_next) {
                        if (AbsDiff28(s->m_lbIdx, oldIdx) < AbsDiff28(g_10551e54->m_lbIdx, oldIdx))
                            g_10551e54 = s;
                    }
                    SendDlgItemMessageA(w, 0x4dc, LB_SETCURSEL, g_10551e54->m_lbIdx, 0);
                    g_10551e54 = 0;
                }
                SendMessageA(w, WM_COMMAND, 0x4dc, 0);
            }
            break;

        case 0x409:
            {
                int sel = SendDlgItemMessageA(w, 0x409, LB_GETCURSEL, 0, 0);
                s_ED_msnd28 *ms = g_10250b40;
                if (!ms) {
                    SetWindowTextA(GetDlgItem(w, 0x469), g_1021e8fc);
                    SendDlgItemMessageA(w, 0x40e, LB_SETSEL, 0, (LPARAM)-1);
                    return 0;
                }
                while (ms && ms->m_lbIdx != sel)
                    ms = ms->m_next;
                if (!ms || ms == g_106a2bec)
                    return 0;
                g_106a2bec = ms;
                SetWindowTextA(GetDlgItem(w, 0x469), ms->m_name);
                SendDlgItemMessageA(w, 0x40e, LB_SETSEL, 0, (LPARAM)-1);
                for (int i = 0; i < ms->m_nIds; i++) {
                    s_ED_snd28 *s = g_1054d994;
                    while (s && s->m_id != ms->m_ids[i])
                        s = s->m_next;
                    SendDlgItemMessageA(w, 0x40e, LB_SETSEL, 1, s->m_msLbIdx);
                }
            }
            break;

        case 0x40b:
            if (g_106a2bec) {
                int oldIdx = g_106a2bec->m_lbIdx;
                SendDlgItemMessageA(w, 0x409, LB_DELETESTRING, oldIdx, 0);
                for (s_ED_msnd28 *ms = g_10250b40; ms; ms = ms->m_next) {
                    if (ms != g_106a2bec && ms->m_lbIdx >= g_106a2bec->m_lbIdx)
                        ms->m_lbIdx--;
                }
                if (g_106a2bec->m_next)
                    g_106a2bec->m_next->m_prev = g_106a2bec->m_prev;
                if (g_106a2bec->m_prev)
                    g_106a2bec->m_prev->m_next = g_106a2bec->m_next;
                else
                    g_10250b40 = g_106a2bec->m_next;
                if (g_106a2bec->m_ids) {
                    HeapFree(g_1077774c, 0, g_106a2bec->m_ids);
                    g_106a2bec->m_ids = 0;
                }
                if (g_106a2bec->m_name) {
                    HeapFree(g_1077774c, 0, g_106a2bec->m_name);
                    g_106a2bec->m_name = 0;
                }
                if (g_106a2bec)
                    HeapFree(g_1077774c, 0, g_106a2bec);

                g_106a2bec = g_10250b40;
                if (g_106a2bec) {
                    for (s_ED_msnd28 *ms = g_106a2bec->m_next; ms; ms = ms->m_next) {
                        if (AbsDiff28(ms->m_lbIdx, oldIdx) < AbsDiff28(g_106a2bec->m_lbIdx, oldIdx))
                            g_106a2bec = ms;
                    }
                    SendDlgItemMessageA(w, 0x409, LB_SETCURSEL, g_106a2bec->m_lbIdx, 0);
                    g_106a2bec = 0;
                }
                SendMessageA(w, WM_COMMAND, 0x409, 0);
            }
            break;

        case 0x40c:
            if (g_101fde04 != (unsigned int)-1 && g_10551e54) {
                if (g_106abbec == 1) {
                    g_106abbec = 0;
                    return 0;
                }
                s_ED_snd28 tmp = *g_10551e54;
                tmp.m_next = 0;
                tmp.m_prev = 0;
                if (!ED_ImportSounds(&tmp, 0, g_10393a4c, 5)) {
                    COM_message(g_1021e8fc);
                    return 0;
                }
                if (!SNDS_PlaySound(g_101fde08, tmp.m_id, &g_106abbec, (unsigned long)&g_106abbf4, 0, 0xffff, 0, 0)) {
                    COM_message(g_1021e8fc);
                    return 0;
                }
                SetDlgItemTextA(w, 0x40c, "Stop");
                g_106abbec = 1;
            }
            break;

        case 0x40d:
            if (g_101fde04 != (unsigned int)-1 && g_106a2bec) {
                if (g_106abbf0 == 1) {
                    g_106abbf0 = 0;
                    return 0;
                }
                s_ED_msnd28 tmp = *g_106a2bec;
                tmp.m_next = 0;
                tmp.m_prev = 0;
                if (!ED_ImportSounds(g_1054d994, &tmp, g_10393a4c, 6)) {
                    COM_message(g_1021e8fc);
                    return 0;
                }
                if (!SNDS_PlaySound(g_101fde08, tmp.m_id, &g_106abbf0, (unsigned long)&g_106abbf8, 0, 0xffff, 0, 0)) {
                    COM_message(g_1021e8fc);
                    return 0;
                }
                SetDlgItemTextA(w, 0x40d, "Stop");
                g_106abbf0 = 1;
            }
            break;

        case 0x40e:
            if (g_106a2bec && HIWORD(wp) == LBN_SELCHANGE) {
                int caret = SendDlgItemMessageA(w, 0x40e, LB_GETCARETINDEX, 0, 0);
                int isSel = SendDlgItemMessageA(w, 0x40e, LB_GETSEL, caret, 0);
                s_ED_snd28 *s = g_1054d994;
                while (s && (s->m_loop || s->m_msLbIdx != caret))
                    s = s->m_next;
                int i;
                for (i = 0; i < g_106a2bec->m_nIds; i++) {
                    if (g_106a2bec->m_ids[i] == s->m_id)
                        break;
                }
                if (i < g_106a2bec->m_nIds) {
                    if (!isSel) {
                        if (g_106a2bec->m_nIds == 1) {
                            if (g_106a2bec->m_ids) {
                                HeapFree(g_1077774c, 0, g_106a2bec->m_ids);
                                g_106a2bec->m_ids = 0;
                            }
                            g_106a2bec->m_nIds = 0;
                        } else {
                            unsigned int *ni = (unsigned int *)HeapAlloc(g_1077774c, 0, (g_106a2bec->m_nIds - 1) * 4);
                            if (!ni) {
                                COM_message("ERROR: Out of memory.");
                                return 0;
                            }
                            int j;
                            for (j = 0; j < i; j++)
                                ni[j] = g_106a2bec->m_ids[j];
                            for (j = i + 1; j < g_106a2bec->m_nIds; j++)
                                ni[j - 1] = g_106a2bec->m_ids[j];
                            if (g_106a2bec->m_ids) {
                                HeapFree(g_1077774c, 0, g_106a2bec->m_ids);
                                g_106a2bec->m_ids = 0;
                            }
                            g_106a2bec->m_ids = ni;
                            g_106a2bec->m_nIds--;
                        }
                    }
                } else if (isSel) {
                    if (g_106a2bec->m_nIds == 0) {
                        g_106a2bec->m_ids = (unsigned int *)HeapAlloc(g_1077774c, 0, 4);
                        g_106a2bec->m_ids[0] = s->m_id;
                        g_106a2bec->m_nIds = 1;
                    } else {
                        unsigned int *ni = (unsigned int *)HeapAlloc(g_1077774c, 0, (g_106a2bec->m_nIds + 1) * 4);
                        if (!ni) {
                            COM_message("ERROR: Out of memory.");
                            return 0;
                        }
                        int j;
                        for (j = 0; j < g_106a2bec->m_nIds; j++)
                            ni[j] = g_106a2bec->m_ids[j];
                        ni[j] = s->m_id;
                        if (g_106a2bec->m_ids) {
                            HeapFree(g_1077774c, 0, g_106a2bec->m_ids);
                            g_106a2bec->m_ids = 0;
                        }
                        g_106a2bec->m_ids = ni;
                        g_106a2bec->m_nIds++;
                    }
                }
            }
            break;

        case 0x40f:
            if (g_106a2bec) {
                for (s_ED_snd28 *s = g_1054d994; s; s = s->m_next) {
                    if (s->m_loop)
                        continue;
                    int i;
                    for (i = 0; i < g_106a2bec->m_nIds; i++) {
                        if (g_106a2bec->m_ids[i] == s->m_id)
                            break;
                    }
                    if (i == g_106a2bec->m_nIds) {
                        if (g_106a2bec->m_nIds == 0) {
                            g_106a2bec->m_ids = (unsigned int *)HeapAlloc(g_1077774c, 0, 4);
                            g_106a2bec->m_ids[0] = s->m_id;
                            g_106a2bec->m_nIds = 1;
                        } else {
                            unsigned int *ni = (unsigned int *)HeapAlloc(g_1077774c, 0, (g_106a2bec->m_nIds + 1) * 4);
                            if (!ni) {
                                COM_message("ERROR: Out of memory.");
                                return 0;
                            }
                            int j;
                            for (j = 0; j < g_106a2bec->m_nIds; j++)
                                ni[j] = g_106a2bec->m_ids[j];
                            ni[j] = s->m_id;
                            if (g_106a2bec->m_ids) {
                                HeapFree(g_1077774c, 0, g_106a2bec->m_ids);
                                g_106a2bec->m_ids = 0;
                            }
                            g_106a2bec->m_ids = ni;
                            g_106a2bec->m_nIds++;
                        }
                        SendDlgItemMessageA(w, 0x40e, LB_SETSEL, 1, s->m_msLbIdx);
                    }
                }
            }
            break;

        case 0x410:
            {
                s_ED_snd28 *ns = (s_ED_snd28 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_snd28));
                if (!ns) {
                    COM_message("ERROR: Out of memory.");
                    return 0;
                }
                ns->m_id = 0x2328;
                s_ED_snd28 *s;
                for (s = g_1054d994; s; s = s->m_next) {
                    if (s->m_id >= ns->m_id)
                        ns->m_id = s->m_id + 1;
                }
                if (ns->m_id >= 0x2710) {
                    HeapFree(g_1077774c, 0, ns);
                    COM_message("ERROR: Out of sound IDs.");
                    return 0;
                }
                ns->m_file = 0;
                ns->m_vol = 50.0f;
                ns->m_freq = 22050.0f;
                ns->m_pitch = 100.0f;
                ns->m_react = 0;
                ns->m_loop = 0;
                ns->m_name = (char *)HeapAlloc(g_1077774c, 0, strlen("newsoundname") + 1);
                if (!ns->m_name) {
                    if (ns->m_file) {
                        HeapFree(g_1077774c, 0, ns->m_file);
                        ns->m_file = 0;
                    }
                    HeapFree(g_1077774c, 0, ns);
                    COM_message("ERROR: Out of memory.");
                    return 0;
                }
                strcpy(ns->m_name, "newsoundname");
                ns->m_lbIdx = SendDlgItemMessageA(w, 0x4dc, LB_ADDSTRING, 0, (LPARAM)ns->m_name);
                for (s = g_1054d994; s; s = s->m_next) {
                    if (s->m_lbIdx >= ns->m_lbIdx)
                        s->m_lbIdx++;
                }
                ns->m_next = g_1054d994;
                ns->m_prev = 0;
                if (g_1054d994)
                    g_1054d994->m_prev = ns;
                g_1054d994 = ns;
                SendDlgItemMessageA(w, 0x4dc, LB_SETCURSEL, ns->m_lbIdx, 0);
                SendMessageA(w, WM_COMMAND, 0x4dc, 0);
                g_10551e54->m_msLbIdx = SendDlgItemMessageA(w, 0x40e, LB_ADDSTRING, 0, (LPARAM)g_10551e54->m_name);
                for (s = g_1054d994; s; s = s->m_next) {
                    if (s != g_10551e54 && !s->m_loop && s->m_msLbIdx >= g_10551e54->m_msLbIdx)
                        s->m_msLbIdx++;
                }
            }
            break;

        case 0x411:
            {
                s_ED_msnd28 *nm = (s_ED_msnd28 *)HeapAlloc(g_1077774c, 0, sizeof(s_ED_msnd28));
                if (!nm) {
                    COM_message("ERROR: Out of memory.");
                    return 0;
                }
                nm->m_id = 0x2710;
                s_ED_msnd28 *ms;
                for (ms = g_10250b40; ms; ms = ms->m_next) {
                    if (ms->m_id >= nm->m_id)
                        nm->m_id = ms->m_id + 1;
                }
                if (nm->m_id >= 0x2af8) {
                    HeapFree(g_1077774c, 0, nm);
                    COM_message("ERROR: Out of multi sound IDs.");
                    return 0;
                }
                nm->m_nIds = 0;
                nm->m_ids = 0;
                nm->m_name = (char *)HeapAlloc(g_1077774c, 0, strlen("newsoundname") + 1);
                if (!nm->m_name) {
                    HeapFree(g_1077774c, 0, nm);
                    COM_message("ERROR: Out of memory.");
                    return 0;
                }
                strcpy(nm->m_name, "newsoundname");
                nm->m_lbIdx = SendDlgItemMessageA(w, 0x409, LB_ADDSTRING, 0, (LPARAM)nm->m_name);
                for (ms = g_10250b40; ms; ms = ms->m_next) {
                    if (ms->m_lbIdx >= nm->m_lbIdx)
                        ms->m_lbIdx++;
                }
                nm->m_next = g_10250b40;
                nm->m_prev = 0;
                if (g_10250b40)
                    g_10250b40->m_prev = nm;
                g_10250b40 = nm;
                SendDlgItemMessageA(w, 0x409, LB_SETCURSEL, nm->m_lbIdx, 0);
                SendMessageA(w, WM_COMMAND, 0x409, 0);
            }
            break;

        case 0x412:
            if (g_106a2bec) {
                for (s_ED_snd28 *s = g_1054d994; s; s = s->m_next) {
                    if (s->m_loop)
                        continue;
                    int i;
                    for (i = 0; i < g_106a2bec->m_nIds; i++) {
                        if (g_106a2bec->m_ids[i] == s->m_id)
                            break;
                    }
                    if (i == g_106a2bec->m_nIds) {
                        if (g_106a2bec->m_nIds == 0) {
                            g_106a2bec->m_ids = (unsigned int *)HeapAlloc(g_1077774c, 0, 4);
                            g_106a2bec->m_ids[0] = s->m_id;
                            g_106a2bec->m_nIds = 1;
                        } else {
                            unsigned int *ni = (unsigned int *)HeapAlloc(g_1077774c, 0, (g_106a2bec->m_nIds + 1) * 4);
                            if (!ni) {
                                COM_message("ERROR: Out of memory.");
                                return 0;
                            }
                            int j;
                            for (j = 0; j < g_106a2bec->m_nIds; j++)
                                ni[j] = g_106a2bec->m_ids[j];
                            ni[j] = s->m_id;
                            if (g_106a2bec->m_ids) {
                                HeapFree(g_1077774c, 0, g_106a2bec->m_ids);
                                g_106a2bec->m_ids = 0;
                            }
                            g_106a2bec->m_ids = ni;
                            g_106a2bec->m_nIds++;
                        }
                        SendDlgItemMessageA(w, 0x40e, LB_SETSEL, 1, s->m_msLbIdx);
                    } else {
                        if (g_106a2bec->m_nIds == 1) {
                            if (g_106a2bec->m_ids) {
                                HeapFree(g_1077774c, 0, g_106a2bec->m_ids);
                                g_106a2bec->m_ids = 0;
                            }
                            g_106a2bec->m_nIds = 0;
                        } else {
                            unsigned int *ni = (unsigned int *)HeapAlloc(g_1077774c, 0, (g_106a2bec->m_nIds - 1) * 4);
                            if (!ni) {
                                COM_message("ERROR: Out of memory.");
                                return 0;
                            }
                            int j;
                            for (j = 0; j < i; j++)
                                ni[j] = g_106a2bec->m_ids[j];
                            for (j = i + 1; j < g_106a2bec->m_nIds; j++)
                                ni[j - 1] = g_106a2bec->m_ids[j];
                            if (g_106a2bec->m_ids) {
                                HeapFree(g_1077774c, 0, g_106a2bec->m_ids);
                                g_106a2bec->m_ids = 0;
                            }
                            g_106a2bec->m_ids = ni;
                            g_106a2bec->m_nIds--;
                        }
                        SendDlgItemMessageA(w, 0x40e, LB_SETSEL, 0, s->m_msLbIdx);
                    }
                }
            }
            break;

        case 0x419:
            if (g_10551e54) {
                g_10551e54->m_loop = !g_10551e54->m_loop;
                if (g_10551e54->m_loop == 1) {
                    if ((unsigned int)g_10551e54->m_react > 2) {
                        g_10551e54->m_react = 0;
                        SendDlgItemMessageA(w, 0x3f3, CB_SETCURSEL, g_10551e54->m_react, 0);
                    }
                    SendDlgItemMessageA(w, 0x40e, LB_DELETESTRING, g_10551e54->m_msLbIdx, 0);
                    for (s_ED_snd28 *s = g_1054d994; s; s = s->m_next) {
                        if (s != g_10551e54 && !s->m_loop && s->m_msLbIdx >= g_10551e54->m_msLbIdx)
                            s->m_msLbIdx--;
                    }
                    g_10551e54->m_msLbIdx = -1;
                    RemoveSndFromMsnds28(g_10551e54->m_id);
                } else {
                    g_10551e54->m_msLbIdx = SendDlgItemMessageA(w, 0x40e, LB_ADDSTRING, 0, (LPARAM)g_10551e54->m_name);
                    for (s_ED_snd28 *s = g_1054d994; s; s = s->m_next) {
                        if (s != g_10551e54 && !s->m_loop && s->m_msLbIdx >= g_10551e54->m_msLbIdx)
                            s->m_msLbIdx++;
                    }
                }
            }
            break;

        case 0x41c:
            if (g_10551e54) {
                GetDlgItemTextA(w, 0x41c, buf, 0xff);
                if (_stricmp(buf, g_10551e54->m_name) != 0) {
                    if (g_10551e54->m_name) {
                        HeapFree(g_1077774c, 0, g_10551e54->m_name);
                        g_10551e54->m_name = 0;
                    }
                    g_10551e54->m_name = (char *)HeapAlloc(g_1077774c, 0, strlen(buf) + 1);
                    if (!g_10551e54->m_name) {
                        COM_message("ERROR: Out of memory.");
                        return 0;
                    }
                    strcpy(g_10551e54->m_name, buf);
                    SendDlgItemMessageA(w, 0x4dc, LB_DELETESTRING, g_10551e54->m_lbIdx, 0);
                    for (s_ED_snd28 *s = g_1054d994; s; s = s->m_next) {
                        if (s != g_10551e54 && s->m_lbIdx >= g_10551e54->m_lbIdx)
                            s->m_lbIdx--;
                    }
                    g_10551e54->m_lbIdx = SendDlgItemMessageA(w, 0x4dc, LB_ADDSTRING, 0, (LPARAM)g_10551e54->m_name);
                    for (s_ED_snd28 *s2 = g_1054d994; s2; s2 = s2->m_next) {
                        if (s2 != g_10551e54 && s2->m_lbIdx >= g_10551e54->m_lbIdx)
                            s2->m_lbIdx++;
                    }
                    if (!g_10551e54->m_loop) {
                        int wasSel = SendDlgItemMessageA(w, 0x40e, LB_GETSEL, g_10551e54->m_msLbIdx, 0);
                        SendDlgItemMessageA(w, 0x40e, LB_DELETESTRING, g_10551e54->m_msLbIdx, 0);
                        for (s_ED_snd28 *s3 = g_1054d994; s3; s3 = s3->m_next) {
                            if (s3 != g_10551e54 && !s3->m_loop && s3->m_msLbIdx >= g_10551e54->m_msLbIdx)
                                s3->m_msLbIdx--;
                        }
                        g_10551e54->m_msLbIdx = SendDlgItemMessageA(w, 0x40e, LB_ADDSTRING, 0, (LPARAM)g_10551e54->m_name);
                        SendDlgItemMessageA(w, 0x40e, LB_SETSEL, wasSel != 0, g_10551e54->m_msLbIdx);
                        for (s_ED_snd28 *s4 = g_1054d994; s4; s4 = s4->m_next) {
                            if (s4 != g_10551e54 && !s4->m_loop && s4->m_msLbIdx >= g_10551e54->m_msLbIdx)
                                s4->m_msLbIdx++;
                        }
                    }
                }
            }
            break;

        case 0x463:
            if (g_10551e54 && HIWORD(wp) == EN_CHANGE) {
                GetDlgItemTextA(w, 0x463, buf, 0xff);
                g_10551e54->m_vol = (float)atof(buf);
                if (g_10551e54->m_vol < 1.0f) {
                    g_10551e54->m_vol = 1.0f;
                    SetDlgItemTextA(w, 0x463, "1.00");
                } else if (g_10551e54->m_vol > 100.0f) {
                    g_10551e54->m_vol = 100.0f;
                    SetDlgItemTextA(w, 0x463, "100.00");
                }
                SendDlgItemMessageA(w, 0x444, TBM_SETPOS, 1, (int)g_10551e54->m_vol);
            }
            break;

        case 0x464:
            if (g_10551e54) {
                GetDlgItemTextA(w, 0x464, buf, 0xff);
                g_10551e54->m_pitch = (float)atof(buf);
                if (g_10551e54->m_pitch < 0.0f) {
                    g_10551e54->m_pitch = 0.0f;
                    SetDlgItemTextA(w, 0x464, "0.00");
                } else if (g_10551e54->m_pitch > 150.0f) {
                    g_10551e54->m_pitch = 150.0f;
                    SetDlgItemTextA(w, 0x464, "150.00");
                }
                SendDlgItemMessageA(w, 0x4d9, TBM_SETPOS, 1, (int)g_10551e54->m_pitch);
            }
            break;

        case 0x469:
            if (g_106a2bec) {
                GetDlgItemTextA(w, 0x469, buf, 0xff);
                if (_stricmp(buf, g_106a2bec->m_name) != 0) {
                    if (g_106a2bec->m_name) {
                        HeapFree(g_1077774c, 0, g_106a2bec->m_name);
                        g_106a2bec->m_name = 0;
                    }
                    g_106a2bec->m_name = (char *)HeapAlloc(g_1077774c, 0, strlen(buf) + 1);
                    if (!g_106a2bec->m_name) {
                        COM_message("ERROR: Out of memory.");
                        return 0;
                    }
                    strcpy(g_106a2bec->m_name, buf);
                    SendDlgItemMessageA(w, 0x409, LB_DELETESTRING, g_106a2bec->m_lbIdx, 0);
                    for (s_ED_msnd28 *ms = g_10250b40; ms; ms = ms->m_next) {
                        if (ms != g_106a2bec && ms->m_lbIdx >= g_106a2bec->m_lbIdx)
                            ms->m_lbIdx--;
                    }
                    g_106a2bec->m_lbIdx = SendDlgItemMessageA(w, 0x409, LB_ADDSTRING, 0, (LPARAM)g_106a2bec->m_name);
                    for (s_ED_msnd28 *ms2 = g_10250b40; ms2; ms2 = ms2->m_next) {
                        if (ms2 != g_106a2bec && ms2->m_lbIdx >= g_106a2bec->m_lbIdx)
                            ms2->m_lbIdx++;
                    }
                }
            }
            break;

        case 0x4dc:
            {
                int sel = SendDlgItemMessageA(w, 0x4dc, LB_GETCURSEL, 0, 0);
                s_ED_snd28 *s = g_1054d994;
                if (!s) {
                    SetWindowTextA(GetDlgItem(w, 0x41c), g_1021e8fc);
                    SetWindowTextA(GetDlgItem(w, 0x462), g_1021e8fc);
                    SetWindowTextA(GetDlgItem(w, 0x463), g_1021e8fc);
                    SetWindowTextA(GetDlgItem(w, 0x464), g_1021e8fc);
                    SendDlgItemMessageA(w, 0x3f3, CB_SETCURSEL, (WPARAM)-1, 0);
                    CheckDlgButton(w, 0x419, 0);
                    return 0;
                }
                while (s && s->m_lbIdx != sel)
                    s = s->m_next;
                if (!s || s == g_10551e54)
                    return 0;
                g_10551e54 = s;
                SetWindowTextA(GetDlgItem(w, 0x41c), s->m_name);
                SetWindowTextA(GetDlgItem(w, 0x462), g_10551e54->m_file);
                sprintf(buf, "%.2f", (double)g_10551e54->m_vol);
                SetWindowTextA(GetDlgItem(w, 0x463), buf);
                SendDlgItemMessageA(w, 0x444, TBM_SETPOS, 1, (int)g_10551e54->m_vol);
                sprintf(buf, "%.2f", (double)g_10551e54->m_pitch);
                SetWindowTextA(GetDlgItem(w, 0x464), buf);
                SendDlgItemMessageA(w, 0x4d9, TBM_SETPOS, 1, (int)g_10551e54->m_pitch);
                SendDlgItemMessageA(w, 0x3f3, CB_SETCURSEL, g_10551e54->m_react, 0);
                CheckDlgButton(w, 0x419, g_10551e54->m_loop);
            }
            break;
        }
        return 0;
    }
    return 0;
}

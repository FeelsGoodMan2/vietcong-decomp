// editor dialog: pick a sound from a sound group
#include <windows.h>
#include <stdlib.h>
#include <string.h>

struct _parsed_buffer_t { int _00; };
__declspec(dllimport) int COM_IFB_Init(_parsed_buffer_t *b, char *file);
__declspec(dllimport) int COM_IFB_GetError(_parsed_buffer_t *b, int *line, int *col, char *t, int n);
__declspec(dllimport) void COM_IFB_Release(_parsed_buffer_t *b);
__declspec(dllimport) int COM_IFB_GetNumGroups(_parsed_buffer_t *b);
__declspec(dllimport) int COM_IFB_GetNthGroup(_parsed_buffer_t *b, int i, char *out, int n);
__declspec(dllimport) int COM_IFB_GetGroupNumKeys(_parsed_buffer_t *b, const char *g);
__declspec(dllimport) int COM_IFB_GetGroupNthKey(_parsed_buffer_t *b, const char *g, int i, char *out, int n);
__declspec(dllimport) int COM_IFB_GetGroupKeyNthParam(_parsed_buffer_t *b, const char *g, const char *k, int i, char *t, int n);
__declspec(dllimport) void COM_message(char *fmt, ...);

struct s_GAM_resA {
    int m_0;
    int _04[6];
    s_GAM_resA *m_1c, *m_20;
    char *m_24;
};
struct s_GAM_resB {
    int m_0;
    int _04[2];
    s_GAM_resB *m_c, *m_10;
    char *m_14;
};
int GAM_LoadRes(char *name, s_GAM_resA **la, s_GAM_resB **lb);  // 0x10093850
struct s_GAM_lstA;
struct s_GAM_lstB;
int GAM_FreeLists(s_GAM_lstA **a, s_GAM_lstB **b);              // 0x10093b40
void ED_GetGameDir(char *name);                     // 0x1012a060
void ED_GetSceneName(char *name);                   // 0x1012a0c0

extern _parsed_buffer_t g_1054c8a0;
extern s_GAM_resA *g_1054d998;
extern s_GAM_resB *g_1054bb10;
extern int *g_1054bb20;

// STUB: GAME 0x10074b20 frame one dword too big (0x80c vs 0x808); logic reread (emutest WEAK)
BOOL CALLBACK GAM_SoundPickDlg(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    char name[128];
    char key[128];
    char val[128];
    char val2[128];
    char dir[1024];
    char err[512];
    int i, line;

    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 0x4dc:
            if (HIWORD(wp) == 1) {
                SendDlgItemMessageA(h, 0x4dd, LB_RESETCONTENT, 0, 0);
                SendDlgItemMessageA(h, 0x4dc, LB_GETTEXT,
                                    SendDlgItemMessageA(h, 0x4dc, LB_GETCURSEL, 0, 0), (LPARAM)name);
                if (!_stricmp(name, "custom")) {
                    for (s_GAM_resA *p = g_1054d998; p; p = p->m_1c)
                        SendDlgItemMessageA(h, 0x4dd, LB_ADDSTRING, 0, (LPARAM)p->m_24);
                    for (s_GAM_resB *q = g_1054bb10; q; q = q->m_c)
                        SendDlgItemMessageA(h, 0x4dd, LB_ADDSTRING, 0, (LPARAM)q->m_14);
                } else {
                    int n = COM_IFB_GetGroupNumKeys(&g_1054c8a0, name);
                    for (i = 0; i < n; i++) {
                        if (COM_IFB_GetGroupNthKey(&g_1054c8a0, name, i, key, 0x7f)
                            && COM_IFB_GetGroupKeyNthParam(&g_1054c8a0, name, key, 0, val, 0x7f))
                            SendDlgItemMessageA(h, 0x4dd, LB_ADDSTRING, 0, (LPARAM)val);
                    }
                }
            }
            break;
        case IDCANCEL:
            COM_IFB_Release(&g_1054c8a0);
            GAM_FreeLists((s_GAM_lstA **)&g_1054d998, (s_GAM_lstB **)&g_1054bb10);
            EndDialog(h, 0);
            return TRUE;
        case IDOK: {
            int sel = SendDlgItemMessageA(h, 0x4dc, LB_GETCURSEL, 0, 0);
            if (sel == -1) {
                MessageBoxA(h, "ERROR: no sound group selected.\n\n(Cesky: Toz toto jako nemuzes delat, ty prde.)",
                            "chyba jako vrata", 0);
                return TRUE;
            }
            SendDlgItemMessageA(h, 0x4dc, LB_GETTEXT, sel, (LPARAM)name);
            sel = SendDlgItemMessageA(h, 0x4dd, LB_GETCURSEL, 0, 0);
            if (sel == -1) {
                MessageBoxA(h, "ERROR: no sound of group selected.\n\n(Cesky: Toz ale toto uz vazne prehanas, ne?)",
                            "chyba, trubko", 0);
                return TRUE;
            }
            if (!_stricmp(name, "custom")) {
                s_GAM_resA *p;
                for (p = g_1054d998; sel > 0 && p; p = p->m_1c, sel--)
                    SendDlgItemMessageA(h, 0x4dd, LB_ADDSTRING, 0, (LPARAM)p->m_24);
                if (sel == 0 && p)
                    *g_1054bb20 = p->m_0;
                else {
                    s_GAM_resB *q;
                    for (q = g_1054bb10; sel > 0 && q; q = q->m_c, sel--)
                        SendDlgItemMessageA(h, 0x4dd, LB_ADDSTRING, 0, (LPARAM)q->m_14);
                    if (sel == 0 && q)
                        *g_1054bb20 = q->m_0;
                }
            } else {
                SendDlgItemMessageA(h, 0x4dd, LB_GETTEXT, sel, (LPARAM)val);
                int n = COM_IFB_GetGroupNumKeys(&g_1054c8a0, name);
                for (i = 0; i < n; i++) {
                    if (COM_IFB_GetGroupNthKey(&g_1054c8a0, name, i, key, 0x7f)
                        && COM_IFB_GetGroupKeyNthParam(&g_1054c8a0, name, key, 0, val2, 0x7f)
                        && !strcmp(val, val2))
                        break;
                }
                if (i < n)
                    *g_1054bb20 = atoi(key);
            }
            COM_IFB_Release(&g_1054c8a0);
            GAM_FreeLists((s_GAM_lstA **)&g_1054d998, (s_GAM_lstB **)&g_1054bb10);
            EndDialog(h, 1);
            return TRUE;
        }
        }
        break;
    case WM_INITDIALOG:
        if (!COM_IFB_Init(&g_1054c8a0, "dev\\editor\\snd_groups.ini")) {
            int col;
            COM_IFB_GetError(&g_1054c8a0, &line, &col, err, 0x1ff);
            COM_message("ERROR('%s') - [%d][%d]: %s\n", "dev\\editor\\snd_groups.ini", line, col, err);
            EndDialog(h, 0);
            return TRUE;
        }
    {
        int n = COM_IFB_GetNumGroups(&g_1054c8a0);
        if (n < 0) {
            COM_IFB_Release(&g_1054c8a0);
            EndDialog(h, 0);
            return TRUE;
        }
        for (i = 0; i < n; i++)
            if (COM_IFB_GetNthGroup(&g_1054c8a0, i, name, 0x7f))
                SendDlgItemMessageA(h, 0x4dc, LB_ADDSTRING, 0, (LPARAM)name);
        ED_GetGameDir(dir);
        strcat(dir, "\\data\\");
        ED_GetSceneName(dir + strlen(dir));
        strcat(dir, "\\snd\\snd.dat");
        if (!GAM_LoadRes(dir, &g_1054d998, &g_1054bb10)) {
            g_1054d998 = 0;
            g_1054bb10 = 0;
        }
        g_1054bb20 = (int *)lp;
        *g_1054bb20 = 0;
        return TRUE;
    }
    }
    return FALSE;
}

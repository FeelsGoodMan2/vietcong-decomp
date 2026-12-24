// Swarm 7, part 2: editor object names, selection dialog layout.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct _parsed_buffer_t { int m[0x86]; };
__declspec(dllimport) int COM_IFB_Init(_parsed_buffer_t *b, char *file);
__declspec(dllimport) int COM_IFB_GetError(_parsed_buffer_t *b, int *a, int *c, char *s, int n);
__declspec(dllimport) void COM_IFB_Release(_parsed_buffer_t *b);
__declspec(dllimport) int COM_IFB_GetNumGroups(_parsed_buffer_t *b);
__declspec(dllimport) int COM_IFB_GetNthGroup(_parsed_buffer_t *b, int n, char *out, int len);
__declspec(dllimport) int COM_IFB_GetGroupKeyNthParam(_parsed_buffer_t *b, const char *g, const char *k, int n, char *out, int len);
__declspec(dllimport) void COM_message(char *fmt, ...);

struct s_ED_ent7 { int _00[31]; int m_7c; int m_80; };
struct s_ED_slot7 { int _0[2]; s_ED_ent7 *m_8; };
extern s_ED_slot7 **g_1022fc94;
extern unsigned int g_1022fc98;

// STUB: GAME 0x10068e20 group count spilled, original keeps it in ebp and does not hoist GetNthGroup
int ED_RespawnCount(int id, _parsed_buffer_t *pb, HWND h)
{
    int cnt;
    char val[0x34];
    char name[0x80];
    int n = COM_IFB_GetNumGroups(pb);
    if (n < 0)
        return 0;
    int i;
    for (i = 0; i < n; i++) {
        if (!COM_IFB_GetNthGroup(pb, i, name, 0x7f))
            return 0;
        if (!COM_IFB_GetGroupKeyNthParam(pb, name, "ID", 0, val, 0x31))
            return 0;
        if (atoi(val) == id) {
            if (!COM_IFB_GetGroupKeyNthParam(pb, name, "count", 0, val, 0x31))
                return 0;
            cnt = atoi(val);
            break;
        }
    }
    if (i == n)
        return 0;
    int c = 0;
    for (unsigned int j = 1; j < g_1022fc98; j++) {
        if (g_1022fc94[j]) {
            s_ED_ent7 *e = g_1022fc94[j]->m_8;
            if (e && e->m_7c == 0x104 && e->m_80 == id) {
                c++;
                if (c > cnt)
                    return 0;
            }
        }
    }
    if (h) {
        sprintf(name, "%d / %d", c, cnt);
        SetWindowTextA(h, name);
    }
    return 1;
}

// STUB: GAME 0x10069410 group count spilled, original keeps it in ebp and does not hoist GetNthGroup
int ED_SpecCount(int id, _parsed_buffer_t *pb, HWND h)
{
    int cnt;
    char val[0x34];
    char name[0x80];
    int n = COM_IFB_GetNumGroups(pb);
    if (n < 0)
        return 0;
    int i;
    for (i = 0; i < n; i++) {
        if (!COM_IFB_GetNthGroup(pb, i, name, 0x7f))
            return 0;
        if (!COM_IFB_GetGroupKeyNthParam(pb, name, "char", 0, val, 0x31))
            return 0;
        if (val[0] == id) {
            if (!COM_IFB_GetGroupKeyNthParam(pb, name, "count", 0, val, 0x31))
                return 0;
            cnt = atoi(val);
            break;
        }
    }
    if (i == n)
        return 0;
    int c = 0;
    for (unsigned int j = 1; j < g_1022fc98; j++) {
        if (g_1022fc94[j]) {
            s_ED_ent7 *e = g_1022fc94[j]->m_8;
            if (e && e->m_7c == 0x105 && *(int *)e->m_80 == id) {
                c++;
                if (c > cnt)
                    return 0;
            }
        }
    }
    if (h) {
        sprintf(name, "Spectator camera (%d / %d)", c, cnt);
        SetWindowTextA(h, name);
    }
    return 1;
}

int ED_RespawnCountX(int id, _parsed_buffer_t *pb, HWND h); // 0x10068e20
int ED_SpecCountX(int id, _parsed_buffer_t *pb, HWND h); // 0x10069410

// FUNCTION: GAME 0x10068f90
int ED_RespawnPick(int *pid, HWND combo, HWND h)
{
    _parsed_buffer_t pb;
    char val[0x80];
    int a, b;
    int old, i;
    if (!COM_IFB_Init(&pb, "dev\\editor\\respawn_points.ini")) {
        COM_IFB_GetError(&pb, &a, &b, val, 0x7f);
        COM_message("ERROR('Ini\\recovery_point.ini') - [%d][%d]: %s\n", a, b, val);
        return 0;
    }
    {
        char text[0x80];
        if (SendMessageA(combo, CB_GETLBTEXT, SendMessageA(combo, CB_GETCURSEL, 0, 0), (LPARAM)text) == -1) {
            COM_IFB_Release(&pb);
            return 1;
        }
        int n = COM_IFB_GetNumGroups(&pb);
        if (n < 0) {
            COM_IFB_Release(&pb);
            return 0;
        }
        for (i = 0; i < n; i++) {
            if (!COM_IFB_GetNthGroup(&pb, i, val, 0x7f)) {
                COM_IFB_Release(&pb);
                return 0;
            }
            if (!_stricmp(val, text))
                break;
        }
        if (i == n) {
            COM_IFB_Release(&pb);
            return 0;
        }
        if (!COM_IFB_GetGroupKeyNthParam(&pb, text, "ID", 0, val, 0x31)) {
            COM_IFB_Release(&pb);
            return 0;
        }
        old = *pid;
        *pid = atoi(val);
        if (!ED_RespawnCountX(*pid, &pb, h)) {
            *pid = old;
            COM_IFB_Release(&pb);
            return 0;
        }
    }
    COM_IFB_Release(&pb);
    return 1;
}

// FUNCTION: GAME 0x10069570
int ED_SpecPick(int *pid, HWND combo, HWND h)
{
    _parsed_buffer_t pb;
    char val[0x80];
    int a, b;
    int old, i;
    if (!COM_IFB_Init(&pb, "dev\\editor\\spec_camera.ini")) {
        COM_IFB_GetError(&pb, &a, &b, val, 0x7f);
        COM_message("ERROR('%s') - [%d][%d]: %s\n", "dev\\editor\\spec_camera.ini", a, b, val);
        return 0;
    }
    {
        char text[0x80];
        if (SendMessageA(combo, CB_GETLBTEXT, SendMessageA(combo, CB_GETCURSEL, 0, 0), (LPARAM)text) == -1) {
            COM_IFB_Release(&pb);
            return 1;
        }
        int n = COM_IFB_GetNumGroups(&pb);
        if (n < 0) {
            COM_IFB_Release(&pb);
            return 0;
        }
        for (i = 0; i < n; i++) {
            if (!COM_IFB_GetNthGroup(&pb, i, val, 0x7f)) {
                COM_IFB_Release(&pb);
                return 0;
            }
            if (!_stricmp(val, text))
                break;
        }
        if (i == n) {
            COM_IFB_Release(&pb);
            return 0;
        }
        if (!COM_IFB_GetGroupKeyNthParam(&pb, text, "char", 0, val, 0x31)) {
            COM_IFB_Release(&pb);
            return 0;
        }
        old = *pid;
        *pid = val[0];
        if (!ED_SpecCountX(*pid, &pb, h)) {
            *pid = old;
            COM_IFB_Release(&pb);
            return 0;
        }
    }
    COM_IFB_Release(&pb);
    return 1;
}

struct s_ED_selItem { int m_0; int m_4; };
struct s_ED_dlgRow { unsigned int m_mask; int m_id; int m_ref; int m_dx; int m_dy; int m_used; };
extern s_ED_dlgRow g_101fc408[239];
extern unsigned int g_1022fca0;
extern s_ED_selItem *g_1022fc9c;
extern unsigned int g_1054d338;
extern s_ED_ent7 *g_1054d33c;
extern unsigned int g_1054d334;
unsigned int ED_SelProps();                         // 0x1004e610
void ED_InitCtl(HWND h, int id);                    // 0x10069770

// STUB: GAME 0x10070bd0 ebx/ebp swap between GetDlgItem pointer and window handle
void ED_LayoutProps(HWND h, int init)
{
    POINT pt;
    RECT rc, r2;
    int i;
    HWND w;
    if (init) {
        for (i = 0; i < 239; i++) {
            w = GetDlgItem(h, g_101fc408[i].m_id);
            if (g_101fc408[i].m_ref) {
                HWND w2 = GetDlgItem(h, g_101fc408[i].m_ref);
                GetWindowRect(w, &rc);
                GetWindowRect(w2, &r2);
                g_101fc408[i].m_dx = rc.left - r2.left;
                g_101fc408[i].m_dy = rc.top - r2.top;
            } else {
                GetWindowRect(w, &rc);
                g_101fc408[i].m_dy = rc.bottom - rc.top + 6;
            }
        }
    }
    g_1054d338 = g_1022fca0;
    if (!g_1022fca0)
        g_1054d33c = 0;
    else if (g_1022fc9c->m_4)
        g_1054d33c = (s_ED_ent7 *)g_1022fc9c->m_4;
    else
        g_1054d33c = g_1022fc94[g_1022fc9c->m_0]->m_8;
    unsigned int f = ED_SelProps();
    g_1054d334 = f;
    int y = 0;
    for (i = 0; i < 239; i++) {
        w = GetDlgItem(h, g_101fc408[i].m_id);
        g_101fc408[i].m_used = 0;
        SetWindowPos(w, 0, 2000, 2000, 0, 0, SWP_NOSIZE);
    }
    for (i = 0; i < 239; i++) {
        w = GetDlgItem(h, g_101fc408[i].m_id);
        if (g_101fc408[i].m_mask & f) {
            g_101fc408[i].m_used = 1;
            if (g_101fc408[i].m_ref) {
                GetWindowRect(GetDlgItem(h, g_101fc408[i].m_ref), &r2);
                pt.x = r2.left;
                pt.y = r2.top;
                ScreenToClient(h, &pt);
                SetWindowPos(w, 0, pt.x + g_101fc408[i].m_dx, pt.y + g_101fc408[i].m_dy, 0, 0, SWP_NOSIZE);
            } else {
                SetWindowPos(w, 0, 4, y, 0, 0, SWP_NOSIZE);
                y += g_101fc408[i].m_dy;
            }
            ED_InitCtl(h, g_101fc408[i].m_id);
        }
    }
}

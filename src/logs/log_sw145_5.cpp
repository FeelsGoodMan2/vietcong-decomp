// logs.dll: unwrap neighbour search and the lightmap density check of the dialog.
#include <windows.h>
#include <stdio.h>

#pragma optimize("y", off)

struct s_UWpatch {
    int _00[56];
    int m_id[3];                // +0xe0
    int m_group;                // +0xec
    int _f0[3];
    int m_fc;                   // +0xfc
};

// STUB: LOGS 0x1007a4c0 loop register allocation (emutest OK)
int LOG_1007a4c0(s_UWpatch *f, int *out, int a, int b, s_UWpatch **list, int n)
{
    for (unsigned int i = 0; i < (unsigned int)n; i++, list++) {
        s_UWpatch *g = *list;
        if (g == f)
            continue;
        int k = 0;
        if (g->m_id[0] == a)
            k = 1;
        if (g->m_id[1] == a)
            k++;
        if (g->m_id[2] == a)
            k++;
        if (g->m_id[0] == b)
            k++;
        if (g->m_id[1] == b)
            k++;
        if (g->m_id[2] == b)
            k++;
        if (k == 2) {
            *out = (*list)->m_fc;
            return 0;
        }
        if (k == 3) {
            (*list)->m_group = -1;
            return 1;
        }
    }
    *out = -1;
    return 0;
}

#pragma optimize("y", on)

struct s_Name {
    s_Name *m_next;             // +0x00
    int _04;
    char m_name[4];             // +0x08

    const char *Name() { return m_name; }
};

struct s_NameList {
    int _00[2];
    s_Name *m_first;            // +0x08
};

struct s_Mat {
    int _00[6];
    s_NameList *m_18;           // +0x18
    int _1c[2];
    float m_density;            // +0x24
};

struct s_LM_face {
    int _00[78];
    s_Mat *m_138;               // +0x138
    int _13c[11];
};

struct s_ItemList {
    unsigned int m_n;           // +0x00
    s_LM_face *m_arr;           // +0x04
};

struct s_LMG_app {
    int _00[0x6c / 4];
    s_ItemList *m_6c;           // +0x6c
    int _70[36];
    HWND m_dlg;                 // +0x100
    int _104[11];
    char m_msg[256];            // +0x130
};

extern s_LMG_app *g_10372924;

void LOG_1006f590(); // 0x1006f590
void LOG_1007bf80(unsigned int start, unsigned int end); // 0x1007bf80

// FUNCTION: LOGS 0x1007c050
void LOG_1007c050()
{
    s_NameList *last = 0;
    s_LM_face *f = g_10372924->m_6c->m_arr;
    unsigned int start;
    unsigned int i;
    char unnamed[12] = "* unnamed *";
    for (i = 0; i < g_10372924->m_6c->m_n; f++, i++) {
        if (last == f->m_138->m_18)
            continue;
        if (f->m_138->m_density > 64.0f) {
            s_Name *nm = f->m_138->m_18->m_first;
            const char *name;
            if (nm->m_name)
                name = nm->m_name;
            else
                name = unnamed;
            sprintf(g_10372924->m_msg, "%s density %3.2f -> 64.00", name, f->m_138->m_density);
            f->m_138->m_density = 64.0f;
            char *msg = g_10372924->m_msg;
            SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_ADDSTRING, 0, (LPARAM)msg);
            int count = SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_GETCOUNT, 0, (LPARAM)msg);
            if (count != -1 && count > 0)
                SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_SETCURSEL, count - 1, 0);
            LOG_1006f590();
        }
        if (i)
            LOG_1007bf80(start, i);
        last = f->m_138->m_18;
        start = i;
    }
    LOG_1007bf80(start, i);
}

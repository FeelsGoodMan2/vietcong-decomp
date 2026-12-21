// Multiplayer, part 6: ban list removal, admin commands, equipment lists, text list box, key focus.
#include <windows.h>
#include <string.h>
#include <stdio.h>

extern HANDLE g_heap;
__declspec(dllimport) void COM_CreateDirForFile(char *name);

struct s_GAM_ban {
    void Save(FILE *f);                             // 0x101412c0
    void *m_name;
    int _04[5];
    void *m_text;
    int _1c;
};
class c_GAM_banList {
public:
    int Remove(unsigned int i);                     // 0x10141ab0
    void Save()
    {
        COM_CreateDirForFile("cfg\\ban2.dat");
        SetFileAttributesA("cfg\\ban2.dat", FILE_ATTRIBUTE_NORMAL);
        FILE *f = fopen("cfg\\ban2.dat", "wb");
        if (f) {
            fwrite(&m_num, 1, 4, f);
            for (unsigned int i = 0; i < m_num; i++)
                m_arr[i].Save(f);
            fclose(f);
        }
    }
    int _00;
    unsigned int m_num;
    s_GAM_ban *m_arr;
};

// STUB: GAME 0x10141ab0 index kept in edx and reloaded, this kept in ebp in the original
int c_GAM_banList::Remove(unsigned int i)
{
    if (i < m_num) {
        s_GAM_ban *b = &m_arr[i];
        if (b->m_name) {
            HeapFree(g_heap, 0, b->m_name);
            b->m_name = 0;
        }
        if (b->m_text) {
            HeapFree(g_heap, 0, b->m_text);
            b->m_text = 0;
        }
        m_num--;
        for (; i < m_num; i++)
            m_arr[i] = m_arr[i + 1];
        Save();
        return 1;
    }
    return 0;
}

int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640

// FUNCTION: GAME 0x10142990
void GAM_SendAdminCmd(int to, int *a, unsigned int n, unsigned char mask)
{
    char m[0x400];
    if (!to || !a[0])
        return;
    m[0] = 0x58;
    m[1] = (char)n;
    m[2] = mask;
    *(int *)(m + 3) = a[0];
    int pos = 7;
    for (unsigned int i = 0; i < n; i++) {
        if (mask & (1 << i)) {
            char *s = (char *)a[i + 1];
            m[pos] = (char)strlen(s);
            memcpy(m + pos + 1, s, m[pos]);
            pos += m[pos] + 1;
        } else {
            *(int *)(m + pos) = a[i + 1];
            pos += 4;
        }
    }
    GAM_CliSend(to, m, pos, 1, 0);
}

struct s_GAM_eqEnt {
    int m_id;
    unsigned int m_cost;
};
struct s_GAM_eqSet {
    unsigned int m_num[2];
    s_GAM_eqEnt m_ent[2][20];
    int _148[0x49f];
};
struct s_GAM_eqDef {
    int _00;
    int m_text;
};
struct s_GAM_eqOut {
    int m_idx;
    int m_04;
    unsigned short *m_text;
};
// GLOBAL: GAME 0x10826e0c
s_GAM_eqSet g_10826e0c[4];
extern s_GAM_eqDef *g_10830024[1];
extern unsigned int g_1082ba9c;
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

// FUNCTION: GAME 0x100d1d10
int GAM_ListEquip(int cls, int kind, s_GAM_eqOut *out, unsigned int *num)
{
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_10826e0c[cls].m_num[kind]; i++) {
        if (g_10826e0c[cls].m_ent[kind][i].m_cost <= g_1082ba9c) {
            if (out && n < *num) {
                out[n].m_idx = i;
                out[n].m_04 = 0;
                out[n].m_text = WTXT_Get(g_10830024[g_10826e0c[cls].m_ent[kind][i].m_id]->m_text);
            }
            n++;
        }
    }
    if (n > *num) {
        *num = n;
        return 0;
    }
    *num = n;
    return 1;
}

struct s_GAM_textRes {
    int _00[2];
    char *m_text;
};
// GLOBAL: GAME 0x106adcf8
char g_106adcf8[0x200];

// STUB: GAME 0x100d2600 register choice: window handle, id and index rotated
void GAM_DlgFillText(HWND h, int id, s_GAM_textRes *t)
{
    SendDlgItemMessageA(h, 0x4f1, LB_RESETCONTENT, 0, 0);
    if (t) {
        int i = 0;
        int k = 0;
        while (1) {
            if (t->m_text[i] == '\r') {
                g_106adcf8[k++] = ' ';
                i++;
            } else if (t->m_text[i] == '\n') {
                g_106adcf8[k] = 0;
                SendDlgItemMessageA(h, id, LB_ADDSTRING, 0, (LPARAM)g_106adcf8);
                k = 0;
                i++;
            } else if (i < 0x1f3 && t->m_text[i]) {
                g_106adcf8[k++] = t->m_text[i];
                i++;
            } else
                break;
        }
        g_106adcf8[k] = 0;
        SendDlgItemMessageA(h, id, LB_ADDSTRING, 0, (LPARAM)g_106adcf8);
    }
}

class c_GAM_keyWnd {
public:
    void Enable(int on);                            // 0x10002940
};
struct s_GAM_keyEnt {
    int _00[3];
    int m_key;
    int _10[2];
};
class c_GAM_keyDlg {
public:
    void OnCheck(int i, int on);                    // 0x100fcfb0
    int Find(int key)
    {
        for (unsigned int i = 0; i < m_num; i++)
            if (m_ent[i].m_key == key)
                return i;
        return -1;
    }
    void EnableKey(int key, int on)
    {
        int i = Find(key);
        if (i != -1)
            m_wnd[i]->Enable(on);
    }
    int _00[0x63];
    c_GAM_keyWnd **m_wnd;           // +0x18c
    int _190[0x9c];
    unsigned int m_num;             // +0x400
    s_GAM_keyEnt *m_ent;
};

// FUNCTION: GAME 0x100fcfb0
void c_GAM_keyDlg::OnCheck(int i, int on)
{
    switch (m_ent[i].m_key) {
    case 0x21:
        EnableKey(0x22, on);
        break;
    case 0x1e:
        EnableKey(0x1f, on);
        EnableKey(0x20, on);
        break;
    }
}

struct s_GAM_hashVal {
    int _00[2];
    void *m_sub;
};
int GAM_HashGet(void *h, int key, void *out);       // 0x10023b60
int GAM_HashDel(void *h, int key);                  // 0x10023ba0
struct s_GAM_mapEnt {
    int m_a;
    int m_b;
    int m_c;
    int m_d;
};
class c_GAM_mapList {
public:
    int GetAt(unsigned int i, s_GAM_hashVal **a, void **b, int *c, int *d); // 0x10102d50
    s_GAM_mapEnt *m_ent;
    unsigned int m_num;
    int _08[2];
    void *m_hash;
};

// FUNCTION: GAME 0x10102d50
int c_GAM_mapList::GetAt(unsigned int i, s_GAM_hashVal **a, void **b, int *c, int *d)
{
    s_GAM_hashVal *x;
    void *y;
    if (i >= m_num)
        return 13;
    s_GAM_mapEnt *e = &m_ent[i];
    int r = GAM_HashGet(m_hash, e->m_a, &x);
    if (r)
        return r;
    r = GAM_HashGet(x->m_sub, e->m_b, &y);
    if (r) {
        GAM_HashDel(m_hash, e->m_a);
        return r;
    }
    *a = x;
    *b = y;
    *c = e->m_c;
    *d = e->m_d;
    GAM_HashDel(x->m_sub, e->m_b);
    GAM_HashDel(m_hash, e->m_a);
    return 0;
}

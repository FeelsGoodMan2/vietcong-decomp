// Multiplayer, part 7: map list editing, mission manager exit, address parsing, controls upload.
#include <windows.h>
#include <stdio.h>
#include <string.h>

int GAM_HashGet(void *h, int key, void *out);       // 0x10023b60
int GAM_HashDel(void *h, int key);                  // 0x10023ba0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrLen(const char *s);                      // 0x10023340

struct s_GAM_hashVal {
    int _00[2];
    void *m_sub;
};
struct s_GAM_mapDef {
    int _00[22];
    int m_kinds;                    // +0x58
};
struct s_GAM_mapEnt {
    int m_a;
    int m_b;
    int m_c;
    int m_d;
};
class c_GAM_mapList {
public:
    int GetCur(s_GAM_mapDef **b, int *c, int *d);   // 0x10102650
    int SetKind(unsigned int i, int kind, int num); // 0x10102750
    int FixNum(s_GAM_mapDef *m, int kind, int num); // 0x10102e10
    char *Next();                                   // 0x10102d40
    int Add(char *map, char *mode, int kind, int num); // 0x10102840

    s_GAM_mapEnt *m_ent;
    unsigned int m_num;
    int _08;
    unsigned int m_cur;
    void *m_hash;
};

// FUNCTION: GAME 0x10102650
int c_GAM_mapList::GetCur(s_GAM_mapDef **b, int *c, int *d)
{
    s_GAM_hashVal *x;
    s_GAM_mapDef *y;
    if (m_cur >= m_num)
        return 13;
    int r = GAM_HashGet(m_hash, m_ent[m_cur].m_a, &x);
    if (r)
        return r;
    r = GAM_HashGet(x->m_sub, m_ent[m_cur].m_b, &y);
    if (r) {
        GAM_HashDel(m_hash, m_ent[m_cur].m_a);
        return r;
    }
    *c = m_ent[m_cur].m_c;
    *d = m_ent[m_cur].m_d;
    if (b)
        *b = y;
    GAM_HashDel(x->m_sub, m_ent[m_cur].m_b);
    GAM_HashDel(m_hash, m_ent[m_cur].m_a);
    return 0;
}

// FUNCTION: GAME 0x10102750
int c_GAM_mapList::SetKind(unsigned int i, int kind, int num)
{
    s_GAM_hashVal *x;
    s_GAM_mapDef *y;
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
    if (!(y->m_kinds & kind)) {
        GAM_HashDel(x->m_sub, e->m_b);
        GAM_HashDel(m_hash, e->m_a);
        return 5;
    }
    e->m_c = kind;
    e->m_d = FixNum(y, kind, num);
    GAM_HashDel(x->m_sub, e->m_b);
    GAM_HashDel(m_hash, e->m_a);
    return 0;
}

struct s_GAM_admCmd {
    int _00;
    char *m_mode;
    int m_kind;
    int m_num;
};
class c_GAM_errOut {
public:
    void Post(int a, int b);                        // 0x10135c40
};
extern int g_10777f6c;
extern c_GAM_mapList *g_10777f80;
extern c_GAM_errOut g_10777d28;
void GAM_AdmForward(int id, s_GAM_admCmd *c, int kind, int n); // 0x10142990
void GAM_SendEvent(int id, int a, int b, int c, int d); // 0x10166440

// FUNCTION: GAME 0x10145120
void GAM_AddMapCmd(s_GAM_admCmd *c, int srv, int to)
{
    if (!srv) {
        GAM_AdmForward(to, c, 3, 1);
        return;
    }
    if (g_10777f6c) {
        if (to)
            GAM_SendEvent(to, 0x1d, 0, 1, 0);
        else
            GAM_SendEvent(0, 0x1d, 0, 0, 1);
        return;
    }
    int kind;
    int num = c->m_num;
    switch (c->m_kind) {
    case 0:
        kind = 1;
        num *= 60;
        break;
    case 1:
        kind = 2;
        break;
    case 2:
        kind = 4;
        break;
    }
    char *map = g_10777f80->Next();
    if (g_10777f80->Add(map, c->m_mode, kind, num)) {
        if (to)
            GAM_SendEvent(to, 0x19, 2, 1, 0);
        else
            GAM_SendEvent(0, 0x19, 2, 0, 1);
        return;
    }
    GAM_SendEvent(2, 0x19, 1, 1, 1);
    g_10777d28.Post(0, 0xff);
}

class c_GAM_listBox7 {
public:
    int Clear();                                    // 0x1000e020
    int Count();                                    // 0x1000dc90
    void Select(int a, int b);                      // 0x1000dca0
    int AddText(unsigned short *t);                 // 0x1000e610
    void SetData(int i, int d);                     // 0x1000edb0
    int GetData(int i);                             // 0x1000ede0
};
int GAM_EnumServers(int *ids, unsigned int *n);     // 0x10126840
unsigned short *GAM_ServerName(int id);             // 0x10126900
struct s_GAM_idList {
    unsigned int m_num;
    int *m_ids;
};
class c_GAM_srvDlg {
public:
    void Fill();                                    // 0x101068e0
    void Store();                                   // 0x10106b10
    int _00[0x3c];
    s_GAM_idList *m_f0;
    int _f4[0x38];
    c_GAM_listBox7 *m_1d4;
    c_GAM_listBox7 *m_1d8;
};

// FUNCTION: GAME 0x101068e0
void c_GAM_srvDlg::Fill()
{
    unsigned int n;
    m_1d4->Clear();
    m_1d8->Clear();
    GAM_EnumServers(0, &n);
    int *ids = (int *)operator new(n * 4);
    GAM_ZeroMem(ids, n * 4);
    GAM_EnumServers(ids, &n);
    for (unsigned int i = 0; i < n; i++) {
        int k = m_1d4->AddText(GAM_ServerName(ids[i]));
        m_1d4->SetData(k, ids[i]);
    }
    m_1d4->Select(0, 1);
}

// FUNCTION: GAME 0x10106b10
void c_GAM_srvDlg::Store()
{
    if (m_f0) {
        unsigned int n = m_1d8->Count();
        if (n) {
            if (m_f0->m_ids)
                operator delete(m_f0->m_ids);
            m_f0->m_ids = (int *)operator new(n * 4);
            m_f0->m_num = n;
            for (unsigned int i = 0; i < n; i++)
                m_f0->m_ids[i] = m_1d8->GetData(i);
        } else {
            if (m_f0->m_ids)
                operator delete(m_f0->m_ids);
            m_f0->m_ids = 0;
            m_f0->m_num = 0;
        }
    }
}

__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
int GAM_HashFree(void *h, int a, int b);            // 0x10023cb0
void GAM_MMLog(char *fmt, ...);                     // 0x100eb910
extern int g_1071cbac;
extern void *g_1071cba4;
extern void *g_1071cba8;
extern void *g_1071cbcc;
extern FILE *g_1071c0ec;

// FUNCTION: GAME 0x101022a0
void GAM_MMExit()
{
    if (!g_1071cbac)
        return;
    if (g_1071cba4) {
        LG(3, "MM_Exit(): Mission database unloaded ");
        GAM_HashFree(g_1071cba4, 1, 0);
        g_1071cba4 = 0;
    }
    if (g_1071cba8) {
        LG(3, "MM_Exit(): Accessory database unloaded ");
        GAM_HashFree(g_1071cba8, 1, 0);
        g_1071cba8 = 0;
    }
    if (g_1071cbcc) {
        LG(3, "MM_Exit(): List of enumerated servers unloaded ");
        GAM_HashFree(g_1071cbcc, 1, 0);
        g_1071cbcc = 0;
    }
    GAM_MMLog("MM module terminated");
    fclose(g_1071c0ec);
    g_1071cbac = 0;
}

int GAM_Split(char *dst, char *src, char *sep);     // 0x10023540
int GAM_AToI(int *out, char *s);                    // 0x100233d0
int GAM_SPrintf(char *dst, char *fmt, ...);         // 0x10023370

class c_GAM_addr {
public:
    int Parse(char *src, char *dst, int *port);     // 0x10103700
};

// FUNCTION: GAME 0x10103700
int c_GAM_addr::Parse(char *src, char *dst, int *port)
{
    int v;
    int ip[4];
    char buf[200];
    if (GAM_Split(buf, src, ".:") != 5)
        return 0;
    char *p = buf;
    for (unsigned int i = 0; i < 4; i++) {
        if (GAM_AToI(&v, p))
            return 0;
        if (v < 0 || v > 0xff)
            return 0;
        ip[i] = v;
        p += GAM_StrLen(p) + 1;
    }
    if (GAM_AToI(&v, p))
        return 0;
    if (v < 0 || v > 0xffff)
        return 0;
    GAM_SPrintf(dst, "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
    *port = v;
    return 1;
}

struct s_GAM_keyRow {
    int m_code;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
};
struct s_GAM_keyOut {
    int m_code;
    union {
        int m_val;
        char m_b[4];
    };
};
struct s_GAM_keyDef {
    int m_code;
    int _04[3];
};
extern s_GAM_keyDef g_101e8a30[];
void GAM_SetKeys(s_GAM_keyOut *k, int n);           // 0x101b38f0

class c_GAM_ctrlDlg {
public:
    int Upload();                                   // 0x1010ab50
    int Find(int code)
    {
        for (unsigned int i = 0; i < 60; i++)
            if (m_rows[i].m_code == code)
                return i;
        return -1;
    }
    int _00[0xae];
    s_GAM_keyRow *m_rows;           // +0x2b8
};

// STUB: GAME 0x1010ab50 found path is placed after the loop in the original
int c_GAM_ctrlDlg::Upload()
{
    s_GAM_keyOut *k = (s_GAM_keyOut *)operator new(0x1e0);
    int n = 0;
    GAM_ZeroMem(k, 0x1e0);
    for (int i = 0; g_101e8a30[i].m_code; i++) {
        int j = Find(g_101e8a30[i].m_code);
        if (j == -1) {
            Sleep(0);
            continue;
        }
        int code = m_rows[j].m_code;
        switch (code) {
        case 0x28:
            k[n].m_code = code;
            k[n].m_val = m_rows[j].m_14;
            n++;
            break;
        case 0x29:
            k[n].m_code = code;
            k[n].m_val = m_rows[j].m_14;
            n++;
            break;
        case 0x2a:
            k[n].m_code = code;
            k[n].m_val = m_rows[j].m_14;
            n++;
            break;
        case 0x2b:
            k[n].m_code = code;
            k[n].m_val = m_rows[j].m_14;
            n++;
            break;
        default:
            k[n].m_code = code;
            k[n].m_b[2] = (char)m_rows[j].m_08;
            k[n].m_b[0] = (char)m_rows[j].m_04;
            k[n].m_b[3] = (char)m_rows[j].m_10;
            k[n].m_b[1] = (char)m_rows[j].m_0c;
            n++;
            break;
        }
    }
    GAM_SetKeys(k, 0x3b);
    if (k)
        operator delete(k);
    return 0;
}

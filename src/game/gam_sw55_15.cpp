// Swarm 55: server list configuration loader.
#include <windows.h>

__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long access);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_10023b80(int a, int b, int c, int d);       // 0x10023b80
int GAM_10023ba0(int a, int b);                     // 0x10023ba0
int GAM_MutexRead(void *m, int *out);               // 0x10023be0
extern HANDLE g_1077774c;
extern char g_1021e8fc[];

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    ~c_GAM_flag01();                                // 0x10102610
    c_GAM_flag01 &operator=(const char *s);         // 0x10003e10

    unsigned short *m_00;
    int m_04;
};

struct s_GAM_intArr {
    s_GAM_intArr()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_intArr() { operator delete(m_00); }

    int *m_00;
    unsigned int m_04;
    unsigned int m_08;
};

struct s_GAM_cellIn {
    int m_00;
    int m_04;
    c_GAM_flag01 m_08;
    int m_10;
    s_GAM_intArr m_14;
};

class c_GAM_table {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(int a, int b, int c);          // +0x30

    int Func_10016c90(int a);                       // 0x10016c90
    int GetCell(unsigned int row, unsigned int col, s_GAM_cellIn *out); // 0x10017ad0
    int SetCell(unsigned int row, unsigned int col, s_GAM_cellIn *in);  // 0x10017b30
};

struct s_GAM_entry {
    char *m_0;
    int m_4;
    void *m_8;
};

struct s_GAM_srvRec {
    char *m_00;
    int _04[0xe];
    int m_3c;                       // +0x3c
    int _40[2];
    int m_48;                       // +0x48
    int _4c[2];
    int m_54;                       // +0x54
    int m_58;                       // +0x58
};

struct s_GAM_sel {
    int m_00, m_04, m_08, m_0c, m_10;
};

class c_GAM_cfgDlg {
public:
    void Load();
    void Add();                                     // 0x100feb90
    void Select(int key, int b, int c);             // 0x100feac0
    void Commit(int a);                             // 0x100fede0
    void Layout(int row);                           // 0x100ff180

    int _00[0x3f];
    c_GAM_table *m_fc;              // +0xfc
    int _100[0x19];
    int m_164;                      // +0x164
    void *m_168;                    // +0x168
    int _16c[7];
    s_GAM_sel *m_188;               // +0x188
};

// STUB: GAME 0x100ff700 cell locals not shared, frame differs
void c_GAM_cfgDlg::Load()
{
    s_GAM_cellIn cell;
    int fail = 1;
    void *f = 0;
    unsigned int size = 0;
    if (BF_FileExist("Cfg\\ServerList.cfg")) {
        f = BF_FileOpen("Cfg\\ServerList.cfg", GENERIC_READ);
        if (f) {
            size = (unsigned int)BF_FileSize(f);
            if (!size) {
                BF_FileClose(f);
                f = 0;
            }
        }
    }
    if (!f) {
        Add();
        return;
    }
    char *buf = (char *)HeapAlloc(g_1077774c, 0, size + 0x10);
    GAM_ZeroMem(buf, size + 0x10);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    int count;
    GAM_MutexRead(m_168, &count);
    unsigned int pos = 0;
    while (pos < size) {
        char *name = buf + pos;
        pos += GAM_StrLen(name) + 1;
        char *name2 = buf + pos;
        pos += GAM_StrLen(name2) + 1;
        int type = *(int *)(buf + pos);
        int val = *(int *)(buf + pos + 4);
        pos += 4;
        pos += 4;
        for (unsigned int i = 0; i < (unsigned int)count; i++) {
            int key;
            s_GAM_entry *e;
            if (GAM_10023b80((int)m_168, i, (int)&key, (int)&e))
                continue;
            if (!GAM_StrCmpI(e->m_0, name)) {
                int count2;
                GAM_MutexRead(e->m_8, &count2);
                for (unsigned int j = 0; j < (unsigned int)count2; j++) {
                    int key2;
                    s_GAM_srvRec *r;
                    if (GAM_10023b80((int)e->m_8, j, (int)&key2, (int)&r))
                        continue;
                    if (!GAM_StrCmpI(r->m_00, name2)) {
                        cell.m_00 = 0;
                        cell.m_04 = key;
                        cell.m_08 = name;
                        int row = m_fc->Func_10016c90((int)&cell);
                        s_GAM_sel *d = (s_GAM_sel *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_sel));
                        GAM_ZeroMem(d, sizeof(s_GAM_sel));
                        cell.m_04 = (int)d;
                        m_fc->SetCell(row, 3, &cell);
                        d->m_10 = r->m_54;
                        d->m_0c = r->m_48;
                        d->m_08 = r->m_3c;
                        d->m_00 = r->m_58;
                        int derive = 0;
                        switch (type) {
                        case 1:
                            if (d->m_00 & 1)
                                d->m_08 = val;
                            else
                                derive = 1;
                            break;
                        case 2:
                            if (d->m_00 & 2)
                                d->m_0c = val;
                            else
                                derive = 1;
                            break;
                        case 4:
                            if (d->m_00 & 4)
                                d->m_10 = val;
                            else
                                derive = 1;
                            break;
                        default:
                            if (!type)
                                derive = 1;
                            break;
                        }
                        if (derive) {
                            if (r->m_58 & 1)
                                type = 1;
                            else if (r->m_58 & 2)
                                type = 2;
                            else
                                type = r->m_58 & 4;
                        }
                        d->m_04 = type;
                        Select(key, key2, (int)d);
                        m_188 = d;
                        Commit(row);
                        fail = 0;
                        GAM_10023ba0((int)e->m_8, key2);
                        i = count;
                        break;
                    }
                    GAM_10023ba0((int)e->m_8, key2);
                }
            }
            GAM_10023ba0((int)m_168, key);
        }
    }
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    if (fail) {
        Add();
        return;
    }
    m_fc->V12(0, 1, 1);
    m_164 = 0;
    Layout(0);
    int key0, key1;
    {
        s_GAM_cellIn c;
        m_fc->GetCell(0, 0, &c);
        key0 = c.m_04;
        m_fc->GetCell(0, 1, &c);
        key1 = c.m_04;
        m_fc->GetCell(0, 2, &c);
        m_fc->GetCell(0, 3, &c);
        m_188 = (s_GAM_sel *)c.m_04;
    }
    Select(key0, key1, (int)m_188);
    s_GAM_cellIn c2;
    for (unsigned int k = 0; k < 4; k++) {
        m_fc->GetCell(0, k, &c2);
        c2.m_08 = g_1021e8fc;
        m_fc->SetCell(0, k, &c2);
    }
}

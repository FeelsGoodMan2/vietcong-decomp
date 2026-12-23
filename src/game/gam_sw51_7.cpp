// Swarm 51: loading an old format track into the track editor dialog.
#include <windows.h>

int ED_FillTimeline(HWND h, int type);              // 0x1002b970

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
};

struct s_ED_rot {
    float m[6];
};

struct s_ED_key {
    int m_0;
    c_Vector3 m_4;
    s_ED_rot m_10;
    float m_28;
    float m_2c;
};

struct s_ED_ang {
    int m_0;
    c_Vector3 m_4;
    float m_10;
};

struct s_ED_oldKey {
    int m_0;
    c_Vector3 m_4;
    s_ED_rot m_10;
    float m_28;
};

struct s_ED_oldAng {
    int m_0;
    c_Vector3 m_4;
};

struct s_ED_hdrOld {                // 0xb4 bytes
    int m_00, m_04;
    char m_08[0x10];
    unsigned int m_18;              // +0x18
    int _1c[28];
    int m_8c;                       // +0x8c
    unsigned int m_90;
    int _94[8];
};

class c_ED_tracks {
public:
    c_ED_tracks(s_ED_hdrOld *h);                    // 0x10024190
    int AddKey(s_ED_key *in, c_Vector3 *tan);       // 0x10025110
    int AddAng(s_ED_ang *in, c_Vector3 *tan);       // 0x10025b10

    char m_000[0x1e8];
};

static inline void ED_ConvKey(const s_ED_oldKey *o, s_ED_key *k)
{
    k->m_28 = o->m_28;
    k->m_2c = 1.0f;
    k->m_4 = o->m_4;
    k->m_10 = o->m_10;
    k->m_0 = o->m_0;
}

static inline void ED_ConvAng(const s_ED_oldAng *o, s_ED_ang *a)
{
    a->m_10 = 1.0f;
    a->m_4 = o->m_4;
    a->m_0 = o->m_0;
}

struct s_ED_pair {
    int m_00, m_04;
};

struct s_ED_pairArr {
    s_ED_pair *m_00;
    unsigned int m_04;
    unsigned int m_08;

    int Resize(unsigned int n, int keep)
    {
        if (n == m_04) {
            if (!keep)
                m_08 = 0;
            return 1;
        }
        s_ED_pair *p;
        if (n) {
            p = (s_ED_pair *)operator new(n * 8 + 8);
            if (!p)
                return 0;
            if (keep) {
                int c = n < m_04 ? n : m_04;
                for (int i = 0; i < c; i++)
                    p[i] = m_00[i];
                if (m_08 > n)
                    m_08 = n;
            } else {
                m_08 = 0;
            }
        } else {
            p = 0;
        }
        operator delete(m_00);
        m_04 = n;
        m_00 = p;
        return 1;
    }
    void Add(const s_ED_pair &e)
    {
        if (m_08 >= m_04)
            if (!Resize(m_04 + 0x40, 1))
                return;
        m_00[m_08++] = e;
    }
};
extern s_ED_pairArr g_1022456c;

// STUB: GAME 0x1002abc0 stack slot order and list growth registers
int ED_LoadBA2(HWND hDlg, char *file)
{
    s_ED_hdrOld h;
    DWORD got;
    unsigned int i;
    HANDLE f = CreateFileA(file, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (f != INVALID_HANDLE_VALUE) {
        ReadFile(f, &h, 0xb4, &got, 0);
        if (h.m_00 == 0x6d6e4142 && h.m_04 == 0xb4) {
            c_ED_tracks *t = new c_ED_tracks(&h);
            c_Vector3 tan;
            for (i = 0; i < h.m_18; i++) {
                s_ED_oldKey o;
                ReadFile(f, &o, 0x2c, &got, 0);
                s_ED_key k;
                ED_ConvKey(&o, &k);
                if (h.m_8c & 0x10000) {
                    ReadFile(f, &tan, 0xc, &got, 0);
                    t->AddKey(&k, &tan);
                } else {
                    t->AddKey(&k, 0);
                }
            }
            if (h.m_8c & 2) {
                for (i = 0; i < h.m_90; i++) {
                    s_ED_oldAng o;
                    ReadFile(f, &o, 0x10, &got, 0);
                    s_ED_ang a;
                    ED_ConvAng(&o, &a);
                    if (h.m_8c & 0x10000) {
                        ReadFile(f, &tan, 0xc, &got, 0);
                        t->AddAng(&a, &tan);
                    } else {
                        t->AddAng(&a, 0);
                    }
                }
            }
            CloseHandle(f);
            SendDlgItemMessageA(hDlg, 0x493, LB_SETSEL, 0, -1);
            got = SendDlgItemMessageA(hDlg, 0x493, LB_ADDSTRING, 0, (LPARAM)t);
            SendDlgItemMessageA(hDlg, 0x493, LB_SETITEMDATA, got, (LPARAM)t);
            SendDlgItemMessageA(hDlg, 0x493, LB_SETSEL, 1, got);
            SendDlgItemMessageA(hDlg, 0x493, LB_SETCARETINDEX, got, 0);
            s_ED_pair e;
            e.m_00 = 0;
            e.m_04 = 0;
            g_1022456c.Add(e);
            ED_FillTimeline(hDlg, 1);
            return 0;
        }
    }
    return -1;
}

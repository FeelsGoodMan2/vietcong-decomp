// Swarm 55: track editor file loader.
#include <windows.h>

int ED_FillTimeline(HWND h, int type);              // 0x1002b970

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_AddB(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

class c_GAM_self {
public:
    c_GAM_self();                                   // 0x100256e0
    float m[6];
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

struct s_ED_hdr {                   // 0xc8 bytes, "AB_2"
    int m_00, m_04, m_08;
    char m_0c[0x10];
    unsigned int m_1c;              // +0x1c
    int m_20, m_24;
    int m_28;                       // +0x28 first key
    c_Vector3 m_2c;
    c_GAM_self m_38;
    float m_50, m_54;
    int m_58;                       // +0x58 second key
    c_Vector3 m_5c;
    c_GAM_self m_68;
    float m_80, m_84;
    int m_88;                       // +0x88
    float m_8c;
    int m_90;
    float m_94;
    int m_98;                       // +0x98
    unsigned int m_9c;
    s_ED_ang m_a0;                  // +0xa0
    s_ED_ang m_b4;                  // +0xb4
};

struct s_ED_hdrOld {                // 0xb4 bytes
    int m_00, m_04;
    char m_08[0x10];
    unsigned int m_18;              // +0x18
    int m_1c, m_20;
    int m_24;                       // +0x24 first key
    c_Vector3 m_28;
    c_GAM_self m_34;
    float m_4c;
    int m_50;                       // +0x50 second key
    c_Vector3 m_54;
    c_GAM_self m_60;
    float m_78;
    int m_7c;                       // +0x7c
    float m_80;
    int m_84;
    float m_88;
    int m_8c;                       // +0x8c
    unsigned int m_90;
    s_ED_oldAng m_94;               // +0x94
    s_ED_oldAng m_a4;               // +0xa4
};

struct s_ED_arr {
    s_ED_arr()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_ED_arr() { delete m_00; }
    int **m_00;
    unsigned int m_04;
    unsigned int m_08;
};

class c_GAM_quad {
public:
    c_GAM_quad();                                   // 0x10020580
    ~c_GAM_quad();                                  // 0x10020590
    int Set3c(unsigned int i, int v);               // 0x10021ce0

    int m_00, m_04, m_08, m_0c;
};

class c_ED_tracks {
public:
    c_ED_tracks(s_ED_hdr *h);
    c_ED_tracks(s_ED_hdrOld *h);
    c_ED_tracks(char *name, s_ED_key *key, int type);
    int AddKey(s_ED_key *in, c_Vector3 *tan);       // 0x10025110
    int AddAng(s_ED_ang *in, c_Vector3 *tan);       // 0x10025b10

    void SetBase(const s_ED_key *k)
    {
        if (k) {
            m_100.m_2c = 1.0f;
            m_100 = *k;
        }
    }
    void SetCur(const s_ED_key *k)
    {
        if (k) {
            m_130.m_2c = 1.0f;
            m_130 = *k;
        }
    }
    void SetAng(const s_ED_ang *a)
    {
        if (a)
            m_160 = *a;
    }
    void SetAng2(const s_ED_ang *a)
    {
        if (a)
            m_174 = *a;
    }
    void SetRate(float f)
    {
        if (f != 0.0f)
            m_19c = f;
    }
    void SetScale(float f) { m_198 = f; }
    void GetKey(unsigned int i, s_ED_key *out)
    {
        if (out && i < m_1b0.m_08)
            *out = *(s_ED_key *)m_1b0.m_00[i];
    }
    void GetAng(unsigned int i, s_ED_ang *out)
    {
        if (out && m_1a4 == 2 && i < m_1bc.m_08)
            *out = *(s_ED_ang *)m_1bc.m_00[i];
    }

    char m_000[0x100];              // +0x000 name
    s_ED_key m_100;                 // +0x100
    s_ED_key m_130;                 // +0x130
    s_ED_ang m_160;                 // +0x160
    s_ED_ang m_174;                 // +0x174
    int m_188, m_18c, m_190;        // +0x188
    int m_194;                      // +0x194
    float m_198;                    // +0x198
    float m_19c;                    // +0x19c
    int m_1a0;                      // +0x1a0
    int m_1a4;                      // +0x1a4
    int m_1a8;                      // +0x1a8
    int m_1ac;                      // +0x1ac
    s_ED_arr m_1b0;                 // +0x1b0
    s_ED_arr m_1bc;                 // +0x1bc
    c_GAM_quad m_1c8;               // +0x1c8
    c_GAM_quad m_1d8;               // +0x1d8
};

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

// STUB: GAME 0x1002af70 frame 0x18 smaller (second unused object), list growth registers
int ED_LoadBAnm(HWND hDlg, char *file)
{
    s_ED_hdr h;
    DWORD got;
    unsigned int i;
    HANDLE f = CreateFileA(file, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (f != INVALID_HANDLE_VALUE) {
        ReadFile(f, &h, 0xc8, &got, 0);
        if (h.m_00 == 0x325f4142 && h.m_04 == 0xc8) {
            c_ED_tracks *t = new c_ED_tracks(&h);
            c_Vector3 tan;
            s_ED_key k;
            for (i = 0; i < h.m_1c; i++) {
                ReadFile(f, &k, 0x30, &got, 0);
                if (h.m_98 & 0x10000) {
                    ReadFile(f, &tan, 0xc, &got, 0);
                    t->AddKey(&k, &tan);
                } else {
                    t->AddKey(&k, 0);
                }
            }
            for (i = 0; i < h.m_1c; i++) {
                c_GAM_self unused;
                t->GetKey(i, &k);
                t->m_1c8.Set3c(i, *(int *)&k.m_2c);
            }
            if (h.m_98 & 2) {
                s_ED_ang a;
                for (i = 0; i < h.m_9c; i++) {
                    ReadFile(f, &a, 0x14, &got, 0);
                    if (h.m_98 & 0x10000) {
                        ReadFile(f, &tan, 0xc, &got, 0);
                        t->AddAng(&a, &tan);
                    } else {
                        t->AddAng(&a, 0);
                    }
                }
                for (i = 0; i < h.m_9c; i++) {
                    t->GetAng(i, &a);
                    t->m_1d8.Set3c(i, *(int *)&a.m_10);
                }
                for (i = 0; i < h.m_9c; i++) {
                    t->GetAng(i, &a);
                    t->m_1d8.Set3c(i, *(int *)&a.m_10);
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

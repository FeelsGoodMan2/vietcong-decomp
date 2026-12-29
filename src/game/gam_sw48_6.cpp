// Swarm 48: track editor dialog, menu item update and spline point add.
#include <windows.h>

__declspec(dllimport) void SNDS_DoTick();
__declspec(dllimport) void COM_SndExt_RenderFramePlayers(float t);
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src);  // 0x10023950
int ED_FillTimeline(HWND h, int type);              // 0x1002b970
extern HANDLE g_1077774c;

class c_GAM_drv7 {
public:
    virtual void Vp0(); virtual void Vp1(); virtual void Vp2(); virtual void Vp3();
    virtual void Vp4(); virtual void Vp5(); virtual void Vp6(); virtual void Vp7();
    virtual void Vp8(); virtual void Vp9(); virtual void Vp10(); virtual void Vp11();
    virtual void Vp12(); virtual void Vp13(); virtual void Vp14(); virtual void Vp15();
    virtual void Vp16(); virtual void Vp17(); virtual void Vp18(); virtual void Vp19();
    virtual void Vp20(); virtual void Vp21(); virtual void Vp22(); virtual void Vp23();
    virtual void Vp24(); virtual void Vp25(); virtual void Vp26(); virtual void Vp27();
    virtual float *GetCamera();                                       // +0x70
    virtual void Vp29(); virtual void Vp30(); virtual void Vp31();
    virtual void Vp32();
    virtual void GetScreen(float *a, float *b, float *c, float *d);   // +0x84
};
extern c_GAM_drv7 *g_1077748c;

struct s_GAM_mat {
    float m[16];
};

struct s_ED_key {
    int m_0;
    float m_4[3];
    float m_10[3];
    float m_1c[3];
    float m_28;
    float m_2c;
};

class c_ED_tracks {
public:
    c_ED_tracks(char *name, s_ED_key *key, int type);   // 0x10023ff0

    int _00[122];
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

static __forceinline void ED_AddPair(s_ED_pairArr &arr, const s_ED_pair &e)
{
    if (arr.m_08 >= arr.m_04)
        if (!arr.Resize(arr.m_04 + 0x40, 1))
            return;
    arr.m_00[arr.m_08].m_00 = e.m_00;
    arr.m_00[arr.m_08].m_04 = e.m_04;
    arr.m_08++;
}

// FUNCTION: GAME 0x1002a790
int GAM_1002a790(HWND hDlg)
{
    int type = 1;
    char name[256];
    GetDlgItemTextA(hDlg, 0x41c, name, sizeof name);
    if (!GAM_StrLen(name))
        return -1;
    s_GAM_mat mat = *(s_GAM_mat *)g_1077748c->GetCamera();
    s_ED_key k;
    k.m_28 = mat.m[3];
    k.m_4[0] = mat.m[0];
    k.m_4[1] = mat.m[1];
    k.m_4[2] = mat.m[2];
    k.m_10[0] = mat.m[9];
    k.m_10[1] = mat.m[10];
    k.m_10[2] = mat.m[11];
    k.m_1c[0] = mat.m[12];
    k.m_1c[1] = mat.m[13];
    k.m_1c[2] = mat.m[14];
    k.m_2c = 1.0f;
    if (IsDlgButtonChecked(hDlg, 0x42e))
        type = 2;
    c_ED_tracks *t = new c_ED_tracks(name, &k, type);
    SendDlgItemMessageA(hDlg, 0x493, LB_SETSEL, 0, -1);
    int i = SendDlgItemMessageA(hDlg, 0x493, LB_ADDSTRING, 0, (LPARAM)name);
    SendDlgItemMessageA(hDlg, 0x493, LB_SETITEMDATA, i, (LPARAM)t);
    SendDlgItemMessageA(hDlg, 0x493, LB_SETSEL, 1, i);
    SendDlgItemMessageA(hDlg, 0x493, LB_SETCARETINDEX, i, 0);
    SendDlgItemMessageA(hDlg, 0x493, 0x19f, 0, 0);
    s_ED_pair e;
    memset(&e, 0, sizeof e);
    ED_AddPair(g_1022456c, e);
    ED_FillTimeline(hDlg, 1);
    return 0;
}

class c_GAM_wndText {
public:
    void SetTextW(const unsigned short *s);         // 0x10002c40
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Move(int x, int y);                // +0x10
    virtual void Size(int w, int h);                // +0x14
    int SetSlot2(unsigned int i, int v);            // 0x10002b40
    int SetBitmapN(class c_GAM_bitmap *src, unsigned int i); // 0x10009f30
};

class c_GAM_bitmap {
public:
    c_GAM_bitmap(char *name);                       // 0x100055c0
    virtual ~c_GAM_bitmap();
    void Release();                                 // 0x100054f0
    void Resize(int w, int h);                      // 0x10005870

    int _04[7];
};

struct s_GAM_itemData {
    int m_00, m_04, m_08, m_0c;
    int m_10;
    unsigned short *m_14;           // +0x14
    char *m_18;                     // +0x18
    int _1c;
    c_GAM_wndText *m_20;            // +0x20
};

struct s_GAM_item {
    int m_00;
    s_GAM_itemData *m_04;
};

struct s_GAM_upd {
    int m_00, m_04, m_08, m_0c;
    int m_10;
    unsigned short *m_14;
    char *m_18;
};

class c_GAM_apiInner {
public:
    int Func_1001bb80(int a, s_GAM_upd *u, int fl);
    void MarkDirty();                               // 0x10003170

    int _00[75];
    s_GAM_item **m_12c;             // +0x12c
    int _130;
    unsigned int m_134;             // +0x134
};

// FUNCTION: GAME 0x1001bb80
int c_GAM_apiInner::Func_1001bb80(int a, s_GAM_upd *u, int fl)
{
    if (m_12c[a] && (unsigned int)a < m_134 && m_12c[a]->m_00 == 3) {
        SNDS_DoTick();
        COM_SndExt_RenderFramePlayers(0.0f);
        float x, y, w, h;
        g_1077748c->GetScreen(&x, &y, &w, &h);
        float sx = w * 0.0009765625f;
        float sy = h * 0.0013020834f;
        MarkDirty();
        s_GAM_itemData *d = m_12c[a]->m_04;
        if (fl & 1) {
            d->m_00 = (int)(u->m_00 * sx);
            d->m_04 = (int)(u->m_04 * sy);
            d->m_20->Move(d->m_00, d->m_04);
        }
        if (fl & 2) {
            if (d->m_14)
                HeapFree(g_1077774c, 0, d->m_14);
            d->m_14 = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_wcslen(u->m_14) * 2 + 2);
            GAM_WcsCpy(d->m_14, u->m_14);
            d->m_20->SetTextW(u->m_14);
        }
        if (fl & 4) {
            d->m_08 = (int)(u->m_08 * sx);
            d->m_0c = (int)(u->m_0c * sy);
            d->m_20->Size(d->m_08, d->m_0c);
        }
        if (fl & 8) {
            if (d->m_18) {
                HeapFree(g_1077774c, 0, d->m_18);
                d->m_18 = 0;
            }
            if (u->m_18) {
                d->m_20->SetSlot2(0, 0);
                d->m_20->SetSlot2(7, 0);
                d->m_20->SetSlot2(4, 0);
                d->m_18 = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(u->m_18) + 1);
                GAM_StrCpy(d->m_18, u->m_18);
                c_GAM_bitmap *bmp = new c_GAM_bitmap(d->m_18);
                bmp->Resize(d->m_08, d->m_0c);
                d->m_20->SetBitmapN(bmp, 0);
                d->m_20->SetBitmapN(bmp, 4);
                d->m_20->SetBitmapN(bmp, 7);
                bmp->Release();
            } else {
                d->m_20->SetBitmapN(0, 0);
            }
        }
        if (fl & 0x10) {
            d->m_10 = u->m_10;
            Sleep(0);
        }
        return 1;
    }
    return 0;
}

struct s_GAM_vec3 {
    float x, y, z;
};

class c_SPL_curve {
public:
    c_SPL_curve(unsigned int n);                    // 0x1001fee0

    s_GAM_vec3 m_00, m_0c, m_18, m_24;
    int m_30;
    unsigned int m_34;
    void **m_38;
    float m_3c;
};

struct s_SPL_arrA {
    c_SPL_curve **m_00;
    unsigned int m_04;
    unsigned int m_08;

    int Resize(unsigned int n, int keep);           // 0x10019990
    void Add(c_SPL_curve *e)
    {
        if (m_08 >= m_04)
            if (!Resize(m_04 + 0x40, 1))
                return;
        m_00[m_08++] = e;
    }
    void AddI(c_SPL_curve *e)
    {
        if (m_08 >= m_04) {
            unsigned int n = m_04 + 0x40;
            if (n != m_04) {
                c_SPL_curve **p;
                if (n) {
                    p = (c_SPL_curve **)operator new(n * 4 + 4);
                    if (!p)
                        return;
                    int c = n < m_04 ? n : m_04;
                    for (int i = 0; i < c; i++)
                        p[i] = m_00[i];
                    if (m_08 > n)
                        m_08 = n;
                } else {
                    p = 0;
                }
                operator delete(m_00);
                m_04 = n;
                m_00 = p;
            }
        }
        m_00[m_08++] = e;
    }
};

class c_SPL_edit {
public:
    int AddPoint(s_GAM_vec3 *p, s_GAM_vec3 *tan);

    int m_00;                       // +0x00
    s_SPL_arrA m_04;                // +0x04
};

// FUNCTION: GAME 0x100215b0
int c_SPL_edit::AddPoint(s_GAM_vec3 *p, s_GAM_vec3 *tan)
{
    switch (m_00) {
    case 0: {
        c_SPL_curve *s = new c_SPL_curve(0x40);
        s->m_00 = *p;
        s->m_0c = *tan;
        m_04.Add(s);
        break;
    }
    case 1:
        m_04.m_00[0]->m_18 = *p;
        m_04.m_00[0]->m_24 = *tan;
        m_04.m_00[0]->m_30 = 0;
        break;
    default: {
        unsigned int n = m_04.m_08;
        c_SPL_curve *s = new c_SPL_curve(0x40);
        s->m_00 = m_04.m_00[n - 1]->m_18;
        s->m_0c = m_04.m_00[n - 1]->m_24;
        s->m_18 = *p;
        s->m_24 = *tan;
        m_04.AddI(s);
        break;
    }
    }
    m_00++;
    return m_00 - 1;
}

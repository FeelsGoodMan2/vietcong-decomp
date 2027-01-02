// Swarm 101, part 5: item states from the net, test dialog, client checks.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

struct c_PHS_do;
struct s_PHS_do_static;
__declspec(dllimport) void PHS_GetObjectStatic(c_PHS_do *o, s_PHS_do_static *s);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);

extern HANDLE g_1077774c;
extern int g_1020da78[0x47];

struct s_GAM_itemSt { int _00[2]; float m_8; float m_c; int m_10; int _14[6]; float m_2c; float m_30, m_34, m_38; float m_3c, m_40, m_44; };
struct s_GAM_dynRec { int _00[3]; s_GAM_itemSt *m_c; };
struct s_GAM_itemEnt {
    unsigned int m_00;
    int m_04;
    int _08[4];
    c_PHS_do *m_18;
    int _1c[4];
    unsigned int m_2c;
    void *m_30;
    int _34;
    int m_38;
};
extern s_GAM_itemEnt **g_106ad2a8;
extern unsigned int g_106aff10;
void GAM_BitGet(unsigned char *buf, unsigned int *pos, void *dst, unsigned int n); // 0x1014b240
unsigned int GAM_BitsToBytes(unsigned int n);       // 0x1014b320
int GAM_1014b340(unsigned char *buf, unsigned int *pos, int bits); // 0x1014b340
char GAM_1014b370(unsigned char *buf, unsigned int *pos, int bits); // 0x1014b370
float GAM_1014b3a0(unsigned char *buf, unsigned int *pos); // 0x1014b3a0
float GAM_ByteToAngle(char b);                      // 0x1014b3f0
float GAM_1014b4f0(unsigned int v, int n, int m);   // 0x1014b4f0

// one coordinate of an item state, sent in 22 bits
static __forceinline float ItemCoord(unsigned int u)
{
    return GAM_1014b4f0(u, 5, 0x10);
}

// FUNCTION: GAME 0x100cd1b0
int GAM_100cd1b0(unsigned char *m, int skip)
{
    unsigned int pos = 8;
    unsigned int count = GAM_1014b340(m, &pos, 8);
    if (!g_1020da78[0] && !skip) {
        for (unsigned int i = 0; i < count; i++) {
            int id = GAM_1014b340(m, &pos, 0x14);
            int st = GAM_1014b340(m, &pos, 1);
            int data = GAM_1014b340(m, &pos, 1);
            s_GAM_itemEnt *e = 0;
            for (unsigned int k = 0; k < g_106aff10; k++) {
                if (g_106ad2a8[k]->m_04 == id) {
                    e = g_106ad2a8[k];
                    break;
                }
            }
            if (e) {
                if (st) {
                    float v = GAM_1014b3a0(m, &pos);
                    s_GAM_dynRec *obj = (s_GAM_dynRec *)e->m_18;
                    s_GAM_itemSt *s = obj->m_c;
                    float *f = &s->m_2c;
                    float dummy[7];
                    if (s->m_2c > 0.0f) {
                        if (s->m_2c < v) {
                            PHS_GetObjectStatic(e->m_18, (s_PHS_do_static *)&s->m_10);
                            s->m_8 = 0;
                            s->m_c = (v - *f) * 1.2f;
                            if (s->m_c > 2.0f) {
                                s->m_c = 1.0f;
                                s->m_8 = 1.0f;
                            }
                        }
                        else {
                            LG(3, "Old ITEM status %2.2f / %2.2f", v, *f);
                            f = dummy;
                        }
                    }
                    else {
                        PHS_GetObjectStatic(e->m_18, (s_PHS_do_static *)&s->m_10);
                        s->m_10 = 0;
                        s->m_c = 1.0f;
                        s->m_8 = 1.0f;
                    }
                    f[0] = v;
                    e->m_38 = 1;
                    f[1] = ItemCoord(GAM_1014b340(m, &pos, 0x16));
                    f[2] = ItemCoord(GAM_1014b340(m, &pos, 0x16));
                    f[3] = ItemCoord(GAM_1014b340(m, &pos, 0x16));
                    if (f[1] < -3.402823466e+38f || f[1] > 3.402823466e+38f || f[2] < -3.402823466e+38f || f[2] > 3.402823466e+38f || f[3] < -3.402823466e+38f || f[3] > 3.402823466e+38f) {
                        COM_message("item status wrong pos");
                    }
                    char c;
                    c = GAM_1014b370(m, &pos, 8);
                    f[4] = GAM_ByteToAngle(c);
                    c = GAM_1014b370(m, &pos, 8);
                    f[5] = GAM_ByteToAngle(c);
                    c = GAM_1014b370(m, &pos, 8);
                    f[6] = GAM_ByteToAngle(c);
                }
                if (data) {
                    unsigned int n = GAM_1014b340(m, &pos, 5);
                    unsigned char tmp[32];
                    GAM_BitGet(m, &pos, tmp, n * 8);
                    if (e->m_2c != n) {
                        if (e->m_30) {
                            HeapFree(g_1077774c, 0, e->m_30);
                            e->m_30 = 0;
                        }
                        e->m_30 = HeapAlloc(g_1077774c, 0, n);
                        e->m_2c = n;
                    }
                    memcpy(e->m_30, tmp, n);
                }
            }
            else {
                if (st)
                    pos = pos + 0x7a;
                if (data) {
                    int n = GAM_1014b340(m, &pos, 5);
                    pos += n * 8;
                }
            }
        }
        return GAM_BitsToBytes(pos);
    }
    else {
        for (unsigned int i = 0; i < count; i++) {
            pos += 0x14;
            int st = GAM_1014b340(m, &pos, 1);
            int data = GAM_1014b340(m, &pos, 1);
            if (st)
                pos += 0x7a;
            if (data) {
                int n = GAM_1014b340(m, &pos, 5);
                pos += n * 8;
            }
        }
    }
    return GAM_BitsToBytes(pos);
}

struct s_GAM_testDlg { HWND m_0, m_4, m_8; };
int GAM_101b2550(char *file, s_GAM_testDlg *dlg, int flags); // 0x101b2550
void GAM_101b36a0(s_GAM_testDlg *dlg);              // 0x101b36a0
void GAM_101b16b0(char *file, s_GAM_testDlg *dlg);  // 0x101b16b0
void GAM_101b1c80(char *file, s_GAM_testDlg *wnd);  // 0x101b1c80

#define GAM_DLG(e) \
    s_GAM_testDlg e; \
    e.m_0 = GetDlgItem(hDlg, 0x49d); \
    e.m_4 = GetDlgItem(hDlg, 0x49e); \
    e.m_8 = GetDlgItem(hDlg, 0x49f)

// FUNCTION: GAME 0x100cd960
int CALLBACK GAM_100cd960(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        CheckDlgButton(hDlg, 0x41d, 1);
        CheckDlgButton(hDlg, 0x41e, 1);
        CheckDlgButton(hDlg, 0x41b, 0);
        SetFocus(GetDlgItem(hDlg, 0x40c));
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 2:
            EndDialog(hDlg, 0);
            break;
        case 0x40c: {
            int flags = 0;
            if (IsDlgButtonChecked(hDlg, 0x41e))
                flags = 1;
            if (IsDlgButtonChecked(hDlg, 0x41b))
                flags += 2;
            GAM_DLG(e);
            GAM_101b2550("wptest.txt", &e, flags);
            break;
        }
        case 0x40d: {
            GAM_DLG(e);
            if (GAM_101b2550("wptest.txt", &e, 0)) {
                MessageBoxA(hDlg, "Place on Ground not possible: Test phase 1 failed", "Error", MB_ICONHAND);
                break;
            }
            GAM_101b36a0(&e);
            break;
        }
        case 0x40e: {
            GAM_DLG(e);
            GAM_101b16b0("baranims_test.txt", &e);
            break;
        }
        case 0x40f: {
            GAM_DLG(e);
            GAM_101b1c80("mprecovers_test.txt", &e);
            break;
        }
        case 0x41d:
            CheckDlgButton(hDlg, 0x41d, 1);
            break;
        }
        break;
    }
    return 0;
}

struct s_GAM_kickRec { int m_id; int _04[15]; };
struct s_GAM_kicks { unsigned int m_num; int _04[2]; s_GAM_kickRec m_rec[64]; };
extern s_GAM_kicks g_107bf210;
class c_GAM_7793b0 {
public:
    void Send(int to, void *msg, int len, int flags); // 0x10149c80
};
extern c_GAM_7793b0 g_107793b0;
class c_GAM_evq;
extern c_GAM_evq *g_1071d050;
extern int *g_107c0fa0;
extern int g_107c0f4c;
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
int GAM_GetImports(char *base, char *name, DWORD **out, int *outn); // 0x1001f580
int GAM_1001fed0(void *p);                          // 0x1001fed0

#pragma pack(push, 1)
struct s_GAM_ansMsg {
    unsigned char m_op;
    unsigned char m_i;
    int m_ok;
    float m_t;
};
#pragma pack(pop)

struct s_GAM_modChk { char *m_0; unsigned char *m_4; int m_8; int _0c; };
class c_GAM_chk {
public:
    void Start();                                   // 0x100d3880
    void Tick(float dt);                            // 0x100d3600
    __forceinline int Check(s_GAM_modChk &c)
    {
        DWORD *p;
        int n;
        if (GAM_GetImports(c.m_0, 0, &p, &n))
            return 0;
        if (n * 4 != c.m_8)
            return 0;
        for (unsigned int k = 0; k < (unsigned int)(n * 4); k++)
            if (c.m_4[k] != ((unsigned char *)p)[k])
                return 0;
        GAM_1001fed0(p);
        return 1;
    }
    s_GAM_modChk m_mod[5];
    float m_50[5];
    float m_64;
    float m_68;
    int _6c[6];
    unsigned int m_84;
    int m_88[64];
};

// STUB: GAME 0x100d3600 register allocation of the inlined module check
void c_GAM_chk::Tick(float dt)
{
    if (g_1020da78[0] && g_1071d050 && dt < 0.5f) {
        if (m_68 > 0.0f) {
            m_68 -= dt;
            if (!(m_68 > 0.0f)) {
                for (unsigned int i = 0; i < m_84; i++) {
                    int id = m_88[i];
                    if (id) {
                        for (unsigned int j = 0; j < g_107bf210.m_num; j++)
                            if (g_107bf210.m_rec[j].m_id == id) {
                                unsigned char msg = 0x1d;
                                g_107793b0.Send(id, &msg, 1, 0);
                                break;
                            }
                    }
                }
                m_84 = 0;
            }
        }
        m_64 -= dt;
        if (!(m_64 > 0.0f)) {
            Start();
            int r = rand();
            m_64 = (r * 6.103701889514923e-05f - 1.0f) * 20.0f + 230.0f;
        }
    }
    for (unsigned int i = 0; i < 5; i++) {
        if (m_mod[i].m_0) {
            if (m_50[i] == 0.0f) {
                if (!g_107c0fa0)
                    return;
                int r = rand();
                m_50[i] = (r * 6.103701889514923e-05f - 1.0f) * 20.0f + 50.0f;
            }
            m_50[i] -= dt;
            if (m_50[i] < 0.0f) {
                int r = rand();
                m_50[i] = r * 3.0518509447574615e-05f * 100.0f + 60.0f;
                s_GAM_ansMsg msg;
                msg.m_ok = Check(m_mod[i]);
                msg.m_op = 0x85;
                msg.m_i = (unsigned char)i;
                msg.m_t = m_50[i];
                GAM_CliSend(g_107c0fa0 && *g_107c0fa0 ? *g_107c0fa0 : g_107c0f4c, &msg, sizeof(msg), 1, 0);
            }
        }
    }
}

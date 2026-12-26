#include <windows.h>
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrLen(const char *s);                      // 0x10023340
extern HANDLE g_1077774c;

class c_GAM_node {
public:
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    int Forward(int code, int a, int b, int c);     // 0x10002520
};
class c_GAM_textNode {
public:
    int GetText(char *buf, unsigned int n);         // 0x1000c450

    int _00[0x41];
    int m_104;
};

__declspec(dllimport) int SNDS_PlaySound(ulong p, ulong id, void *o, ulong a, ulong b, ulong c, ulong d, ulong e);
__declspec(dllimport) int SNDS_Player_RenderFrame(ulong p);
__declspec(dllimport) unsigned int NET_CloseConnection(void *c);
void GAM_100eabc0(int *action, int a);              // 0x100eabc0
extern char *g_1071cba0;
extern ulong g_1071bb64;
extern int *g_1071bbb4, *g_1071bb8c;

class c_GAM_passDlg {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void Close();                           // +0x18
    int OnMsg(int ctl, int msg, int a, int on);     // 0x10104060

    int _04[0x3b];
    c_GAM_node *m_f0;
    int m_f4;
    int _f8[2];
    c_GAM_textNode *m_100;
    int _104[0x15];
    void *m_158;
    int m_15c;
    int _160[2];
    int m_168;
};

// FUNCTION: GAME 0x10104060
int c_GAM_passDlg::OnMsg(int ctl, int msg, int a, int on)
{
    int r = 0;
    switch (msg) {
    case 0x101:
        if (m_15c == 8) {
            if (ctl == (int)m_f0) {
                int len = m_100->m_104;
                if (g_1071cba0) {
                    HeapFree(g_1077774c, 0, g_1071cba0);
                    g_1071cba0 = 0;
                }
                len++;
                g_1071cba0 = (char *)HeapAlloc(g_1077774c, 0, len);
                m_100->GetText(g_1071cba0, len);
                m_15c = 5;
                SNDS_PlaySound(g_1071bb64, 0x2a7, 0, 0, 0, 0, 0, 0);
                SNDS_Player_RenderFrame(g_1071bb64);
                r = 1;
            }
            if (ctl == m_f4) {
                NET_CloseConnection(m_158);
                m_158 = 0;
                if (m_168)
                    GAM_100eabc0(g_1071bbb4, (int)g_1071bb8c);
                Close();
                return 1;
            }
        } else {
            if (ctl == (int)m_f0) {
                if (!m_158) {
                    NET_CloseConnection(0);
                    m_158 = 0;
                }
                if (m_168)
                    GAM_100eabc0(g_1071bbb4, (int)g_1071bb8c);
                Close();
                return 1;
            }
        }
        break;
    case 0x802:
        if (ctl == (int)m_100) {
            if (on)
                m_f0->ClrFlagBits(0x40);
            else
                m_f0->SetFlagBits(0x40);
            return 1;
        }
        break;
    }
    return r;
}

__declspec(dllimport) void *BF_FileCreate(char *name, int mode);
__declspec(dllimport) ulong BF_FileWrite(void *f, void *p, ulong n);
__declspec(dllimport) void BF_FileClose(void *f);

class c_GAM_nodeEx {
public:
    unsigned int GetMode();                         // 0x1000a740
};
class c_GAM_misc {
public:
    float Get104();                                 // 0x10014d10
};
struct s_GAM_ctrRec {
    int m_id;
    int _04[4];
    union { unsigned int m_14; float m_14f; };
};
struct s_GAM_ctrHdr { int m_magic; int m_size; int m_num; };
struct s_GAM_ctrFx { int m_magic; int m_size; int m_ver; unsigned int m_num; };

class c_GAM_10109950 {
public:
    int Func_10109c20(const char *name);            // 0x10109c20

    int find(int id)
    {
        for (unsigned int i = 0; i < 0x3c; i++)
            if (m_2b8[i].m_id == id)
                return i;
        return -1;
    }

    int _00[0xae];
    s_GAM_ctrRec *m_2b8;
    int _2bc;
    unsigned int m_2c0;
    void *m_2c4;
    int _2c8[0x18];
    c_GAM_nodeEx *m_328;
    c_GAM_nodeEx *m_32c;
    int _330[2];
    c_GAM_misc *m_338;
    c_GAM_misc *m_33c;
};

// FUNCTION: GAME 0x10109c20
int c_GAM_10109950::Func_10109c20(const char *name)
{
    int len = GAM_StrLen(name);
    if (!len)
        return -1;
    char path[0x104];
    GAM_ZeroMem(path, 0x104);
    GAM_StrCpy(path, "cfg\\");
    int l = GAM_StrLen("cfg\\");
    GAM_StrCpy(path + l, name);
    l += len;
    GAM_StrCpy(path + l, ".ctr");
    void *f = BF_FileCreate(path, 1);
    if (!f)
        return -1;
    s_GAM_ctrHdr h;
    h.m_magic = 0x43545253;
    h.m_size = 0xc;
    h.m_num = 0x3c;
    BF_FileWrite(f, &h, 0xc);
    int i = find(0x28);
    m_2b8[i].m_14 = m_328->GetMode();
    i = find(0x29);
    m_2b8[i].m_14 = m_32c->GetMode();
    i = find(0x2a);
    m_2b8[i].m_14f = m_338->Get104();
    i = find(0x2b);
    m_2b8[i].m_14f = m_33c->Get104();
    BF_FileWrite(f, m_2b8, h.m_num * sizeof(s_GAM_ctrRec));
    s_GAM_ctrFx x;
    x.m_magic = 0x78686663;
    x.m_ver = 1;
    x.m_size = 0x10;
    x.m_num = m_2c0;
    BF_FileWrite(f, &x, 0x10);
    if (x.m_num)
        BF_FileWrite(f, m_2c4, x.m_num * 4);
    BF_FileClose(f);
    return 0;
}

struct s_SNDS_SoundParams { int m_0, m_4; float m_8, m_c, m_10, m_14; };
struct s_SNDS_BufferFormat { int m_0, m_4, m_8, m_c; };
__declspec(dllimport) int SNDS_GetSoundInfo(ulong id, s_SNDS_SoundParams *p);
__declspec(dllimport) int SNDS_PlayBuffer(ulong a, ulong id, void *p, ulong b, ulong c, s_SNDS_BufferFormat *f, ulong n);
unsigned int GAM_10023a30();                        // 0x10023a30
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
extern int g_1071d020, g_1071cbd8;
extern unsigned int g_1071d01c, g_1071cee8;
extern float g_1071cdbc, g_1071cdc0;
extern int g_1071cdc4;
extern char g_1021e8fc[];

struct s_GAM_info3 { int m_0; int m_4; int _08[3]; };
struct s_GUI_bmpSet;
class c_GAM_info {
public:
    int GetInfo(s_GAM_info3 *out);                  // 0x10004390
};
class c_GUI_picS {
public:
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170
};
class c_GUI_wndR {
public:
    int OnMsg(int msg, unsigned int a, int b);      // 0x10001b70
};
struct s_GAM_two { int a, b; };

class c_GAM_voiceWnd : public c_GUI_wndR {
public:
    int OnMsg(int msg, unsigned int a, int b);      // 0x1010ea10

    int _00[60];
    int m_f0;
    ulong m_f4;
    ulong m_f8;
    int m_fc;
    int _100[6];
    unsigned int m_118;
    int _11c[3];
    int m_128[3];
    int m_134;
    unsigned int m_138;
    int m_13c;
    unsigned int m_140;
    int _144[0x23];
    void *m_1d0;
};

// STUB: GAME 0x1010ea10 register allocation
int c_GAM_voiceWnd::OnMsg(int msg, unsigned int a, int b)
{
    if (msg == 0x25) {
    s_SNDS_BufferFormat fmt;
    s_SNDS_SoundParams sp;
    s_GAM_info3 info;
    s_GAM_two two;
    if (!g_1071d020 && g_1071d01c > 0) {
        if (g_1071cee8 < GAM_10023a30()) {
            GAM_ZeroMem(&fmt, sizeof(fmt));
            fmt.m_0 = m_f0;
            fmt.m_4 = 0x10;
            fmt.m_8 = 1;
            fmt.m_c = 0x8c;
            SNDS_GetSoundInfo(0x14d, &sp);
            g_1071cdc0 = sp.m_8 * 0.370370358f;
            g_1071cdc4 = 0x14d;
            g_1071cdbc = 0;
            g_1071d020 = 1;
            g_1071cbd8 = 1;
            SNDS_PlayBuffer(m_f8, 0x14d, (void *)0x40000009, 0, 0x8000ffff, &fmt, 1);
        }
    }
    SNDS_Player_RenderFrame(m_f4);
    SNDS_Player_RenderFrame(m_f8);
    if (m_fc) {
        if (m_13c) {
            if (a > m_140) {
                m_140 = a + 300;
                GAM_ZeroMem(&info, sizeof(info));
                info.m_0 = 0;
                info.m_4 = m_128[m_138];
                if (++m_138 >= 3)
                    m_138 = 0;
                ((c_GUI_picS *)m_1d0)->SetBitmap((s_GUI_bmpSet *)&info);
            }
        } else {
            ((c_GAM_info *)m_1d0)->GetInfo(&info);
            if (info.m_4 != m_134) {
                GAM_ZeroMem(&info, sizeof(info));
                info.m_0 = 0;
                info.m_4 = m_134;
                ((c_GUI_picS *)m_1d0)->SetBitmap((s_GUI_bmpSet *)&info);
            }
        }
    }
    if (m_118 && m_118 < GAM_10023a30()) {
        two.a = 0;
        two.b = 0;
        m_118 = GAM_10023a30() + 2000;
        unsigned short *w = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_StrLen(g_1021e8fc) * 2 + 2);
        GAM_StrToWcs(w, g_1021e8fc);
        ((c_GAM_node *)this)->Forward(0x2a, (int)&two, (int)w, 0);
        if (w)
            HeapFree(g_1077774c, 0, w);
        m_118 = 0;
    }
    return 0;
    }
    return c_GUI_wndR::OnMsg(msg, a, b);
}

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};
class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    float Get_fc();                                 // 0x1018ba30

    int _00[5];
    int m_14;
    int _18[6];
    float m_30;
};
class c_GAM_drvVp {
public:
#define V(n) virtual void v##n();
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32)
    virtual void GetRect(float *x, float *y, float *w, float *h); // +0x84
#undef V
};
extern c_GAM_drvVp *g_1077748c;

struct s_GAM_m16 { float m[16]; };
inline c_Vector3 GAM_MapMul(const c_Vector3 &v, const s_GAM_m16 *m)
{
    if (!m)
        return v;
    float w = 1.0f / (v.z * m->m[11] + v.x * m->m[3] + v.y * m->m[7] + m->m[15]);
    return c_Vector3((v.z * m->m[8] + v.x * m->m[0] + v.y * m->m[4] + m->m[12]) * w,
                     (v.z * m->m[9] + v.x * m->m[1] + v.y * m->m[5] + m->m[13]) * w,
                     (v.x * m->m[2] + v.y * m->m[6] + v.z * m->m[10] + m->m[14]) * w);
}

// STUB: GAME 0x10113e80 matrix propagation and x87 order
void GAM_MapToScreen(c_GAM_player *p, c_Vector3 *pos, float s, float *out)
{
    c_Vector3 d = *pos;
    c_Vector3 q = p->Get_d0();
    d.x = d.x - q.x;
    d.y = d.y - q.y;
    d.z = d.z - q.z;
    float a = p->Get_fc();
    if (p->m_14)
        a += p->m_30;
    float ang = (float)atan2(d.x, d.y) - a;
    s_GAM_m16 m;
    memset(&m, 0, sizeof(m));
    memset(&m, 0, sizeof(m));
    float c = (float)cos(ang);
    float sn = (float)sin(ang);
    m.m[0] = c;
    m.m[1] = -sn;
    m.m[4] = sn;
    m.m[5] = c;
    m.m[10] = 1.0f;
    m.m[15] = 1.0f;
    c_Vector3 v(0.0f, 24.0f, 0.0f);
    if (!(s < 0.0f))
        v.y = 17.0f;
    c_Vector3 r = GAM_MapMul(v, &m);
    float x, y, w, h;
    g_1077748c->GetRect(&x, &y, &w, &h);
    float t = h * 0.05f * 1.2f;
    out[0] = x + w - t + r.x;
    out[1] = t - r.y;
}

class c_GAM_style8 {
public:
    int GetMetric(unsigned int id, void *out);      // 0x10003320
};
class c_GAM_fwd {
public:
    int Func_10007680(unsigned short *s, RECT *r, int f); // 0x10007680
};
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
extern int g_1071bb50;
extern unsigned int g_1071bac0, g_1071bafc;
extern int g_1071c88c, g_1071bc00;
struct s_GAM_rc { int x, y, w, h; };

class c_GAM_w8974 {
public:
    void Layout();                                  // 0x10100fe0

    int _00[5];
    int m_14;
    int m_18;
    int _1c;
    c_GAM_style8 *m_20;
    int _24[0x1c];
    c_GAM_fwd *m_94;
    int _98[0x1f];
    s_GAM_rc m_114;
    s_GAM_rc m_124;
    s_GAM_rc m_134;
    s_GAM_rc m_144;
    s_GAM_rc m_154;
    s_GAM_rc m_164;
    s_GAM_rc m_174;
    s_GAM_rc m_184;
    s_GAM_rc m_194;
    s_GAM_rc m_1a4;
    int _1b4;
    int m_1b8;
};

// STUB: GAME 0x10100fe0 store order
void c_GAM_w8974::Layout()
{
    int fh;
    m_20->GetMetric(0x16, &fh);
    int x = m_14 - (g_1071bb50 * 2 + 2) - g_1071bac0;
    int w = x - g_1071c88c + 1;
    m_114.x = 0;
    m_114.y = 0;
    m_114.w = w + 1;
    m_114.h = fh;
    RECT rc;
    GAM_ZeroMem(&rc, sizeof(rc));
    m_94->Func_10007680(WTXT_Get(0x1791), &rc, 5);
    m_124.x = w;
    m_124.y = 0;
    m_124.w = rc.right + fh;
    m_124.h = fh;
    m_154.x = w;
    m_154.y = fh - 1;
    m_154.w = g_1071c88c;
    m_154.h = g_1071bc00;
    m_134.x = w;
    m_134.y = m_154.y + m_154.h - 1;
    m_134.w = m_154.w;
    m_134.h = m_18 - m_134.y;
    m_144.x = m_124.w + m_124.x - 1;
    m_144.y = 0;
    m_144.w = m_14 - m_144.x;
    m_144.h = fh;
    m_164.x = x;
    m_164.y = fh - 1;
    m_164.w = m_14 - x;
    m_164.h = m_18 - m_164.y;
    m_174.x = g_1071bb50 + 1;
    m_174.y = m_164.h - g_1071bafc - g_1071bb50 - 1;
    m_174.w = g_1071bac0;
    m_174.h = g_1071bafc;
    m_194 = m_174;
    m_194.y += -1 - g_1071bafc - g_1071bb50;
    if (!m_1b8) {
        m_184 = m_194;
        m_184.y = g_1071bb50 + 1;
    }
    m_1a4.x = 0;
    m_1a4.y = m_114.h - 1;
    m_1a4.w = m_114.w;
    m_1a4.h = m_18 - m_1a4.y;
}

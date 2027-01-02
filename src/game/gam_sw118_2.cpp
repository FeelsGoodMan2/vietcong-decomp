#include <windows.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};

struct s_REN_spwiz {
    float m_0, m_4, m_8, m_c;
};
__declspec(dllimport) void REN_SetSpWiz(s_REN_spwiz *s);

extern HANDLE g_1077774c;

struct s_GAM_camS {
    float m_0, m_4, m_8;
    float _0c[6];
    float m_24, m_28, m_2c;
    float _30[4];
};

class c_GAM_drv118 {
public:
#define V(n) virtual void v##n();
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27)
    virtual s_GAM_camS *GetCam();                   // +0x70
    V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39)
    V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47) V(48) V(49)
    V(50) V(51) V(52) V(53) V(54) V(55) V(56) V(57) V(58) V(59)
    V(60) V(61) V(62) V(63) V(64) V(65) V(66) V(67) V(68) V(69)
    V(70) V(71) V(72) V(73) V(74) V(75) V(76) V(77) V(78) V(79)
    V(80) V(81) V(82) V(83) V(84) V(85) V(86) V(87) V(88) V(89)
    V(90) V(91) V(92) V(93) V(94) V(95) V(96) V(97) V(98) V(99)
    V(100) V(101) V(102) V(103) V(104) V(105) V(106) V(107) V(108) V(109)
    V(110) V(111) V(112) V(113) V(114) V(115) V(116) V(117) V(118) V(119)
    V(120) V(121) V(122) V(123) V(124) V(125) V(126) V(127) V(128) V(129)
    V(130) V(131) V(132) V(133) V(134) V(135) V(136) V(137) V(138) V(139)
    V(140) V(141) V(142) V(143) V(144) V(145) V(146) V(147) V(148) V(149)
    V(150) V(151) V(152) V(153) V(154) V(155) V(156) V(157) V(158) V(159)
    V(160) V(161)
    virtual void SetBlur(int *p);                   // +0x288
#undef V
};
extern c_GAM_drv118 *g_1077748c;

class c_GAM_speedFx {
public:
    void Tick(float dt);                            // 0x100d9a60

    int m_0;
    float m_4;
    float m_8;
    float m_c;
    float m_10;
    float m_14;
    int m_18;
    int m_1c;
    float m_20;
    float m_24;
    float m_28;
    s_GAM_camS m_cam;                               // +0x2c, 0x40 bytes
    float m_6c;
    float m_70;
    float m_74;
    float m_78;
};

// STUB: GAME 0x100d9a60 register and stack order
void c_GAM_speedFx::Tick(float dt)
{
    if (!m_0 || dt == 0.0f)
        return;
    m_70 += dt;
    m_74 += 1.0f;
    if (m_70 > 0.5f) {
        float r = m_74 / m_70;
        m_70 = 0;
        m_74 = 0;
        m_78 = r;
    }
    m_28 *= (float)pow(0.5, dt);
    float a = m_4 + 0.5f;
    if (m_28 > 0.05f) {
        float x = 1.05f - m_28;
        if (x < 0.2f)
            x = 0.2f;
        m_14 = x * a;
        m_10 = a;
    } else {
        m_10 = a;
        m_14 = a;
    }
    float v = 100.0f - m_28 * 80.0f;
    if (v < 30.0f)
        v = 30.0f;
    m_18 = (int)v;
    s_GAM_camS *cam = g_1077748c->GetCam();
    c_Vector3 old = *(c_Vector3 *)&m_cam;
    float x = cam->m_0 - old.x;
    float y = cam->m_4 - old.y;
    float z = cam->m_8 - old.z;
    m_20 = (float)sqrt(x * x + y * y + z * z) / dt;
    m_6c += dt;
    if (m_6c > 0.1f) {
        float c = (float)fabs(m_cam.m_2c - cam->m_2c);
        float b = (float)fabs(m_cam.m_28 - cam->m_28);
        m_6c = 0;
        float s = c + b;
        s += (float)fabs(m_cam.m_24 - cam->m_24);
        m_24 = s + s;
    }
    m_8 = 1.0f;
    m_c = (2.0f - m_4) + m_24 * 0.5f;
    if (m_4 < 0.1f)
        m_1c = 0;
    else
        m_1c = m_4 * 0.1f + m_24 * 0.2f < 0.3f;
    float k = m_c;
    m_cam = *cam;
    s_REN_spwiz sp;
    sp.m_0 = 1.0f;
    sp.m_4 = 1.0f;
    sp.m_8 = k;
    sp.m_c = k * k;
    REN_SetSpWiz(&sp);
    int on = m_1c;
    if (g_1077748c)
        g_1077748c->SetBlur(&on);
}

__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) int INP_GetKey(ulong k);

class c_GAM_wnode {
public:
    struct s_GAM_mat44 GetWorld();                  // 0x10032ee0
    int _00[3];
    float m_c[16];
};
struct s_GAM_mat44 { float m[4][4]; };
struct s_GAM_hvec;
c_Vector3 GAM_Dehomogenize(const s_GAM_hvec *h);    // 0x100499d0

struct s_GAM_capBody { int m_0; c_GAM_wnode *m_4; };
struct s_GAM_capRef { s_GAM_capBody *m_0; };
struct s_GAM_capPly { int _00[5]; int m_14; s_GAM_capRef *m_18; };
extern s_GAM_capPly *g_1080d458;

int GAM_AskWayFile(char *name);                     // 0x100d1040
FILE *GAM_FOpen(const char *name, const char *mode);                // 0x101d5e87
int GAM_FClose(void *f);                            // 0x101d5cc2
unsigned int ED_fwrite(const void *p, unsigned int size, unsigned int n, FILE *f); // 0x101d6b24

struct s_GAM_pt2 { float x, y; };

class c_GAM_d6d8 {
public:
    void Tick(float dt);                            // 0x100d1100

    int m_0;
    float m_4;
    int m_8;
    int m_c;
    s_GAM_pt2 *m_10;
};

inline c_Vector3 GAM_CapPos(c_GAM_wnode *n)
{
    float *m = n->m_c;
    if (!m)
        return c_Vector3(0.0f, 0.0f, 0.0f);
    float f = 1.0f / m[15];
    return c_Vector3(f * m[12], f * m[13], f * m[14]);
}

static __forceinline c_Vector3 GAM_CapMatPos(const float *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float f = 1.0f / m[15];
    v.x = f * m[12];
    v.y = f * m[13];
    v.z = f * m[14];
    return v;
}
// The matrix position is valid only after GetWorld() has refreshed the node.
static __forceinline c_Vector3 GAM_GetBodyPos(c_GAM_wnode *n)
{
    n->GetWorld();
    return GAM_CapMatPos(n->m_c);
}
static __forceinline c_Vector3 GAM_GetPlayerPos(c_GAM_wnode *n)
{
    n->GetWorld();
    return GAM_Dehomogenize((s_GAM_hvec *)n->m_c);
}

// FUNCTION: GAME 0x100d1100
void c_GAM_d6d8::Tick(float dt)
{
    if (!m_0)
        return;
    if (g_1080d458) {
        c_Vector3 pos;
        switch (g_1080d458->m_14) {
        case 2: {
            pos = GAM_GetBodyPos(g_1080d458->m_18->m_0->m_4);
            break;
        }
        case 1: {
            pos = GAM_GetPlayerPos(g_1080d458->m_18->m_0->m_4);
            break;
        }
        default:
            goto save;
        }
        if (!m_8) {
            s_GAM_pt2 *d = m_10;
            d->x = pos.x;
            d->y = pos.y;
            m_8 = 1;
        } else {
            s_GAM_pt2 p;
            p.x = pos.x;
            p.y = pos.y;
            s_GAM_pt2 q = m_10[m_8 - 1];
            float x = p.x - q.x;
            float y = p.y - q.y;
            if ((float)sqrt(x * x + y * y) > m_4) {
                m_10[m_8] = p;
                m_8++;
            }
        }
        OSI_Set("datas: %d   Press NumLock to end the capture", m_8);
        if (!INP_GetKey(0x45))
            return;
    }
save:
    char name[256];
    name[0] = 0;
    if (GAM_AskWayFile(name) && m_8) {
        SetFileAttributesA(name, 0x80);
        FILE *f = GAM_FOpen(name, "wb");
        ED_fwrite(&m_8, 1, 4, f);
        ED_fwrite(m_10, 8, m_8, f);
        GAM_FClose(f);
    }
    if (m_10) {
        HeapFree(g_1077774c, 0, m_10);
        m_10 = 0;
    }
    m_0 = 0;
}

struct s_BF_BF { void *m_0; int _04[17]; };
struct s_BF_FindFile { int _00[4]; };
__declspec(dllimport) void *BF_FileOpen(char *name, ulong flags, int x);
__declspec(dllimport) void *BF_FileOpen(char *name, ulong flags);
__declspec(dllimport) int BF_GetFileInfo(void *h, s_BF_BF *info);
__declspec(dllimport) void BF_FileClose(void *h);
__declspec(dllimport) ulong BF_FileRead(void *h, void *p, ulong n);
__declspec(dllimport) char *BF_FindFirstFile(char *mask, int flags, s_BF_FindFile *ff);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *ff);
__declspec(dllimport) void BF_FindFileStop(s_BF_FindFile *ff);
__declspec(dllimport) int CRPT_DeCryptData(unsigned char *in, ulong n, unsigned char *out, ulong *outLen, char *key);

// FUNCTION: GAME 0x100d3be0
int GAM_LoadProfile(char *a, char *b, void *c, char *name)
{
    if (!name)
        name = "ini\\crpt\\beta_public.key";
    void *h = BF_FileOpen(name, 0, 0);
    if (h) {
        s_BF_BF info;
        BF_GetFileInfo(h, &info);
        BF_FileClose(h);
        if (info.m_0 != h) {
            s_BF_FindFile ff;
            unsigned char out[0x80];
            char *f = BF_FindFirstFile("beta\\*.crd", 0, &ff);
            while (f) {
                void *h2 = BF_FileOpen(f, 0);
                if (h2) {
                    unsigned char data[0x80];
                    ulong len;
                    BF_FileRead(h2, data, 0x80);
                    BF_FileClose(h2);
                    len = 0x80;
                    if (CRPT_DeCryptData(data, 0x80, out, &len, name) && len == 0x64) {
                        unsigned int i = out[0];
                        if (i <= 0x32) {
                            if (a)
                                strcpy(a, (char *)out + 1);
                            i += 2;
                            unsigned int l = out[i];
                            i++;
                            if (l <= 0x32) {
                                if (b)
                                    strcpy(b, (char *)out + i);
                                i = i + l + 1;
                                while (1) {
                                    if (i >= 0x64) {
                                        BF_FindFileStop(&ff);
                                        if (c)
                                            memcpy(c, out, 0x64);
                                        return 1;
                                    }
                                    if (out[i] != i)
                                        break;
                                    i++;
                                }
                            }
                        }
                    }
                }
                f = BF_FindNextFile(&ff);
            }
            if (a)
                a[0] = 0;
        }
    }
    return 0;
}

struct s_ED_bound { float m_0, m_4, m_8, m_c, m_10, m_14; };
struct s_NOD;
void ED_AddBound(s_NOD *n, s_ED_bound *b, s_GAM_mat44 *inv); // 0x10043780
struct s_GAM_effSph { int m[6]; };
void GAM_CollectEffSph(void *node, s_GAM_effSph *out, unsigned int *n); // 0x10087990

struct s_GAM_effList { unsigned int m_0; s_GAM_effSph *m_4; };

class c_GAM_GROW_type {
public:
    void Func_100dbfc0(unsigned int i);             // 0x100dbfc0

    int m_0, m_4;
    s_NOD **m_8;
    int m_c;
    float *m_10;
    s_GAM_effList **m_14;
};

// STUB: GAME 0x100dbfc0 x87 order of the maxima
void c_GAM_GROW_type::Func_100dbfc0(unsigned int i)
{
    s_GAM_mat44 mat;
    s_ED_bound bb;
    memset(&mat, 0, sizeof(mat));
    mat.m[3][3] = 1.0f;
    mat.m[2][2] = 1.0f;
    mat.m[1][1] = 1.0f;
    mat.m[0][0] = 1.0f;
    bb.m_10 = 3.40282347e+38f;
    bb.m_8 = 3.40282347e+38f;
    bb.m_0 = 3.40282347e+38f;
    bb.m_14 = -3.40282347e+38f;
    bb.m_c = -3.40282347e+38f;
    bb.m_4 = -3.40282347e+38f;
    ED_AddBound(m_8[i], &bb, &mat);
    float x0 = (float)fabs(bb.m_0);
    float x1 = (float)fabs(bb.m_4);
    float mx = x0 > x1 ? x0 : x1;
    float y0 = (float)fabs(bb.m_8);
    float y1 = (float)fabs(bb.m_c);
    float my = y0 > y1 ? y0 : y1;
    float z0 = (float)fabs(bb.m_10);
    float z1 = (float)fabs(bb.m_14);
    float mz = z0 > z1 ? z0 : z1;
    m_10[i] = (float)sqrt(my * my + mz * mz + mx * mx);
    unsigned int n = 0;
    GAM_CollectEffSph(m_8[i], 0, &n);
    if (n > 0) {
        m_14[i] = (s_GAM_effList *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_effList));
        m_14[i]->m_0 = n;
        m_14[i]->m_4 = (s_GAM_effSph *)HeapAlloc(g_1077774c, 0, m_14[i]->m_0 * sizeof(s_GAM_effSph));
        n = 0;
        GAM_CollectEffSph(m_8[i], m_14[i]->m_4, &n);
    }
}

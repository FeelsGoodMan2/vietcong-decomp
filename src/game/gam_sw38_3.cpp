// Multiplayer player reset and state copy, fly-by camera, group formations, list compare, adapter caps, friend shots.
#include <windows.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3 &operator+=(c_Vector3 b)
    {
        x = b.x + x;
        y = b.y + y;
        z = b.z + z;
        return *this;
    }
};
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float GAM_F(float f) { return f; }
inline int GAM_I(int i) { return i; }
inline float GAM_Rnd(float r) { return (rand() * 6.103701889514923e-05f - 1.0f) * r; }

struct s_sphere { c_Vector3 m_pos; float m_r; };
struct s_COL_obj;
struct s_COL_obj_init_info { int m_0; int m_4; s_sphere *m_8; };
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) s_COL_obj *COL_OBJ_Create(s_COL_obj_init_info *i);
__declspec(dllimport) void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out);

extern HANDLE g_1077774c;
extern int g_10777d28;
extern void *g_1020da84;
extern s_COL_obj *g_107781a0;

struct s_GAM_wpnDef;
class c_GAM_weapon {
public:
    int Check();                                    // 0x101c7950
};
struct s_GAM_zone { int _00[4]; int m_10; int _14[2]; };
struct s_GAM_health {
    int _00[2];
    float m_8;
    int _0c[3];
    unsigned int m_18;
    s_GAM_zone *m_1c;
};
struct s_GAM_seat { int _00[39]; float m_9c; float m_a0; int _a4[9]; unsigned char m_c8; };
class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    float Get_fc();                                 // 0x1018ba30
    float Get_f4();                                 // 0x1018ba40
    c_Vector3 GetViewOffset(float t, int a);        // 0x1018be50
    int Get_328State();                             // 0x1018c890
    c_GAM_weapon *EnsureWeapon();                   // 0x1018d510
    int GetSneakNormals(char *out);                 // 0x10187c80
    int m_0;
    int _04;
    int m_8;
    int _0c[2];
    int m_14;
    s_GAM_seat *m_18;
    int _1c[6];
    c_Vector3 m_34;
    int _40[0x22];
    unsigned int m_c8;
    int m_cc;
    c_Vector3 m_d0;
    int _dc[7];
    float m_f8;
    int _fc;
    float m_100;
    float m_104;
    int _108[0x72];
    s_GAM_health *m_2d0;
    int _2d4[0x15];
    float m_328;
    int _32c[0x48];
    int m_44c;
    int _450[0x76];
    int m_628;
    int m_62c;
};

class c_GAM_link {
public:
    void Init(void *net, int id, int a);            // 0x10164c20
    int _00[15];
};
struct s_GAM_mpView { float m_0; int _04[3]; int m_10; int m_14; int _18[3]; };
struct s_GAM_mpHist {
    void *m_0;
    int m_4[100];
    int m_194[16];
    int m_1d4;
    int _1d8[2];
    int m_1e0;
    int _1e4[16];
    int m_224;
    int _228[0x20];
    int m_2a8;
};
class c_GAM_mpPl {
public:
    void Reset();
    void CreatePl();                                // 0x101577d0
    void SendState();
    int m_id;
    int _04;
    int m_8;
    int _0c;
    int m_10;
    int _14[3];
    int m_20;
    int _24[0x29];
    int m_c8;
    int _cc[10];
    c_GAM_player *m_ply;            // +0xf4
    int _f8[4];
    float m_108;
    int m_10c;
    int _110[0x54];
    int m_260;
    int _264[2];
    int m_26c;
    int m_270;
    int _274[3];
    float m_280;
    int m_284;
    unsigned char m_288;
    float m_28c;
    float m_290;
    c_Vector3 m_294;
    float m_2a0;
    float m_2a4;
    float m_2a8;
    float m_2ac;
    int _2b0;
    float m_2b4;
    int _2b8;
    unsigned char m_2bc;
    unsigned short m_2be;
    unsigned short m_2c0;
    unsigned short m_2c2;
    char m_2c4;
    char _2c5[9];
    char m_2ce[10];
    float m_2d8;
    int _2dc;
    int m_2e0[0xa10];
    char m_2b20[0x40];
    int _2b60[0x87];
    int m_2d7c[4];
    int _2d8c[0x79];
    float m_2f70;
    int m_2f74;
    int m_2f78;
    int _2f7c;
    int m_2f80;
    float m_2f84;
    int _2f88;
    c_GAM_link m_link;              // +0x2f8c
    int _2fc8[7];
    char m_2fe4;
    int _2fe8[8];
    int m_3008[2];
    int m_3010;
    int _3014[7];
    s_GAM_mpView *m_3030;
    s_GAM_mpHist m_3034;
};

// FUNCTION: GAME 0x10157690
void c_GAM_mpPl::Reset()
{
    m_8 = 1;
    memset(m_2d7c, 0, sizeof(m_2d7c));
    m_26c |= 4;
    m_270 = 0;
    m_link.Init(g_1020da84, m_id, 0);
    CreatePl();
    if (!m_260) {
        if (g_10777d28 == 1 && m_10 != 2)
            m_20 = 2;
        else
            m_20 = 3;
    }
    m_10c = 0;
    m_2f70 = 1.0f;
    m_2f74 = 0;
    m_2f78 = 0;
    m_2f80 = 0;
    m_2f84 = 0.5f;
    m_c8 = -1;
    m_2fe4 = 1;
    memset(m_3008, 0, sizeof(m_3008));
    m_3010 = 0;
    if (m_10 == 4 || m_10 == 1) {
        s_GAM_mpView *v = (s_GAM_mpView *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_mpView));
        m_3030 = v;
        v->m_0 = 1.0f;
        v->m_10 = 0;
        v->m_14 = 0;
    } else
        m_3030 = 0;
    m_3034.m_0 = this;
    memset(m_3034.m_4, 0, sizeof(m_3034.m_4));
    memset(m_3034.m_194, 0, sizeof(m_3034.m_194));
    m_3034.m_1d4 = 0;
    m_3034.m_1e0 = 0;
    m_3034.m_224 = 0;
    m_3034.m_2a8 = 0;
}

// FUNCTION: GAME 0x10152400
void c_GAM_mpPl::SendState()
{
    c_GAM_player *p = m_ply;
    if (m_280 < m_108) {
        m_26c |= 2;
        for (unsigned int k = 0; k < 64; k++)
            m_2b20[k] = 1;
        m_294 = p->Get_d0();
        m_280 = m_108;
        m_284 = p->m_0;
        m_2a0 = p->Get_f4();
        m_2a4 = GAM_F(p->m_f8);
        m_2a8 = p->Get_fc();
        m_2ac = GAM_F(p->m_100);
        m_2b4 = GAM_F(p->m_104);
        m_2bc = p->m_628;
        m_2be = p->m_62c;
        m_2c0 = GAM_I(p->m_44c);
        if (p->EnsureWeapon())
            m_2c4 = p->EnsureWeapon()->Check() != 0;
        else
            m_2c4 = 0;
        m_2c2 = p->Get_328State();
        m_2d8 = p->m_2d0->m_8;
        if (p->m_14 == 4) {
            m_288 = p->m_18->m_c8;
            m_28c = GAM_F(p->m_18->m_9c);
            m_290 = GAM_F(p->m_18->m_a0);
        } else
            m_288 = 0;
        p->GetSneakNormals(m_2ce);
        for (unsigned int i = 0; i < p->m_2d0->m_18; i++)
            m_2e0[i] = p->m_2d0->m_1c[i].m_10;
    }
}

struct s_GAM_mat4 {
    float m[16];
    s_GAM_mat4() {}
    s_GAM_mat4(const s_GAM_mat4 &a) { memcpy(this, &a, sizeof(*this)); }
};
s_GAM_mat4 GAM_MatMul(s_GAM_mat4 a, s_GAM_mat4 b);  // 0x10033250
s_GAM_mat4 GAM_RotZ(float a);                       // 0x100d6f60
void GAM_Get3pvCamera(c_GAM_player *pl, s_GAM_mat4 *m, c_Vector3 *pos, c_Vector3 *look, float dist); // 0x1012e570
static __forceinline s_GAM_mat4 GAM_Ident4()
{
    s_GAM_mat4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        r.m[i * 5] = 1.0f;
    return r;
}
static __forceinline s_GAM_mat4 GAM_RotX(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    s_GAM_mat4 m = GAM_Ident4();
    m.m[5] = c;
    m.m[10] = c;
    m.m[6] = -s;
    m.m[9] = s;
    return m;
}

class c_GAM_specCam {
public:
    c_Vector3 Get(c_GAM_player *pl, float a, c_Vector3 *look);
};

// FUNCTION: GAME 0x10132360
c_Vector3 c_GAM_specCam::Get(c_GAM_player *pl, float a, c_Vector3 *look)
{
    c_Vector3 l, p;
    s_GAM_mat4 m;
    if (!g_107781a0) {
        s_COL_obj_init_info info;
        info.m_4 = 1;
        info.m_8 = (s_sphere *)HeapAlloc(g_1077774c, 0, sizeof(s_sphere));
        info.m_8->m_pos.z = 0.0f;
        info.m_8->m_pos.y = 0.0f;
        info.m_8->m_pos.x = 0.0f;
        info.m_8->m_r = 0.2f;
        info.m_0 = 1;
        g_107781a0 = COL_OBJ_Create(&info);
    }
    m = GAM_MatMul(GAM_RotZ(a), GAM_RotX(0.3f));
    LG(3, "Get:");
    GAM_Get3pvCamera(pl, &m, &p, &l, 2.0f);
    if (look)
        *look = l;
    return p;
}

struct s_GAM_formPt { float m_0; float m_4; c_Vector3 m_8; };
class c_GAM_PLAY_groupI {
public:
    void Func_100c7010();
    void SetTriple(int idx, void *a, void *b, void *c, int n); // 0x100c7c70
};

// STUB: GAME 0x100c7010 register rotation in the second loop
void c_GAM_PLAY_groupI::Func_100c7010()
{
    int a[6];
    int b[6];
    s_GAM_formPt f[6];
    f[0].m_0 = 0.0f;
    f[1].m_0 = 5.0f;
    f[2].m_0 = 1.5f;
    f[3].m_0 = 1.5f;
    f[4].m_0 = 2.0f;
    for (int i = 0; i < 5; i++) {
        f[i].m_4 = f[i].m_0 + 1.0f;
        f[i].m_8.x = GAM_Rnd(0.5f);
        f[i].m_8.y = GAM_Rnd(0.5f);
        f[i].m_8.z = 0.0f;
    }
    a[0] = 1;
    a[1] = 3;
    a[2] = 4;
    a[3] = 2;
    a[4] = 5;
    b[0] = 1;
    b[1] = 5;
    b[2] = 3;
    b[3] = 4;
    b[4] = 2;
    SetTriple(0, f, a, b, 5);
    f[0].m_0 = 0.0f;
    f[1].m_0 = 2.0f;
    f[2].m_0 = 2.0f;
    f[3].m_0 = 2.0f;
    f[4].m_0 = 2.0f;
    f[5].m_0 = 2.0f;
    memset(b, 0, sizeof(b));
    for (int j = 0; j < 6; j++) {
        f[j].m_4 = f[j].m_0 + 0.5f;
        memset(&f[j].m_8, 0, sizeof(f[j].m_8));
    }
    a[0] = 0;
    a[1] = 1;
    a[2] = 3;
    a[3] = 4;
    a[4] = 2;
    a[5] = 5;
    SetTriple(1, f, a, b, 6);
}

int GAM_WcsCmp(const unsigned short *a, const unsigned short *b); // 0x100232e0
struct s_GAM_srvInfo {
    int _00[6];
    unsigned int m_18;
    unsigned int m_1c;
    unsigned short *m_20;
    int _24[4];
    unsigned int m_34;
    int _38[2];
    unsigned short *m_40;
    int _44;
    unsigned short *m_48;
    int _4c;
    unsigned short *m_50;
};
struct s_GAM_srvItem { int m_0; s_GAM_srvInfo *m_4; };
class c_GAM_efe70 {
public:
    int Func_100efe70(int list, s_GAM_srvItem *x, s_GAM_srvItem *y, int col);
    int _00[0x97];
    int m_25c;
    int _260[0x69];
    int m_404;
    int _408[0x2e];
    int m_4c0, m_4c4, m_4c8, m_4cc, m_4d0;
    int _4d4[8];
    int m_4f4;
    int _4f8[2];
    int m_500, m_504;
};

// FUNCTION: GAME 0x100efe70
int c_GAM_efe70::Func_100efe70(int list, s_GAM_srvItem *x, s_GAM_srvItem *y, int col)
{
    int r = 0;
    if (list == m_25c) {
        s_GAM_srvInfo *a = x->m_4;
        s_GAM_srvInfo *b = y->m_4;
        if (col == m_4c0 && a->m_48 && b->m_48)
            r = GAM_WcsCmp(a->m_48, b->m_48);
        if (col == m_4c4 && a->m_50 && b->m_50)
            r = GAM_WcsCmp(a->m_50, b->m_50);
        if (col == m_4c8 && a->m_40 && b->m_40)
            r = GAM_WcsCmp(a->m_40, b->m_40);
        if (col == m_4cc) {
            if (a->m_1c > b->m_1c)
                r = 1;
            if (a->m_1c < b->m_1c)
                r = 2;
        }
        if (col == m_4d0) {
            if (a->m_34 < b->m_34)
                r = 1;
            if (a->m_34 > b->m_34)
                r = 2;
        }
    }
    if (list == m_404) {
        s_GAM_srvInfo *a = x->m_4;
        s_GAM_srvInfo *b = y->m_4;
        if (col == m_4f4 && a->m_20 && b->m_20)
            r = GAM_WcsCmp(a->m_20, b->m_20);
        if (col == m_500) {
            if (a->m_1c > b->m_1c)
                r = 1;
            if (a->m_1c < b->m_1c)
                r = 2;
        }
        if (col == m_504) {
            if (a->m_18 > b->m_18)
                r = 1;
            if (a->m_18 < b->m_18)
                r = 2;
        }
    }
    if (r == 1)
        return 1;
    if (r == 2)
        return -1;
    return 0;
}

struct s_GAM_adapter {
    char *m_name;
    char *m_fmt;
    int _08;
    int m_c;
    int m_10;
    unsigned int m_14;
};
int GAM_HashNum(void *h, unsigned int *out);        // 0x10023be0
int GAM_HashAt(void *h, int i, int *key, s_GAM_adapter **out); // 0x10023b80
int GAM_HashDel(void *h, int key);                  // 0x10023ba0
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_StrUpr(char *s);                            // 0x10023580
extern void *g_1071cba8;

// FUNCTION: GAME 0x100ed920
int GAM_FindCaps(int side, DWORD ip, char *a, char *b, char *c, char *d)
{
    char buf[260];
    s_GAM_adapter *e;
    int key;
    unsigned int n;
    s_GAM_adapter *first = 0;
    if (!*a && !*c)
        return 1;
    if (GAM_HashNum(g_1071cba8, &n) || !n)
        return 0;
    unsigned int mask = (side != 0) + 1;
    for (unsigned int i = 0; i < n; i++) {
        if (!GAM_HashAt(g_1071cba8, i, &key, &e)) {
            if (e->m_10 == 2 && e->m_14 & mask && e->m_name && e->m_fmt) {
                if (!first)
                    first = e;
                if (!GAM_StrCmpI(a, e->m_name)) {
                    GAM_sprintf(buf, e->m_fmt, ip, e->m_c);
                    GAM_StrUpr(buf);
                    if (!GAM_StrCmpI(c, buf)) {
                        GAM_HashDel(g_1071cba8, key);
                        return 1;
                    }
                }
            }
            GAM_HashDel(g_1071cba8, key);
        }
    }
    if (b) {
        if (first)
            GAM_StrCpy(b, first->m_name);
        else
            *b = 0;
    }
    if (d) {
        if (first) {
            GAM_sprintf(d, first->m_fmt, ip, first->m_c);
            GAM_StrUpr(d);
        } else
            *d = 0;
    }
    return 0;
}

extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];
extern c_GAM_player *g_1080d458;
extern float g_106adef0[10][10];
class c_GAM_senseP {
public:
    void FriendShot(c_Vector3 *a, c_Vector3 *b);
    void Add(c_Vector3 *pos, c_GAM_player *who, float a, float b, int c, int d, int e); // 0x10192980
};
inline c_Vector3 GAM_HeadPos(c_GAM_player *p)
{
    if (p->m_14)
        return p->m_34;
    c_Vector3 v = p->m_d0;
    float ph = p->m_328;
    v += p->GetViewOffset(ph, 1);
    return v;
}

static __forceinline void V_AddTo(c_Vector3 &v, c_Vector3 b)
{
    float x = b.x;
    v.x = x + v.x;
    v.y += b.y;
    v.z += b.z;
}

static __forceinline c_Vector3 GAM_HeadPosAdd(c_GAM_player *p)
{
    if (p->m_14)
        return p->m_34;
    c_Vector3 v = p->m_d0;
    float ph = p->m_328;
    V_AddTo(v, p->GetViewOffset(ph, 1));
    return v;
}

// FUNCTION: GAME 0x10193ce0
void c_GAM_senseP::FriendShot(c_Vector3 *a, c_Vector3 *b)
{
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_player *p = g_1080c774[i];
        if (p->m_2d0->m_8 > 0.0f && g_106adef0[p->m_8][g_1080d458->m_8] < 0.0f && (~p->m_c8 & 0x2000) && !(p->m_cc & 1)) {
            c_Vector3 out;
            c_Vector3 pos = GAM_HeadPosAdd(p);
            CALC_NearestPointLineSegment(&pos, a, b, &out);
            if (V_DistSq(out, pos) < 20.0f)
                Add(&pos, p, -1.0f, 2.0f, 0, 0, 1);
        }
    }
}

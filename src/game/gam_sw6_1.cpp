// Assorted functions: script name lookup, drops, matrix solver, vehicle seats, quick fight spawning, animation tables.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <logs.h>

#define VD(n) virtual void V##n();
#define VD10(n) VD(n##0) VD(n##1) VD(n##2) VD(n##3) VD(n##4) VD(n##5) VD(n##6) VD(n##7) VD(n##8) VD(n##9)
class c_GAM_drvW {
public:
    VD10(0) VD10(1) VD10(2) VD10(3) VD10(4)
    virtual void SetBuf(int i, void *d, int n, int f, int s, int a, int b, int c); // +0xc8
    VD(51) VD(52) VD(53) VD(54) VD(55) VD(56) VD(57) VD(58) VD(59)
    VD10(6)
    VD(70)
    virtual void SetBlend(int a);  // +0x11c
    VD(72) VD(73) VD(74) VD(75)
    virtual void SetFog(int a);    // +0x130
    VD(77) VD(78) VD(79)
    VD10(8) VD10(9)
    VD(100)
    virtual int LoadTex(char *name, int a, int b);  // +0x194
    virtual void *LoadTexObj(char *name, int a);    // +0x198
};
class c_GAM_drvP {
public:
    VD10(0) VD10(1) VD10(2) VD10(3) VD10(4)
    virtual void DrawPrim(void *v, unsigned int n, int fvf, int type, int tex, int a, int b, int c); // +0xc8
    VD(51) VD(52) VD(53) VD(54) VD(55) VD(56) VD(57) VD(58) VD(59)
    VD10(6)
    VD(70)
    virtual void SetBlend(int a);  // +0x11c
    VD(72) VD(73) VD(74) VD(75)
    virtual void SetFog(int a);    // +0x130
};
extern c_GAM_drvW *g_1077748c;

extern char g_102198e8[90][30];
extern unsigned long g_1082caa8;
extern int g_1082cab0;

// STUB: GAME 0x101c2a90 inner compare loop keeps its registers differently
int GAM_FindScriptName(char *s)
{
    if (*s == '`') {
        for (int i = 0; i < 90; i++) {
            char *a = g_102198e8[i];
            char *b = s + 1;
            while (*a == *b) {
                if (!*b)
                    return i;
                a++;
                b++;
                if (b - s - 1 >= 0x13)
                    return i;
            }
        }
        LG(1, "'%s', line %d", s, g_1082caa8);
        g_1082cab0++;
    }
    return -1;
}

struct s_GAM_imgInfo { int m_0; unsigned int m_4; unsigned int m_8; int _0c[5]; void *m_20; };
extern float g_1082cebc;
extern float g_1082cec0;
extern int g_1082ceb8;

// FUNCTION: GAME 0x101ce0d0
void GAM_LoadDropTex()
{
    s_GAM_imgInfo info;
    char name[256];
    if (!g_1077748c)
        return;
    strcpy(name, "G\\Textures\\drop\\drop.dds");
    if (!BF_FileExist(name))
        strcpy(name, "G\\Textures\\drop\\drop.tga");
    if (IMG_LoadImage(name, (st_img_imageinfo *)&info)) {
        IMG_Free(info.m_20);
        g_1082cebc = (float)info.m_4;
        g_1082cec0 = (float)info.m_8;
        g_1082ceb8 = g_1077748c->LoadTex(name, 4, 0);
    }
}

// FUNCTION: GAME 0x101d0000
void GAM_LU_Solve(float *a, int *indx, float *b)
{
    int i, j;
    int ii = -1;
    float sum;
    for (i = 0; i < 4; i++) {
        int ip = indx[i];
        sum = b[ip];
        b[ip] = b[i];
        if (ii >= 0) {
            for (j = ii; j <= i - 1; j++)
                sum -= a[i * 4 + j] * b[j];
        } else if (sum != 0.0)
            ii = i;
        b[i] = sum;
    }
    for (i = 3; i >= 0; i--) {
        sum = b[i];
        for (j = i + 1; j < 4; j++)
            sum -= a[i * 4 + j] * b[j];
        b[i] = sum / a[i * 4 + i];
    }
}

struct s_GAM_matW { float m[4][4]; };
struct s_GAM_xfW { c_Vector3 m_0; c_Vector3 m_c; c_Vector3 m_18; };
class c_GAM_nodeW {
public:
    void GetWorld(s_GAM_matW *m);                   // 0x10032ee0
    s_GAM_matW *Mat()
    {
        s_GAM_matW m;
        GetWorld(&m);
        return &m_c;
    }
    int _00[3];
    s_GAM_matW m_c;
    int _4c[4];
    s_GAM_xfW *m_5c;
    int m_60;
    int m_64;
};
class c_GAM_scrW {
public:
    VD10(0) VD(10)
    virtual int Msg(int a, void *b);  // +0x2c
};
struct s_GAM_nodW {
    int m_0;
    c_GAM_nodeW *m_4;
    int _08[0x1d];
    int m_7c;
    c_GAM_scrW *m_80;
};
inline c_Vector3 GAM_MatPosW(s_GAM_matW *m)
{
    c_Vector3 v;
    if (!m) {
        c_Vector3 z;
        memset(&z, 0, sizeof(z));
        return z;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
inline void GAM_MatPosO(s_GAM_matW *m, c_Vector3 *v)
{
    if (!m)
        memset(v, 0, sizeof(*v));
    else {
        float w = 1.0f / m->m[3][3];
        v->x = m->m[3][0] * w;
        v->y = m->m[3][1] * w;
        v->z = m->m[3][2] * w;
    }
}
inline c_Vector3 GAM_MatMulW(c_Vector3 v, s_GAM_matW *m)
{
    if (!m)
        return v;
    c_Vector3 r;
    float w = 1.0f / (v.z * m->m[2][3] + v.y * m->m[1][3] + v.x * m->m[0][3] + m->m[3][3]);
    r.x = (v.z * m->m[2][0] + v.y * m->m[1][0] + v.x * m->m[0][0] + m->m[3][0]) * w;
    r.y = (v.z * m->m[2][1] + v.y * m->m[1][1] + v.x * m->m[0][1] + m->m[3][1]) * w;
    r.z = (v.z * m->m[2][2] + v.y * m->m[1][2] + v.x * m->m[0][2] + m->m[3][2]) * w;
    return r;
}
void GAM_MatMulC(c_Vector3 *out, c_Vector3 *v, s_GAM_matW *m); // 0x1004e0f0
void GAM_MatDecompose(s_GAM_matW *m, float *a, float *b, float *c, float *d, float *e, float *f, float *g, float *h, float *i); // 0x10041eb0

class c_GAM_vehW {
public:
    int GetPos(c_Vector3 *pos, float *ang);         // 0x101d02f0
    int _00[0x19];
    s_GAM_nodW *m_64;
};

// STUB: GAME 0x101d02f0 ecx and edx swapped in the position copy
int c_GAM_vehW::GetPos(c_Vector3 *pos, float *ang)
{
    if (!m_64)
        return 0;
    if (pos)
        *pos = GAM_MatPosW(m_64->m_4->Mat());
    if (ang) {
        float rx, ry, rz, px, py, pz, sx, sy, sz;
        GAM_MatDecompose(m_64->m_4->Mat(), &rx, &ry, &rz, &px, &py, &pz, &sx, &sy, &sz);
        *ang = rz;
    }
    return 1;
}

extern unsigned char *g_10830024[0xa0];

// FUNCTION: GAME 0x101d3e20
int GAM_WeapTabSum(unsigned short off, unsigned char n, unsigned char from, unsigned char to)
{
    from = from < 0xa0 ? from : 0xa0;
    to = to < 0xa0 ? to : 0xa0;
    int sum = 0;
    for (unsigned int i = from; i < to; i++)
        if (g_10830024[i])
            for (unsigned int j = 0; j < n; j++)
                sum += (g_10830024[i] + off)[j];
    return sum;
}

// FUNCTION: GAME 0x101be9c0
float SC_NOD_GetWorldRotZ(s_GAM_nodW *n)
{
    c_Vector3 v;
    v.x = v.z = 0.0f;
    v.y = 1.0f;
    s_GAM_matW m, m2;
    c_GAM_nodeW *q = n->m_4;
    q->GetWorld(&m);
    c_Vector3 p;
    GAM_MatPosO(&q->m_c, &p);
    q = n->m_4;
    q->GetWorld(&m2);
    c_Vector3 d = GAM_MatMulW(v, &q->m_c);
    return (float)atan2(d.x - p.x, d.y - p.y);
}

struct s_GAM_vert3c { int m[15]; };
struct s_GAM_vertGrp { unsigned int m_0; s_GAM_vert3c *m_4; };
extern unsigned int g_1082baa4;
extern s_GAM_vertGrp *g_1082f9dc[];
extern s_GAM_vert3c *g_108029e0;

// FUNCTION: GAME 0x101c5370
void GAM_DrawDrops(int pass)
{
    switch (pass) {
    case 0:
        return;
    case 1: {
        unsigned int n = 0;
        for (unsigned int i = 0; i < g_1082baa4; i++) {
            s_GAM_vertGrp *e = g_1082f9dc[i];
            if (e->m_0 + n > 0x535)
                break;
            memcpy(&g_108029e0[n], e->m_4, e->m_0 * sizeof(s_GAM_vert3c));
            n += e->m_0;
        }
        if (n > 0) {
            ((c_GAM_drvP *)g_1077748c)->SetFog(0);
            ((c_GAM_drvP *)g_1077748c)->SetBlend(1);
            ((c_GAM_drvP *)g_1077748c)->DrawPrim(g_108029e0, n, 0x102, 4, g_1082ceb8, 5, 1, 1);
            ((c_GAM_drvP *)g_1077748c)->SetBlend(3);
        }
        break;
    }
    }
}

class c_GAM_seatW {
public:
    float GetAngle();                               // 0x101ae960
    int _00[5];
    int m_14;
    s_GAM_nodW **m_18;
    int _1c[5];
    float m_30;
    int _34[0x32];
    float m_fc;
};

// FUNCTION: GAME 0x101ae960
float c_GAM_seatW::GetAngle()
{
    switch (m_14) {
    case 2: {
        s_GAM_nodW *n = *m_18;
        c_Vector3 p;
        c_Vector3 v;
        v.x = 0.0f;
        v.y = 1.0f;
        v.z = 0.0f;
        s_GAM_matW m, m2;
        c_GAM_nodeW *q = n->m_4;
        q->GetWorld(&m);
        GAM_MatPosO(&q->m_c, &p);
        c_Vector3 u = v;
        q->GetWorld(&m2);
        c_Vector3 d;
        GAM_MatMulC(&d, &u, &q->m_c);
        return (float)atan2(d.x - p.x, d.y - p.y) + m_30;
    }
    default:
        return m_fc;
    }
}

struct s_GAM_plW { int _00[0xbdc]; float m_2f70; int _2f74[2]; int m_2f7c; };
// Parameters of a new player.
struct s_GAM_plParW {
    int m_0;
    int m_4;
    int m_8, m_c, m_10;
    int m_14;
    char *m_18;
    unsigned short *m_1c;
    char *m_20;
    int m_24;
    s_GAM_nodW *m_28;
    int m_2c[20];
    int m_7c;
    int m_80;
    int _84[16];
};
s_GAM_plW *GAM_PL_Create(s_GAM_plParW *p, int a);   // 0x1014d2e0
class c_GAM_nodeR {
public:
    float GetRot() { return m_5c[5]; }
    void SetRot(float a)
    {
        m_5c[5] = a;
        m_64 |= 4;
    }
    int _00[0x17];
    float *m_5c;
    int m_60;
    int m_64;
};
#define NOD_SetRotZ(n, a) ((c_GAM_nodeR *)n)->SetRot(a)
#define NOD_GetRotZ(n) (((c_GAM_nodeR *)n)->GetRot() + 0.0f)
extern unsigned int g_10826d80;
struct s_GAM_aiSetIt { s_GAM_plW *m_0; int m_4; float m_8; };
extern unsigned int g_1082b794;
extern s_GAM_aiSetIt g_1082b798[0x40];
inline void QF_AddAiToSet(const s_GAM_aiSetIt &it)
{
    if (g_1082b794 < 0x40) {
        s_GAM_aiSetIt *d = &g_1082b798[g_1082b794];
        *d = it;
        g_1082b794++;
    } else
        COM_message("s_QF::AddAiToSet() - limit of players reached");
}

struct s_QF_pc { int m_0, m_4; };
class c_GAM_qfPc {
public:
    void Spawn(c_GAM_nodeW *n, int a, int b);       // 0x101d2ba0
    int m_0;
    char m_4[0x88];
    s_QF_pc m_8c[20];
    s_QF_pc m_12c[20];
};

// FUNCTION: GAME 0x101d2ba0
void c_GAM_qfPc::Spawn(c_GAM_nodeW *n, int a, int b)
{
    s_GAM_plParW s;
    unsigned short name[32];
    memset(&s, 0, sizeof(s));
    s.m_4 = 1;
    s.m_20 = m_4;
    s.m_18 = "qf_pc";
    s.m_1c = UNI_AnsiToUni("qf_pc", name);
    s.m_28 = (s_GAM_nodW *)n;
    NOD_SetRotZ(s.m_28, COM_hlp_SetZero2Pi(NOD_GetRotZ(s.m_28)));
    s.m_8 = m_0;
    s.m_c = 0;
    s.m_10 = 0;
    s.m_24 = 0;
    memset(s.m_2c, 0, sizeof(s.m_2c));
    s.m_2c[0] = m_0 + 0x1d;
    s.m_2c[1] = m_8c[a].m_0;
    s.m_2c[2] = m_12c[b].m_0;
    if (m_0 == 0)
        s.m_2c[4] = 0x3b;
    else
        s.m_2c[5] = 0x32;
    s.m_7c = 0;
    s.m_80 = 0;
    s.m_0 = 2;
    s.m_14 = 2;
    s_GAM_plW *p = GAM_PL_Create(&s, 0);
    p->m_2f7c = 0;
    if (!g_10826d80)
        p->m_2f70 = 0.7f;
}

class c_GAM_qfAlly {
public:
    void Spawn(int a, int b, c_GAM_nodeW *n);       // 0x101d2a30
    int m_0;
    int m_4;
    unsigned long m_8;
    int m_c[10];
};

// FUNCTION: GAME 0x101d2a30
void c_GAM_qfAlly::Spawn(int a, int b, c_GAM_nodeW *n)
{
    s_GAM_aiSetIt it;
    s_GAM_plParW s;
    char name[256];
    memset(&s, 0, sizeof(s));
    s.m_4 = 2;
    s.m_20 = (char *)m_0;
    s.m_1c = WTXT_Get(m_8);
    s.m_18 = UNI_UniToAnsi(s.m_1c, name, -0x20);
    s.m_28 = (s_GAM_nodW *)n;
    NOD_SetRotZ(s.m_28, COM_hlp_SetZero2Pi(NOD_GetRotZ(s.m_28)));
    s.m_8 = a;
    s.m_c = 0;
    s.m_10 = b;
    s.m_24 = m_4;
    memset(s.m_2c, 0, sizeof(s.m_2c));
    memcpy(s.m_2c, m_c, sizeof(m_c));
    s.m_7c = 0;
    s.m_80 = 0;
    s.m_0 = 2;
    it.m_0 = GAM_PL_Create(&s, 0);
    it.m_0->m_2f7c = 0;
    if (!g_10826d80)
        it.m_0->m_2f70 = 0.7f;
    it.m_4 = 0;
    switch (g_10826d80) {
    case 0:
        it.m_8 = 0.3f;
        break;
    case 1:
        it.m_8 = 0.3f;
        break;
    case 2:
        it.m_8 = 0.3f;
        break;
    case 3:
        it.m_8 = 0.3f;
        break;
    }
    QF_AddAiToSet(it);
}

struct s_QF_sol { int m_0, m_4; int _08[13]; };
struct s_QF_wset { unsigned int m_0; int _04[3]; int m_10[6]; };
struct s_QF_grp {
    unsigned int m_4a8;
    s_QF_sol m_4ac[6];
};
struct s_QF_rec {
    int _00;
    unsigned int m_4;
    s_QF_sol m_8[6];
    unsigned int m_170[4];
    int m_180[4][6];
    int _1e0;
};
class c_GAM_qfEnemy {
public:
    void Spawn(c_GAM_nodeW *n, int a, int b, int w, int grp, int k); // 0x101d2cd0
    int m_0;
    int _04[0x128];
    s_QF_rec m_4a4[8];
};

// FUNCTION: GAME 0x101d2cd0
void c_GAM_qfEnemy::Spawn(c_GAM_nodeW *n, int a, int b, int w, int grp, int k)
{
    s_GAM_aiSetIt it;
    s_GAM_plParW s;
    char name[64];
    memset(&s, 0, sizeof(s));
    s.m_4 = 2;
    s_QF_sol *sol = &m_4a4[k].m_8[rand() % m_4a4[k].m_4];
    s.m_20 = (char *)sol->m_4;
    s.m_1c = WTXT_Get(sol->m_0);
    s.m_18 = UNI_UniToAnsi(s.m_1c, name, -0x20);
    s.m_28 = (s_GAM_nodW *)n;
    NOD_SetRotZ(s.m_28, COM_hlp_SetZero2Pi(NOD_GetRotZ(s.m_28)));
    s.m_8 = 1 - m_0;
    s.m_c = a;
    s.m_10 = b;
    s.m_24 = 0;
    memset(s.m_2c, 0, sizeof(s.m_2c));
    s.m_2c[1] = m_4a4[k].m_180[0][rand() % m_4a4[k].m_170[0]];
    s.m_2c[2] = m_4a4[k].m_180[w][rand() % m_4a4[k].m_170[w]];
    s.m_7c = 0;
    s.m_80 = 0;
    s.m_0 = 2;
    it.m_0 = GAM_PL_Create(&s, 0);
    it.m_4 = grp;
    it.m_0->m_2f7c = 0;
    switch (g_10826d80) {
    case 0:
        it.m_8 = 2.5f;
        break;
    case 1:
        it.m_8 = 1.0f;
        break;
    case 2:
        it.m_8 = 0.2f;
        break;
    case 3:
        it.m_8 = 0.01f;
        break;
    }
    QF_AddAiToSet(it);
}

char *GAM_10139390();                               // 0x10139390
class c_GAM_wpnW {
public:
    int SetName(char *n);                           // 0x101c5790
    void Preload(int a);                            // 0x101c59e0
    void Func_101c58b0(int a);                      // 0x101c58b0
    int m_0;
    int _04[0x53];
    s_NOD *m_150;
};
class c_GAM_wmodelW {
public:
    void Load(int a);                               // 0x100ca360
    int _00[11];
};
int GAM_100cd610(int a, int b);                     // 0x100cd610
class c_GAM_hudW { public: void Load(char *name); /* 0x1011ba00 */ };
extern c_GAM_wpnW *g_1083010c;
extern c_GAM_wmodelW g_106bf1a8[];
extern c_GAM_hudW g_1071d7e8;
struct s_GAM_texMsg { int m_0; int m_4; void *m_8; char *m_c; };

// FUNCTION: GAME 0x101d5120
void GAM_LoadMapFpv()
{
    s_GAM_texMsg msg;
    char dat[260];
    char tex[260];
    sprintf(dat, "%s\\mapfpv\\map.dat", GAM_10139390());
    sprintf(tex, "%s\\mapfpv\\map", GAM_10139390());
    if (!BF_FileExist(dat))
        return;
    void *t = g_1077748c->LoadTexObj(tex, 4);
    if (!t)
        return;
    g_1083010c->SetName("g\\weapons\\vvh_map\\vvh_map_fpv.BES");
    c_GAM_wpnW *w = g_1083010c;
    w->Preload(1);
    int id = GAM_100cd610(w->m_0, 0);
    if (id)
        g_106bf1a8[id].Load(id);
    w->Func_101c58b0(1);
    s_GAM_nodW *n = (s_GAM_nodW *)BES_GetNod(g_1083010c->m_150, "mapa");
    if (n && n->m_7c == 1 && n->m_80) {
        msg.m_4 = 0;
        msg.m_8 = t;
        msg.m_c = "changed texture";
        msg.m_0 = 0;
        n->m_80->Msg(0x22, &msg);
        g_1071d7e8.Load(dat);
    }
}

struct s_GAM_streamHd { int _00[3]; unsigned int m_c; };
struct s_GAM_streamW { s_GAM_streamHd *m_0; };
struct s_GAM_animW { int m_0; s_GAM_streamW *m_4; };
extern s_GAM_animW *g_10804014[];
inline void V_SubP(c_Vector3 *r, c_Vector3 *a, c_Vector3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}
inline float V_LenP(c_Vector3 *a) { return (float)sqrt(a->x * a->x + a->y * a->y + a->z * a->z); }
class c_GAM_fjump {
public:
    void Build();                                   // 0x101b6c10
    int Slot(float d)
    {
        if (d >= 6.0f)
            d = 5.9f;
        return (int)(d * 2.0f);
    }
    void _AddAnim(int i, int id)
    {
        if (m_0[i] == 10)
            COM_message("c_GAM_fjump::_AddAnim() failed");
        else {
            m_30[i][m_0[i]] = id;
            m_0[i]++;
        }
    }
    int m_0[12];
    int m_30[12][10];
};

// FUNCTION: GAME 0x101b6c10
void c_GAM_fjump::Build()
{
    c_Vector3 a;
    c_Vector3 b;
    COM_Stream_GetHipsPosition((c_ske_stream *)g_10804014[0xcb]->m_4, 0, &a);
    for (unsigned int i = 0x398; i < 0x3a2; i++) {
        if (g_10804014[i]) {
            s_GAM_streamW *s = g_10804014[i]->m_4;
            COM_Stream_GetHipsPosition((c_ske_stream *)s, s->m_0->m_c - 1, &b);
            V_SubP(&b, &b, &a);
            float len = V_LenP(&b);
            LG(3, "FJ[%d] ( %2.2f,%2.2f,%2.2f ) dist: %2.2f", i, b.x, b.y, b.z, len);
            _AddAnim(Slot(len), i);
        }
    }
}

struct s_GAM_animFl { int m_0; int m_4; };
extern s_GAM_animFl g_10800a78[1005];
unsigned int GAM_ANM_ReadNumbers(char *name, unsigned int *out, unsigned int max, unsigned int limit); // 0x101b6d50

// FUNCTION: GAME 0x101b6e90
void GAM_ANM_LoadFlags()
{
    int ff[4];
    char nm[256];
    unsigned int num[0x400];
    unsigned int i, n;
    for (i = 0; i < 1005; i++) {
        g_10800a78[i].m_4 = -1;
        g_10800a78[i].m_0 = 0;
    }
    n = GAM_ANM_ReadNumbers("ini\\noloop.txt", num, 0x400, 1000);
    for (i = 0; i < n; i++)
        g_10800a78[num[i]].m_0 = 1;
    g_10800a78[1001].m_0 = 1;
    g_10800a78[1004].m_0 = 1;
    char *f = BF_FindFirstFile("ini\\anim\\*.txt", 0, (s_BF_FindFile *)ff);
    while (f) {
        strcpy(nm, f);
        COM_TXT_CutFilenameExtension(nm);
        COM_TXT_leave_filename(nm);
        int id = atoi(nm);
        n = GAM_ANM_ReadNumbers(f, num, 0x400, 1000);
        for (i = 0; i < n; i++)
            g_10800a78[num[i]].m_4 = id;
        f = BF_FindNextFile((s_BF_FindFile *)ff);
    }
}

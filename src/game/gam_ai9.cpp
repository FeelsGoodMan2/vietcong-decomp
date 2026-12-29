// Computer players, part 9: hide spots, driving start, player script list, order marks.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
class c_ske_stream;
class c_POS;
struct s_NOD;
struct uc_cface;
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int SCR_DeleteScript(int h);
__declspec(dllimport) int SCR_MakeException(int h, unsigned int a, unsigned int b, unsigned int c);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *par, c_POS *pos, unsigned long fl);
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long fl);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long len);
__declspec(dllimport) int COM_WAY_SearchHideOut(c_Vector3 *a, c_Vector3 *b, unsigned long c, float d, c_Vector3 *e, c_Vector3 *f, unsigned long g, unsigned long h, unsigned short *i, unsigned long *j, int k, c_Vector3 *l, unsigned long m);
struct c_cface;
__declspec(dllimport) void WAT_OCT_GetFaces(c_Vector3 *pos, float r, c_cface **l, unsigned long *n);
__declspec(dllimport) int CALC_InterLineCface(c_Vector3 *a, c_Vector3 *b, c_cface *f, float *t, float *u);

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

struct s_GAM_matrix { float m[4][4]; };

class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    int _00[3];
    s_GAM_matrix m_c;
};
inline c_Vector3 GAM_MatPos(s_GAM_matrix *m)
{
    if (!m) {
        c_Vector3 z;
        memset(&z, 0, sizeof(z));
        return z;
    }
    float w = 1.0f / m->m[3][3];
    c_Vector3 v;
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
struct s_GAM_vehObj { int _00; c_GAM_wnode *m_4; };
struct s_GAM_seat9 { int _00[4]; int m_10; };
class c_GAM_ply9 {
public:
    void GetHide(float r, c_Vector3 *a, unsigned long *n, c_Vector3 *l); // 0x1018d7d0
    int _00[2];
    int m_8;
    int _0c[2];
    int m_14;
    s_GAM_vehObj **m_18;
    s_GAM_seat9 *m_1c;
    int _20[0x2c];
    c_Vector3 m_d0;
    float m_dc;
    int _e0;
    float m_e4;
};
class c_GAM_occ9 {
public:
    void AddOccHD(unsigned int v);                         // 0x100c6f40
    void RemOccHD(unsigned int v);                // 0x100c6f80
    unsigned int m_num;
    unsigned int m_max;
    unsigned short *m_data;
    int _0c[4];
};
class c_GAM_groups9 {
public:
    c_GAM_occ9 *GetOcc(int i) { return &m_occ[i]; }
    int _00[100];
    c_GAM_occ9 m_occ[1];
};
extern c_GAM_groups9 g_106adef0;

struct s_GAM_stand { int m_0, m_4, m_8; float m_c; };
class c_GAM_dpath {
public:
    void Start(c_Vector3 *pos);                     // 0x101a4310
    unsigned int m_num;
    unsigned int m_cur;
    void *m_pts;
};
class c_GAM_ai9 {
public:
    int TestPos(float x, float y, float *z, int a, int b); // 0x101a8ea0
    int FindSpot(c_Vector3 *from, c_Vector3 *out, int c); // 0x10195fe0
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    int FindHide(s_GAM_stand *s, c_Vector3 *out)
    {
        c_Vector3 *p = &m_0->m_d0;
        if (!TestPos(p->x, p->y, &p->z, 0, 0))
            return 0;
        if (s) {
            s->m_0 = 0;
            s->m_8 = 0;
            s->m_4 = 1;
            s->m_c = 0.0f;
        }
        return FindSpot(p, out, 0) ? 2 : 1;
    }
    void TakeCover();                               // 0x101a94b0
    void GoHide(c_Vector3 *from, float r);          // 0x101a9df0
    void Drive(char *file);                         // 0x101a4610
    c_GAM_ply9 *m_0;
    int _04[0x62];
    int m_18c;
    float m_190;
    s_GAM_stand m_194;
    int _1a4[4];
    int m_1b4;
    int _1b8[5];
    float m_1cc;
    int _1d0[0x20];
    int m_250;
    int _254[7];
    c_GAM_dpath m_270;
    int _27c[0x27d];
    int m_c70;
};

// FUNCTION: GAME 0x101a94b0
void c_GAM_ai9::TakeCover()
{
    if (m_1cc > 0.0f)
        return;
    s_GAM_stand s;
    c_Vector3 pos;
    switch (FindHide(&s, &pos)) {
    case 2:
        m_194 = s;
        m_1cc = 1.5f;
        m_18c = 10;
        m_190 = 0.2f;
        {
            c_Vector3 p = m_0->m_d0;
            m_194.m_c = (float)atan2(pos.x - p.x, pos.y - p.y);
        }
        m_194.m_0 = 1;
        break;
    case 1:
        m_194 = s;
        m_1cc = 1.0f;
        m_18c = 10;
        m_190 = 1.5f;
        break;
    case 0:
        m_1cc = 1.0f;
        m_18c = 1;
        m_194.m_4 = 1;
        m_194.m_8 = 1;
        m_194.m_0 = 0;
        m_190 = 0.2f;
        break;
    }
}

// STUB: GAME 0x101a9df0 register choice for the old hide spot
void c_GAM_ai9::GoHide(c_Vector3 *from, float r)
{
    if (m_c70)
        return;
    int prev = m_1b4;
    int id0 = prev;
    if (id0 != -1) {
        unsigned short o = prev;
        g_106adef0.m_occ[m_0->m_8].RemOccHD(o);
        m_1b4 = -1;
    }
    c_Vector3 l[6];
    unsigned long n = 6;
    m_0->GetHide(1.0f, 0, &n, l);
    unsigned long id;
    c_Vector3 out;
    c_GAM_occ9 *occ = g_106adef0.GetOcc(m_0->m_8);
    if (COM_WAY_SearchHideOut(&m_0->m_d0, from, 1, r, &out, l, n, occ->m_num, occ->m_data, &id, 1, 0, 0))
        MoveTo(&out, id, 0.0f);
    if (m_1b4 == -1) {
        m_1b4 = prev;
        if (prev != -1) {
            unsigned short o = prev;
            g_106adef0.m_occ[m_0->m_8].AddOccHD(o);
        }
    }
}

// FUNCTION: GAME 0x101a4610
void c_GAM_ai9::Drive(char *file)
{
    s_GAM_vehObj *veh;
    switch (m_0->m_14) {
    default:
        COM_message("c_GAM_player_AI::L9_Drive() - not in a car or ship");
        return;
    case 1:
        veh = *m_0->m_18;
        break;
    case 2:
        veh = *m_0->m_18;
        break;
    }
    if (m_0->m_1c->m_10 != 1) {
        COM_message("c_GAM_player_AI::L9_Drive() - isn't driver");
        return;
    }
    c_GAM_dpath *p = &m_270;
    GFREE(p->m_pts);
    p->m_num = 0;
    p->m_cur = 0;
    void *f = BF_FileOpen(file, 0);
    BF_FileRead(f, &p->m_num, 4);
    p->m_pts = HeapAlloc(g_1077774c, 0, p->m_num * 8);
    BF_FileRead(f, p->m_pts, p->m_num * 8);
    BF_FileClose(f);
    c_GAM_wnode *nd = veh->m_4;
    c_Vector3 v;
    s_GAM_matrix m;
    nd->GetWorld(&m);
    s_GAM_matrix *mat = &nd->m_c;
    c_Vector3 t;
    if (!mat) {
        memset(&t, 0, sizeof(t));
    } else {
        float w = 1.0f / mat->m[3][3];
        t.x = mat->m[3][0] * w;
        t.y = mat->m[3][1] * w;
        t.z = mat->m[3][2] * w;
    }
    v = t;
    m_270.Start(&v);
    m_250 = 3;
}

class c_GAM_snode;
class c_GAM_sroot {
public:
    void Remove(void *child);                       // 0x10042730
};
struct s_GAM_spos { int _00[6]; float m_18, m_1c, m_20; };
class c_GAM_snode {
public:
    void Release()
    {
        if (--m_60 == 0) {
            if (m_0)
                m_0->Remove(&m_64);
            GFREE(m_8);
            GFREE(m_68);
            GFREE(m_5c);
            c_GAM_snode *n = this;
            if (n)
                HeapFree(g_1077774c, 0, n);
        }
    }
    c_GAM_sroot *m_0;
    int m_4;
    void *m_8;
    s_GAM_matrix m_c;
    int _4c[4];
    s_GAM_spos *m_5c;
    int m_60;
    int m_64;
    void *m_68;
};
class c_GAM_plScr {
public:
    int Init(char *name, int id);                   // 0x101aa4b0
    void Free()
    {
        if (m_c) {
            SCR_DeleteScript(m_c);
            SCR_MakeException(0, 0x10001, m_c, 0);
            m_c = 0;
        }
        if (m_8) {
            m_8->Release();
            m_8 = 0;
        }
        GFREE(m_4);
    }
    int m_0;
    void *m_4;
    c_GAM_snode *m_8;
    int m_c;
    int _10[2];
    int m_18;
    int _1c[0x22];
};
extern c_GAM_plScr *g_10802e18[];
extern unsigned int g_1080d454;

// FUNCTION: GAME 0x101aa1d0
void GAM_PLSCR_Add(char *name, int id)
{
    if (g_1080d454 == 0x200) {
        COM_message("GAM_PLSCR_Add() failed");
        return;
    }
    c_GAM_plScr *p = (c_GAM_plScr *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_plScr));
    g_10802e18[g_1080d454] = p;
    if (p->Init(name, id)) {
        g_1080d454++;
        return;
    }
    p->Free();
    if (p)
        HeapFree(g_1077774c, 0, p);
    g_10802e18[g_1080d454] = 0;
    COM_message("Player script init failed [%s]", name);
}

// STUB: GAME 0x101aa320 register choice in the search loop
void GAM_PLSCR_Release(int id)
{
    for (unsigned int i = 0; i < g_1080d454; i++) {
        if (g_10802e18[i]->m_18 == id) {
            c_GAM_plScr *p = g_10802e18[i];
            if (p) {
                p->Free();
                c_GAM_plScr *q = p;
                if (q)
                    HeapFree(g_1077774c, 0, q);
                g_10802e18[i] = 0;
            }
            g_10802e18[i] = g_10802e18[g_1080d454 - 1];
            g_1080d454--;
            return;
        }
    }
    COM_message("GAM_PLSCR_Release() failed");
}

class c_GAM_wpnMgr9 {
public:
    void Load(int a, int b);                        // 0x101c5860
    int _00[0x54];
    s_NOD *m_150;
};
extern c_GAM_wpnMgr9 *g_10830114;
class c_GAM_marks {
public:
    void Init();                                    // 0x101ac080
    int _00[0x1b];
    s_NOD *m_6c;
    int m_70;
    int m_74[8];
    c_GAM_snode *m_94[8];
    int _b4[0x103];
    c_ske_stream *m_4c0[6];
    int _4d8[4];
    int m_4e8;
};
inline c_GAM_snode *GAM_NewNode()
{
    c_GAM_snode *n = (c_GAM_snode *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_snode));
    return n;
}

// FUNCTION: GAME 0x101ac080
void c_GAM_marks::Init()
{
    memset(m_4c0, 0, sizeof(m_4c0));
    g_10830114->Load(1, 0);
    if (g_10830114->m_150)
        m_6c = BES_NOD_Duplicate(g_10830114->m_150, 0, 0, 0);
    else
        m_6c = 0;
    m_4c0[0] = SKE_LoadAnimData("g\\weapons\\general\\hold.stg");
    m_4c0[1] = SKE_LoadAnimData("g\\weapons\\general\\followme.stg");
    m_4c0[2] = SKE_LoadAnimData("g\\weapons\\general\\proceed.stg");
    m_4c0[3] = SKE_LoadAnimData("g\\weapons\\general\\retreat.stg");
    m_4c0[4] = SKE_LoadAnimData("g\\weapons\\general\\extinguish.stg");
    memset(m_74, 0, sizeof(m_74));
    m_70 = 0;
    for (int i = 0; i < 8; i++) {
        c_GAM_snode *n = GAM_NewNode();
        m_94[i] = n;
        memset(n, 0, sizeof(*n));
        n->m_0 = 0;
        n->m_60 = 1;
        n->m_4 = 0;
        n->m_8 = 0;
        n->m_5c = 0;
        n->m_64 = 0;
        n->m_68 = 0;
        n->m_5c = (s_GAM_spos *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_spos));
        memset(n->m_5c, 0, sizeof(s_GAM_spos));
        n->m_5c->m_20 = 1.0f;
        n->m_5c->m_1c = 1.0f;
        n->m_5c->m_18 = 1.0f;
        s_GAM_matrix *m = &n->m_c;
        memset(m, 0, sizeof(*m));
        m->m[0][0] = 1.0f;
        n->m_c.m[1][1] = 1.0f;
        n->m_c.m[2][2] = 1.0f;
        n->m_c.m[3][3] = 1.0f;
        n->m_64 |= 0xc;
    }
    m_4e8 = 0;
}

// FUNCTION: GAME 0x101aea40
s_GAM_matrix *GAM_RotVec(c_Vector3 *v, s_GAM_matrix *m)
{
    memset(m, 0, sizeof(*m));
    m->m[3][3] = 1.0f;
    m->m[2][2] = 1.0f;
    m->m[1][1] = 1.0f;
    m->m[0][0] = 1.0f;
    float len = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (len > 0.0f) {
        float a = -len;
        float c = (float)cos(a);
        float s = (float)sin(a);
        float t = 1.0f - c;
        float w = 1.0f / len;
        float x = v->x * w;
        float y = v->y * w;
        float z = v->z * w;
        m->m[3][3] = 1.0f;
        m->m[0][0] = x * x * t + c;
        m->m[0][1] = y * x * t + z * s;
        m->m[0][2] = z * x * t - y * s;
        m->m[1][0] = y * x * t - z * s;
        m->m[1][1] = y * y * t + c;
        m->m[1][2] = z * y * t + x * s;
        m->m[2][0] = y * s + z * x * t;
        m->m[2][1] = z * y * t - x * s;
        m->m[2][2] = z * z * t + c;
    }
    return m;
}

extern float g_10204bac;
class c_GAM_waterChk {
public:
    void Tick(float dt, c_GAM_ply9 *p);             // 0x101b52f0
    float m_0;
    float m_4;
};

// FUNCTION: GAME 0x101b52f0
void c_GAM_waterChk::Tick(float dt, c_GAM_ply9 *p)
{
    m_4 -= dt;
    if (p->m_e4 < -5.0f)
        m_4 = 0.0f;
    if (m_4 > 0.0f)
        return;
    m_4 = GAM_Rnd1() * 0.2f + 1.0f;
    c_Vector3 pos = p->m_d0;
    c_cface *l[100];
    float best;
    unsigned long n;
    float t;
    n = 100;
    WAT_OCT_GetFaces(&pos, g_10204bac, l, &n);
    if (n) {
        c_Vector3 dir;
        dir.x = 0.001f;
        dir.y = 0.0f;
        dir.z = g_10204bac;
        best = -1000.0f;
        for (unsigned int i = 0; i < n; i++) {
            if (CALC_InterLineCface(&pos, &dir, l[i], &t, 0) && best < t)
                best = t;
        }
        m_0 = g_10204bac * best;
    } else
        m_0 = -1000.0f;
}

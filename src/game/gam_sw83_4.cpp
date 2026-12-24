// AI player: run away from dangerous areas and grenades.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_GAM_matrix { float m[4][4]; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    int m_0[3];
    s_GAM_matrix m_c;               // +0xc
};
c_Vector3 GAM_Dehomogenize(const s_GAM_matrix *m);  // 0x100499d0
struct s_GAM_itmNod { int m_0; c_GAM_wnode *m_4; };
struct s_GAM_itmRef { int m_0; s_GAM_itmNod *m_4; };
struct s_GAM_itmBody { int _00[5]; c_Vector3 m_14; };
struct s_SC_itmEnt {
    unsigned char _00[0x18];
    s_GAM_itmRef *m_18;
    s_GAM_itmBody *m_1c;
    int _20[4];
    float *m_30;                    // +0x30 time flying
};
struct s_sphere {
    c_Vector3 pos;
    float radius;
};
struct s_GAM_area { c_Vector3 m_0; float m_c; int m_10; };

__declspec(dllimport) void PHS_CountTrajectory(c_Vector3 *p, c_Vector3 *v, float t, int *n, c_Vector3 *out, float e);
__declspec(dllimport) void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out);
__declspec(dllimport) int COL_GetLineCollision(c_Vector3 *p, c_Vector3 *d, int a, class c_PHS_do *o, int b);
__declspec(dllimport) int COM_WAY_SearchHideOut(c_Vector3 *a, c_Vector3 *b, unsigned long c, float d, c_Vector3 *e,
                                                c_Vector3 *f, unsigned long g, unsigned long h, unsigned short *i,
                                                unsigned long *j, int k, c_Vector3 *l, unsigned long m);

void SC_Items_InSphere(s_SC_itmEnt **out, unsigned int *count, s_sphere *s);    // 0x100ce3a0
s_GAM_area *GAM_FindArea(c_Vector3 *p);                                         // 0x100d1380
extern int g_106c2bdc;

class c_GAM_vec {
public:
    void Add(float a, float b, float c);            // 0x100264c0
    float x, y, z;
};

class c_GAM_ply9 {
public:
    void GetHide(float r, c_Vector3 *a, unsigned long *n, c_Vector3 *l); // 0x1018d7d0
    c_Vector3 GetViewOffset(float ph, int flags);   // 0x1018be50
    int m_0, m_4;
    int m_8;                        // side
    int _0c[2];
    int m_14;                       // +0x14 vehicle
    int _18[7];
    c_Vector3 m_34;                 // +0x34
    int _40[0x24];
    c_Vector3 m_d0;                 // +0xd0
    int _dc[0x93];
    float m_328;                    // +0x328
};
void GAM_AiSay(c_GAM_ply9 *p, int what, float a, float b, int c); // 0x101c1fa0

struct s_GAM_occ {
    void RemOccHD(unsigned short v);                // 0x100c6f80
    void AddOccHD(short v);                         // 0x100c6f40
    unsigned long m_num;
    int _04;
    unsigned short *m_data;
    int _0c[4];
};
class c_GAM_e920Tab {
public:
    float m_rel[10][10];
    s_GAM_occ m_occ[10];            // +0x190
};
extern c_GAM_e920Tab g_106adef0;

// Random number from -1 to 1.
#define RND() (rand() * 6.10370189e-05f - 1.0f)

inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return x * x + y * y + z * z;
}
// point times matrix with perspective divide
inline c_Vector3 V_XForm(const c_Vector3 &v, const float *m)
{
    c_Vector3 r;
    float w = 1.0f / (m[7] * v.y + m[3] * v.x + m[11] * v.z + m[15]);
    r.x = (v.y * m[4] + m[0] * v.x + m[8] * v.z + m[12]) * w;
    r.y = (m[1] * v.x + v.y * m[5] + m[9] * v.z + m[13]) * w;
    r.z = (m[2] * v.x + m[6] * v.y + m[14] + m[10] * v.z) * w;
    return r;
}

class c_GAM_aiS {
public:
    void BurstTick();                               // 0x101927f0
    void MoveTo(c_Vector3 *pos, int a, float r);    // 0x101a3960
    void Func_10198400(float dt);                   // 0x10198400

    c_GAM_ply9 *m_0;
    int _04[0x6c];
    int m_1b4;                      // +0x1b4 occupied hide
    int _1b8[0x31];
    int m_27c;                      // +0x27c
    int _280[0x19];
    c_Vector3 m_2e4;
    int _2f0[0x212];
    float m_b38;                    // +0xb38
    int _b3c[0x40];
    float m_c3c;                    // +0xc3c time to the next look
    int _c40[0xc];
    int m_c70;
};

// STUB: GAME 0x10198400 frame and registers differ, logic complete
void c_GAM_aiS::Func_10198400(float dt)
{
    m_c3c -= dt;
    if (m_c3c > 0.0f)
        return;

    c_Vector3 threat;
    float dist;
    if (m_27c == 1) {
        s_GAM_area *a = GAM_FindArea(&m_0->m_d0);
        if (a) {
            m_c3c = 3.0f;
            threat = a->m_0;
            if (a->m_c < 10.0f)
                dist = 10.0f;
            else
                dist = a->m_c;
            goto flee;
        }
    }
    if (!g_106c2bdc)
        return;
    m_c3c = (RND() * 0.2f + 1.0f) * 0.3f;
    {
        unsigned int count = 0x80;
        if (g_106c2bdc <= 0x80u)
            count = g_106c2bdc;
        s_sphere me;
        me.pos = m_0->m_d0;
        me.radius = 20.0f;
        s_SC_itmEnt *list[0x80];
        SC_Items_InSphere(list, &count, &me);
        me.pos.z = 0;
        for (unsigned int i = 0; i < count; i++) {
            c_Vector3 vel = list[i]->m_1c->m_14;
            int n = 0x20;
            s_GAM_matrix w;
            c_GAM_wnode *nd = list[i]->m_18->m_4->m_4;
            nd->GetWorld(&w);
            c_Vector3 p = GAM_Dehomogenize(&nd->m_c);
            c_Vector3 from = p;
            c_Vector3 d = p;
            c_Vector3 pts[0x20];
            PHS_CountTrajectory(&from, &vel, 5.0f - *list[i]->m_30, &n, pts, 5.0f);
            dist = FLT_MAX;
            unsigned int j;
            for (j = 0; j < (unsigned int)n; j++)
                pts[j].z = 0;
            for (j = 1; j < (unsigned int)n; j++) {
                c_Vector3 seg = V_Sub(pts[j], pts[j - 1]);
                c_Vector3 out;
                CALC_NearestPointLineSegment(&me.pos, &pts[j - 1], &seg, &out);
                float dsq = V_DistSq(out, me.pos);
                if (dsq < dist) {
                    dist = dsq;
                    threat = out;
                }
            }
            if (!((float)sqrt(dist) < 10.5f))
                continue;
            {
                c_Vector3 last = pts[n - 1];
                float x = threat.x - last.x;
                float y = threat.y - last.y;
                if (!((float)sqrt(y * y + x * x) < 21.0f))
                    continue;
            }
            c_Vector3 head;
            if (m_0->m_14) {
                head = m_0->m_34;
            } else {
                c_Vector3 h = m_0->m_d0;
                c_Vector3 vo = m_0->GetViewOffset(m_0->m_328, 1);
                ((c_GAM_vec *)&h)->Add(vo.x, vo.y, vo.z);
                head = h;
            }
            d.x -= head.x;
            d.y -= head.y;
            d.z -= head.z;
            c_Vector3 at = head;
            if (!COL_GetLineCollision(&at, &d, 1, 0, 1)) {
                GAM_AiSay(m_0, 0x10, 0, 0, 0);
                if (!m_27c) {
                    m_b38 = 100.0f;
                    return;
                }
                BurstTick();
                dist = 10.0f;
                goto flee;
            }
        }
    }
    return;

flee:
    c_Vector3 dir = V_Sub(m_0->m_d0, threat);
    dir.z = 0;
    float len = (float)sqrt(dir.y * dir.y + dir.x * dir.x);
    if (len > 0.0f) {
        float s = 1.0f / len;
        dir.x *= s;
        dir.y *= s;
        dir.z *= s;
    }
    dir.x *= dist;
    dir.y *= dist;
    dir.z *= dist;
    {
        float ang = RND();
        float m[16];
        memset(m, 0, sizeof(m));
        float co = (float)cos(ang);
        float si = (float)sin(ang);
        m[0] = co;
        m[1] = -si;
        m[4] = si;
        m[5] = co;
        m[10] = 1.0f;
        m[15] = 1.0f;
        dir = V_XForm(dir, m);
    }
    c_Vector3 target;
    target.x = threat.x + dir.x;
    target.y = threat.y + dir.y;
    target.z = threat.z + dir.z;
    target.z = m_0->m_d0.z + 1.0f;
    c_Vector3 hide[6];
    unsigned long num = 6;
    m_0->GetHide(1.0f, 0, &num, hide);
    threat.z = m_0->m_d0.z + 0.2f;

    int prev = m_1b4;
    if (prev != -1) {
        g_106adef0.m_occ[m_0->m_8].RemOccHD((unsigned short)prev);
    }
    m_1b4 = -1;
    m_c70 = 0;
    s_GAM_occ *occ = &g_106adef0.m_occ[m_0->m_8];
    unsigned long id;
    c_Vector3 out;
    if (COM_WAY_SearchHideOut(&target, &threat, 1, dist, &out, hide, num, occ->m_num, occ->m_data, &id, 1, 0, 0))
        MoveTo(&out, id, 0.0f);
    else
        MoveTo(&target, -1, 0.0f);
    if (m_1b4 == -1) {
        m_1b4 = prev;
        if (prev != -1)
            g_106adef0.m_occ[m_0->m_8].AddOccHD((short)prev);
    }
    m_2e4.x = 0;
    m_2e4.y = 0;
    m_2e4.z = 0;
    m_c3c *= 3.0f;
}

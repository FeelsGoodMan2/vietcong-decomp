#include <windows.h>
#include <math.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);

struct c_Vector3 {
    float x, y, z;
};
inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
struct s_ED_mat { float m[4][4]; };
struct s_GUI_vec { float x, y, z; };
s_GUI_vec GUI_Project(const s_GUI_vec &v, const float *m);  // 0x10025340
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m);     // 0x1004e0f0

static __forceinline s_GUI_vec GAM_Proj66(const s_GUI_vec &v, const float *m)
{
    s_GUI_vec r;
    float w = 1.0f / (v.x * m[3] + v.y * m[7] + v.z * m[11] + m[15]);
    r.x = (v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12]) * w;
    r.y = (v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13]) * w;
    r.z = (v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]) * w;
    return r;
}
inline s_GUI_vec GAM_Vec66(float x, float y, float z)
{
    s_GUI_vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

class c_GAM_wnode {
public:
    void GetWorld(s_ED_mat *m);                     // 0x10032ee0
    s_ED_mat *World()
    {
        s_ED_mat t;
        GetWorld(&t);
        return &m_c;
    }
    int _00[3];
    s_ED_mat m_c;
};

struct s_SC_mapNod {
    int _00;
    c_GAM_wnode *m_4;
};

struct s_SC_mapPos {
    c_Vector3 m_scr;            // +0x00
    c_Vector3 m_0c;             // +0x0c world position
    c_Vector3 m_18;             // +0x18 map position
    c_Vector3 m_24;             // +0x24
};
void SC_CollectMapPos(s_SC_mapPos *out, unsigned int *n, s_SC_mapNod *nod);    // 0x1011b320

class c_GAM_drv66m {
public:
#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();
    VT10(0) VT10(1) VT10(2) VT10(3) VT10(4) VT10(5) VT10(6) VT10(7) VT10(8) VT10(9)
    VT10(10) VT10(11) VT10(12)
    virtual void V130(); virtual void V131(); virtual void V132(); virtual void V133(); virtual void V134();
    virtual void V135(); virtual void V136(); virtual void V137();
    virtual void Project(int n, c_Vector3 *in, c_Vector3 *out, int a, int b);     // +0x228
#undef VT10
};
extern c_GAM_drv66m *g_1077748c;
extern float g_10770ed8;

class c_GAM_fpv_map {
public:
    void Init(s_SC_mapNod *nod);                    // 0x1011b490

    int _00[5];
    s_SC_mapPos m_14;
    s_SC_mapPos m_44;
    float m_74, m_78;
    float m_7c, m_80;
    float m_84, m_88;
    float m_8c, m_90;
    s_SC_mapPos *m_94;
};

// STUB: GAME 0x1011b490 x87 order of the inlined projections and vector temps, logic complete
void c_GAM_fpv_map::Init(s_SC_mapNod *nod)
{
    unsigned int n;
    if (m_94) {
        m_14 = m_94[0];
        c_Vector3 v = m_14.m_24;
        m_14.m_0c = ED_TransformPoint(&v, nod->m_4->World());
        m_44 = m_94[1];
        v = m_44.m_24;
        m_44.m_0c = ED_TransformPoint(&v, nod->m_4->World());
        n = 2;
    } else {
        n = 0;
        SC_CollectMapPos(&m_14, &n, nod);
    }
    if (n != 2) {
        COM_message("c_GAM_fpv_map::CheckDums: wrong nr of dummies: %d", n);
        return;
    }

    c_Vector3 in[2];
    c_Vector3 out[2];
    in[0] = m_14.m_0c;
    in[1] = m_44.m_0c;
    g_1077748c->Project(2, &in[0], &out[0], 0, 0);
    m_14.m_scr.x = out[0].x;
    m_14.m_scr.y = out[0].y;
    m_14.m_scr.z = 0.0f;
    m_44.m_scr.x = out[1].x;
    m_44.m_scr.y = out[1].y;
    m_44.m_scr.z = 0.0f;
    g_1077748c->Project(1, &in[1], &out[1], 0, 0);
    m_44.m_scr.x = out[1].x;
    m_44.m_scr.y = out[1].y;

    c_Vector3 dm = m_14.m_18 - m_44.m_18;
    float lenMap = (float)sqrt(dm.x * dm.x + dm.y * dm.y + dm.z * dm.z);
    c_Vector3 ds = m_14.m_scr - m_44.m_scr;
    float lenScr = (float)sqrt(ds.x * ds.x + ds.y * ds.y + ds.z * ds.z);

    float m[16];
    memset(m, 0, sizeof(m));
    float c = (float)cos(g_10770ed8);
    float s = (float)sin(g_10770ed8);
    m[0] = c;
    m[1] = -s;
    m[4] = s;
    m[5] = c;
    m[10] = 1.0f;
    m[15] = 1.0f;

    float k = lenScr / lenMap;
    s_GUI_vec r = GAM_Proj66(GAM_Vec66(0.0f, -k, 0.0f), m);
    m_7c = r.x;
    m_80 = r.y;
    r = GAM_Proj66(GAM_Vec66(k, 0.0f, 0.0f), m);
    m_74 = r.x;
    m_78 = r.y;
    float q = lenMap / lenScr;
    r = GAM_Proj66(GAM_Vec66(0.0f, -q, 0.0f), m);
    m_8c = r.x;
    m_90 = r.y;
    r = GUI_Project(GAM_Vec66(q, 0.0f, 0.0f), m);
    m_84 = r.x;
    m_88 = r.y;
}

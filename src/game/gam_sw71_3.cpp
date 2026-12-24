// Worker 71: vehicle driver following a path (speed and steering command).
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_PHS_do;
struct c_PHS_dynamo { int _00[4]; c_Vector3 m_10; int _1c[0x54]; };
__declspec(dllimport) void PHS_GetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);

struct s_GAM_hvec { float x, y, z, w; };
struct s_GAM_matrix { float m[4][4]; };
struct s_GAM_matW { float m[4][4]; };
c_Vector3 GAM_Dehomogenize(const s_GAM_hvec *h);    // 0x100499d0
void GAM_MatDecompose(s_GAM_matW *m, float *a, float *b, float *c, float *d, float *e, float *f, float *g, float *h, float *i); // 0x10041eb0

struct s_GAM_trs71 { int _00[5]; float m_14; };
class c_GAM_nodW {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    c_Vector3 GetWorldPos()
    {
        s_GAM_matrix m;
        GetWorld(&m);
        return GAM_Dehomogenize((const s_GAM_hvec *)&m_c);
    }
    s_GAM_matW *Mat()
    {
        s_GAM_matrix m;
        GetWorld(&m);
        return &m_c;
    }
    int _00[3];
    s_GAM_matW m_c;
    int _4c[4];
    s_GAM_trs71 *m_5c;
    float Rot() { return m_5c->m_14; }
};

struct s_GAM_v2f {
    float x, y;
    s_GAM_v2f operator-(s_GAM_v2f v)
    {
        s_GAM_v2f r;
        r.x = x - v.x;
        r.y = y - v.y;
        return r;
    }
};
inline float GAM_Len2(const s_GAM_v2f &d) { return (float)sqrt(d.x * d.x + d.y * d.y); }

extern HANDLE g_1077774c;

class c_GAM_path2 {
public:
    float MaxTurn(float ang, float dist);           // 0x101a4540
    void Clear()
    {
        if (m_pts) {
            HeapFree(g_1077774c, 0, m_pts);
            m_pts = 0;
        }
        m_num = 0;
        m_cur = 0;
    }
    unsigned int m_num;
    unsigned int m_cur;
    s_GAM_v2f *m_pts;
};

struct s_GAM_vehEnt {
    int _00;
    c_GAM_nodW *m_4;
    int _08[33];
    c_PHS_do *m_8c;
};
struct s_GAM_vehObj {
    int _00[5];
    int m_14;
    s_GAM_vehEnt **m_18;
    int _1c[0x2b];
    int m_c8;
};
struct s_GAM_drvCmd {
    int m_0;
    int _04[2];
    float m_c;
    float m_10;
    int _14;
    float m_18;
};
class c_GAM_vehDrv {
public:
    int Func_101a4750(s_GAM_drvCmd *cmd);
    s_GAM_vehObj *m_0;
    int _004[0x93];
    int m_250;
    int _254[7];
    c_GAM_path2 m_270;
};

// STUB: GAME 0x101a4750 register and stack slot allocation, vector temporaries
int c_GAM_vehDrv::Func_101a4750(s_GAM_drvCmd *cmd)
{
    memset(cmd, 0, sizeof(*cmd));
    if (!(~m_0->m_c8 & 0x2000))
        return 1;
    cmd->m_0 = 1;
    switch (m_0->m_14) {
    case 2: {
        if (m_250 != 3)
            return 0;
        s_GAM_vehEnt *e = m_0->m_18[0];
        c_Vector3 pos = e->m_4->GetWorldPos();
        s_GAM_v2f me;
        me.x = pos.x;
        me.y = pos.y;
        c_GAM_path2 *path = &m_270;
        float d;
        {
            s_GAM_v2f dv;
            dv.x = path->m_pts[path->m_cur].x - pos.x;
            dv.y = path->m_pts[path->m_cur].y - pos.y;
            d = GAM_Len2(dv);
        }
        OSI_Set("dist: %2.2f", d);
        while (d < 5.0f) {
            if (++path->m_cur == path->m_num) {
                path->Clear();
                m_250 = 0;
                return 0;
            }
            s_GAM_v2f dv;
            dv.x = path->m_pts[path->m_cur].x - me.x;
            dv.y = path->m_pts[path->m_cur].y - me.y;
            d = GAM_Len2(dv);
            OSI_Set("dist: %2.2f", d);
        }
        c_PHS_dynamo dyn;
        PHS_GetObjectKinetics(e->m_8c, &dyn);
        float speed = (float)sqrt(dyn.m_10.x * dyn.m_10.x + dyn.m_10.y * dyn.m_10.y);
        float len = 0.0f;
        float ang;
        s_GAM_v2f *prev = &me;
        unsigned int i = path->m_cur;
        if (i < path->m_num) {
            ang = speed * 0.5f;
            do {
                s_GAM_v2f dv = path->m_pts[i] - *prev;
                len += GAM_Len2(dv);
                if (len > ang) {
                    ang = (float)atan2(dv.x, dv.y);
                    goto got;
                }
                prev = &path->m_pts[i];
                i++;
            } while (i < path->m_num);
        }
        ang = 0.0f;
    got:
        float rx, ry, rz, px, py, pz, sx, sy, sz;
        GAM_MatDecompose(e->m_4->Mat(), &rx, &ry, &rz, &px, &py, &pz, &sx, &sy, &sz);
        ang = COM_hlp_SetZero2Pi(ang);
        rz = COM_hlp_SetZero2Pi(rz);
        cmd->m_18 = COM_hlp_GetAnglesDiff(rz, ang);
        path->MaxTurn(e->m_4->Rot(), speed * 1.08f);
        cmd->m_c = 1.0f;
        return 1;
    }
    case 1: {
        if (m_250 != 3)
            return 0;
        s_GAM_vehEnt *e = m_0->m_18[0];
        c_Vector3 pos = e->m_4->GetWorldPos();
        c_GAM_path2 *path = &m_270;
        s_GAM_v2f dv;
        dv.x = path->m_pts[path->m_cur].x - pos.x;
        dv.y = path->m_pts[path->m_cur].y - pos.y;
        while (GAM_Len2(dv) < 2.0f) {
            if (++path->m_cur == path->m_num) {
                path->Clear();
                m_250 = 0;
                return 0;
            }
            dv.x = path->m_pts[path->m_cur].x - pos.x;
            dv.y = path->m_pts[path->m_cur].y - pos.y;
        }
        float rx, ry, rz, px, py, pz, sx, sy, sz;
        GAM_MatDecompose(e->m_4->Mat(), &rx, &ry, &rz, &px, &py, &pz, &sx, &sy, &sz);
        float ang = COM_hlp_SetZero2Pi((float)atan2(dv.x, dv.y));
        rz = COM_hlp_SetZero2Pi(rz);
        cmd->m_18 = COM_hlp_GetAnglesDiff(rz, ang);
        c_PHS_dynamo dyn;
        PHS_GetObjectKinetics(e->m_8c, &dyn);
        float speed = (float)sqrt(dyn.m_10.x * dyn.m_10.x + dyn.m_10.y * dyn.m_10.y) * 3.6f;
        float turn = path->MaxTurn(e->m_4->Rot(), speed * 0.2f);
        float lim = (3.2f - (float)pow(turn, 1.5)) * 11.0f;
        if (lim < 20.0f)
            lim = 20.0f;
        if (speed < lim)
            cmd->m_c = 1.0f;
        else if (lim * 1.5f < speed)
            cmd->m_10 = 1.0f;
        return 1;
    }
    default:
        return 0;
    }
}

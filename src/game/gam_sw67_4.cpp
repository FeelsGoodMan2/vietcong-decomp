// Camera tick: orbit view, spectator view, 3rd person view, hanging view in vehicles, first person view, water.
#include <windows.h>
#include <stdio.h>
#include <math.h>

class c_Vector3 {
public:
    c_Vector3() {}
    void operator+=(c_Vector3 v);                   // 0x100264c0
    float x, y, z;
};
inline float V_Len(const c_Vector3 &a) { return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }
inline c_Vector3 V_Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Mul(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
// b x a
inline c_Vector3 V_CrossR(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.z * b.y - a.y * b.z;
    r.y = a.x * b.z - a.z * b.x;
    r.z = a.y * b.x - a.x * b.y;
    return r;
}
inline void V_Norm(c_Vector3 *v)
{
    float l = V_Len(*v);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

class c_Matrix {
public:
    void Identity();                                // 0x10029b70
    c_Matrix *Init(int ident);                      // 0x10041d40
    void SetTranslate(float x, float y, float z);   // 0x10041d80
    void SetRotZ(float a);                          // 0x100b31e0
    c_Matrix &operator*=(const c_Matrix &b);        // 0x10031e70
    void Ident()
    {
        memset(this, 0, sizeof(*this));
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
    }
    void Move(float x, float y, float z)
    {
        c_Matrix t;
        t.Identity();
        t.SetTranslate(x, y, z);
        *this *= t;
    }
    void TurnZ(float a)
    {
        c_Matrix t;
        t.Identity();
        t.SetRotZ(a);
        *this *= t;
    }
    void MoveI(float x, float y, float z)
    {
        c_Matrix t;
        t.Init(1);
        t.SetTranslate(x, y, z);
        *this *= t;
    }
    void TurnZI(float a)
    {
        c_Matrix t;
        t.Init(1);
        t.SetRotZ(a);
        *this *= t;
    }
    float m[4][4];
};
inline void MAT_Mul(c_Matrix *out, const c_Matrix &a, const c_Matrix &b)
{
    c_Matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += b.m[k][j] * a.m[i][k];
    *out = r;
}
inline c_Vector3 V_Project(const c_Vector3 &v, const c_Matrix &m)
{
    c_Vector3 r;
    float w = 1.0f / (v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + m.m[3][3]);
    r.x = (v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0]) * w;
    r.y = (v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1]) * w;
    r.z = (v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2]) * w;
    return r;
}

// Vector with an (empty) destructor.
class c_GAM_pivot : public c_Vector3 {
public:
    ~c_GAM_pivot() {}
};

// Matrix passed by value.
struct s_GAM_mat4 {
    s_GAM_mat4() {}
    s_GAM_mat4(const s_GAM_mat4 &o) { memcpy(m, o.m, sizeof(m)); }
    float m[16];
};
s_GAM_mat4 GAM_Identity();                          // 0x101313b0
s_GAM_mat4 GAM_RotZ(float a);                       // 0x100d6f60
s_GAM_mat4 GAM_MatMul(s_GAM_mat4 a, s_GAM_mat4 b);  // 0x10033250
inline s_GAM_mat4 GAM_RotX(float a)
{
    float c = (float)cos(a);
    float s = (float)sin(a);
    s_GAM_mat4 m = GAM_Identity();
    m.m[6] = -s;
    m.m[5] = c;
    m.m[10] = c;
    m.m[9] = s;
    return m;
}

#define CAM_EPS 0.000001f
#define FABS(x) ((float)fabs(x))

// Splits a scaled rotation into its angles; only the rotation around z is wanted here. The original also works
// out the z scale, of which the optimizer left nothing but unused compares.
inline float GAM_MatAngleZ(const float *m)
{
    float x, y, z;
    float sx, cx, sy, cy, sz, cz;
    float kx, ky;
    if (FABS(m[1]) < CAM_EPS && m[0] != 0.0f) {
        z = 0.0f;
        y = (float)atan2(m[2], m[0]);
        if (FABS(y) > CAM_EPS) {
            sy = (float)sin(y);
            cy = (float)cos(y);
            if (FABS(cy) > CAM_EPS)
                kx = m[0] / cy;
            else
                kx = m[2] / sy;
            x = (float)atan2(m[4], sy * m[5]);
            cx = (float)cos(x);
            sx = (float)sin(x);
            if (FABS(cx) > CAM_EPS)
                ky = m[5] / cx;
            else if (FABS(m[4]) > CAM_EPS && FABS(sy) > CAM_EPS)
                ky = m[4] / (sx * sy);
            else
                ky = -(m[6] / (sx * cy));
        } else {
            kx = m[0];
            x = (float)atan2(-m[6], m[5]);
            cx = (float)cos(x);
            sx = (float)sin(x);
            if (FABS(cx) < CAM_EPS)
                ky = -(m[6] / sx);
            else
                ky = m[5] / cx;
        }
    } else if (FABS(m[0]) < CAM_EPS) {
        y = (float)atan2(-m[2], m[1]);
        cy = (float)cos(y);
        if (FABS(cy) < CAM_EPS) {
            sy = (float)sin(y);
            kx = m[2] / sy;
            x = (float)atan2(m[5], sy * m[4]);
        } else {
            kx = -(m[1] / cy);
            x = (float)atan2(-m[6], cy * m[4]);
        }
        sx = (float)sin(x);
        cx = (float)cos(x);
        if (FABS(m[0]) < CAM_EPS) {
            sy = (float)sin(y);
            z = (float)asin(-(m[1] / (cy * kx)));
        } else
            z = (float)acos(m[0] / (cy * kx));
        if (FABS(cx) < CAM_EPS) {
            if (FABS(m[5]) > CAM_EPS && FABS(sy) > CAM_EPS)
                ky = -(m[5] / (sx * sy));
            else
                ky = -(m[6] / (sx * cy));
        } else
            ky = m[4] / cx;
    } else {
        z = (float)atan2(-m[1], m[0]);
        cz = (float)cos(z);
        sz = (float)sin(z);
        float t = -(sz * m[2] / m[1]);
        y = (float)atan(t);
        cy = (float)cos(y);
        sy = (float)sin(y);
        x = (float)atan2(t * cz * m[10] + m[8], sz * m[10] / cy);
        cx = (float)cos(x);
        sx = (float)sin(x);
        float d;
        if (FABS(sy) > CAM_EPS)
            kx = m[2] / sy;
        else if (FABS(d = cz * cy) > CAM_EPS)
            kx = m[0] / d;
        else if (FABS(d = -(sz * cy)) > CAM_EPS)
            kx = m[1] / d;
        else
            kx = 1.0f;
        if (FABS(d = sx * cy) > CAM_EPS)
            ky = -(m[6] / d);
        else if (FABS(d = cz * sx * sy + sz * cx) > CAM_EPS)
            ky = m[4] / d;
        else if (FABS(d = cz * cx - sz * sx * sy) > CAM_EPS)
            ky = m[5] / d;
        else
            ky = 1.0f;
    }
    if (kx < 0.0f && ky < 0.0f)
        z += 3.14159274f;
    return z;
}

struct I3D_CameraProp {
    c_Vector3 m_pos;                        // +0x0
    float m_fov;                            // +0xc
    float m_near;                           // +0x10
    float m_far;                            // +0x14
    float m_18;                             // +0x18
    float m_1c;                             // +0x1c
    float m_20;                             // +0x20
    c_Vector3 m_dir;                        // +0x24
    c_Vector3 m_up;                         // +0x30
    void *m_water;                          // +0x3c
};
struct INP_Mouse {
    unsigned char _0[0xc];
    float m_dx;                             // +0xc
    float m_dy;                             // +0x10
    unsigned char _14[0x2c];
    int m_40;                               // +0x40
    int m_44;                               // +0x44
    unsigned char _48[0x74];
    int m_bc;                               // +0xbc
};
struct s_sphere { c_Vector3 m_pos; float m_r; };
struct s_INP_UniControl { int m_0; };
struct s_COL_obj;
struct s_COL_past_info;
struct s_COM_COL_sphdo;
struct s_COL_obj_init_info { int m_0; int m_4; s_sphere *m_8; };
class c_PHS_do;
struct c_PHS_dynamo {
    c_Vector3 m_pos;                        // +0x0
    unsigned char _c[0x4];
    c_Vector3 m_vel;                        // +0x10
    int m_n;                                // +0x1c
    unsigned char _20[0x50];
    c_Vector3 m_70[20];                     // +0x70
    c_Vector3 m_160;                        // +0x160
};
struct s_SEC {
    unsigned char _0[0xe6c];
    float m_e6c;                            // +0xe6c
};
struct c_cface {
    c_Vector3 m_0;                          // +0x0
    unsigned char _c[0x18];
    c_Vector3 m_24;                         // +0x24
    unsigned char _30[0x8];
    s_SEC *m_38;                            // +0x38
};
struct s_COM_SceneLightFog {
    unsigned char _0[0x24];
    float m_24;                             // +0x24
    float m_28;                             // +0x28
};

__declspec(dllimport) INP_Mouse *INP_GetMouseState();
__declspec(dllimport) int INP_GetKey(unsigned long k);
__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long k);
__declspec(dllimport) float INP_UC_GetStatus(s_INP_UniControl *c);
__declspec(dllimport) unsigned long INP_UC_GetStatusJustPressed(s_INP_UniControl *c);
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) c_Matrix *SetRotationMatrix(c_Vector3 *axis, float a, c_Matrix *m);
__declspec(dllimport) void COM_SPO_CameraTeleported();
__declspec(dllimport) void REN_SetCamera(I3D_CameraProp *c);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long cp);
__declspec(dllimport) void COM_SndExt_SetCameraEnv(unsigned long e);
__declspec(dllimport) void COM_I3DCamera_DirUp_From_RXYZ(I3D_CameraProp *c, float x, float y, float z);
__declspec(dllimport) s_COL_obj *COL_OBJ_Create(s_COL_obj_init_info *i);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) void COL_OBJ_SetDir(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) c_Vector3 COL_OBJ_GetPos(s_COL_obj *o);
__declspec(dllimport) void COL_OBJ_DoTick(s_COL_obj *o, float t, s_COL_past_info *p, float f, s_COM_COL_sphdo *s, char *name);
__declspec(dllimport) void PHS_GetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void PHS_Object_GetBSphere(c_PHS_do *o, s_sphere *s);
__declspec(dllimport) s_COM_SceneLightFog *COM_REN_GetSceneLightFog();
__declspec(dllimport) void COM_REN_SetSceneLightFog(s_COM_SceneLightFog *f);
__declspec(dllimport) void WAT_OCT_GetFaces(c_Vector3 *p, float r, c_cface **f, unsigned long *n);
__declspec(dllimport) int CALC_InterLineCface(c_Vector3 *a, c_Vector3 *b, c_cface *f, float *t, float *u);
__declspec(dllimport) float CALC_DistPointPlane(c_Vector3 *p, c_Vector3 *o, c_Vector3 *n);

class c_GAM_wnode {
public:
    void GetWorld(c_Matrix *m);                     // 0x10032ee0
    const float *World()
    {
        c_Matrix t;
        GetWorld(&t);
        return m_c;
    }

    int _00[3];
    float m_c[16];
};
struct s_NOD {
    unsigned char _0[0x4];
    c_GAM_wnode *m_4;                       // +0x4
    unsigned char _8[0x84];
    c_PHS_do *m_8c;                         // +0x8c
};
class c_GAM_mwp {
public:
    float Get5c14();                                // 0x101313f0
};
struct s_GAM_mwpSeat { s_NOD *m_0; c_GAM_mwp *m_4; };
class c_GAM_heli {
public:
    s_GAM_mwpSeat *GetMwp();                        // 0x10187500

    s_NOD *m_0;
};
struct s_GAM_vehRef { int m_0; c_GAM_heli *m_4; };
struct s_GAM_seat {
    unsigned char _0[0x10];
    int m_10;                               // +0x10
};
struct s_GAM_timedVec {
    int Get(c_Vector3 *out);                        // 0x1017f240
    int m_0;
};
struct s_GAM_rot844 {
    unsigned char _0[0x10];
    float m_10;                             // +0x10
    float m_14;                             // +0x14
};
class c_GAM_player {
public:
    float Get_fc();                                 // 0x1018ba30
    float Get_f4();                                 // 0x1018ba40
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
    s_GAM_vehRef *Ptr14();                          // 0x10134320
    int GetCamera(I3D_CameraProp *c);               // 0x1017c3e0
    c_Vector3 GetViewPos(int a);                    // 0x1018bba0
    float GetSneakPitch();                          // 0x1017d890
    float GetRecoil_9c();                           // 0x1017bf10
    float GetRecoil_a0();                           // 0x1017bf80
    float GetViewRy();                              // 0x10172a60
    float GetZoom();                                // 0x1018dec0

    unsigned char _0[0x14];
    int m_14;                               // +0x14
    s_NOD **m_18;                           // +0x18
    s_GAM_seat *m_1c;                       // +0x1c
    unsigned char _20[0x14];
    c_Vector3 m_34;                         // +0x34
    c_Vector3 m_40;                         // +0x40
    c_Vector3 m_4c;                         // +0x4c
    unsigned char _58[0x2b0];
    int m_308;                              // +0x308
    unsigned char _30c[0x360];
    unsigned long m_66c;                    // +0x66c
    unsigned char _670[0x1d4];
    s_GAM_rot844 m_844;                     // +0x844
    unsigned char _85c[0x22c];
    s_GAM_timedVec m_a88;                   // +0xa88
};
struct s_GAM_mpPl {
    unsigned char _0[0x48];
    unsigned short m_name[0x40];            // +0x48
    unsigned char _c8[0x2c];
    c_GAM_player *m_ply;                    // +0xf4
};
// Object hanging on a string; the vehicle cameras use it.
struct s_GAM_hang {
    c_Vector3 m_pos;                        // +0x0
    c_Vector3 m_vel;                        // +0xc
    c_Vector3 m_dir;                        // +0x18
    c_Vector3 m_up;                         // +0x24
    c_Vector3 m_30;                         // +0x30
    c_Vector3 m_3c;                         // +0x3c
    c_Vector3 m_48;                         // +0x48
    unsigned char _54[0x44];
    int m_98;                               // +0x98
    int m_9c;                               // +0x9c
};
struct s_GAM_188 { c_Vector3 m_pos; c_Vector3 m_look; };

class c_GAM_drv7 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual unsigned int GetRes();                  // +0x3c
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void SetCam(I3D_CameraProp *c);         // +0x6c
    virtual I3D_CameraProp *GetCam();               // +0x70
};
class c_ED_ent_list {
public:
    int Pick(unsigned int x, unsigned int y, c_Vector3 *pos, c_Vector3 *nrm, int flags); // 0x10048770
    int m_0;
};
class c_GAM_ambMap {
public:
    void Sample(c_Vector3 p);                       // 0x100d9570
    float Get14();                                  // 0x100d9940
    float Get14Or1();                               // 0x100d9950
    int m_0;
};
class c_GAM_ViewAnim {
public:
    int Tick(float dt);                             // 0x100cfd30
    void GetCamera(I3D_CameraProp *c);              // 0x100cfe30
    int m_0;
};
class c_GNET_SpectatorCtrl {
public:
    int FillCamera(I3D_CameraProp *c);              // 0x10147650
    int m_0;
};
class c_GAM_RenderControlScript {
public:
    void DoTick(float dt);                          // 0x100c4c30
    int m_0;
};

void GAM_CursorSave(int hide);                      // 0x10037700
void GAM_CursorRestore(int show);                   // 0x10037750
s_GAM_mpPl *GAM_MP_FindPlayer(int id);              // 0x1014b590
int GAM_NextSpectated(int id, int dir, int same);   // 0x101636b0
void GAM_10115f10(const unsigned short *s);         // 0x10115f10
int GAM_10165de0(int to, int v);                    // 0x10165de0
int GAM_GetTrackCam(I3D_CameraProp *c);             // 0x10031700
void GAM_FreeCamTick(I3D_CameraProp *c, float dt);  // 0x1012c5d0
int GAM_HangInit(s_GAM_hang *h, c_PHS_dynamo *k, c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *up, float maxPos, float spring,
    float friction, float maxEnd, float f64, float f68, float f78, float f7c, c_GAM_wnode *n); // 0x1012c930
int GAM_HangTick(s_GAM_hang *h, c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *up, c_Vector3 *move, c_Vector3 *end, float dt); // 0x1012cee0
int GAM_HangFollow(s_GAM_hang *h, c_PHS_dynamo *k, float dist); // 0x1012dd30
int GAM_HangFromNode(s_GAM_hang *h, c_GAM_wnode *n); // 0x1012e030
int GAM_MatFromDirUp(const c_Vector3 *a, const c_Vector3 *b, float *f); // 0x1012db90
c_Vector3 GUI_Project(const c_Vector3 &v, const float *m); // 0x10025340
void GAM_Get3pvCamera(c_GAM_player *pl, s_GAM_mat4 *m, c_Vector3 *pos, c_Vector3 *look, float dist); // 0x1012e570
void GAM_SetInWater(void *p, float dt);             // 0x1012e400

extern int g_10777858;
extern c_GAM_drv7 *g_1077748c;
extern c_ED_ent_list g_1022fc70;
extern c_Vector3 g_10778178;
extern float g_10777648, g_107781bc;
extern c_GAM_ambMap g_106c4e10;
extern float g_10779138, g_1077913c, g_10779140, g_106a5284;
extern int g_1077814c;
extern int g_10778124;
extern c_GAM_player *g_1080d458;
extern int g_1077813c;
extern int g_10777c90;
extern s_INP_UniControl g_10777b80, g_10777b84, g_10777b88, g_10777b8c, g_10777bcc, g_10777bd8;
extern float g_10778130, g_10778134, g_10778138;
extern int g_107967f0;
extern unsigned short g_107c0f44;
extern int *g_107c0fa0;
extern int g_107781a8;
extern float g_107781ac;
extern int g_10779258, g_10779264;
extern c_GAM_ViewAnim g_10777650;
extern int g_107c0f58;
extern c_GNET_SpectatorCtrl g_107ae320;
extern int g_10778048;
extern c_Vector3 g_1077804c, g_10778058;
extern float g_10777714;
extern s_COL_obj *g_107781a0;
extern HANDLE g_1077774c;
extern int g_107792a0;
extern s_GAM_hang g_10777860;
extern s_GAM_188 g_10778188;
extern int g_1077812c;
extern float g_10777488, g_10777484;
extern float g_10204bac;
extern I3D_CameraProp g_10800a38;
extern int g_10778140;
extern c_GAM_RenderControlScript g_106ad4b0;

inline void GAM_HangStart(c_PHS_dynamo *k)
{
    PHS_GetObjectKinetics(g_1080d458->m_18[0]->m_8c, k);
    GAM_HangInit(&g_10777860, k, &g_1080d458->m_34, &g_1080d458->m_40, &g_1080d458->m_4c, 0.1f, 200.0f, 18.0f, 0.3f, 0.3f,
        18.0f, 50.0f, 5.0f, g_1080d458->m_18[0]->m_4);
}

// STUB: GAME 0x1012e880 logic complete; smaller frame (block locals share slots), matrix temporaries, jump targets merged differently
void GAM_1012e880(float dt)
{
    I3D_CameraProp cam;
    s_GAM_mat4 rot;
    c_GAM_player *ply;
    float yaw, pitch;
    int spect;
    unsigned short text[0x100];
    c_cface *faces[100];

    if (g_10777858 == 1) {
        INP_Mouse *ms = INP_GetMouseState();
        if (ms->m_44 == 1 && INP_GetKey(0x38) == 1) {
            static c_GAM_pivot s_pivot;             // 0x107781b0, guard 0x10778168
            I3D_CameraProp *c = g_1077748c->GetCam();
            if (ms->m_bc == 1 || INP_GetKeyJustPressed(0x38) == 1) {
                c_Vector3 nrm;
                GAM_CursorSave(1);
                if (!g_1022fc70.Pick(g_1077748c->GetRes() >> 1, g_1077748c->GetRes() >> 1, &s_pivot, &nrm, 0))
                    *(c_Vector3 *)&s_pivot = V_Add(c->m_pos, V_Mul(c->m_dir, 50.0f));
            }
            OSI_Set("ORBIT - (%.2f, %.2f, %.2f)", s_pivot.x, s_pivot.y, s_pivot.z);

            c_Matrix toPivot, rotAxis, rotZ, back, m;
            toPivot.Ident();
            toPivot.Move(-s_pivot.x, -s_pivot.y, -s_pivot.z);
            rotAxis.Ident();
            c_Vector3 axis = V_CrossR(c->m_up, c->m_dir);
            SetRotationMatrix(&axis, ms->m_dy * 0.01f, &rotAxis);
            rotZ.Ident();
            rotZ.TurnZ(ms->m_dx * 0.01f);
            back.Ident();
            back.Move(s_pivot.x, s_pivot.y, s_pivot.z);
            MAT_Mul(&m, toPivot, rotAxis);
            MAT_Mul(&m, m, rotZ);
            MAT_Mul(&m, m, back);

            c_Vector3 p0 = c->m_pos;
            c_Vector3 p1 = V_Add(p0, c->m_dir);
            c_Vector3 p2 = V_Add(p0, c->m_up);
            p0 = V_Project(p0, m);
            p1 = V_Project(p1, m);
            p2 = V_Project(p2, m);
            c->m_pos = p0;
            c->m_dir = V_Sub(p1, p0);
            c_Vector3 r = V_CrossR(V_Sub(p2, p0), c->m_dir);
            c_Vector3 up;
            up.x = r.y * c->m_dir.z - r.z * c->m_dir.y;
            up.y = r.z * c->m_dir.x - r.x * c->m_dir.z;
            up.z = r.x * c->m_dir.y - r.y * c->m_dir.x;
            c->m_up = up;
            V_Norm(&c->m_dir);
            V_Norm(&c->m_up);
            g_1077748c->SetCam(c);
            g_10778178 = c->m_pos;
            g_107781bc = -(float)atan2(c->m_dir.x, c->m_dir.y);
            g_10777648 = -(float)atan2(c->m_dir.z, sqrt(c->m_dir.x * c->m_dir.x + c->m_dir.y * c->m_dir.y));
            c->m_far = g_106c4e10.Get14() * g_10779138 * g_106a5284;
            COM_SPO_CameraTeleported();
            REN_SetCamera(c);
            return;
        }
        if (!ms->m_40)
            GAM_CursorRestore(1);
    }

    g_1077814c = 0;
    COM_EXCP_SetProc(1, g_10778124);
    switch (g_10778124) {
    case 0:
    case 1:
        if (g_10778178.z > 90000.0f)
            g_10778178.z -= 100000.0f;
    case 2:
    case 3:
        if (!g_1080d458 && g_10778124 != 0) {
            COM_SPO_CameraTeleported();
            g_10778124 = 0;
        }
        break;
    case 4: {
        s_GAM_mpPl *p = GAM_MP_FindPlayer(g_1077813c);
        if (p && p->m_ply) {
            float dx, dy;
            if (g_10777c90) {
                dx = INP_UC_GetStatus(&g_10777b80);
                dx = dx - INP_UC_GetStatus(&g_10777b84);
                dy = INP_UC_GetStatus(&g_10777b8c);
                dy = dy - INP_UC_GetStatus(&g_10777b88);
            } else {
                dx = 0.0f;
                dy = 0.0f;
            }
            g_10778134 += dx * 0.01f;
            g_10778130 += dy * 0.01f;
            if (g_10778130 < 0.1f)
                g_10778130 = 0.1f;
            else if (g_10778130 > 1.5f)
                g_10778130 = 1.5f;
            g_10778138 -= dt;
            if (g_107967f0 && g_10778138 < 0.0f) {
                int dir;
                if (INP_UC_GetStatusJustPressed(&g_10777bd8))
                    dir = 1;
                else
                    dir = INP_UC_GetStatusJustPressed(&g_10777bcc) ? -1 : 0;
                if (g_107c0f44 & 8)
                    dir = 0;
                int id = GAM_NextSpectated(g_1077813c, dir, (unsigned char)~g_107c0f44 & 1);
                if (id != g_1077813c) {
                    g_1077813c = id;
                    swprintf(text, UNI_AnsiToUniBuf("%s %s", 0), WTXT_Get(0x43c), GAM_MP_FindPlayer(id)->m_name);
                    GAM_10115f10(text);
                    g_107781a8 = 1;
                    if (g_107c0fa0)
                        GAM_10165de0(*g_107c0fa0, id);
                }
            }
        } else if (g_10778124 != 0) {
            COM_SPO_CameraTeleported();
            g_10778124 = 0;
        }
        break;
    }
    }

    g_107781ac -= dt;
    if (g_10779258 && GAM_GetTrackCam(&cam)) {
        COM_SPO_CameraTeleported();
        goto done;
    }
    if (g_10777650.Tick(dt)) {
        COM_SPO_CameraTeleported();
        g_10777650.GetCamera(&cam);
        goto done;
    }
    if (g_107c0f58 == 10) {
        cam = *g_1077748c->GetCam();
        COM_SPO_CameraTeleported();
        COM_SndExt_SetCameraEnv(0);
        g_107ae320.FillCamera(&cam);
        COM_SPO_CameraTeleported();
        goto done;
    }

    switch (g_10778124) {
    case 4: {
        COM_SPO_CameraTeleported();
        s_GAM_mpPl *p = GAM_MP_FindPlayer(g_1077813c);
        if (!p)
            goto noPlayer;
        ply = p->m_ply;
        if (ply) {
            yaw = ply->Get_fc() + g_10778134;
            pitch = g_10778130;
            spect = 1;
            goto thirdPerson;
        }
    }
    case 2:
        COM_SPO_CameraTeleported();
        ply = g_1080d458;
        if (!ply)
            goto noPlayer;
        yaw = 0.0f;
        pitch = 0.0f;
        spect = 0;
        goto thirdPerson;
    case 5:
        cam.m_up.x = 0.0f;
        cam.m_up.y = 0.0f;
        cam.m_up.z = 1.0f;
        switch (g_10778048) {
        case 0:
            goto noPlayer;
        case 1:
            goto firstPerson;
        case 2:
            cam.m_pos = g_1077804c;
            cam.m_dir = g_10778058;
            cam.m_fov = 1.3089969f;
            cam.m_20 = 1.0f;
            cam.m_1c = 1.0f;
            break;
        }
        {
            // up = (dir x (0,0,1)) x dir
            c_Vector3 r, up;
            r.x = cam.m_dir.y - 0.0f;
            r.y = 0.0f - cam.m_dir.x;
            r.z = 0.0f;
            up.x = cam.m_dir.z * r.y - cam.m_dir.y * r.z;
            up.y = cam.m_dir.x * r.z - cam.m_dir.z * r.x;
            up.z = cam.m_dir.y * r.x - cam.m_dir.x * r.y;
            cam.m_up = up;
        }
        goto done;
    noPlayer:
        if (g_10778124 != 0) {
            COM_SPO_CameraTeleported();
            g_10778124 = 0;
        }
    case 0:
        COM_SPO_CameraTeleported();
    case 1:
        if (g_10779264) {
            GAM_FreeCamTick(&cam, g_10777714);
            goto water;
        }
        COM_SndExt_SetCameraEnv(0);
        goto freeCam;
    case 3:
        if (g_1080d458->Is_2d0_08_NotPositive()) {
            ply = g_1080d458;
            g_107781a8 = 1;
            yaw = 0.0f;
            spect = 0;
            goto thirdPerson;
        }
        COM_SndExt_SetCameraEnv(g_1080d458->m_66c);
        if (g_1077812c)
            goto firstPerson;
        goto freeCam;
    default:
        goto done;
    }

thirdPerson:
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
    switch (ply->m_14) {
    case 0:
        if (!spect) {
            pitch = 0.3f;
            yaw = ply->Get_fc();
        }
        rot = GAM_MatMul(GAM_RotZ(yaw), GAM_RotX(pitch));
        break;
    case 1:
        yaw = GAM_MatAngleZ(ply->m_18[0]->m_4->World());
        rot = GAM_MatMul(GAM_RotZ(yaw), GAM_RotX(0.3f));
        break;
    case 2:
        yaw = GAM_MatAngleZ(ply->m_18[0]->m_4->World());
        rot = GAM_MatMul(GAM_RotZ(yaw), GAM_RotX(0.3f));
        break;
    case 3:
        rot = GAM_MatMul(GAM_RotZ(ply->Ptr14()->m_4->GetMwp()->m_4->Get5c14() + 3.14159274f), GAM_RotX(0.3f));
        break;
    case 4:
        rot = GAM_MatMul(GAM_RotZ(ply->Get_fc()), GAM_RotX(0.3f));
        break;
    }
    if (ply->m_14 == 1) {
        if (g_107792a0 != 2) {
            c_PHS_dynamo k;
            GAM_HangStart(&k);
            g_107792a0 = 2;
            COL_OBJ_SetPos(g_107781a0, &k.m_pos);
        }
        {
            c_PHS_dynamo k;
            s_sphere sph;
            PHS_GetObjectKinetics(g_1080d458->m_18[0]->m_8c, &k);
            if (k.m_vel.x * k.m_vel.x + k.m_vel.y * k.m_vel.y + k.m_vel.z * k.m_vel.z < 0.0001f) {
                // standing vehicle: the mouse turns the camera around it
                INP_Mouse *ms = INP_GetMouseState();
                c_Matrix turn, toObj, back, m;
                turn.Ident();
                toObj.Ident();
                back.Ident();
                float a = dt * ms->m_dx * 0.785398185f;
                turn.TurnZI(a);
                toObj.MoveI(-k.m_pos.x, -k.m_pos.y, -k.m_pos.z);
                back.MoveI(k.m_pos.x, k.m_pos.y, k.m_pos.z);
                MAT_Mul(&m, toObj, turn);
                MAT_Mul(&m, m, back);
                g_10777860.m_30 = V_Project(g_10777860.m_30, m);
            }
            PHS_Object_GetBSphere(g_1080d458->m_18[0]->m_8c, &sph);
            GAM_HangFollow(&g_10777860, &k, sph.m_r * 2.5f);
            c_Vector3 d = V_Sub(g_10777860.m_30, COL_OBJ_GetPos(g_107781a0));
            COL_OBJ_SetDir(g_107781a0, &d);
            COL_OBJ_DoTick(g_107781a0, 1.0f, 0, 0.0f, 0, "3pv camera");
            cam.m_pos = COL_OBJ_GetPos(g_107781a0);
            cam.m_dir = g_10777860.m_3c;
            cam.m_up = g_10777860.m_48;
        }
        goto lens;
    }
    {
        c_Vector3 pos, look;
        float t;
        g_107792a0 = 0;
        GAM_Get3pvCamera(ply, &rot, &pos, &look, 0.0f);
        if (g_107781a8) {
            g_107781a8 = 0;
            t = 1.0f;
        } else {
            t = g_10777714 * 5.0f;
            if (t > 1.0f)
                t = 1.0f;
        }
        float s = 1.0f - t;
        g_10778188.m_pos = V_Add(V_Mul(pos, t), V_Mul(g_10778188.m_pos, s));
        cam.m_pos = g_10778188.m_pos;
        g_10778188.m_look = V_Add(V_Mul(look, t), V_Mul(g_10778188.m_look, s));
        float dx = g_10778188.m_look.x - cam.m_pos.x;
        float dy = g_10778188.m_look.y - cam.m_pos.y;
        float dz = g_10778188.m_look.z - cam.m_pos.z;
        COM_I3DCamera_DirUp_From_RXYZ(&cam, -(float)atan2(dz, sqrt(dx * dx + dy * dy)), 0.0f, (float)atan2(-dx, dy));
        cam.m_fov = 1.3089969f;
        cam.m_20 = 1.0f;
        cam.m_1c = 1.0f;
        COM_SndExt_SetCameraEnv(0);
    }
    goto done;

freeCam:
    cam.m_pos = g_10778178;
    COM_I3DCamera_DirUp_From_RXYZ(&cam, g_10777648, 0.0f, g_107781bc);
lens:
    cam.m_fov = 1.3089969f;
    cam.m_20 = 1.0f;
    cam.m_1c = 1.0f;
    goto done;

firstPerson:
    cam.m_fov = 1.3089969f;
    g_1077814c = 1;
    if (!g_1080d458->GetCamera(&cam)) {
        cam.m_pos = g_1080d458->GetViewPos(0);
        if (g_1080d458 && g_1080d458->m_14 == 1 && g_1080d458->m_1c->m_10 == 1) {
            if (g_107792a0 != 1) {
                c_PHS_dynamo k;
                GAM_HangStart(&k);
                g_107792a0 = 1;
            }
            if (g_10777860.m_98 != 1) {
                c_PHS_dynamo k;
                s_GAM_mat4 m;
                PHS_GetObjectKinetics(g_1080d458->m_18[0]->m_8c, &k);
                GAM_HangTick(&g_10777860, &cam.m_pos, &g_1080d458->m_40, &g_1080d458->m_4c, &k.m_vel, &k.m_160, dt);
                cam.m_pos += g_10777860.m_pos;
                GAM_MatFromDirUp(&g_1080d458->m_40, &g_1080d458->m_4c, m.m);
                cam.m_dir = GUI_Project(g_10777860.m_dir, m.m);
                cam.m_up = GUI_Project(g_10777860.m_up, m.m);
            } else {
                c_PHS_dynamo k;
                PHS_GetObjectKinetics(g_1080d458->m_18[0]->m_8c, &k);
                GAM_HangFromNode(&g_10777860, g_1080d458->m_18[0]->m_4);
                cam.m_pos = g_10777860.m_pos;
                cam.m_dir = g_10777860.m_dir;
                cam.m_up = g_10777860.m_up;
            }
        } else
            g_107792a0 = 0;
        switch (g_1080d458->m_14) {
        case 1:
            if (g_107792a0)
                break;
            goto seatDir;
        case 3:
            cam.m_fov = 1.0471976f;
        case 2:
        case 4:
        seatDir:
            cam.m_dir = g_1080d458->m_40;
            cam.m_up = g_1080d458->m_4c;
            break;
        default: {
            c_Vector3 v;
            float sneak = g_1080d458->m_308 ? g_1080d458->GetSneakPitch() : 0.0f;
            g_1080d458->m_a88.Get(&v);
            s_GAM_rot844 *r = &g_1080d458->m_844;
            float z = r->m_14 - g_1080d458->Get_fc();
            z = z - g_1080d458->GetRecoil_a0() + v.z;
            float y = g_1080d458->GetViewRy() + v.y;
            float x = g_1080d458->GetRecoil_9c();
            x = g_1080d458->Get_f4() + x + r->m_10 + v.x + sneak;
            COM_I3DCamera_DirUp_From_RXYZ(&cam, x, y, z);
            break;
        }
        }
    }
    cam.m_1c = g_1080d458->GetZoom();
    cam.m_fov *= cam.m_1c;
    cam.m_20 = cam.m_1c * cam.m_1c;

done:
    g_106c4e10.Sample(cam.m_pos);
    cam.m_near = 0.1f;
    cam.m_far = g_106c4e10.Get14() * g_10779138 * g_106a5284;
    {
        s_COM_SceneLightFog *f = COM_REN_GetSceneLightFog();
        f->m_24 = g_106c4e10.Get14() * g_1077913c;
        f->m_28 = g_106c4e10.Get14Or1() * g_10779140;
        COM_REN_SetSceneLightFog(f);
    }

water:
    {
        unsigned long n = 100;
        c_Vector3 a, b;
        float d;
        cam.m_18 = g_10777488 / g_10777484;
        cam.m_water = 0;
        b.x = 0.001f;
        b.y = 0.0f;
        b.z = g_10204bac;
        WAT_OCT_GetFaces(&cam.m_pos, g_10204bac, faces, &n);
        a = cam.m_pos;
        a.z = cam.m_pos.z - 0.12f;
        for (unsigned int i = 0; i < n; i++) {
            b.z = faces[i]->m_38->m_e6c;
            if (!CALC_InterLineCface(&a, &b, faces[i], &d, 0))
                continue;
            d = CALC_DistPointPlane(&cam.m_pos, &faces[i]->m_0, &faces[i]->m_24);
            if (d < 0.0f)
                cam.m_pos.z += d + 0.12f;
            else {
                if (d < 0.12f)
                    cam.m_pos.z -= 0.12f - d;
                cam.m_water = faces[i]->m_38;
            }
            break;
        }
        GAM_SetInWater(cam.m_water, dt);
        g_10800a38 = cam;
        REN_SetCamera(&cam);
        if (g_10778140) {
            COM_SPO_CameraTeleported();
            g_10778140--;
        }
        g_106ad4b0.DoTick(dt);
    }
}

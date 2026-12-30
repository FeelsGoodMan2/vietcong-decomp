// Swarm worker 81: item tick.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_GAM_mat81 { float m[4][4]; };
inline c_Vector3 GAM_MatPos81(s_GAM_mat81 *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * w;
    v.y = m->m[3][1] * w;
    v.z = m->m[3][2] * w;
    return v;
}
struct s_GAM_xform { c_Vector3 m_0; float m_c, m_10, m_14, m_18, m_1c, m_20; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_mat81 *m);                  // 0x10032ee0
    c_Vector3 WorldPos()
    {
        s_GAM_mat81 w;
        GetWorld(&w);
        return GAM_MatPos81(&m_c);
    }
    void SetRot(float x, float y, float z)
    {
        m_5c->m_c = x;
        m_5c->m_10 = y;
        m_5c->m_14 = z;
        m_64 |= 4;
    }
    int _00[3];
    s_GAM_mat81 m_c;
    int _4c[4];
    s_GAM_xform *m_5c;
    int m_60;
    int m_64;
};
struct s_NOD { int m_0; c_GAM_wnode *m_4; int _08[28]; int m_78; };
class c_PHS_do {
public:
    int m_0;
    s_NOD *m_4;
    int _08[2];
    unsigned char m_10;
};
struct c_PHS_dynamo { int _00[4]; c_Vector3 m_10; int _1c[0x54]; };
struct s_EFF;
struct s_GAM_itMsg { int m_0; s_NOD *m_4; int _08[5]; float m_1c; };
#pragma pack(push, 1)
struct s_GAM_msg25 {
    char m_msg;
    c_Vector3 m_pos;
    int m_0d;
    int m_who;
    int m_15;
};
#pragma pack(pop)

__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void *SCR_ExecScript(int a, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void PHS_SetObjectUsesEulerAngles(c_PHS_do *o, int on);
__declspec(dllimport) void PHS_GetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void PHS_SetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) s_EFF *PTC_Create_Static(unsigned long id, c_Vector3 *pos, float a, float b);
__declspec(dllimport) float PTC_GetRepeat(unsigned long id);

class c_GAM_drv7 {
public:
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003();
    virtual void V004(); virtual void V005(); virtual void V006(); virtual void V007();
    virtual void V008(); virtual void V009(); virtual void V00a(); virtual void V00b();
    virtual void V00c(); virtual void V00d(); virtual void V00e(); virtual void V00f();
    virtual void V010(); virtual void V011(); virtual void V012(); virtual void V013();
    virtual void V014(); virtual void V015(); virtual void V016(); virtual void V017();
    virtual void V018(); virtual void V019(); virtual void V01a(); virtual void V01b();
    virtual void V01c(); virtual void V01d(); virtual void V01e(); virtual void V01f();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023();
    virtual void V024(); virtual void V025(); virtual void V026(); virtual void V027();
    virtual void V028(); virtual void V029(); virtual void V02a(); virtual void V02b();
    virtual void V02c(); virtual void V02d(); virtual void V02e(); virtual void V02f();
    virtual void V030(); virtual void V031(); virtual void V032(); virtual void V033();
    virtual void V034(); virtual void V035(); virtual void V036(); virtual void V037();
    virtual void V038(); virtual void V039(); virtual void V03a(); virtual void V03b();
    virtual void V03c(); virtual void V03d(); virtual void V03e(); virtual void V03f();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043();
    virtual void V044(); virtual void V045(); virtual void V046(); virtual void V047();
    virtual void V048(); virtual void V049(); virtual void V04a(); virtual void V04b();
    virtual void V04c(); virtual void V04d(); virtual void V04e(); virtual void V04f();
    virtual void V050(); virtual void V051(); virtual void V052(); virtual void V053();
    virtual void V054(); virtual void V055(); virtual void V056(); virtual void V057();
    virtual void V058(); virtual void V059(); virtual void V05a(); virtual void V05b();
    virtual void V05c(); virtual void V05d(); virtual void V05e(); virtual void V05f();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063();
    virtual void V064(); virtual void V065(); virtual void V066(); virtual void V067();
    virtual void V068(); virtual void V069(); virtual void V06a(); virtual void V06b();
    virtual void V06c(); virtual void V06d(); virtual void V06e(); virtual void V06f();
    virtual void V070(); virtual void V071(); virtual void V072(); virtual void V073();
    virtual void V074(); virtual void V075(); virtual void V076(); virtual void V077();
    virtual void V078(); virtual void V079(); virtual void V07a(); virtual void V07b();
    virtual void V07c(); virtual void V07d(); virtual void V07e(); virtual void V07f();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083();
    virtual void V084(); virtual void V085(); virtual void V086(); virtual void V087();
    virtual void V088(); virtual void V089(); virtual void V08a(); virtual void V08b();
    virtual void V08c(); virtual void V08d(); virtual void V08e(); virtual void V08f();
    virtual void V090(); virtual void V091(); virtual void V092(); virtual void V093();
    virtual void V094(); virtual void V095(); virtual void V096(); virtual void V097();
    virtual void V098(); virtual void V099(); virtual void V09a(); virtual void V09b();
    virtual void V09c(); virtual void V09d(); virtual void V09e(); virtual void V09f();
    virtual void V0a0(); virtual void V0a1(); virtual void V0a2(); virtual void V0a3();
    virtual void V0a4(); virtual void V0a5(); virtual void V0a6(); virtual void V0a7();
    virtual void V0a8(); virtual void V0a9(); virtual void V0aa(); virtual void V0ab();
    virtual void V0ac(); virtual void V0ad(); virtual void V0ae(); virtual void V0af();
    virtual void V0b0(); virtual void V0b1(); virtual void V0b2(); virtual void V0b3();
    virtual void SetPiece(int h, void *p, float r, int c); // +0x2d0
};
extern c_GAM_drv7 *g_1077748c;
extern HANDLE g_1077774c;

struct c_GAM_wmodel {
    int m_0;
    int _04[10];
};
extern c_GAM_wmodel g_106bf1a8[];

int GAM_10161ad0(int v);                            // 0x10161ad0
void GNET_EXPL_AddToLaterBuffer(const s_GAM_msg25 *m); // 0x10161c20

class c_GAM_glowFx {
public:
    void Tick(float dt);                            // 0x100ca650
};
class c_GAM_Item8;
struct s_GAM_itFx2 {
    c_GAM_Item8 *m_0;
    int m_4;
};

class c_GAM_Item8 {
public:
    void Func_100cb820();                           // 0x100cb820
    int Tick(float dt);
    int m_0, m_4, m_8;
    s_NOD *m_c;
    float m_10;
    int m_14;
    c_PHS_do *m_18;
    void *m_1c;
    c_GAM_glowFx *m_20;
    s_GAM_itFx2 *m_24;
    void *m_28;
    unsigned int m_2c;
    float *m_30;
};

// FUNCTION: GAME 0x100cba00
int c_GAM_Item8::Tick(float dt)
{
    if (m_0 & 2)
        return 1;
    if (m_10 > 0.0f && !(m_0 & 1)) {
        m_10 -= dt;
        if (m_10 <= 0.0f) {
            GAM_10161ad0(m_4);
            Func_100cb820();
            return 0;
        }
    }
    if (m_14) {
        s_GAM_itMsg msg;
        memset(&msg, 0, sizeof(msg));
        msg.m_0 = 4;
        msg.m_1c = dt;
        msg.m_4 = m_18->m_4;
        COM_EXCP_SetProc(0, 0x63d6be);
        COM_EXCP_SetProc(7, 0x63d6be);
        void *r = SCR_ExecScript(m_14, &msg);
        COM_EXCP_SetProc(0, 0x63d6bf);
        COM_EXCP_SetProc(7, 0x63d6bf);
        if (!r)
            COM_message("c_GAM_Item::SCR_DoTick() error\n\n%s", SCR_GetExecError(m_14));
    }
    c_Vector3 p;
    switch (m_8) {
    case 0x94: {
        PHS_SetObjectUsesEulerAngles(m_18, 1);
        if (m_18->m_10 & 0x40) {
            int n;
            if (m_2c >= 4)
                n = *(int *)m_30;
            else
                n = 0;
            p = m_18->m_4->m_4->WorldPos();
            GAM_10161ad0(m_4);
            Func_100cb820();
            s_GAM_msg25 msg;
            msg.m_0d = 2;
            msg.m_pos = p;
            msg.m_who = n;
            msg.m_15 = 0x1b;
            GNET_EXPL_AddToLaterBuffer(&msg);
            return 0;
        }
        c_PHS_dynamo d;
        PHS_GetObjectKinetics(m_18, &d);
        m_18->m_4->m_4->SetRot(
            -(float)atan2(d.m_10.z, sqrt(d.m_10.x * d.m_10.x + d.m_10.y * d.m_10.y)), 0.0f,
            (float)atan2(d.m_10.x, d.m_10.y));
        break;
    }
    case 0x93:
        if ((m_18->m_10 & 0x40) && !m_2c) {
            m_2c = 8;
            m_30 = (float *)HeapAlloc(g_1077774c, 0, 8);
            m_30[0] = 20.0f;
            m_30[1] = 0.0f;
        } else if (m_2c) {
            m_30[0] -= dt;
            if (m_30[0] > 0.0f) {
                m_30[1] -= dt;
                if (m_30[1] <= 0.0f) {
                    p = m_18->m_4->m_4->WorldPos();
                    PTC_Create_Static(0xad, &p, 1.0f, 1.0f);
                    m_30[1] += PTC_GetRepeat(0xad);
                }
            }
        }
        break;
    case 0x88:
    case 0x89:
        if ((m_18->m_10 & 0x40) && !m_2c) {
            m_2c = 4;
            m_30 = (float *)HeapAlloc(g_1077774c, 0, 4);
            m_30[0] = 0.0f;
        } else if (m_2c) {
            m_30[0] -= dt;
            if (m_30[0] <= 0.0f) {
                p = m_18->m_4->m_4->WorldPos();
                if (m_8 == 0x88) {
                    PTC_Create_Static(0xb8, &p, 1.0f, 1.0f);
                    m_30[0] += PTC_GetRepeat(0xb8);
                } else {
                    PTC_Create_Static(0xad, &p, 1.0f, 1.0f);
                    m_30[0] += PTC_GetRepeat(0xad);
                }
            }
        }
        break;
    case 0x8c:
    case 0x95: {
        if (m_20)
            m_20->Tick(dt);
        c_PHS_dynamo d;
        PHS_GetObjectKinetics(m_18, &d);
        if (d.m_10.z < -5.0f) {
            d.m_10.z = -5.0f;
            PHS_SetObjectKinetics(m_18, &d);
        }
        break;
    }
    case 0x8e: {
        s_GAM_itFx2 *f = m_24;
        if (f && f->m_4) {
            c_Vector3 q = f->m_0->m_18->m_4->m_4->WorldPos();
            q.z += 0.3f;
            g_1077748c->SetPiece(f->m_4, &q, 2.5f, 0);
        }
        break;
    }
    }
    int type = g_106bf1a8[m_8].m_0;
    if (type == 0x32 || type == 0x3b) {
        if (m_30 && m_30[0] != 0.0f) {
            m_30[0] += dt;
            if (m_30[0] >= 5.0f) {
                p = m_18->m_4->m_4->WorldPos();
                int who = ((int *)m_30)[1];
                GAM_10161ad0(m_4);
                Func_100cb820();
                if (p.x <= 50000.0f && p.x >= -50000.0f && p.y <= 50000.0f && p.y >= -50000.0f &&
                    p.z <= 50000.0f && p.z >= -50000.0f) {
                    s_GAM_msg25 msg;
                    msg.m_0d = 1;
                    msg.m_pos = p;
                    msg.m_who = who;
                    msg.m_15 = type;
                    GNET_EXPL_AddToLaterBuffer(&msg);
                }
                return 0;
            }
        }
    }
    return 1;
}

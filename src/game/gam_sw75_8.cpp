// HUD crosshair

struct s_GAM_vtx { float x, y, z, rhw; unsigned long col; float u, v; };
struct s_GAM_quadW {
    float x0, y0, x1, y1, u0, v0, u1, v1;
    unsigned long col;
    s_GAM_vtx *buf;
    unsigned int *num;
};
void GAM_AddQuadW(s_GAM_quadW *q, float s);         // 0x10112e70

struct I3D_CameraProp { int _00[5]; float m_14; int _18[9]; int m_3c; };
__declspec(dllimport) I3D_CameraProp *REN_Get_REN_camera();

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32();
    virtual void GetScreen(float *x, float *y, float *w, float *h);     // +0x84
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int type, int tex, int a, int b, int c); // +0xc8
};

struct s_GAM_weapDef {
    int _00[0x1f];
    unsigned char m_7c;             // +0x7c
    char _7d[0xc3];
    int m_140;                      // +0x140
};
struct s_GAM_seatX {
    int _00[0x1a];
    int m_68;                       // +0x68
    int _6c[0xd];
    int m_a0;                       // +0xa0
};
class c_GAM_player {
public:
    s_GAM_weapDef *EnsureWeaponDef();               // 0x1018d570
    float GetPhaseTime();                           // 0x1018c880
    int Get_ac0();                                  // 0x1018df50
    float Get_320();                                // 0x1018d5f0
    float Get_364();                                // 0x1018c7c0
    float GetWeaponFactor();                        // 0x1018dec0

    int _00[5];
    int m_14;                       // +0x14
    int _18;
    s_GAM_seatX *m_1c;              // +0x1c
    int _20[0x2a];
    int m_c8;                       // +0xc8
    int _cc[0x95];
    float m_320;                    // +0x320
    int _324[0x1fa];
    int m_b0c;                      // +0xb0c
};

extern c_GAM_drv7 *g_1077748c;
extern int g_10778fbc;
extern int g_106b4550, g_106b4554, g_106b455c;
extern unsigned int g_1020964c[];
extern int g_1077732c;
extern float g_10777488, g_10777484;
extern float g_10770d30;
extern float g_10778fa0;
extern int g_1075cd78[9];

// STUB: GAME 0x10112f80 stack slots and fld order differ; logic complete
void GAM_HudCrosshair(c_GAM_player *p, int hide)
{
    if (p->m_b0c)
        return;
    int veh = 0;
    switch (p->m_14) {
    case 1:
    case 2:
        if (!p->m_1c->m_68)
            return;
        break;
    case 3:
        if (p->m_1c->m_a0)
            veh = 1;
        break;
    case 4:
        veh = 1;
        break;
    }
    if (!veh) {
        if (!g_10778fbc && p->m_320 > 0.0f)
            return;
        if (g_106b4554 == 4)
            return;
    }
    unsigned int col = g_1020964c[g_106b4550];
    s_GAM_vtx v[100];
    unsigned int n = 0;
    s_GAM_quadW q;
    q.buf = v;
    q.num = &n;
    if (g_1077732c && !veh && !(p->m_c8 & 3)) {
        float sx = g_10777488 * 0.5f;
        float sy = g_10777484 * 0.5f;
        q.col = col | 0xff000000;
        q.u0 = 128.0f;
        q.v0 = 0.0f;
        q.u1 = 159.0f;
        q.v1 = 31.0f;
        q.x0 = sx - 16.0f;
        q.y0 = sy - 16.0f;
        q.x1 = sx + 16.0f;
        q.y1 = sy + 16.0f;
        GAM_AddQuadW(&q, 1.0f / g_10770d30);
    } else {
        if (g_106b455c == 2)
            return;
        if (hide)
            return;
        if (!veh) {
            if (!p->EnsureWeaponDef())
                return;
            if (!p->EnsureWeaponDef()->m_140)
                return;
            if (p->GetPhaseTime() > 1.0f)
                return;
            if (p->Get_ac0())
                return;
            if (REN_Get_REN_camera()->m_3c && p->EnsureWeaponDef() && (p->EnsureWeaponDef()->m_7c & 2))
                return;
        }
        float x, y, w, h;
        g_1077748c->GetScreen(&x, &y, &w, &h);
        float cx = w * 0.5f + x;
        float cy = h * 0.5f + y;
        unsigned int c2;
        float r;
        if (veh) {
            c2 = col - 0x38000000;
            r = 0.029999999f / (p->GetWeaponFactor() * (g_10778fa0 * 0.0174532924f));
        } else {
            c2 = ((int)(p->Get_320() * 100.0f + 100.0f) << 24) + col;
            float base = p->Get_364();
            r = base / (p->GetWeaponFactor() * (g_10778fa0 * 0.0174532924f));
        }
        switch (g_106b4554) {
        case 0:
        case 2: {
            float g = r * w * 0.5f;
            float l = w * 0.029999999f + g;
            q.x0 = cx - 1.5f;
            q.y0 = cy - l;
            q.x1 = cx + 1.5f;
            q.y1 = cy - g;
            q.u0 = 14.0f;
            q.v0 = -2.0f;
            q.u1 = 17.0f;
            q.v1 = 9.0f;
            q.col = c2;
            GAM_AddQuadW(&q, 1.0f / g_10770d30);
            q.x0 = cx - 1.5f;
            q.y0 = cy + g;
            q.x1 = cx + 1.5f;
            q.y1 = cy + l;
            q.u0 = 14.0f;
            q.v0 = 23.0f;
            q.u1 = 17.0f;
            q.v1 = 34.0f;
            GAM_AddQuadW(&q, 1.0f / g_10770d30);
            q.x0 = cx - l;
            q.y0 = cy - 1.5f;
            q.x1 = cx - g;
            q.y1 = cy + 1.5f;
            q.u0 = -2.0f;
            q.v0 = 14.0f;
            q.u1 = 9.0f;
            q.v1 = 17.0f;
            GAM_AddQuadW(&q, 1.0f / g_10770d30);
            q.x0 = cx + g;
            q.y0 = cy - 1.5f;
            q.x1 = cx + l;
            q.y1 = cy + 1.5f;
            q.u0 = 23.0f;
            q.v0 = 14.0f;
            q.u1 = 34.0f;
            q.v1 = 17.0f;
            GAM_AddQuadW(&q, 1.0f / g_10770d30);
            break;
        }
        }
        unsigned int mode = g_106b4554;
        if (mode > 0) {
            if (mode <= 2) {
                q.x0 = cx - 16.0f;
                q.col = col | 0xc8000000;
                q.u0 = 64.0f;
                q.v0 = 0.0f;
                q.u1 = 95.0f;
                q.v1 = 31.0f;
                q.y0 = cy - 16.0f;
                q.x1 = cx + 16.0f;
                q.y1 = cy + 16.0f;
                GAM_AddQuadW(&q, 1.0f / g_10770d30);
            } else if (mode == 3) {
                q.x0 = cx - 16.0f;
                q.col = c2;
                q.u0 = 32.0f;
                q.v0 = 0.0f;
                q.u1 = 63.0f;
                q.v1 = 31.0f;
                q.y0 = cy - 16.0f;
                q.x1 = cx + 16.0f;
                q.y1 = cy + 16.0f;
                GAM_AddQuadW(&q, 1.0f / g_10770d30);
            }
        }
    }
    g_1077748c->Draw(v, n / 3, 0x144, 4, g_1075cd78[0], 3, 1, 1);
}

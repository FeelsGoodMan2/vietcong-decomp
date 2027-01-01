// Map markers: one player, and the view direction arrow.
#include <windows.h>
#include <math.h>
#include <string.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
struct s_GAM_plyState114 { int _00[0xbda]; int m_2f68; };
class c_GAM_ply14 {
public:
    c_Vector3 GetPos();                             // 0x1018b9a0
    int _00[2];
    int m_8;
    int _0c[0x40];
    s_GAM_plyState114 *m_10c;       // +0x10c
    int _110[0x259];
    int m_a74;                      // +0xa74, map color
};
class c_GAM_player {
public:
    float Get_fc();                                 // 0x1018ba30
    int _00[5];
    int m_14;
    int _18[6];
    float m_30;
};
struct s_GAM_vtx { float x, y, z, w; unsigned long col; float u, v; };
struct s_GAM_quadW {
    float x0, y0, x1, y1, u0, v0, u1, v1;
    unsigned long col;
    s_GAM_vtx *buf;
    int *num;
};
void GAM_AddQuadW(s_GAM_quadW *q, float s);         // 0x10112e70
void GAM_MapToScreen(int a, c_Vector3 *p, float s, float *out); // 0x10113e80
class c_GAM_drv7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int c, int tex, int e, int f, int g); // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68();
    virtual void Set114(int a);                     // +0x114
};
struct s_GAM_aura114 {
    void *who;
    int _04;
    int type;
    float m_c;
    float m_10;
};
struct s_GAM_auraList114 {
    unsigned int num;
    s_GAM_aura114 e[1];
};
extern s_GAM_auraList114 g_107620f8;
extern float g_106adef0[10][10];
extern c_GAM_drv7 *g_1077748c;
extern int g_10777d28;
extern int g_1075cd78[9];
extern float g_10209628, g_107414c0, g_10723310, g_10762b00, g_107632d8, g_10770ed8;

// STUB: GAME 0x101141f0 frame layout and registers, logic complete
void GAM_MapMark(c_GAM_ply14 *me, c_GAM_ply14 *p, c_Vector3 *pos, float a, int col)
{
    float s;
    if (col) {
        s = -1.0f;
    } else {
        s = g_106adef0[me->m_8][p->m_8];
        col = p->m_a74;
        if (col == 0xfe000000) {
            if (s > 0.0f) {
                if (g_10777d28 == 1) {
                    switch (p->m_10c->m_2f68) {
                    case 1:
                    case 21:
                        col = 0x14d500;
                        break;
                    case 2:
                    case 22:
                        col = 0xffff00;
                        break;
                    case 3:
                    case 23:
                        col = 0x4d4d4d;
                        break;
                    case 4:
                    case 24:
                        col = 0xff00ff;
                        break;
                    case 5:
                    case 25:
                        col = 0xffff;
                        break;
                    case 6:
                    case 26:
                        col = 0xff;
                        break;
                    case 18:
                        col = 0xffffff;
                        break;
                    default:
                        return;
                    }
                } else
                    col = 0xff00;
            } else {
                col = 0xff0000;
                if (!(s < 0.0f))
                    col = 0xff;
            }
        } else if (col == 0xff000000)
            return;
    }
    c_Vector3 p3;
    if (pos)
        p3 = *pos;
    else
        p3 = p->GetPos();
    float xy[2];
    GAM_MapToScreen((int)me, &p3, s, xy);
    s_GAM_vtx buf[100];
    int num;
    s_GAM_quadW q;
    q.x0 = xy[0] - 5.0f;
    num = 0;
    q.y0 = xy[1] - 5.0f;
    q.num = &num;
    q.buf = buf;
    q.u0 = 171.0f;
    q.v0 = 178.0f;
    q.u1 = 182.0f;
    q.v1 = 189.0f;
    q.x1 = xy[0] + 5.0f;
    q.y1 = xy[1] + 5.0f;
    if (s < 0.0f) {
        col -= (int)(g_10209628 * a * -210.0f) << 24;
    } else if (g_10777d28 == 1) {
        float k;
        unsigned int i;
        for (i = 0; i < g_107620f8.num; i++)
            if (g_107620f8.e[i].who == p->m_10c && g_107620f8.e[i].type == 1)
                break;
        if (i < g_107620f8.num) {
            k = g_107620f8.e[i].m_c / g_107620f8.e[i].m_10 + 1.0f;
            if (k > 2.0f)
                k = 2.0f;
        } else
            k = 1.0f;
        k = k * g_10209628 * a * 150.0f;
        if (k > 255.0f)
            k = 255.0f;
        col = ((int)k << 24) + col;
    } else {
        col -= (int)(g_10209628 * a * -150.0f) << 24;
    }
    q.col = col;
    GAM_AddQuadW(&q, 0.00392156885f);
    g_1077748c->Draw(buf, (unsigned int)num / 3, 0x144, 4, g_1075cd78[0], 3, 1, 1);
}

inline void GAM_RotPoint114(c_Vector3 &v, const float *m)
{
    c_Vector3 r;
    if (m) {
        float w = 1.0f / (m[3] * v.x + m[7] * v.y + m[11] * v.z + 1.0f);
        r.x = (m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12]) * w;
        r.y = (m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13]) * w;
        r.z = (m[2] * v.x + m[6] * v.y + v.z + m[14]) * w;
    } else
        r = v;
    v = r;
}

// STUB: GAME 0x10114830 x87 order and frame layout, logic complete
void GAM_10114830(c_GAM_player *p, float a)
{
    g_1077748c->Set114(1);
    float t = g_107414c0 * 0.05f;
    int num = 0;
    s_GAM_vtx buf[100];
    s_GAM_quadW q;
    q.num = &num;
    q.buf = buf;
    q.u0 = 0.0f;
    q.v0 = 0.0f;
    q.u1 = 1.0f;
    q.v1 = 1.0f;
    float ox = g_10723310 + g_10762b00 - t * 1.2f;
    float oy = t * 1.2f + g_107632d8;
    q.x0 = -t;
    q.y0 = -t;
    q.x1 = t;
    q.y1 = t;
    q.col = 0xffffff - ((int)(g_10209628 * a * -255.0f) << 24);
    GAM_AddQuadW(&q, 1.0f);
    float f = p->Get_fc();
    if (p->m_14)
        f += p->m_30;
    f -= g_10770ed8;
    float c = (float)cos(f);
    float s = (float)sin(f);
    float m[16];
    memset(m, 0, sizeof(m));
    m[0] = c;
    m[1] = -s;
    m[4] = s;
    m[5] = c;
    c_Vector3 v;
    for (unsigned int i = 0; i < (unsigned int)num; i++) {
        v.x = buf[i].x;
        v.y = buf[i].y;
        GAM_RotPoint114(v, m);
        buf[i].x = v.x + ox;
        buf[i].y = v.y + oy;
    }
    g_1077748c->Draw(buf, (unsigned int)num / 3, 0x144, 4, g_1075cd78[1], 3, 1, 1);
    num = 0;
    q.u0 = 0.0f;
    q.v0 = 0.0f;
    q.u1 = 1.0f;
    q.v1 = 1.0f;
    float w = t * 0.6f;
    float h = w * 0.5f;
    q.x0 = ox - h;
    q.y0 = oy - w;
    q.x1 = h + ox;
    q.y1 = oy + w;
    q.col = 0xffffff - ((int)(g_10209628 * a * -255.0f) << 24);
    GAM_AddQuadW(&q, 1.0f);
    g_1077748c->Draw(buf, (unsigned int)num / 3, 0x144, 4, g_1075cd78[2], 3, 1, 1);
}

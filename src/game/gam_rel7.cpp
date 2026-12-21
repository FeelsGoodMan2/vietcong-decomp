// Hit effects, muzzle flashes, turret limits, player lists, end-of-round statistics, weapon checksum.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <logs.h>
#include <logs_types.h>

struct s_GAM_plT {
    int m_id;
    int _04[2];
    unsigned char m_0c;
    unsigned char _0d[7];
    int m_side;                     // +0x14
    int _18;
    int m_1c;
    unsigned int m_state;           // +0x20
    int _24;
    char m_name[32];
};

class c_GAM_bodyT {
public:
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int Get_328State();                             // 0x1018c890
    void PlayAnim(void *a);                         // 0x10172ca0
    void SetCarry(int b, int a);                    // 0x10187c30

    int _00[2];
    int m_side;
    unsigned char _0c[0xbc];
    unsigned int m_c8;
    unsigned char _cc[0x40];
    int *m_10c;
    unsigned char _110[0x1f8];
    int m_308;
};

extern unsigned int g_1080c770;
extern c_GAM_bodyT *g_1080c774[];
extern c_GAM_bodyT *g_1080d458;
extern s_GAM_plT *g_107ae9c8[64];

struct s_GAM_sphere {
    c_Vector3 m_pos;
    float m_r;
};

// FUNCTION: GAME 0x101bd270
void GAM_FindInSphere(s_GAM_sphere *s, int **out, unsigned int *count)
{
    float r = s->m_r;
    float r2 = r * r;
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_1080c770; i++) {
        if (~g_1080c774[i]->m_c8 & 0x2000) {
            c_Vector3 d = *g_1080c774[i]->GetPos() - s->m_pos;
            if (d.x * d.x + d.y * d.y + d.z * d.z < r2) {
                out[n] = g_1080c774[i]->m_10c;
                n++;
                if (n == *count)
                    return;
            }
        }
    }
    *count = n;
}

struct s_GAM_plInfo {
    s_GAM_plT *m_pl;
    int m_side;
    int m_state;
    char *m_name;
};

// FUNCTION: GAME 0x101bf390
int GAM_ListPlayers(s_GAM_plInfo *out, unsigned int *max, int side)
{
    unsigned int i;
    unsigned int n = 0;
    for (i = 0; i < 64; i++)
        if (g_107ae9c8[i] && !(g_107ae9c8[i]->m_0c & 0x20) && (side == -1 || side == g_107ae9c8[i]->m_side))
            n++;
    if (*max < n) {
        *max = n;
        return 0;
    }
    n = 0;
    for (i = 0; i < 64; i++)
        if (g_107ae9c8[i] && !(g_107ae9c8[i]->m_0c & 0x20) && (side == -1 || side == g_107ae9c8[i]->m_side)) {
            out[n].m_pl = g_107ae9c8[i];
            out[n].m_side = g_107ae9c8[i]->m_side;
            out[n].m_name = g_107ae9c8[i]->m_name;
            switch (g_107ae9c8[i]->m_state) {
            case 0:
            case 1:
            case 3:
                out[n].m_state = 0;
                break;
            case 4:
            case 5:
                out[n].m_state = 1;
                break;
            case 6:
                out[n].m_state = 2;
                break;
            }
            n++;
        }
    *max = n;
    return 1;
}

class c_GAM_world2 {
public:
    int Trace(c_Vector3 *a, c_Vector3 *b, int c);   // 0x10025980
};

class c_GAM_reach {
public:
    int Test(c_Vector3 *a, c_Vector3 *b);           // 0x101c23e0

    int _00;
    c_GAM_world2 *m_world;
    int _08;
    float m_max;
    int _10[3];
    c_Vector3 m_last;
};

// FUNCTION: GAME 0x101c23e0
int c_GAM_reach::Test(c_Vector3 *a, c_Vector3 *b)
{
    if (m_world->Trace(a, b, 1)) {
        m_last = *b;
        c_Vector3 d = *a - *b;
        if ((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) < m_max)
            return 1;
    }
    return 0;
}

class c_GAM_hud3 {
public:
    float Func_101ac350(int a, int b);              // 0x101ac350
};
extern c_GAM_hud3 g_10803618;

struct s_GAM_reload {
    unsigned char _00[0x18];
    float m_18;
};
struct s_GAM_wpnDef {
    unsigned char _00[0x1fc];
    void *m_anims[24];
    s_GAM_reload *m_25c;
};

class c_GAM_wpnSt {
public:
    void Melee();                                   // 0x101c9b60

    s_GAM_wpnDef *m_def;
    c_GAM_bodyT *m_own;
    unsigned char _08[0x1c];
    float m_24;
    unsigned char _28[0x18];
    float m_40;
    unsigned char _44[0xa0];
    int m_e4;
    int _e8;
    float m_ec;
    float m_f0;
};

// FUNCTION: GAME 0x101c9b60
void c_GAM_wpnSt::Melee()
{
    int i;
    if (!m_def->m_25c || !m_e4 || m_24 < 1.0f || m_ec > 0.0f || m_f0 > 0.0f || m_own->m_308)
        return;
    if (m_40 > 0.0f)
        m_40 = 0;
    m_ec = 1.0f / m_def->m_25c->m_18;
    m_24 = 0;
    if (m_own == g_1080d458)
        g_10803618.Func_101ac350(0xf, 0);
    switch (m_own->Get_328State()) {
    case 0:
        i = 8;
        break;
    case 1:
        i = 9;
        break;
    default:
        return;
    }
    if (m_def->m_anims[i])
        m_own->PlayAnim(m_def->m_anims[i]);
}

struct s_GAM_effRec {
    int _00;
    unsigned long m_ptc;
    unsigned long m_snd;
    int _0c[8];
};
struct s_GAM_effSph {
    c_Vector3 m_pos;
    float m_r;
    s_GAM_effRec *m_recs;
};
s_GAM_effSph **GAM_GetEffSph(c_Vector3 *a, c_Vector3 *b, unsigned long *n); // 0x10087f00

// FUNCTION: GAME 0x101ce1f0
void GAM_FlyByEffect(unsigned int kind, c_Vector3 *a, c_Vector3 *b)
{
    unsigned long n;
    c_Vector3 p;
    c_Vector3 d = *b - *a;
    s_GAM_effSph **l = GAM_GetEffSph(a, &d, &n);
    if (n > 0) {
        s_GAM_effSph *s = l[(unsigned int)rand() % n];
        s_GAM_effRec *r = &s->m_recs[kind];
        if (r) {
            CALC_NearestPointLine(&s->m_pos, a, &d, &p);
            if (r->m_ptc)
                PTC_Create_Static(r->m_ptc, &p, 1.0f, 1.0f);
            if (r->m_snd)
                SNDS_PlaySound(0, r->m_snd, COM_SndCtrl_Create(&p, 1, 0), 1, 0, 0x80000800, 0, 0);
        }
    }
}

struct s_GAM_trs {
    int _00[3];
    float m_0c;
    float m_10;
    float m_14;
    float m_18;
    float m_1c;
    float m_20;
};
struct s_GAM_frame {
    unsigned char _00[0x5c];
    s_GAM_trs *m_trs;
    int _60;
    unsigned int m_64;
    void SetX(float v) { m_trs->m_0c = v; m_64 |= 4; }
    void SetY(float v) { m_trs->m_10 = v; m_64 |= 4; }
    void SetZ(float v) { m_trs->m_14 = v; m_64 |= 4; }
};
struct s_GAM_matl {
    unsigned char _00[8];
    unsigned char m_alpha;
};
struct s_GAM_mesh {
    unsigned char _00[0x28];
    s_GAM_matl *m_mat;
};
struct s_GAM_ent {
    int _00;
    s_GAM_frame *m_frame;
    unsigned char _08[0x50];
    unsigned int m_58;
    unsigned char _5c[0x20];
    int m_7c;
    s_GAM_mesh *m_80;
};

class c_GAM_flash {
public:
    void Start(float t, float ang);                 // 0x101ce370
    void Draw(int k);                               // 0x101ce440

    unsigned int m_num[2];
    s_GAM_ent *m_ent[2][3];
    float m_left;                   // +0x20
    float m_time;
    float m_28;
    float m_2c;
    float m_ang;
    unsigned int m_sel[2];          // +0x34
};

// FUNCTION: GAME 0x101ce370
void c_GAM_flash::Start(float t, float ang)
{
    if (this) {
        m_time = m_left = t;
        m_28 = ((float)rand() * (2.0f / 32767.0f) - 1.0f) * 0.1f + 1.0f;
        m_2c = ((float)rand() * (2.0f / 32767.0f) - 1.0f) * 0.1f + 1.0f;
        m_left += 0.1f;
        m_ang = rand() * ang;
        if (m_num[0] > 1)
            m_sel[0] = (unsigned int)rand() % m_num[0];
        else
            m_sel[0] = 0;
        if (m_num[1] > 1)
            m_sel[1] = (unsigned int)rand() % m_num[1];
        else
            m_sel[1] = 0;
    }
}

// FUNCTION: GAME 0x101ce440
void c_GAM_flash::Draw(int k)
{
    unsigned int i;
    if (m_left <= 0.0f) {
        for (i = 0; i < m_num[k]; i++)
            m_ent[k][i]->m_58 |= 1;
        return;
    }
    for (i = 0; i < m_num[k]; i++) {
        if (i == m_sel[k]) {
            m_ent[k][i]->m_58 &= ~1;
            if (k)
                m_ent[k][i]->m_58 |= 0x1000;
            float f = m_left / m_time;
            float s = f * m_2c * 0.5f;
            s_GAM_frame *fr = m_ent[k][i]->m_frame;
            fr->m_trs->m_18 = s;
            fr->m_trs->m_1c = s;
            fr->m_trs->m_20 = s;
            fr->m_64 |= 0xc;
            m_ent[k][i]->m_frame->SetY(m_ang);
            if (m_ent[k][i]->m_7c == 1)
                m_ent[k][i]->m_80->m_mat->m_alpha = (unsigned char)(f * 255.0f);
        } else
            m_ent[k][i]->m_58 |= 1;
    }
}

class c_GAM_turret {
public:
    void Turn(float dy, float dx);                  // 0x101cf740

    unsigned char _00[0x4c];
    s_GAM_ent *m_base;
    s_GAM_ent *m_gun;
    unsigned char _54[0x1c];
    float m_minY;
    float m_maxY;
    float m_minX;
    float m_maxX;
    float m_speed;
    unsigned char _84[0x18];
    float m_x;                      // +0x9c
    float m_y;                      // +0xa0
};

// FUNCTION: GAME 0x101cf740
void c_GAM_turret::Turn(float dy, float dx)
{
    m_y -= dy * m_speed;
    m_x -= dx * m_speed;
    if (m_y < m_minY)
        m_y = m_minY;
    else if (m_y > m_maxY)
        m_y = m_maxY;
    if (m_x < m_minX)
        m_x = m_minX;
    else if (m_x > m_maxX)
        m_x = m_maxX;
    m_base->m_frame->SetX(m_x);
    m_gun->m_frame->SetZ(m_y);
}

struct s_GAM_statRec {
    int m_id;
    int _04;
    int m_cnt;
};
// GLOBAL: GAME 0x1082df80
int g_1082df80;
// GLOBAL: GAME 0x1082df84
int g_1082df84;
// GLOBAL: GAME 0x1082df88
int g_1082df88;
// GLOBAL: GAME 0x1082df8c
int g_1082df8c;
extern unsigned int g_1082df9c;
extern s_GAM_statRec g_1082dfa0[];

// FUNCTION: GAME 0x101d3d10
void GAM_StatKill(s_GAM_plT *victim, s_GAM_plT *killer, int wpn, int part, unsigned int bone)
{
    if (!g_1080d458 || !killer || killer->m_side != g_1080d458->m_side || killer->m_side == victim->m_side)
        return;
    int id = killer->m_1c;
    if (id) {
        for (unsigned int i = 0; i < g_1082df9c; i++)
            if (g_1082dfa0[i].m_id == id) {
                g_1082dfa0[i].m_cnt++;
                return;
            }
        return;
    }
    g_1082df80++;
    switch (wpn) {
    case 0x32:
    case 0x3b:
        g_1082df88++;
        return;
    case 0x1d:
    case 0x1e:
        g_1082df8c++;
        return;
    }
    if (bone >= 0x17 && bone <= 0x19)
        g_1082df8c++;
    if (part == 6)
        g_1082df84++;
}

struct s_GAM_fireMode {
    unsigned char m_data[0xb4];
    unsigned int m_num;
    unsigned char (*m_sub)[0xa4];
    int _bc[2];
};
struct s_GAM_wpnTab {
    unsigned char _00[0x110];
    unsigned int m_num;
    s_GAM_fireMode *m_modes;
};
extern s_GAM_wpnTab *g_10830024[0xa0];

// FUNCTION: GAME 0x101d3ec0
int GAM_WpnChecksum(unsigned short mode, int unused, unsigned char from, unsigned char to)
{
    from = from < 0xa0 ? from : 0xa0;
    to = to < 0xa0 ? to : 0xa0;
    int sum = 0;
    for (unsigned int i = from; i < to; i++) {
        s_GAM_wpnTab *w = g_10830024[i];
        if (w) {
            sum += w->m_num;
            for (unsigned int j = 0; j < w->m_num; j++) {
                s_GAM_fireMode *f = &w->m_modes[j];
                unsigned int k;
                switch (mode) {
                case 0:
                case 2:
                    for (k = 0; k < 0xb4; k++)
                        sum += f->m_data[k];
                    if (mode == 0)
                        break;
                case 1:
                    sum += f->m_num;
                    for (unsigned int m = 0; m < f->m_num; m++)
                        for (k = 0; k < 0xa4; k++)
                            sum += f->m_sub[m][k];
                    break;
                }
            }
        }
    }
    return sum;
}

void *GAM_SpawnObj2(int kind, int id, c_Vector3 *pos, int d, int e, int f, int g, c_Vector3 *rot, int i, int j,
                    int k, int l, int m, int n);    // 0x100cc2c0

class c_GAM_flagSt {
public:
    void Set(int a, int b, int c, c_Vector3 *pos, float ang); // 0x101d4770

    int m_a;
    int m_b;
    int m_c;
    c_Vector3 m_pos;
    void *m_obj;
    float m_ang;
};

// FUNCTION: GAME 0x101d4770
void c_GAM_flagSt::Set(int a, int b, int c, c_Vector3 *pos, float ang)
{
    if (!m_a && a && g_1080d458 && *g_1080d458->m_10c == c)
        g_1080d458->SetCarry(b, a);
    m_a = a;
    m_b = b;
    m_c = c;
    m_pos = *pos;
    m_ang = ang;
    if (!m_obj) {
        c_Vector3 p;
        c_Vector3 r;
        r.x = 0;
        r.y = 0;
        r.z = ang + 3.1415927f;
        p = m_pos;
        p.z += 0.28f;
        m_obj = GAM_SpawnObj2(0x8b, 0, &p, 0, 0, 0, 0, &r, 0, 0, 0, 1, 0, 0);
    }
}

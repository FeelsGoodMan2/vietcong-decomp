// Key interpolation, flare save, waypoint path merge, layered animation sounds, text drawing, spawn choice, 3D sound position.
#include <windows.h>
#include <mmsystem.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    float Len2() { return (float)sqrt(x * x + y * y); }
    void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};
inline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float GAM_F(float f) { return f; }
inline c_Vector3 V_Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Scale(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline c_Vector3 V_Neg(const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}
inline c_Vector3 V_Cross(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = b.z * a.y - b.y * a.z;
    r.y = b.x * a.z - b.z * a.x;
    r.z = b.y * a.x - b.x * a.y;
    return r;
}

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) short COM_WAY_GetNearestVisible(c_Vector3 *p, int a);
__declspec(dllimport) unsigned long COM_WAY_Search(c_Vector3 *a, c_Vector3 *b, short *w, int *n);
__declspec(dllimport) void COM_WP_GetPos(short id, c_Vector3 *v);

struct s_ED_animHdr { int _00[2]; int m_num[3]; int m_start; int m_end; };
struct s_ED_key5 { int m_0; int m_t; float m_8, m_c, m_10; };
struct s_ED_anim { s_ED_animHdr *m_hdr; };
class c_ED_anims {
public:
    int FindA(unsigned int i, int t, int mode, s_ED_key5 *out); // 0x10034010
    int SampleA(unsigned int i, int t, s_ED_key5 *out);
    s_ED_anim **m_items;
    int _04;
    unsigned int m_num;
};

// FUNCTION: GAME 0x10034220
int c_ED_anims::SampleA(unsigned int i, int t, s_ED_key5 *out)
{
    s_ED_key5 *v1 = out;
    t = t;
    int k2;
    s_ED_key5 *w;
    s_ED_key5 a, b;
    w = v1;
    if (i < m_num && m_items[i] && m_items[i]->m_hdr->m_num[0]) {
        unsigned int v = FindA(i, t, 1, &a);
        i = FindA(i, t, 2, &b);
        if (((v)) && i) {
            c_Vector3 p, q, r;
            p.Set(a.m_8, a.m_c, a.m_10);
            q.Set(b.m_8, b.m_c, b.m_10);
            float k = ((b.m_t - a.m_t) ? (float)(t - a.m_t) / (b.m_t - a.m_t) : 0.0f);
            w->m_t = t;
            r = (V_Add(p, V_Scale(V_Sub(q, p), k)));
            k = r.x;
            w->m_8 = k;
            w->m_c = r.y;
            w->m_10 = r.z;
            w->m_0 = a.m_0;
            return 1;
        }
        if (((v))) {
            *w = a;
            return 1;
        }
        else if (i) {
            k2 = t;
            *w = b;
            return 1;
        }
    }
    return 0;
}

struct s_GAM_trs { c_Vector3 m_0; c_Vector3 m_c; c_Vector3 m_18; };
class c_GAM_wnode {
public:
    void SetPos(c_Vector3 v)
    {
        m_5c->m_0 = v;
        m_64 |= 4;
    }
    void SetRot(float a, float b, float c)
    {
        m_5c->m_c.x = a;
        m_5c->m_c.y = b;
        m_5c->m_c.z = c;
        m_64 |= 4;
    }
    void SetScale(float a, float b, float c)
    {
        m_5c->m_18.x = a;
        m_5c->m_18.y = b;
        m_5c->m_18.z = c;
        m_64 |= 0xc;
    }
    int _00[23];
    s_GAM_trs *m_5c;
    int _60;
    int m_64;
};
struct s_GAM_growObj { int _00; c_GAM_wnode *m_4; };
struct s_GAM_growSet { int _00[2]; s_GAM_growObj **m_8; };
struct s_GAM_growIt { c_Vector3 m_0; float m_c; int m_10; float m_14; };
int GAM_GrowLight(s_GAM_growObj *o, c_Vector3 *pos, float rot, float *out); // 0x100db690
class c_GAM_dlgSub {
public:
    void Save(FILE *f, int a);
    s_GAM_growSet *m_0;
    unsigned int m_4;
    s_GAM_growIt *m_8;
};

// FUNCTION: GAME 0x100dba50
void c_GAM_dlgSub::Save(FILE *f, int a)
{
    fwrite(&m_4, 1, 4, f);
    for (unsigned int i = 0; i < m_4; i++) {
        float l;
        fwrite(&m_8[i], 1, 12, f);
        fwrite(&m_8[i].m_c, 1, 4, f);
        fwrite(&m_8[i].m_10, 1, 4, f);
        if (a) {
            m_8[i].m_14 = 1.0f;
            s_GAM_growObj *o = m_0->m_8[m_8[i].m_10];
            if (o) {
                o->m_4->SetPos(m_8[i].m_0);
                o->m_4->SetRot(0.0f, 0.0f, m_8[i].m_c);
                o->m_4->SetScale(1.0f, 1.0f, 1.0f);
                GAM_GrowLight(o, &m_8[i].m_0, m_8[i].m_c, &m_8[i].m_14);
                l = m_8[i].m_14;
            } else {
                l = -1.0f;
                COM_message("c_GAM_GROW_sq::Save() error 1");
            }
        } else
            l = -1.0f;
        fwrite(&l, 1, 4, f);
    }
}

struct s_GAM_wayObj { int _00[3]; c_Vector3 m_c; };
struct s_GAM_wayPath {
    s_GAM_wayObj *m_0;
    int _04[3];
    unsigned short m_10[100];
    int m_d8;
    int m_dc;
};

// FUNCTION: GAME 0x100b0b90
int GAM_WayPathTo(s_GAM_wayPath *p, c_Vector3 *to)
{
    c_Vector3 a, b;
    short w[100];
    int n, i, j;
    if (p->m_d8 != p->m_dc)
        COM_WP_GetPos(p->m_10[p->m_d8], &a);
    else
        a = p->m_0->m_c;
    COM_WP_GetPos(COM_WAY_GetNearestVisible(to, 1), &b);
    n = 98;
    if (COM_WAY_Search(&a, &b, w, &n))
        return -1;
    if (n > 1) {
        n--;
        i = 0;
        if (p->m_d8 != p->m_dc) {
            short s0 = p->m_10[p->m_d8];
            short s1 = p->m_10[p->m_d8 + 1];
            for (; i < n; i++) {
                if (w[i] == s0) {
                    if (w[i + 1] != s1) {
                        for (j = n; j > i; j--)
                            w[j] = w[j - 1];
                        w[i] = s1;
                        n++;
                    }
                    break;
                }
                if (w[i] == s1) {
                    if (w[i + 1] != s0) {
                        for (j = n; j > i; j--)
                            w[j] = w[j - 1];
                        w[i] = s0;
                        n++;
                    }
                    break;
                }
            }
            if (i == n)
                return -2;
        }
        for (j = 0; i < n; i++, j++)
            p->m_10[j] = w[i];
        p->m_d8 = 0;
        p->m_dc = j - 1;
    }
    return 0;
}

struct s_GAM_animInfo { int _00[2]; float m_fps; unsigned int m_frames; };
class c_GAM_player;
class c_GAM_animSnd {
public:
    void Play(c_GAM_player *p, float a, float b, float len, int once); // 0x10177250
};
struct s_GAM_animW { float m_0; s_GAM_animInfo **m_4; c_GAM_animSnd *m_8; };
extern s_GAM_animW *g_10804014[][1005];
struct s_GAM_animFl { int m_0; int m_4; };
extern s_GAM_animFl g_10800a78[1005];
struct s_GAM_poseKey { int m_0; int m_4; };
struct s_GAM_poseSet {
    int _00;
    s_GAM_poseKey m_4;
    void Set(int a, int b)
    {
        s_GAM_poseKey *k = &m_4;
        k->m_0 = a;
        k->m_4 = b;
    }
};
extern s_GAM_poseSet *g_10804fb4[5];
struct s_GAM_pose { int m_0; int _04; int m_8; int _0c; };
struct s_GAM_layer {
    int m_flags;
    int m_grp;
    int m_anim;
    float m_t;
    int _10[3];
    float m_speed;
};
class c_GAM_player {
public:
    void LayerSounds(float dt);
    int _00[0x3a];
    c_Vector3 m_e8;
    int _f4[0x8d];
    float m_328;
    int _32c[0x64];
    int m_4bc;
    int _4c0[0x10];
    unsigned int m_500;
    s_GAM_layer m_504[8];
    int _604[0x106];
    s_GAM_pose m_a1c[5];
    int _a6c[0x40];
    float m_b6c;
};

// STUB: GAME 0x101774d0 loop counter kept in memory in the original, in ebx here
void c_GAM_player::LayerSounds(float dt)
{
    unsigned int i;
    if (!m_500)
        return;
    for (unsigned int j = 0; j < 5; j++)
        if (m_a1c[j].m_0)
            g_10804fb4[j]->Set(m_a1c[j].m_0, m_a1c[j].m_8);
    for (i = 0; i < m_500; i++) {
        s_GAM_animW *w = g_10804014[m_504[i].m_grp][m_504[i].m_anim];
        float len = (*w->m_4)->m_frames / (*w->m_4)->m_fps;
        float t = m_504[i].m_t;
        float k;
        if ((m_4bc & 0xf) && m_b6c > 0.1f && g_10800a78[m_504[i].m_anim].m_4 != -1 && m_328 < 1.5f && !g_10800a78[m_504[i].m_anim].m_0) {
            c_Vector3 v = m_e8;
            k = v.Len2() / m_b6c;
            if (k < 0.5f)
                k = 0.5f;
        } else
            k = 1.0f;
        if (w->m_8)
            w->m_8->Play(this, t, GAM_F(w->m_0) * m_504[i].m_speed * k * dt + t, len, m_504[i].m_flags & 0x10);
    }
}

void GAM_10004c70(unsigned int *sb, int sw, int sh, int a1, int a2, unsigned int *db, int dw, int dh, int a3, int a4, int a5, int a6); // 0x10004c70
class c_GUI_bitmap {
public:
    void Fill(int x0, int y0, int x1, int y1, unsigned int c); // 0x10005ce0
    void Draw(int x, int y, c_GUI_bitmap *s, int a, int b, int w, int h)
    {
        if (s->m_w >= 1 && s->m_h >= 1)
            GAM_10004c70(m_bits, m_w, m_h, x, y, s->m_bits, s->m_w, s->m_h, a, b, w, h);
    }
    int _00[4];
    unsigned int *m_bits;
    int _14;
    int m_w;
    int m_h;
};
struct s_GUI_glyph { int m_w; int m_h; int m_kern; unsigned int m_color; c_GUI_bitmap *m_bm; };
int GAM_10023b60(int h, int key, s_GUI_glyph **out); // 0x10023b60
int GAM_10023ba0(int h, int key);                   // 0x10023ba0
class c_GAM_fwd {
public:
    void Load(unsigned int c, void *a, int b);      // 0x10006cc0
    void Func_100074a0(c_GUI_bitmap *dst, unsigned int color, int mode, int x, int y, char *s);
    int _00[4];
    int m_10;
    int _14;
    int m_18;
    int _1c;
    int m_20;
    int _24[2];
    int m_2c[4];
    int m_3c;
};

// FUNCTION: GAME 0x100074a0
void c_GAM_fwd::Func_100074a0(c_GUI_bitmap *dst, unsigned int color, int mode, int x, int y, char *s)
{
    unsigned int next, c;
    int px, py;
    char *p;
    if (!s)
        return;
    switch (mode) {
    case 1:
        next = *(unsigned char *)s;
        break;
    case 2:
        next = *(unsigned short *)s;
        break;
    default:
        return;
    }
    p = s;
    px = x;
    py = y;
    while (next) {
        s_GUI_glyph *g, *g2;
        c = next;
        p += mode;
        if (mode == 1)
            next = *(unsigned char *)p;
        else
            next = *(unsigned short *)p;
        if (c == '\n') {
            px = x;
            py += m_18;
            continue;
        }
        if (GAM_10023b60(m_20, c, &g)) {
            if (!(m_10 & 2))
                continue;
            Load(c, m_2c, m_3c);
            if (GAM_10023b60(m_20, c, &g2))
                continue;
            if (g2->m_h > m_18)
                m_18 = g2->m_h;
            g = g2;
        }
        if ((m_10 & 1) && color != g->m_color) {
            g->m_bm->Fill(0, 0, g->m_w, g->m_h, color);
            g->m_color = color;
        }
        dst->Draw(px, py, g->m_bm, 0, 0, g->m_w, g->m_h);
        px += g->m_w;
        if (next)
            px -= g->m_kern;
        GAM_10023ba0(m_20, c);
    }
}

class c_GAM_plMp {
public:
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int m_0;
};
extern unsigned int g_1080c770;
extern c_GAM_plMp *g_1080c774[];
struct s_sphere { c_Vector3 m_pos; float m_r; };

// FUNCTION: GAME 0x101bf510
int SC_MP_SRV_GetBestDMrecov(s_sphere *rec, unsigned int num, float *used, float time)
{
    float best[8];
    int id[8];
    float d, q;
    unsigned int k, m, start, i;
    srand(timeGetTime());
    start = (unsigned int)rand() % num;
    memset(best, 0, sizeof(best));
    i = start;
    do {
        if (used[i] > 0.0f)
            d = 1.0f - used[i] / time;
        else {
            d = FLT_MAX;
            for (unsigned int j = 0; j < g_1080c770; j++) {
                c_GAM_plMp *p = g_1080c774[j];
                if (p && p->m_0 == 1) {
                    q = V_DistSq(*p->GetPos(), rec[i].m_pos);
                    if (q < d)
                        d = q;
                }
            }
        }
        for (k = 0; k < 8; k++)
            if (best[k] < d) {
                for (m = 7; m > k; m--) {
                    best[m] = best[m - 1];
                    id[m] = id[m - 1];
                }
                best[k] = d;
                id[k] = i;
                break;
            }
        i++;
        if (i == num)
            i = 0;
    } while (i != start);
    for (k = 0; k < 8; k++)
        if (best[k] <= 1.0f)
            break;
    if (!k) {
        if (best[0] > 0.0f)
            return id[0];
        return (unsigned int)rand() % num;
    }
    return id[(unsigned int)rand() % k];
}

struct s_GAM_snd3d { int _00[5]; float m_14; float m_18; };
int GAM_SndGet(int h, int key, s_GAM_snd3d **out);  // 0x10023b60
float GAM_fsqrt(float x);                           // 0x10023cf0
struct s_GAM_sndOut { c_Vector3 m_0; float m_c; int _10[2]; float m_18; };
struct s_GAM_mat3 { c_Vector3 m_r, m_d, m_u; };
class c_GAM_10110a70 {
public:
    int Func_10110a70(int flags, int key, s_GAM_sndOut *out);
    c_Vector3 m_0;
    int _0c;
    int m_10;
    int _14[4];
    float m_24;
    float m_28;
    int _2c[3];
    c_Vector3 m_38;
    c_Vector3 m_44;
};
inline c_Vector3 GAM_ToLocal(const c_Vector3 &v, const s_GAM_mat3 &m, const float &w)
{
    c_Vector3 r;
    r.x = (v.x * m.m_r.x + v.y * m.m_r.y + v.z * m.m_r.z) * w;
    r.y = (v.x * m.m_d.x + v.y * m.m_d.y + v.z * m.m_d.z) * w;
    r.z = (v.x * m.m_u.x + v.y * m.m_u.y + v.z * m.m_u.z) * w;
    return r;
}

// STUB: GAME 0x10110a70 scale 1.0f kept in a variable in the original, folded here
int c_GAM_10110a70::Func_10110a70(int flags, int key, s_GAM_sndOut *out)
{
    s_GAM_snd3d *e;
    if (GAM_SndGet(m_10, key, &e))
        return 0;
    if (flags & 2) {
        float y = e->m_18 - m_28;
        float x = e->m_14 - m_24;
        out->m_c = GAM_fsqrt(x * x + y * y);
    }
    if (flags & 1) {
        c_Vector3 q;
        q.x = e->m_14;
        q.y = e->m_18;
        s_GAM_mat3 m;
        c_Vector3 u = m_44;
        m.m_r = V_Cross(m_0, u);
        m.m_d = V_Neg(m_0);
        m.m_u = V_Neg(m_44);
        c_Vector3 p;
        p.x = m_38.x - q.x;
        p.y = m_38.y - q.y;
        p.z = m_38.z;
        out->m_0 = GAM_ToLocal(p, m, 1.0f);
    }
    if (flags & 8)
        out->m_18 = 100.0f;
    GAM_10023ba0(m_10, key);
    return 1;
}

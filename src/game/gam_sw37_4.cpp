// Swarm 37: cell markers, script node helpers, AI move order, effects tick, radio report, text draw.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#pragma intrinsic(sqrt, fabs, memset)

#include "../c_vector3.h"

struct s_sphere {
    c_Vector3 m_c;
    float m_r;
};
struct s_SW37_cellDef { int _00; int m_4; int _08; float m_c; };
struct s_SW37_cellEnt {
    c_Vector3 m_0;
    int m_c;
    int m_10;
    int m_14;
};
struct s_SW37_cellSet {
    s_SW37_cellDef *m_0;
    int m_4;
    void **m_8;
    int _0c;
    float *m_10;
    void **m_14;
};
struct s_RenderBuffer_special {
    int m_type;
    int m_4;
    void *m_8;
    s_SW37_cellEnt *m_c;
    float m_10;
    int m_14;
    unsigned char m_18;
    unsigned char m_19;
    int m_1c;
    int m_20;
};
__declspec(dllimport) int REN_sphere_visible(s_sphere *s);
__declspec(dllimport) void COM_REN_AddSpecial(s_RenderBuffer_special *s);
extern int g_106c3120;
struct s_GAM_sphL;
struct s_GAM_posA;
void GAM_AddSpheres(s_GAM_sphL *l, s_GAM_posA *p);  // 0x100d5e50

inline float SW37_DistSq(c_Vector3 a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

class c_GAM_cell {
public:
    void Touch(c_Vector3 *p);
    s_SW37_cellSet *m_0;
    unsigned int m_4;
    s_SW37_cellEnt *m_8;
};

static __forceinline int SW37_SphereVisible(s_sphere *s, float r)
{
    s->m_r = r;
    return REN_sphere_visible(s);
}

// FUNCTION: GAME 0x100d5be0
void c_GAM_cell::Touch(c_Vector3 *p)
{
    s_RenderBuffer_special sp;
    sp.m_type = 10;
    float rad = m_0->m_0->m_c;
    int bits = m_0->m_0->m_4;
    unsigned char flag = bits & 1;
    float k = 1020.0f / rad;
    float rr = rad * rad;
    float near_ = rad * 0.75f;
    for (unsigned int i = 0; i < m_4; i++) {
        float d2 = SW37_DistSq(*p, m_8[i].m_0);
        if (d2 < rr) {
            s_sphere s;
            int idx = m_8[i].m_10;
            s.m_c = m_8[i].m_0;
            if (SW37_SphereVisible(&s, m_0->m_10[idx])) {
                float d = (float)sqrt(d2);
                sp.m_8 = m_0->m_8[idx];
                sp.m_c = &m_8[i];
                sp.m_1c = m_8[i].m_14;
                sp.m_4 = 0;
                sp.m_10 = d;
                if (d <= near_) {
                    sp.m_18 = 0xff;
                    sp.m_19 = flag;
                } else {
                    sp.m_18 = 0xff - (int)((d - near_) * k);
                    sp.m_19 = 1;
                }
                sp.m_14 = m_8[i].m_c;
                COM_REN_AddSpecial(&sp);
            }
            if (g_106c3120) {
                void *q = m_0->m_14[idx];
                if (q)
                    GAM_AddSpheres((s_GAM_sphL *)q, (s_GAM_posA *)&m_8[i]);
            }
        }
    }
}

struct s_GAM_matrix { float m[16]; };
class c_GAM_posN;
struct s_SW37_dobj { unsigned int m_0; };
struct s_SW37_list { int _00; unsigned int m_4; s_SW37_dobj **m_8; };
struct s_SW37_xf { int _00[6]; c_Vector3 m_18; };
class c_GAM_tree {
public:
    int IsFlag8();                                  // 0x10087b80
    void GetScale(c_Vector3 *out);                  // 0x10087ba0
};
#define SW37_MAX(a, b) ((a) > (b) ? (a) : (b))
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    float Radius()
    {
        if ((m_64 & 8) || (m_0 && m_0->IsFlag8())) {
            for (unsigned int i = 0; i < m_4; i++)
                m_8[i]->m_0 |= 8;
            m_64 &= ~8;
            if (m_0) {
                m_0->GetScale(&m_4c);
                if (m_5c) {
                    m_4c.x = m_5c->m_18.x * m_4c.x;
                    m_4c.y = m_5c->m_18.y * m_4c.y;
                    m_4c.z = m_5c->m_18.z * m_4c.z;
                }
            } else if (m_5c) {
                m_4c.x = m_5c->m_18.x;
                m_4c.y = m_5c->m_18.y;
                m_4c.z = m_5c->m_18.z;
            } else {
                m_4c.x = m_4c.y = m_4c.z = 1.0f;
            }
            m_58 = SW37_MAX(m_4c.x, SW37_MAX(m_4c.y, m_4c.z));
        }
        return m_58;
    }

    c_GAM_tree *m_0;
    unsigned int m_4;
    s_SW37_dobj **m_8;
    s_GAM_matrix m_c;
    c_Vector3 m_4c;
    float m_58;
    s_SW37_xf *m_5c;
    int _60;
    unsigned int m_64;
};
struct s_NOD {
    int _00;
    c_GAM_wnode *m_4;
    int _08[23];
    float m_64;
};
class c_PHS_do;
__declspec(dllimport) s_NOD *BES_GetNod(s_NOD *n, char *name);
__declspec(dllimport) c_PHS_do *BES_GetFirstDobj(s_NOD *n);
__declspec(dllimport) void PHS_ObjectIsTeleported(c_PHS_do *o);
__declspec(dllimport) void COM_message(char *fmt, ...);

inline c_Vector3 SW37_MatPos(s_GAM_matrix *m)
{
    c_Vector3 v;
    if (!m) {
        memset(&v, 0, sizeof v);
        return v;
    }
    float w = 1.0f / m->m[15];
    v.x = w * m->m[12];
    v.y = w * m->m[13];
    v.z = w * m->m[14];
    return v;
}

// FUNCTION: GAME 0x101be170
void SC_NOD_GetDummySph(s_NOD *n, char *name, s_sphere *out)
{
    s_NOD *d = BES_GetNod(n, name);
    if (!d) {
        COM_message("SC_NOD_GetDummySph() failed: %s", name);
        memset(out, 0, sizeof *out);
        return;
    }
    c_GAM_wnode *w = d->m_4;
    s_GAM_matrix tmp;
    w->GetWorld(&tmp);
    out->m_c = SW37_MatPos(&w->m_c);
    out->m_r = d->m_4->Radius() * d->m_64;
}

struct s_GAM_range;
struct s_SW37_anm { int _00; s_GAM_range *m_4; };
s_SW37_anm *GAM_LoadPe8(char *name);                // 0x100cfc60
float GAM_RangeLen(s_GAM_range *r);                 // 0x10032bc0
int GAM_RangeSample(s_GAM_range *r, float t, float *out, int f); // 0x10032460

// STUB: GAME 0x101beb40 frame layout of the matrix temporaries
void SC_NOD_SetFromANM(char *name, float time, s_NOD *n)
{
    s_SW37_anm *a = GAM_LoadPe8(name);
    if (!a || !a->m_4) {
        COM_message("SC_NOD_SetFromANM(%s,%d) failed", name, time);
        return;
    }
    float s[9];
    float len = GAM_RangeLen(a->m_4);
    if (!GAM_RangeSample(a->m_4, (float)fmod(time, len), s, 0))
        return;
    s_GAM_matrix m;
    m.m[0] = s[4] * s[8] - s[7] * s[5];
    m.m[1] = s[6] * s[5] - s[3] * s[8];
    m.m[2] = s[3] * s[7] - s[6] * s[4];
    m.m[3] = 0;
    m.m[4] = s[3];
    m.m[5] = s[4];
    m.m[6] = s[5];
    m.m[7] = 0;
    m.m[8] = s[6];
    m.m[9] = s[7];
    m.m[10] = s[8];
    m.m[11] = 0;
    m.m[12] = s[0];
    m.m[13] = s[1];
    m.m[14] = s[2];
    m.m[15] = 1.0f;
    c_GAM_wnode *w = n->m_4;
    s_GAM_matrix tmp;
    w->GetWorld(&tmp);
    w->m_c = m;
    for (unsigned int i = 0; i < n->m_4->m_4; i++)
        n->m_4->m_8[i]->m_0 |= 4;
    c_PHS_do *o = BES_GetFirstDobj(n);
    if (o)
        PHS_ObjectIsTeleported(o);
}

struct s_GAM_rel12 {
    unsigned char GetB(float x, float y);           // 0x100d9500
    int m_0;
};
extern s_GAM_rel12 g_106c4e10;
struct s_GAM_side {
    void RemOccHD(unsigned int v);                  // 0x100c6f80
    void AddOccHD(unsigned int v);                  // 0x100c6f40
    void Rem(unsigned short v) { RemOccHD(v); }
    void Add(unsigned short v) { AddOccHD(v); }
    int _00[7];
};
extern s_GAM_side g_106ae080[];
struct s_SW37_who { int _00[2]; int m_8; };

inline float SW37_DistSq2(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    return x * x + y * y;
}

class c_GAM_ai7 {
public:
    void MoveTo(c_Vector3 *pos, int a, float r);

    s_SW37_who *m_0;
    int _004[7];
    int m_20;
    int _024[5];
    float m_38;
    int _03c[5];
    int m_50;
    int _054[3];
    int m_60;
    int _064[(0x170 - 0x64) / 4];
    int m_170;
    c_Vector3 m_174;
    c_Vector3 m_180;
    int _18c[10];
    int m_1b4;
    int _1b8[(0x2f4 - 0x1b8) / 4];
    int m_2f4;
    int _2f8[(0xc70 - 0x2f8) / 4];
    int m_c70;
    int _c74[20];
    unsigned int m_cc4;
    c_Vector3 m_cc8[18];
    int _da0[3];
    int m_dac;
    int m_db0;
    int _db4[26];
    int m_e1c;
};

// FUNCTION: GAME 0x101a3960
void c_GAM_ai7::MoveTo(c_Vector3 *pos, int a, float r)
{
    if (m_e1c != 2)
        m_e1c = 0;
    if (!g_106c4e10.GetB(pos->x, pos->y))
        return;
    if (m_c70) {
        COM_message("L2_Go() on static!");
        return;
    }
    for (unsigned int i = 0; i < m_cc4; i++) {
        if ((float)fabs(m_cc8[i].z - pos->z) < 1.0f && SW37_DistSq2(m_cc8[i], *pos) < 16.0f)
            return;
    }
    m_dac = 0;
    m_db0 = 0;
    if (m_1b4 != -1)
        g_106ae080[m_0->m_8].Rem(m_1b4);
    m_1b4 = a;
    if (m_1b4 != -1)
        g_106ae080[m_0->m_8].Add(m_1b4);
    m_170 = 1;
    m_174 = *pos;
    m_180 = *pos;
    m_50 = 0;
    m_60 = 0;
    m_20 = 0;
    if (r == 0.0f) {
        m_2f4 = 0;
        m_38 = 0.3f;
    } else {
        m_38 = r;
        m_2f4 = 0;
    }
}

struct s_SW37_wp { int _00[0x238 / 4]; int m_238; };
class c_GAM_player {
public:
    int Is_6e4_Valid();                             // 0x1017d920
    void SetMax_6e8(unsigned int id, float v);      // 0x1017d8d0
    int _000[0xc8 / 4];
    unsigned char m_c8;
    int _0cc[(0x678 - 0xcc) / 4];
    s_SW37_wp *m_678;
};
class c_GAM_hidPts {
public:
    void Func_100c8220();                           // 0x100c8220
    void Func_100c8350();                           // 0x100c8350
    void Func_100c8860(float dt);                   // 0x100c8860
    int _00[8];
    unsigned int m_20;
};
inline float SW37_Rand() { return rand() * (2.0f / 32767.0f) - 1.0f; }

class c_SW37_talk {
public:
    void Tick(float dt);

    int _00;
    unsigned char m_4;
    int _08;
    unsigned int m_c;
    c_GAM_player **m_10;
    c_GAM_player *m_14;
    int _18[2];
    c_GAM_hidPts m_20;
    int _44[(0x910 - 0x44) / 4];
    float m_910[4];
};

// FUNCTION: GAME 0x100c7380
void c_SW37_talk::Tick(float dt)
{
    if (!m_10)
        return;
    for (int k = 0; k < 4; k++) {
        m_910[k] -= dt;
        if (m_910[k] < 0.0f)
            m_910[k] = 0;
    }
    m_20.Func_100c8220();
    m_20.Func_100c8350();
    m_20.Func_100c8860(dt);
    if (m_20.m_20 > 0) {
        for (unsigned int i = 0; i < m_c; i++)
            if (m_10[i]->Is_6e4_Valid())
                m_10[i]->SetMax_6e8(0, SW37_Rand() * 10.0f + 40.0f);
    } else if (m_4 & 1) {
        for (unsigned int j = 0; j < m_c; j++)
            if (m_10[j]->Is_6e4_Valid())
                m_10[j]->SetMax_6e8(0, SW37_Rand() * 4.0f + 8.0f);
    } else {
        if (m_14 && !(m_14->m_c8 & 0x40) && m_14->m_678 && m_14->m_678->m_238 == 2
            && m_14->Is_6e4_Valid() && !(m_4 & 4))
            m_14->SetMax_6e8(0, SW37_Rand() * 4.0f + 8.0f);
    }
}

struct s_GAM_spkRef;
struct s_SW37_ply8 { int _00[0x10c / 4]; s_GAM_spkRef *m_10c; };
extern s_SW37_ply8 *g_1080d458;
int SC_P_GetBySideGroupMember(int a, int b, int c); // 0x101badf0
void SC_P_Speech2(int pl, unsigned long id, float *time);       // 0x101ba6c0
void SC_SpeechRadio2(unsigned long id, float *time);            // 0x101bab20
void SC_RadistBatch_Begin();                        // 0x101b9710
void SC_RadistBatch_End();                          // 0x101b9720

class c_SW37_report {
public:
    void Say(c_Vector3 *pos);

    c_Vector3 m_0;
    float m_c;
    int m_10, m_14, m_18, m_1c, m_20, m_24, m_28, m_2c, m_30, m_34, m_38;
};

// FUNCTION: GAME 0x100d2de0
void c_SW37_report::Say(c_Vector3 *pos)
{
    m_0 = *pos;
    int pl = SC_P_GetBySideGroupMember(0, 0, 4);
    if (g_1080d458 && pl) {
        unsigned int x = (unsigned int)(int)(pos->x * 0.05f) % 9;
        unsigned int y = (unsigned int)(int)(pos->y * 0.05f) % 9;
        float t = 0;
        SC_P_Speech2((int)g_1080d458->m_10c, 0x15e8, &t);
        SC_RadistBatch_Begin();
        SC_P_Speech2(pl, m_10, &t);
        SC_SpeechRadio2(m_14, &t);
        SC_P_Speech2(pl, m_18, &t);
        SC_P_Speech2(pl, x + m_34, &t);
        SC_P_Speech2(pl, m_34 + y + 9, &t);
        SC_P_Speech2(pl, m_1c, &t);
        SC_SpeechRadio2(m_20, &t);
        SC_SpeechRadio2(x + m_38, &t);
        SC_SpeechRadio2(m_38 + y + 9, &t);
        SC_SpeechRadio2(m_24, &t);
        SC_P_Speech2(pl, m_28, &t);
        SC_SpeechRadio2(m_2c, &t);
        SC_P_Speech2(pl, m_30, &t);
        m_c = t + 5.0f;
        SC_RadistBatch_End();
    }
}

class c_GUI_bitmap {
public:
    void Fill(int x0, int y0, int x1, int y1, unsigned int c); // 0x10005ce0
    int _00[4];
    unsigned int *m_10;
    int _14;
    int m_18;
    int m_1c;
};
struct s_SW37_glyph {
    int m_0;
    int m_4;
    int _08;
    int m_c;
    c_GUI_bitmap *m_10;
};
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_10023b60(void *tab, int c, s_SW37_glyph **out);         // 0x10023b60
void GAM_10023ba0(void *tab, int c);                // 0x10023ba0
void GAM_10004c70(unsigned int *sb, int sw, int sh, int a1, int a2, unsigned int *db, int dw, int dh, int a3, int a4, int a5, int a6); // 0x10004c70

class c_GUI_measure {
public:
    void Load(int k, void *a, int b);               // 0x10006cc0
    unsigned int Draw(c_GUI_bitmap *dst, int color, const unsigned short *s, unsigned int from, unsigned int to,
                      int ox, int oy, unsigned int tab);

    int _00[4];
    unsigned char m_10;
    int _14;
    int m_18;
    int _1c;
    void *m_20;
    int _24[2];
    int m_2c[4];
    int m_3c;
};

// FUNCTION: GAME 0x10008220
unsigned int c_GUI_measure::Draw(c_GUI_bitmap *dst, int color, const unsigned short *s, unsigned int from,
                                 unsigned int to, int ox, int oy, unsigned int tab)
{
    unsigned int len = GAM_wcslen(s);
    if (from > len || to > len || from > to)
        return 0;
    unsigned int x = 0;
    unsigned int i;
    for (i = from; i < to; i++) {
        unsigned int c = s[i];
        if (c != 9) {
            s_SW37_glyph *g;
            if (GAM_10023b60(m_20, c, &g)) {
                if (!(m_10 & 2))
                    continue;
                Load(c, m_2c, m_3c);
                s_SW37_glyph *g2;
                if (GAM_10023b60(m_20, c, &g2))
                    continue;
                if (g2->m_4 > m_18)
                    m_18 = g2->m_4;
                g = g2;
            }
            if ((m_10 & 1) && color != g->m_c) {
                g->m_10->Fill(0, 0, g->m_0, g->m_4, color);
                g->m_c = color;
            }
            c_GUI_bitmap *b = g->m_10;
            if (b->m_18 >= 1 && b->m_1c >= 1)
                GAM_10004c70(dst->m_10, dst->m_18, dst->m_1c, x + ox, oy, b->m_10, b->m_18, b->m_1c, 0, 0,
                             g->m_0, g->m_4);
            x += g->m_0;
            GAM_10023ba0(m_20, s[i]);
        } else {
            x = (x / tab + 1) * tab;
        }
    }
    return i - from;
}

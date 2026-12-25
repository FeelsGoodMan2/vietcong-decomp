// Tip box draw list, message panel, animation list, warning flash.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
extern int g_107703c4[];                            // draw list of the tip box
void GAM_1011d170(int *t);                          // 0x1011d170

// FUNCTION: GAME 0x1011d8e0
void GAM_1011d8e0(float x, float y, float w, float alpha, int *ids, int num)
{
    int *c = g_107703c4;
    float one1 = 1.0f, one2 = 1.0f;
    c[0] = 1;
    c[1] = (int)(x + 0.5f);
    c[2] = 2;
    c[3] = (int)(y + 0.5f);
    c[4] = 3;
    c[5] = (int)(w + 0.5f);
    c[6] = 4;
    c[7] = 0x1f4;
    c[8] = 0x20;
    c[9] = *(int *)&alpha;
    c[10] = 0x28;
    c[11] = -1;
    c[12] = 5;
    c[13] = 4;
    c[14] = 6;
    c[15] = 0x80;
    c[16] = 7;
    c[17] = 0x80;
    c[18] = 8;
    c[19] = 1;
    c[20] = 9;
    c[21] = 1;
    c[22] = 0xa;
    c[23] = 0x7e;
    c[24] = 0xb;
    c[25] = 0x64;
    c[26] = 0xc;
    c[27] = 1;
    c[28] = 0xd;
    c[29] = 1;
    c[30] = 0xe;
    c[31] = 0;
    c[32] = 0x29;
    c[33] = 0;
    c[34] = 0xf;
    c[35] = 0xa;
    c[36] = 0x10;
    c[37] = 0xa;
    c[38] = 0x24;
    c[39] = 1;
    c[40] = 0x25;
    c[41] = *(int *)&one1;
    c[42] = 0x26;
    c[43] = *(int *)&one2;
    c[44] = 0x27;
    c[45] = 0xffe6deaa;
    c[46] = 0x2b;
    c[47] = 1;
    c[48] = 0x22;
    c[49] = 0;
    c[50] = 0x23;
    c[51] = 0;
    c[52] = 0x2c;
    c[53] = 0;
    c[54] = 0x22;
    c[55] = 0;
    c[56] = 0x23;
    c[57] = 0xa;
    c[58] = 0x21;
    c[59] = 0;
    int n = 60;
    for (unsigned int i = 0; i < (unsigned int)num; i++) {
        c[n++] = 0x2a;
        c[n++] = (int)WTXT_Get(ids[i]);
    }
    c[n++] = 0x2e;
    c[n++] = 0xa;
    c[n++] = 0xffffff;
    c[n] = 0xa;
    GAM_1011d170(c);
}

// ---- warning flash --------------------------------------------------------
struct s_GAM_vtx {
    float x, y, z, rhw;
    unsigned int color;
    float u, v;
};
#define VS(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4(); \
    virtual void a##5(); virtual void a##6(); virtual void a##7(); virtual void a##8(); virtual void a##9();
class c_GAM_drv7 {
public:
    VS(a) VS(b) VS(c)
    virtual void V30(); virtual void V31(); virtual void V32();
    virtual void GetViewRect(float *x, float *y, float *w, float *h);   // +0x84
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    VS(d)
    virtual void DrawPrim(void *v, int count, unsigned long fvf, int type, int tex, int a, int b, int c); // +0xc8
};
extern c_GAM_drv7 *g_1077748c;
extern int g_1075cd98;

struct s_GAM_vec91 { float x, y, z; };

class c_GAM_flash91 {
public:
    void Draw();                                    // 0x10126e80
    float m_0, m_4, m_8, m_c;
};

// STUB: GAME 0x10126e80 x87 order of the inlined transform, logic complete
void c_GAM_flash91::Draw()
{
    unsigned int color = 0xffffff - ((int)(m_c * m_4 / m_8 * -255.0f) << 24);
    float x, y, w, h;
    g_1077748c->GetViewRect(&x, &y, &w, &h);
    float a = 3.14159274f - m_0;
    float m[4][4];
    memset(m, 0, sizeof(m));
    float cs = (float)cos(a);
    float sn = (float)sin(a);
    float nsn = -sn;
    s_GAM_vec91 p[4];
    p[0].x = -0.125f;
    p[0].y = 0.0f;
    p[1].x = 0.125f;
    p[1].y = 0.0f;
    p[2].x = -0.125f;
    p[2].y = 0.25f;
    p[3].x = 0.125f;
    p[3].y = 0.25f;
    float hh = h * 0.5f;
    for (int i = 0; i < 4; i++) {
        s_GAM_vec91 &v = p[i];
        v.z = 0.0f;
        float iw = 1.0f / (v.z * m[2][3] + v.y * m[1][3] + v.x * m[0][3] + 1.0f);
        s_GAM_vec91 r;
        r.x = (sn * v.y + cs * v.x + m[2][0] * v.z + m[3][0]) * iw;
        r.y = (cs * v.y + m[2][1] * v.z + nsn * v.x + m[3][1]) * iw;
        r.z = (m[1][2] * v.y + m[0][2] * v.x + v.z + m[3][2]) * iw;
        v = r;
        v.x = (v.x + 0.5f) * w + x;
        v.y = w * v.y + hh + y;
    }
    s_GAM_vtx q[6];
    q[0].x = p[0].x;
    q[0].y = p[0].y;
    q[1].x = p[1].x;
    q[1].y = p[1].y;
    q[2].x = p[2].x;
    q[2].y = p[2].y;
    q[5].x = p[3].x;
    q[5].y = p[3].y;
    q[0].u = 0.0f;
    q[0].v = 0.0f;
    q[1].u = 1.0f;
    q[1].v = 0.0f;
    q[2].u = 0.0f;
    q[2].v = 1.0f;
    q[5].u = 1.0f;
    q[5].v = 1.0f;
    q[3] = q[2];
    q[4] = q[1];
    for (int k = 0; k < 6; k++) {
        q[k].z = 0.0f;
        q[k].rhw = 1.0f;
        q[k].color = color;
    }
    g_1077748c->DrawPrim(q, 2, 0x144, 4, g_1075cd98, 3, 1, 1);
}

// ---- message panel --------------------------------------------------------
extern HANDLE g_1077774c;
void GAM_1013ac30(unsigned int i, void *a);         // 0x1013ac30
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_Round(float x);                             // 0x10023d80
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
struct s_GAM_txtEnt { int m_0; char *m_4; int m_8, m_c; };
int GAM_10023b60(void *h, void *key, s_GAM_txtEnt **out); // 0x10023b60
int GAM_10023ba0(void *h, void *key);               // 0x10023ba0
struct s_GAM_pos2 { int x, y; };
class c_GAM_node;
class c_GAM_nodeOwner {
public:
    void Notify24(s_GAM_pos2 *n);                   // 0x100026d0
};
class c_GAM_pair {
public:
    void GetSize(int *a, int *b);                   // 0x10003010
};
class c_GAM_outer {
public:
    void *Func_1000b400(int a);                     // 0x1000b400
    int Get108();                                   // 0x1000b430
};
struct s_GAM_panel {
    int m_0;                                        // title
    unsigned int m_4;                               // lines
    int m_8, m_c;
    int m_10[10];                                   // ids
    char *m_38[10];                                 // texts
    int m_60;
    unsigned int x, y, w, h;
    int m_74;
    int m_78;
    int m_7c;
};
class c_GAM_f7f30 {
public:
    void Func_100f7f30();                           // 0x100f7f30
    unsigned char _00[0x104];
    void *m_104;
    c_GAM_outer *m_108, *m_10c;
    unsigned char _110[0x190 - 0x110];
    int m_190;
    int m_194;
    int _198[3];
    int m_1a4;
    int _1a8[2];
    void *m_1b0, *m_1b4;
};

// STUB: GAME 0x100f7f30 stack layout, logic complete
void c_GAM_f7f30::Func_100f7f30()
{
    if (!m_190)
        GAM_1013ac30(m_194, 0);
    s_GAM_panel p;
    GAM_ZeroMem(&p, sizeof(p));
    s_GAM_pos2 node;
    node.x = 0;
    node.y = 0;
    ((c_GAM_nodeOwner *)m_104)->Notify24(&node);
    float x, y, w, h;
    g_1077748c->GetViewRect(&x, &y, &w, &h);
    p.x = GAM_Round(x) + node.x;
    p.y = GAM_Round(y) + node.y;
    ((c_GAM_pair *)m_104)->GetSize((int *)&p.w, (int *)&p.h);
    if (m_1a4 == 1) {
        unsigned int dw = p.w / 20;
        p.w -= dw;
        p.x += dw >> 1;
        unsigned int dh = p.h / 10;
        p.y += (dh * 3) >> 2;
        p.h -= dh;
    }
    int a = m_10c->Get108();
    if (a == 0xeeeeeeee)
        return;
    void *key = m_10c->Func_1000b400(a);
    s_GAM_txtEnt *e;
    if (GAM_10023b60(m_1b0, key, &e))
        return;
    p.m_0 = e->m_0;
    int num = e->m_c;
    GAM_10023ba0(m_1b0, key);
    p.m_4 = 0;
    int b = m_108->Get108();
    if (b != 0xeeeeeeee) {
        void *key2 = m_108->Func_1000b400(b);
        s_GAM_txtEnt *e2;
        if (!GAM_10023b60(m_1b4, key2, &e2)) {
            if (e2->m_0 && e2->m_4 && num != -1) {
                p.m_10[p.m_4] = e2->m_0;
                p.m_38[p.m_4] = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(e2->m_4) + 0x14);
                GAM_sprintf(p.m_38[p.m_4], e2->m_4, num, e2->m_c);
                p.m_4++;
            }
            GAM_10023ba0(m_1b4, key2);
        }
    }
    p.m_74 = m_1a4;
    p.m_7c = m_1a4 + 0x384;
    p.m_60 = 0;
    GAM_1013ac30(m_194, &p);
    m_190 = 0;
    for (unsigned int i = 0; i < p.m_4; i++) {
        if (p.m_38[i]) {
            HeapFree(g_1077774c, 0, p.m_38[i]);
            p.m_38[i] = 0;
        }
    }
}

// ---- animation list -------------------------------------------------------
struct s_BF_FindFile { int _00[0xe]; };
__declspec(dllimport) char *BF_FindFirstFile(char *mask, int attr, s_BF_FindFile *ff);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *ff);
void GAM_GetLevelSubDir(char *out);                // 0x10139370
__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
struct s_GAM_range;
class c_GAM_par2;
int GAM_LoadAnimFile(char *name);                   // 0x10031f40
struct s_GAM_sample { float p[5]; float d[3]; float _20; };
int GAM_RangeSample(s_GAM_range *r, float t, s_GAM_sample *out, int f); // 0x10032460
float GAM_ParRange(c_GAM_par2 *p, float *a, float *b); // 0x10032be0

struct s_GAM_anim {
    int m_0;                                        // handle
    float m_4, m_8, m_c;                            // start, end, length
    int m_10;                                       // loops in place
    float m_14, m_18, m_1c;
    int m_20;                                       // id from the file name
    float m_24;                                     // speed
};
class c_GAM_anims {
public:
    void Load();                                    // 0x10149060
    int _00[6];
    int m_18;
    int _1c;
    s_GAM_anim *m_20;
};

// STUB: GAME 0x10149060 register use, logic complete
void c_GAM_anims::Load()
{
    char mask[256];
    s_BF_FindFile ff;
    GAM_GetLevelSubDir(mask);
    strcat(mask, "\\mpanims\\*.anm");
    m_18 = 0;
    if (BF_FindFirstFile(mask, 0, &ff)) {
        do {
            m_18++;
        } while (BF_FindNextFile(&ff));
    }
    m_20 = (s_GAM_anim *)HeapAlloc(g_1077774c, 0, m_18 * sizeof(s_GAM_anim));
    m_18 = 0;
    for (char *name = BF_FindFirstFile(mask, 0, &ff); name; name = BF_FindNextFile(&ff)) {
        char tmp[256];
        m_20[m_18].m_0 = GAM_LoadAnimFile(name);
        strcpy(tmp, name);
        COM_TXT_leave_filename(tmp);
        COM_TXT_CutFilenameExtension(tmp);
        m_20[m_18].m_20 = atoi(tmp);
        s_GAM_anim *e = &m_20[m_18];
        GAM_ParRange((c_GAM_par2 *)e->m_0, &e->m_4, &e->m_8);
        m_20[m_18].m_c = m_20[m_18].m_8 - m_20[m_18].m_4;
        m_20[m_18].m_14 = m_20[m_18].m_4;
        m_20[m_18].m_10 = 0;
        m_20[m_18].m_24 = 1.0f;
        s_GAM_sample s0, s1;
        e = &m_20[m_18];
        if (GAM_RangeSample((s_GAM_range *)e->m_0, e->m_4, &s0, 0)) {
            m_20[m_18].m_18 = -(float)atan2(s0.d[0], sqrt(s0.d[1] * s0.d[1] + s0.d[2] * s0.d[2]));
            m_20[m_18].m_1c = (float)atan2(-s0.d[2], s0.d[1]);
            e = &m_20[m_18];
            if (GAM_RangeSample((s_GAM_range *)e->m_0, e->m_8, &s1, 0)) {
                float dx = s1.p[0] - s0.p[0];
                float dy = s1.p[1] - s0.p[1];
                float dz = s1.p[2] - s0.p[2];
                if ((float)sqrt(dx * dx + dy * dy + dz * dz) < 1.0f)
                    m_20[m_18].m_10 = 1;
                else
                    m_20[m_18].m_10 = 0;
            }
        } else {
            m_20[m_18].m_18 = 0.0f;
            m_20[m_18].m_1c = 0.0f;
        }
        m_18++;
    }
}

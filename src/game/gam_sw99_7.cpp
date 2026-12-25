// Swarm worker 99: loading a looping sound stream, world position of a node, tick of a mounted gun.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_GAM_streamHdr { int _0[2]; float m_8; unsigned int m_c; };
class c_ske_stream { public: s_GAM_streamHdr *m_0; };
class c_PHS_do;

__declspec(dllimport) void ISKE_Release_c_AnimData(c_ske_stream *s);
__declspec(dllimport) c_ske_stream *SKE_LoadAnimData(char *name);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void PHS_ObjectIsTeleported(c_PHS_do *o);

extern HANDLE g_1077774c;

class s_GAM_selfFree {
public:
    void Free(int self);                            // 0x10085f80
};
class c_GAM_1017f040_obj {
public:
    void Func_10085fc0();                           // 0x10085fc0
};
class c_ED_ANM_stg {
public:
    void LoadEvents(char *name);                    // 0x10085ff0
};
struct s_GAM_evPair { int m_0, m_4; };

struct s_GAM_sndSlot {
    c_ske_stream *m_0;
    char *m_4;
    int m_8;
    int m_c;
    float m_10;                                     // fade
    int _14;
    int m_18;
    s_GAM_evPair *m_1c;
};

class c_SC_anim4b8 {
public:
    float Func_101b0520(char *name, c_ske_stream *s, int b, int c); // 0x101b0520
    int m_0, m_4;
    s_GAM_sndSlot m_8[2];
};

// STUB: GAME 0x101b0520 register allocation
float c_SC_anim4b8::Func_101b0520(char *name, c_ske_stream *s, int b, int c)
{
    unsigned int i;
    for (i = 0; i < 2; i++)
        if (!m_8[i].m_0)
            break;
    if (i == 2) {
        unsigned int old = 0;
        float best = -1.0f;
        for (unsigned int k = 0; k < 2; k++) {
            float v = m_8[k].m_10 > 1.0f ? m_8[k].m_10 + 2.0f : m_8[k].m_10;
            if (v > best) {
                best = v;
                old = k;
            }
        }
        s_GAM_sndSlot *o = &m_8[old];
        if (o->m_4) {
            if (o->m_0) {
                ISKE_Release_c_AnimData(o->m_0);
                o->m_0 = 0;
            }
            if (o->m_4) {
                HeapFree(g_1077774c, 0, o->m_4);
                o->m_4 = 0;
            }
        } else
            o->m_0 = 0;
        if (o->m_1c) {
            ((s_GAM_selfFree *)o->m_1c)->Free(1);
            o->m_1c = 0;
        }
        i = old;
    }
    for (unsigned int k = 0; k < 2; k++) {
        if (m_8[k].m_0 && !(m_8[k].m_10 < 0.0f)) {
            m_8[k].m_10 = -m_8[k].m_10;
            if (m_8[k].m_10 == -1.0f)
                m_8[k].m_10 = -2.0f;
        }
    }
    s_GAM_sndSlot *t;
    if (name) {
        t = &m_8[i];
        t->m_0 = SKE_LoadAnimData(name);
        t->m_4 = (char *)HeapAlloc(g_1077774c, 0, strlen(name) + 1);
        strcpy(t->m_4, name);
        char buf[0x100];
        strcpy(buf, name);
        COM_TXT_CutFilenameExtension(buf);
        strcat(buf, ".sto");
        if (BF_FileExist(buf)) {
            t->m_1c = (s_GAM_evPair *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_evPair));
            t->m_1c->m_0 = 0;
            t->m_1c->m_4 = 0;
            ((c_ED_ANM_stg *)t->m_1c)->LoadEvents(buf);
            ((c_GAM_1017f040_obj *)t->m_1c)->Func_10085fc0();
        }
    } else {
        if (!s)
            return 0.0f;
        t = &m_8[i];
        t->m_0 = s;
        t->m_4 = 0;
    }
    t->m_10 = 0.01f;
    t->m_8 = 0;
    t->m_c = b;
    t->m_18 = c;
    return (float)(t->m_0->m_0->m_c - 1) / t->m_0->m_0->m_8;
}

struct s_ED_mat { float m[4][4]; };
struct s_GAM_matrix { float m[16]; };
struct s_GAM_mat44 { float m[16]; };
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b); // 0x10033250
void ED_MatFromAngles(s_ED_mat *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz); // 0x1003a520
class c_GAM_tree {
public:
    int IsHidden();                                 // 0x100332c0
};
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
};
struct s_GAM_prs {
    float tx, ty, tz;
    float rx, ry, rz;
    float sx, sy, sz;
};
struct s_GAM_nodeW {
    void *m_0;                                      // parent
    unsigned int m_4;
    int **m_8;
    s_GAM_mat44 m_c;                                // +0xc
    int _4c[4];
    s_GAM_prs *m_5c;                                // +0x5c
    int _60;
    unsigned int m_64;                              // +0x64
    s_GAM_mat44 *m_68;
};
struct s_GAM_nodeRef { int m_0; s_GAM_nodeW *m_4; };

__forceinline void ED_MatFromAnglesI(s_ED_mat *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz)
{
    float cx = (float)cos(rx);
    m->m[0][3] = 0;
    m->m[1][3] = 0;
    m->m[2][3] = 0;
    m->m[3][0] = tx;
    m->m[3][1] = ty;
    m->m[3][2] = tz;
    m->m[3][3] = 1.0f;
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m->m[0][0] = cz * cy * sx;
    m->m[0][1] = -(nz * cy * sx);
    m->m[0][2] = ny * sx;
    m->m[1][0] = (ny * nx * cz + nz * cx) * sy;
    m->m[1][1] = cz * cx * sy - nz * ny * nx * sy;
    m->m[1][2] = -(nx * cy * sy);
    m->m[2][0] = nz * nx * sz - ny * cz * cx * sz;
    m->m[2][1] = (nz * ny * cx + nx * cz) * sz;
    m->m[2][2] = cy * cx * sz;
}

// STUB: GAME 0x101bdd50 x87 order of the inlined matrix
void SC_NOD_GetWorldPos(void *a, c_Vector3 *b)
{
    s_GAM_nodeW *n = ((s_GAM_nodeRef *)a)->m_4;
    if (!(n->m_64 & 2)) {
        if ((n->m_64 & 4) || (n->m_0 && ((c_GAM_tree *)n->m_0)->IsHidden())) {
            for (unsigned int i = 0; i < n->m_4; i++)
                *n->m_8[i] |= 4;
            n->m_64 &= ~4;
            if (n->m_0) {
                if (n->m_5c) {
                    s_GAM_prs *p = n->m_5c;
                    s_ED_mat local;
                    ED_MatFromAnglesI(&local, p->rx, p->ry, p->rz, p->sx, p->sy, p->sz, p->tx, p->ty, p->tz);
                    s_GAM_matrix w;
                    ((c_GAM_wnode *)n->m_0)->GetWorld(&w);
                    n->m_c = GAM_MatMul(*(s_GAM_mat44 *)&w, *(s_GAM_mat44 *)&local);
                } else {
                    s_GAM_matrix w;
                    ((c_GAM_wnode *)n->m_0)->GetWorld(&w);
                    n->m_c = GAM_MatMul(*(s_GAM_mat44 *)&w, *n->m_68);
                }
            } else if (n->m_5c) {
                s_GAM_prs *p = n->m_5c;
                ED_MatFromAngles((s_ED_mat *)&n->m_c, p->rx, p->ry, p->rz, p->sx, p->sy, p->sz, p->tx, p->ty, p->tz);
            } else
                n->m_c = *n->m_68;
        }
    }
    *b = *(c_Vector3 *)&n->m_c.m[12];
}

struct s_GAM_phsNode {
    int _0[0x1a];
    unsigned int m_68;
    s_GAM_phsNode **m_6c;
    int _70[7];
    c_PHS_do *m_8c;
};
void GAM_PhsTeleported(s_GAM_phsNode *p);           // 0x101d0810
struct s_GAM_scale { float _0[4]; float m_10; int _14; float m_18, m_1c, m_20; };
struct s_GAM_fxNode {
    int _0[0x17];
    s_GAM_scale *m_5c;
    int _60;
    unsigned int m_64;
    __forceinline void SetScale(float k)
    {
        m_5c->m_18 = k;
        m_5c->m_1c = k;
        m_5c->m_20 = k;
        m_64 |= 0xc;
    }
    __forceinline void SetRz(float a)
    {
        m_5c->m_10 = a;
        m_64 |= 4;
    }
};
struct s_GAM_fxCol { int _0[2]; unsigned char m_8; };
struct s_GAM_fxMat { int _0[0xa]; s_GAM_fxCol *m_28; };
struct s_GAM_fx {
    int m_0;
    s_GAM_fxNode *m_4;
    int _8[0x14];
    unsigned int m_58;
    int _5c[8];
    int m_7c;
    s_GAM_fxMat *m_80;
};
struct s_GAM_mpP { int _0[0x19e]; int m_678; };
struct s_SC_2f68 { int _0[0x3d]; s_GAM_mpP *m_f4; };
s_SC_2f68 *GAM_MP_FindPlayer(int id);               // 0x1014b590
void GAM_CliSend(int id, char *buf, int len, int rel, float d); // 0x1014b640
extern int g_107c0f4c;
extern int *g_107c0fa0;

class c_weap {
public:
    void DoTick(float dt, int press);               // 0x101c7970
};
struct s_GAM_gunMsg { char m_0; unsigned char m_1; char m_2[0x7e]; };

class c_GAM_mwp {
public:
    void Tick(float dt);                            // 0x101d0850
    int SetAtTarget(c_Vector3 *target, float step, c_Vector3 *ang); // 0x101cf810

    int _00[2];
    char m_8[0x44];                                 // +0x8 name
    s_GAM_phsNode *m_4c;                            // +0x4c
    s_GAM_phsNode *m_50;
    int _54[7];
    float m_70, m_74, m_78, m_7c;                   // +0x70
    int _80;
    s_GAM_fx *m_84;                                 // +0x84 flash
    float m_88, m_8c, m_90;
    int _94[4];
    int m_a4;                                       // +0xa4 player
    c_weap *m_a8;
    float m_ac;
    int _b0[6];
    unsigned short m_c8;                            // +0xc8
    unsigned short _ca;
    float m_cc;                                     // +0xcc
};

// FUNCTION: GAME 0x101d0850
void c_GAM_mwp::Tick(float dt)
{
    if (m_c8 == 0 && m_cc > 0.0f) {
        m_cc -= dt;
        if (m_cc <= 0.0f) {
            s_GAM_gunMsg msg;
            msg.m_1 = (unsigned char)strlen(m_8);
            msg.m_0 = 0x6c;
            memcpy(msg.m_2, m_8, msg.m_1);
            GAM_CliSend(g_107c0fa0 && *g_107c0fa0 ? *g_107c0fa0 : g_107c0f4c, (char *)&msg, msg.m_1 + 2, 0, 0.0f);
        }
    }
    if (m_84) {
        if (m_88 <= 0.0f) {
            m_84->m_58 |= 1;
        } else {
            m_84->m_58 &= ~1;
            float k = m_88 / m_8c;
            m_84->m_4->SetScale(k);
            m_84->m_4->SetRz(m_90);
            s_GAM_fx *e = m_84;
            if (e->m_7c == 1)
                e->m_80->m_28->m_8 = (unsigned char)(k * 255.0f);
            m_88 -= dt;
        }
    }
    if (m_a8)
        m_a8->DoTick(dt, 1);
    m_ac += dt;
    if (m_a4 && m_ac > 8.0f) {
        s_SC_2f68 *p = GAM_MP_FindPlayer(m_a4);
        if (p && p->m_f4 && p->m_f4->m_678) {
            c_Vector3 ang;
            ang.x = (m_78 + m_7c) * 0.5f;
            ang.z = (m_70 + m_74) * 0.5f;
            SetAtTarget(0, dt, &ang);
        }
    }
    if (m_a4) {
        s_GAM_phsNode *n = m_4c;
        if (n->m_8c)
            PHS_ObjectIsTeleported(n->m_8c);
        unsigned int i;
        for (i = 0; i < n->m_68; i++)
            GAM_PhsTeleported(n->m_6c[i]);
        s_GAM_phsNode *n2 = m_50;
        if (m_4c != n2) {
            if (n2->m_8c)
                PHS_ObjectIsTeleported(n2->m_8c);
            for (i = 0; i < n2->m_68; i++)
                GAM_PhsTeleported(n2->m_6c[i]);
        }
    }
}

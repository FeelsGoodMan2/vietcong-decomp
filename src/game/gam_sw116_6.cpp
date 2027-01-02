// Hidden-point list tick, item flare, follow position of a group.
#include <string.h>

#include "../c_vector3.h"

class c_POS;
struct s_COM_Flare;
__declspec(dllimport) void COM_message(char *f, ...);
__declspec(dllimport) s_COM_Flare *COM_FLR_Create(unsigned long t, c_POS *p, c_Vector3 *v, float f);

class c_GAM_player;
class c_GAM_ply8;
class c_GAM_seen {
public:
    int Add(c_Vector3 *pos, c_GAM_ply8 *who, float a, float b, int c, int d, int e); // 0x10192980
};
struct s_GAM_hidAi {
    int _00[0x318 / 4];
    c_GAM_seen m_318;
};

class c_GAM_player {
public:
    c_Vector3 Get_d0();                 // 0x1018b9a0
    c_Vector3 *GetPos();                // 0x1018b9d0
    int Is_2d0_08_NotPositive();        // 0x1018cc80

    int _00[2];
    int m_8;
    unsigned int m_c;
    int m_10;
    int _14[0x2d];
    unsigned int m_c8;
    int _cc[0x16b];
    s_GAM_hidAi *m_678;
    int _67c[0x1c];
    int m_6ec;
};

struct s_GAM_hidList {
    int _00[3];
    unsigned int m_c;
    c_GAM_player **m_10;
};
struct s_GAM_hidPt {
    c_GAM_player *m_0;
    c_Vector3 m_4;
    float m_10;
};



class c_GAM_hidPts {
public:
    s_GAM_hidList *m_0;
    int _04[7];
    int m_20;
    int _24[0x1c2];
    int m_72c;
    int _730;
    unsigned int m_734;
    s_GAM_hidPt m_738[16];
    float m_878;

    void Func_100c8860(float dt);
};

// FUNCTION: GAME 0x100c8860
void c_GAM_hidPts::Func_100c8860(float dt)
{
    for (unsigned int i = 0; i < m_734; i++) {
        s_GAM_hidPt *e = &m_738[i];
        e->m_10 -= dt;
        if (e->m_10 > 0.0f)
            continue;
        if (e->m_0 && !e->m_0->Is_2d0_08_NotPositive()) {
            s_GAM_hidList *l = m_0;
            for (unsigned int j = 0; j < l->m_c; j++) {
                c_GAM_player *pl = l->m_10[j];
                if (pl->m_678)
                    pl->m_678->m_318.Add(&e->m_4, (c_GAM_ply8 *)e->m_0, -1.0f, 1.0f, 0, 1, 1);
            }
        }
        --m_734;
        *e = m_738[m_734];
    }
    if (m_20) {
        m_878 = m_878 < 10.0f ? 10.0f : m_878;
    } else if (!m_72c) {
        m_878 -= dt;
        if (!(m_878 > 0.0f))
            m_72c = 1;
    }
}

struct s_GAM_mat44 { float m[4][4]; };
class c_GAM_wnode {
public:
    int _00[3];
    s_GAM_mat44 m_c;
    s_GAM_mat44 GetWorld();             // 0x10032ee0
};
struct s_GAM_itNod { int m_0; c_GAM_wnode *m_4; };
struct s_GAM_itModel { int _00; s_GAM_itNod *m_4; };
struct c_GAM_item {
    int _00[2];
    int m_8;
    int _0c[3];
    s_GAM_itModel *m_18;
    int _1c[5];
    float *m_30;
};

struct s_GAM_light {
    float m_0[3];
    float m_c;
    int _10[2];
    int m_18;
    float m_1c;
    int m_20;
    int _24;
    c_Vector3 m_28;
    int _34[3];
    int m_40;
};

class c_GAM_drv7 {
public:
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003(); virtual void V004(); virtual void V005(); virtual void V006(); virtual void V007();
    virtual void V008(); virtual void V009(); virtual void V010(); virtual void V011(); virtual void V012(); virtual void V013(); virtual void V014(); virtual void V015();
    virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019(); virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023();
    virtual void V024(); virtual void V025(); virtual void V026(); virtual void V027(); virtual void V028(); virtual void V029(); virtual void V030(); virtual void V031();
    virtual void V032(); virtual void V033(); virtual void V034(); virtual void V035(); virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043(); virtual void V044(); virtual void V045(); virtual void V046(); virtual void V047();
    virtual void V048(); virtual void V049(); virtual void V050(); virtual void V051(); virtual void V052(); virtual void V053(); virtual void V054(); virtual void V055();
    virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059(); virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063();
    virtual void V064(); virtual void V065(); virtual void V066(); virtual void V067(); virtual void V068(); virtual void V069(); virtual void V070(); virtual void V071();
    virtual void V072(); virtual void V073(); virtual void V074(); virtual void V075(); virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083(); virtual void V084(); virtual void V085(); virtual void V086(); virtual void V087();
    virtual void V088(); virtual void V089(); virtual void V090(); virtual void V091(); virtual void V092(); virtual void V093(); virtual void V094(); virtual void V095();
    virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099(); virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107(); virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115(); virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123(); virtual void V124(); virtual void V125(); virtual void V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131(); virtual void V132(); virtual void V133(); virtual void V134(); virtual void V135();
    virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139(); virtual void V140(); virtual void V141(); virtual void V142(); virtual void V143();
    virtual void V144(); virtual void V145(); virtual void V146(); virtual void V147(); virtual void V148(); virtual void V149(); virtual void V150(); virtual void V151();
    virtual void V152(); virtual void V153(); virtual void V154(); virtual void V155(); virtual void V156(); virtual void V157(); virtual void V158(); virtual void V159();
    virtual void V160(); virtual void V161(); virtual void V162(); virtual void V163(); virtual void V164(); virtual void V165(); virtual void V166(); virtual void V167();
    virtual void V168(); virtual void V169(); virtual void V170(); virtual void V171(); virtual void V172(); virtual void V173(); virtual void V174();
    virtual int CreateLight(s_GAM_light *l); // +0x2bc
};
extern c_GAM_drv7 *g_1077748c;

inline c_Vector3 GAM_MatPosS(s_GAM_mat44 *m)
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

class c_GAM_itemFx {
public:
    c_GAM_item *m_0;
    s_COM_Flare *m_4;
    int m_8;

    void Init(c_GAM_item *it);
};

// FUNCTION: GAME 0x100ca4d0
void c_GAM_itemFx::Init(c_GAM_item *it)
{
    m_0 = it;
    if (*it->m_30 > 0.0f) {
        c_GAM_wnode *n = it->m_18->m_4->m_4;
        n->GetWorld();
        c_Vector3 pos = GAM_MatPosS(&n->m_c);
        s_GAM_light l;
        c_Vector3 p = pos;
        l.m_28 = pos;
        switch (m_0->m_8) {
        case 0x8c:
            l.m_0[0] = 1.0f;
            l.m_0[1] = 0.0f;
            l.m_0[2] = 0.0f;
            m_4 = COM_FLR_Create(3, 0, &p, 0);
            break;
        case 0x95:
            l.m_0[0] = 1.0f;
            l.m_0[1] = 1.0f;
            l.m_0[2] = 1.0f;
            m_4 = COM_FLR_Create(1, 0, &p, 0);
            break;
        default:
            COM_message("c_GAM_Item_Flare::Init() failed");
        }
        l.m_c = 80.0f;
        *(float *)&l.m_18 = 0.0f;
        l.m_1c = 1.0f;
        l.m_20 = 0x80;
        *(float *)&l.m_40 = 0.0f;
        m_8 = g_1077748c->CreateLight(&l);
        if (!m_8)
            COM_message("c_GAM_Item_Flare::Init() failed to create light");
    } else {
        m_4 = 0;
        m_8 = 0;
    }
}

struct s_GAM_followGrp {
    int _00[3];
    unsigned int m_c;
    c_GAM_player **m_10;
    c_GAM_player *m_14;
    int _18;
    float m_1c;
    int _20[0xca];
    int _348[0xff];
    unsigned int m_744;
    unsigned int m_748;
    int _74c[0x75];

    void Regroup();                     // 0x100c7710
};
struct s_GAM_followPt { c_Vector3 m_0; int m_c; };
struct s_GAM_followTab { unsigned int m_19c; s_GAM_followGrp *m_1a0; int _1a4[5]; };

class c_GAM_e920Tab {
public:
    int _00[0x19c / 4];
    s_GAM_followTab m_19c[1];

    int GetFollowPos(c_GAM_player *p, c_Vector3 *out);
};

// FUNCTION: GAME 0x100c5e50
int c_GAM_e920Tab::GetFollowPos(c_GAM_player *p, c_Vector3 *out)
{
    if (!p->m_10)
        return 0;
    int side = p->m_8;
    unsigned int group = p->m_c;
    if (m_19c[side].m_19c <= group)
        return 0;
    s_GAM_followGrp *g = &m_19c[side].m_1a0[group];
    g->Regroup();
    c_GAM_player *lead = g->m_14;
    if (!lead)
        return 0;
    if (p != lead) {
        *out = lead->Get_d0();
        out->z += 0.01f;
        return 1;
    }
    s_GAM_followPt *pt = g->m_748 < g->m_744 ? (s_GAM_followPt *)g->_348 + g->m_748 : 0;
    if (!pt)
        return 0;
    for (unsigned int i = 0; i < g->m_c; i++) {
        if (!g->m_10[i]->Is_2d0_08_NotPositive()) {
            c_GAM_player *pl = g->m_10[i];
            c_Vector3 q;
            q = pl->Get_d0();
            c_Vector3 *a = p->GetPos();
            float dx = a->x - q.x;
            float dy = a->y - q.y;
            float dz = a->z - q.z;
            if (g->m_1c < dx * dx + dy * dy + dz * dz) {
                s_GAM_hidAi *ai = p->m_678;
                if (!ai->_00[0x170 / 4])
                    p->m_c8 |= 0x40;
                return 0;
            }
        }
    }
    if (g->m_748 < g->m_744) {
        pt = (s_GAM_followPt *)g->_348 + g->m_748;
        *out = pt->m_0;
    }
    p->m_6ec = 1;
    p->m_c8 &= ~0x40;
    return 1;
}

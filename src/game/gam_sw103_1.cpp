// Scene loading: one node record of an .sco file with everything under it.
#include <windows.h>
#include <string.h>

struct s_NOD;
class c_POS;
class c_COM_event;
class c_COM_sndsw;
extern HANDLE g_1077774c;

struct _collision_design_template {
    int _00;
    short *m_4;                                     // 3 indices per face
    int *m_8;
    int m_c;                                        // reference counter
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *parent, c_POS *pos, unsigned long f);
__declspec(dllimport) _collision_design_template *COM_SPO_AllocCollisionDesignTemplate(unsigned short v, unsigned short f);
__declspec(dllimport) void BES_NOD_CreateWorldSectorNodData(s_NOD *n);
__declspec(dllimport) void BES_NOD_CreateWorldSectorPortalNodData(s_NOD *n);
__declspec(dllimport) void BES_NOD_CreateWorldSectorOccluderNodData(s_NOD *n);
__declspec(dllimport) s_NOD *BES_NOD_CreateWorldSector();
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) void BES_NOD_DUM_Fill_nod_cface(s_NOD *n, float size);
__declspec(dllimport) void BES_NOD_LIG_Fill_nod_cface(s_NOD *n);
__declspec(dllimport) c_COM_event *BES_CreateEvent(s_NOD *n, unsigned long f);
__declspec(dllimport) c_COM_sndsw *COM_SndSw_Create(s_NOD *n);
__declspec(dllimport) void COM_REN_SetBackgroudFogColor(unsigned long c);

#define GALLOC(n) HeapAlloc(g_1077774c, 0, n)
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

struct s_V3 { float x, y, z; };
struct s_GAM_xform {
    s_V3 m_pos;
    float m_c, m_10, m_14;
    float m_18, m_1c, m_20;
};

class c_GAM_wnode {
public:
    void Remove(unsigned int *c);                   // 0x10042730
    void Add(unsigned int *c);                      // 0x10083e30
    void AddI(unsigned int *c)
    {
        if (c) {
            unsigned int n = m_4++;
            unsigned int **p = (unsigned int **)GALLOC(m_4 * 4);
            if (m_8) {
                memcpy(p, m_8, n * 4);
                GFREE(m_8)
            }
            m_8 = p;
            m_8[n] = c;
        }
    }
    void RemoveI(unsigned int *c)
    {
        if (c) {
            unsigned int i;
            for (i = 0; i < m_4; i++)
                if (m_8[i] == c)
                    break;
            m_4--;
            m_8[i] = m_8[m_4];
        }
    }
    void Release(unsigned int *c)
    {
        RemoveI(c);
        if (--m_60 == 0) {
            if (m_0)
                m_0->Remove(&m_64);
            GFREE(m_8)
            GFREE(m_68)
            GFREE(m_5c)
            c_GAM_wnode *t = this;
            if (t)
                HeapFree(g_1077774c, 0, t);
        }
    }
    void Defaults()
    {
        m_60 = 1;
        m_4 = 0;
        m_8 = 0;
        m_5c = 0;
        m_64 = 0;
        m_68 = 0;
    }
    void InitXf()
    {
        m_5c = (s_GAM_xform *)GALLOC(sizeof(s_GAM_xform));
        memset(m_5c, 0, sizeof(s_GAM_xform));
        m_5c->m_20 = 1.0f;
        m_5c->m_1c = 1.0f;
        m_5c->m_18 = 1.0f;
        memset(m_c, 0, sizeof(m_c));
        m_c[0] = 1.0f;
        m_c[5] = 1.0f;
        m_c[10] = 1.0f;
        m_c[15] = 1.0f;
        m_64 |= 0xc;
    }
    void Init()
    {
        memset(this, 0, sizeof(*this));
        m_0 = 0;
        Defaults();
        InitXf();
    }
    void Init(c_GAM_wnode *p)
    {
        if (p) {
            p->AddI(&m_64);
            p->m_60++;
            memset(this, 0, sizeof(*this));
            m_0 = p;
            Defaults();
        } else {
            memset(this, 0, sizeof(*this));
            m_0 = 0;
            Defaults();
        }
        InitXf();
    }
    void SetParent(c_GAM_wnode *p)
    {
        if (m_0)
            m_0->Release(&m_64);
        m_0 = p;
        if (p)
            p->Add(&m_64);
    }
    void SetScale(float s)
    {
        m_5c->m_18 = s;
        m_64 |= 0xc;
    }

    c_GAM_wnode *m_0;                               // parent
    unsigned int m_4;                               // children flags
    unsigned int **m_8;
    float m_c[16];
    s_V3 m_4c;
    float m_58;
    s_GAM_xform *m_5c;
    int m_60;                                       // references
    unsigned int m_64;                              // flags
    void *m_68;
};

struct s_ED_nodId { int m_0, m_4; };
struct s_NOD {
    s_NOD *m_0;                                     // parent
    c_GAM_wnode *m_4;
    char m_8[0x40];
    void *m_48;                                     // faces shown by the editor
    int _4c;
    s_ED_nodId m_50;
    unsigned int m_58;
    float m_5c;
    int _60[2];
    unsigned int m_68;                              // children
    s_NOD **m_6c;
    s_NOD *m_70;
    int _74[2];
    unsigned int m_7c;                              // type
    void *m_80;                                     // data by type
    int _84[5];
    int m_98;                                       // entity slot
    int _9c;
};

struct s_ED_slot { char *m_0; void *m_4; s_NOD *m_8; };
struct s_ED_file { char *m_0; s_NOD *m_4; };
class c_ED_ent_list {
public:
    s_NOD *LoadBES(char *name);                     // 0x10049fb0
    unsigned int AddSlot(unsigned int idx);         // 0x1004a860
    s_NOD *FindBES(char *name)
    {
        char s[256];
        strcpy(s, name);
        COM_TXT_ConvertToSmallCaseString(s);
        for (unsigned int i = 0; i < m_c; i++)
            if (COM_TXT_strings_same(s, m_4[i].m_0))
                return m_4[i].m_4;
        return 0;
    }
    int m_0;
    s_ED_file *m_4;
    unsigned int m_8;
    unsigned int m_c;
    int _10[4];
    s_NOD *m_20;
    s_ED_slot **m_24;
};
extern c_ED_ent_list g_1022fc70;
extern int g_1022fae4;
extern s_NOD g_106a2b40;                            // the record being read

s_NOD *GAM_TreeFind(s_NOD *n, int a, int b);        // 0x100432d0
void *ED_UserDef(s_NOD *n, int cmd, void *data);      // 0x1007a580
struct s_SW37_obj;
void GAM_10081e00(s_SW37_obj *o, const unsigned char *buf, int *pos); // 0x10081e00
void GAM_LoadLight(s_NOD *n, char *buf, int *pos);  // 0x10082010
void GAM_LoadEmits(void *n, char *buf, int *pos);   // 0x10081f70
short GAM_ReadWaypoint(char *data, unsigned int *pos, s_NOD *nod); // 0x10082140
struct s_GAM_rec28;
void GAM_ReadRec28(s_GAM_rec28 *r, char *data, unsigned int *pos); // 0x10082220
void GAM_LoadSectorRec(void **sector, char *data, unsigned int *pos); // 0x100822d0

struct s_ED_event { int m_0, m_4, m_8, m_c, m_10; float m_14, m_18; };
struct s_ED_text { int m_0; char m_4[1]; };
struct s_ED_sndDat { int m_0, m_4, m_8, m_c, m_10, m_14, m_18, m_1c; };
struct s_ED_grass { int m_0, m_4, m_8; char m_c, m_d; };
struct s_ED_secDat { void *m_0; int m_4, m_8, m_c; };
struct s_ED_portDat {
    int _00[3];
    float m_c;
    int m_10, m_14;
    char m_18, m_19, m_1a;
    int m_1c;
    _collision_design_template *m_20;
};
struct s_ED_occDat { int m_0, m_4; _collision_design_template *m_8; };
struct s_ED_lm { int m_0; int _04; s_ED_nodId m_8; s_ED_lm *m_10; int _14; };
struct s_ED_objDat { int _00[14]; s_ED_lm *m_38; };
struct s_ED_helper { int m_0, m_4, m_8; };
struct s_ED_animDat { int _00; unsigned int m_4; int *m_8; int _c; int m_10; };
struct s_ED_blob { int m_0; void *m_4; };

#define RD(dst, type) \
    dst = *(type *)(buf + *pos); \
    *pos += sizeof(type);

inline void ED_ReadPortal(s_ED_portDat *d, char *buf, unsigned int *pos)
{
    *pos += 8;
    RD(*(int *)&d->m_c, int)
    RD(d->m_10, int)
    RD(d->m_14, int)
    RD(d->m_18, char)
    RD(d->m_19, char)
    RD(d->m_1a, char)
    RD(d->m_1c, int)
}
inline void ED_ReadSector(s_ED_secDat *d, char *buf, unsigned int *pos)
{
    *pos += 8;
    RD(d->m_4, int)
    RD(d->m_8, int)
}
inline void ED_ReadOccluder(s_ED_occDat *d, char *buf, unsigned int *pos)
{
    *pos += 8;
    RD(d->m_4, int)
}
inline s_NOD *ED_NewNod()
{
    s_NOD *n = (s_NOD *)GALLOC(sizeof(s_NOD));
    *n = g_106a2b40;
    n->m_70 = n;
    return n;
}
inline void ED_NewWnode(s_NOD *n)
{
    n->m_4 = (c_GAM_wnode *)GALLOC(sizeof(c_GAM_wnode));
    memset(n->m_4, 0, sizeof(c_GAM_wnode));
    n->m_4->Init();
}
inline s_ED_secDat *ED_NewSecDat()
{
    return (s_ED_secDat *)GALLOC(sizeof(s_ED_secDat));
}
inline void ED_ClearSecDat(s_ED_secDat *d)
{
    d->m_0 = 0;
    d->m_4 = 0;
    d->m_8 = 0;
    d->m_c = 0;
}
#define ED_ONE_FACE(d, f) \
    d->f = COM_SPO_AllocCollisionDesignTemplate(3, 1); \
    d->f->m_c++; \
    d->f->m_4[0] = 0; \
    d->f->m_4[1] = 0; \
    d->f->m_4[2] = 0; \
    d->f->m_8[0] = 0; \
    d->f->m_8[1] = 0; \
    d->f->m_8[2] = 0;

inline s_NOD *ED_FindNod(s_NOD *n, s_ED_nodId id)
{
    if (id.m_0 == n->m_50.m_0 && id.m_4 == n->m_50.m_4)
        return n;
    for (unsigned int i = 0; i < n->m_68; i++) {
        if (n->m_6c[i]) {
            s_NOD *r = GAM_TreeFind(n->m_6c[i], id.m_0, id.m_4);
            if (r)
                return r;
        }
    }
    return 0;
}
inline void ED_AddWorldSector(s_NOD *e)
{
    s_ED_slot *slot = g_1022fc70.m_24[g_1022fc70.AddSlot(0)];
    s_NOD *n = BES_NOD_CreateWorldSector();
    slot->m_8 = n;
    BES_NOD_SetParent(n, e);
}

// STUB: GAME 0x10082380 current node kept on the stack instead of esi, logic complete
s_NOD *ED_SCN2_Load_Nod(char *buf, unsigned int *pos, unsigned int end, s_NOD *parent, s_NOD *bes)
{
    s_NOD *e;
    unsigned int refs, subs;
    int first;                                      // children the BES file already gave
    int ver;

    RD(ver, int)
    if (ver != 1)
        COM_message("ED_SCN2_Load_Nod err 1");
    *pos += 4;
    memset(&g_106a2b40, 0, sizeof(g_106a2b40));
    g_106a2b40.m_0 = parent;
    RD(g_106a2b40.m_7c, unsigned int)
    RD(refs, unsigned int)
    RD(subs, unsigned int)
    RD(g_106a2b40.m_98, int)
    RD(g_106a2b40.m_58, unsigned int)
    g_106a2b40.m_58 &= ~6;
    first = 0;
    RD(g_106a2b40.m_5c, float)
    RD(g_106a2b40.m_50, s_ED_nodId)
    {
        unsigned int len = *(unsigned char *)(buf + *pos);
        *pos += 1;
        memcpy(g_106a2b40.m_8, buf + *pos, len);
        *pos += len;
        g_106a2b40.m_8[len] = 0;
    }

    if (g_106a2b40.m_98) {
        char *name = g_1022fc70.m_24[g_106a2b40.m_98]->m_0;
        bes = 0;
        if (name) {
            s_NOD *src = g_1022fc70.FindBES(name);
            if (!src) {
                src = g_1022fc70.LoadBES(g_1022fc70.m_24[g_106a2b40.m_98]->m_0);
                if (!src)
                    COM_message("ED_SCN2_Load_Nod, load bes failed: %s", g_1022fc70.m_24[g_106a2b40.m_98]->m_0);
            }
            COM_INFW_SetText("Creating object: %s", g_106a2b40.m_8);
            e = BES_NOD_Duplicate(src, parent, 0, 1);
            if (parent && parent->m_4)
                e->m_4->SetParent(parent->m_4);
            e->m_58 = g_106a2b40.m_58;
            e->m_5c = g_106a2b40.m_5c;
            e->m_98 = g_106a2b40.m_98;
            strcpy(e->m_8, g_106a2b40.m_8);
            if (subs > 0) {
                first = e->m_68;
                s_NOD **k = (s_NOD **)GALLOC((e->m_68 + subs) * 4);
                memset(k, 0, (e->m_68 + subs) * 4);
                memcpy(k, e->m_6c, e->m_68 * 4);
                GFREE(e->m_6c)
                e->m_6c = k;
                e->m_68 += subs;
            }
            bes = e;
            goto read;
        }
    } else if (g_106a2b40.m_0) {
        switch (g_106a2b40.m_7c) {
        case 0xe:
        case 0xf:
            if (!bes) {
                e = ED_NewNod();
                e->m_68 = subs + refs;
                if (e->m_68 > 0)
                    e->m_6c = (s_NOD **)GALLOC(e->m_68 * 4);
                ED_NewWnode(e);
                {
                    c_GAM_wnode *w = e->m_4;
                    if (w->m_0)
                        w->m_0->Remove(&w->m_64);
                    w->m_0 = 0;
                }
                if (e->m_7c == 0xe) {
                    e->m_80 = GALLOC(sizeof(s_ED_portDat));
                    memset(e->m_80, 0, sizeof(s_ED_portDat));
                    s_ED_portDat *d = (s_ED_portDat *)e->m_80;
                    d->m_1c = 1;
                    d->m_c = 500.0f;
                    ED_ONE_FACE(d, m_20)
                    BES_NOD_CreateWorldSectorPortalNodData(e);
                    BES_NOD_SetParent(e, e->m_0);
                } else {
                    s_ED_occDat *o = (s_ED_occDat *)GALLOC(sizeof(s_ED_occDat));
                    e->m_80 = o;
                    o->m_0 = 0;
                    o->m_4 = 0;
                    o->m_8 = 0;
                    s_ED_occDat *d = (s_ED_occDat *)e->m_80;
                    d->m_4 = 1;
                    ED_ONE_FACE(d, m_8)
                    BES_NOD_CreateWorldSectorOccluderNodData(e);
                    BES_NOD_SetParent(e, e->m_0);
                }
                goto read;
            }
            // fall through
        case 1:
        case 3:
        case 6:
        case 0xd:
        case 0x12:
            e = ED_FindNod(bes, g_106a2b40.m_50);
            if (e) {
                e->m_58 = (e->m_58 ^ g_106a2b40.m_58) & 0x4000000 ^ g_106a2b40.m_58;
                e->m_5c = g_106a2b40.m_5c;
                strcpy(e->m_8, g_106a2b40.m_8);
            } else
                LG(2, "Subentity [ %s ] not found in [ %s ]", g_106a2b40.m_8, bes->m_8);
            goto read;
        default:
            e = 0;
            goto read;
        }
    }

    e = ED_NewNod();
    if (e->m_7c == 0xd) {
        e->m_68 = 0;
        e->m_6c = 0;
    } else if (!parent && (e->m_7c == 0xe || e->m_7c == 0xf)) {
        if (e)
            HeapFree(g_1077774c, 0, e);
        e = 0;
    } else {
        e->m_68 = subs + refs;
        if (e->m_68 > 0)
            e->m_6c = (s_NOD **)GALLOC(e->m_68 * 4);
    }

read:
    while (*pos < end) {
        switch (*(int *)(buf + *pos)) {
        case 1:
            goto done;
        case 2: {
            if (!e)
                goto skip;
            *pos += 8;
            if (!e->m_4) {
                c_GAM_wnode *w = (c_GAM_wnode *)GALLOC(sizeof(c_GAM_wnode));
                e->m_4 = w;
                w->Init(parent ? parent->m_4 : 0);
            }
            RD(e->m_4->m_64, unsigned int)
            RD(e->m_4->m_58, float)
            RD(e->m_4->m_4c, s_V3)
            s_GAM_xform *xf = e->m_4->m_5c;
            RD(xf->m_pos, s_V3)
            RD(*(int *)&xf->m_c, int)
            RD(*(int *)&xf->m_10, int)
            RD(*(int *)&xf->m_14, int)
            RD(*(int *)&xf->m_18, int)
            RD(*(int *)&xf->m_1c, int)
            RD(*(int *)&xf->m_20, int)
            e->m_4->SetScale(xf->m_18);
            switch (e->m_7c) {
            case 0x10: {
                e->m_80 = GALLOC(8);
                *(float *)e->m_80 = 1.0f;
                ((int *)e->m_80)[1] = 0;
                BES_NOD_DUM_Fill_nod_cface(e, 0.1f);
                break;
            }
            case 0x13:
                e->m_80 = GALLOC(4);
                *(int *)e->m_80 = 0;
                BES_NOD_DUM_Fill_nod_cface(e, 0.3f);
                break;
            case 8:
                e->m_80 = BES_CreateEvent(e, 0);
                BES_NOD_DUM_Fill_nod_cface(e, 1.0f);
                break;
            case 6:
                if (!e->m_48)
                    BES_NOD_DUM_Fill_nod_cface(e, 1.0f);
                break;
            case 0xa:
                if (!e->m_48)
                    BES_NOD_DUM_Fill_nod_cface(e, 0.5f);
                e->m_80 = COM_SndSw_Create(e);
                break;
            case 7:
            case 0x11:
                break;
            default:
                if (e->m_7c >= 0x100 && e->m_7c <= 0xffff) {
                    ED_UserDef(e, 1, 0);
                    ED_UserDef(e, 3, 0);
                }
                break;
            }
            break;
        }
        case 3:
            if (!e || e->m_7c != 1)
                goto skip;
            GAM_10081e00((s_SW37_obj *)e->m_80, (const unsigned char *)buf, (int *)pos);
            break;
        case 0xe: {
            if (!e)
                goto skip;
            s_ED_objDat *o = (s_ED_objDat *)e->m_80;
            if (!o)
                goto skip;
            unsigned int n;
            *pos += 8;
            RD(n, unsigned int)
            for (unsigned int i = 0; i < n; i++) {
                s_ED_lm *l = (s_ED_lm *)GALLOC(sizeof(s_ED_lm));
                RD(l->m_0, int)
                RD(l->m_8, s_ED_nodId)
                l->m_10 = o->m_38;
                o->m_38 = l;
            }
            s_NOD *up = e;
            do {
                if (up->m_58 & 0x200)
                    break;
                up = up->m_0;
            } while (up);
            if (up) {
                o = (s_ED_objDat *)e->m_80;
                while (o->m_38) {
                    s_ED_lm *l = o->m_38;
                    o->m_38 = l->m_10;
                    if (l)
                        HeapFree(g_1077774c, 0, l);
                }
            }
            break;
        }
        case 4:
            GAM_LoadLight(e, buf, (int *)pos);
            BES_NOD_LIG_Fill_nod_cface(e);
            break;
        case 0xf:
            GAM_LoadEmits(e->m_80, buf, (int *)pos);
            break;
        case 0x12:
            *pos += 8;
            RD(((int *)e->m_80)[0], int)
            ((int *)e->m_80)[1] = 0;
            break;
        case 0x18: {
            s_ED_blob *o = (s_ED_blob *)e->m_80;
            *pos += 8;
            RD(o->m_0, int)
            int len;
            RD(len, int)
            if (len > 0) {
                o->m_4 = GALLOC(len);
                if (o->m_4)
                    memcpy(o->m_4, buf + *pos, len);
                *pos += len;
            }
            break;
        }
        case 0x17:
            *pos += 8;
            RD(*(int *)e->m_80, int)
            break;
        case 0x19:
            *pos += 8;
            COM_REN_SetBackgroudFogColor(*(unsigned long *)(buf + *pos));
            *pos += 4;
            g_1022fae4 = 1;
            break;
        case 5: {
            s_ED_event *o = (s_ED_event *)e->m_80;
            *pos += 8;
            RD(o->m_0, int)
            RD(o->m_4, int)
            RD(o->m_8, int)
            RD(o->m_10, int)
            RD(o->m_14, float)
            RD(o->m_18, float)
            break;
        }
        case 9: {
            s_ED_sndDat *o = (s_ED_sndDat *)e->m_80;
            *pos += 8;
            RD(o->m_10, int)
            RD(o->m_14, int)
            RD(o->m_8, int)
            RD(o->m_c, int)
            RD(o->m_18, int)
            RD(o->m_1c, int)
            RD(o->m_4, int)
            break;
        }
        case 6:
            e->m_80 = (void *)(int)GAM_ReadWaypoint(buf, pos, e);
            BES_NOD_DUM_Fill_nod_cface(e, 0.25f);
            break;
        case 7: {
            int *o = (int *)e->m_80;
            *pos += 8;
            RD(*o, int)
            break;
        }
        case 8: {
            s_ED_text *o = (s_ED_text *)e->m_80;
            unsigned int len;
            *pos += 8;
            RD(len, unsigned int)
            memcpy(o->m_4, buf + *pos, len);
            *pos += len;
            o->m_4[len] = 0;
            break;
        }
        case 0xa: {
            s_ED_grass *o = (s_ED_grass *)e->m_80;
            *pos += 8;
            RD(o->m_0, int)
            RD(o->m_4, int)
            RD(o->m_8, int)
            RD(o->m_d, char)
            RD(o->m_c, char)
            break;
        }
        case 0x10:
            GAM_ReadRec28((s_GAM_rec28 *)e->m_80, buf, pos);
            break;
        case 0xb:
            if (!e || e->m_7c != 0xd)
                goto skip;
            if (!e->m_80) {
                if (!e->m_4) {
                    ED_NewWnode(e);
                    e->m_4->SetParent(0);
                }
                s_ED_secDat *d = ED_NewSecDat();
                e->m_80 = d;
                ED_ClearSecDat(d);
                ED_ReadSector((s_ED_secDat *)e->m_80, buf, pos);
                BES_NOD_CreateWorldSectorNodData(e);
            } else
                ED_ReadSector((s_ED_secDat *)e->m_80, buf, pos);
            break;
        case 0x11:
            if (e)
                GAM_LoadSectorRec((void **)e->m_80, buf, pos);
            else
                GAM_LoadSectorRec(0, buf, pos);
            break;
        case 0xc:
            if (!e || e->m_7c != 0xe)
                goto skip;
            if (!e->m_80) {
                e->m_80 = GALLOC(sizeof(s_ED_portDat));
                memset(e->m_80, 0, sizeof(s_ED_portDat));
                ED_ReadPortal((s_ED_portDat *)e->m_80, buf, pos);
                BES_NOD_CreateWorldSectorPortalNodData(e);
            } else
                ED_ReadPortal((s_ED_portDat *)e->m_80, buf, pos);
            break;
        case 0xd:
            if (!e || e->m_7c != 0xf)
                goto skip;
            if (!e->m_80) {
                s_ED_occDat *o = (s_ED_occDat *)GALLOC(sizeof(s_ED_occDat));
                e->m_80 = o;
                o->m_0 = 0;
                o->m_4 = 0;
                o->m_8 = 0;
                ED_ReadOccluder((s_ED_occDat *)e->m_80, buf, pos);
                BES_NOD_CreateWorldSectorOccluderNodData(e);
            } else
                ED_ReadOccluder((s_ED_occDat *)e->m_80, buf, pos);
            break;
        case 0x13:
            *pos += 8;
            RD(*(s_ED_helper *)e->m_80, s_ED_helper)
            ((s_ED_helper *)e->m_80)->m_8 = -1;
            break;
        case 0x14:
            *pos += 8;
            RD(e->m_80, void *)
            break;
        case 0x15:
            *pos += 8;
            RD(*(s_ED_nodId *)e->m_80, s_ED_nodId)
            break;
        case 0x16: {
            s_ED_animDat *o = (s_ED_animDat *)e->m_80;
            unsigned int n;
            *pos += 8;
            RD(n, unsigned int)
            if (n != o->m_4)
                *pos += n * 4;
            else
                for (unsigned int i = 0; i < o->m_4; i++) {
                    RD(o->m_8[i], int)
                }
            RD(o->m_10, int)
            break;
        }
        default:
            COM_message("ED_SCN2_Load_Nod, unknown id: %d", *(int *)(buf + *pos));
            LG(0, "ED_SCN2_Load_Nod, unknown id: %d", *(int *)(buf + *pos));
        skip:
            *pos += *(unsigned int *)(buf + *pos + 4);
            break;
        case 0xff:
            *pos += 4;
            goto done;
        }
    }

done:
    if (e && e->m_98)
        g_1022fc70.m_24[e->m_98]->m_8 = e;
    for (unsigned int i = 0; i < refs; i++)
        ED_SCN2_Load_Nod(buf, pos, end, e, bes);
    if (!parent) {
        if (first)
            COM_message("ED_SCN2_Load_Nod() root_nod has subs");
        if (!bes && !subs)
            ED_AddWorldSector(e);
    }
    for (i = 0; i < subs; i++) {
        s_NOD *k = ED_SCN2_Load_Nod(buf, pos, end, e, 0);
        e->m_6c[first + i] = k;
        if (i == 0 && !parent) {
            if (e->m_6c[0]->m_7c != 0xd) {
                // the first child of the root has to be a sector: put one in front
                s_NOD *sub = e->m_6c[0];
                e->m_6c[0] = 0;
                unsigned int n = e->m_68;
                first = 1;
                e->m_68 = 0;
                GFREE(e->m_6c)
                ED_AddWorldSector(e);
                n++;
                s_NOD **p = (s_NOD **)GALLOC(n * 4);
                p[0] = e->m_6c[0];
                p[1] = sub;
                GFREE(e->m_6c)
                e->m_6c = p;
                e->m_68 = n;
            } else if (!e->m_6c[0]->m_80) {
                ED_NewWnode(e->m_6c[0]);
                e->m_6c[0]->m_4->SetParent(0);
                e->m_6c[0]->m_80 = ED_NewSecDat();
                ED_ClearSecDat((s_ED_secDat *)e->m_6c[0]->m_80);
                BES_NOD_CreateWorldSectorNodData(e->m_6c[0]);
            }
        }
    }
    if (e && !e->m_4 && e->m_0 && e->m_7c == 0xd) {
        BES_ReleaseNOD(e);
        e = BES_NOD_CreateWorldSector();
        e->m_70 = e;
        e->m_0 = parent;
        return e;
    }
    return e;
}

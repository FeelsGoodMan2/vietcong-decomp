// logs.dll: joining two portals of a sectored scene.
#include <windows.h>

struct s_NOD;
struct s_BES_Portal;
struct s_SPO_sector;

// what the node of a sector or portal carries
struct s_NODdata {
    s_SPO_sector *m_sector;     // +0x00
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    int _04[31];
    s_NODdata *m_data;          // +0x80

    void RemoveChildFar(s_NOD *c); // 0x10005a60
};

struct s_SPO_ref {
    s_NOD *m_nod;               // +0x00
};

struct s_SPO_design {
    int m_0;                    // +0x00
    s_SPO_ref *m_ref;           // +0x04
};

struct s_SPO_portal {
    s_SPO_sector *m_to;         // +0x00
    s_SPO_design *m_design;     // +0x04
};

struct s_BES_Portal {
    s_SPO_portal *m_portal;     // +0x00
    s_BES_Portal *m_other;      // +0x04
    int m_8;                    // +0x08
    float m_c;                  // +0x0c
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    unsigned char m_18, m_19, m_1a; // +0x18
    int m_flags;                // +0x1c
};

extern s_NOD *g_10240f28;       // the world

void COM_message(char *fmt, ...); // 0x101383a0
void BES_ReleaseNOD(s_NOD *n); // 0x1000cb30
// makes the world side of a portal
s_BES_Portal *LOG_100f9890(s_SPO_design *d, int *flags, float *c, float *f10, float *f14, unsigned char *b18, unsigned char *b19, unsigned char *b1a); // 0x100f9890
int LOG_100fba20(s_BES_Portal *p); // 0x100fba20

static inline void LOG_100fba40(s_BES_Portal *p) // 0x100fba40
{
    s_NOD *n = p->m_portal->m_design->m_ref->m_nod;
    s_NOD *q = n->m_parent;
    q->RemoveChildFar(n);
    BES_ReleaseNOD(n);
}

static inline void LOG_100fba70(s_BES_Portal *a, s_BES_Portal *b) // 0x100fba70
{
    a->m_other = b;
    b->m_other = a;
    s_SPO_sector *s = b->m_portal->m_design->m_ref->m_nod->m_parent->m_data->m_sector;
    a->m_portal->m_to = s;
    b->m_portal->m_to = a->m_portal->m_design->m_ref->m_nod->m_parent->m_data->m_sector;
}

// 1 free, 2 free one of the world, 4 joined, 8 joined with the world, 16 of the world and joined
static inline unsigned int PairType(s_BES_Portal *p)
{
    if (!p)
        return 0;
    if (!p->m_other)
        return p->m_portal->m_design->m_ref->m_nod->m_parent == g_10240f28 ? 2 : 1;
    if (!LOG_100fba20(p))
        return LOG_100fba20(p->m_other) ? 8 : 4;
    return 16;
}

#define WORLD_COPY(p) LOG_100f9890((p)->m_portal->m_design, 0, 0, 0, 0, 0, 0, 0)

// PORTAL w of the world is replaced by a new one made for p, with its properties
#define REPLACE(w, p) \
    flags = (w)->m_flags; \
    c = (w)->m_c; \
    f10 = (w)->m_10; \
    f14 = (w)->m_14; \
    b18 = (w)->m_18; \
    b19 = (w)->m_19; \
    b1a = (w)->m_1a; \
    LOG_100fba40(w); \
    n = LOG_100f9890((p)->m_portal->m_design, &flags, &c, &f10, &f14, &b18, &b19, &b1a);

// STUB: LOGS 0x100fa860 complete logic; inlining budget and tail merging differ in the pair table
void LOG_100fa860(s_BES_Portal *a, s_BES_Portal *b)
{
    s_BES_Portal *n;
    int flags;
    float c, f10, f14;
    unsigned char b18, b19, b1a;
    unsigned int ta = PairType(a);
    unsigned int tb = PairType(b);
    switch ((unsigned short)tb | (unsigned short)((unsigned char)ta << 8)) {
    case 0x000:
        break;
    case 0x001:
        break;
    case 0x002:
        break;
    case 0x004:
        break;
    case 0x008:
        break;
    case 0x010:
        break;
    case 0x100:
        n = WORLD_COPY(a);
        LOG_100fba70(a, n);
        break;
    case 0x101:
        LOG_100fba70(a, b);
        break;
    case 0x102:
        {
            REPLACE(b, a)
            LOG_100fba70(a, n);
        }
        break;
    case 0x104:
        n = WORLD_COPY(b->m_other);
        LOG_100fba70(n, b->m_other);
        LOG_100fba70(a, b);
        break;
    case 0x108:
        LOG_100fba40(b->m_other);
        LOG_100fba70(a, b);
        break;
    case 0x110:
        n = WORLD_COPY(b->m_other);
        LOG_100fba70(n, b->m_other);
        {
            REPLACE(b, a)
            LOG_100fba70(a, n);
        }
        break;
    case 0x200:
        LOG_100fba40(a);
        break;
    case 0x201:
        {
            REPLACE(a, b)
            LOG_100fba70(n, b);
        }
        break;
    case 0x202:
        LOG_100fba40(a);
        LOG_100fba40(b);
        break;
    case 0x204:
        n = WORLD_COPY(b->m_other);
        LOG_100fba70(n, b->m_other);
        {
            REPLACE(a, b)
            LOG_100fba70(n, b);
        }
        break;
    case 0x208:
        LOG_100fba40(b->m_other);
        {
            REPLACE(a, b)
            LOG_100fba70(n, b);
        }
        break;
    case 0x210:
        n = WORLD_COPY(b->m_other);
        LOG_100fba70(n, b->m_other);
        LOG_100fba40(a);
        LOG_100fba40(b);
        break;
    case 0x400:
        n = WORLD_COPY(a->m_other);
        LOG_100fba70(n, a->m_other);
        n = WORLD_COPY(a);
        LOG_100fba70(n, a);
        break;
    case 0x401:
        n = WORLD_COPY(a->m_other);
        LOG_100fba70(n, a->m_other);
        LOG_100fba70(a, b);
        break;
    case 0x402:
        n = WORLD_COPY(a->m_other);
        LOG_100fba70(n, a->m_other);
        {
            REPLACE(b, a)
            LOG_100fba70(a, n);
        }
        break;
    case 0x404:
        if (b != a->m_other) {
            n = WORLD_COPY(a->m_other);
            LOG_100fba70(n, a->m_other);
            n = WORLD_COPY(b->m_other);
            LOG_100fba70(n, b->m_other);
            LOG_100fba70(a, b);
        }
        break;
    case 0x408:
        n = WORLD_COPY(a->m_other);
        LOG_100fba70(n, a->m_other);
        LOG_100fba40(b->m_other);
        LOG_100fba70(a, b);
        break;
    case 0x410:
        n = WORLD_COPY(a->m_other);
        LOG_100fba70(n, a->m_other);
        n = WORLD_COPY(b->m_other);
        LOG_100fba70(n, b->m_other);
        {
            REPLACE(b, a)
            LOG_100fba70(a, n);
        }
        break;
    case 0x800:
        {
            REPLACE(a->m_other, a)
            LOG_100fba70(n, a);
        }
        break;
    case 0x801:
        LOG_100fba40(a->m_other);
        LOG_100fba70(a, b);
        break;
    case 0x802:
        LOG_100fba40(a->m_other);
        {
            REPLACE(b, a)
            LOG_100fba70(a, n);
        }
        break;
    case 0x804:
        LOG_100fba40(a->m_other);
        n = WORLD_COPY(b->m_other);
        LOG_100fba70(n, b->m_other);
        LOG_100fba70(a, b);
        break;
    case 0x808:
        LOG_100fba40(a->m_other);
        LOG_100fba40(b->m_other);
        LOG_100fba70(a, b);
        break;
    case 0x810:
        if (a->m_other != b) {
            LOG_100fba40(a->m_other);
            n = WORLD_COPY(b->m_other);
            LOG_100fba70(n, b->m_other);
        }
        {
            REPLACE(b, a)
            LOG_100fba70(a, n);
        }
        break;
    case 0x1000:
        n = WORLD_COPY(a->m_other);
        LOG_100fba70(n, a->m_other);
        LOG_100fba40(a);
        break;
    case 0x1001:
        n = WORLD_COPY(a->m_other);
        LOG_100fba70(n, a->m_other);
        {
            REPLACE(a, b)
            LOG_100fba70(n, b);
        }
        break;
    case 0x1002:
        n = WORLD_COPY(a->m_other);
        LOG_100fba70(n, a->m_other);
        LOG_100fba40(a);
        LOG_100fba40(b);
        break;
    case 0x1004:
        n = WORLD_COPY(a->m_other);
        LOG_100fba70(n, a->m_other);
        n = WORLD_COPY(b->m_other);
        LOG_100fba70(n, b->m_other);
        {
            REPLACE(a, b)
            LOG_100fba70(n, b);
        }
        break;
    case 0x1008:
        if (a->m_other != b) {
            n = WORLD_COPY(a->m_other);
            LOG_100fba70(n, a->m_other);
            LOG_100fba40(b->m_other);
        }
        {
            REPLACE(a, b)
            LOG_100fba70(n, b);
        }
        break;
    case 0x1010:
        n = WORLD_COPY(a->m_other);
        LOG_100fba70(n, a->m_other);
        n = WORLD_COPY(b->m_other);
        LOG_100fba70(n, b->m_other);
        LOG_100fba40(a);
        LOG_100fba40(b);
        break;
    default:
        COM_message("Excelent! How have you done it! I can't believe that! ---> ERROR: unknown portal pair type. Sectored scene inconsistency detected!");
    }
}

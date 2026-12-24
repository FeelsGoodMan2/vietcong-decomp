// Editor scene file: write one node, its type specific record and then its children.
#include <stdio.h>

struct s_ED_sub { int _00[0x17]; void *m_5c; };
struct s_ED_data {
    int m_0, m_4, m_8;
    int _0c[5];
    unsigned int m_20;              // +0x20
    s_ED_sub *m_24;                 // +0x24
};
struct s_ED_nod {
    int _00[0x16];
    unsigned int m_58;              // +0x58
    int _5c[3];
    unsigned int m_68;              // +0x68
    s_ED_nod **m_6c;                // +0x6c
    int _70[3];
    unsigned int m_7c;              // +0x7c
    s_ED_data *m_80;                // +0x80
};

int ED_WriteBase(FILE *f, s_ED_nod *n);             // 0x1008e850
int ED_WriteWp(FILE *f, s_ED_nod *n);               // 0x1008e8f0
int ED_WriteStr(FILE *f, s_ED_nod *n);              // 0x1008eb10
int ED_WriteSnd(FILE *f, s_ED_nod *n);              // 0x1008ec80
int ED_SaveItem12(FILE *f, s_ED_nod *e);            // 0x1008ee20
int ED_SaveItemVal(FILE *f, s_ED_nod *e);           // 0x1008ef00
int ED_SaveItem8(FILE *f, s_ED_nod *e);             // 0x1008efd0
int ED_SaveItem4(FILE *f, s_ED_nod *e);             // 0x1008f0b0
int ED_SaveItemBase(FILE *f, s_ED_nod *e);          // 0x1008f190
int GAM_1008f250(FILE *f, s_ED_nod *n);             // 0x1008f250

#define WRITEBASE \
    ver = 1; \
    if (fwrite(&ver, 1, 2, f) < 2) \
        return 0; \
    if (!ED_WriteBase(f, n)) \
        return 0;
#define WRITEDATA(p, len) \
    if (fwrite(p, 1, len, f) < len) \
        return 0;

// STUB: GAME 0x1008f250 original keeps the constant 1 in ebp
int GAM_1008f250(FILE *f, s_ED_nod *n)
{
    int ver;
    switch (n->m_7c) {
    case 0: {
        WRITEBASE
        break;
    }
    case 1: {
        if (!n->m_80)
            return 0;
        WRITEBASE
        break;
    }
    case 3:
    case 4:
        break;
    case 6: {
        WRITEBASE
        break;
    }
    case 7: {
        if (!n->m_80)
            return 0;
        WRITEBASE
        WRITEDATA(n->m_80, 0x44)
        s_ED_data *d = n->m_80;
        if (0 != (d->m_20 & 0x80))
            break;
        WRITEDATA(d->m_24->m_5c, 0x24)
        break;
    }
    case 8: {
        if (!n->m_80)
            return 0;
        WRITEBASE
        WRITEDATA(n->m_80, 0x24)
        break;
    }
    case 9:
        if (!ED_WriteWp(f, n))
            return 0;
        break;
    case 10: {
        if (!n->m_80)
            return 0;
        WRITEBASE
        WRITEDATA(n->m_80, 0x44)
        break;
    }
    case 11:
    case 12:
        break;
    case 13: {
        if (!n->m_80)
            return 0;
        WRITEBASE
        s_ED_data *d = n->m_80;
        WRITEDATA(&d->m_8, 4)
        WRITEDATA(&d->m_4, 4)
        break;
    }
    case 14:
        if (!ED_WriteSnd(f, n))
            return 0;
        break;
    case 15: {
        if (!n->m_80)
            return 0;
        WRITEBASE
        WRITEDATA(&n->m_80->m_4, 4)
        break;
    }
    case 16:
        if (!ED_WriteStr(f, n))
            return 0;
        break;
    case 0x13:
        if (!ED_SaveItem4(f, n))
            return 0;
        break;
    case 0x101: {
        if (!n->m_80)
            return 0;
        WRITEBASE
        WRITEDATA(n->m_80, 0x44)
        break;
    }
    case 0x102: {
        if (!n->m_80)
            return 0;
        WRITEBASE
        WRITEDATA(n->m_80, 0x30)
        break;
    }
    case 0x103:
        if (!ED_SaveItem12(f, n))
            return 0;
        break;
    case 0x104:
        if (!ED_SaveItemVal(f, n))
            return 0;
        break;
    case 0x105:
        if (!ED_SaveItem8(f, n))
            return 0;
        break;
    case 0x106:
        if (!ED_SaveItemBase(f, n))
            return 0;
        break;
    default:
        return 0;
    }
    for (unsigned int i = 0; i < n->m_68; i++) {
        s_ED_nod *c = n->m_6c[i];
        if (!(8 & c->m_58))
            if (!GAM_1008f250(f, c))
                return 0;
    }
    return 1;
}

// Editor scene file: read one node, its type specific record and then its children (reader for 0x1008f250).
#include <stdio.h>

struct s_ED_nod;
struct s_ED_data {
    s_ED_nod *m_0;
    int m_4, m_8;
    int _0c[4];
    s_ED_nod *m_1c;
};
struct s_ED_nod {
    int _00[0x1a];
    unsigned int m_68;              // +0x68
    s_ED_nod **m_6c;                // +0x6c
    int _70[3];
    unsigned int m_7c;              // +0x7c
    s_ED_data *m_80;                // +0x80
};

int GAM_LoadRec(FILE *f, s_ED_nod *n);              // 0x1008fe20
int ED_ReadCol(FILE *f, s_ED_nod *n);               // 0x1008feb0
int ED_ReadWp(FILE *f, s_ED_nod *n);                // 0x1008fff0
int ED_ReadStr(FILE *f, s_ED_nod *n);               // 0x10090160
int ED_ReadSnd(FILE *f, s_ED_nod *n);               // 0x10090360
int ED_ReadScrA(FILE *f, s_ED_nod *s);              // 0x100904e0
int ED_ReadScrB(FILE *f, s_ED_nod *s);              // 0x100905c0
int ED_ReadScrC(FILE *f, s_ED_nod *s);              // 0x100906b0
int ED_ReadScrD(FILE *f, s_ED_nod *s);              // 0x10090780
int ED_ReadScrE(FILE *f, s_ED_nod *s);              // 0x10090860
int GAM_10090940(FILE *f, s_ED_nod *n);             // 0x10090940

#define READ(p, len) \
    if (fread(p, 1, len, f) < len) \
        return 0;
#define READBASE \
    READ(&ver, 2) \
    if ((unsigned short)ver != 1) \
        return 0; \
    if (!GAM_LoadRec(f, n)) \
        return 0;

// STUB: GAME 0x10090940 tail merging of the version check differs
int GAM_10090940(FILE *f, s_ED_nod *n)
{
    int ver;
    switch (n->m_7c) {
    case 0: {
        READBASE
        break;
    }
    case 1: {
        if (!n->m_80)
            return 0;
        READBASE
        break;
    }
    case 3:
    case 4:
        break;
    case 6: {
        READBASE
        break;
    }
    case 7:
        if (!ED_ReadCol(f, n))
            return 0;
        break;
    case 8: {
        if (!n->m_80)
            return 0;
        READBASE
        READ(n->m_80, 0x24)
        n->m_80->m_1c = n;
        break;
    }
    case 9:
        if (!ED_ReadWp(f, n))
            return 0;
        break;
    case 10: {
        if (!n->m_80)
            return 0;
        READBASE
        READ(n->m_80, 0x44)
        n->m_80->m_0 = n;
        break;
    }
    case 11:
    case 12:
        break;
    case 13: {
        if (!n->m_80)
            return 0;
        READBASE
        s_ED_data *d = n->m_80;
        READ(&d->m_8, 4)
        READ(&d->m_4, 4)
        break;
    }
    case 14:
        if (!ED_ReadSnd(f, n))
            return 0;
        break;
    case 15:
        if (!ED_ReadScrA(f, n))
            return 0;
        break;
    case 16:
        if (!ED_ReadStr(f, n))
            return 0;
        break;
    case 0x13:
        if (!ED_ReadScrE(f, n))
            return 0;
        break;
    case 0x101: {
        if (!n->m_80)
            return 0;
        READBASE
        READ(n->m_80, 0x44)
        break;
    }
    case 0x102: {
        if (!n->m_80)
            return 0;
        READBASE
        READ(n->m_80, 0x30)
        break;
    }
    case 0x103:
        if (!ED_ReadScrB(f, n))
            return 0;
        break;
    case 0x104:
        if (!ED_ReadScrC(f, n))
            return 0;
        break;
    case 0x105:
        if (!ED_ReadScrD(f, n))
            return 0;
        break;
    case 0x106: {
        READBASE
        break;
    }
    default:
        return 0;
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        if (!GAM_10090940(f, n->m_6c[i]))
            return 0;
    return 1;
}

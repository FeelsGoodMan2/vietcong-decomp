// Editor scene files: writing and reading of node records, node release and re-parenting.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_Matrix { public: float m[4][4]; };
class c_POS;
class c_PHS_do {
public:
    int _00[5];
    int m_14;
    c_PHS_do *m_18;
};
class c_COM_BURN_obj;
class c_SPO_Walker;
struct I3D_obj;
struct s_ED_nod;
struct c_PHS_dynamo { int _00[0x57]; };
class c_COM_WP {
public:
    int _00[3];
    float m_c;
    int _10;
    s_ED_nod *m_14;
    short m_18;
    short _1a[3];
    short m_20[1];
};
__declspec(dllimport) c_COM_WP *COM_WP_Get(short i);
__declspec(dllimport) void PHS_SetObjectParent(c_PHS_do *o, c_PHS_do *p);
__declspec(dllimport) c_PHS_do *PHS_GetObjectParent(c_PHS_do *o);
__declspec(dllimport) int PHS_GetObjectChildren(c_PHS_do *o, c_PHS_do **l, unsigned long *n);
__declspec(dllimport) void PHS_GetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void PHS_SetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void PHS_DO_Release(c_PHS_do *o, int a);
__declspec(dllimport) void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m);
__declspec(dllimport) void BES_ReleaseObject(I3D_obj *o);
__declspec(dllimport) void COM_BURNOBJ_Release(c_COM_BURN_obj *o);
__declspec(dllimport) void SPO_WALKER_Release(c_SPO_Walker *w);

extern HANDLE g_1077774c;

struct s_ED_tnodeR {
    void Remove(s_ED_tnodeR **child);               // 0x10042730

    s_ED_tnodeR *m_00;
    unsigned int m_04;
    s_ED_tnodeR ***m_08;
    unsigned char _0c[0x50];
    void *m_5c;
    int m_60;
    s_ED_tnodeR *m_64;
    void *m_68;
};
inline void s_ED_tnodeR::Remove(s_ED_tnodeR **child)
{
    if (child) {
        unsigned int i;
        for (i = 0; i < m_04; i++)
            if (m_08[i] == child)
                break;
        m_04--;
        m_08[i] = m_08[m_04];
    }
    if (--m_60 == 0) {
        if (m_00)
            m_00->Remove(&m_64);
        if (m_08) {
            HeapFree(g_1077774c, 0, m_08);
            m_08 = NULL;
        }
        if (m_68) {
            HeapFree(g_1077774c, 0, m_68);
            m_68 = NULL;
        }
        if (m_5c) {
            HeapFree(g_1077774c, 0, m_5c);
            m_5c = NULL;
        }
        if (this)
            HeapFree(g_1077774c, 0, this);
    }
}

class c_ED_pos {
public:
    c_Matrix *GetWorld(c_Matrix *m);                // 0x10032ee0
    void Unlink()
    {
        if (m_0)
            m_0->Remove(&m_64);
        m_0 = 0;
    }
    s_ED_tnodeR *m_0;
    int _04[0x16];
    void *m_5c;
    int m_60;
    union { int m_flags; s_ED_tnodeR *m_64; };
};
struct s_ED_walk { int _00[4]; s_ED_walk *m_10; };
struct s_ED_link { int _00; s_ED_link *m_4; };
struct s_ED_vis { int _00[7]; };
struct s_ED_sect { int _00; unsigned int m_4; int _08; I3D_obj **m_c; };
struct s_ED_objD {
    int _00[5];
    int m_14;
    s_ED_sect *m_18;
    int _1c[3];
    s_ED_vis *m_28;
    int _2c[3];
    s_ED_walk *m_38;
    s_ED_link *m_3c;
    int _40;
    c_SPO_Walker *m_44;
};
struct s_ED_strD { float m_0; char *m_4; int _08; float m_c; float m_10; float m_14; char m_18, m_19, m_1a, m_1b; float m_1c; };
struct s_ED_colD {
    int _00[8];
    int m_20;
    c_ED_pos *m_24;
    int _28[6];
    int m_40;
};
struct s_ED_nod {
    s_ED_nod *m_0;
    c_ED_pos *m_4;
    char m_name[0x54];
    float m_5c;
    int _60[4];
    s_ED_nod *m_70;
    int _74[2];
    int m_7c;
    union { void *m_80; short m_wp; };
    int _84;
    int *m_88;
    c_PHS_do *m_8c;
    c_COM_BURN_obj *m_90;
};
struct I3D_obj { int _00[2]; s_ED_nod *m_8; };

unsigned int ED_fread(void *p, unsigned int size, unsigned int n, FILE *f); // 0x101d5d3f
unsigned int ED_fwrite(const void *p, unsigned int size, unsigned int n, FILE *f); // 0x101d6b24

// FUNCTION: GAME 0x1008bda0
void ED_ReleaseNodObj(s_ED_nod *n)
{
    if (n->m_7c == 1) {
        s_ED_objD *o = (s_ED_objD *)n->m_80;
        if (o->m_14 == 1) {
            s_ED_sect *s = o->m_18;
            for (unsigned int i = 1; i < s->m_4; i++) {
                s_ED_nod *c = s->m_c[i]->m_8;
                BES_ReleaseObject(s->m_c[i]);
                c->m_80 = 0;
            }
        }
        BES_ReleaseObject((I3D_obj *)n->m_80);
        n->m_80 = 0;
        if (n->m_90) {
            COM_BURNOBJ_Release(n->m_90);
            n->m_90 = 0;
        }
        if (n->m_8c) {
            PHS_DO_Release(n->m_8c, 0);
            n->m_8c = 0;
        }
    }
}

// FUNCTION: GAME 0x1008c0e0
void ED_UnlinkNod(s_ED_nod *n)
{
    if (n->m_4->m_0) {
        c_Matrix t;
        c_Matrix m = *n->m_4->GetWorld(&t);
        n->m_4->Unlink();
        BES_POS_FillMoveFromMatrix((c_POS *)n->m_4, &m);
    }
    if (n->m_70)
        PHS_SetObjectParent(n->m_70->m_8c, 0);
}

struct s_ED_hobj { int _00[2]; s_ED_nod *m_8; };
struct s_ED_hent { int m_0; s_ED_nod *m_4; };
extern s_ED_hobj **g_1022fc94;
extern s_ED_hent *g_1022fc9c;
extern unsigned int g_1022fca0;
struct s_ED_box { int _00[4]; float m_min, m_max; };
struct s_ED_v4 { float m[4]; };
void ED_NodBox(s_ED_nod *n, s_ED_box *b);           // 0x1008d120
int ED_NodLines(s_ED_nod *n, s_ED_box *b, int a, s_ED_v4 *out, int max, int c); // 0x1008d5f0

// FUNCTION: GAME 0x1008d010
int ED_ContourLines(int a, s_ED_v4 *out, int max, int c)
{
    int num = 0;
    s_ED_box b;
    b.m_min = 1e20f;
    b.m_max = -1e20f;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        if (g_1022fc9c[i].m_4)
            ED_NodBox(g_1022fc9c[i].m_4, &b);
        else if (g_1022fc9c[i].m_0)
            ED_NodBox(g_1022fc94[g_1022fc9c[i].m_0]->m_8, &b);
    }
    for (unsigned int j = 0; j < g_1022fca0; j++) {
        if (g_1022fc9c[j].m_4)
            num += ED_NodLines(g_1022fc9c[j].m_4, &b, a, &out[num], max - num, c);
        else if (g_1022fc9c[j].m_0) {
            s_ED_hobj *h = g_1022fc94[g_1022fc9c[j].m_0];
            num += ED_NodLines(h->m_8, &b, a, &out[num], max - num, c);
        }
    }
    return num;
}

// FUNCTION: GAME 0x1008e850
int ED_WriteBase(FILE *f, s_ED_nod *n)
{
    unsigned int len = strlen(n->m_name) + 1;
    if (ED_fwrite(&len, 1, 4, f) < 4)
        return 0;
    if (len > ED_fwrite(n->m_name, 1, len, f))
        return 0;
    if (n->m_4) {
        void *t = n->m_4->m_5c;
        if (ED_fwrite(t, 1, 0x24, f) < 0x24)
            return 0;
    }
    if (ED_fwrite(&n->m_5c, 1, 4, f) < 4)
        return 0;
    return 1;
}

extern s_ED_nod *g_1054eff0[];
extern short g_104f59ac;

inline int ED_InSel(s_ED_nod *n)
{
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        s_ED_nod *t = g_1022fc9c[i].m_4 ? g_1022fc9c[i].m_4 : g_1022fc94[g_1022fc9c[i].m_0]->m_8;
        s_ED_nod *p = n;
        do {
            if (p == t)
                return 1;
            p = p->m_0;
        } while (p);
    }
    return 0;
}

// FUNCTION: GAME 0x1008e8f0
int ED_WriteWp(FILE *f, s_ED_nod *n)
{
    unsigned short ver = 1;
    if (ED_fwrite(&ver, 1, 2, f) < 2)
        return 0;
    if (!ED_WriteBase(f, n))
        return 0;
    c_COM_WP *wp = COM_WP_Get(n->m_wp);
    if (ED_fwrite(&wp->m_c, 1, 4, f) < 4)
        return 0;
    short cnt = 0;
    short list[6];
    for (unsigned short i = 0; i < wp->m_18; i++) {
        s_ED_nod *nd = COM_WP_Get(wp->m_20[i])->m_14;
        if (ED_InSel(nd)) {
            for (ver = 0; ver < g_104f59ac; ver++)
                if (g_1054eff0[ver] == nd)
                    break;
            if (ver != g_104f59ac)
                list[cnt++] = ver;
        }
    }
    if (ED_fwrite(&cnt, 1, 2, f) < 2)
        return 0;
    return ED_fwrite(list, 1, cnt * 2, f) >= cnt * 2;
}

// FUNCTION: GAME 0x1008eb10
int ED_WriteStr(FILE *f, s_ED_nod *n)
{
    if (!n->m_80)
        return 0;
    unsigned short ver = 2;
    if (ED_fwrite(&ver, 1, 2, f) < 2)
        return 0;
    if (!ED_WriteBase(f, n))
        return 0;
    s_ED_strD *d = (s_ED_strD *)n->m_80;
    if (ED_fwrite(d, 1, 4, f) < 4)
        return 0;
    if (d->m_4) {
        ver = strlen(d->m_4) + 1;
        if (ED_fwrite(&ver, 1, 2, f) < 2)
            return 0;
        if (ver > ED_fwrite(d->m_4, 1, ver, f))
            return 0;
    } else {
        ver = 0;
        if (ED_fwrite(&ver, 1, 2, f) < 2)
            return 0;
    }
    return 1;
}

// FUNCTION: GAME 0x1008ec80
int ED_WriteSnd(FILE *f, s_ED_nod *n)
{
    if (!n->m_80)
        return 0;
    unsigned short ver = 1;
    if (ED_fwrite(&ver, 1, 2, f) < 2)
        return 0;
    if (!ED_WriteBase(f, n))
        return 0;
    s_ED_strD *d = (s_ED_strD *)n->m_80;
    if (ED_fwrite(&d->m_c, 1, 4, f) < 4)
        return 0;
    if (ED_fwrite(&d->m_10, 1, 4, f) < 4)
        return 0;
    if (ED_fwrite(&d->m_14, 1, 4, f) < 4)
        return 0;
    if (ED_fwrite(&d->m_18, 1, 1, f) < 1)
        return 0;
    if (ED_fwrite(&d->m_19, 1, 1, f) < 1)
        return 0;
    if (ED_fwrite(&d->m_1a, 1, 1, f) < 1)
        return 0;
    return ED_fwrite(&d->m_1c, 1, 4, f) >= 4;
}

static inline int ED_ReadBase(FILE *f, s_ED_nod *n)
{
    unsigned int len;
    if (ED_fread(&len, 1, 4, f) < 4)
        return 0;
    if (len > ED_fread(n->m_name, 1, len, f))
        return 0;
    if (n->m_4) {
        void *t = n->m_4->m_5c;
        if (ED_fread(t, 1, 0x24, f) < 0x24)
            return 0;
        n->m_4->m_flags |= 4;
    }
    if (ED_fread(&n->m_5c, 1, 4, f) < 4)
        return 0;
    return 1;
}


// STUB: GAME 0x1008feb0 flag test goes through a masked register copy
int ED_ReadCol(FILE *f, s_ED_nod *n)
{
    unsigned short ver;
    if (!n->m_80)
        return 0;
    if (ED_fread(&ver, 1, 2, f) < 2)
        return 0;
    switch (ver) {
    case 1:
        break;
    default:
        return 0;
    }
    if (!ED_ReadBase(f, n))
        return 0;
    s_ED_colD *d = (s_ED_colD *)n->m_80;
    int k = d->m_40;
    c_ED_pos *p = d->m_24;
    if (ED_fread(d, 1, 0x44, f) < 0x44)
        return 0;
    int fl = d->m_20;
    d->m_40 = k;
    d->m_24 = p;
    if (!(fl & 0x80)) {
        void *t = p->m_5c;
        if (ED_fread(t, 1, 0x24, f) < 0x24)
            return 0;
        n->m_4->m_flags |= 4;
    }
    return 1;
}

extern short g_1054dac8[];

// FUNCTION: GAME 0x1008fff0
int ED_ReadWp(FILE *f, s_ED_nod *n)
{
    unsigned short ver;
    if (ED_fread(&ver, 1, 2, f) < 2)
        return 0;
    switch (ver) {
    case 1:
        break;
    default:
        return 0;
    }
    if (!ED_ReadBase(f, n))
        return 0;
    c_COM_WP *wp = COM_WP_Get(n->m_wp);
    if (ED_fread(&wp->m_c, 1, 4, f) < 4)
        return 0;
    if (ED_fread(&wp->m_18, 1, 2, f) < 2)
        return 0;
    if ((unsigned int)(wp->m_18 * 2) > ED_fread(wp->m_20, 1, wp->m_18 * 2, f))
        return 0;
    for (ver = 0; ver < wp->m_18; ver++)
        wp->m_20[ver] = g_1054dac8[wp->m_20[ver]];
    return 1;
}

// FUNCTION: GAME 0x10090160
int ED_ReadStr(FILE *f, s_ED_nod *n)
{
    unsigned short ver;
    s_ED_strD *d = (s_ED_strD *)n->m_80;
    if (!d)
        return 0;
    if (ED_fread(&ver, 1, 2, f) < 2)
        return 0;
    switch (ver) {
    case 2:
        if (!ED_ReadBase(f, n))
            return 0;
        if (ED_fread(d, 1, 4, f) < 4)
            return 0;
        if (ED_fread(&ver, 1, 2, f) < 2)
            return 0;
        if (ver > 0) {
            d->m_4 = (char *)HeapAlloc(g_1077774c, 0, ver);
            if (!d->m_4)
                return 0;
            if (ver > ED_fread(d->m_4, 1, ver, f))
                return 0;
        } else
            d->m_4 = 0;
        break;
    case 1:
        if (!ED_ReadBase(f, n))
            return 0;
        if (ED_fread(d, 1, 4, f) < 4)
            return 0;
        d->m_4 = 0;
        break;
    default:
        return 0;
    }
    return 1;
}

// FUNCTION: GAME 0x10090360
int ED_ReadSnd(FILE *f, s_ED_nod *n)
{
    unsigned short ver;
    if (!n->m_80)
        return 0;
    if (ED_fread(&ver, 1, 2, f) < 2)
        return 0;
    switch (ver) {
    case 1:
        break;
    default:
        return 0;
    }
    if (!ED_ReadBase(f, n))
        return 0;
    s_ED_strD *d = (s_ED_strD *)n->m_80;
    if (ED_fread(&d->m_c, 1, 4, f) < 4)
        return 0;
    if (ED_fread(&d->m_10, 1, 4, f) < 4)
        return 0;
    if (ED_fread(&d->m_14, 1, 4, f) < 4)
        return 0;
    if (ED_fread(&d->m_18, 1, 1, f) < 1)
        return 0;
    if (ED_fread(&d->m_19, 1, 1, f) < 1)
        return 0;
    if (ED_fread(&d->m_1a, 1, 1, f) < 1)
        return 0;
    return ED_fread(&d->m_1c, 1, 4, f) >= 4;
}

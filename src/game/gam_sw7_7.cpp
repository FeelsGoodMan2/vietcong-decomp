// Swarm 7, part 7: editor commands, sound area loading, node copying, sector light, sphere queries.
#include <windows.h>
#include <string.h>

extern HANDLE g_1077774c;
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);

struct s_ED_cmd7 { int m_size; s_ED_cmd7 *m_next; s_ED_cmd7 *m_prev; int m_type; int m_time; int m_14; char m_18[4]; };
extern s_ED_cmd7 *g_1054ef00;
extern s_ED_cmd7 *g_1054eef8;
extern s_ED_cmd7 *g_1054eefc;
extern int g_1025324c;
extern unsigned int g_1054eee8;
inline void ED_CmdFreeList(s_ED_cmd7 *p)
{
    do {
        s_ED_cmd7 *n = p->m_next;
        if (p)
            HeapFree(g_1077774c, 0, p);
        p = n;
    } while (p);
}
inline void ED_CmdAdd(s_ED_cmd7 *c)
{
    if (g_1054ef00) {
        ED_CmdFreeList(g_1054ef00);
        g_1054ef00 = NULL;
    }
    c->m_time = g_1025324c;
    if (g_1054eef8) {
        g_1054eefc->m_next = c;
        c->m_prev = g_1054eefc;
        c->m_next = NULL;
        g_1054eefc = c;
    } else {
        g_1054eefc = c;
        g_1054eef8 = c;
        c->m_next = NULL;
        c->m_prev = NULL;
    }
    g_1054eee8 |= 3;
}

struct s_ED_flags7 { int _0[8]; unsigned int m_20; };
struct s_ED_ent7 { void **m_0; int _4[30]; int m_7c; s_ED_flags7 *m_80; };
struct s_ED_slot7 { char *m_0; int _4; s_ED_ent7 *m_8; };
struct s_ED_sel7 { int m_0; int m_4; };
extern s_ED_slot7 **g_1022fc94;
extern unsigned int g_1022fc98;
extern s_ED_sel7 *g_1022fc9c;
extern unsigned int g_1022fca0;
class c_ED_list7 {
public:
    int _0[9];
    s_ED_slot7 **m_24;
    unsigned int m_28;
    s_ED_sel7 *m_2c;
    unsigned int m_30;
    void SelSet(unsigned int f)
    {
        for (unsigned int i = 0; i < m_30; i++)
            m_24[m_2c[i].m_0]->m_8->m_80->m_20 |= f;
    }
    void SelClr(unsigned int f)
    {
        for (unsigned int i = 0; i < m_30; i++)
            m_24[m_2c[i].m_0]->m_8->m_80->m_20 &= ~f;
    }
    void ChangeBES_File(unsigned int id, char *name, int noLm, int keepName); // 0x1004a390
};
extern c_ED_list7 g_1022fc70;

// STUB: GAME 0x100748c0 register allocation (zero in ebx, 0x10 not shared between loops in the original)
void ED_CmdSelFlags(int a, int b, int c)
{
    s_ED_cmd7 *r = (s_ED_cmd7 *)HeapAlloc(g_1077774c, 0, 0x18);
    r->m_type = 0x41;
    r->m_size = 0x18;
    r->m_14 = 0;
    if (a == 1)
        r->m_14 = 1;
    else if (a == 0)
        r->m_14 = 8;
    if (b == 1)
        r->m_14 |= 2;
    else if (b == 0)
        r->m_14 |= 0x10;
    if (c == 1)
        r->m_14 |= 4;
    else if (c == 0)
        r->m_14 |= 0x20;
    ED_CmdAdd(r);
    if (r->m_14 & 1)
        g_1022fc70.SelSet(0x10);
    else if (r->m_14 & 8)
        g_1022fc70.SelClr(0x10);
    if (r->m_14 & 2)
        g_1022fc70.SelSet(0x20);
    else if (r->m_14 & 0x10)
        g_1022fc70.SelClr(0x20);
    if (r->m_14 & 4)
        g_1022fc70.SelSet(0x40);
    else if (r->m_14 & 0x20)
        g_1022fc70.SelClr(0x40);
}

// FUNCTION: GAME 0x10087200
void ED_CmdChangeAll(char *file, int keep)
{
    char *names[0x400];
    unsigned int n = 0;
    unsigned int i, j;
    for (i = 0; i < g_1022fca0; i++) {
        if (!g_1022fc9c[i].m_4 && !g_1022fc94[g_1022fc9c[i].m_0]->m_8->m_7c) {
            for (j = 0; j < n; j++)
                if (COM_TXT_strings_same(names[j], g_1022fc94[g_1022fc9c[i].m_0]->m_0))
                    break;
            if (j == n) {
                int l = strlen(g_1022fc94[g_1022fc9c[i].m_0]->m_0) + 1;
                names[j] = (char *)HeapAlloc(g_1077774c, 0, l);
                memcpy(names[j], g_1022fc94[g_1022fc9c[i].m_0]->m_0, l);
                n++;
            }
        }
    }
    for (i = 1; i < g_1022fc98; i++) {
        if (g_1022fc94[i]) {
            char *s = g_1022fc94[i]->m_0;
            if (s) {
                for (j = 0; j < n; j++) {
                    if (COM_TXT_strings_same(s, names[j])) {
                        int l = strlen(g_1022fc94[i]->m_0);
                        int sz = l + 0x1c;
                        s_ED_cmd7 *c = (s_ED_cmd7 *)HeapAlloc(g_1077774c, 0, sz);
                        c->m_size = sz;
                        c->m_type = 0x6c;
                        c->m_14 = i;
                        memcpy(c->m_18, g_1022fc94[i]->m_0, l + 1);
                        ED_CmdAdd(c);
                        g_1022fc70.ChangeBES_File(i, file, 1, keep);
                        break;
                    }
                }
            }
        }
    }
}

struct s_COM_sarea { int m_0; char m_4[0x20]; float m_24; float m_28; float m_2c; float m_30; };
__declspec(dllimport) s_COM_sarea *COM_SAREA_Get(unsigned long i);
inline void ED_Rd(void *d, char *buf, int *pos, int n)
{
    memcpy(d, buf + *pos, n);
    *pos += n;
}
inline unsigned int ED_RdInt(char *buf, int *pos)
{
    unsigned int v = *(unsigned int *)(buf + *pos);
    *pos += 4;
    return v;
}

// STUB: GAME 0x1008b780 temporary register rotation in the field reads
void ED_SAREA_Load(char *buf, int *pos)
{
    unsigned int i;
    unsigned int n;
    s_COM_sarea *s;
    for (i = 1; i < 0x40; i++)
        COM_SAREA_Get(i)->m_4[0] = 0;
    int ver = ED_RdInt(buf, pos);
    switch (ver) {
    default:
        COM_message("ED_SAREA_Load, unknown version: %d", ver);
        return;
    case 2:
        i = ED_RdInt(buf, pos);
        while (i != -1) {
            if (i >= 0x40) {
                COM_message("ED_SAREA_Load: index out of range: %d [ %d ]", i, 0x40);
                i = 0;
            }
            s = COM_SAREA_Get(i);
            n = *(int *)(buf + *pos);
            *pos += 4;
            ED_Rd(s->m_4, buf, pos, n);
            s->m_4[n] = 0;
            *(int *)&s->m_24 = *(int *)(buf + *pos);
            *pos += 4;
            *(int *)&s->m_28 = *(int *)(buf + *pos);
            *pos += 4;
            *(int *)&s->m_2c = *(int *)(buf + *pos);
            *pos += 4;
            *(int *)&s->m_0 = *(int *)(buf + *pos);
            *pos += 4;
            *(int *)&s->m_30 = *(int *)(buf + *pos);
            *pos += 4;
            i = ED_RdInt(buf, pos);
        }
        COM_SAREA_Get(0)->m_4[0] = 0;
        break;
    case 1:
        i = ED_RdInt(buf, pos);
        while (i != -1) {
            if (i >= 0x40) {
                COM_message("ED_SAREA_Load: index out of range: %d [ %d ]", i, 0x40);
                i = 0;
            }
            s = COM_SAREA_Get(i);
            n = *(int *)(buf + *pos);
            *pos += 4;
            ED_Rd(s->m_4, buf, pos, n);
            s->m_4[n] = 0;
            *(int *)&s->m_24 = *(int *)(buf + *pos);
            *pos += 4;
            *(int *)&s->m_28 = *(int *)(buf + *pos);
            *pos += 4;
            *(int *)&s->m_2c = *(int *)(buf + *pos);
            *pos += 4;
            *(int *)&s->m_0 = *(int *)(buf + *pos);
            *pos += 4;
            s->m_30 = 100.0f;
            i = ED_RdInt(buf, pos);
        }
        COM_SAREA_Get(0)->m_4[0] = 0;
        break;
    }
}

class c_Matrix { public: float m[4][4]; };
class c_POS {
public:
    c_POS *m_0;
    c_Matrix GetWorld();                            // 0x10032ee0
    c_Matrix World() { return GetWorld(); }
};
c_Matrix ED_MatInv(const c_Matrix &m);              // 0x1003a7d0
c_Matrix ED_MatMul(c_Matrix a, c_Matrix b);         // 0x10033250
__declspec(dllimport) void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m);
class c_ED_light7 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual int Set(int id, void *p);               // +0x2c
};
struct s_ED_txt7 { int _0; unsigned int m_4; int *m_8; int _c; int m_10; };
struct s_ED_wp7 { int _0[3]; int m_c; int m_10; int m_14; char m_18; char m_19; char m_1a; int m_1c; };
struct s_ED_node7 {
    int _0;
    c_POS *m_4;
    char m_8[0x50];
    int m_58;
    int m_5c;
    int _60[2];
    unsigned int m_68;
    s_ED_node7 **m_6c;
    int _70[3];
    int m_7c;
    void *m_80;
};

// STUB: GAME 0x1003a610 matrix temporaries share one stack slot in the original (frame 0xc0)
void ED_CopyNodeProps(s_ED_node7 *d, s_ED_node7 *s)
{
    if (d->m_4) {
        c_Matrix m = s->m_4->World();
        if (d->m_4->m_0)
            m = ED_MatMul(ED_MatInv(d->m_4->m_0->World()), m);
        BES_POS_FillMoveFromMatrix(d->m_4, &m);
    }
    d->m_5c = s->m_5c;
    d->m_58 = s->m_58;
    strcpy(d->m_8, s->m_8);
    switch (d->m_7c) {
    case 0x12: {
        s_ED_txt7 *a = (s_ED_txt7 *)d->m_80;
        s_ED_txt7 *b = (s_ED_txt7 *)s->m_80;
        for (unsigned int i = 0; i < a->m_4; i++)
            a->m_8[i] = b->m_8[i];
        a->m_10 = b->m_10;
        break;
    }
    case 0xe: {
        s_ED_wp7 *b = (s_ED_wp7 *)s->m_80;
        s_ED_wp7 *a = (s_ED_wp7 *)d->m_80;
        a->m_c = b->m_c;
        a->m_10 = b->m_10;
        a->m_14 = b->m_14;
        a->m_18 = b->m_18;
        a->m_19 = b->m_19;
        a->m_1a = b->m_1a;
        a->m_1c = b->m_1c;
        break;
    }
    case 1:
        if (d->m_80)
            ((c_ED_light7 *)d->m_80)->Set(0x1a, s->m_80);
        break;
    }
    for (unsigned int k = 0; k < d->m_68; k++)
        ED_CopyNodeProps(d->m_6c[k], s->m_6c[k]);
}

struct s_VEC { float x, y, z; };
struct s_COM_SceneLightFog { int m_0; int _4; unsigned int m_8; float m_c; float m_10; };
struct s_lig_scene_lighting { s_VEC m_0; s_VEC m_c; s_VEC m_18; };
struct s_GAM_secLight { int _0[2]; float m_8, m_c, m_10; int _14; s_VEC m_18; float m_24, m_28, m_2c; int m_30; s_VEC m_34; float m_40; float m_44; };
__declspec(dllimport) s_COM_SceneLightFog *COM_REN_GetSceneLightFog();
__declspec(dllimport) s_lig_scene_lighting *COM_REN_GetSceneLighting();
__declspec(dllimport) void COM_REN_SetSceneLightFog(s_COM_SceneLightFog *p);
__declspec(dllimport) void COM_REN_SetSceneLighting(s_lig_scene_lighting *p);
__declspec(dllimport) void *SPO_GetSectorUserData(void *s);
extern s_COM_SceneLightFog g_106a5264;
extern s_VEC g_106a5240;
extern s_VEC g_106a524c;
extern s_VEC g_106a5258;
inline void **ED_FindSector()
{
    for (unsigned int i = 1; i < g_1022fc98; i++)
        if (g_1022fc94[i] && g_1022fc94[i]->m_8 && !*g_1022fc94[i]->m_8->m_0 && g_1022fc94[i]->m_8->m_7c == 0xd)
            return (void **)g_1022fc94[i]->m_8->m_80;
    return 0;
}
inline unsigned int GAM_Rgb(float r, float g, float b)
{
    return ((((int)(r * 255.0f) | 0xffffff00) << 8 | (int)(g * 255.0f)) << 8) | (int)(b * 255.0f);
}

// FUNCTION: GAME 0x100a4830
void GAM_ApplySectorLight()
{
    s_GAM_secLight *u = (s_GAM_secLight *)SPO_GetSectorUserData(*ED_FindSector());
    if (u) {
        s_COM_SceneLightFog *f = COM_REN_GetSceneLightFog();
        s_lig_scene_lighting *l = COM_REN_GetSceneLighting();
        f->m_c = u->m_40;
        f->m_10 = u->m_44;
        f->m_8 = GAM_Rgb(u->m_34.x, u->m_34.y, u->m_34.z);
        f->m_0 = u->m_30;
        g_106a5264.m_8 = f->m_8;
        g_106a5264.m_c = f->m_c;
        g_106a5264.m_10 = f->m_10;
        g_106a5264.m_0 = f->m_0;
        l->m_0.x = u->m_8;
        l->m_0.y = u->m_c;
        l->m_0.z = u->m_10;
        l->m_18.x = u->m_24;
        l->m_18.y = u->m_28;
        l->m_18.z = u->m_2c;
        l->m_c = u->m_18;
        g_106a5240 = l->m_0;
        g_106a5258.x = l->m_18.x;
        g_106a5258.y = l->m_18.y;
        g_106a5258.z = l->m_18.z;
        g_106a524c = l->m_c;
        COM_REN_SetSceneLightFog(f);
        COM_REN_SetSceneLighting(l);
    }
}

class c_OctTree;
struct s_sphere { float x, y, z, r; };
__declspec(dllimport) int COM_SphTree_Collide(c_OctTree *t, s_sphere *s, void **out, unsigned long *n);
void GAM_FindSph(s_sphere *a, unsigned int n, void **out, unsigned long *num); // 0x100d5fd0
extern c_OctTree *g_106ab3b4;
extern void *g_106aa3a4[0x400];

// STUB: GAME 0x10087d70 three separate copies of the return block in the original
void **ED_QuerySpheres(s_sphere *a, unsigned int n, unsigned int *out)
{
    void *buf[0x400];
    unsigned long num;
    unsigned int total = 0;
    unsigned int j;
    if (g_106ab3b4) {
        for (unsigned int i = 0; i < n; i++) {
            num = 0x400;
            COM_SphTree_Collide(g_106ab3b4, &a[i], buf, &num);
            unsigned int old = total;
            for (j = 0; j < num; j++) {
                unsigned int k;
                for (k = 0; k < old; k++)
                    if (g_106aa3a4[k] == buf[j])
                        goto next;
                g_106aa3a4[total++] = buf[j];
                if (total == 0x400)
                    goto done;
            next:;
            }
        }
    }
    num = 0x400;
    GAM_FindSph(a, n, buf, &num);
    for (j = 0; j < num; j++) {
        g_106aa3a4[total++] = buf[j];
        if (total == 0x400)
            goto full;
    }
done:
    *out = total;
    return g_106aa3a4;
full:
    *out = total;
    return g_106aa3a4;
}

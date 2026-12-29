// Resource containers: load/release helpers that sit between the bigger modules.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <logs.h>

extern HANDLE g_heap;

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0

#define GAM_HFREE(p) \
    if (p) { \
        HeapFree(g_heap, 0, p); \
        p = NULL; \
    }

struct s_GAM_sectorRec {
    int m[0x12];
};

// FUNCTION: GAME 0x100822d0
void GAM_LoadSectorRec(void **sector, char *data, unsigned int *pos)
{
    *pos += 8;
    s_GAM_sectorRec *r = (s_GAM_sectorRec *)HeapAlloc(g_heap, 0, sizeof(s_GAM_sectorRec));
    memcpy(r, data + *pos, sizeof(s_GAM_sectorRec));
    *pos += sizeof(s_GAM_sectorRec);
    if (sector) {
        r->m[0] = (int)*sector;
        if (SPO_GetSectorUserData(*sector)) {
            void *old = SPO_GetSectorUserData(*sector);
            if (old)
                HeapFree(g_heap, 0, old);
            SPO_SetSectorUserData(*sector, NULL);
        }
        SPO_SetSectorUserData(*sector, r);
    } else if (r)
        HeapFree(g_heap, 0, r);
}

class c_GAM_PlayerLoader {
public:
    s_NOD *Load(char *name, c_ISKE **ske, float *lods, int a); // 0x10191ab0
    void Release();                                 // 0x101917f0
};
// GLOBAL: GAME 0x10803b68
extern c_GAM_PlayerLoader g_10803b68;

struct s_GAM_animEnt {
    char m_00[0x100];
    char m_100[0x40];
    c_ske_stream *m_140;
    unsigned char _144[8];
    unsigned int m_14c;
    char (*m_150)[0x28];
    int _154;
};

struct s_GAM_animEd {
    HWND m_00;
    char m_04[0x100];
    s_NOD *m_104;
    c_ISKE *m_108;
    int m_10c;
    char m_110[4];
    c_COM_ColMat *m_114;
    int _118[2];
    c_ske_stream *m_120;
    int m_124;
    unsigned int m_128;
    s_GAM_animEnt m_12c[0x400];
    int m_5612c;
    int m_56130;
    int m_56134;
    float m_56138;
    float m_5613c[3];
};
extern s_GAM_animEd g_104f59b0;

// FUNCTION: GAME 0x10084b40
void ANED_LoadModel(char *name)
{
    float lods[4] = {30.0f, 100.0f, 200.0f, 300.0f};
    c_ISKE *ske;
    char *areas[10];
    s_NOD *nod = g_10803b68.Load(name, &ske, lods, 0);
    if (!nod) {
        COM_message("Cannot load file %s", name);
        return;
    }
    if (ske) {
        g_104f59b0.m_108 = ske;
        g_104f59b0.m_104 = nod;
        g_104f59b0.m_10c = *(int *)ske;
        strcpy(g_104f59b0.m_04, name);
        g_104f59b0.m_110[0] = 0;
        for (int i = 0; i < 10; i++)
            areas[i] = g_104f59b0.m_110;
        ISKE_InitAreas(g_104f59b0.m_108, areas);
    } else {
        BES_ReleaseNOD(nod);
        COM_message("File %s do not include skeletal information", name);
    }
}

// FUNCTION: GAME 0x100862f0
void ANED_Release()
{
    if (g_104f59b0.m_120)
        ISKE_Release_c_AnimData(g_104f59b0.m_120);
    g_10803b68.Release();
    for (unsigned int i = 0; i < g_104f59b0.m_128; i++) {
        s_GAM_animEnt *e = &g_104f59b0.m_12c[i];
        GAM_HFREE(e->m_150);
        if (e->m_140)
            ISKE_Release_c_AnimData(e->m_140);
        e->m_100[0] = 0;
        e->m_00[0] = 0;
    }
    memset(&g_104f59b0, 0, sizeof(g_104f59b0));
    g_104f59b0.m_5613c[0] = -1.0f;
    g_104f59b0.m_5613c[1] = -1.0f;
    g_104f59b0.m_5613c[2] = -1.0f;
    g_104f59b0.m_56138 = 1.0f;
    g_104f59b0.m_124 = -1;
    g_104f59b0.m_56130 = 1;
}

struct s_GAM_effSph {
    int m[6];
};

// GLOBAL: GAME 0x106ab3b4
c_OctTree *g_106ab3b4;
// GLOBAL: GAME 0x103952c8
s_GAM_effSph *g_103952c8;
extern void *g_1022fc90;

void GAM_CollectEffSph(void *node, s_GAM_effSph *out, unsigned int *n); // 0x10087990
s_COM_EffSph **GAM_GetEffSph(c_Vector3 *a, c_Vector3 *b, unsigned long *n); // 0x10087f00

// FUNCTION: GAME 0x10087ca0
void GAM_EffSph_Build()
{
    unsigned int n;
    if (g_106ab3b4) {
        COM_SphTree_Release(g_106ab3b4);
        g_106ab3b4 = NULL;
    }
    GAM_HFREE(g_103952c8);
    n = 0;
    GAM_CollectEffSph(g_1022fc90, NULL, &n);
    g_103952c8 = (s_GAM_effSph *)HeapAlloc(g_heap, 0, n * sizeof(s_GAM_effSph));
    n = 0;
    GAM_CollectEffSph(g_1022fc90, g_103952c8, &n);
    if (n) {
        g_106ab3b4 = COM_SphTree_New();
        COM_SphTree_Build(g_106ab3b4, g_103952c8, 0x18, 0, n);
        COM_Register_GAM_GetEffSph(GAM_GetEffSph);
    } else
        g_106ab3b4 = NULL;
}

struct s_GAM_sndEnt {
    int m_id;
    float m_len;
    s_GAM_sndEnt *m_next;
};

struct s_GAM_sndHdr {
    unsigned int m[5];
};

// GLOBAL: GAME 0x1022c8e4
HWND g_1022c8e4;
// GLOBAL: GAME 0x1054ee5c
s_GAM_sndEnt *g_1054ee5c;

// FUNCTION: GAME 0x10093de0
void GAM_SndList_Add(char *dir, struct _finddata_t *fd)
{
    char path[0x200];
    s_GAM_sndHdr hdr;
    sprintf(path, "%s\\%s", dir, fd->name);
    void *h = SNDC_SampleOpen(path, (s_SNDC_SampleHeader *)&hdr);
    if (h) {
        s_GAM_sndEnt *e = (s_GAM_sndEnt *)HeapAlloc(g_heap, 0, sizeof(s_GAM_sndEnt));
        if (e) {
            e->m_id = SendMessageA(g_1022c8e4, LB_ADDSTRING, 0, (LPARAM)fd->name);
            e->m_len = (float)hdr.m[2];
            e->m_next = g_1054ee5c;
            g_1054ee5c = e;
            for (s_GAM_sndEnt *q = e->m_next; q; q = q->m_next)
                if (q->m_id >= g_1054ee5c->m_id)
                    q->m_id++;
        }
        SNDC_SampleClose(h);
    }
}

class c_GAM_uiPart {
public:
    void Release();                                 // 0x100054f0
};

struct s_GAM_uiItem {
    void *m_00;
    unsigned char _04[0x10];
    c_GAM_uiPart *m_14;
};

class c_GAM_uiItems {
public:
    int RemoveAt(unsigned int i);                   // 0x1001b5c0

    unsigned char _00[0x120];
    s_GAM_uiItem **m_120;
    int _124;
    unsigned int m_128;
};

struct s_GAM_uiArr {
    s_GAM_uiItem **m_data;
    int m_cap;
    unsigned int m_count;

    __forceinline unsigned int GetCount() { return m_count; }
    __forceinline void Remove(unsigned int i)
    {
        if (i < m_count) {
            GAM_CopyMem(&m_data[i], &m_data[i + 1], (m_count - i) * 4);
            m_count--;
            GAM_ZeroMem(&m_data[m_count], 4);
        }
    }
};

// FUNCTION: GAME 0x1001b5c0
int c_GAM_uiItems::RemoveAt(unsigned int i)
{
    if (i >= ((s_GAM_uiArr *)&m_120)->GetCount())
        return 0;
    m_120[i]->m_14->Release();
    if (m_120[i]->m_00)
        HeapFree(g_heap, 0, m_120[i]->m_00);
    if (m_120[i])
        ::operator delete(m_120[i]);
    ((s_GAM_uiArr *)&m_120)->Remove(i);
    return 1;
}

struct s_GAM_phs7 {
    int m[7];
};

struct s_GAM_phsU {
    int m_00;
    int m_04;
    unsigned char _08[8];
    s_GAM_phs7 m_10;
    s_GAM_phs7 m_2c;
};

struct s_GAM_phsD {
    unsigned char _00[0xc];
    s_GAM_phsU *m_0c;
};

struct s_GAM_phsN {
    unsigned char _00[0x70];
    s_GAM_phsN *m_70;
    unsigned char _74[0x18];
    s_GAM_phsD *m_8c;
};

extern unsigned int g_107cfc2c;
extern unsigned int g_107cfc30;
extern s_GAM_phsN **g_107cfc34;
extern char *g_107cfc38;
extern int g_1020da78[];

// FUNCTION: GAME 0x10160760
void GNET_NDO_Add(s_GAM_phsN *n)
{
    if (g_107cfc2c == g_107cfc30) {
        s_GAM_phsN **a = (s_GAM_phsN **)HeapAlloc(g_heap, 0, g_107cfc30 * 4 + 0x800);
        if (g_107cfc34) {
            memcpy(a, g_107cfc34, g_107cfc30 * 4);
            if (g_107cfc34)
                HeapFree(g_heap, 0, g_107cfc34);
        }
        g_107cfc34 = a;
        char *b = (char *)HeapAlloc(g_heap, 0, g_107cfc30 + 0x200);
        if (g_107cfc38) {
            memcpy(b, g_107cfc38, g_107cfc30);
            if (g_107cfc38)
                HeapFree(g_heap, 0, g_107cfc38);
        }
        g_107cfc38 = b;
        g_107cfc30 += 0x200;
    }
    g_107cfc34[g_107cfc2c] = n;
    if (n->m_70 && n->m_70->m_8c) {
        if (!n->m_70->m_8c->m_0c)
            n->m_70->m_8c->m_0c = (s_GAM_phsU *)HeapAlloc(g_heap, 0, 0x48);
        PHS_GetObjectStatic((c_PHS_do *)n->m_70->m_8c, (s_PHS_do_static *)&n->m_70->m_8c->m_0c->m_10);
        n->m_70->m_8c->m_0c->m_10.m[0] = 0;
        n->m_70->m_8c->m_0c->m_2c = n->m_70->m_8c->m_0c->m_10;
        n->m_70->m_8c->m_0c->m_04 = 0;
        n->m_70->m_8c->m_0c->m_00 = g_107cfc2c;
        if (!g_1020da78[0]) {
            PHS_SetObjectGhostFlag((c_PHS_do *)n->m_70->m_8c, 1);
            PHS_SetObjectFrozenFlag((c_PHS_do *)n->m_70->m_8c, 1);
        }
    }
    g_107cfc2c++;
}

struct s_GAM_mwpNet {
    unsigned char _00[0xa4];
    int m_a4;
    unsigned char _a8[0x20];
    unsigned short m_c8;
};
s_GAM_mwpNet *GAM_MWP_Find(char *name);             // 0x101d0d30
int GAM_1014b800(int a, void *buf, int len, int b, int c); // 0x1014b800

// FUNCTION: GAME 0x1016bdd0
int GNET_SRV_OnGetMwpId(int who, unsigned char *p)
{
    char buf[0x100];
    unsigned short id;
    int v;
    unsigned int n = p[1];
    memcpy(buf, p + 2, n);
    buf[n] = 0;
    s_GAM_mwpNet *m = GAM_MWP_Find(buf);
    if (m) {
        id = m->m_c8;
        v = m->m_a4;
    } else {
        id = 0;
        v = 0;
    }
    n += 2;
    if (!id) {
        COM_message("GNET_SRV_GetMwp_NetID(%s) failed", buf);
        return n;
    }
    memcpy(buf, p, n);
    buf[0] = 0x6d;
    *(unsigned short *)(buf + n) = id;
    *(unsigned short *)(buf + n + 2) = v;
    GAM_1014b800(who, buf, n + 4, 1, 0);
    return n;
}

class c_GAM_errState {
public:
    void SetErr(char *a, char *b);                  // 0x10135ce0
};
struct s_GAM_netMode;
extern c_GAM_errState g_10777d28;
extern int g_107c0f58;

class c_GAM_lenTab {
public:
    void Set(unsigned int n, unsigned int *src);    // 0x1016cc90

    unsigned char _00[0x3c];
    unsigned int *m_3c;
    unsigned int m_40;
    unsigned char _44[0x1c];
    unsigned int m_60;
};

// FUNCTION: GAME 0x1016cc90
void c_GAM_lenTab::Set(unsigned int n, unsigned int *src)
{
    GAM_HFREE(m_3c);
    if (n != m_40) {
        g_107c0f58 = 0x63;
        g_10777d28.SetErr(" ", "D");
        return;
    }
    m_3c = (unsigned int *)HeapAlloc(g_heap, 0, m_40 * 4);
    memcpy(m_3c, src, m_40 * 4);
    m_60 = 0;
    for (unsigned int i = 0; i < m_40; i++)
        m_60 += m_3c[i];
}

class c_GAM_eqpSet {
public:
    void Release();                                 // 0x1016ead0

    unsigned int m_00;
    void **m_04;
    s_NOD **m_08;
    unsigned int m_0c;
    void **m_10;
    void **m_14;
};

// FUNCTION: GAME 0x1016ead0
void c_GAM_eqpSet::Release()
{
    unsigned int i;
    for (i = 0; i < m_00; i++) {
        GAM_HFREE(m_04[i]);
        BES_ReleaseNOD(m_08[i]);
    }
    GAM_HFREE(m_08);
    GAM_HFREE(m_04);
    m_00 = 0;
    for (i = 0; i < m_0c; i++) {
        GAM_HFREE(m_10[i]);
        EQP_Release(m_14[i]);
    }
    GAM_HFREE(m_14);
    GAM_HFREE(m_10);
    m_0c = 0;
}

class c_GAM_animSnd {
public:
    void Free(int self);                            // 0x10085f80
};

struct s_GAM_anim18 {
    void *m_00;
    c_ske_stream *m_04;
    c_GAM_animSnd *m_08;
    unsigned char _0c[0xc];
};

class c_GAM_animPair {
public:
    void Release();                                 // 0x101b1310

    unsigned int m_num[2];
    s_GAM_anim18 *m_list[2];
};

// FUNCTION: GAME 0x101b1310
void c_GAM_animPair::Release()
{
    for (unsigned int j = 0; j < 2; j++) {
        for (unsigned int i = 0; i < m_num[j]; i++) {
            s_GAM_anim18 *e = &m_list[j][i];
            GAM_HFREE(e->m_00);
            if (e->m_04) {
                ISKE_Release_c_AnimData(e->m_04);
                e->m_04 = NULL;
                if (e->m_08) {
                    e->m_08->Free(1);
                    e->m_08 = NULL;
                }
            }
        }
    }
    GAM_HFREE(m_list[0]);
    GAM_HFREE(m_list[1]);
    memset(m_num, 0, sizeof(m_num));
}

// FUNCTION: GAME 0x101b7d70
int GAM_LoadPreview(char *name, unsigned char *out)
{
    if (!BF_FileExist(name))
        return 0;
    void *f = BF_FileOpen(name, 0);
    unsigned int n = BF_FileSize(f);
    if (n > 0x2ee28)
        n = 0x2ee28;
    unsigned char *b = (unsigned char *)HeapAlloc(g_heap, 0, n);
    BF_FileRead(f, b, n);
    BF_FileClose(f);
    if (((int *)b)[1] != 0x20) {
        if (b)
            HeapFree(g_heap, 0, b);
        return 0;
    }
    int o = ((int *)b)[0];
    for (int y = 0; y < 200; y++) {
        for (int x = 0; x < 320; x++) {
            out[0] = b[o];
            out[1] = b[o + 1];
            out[2] = b[o + 2];
            out[3] = 0xff;
            out += 4;
            o += 3;
        }
    }
    if (b)
        HeapFree(g_heap, 0, b);
    return 1;
}

struct s_GAM_p3 {
    float x, y, z;
};

struct s_GAM_sph4 {
    s_GAM_p3 p;
    float r;
};

struct s_GAM_trk {
    int m_00;
    s_GAM_p3 *m_04;
    float m_08;
};
extern unsigned int g_1082baa4;
extern s_GAM_trk *g_1082f9dc[];

// FUNCTION: GAME 0x101cdc40
void GAM_Tracks_Tick(float dt)
{
    for (unsigned int i = 0; i < g_1082baa4; i++) {
        s_GAM_trk *t = g_1082f9dc[i];
        if (t->m_08 >= 0.0f) {
            t->m_08 -= dt;
            if (t->m_08 <= 0.0f) {
                s_GAM_sph4 s;
                s.p = *g_1082f9dc[i]->m_04;
                s.r = 0.1f;
                if (REN_sphere_visible((s_sphere *)&s)) {
                    g_1082f9dc[i]->m_08 = 8.0f;
                } else {
                    if (g_1082f9dc[i]) {
                        s_GAM_trk *k = g_1082f9dc[i];
                        GAM_HFREE(k->m_04);
                        if (k)
                            HeapFree(g_heap, 0, k);
                        g_1082f9dc[i] = NULL;
                    }
                    g_1082baa4--;
                    g_1082f9dc[i] = g_1082f9dc[g_1082baa4];
                    i--;
                }
            }
        }
    }
}

struct s_GAM_mwpObj {
    int m_00;
    unsigned char _04[0x44];
    void *m_48;
    s_NOD *m_4c[2];
};
extern unsigned int g_1082ed64;
extern s_GAM_mwpObj *g_1082cab8[];
void GAM_101655b0(int a, int b);                    // 0x101655b0
void GAM_100cc760(int a, int b, void *c);           // 0x100cc760

// FUNCTION: GAME 0x101d1330
void GAM_MWP_ReleaseAll(int net)
{
    for (unsigned int i = 0; i < g_1082ed64; i++) {
        if (net)
            GAM_101655b0(g_1082cab8[i]->m_00, 0);
        if (g_1082cab8[i]) {
            s_GAM_mwpObj *p = g_1082cab8[i];
            if (p->m_48) {
                GAM_100cc760(0, 0, p->m_48);
                p->m_48 = NULL;
            }
            for (int j = 0; j < 2; j++) {
                if (p->m_4c[j]) {
                    BES_ReleaseNOD(p->m_4c[j]);
                    p->m_4c[j] = NULL;
                }
            }
            if (p)
                HeapFree(g_heap, 0, p);
            g_1082cab8[i] = NULL;
        }
    }
    g_1082ed64 = 0;
}

struct s_GAM_colObj {
    unsigned char _00[0xc];
    s_GAM_p3 m_0c;
};

struct s_GAM_walker {
    s_GAM_colObj *m_00;
    int m_04;
    int m_08;
    int m_0c;
    unsigned char _10[0xc8];
    int m_d8;
    int m_dc;
};

struct s_GAM_colInit {
    int m_00;
    int m_04;
    s_GAM_sph4 *m_08;
};

// FUNCTION: GAME 0x100b0ad0
int GAM_Walker_Init(s_GAM_walker *w, c_Vector3 *pos, float r)
{
    s_GAM_colInit in;
    in.m_04 = 1;
    in.m_08 = (s_GAM_sph4 *)HeapAlloc(g_heap, 0, sizeof(s_GAM_sph4));
    in.m_08->p.x = 0.0f;
    in.m_08->p.y = 0.0f;
    in.m_08->p.z = 0.0f;
    in.m_08->r = r;
    in.m_00 = 1;
    w->m_00 = (s_GAM_colObj *)COL_OBJ_Create((s_COL_obj_init_info *)&in);
    if (!w->m_00)
        return -1;
    short wp = COM_WAY_GetNearestVisible(pos, 1);
    if (!wp)
        return -2;
    COM_WP_GetPos(wp, (c_Vector3 *)&w->m_00->m_0c);
    w->m_00->m_0c.z += r;
    w->m_04 = 0;
    w->m_08 = 0;
    w->m_d8 = 0;
    w->m_dc = 0;
    w->m_0c = 0;
    return 0;
}

// GLOBAL: GAME 0x10551e50
char *g_10551e50;
extern HWND g_10253264;
void GAM_10098960(int a, char *s);                  // 0x10098960
void GAM_10037570(char *dir, char *mask, void (*cb)(int, char *)); // 0x10037570

static __forceinline int GAM_ScriptDlgCmd(HWND h, WPARAM wp)
{
    switch (LOWORD(wp)) {
    case IDOK: {
        int i = SendDlgItemMessageA(h, 0x4dc, LB_GETCARETINDEX, 0, 0);
        if (i == -1) {
            COM_message("ERROR: No script file is marked.");
            break;
        }
        SendDlgItemMessageA(h, 0x4dc, LB_GETTEXT, i, (LPARAM)(g_10551e50 + strlen(g_10551e50)));
        EndDialog(h, 1);
        break;
    }
    case IDCANCEL:
        EndDialog(h, 0);
        break;
    }
    return 0;
}

static __forceinline int GAM_ScriptDlgInit(HWND h, LPARAM lp)
{
    g_10551e50 = (char *)lp;
    g_10253264 = GetDlgItem(h, 0x4dc);
    GAM_10037570(g_10551e50, "*.c", GAM_10098960);
    SetFocus(GetDlgItem(h, 0x4dc));
    return 0;
}

// FUNCTION: GAME 0x10098980
int CALLBACK GAM_ScriptDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        return GAM_ScriptDlgInit(h, lp);
    case WM_COMMAND:
        GAM_ScriptDlgCmd(h, wp);
        break;
    }
    return 0;
}

struct s_GAM_vtx30 {
    unsigned char _00[0x18];
    s_GAM_p3 m_18;
    float m_24;
    float m_28;
    float m_2c;
};

class c_GAM_twoPt {
public:
    void Load(char *name);                          // 0x1011ba00

    unsigned char _00[0x94];
    s_GAM_vtx30 *m_94;
};

// FUNCTION: GAME 0x1011ba00
void c_GAM_twoPt::Load(char *name)
{
    float uv[2];
    m_94 = (s_GAM_vtx30 *)HeapAlloc(g_heap, 0, 2 * sizeof(s_GAM_vtx30));
    void *f = BF_FileOpen(name, 0);
    for (unsigned int i = 0; i < 2; i++) {
        BF_FileRead(f, &m_94[i].m_18, 0xc);
        BF_FileRead(f, uv, 8);
        m_94[i].m_24 = uv[0] * 0.153887f - 0.076886f;
        m_94[i].m_2c = 0.076963f - uv[1] * 0.153887f;
        m_94[i].m_28 = -0.009f;
    }
    BF_FileClose(f);
}

struct s_GAM_nodRef {
    int m_00;
    char *m_04;
    s_NOD *m_08;
};

class c_GAM_nodRefs {
public:
    unsigned int AddRef(char *name);                // 0x101274b0

    s_GAM_nodRef m[0x40];
};

// FUNCTION: GAME 0x101274b0
unsigned int c_GAM_nodRefs::AddRef(char *name)
{
    unsigned int i;
    for (i = 1; i < 0x40; i++) {
        if (m[i].m_04 && !_stricmp(m[i].m_04, name)) {
            m[i].m_00++;
            return i;
        }
    }
    unsigned int j;
    for (j = 1; j < 0x40; j++)
        if (!m[j].m_08)
            break;
    if (j == 0x40)
        return 0;
    s_GAM_nodRef *r = &m[j];
    s_NOD *n = BES_Load(name, 0, NULL);
    if (n) {
        r->m_08 = BES_NOD_Duplicate(n, NULL, NULL, 0);
        BES_ReleaseNOD(n);
        if (r->m_08) {
            r->m_04 = (char *)HeapAlloc(g_heap, 0, strlen(name) + 1);
            strcpy(r->m_04, name);
            r->m_00 = 1;
        }
    }
    return j;
}

typedef void (*t_GAM_findCb)(const char *dir, struct _finddata_t *fd);
struct s_GAM_fileHit;
void GAM_FindFilesRec(const char *dir, const char *mask, t_GAM_findCb cb); // 0x1013b4b0
void GAM_OnFileFound(const char *dir, struct _finddata_t *fd); // 0x1013b470
void GAM_OnFileCopy(const char *dir, struct _finddata_t *fd); // 0x1013b210
void GAM_1013b0c0(char *msg);                       // 0x1013b0c0

// GLOBAL: GAME 0x10779154
char g_10779154[0x100];
// GLOBAL: GAME 0x10777a74
char g_10777a74[0x100];
// GLOBAL: GAME 0x10777b74
void *g_10777b74;
// GLOBAL: GAME 0x10778184
void *g_10778184;
// GLOBAL: GAME 0x10778674
int g_10778674;
// GLOBAL: GAME 0x1077833c
int g_1077833c;
// GLOBAL: GAME 0x107790d8
int g_107790d8;
// GLOBAL: GAME 0x10777d24
int g_10777d24;
extern int g_10777738;
extern unsigned int g_10777854;
extern unsigned int g_10778164;

// FUNCTION: GAME 0x1013b570
void GAM_CopyTree(char *src, char *dst)
{
    sprintf(g_10779154, "%s\\", src);
    sprintf(g_10777a74, "%s\\", dst);
    g_10777b74 = HeapAlloc(g_heap, 0, 0x100000);
    g_10778184 = HeapAlloc(g_heap, 0, 0x100000);
    g_10777738 = 0;
    g_10777854 = 0;
    g_10778674 = 0;
    g_1077833c = 0;
    g_10778164 = 0;
    g_107790d8 = 0;
    g_10777d24 = 0;
    GAM_FindFilesRec(src, "*.*", GAM_OnFileFound);
    g_10778164 = 0;
    GAM_FindFilesRec(src, "*.*", GAM_OnFileCopy);
    GAM_1013b0c0("Process completed");
    GAM_HFREE(g_10777b74);
    GAM_HFREE(g_10778184);
}

struct s_GAM_tnodeX {
    void Remove(void *child);                       // 0x10042730

    s_GAM_tnodeX *m_00;
    int m_04;
    void *m_08;
    unsigned char _0c[0x50];
    void *m_5c;
    int m_60;
    void *m_64;
    void *m_68;

    void Release()
    {
        if (--m_60 == 0) {
            if (m_00)
                m_00->Remove(&m_64);
            GAM_HFREE(m_08);
            GAM_HFREE(m_68);
            GAM_HFREE(m_5c);
            if (this)
                HeapFree(g_heap, 0, this);
        }
    }
};

struct s_GAM_tent {
    float m_t;
    s_GAM_tnodeX *m_node;
};

struct s_GAM_tlist {
    float m_max;
    unsigned int m_num;
    int _08;
    s_GAM_tent *m_list;
    int _10[3];

    void RemoveAt(unsigned int i)
    {
        s_GAM_tent *e = &m_list[i];
        if (e->m_node) {
            e->m_node->Release();
            e->m_node = NULL;
        }
        m_num--;
        m_list[i] = m_list[m_num];
    }
};

// GLOBAL: GAME 0x1071857c
s_GAM_tlist g_1071857c[0x20];

// FUNCTION: GAME 0x100dd050
void GAM_TNodes_Tick(float dt)
{
    for (unsigned int j = 0; j < 0x20; j++) {
        s_GAM_tlist *l = &g_1071857c[j];
        for (unsigned int i = 0; i < l->m_num; i++) {
            l->m_list[i].m_t += dt;
            if (l->m_list[i].m_t > l->m_max) {
                l->RemoveAt(i);
                i--;
            }
        }
    }
}

class c_GAM_fileTab {
public:
    void MakeTitle(int i);                          // 0x10067040

    unsigned char _00[0x42c];
    char *m_names[0x3e8];
    char *m_titles[1];
};

// STUB: GAME 0x10067040 loop index takes the strlen zero register
void c_GAM_fileTab::MakeTitle(int i)
{
    char buf[0x1f4];
    char *s = m_names[i];
    unsigned int o = 0;
    unsigned int sl = 0;
    unsigned int n = strlen(s);
    unsigned int k;
    for (k = 0; k < n; k++)
        if (s[k] == '\\' || s[k] == '/')
            sl = k;
    unsigned int b = sl + 1;
    if (b < n) {
        o = n - b;
        memcpy(buf, s + b, o);
    }
    buf[o++] = ' ';
    buf[o++] = '[';
    buf[o++] = ' ';
    if (sl > 0) {
        memcpy(buf + o, s, sl);
        o += sl;
    }
    buf[o++] = ' ';
    buf[o++] = ']';
    buf[o++] = 0;
    m_titles[i] = (char *)HeapAlloc(g_heap, 0, o);
    strcpy(m_titles[i], buf);
}

// FUNCTION: GAME 0x10084aa0
void ANED_FillEventList()
{
    HWND h = GetDlgItem(g_104f59b0.m_00, 0x466);
    SendMessageA(h, LB_RESETCONTENT, 0, 0);
    if ((unsigned int)g_104f59b0.m_124 < 0x400) {
        s_GAM_animEnt *e = &g_104f59b0.m_12c[g_104f59b0.m_124];
        for (unsigned int i = 0; i < e->m_14c; i++)
            SendMessageA(h, LB_ADDSTRING, 0, (LPARAM)e->m_150[i]);
        SendMessageA(h, LB_SETCURSEL, e->_154, 0);
    }
}

// FUNCTION: GAME 0x10085640
void ANED_ReadColMat()
{
    char b[0x40];
    int x, y;
    if (GetDlgItemTextA(g_104f59b0.m_00, 0x462, b, 0x3f)) {
        if (b[0] >= 'a' && b[0] <= 'z')
            x = b[0] - 'a';
        else if (b[0] >= 'A' && b[0] <= 'Z')
            x = b[0] - 'A';
        else
            goto none;
        if (b[1] >= 'a' && b[1] <= 'z')
            y = b[1] - 'a' + 1;
        else if (b[1] >= 'A' && b[1] <= 'Z')
            y = b[1] - 'A' + 1;
        else
            y = 0;
        g_104f59b0.m_114 = COM_COLMAT_Get(x, y);
        OSI_Set("colmat: %d", g_104f59b0.m_114);
        return;
    }
none:
    g_104f59b0.m_114 = NULL;
    OSI_Set("colmat: %d", 0);
}

// GLOBAL: GAME 0x106aa3a4
s_COM_EffSph *g_106aa3a4[0x400];
void GAM_CollideEff(c_Vector3 *a, c_Vector3 *b, s_COM_EffSph **out, unsigned long *n); // 0x100d60f0

// FUNCTION: GAME 0x10087f00
s_COM_EffSph **GAM_GetEffSph(c_Vector3 *a, c_Vector3 *b, unsigned long *n)
{
    unsigned long cnt;
    unsigned long m;
    s_COM_EffSph *found[0x400];
    if (g_106ab3b4) {
        cnt = 0x400;
        COM_SphTree_Collide(g_106ab3b4, a, b, (void **)g_106aa3a4, &cnt);
    } else
        cnt = 0;
    m = 0x400;
    GAM_CollideEff(a, b, found, &m);
    for (unsigned int i = 0; i < m; i++) {
        g_106aa3a4[cnt] = found[i];
        cnt++;
        if (cnt == 0x400)
            break;
    }
    *n = cnt;
    return g_106aa3a4;
}

// Scene writer: portals, sounds and similar small records.
#include <windows.h>
#include <stdio.h>
#include <string.h>

extern HANDLE g_1077774c;
struct s_GAM_tree58;
int GAM_Tree58Find(s_GAM_tree58 *p);                // 0x1004a260
struct s_NOD {
    s_GAM_tree58 *m_0;
    int _04[19];
    int m_50, m_54;
    unsigned int m_58;
    int _5c[15];
    int m_98;
};
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int size, unsigned int n, FILE *f);
__declspec(dllimport) s_NOD *COM_SPO_GetSPOSectorNOD(void *p);

struct s_SPO_link { void *m_0; s_SPO_link *m_4; };
#define V4(a) virtual void a##0(); virtual void a##4(); virtual void a##8(); virtual void a##c();
#define V40(a) V4(a##0) V4(a##1) V4(a##2) V4(a##3)
#define V80(a) V4(a##4) V4(a##5) V4(a##6) V4(a##7)
#define VC0(a) V4(a##8) V4(a##9) V4(a##a) V4(a##b)
#define VF0(a) V4(a##c) V4(a##d) V4(a##e) V4(a##f)
class c_GAM_drv9 {
public:
    V40(V0) V80(V0) VC0(V0) VF0(V0)
    V40(V1) V80(V1) VC0(V1) VF0(V1)
    V40(V2) V80(V2) VC0(V2) V4(V2c) V4(V2d) V4(V2e)
    virtual void V2f0(); virtual void V2f4();
    virtual int GetSectorKind(void *p);             // +0x2f8
    virtual s_SPO_link *GetSectors(void *p);        // +0x2fc
};
extern c_GAM_drv9 *g_1077748c;

extern char *g_1022fc68;
extern unsigned int g_102536e8;
extern unsigned int g_1039398c;
void GAM_WBuf_Append(const void *data, unsigned int len); // 0x1007c510
inline void WBufAppendI(const void *data, unsigned int len)
{
    while (g_102536e8 + len > g_1039398c) {
        char *p = (char *)HeapAlloc(g_1077774c, 0, g_1039398c + 50000);
        memcpy(p, g_1022fc68, g_1039398c);
        g_1039398c += 50000;
        if (g_1022fc68)
            HeapFree(g_1077774c, 0, g_1022fc68);
        g_1022fc68 = p;
    }
    memcpy(g_1022fc68 + g_102536e8, data, len);
    g_102536e8 += len;
}
inline void WBufBeginI(int t)
{
    int tag = t;
    if (g_102536e8) {
        COM_message("ED_SCN2_Save_BeginB error");
        g_102536e8 = 0;
    }
    WBufAppendI(&tag, 4);
    GAM_WBuf_Append(&tag, 4);
}
// The same, with both appends left as calls.
inline void WBufBeginC(int t)
{
    int tag = t;
    if (g_102536e8) {
        COM_message("ED_SCN2_Save_BeginB error");
        g_102536e8 = 0;
    }
    GAM_WBuf_Append(&tag, 4);
    GAM_WBuf_Append(&tag, 4);
}
inline void WBufEndI(FILE *f)
{
    *(unsigned int *)(g_1022fc68 + 4) = g_102536e8;
    fwrite_safe(g_1022fc68, 1, g_102536e8, f);
    g_102536e8 = 0;
}
inline void WBufInt(int v) { WBufAppendI(&v, 4); }

inline float ED_F(float f) { return f; }

struct s_ED_rec5 { int m_0, m_4, m_8, m_c, m_10; float m_14, m_18; };

// FUNCTION: GAME 0x1007da10
void ED_SCN2_Save5(s_ED_rec5 *p, FILE *f)
{
    int v;
    WBufBeginC(5);
    v = p->m_0;
    WBufAppendI(&v, 4);
    v = p->m_4;
    WBufAppendI(&v, 4);
    v = p->m_8;
    WBufAppendI(&v, 4);
    v = p->m_10;
    WBufAppendI(&v, 4);
    *(float *)&v = ED_F(p->m_14);
    WBufAppendI(&v, 4);
    *(float *)&v = ED_F(p->m_18);
    WBufAppendI(&v, 4);
    WBufEndI(f);
}

struct s_ED_recC { int _0[3]; int m_c, m_10, m_14; char m_18, m_19, m_1a, _1b; int m_1c; };

// FUNCTION: GAME 0x1007f380
void ED_SCN2_SaveC(s_ED_recC *p, FILE *f)
{
    WBufBeginC(0xc);
    WBufAppendI(&p->m_c, 4);
    WBufAppendI(&p->m_10, 4);
    WBufAppendI(&p->m_14, 4);
    WBufAppendI(&p->m_18, 1);
    WBufAppendI(&p->m_19, 1);
    WBufAppendI(&p->m_1a, 1);
    WBufAppendI(&p->m_1c, 4);
    WBufEndI(f);
}

inline int ED_NodIndex(s_NOD *n)
{
    if (n->m_58 & 8)
        return n->m_98;
    if (n->m_0)
        return GAM_Tree58Find(n->m_0);
    return -1;
}

// FUNCTION: GAME 0x1007d070
void ED_SCN2_SaveSectors(void *spo, FILE *f)
{
    WBufBeginI(0xf);
    int kind = g_1077748c->GetSectorKind(spo);
    WBufAppendI(&kind, 4);
    if (kind == 1) {
        s_SPO_link *q = g_1077748c->GetSectors(spo);
        int n = 0;
        for (; q; q = q->m_4)
            n++;
        WBufAppendI(&n, 4);
        for (s_SPO_link *l = g_1077748c->GetSectors(spo); l; l = l->m_4) {
            s_NOD *nod = COM_SPO_GetSPOSectorNOD(l->m_0);
            WBufInt(ED_NodIndex(nod));
            WBufAppendI(&nod->m_50, 8);
        }
    }
    WBufEndI(f);
}

struct s_ED_rec9 { int m_0, m_4, m_8, m_c, m_10, m_14, m_18, m_1c; };

// FUNCTION: GAME 0x1007de80
void ED_SCN2_Save9(s_ED_rec9 *p, FILE *f)
{
    WBufBeginC(9);
    WBufAppendI(&p->m_10, 4);
    WBufAppendI(&p->m_14, 4);
    WBufAppendI(&p->m_8, 4);
    WBufAppendI(&p->m_c, 4);
    WBufAppendI(&p->m_18, 4);
    WBufAppendI(&p->m_1c, 4);
    WBufAppendI(&p->m_4, 4);
    WBufEndI(f);
}

struct s_lig_light { float m_0[3]; float m_c, m_10, m_14, m_18, m_1c; int m_20; int _24[4]; float m_34[3]; };
__declspec(dllimport) unsigned long COM_REN_GetLightIndex(s_lig_light *p);

// FUNCTION: GAME 0x1007d4c0
void ED_SCN2_SaveLight(s_lig_light *p, FILE *f)
{
    float v;
    WBufBeginC(4);
    int idx = COM_REN_GetLightIndex(p);
    WBufAppendI(&idx, 4);
    WBufAppendI(p->m_0, 12);
    WBufAppendI(&p->m_20, 4);
    WBufAppendI(p->m_34, 12);
    v = ED_F(p->m_c);
    WBufAppendI(&v, 4);
    v = ED_F(p->m_18);
    WBufAppendI(&v, 4);
    v = ED_F(p->m_14);
    WBufAppendI(&v, 4);
    v = ED_F(p->m_10);
    GAM_WBuf_Append(&v, 4);
    v = ED_F(p->m_1c);
    GAM_WBuf_Append(&v, 4);
    WBufEndI(f);
    ED_SCN2_SaveSectors(p, f);
}

void ED_SCN2_SaveNodeTail(void *p, FILE *f);        // 0x1007c770

struct s_ED_idList { int m_0; unsigned int m_4; int *m_8; };
struct s_ED_objPar { int _0[3]; int m_c, m_10, m_14, m_18; };
struct s_ED_obj3 {
    int _0;
    int m_4;
    int _8[3];
    int m_14;
    s_ED_idList *m_18;
    int _1c[3];
    s_ED_objPar *m_28;
};

// STUB: GAME 0x1007cb00 two reload instructions swapped
void ED_SCN2_Save3(s_ED_obj3 *p, FILE *f)
{
    int i;
    WBufBeginC(3);
    if (p->m_14 == 1) {
        s_ED_idList *s = p->m_18;
        WBufAppendI(&s->m_4, 1);
        for (i = 0; (unsigned int)i < s->m_4; i++)
            WBufAppendI(&s->m_8[i], 4);
        i = -1;
        WBufAppendI(&i, 1);
        WBufAppendI(&s->m_0, 4);
        i = 0;
        WBufAppendI(&i, 1);
    } else {
        i = 0;
        WBufAppendI(&i, 1);
        WBufAppendI(&i, 1);
    }
    GAM_WBuf_Append(&p->m_4, 4);
    GAM_WBuf_Append(&p->m_28->m_14, 4);
    GAM_WBuf_Append(&p->m_28->m_18, 4);
    GAM_WBuf_Append(&p->m_28->m_c, 4);
    GAM_WBuf_Append(&p->m_28->m_10, 4);
    WBufEndI(f);
    ED_SCN2_SaveNodeTail(p, f);
}

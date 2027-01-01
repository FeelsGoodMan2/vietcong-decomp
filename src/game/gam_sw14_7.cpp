// Swarm 14, part 7: save game dialog, score header, thrown weapon models.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long n);
__declspec(dllimport) void SNDS_DoTick();
extern HANDLE g_1077774c;
extern char g_1021e8fc[];

// ---- load / save dialog
struct s_GAM_saveRec14 { int m_0; int m_4; int m_8; SYSTEMTIME m_c; int m_1c; int m_20; int m_24; };
class c_GAM_list14 {
public:
    void SetFlag(unsigned int f);                   // 0x100018f0
    void ClrFlag(unsigned int f);                   // 0x10001950
    void SetText(const char *s);                    // 0x10002ba0
    void SetTextW(const unsigned short *s);         // 0x10002c40
    int GetSel();                                   // 0x10017ee0
    unsigned int Count();                           // 0x1000dc90
    unsigned int CountFlagged();                    // 0x1000df00
    int GetFlagged(unsigned int max, int *out);     // 0x1000df30
    int GetData(int i);                             // 0x1000ede0
    int Remove(int i);                              // 0x1000e9b0
};
void GAM_GetRegistryPath(char *dst, char *sub);     // 0x10128c10
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
int GAM_RegSetDword(HKEY k, const char *name, DWORD v); // 0x10023820
LONG GAM_RegClose(HKEY h);                          // 0x10023940
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_PLAY_DeleteSaves(unsigned int n, int *slots); // 0x100cecc0
class c_GAM_saveDlg14 {
public:
    int HandleMsg(c_GAM_list14 *ctl, unsigned int msg, int a, int b); // 0x100ddbb0
    int FillSaves(int type, s_GAM_saveRec14 *r, unsigned int n); // 0x100dd800
    int Select(unsigned int i);                     // 0x100dd920
    void SetShot(int a);                            // 0x100dda80
    int _00[0x5c];
    c_GAM_list14 *m_170, *m_174;
    int _178[2];
    c_GAM_list14 *m_180, *m_184;
    int _188;
    c_GAM_list14 *m_18c;
    int *m_190;
    int **m_194;
    s_GAM_saveRec14 *m_198;
    unsigned int m_19c;
    int *m_1a0;
};

// STUB: GAME 0x100ddbb0 scratch registers rotated by one from the registry path on
int c_GAM_saveDlg14::HandleMsg(c_GAM_list14 *ctl, unsigned int msg, int a, int b)
{
    int k;
    switch (msg) {
    case 0x503:
        if (ctl == m_170) {
            k = m_170->GetData(m_170->GetSel());
            if (k == -1)
                break;
            goto take;
        }
        break;
    case 0x101:
        if (ctl == m_18c) {
            k = m_170->GetData(m_170->GetSel());
            if (k == 0xeeeeeeee)
                break;
            {
                char path[0x104];
                GAM_GetRegistryPath(path, "SingleGame");
                HKEY h = GAM_RegCreate(path);
                if (h) {
                    GAM_RegSetDword(h, "SaveType", m_174->GetSel());
                    GAM_RegClose(h);
                }
            }
take:
            m_1a0 = new int;
            *m_1a0 = m_198[k].m_0;
            *m_194 = m_1a0;
            *m_190 = 8;
            return 1;
        }
        if (ctl == m_184) {
            unsigned int i;
            unsigned int n = m_170->CountFlagged();
            int *l = (int *)HeapAlloc(g_1077774c, 0, n * sizeof(int));
            m_170->GetFlagged(n, l);
            for (i = 0; i < n; i++) {
                int r = m_170->GetData(l[i]);
                l[i] = m_198[r].m_0;
                m_198[r].m_24 = -1;
            }
            GAM_PLAY_DeleteSaves(n, l);
            for (i = 0; i < n; i++) {
                m_170->GetFlagged(n, l);
                m_170->Remove(l[0]);
            }
            if (m_170->Count())
                Select(0);
            else {
                m_18c->SetFlag(0x40);
                m_184->SetFlag(0x40);
                SetShot(-1);
                m_180->SetText(g_1021e8fc);
            }
            if (l)
                HeapFree(g_1077774c, 0, l);
            break;
        }
    case 0x501:
        if (ctl == m_170) {
            SNDS_DoTick();
            k = m_170->GetData(a);
            if (k != -1) {
                unsigned short buf[0x1000];
                GAM_ZeroMem(buf, sizeof(buf));
                s_GAM_saveRec14 *r = m_198;
                s_GAM_saveRec14 *t = &r[k];
                swprintf(buf, L"[%02d:%02d:%02d - %02d.%02d.%d]\n%s %s\n%s", t->m_c.wHour, t->m_c.wMinute,
                         t->m_c.wSecond, t->m_c.wDay, t->m_c.wMonth, t->m_c.wYear, WTXT_Get(0x20dc),
                         WTXT_Get(m_198[k].m_20 + 0x20dd), WTXT_Get(r[k].m_8));
                m_180->SetTextW(buf);
                SetShot(m_198[k].m_0);
                if (m_170->CountFlagged() <= 1)
                    m_18c->ClrFlag(0x40);
                else
                    m_18c->SetFlag(0x40);
            }
        } else if (ctl == m_174) {
            if (FillSaves(a == 0, m_198, m_19c))
                Select(0);
            else {
                m_18c->SetFlag(0x40);
                m_184->SetFlag(0x40);
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}

// ---- score header
struct s_GAM_vtx14 { float x, y, z, rhw; unsigned long col; };
struct s_GAM_txt14 { unsigned short *m_0; int m_font; unsigned long m_col; float x, y; };
struct s_GAM_txtBuf14 { unsigned short m_0[100]; };
struct s_GAM_hdr14 { unsigned short *m_0, *m_4; char *m_8; int _0c[11]; unsigned long m_38, m_3c; };
#define V10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); \
    virtual void v##n##8(); virtual void v##n##9();
class c_GAM_ren14 {
public:
    V10(0) V10(1) V10(2) V10(3) V10(4)
    virtual void v500(); virtual void v501(); virtual void v502(); virtual void v503(); virtual void v504();
    virtual void v505(); virtual void v506(); virtual void v507(); virtual void v508();
    virtual unsigned int TextH(int font);
};
extern c_GAM_ren14 *g_1077748c;
extern int g_1077744c;
extern float g_10768218, g_1076821c, g_10770d28, g_10770d2c, g_102096b0, g_102096b4;
extern s_GAM_hdr14 *g_107632d4;
extern s_GAM_vtx14 g_10770ee0[];
extern unsigned int g_10777458;
extern s_GAM_txt14 g_10768e90[];
extern unsigned int g_10777460;
extern s_GAM_txtBuf14 g_10728248[];
extern int g_102096dc;
extern unsigned short g_10776514[];
int GAM_HudRect2(float x0, float y0, float x1, float y1, unsigned long col); // 0x10120530
void GAM_101d75d8(unsigned short *d, const unsigned short *s); // 0x101d75d8

__forceinline void GAM_LineV(float x, float y, unsigned long col)
{
    g_10770ee0[g_10777458].x = x;
    g_10770ee0[g_10777458].y = y;
    g_10770ee0[g_10777458].z = 0.0f;
    g_10770ee0[g_10777458].rhw = 1.0f;
    g_10770ee0[g_10777458].col = col;
    g_10777458++;
}
inline void GAM_TextPut(int font, float x, float y, unsigned long col)
{
    g_10768e90[g_10777460].m_0 = g_10728248[g_102096dc].m_0;
    g_10768e90[g_10777460].m_font = font;
    g_10768e90[g_10777460].x = x;
    g_10768e90[g_10777460].y = y;
    g_10768e90[g_10777460].m_col = col;
    g_10777460++;
}
inline void GAM_TextW14(int font, float x, float y, unsigned short *s, unsigned long col)
{
    if (s) {
        g_102096dc++;
        GAM_101d75d8(g_10728248[g_102096dc].m_0, s);
        GAM_TextPut(font, x, y, col);
    }
}
inline void GAM_TextA14(int font, float x, float y, char *s, unsigned long col)
{
    if (s) {
        g_102096dc++;
        GAM_101d75d8(g_10728248[g_102096dc].m_0, UNI_AnsiToUniBuf(s, 0));
        GAM_TextPut(font, x, y, col);
    }
}
__forceinline void GAM_LineRect(float x0, float y0, float x1, float y1, unsigned long col)
{
    GAM_LineV(x0, y0, col);
    GAM_LineV(x1, y0, col);
    GAM_LineV(x1, y0, col);
    GAM_LineV(x1, y1, col);
    GAM_LineV(x1, y1, col);
    GAM_LineV(x0, y1, col);
    GAM_LineV(x0, y1, col);
    GAM_LineV(x0, y0, col);
}

// FUNCTION: GAME 0x10120660
int GAM_ScoreHeader()
{
    float x0 = g_10768218;
    float y0 = g_1076821c;
    float x1 = g_10770d28 + g_10768218 - 1.0f;
    float y1 = g_10770d2c + g_1076821c - 1.0f;
    GAM_HudRect2(g_10768218 + 1.0f, g_1076821c + 0.5f, g_10770d28 + g_10768218 - 1.0f, g_102096b0 + g_1076821c - 1.0f, g_107632d4->m_3c);
    unsigned long col = g_107632d4->m_38;
    GAM_LineRect(x0, y0, x1, y1, col);
    float h = g_1077748c->TextH(g_1077744c);
    float gap = (g_102096b0 - h * 2.0f) * 0.3333333333f;
    if (g_107632d4->m_0 && g_107632d4->m_4) {
        unsigned short *s = g_107632d4->m_4;
        int n = 0;
        while (s[n] == ' ' || s[n] == '\t')
            n++;
        swprintf(g_10776514, UNI_AnsiToUniBuf("%s / %s", 0), g_107632d4->m_0, s + n);
        GAM_TextW14(g_1077744c, g_102096b4 + x0, gap + y0, g_10776514, col);
    }
    GAM_TextA14(g_1077744c, g_102096b4 + x0, gap * 2.0f + h + y0, g_107632d4->m_8, col);
    g_1076821c = g_102096b0 + g_1076821c;
    return 0;
}

// ---- thrown weapon models
class c_PHS_do;
class c_Matrix { public: float m[4][4]; };
struct c_PHS_dynamo { int _00[4]; c_Vector3 m_10; int m_n; float m_20[20]; c_Vector3 m_70[20]; int _160[3]; };
class c_POS {
public:
    void GetWorld(c_Matrix *m);                     // 0x10032ee0
    c_Matrix *World() { c_Matrix t; GetWorld(&t); return &m_c; }
    int _00[3];
    c_Matrix m_c;
};
struct s_NOD {
    int m_0;
    c_POS *m_4;
    char m_8[0x60];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[4];
    void *m_80;
    int _84;
    int m_88;
    c_PHS_do *m_8c;
};
struct s_REN_VideoOpt { int _00[4]; float m_10; };
struct s_GAM_wDef14 { unsigned long m_0; int _04[0x59]; s_NOD *m_168; };
struct s_GAM_shell14 {
    union { unsigned int m_id; s_GAM_wDef14 *m_def; };
    s_NOD *m_4;
    c_Vector3 m_8;
    float m_14, m_18, m_1c;
};
struct s_GAM_nodT14 { s_NOD *m_nod; c_PHS_do *m_4; float m_t; };
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_EXCP_SetTxtProc(unsigned long a, char *s);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *par, c_POS *p, unsigned long f);
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();
__declspec(dllimport) void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m);
__declspec(dllimport) void PHS_GetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
__declspec(dllimport) void PHS_SetObjectKinetics(c_PHS_do *o, c_PHS_dynamo *d);
void GAM_10089f50(void *o, int a, int b, int c, int d); // 0x10089f50
c_PHS_do *ED_FindPhys(s_NOD *e);                    // 0x100d9f30
extern s_GAM_nodT14 g_106c3128[200];
extern unsigned int g_1071ba90;
extern s_GAM_wDef14 *g_10830024[0xa0];

inline c_PHS_do *GAM_FindPhys14(s_NOD *e)
{
    if (e->m_88) {
        GAM_10089f50(e->m_80, 0, 1, 0, 0);
        return e->m_8c;
    }
    for (unsigned int i = 0; i < e->m_68; i++) {
        c_PHS_do *r = ED_FindPhys(e->m_6c[i]);
        if (r)
            return r;
    }
    return 0;
}
inline c_Vector3 GAM_MatMul14(c_Matrix *m, c_Vector3 v)
{
    if (!m)
        return v;
    float w = 1.0f / (v.z * m->m[2][3] + v.y * m->m[1][3] + v.x * m->m[0][3] + m->m[3][3]);
    c_Vector3 r;
    r.x = (v.z * m->m[2][0] + v.y * m->m[1][0] + v.x * m->m[0][0] + m->m[3][0]) * w;
    r.y = (v.z * m->m[2][1] + v.y * m->m[1][1] + v.x * m->m[0][1] + m->m[3][1]) * w;
    r.z = (v.z * m->m[2][2] + v.y * m->m[1][2] + v.x * m->m[0][2] + m->m[3][2]) * w;
    return r;
}
inline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b)
{ c_Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
inline float GAM_Rnd11() { return rand() * (2.0f / 32767.0f) - 1.0f; }

static __forceinline c_Vector3 GAM_NodPos14(s_NOD *n)
{
    c_Matrix *m = n->m_4->World();
    c_Vector3 r;
    if (!m) {
        memset(&r, 0, sizeof(r));
        return r;
    }
    float w = 1.0f / m->m[3][3];
    r.x = w * m->m[3][0];
    r.y = w * m->m[3][1];
    r.z = w * m->m[3][2];
    return r;
}

static __forceinline c_Vector3 GAM_NodMul14(s_NOD *n, c_Vector3 v)
{
    return GAM_MatMul14(n->m_4->World(), v);
}

static __forceinline c_Vector3 GAM_Sub14(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// FUNCTION: GAME 0x100da0f0
void SC_FPV_FlyOffCartridge(s_GAM_shell14 *d)
{
    c_PHS_dynamo dyn;
    if (g_1071ba90 == 200)
        return;
    if (d->m_id < 0xa0) {
        d->m_def = g_10830024[d->m_id];
        if (!d->m_def)
            return;
    }
    if (!d->m_def->m_168)
        return;
    COM_EXCP_SetProc(4, d->m_def->m_0);
    COM_EXCP_SetTxtProc(0, d->m_def->m_168->m_8);
    g_106c3128[g_1071ba90].m_nod = BES_NOD_Duplicate(d->m_def->m_168, 0, 0, 0);
    float r = GAM_Rnd11();
    g_106c3128[g_1071ba90].m_t = (r * 2.0f + 10.0f) * REN_GetVideoOpt()->m_10;
    s_NOD *n = d->m_4;
    BES_POS_FillMoveFromMatrix(g_106c3128[g_1071ba90].m_nod->m_4, n->m_4->World());
    c_PHS_do *o = GAM_FindPhys14(g_106c3128[g_1071ba90].m_nod);
    g_106c3128[g_1071ba90].m_4 = o;
    COM_EXCP_SetTxtProc(0, g_1021e8fc);
    PHS_GetObjectKinetics(o, &dyn);
    dyn.m_10 = GAM_Sub14(GAM_NodMul14(n, d->m_8), GAM_NodPos14(n));
    dyn.m_n = 0;
    if (d->m_14 != 0.0f) {
        dyn.m_70[dyn.m_n].x = 1.0f;
        dyn.m_70[dyn.m_n].y = 0.0f;
        dyn.m_70[dyn.m_n].z = 0.0f;
        dyn.m_20[dyn.m_n] = d->m_14;
        dyn.m_n++;
    }
    if (d->m_18 != 0.0f) {
        dyn.m_70[dyn.m_n].x = 0.0f;
        dyn.m_70[dyn.m_n].y = 1.0f;
        dyn.m_70[dyn.m_n].z = 0.0f;
        dyn.m_20[dyn.m_n] = d->m_18;
        dyn.m_n++;
    }
    if (d->m_1c != 0.0f) {
        dyn.m_70[dyn.m_n].x = 0.0f;
        dyn.m_70[dyn.m_n].y = 0.0f;
        dyn.m_70[dyn.m_n].z = 1.0f;
        dyn.m_20[dyn.m_n] = d->m_1c;
        dyn.m_n++;
    }
    PHS_SetObjectKinetics(o, &dyn);
    g_1071ba90++;
}

// UniPage text blocks, bitmap controls, spline curves, animation keys, matrices and quaternions.
#include <windows.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

struct s_NOD;
class c_POS;
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long fl, void *p);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *par, c_POS *p, unsigned long f);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos, unsigned long mode);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) void COM_message(char *fmt, ...);

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
    float x, y, z;
};
__declspec(dllimport) void CALC_NearestPointLineSegment(c_Vector3 *p, c_Vector3 *a, c_Vector3 *d, c_Vector3 *out);
inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

int GAM_WStrLen(const unsigned short *s);           // 0x10023990
int GUI_Unescape(unsigned short *src, unsigned short *dst, unsigned int max); // 0x1001d1f0
void GAM_MoveMemBack(void *dst, const void *src, unsigned int n); // 0x100231e0
int GAM_FtoI(float f);                              // 0x10023d80
extern HANDLE g_1077774c;

class c_GUI_bmpS {
public:
    int Acquire();                                  // 0x100054e0
    int Release();                                  // 0x100054f0
    void SetColor(int c);                           // 0x100060f0
    void Line(int x0, int y0, int x1, int y1);      // 0x10006400
    void GetRange(int *a, int *b);                  // 0x10006500
    void Resize(int w, int h);                      // 0x10005870
    int DrawWrap(c_GUI_bmpS *c, int col, unsigned short *s, int f, int *r); // 0x10007d00
    int MeasureWrap(unsigned short *s, int f, int w, int h, int *out); // 0x100078b0
    int _00[6];
    int m_18;
};
class c_GUI_styleS {
public:
    int GetMetric(int id, void *out);               // 0x10003320
};
struct s_GUI_fontRefS { int _00[5]; c_GUI_bmpS *m_14; };
struct s_GUI_rcS { int l, t, r, b; };
struct s_GUI_wrapEl { unsigned short *m_text; unsigned int m_font; int m_col; int m_flags; int m_x; int _14; int m_w; };
struct s_GUI_flowS { s_GUI_rcS m_rc; int m_x; int m_y; };
class c_GUI_pageS {
public:
    int DrawWrapEl(s_GUI_wrapEl *t, int f, s_GUI_flowS *o);
    int _00[7];
    c_GUI_bmpS *m_1c;
    c_GUI_styleS *m_20;
    int _24[13];
    int m_58;
    int _5c[0x31];
    s_GUI_fontRefS **m_120;
    int _124;
    unsigned int m_128;
};
// FUNCTION: GAME 0x1001c2f0
int c_GUI_pageS::DrawWrapEl(s_GUI_wrapEl *t, int f, s_GUI_flowS *o)
{
    c_GUI_bmpS *font;
    int own;
    s_GUI_rcS r;
    int sz[4];
    if (t->m_font + 1 <= m_128) {
        font = m_120[t->m_font]->m_14;
        own = 0;
    } else {
        if (m_20->GetMetric(0x11, &font))
            return 0;
        own = 1;
    }
    unsigned short *buf = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_WStrLen(t->m_text) * 2 + 2);
    GUI_Unescape(t->m_text, buf, GAM_WStrLen(t->m_text) + 1);
    r = o->m_rc;
    if (t->m_flags & 4) {
        r.l += o->m_x + t->m_x;
        if (t->m_w)
            r.r = t->m_w - t->m_x + r.l;
        r.t += o->m_y;
        if (r.t > r.b)
            r.t = r.b;
    } else {
        r.l += o->m_x;
        r.t += o->m_y;
        if (r.t > r.b)
            r.t = r.b;
    }
    font->DrawWrap(m_1c, t->m_col, buf, f, (int *)&r);
    font->MeasureWrap(buf, f, r.r - r.l, r.b - r.t, sz);
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    if (own)
        font->Release();
    if (t->m_flags & 1) {
        m_1c->SetColor(m_58);
        m_1c->Line(r.l, r.t, r.r, r.t);
        m_1c->Line(r.l, r.t, r.l, r.b);
        m_1c->Line(r.l, r.b, r.r, r.b);
        m_1c->Line(r.r, r.t, r.r, r.b);
    }
    o->m_rc = r;
    o->m_y += sz[1];
    return 1;
}

struct s_GUI_bmpSet { int m_00; c_GUI_bmpS *m_04; int m_08, m_0c, m_10; };
class c_GUI_picS {
public:
    int SetBitmap(s_GUI_bmpSet *s);
    void Redraw();                                  // 0x10003170
    void Tile(int w, int h, int fl);                // 0x100043c0
    int _00[5];
    int m_14;
    int m_18;
    c_GUI_bmpS *m_1c;
    int _20[0x1d];
    c_GUI_bmpS *m_94;
    int _98[0x1a];
    int *m_100;
    int m_104;
    c_GUI_bmpS *m_108;
    int m_10c;
    int m_110;
};
// FUNCTION: GAME 0x10004170
int c_GUI_picS::SetBitmap(s_GUI_bmpSet *s)
{
    int w, h;
    int ch = 0;
    if (m_108) {
        m_108->Release();
        m_108 = 0;
        ch = 1;
    }
    *m_100 = s->m_00;
    m_104 = s->m_08;
    if (!s->m_04) {
        if (ch)
            Redraw();
        return 0;
    }
    if (m_104 & 0x100) {
        if (m_1c)
            m_1c->Release();
        m_1c = s->m_04;
        m_1c->Acquire();
        Redraw();
        return 0;
    }
    m_108 = s->m_04;
    m_108->Acquire();
    switch (m_104 & 0x17) {
    case 4:
        m_108->Resize(m_14, m_18);
        Redraw();
        return 0;
    case 8:
        m_108->GetRange(&w, &h);
        if (w > m_14 || h > m_18) {
            float k = (float)w / m_14;
            float ky = (float)h / m_18;
            if (ky > k)
                k = ky;
            w = GAM_FtoI(w / k);
            h = GAM_FtoI(h / k);
            m_108->Resize(w, h);
        }
        break;
    case 0x10:
        m_10c = s->m_0c ? s->m_0c : m_94->m_18 * 4;
        m_110 = s->m_10 ? s->m_10 : m_94->m_18;
        m_108->GetRange(&w, &h);
        Tile(w, h, s->m_08);
        Redraw();
        return 0;
    case 0:
    case 1:
    case 2:
        break;
    default:
        return 5;
    }
    Redraw();
    return 0;
}

class c_GAM_str8 {
public:
    c_GAM_str8 &operator=(const c_GAM_str8 &o);     // 0x10003ed0
    int m_00, m_04;
};
struct s_GUI_colS { int m_00; int m_04; c_GAM_str8 m_08; };
class c_GUI_colArr {
public:
    int Grow(unsigned int n, int keep);             // 0x10019800
    int Insert(unsigned int i, const s_GUI_colS &v)
    {
        if (i > m_num)
            return 0;
        if (m_num >= m_max)
            if (!Grow(m_max + 0x40, 1))
                return 0;
        GAM_MoveMemBack(&m_data[i + 1], &m_data[i], (m_num - i) * sizeof(s_GUI_colS));
        m_data[i] = v;
        m_num++;
        return m_num;
    }
    s_GUI_colS *m_data;
    unsigned int m_max;
    unsigned int m_num;
};
class c_GUI_tableS {
public:
    int AddCol(s_GUI_colS *c);
    int InsertCol(unsigned int i, s_GUI_colS *c)
    {
        c->m_04 = 2;
        if (i > m_11c.m_num)
            return -1;
        int r = m_11c.Insert(i, *c);
        if (!r) {
            if (!m_11c.Grow(m_11c.m_num + 0x10, 1))
                return -1;
            r = m_11c.Insert(i, *c);
        }
        return r - 1;
    }
    int _00[0x47];
    c_GUI_colArr m_11c;
};
// STUB: GAME 0x10017910 register choice in the first inlined insert
int c_GUI_tableS::AddCol(s_GUI_colS *c)
{
    return InsertCol(m_11c.m_num, c);
}

struct s_SPL_seg { c_Vector3 m_00, m_0c, m_18, m_24; };
class c_SPL_curveS {
public:
    int Accel(float t, c_Vector3 *out);             // 0x10020bf0
    int Eval(float t, c_Vector3 *out, int norm);    // 0x10020700
    int m_00;
    s_SPL_seg **m_04;
    int m_08;
    unsigned int m_0c;
};
struct s_GAM_mtx { float m[16]; };
// FUNCTION: GAME 0x10023ed0
void GAM_AxisRot(c_Vector3 *a, float ang, s_GAM_mtx *m)
{
    if (!m || !a)
        return;
    memset(m, 0, sizeof(*m));
    m->m[0] = m->m[5] = m->m[10] = m->m[15] = 1.0f;
    if (ang == 0.0f)
        return;
    ang = -ang;
    float c = (float)cos(ang);
    float s = (float)sin(ang);
    float t = 1.0f - c;
    float x = a->x;
    float y = a->y;
    float z = a->z;
    m->m[15] = 1.0f;
    m->m[0] = x * x * t + c;
    m->m[1] = x * y * t + z * s;
    m->m[2] = x * z * t - y * s;
    m->m[4] = x * y * t - z * s;
    m->m[5] = y * y * t + c;
    m->m[6] = y * z * t + x * s;
    m->m[8] = x * z * t + y * s;
    m->m[9] = y * z * t - x * s;
    m->m[10] = z * z * t + c;
}

struct s_GAM_key5 { int m_t; c_Vector3 m_04; float m_10; };
struct s_GAM_k30 { float m[12]; };
class c_GAM_trackS {
public:
    int Interp(s_GAM_key5 *a, s_GAM_key5 *b, int t, s_GAM_key5 *out, c_Vector3 *dir);
    int SetTime(int t);
    int Sample(int t, s_GAM_k30 *out);              // 0x10026a50
    int SampleKey(int t, s_GAM_k30 *out, s_GAM_key5 *k); // 0x10026b40
    unsigned int FindKey(int t)
    {
        unsigned int i = 0;
        for (;;) {
            if (i >= m_1c4)
                return 0x80000001;
            if (m_1bc[i]->m_t == t)
                return i;
            i++;
        }
    }
    void SetM(s_GAM_k30 *p)
    {
        if (p) {
            m_130.m[11] = 1.0f;
            m_130 = *p;
        }
    }
    void SetK(s_GAM_key5 *p)
    {
        if (p && m_1a4 == 2)
            m_174 = *p;
    }
    int _00[0x4c];
    s_GAM_k30 m_130;
    int _160;
    c_Vector3 m_164;
    int _170;
    s_GAM_key5 m_174;
    int _188[7];
    int m_1a4;
    int _1a8[5];
    s_GAM_key5 **m_1bc;
    int _1c0;
    unsigned int m_1c4;
    c_SPL_curveS m_1c8;
    c_SPL_curveS m_1d8;
};
// STUB: GAME 0x10027280 register choice around the key search
int c_GAM_trackS::Interp(s_GAM_key5 *a, s_GAM_key5 *b, int t, s_GAM_key5 *out, c_Vector3 *dir)
{
    if (m_1a4 != 2)
        return 0;
    if (b->m_t == a->m_t) {
        *out = *a;
        return 1;
    }
    float f = (float)(t - a->m_t) / (b->m_t - a->m_t);
    float u = (float)FindKey(a->m_t) + f;
    c_Vector3 v(0, 0, 0);
    m_1d8.Eval(u, &v, 1);
    out->m_04 = V_Add(v, m_164);
    if (dir)
        m_1c8.Accel(u, dir);
    out->m_t = t;
    return 1;
}
// FUNCTION: GAME 0x100264e0
int c_GAM_trackS::SetTime(int t)
{
    int r;
    s_GAM_k30 m;
    s_GAM_key5 k;
    switch (m_1a4) {
    case 2:
        r = SampleKey(t, &m, &k);
        if (!r) {
            SetM(&m);
            SetK(&k);
        }
        break;
    case 1:
        r = Sample(t, &m);
        if (!r)
            SetM(&m);
        break;
    }
    return r;
}

struct s_GUI_fileDlg { int m_multi; int m_04; HWND m_wnd; HINSTANCE m_inst; char *m_title; char *m_desc; int m_18; char *m_mask; char *m_dir; char m_buf[0x400]; };
int GUI_FileDialog(s_GUI_fileDlg *d);               // 0x1002b780
struct s_GAM_objSlot { s_NOD *m_0; int m_4; };
extern s_GAM_objSlot *g_1022456c;
extern char g_10224468[];
extern int g_1022434c;
extern HWND g_10224320;
class c_GAM_drvZ {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual HINSTANCE GetInst(); // +0x64
    virtual void V26(); virtual void V27();
    virtual s_GAM_mtx *GetCam(); // +0x70
};
extern c_GAM_drvZ *g_1077748c;

// STUB: GAME 0x1002b850 zero field stored from the strlen scratch register
int GAM_LoadObjDlg(HWND w)
{
    s_GUI_fileDlg d;
    d.m_inst = g_1077748c->GetInst();
    d.m_wnd = w;
    d.m_dir = strlen(g_10224468) ? g_10224468 : 0;
    d.m_18 = 1;
    d.m_mask = "*.bes";
    d.m_desc = "BES files (*.bes)";
    d.m_title = "Load object...";
    d.m_multi = 1;
    d.m_04 = 0;
    int n = GUI_FileDialog(&d);
    if (!n)
        return -1;
    memcpy(g_10224468, d.m_buf, n);
    int i = SendDlgItemMessageA(w, 0x493, LB_GETCARETINDEX, 0, 0);
    if (g_1022456c[i].m_0) {
        BES_ReleaseNOD(g_1022456c[i].m_0);
        g_1022456c[i].m_0 = 0;
    }
    s_NOD *o = BES_Load(d.m_buf, 0, 0);
    if (o) {
        s_GAM_objSlot *e = &g_1022456c[i];
        e->m_0 = BES_NOD_Duplicate(o, 0, 0, 0);
        BES_ReleaseNOD(o);
    }
    return 0;
}

class c_GAM_trackZ {
public:
    void GetM(s_GAM_k30 *o)
    {
        if (o)
            *o = m_130;
    }
    int _00[0x4c];
    s_GAM_k30 m_130;
};
inline c_GAM_trackZ *GAM_SelTrack(HWND w)
{
    int i = SendDlgItemMessageA(w, 0x493, LB_GETCARETINDEX, 0, 0);
    if (i == -1)
        return 0;
    int r = SendDlgItemMessageA(w, 0x493, LB_GETITEMDATA, i, 0);
    return (c_GAM_trackZ *)(r == -1 ? 0 : r);
}
// FUNCTION: GAME 0x10031700
int GAM_GetTrackCam(s_GAM_mtx *out)
{
    if (g_1022434c) {
        c_GAM_trackZ *t = GAM_SelTrack(g_10224320);
        if (t) {
            s_GAM_k30 k;
            *out = *g_1077748c->GetCam();
            t->GetM(&k);
            out->m[3] = k.m[10];
            *(c_Vector3 *)&out->m[0] = *(c_Vector3 *)&k.m[1];
            *(c_Vector3 *)&out->m[9] = *(c_Vector3 *)&k.m[4];
            *(c_Vector3 *)&out->m[12] = *(c_Vector3 *)&k.m[7];
            return 1;
        }
    }
    return 0;
}

class c_GAM_mtx4 {
public:
    c_GAM_mtx4 &operator*=(const c_GAM_mtx4 &b);
    c_GAM_mtx4 operator*(const c_GAM_mtx4 &b) const;
    float m[4][4];
};
// FUNCTION: GAME 0x10031e70
c_GAM_mtx4 &c_GAM_mtx4::operator*=(const c_GAM_mtx4 &b)
{
    c_GAM_mtx4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += m[i][k] * b.m[k][j];
    *this = r;
    return *this;
}
// FUNCTION: GAME 0x10033f80
c_GAM_mtx4 c_GAM_mtx4::operator*(const c_GAM_mtx4 &b) const
{
    c_GAM_mtx4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += m[i][k] * b.m[k][j];
    return r;
}

struct s_GAM_quat { float w, x, y, z; };
// FUNCTION: GAME 0x100332e0
void GAM_QuatSlerp(s_GAM_quat *a, s_GAM_quat *b, float t, s_GAM_quat *out)
{
    float q[4];
    float om, sn, s0, s1;
    float c = a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
    if (c < 0.0) {
        c = -c;
        q[0] = -b->x;
        q[1] = -b->y;
        q[2] = -b->z;
        q[3] = -b->w;
    } else {
        q[0] = b->x;
        q[1] = b->y;
        q[2] = b->z;
        q[3] = b->w;
    }
    if (1.0f - c > 100.0f) {
        om = (float)acos(c);
        sn = (float)sin(om);
        s0 = (float)sin((1.0f - t) * om) / sn;
        s1 = (float)sin(t * om) / sn;
    } else {
        s0 = 1.0f - t;
        s1 = t;
    }
    out->x = s0 * a->x + s1 * q[0];
    out->y = s0 * a->y + s1 * q[1];
    out->z = s0 * a->z + s1 * q[2];
    out->w = s0 * a->w + s1 * q[3];
}
// FUNCTION: GAME 0x10033410
void GAM_QuatToMtx(s_GAM_quat *q, s_GAM_mtx *m)
{
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    float x2 = x + x;
    float y2 = y + y;
    float z2 = z + z;
    float xx = x * x2;
    float xy = x * y2;
    float xz = x * z2;
    float yy = y * y2;
    float yz = y * z2;
    float zz = z * z2;
    float wx = w * x2;
    float wy = w * y2;
    float wz = w * z2;
    m->m[14] = m->m[13] = m->m[12] = m->m[11] = m->m[7] = m->m[3] = 0.0f;
    m->m[15] = 1.0f;
    m->m[0] = 1.0f - (yy + zz);
    m->m[1] = xy - wz;
    m->m[2] = xz + wy;
    m->m[4] = xy + wz;
    m->m[5] = 1.0f - (xx + zz);
    m->m[6] = yz - wx;
    m->m[8] = xz - wy;
    m->m[9] = yz + wx;
    m->m[10] = 1.0f - (xx + yy);
}

struct s_ED_key5 { int m_00; int m_t; float x, y, z; };
struct s_ED_chan { struct s_in { int _00[4]; int m_10; } *m_0; };
class c_ED_anim {
public:
    int FindC(unsigned int i, int t, int mode, s_ED_key5 *out); // 0x10034170
    int GetKey(unsigned int i, int t, s_ED_key5 *out);
    s_ED_chan **m_00;
    int m_04;
    unsigned int m_08;
};
// STUB: GAME 0x10034580 eax and ecx swapped in the time difference
int c_ED_anim::GetKey(unsigned int i, int t, s_ED_key5 *out)
{
    s_ED_key5 k1, k2;
    if (i < m_08 && m_00[i] && m_00[i]->m_0->m_10) {
        int a = FindC(i, t, 1, &k1);
        int b = FindC(i, t, 2, &k2);
        if (a) {
            if (b) {
                c_Vector3 p1(k1.x, k1.y, k1.z);
                c_Vector3 p2(k2.x, k2.y, k2.z);
                int dt = k2.m_t;
                dt -= k1.m_t;
                float f = dt ? (float)(t - k1.m_t) / dt : 0.0f;
                c_Vector3 r = V_Add(p1, V_Mul(V_Sub(p2, p1), f));
                out->x = r.x;
                out->y = r.y;
                out->z = r.z;
                return 1;
            }
            *out = k1;
            return 1;
        }
        if (b) {
            *out = k2;
            return 1;
        }
    }
    return 0;
}

struct s_MAN_hdr { unsigned int m_magic; int m_ver; unsigned int m_num; int m_0c; };
struct s_MAN_chunk { int m_00; unsigned int m_size; int _08[7]; };
class c_MANM_Animation {
public:
    int Load(char *name);
    void Parse(void *p);                            // 0x100335e0
};
// FUNCTION: GAME 0x10034700
int c_MANM_Animation::Load(char *name)
{
    s_MAN_hdr h;
    s_MAN_chunk c;
    if (!BF_FileExist(name))
        return 0;
    void *f = BF_FileOpen(name, 0x80000000);
    unsigned int size = (unsigned int)BF_FileSize(f);
    BF_FileRead(f, &h, sizeof(h));
    if (h.m_magic != 0x4d4e414d || h.m_ver != 1) {
        BF_FileClose(f);
        return 0;
    }
    for (unsigned int i = 0; i < h.m_num; i++) {
        COM_EXCP_SetProc(7, i);
        unsigned int pos = (unsigned int)BF_FileSeek(f, 0, 1);
        if (pos >= size) {
            COM_message("c_MANM_Animation::Load(%s) - wrong file, rekni to Benymu", name);
            break;
        }
        BF_FileRead(f, &c, sizeof(c));
        BF_FileSeek(f, pos, 0);
        void *p = HeapAlloc(g_1077774c, 0, c.m_size);
        BF_FileRead(f, p, c.m_size);
        Parse(p);
        if (p)
            HeapFree(g_1077774c, 0, p);
    }
    BF_FileClose(f);
    return 1;
}

extern int g_102249a8;
extern char g_10224ff8[];
extern char g_10224ddc[];
inline void LEX_Next()
{
    if (g_10224ff8[g_102249a8])
        g_102249a8++;
}
// FUNCTION: GAME 0x10036090
int LEX_Null()
{
    int save = g_102249a8;
    if (tolower(g_10224ff8[g_102249a8]) != 'n') {
        g_102249a8 = save;
        return -1;
    }
    g_10224ddc[0] = 'n';
    LEX_Next();
    if (tolower(g_10224ff8[g_102249a8]) != 'u') {
        g_102249a8 = save;
        return -1;
    }
    g_10224ddc[1] = 'u';
    LEX_Next();
    if (tolower(g_10224ff8[g_102249a8]) != 'l') {
        g_102249a8 = save;
        return -1;
    }
    g_10224ddc[2] = 'l';
    LEX_Next();
    if (tolower(g_10224ff8[g_102249a8]) != 'l') {
        g_102249a8 = save;
        return -1;
    }
    LEX_Next();
    g_10224ddc[3] = 'l';
    g_10224ddc[4] = 0;
    return 0;
}

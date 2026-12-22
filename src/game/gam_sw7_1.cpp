// Swarm 7, part 1: transform keys, lists, camera setup, small array helpers.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
inline c_Vector3 V_SubV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline c_Vector3 V_AddV(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 V_CrossV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}
inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float GAM_Rnd1() { return rand() * 6.103701889514923e-05f - 1.0f; }

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }
__declspec(dllimport) void COM_message(char *fmt, ...);

struct s_ED_key {
    int m_0;
    c_Vector3 m_4;
    c_Vector3 m_10;
    c_Vector3 m_1c;
    float m_28;
    int m_2c;
};

// FUNCTION: GAME 0x1002a510
int ED_KeySub(s_ED_key *a, s_ED_key *b, s_ED_key *out)
{
    if (a && !((b == NULL) | (out == NULL))) {
        out->m_28 = b->m_28 - a->m_28;
        out->m_4 = V_SubV(b->m_4, a->m_4);
        out->m_10 = V_SubV(b->m_10, a->m_10);
        out->m_1c = V_SubV(b->m_1c, a->m_1c);
        out->m_2c = b->m_2c;
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x1002a650
int ED_KeyAdd(s_ED_key *a, s_ED_key *b, s_ED_key *out)
{
    if (a && !((b == NULL) | (out == NULL))) {
        out->m_28 = a->m_28 + b->m_28;
        out->m_4 = V_AddV(a->m_4, b->m_4);
        out->m_10 = V_AddV(a->m_10, b->m_10);
        out->m_1c = V_AddV(a->m_1c, b->m_1c);
        out->m_2c = a->m_2c;
        return 1;
    }
    return 0;
}

struct s_ED_delta { int m_0; int m_4; int m_8; };
struct s_ED_deltaList { s_ED_delta **m_0; int m_4; unsigned int m_8; };

struct s_ED_ang {
    int m_0;
    c_Vector3 m_4;
    int m_10;
};
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_MoveMemBack(void *dst, const void *src, unsigned int n); // 0x100231e0
class c_ED_idList {
public:
    int Insert(unsigned int i, c_Vector3 *p, c_Vector3 *tan); // 0x10021090
    int Nearest(c_Vector3 *p, c_Vector3 *out);      // 0x10020a60
    int AutoTan(unsigned int i);                    // 0x10021b80
    int Set3c(unsigned int i, int v);               // 0x10021ce0
    void Remove(int idx);                           // 0x100217e0
    int m_0;
    int _4[3];
};
struct s_ED_keyArr {
    s_ED_key **m_0;
    unsigned int m_4;
    unsigned int m_8;
    int Resize(unsigned int n, int keep);           // 0x10019990
    int Insert(unsigned int i, s_ED_key *k)
    {
        if (i > m_8)
            return 0;
        if (m_8 >= m_4 && !Resize(m_4 + 0x40, 1))
            return 0;
        GAM_MoveMemBack(&m_0[i + 1], &m_0[i], m_8 * 4 - i * 4);
        m_0[i] = k;
        m_8++;
        return m_8;
    }
};
struct s_ED_angArr {
    s_ED_ang **m_0;
    unsigned int m_4;
    unsigned int m_8;
    int Resize(unsigned int n, int keep)
    {
        if (n == m_4) {
            if (!keep)
                m_8 = 0;
            return 1;
        }
        s_ED_ang **p;
        if (n) {
            p = (s_ED_ang **)operator new(n * 4 + 4);
            if (!p)
                return 0;
            if (keep) {
                int c = n < m_4 ? n : m_4;
                for (int i = 0; i < c; i++)
                    p[i] = m_0[i];
                if (m_8 > n)
                    m_8 = n;
            } else
                m_8 = 0;
        } else
            p = 0;
        operator delete(m_0);
        m_4 = n;
        m_0 = p;
        return 1;
    }
    int Insert(unsigned int i, s_ED_ang *k)
    {
        if (i > m_8)
            return 0;
        if (m_8 >= m_4 && !Resize(m_4 + 0x40, 1))
            return 0;
        GAM_MoveMemBack(&m_0[i + 1], &m_0[i], m_8 * 4 - i * 4);
        m_0[i] = k;
        m_8++;
        return m_8;
    }
};
class c_ED_tracks {
public:
    int _000[64];
    s_ED_key m_100;
    int m_130;
    int _134[11];
    s_ED_ang m_160;
    int _174[5];
    int m_188;
    int m_18c;
    int _190[3];
    float m_19c;
    int _1a0;
    int m_1a4;
    int m_1a8;
    int _1ac;
    s_ED_keyArr m_1b0;
    s_ED_angArr m_1bc;
    c_ED_idList m_1c8;
    c_ED_idList m_1d8;
    int Func_100253f0(int type, int a, int b, void *out); // 0x100253f0
    int Lerp(s_ED_key *a, s_ED_key *b, float t, s_ED_key *out); // 0x10026710
    int Near(int frame, s_ED_key *out, int dir);    // 0x10026090
    s_ED_key *GetBase(s_ED_key *k) { if (k) *k = m_100; return k; }
    int ToFrame(float t) { float f = m_19c; f *= t; return (int)floor(f); }
    unsigned int Count(int type)
    {
        switch (type) {
        case 1:
            return m_1b0.m_8;
        case 2:
            if (m_1a4 == 2)
                return m_1bc.m_8;
        }
        return 0;
    }
    int GetId(unsigned int idx, int type)
    {
        if (idx >= Count(type))
            return -6;
        switch (type) {
        case 1:
            return m_1b0.m_0[idx]->m_0;
        case 2:
            return m_1bc.m_0[idx]->m_0;
        }
        return -1;
    }
    unsigned int Find(int id, int type)
    {
        for (unsigned int i = 0; i < Count(type); i++) {
            switch (type) {
            case 1:
                if (m_1b0.m_0[i]->m_0 == id)
                    return i;
                break;
            case 2:
                if (m_1bc.m_0[i]->m_0 == id)
                    return i;
                break;
            }
        }
        return 0x80000001;
    }
    int SetTime(int id, float v, int rel);
    int Func_10025290(s_ED_deltaList *l);
    int Remove(unsigned int idx, int type);
    int AddKey(s_ED_key *in, c_Vector3 *tan);
    int AddAng(s_ED_ang *in, c_Vector3 *tan);
    int GetKey(int id, s_ED_key *out, int rel);
    int SetKey(int id, s_ED_key *in, int rel);
    int GetKeyAt(unsigned int idx, s_ED_key *out, int rel);
    int Project(c_Vector3 *p, c_Vector3 *out, int type);
    int Sample(float t, s_ED_key *out);
};

// FUNCTION: GAME 0x10025070
int c_ED_tracks::SetTime(int id, float v, int rel)
{
    unsigned int i = Find(id, 1);
    if (i == 0x80000001)
        return 0x80000001;
    if (rel) {
        s_ED_key k;
        GetBase(&k);
        m_1b0.m_0[i]->m_28 = v - k.m_28;
        return 0;
    }
    m_1b0.m_0[i]->m_28 = v;
    return 0;
}

// FUNCTION: GAME 0x10025290
int c_ED_tracks::Func_10025290(s_ED_deltaList *l)
{
    int r;
    switch (m_1a8) {
    case 2: {
        int buf[5];
        for (unsigned int i = 0; i < l->m_8; i++) {
            s_ED_delta *d = l->m_0[i];
            if (d->m_8 != d->m_0)
                r = Func_100253f0(2, d->m_8, d->m_0, buf);
        }
        break;
    }
    case 1: {
        int buf[12];
        for (unsigned int i = 0; i < l->m_8; i++) {
            s_ED_delta *d = l->m_0[i];
            if (d->m_8 != d->m_0)
                r = Func_100253f0(1, d->m_8, d->m_0, buf);
        }
        break;
    }
    }
    return r;
}

// FUNCTION: GAME 0x100273b0
int c_ED_tracks::Remove(unsigned int idx, int type)
{
    if (idx >= Count(type))
        return -6;
    switch (type) {
    case 2:
        m_1d8.Remove(idx);
        delete m_1bc.m_0[idx];
        if (idx >= m_1bc.m_8)
            return 0;
        GAM_CopyMem(&m_1bc.m_0[idx], &m_1bc.m_0[idx + 1], m_1bc.m_8 * 4 - idx * 4);
        m_1bc.m_8--;
        GAM_ZeroMem(&m_1bc.m_0[m_1bc.m_8], 4);
        return m_1bc.m_8;
    case 1:
        m_1c8.Remove(idx);
        delete m_1b0.m_0[idx];
        if (idx >= m_1b0.m_8)
            return 0;
        GAM_CopyMem(&m_1b0.m_0[idx], &m_1b0.m_0[idx + 1], m_1b0.m_8 * 4 - idx * 4);
        m_1b0.m_8--;
        GAM_ZeroMem(&m_1b0.m_0[m_1b0.m_8], 4);
        return m_1b0.m_8;
    }
    return -1;
}

// FUNCTION: GAME 0x10025110
int c_ED_tracks::AddKey(s_ED_key *in, c_Vector3 *tan)
{
    unsigned int pos = 0;
    if (!in)
        return -7;
    if (Find(in->m_0, 1) != 0x80000001)
        return 0x80000001;
    s_ED_key *k = new s_ED_key;
    *k = *in;
    for (unsigned int i = 0; i < Count(1); i++)
        if (m_1b0.m_0[i]->m_0 < in->m_0)
            pos = i + 1;
    if (!m_1b0.Insert(pos, k))
        return -1;
    if (!tan) {
        c_Vector3 z;
        z.x = 0; z.y = 0; z.z = 0;
        if (m_1c8.Insert(pos, &in->m_4, &z)) {
            m_1c8.AutoTan(pos - 1);
            m_1c8.AutoTan(pos);
        }
    } else {
        m_1c8.Insert(pos, &in->m_4, tan);
    }
    m_1c8.Set3c(pos, in->m_2c);
    return pos;
}

// FUNCTION: GAME 0x10025b10
int c_ED_tracks::AddAng(s_ED_ang *in, c_Vector3 *tan)
{
    unsigned int pos = 0;
    if (!in)
        return -7;
    if (m_1a4 != 2)
        return -1;
    if (Find(in->m_0, 2) != 0x80000001)
        return 0x80000001;
    s_ED_ang *k = new s_ED_ang;
    *k = *in;
    for (unsigned int i = 0; i < Count(2); i++)
        if (m_1bc.m_0[i]->m_0 < in->m_0)
            pos = i + 1;
    if (!m_1bc.Insert(pos, k))
        return -1;
    if (!tan) {
        c_Vector3 z;
        z.x = 0; z.y = 0; z.z = 0;
        if (m_1d8.Insert(pos, &in->m_4, &z)) {
            m_1d8.AutoTan(pos - 1);
            m_1d8.AutoTan(pos);
        }
    } else
        m_1d8.Insert(pos, &in->m_4, tan);
    return pos;
}

inline c_Vector3 V_AddB(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline void ED_KeyAddTo(s_ED_key *a, s_ED_key *k)
{
    if (a && k) {
        a->m_28 = k->m_28 + a->m_28;
        a->m_4 = V_AddB(k->m_4, a->m_4);
        a->m_10 = V_AddB(k->m_10, a->m_10);
        a->m_1c = V_AddB(k->m_1c, a->m_1c);
    }
}

// FUNCTION: GAME 0x10024680
int c_ED_tracks::GetKey(int id, s_ED_key *out, int rel)
{
    if (!out)
        return -7;
    unsigned int i = Find(id, 1);
    if (i == 0x80000001)
        return 0x80000001;
    *out = *m_1b0.m_0[i];
    if (rel) {
        s_ED_key k;
        ED_KeyAddTo(out, GetBase(&k));
    }
    return 0;
}

// FUNCTION: GAME 0x10024d70
int c_ED_tracks::GetKeyAt(unsigned int idx, s_ED_key *out, int rel)
{
    if (!out)
        return -7;
    if (idx >= Count(1))
        return -6;
    *out = *m_1b0.m_0[idx];
    if (rel) {
        s_ED_key k;
        ED_KeyAddTo(out, GetBase(&k));
    }
    return 0;
}

struct s_ED_v3x : public c_Vector3 {
    c_Vector3 Sub(c_Vector3 b) const; // 0x100249b0
};
inline void ED_KeyDiff(s_ED_key *in, s_ED_key *k, s_ED_key *d)
{
    if (k && d) {
        d->m_28 = in->m_28 - k->m_28;
        d->m_4 = V_SubV(in->m_4, k->m_4);
        d->m_10 = V_SubV(in->m_10, k->m_10);
        d->m_1c = ((s_ED_v3x *)&in->m_1c)->Sub(k->m_1c);
        d->m_2c = in->m_2c;
    }
}

// FUNCTION: GAME 0x10024820
int c_ED_tracks::SetKey(int id, s_ED_key *in, int rel)
{
    if (!in)
        return -7;
    unsigned int i = Find(id, 1);
    if (i == 0x80000001)
        return 0x80000001;
    s_ED_key d;
    if (rel) {
        s_ED_key k;
        GetBase(&k);
        ED_KeyDiff(in, &k, &d);
    }
    d.m_0 = id;
    *m_1b0.m_0[i] = d;
    return 0;
}

inline c_Vector3 V_AddR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// STUB: GAME 0x10025980 stack slots of the two temporary vectors swapped
int c_ED_tracks::Project(c_Vector3 *p, c_Vector3 *out, int type)
{
    int r = 0;
    switch (type) {
    case 2: {
        s_ED_key k;
        c_Vector3 v, q;
        GetBase(&k);
        q.x = p->x - k.m_4.x;
        q.y = p->y - k.m_4.y;
        q.z = p->z - k.m_4.z;
        v = q;
        r = m_1d8.Nearest(&v, &q);
        if (r)
            *out = V_AddR(k.m_4, q);
        break;
    }
    case 1: {
        s_ED_key k;
        c_Vector3 v, q;
        GetBase(&k);
        q.x = p->x - k.m_4.x;
        q.y = p->y - k.m_4.y;
        q.z = p->z - k.m_4.z;
        v = q;
        r = m_1c8.Nearest(&v, &q);
        if (r)
            *out = V_AddR(k.m_4, q);
        break;
    }
    }
    return r;
}

// FUNCTION: GAME 0x100265c0
int c_ED_tracks::Sample(float t, s_ED_key *out)
{
    s_ED_key a, b;
    int f = ToFrame(t);
    int r1 = Near(f, &a, 1);
    if (r1 == 0x80000001)
        return r1;
    int r2 = Near(f, &b, 2);
    if (r2 == 0x80000001)
        return r2;
    if (r1 == 0x80000002) {
        if (r2 == r1) {
            GetBase(out);
            out->m_0 = f;
            return 0;
        }
        *out = b;
        out->m_0 = f;
        return 0;
    }
    if (r2 == 0x80000002) {
        *out = a;
        out->m_0 = f;
        return 0;
    }
    float ta = a.m_0 / m_19c;
    float tb = b.m_0 / m_19c;
    if (ta == tb)
        Sleep(0);
    Lerp(&a, &b, (t - ta) / (tb - ta), out);
    out->m_0 = f;
    return 0;
}

struct s_ED_slot8 { int m_0; int m_4; };
extern s_ED_slot8 *g_1022456c;
extern HWND g_1022432c;
inline c_ED_tracks *ED_ListSel(HWND h, int *outIdx)
{
    int i = SendDlgItemMessageA(h, 0x493, 0x19f, 0, 0);
    if (i == -1)
        return 0;
    if (outIdx)
        *outIdx = i;
    int r = SendDlgItemMessageA(h, 0x493, 0x199, i, 0);
    return (c_ED_tracks *)(r == -1 ? 0 : r);
}

// FUNCTION: GAME 0x1002b970
int ED_FillTimeline(HWND h, int type)
{
    int idx;
    c_ED_tracks *t = ED_ListSel(h, &idx);
    if (!t)
        return -8;
    int cur = t->m_130;
    SendDlgItemMessageA(h, 0x495, 0x800b, t->m_188, t->m_18c);
    SendDlgItemMessageA(h, 0x495, 0x8004, cur, 1);
    for (unsigned int i = 0; i < t->Count(type); i++)
        SendDlgItemMessageA(h, 0x495, 0x8008, t->GetId(i, type), 0);
    if (t->m_1a4 != 1 || type == 1)
        t->m_1a8 = type;
    if (g_1022456c[idx].m_4)
        CheckDlgButton(g_1022432c, 0x419, 1);
    else
        CheckDlgButton(g_1022432c, 0x419, 0);
    return 0;
}

struct s_DL_node { s_DL_node *m_next; s_DL_node *m_prev; int m_8; int m_c; void *m_10; int _14[2]; int m_1c; };
struct s_DL_list { unsigned int m_0; int _4; HANDLE m_8; int _c; int m_10; int _14; s_DL_node *m_18; s_DL_node *m_1c; };

// FUNCTION: GAME 0x10022110
int DL_Insert(s_DL_list *l, s_DL_node *n, int where, unsigned int data)
{
    int rc = 0;
    s_DL_node *p;
    switch (where) {
    case -1:
        n->m_next = l->m_18;
        n->m_prev = 0;
        if (l->m_18) {
            l->m_18->m_prev = n;
            l->m_18 = n;
        } else {
            l->m_1c = n;
            l->m_18 = n;
        }
        break;
    case -2:
        n->m_next = 0;
        n->m_prev = l->m_1c;
        if (l->m_1c) {
            l->m_1c->m_next = n;
            l->m_1c = n;
        } else {
            l->m_18 = n;
            l->m_1c = n;
        }
        break;
    case -4:
        p = l->m_18;
        rc = 3;
        while (p && rc) {
            if (p->m_10 == (void *)data) {
                n->m_next = p;
                n->m_prev = p->m_prev;
                p->m_prev = n;
                if (n->m_prev)
                    n->m_prev->m_next = n;
                else
                    l->m_18 = n;
                rc = 0;
            } else
                p = p->m_next;
        }
        break;
    case -3:
        p = l->m_18;
        rc = 3;
        while (p && rc) {
            if (p->m_10 == (void *)data) {
                n->m_next = p->m_next;
                n->m_prev = p;
                p->m_next = n;
                if (n->m_next)
                    n->m_next->m_prev = n;
                else
                    l->m_1c = n;
                rc = 0;
            } else
                p = p->m_next;
        }
        break;
    case -5:
        if (data > l->m_0) {
            rc = 0xd;
            break;
        }
        p = l->m_18;
        while (data > 0) {
            p = p->m_next;
            data--;
        }
        if (!p) {
            n->m_next = 0;
            n->m_prev = l->m_1c;
            if (l->m_1c)
                l->m_1c->m_next = n;
            else
                l->m_18 = n;
            l->m_1c = n;
        } else {
            n->m_next = p;
            n->m_prev = p->m_prev;
            if (p->m_prev)
                p->m_prev->m_next = n;
            else
                l->m_18 = n;
            p->m_prev = n;
        }
        break;
    default:
        rc = 7;
        break;
    }
    return rc;
}

class c_ED_drvW {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24();
    virtual HINSTANCE GetInst(); // +0x64
};
extern c_ED_drvW *g_1077748c;
extern char g_10224364[];
struct s_GUI_fileDlg {
    int m_save;
    int m_multi;
    HWND m_owner;
    HINSTANCE m_inst;
    const char *m_title;
    const char *m_filter;
    int m_filterIdx;
    const char *m_ext;
    const char *m_dir;
    char m_file[0x400];
};
int GUI_FileDialog(s_GUI_fileDlg *d); // 0x1002b780
int ED_LoadBA2(HWND h, char *file);   // 0x1002abc0
int ED_LoadBAnm(HWND h, char *file);  // 0x1002af70

// FUNCTION: GAME 0x1002aa70
int ED_ImportAnim(HWND h)
{
    s_GUI_fileDlg d;
    DWORD n;
    DWORD magic;
    d.m_inst = g_1077748c->GetInst();
    d.m_owner = h;
    d.m_dir = strlen(g_10224364) ? g_10224364 : NULL;
    d.m_filterIdx = 1;
    d.m_ext = "*.anm";
    d.m_filter = "Animation files (*.anm)\0*.anm\0All files (*.*)\0*.*\0";
    d.m_title = "Load...";
    d.m_save = 1;
    d.m_multi = 0;
    n = GUI_FileDialog(&d);
    if (!n)
        return -1;
    memcpy(g_10224364, d.m_file, n);
    HANDLE f = CreateFileA(d.m_file, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (f == INVALID_HANDLE_VALUE)
        return (int)f;
    ReadFile(f, &magic, 4, &n, 0);
    CloseHandle(f);
    switch (magic) {
    case '2_AB':
        return ED_LoadBAnm(h, d.m_file);
    case 'mnAB':
        return ED_LoadBA2(h, d.m_file);
    }
    return 0;
}

template <class T> class c_GAM_arr {
public:
    T *m_0;
    int m_4;
    int m_8;
    void Clear()
    {
        if (m_4 > 0) {
            GFREE(m_0);
            m_0 = 0;
            m_4 = 0;
        }
        m_8 = 0;
    }
};
class c_GAM_camDef {
public:
    float m_0;
    short m_4;
    short m_6;
    unsigned int m_8;
    unsigned int m_c;
    unsigned int m_10;
    unsigned int m_14;
    unsigned int m_18;
    int m_1c;
    short m_20;
    short m_22;
    short m_24;
    short m_26;
    c_Vector3 m_28;
    c_Vector3 m_34;
    c_Vector3 m_40;
    float m_4c;
    float m_50;
    float m_54;
    float m_58;
    short m_5c;
    c_GAM_arr<int> m_60;
    c_Vector3 m_6c;
    float m_78;
    float m_7c;
    int _80[25];
    int m_e4;
    void Calc()
    {
        m_6c = V_CrossV(m_34, m_40);
        m_78 = m_4 * m_0;
        m_7c = m_6 * m_78;
        m_e4 = 1;
    }
    c_GAM_camDef();
    void Set(float a0, short a4, short a6, unsigned int a8, unsigned int ac, unsigned int a10, unsigned int a14,
                 unsigned int a18, int a1c, short a20, short a22, short a24, short a26, const c_Vector3 &a28,
                 const c_Vector3 &a34, const c_Vector3 &a40, float a4c, float a50, float a54, float a58, short a5c);
    void Reset();
};

// FUNCTION: GAME 0x100a1540
c_GAM_camDef::c_GAM_camDef()
{
    m_0 = 1.0f;
    m_4 = 10;
    m_6 = 5;
    m_8 = 0xff808080;
    m_c = 0xffa0a0a0;
    m_10 = 0xffff0000;
    m_14 = 0xff00ff00;
    m_18 = 0xff0000ff;
    m_1c = 1;
    m_20 = 0;
    m_22 = 0;
    m_24 = 640;
    m_26 = 480;
    m_28.x = 0; m_28.y = 0; m_28.z = 0;
    m_34.x = 1.0f; m_34.y = 0; m_34.z = 0;
    m_40.x = 0; m_40.y = 0; m_40.z = 1.0f;
    m_4c = 0.25f;
    m_50 = 100.0f;
    m_54 = 0.36f;
    m_58 = 0.27f;
    m_60.m_0 = 0;
    m_60.m_4 = 0;
    m_60.m_8 = 0;
    m_5c = 0;
    Calc();
}

// FUNCTION: GAME 0x100a1670
void c_GAM_camDef::Set(float a0, short a4, short a6, unsigned int a8, unsigned int ac, unsigned int a10, unsigned int a14,
                 unsigned int a18, int a1c, short a20, short a22, short a24, short a26, const c_Vector3 &a28,
                 const c_Vector3 &a34, const c_Vector3 &a40, float a4c, float a50, float a54, float a58, short a5c)
{
    m_0 = a0;
    m_4 = a4;
    m_6 = a6;
    m_8 = a8;
    m_c = ac;
    m_10 = a10;
    m_14 = a14;
    m_18 = a18;
    m_1c = a1c;
    m_20 = a20;
    m_22 = a22;
    m_24 = a24;
    m_26 = a26;
    m_28 = a28;
    m_34 = a34;
    m_40 = a40;
    m_4c = a4c;
    m_50 = a50;
    m_54 = a54;
    m_58 = a58;
    m_60.m_0 = 0;
    m_60.m_4 = 0;
    m_60.m_8 = 0;
    m_5c = a5c;
    Calc();
}

// FUNCTION: GAME 0x100a1800
void c_GAM_camDef::Reset()
{
    m_0 = 1.0f;
    m_4 = 10;
    m_6 = 5;
    m_8 = 0xff808080;
    m_c = 0xffa0a0a0;
    m_10 = 0xffff0000;
    m_14 = 0xff00ff00;
    m_18 = 0xff0000ff;
    m_1c = 1;
    m_20 = 0;
    m_22 = 0;
    m_24 = 640;
    m_26 = 480;
    m_28.x = 0; m_28.y = 0; m_28.z = 0;
    m_34.x = 1.0f; m_34.y = 0; m_34.z = 0;
    m_40.x = 0; m_40.y = 0; m_40.z = 1.0f;
    m_4c = 0.25f;
    m_50 = 100.0f;
    m_54 = 0.36f;
    m_58 = 0.27f;
    if (m_60.m_4 > 0) {
        GFREE(m_60.m_0);
        m_60.m_0 = 0;
        m_60.m_4 = 0;
    }
    m_60.m_8 = 0;
    m_5c = 0;
    Calc();
}

struct s_GAM_slotE { int m_0; void *m_4; int m_8; int m_c; void **m_10; };
struct s_GAM_slotF { void *m_0; int _4[7]; };
class c_GAM_slotOwner {
public:
    int _000[257];
    int m_404;
    int _408[287];
    int m_884;
    int m_888;
    s_GAM_slotE *m_88c;
    int m_890;
    int m_894;
    s_GAM_slotF *m_898;
    int RemoveCur();
    int FreeAll();
};

// FUNCTION: GAME 0x100a5310
int c_GAM_slotOwner::RemoveCur()
{
    int i;
    for (i = 0; i < m_884; i++)
        if (m_88c[i].m_0 == m_404) {
    if (m_88c[i].m_4) {
        GFREE(m_88c[i].m_4);
        m_88c[i].m_4 = 0;
    }
    if (m_88c[i].m_8 > 0) {
        for (int j = 0; j < m_88c[i].m_c; j++) {
            GFREE(m_88c[i].m_10[j]);
            m_88c[i].m_10[j] = 0;
        }
        m_88c[i].m_c = 0;
        GFREE(m_88c[i].m_10);
        m_88c[i].m_10 = 0;
        m_88c[i].m_8 = 0;
    }
    m_88c[i].m_0 = -1;
    if (i < m_884 - 1)
        m_88c[i] = m_88c[m_884 - 1];
    m_884--;
    return 0;
        }
    return 0;
}

// FUNCTION: GAME 0x100a49d0
int c_GAM_slotOwner::FreeAll()
{
    int i;
    if (m_894 > 0) {
        for (i = 0; i < m_890; i++) {
            GFREE(m_898[i].m_0);
        }
        GFREE(m_898);
        m_898 = 0;
        m_894 = 0;
        m_890 = 0;
    }
    if (m_888 > 0) {
        for (i = 0; i < m_884; i++) {
            if (m_88c[i].m_4) {
                GFREE(m_88c[i].m_4);
                m_88c[i].m_4 = 0;
            }
            if (m_88c[i].m_8 > 0) {
                for (int j = 0; j < m_88c[i].m_c; j++) {
                    GFREE(m_88c[i].m_10[j]);
                    m_88c[i].m_10[j] = 0;
                }
                m_88c[i].m_c = 0;
                GFREE(m_88c[i].m_10);
                m_88c[i].m_10 = 0;
                m_88c[i].m_8 = 0;
            }
        }
        GFREE(m_88c);
        m_88c = 0;
        m_888 = 0;
        m_884 = 0;
    }
    return 0;
}

extern unsigned int g_102536e8;
extern unsigned int g_1039398c;
extern char *g_1022fc68;
struct s_int4 { int v; };
inline void WBuf_Add(const void *data, unsigned int len)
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

// FUNCTION: GAME 0x1007c5d0
void GAM_WBuf_Begin(int v)
{
    if (g_102536e8) {
        COM_message("ED_SCN2_Save_BeginB error");
        g_102536e8 = 0;
    }
    WBuf_Add(&v, 4);
    WBuf_Add(&v, 4);
}

class c_GAM_pl678D {
public:
    int _000[202];
    int m_328;
    void Func_101a5070(int i, int id, float t, float v); // 0x101a5070
    void Func_101a38e0(float a, int b);                  // 0x101a38e0
};
class c_GAM_plD {
public:
    int _000[50];
    int m_c8;
    int _0cc[186];
    int m_3b4;
    int _3b8[176];
    c_GAM_pl678D *m_678;
    int _67c[321];
    float m_b80;
    void SetMax_6e8(unsigned int id, float v); // 0x1017d8d0
};
class c_GAM_plList {
public:
    int _0[3];
    unsigned int m_c;
    c_GAM_plD **m_10;
    c_GAM_plD *m_14;
    void Shock(float k, int all);
};

// FUNCTION: GAME 0x100c7510
void c_GAM_plList::Shock(float k, int all)
{
    for (unsigned int i = 0; i < m_c; i++) {
        c_GAM_plD *p = m_10[i];
        if (!p->m_678)
            continue;
        if (p->m_678->m_328 && m_14 != p)
            continue;
        int mode = 2;
        float t;
        if (all)
            t = GAM_Rnd1() * 0.4f + 0.5f;
        else if (m_14 == p) {
            t = 0;
            m_14->SetMax_6e8(100, 8.0f);
            mode = 1;
        } else
            t = GAM_Rnd1() * 1.5f + 2.0f;
        float v = (GAM_Rnd1() * 0.3f + 1.0f) * k;
        if (t != 0.0f)
            m_10[i]->m_678->Func_101a5070(1, 1, t, v);
        else
            m_10[i]->m_678->Func_101a38e0(v, mode);
    }
}

class c_GAM_bodyT {
public:
    c_Vector3 GetPos(); // 0x1018b9a0
};
extern c_GAM_bodyT *g_1080d458;
extern int g_1020da7c;
extern int g_10777d2c;
extern float g_106b457c;
void *SC_P_GetBySideGroupMember(int a, int b, int c);             // 0x101badf0
void SC_P_GetPos(void *o, c_Vector3 *p);             // 0x101ba150
struct s_GAM_triple { int m_0; int m_4; void *m_8; void *m_c; void *m_10;
    void Release() { GFREE(m_8); GFREE(m_c); GFREE(m_10); m_0 = 0; }
};
class c_GAM_ruleD {
public:
    int _000[170];
    int m_2a8;
    int _2ac[382];
    s_GAM_triple m_8a4[1];
    int CanLeave(c_GAM_plD *p);
    void SetTriple(int idx, void *a, void *b, void *c, int n);
};

// FUNCTION: GAME 0x100c5b60
int c_GAM_ruleD::CanLeave(c_GAM_plD *p)
{
    if (g_1020da7c == 2) {
        if (m_2a8 && g_10777d2c != 7 && g_106b457c <= 0.0f && g_1080d458) {
            void *o = SC_P_GetBySideGroupMember(0, 0, 4);
            if (o) {
                c_Vector3 v;
                SC_P_GetPos(o, &v);
                if (V_Dist(v, g_1080d458->GetPos()) <= 15.0f)
                    return 1;
            }
        }
    } else if ((p->m_c8 & 0x20000000) && p->m_b80 <= 0.0f && p->m_3b4 == 0x3c)
        return 1;
    return 0;
}

// FUNCTION: GAME 0x100c7c70
void c_GAM_ruleD::SetTriple(int idx, void *a, void *b, void *c, int n)
{
    m_8a4[idx].Release();
    m_8a4[idx].m_0 = n;
    m_8a4[idx].m_4 = n;
    m_8a4[idx].m_8 = HeapAlloc(g_1077774c, 0, n * 20);
    memcpy(m_8a4[idx].m_8, a, n * 20);
    m_8a4[idx].m_c = HeapAlloc(g_1077774c, 0, n * 4);
    memcpy(m_8a4[idx].m_c, b, n * 4);
    m_8a4[idx].m_10 = HeapAlloc(g_1077774c, 0, n * 4);
    memcpy(m_8a4[idx].m_10, c, n * 4);
}

extern float g_102032f8[2];
extern float g_10203300[2];
extern float g_10203308[2];
extern float g_10203310[2];
struct s_WEA_part {
    c_Vector3 m_0;
    float m_c;
    float m_10;
    float m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
};
inline float GAM_RndRange(float a, float b)
{
    float t = (rand() % 1001) * 0.001f;
    return t * (b - a) + a;
}

// FUNCTION: GAME 0x100bd630
int WEA_InitPart(s_WEA_part *e, const c_Vector3 *pos, float r, int a4, int type, int a6, int a7, int a8, float b, float c)
{
    if (type >= 0 && type < 2) {
        e->m_30 = type;
        e->m_0 = *pos;
        e->m_c = r;
        e->m_10 = c > r ? c : GAM_RndRange(g_102032f8[type], g_10203300[type]);
        e->m_14 = b > r ? b : GAM_RndRange(g_10203308[e->m_30], g_10203310[e->m_30]);
        e->m_28 = a4;
        e->m_24 = 0;
        e->m_34 = 0;
        e->m_18 = 0;
        e->m_20 = 0;
        e->m_38 = a6;
        e->m_1c = a7;
        e->m_2c = a8 == 1 ? 2 : 0;
        return 0;
    }
    return -1;
}

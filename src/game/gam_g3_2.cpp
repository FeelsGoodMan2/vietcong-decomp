// Group 2 (TODO_1): ED_InitVars (1004c5b0 + jump table pieces) and GAM_1009b5d0 (1009b5d0).
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;
    c_Vector3 operator-(c_Vector3 b) const
    {
        c_Vector3 r;
        r.x = x - b.x;
        r.y = y - b.y;
        r.z = z - b.z;
        return r;
    }
};

struct s_MAT44 {
    float m[4][4];
};

struct s_sphere {
    c_Vector3 pos;
    float rad;
};

struct _parsed_buffer_t {
    int m[0x86];
};

struct s_NOD;
class c_POS;

__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long size);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long f, void *p);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *p, c_POS *pos, unsigned long f);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) int REN_sphere_visible_planes(s_sphere *sp, int planes);
__declspec(dllimport) int COM_IFB_Init(_parsed_buffer_t *b, char *file);
__declspec(dllimport) int COM_IFB_GetNthGroup(_parsed_buffer_t *b, int i, char *out, int n);
__declspec(dllimport) int COM_IFB_GetGroupNthKey(_parsed_buffer_t *b, const char *g, int i, char *out, int n);
__declspec(dllimport) int COM_IFB_GetGroupKeyNthParam(_parsed_buffer_t *b, const char *g, const char *k, int i, char *out, int n);
__declspec(dllimport) void COM_IFB_Release(_parsed_buffer_t *b);

// ---- 1004c5b0 ED_InitVars --------------------------------------------------
extern char g_1022cd40[0x100];
extern int g_106a2bf8[10];
extern int g_106a2c20, g_106a2c24, g_106a2c28, g_106a2c2c, g_106a2c30, g_106a2c34, g_106a2c38, g_106a2c3c, g_106a2c40, g_106a2c44, g_106a2c48;
extern int g_1022cb18[2][23];
extern int g_101fbdf8;
extern int g_101fbffc;
extern float g_101fc004;
extern int g_1080d608;

// STUB: GAME 0x1004c5b0 95.7% register choice in case 7/8 and init store order
void ED_InitVars()
{
    unsigned int i;
    strcpy(g_1022cd40, "gfx\\scenes");
    g_106a2c48 = 1;
    for (i = 0; i < 10; i++)
        g_106a2bf8[i] = 1;
    g_106a2c20 = 0;
    g_106a2c24 = 1;
    g_106a2c28 = 0;
    g_106a2c2c = 1;
    g_106a2c34 = 1;
    g_106a2c38 = 1;
    g_106a2c30 = 1;
    if (BF_FileExist("cfg\\edit.cfg")) {
        void *f = BF_FileOpen("cfg\\edit.cfg", 0);
        unsigned int ver;
        BF_FileRead(f, &ver, 4);
        g_106a2c3c = !g_101fbdf8;
        g_106a2c40 = (int)(g_101fc004 * (1.0f / 60.0f));
        g_106a2c44 = g_101fbffc;
        switch (ver) {
        case 1: {
            BF_FileRead(f, g_1022cd40, 0x100);
            for (i = 0; i < 10; i++)
                BF_FileRead(f, &g_106a2bf8[i], 4);
            BF_FileRead(f, &g_106a2c24, 4);
            i = 0xffffffff;
            BF_FileRead(f, &i, 4);
            for (unsigned int k = 0; k < 23; k++)
                g_1022cb18[1][k] = g_1022cb18[0][k] = (1 << k) & i;
            break;
        }
        case 2: {
            BF_FileRead(f, g_1022cd40, 0x100);
            for (i = 0; i < 10; i++)
                BF_FileRead(f, &g_106a2bf8[i], 4);
            BF_FileRead(f, &g_106a2c24, 4);
            BF_FileRead(f, &g_106a2c28, 4);
            i = 0xffffffff;
            BF_FileRead(f, &i, 4);
            for (unsigned int k = 0; k < 23; k++)
                g_1022cb18[1][k] = g_1022cb18[0][k] = (1 << k) & i;
            break;
        }
        case 3: {
            BF_FileRead(f, g_1022cd40, 0x100);
            for (i = 0; i < 10; i++)
                BF_FileRead(f, &g_106a2bf8[i], 4);
            BF_FileRead(f, &g_106a2c24, 4);
            BF_FileRead(f, &g_106a2c2c, 4);
            BF_FileRead(f, &g_106a2c28, 4);
            i = 0xffffffff;
            BF_FileRead(f, &i, 4);
            for (unsigned int k = 0; k < 23; k++)
                g_1022cb18[1][k] = g_1022cb18[0][k] = (1 << k) & i;
            break;
        }
        case 4: {
            BF_FileRead(f, g_1022cd40, 0x100);
            for (i = 0; i < 10; i++)
                BF_FileRead(f, &g_106a2bf8[i], 4);
            BF_FileRead(f, &g_106a2c24, 4);
            BF_FileRead(f, &g_106a2c2c, 4);
            BF_FileRead(f, &g_106a2c28, 4);
            BF_FileRead(f, &g_106a2c30, 4);
            i = 0xffffffff;
            BF_FileRead(f, &i, 4);
            for (unsigned int k = 0; k < 23; k++)
                g_1022cb18[1][k] = g_1022cb18[0][k] = (1 << k) & i;
            break;
        }
        case 5: {
            BF_FileRead(f, g_1022cd40, 0x100);
            for (i = 0; i < 10; i++)
                BF_FileRead(f, &g_106a2bf8[i], 4);
            BF_FileRead(f, &g_106a2c24, 4);
            BF_FileRead(f, &g_106a2c2c, 4);
            BF_FileRead(f, &g_106a2c28, 4);
            BF_FileRead(f, &g_106a2c30, 4);
            BF_FileRead(f, &g_106a2c34, 4);
            i = 0xffffffff;
            BF_FileRead(f, &i, 4);
            for (unsigned int k = 0; k < 23; k++)
                g_1022cb18[1][k] = g_1022cb18[0][k] = (1 << k) & i;
            break;
        }
        case 6: {
            BF_FileRead(f, g_1022cd40, 0x100);
            for (i = 0; i < 10; i++)
                BF_FileRead(f, &g_106a2bf8[i], 4);
            BF_FileRead(f, &g_106a2c24, 4);
            BF_FileRead(f, &g_106a2c2c, 4);
            BF_FileRead(f, &g_106a2c28, 4);
            BF_FileRead(f, &g_106a2c30, 4);
            BF_FileRead(f, &g_106a2c34, 4);
            BF_FileRead(f, &g_106a2c38, 4);
            i = 0xffffffff;
            BF_FileRead(f, &i, 4);
            for (unsigned int k = 0; k < 23; k++)
                g_1022cb18[1][k] = g_1022cb18[0][k] = (1 << k) & i;
            break;
        }
        case 7: {
            BF_FileRead(f, g_1022cd40, 0x100);
            for (i = 0; i < 10; i++)
                BF_FileRead(f, &g_106a2bf8[i], 4);
            BF_FileRead(f, &g_106a2c24, 4);
            BF_FileRead(f, &g_106a2c2c, 4);
            BF_FileRead(f, &g_106a2c28, 4);
            BF_FileRead(f, &g_106a2c30, 4);
            BF_FileRead(f, &g_106a2c34, 4);
            BF_FileRead(f, &g_106a2c38, 4);
            i = 0xffffffff;
            BF_FileRead(f, &i, 4);
            for (unsigned int k = 0; k < 23; k++)
                g_1022cb18[1][k] = g_1022cb18[0][k] = (1 << k) & i;
            BF_FileRead(f, &g_106a2c3c, 4);
            BF_FileRead(f, &g_106a2c40, 4);
            BF_FileRead(f, &g_106a2c44, 4);
            g_101fc004 = g_106a2c40 * 60.0f;
            g_101fbffc = g_106a2c44;
            g_101fbdf8 = !g_106a2c3c;
            break;
        }
        case 8: {
            BF_FileRead(f, g_1022cd40, 0x100);
            for (i = 0; i < 10; i++)
                BF_FileRead(f, &g_106a2bf8[i], 4);
            BF_FileRead(f, &g_106a2c20, 4);
            BF_FileRead(f, &g_106a2c24, 4);
            BF_FileRead(f, &g_106a2c2c, 4);
            BF_FileRead(f, &g_106a2c28, 4);
            BF_FileRead(f, &g_106a2c30, 4);
            BF_FileRead(f, &g_106a2c34, 4);
            BF_FileRead(f, &g_106a2c38, 4);
            i = 0xffffffff;
            BF_FileRead(f, &i, 4);
            for (unsigned int k = 0; k < 23; k++)
                g_1022cb18[1][k] = g_1022cb18[0][k] = (1 << k) & i;
            BF_FileRead(f, &g_106a2c3c, 4);
            BF_FileRead(f, &g_106a2c40, 4);
            BF_FileRead(f, &g_106a2c44, 4);
            g_101fc004 = g_106a2c40 * 60.0f;
            g_101fbffc = g_106a2c44;
            g_101fbdf8 = !g_106a2c3c;
            break;
        }
        }
        g_1080d608 = g_106a2c30;
        BF_FileClose(f);
        g_106a2c28 = 0;
    }
}

// ---- 1009b5d0 GAM_1009b5d0 -------------------------------------------------
extern HANDLE g_1077774c;

struct s_CAM_info {
    c_Vector3 pos;
    int _0c[5];
    float m_20;
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv7 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual void C4(); virtual void C5(); virtual void C6(); virtual void C7();
    virtual s_CAM_info *GetCam();                   // +0x70
};

class c_POS {
public:
    s_MAT44 GetWorld();                             // 0x10032ee0
    int IsDirty();                                  // 0x100332c0
    void SetParent(c_POS *p);                       // 0x10042600
    void Remove(unsigned int *child);               // 0x10042730
    void AddDep(unsigned int *child);               // 0x10083e30
    void GetScale(c_Vector3 *out);                  // 0x10087ba0
    void AddDepInline(unsigned int *f)
    {
        if (f) {
            unsigned int old = m_nDeps;
            m_nDeps = old + 1;
            unsigned int **p = (unsigned int **)HeapAlloc(g_1077774c, 0, m_nDeps * 4);
            if (m_deps) {
                memcpy(p, m_deps, old * 4);
                if (m_deps) {
                    HeapFree(g_1077774c, 0, m_deps);
                    m_deps = 0;
                }
            }
            m_deps = p;
            m_deps[old] = f;
        }
        m_refCnt++;
    }
    c_POS *m_parent;
    unsigned int m_nDeps;
    unsigned int **m_deps;
    s_MAT44 m_world;
    c_Vector3 m_scale;
    float m_maxScale;
    void *m_trs;
    int m_refCnt;
    unsigned int m_flags;
};

struct s_REN_bound {
    c_Vector3 m_0;
    c_Vector3 m_c;
    float m_18;
    c_POS *m_1c;
    unsigned int m_20;
};

class c_REN_obj {
public:
    virtual void Render();                          // +0x0
    int _04[2];
    s_REN_bound *m_c;
};

struct s_NOD {
    s_NOD *m_0;
    c_POS *m_4;
    char m_8[0x40];
    int _48[4];
    unsigned int m_58;
    float m_5c;
    int _60[2];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    void *m_80;
};

struct s_ED_slot {
    int _00[2];
    s_NOD *m_8;
};

struct s_MP_helper {
    int m_0;
    int m_4;
    int m_8;
};

struct s_GAM_nodPair {
    s_NOD *m_00;
    s_NOD *m_04;
    char m_08[0x200];
};

class c_ED_pairSet {
public:
    void Render(int idx, c_POS *pos);               // 0x1009be40
    s_GAM_nodPair *m_arr;
    int m_count;
    int m_cap;
    int m_grow;
};

class c_GAM_wmodel {
public:
    void Load(int a);                               // 0x100ca360
    int m_0;
    int m_4;
    char *m_8;
    s_NOD *m_c;
    int _10[7];
};

c_Vector3 ED_TransformPoint(c_Vector3 *p, s_MAT44 *m); // 0x1004e0f0
void GAM_RenderNodeRec(s_NOD *n);                      // 0x1009b380

extern int g_10777858;
extern c_GAM_drv7 *g_1077748c;
extern s_ED_slot **g_1022fc94;
extern unsigned int g_1022fc98;
extern int g_1054c54c;
extern s_NOD *g_106ab3cc[0xe6];
extern c_GAM_wmodel g_106bf1a8[0xe6];
extern c_ED_pairSet g_106ab3b8;

static inline c_Vector3 GetMatPos(s_MAT44 *m)
{
    c_Vector3 v;
    if (!m) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        return v;
    }
    float inv = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * inv;
    v.y = m->m[3][1] * inv;
    v.z = m->m[3][2] * inv;
    return v;
}

static inline int PairSet_Add(char *name)
{
    int freeIdx = -1;
    int i;
    for (i = 0; i < g_106ab3b8.m_count; i++) {
        if (g_106ab3b8.m_arr[i].m_00) {
            if (!_stricmp(g_106ab3b8.m_arr[i].m_08, name))
                return i;
        } else if (freeIdx == -1) {
            freeIdx = i;
        }
    }
    if (freeIdx == -1) {
        if (g_106ab3b8.m_count == g_106ab3b8.m_cap) {
            g_106ab3b8.m_cap += g_106ab3b8.m_grow;
            if (!g_106ab3b8.m_arr) {
                g_106ab3b8.m_arr = (s_GAM_nodPair *)HeapAlloc(g_1077774c, 0, g_106ab3b8.m_cap * sizeof(s_GAM_nodPair));
                if (!g_106ab3b8.m_arr)
                    return -3;
            } else {
                s_GAM_nodPair *p = (s_GAM_nodPair *)HeapAlloc(g_1077774c, 0, g_106ab3b8.m_cap * sizeof(s_GAM_nodPair));
                if (!p)
                    return -4;
                memcpy(p, g_106ab3b8.m_arr, g_106ab3b8.m_count * sizeof(s_GAM_nodPair));
                if (g_106ab3b8.m_arr)
                    HeapFree(g_1077774c, 0, g_106ab3b8.m_arr);
                g_106ab3b8.m_arr = p;
            }
        }
        freeIdx = g_106ab3b8.m_count;
    }
    g_106ab3b8.m_arr[freeIdx].m_00 = BES_Load(name, 0, 0);
    if (!g_106ab3b8.m_arr[freeIdx].m_00)
        return -1;
    g_106ab3b8.m_arr[freeIdx].m_04 = BES_NOD_Duplicate(g_106ab3b8.m_arr[freeIdx].m_00, 0, 0, 0);
    if (!g_106ab3b8.m_arr[freeIdx].m_04) {
        BES_ReleaseNOD(g_106ab3b8.m_arr[freeIdx].m_00);
        g_106ab3b8.m_arr[freeIdx].m_00 = 0;
        return -2;
    }
    strcpy(g_106ab3b8.m_arr[freeIdx].m_08, name);
    if (freeIdx == g_106ab3b8.m_count)
        g_106ab3b8.m_count++;
    return freeIdx;
}

static inline void PairSet_RenderInline(int idx, c_POS *pos)
{
    if (idx < 0 || idx >= g_106ab3b8.m_count)
        return;
    if (!pos && !g_106ab3b8.m_arr[idx].m_04->m_4->m_parent) {
        GAM_RenderNodeRec(g_106ab3b8.m_arr[idx].m_04);
        return;
    }
    c_POS *old = g_106ab3b8.m_arr[idx].m_04->m_4->m_parent;
    g_106ab3b8.m_arr[idx].m_04->m_4->SetParent(pos);
    g_106ab3b8.m_arr[idx].m_04->m_4->m_flags |= 4;
    GAM_RenderNodeRec(g_106ab3b8.m_arr[idx].m_04);
    g_106ab3b8.m_arr[idx].m_04->m_4->SetParent(old);
}

// STUB: GAME 0x1009b5d0 frame matches 0x648; loop head/register allocation differs
void GAM_1009b5d0()
{
    if (g_10777858 != 1)
        return;
    for (unsigned int i = 1; i < g_1022fc98; i++) {
        if (!g_1022fc94[i] || !g_1022fc94[i]->m_8)
            continue;
        s_NOD *nod = g_1022fc94[i]->m_8;
        if (g_1022cb18[0][20] && g_1054c54c == 1 && nod->m_7c == 0x13) {
            if (nod->m_5c > 0.0f) {
                c_POS *p = nod->m_4;
                p->GetWorld();
                c_Vector3 pos = GetMatPos(&p->m_world);
                c_Vector3 diff = pos - g_1077748c->GetCam()->pos;
                float d2 = (diff.z * diff.z + diff.y * diff.y + diff.x * diff.x) * g_1077748c->GetCam()->m_20;
                if (d2 > g_1022fc94[i]->m_8->m_5c)
                    continue;
            }
            int *data = (int *)nod->m_80;
            int id = *data;
            if (!g_106bf1a8[id].m_4)
                continue;
            g_106bf1a8[id].Load(id);
            if (!g_106ab3cc[*data])
                g_106ab3cc[*data] = BES_NOD_Duplicate(g_106bf1a8[*data].m_c, 0, 0, 0);
            if (!g_106ab3cc[*data])
                continue;
            c_POS *mpos = g_106ab3cc[*data]->m_4;
            c_POS *oldParent = mpos->m_parent;
            c_POS *newParent = g_1022fc94[i]->m_8->m_4;
            if (oldParent)
                oldParent->Remove(&mpos->m_flags);
            mpos->m_parent = newParent;
            if (newParent)
                newParent->AddDep(&mpos->m_flags);
            g_106ab3cc[*data]->m_4->m_flags |= 4;
            s_NOD *mnod = g_106ab3cc[*data];
            if (mnod->m_7c == 1) {
                c_REN_obj *o = (c_REN_obj *)mnod->m_80;
                s_REN_bound *b = o->m_c;
                if ((b->m_20 & 4) || b->m_1c->IsDirty()) {
                    b->m_20 &= ~4;
                    c_POS *bp = b->m_1c;
                    bp->GetWorld();
                    b->m_c = ED_TransformPoint(&b->m_0, &bp->m_world);
                }
                s_sphere sp;
                sp.pos = b->m_c;
                s_REN_bound *b2 = o->m_c;
                c_POS *bp2 = b2->m_1c;
                bp2->GetScale(0);
                sp.rad = bp2->m_maxScale * b2->m_18;
                if (REN_sphere_visible_planes(&sp, 6))
                    o->Render();
            }
            for (unsigned int j = 0; j < mnod->m_68; j++)
                GAM_RenderNodeRec(mnod->m_6c[j]);
            c_POS *mpos2 = g_106ab3cc[*data]->m_4;
            if (mpos2->m_parent)
                mpos2->m_parent->Remove(&mpos2->m_flags);
            mpos2->m_parent = oldParent;
            if (oldParent)
                oldParent->AddDepInline(&mpos2->m_flags);
        } else if (g_1022cb18[0][18] && nod->m_7c == 0x103) {
            if (nod->m_5c > 0.0f) {
                c_POS *p = nod->m_4;
                p->GetWorld();
                c_Vector3 pos = GetMatPos(&p->m_world);
                c_Vector3 diff = pos - g_1077748c->GetCam()->pos;
                float d2 = (diff.z * diff.z + diff.y * diff.y + diff.x * diff.x) * g_1077748c->GetCam()->m_20;
                if (d2 > g_1022fc94[i]->m_8->m_5c)
                    continue;
            }
            s_MP_helper *h = (s_MP_helper *)nod->m_80;
            if (h->m_8 >= 0 || h->m_8 == -999) {
                g_106ab3b8.Render(h->m_8, nod->m_4);
            } else {
                _parsed_buffer_t pb;
                char grp[0x80];
                char key[0x80];
                char param[0x200];
                if (COM_IFB_Init(&pb, "dev\\editor\\mp_helpers.ini") != 1)
                    continue;
                if (!COM_IFB_GetNthGroup(&pb, h->m_0 - 1, grp, 0x7f)) {
                    COM_IFB_Release(&pb);
                    continue;
                }
                if (!COM_IFB_GetGroupNthKey(&pb, grp, h->m_4 - 1, key, 0x7f)) {
                    COM_IFB_Release(&pb);
                    continue;
                }
                if (!COM_IFB_GetGroupKeyNthParam(&pb, grp, key, 0, param, 0x1ff)) {
                    COM_IFB_Release(&pb);
                    continue;
                }
                COM_IFB_Release(&pb);
                if (!_stricmp(param, "null"))
                    h->m_8 = -999;
                else
                    h->m_8 = PairSet_Add(param);
                if (h->m_8 > 0)
                    PairSet_RenderInline(h->m_8, g_1022fc94[i]->m_8->m_4);
            }
        }
    }
}

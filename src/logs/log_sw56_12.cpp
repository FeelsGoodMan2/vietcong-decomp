// logs.dll: lightmapper, packing of one node's faces into lightmap pages.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;
extern char g_102411a0[];

struct s_LMG_app {
    int _00[11];
    float m_2c;                 // +0x2c
    int _30[7];
    ulong m_flags;              // +0x4c
    int _50[11];
    float m_7c;                 // +0x7c
    float m_80;                 // +0x80
    ulong m_84;                 // +0x84
    ulong m_88;                 // +0x88
    int _8c[29];
    HWND m_100;                 // +0x100
    int _104[6];
    int m_11c;                  // +0x11c
    int m_120;
    int m_124;                  // +0x124
    int _128[2];
    char m_130[512];            // +0x130
};
extern s_LMG_app *g_10372924;

struct s_LM_name {
    int _00[2];
    char m_name[260];           // +0x08
};
struct s_LM_mesh {
    int _00[2];
    s_LM_name *m_8;             // +0x08
};
struct s_LM_node {
    int _00[6];
    s_LM_mesh *m_18;            // +0x18
    int _1c[9];
    float m_40;                 // +0x40
};

struct s_UWpatch {
    ulong m_flags;              // +0x00
    int _04[55];
    int m_e0;                   // +0xe0
    int m_e4;                   // +0xe4
    int m_e8;                   // +0xe8
    int m_ec;                   // +0xec
    int _f0[3];
    int m_fc;                   // +0xfc
    int m_100;                  // +0x100
    int _104[6];
    float m_11c;                // +0x11c
    float m_120;                // +0x120
    float m_124;                // +0x124
    float m_128;                // +0x128
    float m_12c;                // +0x12c
    float m_130;                // +0x130
    int _134;
    s_LM_node *m_138;           // +0x138
    int _13c[4];
    int m_14c;                  // +0x14c
    int _150[6];
};

struct s_UWgroup {
    int m_n;                    // +0x00
    void *m_items;              // +0x04
};

struct s_LM_link {
    int m_0;                    // +0x00
    int m_4;                    // +0x04
    int m_8;                    // +0x08
    int m_c;                    // +0x0c
};

struct s_LM_pairs {
    int m_0;                    // +0x00
    unsigned int m_n;           // +0x04
    s_UWpatch **m_8;            // +0x08
    int *m_c;                   // +0x0c
};

class c_LM_groups {
public:
    unsigned int m_nGroups;     // +0x00
    unsigned int m_4;           // +0x04
    s_LM_pairs *m_groups;       // +0x08
    unsigned int m_n;           // +0x0c
    s_UWgroup *m_a;             // +0x10
    int *m_b;                   // +0x14

    c_LM_groups() { memset(this, 0, sizeof(*this)); }
    ~c_LM_groups()
    {
        ReleaseGroups();
        ReleasePairs();
    }
    void ReleaseGroups(); // 0x1006f0e0
    void ReleasePairs(); // 0x1006f060
    void Round(); // 0x1006ef10
};

class c_UWmap {
public:
    void *m_0;
    int m_04[8];
    c_UWmap(); // 0x1011f0f0
    void Release(); // 0x1011f110
    int CreateFit(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b); // 0x1011f3d0
};

class c_LM_packer {
public:
    void *m_0;
    int m_04[17];
    c_LM_packer() { m_0 = 0; }
    void M_1004f420(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b, int c); // 0x1004f420
};

void LOG_1006f590(); // 0x1006f590
void LOG_1007a150(void **a, void **b, s_UWpatch *faces, int n); // 0x1007a150
int LOG_10079ea0(void *a, s_UWpatch *faces, int n); // 0x10079ea0
void LOG_1007a760(c_LM_groups *out, c_LM_groups *in, float scale, s_UWpatch *faces, int n); // 0x1007a760
float LOG_10078610(s_UWpatch *src, s_UWpatch *dst, float k, int flag); // 0x10078610
int LOG_1007a4c0(s_UWpatch *f, int *out, int a, int b, s_UWpatch **list, int n); // 0x1007a4c0
int LOG_1007a6d0(int e, s_LM_pairs *p); // 0x1007a6d0
void LOG_1007a580(); // 0x1007a580
int LOG_10078ef0(s_UWpatch *src, s_UWpatch *dst); // 0x10078ef0
int LOG_10078390(s_UWpatch *f, float k); // 0x10078390

// STUB: LOGS 0x1007ae50 complete logic; register and stack slot allocation
int LOG_1007ae50(int firstPage, s_UWpatch *faces, unsigned int n)
{
    float scale = faces->m_138->m_40;
    if (g_10372924->m_100) {
        g_10372924->m_7c = 32000.0f / (float)(n ? n : 1);
        SendMessageA(GetDlgItem(g_10372924->m_100, 0x477), 0x401, 0, 0x7d000000);
    }
    if (g_10372924->m_100) {
        g_10372924->m_84 = 0;
        SendMessageA(GetDlgItem(g_10372924->m_100, 0x477), 0x402, 0, 0);
    }
    char *name = faces->m_138->m_18->m_8->m_name;
    if (!name)
        sprintf(g_10372924->m_130, "Sorting: %d faces (unnamed node)", n);
    else
        sprintf(g_10372924->m_130, "Sorting: %d faces (%s)", n, name);
    SendDlgItemMessageA(g_10372924->m_100, 0x456, 0x180, 0, (LPARAM)g_10372924->m_130);
    int count = SendDlgItemMessageA(g_10372924->m_100, 0x456, 0x18b, 0, (LPARAM)g_10372924->m_130);
    if (count != -1 && count > 0)
        SendDlgItemMessageA(g_10372924->m_100, 0x456, 0x186, count - 1, 0);
    LOG_1006f590();
    void *h44;
    void *h54;
    LOG_1007a150(&h44, &h54, faces, n);
    s_UWpatch *tmp = (s_UWpatch *)operator new(n * sizeof(s_UWpatch));
    int *ids = (int *)operator new(n * 4);
    memset(ids, -1, n * 4);
    unsigned int i;
    for (i = 0; i < n; i++) {
        faces[i].m_flags &= 0xfffff9ff;
        faces[i].m_100 = -1;
    }
    int pages = 0;
    unsigned int total = 0;
    int placed = -1;
    int fails = 0;
    c_LM_groups *a = new c_LM_groups;
    c_LM_groups *b = new c_LM_groups;
    unsigned int g2 = 0;
    int cnt = LOG_10079ea0(h44, faces, n);
    if (cnt) {
        a->ReleaseGroups();
        a->m_nGroups = cnt;
        a->m_groups = (s_LM_pairs *)HeapAlloc(g_110cb9f0, 0, cnt * sizeof(s_LM_pairs));
        memset(a->m_groups, 0, cnt * sizeof(s_LM_pairs));
        for (g2 = 0; g2 < a->m_nGroups; g2++) {
            s_LM_pairs *e = &a->m_groups[g2];
            for (unsigned int pass = 0; pass < 2; pass++) {
                if (pass) {
                    e->m_8 = (s_UWpatch **)HeapAlloc(g_110cb9f0, 0, e->m_n * 4);
                    e->m_c = (int *)HeapAlloc(g_110cb9f0, 0, e->m_n * 4);
                } else {
                    e->m_n = 0;
                }
                int w = 0;
                for (unsigned int j = 0; j < n; j++) {
                    if ((!(g_10372924->m_flags & 0x40000000) || (faces[j].m_flags & 0x10))
                        && faces[j].m_ec == (int)g2) {
                        if (pass) {
                            e->m_8[w] = &faces[j];
                            e->m_c[w] = j;
                            w++;
                        } else {
                            e->m_n++;
                        }
                    }
                }
            }
        }
    }
    LOG_1007a760(b, a, scale, faces, n);
    if (a)
        delete a;
    int more = 1;
    do {
        float area = 0;
        unsigned int k = 0;
        if (b->m_4 < b->m_nGroups) {
            int changed;
            do {
                unsigned int nUse = 0;
                k = 0;
                if (b->m_nGroups) {
                    ulong onlyMarked = g_10372924->m_flags & 0x40000000;
                    for (i = 0; i < b->m_nGroups; i++) {
                        if (onlyMarked) {
                            s_LM_pairs *e = &b->m_groups[i];
                            for (unsigned int j = 0; j < e->m_n; j++) {
                                if ((e->m_8[j]->m_flags & 0x10) && !(e->m_8[0]->m_flags & 0x400)) {
                                    nUse++;
                                    break;
                                }
                            }
                        } else if (!(b->m_groups[i].m_8[0]->m_flags & 0x400)) {
                            nUse++;
                        }
                    }
                }
                b->ReleasePairs();
                if (nUse) {
                    b->m_a = (s_UWgroup *)HeapAlloc(g_110cb9f0, 0, nUse * 8);
                    b->m_b = (int *)HeapAlloc(g_110cb9f0, 0, nUse * 4);
                    memset(b->m_a, 0, nUse * 8);
                    memset(b->m_b, 0, nUse * 4);
                }
                b->m_n = nUse;
                s_UWgroup *pr = b->m_a;
                g2 = 0;
                for (i = 0; i < b->m_nGroups; i++) {
                    s_LM_pairs *e = &b->m_groups[i];
                    if (b->m_groups[i].m_8[0]->m_flags & 0x400)
                        continue;
                    pr->m_items = HeapAlloc(g_110cb9f0, 0, e->m_n * sizeof(s_LM_link));
                    b->m_b[g2] = i;
                    for (unsigned int j = 0; j < e->m_n; j++) {
                        e->m_8[j]->m_100 = -1;
                        area += LOG_10078610(e->m_8[j], &tmp[k], scale, 1);
                        e->m_8[j]->m_fc = k;
                        ids[k] = e->m_c[j];
                        e->m_8[j]->m_flags |= 0x200;
                        k++;
                    }
                    pr++;
                    g2++;
                }
                if (!b->m_n)
                    break;
                pr = b->m_a;
                changed = 0;
                for (i = 0; i < b->m_n; i++) {
                    s_LM_pairs *e = &b->m_groups[b->m_b[i]];
                    s_LM_link *t = (s_LM_link *)pr->m_items;
                    s_UWpatch **list = e->m_8;
                    pr->m_n = e->m_n;
                    for (unsigned int j = 0; j < (unsigned int)pr->m_n; j++) {
                        t[j].m_0 = list[j]->m_fc;
                        if (LOG_1007a4c0(list[j], &t[j].m_4, list[j]->m_e0, list[j]->m_e4, e->m_8, pr->m_n)) {
                            s_UWpatch *f = &faces[ids[list[j]->m_fc]];
                            LOG_1007a6d0((int)f, &b->m_groups[f->m_ec]);
                            changed = 1;
                        }
                        if (LOG_1007a4c0(list[j], &t[j].m_8, list[j]->m_e4, list[j]->m_e8, e->m_8, pr->m_n)) {
                            s_UWpatch *f = &faces[ids[list[j]->m_fc]];
                            LOG_1007a6d0((int)f, &b->m_groups[f->m_ec]);
                            changed = 1;
                        }
                        if (LOG_1007a4c0(list[j], &t[j].m_c, list[j]->m_e8, list[j]->m_e0, e->m_8, pr->m_n)) {
                            s_UWpatch *f = &faces[ids[list[j]->m_fc]];
                            LOG_1007a6d0((int)f, &b->m_groups[f->m_ec]);
                            changed = 1;
                        }
                    }
                    pr++;
                }
            } while (changed);
        }
        for (i = 0; i < n; i++) {
            if (g_10372924->m_flags & 2)
                break;
            s_UWpatch *f = &faces[i];
            if (!(f->m_flags & 0x400) && b->m_4 >= b->m_nGroups)
                f->m_ec = -1;
            if (!(f->m_flags & 0x400) && f->m_ec == -1) {
                ulong flags = f->m_flags;
                f->m_100 = -1;
                if (!(flags & 0x2000)
                    && (!(g_10372924->m_flags & 0x40000000) || (f->m_flags & 0x10))) {
                    area += LOG_10078610(f, &tmp[k], scale, 0);
                    ids[k] = i;
                    f->m_flags |= 0x200;
                    k++;
                }
                if (area > 262144.0f)
                    break;
            } else if (g2 >= b->m_nGroups) {
                f->m_flags &= 0xfffffdff;
            }
        }
        if (!k)
            break;
        if (!placed) {
            k >>= fails;
            if (!k)
                k = 1;
        }
        sprintf(g_10372924->m_130, "Computing triangles positions (%d) - ZPI[%d]", k, fails);
        if (g_10372924->m_100) {
            char *s = g_10372924->m_130;
            SetDlgItemTextA(g_10372924->m_100, 0x479, s ? s : g_102411a0);
        }
        int fallback = 1;
        if (more) {
            c_UWmap *map = new c_UWmap;
            map->m_0 = (void *)LOG_1007a580;
            int r = map->CreateFit(k, tmp, 0x200, 4, scale, b->m_a, b->m_n, (int)g_10372924->m_2c);
            map->Release();
            if (r == 1) {
                more = 0;
            } else {
                more = r == 2;
                fallback = 0;
            }
        }
        if (fallback) {
            c_LM_packer *packer = new c_LM_packer;
            packer->m_0 = (void *)LOG_1007a580;
            packer->M_1004f420(k, tmp, 0x200, 4, scale, b->m_a, b->m_n, (int)g_10372924->m_2c, 500);
            if (packer)
                operator delete(packer);
        }
        unsigned int done = 0;
        for (i = 0; i < k; i++) {
            if (!tmp[i].m_100 && ids[i] != -1) {
                if (LOG_10078ef0(&tmp[i], &faces[ids[i]])) {
                    faces[ids[i]].m_100 += pages + firstPage;
                    faces[ids[i]].m_flags |= 0x400;
                    done++;
                }
            }
        }
        if (!pages) {
            for (i = 0; i < n; i++) {
                s_UWpatch *f = &faces[i];
                if ((f->m_flags & 0x2000) && !(f->m_flags & 0x400)) {
                    s_UWpatch copy = *f;
                    copy.m_11c = 1.0f;
                    copy.m_120 = 1.0f;
                    copy.m_124 = 1.0f;
                    copy.m_128 = 0.0f;
                    copy.m_12c = 0.0f;
                    copy.m_130 = 1.0f;
                    LOG_10078ef0(&copy, f);
                    f->m_100 = 0;
                    f->m_flags |= 0x400;
                    done++;
                }
            }
        }
        b->m_4 = 0;
        for (i = 0; i < b->m_nGroups; i++)
            if (b->m_groups[i].m_8[0]->m_flags & 0x400)
                b->m_4++;
        if (done) {
            pages++;
            fails = 0;
        } else {
            fails++;
        }
        int diff = done - k;
        placed = done;
        if (g_10372924->m_100) {
            HWND h = GetDlgItem(g_10372924->m_100, 0x477);
            g_10372924->m_84 += diff;
            g_10372924->m_11c = g_10372924->m_84;
            SendMessageA(h, 0x402, (int)((float)g_10372924->m_84 * g_10372924->m_7c), 0);
        }
        if (g_10372924->m_100) {
            HWND h = GetDlgItem(g_10372924->m_100, 0x478);
            g_10372924->m_88 += diff;
            g_10372924->m_124 = g_10372924->m_88;
            SendMessageA(h, 0x402, (int)((float)g_10372924->m_88 * g_10372924->m_80), 0);
        }
        total += done;
        b->ReleasePairs();
    } while (!(g_10372924->m_flags & 2) && total < n);
    b->Round();
    if (b)
        delete b;
    operator delete(tmp);
    operator delete(ids);
    if (g_10372924->m_flags & 2)
        return 0;
    for (i = 0; i < n; i++)
        faces[i].m_14c = LOG_10078390(&faces[i], 1.0f);
    if (h44)
        HeapFree(g_110cb9f0, 0, h44);
    if (g_10372924->m_100) {
        g_10372924->m_84 = 0;
        SendMessageA(GetDlgItem(g_10372924->m_100, 0x477), 0x402, 0, 0);
    }
    return pages;
}

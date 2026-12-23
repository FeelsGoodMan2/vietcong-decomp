// logs.dll: lightmapper, UV unwrap of the face groups.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

struct s_LMG_app {
    int _00[11];
    float m_2c;                 // +0x2c
    int _30[7];
    ulong m_flags;              // +0x4c
};
extern s_LMG_app *g_10372924;

struct s_UWpatch {
    ulong m_flags;              // +0x00
    int _04[55];
    int m_e0;                   // +0xe0
    int m_e4;                   // +0xe4
    int m_e8;                   // +0xe8
    int m_ec;                   // +0xec
    int _f0[3];
    int m_fc;                   // +0xfc
    ulong m_100;                // +0x100
    int _104[25];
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

class c_LM_f060 {
public:
    unsigned int m_nGroups;     // +0x00
    int _04;
    s_LM_pairs *m_groups;       // +0x08
    unsigned int m_n;           // +0x0c
    s_UWgroup *m_a;             // +0x10
    int *m_b;                   // +0x14
    void Release(); // 0x1006f060
};

class c_LM_f0e0 {
public:
    unsigned int m_n;           // +0x00
    int m_4;
    s_LM_pairs *m_a;            // +0x08
    void Release(); // 0x1006f0e0
};

class c_UWmap {
public:
    int m_00[9];
    c_UWmap(); // 0x1011f0f0
    void Release(); // 0x1011f110
    void Create(int n, s_UWpatch *p, int w, int h, float a, s_UWgroup *g, int ng, int b); // 0x1011f390
};

float LOG_10078610(s_UWpatch *src, s_UWpatch *dst, float k, int flag); // 0x10078610
int LOG_1007a4c0(s_UWpatch *f, int *out, int a, int b, s_UWpatch **list, int n); // 0x1007a4c0
int LOG_1007a6d0(int e, s_LM_pairs *p); // 0x1007a6d0

// STUB: LOGS 0x1007a760 complete logic; register and stack slot allocation
void LOG_1007a760(c_LM_f0e0 *out, c_LM_f060 *in, float scale, s_UWpatch *faces, int nFaces)
{
    unsigned int ng = in->m_nGroups;
    in->Release();
    if (ng) {
        in->m_a = (s_UWgroup *)HeapAlloc(g_110cb9f0, 0, ng * 8);
        in->m_b = (int *)HeapAlloc(g_110cb9f0, 0, ng * 4);
        memset(in->m_a, 0, ng * 8);
        memset(in->m_b, 0, ng * 4);
    }
    s_UWgroup *pr = in->m_a;
    in->m_n = ng;
    s_LM_pairs *src = in->m_groups;
    int k = 0;
    s_UWpatch *tmp = (s_UWpatch *)operator new(nFaces * sizeof(s_UWpatch));
    int *ids = (int *)operator new(nFaces * 4);
    memset(ids, -1, nFaces * 4);
    unsigned int i;
    unsigned int g = 0;
    for (i = 0; i < in->m_nGroups; i++) {
        s_LM_pairs *e = &src[i];
        if (in->m_groups[i].m_8[0]->m_flags & 0x400)
            continue;
        pr->m_items = HeapAlloc(g_110cb9f0, 0, e->m_n * sizeof(s_LM_link));
        pr->m_n = e->m_n;
        in->m_b[g] = i;
        for (unsigned int j = 0; j < e->m_n; j++) {
            e->m_8[j]->m_100 = 0xffffffff;
            LOG_10078610(e->m_8[j], &tmp[k], scale, 1);
            e->m_8[j]->m_fc = k;
            ids[k] = e->m_c[j];
            e->m_8[j]->m_flags |= 0x200;
            k++;
        }
        pr++;
        g++;
    }
    pr = in->m_a;
    for (i = 0; i < in->m_n; i++) {
        s_LM_pairs *e = &in->m_groups[in->m_b[i]];
        s_LM_link *t = (s_LM_link *)pr->m_items;
        pr->m_n = e->m_n;
        s_UWpatch **list = e->m_8;
        for (unsigned int j = 0; j < (unsigned int)pr->m_n; j++) {
            t[j].m_0 = list[j]->m_fc;
            if (LOG_1007a4c0(list[j], &t[j].m_4, list[j]->m_e0, list[j]->m_e4, e->m_8, pr->m_n)) {
                s_UWpatch *f = &faces[ids[list[j]->m_fc]];
                LOG_1007a6d0((int)f, &in->m_groups[f->m_ec]);
            }
            if (LOG_1007a4c0(list[j], &t[j].m_8, list[j]->m_e4, list[j]->m_e8, e->m_8, pr->m_n)) {
                s_UWpatch *f = &faces[ids[list[j]->m_fc]];
                LOG_1007a6d0((int)f, &in->m_groups[f->m_ec]);
            }
            if (LOG_1007a4c0(list[j], &t[j].m_c, list[j]->m_e8, list[j]->m_e0, e->m_8, pr->m_n)) {
                s_UWpatch *f = &faces[ids[list[j]->m_fc]];
                LOG_1007a6d0((int)f, &in->m_groups[f->m_ec]);
            }
        }
        pr++;
    }
    int j;
    if (g_10372924->m_flags & 0x8000000) {
        for (j = 0; j < k; j++)
            faces[ids[j]].m_100 = 0;
    } else {
        c_UWmap *map = new c_UWmap;
        map->Create(k, tmp, 0x200, 4, scale, in->m_a, in->m_n, (int)g_10372924->m_2c);
        map->Release();
        for (j = 0; j < k; j++)
            faces[ids[j]].m_100 = tmp[j].m_100;
    }
    pr = in->m_a;
    ulong total = 0;
    for (i = 0; i < in->m_nGroups; i++) {
        s_LM_pairs *e = &in->m_groups[i];
        if (pr->m_items) {
            HeapFree(g_110cb9f0, 0, pr->m_items);
            pr->m_items = 0;
        }
        pr->m_n = 0;
        pr->m_items = 0;
        ulong mx = 0;
        for (unsigned int n = 0; n < e->m_n; n++) {
            ulong v = e->m_8[n]->m_100;
            if (v > mx && v != 0xffffffff)
                mx = v;
        }
        total += mx + 1;
        pr++;
    }
    out->Release();
    if (total) {
        out->m_n = total;
        out->m_a = (s_LM_pairs *)HeapAlloc(g_110cb9f0, 0, total * sizeof(s_LM_pairs));
        memset(out->m_a, 0, total * sizeof(s_LM_pairs));
    }
    s_LM_pairs *dst = out->m_a;
    int base = 0;
    for (i = 0; i < in->m_nGroups; i++) {
        s_LM_pairs *e = &in->m_groups[i];
        ulong part = 0;
        int more;
        do {
            dst->m_n = 0;
            more = 0;
            unsigned int n;
            for (n = 0; n < e->m_n; n++) {
                if (part == e->m_8[n]->m_100)
                    dst->m_n++;
                else if (e->m_8[n]->m_100 > part)
                    more = 1;
            }
            dst->m_8 = (s_UWpatch **)HeapAlloc(g_110cb9f0, 0, dst->m_n * 4);
            dst->m_c = (int *)HeapAlloc(g_110cb9f0, 0, dst->m_n * 4);
            int w = 0;
            for (n = 0; n < e->m_n; n++) {
                if (part == e->m_8[n]->m_100) {
                    dst->m_8[w] = e->m_8[n];
                    dst->m_c[w] = e->m_c[n];
                    dst->m_0 = e->m_0;
                    dst->m_8[w]->m_ec = base;
                    w++;
                }
            }
            dst++;
            part++;
            base++;
        } while (more);
    }
    operator delete(tmp);
    operator delete(ids);
}

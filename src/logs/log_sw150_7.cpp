// logs.dll: COM_SphTree, building one node of the octree.
#include <windows.h>

typedef unsigned long ulong;

struct s_sphere {
    float x, y, z;              // +0x00
    float r;                    // +0x0c
};

struct s_OctBound {
    float m_x0, m_y0, m_z0;     // +0x00
    float m_x1, m_y1, m_z1;     // +0x0c
};

struct s_OctNode {
    unsigned char m_n;          // +0x00 children
    s_sphere m_s;               // +0x04
    ulong m_nItems;             // +0x14
    ulong *m_items;             // +0x18
    s_OctNode **m_child;        // +0x1c
};

extern HANDLE g_110cb9f0;

void Calculate_BSphere_spheres(s_sphere *s, ulong n, ulong iter, s_sphere *out); // 0x10027690

class c_OctTree {
public:
    s_OctNode *m_root;          // +0x00
    ulong *m_items;             // +0x04
    int m_08;                   // +0x08
    ulong m_nItems;             // +0x0c
    int m_10;                   // +0x10
    int *m_used;                // +0x14
    char *m_data;               // +0x18
    ulong m_stride;             // +0x1c
    ulong m_ofs;                // +0x20

    int Filter(ulong *in, ulong n, s_OctBound *b, ulong **out, ulong *nOut); // 0x1011e0b0
    s_OctNode *BuildNode(ulong *in, ulong n, s_OctBound *b); // 0x1011e4e0
};

// corner of each of the eight octants, relative to the centre
static int s_octDir[8][3] = {
    { -1, -1, -1 }, { 0, -1, -1 }, { -1, -1, 0 }, { 0, -1, 0 },
    { -1, 0, -1 }, { 0, 0, -1 }, { -1, 0, 0 }, { 0, 0, 0 },
};

// STUB: LOGS 0x1011e4e0 register allocation, loop pointer strength reduction
s_OctNode *c_OctTree::BuildNode(ulong *in, ulong n, s_OctBound *b)
{
    ulong cnt = 0;
    ulong nOwn = 0;
    ulong *own = 0;
    ulong *flt;
    s_OctNode *child[8];

    if (!Filter(in, n, b, &flt, &cnt))
        return 0;
    s_OctNode *node = (s_OctNode *)HeapAlloc(g_110cb9f0, 0, sizeof(s_OctNode));
    if (!node)
        return 0;
    float hx = (b->m_x1 - b->m_x0) * 0.5f;
    float hy = (b->m_y1 - b->m_y0) * 0.5f;
    float hz = (b->m_z1 - b->m_z0) * 0.5f;
    float cx = hx + b->m_x0;
    float cy = hy + b->m_y0;
    float cz = hz + b->m_z0;
    ulong i;
    for (i = 0; i < 8; i++) {
        s_OctBound c;
        c.m_x0 = s_octDir[i][0] * hx + cx;
        c.m_y0 = s_octDir[i][1] * hy + cy;
        c.m_z0 = s_octDir[i][2] * hz + cz;
        c.m_x1 = c.m_x0 + hx;
        c.m_y1 = c.m_y0 + hy;
        c.m_z1 = c.m_z0 + hz;
        child[i] = BuildNode(flt, cnt, &c);
    }
    ulong *tmp = (ulong *)HeapAlloc(g_110cb9f0, 0, cnt * 4);
    if (!tmp)
        return 0;
    for (i = 0; i < cnt; i++) {
        if (!m_used[flt[i]]) {
            tmp[nOwn] = (ulong)(m_data + m_stride * flt[i]);
            nOwn++;
            m_used[flt[i]] = 1;
        }
    }
    if (nOwn) {
        own = (ulong *)HeapAlloc(g_110cb9f0, 0, nOwn * 4);
        for (i = 0; i < nOwn; i++)
            own[i] = tmp[i];
    }
    HeapFree(g_110cb9f0, 0, tmp);
    if (flt) {
        HeapFree(g_110cb9f0, 0, flt);
        flt = 0;
    }
    node->m_nItems = nOwn;
    node->m_items = own;
    node->m_n = 0;
    for (i = 0; i < 8; i++)
        if (child[i])
            node->m_n++;
    if (node->m_n) {
        node->m_child = (s_OctNode **)HeapAlloc(g_110cb9f0, 0, node->m_n * 4);
        ulong k = 0;
        for (i = 0; i < 8; i++)
            if (child[i])
                node->m_child[k++] = child[i];
    } else {
        node->m_child = 0;
    }
    s_sphere *sph = (s_sphere *)HeapAlloc(g_110cb9f0, 0, (node->m_n + node->m_nItems) * sizeof(s_sphere));
    if (!sph)
        return 0;
    for (i = 0; i < node->m_n; i++)
        sph[i] = node->m_child[i]->m_s;
    for (i = 0; i < node->m_nItems; i++) {
        s_sphere s = *(s_sphere *)(node->m_items[i] + m_ofs);
        sph[node->m_n + i] = s;
    }
    s_sphere res;
    Calculate_BSphere_spheres(sph, node->m_n + node->m_nItems, 10, &res);
    node->m_s = res;
    HeapFree(g_110cb9f0, 0, sph);
    return node;
}

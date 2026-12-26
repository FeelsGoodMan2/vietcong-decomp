// logs.dll: shadow octree sample. This function was built without optimisation.

typedef unsigned char uchar;
typedef unsigned long ulong;

extern int *g_10372900;         // point being sampled

float LOG_10084a90(unsigned char *node, int *min, int *max); // 0x10084a90

#pragma optimize("", off)

__inline int InBox(const int *lo, const int *hi)
{
    if (g_10372900[0] < lo[0])
        return 0;
    if (g_10372900[1] < lo[1])
        return 0;
    if (g_10372900[2] < lo[2])
        return 0;
    if (g_10372900[0] > hi[0])
        return 0;
    if (g_10372900[1] > hi[1])
        return 0;
    if (g_10372900[2] > hi[2])
        return 0;
    return 1;
}

// skips a child that does not hold the point; a one byte solid leaf ends the walk over the siblings
#define CHILD(bit, x0, y0, z0, x1, y1, z1)                                   \
    if (code & bit) {                                                        \
        lo[0] = x0; lo[1] = y0; lo[2] = z0;                                  \
        hi[0] = x1; hi[1] = y1; hi[2] = z1;                                  \
        if (InBox(lo, hi))                                                   \
            return LOG_10084a90(node, lo, hi);                               \
        uchar *p = node++;                                                   \
        if ((*p & 0xf0) == 0xe0)                                             \
            goto last;                                                       \
        if (*p != 0 && *p != 0x11)                                           \
            node += (*(ulong *)(p + 1) & 0xffffff) - 1;                      \
    }

// STUB: LOGS 0x10084a90 unoptimised code with vector temporaries
float LOG_10084a90(unsigned char *node, int *min, int *max)
{
    if ((*node & 0xf0) == 0xe0)
        return (float)(*node & 0xf) * 0.0625f;
    switch (*node) {
    case 0:
        return 0.0f;
    case 0x11:
        return 1.0f;
    }
    uchar code = *node;
    int c[3];
    int lo[3];
    int hi[3];
    c[0] = (min[0] + max[0]) >> 1;
    c[1] = (min[1] + max[1]) >> 1;
    c[2] = (min[2] + max[2]) >> 1;
    switch (code) {
    case 0x88:
        c[0] = max[0];
        c[1] = max[1];
        break;
    case 0x90:
        c[0] = max[0];
        c[2] = max[2];
        break;
    case 0x99:
        c[0] = max[0];
        break;
    case 0xc0:
        c[1] = max[1];
        c[2] = max[2];
        break;
    case 0xcc:
        c[1] = max[1];
        break;
    case 0xf0:
        c[2] = max[2];
        break;
    }
    node += 4;
    CHILD(0x80, min[0], min[1], min[2], c[0], c[1], c[2])
    CHILD(0x40, c[0] + 1, min[1], min[2], max[0], c[1], c[2])
    CHILD(0x20, c[0] + 1, c[1] + 1, min[2], max[0], max[1], c[2])
    CHILD(0x10, min[0], c[1] + 1, min[2], c[0], max[1], c[2])
    CHILD(0x08, min[0], min[1], c[2] + 1, c[0], c[1], max[2])
    CHILD(0x04, c[0] + 1, min[1], c[2] + 1, max[0], c[1], max[2])
    CHILD(0x02, c[0] + 1, c[1] + 1, c[2] + 1, max[0], max[1], max[2])
last:
    if (code & 0x01) {
        lo[0] = min[0];
        lo[1] = c[1] + 1;
        lo[2] = c[2] + 1;
        hi[0] = c[0];
        hi[1] = max[1];
        hi[2] = max[2];
        if (InBox(lo, hi))
            return LOG_10084a90(node, lo, hi);
    }
    return 0.0f;
}
#pragma optimize("", on)

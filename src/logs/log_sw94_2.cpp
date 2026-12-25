// logs.dll: lightmapper, writing one node of the shadow map tree.
#include <windows.h>

struct s_int3 {
    int x, y, z;
};

struct s_LM_vox;

extern unsigned int g_1037292c;

unsigned char LOG_1007e580(s_LM_vox *v, s_int3 *a, s_int3 *b, int off, unsigned char *out); // 0x1007e580
int LOG_1007e670(HANDLE h, s_LM_vox *v, s_int3 *mn, s_int3 *mx, int off, int depth); // 0x1007e670

static __forceinline void Put94(HANDLE h, const void *p, DWORD len)
{
    DWORD w = 0;
    WriteFile(h, p, len, &w, 0);
}

static __forceinline s_int3 Sub94(s_int3 a, s_int3 b)
{
    s_int3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline s_int3 Mid94(s_int3 a, s_int3 b)
{
    s_int3 r;
    r.x = (a.x + b.x) >> 1;
    r.y = (a.y + b.y) >> 1;
    r.z = (a.z + b.z) >> 1;
    return r;
}

static __forceinline void Child94(int &n, HANDLE h, s_LM_vox *v, int x0, int y0, int z0, int x1, int y1, int z1, int off, int depth)
{
    s_int3 a, b;
    a.x = x0;
    a.y = y0;
    a.z = z0;
    b.x = x1;
    b.y = y1;
    b.z = z1;
    n += LOG_1007e670(h, v, &a, &b, off, depth);
}

// Writes the box mn-mx of v as a node of the tree; returns the number of bytes of an inner node, 1 for a leaf.
// STUB: LOGS 0x1007e670 stack copies of mn/mx in the mid computation differ; emutest OK
int LOG_1007e670(HANDLE h, s_LM_vox *v, s_int3 *mn, s_int3 *mx, int off, int depth)
{
    int num = 0;
    if ((unsigned int)depth > g_1037292c)
        g_1037292c = depth;
    s_int3 size = Sub94(*mx, *mn);
    s_int3 mid = Mid94(*mn, *mx);
    unsigned char val;
    unsigned char type = LOG_1007e580(v, mn, mx, off, &val);
    if (type == 3) {
        if (size.x && size.y && size.z) {
            type = 0xff;
        } else if (size.x && size.y) {
            mid.z = mx->z;
            type = 0xf0;
        } else if (size.x && size.z) {
            mid.y = mx->y;
            type = 0xcc;
        } else if (size.y && size.z) {
            mid.x = mx->x;
            type = 0x99;
        } else if (size.x) {
            mid.y = mx->y;
            mid.z = mx->z;
            type = 0xc0;
        } else if (size.y) {
            mid.z = mx->z;
            mid.x = mx->x;
            type = 0x90;
        } else if (size.z) {
            mid.y = mx->y;
            mid.x = mx->x;
            type = 0x88;
        }
        Put94(h, &type, 1);
        num++;
        Put94(h, &num, 3);
        num += 3;
        LONG hi = 0;
        LONG pos = SetFilePointer(h, 0, &hi, FILE_END) - 3;
        if (type & 0x80)
            Child94(num, h, v, mn->x, mn->y, mn->z, mid.x, mid.y, mid.z, off, depth + 1);
        if (type & 0x40)
            Child94(num, h, v, mid.x + 1, mn->y, mn->z, mx->x, mid.y, mid.z, off, depth + 1);
        if (type & 0x20)
            Child94(num, h, v, mid.x + 1, mid.y + 1, mn->z, mx->x, mx->y, mid.z, off, depth + 1);
        if (type & 0x10)
            Child94(num, h, v, mn->x, mid.y + 1, mn->z, mid.x, mx->y, mid.z, off, depth + 1);
        if (type & 8)
            Child94(num, h, v, mn->x, mn->y, mid.z + 1, mid.x, mid.y, mx->z, off, depth + 1);
        if (type & 4)
            Child94(num, h, v, mid.x + 1, mn->y, mid.z + 1, mx->x, mid.y, mx->z, off, depth + 1);
        if (type & 2)
            Child94(num, h, v, mid.x + 1, mid.y + 1, mid.z + 1, mx->x, mx->y, mx->z, off, depth + 1);
        if (type & 1)
            Child94(num, h, v, mn->x, mid.y + 1, mid.z + 1, mid.x, mx->y, mx->z, off, depth + 1);
        hi = pos >= 0 ? 0 : -1;
        SetFilePointer(h, pos, &hi, FILE_BEGIN);
        Put94(h, &num, 3);
        hi = 0;
        SetFilePointer(h, 0, &hi, FILE_END);
        return num;
    }
    switch (type) {
    case 2:
        type = 0;
        break;
    case 1:
        if (val == 0xf)
            type = 0x11;
        else
            type = val | 0xe0;
        break;
    }
    Put94(h, &type, 1);
    return 1;
}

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
static __forceinline s_int3 SubRef94(const s_int3 &a, s_int3 b)
{
    s_int3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline s_int3 MidRef94(const s_int3 &a, s_int3 b)
{
    s_int3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    r.x >>= 1;
    r.y >>= 1;
    r.z >>= 1;
    return r;
}

static __forceinline void Set94(s_int3 &p, int x, int y, int z)
{
    p.x = x;
    p.y = y;
    p.z = z;
}

static __forceinline LONG Seek94(HANDLE h, LONG pos, DWORD how)
{
    LONG hi = pos >= 0 ? 0 : -1;
    return SetFilePointer(h, pos, &hi, how);
}

// FUNCTION: LOGS 0x1007e670
int LOG_1007e670(HANDLE h, s_LM_vox *v, s_int3 *mn, s_int3 *mx, int off, int depth)
{
    int num = 0;
    s_int3 a, b;
    if ((unsigned int)depth > g_1037292c)
        g_1037292c = depth;
    s_int3 size = SubRef94(*mx, *mn);
    s_int3 mid = MidRef94(*mx, *mn);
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
            mid.x = mx->x;
            mid.z = mx->z;
            type = 0x90;
        } else if (size.z) {
            mid.x = mx->x;
            mid.y = mx->y;
            type = 0x88;
        }
        Put94(h, &type, 1);
        num++;
        Put94(h, &num, 3);
        num += 3;
        LONG pos = Seek94(h, 0, FILE_END) - 3;
        if (type & 0x80) {
            a = *mn;
            b = mid;
            num += LOG_1007e670(h, v, &a, &b, off, depth + 1);
        }
        if (type & 0x40) {
            Set94(a, mid.x + 1, mn->y, mn->z);
            Set94(b, mx->x, mid.y, mid.z);
            num += LOG_1007e670(h, v, &a, &b, off, depth + 1);
        }
        if (type & 0x20) {
            Set94(a, mid.x + 1, mid.y + 1, mn->z);
            Set94(b, mx->x, mx->y, mid.z);
            num += LOG_1007e670(h, v, &a, &b, off, depth + 1);
        }
        if (type & 0x10) {
            Set94(a, mn->x, mid.y + 1, mn->z);
            Set94(b, mid.x, mx->y, mid.z);
            num += LOG_1007e670(h, v, &a, &b, off, depth + 1);
        }
        if (type & 8) {
            Set94(a, mn->x, mn->y, mid.z + 1);
            Set94(b, mid.x, mid.y, mx->z);
            num += LOG_1007e670(h, v, &a, &b, off, depth + 1);
        }
        if (type & 4) {
            Set94(a, mid.x + 1, mn->y, mid.z + 1);
            Set94(b, mx->x, mid.y, mx->z);
            num += LOG_1007e670(h, v, &a, &b, off, depth + 1);
        }
        if (type & 2) {
            Set94(a, mid.x + 1, mid.y + 1, mid.z + 1);
            Set94(b, mx->x, mx->y, mx->z);
            num += LOG_1007e670(h, v, &a, &b, off, depth + 1);
        }
        if (type & 1) {
            Set94(a, mn->x, mid.y + 1, mid.z + 1);
            Set94(b, mid.x, mx->y, mx->z);
            num += LOG_1007e670(h, v, &a, &b, off, depth + 1);
        }
        Seek94(h, pos, FILE_BEGIN);
        Put94(h, &num, 3);
        Seek94(h, 0, FILE_END);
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

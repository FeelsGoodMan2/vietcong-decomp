// logs.dll: sorted vertex search and normal smoothing groups of the light map generator.
#include <windows.h>
#include <stdio.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

struct s_UWpatch {
    unsigned long m_flags;      // +0x00
    int _04[43];
    c_Vector3 m_normal;         // +0xb0
    int _bc[9];
    int m_v[3];                 // +0xe0
    int m_group;                // +0xec
    c_Vector3 m_smooth;         // +0xf0
    int _fc[27];
};

struct s_LMG_app {
    int _00[12];
    c_Vector3 m_sum;            // +0x30
    c_Vector3 m_avg;            // +0x3c
    float m_cnt;                // +0x48
    unsigned long m_flags;      // +0x4c
};
extern s_LMG_app *g_10372924;

int LOG_10079480(float a, float b); // 0x10079480
int LOG_100794c0(c_Vector3 *a, c_Vector3 *b); // 0x100794c0
float LOG_10079510(c_Vector3 *v); // 0x10079510

static __forceinline int TestEqualKeys(c_Vector3 *v, unsigned int lo, unsigned int hi, unsigned int mid, c_Vector3 *p, float k)
{
    unsigned int i;
    float ki;
    for (i = mid - 1; i > lo; i--) {
        ki = LOG_10079510(&v[i]);
        if (!LOG_10079480(k, ki))
            break;
        if (LOG_100794c0(&v[i], p))
            return -1;
    }
    if (LOG_100794c0(&v[i], p))
        return -1;
    for (i = mid; i <= hi; i++) {
        ki = LOG_10079510(&v[i]);
        if (!LOG_10079480(k, ki))
            break;
        if (LOG_100794c0(&v[i], p))
            return -1;
    }
    return mid;
}

// FUNCTION: LOGS 0x10079530
int LOG_10079530(c_Vector3 *v, unsigned int lo, unsigned int hi, c_Vector3 *p, float key)
{
    unsigned int mid;
    float k;
    for (;;) {
        if (lo == hi) {
            if (LOG_100794c0(&v[lo], p))
                return -1;
            return lo;
        }
        mid = (lo + hi) >> 1;
        k = LOG_10079510(&v[mid]);
        if (mid != lo && mid != hi) {
            if (key < k)
                hi = mid;
            else if (key > k)
                lo = mid;
            else
                return TestEqualKeys(v, lo, hi, mid, p, k);
        } else {
            if (LOG_100794c0(&v[lo], p))
                return -1;
            if (LOG_100794c0(&v[hi], p))
                return -1;
            return LOG_10079510(&v[lo]) >= key ? lo : hi;
        }
    }
}

static __forceinline void LOG_Diff(char *buf, const c_Vector3 *a, const c_Vector3 *b)
{
    sprintf(buf, "%f %f %f", fabs(a->x - b->x), fabs(a->y - b->y), fabs(a->z - b->z));
}

// STUB: LOGS 0x10079890 register allocation
int LOG_10079890(c_Vector3 *v, unsigned int lo, unsigned int hi, c_Vector3 *p, float key)
{
    char buf[0x80];
    unsigned int mid, i;
    float k2, k;
    while (lo != hi) {
        mid = (lo + hi) >> 1;
        k = LOG_10079510(&v[mid]);
        if (mid == lo || mid == hi)
            goto ends;
        k2 = LOG_10079510(&v[lo]);
        if (LOG_10079510(&v[hi]) == k2)
            goto linear;
        if (key < k) {
            for (i = mid; i < hi; i++)
                if (LOG_10079510(&v[i + 1]) != k)
                    break;
            if (i == hi)
                goto linear;
            hi = i;
        }
        else if (key > k) {
            for (i = mid; i > lo; i--)
                if (LOG_10079510(&v[i - 1]) != k)
                    break;
            if (i == lo)
                goto linear;
            lo = i;
        }
        else
            goto equal;
    }
    if (LOG_100794c0(&v[lo], p))
        return lo;
    LOG_Diff(buf, &v[lo], p);
    MessageBoxA(0, buf, "1", 0);
    return -1;
linear:
    {
        unsigned int n = hi - lo + 1;
        int j;
        for (j = 0; (unsigned int)j < n; j++)
            if (LOG_100794c0(&v[lo + j], p))
                goto found;
        j = -1;
found:
        return j + lo;
    }
equal:
    for (i = mid - 1; i > lo; i--) {
        k2 = LOG_10079510(&v[i]);
        if (!LOG_10079480(k, k2))
            break;
        if (LOG_100794c0(&v[i], p))
            return i;
    }
    if (LOG_100794c0(&v[i], p))
        return i;
    for (i = mid; i <= hi; i++) {
        k2 = LOG_10079510(&v[i]);
        if (!LOG_10079480(k, k2))
            break;
        if (LOG_100794c0(&v[i], p))
            return i;
    }
    return -1;
ends:
    if (LOG_100794c0(&v[lo], p))
        return lo;
    if (LOG_100794c0(&v[hi], p))
        return hi;
    LOG_Diff(buf, &v[lo], p);
    MessageBoxA(0, buf, "2", 0);
    LOG_Diff(buf, &v[hi], p);
    MessageBoxA(0, buf, "2", 0);
    return -1;
}

// STUB: LOGS 0x10079c90 x87 scheduling of the vector temporaries
int LOG_10079c90(int group, s_UWpatch *faces, unsigned int n, s_UWpatch *face)
{
    int changed = 0;
    for (unsigned int i = 0; i < n; i++) {
        s_UWpatch *o = &faces[i];
        if (face == o)
            continue;
        unsigned int shared = 0;
        if (face->m_v[0] == o->m_v[0] || face->m_v[0] == o->m_v[1] || face->m_v[0] == o->m_v[2])
            shared = 1;
        if (face->m_v[1] == o->m_v[0] || face->m_v[1] == o->m_v[1] || face->m_v[1] == o->m_v[2])
            shared++;
        if (face->m_v[2] == o->m_v[0] || face->m_v[2] == o->m_v[1] || face->m_v[2] == o->m_v[2])
            shared++;
        c_Vector3 nv = o->m_normal;
        c_Vector3 avg;
        avg.x = nv.x + g_10372924->m_avg.x;
        avg.y = nv.y + g_10372924->m_avg.y;
        avg.z = nv.z + g_10372924->m_avg.z;
        float c = g_10372924->m_cnt + 1.0f;
        avg.x /= c;
        avg.y /= c;
        avg.z /= c;
        if (shared > 1 && o->m_group == -1) {
            float d = avg.z * o->m_normal.z + avg.x * o->m_normal.x + avg.y * o->m_normal.y;
            if (d >= 0.0f) {
                c_Vector3 m = o->m_normal;
                float a = (float)sqrt(m.x * m.x + m.z * m.z + m.y * m.y);
                float b = (float)sqrt(avg.z * avg.z + avg.y * avg.y + avg.x * avg.x);
                if ((float)acos((float)fabs(d) / (a * b)) <= 0.0872664601f) {
                    o->m_group = group;
                    changed = 1;
                }
            }
        }
    }
    if (changed)
        face->m_group = group;
    face->m_flags |= 0x800;
    return changed;
}

static __forceinline bool LOG_Skip(const s_UWpatch *f)
{
    return (f->m_flags & 0x2000) || ((g_10372924->m_flags & 0x40000000) && !(f->m_flags & 0x10));
}

static __forceinline float LOG_Len3(float x, float y, float z)
{
    return (float)sqrt(x * x + y * y + z * z);
}

static __forceinline void LOG_AddTo(c_Vector3 *sum, c_Vector3 v)
{
    sum->x += v.x;
    sum->y += v.y;
    sum->z += v.z;
}

static __forceinline int LOG_StartGroup(int group, s_UWpatch *faces, unsigned int n)
{
    s_UWpatch *f = faces;
    for (unsigned int i = 0; i < n; f++, i++) {
        if (!LOG_Skip(f) && f->m_group == -1) {
            g_10372924->m_sum = f->m_normal;
            g_10372924->m_avg = g_10372924->m_sum;
            g_10372924->m_cnt = 1.0f;
            if (LOG_10079c90(group, faces, n, f))
                return 1;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10079ea0
int LOG_10079ea0(void *a, s_UWpatch *faces, int n)
{
    unsigned int i;
    for (i = 0; i < (unsigned int)n; i++)
        faces[i].m_group = -1;

    int group = 0;
    while (LOG_StartGroup(group, faces, n)) {
        int any;
        do {
            any = 0;
            for (i = 0; i < (unsigned int)n; i++) {
                s_UWpatch *f = &faces[i];
                if (LOG_Skip(f) || (f->m_flags & 0x800) || f->m_group != group)
                    continue;
                if (LOG_10079c90(group, faces, n, f)) {
                    LOG_AddTo(&g_10372924->m_sum, f->m_normal);
                    any = 1;
                    g_10372924->m_cnt += 1.0f;
                    float c = g_10372924->m_cnt;
                    c_Vector3 r;
                    r.x = g_10372924->m_sum.x / c;
                    r.y = g_10372924->m_sum.y / c;
                    r.z = g_10372924->m_sum.z / c;
                    g_10372924->m_avg = r;
                }
            }
        } while (any);

        c_Vector3 *av = &g_10372924->m_avg;
        float l = LOG_Len3(av->x, av->y, av->z);
        if (l > 0.0f) {
            float inv = 1.0f / l;
            av->x *= inv;
            av->y *= inv;
            av->z *= inv;
        }
        for (i = 0; i < (unsigned int)n; i++) {
            s_UWpatch *f = &faces[i];
            if (!LOG_Skip(f) && f->m_group == group)
                f->m_smooth = g_10372924->m_avg;
        }
        group++;
    }
    return group;
}

// logs.dll: light map viewer, where a view ray meets the plane of a triangle.

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
};

static inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline c_Vector3 operator*(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

struct s_Ray {
    c_Vector3 m_org, m_dir;
};

struct s_UWpatch {
    int _00[14];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
    int _5c[9];
    c_Vector3 m_n0;             // +0x80
    c_Vector3 m_n1;             // +0x8c  relative to m_n0
    c_Vector3 m_n2;             // +0x98  relative to m_n0
};

#define NOT_ZERO(v) ((v) < -0.0001f || (v) > 0.0001f)

// Solves pos + u * e1 + v * e2 = org + t * dir. The equations are used in the order a, b, c of the axes for which the
// divisor is not zero. The result is clamped to the triangle; hit and normal are interpolated from its corners.
// STUB: LOGS 0x10089290 x87 scheduling and stack slots
int LOG_10089290(s_UWpatch *f, s_Ray *ray, c_Vector3 *hit, c_Vector3 *normal)
{
    float da, db, dc;           // direction
    float oa, ob, oc;           // origin
    float pa, pb, pc;           // corner of the triangle
    float ea, eb, ec;           // first edge
    float fa, fb, fc;           // second edge
    float div, u, v;
    if (NOT_ZERO(ray->m_dir.x)) {
        da = ray->m_dir.x;
        db = ray->m_dir.y;
        ea = f->m_e1.x;
        eb = f->m_e1.y;
        div = ea * db - eb * da;
        if (NOT_ZERO(div)) {
            dc = ray->m_dir.z;
            oa = ray->m_org.x;
            ob = ray->m_org.y;
            oc = ray->m_org.z;
            pa = f->m_pos.x;
            pb = f->m_pos.y;
            pc = f->m_pos.z;
            ec = f->m_e1.z;
            fa = f->m_e2.x;
            fb = f->m_e2.y;
            fc = f->m_e2.z;
            goto first;
        }
    }
    if (NOT_ZERO(ray->m_dir.y)) {
        da = ray->m_dir.y;
        db = ray->m_dir.z;
        ea = f->m_e1.y;
        eb = f->m_e1.z;
        div = ea * db - eb * da;
        if (NOT_ZERO(div)) {
            dc = ray->m_dir.x;
            oa = ray->m_org.y;
            ob = ray->m_org.z;
            oc = ray->m_org.x;
            pa = f->m_pos.y;
            pb = f->m_pos.z;
            pc = f->m_pos.x;
            ec = f->m_e1.x;
            fa = f->m_e2.y;
            fb = f->m_e2.z;
            fc = f->m_e2.x;
            goto first;
        }
    }
    if (NOT_ZERO(ray->m_dir.z)) {
        da = ray->m_dir.z;
        db = ray->m_dir.x;
        ea = f->m_e1.z;
        eb = f->m_e1.x;
        div = ea * db - eb * da;
        if (NOT_ZERO(div)) {
            dc = ray->m_dir.y;
            oa = ray->m_org.z;
            ob = ray->m_org.x;
            oc = ray->m_org.y;
            pa = f->m_pos.z;
            pb = f->m_pos.x;
            pc = f->m_pos.y;
            ec = f->m_e1.y;
            fa = f->m_e2.z;
            fb = f->m_e2.x;
            fc = f->m_e2.y;
            goto first;
        }
    }
    if (NOT_ZERO(ray->m_dir.x)) {
        da = ray->m_dir.x;
        db = ray->m_dir.y;
        fa = f->m_e2.x;
        fb = f->m_e2.y;
        div = fa * db - fb * da;
        if (NOT_ZERO(div)) {
            dc = ray->m_dir.z;
            oa = ray->m_org.x;
            ob = ray->m_org.y;
            oc = ray->m_org.z;
            pa = f->m_pos.x;
            pb = f->m_pos.y;
            pc = f->m_pos.z;
            fc = f->m_e2.z;
            ea = f->m_e1.x;
            eb = f->m_e1.y;
            ec = f->m_e1.z;
            goto second;
        }
    }
    if (NOT_ZERO(ray->m_dir.y)) {
        da = ray->m_dir.y;
        db = ray->m_dir.z;
        fa = f->m_e2.y;
        fb = f->m_e2.z;
        div = fa * db - fb * da;
        if (NOT_ZERO(div)) {
            dc = ray->m_dir.x;
            oa = ray->m_org.y;
            ob = ray->m_org.z;
            oc = ray->m_org.x;
            pa = f->m_pos.y;
            pb = f->m_pos.z;
            pc = f->m_pos.x;
            fc = f->m_e2.x;
            ea = f->m_e1.y;
            eb = f->m_e1.z;
            ec = f->m_e1.x;
            goto second;
        }
    }
    if (NOT_ZERO(ray->m_dir.z)) {
        da = ray->m_dir.z;
        db = ray->m_dir.x;
        fa = f->m_e2.z;
        fb = f->m_e2.x;
        div = fa * db - fb * da;
        if (NOT_ZERO(div)) {
            dc = ray->m_dir.y;
            oa = ray->m_org.z;
            ob = ray->m_org.x;
            oc = ray->m_org.y;
            pa = f->m_pos.z;
            pb = f->m_pos.x;
            pc = f->m_pos.y;
            fc = f->m_e2.y;
            ea = f->m_e1.z;
            eb = f->m_e1.x;
            ec = f->m_e1.y;
            goto second;
        }
    }
    return 0;

    {
        float k, l, g;
second:
        k = pa * db;
        l = ob * da;
        u = ((pb * fc * da + pc * div) * da - fc * ob * da * da - pa * fc * db * da + fc * oa * db * da -
             oc * div * da - pa * dc * div - pb * fa * dc * da - fa * oa * dc * db + ((l + k) * fa + oa * div) * dc) /
            ((fa * eb * da + div * ea) * dc - fa * dc * ea * db - ec * div * da - fc * eb * da * da + fc * ea * db * da);
        v = (pb * da - l - k - u * ea * db + u * eb * da + oa * db) / div;
        goto clamp;
first:
        k = pa * db;
        l = ob * da;
        g = fb * da - fa * db;
        v = (((l + k) * ea + oa * div) * dc * div + (pc * div * div * da - oa * dc * div * ea * db) -
             pa * dc * div * div - pb * dc * div * ea * da - oc * div * div * da + pb * ec * div * da * da -
             ec * ob * div * da * da - pa * ec * div * db * da + ec * oa * div * db * da) /
            ((fa * div + g * ea) * dc * div - g * ec * div * da - fc * div * div * da);
        u = (g * v + pb * da - l - k + oa * db) / div;
    }
clamp:
    if (v < 0.0f)
        v = 0.0f;
    if (u < 0.0f)
        u = 0.0f;
    else if (u > 1.0f)
        u = 1.0f;
    if (v > 1.0f)
        v = 1.0f;
    float over = u + v;
    if (over > 1.0f) {
        over = (over - 1.0f) * 0.5f;
        v -= over;
        u -= over;
    }
    c_Vector3 p = f->m_pos + f->m_e1 * u + f->m_e2 * v;
    c_Vector3 n = f->m_n0 + f->m_n1 * u + f->m_n2 * v;
    *normal = n;
    *hit = p;
    return 1;
}

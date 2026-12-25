// logs.dll: the neighbouring box (portal) a ray leaves a box through.

class c_Vector3 {
public:
    float x, y, z;

    c_Vector3() {}
    __forceinline c_Vector3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};

struct s_Ray94 {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_dir;            // +0x0c
};

struct s_Box94;

struct s_Side94 {
    s_Box94 **m_p;
    unsigned int m_n;
};

struct s_Box94 {
    s_Side94 m_side[6];         // +0x00  -x, +x, +z, -z, -y, +y neighbours
    int _30[2];
    c_Vector3 m_min;            // +0x38
    c_Vector3 m_max;            // +0x44
};

int LOG_10074110(c_Vector3 *a, c_Vector3 *b, c_Vector3 *n, s_Ray94 *ray, c_Vector3 *hit); // 0x10074110

static __forceinline s_Box94 *FindXFace94(s_Side94 &s, const c_Vector3 &p)
{
    for (unsigned int i = 0; i < s.m_n; i++) {
        s_Box94 *e = s.m_p[i];
        if (p.y >= e->m_min.y && p.y <= e->m_max.y && p.z >= e->m_min.z && p.z <= e->m_max.z)
            return s.m_p[i];
    }
    return 0;
}

static __forceinline s_Box94 *FindZFace94(s_Side94 &s, const c_Vector3 &p)
{
    for (unsigned int i = 0; i < s.m_n; i++) {
        s_Box94 *e = s.m_p[i];
        if (p.x >= e->m_min.x && p.x <= e->m_max.x && p.y >= e->m_min.y && p.y <= e->m_max.y)
            return s.m_p[i];
    }
    return 0;
}

static __forceinline s_Box94 *FindYFace94(s_Side94 &s, const c_Vector3 &p)
{
    for (unsigned int i = 0; i < s.m_n; i++) {
        s_Box94 *e = s.m_p[i];
        if (p.x >= e->m_min.x && p.x <= e->m_max.x && p.z >= e->m_min.z && p.z <= e->m_max.z)
            return s.m_p[i];
    }
    return 0;
}

// Moves ray->m_pos to the face of box through which the ray leaves it and returns the neighbour there, 0 = none.
// from: the face the ray came in through (not tested again).
// STUB: LOGS 0x100748d0 stack slots of the vector temporaries differ; emutest OK
s_Box94 *LOG_100748d0(s_Box94 *box, s_Ray94 *ray, int *from)
{
    s_Box94 *res = (s_Box94 *)-1;
    if (*from != 2)
        res = 0;
    c_Vector3 hit;

    // the original tests *from == 2 only to preset the result, not to skip this face
    if (ray->m_dir.x < 0.0f) {
        if (LOG_10074110(&box->m_min, &c_Vector3(box->m_min.x, box->m_max.y, box->m_max.z), &c_Vector3(-1.0f, 0.0f, 0.0f), ray, &hit)) {
            ray->m_pos = hit;
            res = FindXFace94(box->m_side[0], hit);
        }
    }
    if (*from != 1 && ray->m_dir.x > 0.0f) {
        if (LOG_10074110(&c_Vector3(box->m_max.x, box->m_min.y, box->m_min.z), &box->m_max, &c_Vector3(-1.0f, 0.0f, 0.0f), ray, &hit)) {
            ray->m_pos = hit;
            res = FindXFace94(box->m_side[1], hit);
        }
    }
    if (*from != 4 && ray->m_dir.z < 0.0f) {
        if (LOG_10074110(&box->m_min, &c_Vector3(box->m_max.x, box->m_max.y, box->m_min.z), &c_Vector3(0.0f, 0.0f, -1.0f), ray, &hit)) {
            ray->m_pos = hit;
            res = FindZFace94(box->m_side[3], hit);
        }
    }
    if (*from != 8 && ray->m_dir.z > 0.0f) {
        if (LOG_10074110(&c_Vector3(box->m_min.x, box->m_min.y, box->m_max.z), &box->m_max, &c_Vector3(0.0f, 0.0f, -1.0f), ray, &hit)) {
            ray->m_pos = hit;
            res = FindZFace94(box->m_side[2], hit);
        }
    }
    if (*from != 0x20 && ray->m_dir.y < 0.0f) {
        if (LOG_10074110(&box->m_min, &c_Vector3(box->m_max.x, box->m_min.y, box->m_max.z), &c_Vector3(0.0f, -1.0f, 0.0f), ray, &hit)) {
            ray->m_pos = hit;
            res = FindYFace94(box->m_side[4], hit);
        }
    }
    if (*from != 0x10 && ray->m_dir.y > 0.0f) {
        if (LOG_10074110(&c_Vector3(box->m_min.x, box->m_max.y, box->m_min.z), &box->m_max, &c_Vector3(0.0f, -1.0f, 0.0f), ray, &hit)) {
            ray->m_pos = hit;
            res = FindYFace94(box->m_side[5], hit);
        }
    }
    return res == (s_Box94 *)-1 ? 0 : res;
}

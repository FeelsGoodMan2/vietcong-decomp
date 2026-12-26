// logs.dll: clips the texture space of a triangle against the unit square (decals).
typedef unsigned long ulong;

struct c_Vector3 {
    float x, y, z;
};

struct s_xy {
    float x, y;
};

struct s_uvVert {
    float x, y, z, u, v;
};

struct s_CALC_CLIP_UV2D {
    s_uvVert m_in[3];
    unsigned int m_num;         // +0x3c triangles
    s_uvVert *m_out;            // +0x40
};

struct s_uvhit {
    float u, v;                 // +0x00
    int m_n;                    // +0x08
    int m_a[1];                 // +0x0c
};

struct s_uvrec {                // 0x2c bytes
    float u, v;                 // +0x00
    int m_n;                    // +0x08
    int m_a[4];                 // +0x0c
    char m_used;                // +0x1c
    c_Vector3 m_pos;            // +0x20
};

struct s_ClipPoint {
    float x, y, t;
};

struct s_Clip01 {
    s_xy *m_0;                  // +0x00
    s_xy *m_4;                  // +0x04
    unsigned int m_n;           // +0x08
    s_ClipPoint m_pt[2];        // +0x0c
};

void LOG_1002a030(s_Clip01 *c); // 0x1002a030
int LOG_1002a4f0(s_xy *v, s_xy *p); // 0x1002a4f0
void LOG_1002a5a0(s_uvhit *h); // 0x1002a5a0
void LOG_1002af30(s_xy *v, s_xy *p, float *s, float *t); // 0x1002af30
void LG(ulong lvl, char *fmt, ...); // 0x10138220

static inline int In01(float a)
{
    return a >= 0.0f && a <= 1.0f;
}

#define ADDREC(U, V, A, B) \
    rec[n].u = U; \
    rec[n].v = V; \
    rec[n].m_used = 0; \
    rec[n].m_n = 2; \
    rec[n].m_a[0] = A; \
    rec[n].m_a[1] = B; \
    n++

#define CORNER(X, Y, A, B) \
    pt.x = X; \
    pt.y = Y; \
    if (LOG_1002a4f0(uv, &pt)) { \
        ADDREC(pt.x, pt.y, A, B); \
    }

#define EDGE(P0, P1, E) \
    c.m_0 = P0; \
    c.m_4 = P1; \
    LOG_1002a030(&c); \
    for (i = 0; i < c.m_n; i++) { \
        rec[n].u = c.m_pt[i].x; \
        rec[n].v = c.m_pt[i].y; \
        rec[n].m_used = 0; \
        rec[n].m_n = 1; \
        rec[n].m_a[0] = E; \
        LOG_1002a5a0((s_uvhit *)&rec[n]); \
        n++; \
    }

// STUB: LOGS 0x1002a630 frame layout and register allocation
void CALC_CLIP_UV2D(s_CALC_CLIP_UV2D *p)
{
    s_uvrec rec[16];
    int order[16];
    s_xy uv[3];
    unsigned int n = 0;
    unsigned int i;
    p->m_num = 0;
    for (i = 0; i < 3; i++) {
        uv[i].x = p->m_in[i].u;
        uv[i].y = p->m_in[i].v;
    }
    if (In01(uv[0].x) && In01(uv[0].y)) {
        ADDREC(uv[0].x, uv[0].y, 1, 3);
    }
    if (In01(uv[1].x) && In01(uv[1].y)) {
        ADDREC(uv[1].x, uv[1].y, 1, 2);
    }
    if (In01(uv[2].x) && In01(uv[2].y)) {
        ADDREC(uv[2].x, uv[2].y, 2, 3);
    }
    s_xy pt;
    CORNER(0.0f, 0.0f, 10, 13)
    CORNER(1.0f, 0.0f, 10, 11)
    CORNER(1.0f, 1.0f, 11, 12)
    CORNER(0.0f, 1.0f, 12, 13)
    s_Clip01 c;
    EDGE(&uv[0], &uv[1], 1)
    EDGE(&uv[1], &uv[2], 2)
    EDGE(&uv[2], &uv[0], 3)
    if (n < 3)
        return;
    unsigned int cnt = 0;
    order[0] = 0;
    rec[0].m_used = 1;
    while (cnt != n - 1) {
        int r = order[cnt];
        int na = rec[r].m_n;
        unsigned int k;
        int j;
        for (j = 0; j < na; j++) {
            for (k = 0; k < n; k++) {
                if (!rec[k].m_used) {
                    for (int m = 0; m < rec[k].m_n; m++)
                        if (rec[k].m_a[m] == rec[r].m_a[j])
                            goto found;
                }
            }
        }
        LG(1, "CALC_CLIP_UV2D error");
        p->m_num = 0;
        return;
    found:
        order[++cnt] = k;
        rec[k].m_used = 1;
    }
    float ax = p->m_in[0].x - p->m_in[1].x;
    float ay = p->m_in[0].y - p->m_in[1].y;
    float az = p->m_in[0].z - p->m_in[1].z;
    float bx = p->m_in[2].x - p->m_in[1].x;
    float by = p->m_in[2].y - p->m_in[1].y;
    float bz = p->m_in[2].z - p->m_in[1].z;
    for (i = 0; i < n; i++) {
        float s, t;
        LOG_1002af30(uv, (s_xy *)&rec[i], &s, &t);
        rec[i].m_pos.x = p->m_in[1].x + (ax * s + bx * t);
        rec[i].m_pos.y = p->m_in[1].y + (ay * s + by * t);
        rec[i].m_pos.z = p->m_in[1].z + (az * s + bz * t);
    }
    if (n > 2) {
        int first = order[0];
        for (i = 0; i < n - 2; i++) {
            *(c_Vector3 *)&p->m_out[i * 3].x = rec[first].m_pos;
            p->m_out[i * 3].u = rec[first].u;
            p->m_out[i * 3].v = rec[first].v;
            *(c_Vector3 *)&p->m_out[i * 3 + 1].x = rec[order[i + 1]].m_pos;
            p->m_out[i * 3 + 1].u = rec[order[i + 1]].u;
            p->m_out[i * 3 + 1].v = rec[order[i + 1]].v;
            *(c_Vector3 *)&p->m_out[i * 3 + 2].x = rec[order[i + 2]].m_pos;
            p->m_out[i * 3 + 2].u = rec[order[i + 2]].u;
            p->m_out[i * 3 + 2].v = rec[order[i + 2]].v;
            p->m_num++;
        }
    }
}

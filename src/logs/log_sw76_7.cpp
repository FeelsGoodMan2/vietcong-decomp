// logs.dll: moving a point along a curved way until the first face or sphere of the collected set.
class c_Vector3 {
public:
    float x, y, z;
};

struct c_Matrix {
    float m[16];
};

struct s_sphere {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
};

struct s_colFace {              // 0x4c bytes
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
    int _30[7];
};

struct s_colObj {
    int _00[13];
    int m_nSph;                 // +0x34
    s_sphere *m_sph;            // +0x38
};

extern int g_10ff7d38;
extern int g_10ff7d3c;
extern c_Vector3 g_10ff7d40;
extern int g_10ff7d4c;
extern int g_10ff7d58;
extern int g_10ff7d6c;
extern int g_10ff7d70;
extern void *g_10ff7d78;
extern void *g_10ff7d7c;
extern void *g_10ff7d80;
extern void *g_10ff7d88;
extern s_colFace *g_10ff7d94;

float LOG_100db2f0(c_Vector3 *pos, int a, int b, int c, float len, s_colFace *f, c_Vector3 *n, c_Vector3 *p, c_Vector3 *pn); // 0x100db2f0
float LOG_100dbe40(c_Vector3 *pos, int a, int b, int c, float len, s_sphere *s, float r, c_Vector3 *p, c_Vector3 *pn); // 0x100dbe40
void LOG_1010a600(c_Matrix *out, int a, int b, float c); // 0x1010a600

static __forceinline c_Vector3 XForm(const c_Vector3 &v, const c_Matrix &mt)
{
    const float *m = mt.m;
    float w = 1.0f / (m[11] * v.z + m[7] * v.y + m[3] * v.x + m[15]);
    c_Vector3 r;
    r.x = (m[8] * v.z + m[4] * v.y + m[0] * v.x + m[12]) * w;
    r.y = (m[9] * v.z + m[5] * v.y + m[1] * v.x + m[13]) * w;
    r.z = (m[10] * v.z + m[6] * v.y + m[2] * v.x + m[14]) * w;
    return r;
}

static __forceinline float RowSum(const c_Vector3 &v, const float *m)
{
    float s = m[0] * v.x;
    s += m[8] * v.z;
    s += m[4] * v.y;
    s += m[12];
    return s;
}
static __forceinline c_Vector3 XFormX(const c_Vector3 &vv, const c_Matrix &mt)
{
    c_Vector3 r;
    float w = 1.0f / RowSum(vv, mt.m + 3);
    r.x = RowSum(vv, mt.m) * w;
    r.y = RowSum(vv, mt.m + 1) * w;
    r.z = RowSum(vv, mt.m + 2) * w;
    return r;
}

// FUNCTION: LOGS 0x1010bfe0
float LOG_1010bfe0(c_Vector3 *pos, int a, int b, int c, float len, c_Vector3 *hit, c_Vector3 *hitN)
{
    int i = 0;
    float best = len;
    c_Vector3 p, pn;
    g_10ff7d94 = 0;
    g_10ff7d38 = -1;
    g_10ff7d6c = -1;
    for (; i < g_10ff7d58; i++) {
        s_colFace *f = ((s_colFace **)g_10ff7d78)[i];
        float t = LOG_100db2f0(pos, a, b, c, len, f, &f->m_n, &p, &pn);
        if (t < best) {
            best = t;
            if (hit)
                *hit = p;
            if (hitN)
                *hitN = pn;
            g_10ff7d94 = ((s_colFace **)g_10ff7d78)[i];
            g_10ff7d40 = p;
            g_10ff7d38 = -1;
            g_10ff7d6c = -1;
        }
    }
    for (i = 0; i < g_10ff7d70; i++) {
        for (int k = 0; k < ((s_colObj **)g_10ff7d7c)[i]->m_nSph; k++) {
            s_sphere *s = &((s_colObj **)g_10ff7d7c)[i]->m_sph[k];
            float t = LOG_100dbe40(pos, a, b, c, len, s, s->m_r, &p, &pn);
            if (t < best) {
                best = t;
                if (hit)
                    *hit = p;
                if (hitN)
                    *hitN = pn;
                g_10ff7d94 = 0;
                g_10ff7d38 = -1;
                g_10ff7d6c = -1;
            }
        }
    }
    for (i = 0; i < g_10ff7d3c; i++) {
        s_colFace *f = &((s_colFace *)g_10ff7d80)[i];
        float t = LOG_100db2f0(pos, a, b, c, len, f, &f->m_n, &p, &pn);
        if (t < best) {
            best = t;
            if (hit)
                *hit = p;
            if (hitN)
                *hitN = pn;
            g_10ff7d94 = &((s_colFace *)g_10ff7d80)[i];
            g_10ff7d40 = p;
            g_10ff7d38 = i;
            g_10ff7d6c = -1;
        }
    }
    for (int j = 0; j < g_10ff7d4c; j++) {
        s_sphere *s = &((s_sphere *)g_10ff7d88)[j];
        float t = LOG_100dbe40(pos, a, b, c, len, s, s->m_r, &p, &pn);
        if (t < best) {
            best = t;
            if (hit)
                *hit = p;
            if (hitN)
                *hitN = pn;
            g_10ff7d94 = 0;
            g_10ff7d38 = -1;
            g_10ff7d6c = j;
        }
    }
    c_Matrix m;
    LOG_1010a600(&m, b, c, best);
    *pos = XFormX(*pos, m);
    return best;
}

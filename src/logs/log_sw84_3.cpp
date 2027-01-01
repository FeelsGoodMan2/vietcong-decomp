// logs.dll: shadow of one queued polygon onto the current face (c_COM_SDW).

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
static __forceinline c_Vector3 operator-(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
static __forceinline c_Vector3 operator-(const c_Vector3 &a) { c_Vector3 r; r.x = -a.x; r.y = -a.y; r.z = -a.z; return r; }
static inline c_Vector3 Cross(const c_Vector3 &a, const c_Vector3 &b)
{ c_Vector3 r; r.x = a.y * b.z - a.z * b.y; r.y = a.z * b.x - a.x * b.z; r.z = a.x * b.y - a.y * b.x; return r; }
static inline float Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }

struct c_cface {
public:
    c_Vector3 m_v0, m_v1, m_v2; // +0x00
};

struct s_SDWpoly {              // 0x194
    int m_n;                    // +0x00
    c_Vector3 m_v[20];          // +0x04
    float m_a[20];              // +0xf4
    float m_b[20];              // +0x144
};

class c_COM_SDW {
public:
    int _00[6];
    s_SDWpoly m_poly[50];       // +0x18
    c_cface *m_face[500];       // +0x4f00
    int m_head;                 // +0x56d0
    int m_tail;                 // +0x56d4
    int m_faceCur;              // +0x56d8
    int m_nFace;                // +0x56dc
    c_Vector3 *m_56e0;          // +0x56e0
    int _56e4[27];
    c_Vector3 m_5750;           // +0x5750
    c_Vector3 m_575c;           // +0x575c

    bool M_100f5640(int n, c_Vector3 *v, float *a, float *b); // 0x100f5640
    c_cface *M_100f62d0(); // 0x100f62d0
    void M_100f5ea0();

    inline s_SDWpoly *Head() { return m_tail == m_head ? 0 : &m_poly[m_head]; }
    inline c_cface *Face() { return m_nFace == m_faceCur ? 0 : m_face[m_faceCur]; }
};

int LOG_100d9290(c_Vector3 *in, int n, c_Vector3 *point, c_Vector3 *normal, c_Vector3 *out, int *nOut); // 0x100d9290

// STUB: LOGS 0x100f5ea0 complete logic; register and temporary allocation
void c_COM_SDW::M_100f5ea0()
{
    s_SDWpoly *poly = Head();
    c_cface *f = Face();
    c_Vector3 tri[20];
    c_Vector3 buf[20];
    tri[0] = f->m_v0;
    tri[1] = f->m_v1;
    tri[2] = f->m_v2;
    int nTri = 3;
    int nBuf;
    c_Vector3 *prev = &poly->m_v[poly->m_n - 1];
    c_Vector3 *first = &poly->m_v[0];
    c_Vector3 nrm = -Cross(poly->m_v[1] - *first, *prev - *first);
    LOG_100d9290(tri, 3, first, &nrm, buf, &nBuf);
    if (nBuf >= 3) {
        c_Vector3 *cur = buf;
        c_Vector3 *spare = tri;
        int *curN = &nBuf;
        int *spareN = &nTri;
        for (int i = 0; i < poly->m_n; i++) {
            c_Vector3 *v = &poly->m_v[i];
            c_Vector3 nr = -Cross(*v - *prev, *m_56e0 - *prev);
            if (LOG_100d9290(cur, *curN, m_56e0, &nr, spare, spareN) < 3) {
                M_100f62d0();
                return;
            }
            c_Vector3 *t = spare;
            spare = cur;
            cur = t;
            int *tn = spareN;
            spareN = curN;
            curN = tn;
            prev = v;
        }
        float a[20];
        float b[20];
        int n = *curN;
        for (int k = 0; k < n; k++) {
            c_Vector3 d = cur[k] - *m_56e0;
            a[k] = Dot(m_5750, d);
            b[k] = Dot(m_575c, d);
        }
        M_100f5640(n, cur, a, b);
    }
    M_100f62d0();
}

// logs.dll: classification of the collision faces around a sphere.
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3(); // 0x1002e430
};

struct s_sphere {
    float x, y, z;              // +0x00
    float m_r;                  // +0x0c
};

struct s_CgsMat {
    char _00[0x210];
    unsigned char m_210;        // +0x210
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    float m_nx, m_ny, m_nz, m_d; // +0x24
    ulong m_mat;                // +0x34
    s_CgsMat *m_col;            // +0x38
    void *m_grow;               // +0x3c
    short m_bb[6];              // +0x40
};

class c_PHS_do {
public:
    char _00[0x10];
    int m_10;                   // +0x10
};

struct s_NOD {
    char _00[0x8c];
    c_PHS_do *m_do;             // +0x8c
};

class c_COM_FaceOctTree {
public:
    char _00[0x88];
    void GetSphere(c_Vector3 *pos, float r, c_cface **out, ulong *n); // 0x1003c770
};

extern c_cface *g_1025fd08[10000];
extern c_COM_FaceOctTree g_10269e58;
extern c_COM_FaceOctTree g_10275350;

void PHS_GetObjects(s_sphere *s, s_NOD **out, ulong *n, ulong flags); // 0x100a3770
ulong LOG_100a4980(c_PHS_do *p, c_Vector3 *a, c_Vector3 *b, c_cface *f, ulong n); // 0x100a4980

struct s_CgsFaces {
    c_cface m_f[500];
    ~s_CgsFaces() {}
};

struct s_CgsBox {
    float x, y, z;
};

// FUNCTION: LOGS 0x10039340
ulong COM_CGSCfft(s_sphere *s, float steep, float flat)
{
    ulong n = 10000;
    float r = s->m_r;
    g_10269e58.GetSphere((c_Vector3 *)s, r, g_1025fd08, &n);
    ulong k = n;
    n = 10000 - k;
    g_10275350.GetSphere((c_Vector3 *)s, r, &g_1025fd08[k], &n);
    n += k;

    {
        static s_CgsFaces faces;

        s_NOD *nod[0x80];
        ulong max = 0x80;
        PHS_GetObjects(s, nod, &max, 0);
        if (max > 0) {
            s_CgsBox mn, mx;
            mn.x = s->x - s->m_r;
            mn.y = s->y - s->m_r;
            mn.z = s->z - s->m_r;
            mx.x = s->x + s->m_r;
            mx.y = s->y + s->m_r;
            mx.z = s->z + s->m_r;
            ulong got = 0;
            ulong left = 10000 - n;
            if (left > 500)
                left = 500;
            for (ulong i = 0; i < max; i++) {
                if (got >= left)
                    break;
                c_PHS_do *p = nod[i]->m_do;
                if (0 == (p->m_10 & 1))
                    got += LOG_100a4980(p, (c_Vector3 *)&mn, (c_Vector3 *)&mx, &faces.m_f[got], left - got);
            }
            for (ulong j = 0; j < got; j++)
                g_1025fd08[n + j] = &faces.m_f[j];
            n += got;
        }
    }

    char grid[4][4];
    memset(grid, 0, sizeof grid);
    ulong i;
    for (i = 0; i < n; i++) {
        c_cface *f = g_1025fd08[i];
        if (f->m_nz > 0.0f) {
            if (!(f->m_col->m_210 & 2) && f->m_nz > steep)
                return 1;
            float fx = f->m_nx * 2.0f;
            int x = (int)(fx + 2.0f);
            float fy = f->m_ny * 2.0f;
            int y = (int)(fy + 2.0f);
            if (x < 0)
                x = 0;
            else if (x > 3)
                x = 3;
            if (y < 0)
                y = 0;
            else if (y > 3)
                y = 3;
            grid[x][y] = 1;
        }
    }

    for (int a = 0; a < 4; a++)
        for (int b = 0; b < 4; b++)
            if (grid[a][b]) {
                for (int c = 0; c < 4; c++)
                    for (int d = 0; d < 4; d++)
                        if (grid[c][d] && (abs(a - c) > 1 || abs(b - d) > 1))
                            return 2;
            }

    for (i = 0; i < n; i++)
        if (g_1025fd08[i]->m_nz > flat)
            return 3;
    return 4;
}

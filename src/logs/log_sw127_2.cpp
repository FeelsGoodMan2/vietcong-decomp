// logs.dll: lightmap generator, rasterising one face into the lightmap data of its patch.
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_UWpatch;

struct s_point {
    int x, y;
};

extern HANDLE g_110cb9f0;

#define BES_Alloc(size) HeapAlloc(g_110cb9f0, 0, size)

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

struct s_LM_cell {              // here: the lightmap patch of a face
    int m_0;
    float m_uv[6];              // +0x04
    int _1c[2];
    int m_i[6];                 // +0x24
    int _3c[6];
    unsigned char *m_buf;       // +0x54
    unsigned int m_size;        // +0x58
    void Resize(unsigned int n); // 0x100729e0
};

struct s_LM_obj {
    int _00[1];
    unsigned long m_4;          // +0x04
    unsigned char m_8;          // +0x08
};

struct s_LM_arr {
    s_LM_obj **m_p;             // +0x00
    unsigned int m_n;           // +0x04
};

struct s_LM_face {
    int _00[23];
    c_Vector3 m_org;            // +0x5c
    c_Vector3 m_du;             // +0x68
    c_Vector3 m_dv;             // +0x74
    c_Vector3 m_n0;             // +0x80
    c_Vector3 m_n1;             // +0x8c
    c_Vector3 m_n2;             // +0x98
    int _a4[42];
    s_LM_cell *m_14c;           // +0x14c
    s_LM_arr m_150;             // +0x150
};

struct s_LM_row {               // 0x48 bytes
    float m_xa;                 // +0x00
    float m_xb;                 // +0x04
    float m_y;                  // +0x08
    int m_x;                    // +0x0c
    int m_iy;                   // +0x10
    int m_len;                  // +0x14
    int m_x0;                   // +0x18
    int m_y0;                   // +0x1c
    float m_e1x;                // +0x20
    float m_e1y;                // +0x24
    float m_e2x;                // +0x28
    float m_e2y;                // +0x2c
    s_LM_face *m_face;          // +0x30
    float *m_weights;           // +0x34
    float *m_weights2;          // +0x38
    float *m_weights3;          // +0x3c
    unsigned int m_n;           // +0x40
    unsigned char *m_out;       // +0x44
};

struct s_LMG_app {
    int _00[19];
    unsigned long m_flags;      // +0x4c
    int _50[11];
    float m_prog1;              // +0x7c
    float m_prog2;              // +0x80
    int m_pos1;                 // +0x84
    int _88[30];
    HWND m_dlg;                 // +0x100
    int _104[6];
    int m_11c;                  // +0x11c
    int _120[1032];
    float m_1140;               // +0x1140
    float m_1144;               // +0x1144
};

extern s_LMG_app *g_10372924;
extern float g_10372904;
extern float g_10372908;
extern float g_1037291c;
extern float g_10372920;

void LOG_1006f590(); // 0x1006f590
void LOG_10077840(s_point *a, s_point *b, int base, int *buf, int maxSide); // 0x10077840
void LOG_10077930(s_LM_row *r); // 0x10077930
void LOG_100760b0(s_UWpatch *f, c_Vector3 *pos, c_Vector3 *normal, float *weights); // 0x100760b0

static inline int Round(float f)
{
    return (int)(f > 0.0f ? f + 0.5f : f - 0.5f);
}

static inline int Min3(int a, int b, int c)
{
    if (a <= b) {
        if (a <= c)
            return 0;
    } else {
        if (b <= c)
            return 1;
    }
    return 2;
}

static inline int Max3(int a, int b, int c)
{
    if (a >= b) {
        if (a >= c)
            return 0;
    } else {
        if (b >= c)
            return 1;
    }
    return 2;
}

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


// STUB: LOGS 0x10077be0 register allocation and frame layout
int LOG_10077be0(void *unused, s_LM_face *face)
{
    s_LM_cell *p = face->m_14c;
    if (!p)
        return 1;
    s_point pt0, pt1, pt2;
    pt0.x = Round(p->m_uv[0]);
    p->m_i[0] = pt0.x;
    pt0.y = Round(p->m_uv[1]);
    p->m_i[1] = pt0.y;
    p->m_i[2] = Round(p->m_uv[2]);
    p->m_i[3] = Round(p->m_uv[3]);
    p->m_i[4] = Round(p->m_uv[4]);
    p->m_i[5] = Round(p->m_uv[5]);
    pt1.x = p->m_i[2] + pt0.x;
    pt1.y = p->m_i[3] + pt0.y;
    pt2.x = p->m_i[4] + pt0.x;
    pt2.y = p->m_i[5] + pt0.y;

    int minY, maxY;
    switch (Min3(pt0.y, pt1.y, pt2.y)) {
    case 0:
        minY = pt0.y;
        break;
    case 1:
        minY = pt1.y;
        break;
    case 2:
        minY = pt2.y;
        break;
    }
    switch (Max3(pt0.y, pt1.y, pt2.y)) {
    case 0:
        maxY = pt0.y;
        break;
    case 1:
        maxY = pt1.y;
        break;
    case 2:
        maxY = pt2.y;
        break;
    }
    int height = maxY - minY + 1;

    s_LM_row row;
    row.m_e1x = (float)(pt1.x - pt0.x);
    row.m_e1y = (float)(pt1.y - pt0.y);
    row.m_e2x = (float)(pt2.x - pt0.x);
    row.m_e2y = (float)(pt2.y - pt0.y);
    row.m_x0 = pt0.x;
    row.m_y0 = pt0.y;
    int prevX = 0;
    g_10372924->m_11c = 0;

    int size = face->m_150.m_n * 4 + 4;
    float *mem = (float *)BES_Alloc(size * 3);
    row.m_weights = mem;
    row.m_weights2 = (float *)((char *)mem + size);
    row.m_weights3 = (float *)((char *)mem + size + size);
    row.m_n = face->m_150.m_n + 1;
    p->Resize(face->m_150.m_n + 8);
    p->m_buf[0] = (unsigned char)(face->m_150.m_n + 1);
    *(unsigned short *)(p->m_buf + 1) = 0;
    *(unsigned short *)(p->m_buf + 3) = (unsigned short)minY;
    *(unsigned short *)(p->m_buf + 5) = (unsigned short)height;

    if (g_10372924->m_dlg) {
        g_10372924->m_pos1 = 0;
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x477), 0x402, 0, 0);
    }
    if (g_10372924->m_dlg) {
        unsigned int h = height ? height : 1;
        g_10372924->m_prog1 = 32000.0f / (float)h;
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x477), 0x401, 0, 0x7d000000);
    }

    row.m_out = p->m_buf + 7;
    *row.m_out = 0xff;
    row.m_out++;
    unsigned int k;
    for (k = 0; k < face->m_150.m_n; k++) {
        *row.m_out = face->m_150.m_p[k]->m_8;
        row.m_out++;
    }
    for (k = 1; k < face->m_150.m_n; k++)
        face->m_150.m_p[k]->m_4 &= ~1;

    int *bufMin = (int *)BES_Alloc(height * 4);
    int *bufMax = (int *)BES_Alloc(height * 4);
    memset(bufMin, 0xff, height * 4);
    memset(bufMax, 0xff, height * 4);
    LOG_10077840(&pt0, &pt1, minY, bufMin, 0);
    LOG_10077840(&pt1, &pt2, minY, bufMin, 0);
    LOG_10077840(&pt0, &pt2, minY, bufMin, 0);
    LOG_10077840(&pt0, &pt1, minY, bufMax, 1);
    LOG_10077840(&pt1, &pt2, minY, bufMax, 1);
    LOG_10077840(&pt0, &pt2, minY, bufMax, 1);

    row.m_face = face;
    row.m_iy = minY;
    *(unsigned short *)(p->m_buf + 1) = *(unsigned short *)bufMin;
    row.m_x = *(unsigned short *)(p->m_buf + 1);

    int res = 1;
    int *pMin = bufMin;
    int *pMax = bufMax;
    for (int left = height; left; left--, row.m_iy++) {
        row.m_xa = (float)*pMin++;
        row.m_xb = (float)*pMax++;
        int diff = Round(row.m_xb) - Round(row.m_xa);
        if (diff < 0) {
            diff = -diff;
            row.m_x = Round(row.m_xb);
        } else {
            row.m_x = Round(row.m_xa);
        }
        row.m_len = diff + 1;
        unsigned int old = p->m_size;
        if (g_10372924->m_11c) {
            int d = row.m_x - prevX;
            int count = 0;
            int c;
            do {
                if (d >= 0x7f)
                    c = 0x7f;
                else
                    c = d > -0x80 ? 0 : -0x80;
                count++;
                d -= c;
            } while (c);
            p->Resize(row.m_len * row.m_n + p->m_size + count + 2);
            row.m_out = p->m_buf + old;
            d = row.m_x - prevX;
            do {
                if (d >= 0x7f) {
                    c = 0x7f;
                    *row.m_out = 0x7f;
                } else if (d <= -0x80) {
                    c = -0x80;
                    *row.m_out = 0x80;
                } else {
                    c = 0;
                    *row.m_out = (unsigned char)d;
                }
                row.m_out++;
                d -= c;
            } while (c);
        } else {
            p->Resize(row.m_len * row.m_n + p->m_size + 2);
            row.m_out = p->m_buf + old;
        }
        *(unsigned short *)row.m_out = (unsigned short)row.m_len;
        row.m_y = (float)row.m_iy;
        row.m_out += 2;
        prevX = row.m_x;
        LOG_10077930(&row);
        g_10372924->m_11c++;
        LOG_1006f590();
        if (g_10372924->m_flags & 2) {
            res = 0;
            goto out;
        }
    }
    BES_FREE(bufMin);
    BES_FREE(bufMax);
out:
    BES_FREE(mem);
    p->m_uv[0] = (float)p->m_i[0];
    p->m_uv[1] = (float)p->m_i[1];
    p->m_uv[2] = (float)p->m_i[2];
    p->m_uv[3] = (float)p->m_i[3];
    p->m_uv[4] = (float)p->m_i[4];
    p->m_uv[5] = (float)p->m_i[5];
    return res;
}
